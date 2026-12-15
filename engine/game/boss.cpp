// Base boss_phases (boss.h): phases, attack patterns with telegraphs, openings, weak points, parts, summons, enrage,
// a shutting arena and the reward, all from data, on the block sandbox's Mobs (so both worlds). Everything runs in the
// 60 Hz rule step; drawing is a few boxes per boss.
#include "boss.h"
#include "combat.h"
#include "game.h"
#include "gdmath.h"
#include "library.h"
#include "log.h"
#include "progress.h"
#include "pieces.h"
#include "triggers.h"
using nlohmann::json;
using namespace gd;

static const glm::vec3 UP{0, 1, 0};
static const Json NUL;
static double jf(const Json& j, const char* k, double fb) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<double>() : fb; }
static bool jb(const Json& j, const char* k, bool fb = false) { return j.is_object() && j.contains(k) && j[k].is_boolean() ? j[k].get<bool>() : fb; }
static std::string js(const Json& j, const char* k, const std::string& fb = "") { return j.is_object() && j.contains(k) && j[k].is_string() ? j[k].get<std::string>() : fb; }
static std::string called(const Mob& c) { return js(c.k(), "called", c.name); }
static float kr(const Mob& c) { return (float)jf(c.k(), "r", 0.3); }
static glm::vec3 flat(glm::vec3 v) { return {v.x, 0, v.z}; }
static float flen(glm::vec3 v) { return glm::length(glm::vec2(v.x, v.z)); }
static glm::vec3 scale3(const Json& k) { return {k["scale3"][0].get<float>(), k["scale3"][1].get<float>(), k["scale3"][2].get<float>()}; }

const Json& Boss::spec(const Mob& c) { const Json& k = c.k(); return k.contains("boss") && k["boss"].is_object() ? k["boss"] : NUL; }
bool Boss::part(const Mob& c) { return c.k().contains("boss_part"); }
static const Json& phases(const Json& b) { return b["phases"]; }
static float arena_r(const Json& b) { return (float)jf(json_get(b, "arena", Json::object()), "radius", 0); }

// ---------- kinds ----------
// The old boss data (a kind's "attacks" list: slam, volley) as one phase taking the first ready attack, as before.
static Json legacy(const Json& k) {
  Json b = {{"phases", Json::array({{{"until", 0}, {"pick", "first"}, {"attacks", Json::array()}, {"invuln", 0}}})}, {"attacks", Json::object()}};
  for (auto& a : json_get(k, "attacks", Json::array())) {
    std::string kind = js(a, "kind");
    if (kind.empty()) continue;
    Json x = a;
    x["shape"] = kind == "volley" ? "bolts" : "target";
    if (kind == "slam") x["knock"] = 6.0, x["sound"] = "boss_roar";
    x["recover"] = jf(a, "recover", 0), x["windup"] = jf(a, "windup", 0);
    b["phases"][0]["attacks"].push_back(kind), b["attacks"][kind] = x;
  }
  return b;
}

static void fix(Json& b) { // what the fight reads is always there
  if (!b.contains("phases") || !b["phases"].is_array() || b["phases"].empty()) b["phases"] = Json::array({{{"until", 0}, {"attacks", Json::array()}}});
  if (!b.contains("attacks") || !b["attacks"].is_object()) b["attacks"] = Json::object();
  if (!b.contains("parts") || !b["parts"].is_array()) b["parts"] = Json::array();
}

