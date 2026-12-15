// --sim checks for shooter_bot_brain (bots.h): old records unchanged; walls and the front arc block sight; reaction
// time and a settling aim by skill; a bot's shot hurts another team's creature and passes its own; bursts, the
// magazine and reloads; backing off to health; a gun pickup when dry; memory, a hunt to the last place seen and a
// squad call-out; two bot teams fight until one wins (with the cost per bot per step); the auto-player on a team wins
// the match and says so. Time injected (60 steps a second), no real waiting. --sim bots_pic <dir> saves the picture.
#include "bots.h"
#include "achievements.h"
#include "combat.h"
#include "game.h"
#include "gdmath.h"
#include "guns.h"
#include "library.h"
#include "ps1.h"
#include <chrono>
#include <filesystem>
#include <stb_image_write.h>
using nlohmann::json;
using namespace gd;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
void sim_achievements(Game& g, json& earned, const double& t);
void tv_frame(Game& g, const Target& target, std::vector<uint8_t>& px); // sim_box.cpp

static uint8_t g_keys[512];
static const json NO_TEAMS = {{"teams", {{{"name", "RED"}, {"n", 0}}, {{"name", "BLUE"}, {"n", 0}}}}};

// The demo record: a fixed level (a 60 m floor, a wall 1 m thick and 2 m high at x 5.5..6.5, z -4..4).
static json demo(const json& tmpl, const json& bots) {
  json r = {{"title", "BOTS CHECK"}, {"prompt", "bots check"}, {"genre", "Walking sim"}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]}, {"start", {20, 0.1, 0}}, {"goal", {20, 0, 28}},
            {"items", {{{"p", {0, -0.25, 0}}, {"s", {60, 0.5, 60}}, {"c", "#556655"}}, {{"p", {6, 1, 0}}, {"s", {1, 2, 8}}, {"c", "#888888"}}}},
            {"combat", {{"health", 20}}}, {"guns", {{"carry", {"repeater"}}, {"ammo", {{"heavy", 300}}}}}};
  if (!bots.is_null()) r["bots"] = bots;
  return r;
}

struct BotsRun { GodotRng rng{5}; Game g; };
static std::unique_ptr<BotsRun> play(const json& rec, bool ai = false) {
  auto r = std::make_unique<BotsRun>();
  Game& g = r->g;
  quiet(g, r->rng);
  g.ready();
  g.ai = ai;
  memset(g_keys, 0, sizeof g_keys);
  g.keys = g_keys;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, 1.0f / 60);
  if (!ai) g.menu_choose(0);
  return r;
}
static void ticks(Game& g, float s) { for (int i = 0, n = (int)lroundf(s * 60); i < n; i++) step(g, 1.0f / 60); }

// a bot put by hand: team, skill, gun, health, facing yaw (radians, 0 = +z); it has no goal of its own
static MobP bot(Game& g, const char* kind, glm::vec3 at, int team, const char* skill, const char* gun, float hp, float yaw) {
  Mobs& m = g.arena->mobs;
  MobP c = m.spawn(kind, at);
  c->hp = hp;
  m.bots->attach(m, *c, team, skill, gun);
  c->brain->goal = glm::vec3(INFF), c->brain->yaw = yaw;
  return c;
}
static void pin(std::initializer_list<std::pair<MobP, glm::vec3>> list) { for (auto& [c, at] : list) c->p = c->at = at, c->v = glm::vec3(0); }

