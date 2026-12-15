// shooter_bot_brain (bots.h): perceive (round robin sight, hearing, squad call-outs, memory), pick a target, aim with a
// settling error after a reaction time, fire bursts from its own magazine, reload, move by Nav (close in, hold a range
// and strafe, back off, hunt the last place seen, go for health and rounds, else the team's goal). One step costs
// scan_n sight rays and at most one path follow; the paths themselves come out of Nav's shared budget.
#include "bots.h"
#include "tactical.h"
#include "combat.h"
#include "cover.h"
#include "game.h"
#include "gdmath.h"
#include "guns.h"
#include "library.h"
#include "log.h"
#include "ps1.h"
#include <chrono>
using nlohmann::json;
using namespace gd;

static const glm::vec3 UP{0, 1, 0};
static float kh(const Mob& c) { return c.k()["h"].get<float>(); }
static float num(const json& j, const char* k, float fb) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<float>() : fb; }
static std::string word(const json& j, const char* k, const std::string& fb) { return j.is_object() && j.contains(k) && j[k].is_string() ? j[k].get<std::string>() : fb; }
static glm::vec3 chest(const Mob& c) { return c.p + UP * kh(c) * 0.6f; }
static glm::vec3 eye(const Mob& c) { return c.p + UP * std::min(kh(c) * 0.8f, 1.5f); }
static float flat(glm::vec3 a, glm::vec3 b) { return glm::length(glm::vec2(a.x - b.x, a.z - b.z)); }
static bool clear(const Mobs& m, glm::vec3 a, glm::vec3 b) { // nothing solid between (walls block sight)
  float len = glm::distance(a, b);
  return m.arena ? m.arena->clear(a, b) : len < 0.01f || m.box->vox.ray(a, (b - a) / len, len).id < 0;
}

static Bots::Skill read_skill(const json& j, Bots::Skill s) {
  float* f[] = {&s.react, &s.aim, &s.steady, &s.settle, &s.turn, &s.sight, &s.arc, &s.memory, &s.pause, &s.cone, &s.comp};
  const char* n[] = {"react", "aim", "steady", "settle", "turn", "sight", "arc", "memory", "pause", "cone", "comp"};
  for (int i = 0; i < 11; i++) *f[i] = num(j, n[i], *f[i]);
  if (j.contains("burst") && j["burst"].is_array() && j["burst"].size() == 2) s.burst[0] = j["burst"][0], s.burst[1] = std::max(s.burst[0], j["burst"][1].get<int>());
  return s;
}

std::shared_ptr<Bots> Bots::make(const json& rec) {
  if (!rec.is_object() || !rec.contains("bots") || !rec["bots"].is_object()) return nullptr;
  static const Json file = Lib::read("res://game/bots.json", Json::object());
  json d = json::parse(file.dump()), r = rec["bots"];
  auto b = std::make_shared<Bots>();
  b->spec = r;
  for (const json* src : {&d, &r}) { // the file's rows, then the record's own over them
    json rows = src->value("skills", json::object()); // kept: a range-for over a temporary's items() dangles
    for (auto& [name, s] : rows.items()) b->skills[name] = read_skill(s, b->skills.count(name) ? b->skills[name] : Skill{});
  }
  auto pick = [&](const char* k, float fb) { return num(r, k, num(d, k, fb)); };
  b->skill = word(r, "skill", word(d, "skill", "normal")), b->gun = word(r, "gun", word(d, "gun", "repeater"));
  b->mags = (int)pick("mags", 3), b->scan_n = std::max(1, (int)pick("scan", 2)), b->retreat = pick("retreat", 0.35f), b->squad = pick("squad", 20);
  b->hear = pick("hear", 25), b->near = pick("near", 5), b->keep = pick("keep", 14), b->steps = pick("steps", 0);
  b->player_team = (int)num(r, "player_team", -1), b->ff = r.value("friendly_fire", false);
  for (auto& t : r.value("teams", json::array())) {
    if (!t.is_object()) continue;
    Team T;
    T.name = word(t, "name", "TEAM " + std::to_string(b->teams.size() + 1)), T.kind = word(t, "kind", "zombie"), T.skill = word(t, "skill", b->skill);
    T.gun = word(t, "gun", b->gun), T.colour = word(t, "colour", b->teams.size() % 2 ? "#3060d8" : "#d84030");
    T.n = (int)num(t, "n", 3), T.spread = num(t, "spread", 1.5f), T.health = num(t, "health", 0);
    if (t.contains("at")) T.at = v3(t["at"]);
    if (t.contains("goal")) T.goal = v3(t["goal"]);
    b->teams.push_back(T);
  }
  if (b->player_team >= 0 && b->player_team < (int)b->teams.size()) b->teams[b->player_team].n += (int)num(r, "mates", 0); // bots on the player's side
  for (auto& T : b->teams) // no goal: the nearest other team's start
    if (T.goal.x >= INFF * 0.5f)
      for (auto& O : b->teams)
        if (&O != &T && glm::distance(O.at, T.at) < glm::distance(T.goal, T.at)) T.goal = O.at;
  for (auto& h : r.value("health", json::array()))
    if (h.is_object() && h.contains("at")) b->heals.push_back({v3(h["at"]), (int)num(h, "hp", 8), num(h, "every", 15)});
  return b;
}

