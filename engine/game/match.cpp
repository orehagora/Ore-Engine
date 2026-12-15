// match_shell_teams_rounds (match.h): teams of seats, rounds, respawn waves, score, objectives, the lobby, the board.
#include "match.h"
#include "tactical.h"
#include "combat.h"
#include "game.h"
#include "gdmath.h"
#include "gl.h"
#include "hud.h"
#include "log.h"
#include "ps1.h"
#include "world.h"
#include "ui_kit.h"
#include "guns.h"
#include "bots.h"
#include <algorithm>
#include <random>
using nlohmann::json;
using namespace gd;

static float jnum(const json& j, const char* k, float fb) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<float>() : fb; }
float Match::num(const char* group, const char* k, float fb) const { return jnum(group ? spec.value(group, json::object()) : spec, k, fb); }
static void tell(Game& g, const std::string& e, const std::string& w) { if (g.happened) g.happened(e, w); }
static float flat(glm::vec3 a, glm::vec3 b) { return glm::length(glm::vec2(a.x - b.x, a.z - b.z)); }
static glm::vec3 seat_pos(const Game& g, const Match::Seat& s);
static constexpr float charge_reach = 1.2f;
static std::string clock_text(double s) {
  int n = std::max(0, (int)ceil(s));
  char b[16];
  snprintf(b, sizeof b, "%d:%02d", n / 60, n % 60);
  return b;
}

std::shared_ptr<Match> Match::make(const json& rec) {
  if (!rec.contains("match") || !rec["match"].is_object()) return nullptr;
  if (rec.value("genre", "") == "Block sandbox" || !(rec.contains("combat") && rec["combat"].is_object())) {
    log_line("match: needs a walking sim with \"combat\" (health and creatures) for its seats");
    return nullptr;
  }
  auto m = std::make_shared<Match>();
  m->spec = rec["match"];
  return m;
}

// ---------- the seats ----------
static void make_seats(Match& M) {
  M.seats.clear();
  std::vector<std::string> pool;
  if (M.spec.contains("seat_names") && M.spec["seat_names"].is_string()) {
    const json l = read_json(res_path(M.spec["seat_names"].get<std::string>()));
    if (l.is_array())
      for (auto& n : l)
        if (n.is_string() && !n.get<std::string>().empty() && std::find(pool.begin(), pool.end(), n.get<std::string>()) == pool.end()) pool.push_back(n.get<std::string>());
    std::mt19937_64 r(M.spec.value("name_seed", (uint64_t)1));
    std::shuffle(pool.begin(), pool.end(), r);
  }
  size_t next = 0;
  for (int t = 0; t < (int)M.teams.size(); t++)
    for (int i = 0; i < M.teams[t].size; i++) {
      Match::Seat s;
      s.team = t, s.player = t == M.my && i == 0;
      s.name = s.player ? "YOU" : next < pool.size() ? pool[next++] : M.teams[t].name + " " + std::to_string(i + 1);
      M.seats.push_back(s);
    }
}

void Match::setup(Game& g) {
  glm::vec3 start = v3(g.rec.value("start", json{0, 0, 0})), off = spec.value("relative", false) ? start : glm::vec3(0);
  json tl = spec.value("teams", json::array({{{"name", "RED"}, {"colour", "#d84030"}}, {{"name", "BLUE"}, {"colour", "#3060e0"}}}));
  teams.clear(), points.clear();
  for (int i = 0; i < (int)tl.size(); i++) {
    Team t;
    const json& j = tl[i];
    t.name = j.value("name", "TEAM " + std::to_string(i + 1)), t.colour = glm::vec4(hex_colour(j.value("colour", "#c0c0c0")), 1);
    t.kind = j.value("kind", "zombie"), t.size = std::max(1, j.value("size", 3)), t.health = jnum(j, "health", 0);
    if (!g.arena->mobs.kinds.count(t.kind)) log_line("match: team %s: no creature kind %s", t.name.c_str(), t.kind.c_str());
    for (auto& p : j.value("spawns", json::array())) t.spawns.push_back(v3(p) + off);
    if (t.spawns.empty()) t.spawns.push_back(start + forward_at(i * TAU / tl.size()) * 12.0f); // shortcut: one spot round the start
    teams.push_back(t);
  }
  my = std::clamp(spec.value("player_team", 0), 0, std::max(0, (int)teams.size() - 1));
  const json& o = spec.value("objective", json::object());
  kind = o.value("kind", "");
  for (auto& p : o.value("points", json::array()))
    points.push_back({p.value("name", std::string(1, (char)('A' + points.size()))), v3(p.value("at", json{0, 0, 0})) + off, jnum(p, "radius", 3)});
  if (!kind.empty() && points.empty()) log_line("match: objective %s has no points", kind.c_str());
  g.arena->mobs.my_team = my;
  if (spec.contains("seat_names") && !spec.contains("name_seed")) {
    const json c = g.rec.value("combat", json::object());
    spec["name_seed"] = c.contains("seed") && c["seed"].is_number() ? (uint64_t)c["seed"].get<double>() : (uint64_t)std::random_device{}();
  }
  make_seats(*this);
  state = "lobby", round = 0;
}

// The team's spawn spot farthest from its nearest living foe, k seats round it, on the floor there.
static glm::vec3 spot(Game& g, Match& M, int team, int k) {
  const Match::Team& T = M.teams[team];
  glm::vec3 best = T.spawns[0];
  float far_ = -1;
  for (glm::vec3 s : T.spawns) {
    float near = 1e9f;
    for (auto& o : M.seats)
      if (o.team != team && o.alive) {
        auto c = o.mob.lock();
        if (o.player || c) near = std::min(near, flat(s, o.player ? g.player.position : c->p));
      }
    if (near > far_) far_ = near, best = s;
  }
  if (M.spec.value("split_spawn", false) && team == M.spec.value("objective", json::object()).value("attack", 0) && T.spawns.size() > 1) {
    glm::vec3 other = T.spawns[0]; // split-attacker-spawn: the attackers start in two groups at opposite ends, seats alternating
    for (glm::vec3 s : T.spawns) if (flat(s, T.spawns[0]) > flat(other, T.spawns[0])) other = s;
    best = k % 2 ? other : T.spawns[0], k /= 2;
  }
  glm::vec3 at = best + (k ? forward_at(k * 2.4f) * 1.3f : glm::vec3(0));
  float probe = g.has_gen ? g.gen.surface(at.x, at.z) : at.y;
  float y = g.arena->floor_at(glm::vec3(at.x, probe + 0.1f, at.z));
  if (y > -1e8f) at.y = y;
  return at;
}

static void place_at(Game& g, Match& M, int i, glm::vec3 at) {
  Match::Seat& s = M.seats[i];
  Arena& a = *g.arena;
  s.alive = true, s.wait = 0;
  if (s.player) {
    g.player.position = at, g.player.velocity = glm::vec3(0), a.home = at;
    a.life.dead = false, a.life.hp = a.life.max_hp, a.life.fx.clear(), a.life.flash = 0;
    M.was_dead = false;
    return;
  }
  if (auto old = s.mob.lock()) std::erase(a.mobs.live, old);
  const Match::Team& T = M.teams[s.team];
  if (MobP c = a.mobs.spawn(g.tac ? g.tac->kind_for(g, i, T.kind) : T.kind, at)) { // tactical.h: the seat's agent
    c->team = s.team, c->seat = i;
    if (T.health > 0) c->hp = T.health;
    s.mob = c;
  } else s.alive = false;
}

static void place(Game& g, Match& M, int i) {
  const int team = M.seats[i].team;
  int number = 0;
  for (int j = 0; j < i; ++j) number += M.seats[j].team == team;
  place_at(g, M, i, spot(g, M, team, number));
}