static void sight(const json& tmpl) {
  { // old records: no "bots", no bots; with it, each team put out with a brain, a team and a loaded gun
    auto o = play(demo(tmpl, json()));
    json b = {{"teams", {{{"name", "RED"}, {"kind", "zombie"}, {"n", 3}, {"at", {0, 0.1, -14}}}, {{"name", "BLUE"}, {"kind", "skeleton_warrior"}, {"n", 2}, {"at", {0, 0.1, 14}}}}}};
    auto r = play(demo(tmpl, b));
    step(r->g, 1.0f / 60);
    Mobs& m = r->g.arena->mobs;
    int red = 0, blue = 0, loaded = 0;
    for (auto& c : m.live) red += c->brain && c->team == 0, blue += c->brain && c->team == 1, loaded += c->brain && c->brain->mag == 30 && c->brain->reserve == 90;
    check(!o->g.arena->mobs.bots && o->g.arena->mobs.live.empty() && m.bots && red == 3 && blue == 2 && loaded == 5 && m.bots->teams[0].goal.z == 14,
          fmt("bots: no \"bots\", no bots (old records unchanged); with it RED %d and BLUE %d bots, %d with a loaded repeater and 3 spare magazines, RED heads for BLUE's start", red, blue, loaded));
  }
  { // a wall between: never seen in 2 s; behind it (outside the front arc): never; in the open at the side: seen, and the
    // first shot after the skill's reaction time
    auto r = play(demo(tmpl, NO_TEAMS));
    Game& g = r->g;
    MobP a = bot(g, "zombie", {2, 0.1f, 0}, 0, "hard", "repeater", 1000, (float)(PI / 2)); // faces +x, the wall
    MobP walled = bot(g, "zombie", {10, 0.1f, 0}, 1, "hard", "repeater", 1000, -(float)(PI / 2));
    MobP behind = bot(g, "zombie", {-10, 0.1f, 0}, 1, "hard", "repeater", 1000, (float)(PI / 2));
    walled->brain->gun = behind->brain->gun = "none"; // they never fire: only a's eyes are tested
    int seen = 0;
    for (int f = 0; f < 120; f++) {
      pin({{a, {2, 0.1f, 0}}, {walled, {10, 0.1f, 0}}, {behind, {-10, 0.1f, 0}}}), a->brain->yaw = (float)(PI / 2), step(g, 1.0f / 60);
      for (auto& s : a->brain->seen) seen += s.now;
    }
    int shots_before = a->brain->shots;
    behind->hp = 0, behind->mode = "dead";
    pin({{walled, {2, 0.1f, 12}}}); // in the open, 90 degrees off its nose (inside the 220 degree arc)
    double first = -1;
    for (int f = 0; f < 120 && first < 0; f++) {
      pin({{a, {2, 0.1f, 0}}, {walled, {2, 0.1f, 12}}}), step(g, 1.0f / 60);
      if (a->brain->shots > 0) first = (f + 1) / 60.0;
    }
    check(seen == 0 && shots_before == 0 && first >= 0.25 && first < 0.25 + 0.6,
          fmt("bots: a foe behind a wall and one behind its back are not seen in 2 s (%d sightings, %d shots); one in the open at its side is shot %.2f s later (hard: 0.25 s reaction + the turn)", seen, shots_before, first));
  }
}

// reaction and aim by skill: a still target 15 m ahead; easy fires later and wider than hard, and both settle
static void skill(const json& tmpl) {
  struct Out { double first = -1; float early = 0, late = 0; int ne = 0, nl = 0; };
  auto run = [&](const char* sk) {
    auto r = play(demo(tmpl, NO_TEAMS));
    Game& g = r->g;
    MobP a = bot(g, "zombie", {-10, 0.1f, -8}, 0, sk, "repeater", 1000, 0);
    MobP t = bot(g, "zombie", {-10, 0.1f, 7}, 1, sk, "repeater", 1000, (float)PI);
    t->brain->gun = "none"; // the target never fires back
    Out o;
    int last = 0;
    for (int f = 0; f < 60 * 8; f++) {
      pin({{a, {-10, 0.1f, -8}}, {t, {-10, 0.1f, 7}}}), t->brain->yaw = (float)PI, t->brain->seen.clear(), step(g, 1.0f / 60);
      Brain& b = *a->brain;
      if (b.shots > last) {
        if (o.first < 0) o.first = f / 60.0;
        double since = f / 60.0 - o.first;
        if (since < 1.0) o.early += b.shot_err, o.ne++;
        else if (since > 4.0) o.late += b.shot_err, o.nl++;
        last = b.shots;
      }
    }
    if (o.ne) o.early /= o.ne;
    if (o.nl) o.late /= o.nl;
    return o;
  };
  Out e = run("easy"), h = run("hard");
  check(e.first > h.first + 0.4 && e.ne && h.ne && e.nl && h.nl && e.early > 2 * h.early && e.late < e.early && h.late < h.early,
        fmt("bots: skill: easy first fires at %.2f s, hard at %.2f s; aim error in the first second easy %.1f vs hard %.1f degrees, settling to %.1f and %.1f after 4 s", e.first, h.first, e.early, h.early, e.late, h.late));
}