void Bots::attach(Mobs& m, Mob& c, int team, const std::string& sk, const std::string& gn) {
  auto b = std::make_shared<Brain>();
  b->skill = skills.count(sk) ? sk : skill;
  b->gun = gn, b->max_hp = (float)c.hp;
  Game& g = m._g();
  if (g.guns && g.guns->kinds.count(gn)) {
    const GunKind& k = g.guns->kinds.at(gn);
    b->mag = g.guns->clip_size(k);
    b->reserve = (b->mag > 0 ? b->mag : k.mag) * mags;
  }
  if (team >= 0 && team < (int)teams.size()) b->goal = teams[team].goal;
  glm::vec3 to = b->goal - c.p;
  b->yaw = b->goal.x < INFF * 0.5f ? atan2f(to.x, to.z) : 0;
  c.team = team, c.brain = b;
}

int Bots::alive(const Mobs& m, int team) const {
  int n = 0;
  for (auto& c : m.live) n += c->brain && c->team == team && c->mode != "dead";
  return n;
}

bool Bots::may_hit(const Mobs& m, const Mob* by, const Mob* c) {
  if (by && by == c) return false;
  int from = by ? by->team : m.my_team, to = c ? c->team : m.my_team;
  return (m.bots && m.bots->ff) || from < 0 || to < 0 || from != to; // no teams (every old record): as before
}

glm::vec3 Bots::heal_spot(glm::vec3 p) const {
  glm::vec3 best(INFF);
  for (auto& h : heals)
    if (h.t <= 0 && glm::distance(h.at, p) < glm::distance(best, p)) best = h.at;
  return best;
}