bool Match::revive(Game& g, int caster, float range) {
  if (state != "round" || frozen() || caster < 0 || caster >= (int)seats.size() || !seats[caster].alive) return false;
  const auto& source = seats[caster];
  const auto mob = source.mob.lock();
  if (!source.player && !mob) return false;
  const glm::vec3 center = source.player ? g.player.position : mob->p, eye(0, 0.8f, 0);
  int target = -1;
  for (int i = 0; i < (int)seats.size(); ++i) {
    const auto& other = seats[i];
    if (other.alive || other.team != source.team) continue;
    const float distance = glm::distance(center, other.down_at);
    if (distance >= range || !g.arena->clear(center + eye, other.down_at + eye)) continue;
    range = distance;
    target = i;
  }
  if (target < 0) return false;
  place_at(g, *this, target, seats[target].down_at);
  return seats[target].alive;
}

void Match::bring_back(Game& g, int seat, glm::vec3 at) {
  if (state == "round" && seat >= 0 && seat < (int)seats.size()) place_at(g, *this, seat, at);
}

static void start_round(Game& g, Match& M) {
  M.round++, M.state = "round", M.t = 0, M.score_t = 0, M.planted = -1, M.plant_part = 0, M.fuse = 0, M.planter = M.defuser = -1, M.why.clear();
  M.hurt_by.assign(M.seats.size(), {}), M.player_by = -2;
  M.wave_t = M.num("respawn", "every", 8);
  for (auto& t : M.teams) t.points = 0;
  for (auto& p : M.points) p.owner = p.by = -1, p.part = 0;
  for (int i = 0; i < (int)M.seats.size(); i++) place(g, M, i);
  if (M.uses_charge_item()) M.reset_charge(g);
  g.arena->mobs.bolts.clear();
  M.said = "ROUND " + std::to_string(M.round), M.banner = 2.0;
  tell(g, "round_start", std::to_string(M.round));
  g.sfx("enemy_alert");
}

void Match::begin(Game& g) {
  for (auto& t : teams) t.rounds = 0;
  for (auto& s : seats) s.kills = s.deaths = s.captures = s.assists = s.team_kills = 0, s.score = 0, s.dealt = 0;
  feed.clear();
  round = 0, clock = 0;
  tell(g, "match_start", "");
  start_round(g, *this);
}

static std::string lobby_line(const Match& M, const std::string& k) {
  if (k == "size") return "TEAM SIZE: " + std::to_string(M.teams[0].size);
  if (k == "win") return "ROUNDS TO WIN: " + std::to_string((int)M.num("rounds", "win", 2));
  return "ROUND TIME: " + std::to_string((int)M.num("rounds", "time", 90)) + " S";
}

static void open_lobby(Game& g, Match& M) {
  const json& l = M.spec["lobby"];
  std::vector<std::string> keys;
  for (const char* k : {"size", "win", "time"})
    if (l.contains(k) && l[k].is_array() && !l[k].empty()) keys.push_back(k);
  UiPanel p;
  p.title = "LOBBY";
  std::string vs;
  for (auto& t : M.teams) vs += (vs.empty() ? "" : " V ") + t.name;
  p.text = vs + (M.kind.empty() ? "" : "\n" + to_upper(M.kind));
  p.refresh = [keys, &M](Game&, UiPanel& p) {
    p.items = {Ui::MenuItem{"START MATCH"}};
    for (auto& k : keys) p.items.push_back(Ui::MenuItem{lobby_line(M, k)});
  };
  p.refresh(g, p);
  p.pick = [keys, &M](Game& g, int i) {
    if (i == 0) return Ui::close(g), M.begin(g);
    const std::string& k = keys[i - 1];
    json list = M.spec["lobby"][k];
    double now = k == "size" ? M.teams[0].size : M.num("rounds", k.c_str(), k == "win" ? 2 : 90), next = list[0].get<double>();
    for (size_t j = 0; j < list.size(); j++)
      if (list[j].get<double>() == now) next = list[(j + 1) % list.size()].get<double>();
    if (k == "size") {
      for (auto& t : M.teams) t.size = std::max(1, (int)next);
      make_seats(M);
    } else M.spec["rounds"][k] = next;
    g.sfx("ui_select");
  };
  p.bot = [](Game&, std::string& why) { return why = "start the match", 0; };
  Ui::open(g, p);
}

static bool restart_hook = (Ui::on_restart([](Game& g) { // PLAY AGAIN: the seats' creatures go, back to the lobby
  if (!g.match) return;
  for (auto& s : g.match->seats)
    if (auto c = s.mob.lock()) std::erase(g.arena->mobs.live, c);
  g.match->state = "lobby", g.match->round = 0;
}), true);

// ---------- one step ----------
static bool at_point(const Game& g, const Match::Seat& seat, const Match::Point& point) {
  if (!seat.alive) return false;
  const auto mob = seat.mob.lock();
  if (!seat.player && !mob) return false;
  const glm::vec3 at = seat.player ? g.player.position : mob->p;
  if (g.tac && g.match && &seat >= g.match->seats.data() && &seat < g.match->seats.data() + g.match->seats.size() &&
      g.tac->has((int)(&seat - g.match->seats.data()), "detained")) return false; // tactical.h detain: no plant, defuse or capture
  return flat(at, point.at) <= point.radius && fabsf(at.y - point.at.y) <= 2.5f;
}

static int team_of_point(Game& g, Match& M, const Match::Point& p, int& n) { // the one team in it (-1 none, -2 more than one) and how many
  int team = -1;
  n = 0;
  for (auto& s : M.seats) {
    if (!at_point(g, s, p)) continue;
    if (team == -1) team = s.team;
    else if (team != s.team) team = -2;
    n++;
  }
  return team;
}

static std::string reason(const Match& M, const char* code, const char* fb) {
  const json o = M.spec.value("objective", json::object()).value("reasons", json::object());
  return o.is_object() ? o.value(code, std::string(fb)) : std::string(fb);
}

static void end_round(Game& g, Match& M, int team, const std::string& why, const char* code = "") {
  M.state = "end", M.t = 0, M.won_by = team, M.banner = 3.0, M.why = code;
  if (team >= 0) M.teams[team].rounds++;
  M.said = team < 0 ? "ROUND DRAWN" : M.teams[team].name + " WINS THE ROUND";
  if (!why.empty()) M.said += "\n" + why;
  tell(g, "round_end", team < 0 ? "draw" : M.teams[team].name);
  if (team >= 0 && M.num("rounds", "stinger_s", 0) > 0) M.sting = team == M.my ? "round_won" : "round_lost", M.sting_t = M.num("rounds", "stinger_s", 0);
  else if (team >= 0) tell(g, team == M.my ? "round_won" : "round_lost", std::to_string(M.round));
  int mine = M.teams[M.my].rounds;
  g.arena->stats["rounds"] = mine;
  g.sfx(team == M.my ? "goal" : "hurt");
}