// a bot's shot hurts another team's creature, passes its own team-mate in the line, and hits the player on the other team
static void teams(const json& tmpl) {
  json b = NO_TEAMS;
  b["player_team"] = 1;
  auto r = play(demo(tmpl, b));
  Game& g = r->g;
  Arena& ar = *g.arena;
  MobP a = bot(g, "zombie", {-10, 0.1f, -8}, 0, "top", "repeater", 1000, 0);
  MobP mate = bot(g, "zombie", {-10, 0.1f, -2}, 0, "top", "repeater", 1000, 0);
  MobP foe = bot(g, "zombie", {-10, 0.1f, 6}, 1, "top", "repeater", 1000, (float)PI);
  mate->brain->gun = foe->brain->gun = "none";
  for (int f = 0; f < 180; f++) {
    pin({{a, {-10, 0.1f, -8}}, {mate, {-10, 0.1f, -2}}, {foe, {-10, 0.1f, 6}}}), mate->brain->seen.clear(), foe->brain->seen.clear();
    mate->brain->yaw = 0, foe->brain->yaw = (float)PI;
    step(g, 1.0f / 60);
  }
  double foe_lost = 1000 - foe->hp, mate_lost = 1000 - mate->hp;
  foe->hp = 0, foe->mode = "dead";
  g.player.position = {-10, 0.1f, 10}; // the player (team BLUE) behind where the foe stood
  int hp0 = ar.life.hp;
  for (int f = 0; f < 120; f++) pin({{a, {-10, 0.1f, -8}}, {mate, {-10, 0.1f, -2}}}), mate->brain->seen.clear(), mate->brain->yaw = 0, g.player.position = {-10, 0.1f, 10}, step(g, 1.0f / 60);
  check(foe_lost > 10 && mate_lost == 0 && ar.life.hp < hp0 && !ar.stats.contains("hits"),
        fmt("bots: a bot's shots hurt the other team's creature (%.0f lost) and pass its own team-mate in the line (%.0f lost); then they hurt the player on the other team (%d to %d health); none counts as the player's hits", foe_lost, mate_lost, hp0, ar.life.hp));
}

// bursts of 3-5 with pauses, the magazine spent, a reload of the gun's time, from the spare rounds
static void bursts(const json& tmpl) {
  auto r = play(demo(tmpl, NO_TEAMS));
  Game& g = r->g;
  MobP a = bot(g, "zombie", {-10, 0.1f, -8}, 0, "hard", "sidearm", 1000, 0);
  MobP t = bot(g, "zombie", {-10, 0.1f, 7}, 1, "hard", "sidearm", 1000, (float)PI);
  t->brain->gun = "none";
  std::vector<double> at;
  int last = 0, mag_after12 = -1, reserve0 = a->brain->reserve;
  for (int f = 0; f < 60 * 8; f++) {
    pin({{a, {-10, 0.1f, -8}}, {t, {-10, 0.1f, 7}}}), t->brain->yaw = (float)PI, t->brain->seen.clear(), step(g, 1.0f / 60);
    if (a->brain->shots > last) at.push_back(f / 60.0), last = a->brain->shots;
    if ((int)at.size() == 12 && mag_after12 < 0) mag_after12 = a->brain->mag;
  }
  std::vector<int> sizes(1, 1);
  double reload_gap = 0;
  for (size_t i = 1; i < at.size(); i++) {
    double gap = at[i] - at[i - 1];
    if (i == 12) reload_gap = gap;
    if (gap > 0.3) sizes.push_back(1);
    else sizes.back()++;
  }
  bool ok = sizes.size() >= 4 && mag_after12 == 0 && reload_gap >= 1.2 && a->brain->reserve == reserve0 - 12;
  std::string list;
  for (size_t i = 0, upto = 0; i < sizes.size(); i++) {
    bool cut = upto < 12 && upto + sizes[i] >= 12; // the burst the empty magazine cut (it holds the 12th shot) may be short
    upto += sizes[i];
    if (i < sizes.size() - 1 && !cut && (sizes[i] < 3 || sizes[i] > 5)) ok = false;
    list += (i ? " " : "") + std::to_string(sizes[i]);
  }
  check(ok, fmt("bots: the hard sidearm fires bursts of 3-5 (%s) with pauses; the 12-round magazine runs dry (%d left) and the reload takes %.2f s (1.2), %d spare rounds left of %d",
                list.c_str(), mag_after12, reload_gap, a->brain->reserve, reserve0));
}