void Bots::tick(Mobs& m, double dt) {
  Game& g = m._g();
  clock += dt;
  m.my_team = player_team;
  worst = std::max(worst, spent - _was), _was = spent; // the most the brains took in one step
  if (!spawned) { // the teams put out once, in a line across their start facing their goal
    spawned = true;
    if (spec.value("relative", false)) { // starts, goals and health round where the player begins (a prompt's endless world)
      for (auto& T : teams) T.at += g.player.position, T.goal += T.goal.x < INFF * 0.5f ? g.player.position : glm::vec3(0);
      for (auto& h : heals) h.at += g.player.position;
    }
    for (int t = 0; t < (int)teams.size(); t++) {
      const Team& T = teams[t];
      glm::vec3 to = T.goal.x < INFF * 0.5f ? normalized(glm::vec3(T.goal.x - T.at.x, 0, T.goal.z - T.at.z)) : glm::vec3(0, 0, 1), side(to.z, 0, -to.x);
      for (int i = 0; i < T.n; i++)
        if (MobP c = m.spawn(T.kind, T.at + side * ((i - (T.n - 1) * 0.5f) * T.spread))) {
          if (T.health > 0) c->hp = T.health;
          attach(m, *c, t, T.skill, T.gun);
        } else log_line("bots: team %s: no creature kind \"%s\"", T.name.c_str(), T.kind.c_str());
    }
  }
  Survival& life = m._life();
  glm::vec3 me = g.player.position;
  for (auto& h : heals) {
    if (h.t > 0) { h.t -= dt; continue; }
    if (!life.dead && life.hp < life.max_hp && flat(h.at, me) < 1.4f && fabsf(h.at.y - me.y) < 2) life.hp = std::min(life.max_hp, life.hp + h.hp), h.t = h.every, g.sfx("pickup_heart");
  }
  for (auto& c : m.live) {
    if (!c->brain || c->mode == "dead") continue;
    Brain& b = *c->brain;
    for (auto& h : heals) // health when hurt
      if (h.t <= 0 && c->hp < b.max_hp && flat(h.at, c->p) < 1.4f && fabsf(h.at.y - c->p.y) < 2) c->hp = std::min((double)b.max_hp, c->hp + h.hp), h.t = h.every;
    if (!g.guns) continue;
    auto& ps = g.guns->pickups; // walked over: a gun replaces its own (loaded), rounds for its gun's ammo
    for (int i = (int)ps.size() - 1; i >= 0; i--) {
      auto& p = ps[i];
      if (flat(p.at, c->p) > 1.4f || fabsf(p.at.y - c->p.y) > 2) continue;
      auto mine = g.guns->kinds.find(b.gun);
      if (!p.gun.empty() && g.guns->kinds.count(p.gun)) {
        b.gun = p.gun;
        const GunKind& k = g.guns->kinds.at(b.gun);
        b.mag = g.guns->clip_size(k);
        b.reserve = std::max(b.reserve, (b.mag > 0 ? b.mag : k.mag) * mags);
        b.reload_t = 0;
      } else if (mine != g.guns->kinds.end() && p.ammo == mine->second.ammo) b.reserve += p.n;
      else continue;
      ps.erase(ps.begin() + i);
    }
  }
  if (won < 0 && teams.size() >= 2) { // the last team standing (the player's counts while the player is on it)
    int standing = 0, last = -1;
    for (int t = 0; t < (int)teams.size(); t++)
      if (alive(m, t) > 0 || t == player_team) standing++, last = t;
    if (standing == 1) won = last, g.happened("team_won", teams[last].name);
  }
}

bool Bots::think(Mobs& m, MobP& c, double dt) {
  if (!c->brain || !m.bots) return false;
  auto t0 = std::chrono::steady_clock::now();
  m.bots->_think(m, c, *c->brain, dt);
  m.bots->spent += std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t0).count(), m.bots->thinks++;
  return true;
}

static Brain::Seen& slot(Brain& b, const MobP& who) { // what b knows of a body (null: the player), made when new
  for (auto& s : b.seen)
    if (s.player == !who && (!who || s.who.lock() == who)) return s;
  b.seen.push_back({who, !who});
  return b.seen.back();
}
static void tell(Brain& b, const MobP& who, glm::vec3 at, double now) { // heard of, not seen: a place to look, no line of fire
  Brain::Seen& s = slot(b, who);
  if (!s.now) s.at = at, s.t = now;
}