void Boss::kinds(Mobs& m, const json& rec) {
  for (auto& n : m.order) {
    Json& k = m.kinds[n]->k;
    if (js(k, "behaviour") == "boss" && !(k.contains("boss") && k["boss"].is_object())) k["boss"] = legacy(k);
    if (k.contains("boss") && k["boss"].is_object()) fix(k["boss"]);
  }
  if (!rec.is_object() || !rec.contains("bosses") || !rec["bosses"].is_object()) return;
  const json& spec = m.box ? rec["sandbox"] : rec["combat"];
  if (spec.is_object() && spec.contains("creatures") && spec["creatures"].is_object() && spec["creatures"].value("boss", "") == "none") return; // bosses switched off
  auto make = [&](const std::string& name, const std::string& from, const Json& traits) -> Json* {
    if (!m.kinds.count(from)) return log_line("bosses \"%s\": no creature kind \"%s\" to make it from", name.c_str(), from.c_str()), nullptr;
    Json k = m.kinds[from]->k;
    glm::vec3 s3 = scale3(k);
    double h0 = k["h"].get<double>() / s3.y, r0 = k["r"].get<double>() / std::min(std::max(s3.x, s3.z), 2.0f);
    for (auto& [t, v] : traits.items())
      if (t != "kind" && t != "parts") k[t] = v;
    k["behaviour"] = "boss", k["spawn"] = "boss"; // never in a spawn pool: it waits where the data puts it
    for (const char* t : {"burns_in_daylight", "leaves_at_dawn", "tameable"}) k[t] = jb(traits, t);
    k["h"] = traits.contains("h") ? traits["h"].get<double>() : h0, k["r"] = traits.contains("r") ? traits["r"].get<double>() : r0;
    m._size(k, Json{1, 1, 1});
    Json drops = Json::array();
    for (auto& x : m._drops(name, json_get(k, "drops", Json::array())))
      if (!m.box || m.box->items.count(x[0].get<std::string>())) drops.push_back(x);
    k["drops"] = drops;
    if (traits.contains("tint") || traits.contains("c")) {
      std::string path = k["path"];
      k["tints"] = m._tints(k, path);
      if (!begins_with(path, "builtin:")) load_glb(path, json::parse(k["tints"].dump())); // off the render thread (prepare)
    }
    if (!m.kinds.count(name)) m.order.push_back(name);
    m.kinds[name] = std::make_unique<Kind>(Kind{name, k});
    return &m.kinds[name]->k;
  };
  for (auto& [name, bj] : rec["bosses"].items()) {
    if (!bj.is_object()) continue;
    Json b = Json::parse(bj.dump());
    fix(b);
    Json traits = b;
    traits.erase("phases"), traits.erase("attacks");
    Json* k = make(name, js(b, "kind"), traits);
    if (!k) continue;
    (*k)["boss"] = b;
    int i = 0;
    for (auto& p : json_get(b, "parts", Json::array())) {
      if (!p.is_object()) continue;
      Json t = {{"called", js(p, "called", js(*k, "called", name))}, {"health", jf(p, "health", 0) > 0 ? jf(p, "health", 0) : 1e9}, {"drops", Json::array()}, {"xp", 0}};
      if (p.contains("scale")) t["scale"] = p["scale"];
      if (p.contains("tint")) t["tint"] = p["tint"];
      std::string pn = name + "#" + std::to_string(i);
      if (Json* pk = make(pn, js(p, "kind"), t)) (*pk)["boss_part"] = {{"of", name}, {"i", i}, {"own", jf(p, "health", 0) > 0}};
      i++;
    }
  }
}

// ---------- the fight state ----------
static void quiet_end(Mob& x) { // gone with its boss or its phase: no drops, no kill counted
  if (x.mode == "dead") return;
  x.mode = "dead", x.t = 0.6, x.dir = x.v = glm::vec3(0), x.wind = 0;
  if (x.moves) x.anim.velocity = glm::vec3(0), x.anim.set_state("die");
}

static Fight& F(Mobs& m, const MobP& cp) {
  Mob& c = *cp;
  if (c.fight) return *c.fight;
  c.fight = std::make_shared<Fight>();
  Fight& f = *c.fight;
  f.home = c.p;
  c.base_scale = c.scale;
  if (Boss::part(c)) { // a part: tie it to the nearest live boss of its name
    const Json& bp = c.k()["boss_part"];
    for (auto& o : m.live)
      if (o->name == bp.value("of", std::string()) && o->mode != "dead" && o->fight) { // value(): a missing key read through const [] is undefined
        int i = bp["i"].get<int>();
        const Json& pd = Boss::spec(*o)["parts"][i];
        f.owner = o, f.mult = (float)jf(pd, "mult", 1), f.opens = jb(pd, "opens");
        o->fight->parts.push_back(cp);
        break;
      }
    return f;
  }
  const Json& b = Boss::spec(c);
  for (size_t i = 0; i < b["parts"].size(); i++) // its other bodies, with it from the start
    if (MobP p = m.spawn(c.name + "#" + std::to_string(i), c.p)) F(m, p);
  return f;
}