static void magazine_rule(const json& tmpl) {
  json rec = demo(tmpl, NO_TEAMS);
  for (int mode : {0, 1, 2}) {
    const bool magazines = mode != 1, unlimited = mode == 2;
    rec["ammo_clip_reload"] = magazines ? json{{"kinds", {{"sidearm", {{"capacity", 2}, {"seconds", 0.5}}}}}} : json(false);
    rec["ammo_unlimited"] = unlimited ? json{{"kinds", {"sidearm"}}} : json(false);
    auto r = play(rec);
    Game& g = r->g;
    const glm::vec3 at(-10, 0.1f, -8), target(-10, 0.1f, 7);
    MobP a = bot(g, "zombie", at, 0, "hard", "sidearm", 1000, 0);
    MobP t = bot(g, "zombie", target, 1, "hard", "none", 1000, (float)PI);
    auto& brain = *a->brain;
    brain.reserve = unlimited ? 0 : 3;
    bool initial = brain.mag == (magazines ? 2 : 0);
    double started = 0;
    for (int i = 0; i < 60 * 6; i++) {
      pin({{a, at}, {t, target}});
      step(g, 1.0f / 60);
      started = std::max(started, brain.reload_t);
    }
    bool shots = unlimited ? brain.shots > 5 : brain.mag == 0 && brain.shots == (magazines ? 5 : 3);
    check(initial && brain.reserve == 0 && shots && (magazines ? fabs(started - 0.5) < 0.001 : started == 0),
          fmt("bots: %s (%d shots, %.2f s reload, %d carried rounds left)",
              unlimited ? "an unlimited reserve still uses timed magazine reloads" :
              magazines ? "the shared two-round magazine refills from reserve" : "the same enemy shoots directly from reserve",
              brain.shots, started, brain.reserve));
  }
}

// hurt: to the health pickup (taken, gone for its time); dry: to a gun lying about (taken, loaded)
static void pickups(const json& tmpl) {
  json b = NO_TEAMS;
  b["health"] = {{{"at", {-10, 0.1, 8}}, {"hp", 8}, {"every", 15}}};
  json rec = demo(tmpl, b);
  rec["guns"]["pickups"] = {{{"gun", "scatter"}, {"at", {-20, 0.1, -6}}}};
  auto r = play(rec);
  Game& g = r->g;
  MobP hurt = bot(g, "zombie", {-10, 0.1f, 0}, 0, "normal", "repeater", 3, 0);
  hurt->brain->max_hp = 16;
  MobP dry = bot(g, "zombie", {-20, 0.1f, 4}, 0, "normal", "repeater", 16, 0);
  dry->brain->mag = dry->brain->reserve = 0;
  std::string said_hurt, said_dry;
  for (int f = 0; f < 60 * 10; f++) {
    step(g, 1.0f / 60);
    if (said_hurt.empty()) said_hurt = hurt->brain->doing;
    if (said_dry.empty()) said_dry = dry->brain->doing;
  }
  Bots& B = *g.arena->mobs.bots;
  check(hurt->hp == 11 && B.heals[0].t > 0 && said_hurt == "hurt: to the health" && dry->brain->gun == "scatter" && dry->brain->mag == 6 && g.guns->pickups.empty() && said_dry == "no rounds: to the pickup",
        fmt("bots: hurt (3/16) it walks to the health (\"%s\") and has %.0f; dry it walks to the scatter lying 10 m off (\"%s\") and holds a %s with %d rounds", said_hurt.c_str(), hurt->hp, said_dry.c_str(), dry->brain->gun.c_str(), dry->brain->mag));
}