void Bots::_think(Mobs& m, const MobP& self, Brain& b, double dt) {
  Mob& c = *self;
  Game& g = m._g();
  const Skill sk = skills.count(b.skill) ? skills[b.skill] : Skill{};
  c.t -= dt, c.cool -= dt;
  c.dir = glm::vec3(0), c.goal = glm::vec3(INFF), c.mode = "wander";
  Survival& life = m._life();
  // ---- perceive: scan_n foes a step in turn (front arc, sight range, a clear line); the rest is memory
  std::vector<MobP> foes; // null: the player
  for (auto& o : m.live)
    if (o->brain && o->mode != "dead" && o->team != c.team) foes.push_back(o);
  if (player_team >= 0 && player_team != c.team && !life.dead) foes.push_back(nullptr);
  auto pos = [&](const MobP& f) { return f ? chest(*f) : g.player.position + UP * 1.1f; };
  glm::vec3 my_eye = eye(c), facing(sinf(b.yaw), 0, cosf(b.yaw));
  for (int i = 0; i < std::min(scan_n, (int)foes.size()); i++) {
    const MobP& f = foes[(b.scan++) % foes.size()];
    glm::vec3 at = pos(f), to = at - my_eye;
    float d = glm::length(to), off = glm::degrees(acosf(std::clamp(glm::dot(normalized(glm::vec3(to.x, 0, to.z)), facing), -1.0f, 1.0f)));
    Brain::Seen& s = slot(b, f);
    bool was = s.now;
    s.now = (d < 2 || (d < sk.sight && off < sk.arc * 0.5f)) && clear(m, my_eye, at) && !Cover::hidden(m, f.get(), my_eye) && !Tac::unseen(g, c, my_eye, at); // tactical.h: smoke, blinded // cover_shooting: hidden in cover from the front
    if (!s.now) continue;
    s.at = at, s.t = clock;
    if (!was) // a new sighting: team-mates near are told where
      for (auto& o : m.live)
        if (o != self && o->brain && o->team == c.team && o->mode != "dead" && glm::distance(o->p, c.p) < squad) tell(*o->brain, f, at, clock);
  }
  for (int i = (int)b.seen.size() - 1; i >= 0; i--) { // the fallen and the long lost are forgotten
    Brain::Seen& s = b.seen[i];
    MobP w = s.who.lock();
    if (s.player ? life.dead || player_team < 0 || player_team == c.team : !w || w->mode == "dead" || clock - s.t > sk.memory * 3) {
      b.target = b.target == i ? -1 : b.target > i ? b.target - 1 : b.target;
      b.seen.erase(b.seen.begin() + i);
    } else if (s.now) s.at = pos(w), s.t = clock; // in sight: followed every step (only its own scan can lose it)
  }
  // ---- choose: the target while it is seen, else the nearest seen, else the nearest remembered
  int best = b.target >= 0 && b.seen[b.target].now ? b.target : -1;
  for (int pass = 0; pass < 2 && best < 0; pass++)
    for (int i = 0; i < (int)b.seen.size(); i++) {
      const Brain::Seen& s = b.seen[i];
      if ((pass == 0 ? s.now : clock - s.t < sk.memory) && (best < 0 || glm::distance(s.at, c.p) < glm::distance(b.seen[best].at, c.p))) best = i;
    }
  if (best != b.target) b.on = 0, b.off = b.want_off = glm::vec2(0), b.target = best; // a new target: react again
  Brain::Seen* t = best >= 0 ? &b.seen[best] : nullptr;
  bool sees = t && t->now;
  b.on = sees ? b.on + dt : std::max(0.0, b.on - dt);
  b.quiet = sees ? 0 : b.quiet + dt;
  const GunKind* k = g.guns && g.guns->kinds.count(b.gun) ? &g.guns->kinds[b.gun] : nullptr;
  const int capacity = k ? g.guns->clip_size(*k) : 0;
  const bool unlimited = k && g.guns->unlimited_reserve(*k);
  const bool uses_reserve = k && !unlimited && (capacity > 0 || (k->mag > 0 && !k->ammo.empty()));
  const bool spare_rounds = unlimited || b.reserve > 0;
  if (!capacity) b.reload_t = 0;
  if (b.reload_t > 0 && (b.reload_t -= dt) <= 0) {
    const int missing = std::max(0, capacity - b.mag);
    const int n = unlimited ? missing : std::min(missing, b.reserve);
    b.mag += n;
    if (!unlimited) b.reserve -= n;
  }
  if (capacity > 0 && b.reload_t <= 0 && spare_rounds &&
      ((b.mag == 0 && (g.guns->empty_reload || g.guns->manual_reload)) ||
       (g.guns->manual_reload && b.mag < capacity / 2 && b.quiet > 2)))
    b.reload_t = g.guns->reload_seconds(*k), b.left = 0;
  const bool rounds = k && (!uses_reserve || spare_rounds || (capacity > 0 && b.mag > 0));
  // ---- move: hurt -> health, or back off; dry -> a gun or rounds; a foe in sight -> close in, hold and strafe, back
  // off; remembered -> where it was; else the team's goal
  glm::vec3 to = t ? t->at - my_eye : glm::vec3(0), away = -normalized(glm::vec3(to.x, 0, to.z)), heal = heal_spot(c.p);
  float d = glm::length(to);
  auto go = [&](glm::vec3 p, const char* words) {
    c.goal = p, b.doing = words;
    if (flat(p, c.p) > 0.8f) c.dir = m.nav.follow(b.route, c.p, p, Nav::body_of(c), dt);
  };
  const Guns::Pickup* pick = nullptr;
  if (g.guns && !rounds)
    for (auto& p : g.guns->pickups)
      if ((!p.gun.empty() || (k && p.ammo == k->ammo)) && (!pick || glm::distance(p.at, c.p) < glm::distance(pick->at, c.p))) pick = &p;
  bool hurt = c.hp < b.max_hp * retreat;
  glm::vec3 cv;
  const char* cw = m.cover ? m.cover->bot(m, self, b, t, hurt || pick, dt, cv) : nullptr; // cover_shooting (cover.h)
  const bool was_low = b.crouch;
  b.crouch = false; // up unless a long fight below keeps it down
  if (hurt && heal.x < INFF * 0.5f) go(heal, "hurt: to the health");
  else if (hurt && sees) c.dir = away, b.doing = "hurt: back off";
  else if (pick) go(pick->at, "no rounds: to the pickup");
  else if (cw && cv.x < INFF * 0.5f) go(cv, cw);
  else if (cw) b.doing = cw;
  else if (sees && d > keep && !(k && k->crouch_mul < 1 && d > 15 && b.left > 0)) go(t->at, "close in"); // a long fight it steadies crouched: it stays and crouches (below)
  else if (sees && d < near) c.dir = away, b.doing = "back off";
  else if (sees) {
    if ((b.side_t -= dt) <= 0) b.side_t = rng.range(0.8f, 2.0f), b.side = rng.randf() < 0.5f ? -1.0f : 1.0f;
    const bool low = k && k->crouch_mul < 1 && d > 15 && b.left > 0; // a long fight with a gun that steadies crouched: crouch and hold still
    if (low && !was_low) b.crouches++;
    b.crouch = low;
    c.dir = low ? glm::vec3(0) : glm::vec3(-away.z, 0, away.x) * b.side * 0.7f, b.doing = low ? "crouch and fire" : "strafe and fire";
  } else if (t) go(t->at, "hunt where it was");
  else if (b.goal.x < INFF * 0.5f) go(b.goal, "to the team's goal");
  else b.doing = "hold";
  if (steps > 0 && glm::length(c.dir) > 0.5f && (b.step_t -= dt) <= 0) { // a running step: foes hear it; the player too, placed (positional_audio)
    b.step_t = 0.4;
    noise(m, chest(c), self, steps);
    if (g.rec.contains("positional_audio")) g.sfx_at(g.rec.value("footstep", "footstep_grass"), c.p);
  }
  // ---- turn (to the target, else where it walks), aim with a wandering error that settles, fire bursts
  float want_yaw = t ? atan2f(to.x, to.z) : glm::length(c.dir) > 0.1f ? atan2f(c.dir.x, c.dir.z) : b.yaw, turn = glm::radians(sk.turn) * (float)dt;
  b.yaw = wrapf(b.yaw + std::clamp(angle_difference(b.yaw, want_yaw), -turn, turn), -(float)PI, (float)PI);
  c.face = glm::vec3(sinf(b.yaw), 0, cosf(b.yaw));
  if ((b.off_t -= dt) <= 0) {
    float err = sk.steady + (sk.aim - sk.steady) * std::max(0.0f, 1.0f - (float)b.on / std::max(0.01f, sk.settle));
    b.off_t = 0.25, b.want_off = glm::vec2(rng.range(-1.0f, 1.0f), rng.range(-0.5f, 0.5f)) * err;
  }
  b.off += (b.want_off - b.off) * 0.15f;
  b.pause_t -= dt;
  if (!sees) b.left = 0;
  if (!rounds || !sees || b.hid || !Tac::may_fire(g, &c, b.gun) || b.on < sk.react || b.reload_t > 0 || d > k->range * 0.9f || fabsf(glm::degrees(angle_difference(b.yaw, want_yaw))) > sk.cone) return;
  c.mode = "strike";
  if (b.left == 0 && b.pause_t <= 0) b.left = (int)lroundf(rng.range((float)sk.burst[0], (float)sk.burst[1])), b.bursts++;
  if (b.left == 0 || b.next_t > clock + 1e-9 || (capacity > 0 && b.mag == 0)) return;
  if (k->pattern.empty()) b.recoil = glm::vec2(0);
  else { // the gun's fixed spray (guns.h pattern_at), pulled down by the bot's skill
    if (clock - b.spray_t > k->pattern_reset) b.spray = 0, b.recoil = glm::vec2(0);
    b.recoil += k->pattern_at(b.spray++), b.spray_t = clock;
  }
  float pitch = atan2f(to.y, glm::length(glm::vec2(to.x, to.z))) + glm::radians(b.off.y + b.recoil.x * (1 - sk.comp)), yaw = b.yaw + glm::radians(b.off.x + b.recoil.y * (1 - sk.comp));
  glm::vec3 dir(sinf(yaw) * cosf(pitch), sinf(pitch), cosf(yaw) * cosf(pitch));
  b.shot_err = glm::degrees(acosf(std::clamp(glm::dot(dir, normalized(to)), -1.0f, 1.0f)));
  const float movement = k->move_deadzone > 0 ? k->movement_spread(c.v, false) : 0.0f;
  g.guns->fire(*k, my_eye, dir, &c, (k->spread + movement) * (b.crouch ? k->crouch_mul : 1.0f), (float)c.fx.mul("damage"));
  if (capacity > 0) b.mag--;
  else if (uses_reserve) b.reserve--;
  b.next_t = std::max(b.next_t, clock - dt) + 60.0 / k->rpm, b.shots++;
  if (--b.left == 0) b.pause_t = sk.pause;
  noise(m, chest(c), self, hear); // gunfire is heard: foes near learn where it came from
}