static void reset(Mobs& m, Mob& c) { // the player fell: the fight starts over (th06's retry; a souls game's fog gate)
  Fight& f = *c.fight;
  for (auto& w : f.adds) if (auto a = w.lock()) quiet_end(*a);
  c.hp = jf(c.k(), "health", 6), c.p = f.home, c.wind = 0, c.pending = Json::object(), c.cd.clear(), c.scale = c.base_scale;
  f.phase = f.seq = 0, f.phase_t = f.invuln = f.recover = f.grace = 0, f.enraged = f.locked = f.started = false, f.mark_r = 0;
  f.adds.clear(), f.queue.clear(), f.last.clear();
  for (auto& w : f.parts) if (auto p = w.lock()) p->hp = jf(p->k(), "health", 1e9);
}

static void start(Mobs& m, Mob& c) {
  c.fight->started = true;
  m._g().sfx("boss_roar");
  m._g().happened("boss_start", called(c));
}

// [[name, n], ...] or {name: n, ...} (summons, rewards) as name -> n
static std::vector<std::pair<std::string, int>> counts(const Json& list) {
  std::vector<std::pair<std::string, int>> out;
  if (list.is_object())
    for (auto& [n, v] : list.items()) out.push_back({n, v.is_number() ? v.get<int>() : 1});
  else if (list.is_array())
    for (auto& s : list)
      if (s.is_array() && s.size() >= 1 && s[0].is_string()) out.push_back({s[0], s.size() > 1 && s[1].is_number() ? s[1].get<int>() : 1});
  return out;
}

static void summon(Fight& f, const Json& list) { // queued: one a step
  for (auto& [n, k] : counts(list))
    for (int i = 0; i < k; i++) f.queue.push_back(n);
}

static void enter(Mobs& m, MobP& cp, int p) {
  Mob& c = *cp;
  Fight& f = *c.fight;
  const Json& ph = phases(Boss::spec(c))[p];
  f.phase = p, f.phase_t = 0, f.seq = 0, f.recover = 0, f.mark_r = 0, f.enraged = false;
  c.wind = 0, c.pending = Json::object(), c.cd.clear(), c.scale = c.base_scale; // the old phase's blow never lands in the safe beat
  f.invuln = jf(ph, "invuln", 2.0);
  if (jb(ph, "clear_bolts", true)) m.bolts.clear();
  if (jb(ph, "clear_adds")) {
    for (auto& w : f.adds) if (auto a = w.lock()) quiet_end(*a);
    f.adds.clear();
  }
  summon(f, json_get(ph, "summon", Json::array()));
  m._g().sfx("boss_roar");
  m._g().happened("boss_phase", called(c) + " " + std::to_string(p + 1));
}

// The next attack of this phase that is ready and in range: "sequence" (its list in order), "first" (the first ready
// one: the old boss rule) or "weighted" (by "weight", not the last one twice while another is ready).
std::string Boss::choose(Mobs& m, Mob& c, Fight& f, const Json& b, const Json& ph, float dist) {
  const Json& list = json_get(ph, "attacks", Json::array());
  if (list.empty()) return "";
  auto ready = [&](const std::string& n) {
    if (!b["attacks"].contains(n)) return false;
    const Json& a = b["attacks"][n];
    Json r = json_get(a, "range", Json{0, 30});
    return (c.cd.count(n) ? c.cd[n] : 0.0) <= 0 && dist >= r[0].get<float>() && dist <= r[1].get<float>();
  };
  std::string how = js(ph, "pick", "weighted");
  if (how == "sequence") {
    std::string n = js(Json{{"n", list[f.seq % list.size()]}}, "n");
    return ready(n) ? (f.seq++, n) : "";
  }
  std::vector<std::string> can;
  for (auto& n : list)
    if (n.is_string() && ready(n)) {
      if (how == "first") return n;
      can.push_back(n);
    }
  if (can.size() > 1 && b["attacks"].contains(f.last) && jb(b["attacks"][f.last], "no_repeat", true)) can.erase(std::remove(can.begin(), can.end(), f.last), can.end());
  if (can.empty()) return "";
  double total = 0;
  for (auto& n : can) total += std::max(0.0, jf(b["attacks"][n], "weight", 1));
  double r = m.rng.randf() * total;
  for (auto& n : can)
    if ((r -= std::max(0.0, jf(b["attacks"][n], "weight", 1))) < 0) return n;
  return can.back();
}

static void knock(Mobs& m, int before, glm::vec3 from, double k) {
  if (m._life().hp >= before || k <= 0) return;
  glm::vec3 n = normalized(flat(m._g().player.position - from));
  m._vel() += n * (float)k;
}