static void finish(Game& g, Match& M) {
  int best = 0;
  for (int t = 1; t < (int)M.teams.size(); t++)
    if (M.teams[t].rounds > M.teams[best].rounds) best = t;
  M.state = "over";
  std::string score;
  for (auto& t : M.teams) score += (score.empty() ? "" : "-") + std::to_string(t.rounds);
  if (best == M.my) {
    g.wins++;
    tell(g, "match_won", M.teams[best].name);
    tell(g, "win", "");
    g.sfx("level_clear");
  } else tell(g, "match_lost", M.teams[best].name), g.sfx("game_over");
  if (g.tac) return; // tactical.h shows its own rank and menu after a match
  json data = {{"rounds", score}, {"time", M.clock}};
  if (Ui::results_enabled(g, "match")) {
    std::vector<int> kills(M.teams.size()), deaths(M.teams.size());
    const Match::Seat* player = nullptr;
    for (const auto& seat : M.seats) {
      if (seat.player) player = &seat;
      if (seat.team < 0 || seat.team >= (int)M.teams.size()) continue;
      kills[seat.team] += seat.kills;
      deaths[seat.team] += seat.deaths;
    }
    const auto team_totals = [&](const std::vector<int>& totals) {
      std::string line;
      for (size_t i = 0; i < M.teams.size(); ++i)
        line += (line.empty() ? "" : " / ") + M.teams[i].name + " " + std::to_string(totals[i]);
      return line;
    };
    data["team_kills"] = team_totals(kills);
    data["team_deaths"] = team_totals(deaths);
    data["eliminations_medal"] = "NONE";
    if (player && player->kills > 0) {
      const auto better = std::count_if(M.seats.begin(), M.seats.end(), [&](const auto& seat) {
        return seat.team == player->team && seat.kills > player->kills;
      });
      constexpr const char* medals[]{"GOLD", "SILVER", "BRONZE"};
      if (better < 3) data["eliminations_medal"] = medals[better];
    }
  }
  for (const auto& seat : M.seats)
    if (seat.player) {
      data["kills"] = seat.kills, data["deaths"] = seat.deaths;
      data["captures"] = seat.captures, data["score"] = seat.score;
      break;
    }
  const std::string title = M.teams[best].name + " WINS " + score;
  const std::string lines = Ui::result_lines(g, "match", data);
  if (lines.empty()) Ui::game_over(g, title);
  else Ui::result_panel(g, title, lines, "PLAY AGAIN", [](Game& g) {
    Ui::close(g);
    if (g.match) g.match->begin(g);
  });
}

static void died(Game& g, Match& M, int i, const MobP& c, int by) {
  Match::Seat& s = M.seats[i];
  s.down_at = c ? c->p : g.player.position;
  if (M.uses_charge_item() && M.charge_carrier == i) {
    const float floor = g.arena->floor_at(s.down_at + glm::vec3(0, 0.2f, 0));
    if (floor > -1e8f) M.charge_at = {s.down_at.x, floor, s.down_at.z};
    M.charge_carrier = -1;
    M.plant_part = 0;
    tell(g, "spike_dropped", s.player ? "you" : s.name);
  }
  s.alive = false, s.deaths++, s.wait = M.num("respawn", "delay", 3);
  if (by == -1 && !s.player) by = (int)(std::find_if(M.seats.begin(), M.seats.end(), [](auto& x) { return x.player; }) - M.seats.begin()); // the player's blow
  if (c && by >= 0 && !M.seats[by].player) { // a bot's kill is not the player's (the arena's "killed" counts the player's)
    Json& killed = g.arena->stats["killed"];
    if (killed.contains(c->name)) killed[c->name] = std::max(0, killed[c->name].get<int>() - 1);
  }
  tell(g, "seat_down", s.player ? "you" : s.name); // the death cue (any seat; "died" stays the player's own, survival.cpp)
  if (i < (int)M.hurt_by.size()) { // assists: every other foe seat that hurt it this life
    for (int h : M.hurt_by[i]) if (h != by && h >= 0 && h < (int)M.seats.size() && M.seats[h].team != s.team) M.seats[h].assists++;
    M.hurt_by[i].clear();
  }
  if (M.spec.contains("kill_feed") && by >= 0 && by < (int)M.seats.size() && by != i) { // the kill feed's line: the killer's weapon, a head shot
    std::string weapon;
    if (M.seats[by].player && g.guns && g.guns->cur()) weapon = g.guns->cur()->name;
    else if (auto kc = M.seats[by].mob.lock(); kc && kc->brain && g.guns && g.guns->kinds.count(kc->brain->gun)) weapon = g.guns->kinds[kc->brain->gun].name;
    bool head = false;
    if (g.guns) head = s.player ? g.guns->player_head : c && g.guns->head_last.count(c.get()) && g.guns->head_last[c.get()];
    const bool wall = g.guns && (s.player ? g.guns->player_wall : c && g.guns->wall_last.count(c.get()) && g.guns->wall_last[c.get()]);
    M.feed.insert(M.feed.begin(), {M.seats[by].name, s.name, weapon, M.seats[by].team, s.team, head, M.clock, wall});
    if (wall && M.seats[by].team != s.team) tell(g, "wallbang_kill", M.seats[by].player ? "YOU" : M.seats[by].name);
    M.feed.resize(std::min(M.feed.size(), (size_t)M.spec["kill_feed"].value("lines", 5)));
  }
  if (std::count_if(M.seats.begin(), M.seats.end(), [&](const Match::Seat& o) { return o.team == s.team && o.alive; }) == 1 && M.kind == "plant")
    tell(g, "last_alive", M.teams[s.team].name); // the announcer's last-alive call
  if (by < 0 || by >= (int)M.seats.size() || by == i) return;
  Match::Seat& k = M.seats[by];
  if (k.team == s.team) { k.team_kills++; tell(g, "team_kill", k.player ? "you" : k.name); return; }
  k.kills++;
  if (k.team != s.team) {
    const double points = M.num("score", "kill", 1);
    k.score += points;
    M.teams[k.team].points += points;
  }
  if (k.player) g.arena->stats["match_kills"] = k.kills;
  tell(g, "kill", k.player ? "you" : k.name);
}