void Bots::noise(Mobs& m, glm::vec3 at, const MobP& who, float range) {
  if (range <= 0) return;
  const int team = who ? who->team : player_team;
  for (auto& o : m.live)
    if (o->brain && o != who && (team < 0 || o->team != team) && o->mode != "dead" && glm::distance(o->p, at) < range) tell(*o->brain, who, at, clock);
}

std::string Bots::plan(const Mobs& m) const {
  std::string s = "team match: ";
  for (int t = 0; t < (int)teams.size(); t++) s += (t ? " vs " : "") + teams[t].name + " " + std::to_string(alive(m, t)) + (t == player_team ? " and you" : "");
  return won >= 0 ? s + ", " + teams[won].name + " won" : s;
}

void Bots::render(const Mobs& m, unsigned white) const {
  if (!white) return;
  Material mat;
  mat.tex = white, mat.unsnapped = true;
  auto box = [&](const glm::mat4& at, glm::vec3 size, glm::vec3 colour) { mat.tint = colour, ps1_draw(godot_mesh(false, 0), mat, glm::scale(at, size)); };
  for (auto& h : heals) // up: a white box with a red cross, spinning
    if (h.t <= 0) {
      glm::mat4 at = glm::rotate(glm::translate(glm::mat4(1), h.at + UP * (0.35f + 0.08f * sinf((float)clock * 3))), (float)clock * 2, UP);
      box(at, glm::vec3(0.34f), hex_colour("#f0f0f0")), box(at, {0.38f, 0.1f, 0.12f}, hex_colour("#d02020")), box(at, {0.12f, 0.38f, 0.1f}, hex_colour("#d02020"));
    }
  const Game& g = m._g();
  for (auto& c : m.live) {
    if (!c->brain || c->mode == "dead") continue;
    const Brain& b = *c->brain;
    if (c->team >= 0 && c->team < (int)teams.size()) box(glm::translate(glm::mat4(1), c->p + UP * (kh(*c) + 0.35f)), glm::vec3(0.22f), hex_colour(teams[c->team].colour)); // its team's mark
    glm::vec3 f(sinf(b.yaw), 0, cosf(b.yaw));
    if (g.guns && g.guns->kinds.count(b.gun)) { // the gun in hand: its model and sheet as the player's (guns.cpp gun_held_draw), else a box of its colour
      const glm::mat4 grip = looking_at(eye(*c) - UP * 0.25f + f * 0.4f, f, UP);
      if (!gun_held_draw(g.guns->kinds.at(b.gun), grip)) box(grip, {0.07f, 0.08f, 0.4f}, hex_colour(g.guns->kinds.at(b.gun).colour));
    }
  }
}