static void land(Mobs& m, MobP& cp, glm::vec3 me) {
  Mob& c = *cp;
  Fight& f = *c.fight;
  Json a = c.pending;
  std::string shape = js(a, "shape", "target");
  Survival& life = m._life();
  int before = life.hp;
  if (shape == "mark") {
    if (flen(me - f.mark) < f.mark_r + 0.3f && fabsf(me.y - f.mark.y) < 2.5f && !life.dead) m._hit_player(a, c.p), Fx::hit_player(m, c, &a);
    knock(m, before, flen(me - f.mark) > 0.3f ? f.mark : c.p, jf(a, "knock", 6)); // out from the ring's middle (from the boss when on it)
    m._g().sfx("hit_heavy");
    m._puff(f.mark + UP * 0.3f);
  } else if (shape == "bolts") {
    int n = (int)jf(a, "bolts", 3);
    for (int i = 0; i < n; i++) m._shoot(c, m._eye(), (float)((i - (n - 1) * 0.5) * jf(a, "spread", 0.15)), (int)jf(a, "damage", 2));
  } else if (shape == "summon") {
    summon(f, json_get(a, "summon", Json::array()));
    m._g().sfx("magic_cast");
  } else if (shape == "target") {
    Json r = json_get(a, "range", Json{0, 3});
    if (flen(me - c.p) < r[1].get<float>() + 0.5f && fabsf(me.y - c.p.y) < 2.5f && !life.dead) m._hit_player(a, c.p), Fx::hit_player(m, c, &a);
    knock(m, before, c.p, jf(a, "knock", 0));
    m._g().sfx("hit_heavy");
  } else m._strike(cp, a, me); // "area", "ranged": the data attacks every creature has
  f.mark_r = 0, f.recover = jf(a, "recover", 0.8), f.last = js(a, "name");
}

void Boss::think(Mobs& m, MobP& cp, double dt, glm::vec3 me, float dist, glm::vec3 to) {
  Mob& c = *cp;
  Fight& f = F(m, cp);
  if (part(c)) { // rides its boss at its offset, turned with it
    MobP o = f.owner.lock();
    if (!o || o->mode == "dead") return quiet_end(c);
    const Json parts = json_get(spec(*o), "parts", Json::array()); // json_get: a missing key read through const [] is undefined
    const size_t pi = c.k()["boss_part"].value("i", (size_t)0);
    const Json pd = parts.is_array() && pi < parts.size() ? parts[pi] : Json::object();
    Json off = json_get(pd, "offset", Json{0, 0, 0});
    glm::vec3 fwd = o->fight->facing, right = glm::cross(fwd, UP);
    c.p = o->p + right * off[0].get<float>() + UP * off[1].get<float>() - fwd * off[2].get<float>();
    c.v = o->v, c.dir = glm::vec3(0), c.face = fwd, c.mode = o->mode;
    return;
  }
  const Json& b = spec(c);
  const Json& ps = phases(b);
  double most = jf(c.k(), "health", 6);
  f.phase_t += dt, f.invuln -= dt, f.recover -= dt, f.grace -= dt;
  if (!f.queue.empty() && m.room_for(c.k())) { // the adds come one a step, round it
    std::string n = f.queue.front();
    f.queue.erase(f.queue.begin());
    if (MobP a = m.spawn(n, c.p + forward_at(m.rng.randf() * TAU) * (kr(c) + 1.5f))) f.adds.push_back(a);
  }
  while (f.phase + 1 < (int)ps.size()) { // health shares (clamped in hurt: overkill never skips one) or the phase's timer
    const Json& ph = ps[f.phase];
    double th = jf(ph, "until", 0) * most, after = jf(ph, "after", 0);
    bool timed = after > 0 && f.phase_t >= after;
    if (c.hp > th && !timed) break;
    c.hp = std::min(c.hp, th);
    enter(m, cp, f.phase + 1);
  }
  const Json& ph = ps[f.phase];
  Json en = json_get(ph, "enrage", json_get(b, "enrage", Json()));
  if (!f.enraged && en.is_object() && ((jf(en, "after", 0) > 0 && f.phase_t >= jf(en, "after", 0)) || (jf(en, "below", 0) > 0 && c.hp <= jf(en, "below", 0) * most))) {
    f.enraged = true;
    m._g().sfx("boss_roar");
    m._g().happened("boss_enrage", called(c));
  }
  double speed = jf(ph, "speed", 1) * (f.enraged ? jf(en, "speed", 1.5) : 1);
  for (auto& [n, a] : b["attacks"].items()) c.cd[n] = (c.cd.count(n) ? c.cd[n] : 0.0) - dt * speed;
  bool busy = c.wind > 0 || f.recover > 0;
  if (!busy && glm::length(to) > 0.01f) f.facing = normalized(to);
  c.face = f.facing; // it keeps its facing while it winds up and recovers (a back can be reached)
  if (c.wind > 0) { // the telegraph: it stands, pulsing, then the blow lands
    c.wind -= dt * speed;
    c.dir = glm::vec3(0);
    c.mode = "strike";
    c.scale = c.base_scale * (float)(1.0 + 0.12 * fabs(sin(c.wind * 14.0)));
    if (c.wind <= 0) c.scale = c.base_scale, land(m, cp, me);
    return;
  }
  c.mode = "wander";
  if (f.recover > 0) return void(c.dir = glm::vec3(0)); // the opening: it stands still
  float R = arena_r(b);
  c.dir = dist > (float)jf(b, "stand", 3.0) ? normalized(to) * (float)std::min(speed, 2.0) : glm::vec3(0);
  if (R > 0 && flen(c.p - f.home) > R - 1.0f) c.dir = normalized(flat(f.home - c.p)); // it keeps to its arena
  if (f.invuln > 0 || m._life().dead) return; // the phase change's safe beat
  std::string n = Boss::choose(m, c, f, b, ph, dist);
  if (n.empty()) return;
  const Json& a = b["attacks"][n];
  c.cd[n] = jf(a, "every", 0);
  c.pending = a, c.pending["name"] = n;
  if (glm::length(to) > 0.01f) f.facing = normalized(to);
  if (js(a, "shape", "target") == "mark") f.mark = js(a, "at", "player") == "self" ? c.p : me, f.mark_r = (float)jf(a, "radius", 2.0);
  c.wind = jf(a, "windup", 0.8), c.mode = "strike";
  m._g().sfx(js(a, "sound", c.wind >= 1.0 ? "boss_roar" : "enemy_alert"));
  if (c.wind <= 0) c.wind = 0, land(m, cp, me);
}