void Match::tick(Game& g, float dt) {
  if (!g.arena) return;
  Arena& a = *g.arena;
  if (state == "lobby") {
    if (g.tac && g.tac->phase != "match") return; // tactical.h: the queue and the agent select come first
    if (!spec.contains("lobby") || !spec["lobby"].is_object()) return begin(g);
    if (!g.ui || g.ui->panels.empty()) open_lobby(g, *this);
    return;
  }
  if (state == "over") return;
  t += dt, banner -= dt, clock += dt;
  if (!sting.empty() && (sting_t -= dt) <= 0) tell(g, sting, std::to_string(round)), sting.clear();
  if (state == "round" && planted < 0 && !frozen()) { // the last seconds: a beep each (the record's rounds "low_time"; the device has its own tick)
    const double low = num("rounds", "low_time", 0), r = round_remaining();
    if (low > 0 && r > 0 && r <= low && (int)ceil(r) != (int)ceil(r + dt)) tell(g, "low_time", std::to_string((int)ceil(r)));
  }
  for (auto& s : seats) // a knocked-out player: the match brings it back (a respawn, the next round), not the arena
    if (s.player && !s.alive && a.life.dead) a.life._dead_t = std::max(a.life._dead_t, 0.5);
  if (state == "end") {
    if (t < num("rounds", "between", 4)) return;
    for (auto& tm : teams) { // "lead": the winner must be that many rounds ahead (12-12 plays on to 14-12)
      int next = 0;
      for (auto& o : teams) if (&o != &tm) next = std::max(next, o.rounds);
      if (tm.rounds >= num("rounds", "win", 2) && tm.rounds - next >= num("rounds", "lead", 1)) return finish(g, *this);
    }
    return start_round(g, *this);
  }
  // deaths: a seat's creature down, the player knocked out
  for (int i = 0; i < (int)seats.size(); i++) {
    Seat& s = seats[i];
    if (!s.alive) continue;
    if (s.player) {
      if (!a.life.dead) continue;
      int by = player_by >= 0 && player_by < (int)seats.size() && seats[player_by].team != s.team ? player_by : -2; // the last shot's seat, else the nearest foe within 6 m
      float best = by >= 0 ? 0 : 6;
      for (int j = 0; j < (int)seats.size(); j++)
        if (auto c = seats[j].mob.lock(); c && seats[j].team != s.team && c->mode != "dead" && flat(c->p, g.player.position) < best) best = flat(c->p, g.player.position), by = j;
      died(g, *this, i, nullptr, by);
      continue;
    }
    MobP c = s.mob.lock();
    if (!c || c->mode == "dead") died(g, *this, i, c, c ? c->by : -2);
  }
  for (auto& s : seats)
    if (s.player && !s.alive && a.life.dead) a.life._dead_t = std::max(a.life._dead_t, 0.5); // just knocked out
  // respawns: in waves, one by one, or none until the next round
  std::string mode = spec.value("respawn", json::object()).value("mode", "wave");
  bool wave = mode == "wave" && (wave_t -= dt) <= 0;
  if (wave) wave_t = num("respawn", "every", 8);
  for (int i = 0; i < (int)seats.size(); i++)
    if (!seats[i].alive && (wave || (mode == "instant" && (seats[i].wait -= dt) <= 0))) place(g, *this, i);
  if (uses_charge_item() && planted < 0) update_charge(g);
  if (frozen()) return;
  // objectives
  const json& o = spec.value("objective", json::object());
  float every = jnum(o, "every", 1), rate = jnum(o, "rate", 1);
  bool pay = (score_t += dt) >= every;
  if (pay) score_t -= every;
  if (kind == "zone" || kind == "capture") {
    for (auto& p : points) {
      int n, team = team_of_point(g, *this, p, n);
      if (kind == "zone") {
        if (pay && team >= 0) {
          teams[team].points += rate;
          for (auto& participant : seats)
            if (participant.team == team && at_point(g, participant, p)) participant.score += rate;
        }
        p.owner = team >= 0 ? team : -1;
        continue;
      }
      if (team >= 0 && team != p.owner) { // taking it: someone else's progress falls first
        float speed = n * dt / std::max(0.1f, jnum(o, "capture_s", 4));
        if (p.by != team) p.part -= speed, p.part <= 0 ? (void)(p.by = team, p.part = 0) : (void)0;
        else if ((p.part += speed) >= 1) {
          p.owner = team, p.part = 1;
          const double credit = num("score", "capture", 1);
          for (auto& participant : seats)
            if (participant.team == team && at_point(g, participant, p))
              ++participant.captures, participant.score += credit;
          tell(g, team == my ? "captured" : "point_lost", p.name);
          g.sfx(team == my ? "checkpoint" : "enemy_alert");
        }
      }
      if (pay && p.owner >= 0) teams[p.owner].points += rate;
    }
    if (kind == "capture" && o.value("all", false) && !points.empty() && points[0].owner >= 0 &&
        std::all_of(points.begin(), points.end(), [&](auto& p) { return p.owner == points[0].owner; }))
      return end_round(g, *this, points[0].owner, "EVERY POINT TAKEN");
  } else if (kind == "plant") {
    int att = std::clamp(o.value("attack", 0), 0, (int)teams.size() - 1), def = att == 0 ? 1 % (int)teams.size() : 0;
    const bool manual = spec.value("manual_charge", false) && !g.ai && !g.held("charge");
    bool any = false;
    for (int i = 0; i < (int)points.size(); i++) {
      if (planted >= 0 && i != planted) continue;
      int n = 0, team = team_of_point(g, *this, points[i], n);
      const bool helper = g.tac && g.tac->helper_on(g, i, planted < 0 ? att : def); // an ability works the device (tactical: Wingm4n)
      bool doing = helper || (planted < 0 ? team == att : team == def); // alone in it: the attack plants, the defence defuses
      if (helper) {
      } else if (doing && planted < 0 && uses_charge_item()) {
        doing = charge_carrier >= 0 && at_point(g, seats[charge_carrier], points[i]) &&
                (!manual || !seats[charge_carrier].player);
      } else if (doing && manual) doing = std::any_of(seats.begin(), seats.end(), [&](const Seat& seat) {
        return !seat.player && seat.team == team && at_point(g, seat, points[i]);
      });
      if (!doing) continue;
      any = true;
      if (plant_part <= 0 || (planted >= 0 && o.value("defuse_half", false) && plant_part == jnum(o, "defuse_s", 4) * defuse_mul * 0.5f))
        tell(g, planted < 0 ? "plant_start" : "defuse_start", points[i].name); // the bomb_plant / bomb_defuse cues
      if ((plant_part += dt) < (planted < 0 ? jnum(o, "plant_s", 3) : jnum(o, "defuse_s", 4) * defuse_mul)) break;
      plant_part = 0;
      if (planted >= 0)
        for (int s = 0; s < (int)seats.size() && defuser < 0; s++) if (seats[s].team == def && seats[s].alive && at_point(g, seats[s], points[i])) defuser = s;
      if (planted < 0) {
        planter = charge_carrier;
        if (planter < 0)
          for (int s = 0; s < (int)seats.size() && planter < 0; s++) if (seats[s].team == att && seats[s].alive && at_point(g, seats[s], points[i])) planter = s;
        charge_carrier = -1;
        planted = i, fuse = jnum(o, "fuse", 25);
        tell(g, att == my ? "planted" : "enemy_planted", points[i].name), g.sfx_at("lever", points[i].at);
        said = "CHARGE PLANTED AT " + points[i].name, banner = 2;
      } else {
        tell(g, def == my ? "defused" : "enemy_defused", points[i].name);
        return end_round(g, *this, def, reason(*this, "defused", "THE CHARGE IS DEFUSED"), "defuse");
      }
      break;
    }
    const float half = jnum(o, "defuse_s", 4) * defuse_mul * 0.5f; // a defuse past half stays at half when the defuser stops
    if (!any) plant_part = planted >= 0 && o.value("defuse_half", false) && plant_part >= half ? half : 0;
    if (planted >= 0 && (int)ceil(fuse) != (int)ceil(fuse - dt) && fuse > dt) {
      tell(g, "device_tick", std::to_string((int)ceil(fuse - dt))); // the bomb_tick cue, once a second
      if (!o.contains("beeps")) g.sfx_at("snd_danger_tick", points[planted].at);
    }
    if (planted >= 0 && o.contains("beeps") && (beep_t -= dt) <= 0) {
      double every = 1;
      for (auto& b : o["beeps"]) if (b.is_array() && b.size() == 2 && fuse <= b[0].get<double>()) every = b[1].get<double>();
      beep_t = every;
      tell(g, "device_beep", std::to_string(every));
      g.sfx_at("snd_danger_tick", points[planted].at);
    }
    if (planted >= 0 && (fuse -= dt) <= 0) {
      const json& b = o.value("blast", json::object());
      float r = jnum(b, "radius", 6), dmg = jnum(b, "damage", 40);
      glm::vec3 at = points[planted].at;
      tell(g, "exploded", points[planted].name), g.sfx_at("explosion", at);
      const float full = jnum(b, "full", r);
      const bool walls = b.value("walls", false);
      auto share = [&](glm::vec3 p) {
        const float d = glm::distance(p, at);
        if (d >= r || (walls && !a.clear(at + glm::vec3(0, 0.5f, 0), p + glm::vec3(0, 1.2f, 0)))) return 0.0f;
        return d <= full ? 1.0f : 1.0f - (d - full) / std::max(0.01f, r - full);
      };
      if (float k = share(g.player.position); k > 0) a.life.hurt((int)ceilf(dmg * k), at);
      for (auto& c : std::vector<MobP>(a.mobs.live))
        if (float k = c->mode != "dead" ? share(c->p) : 0.0f; k > 0) a.mobs.hurt(c, dmg * k, at);
      return end_round(g, *this, att, reason(*this, "exploded", "THE CHARGE WENT OFF"), "explode");
    }
  }
  // the round's end: a score reached, a team left standing, the clock out
  float to = num("score", "to", 0);
  for (int t = 0; t < (int)teams.size(); t++)
    if (to > 0 && teams[t].points >= to) return end_round(g, *this, t, "");
  if (mode == "none" && teams.size() > 1) {
    std::vector<int> up;
    for (int t = 0; t < (int)teams.size(); t++)
      if (std::any_of(seats.begin(), seats.end(), [&](auto& s) { return s.team == t && s.alive; })) up.push_back(t);
    if (up.empty()) return end_round(g, *this, -1, "");
    bool att_left = kind == "plant" && planted >= 0 && up.size() == 1 && up[0] == std::clamp(o.value("attack", 0), 0, (int)teams.size() - 1);
    if (up.size() == 1 && !(kind == "plant" && planted >= 0 && !att_left))
      return end_round(g, *this, up[0], kind == "plant" ? reason(*this, up[0] == std::clamp(o.value("attack", 0), 0, (int)teams.size() - 1) ? "elim_def" : "elim_att", "THE LAST ONES STANDING") : std::string("THE LAST ONES STANDING"), "elim");
  }
  float time = num("rounds", "time", 90);
  if (time > 0 && t >= time + num("rounds", "freeze", 2) && planted < 0) {
    if (kind == "plant") return end_round(g, *this, o.value("attack", 0) == 0 ? 1 % (int)teams.size() : 0, reason(*this, "time", "TIME: THE SITES HELD"), "time");
    int best = 0, ties = 0;
    for (int t = 1; t < (int)teams.size(); t++)
      if (teams[t].points > teams[best].points) best = t;
    for (auto& tm : teams) ties += tm.points == teams[best].points;
    end_round(g, *this, ties > 1 ? -1 : best, "TIME");
  }
}