// memory: a foe that slips behind the wall is hunted where it was; a team-mate that never saw it is told by call-out
static void memory(const json& tmpl) {
  auto r = play(demo(tmpl, NO_TEAMS));
  Game& g = r->g;
  MobP a = bot(g, "zombie", {2, 0.1f, 0}, 0, "hard", "repeater", 1000, 0);
  MobP mate = bot(g, "zombie", {-14, 0.1f, 0}, 0, "hard", "repeater", 1000, -(float)(PI / 2)); // faces -x: the foe is at its back
  MobP foe = bot(g, "zombie", {2, 0.1f, 12}, 1, "hard", "repeater", 1000, (float)PI);
  foe->brain->gun = "none";
  bool told = false;
  for (int f = 0; f < 30; f++) {
    pin({{a, {2, 0.1f, 0}}, {mate, {-14, 0.1f, 0}}, {foe, {2, 0.1f, 12}}}), mate->brain->yaw = -(float)(PI / 2), foe->brain->seen.clear(), step(g, 1.0f / 60);
    for (auto& s : mate->brain->seen) told |= s.who.lock() == foe && !s.now;
  }
  pin({{foe, {10, 0.1f, 0}}}); // behind the wall now
  std::string said;
  glm::vec3 start = a->p;
  for (int f = 0; f < 90; f++) pin({{foe, {10, 0.1f, 0}}, {mate, {-14, 0.1f, 0}}}), foe->brain->seen.clear(), step(g, 1.0f / 60), said = said.empty() || said == "strafe and fire" ? a->brain->doing : said;
  float walked = glm::distance(start, a->p), toward = glm::dot(a->p - start, glm::normalize(glm::vec3(0, 0, 12)));
  check(told && said == "hunt where it was" && walked > 1.5f && toward > 1.0f,
        fmt("bots: a team-mate 16 m off with the foe at its back is told where it is (%s); the foe slips behind the wall and the bot walks %.1f m towards where it was (\"%s\")", told ? "yes" : "no", walked, said.c_str()));
}

// two bot teams fight until one stands; the cost of the brains per bot per step
static void match(const json& tmpl) {
  json b = {{"teams", {{{"name", "RED"}, {"kind", "zombie"}, {"n", 3}, {"at", {-8, 0.1, -12}}, {"skill", "normal"}, {"health", 40}},
                       {{"name", "BLUE"}, {"kind", "skeleton_warrior"}, {"n", 3}, {"at", {-8, 0.1, 12}}, {"skill", "easy"}, {"health", 40}}}},
            {"health", {{{"at", {-14, 0.1, 0}}}}}};
  double think_us = 0, think_worst = 0;
  // ms: the mean step after the first (which puts the teams out), worst: the slowest of those
  auto timed = [&](const json& bots, int most, double& ms, double& worst, int& steps, std::string& won, std::vector<std::string>& events) {
    json rec = demo(tmpl, bots);
    auto r = play(rec);
    Game& g = r->g;
    auto inner = g.happened.sink;
    g.happened = [&events, inner](const std::string& e, const std::string& w) { if (inner) inner(e, w); if (e == "team_won") events.push_back(w); };
    ms = worst = 0, steps = 0;
    for (; steps < most && events.empty(); steps++) {
      auto t0 = std::chrono::steady_clock::now();
      step(g, 1.0f / 60);
      double one = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
      if (steps > 0) ms += one, worst = std::max(worst, one);
    }
    ms /= std::max(1, steps - 1);
    Bots& B = *g.arena->mobs.bots;
    won = B.plan(g.arena->mobs);    if (B.thinks) think_us = B.spent / B.thinks, think_worst = B.worst;
  };
  double ms = 0, base_ms = 0, worst = 0, base_worst = 0;
  int steps = 0, base_steps = 0;
  std::string won, base_won;
  std::vector<std::string> ev, base_ev;
  timed(b, 60 * 150, ms, worst, steps, won, ev);
  json none = b;
  none["teams"][0]["n"] = none["teams"][1]["n"] = 0;
  timed(none, 600, base_ms, base_worst, base_steps, base_won, base_ev); // the same level with no bots: what a step costs without them
  double per = (ms - base_ms) / 6 * 1000;
  check(ev.size() == 1 && ev[0] == "RED" && steps < 60 * 150,
        fmt("bots: three normal RED bots and three easy BLUE bots fight; %s won after %.1f s (%s); a brain's step costs %.0f us (worst step of all six %.0f us); with their shots and paths about %.0f us a bot a step (a step %.3f ms, worst %.2f ms; %.3f ms without bots)",
            ev.empty() ? "nobody" : ev[0].c_str(), steps / 60.0, won.c_str(), think_us, think_worst, per, ms, worst, base_ms));
}