bool Boss::hurt(Mobs& m, const MobP& cp, double& dmg, glm::vec3 from, bool& knock) {
  Mob& c = *cp;
  Fight& f = F(m, cp);
  knock = false; // a boss is not shoved about by every blow
  if (part(c)) { // a hit on a part: its own health (a breakable part) and the boss's, times its mult
    MobP o = f.owner.lock();
    if (!o || o->mode == "dead") return false;
    if (c.k()["boss_part"].value("own", false)) {
      c.hp -= dmg;
      m._g().sfx("hit_heavy");
      if (c.hp <= 0) quiet_end(c), m._g().sfx("explosion"), m._g().happened("boss_part", called(c));
    }
    m.hurt(o, (float)(dmg * f.mult), from, false);
    return false;
  }
  const Json& b = spec(c);
  bool gated = false;
  for (auto& w : f.parts)
    if (auto p = w.lock(); p && p->mode != "dead" && p->fight && p->fight->opens) gated = true;
  if (f.invuln > 0 || f.grace > 0 || gated || (c.wind > 0 && jb(c.pending, "guard"))) {
    m._g().sfx("block");
    return false;
  }
  double mult = jf(b, "armour", 1);
  if (const Json& w = json_get(b, "weak", Json()); w.is_object()) {
    bool now = js(w, "during", "always") == "always" || (js(w, "during") == "recover" && f.recover > 0);
    bool there = js(w, "from", "any") == "any" || glm::dot(normalized(flat(from - c.p)), f.facing) < -0.2f; // "behind"
    if (now && there) mult = jf(w, "mult", 2);
  }
  dmg *= mult;
  if (jf(b, "cap", 0) > 0) dmg = std::min(dmg, jf(b, "cap", 0));
  const Json& ps = phases(b);
  if (f.phase + 1 < (int)ps.size()) dmg = std::max(0.0, std::min(dmg, c.hp - jf(ps[f.phase], "until", 0) * jf(c.k(), "health", 6))); // clamp at the threshold
  f.grace = jf(b, "grace", 0);
  return true;
}