// ---------- where a seat goes ----------
static glm::vec3 seat_pos(const Game& g, const Match::Seat& s) {
  if (s.player) return g.player.position;
  auto c = s.mob.lock();
  return c ? c->p : glm::vec3(INF);
}

void Match::reset_charge(Game& g) {
  const int attack = std::clamp((int)num("objective", "attack", 0), 0, (int)teams.size() - 1);
  const auto human = std::find_if(seats.begin(), seats.end(), [&](const Seat& s) { return s.player && s.team == attack && s.alive; });
  charge_reserved = human != seats.end();
  const glm::vec3 spawn = charge_reserved ? g.arena->home : spot(g, *this, attack, 0);
  charge_at = spawn;
  const glm::vec3 eye(0, 0.35f, 0);
  const glm::vec3 toward = points.empty() ? glm::vec3(0, 0, -1) : points.front().at - spawn;
  const float yaw = atan2f(-toward.x, -toward.z);
  for (int i = 0; i < 8; ++i) {
    glm::vec3 at = spawn + forward_at(yaw + i * TAU / 8) * 1.65f;
    const float floor = g.arena->floor_at(at + glm::vec3(0, 0.5f, 0));
    if (fabsf(floor - spawn.y) > 0.5f) continue;
    at.y = floor;
    if (g.arena->hits(at + eye, 0, 0) || !g.arena->clear(spawn + eye, at + eye)) continue;
    charge_at = at;
    break;
  }
  charge_ready = true;
  charge_carrier = -1;
  charge_drop_held = false;
  charge_wait_for_exit = charge_reserved && flat(spawn, charge_at) <= charge_reach;
}

int Match::charge_retriever(const Game& g) const {
  if (!uses_charge_item() || !charge_ready || charge_carrier >= 0 || charge_reserved || planted >= 0) return -1;
  const int attack = (int)num("objective", "attack", 0);
  float best = INF;
  int result = -1;
  for (int i = 0; i < (int)seats.size(); ++i) {
    const Seat& seat = seats[i];
    if (seat.player || !seat.alive || seat.team != attack) continue;
    const float distance = glm::distance(seat_pos(g, seat), charge_at);
    if (distance < best) best = distance, result = i;
  }
  return result;
}

void Match::update_charge(Game& g) {
  if (!charge_ready) reset_charge(g); // saves made before the Spike was an item get a ground pickup
  const int attack = (int)num("objective", "attack", 0);
  const bool drop = g.held("drop_charge"), dropped = drop && !charge_drop_held;
  charge_drop_held = drop;
  const glm::vec3 eye(0, 0.35f, 0);
  auto within_reach = [&](glm::vec3 at) {
    return flat(at, charge_at) <= charge_reach && fabsf(at.y - charge_at.y) < 1 &&
           g.arena->clear(at + eye, charge_at + eye);
  };
  for (int i = 0; i < (int)seats.size(); ++i) {
    const Seat& seat = seats[i];
    if (!seat.player || seat.team != attack) continue;
    if (!seat.alive) {
      charge_reserved = charge_wait_for_exit = false;
      break;
    }
    const glm::vec3 at = seat_pos(g, seat);
    if (charge_carrier == i && dropped) {
      const float floor = g.arena->floor_at(at + glm::vec3(0, 0.2f, 0));
      if (floor <= -1e8f) return;
      charge_at = {at.x, floor, at.z};
      charge_carrier = -1;
      charge_wait_for_exit = true;
      plant_part = 0;
      tell(g, "spike_dropped", "you");
      return;
    }
    if (charge_carrier >= 0) return;
    const bool near = within_reach(at);
    if (!near) charge_wait_for_exit = false;
    if (near && !charge_wait_for_exit) {
      charge_carrier = i;
      charge_reserved = false;
      g.sfx("pickup_coin");
      tell(g, "spike_picked_up", "you");
      return;
    }
    break;
  }
  if (!frozen()) {
    const int bot = charge_retriever(g);
    if (bot >= 0 && within_reach(seat_pos(g, seats[bot]))) {
      charge_carrier = bot;
      tell(g, "spike_picked_up", seats[bot].name);
    }
  }
}

// The place its team's objective wants this seat at (INF: no objective; hunt).
static glm::vec3 objective_for(const Match& M, int seat, glm::vec3 from) {
  if (M.points.empty() || M.kind.empty()) return glm::vec3(INF);
  int team = M.seats[seat].team;
  if (M.kind == "plant") {
    if (M.uses_charge_item() && M.charge_ready && M.planted < 0 && M.charge_carrier < 0 &&
        M.seats[seat].player && team == (int)M.num("objective", "attack", 0)) {
      if (!M.charge_wait_for_exit) return M.charge_at;
      // F2: it spawned beside the Spike, which is taken only after stepping away: a step out of reach first (it stood
      // on the Spike all round before, so the attack had no Spike to plant)
      glm::vec3 away(from.x - M.charge_at.x, 0, from.z - M.charge_at.z);
      away = glm::length(away) > 0.1f ? glm::normalize(away) : glm::vec3(1, 0, 0);
      return M.charge_at + away * (charge_reach + 0.8f);
    }
    return M.points[M.planted >= 0 ? M.planted : seat % M.points.size()].at;
  }
  const Match::Point* best = nullptr;
  for (auto& p : M.points) // the nearest not ours (zone: not ours alone), else the nearest
    if ((M.kind == "zone" || p.owner != team) && (!best || flat(p.at, from) < flat(best->at, from))) best = &p;
  if (!best)
    for (auto& p : M.points)
      if (!best || flat(p.at, from) < flat(best->at, from)) best = &p;
  return best->at;
}

glm::vec3 Match::aim(Game& g) const {
  if (state != "round") return glm::vec3(INF);
  if (frozen()) return g.player.position; // the count-in or buy phase: it waits where it stands (not pressed into the barrier)
  if (g.tac) if (glm::vec3 out = g.tac->escape(g); out.x < INF * 0.5f) return out; // tactical.h: out of a foe's fire, strike or wind-up first
  int i = (int)(std::find_if(seats.begin(), seats.end(), [](auto& s) { return s.player; }) - seats.begin());
  if (i >= (int)seats.size()) return glm::vec3(INF);
  glm::vec3 me = g.player.position, o = objective_for(*this, i, me);
  if (o.x < INF) return o;
  glm::vec3 best(INF);
  for (auto& s : seats)
    if (s.team != my && s.alive && seat_pos(g, s).x < INF && (best.x >= INF || flat(seat_pos(g, s), me) < flat(best, me))) best = seat_pos(g, s);
  return best;
}