// the auto-player on team BLUE with two BLUE bots against three RED bots: shoots the other team, earns the win
static void auto_player(const json& tmpl) {
  json b = {{"player_team", 1},
            {"teams", {{{"name", "RED"}, {"kind", "zombie"}, {"n", 3}, {"at", {12, 0.1, -16}}, {"skill", "easy"}, {"health", 10}},
                       {{"name", "BLUE"}, {"kind", "skeleton_warrior"}, {"n", 2}, {"at", {20, 0.1, 3}}, {"skill", "normal"}}}}};
  json rec = demo(tmpl, b);
  rec["prompt"] = "bots auto-player";
  rec["achievements"] = {{{"id", "team_win"}, {"name", "Team Win"}, {"at", "/ev/team_won/BLUE"}, {"n", 1}, {"plan", "win the team match"}}};
  auto r = play(rec, true);
  Game& g = r->g;
  json earned = json::array();
  double now = 0;
  sim_achievements(g, earned, now);
  std::string said;
  int f = 0;
  for (; f < 60 * 150 && earned.empty(); f++) {
    step(g, 1.0f / 60), now = f / 60.0;
    std::string p = g.plan();
    if (said.empty() && g.state == "play" && p.find("Team Win") != std::string::npos && p.find("shoot the") != std::string::npos) said = p;
  }
  std::filesystem::remove(user_file("achievements.json"));
  int shots = g.arena->stats.contains("shots") ? g.arena->stats["shots"].get<int>() : 0;
  check(earned.size() == 1 && said.find("team match: RED") != std::string::npos && shots > 0,
        fmt("bots: the auto-player on BLUE with two BLUE bots earns Team Win at %.0f s (%d shots of its own); plan: %s", now, shots, said.c_str()));
}

void bots_checks(const json& tmpl) {
  sight(tmpl);
  skill(tmpl);
  teams(tmpl);
  bursts(tmpl);
  magazine_rule(tmpl);
  pickups(tmpl);
  memory(tmpl);
  match(tmpl);
  auto_player(tmpl);
}

int bots_pic(const json& tmpl, const std::string& dir) {
  std::filesystem::create_directories(dir);
  Target t = target_create(276, 191);
  std::vector<uint8_t> px(276 * 191 * 4);
  json b = {{"teams", {{{"name", "RED"}, {"kind", "zombie"}, {"n", 3}, {"at", {-8, 0.1, -10}}, {"skill", "normal"}, {"health", 60}},
                       {{"name", "BLUE"}, {"kind", "skeleton_warrior"}, {"n", 3}, {"at", {-8, 0.1, 10}}, {"skill", "normal"}, {"health", 60}}}},
            {"health", {{{"at", {-4, 0.1, 0}}}}}};
  json rec = demo(tmpl, b);
  rec["start"] = {4, 0.1, 8}; // off to one side, the wall behind
  auto r = play(rec);
  Game& g = r->g;
  ticks(g, 1.3f); // mid-fight: bursts in the air
  g.yaw = atan2f(12, 8), g.pitch = -0.1f; // looking at the middle of the fight (-8, 0, 0)
  step(g, 1.0f / 60);
  tv_frame(g, t, px);
  for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
  stbi_flip_vertically_on_write(1);
  stbi_write_png((dir + "/match.png").c_str(), 276, 191, 4, px.data(), 276 * 4);
  printf("bots_pic: %s/match.png (%s)\n", dir.c_str(), g.arena->mobs.bots->plan(g.arena->mobs).c_str());
  return 0;
}