void Boss::fallen(Mobs& m, Mob& c) {
  if (part(c) || !c.fight) return;
  const Json& b = spec(c);
  for (auto& [item, n] : counts(json_get(b, "reward", Json::array())))
    if (!m.box || m.box->items.count(item)) m._drop(item, n, c.p + UP * 0.5f);
  Json& s = m._stats();
  if (!s.contains("bosses")) s["bosses"] = Json::object();
  s["bosses"][c.name] = (s["bosses"].contains(c.name) ? s["bosses"][c.name].get<int>() : 0) + 1;
  if (std::string fl = js(b, "flag"); !fl.empty()) m._g().set_flag(fl); // the one flag store (game.h): a pieces door, a trigger, a line of dialogue, a wave see it
  Fight& f = *c.fight;
  if (jb(b, "adds_fall", true))
    for (auto& w : f.adds) if (auto a = w.lock()) quiet_end(*a);
  for (auto& w : f.parts) if (auto p = w.lock()) quiet_end(*p);
  f.locked = false, f.mark_r = 0, f.queue.clear();
}

void Boss::tick(Mobs& m, double dt) {
  (void)dt;
  Game& g = m._g();
  glm::vec3 me = g.player.position;
  bool dead = m._life().dead;
  for (auto& n : m.order) { // a boss with a place waits there (once it has fallen it stays down)
    Json& k = m.kinds[n]->k;
    if (!k.contains("boss") || k.contains("boss_part") || jb(k, "off")) continue;
    const Json& b = k["boss"];
    if (!b.contains("at") && !b.contains("ahead")) continue;
    if (m._stats().contains("bosses") && m._stats()["bosses"].contains(n)) continue;
    if (std::any_of(m.live.begin(), m.live.end(), [&](const MobP& c) { return c->name == n; })) continue;
    if (!k.contains("boss_at")) {
      glm::vec3 at = b.contains("at") ? glm::vec3(b["at"][0].get<float>(), b["at"][1].get<float>(), b["at"][2].get<float>()) : me + glm::vec3(0, 0, -(float)jf(b, "ahead", 14));
      k["boss_at"] = {at.x, at.y, at.z};
    }
    glm::vec3 at(k["boss_at"][0].get<float>(), k["boss_at"][1].get<float>(), k["boss_at"][2].get<float>());
    if (flen(at - me) > 40.0f) continue;
    if (m.arena) at.y = m.arena->floor_at(glm::vec3(at.x, (g.has_gen ? g.gen.surface(at.x, at.z) : at.y) + 0.1f, at.z));
    else if (!b.contains("at")) {
      int y = m.box->vox.surface((int)floorf(at.x), (int)floorf(at.z));
      if (y < 0) continue; // its ground is not made yet
      at.y = y + 1.0f;
    }
    if (at.y > -1e8f) m.spawn(n, at);
  }
  const bool allow_lock = g.rec.value("boss_arena_lock", json(true)) != false;
  for (auto& cp : m.live) { // arenas shut when you step in and hold you until the boss falls; a fall starts it over
    if (cp->mode == "dead" || !cp->fight || part(*cp) || !spec(*cp).is_object()) continue;
    Mob& c = *cp;
    Fight& f = *c.fight;
    const Json& b = spec(c);
    float R = arena_r(b), d = flen(me - f.home);
    if (dead) {
      if (f.started && jb(b, "reset_on_death", true)) reset(m, c);
      f.locked = false;
      continue;
    }
    if (!f.started && (R > 0 ? d < R - 0.5f : flen(me - c.p) < Mobs::SENSE))
      start(m, c), f.locked = allow_lock && R > 0;
    if (!allow_lock) f.locked = false;
    if (f.locked && d > R - 0.4f) {
      glm::vec3 out = normalized(flat(me - f.home));
      g.player.position = glm::vec3(f.home.x, me.y, f.home.z) + out * (R - 0.4f);
      glm::vec3& v = m._vel();
      float o = glm::dot(v, out);
      if (o > 0) v -= out * o;
    }
  }
}

// ---------- drawn ----------
static void glow(const glm::mat4& at, glm::vec3 colour, GLuint white) {
  Material mat;
  mat.tex = white, mat.tint = colour, mat.unsnapped = true;
  ps1_draw(godot_mesh(false, 0), mat, at);
}