int Match::seat_of(const Mob& c) const { return c.seat >= 0 && c.seat < (int)seats.size() ? c.seat : -1; }

// ---------- the creature hooks ----------
bool Match::think(Mobs& m, MobP& c, double dt) {
  if (c->seat < 0) return false;
  Game& g = m._g();
  if (!g.match || c->seat >= (int)g.match->seats.size()) return false;
  Match& M = *g.match;
  return M.brain(g, M, M.seats[c->seat], *c, dt);
}

bool Match::may_hurt(Mobs& m, Mob& c) {
  if (c.seat < 0) return true;
  Game& g = m._g();
  if (!g.match) return true;
  Match& M = *g.match;
  int from = m.hitter >= 0 && m.hitter < (int)M.seats.size() ? M.seats[m.hitter].team : M.my; // -1: the player (shortcut: or anything else)
  if (c.team == from && !M.spec.value("friendly_fire", false)) return false;
  if (g.tac && M.frozen()) return false; // tactical.h: nobody is hurt in the buy phase
  c.by = m.hitter;
  int who = m.hitter >= 0 ? m.hitter : (int)(std::find_if(M.seats.begin(), M.seats.end(), [](auto& x) { return x.player; }) - M.seats.begin());
  if (c.seat < (int)M.hurt_by.size() && who < (int)M.seats.size() && std::find(M.hurt_by[c.seat].begin(), M.hurt_by[c.seat].end(), who) == M.hurt_by[c.seat].end())
    M.hurt_by[c.seat].push_back(who);
  return true;
}

void Match::hit(Mobs& m, int seat, const MobP& foe, float dmg) {
  m.hitter = seat;
  m.hurt(foe, dmg, seat_pos(m._g(), seats[seat]));
  m.hitter = -1;
}

// The creature brain: the nearest foe within sense is fought (the player by the creature's own AI: its attacks,
// range and bolts; another seat's creature with a bite as a pet does), else its team's objective, else the nearest
// foe anywhere; a team-mate of the player with nothing to do keeps near the player.
Match::Brain Match::creature_brain = [](Game& g, Match& M, Seat& s, Mob& c, double dt) {
  Arena& a = *g.arena;
  float sense = M.num(nullptr, "sense", 14), best = 1e9f;
  int foe = -1;
  for (int j = 0; j < (int)M.seats.size(); j++) {
    const Seat& o = M.seats[j];
    glm::vec3 p = seat_pos(g, o);
    if (o.team == s.team || !o.alive || p.x >= INF || (o.player && a.life.dead)) continue;
    if (float d = flat(p, c.p); d < best) best = d, foe = j;
  }
  if (!M.frozen() && M.state == "round" && foe >= 0 && M.seats[foe].player && best < std::min(sense, Mobs::SENSE)) return false;
  c.cool -= dt, c.t -= dt;
  c.dir = c.face = glm::vec3(0), c.goal = glm::vec3(INF), c.mode = "wander";
  if (M.state != "round" || M.frozen()) return true; // the count-in, a round's end: every seat stands
  auto go = [&](glm::vec3 to, float near) {
    glm::vec3 d(to.x - c.p.x, 0, to.z - c.p.z);
    c.goal = to;
    if (glm::length(d) > near) c.dir = c.face = normalized(d);
  };
  int self = (int)(&s - M.seats.data());
  if (foe >= 0 && best < sense) {
    if (MobP f = M.seats[foe].mob.lock()) {
      go(f->p, 1.1f);
      c.mode = best < 2.0f ? "strike" : "wander";
      if (best - f->k()["r"].get<float>() < 1.4f && c.cool <= 0) c.cool = 1.0, M.hit(a.mobs, self, f, (float)((c.k().contains("damage") && c.k()["damage"].is_number() ? c.k()["damage"].get<double>() : 1.0) * c.fx.mul("damage")));
      return true;
    }
    return go(seat_pos(g, M.seats[foe]), 1.1f), true; // the player beyond the creature's own sense: walk to it
  }
  glm::vec3 o = objective_for(M, self, c.p);
  if (o.x < INF) {
    const float r = M.points.empty() ? 1 : M.points[0].radius * 0.5f;
    return go(o + forward_at(self * 2.4f) * r * 0.6f, 0.4f), true; // spread a little inside it
  }
  if (foe >= 0) return go(seat_pos(g, M.seats[foe]), 1.1f), true;
  if (s.team == M.my && flat(g.player.position, c.p) > 4) go(g.player.position, 4);
  return true;
};

// ---------- words ----------
std::string Match::goal() const {
  std::string r;
  for (auto& t : teams) r += (r.empty() ? "" : ", ") + t.name + " " + std::to_string(t.rounds);
  return "win the match as " + teams[my].name + ": first to " + std::to_string((int)num("rounds", "win", 2)) + " rounds (" + r + ")";
}

std::string Match::plan(const std::string& how) const {
  if (state == "lobby") return "in the lobby: start the match";
  if (state == "end" || state == "over") return "the round is over: " + said;
  std::string s = "round " + std::to_string(round) + ", " + clock_text(round_remaining()) + " left";
  for (auto& tm : teams) s += ", " + tm.name + " " + std::to_string((int)tm.points);
  const Seat* me = nullptr;
  for (auto& x : seats) if (x.player) me = &x;
  if (me && !me->alive) return s + "; knocked out: back at the next respawn";
  if (frozen()) return s + "; wait for the count-in";
  int att = spec.value("objective", json::object()).value("attack", 0);
  int i = me ? (int)(me - seats.data()) : 0;
  glm::vec3 o = me ? objective_for(*this, i, glm::vec3(0)) : glm::vec3(INF);
  std::string what;
  if (kind == "plant" && !points.empty()) {
    if (planted >= 0) what = (my == att ? "guard the charge at " : "defuse the charge at ") + points[planted].name;
    else if (my == att && uses_charge_item() && charge_carrier < 0) what = "pick up the Spike";
    else if (my == att && uses_charge_item() && charge_carrier != i) what = "escort the Spike carrier";
    else what = (my == att ? "plant the charge at " : "hold site ") + points[i % points.size()].name;
  }
  else if (o.x < INF)
    for (auto& p : points)
      if (p.at == o) what = (kind == "zone" ? "hold zone " : p.owner == my ? "keep point " : "take point ") + p.name;
  if (what.empty()) what = "hunt the other team";
  return s + "; " + what + (how.empty() ? "" : ": " + how);
}

// ---------- drawn ----------
double Match::round_remaining() const {
  return std::max(0.0, num("rounds", "time", 90) + (frozen() ? 0 : num("rounds", "freeze", 2) - t));
}