void Boss::render(const Mobs& m, GLuint white) {
  for (auto& cp : m.live) {
    const Mob& c = *cp;
    if (!c.fight || part(c) || c.mode == "dead") continue;
    const Fight& f = *c.fight;
    if (f.mark_r > 0 && c.wind > 0) { // the telegraph: a ring on the ground and a ring growing in to it as the blow nears
      double w = std::max(0.01, jf(c.pending, "windup", 1));
      float in = f.mark_r * (float)std::clamp(1.0 - c.wind / w, 0.0, 1.0);
      for (int i = 0; i < 20; i++) {
        glm::vec3 d = forward_at(i * TAU / 20);
        glow(glm::scale(glm::translate(glm::mat4(1), f.mark + d * f.mark_r + UP * 0.06f), glm::vec3(0.28f, 0.06f, 0.28f)), {0.95f, 0.15f, 0.1f}, white);
        glow(glm::scale(glm::translate(glm::mat4(1), f.mark + d * in + UP * 0.05f), glm::vec3(0.16f, 0.04f, 0.16f)), {1.0f, 0.6f, 0.2f}, white);
      }
    }
    if (f.locked) { // the shut arena: a ring of glowing posts
      float R = arena_r(spec(c));
      for (int i = 0; i < 32; i++)
        glow(glm::scale(glm::translate(glm::mat4(1), f.home + forward_at(i * TAU / 32) * R + UP * 0.8f), glm::vec3(0.15f, 1.6f, 0.15f)), {1.0f, 0.35f, 0.15f}, white);
    }
  }
}

MobP Boss::shown(const Mobs& m, glm::vec3 me, bool encounter_only) {
  MobP boss;
  for (auto& c : m.live) {
    if (encounter_only && !(c->fight && c->fight->started)) continue;
    const std::string behavior = js(c->k(), "behaviour");
    if ((behavior == "boss" || behavior == "dragon") && !part(*c) && c->mode != "dead" && glm::distance(c->p, me) < 40.0f)
      boss = c;
  }
  return boss;
}

std::vector<float> Boss::ticks(const Mob& c) {
  std::vector<float> out;
  const Json& b = spec(c);
  if (b.is_object())
    for (size_t i = 0; i + 1 < phases(b).size(); i++) out.push_back((float)jf(phases(b)[i], "until", 0));
  return out;
}

// ---------- the auto-player ----------
Boss::Advice Boss::advise(const Mobs& m, glm::vec3 me, float reach, float range) {
  Advice a;
  MobP cp;
  for (auto& c : m.live)
    if (c->mode != "dead" && c->fight && !part(*c) && spec(*c).is_object() && (c->fight->locked || flen(c->p - me) < range) && (!cp || flen(c->p - me) < flen(cp->p - me))) cp = c;
  if (!cp) return a;
  const Mob& c = *cp;
  const Fight& f = *c.fight;
  const Json& b = spec(c);
  a.on = true;
  std::string who = "beat " + called(c) + " (phase " + std::to_string(f.phase + 1) + " of " + std::to_string(phases(b).size()) + ", " + std::to_string((int)ceil(c.hp)) + " health): ";
  glm::vec3 to = flat(c.p - me);
  float d = glm::length(to) - kr(c), R = arena_r(b);
  a.face = normalized(to);
  std::string name = js(c.pending, "name"), shape = js(c.pending, "shape", "target");
  char t[64];
  snprintf(t, sizeof t, "%.1f s", std::max(0.0, c.wind));
  auto inside = [&](glm::vec3 dir) { // a way out that stays in the arena
    if (R > 0 && flen(me + dir * 3.0f - f.home) > R - 1.0f) dir = glm::cross(dir, UP) * (glm::dot(glm::cross(dir, UP), flat(f.home - me)) >= 0 ? 1.0f : -1.0f);
    return normalized(dir);
  };
  if (c.wind > 0 && f.mark_r > 0 && flen(me - f.mark) < f.mark_r + 1.2f) {
    glm::vec3 out = flen(me - f.mark) > 0.05f ? normalized(flat(me - f.mark)) : glm::cross(a.face, UP);
    return a.go = inside(out), a.words = who + "step out of the marked " + name + " (" + t + ")", a;
  }
  if (c.wind > 0 && shape == "target" && d < (float)json_get(c.pending, "range", Json{0, 3})[1].get<double>() + 1.5f)
    return a.go = inside(-a.face), a.words = who + "back out of reach of the " + name + " (" + t + ")", a;
  if (c.wind > 0 && shape == "bolts") return a.go = inside(glm::cross(a.face, UP)), a.words = who + "side-step the " + name + " (" + t + ")", a;
  for (auto& w : f.parts) // a part that shields it: that first
    if (auto p = w.lock(); p && p->mode != "dead" && p->fight && p->fight->opens) {
      glm::vec3 pt = flat(p->p - me);
      a.face = normalized(pt), a.words = who + "break its " + called(*p) + " first";
      if (glm::length(pt) - kr(*p) < reach * 0.8f) return a.swing = true, a.go = a.face * 0.15f, a;
      return a.go = a.face, a;
    }
  if (f.invuln > 0) {
    snprintf(t, sizeof t, "%.1f s", f.invuln);
    return a.go = d < reach + 2.0f ? inside(-a.face) : glm::vec3(0), a.words = who + "keep off: it cannot be hurt for " + t, a;
  }
  glm::vec3 spot = c.p;
  const Json& w = json_get(b, "weak", Json());
  if (js(w, "from") == "behind") spot = c.p - f.facing * (kr(c) + 0.9f);
  if (f.recover > 0) snprintf(t, sizeof t, "%.1f s", f.recover), a.words = who + "hit it in the opening (" + t + ")" + (js(w, "from") == "behind" ? " from behind" : "");
  else a.words = who + "close in and hit it before its next attack";
  if (d < reach * 0.8f && (js(w, "from") != "behind" || f.recover <= 0 || flen(me - spot) < 0.8f)) return a.swing = true, a.go = a.face * 0.15f, a;
  return a.go = normalized(flat(spot - me)), a;
}