void Match::draw(const Game& g, uint8_t* px, int w, int h) const {
  if (state == "lobby") return;
  const bool tactical_hud = hud_ember_court(g) && teams.size() == 2;
  if (tactical_hud && (g.pause_on || (g.ui && !g.ui->panels.empty()))) return;
  if (tactical_hud && g.tac && (!(g.held("scores") && !g.ai) || g.tac->spec.contains("side_tags")) && g.tac->screens(g, px, w, h)) return; // screen_art: the HUD, round end and results pictures
  UiCanvas cv{g, px, w, h, glm::vec2(-1)};
  glm::vec4 white(1), gold(1, 0.85f, 0.35f, 1);
  std::string clk = state == "round" && Ui::native_timer(g, "match") ? clock_text(round_remaining()) : "";
  if (planted >= 0) clk = "CHARGE " + std::to_string((int)ceil(std::max(0.0, fuse)));
  const auto board = g.rec.find("scoreboard");
  const bool board_open = (board == g.rec.end() || *board != false) && ((g.held("scores") && !g.ai) || state == "end");
  // the top line: each team's points this round in its colour, the clock in the middle
  if (tactical_hud) {
    const float mid = floorf(w * 0.5f);
    Ui::text(cv, mid - 65, 7, teams[0].name + " " + std::to_string(teams[0].rounds), teams[0].colour, 8, 1, 48);
    Ui::text(cv, mid + 17, 7, std::to_string(teams[1].rounds) + " " + teams[1].name, teams[1].colour, 8, 1, 48);
    if (planted >= 0) {
      hud_ember_icon(px, w, h, "charge", mid - 12, 5, 10);
      Ui::text(cv, mid, 7, std::to_string((int)ceil(std::max(0.0, fuse))), gold, 8);
    } else {
      Ui::text(cv, mid - 15, 7, clk, white, 8, 1, 30);
    }
    Ui::text(cv, mid - 23, 18, "ROUND " + std::to_string(round), white, 7, 1, 46);
    for (int team = 0; team < 2; ++team) {
      const auto alive = std::count_if(seats.begin(), seats.end(), [&](const Seat& seat) { return seat.team == team && seat.alive; });
      Ui::text(cv, mid + (team == 0 ? -65.0f : 24.0f), 18, std::to_string(alive) + " ALIVE", teams[team].colour, 7, 1, 41);
    }
  } else {
    float tw = clk.empty() ? 0 : Ui::text_w(g, clk) + 12;
    for (auto& t : teams) tw += Ui::text_w(g, t.name + " " + std::to_string((int)t.points)) + 8;
    float x = floorf((w - tw) / 2);
    for (int i = 0; i < (int)teams.size(); i++) {
      if (!clk.empty() && i == (int)(teams.size() + 1) / 2) {
        x += Ui::text(cv, x, 3, clk, planted >= 0 ? glm::vec4(1, 0.3f, 0.2f, 1) : white) + 6;
      }
      x += Ui::text(cv, x, 3, teams[i].name + " " + std::to_string((int)teams[i].points), teams[i].colour) + 8;
    }
    std::string sub = "ROUND " + std::to_string(round) + "  (";
    for (size_t i = 0; i < teams.size(); i++) sub += (i ? "-" : "") + std::to_string(teams[i].rounds);
    sub += ")";
    Ui::text(cv, 0, 13, sub, white, 8, 1, (float)w);
  }
  if (kind == "zone" || kind == "capture") { // the points' letters in their owner's colour, a bar while one is taken
    float px0 = floorf((w - points.size() * 14.0f) / 2);
    for (size_t i = 0; i < points.size(); i++) {
      const Point& p = points[i];
      glm::vec4 c = p.owner >= 0 ? teams[p.owner].colour : glm::vec4(0.7f, 0.7f, 0.7f, 1);
      Ui::text(cv, px0 + i * 14 + 3, 23, p.name, c);
      if (p.part > 0 && p.part < 1 && p.by >= 0) Ui::bar(cv, px0 + i * 14, 32, 12, 2, (float)p.part, teams[p.by].colour);
    }
  }
  if (plant_part > 0) Ui::bar(cv, w / 2.0f - 30, h * 0.62f, 60, 4, (float)(plant_part / num("objective", planted < 0 ? "plant_s" : "defuse_s", planted < 0 ? 3 : 4)), gold, planted < 0 ? "PLANT" : "DEFUSE");
  const Seat* me = nullptr;
  for (auto& s : seats) if (s.player) me = &s;
  if (me && plant_part == 0 && state == "round" && !frozen() && kind == "plant" && spec.value("manual_charge", false)) {
    const int attack = spec["objective"].value("attack", 0);
    const bool can_plant = planted < 0 && me->team == attack && (!uses_charge_item() || charge_carrier == me - seats.data()) &&
        std::any_of(points.begin(), points.end(), [&](const Point& point) { return at_point(g, *me, point); });
    const bool can_defuse = planted >= 0 && me->team != attack && at_point(g, *me, points[planted]);
    if (can_plant || can_defuse)
      Ui::text(cv, 0, h * 0.62f, "HOLD " + g.key_name("charge") + (can_plant ? " TO PLANT" : " TO DEFUSE"), gold, 8, 1, (float)w);
  }
  if (me && !me->alive && state == "round") {
    std::string m = spec.value("respawn", json::object()).value("mode", "wave");
    Ui::text(cv, 0, h * 0.62f, m == "none" ? "OUT UNTIL THE NEXT ROUND" : "BACK IN " + std::to_string((int)ceil(m == "wave" ? wave_t : me->wait)), white, 8, 1, (float)w);
  }
  if (banner > 0 && !said.empty() && !(tactical_hud && board_open)) {
    const auto lines = split(said, "\n");
    float y = tactical_hud ? std::max(64.0f, floorf(h * 0.33f)) : floorf(h * 0.3f);
    for (size_t i = 0; i < lines.size(); i++) {
      int size = i ? 8 : tactical_hud ? 12 : 16;
      while (tactical_hud && size > 7 && hud_text_w(size, lines[i]) > w - 18) --size;
      hud_put_text(px, w, h, size, floorf((w - hud_text_w(size, lines[i])) / 2), y, gold, lines[i], 3);
      y += tactical_hud ? hud_text_h(size) + 4 : 18;
    }
  }
  if (spec.contains("kill_feed") && !board_open) { // the kill feed, top right: newest first, team colours, the weapon, a head-shot mark
    const float secs = spec["kill_feed"].value("secs", 5.0f);
    float y = 4;
    for (const Feed& f : feed) {
      if (clock - f.t > secs) continue;
      const std::string mid = " [" + to_upper(f.weapon) + (f.head ? " HS" : "") + "] ";
      const float tw = Ui::text_w(g, f.killer + mid + f.victim);
      float x = w - tw - 6;
      Ui::fill(cv, x - 2, y - 1, tw + 4, 9, glm::vec4(0, 0, 0, 0.45f));
      x += Ui::text(cv, x, y, f.killer, teams[f.killer_team].colour);
      x += Ui::text(cv, x, y, mid, f.head ? gold : white);
      Ui::text(cv, x, y, f.victim, teams[f.victim_team].colour);
      y += 10;
    }
  }
  if (g.tac) g.tac->draw(g, px, w, h); // the kit, ultimate, shield, coins, the buy phase
  if (!board_open) return;
  const std::string extra = board != g.rec.end() && board->is_object() ? board->value("extra", "") : "";
  const bool credits = extra == "credits" && g.tac;
  const bool score = extra == "score", captures = extra == "captures";
  const bool extra_column = credits || score || captures;
  const float bw = std::min(extra_column ? 204.0f : 150.0f, w - 8.0f);
  if (bw < 96) return;
  const float bh = 14 + 9.0f * seats.size() + 4 * teams.size();
  const float bx = floorf((w - bw) / 2);
  const float board_top = floorf(tactical_hud ? (h - bh) * 0.5f : h * 0.42f);
  const float by = std::clamp(board_top, 0.0f, std::max(0.0f, h - bh - 4));
  const bool assists = board != g.rec.end() && board->is_object() && board->value("assists", false);
  const float death_x = bx + bw - (extra_column ? 84 : 30) - (assists ? 22 : 0), kill_x = death_x - 28, assist_x = death_x + 22, extra_x = bx + bw - 55;
  Ui::panel(cv, bx, by, bw, bh);
  Ui::text(cv, kill_x, by + 3, "K", gold), Ui::text(cv, death_x, by + 3, "D", gold);
  if (assists) Ui::text(cv, assist_x, by + 3, "A", gold);
  if (extra_column) Ui::text(cv, extra_x, by + 3, credits ? "CREDITS" : score ? "SCORE" : "CAPTURE", gold);
  float y = by + 13;
  for (int t = 0; t < (int)teams.size(); t++, y += 4)
    for (size_t i = 0; i < seats.size(); i++) {
      const auto& s = seats[i];
      if (s.team != t) continue;
      Ui::text(cv, bx + 5, y, s.name + (s.alive ? "" : " X"), teams[t].colour);
      Ui::text(cv, kill_x, y, std::to_string(s.kills)), Ui::text(cv, death_x, y, std::to_string(s.deaths));
      if (assists) Ui::text(cv, assist_x, y, std::to_string(s.assists));
      if (score) Ui::text(cv, extra_x, y, Ui::num(s.score));
      if (captures) Ui::text(cv, extra_x, y, std::to_string(s.captures));
      if (credits && i < g.tac->money.size()) Ui::text(cv, extra_x, y, Ui::num(g.tac->money[i]));
      y += 9;
    }
}

void Match::render(const Game& g) const {
  if (g.tac) g.tac->render(g); // barriers, orbs
  if (!g.arena || state == "lobby") return;
  Material m;
  m.tex = g.arena->white, m.unsnapped = true;
  Mesh box = godot_mesh(false, 0);
  const std::string marks = spec.value("team_marks", "all"); // "all": a cube over every seat; "allies": a small diamond over team mates only; "none"
  for (auto& s : seats) // a team mark over each seat's creature
    if (auto c = s.mob.lock(); c && c->mode != "dead" && marks != "none" && (marks != "allies" || (s.team == my && flat(c->p, g.player.position) > 6))) { // allies: not over a mate beside you (it fills the sky)
      m.tint = glm::vec3(teams[s.team].colour);
      const glm::mat4 over = glm::translate(glm::mat4(1), c->at + glm::vec3(0, c->k()["h"].get<float>() + 0.35f, 0));
      if (marks == "allies") ps1_draw(box, m, glm::scale(glm::rotate(glm::rotate(over, 0.785398f, glm::vec3(1, 0, 0)), 0.785398f, glm::vec3(0, 0, 1)), glm::vec3(0.08f))); // a diamond from every side
      else ps1_draw(box, m, glm::scale(over, glm::vec3(0.22f)));
    }
  for (int i = 0; i < (int)points.size(); i++) { // a ring of posts round each point: grey, its owner's colour, orange sites
    const Point& p = points[i];
    m.tint = kind == "plant" ? glm::vec3(1, 0.55f, 0.15f) : p.owner >= 0 ? glm::vec3(teams[p.owner].colour) : glm::vec3(0.75f);
    for (int k = 0; k < 12; k++)
      ps1_draw(box, m, glm::scale(glm::translate(glm::mat4(1), p.at + forward_at(k * TAU / 12) * p.radius + glm::vec3(0, 0.3f, 0)), glm::vec3(0.12f, 0.6f, 0.12f)));
  }
  const std::string device_glb = spec.value("objective", json::object()).value("device_glb", ""); // the device's own model (objective "device_glb")
  const Model* device = device_glb.empty() ? nullptr : load_glb(device_glb, json::object());
  if (device && device->nodes.empty()) device = nullptr;
  if (device && uses_charge_item() && charge_ready && planted < 0 && charge_carrier < 0 && state == "round")
    model_draw(*device, glm::translate(glm::mat4(1), charge_at));
  else if (uses_charge_item() && charge_ready && planted < 0 && charge_carrier < 0 && state == "round") {
    m.tint = glm::vec3(0.25f, 0.28f, 0.31f);
    ps1_draw(box, m, glm::scale(glm::translate(glm::mat4(1), charge_at + glm::vec3(0, 0.16f, 0)), glm::vec3(0.46f, 0.32f, 0.34f)));
    m.tint = glm::vec3(1, 0.67f, 0.18f);
    ps1_draw(box, m, glm::scale(glm::translate(glm::mat4(1), charge_at + glm::vec3(0, 0.32f, 0)), glm::vec3(0.32f, 0.04f, 0.12f)));
  }
  if (planted >= 0 && device) model_draw(*device, glm::translate(glm::mat4(1), points[planted].at));
  if (planted >= 0 && fmod(fuse, 1.0) > 0.3 && !device) { // the charge, blinking
    m.tint = glm::vec3(0.95f, 0.15f, 0.1f);
    ps1_draw(box, m, glm::scale(glm::translate(glm::mat4(1), points[planted].at + glm::vec3(0, 0.2f, 0)), glm::vec3(0.4f)));
  }
}

// ---------- a live rebuild keeps the moment ----------
json Match::save(const Game& g) const {
  json st = json::array(), tm = json::array(), pt = json::array();
  const auto& all = g.arena->mobs.live;
  for (auto& x : seats) {
    auto it = std::find(all.begin(), all.end(), x.mob.lock());
    st.push_back({x.alive, x.kills, x.deaths, x.wait, it == all.end() ? -1 : (int)(it - all.begin()), x.team, x.score, x.captures});
  }
  for (auto& x : teams) tm.push_back({x.rounds, x.points, x.size});
  for (auto& x : points) pt.push_back({x.owner, x.by, x.part});
  json saved = {{"state", state}, {"n", {round, won_by, planted}}, {"t", {t, clock, wave_t, score_t, banner, plant_part, fuse}}, {"said", said},
          {"seats", st}, {"teams", tm}, {"points", pt}, {"rounds", spec.value("rounds", json::object())}, {"name_seed", spec.value("name_seed", (uint64_t)0)}};
  if (uses_charge_item() && charge_ready)
    saved["charge_item"] = {{"at", {charge_at.x, charge_at.y, charge_at.z}}, {"carrier", charge_carrier},
                            {"reserved", charge_reserved}, {"wait_for_exit", charge_wait_for_exit}};
  return saved;
}

void Match::load(Game& g, const json& j) {
  state = j["state"], said = j["said"], spec["rounds"] = j["rounds"];
  round = j["n"][0], won_by = j["n"][1], planted = j["n"][2];
  t = j["t"][0], clock = j["t"][1], wave_t = j["t"][2], score_t = j["t"][3], banner = j["t"][4], plant_part = j["t"][5], fuse = j["t"][6];
  for (size_t i = 0; i < teams.size() && i < j["teams"].size(); i++) teams[i].rounds = j["teams"][i][0], teams[i].points = j["teams"][i][1], teams[i].size = j["teams"][i][2];
  if (j.value("name_seed", (uint64_t)0) != 0) spec["name_seed"] = j["name_seed"];
  make_seats(*this);
  for (size_t i = 0; i < points.size() && i < j["points"].size(); i++) points[i].owner = j["points"][i][0], points[i].by = j["points"][i][1], points[i].part = j["points"][i][2];
  auto& all = g.arena->mobs.live;
  for (size_t i = 0; i < seats.size() && i < j["seats"].size(); i++) {
    const json& x = j["seats"][i];
    Seat& s = seats[i];
    s.alive = x[0], s.kills = x[1], s.deaths = x[2], s.wait = x[3];
    if (x.size() >= 8) s.score = x[6], s.captures = x[7];
    int k = x[4];
    if (k >= 0 && k < (int)all.size()) all[k]->team = s.team, all[k]->seat = (int)i, s.mob = all[k]; // the arena's own load made them again
  }
  charge_ready = uses_charge_item() && j.contains("charge_item");
  charge_carrier = -1;
  charge_reserved = charge_drop_held = charge_wait_for_exit = false;
  if (charge_ready) {
    const json& item = j["charge_item"];
    charge_at = v3(item.at("at"));
    charge_carrier = std::clamp(item.value("carrier", -1), -1, (int)seats.size() - 1);
    charge_reserved = item.value("reserved", false);
    charge_wait_for_exit = item.value("wait_for_exit", false);
    charge_drop_held = g.held("drop_charge");
  }
}