// ---------- a live rebuild keeps the fight ----------
Json Boss::save(const Mobs& m, const Mob& c) {
  const Fight& f = *c.fight;
  auto idx = [&](const std::vector<std::weak_ptr<Mob>>& v) {
    Json out = Json::array();
    for (auto& w : v)
      if (auto p = w.lock())
        for (size_t i = 0; i < m.live.size(); i++)
          if (m.live[i] == p) out.push_back(i);
    return out;
  };
  Json q = Json::array();
  for (auto& s : f.queue) q.push_back(s);
  return {{"i", {f.phase, f.seq}}, {"d", {f.phase_t, f.invuln, f.recover, f.grace, f.mark_r}}, {"b", {f.enraged, f.locked, f.started, f.opens}}, {"last", f.last}, {"mult", f.mult},
          {"v", {f.home.x, f.home.y, f.home.z, f.facing.x, f.facing.y, f.facing.z, f.mark.x, f.mark.y, f.mark.z}}, {"queue", q}, {"adds", idx(f.adds)}, {"parts", idx(f.parts)}};
}

void Boss::load(Mobs& m, const Json& j) {
  auto& list = j["live"];
  for (size_t i = 0; i < m.live.size() && i < list.size(); i++)
    if (list[i].contains("boss")) {
      const Json& s = list[i]["boss"];
      auto f = std::make_shared<Fight>();
      f->phase = s["i"][0], f->seq = s["i"][1];
      f->phase_t = s["d"][0], f->invuln = s["d"][1], f->recover = s["d"][2], f->grace = s["d"][3], f->mark_r = s["d"][4];
      f->enraged = s["b"][0], f->locked = s["b"][1], f->started = s["b"][2], f->opens = s["b"][3], f->last = s["last"].get<std::string>(), f->mult = s["mult"].get<float>();
      const Json& v = s["v"];
      auto at = [&](int i) { return glm::vec3(v[i].get<float>(), v[i + 1].get<float>(), v[i + 2].get<float>()); };
      f->home = at(0), f->facing = at(3), f->mark = at(6);
      for (auto& q : s["queue"]) f->queue.push_back(q.get<std::string>());
      for (auto& x : s["adds"]) if (x.get<size_t>() < m.live.size()) f->adds.push_back(m.live[x.get<size_t>()]);
      for (auto& x : s["parts"]) if (x.get<size_t>() < m.live.size()) f->parts.push_back(m.live[x.get<size_t>()]);
      m.live[i]->fight = f;
    }
  for (auto& c : m.live) // a part's boss again
    if (c->fight)
      for (auto& w : c->fight->parts) if (auto p = w.lock(); p && p->fight) p->fight->owner = c;
}
