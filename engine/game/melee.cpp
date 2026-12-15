// third_person_melee_combat (melee.h): light and heavy swings with swept arcs, strings, dodge, guard, parry, backstab,
// poise and stagger for the player and for the walking sim's creatures. Numbers in game/melee.json.
#include "melee.h"
#include "traverse.h"
#include "stance.h"
#include "boss.h"
#include "vehicle.h"
#include "achievements.h"
#include "game.h"
#include "gdmath.h"
#include "hud.h"
#include "library.h"
#include "orbit.h"
#include "guns.h"
#include "physics.h"
#include "world.h"
#include <SDL3/SDL_scancode.h>
using nlohmann::json;
using namespace gd;

static const glm::vec3 UP{0, 1, 0};
static const Json NONE = Json::object();
static const Json& at(const Json& j, const char* k) { return j.is_object() && j.contains(k) ? j[k] : NONE; }
static float num(const Json& j, const char* k, float fb) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<float>() : fb; }
static float rad(float deg) { return deg * 0.017453293f; }
static glm::vec3 flat(glm::vec3 v) { return glm::vec3(v.x, 0, v.z); }
static float kr(const Mob& c) { return c.k()["r"].get<float>(); }
static std::string called(const Mob& c) { return json_get(c.k(), "called", c.name).get<std::string>(); }
static const char* STATS[] = {"hits", "punished", "dodged", "blocked", "parried", "ripostes", "backstabs", "staggers", "guard_breaks", "finishers", "foe_blocks", "staggered", "guard_broken"};

static MeleeMove move_of(const Json& j) {
  MeleeMove m;
  m.wind = num(j, "wind", m.wind), m.active = std::max(0.02f, num(j, "active", m.active)), m.recover = num(j, "recover", m.recover), m.arc = num(j, "arc", m.arc);
  m.mult = num(j, "mult", m.mult), m.poise = num(j, "poise", m.poise), m.stamina = num(j, "stamina", m.stamina), m.lunge = num(j, "lunge", m.lunge);
  return m;
}

void Melee::prepare(Arena& a, const json& rec) {
  cfg = Lib::read("res://game/melee.json", Json::object());
  cfg.merge_patch(Json::parse(rec["melee"].dump()));
  a.fxbook.add("stagger", Json{{"stat", "stun"}, {"mag", 1}, {"secs", 1}, {"stack", "refresh"}, {"tint", "#f0d070"}}); // reeling: the stun stat (effects.h)
  for (auto& [id, w] : at(cfg, "weapons").items()) // the weapons' models, read now and not in play
    if (w.is_object() && w.contains("model")) load_glb(w["model"].get<std::string>(), json::parse(at(w, "tints").dump()));
  wield(cfg.value("weapon", "sword"));
}

void Melee::setup(Arena& a) {
  stamina = stamina_max = num(at(cfg, "stamina"), "max", 100);
  poise = num(at(cfg, "poise"), "max", 30), guard = num(at(cfg, "guard"), "max", 40);
  Json& s = a.stats["melee"];
  for (auto* k : STATS) s[k] = 0;
}

void Melee::wield(const std::string& id) {
  const Json& ws = at(cfg, "weapons");
  const Json& w = ws.contains(id) ? ws[id] : at(ws, "sword");
  weapon_id = id;
  weapon = MeleeWeapon{};
  weapon.reach = num(w, "reach", 2), weapon.speed = std::max(0.1f, num(w, "speed", 1)), weapon.damage = num(w, "damage", 4), weapon.poise = num(w, "poise", 8);
  for (auto& m : at(w, "light")) weapon.light.push_back(move_of(m));
  if (weapon.light.empty()) weapon.light.push_back(MeleeMove{});
  weapon.heavy = move_of(at(w, "heavy"));
  if (w.contains("model")) { // cached by prepare
    std::string m = w["model"];
    weapon.model = load_glb(m, json::parse(at(w, "tints").dump()));
    json side = sidecar(m);
    glm::vec3 sz = side.is_object() && side.contains("size") ? v3(side["size"]) : glm::vec3(1);
    weapon.model_s = num(w, "length", 0.8f) / std::max({sz.x, sz.y, sz.z, 0.01f});
  }
  mt = -1, chain = -1, heavy = false;
}

bool Melee::spend(float n) {
  if (stance) return stance->spend(n) && ((stamina = (float)stance->stamina), true); // the stances' one meter (stance.h)
  if (stamina <= 0) return false;
  stamina -= n;
  _rest = num(at(cfg, "stamina"), "wait", 0.6f);
  return true;
}

const MeleeFoe& Melee::kind(const Mob& c) {
  auto it = kinds.find(c.name);
  if (it != kinds.end()) return it->second;
  Json j = at(cfg, "foe");
  j.merge_patch(at(at(cfg, "foes"), c.name.c_str()));
  MeleeFoe k;
  for (auto [key, v] : {std::pair<const char*, float*>{"windup", &k.windup}, {"active", &k.active}, {"recover", &k.recover}, {"every", &k.every}, {"reach", &k.reach}, {"arc", &k.arc},
                        {"poise", &k.poise}, {"poise_dmg", &k.poise_dmg}, {"gap", &k.gap}, {"turn", &k.turn}, {"damage", &k.damage}, {"stagger", &k.stagger}})
    *v = num(j, key, *v);
  const Json& b = at(j, "block");
  k.block_chance = num(b, "chance", k.block_chance), k.block_secs = num(b, "secs", k.block_secs), k.guard = num(b, "guard", k.guard), k.guard_regen = num(b, "regen", k.guard_regen);
  k.string = std::max(1, (int)num(j, "string", 1));
  k.parryable = j.value("parryable", true);
  return kinds[c.name] = k;
}

Melee::Foe& Melee::state(const Mob& c) {
  auto [it, made] = foes.try_emplace(&c);
  if (made) {
    const MeleeFoe& k = kind(c);
    it->second.poise = k.poise, it->second.guard = k.guard;
    if (glm::length(flat(c.face)) > 0.01f) it->second.face = normalized(flat(c.face));
  }
  return it->second;
}

bool Melee::dodging() const {
  const Json& i = at(at(cfg, "dodge"), "iframes");
  float a = i.is_array() && i.size() == 2 ? i[0].get<float>() : 0.04f, b = i.is_array() && i.size() == 2 ? i[1].get<float>() : 0.4f;
  return dodge_t >= a && dodge_t <= b;
}

glm::vec3 Melee::_aim(const Arena& a) const {
  const Game& g = *a.game;
  glm::vec3 me = g.player.position;
  if (g.ai && bot_target && bot_target->mode != "dead") return normalized(flat(bot_target->p - me));
  if (g.orbit && g.orbit->lock && g.orbit->lock->mode != "dead") return normalized(flat(g.orbit->lock->p - me)); // third_person_camera_and_aim's lock
  return a.facing();
}

// ---------- every play step (Arena::tick, before the creatures) ----------
void Melee::tick(Arena& a, float dt) {
  Game& g = *a.game;
  stance = g.stance.get();
  if (stance) stamina = (float)stance->stamina, stamina_max = (float)stance->max; // its meter: shown and read here, grown there
  for (auto it = foes.begin(); it != foes.end();) { // forget what is gone
    bool here = false;
    for (auto& c : a.mobs.live) here |= c.get() == it->first && c->mode != "dead";
    if (!here) it = foes.erase(it);
    else {
      Foe& f = it->second;
      const MeleeFoe& k = kind(*it->first);
      f.cd -= dt, f.guard_t -= dt, f.riposte_t -= dt;
      if (f.guard_t <= 0) f.guard = std::min(k.guard, f.guard + k.guard_regen * dt);
      ++it;
    }
  }
  In in;
  if (g.ai) in = bot_in, in.light |= std::exchange(bot_swing, false);
  else if (g.keys && !g.typing && !(g.rides && g.rides->riding >= 0)) { // in a vehicle its keys are the vehicle's (the key table's where 4)
    In held{g.held("hit") || a.swing, g.held("heavy"), g.held("block"), g.held("dodge")}; // the key table (game.h)
    in = {held.light && !_was.light, held.heavy && !_was.heavy, held.block, held.dodge && !_was.dodge};
    _was = held;
  }
  bot_in = {};
  const Json &st = at(cfg, "stamina"), &po = at(cfg, "poise"), &gu = at(cfg, "guard");
  _rest -= dt, _guard_rest -= dt;
  if (!stance && !busy() && _rest <= 0) stamina = std::min(stamina_max, stamina + num(st, "regen", 45) * dt * (guard_up >= 0 ? num(st, "guarding", 0.3f) : 1.0f));
  poise = std::min(num(po, "max", 30), poise + num(po, "regen", 8) * dt);
  if (guard_up < 0 && _guard_rest <= 0) guard = std::min(num(gu, "max", 40), guard + num(gu, "regen", 14) * dt);
  if (broken && guard >= num(gu, "max", 40) * num(gu, "back_at", 0.3f)) broken = false;
  if (a.life.dead || !a.life.fx.can_act()) { // knocked out or reeling (a stagger, a stun): nothing goes on
    mt = -1, dodge_t = -1, guard_up = -1, queued = {};
    return;
  }
  guard_up = in.block && !busy() && !broken ? (guard_up < 0 ? 0 : guard_up + dt) : -1;
  if (guard_up >= 0) _guard_rest = num(gu, "wait", 0.8f);
  const Json& dg = at(cfg, "dodge");
  bool open = mt < 0 || (now() && mt >= (now()->wind + now()->active) / weapon.speed); // idle or recovering: a dodge cancels it
  if (dodge_t >= 0) {
    dodge_t += dt;
    if (dodge_t >= num(dg, "secs", 0.5f)) dodge_t = -1;
  } else if (in.dodge && open && spend(num(dg, "stamina", 20))) {
    if (!g.ai) { // the human: the way it walks, else a step back
      glm::vec3 v = flat(g.player.velocity);
      dodge_dir = glm::length(v) > 0.5f ? normalized(v) : -_aim(a);
    }
    mt = -1, dodge_t = 0, guard_up = -1, queued = {};
  }
  if (mt >= 0) {
    const MeleeMove& m = *now();
    float t0 = mt, w = m.wind / weapon.speed, act = m.active / weapon.speed;
    mt += dt;
    if (mt > w && t0 < w + act) _sweep(a, t0, mt);
    if (mt >= w + act && (queued.light || queued.heavy)) {
      bool hv = queued.heavy;
      queued = {};
      _start(a, hv);
    } else if (mt >= w + act + m.recover / weapon.speed) mt = -1, _since = 0, heavy = false;
  } else _since += dt;
  if ((in.light || in.heavy) && dodge_t < 0) {
    if (mt < 0) _start(a, in.heavy);
    else queued = in; // one press kept: done when the move may chain
  }
}

void Melee::_start(Arena& a, bool hv) {
  int n = (int)weapon.light.size(), next = hv ? -1 : chain >= 0 && (mt >= 0 || _since < num(cfg, "chain_reset", 0.6f)) ? (chain + 1) % n : 0;
  if (!spend(hv ? weapon.heavy.stamina : weapon.light[next].stamina)) return; // empty: refused (the move now runs on)
  heavy = hv, chain = next, mt = 0, guard_up = -1; // a heavy ends the string
  struck.clear(), struck_bodies.clear();
  mface = _aim(a);
  a.game->sfx("swing");
  glm::vec3 me = a.game->player.position;
  for (auto& c : a.mobs.live) { // a creature that sees the swing coming may raise its guard
    auto it = foes.find(c.get());
    if (it == foes.end() || !it->second.seen || it->second.phase != "idle" || c->mode == "dead") continue;
    const MeleeFoe& k = kind(*c);
    glm::vec3 to = flat(me - c->p);
    if (k.block_chance > 0 && glm::length(to) < 4 && glm::dot(it->second.face, normalized(to)) > 0.5f && rng.randf() < k.block_chance) it->second.guard_t = k.block_secs;
  }
}

// The blade sweeps the move's arc across its active time; whatever it passes over this step (and was not hit by this
// move yet, and has no wall between) is hit.
void Melee::_sweep(Arena& a, float t0, float t1) {
  const MeleeMove& m = *now();
  float w = m.wind / weapon.speed, act = m.active / weapon.speed;
  float u0 = std::clamp((t0 - w) / act, 0.0f, 1.0f), u1 = std::clamp((t1 - w) / act, 0.0f, 1.0f), side = !heavy && chain % 2 == 1 ? -1.0f : 1.0f;
  float a0 = (u0 - 0.5f) * m.arc * side, a1 = (u1 - 0.5f) * m.arc * side, lo = std::min(a0, a1), hi = std::max(a0, a1);
  glm::vec3 me = a.game->player.position;
  for (auto c : std::vector<MobP>(a.mobs.live)) {
    if (c->mode == "dead" || std::find(struck.begin(), struck.end(), c.get()) != struck.end()) continue;
    glm::vec3 to = flat(c->p - me);
    float d = glm::length(to), r = kr(*c);
    if (d - r > weapon.reach || fabsf(c->p.y - me.y) > 2.0f) continue;
    float th = glm::degrees(atan2f(mface.x * to.z - mface.z * to.x, glm::dot(mface, to))), half = glm::degrees(atan2f(r, std::max(d, 0.01f)));
    if (th < lo - half || th > hi + half) continue;
    if (!a.clear(me + UP * 1.2f, c->p + UP * 0.6f)) continue; // the blade stops in the wall
    struck.push_back(c.get());
    _hit(a, c);
  }
  if (Physics* ph = a.game->phys.get()) // breakable_containers: the blade breaks what has "hp" (physics.h)
    for (int i = 0; i < (int)ph->bodies.size(); i++) {
      const PBody& b = ph->bodies[i];
      if (b.broken || b.hp <= 0 || std::find(struck_bodies.begin(), struck_bodies.end(), i) != struck_bodies.end()) continue;
      glm::vec3 to = flat(b.p - me);
      float d = glm::length(to), r = std::max(b.half.x, b.half.z);
      if (d - r > weapon.reach || fabsf(b.p.y - me.y) > 2.0f) continue;
      float th = glm::degrees(atan2f(mface.x * to.z - mface.z * to.x, glm::dot(mface, to))), half = glm::degrees(atan2f(r, std::max(d, 0.01f)));
      if (th < lo - half || th > hi + half) continue;
      struck_bodies.push_back(i);
      ph->hurt(*a.game, i, weapon.damage * m.mult);
    }
}

void Melee::render(const Arena& a) const {
  const Game& g = *a.game;
  bool swinging = mt >= 0 && now();
  if (!weapon.model || g.fp || g.state != "play" || (!swinging && g.guns && g.guns->armed())) return; // shortcut: third person only; a first-person hand when a game needs it
  float yaw = g.body_yaw, sweep = 0, tilt = 0.35f;
  if (swinging) {
    const MeleeMove& m = *now();
    float u = std::clamp((mt - m.wind / weapon.speed) / (m.active / weapon.speed), 0.0f, 1.0f), side = !heavy && chain % 2 == 1 ? -1.0f : 1.0f;
    yaw = atan2f(mface.x, mface.z), sweep = rad((0.5f - u) * m.arc * side), tilt = 1.45f;
  }
  glm::mat4 at = glm::rotate(glm::translate(glm::mat4(1), g.player.position + UP * 1.05f), yaw + sweep, UP);
  at = glm::rotate(glm::translate(at, glm::vec3(-0.25f, 0, 0.2f)), tilt, glm::vec3(1, 0, 0));
  model_draw(*weapon.model, glm::scale(at, glm::vec3(weapon.model_s)));
}

void Melee::_hit(Arena& a, const MobP& c) {
  Foe& f = state(*c);
  const MeleeFoe& k = kind(*c);
  const MeleeMove& m = *now();
  glm::vec3 me = a.game->player.position, to_me = normalized(flat(me - c->p));
  float dmg = weapon.damage * m.mult * (float)a.life.fx.mul("damage");
  const Json &bs = at(cfg, "backstab"), &pa = at(cfg, "parry");
  bool riposte = f.riposte_t > 0, back = !riposte && f.seen && glm::dot(f.face, to_me) < -cosf(rad(num(bs, "arc", 70) * 0.5f));
  _count(a, "hits");
  if (riposte) dmg *= num(pa, "riposte", 3), f.riposte_t = 0, _count(a, "ripostes");
  else if (back) dmg *= num(bs, "mult", 2.5f), _count(a, "backstabs");
  if (f.phase == "recover" || (c->fight && c->fight->recover > 0) || riposte || !c->fx.can_act()) dmg *= num(cfg, "punish", 1), _count(a, "punished"); // an opening: its recovery, or reeling
  if (!heavy && weapon.light.size() > 1 && chain == (int)weapon.light.size() - 1) _count(a, "finishers");
  if (f.guard_t > 0 && !back && !riposte && glm::dot(f.face, to_me) > 0.5f) { // its raised guard takes the blow
    f.guard -= dmg;
    _count(a, "foe_blocks");
    a.game->sfx("hit_heavy");
    if (f.guard <= 0) f.guard = 0, f.guard_t = 0, stagger(a, c, k.stagger * 1.5f), _count(a, "guard_breaks");
    return;
  }
  glm::vec3 v0 = c->v;
  a.mobs.hurt(c, dmg, me);
  c->v = v0 + (c->v - v0) * num(cfg, "knock", 0.25f); // a lighter push than the bare hit's, so a string stays in reach
  if (c->mode == "dead") return;
  f.poise -= weapon.poise * m.poise;
  if (back) stagger(a, c, num(bs, "stagger", 1));
  else if (f.poise <= 0) stagger(a, c, k.stagger);
}

void Melee::stagger(Arena& a, const MobP& c, float secs) {
  if (!c || c->mode == "dead") return;
  Fx::own(a.mobs, *c);
  c->fx.apply(Json{{"kind", "stagger"}, {"secs", secs}});
  if (c->wind > 0) c->wind = 0, c->scale = c->base_scale; // a data attack's windup is lost
  Foe& f = state(*c);
  if (f.phase == "wind") c->scale = c->base_scale;
  f.phase = "idle", f.t = 0, f.swing = 0, f.guard_t = 0, f.poise = kind(*c).poise, f.cd = std::max(f.cd, 0.3f);
  if (c->moves) c->anim.set_state("hit");
  _count(a, "staggers");
}

void Melee::_stagger_me(Arena& a, float secs) {
  a.life.fx.apply(Json{{"kind", "stagger"}, {"secs", secs}});
  mt = -1, dodge_t = -1, guard_up = -1, queued = {};
  _count(a, "staggered");
}

glm::vec3 Melee::steer(Arena& a, glm::vec3 want) {
  Game& g = *a.game;
  if (dodge_t >= 0) { // the roll's own speed (the mover would clamp a longer want)
    float s = num(at(cfg, "dodge"), "speed", 5.5f);
    g.player.velocity.x = dodge_dir.x * s, g.player.velocity.z = dodge_dir.z * s;
    return dodge_dir;
  }
  if (const MeleeMove* m = now()) {
    float sp = g.rec["mover"].value("speed", 4.0f);
    if (mt < m->wind / weapon.speed && m->lunge > 0) return mface * std::min(1.0f, m->lunge / sp);
    return want * num(cfg, "attack_walk", 0.15f);
  }
  return guard_up >= 0 ? want * num(at(cfg, "guard"), "walk", 0.4f) : want;
}

// ---------- the player takes a creature's blow (Survival::hurt) ----------
bool Melee::take(Arena& a, int& dmg, glm::vec3 from) {
  if (from.x >= 1e29f) return true; // no direction (a poison pulse, a fall): no dodge, guard or poise
  if (dodging()) return _count(a, "dodged"), false;
  glm::vec3 me = a.game->player.position;
  const Mob* by = _by;
  MobP who;
  float best = 1.5f;
  for (auto& c : a.mobs.live)
    if (c.get() == by || (!by && c->mode != "dead" && glm::distance(flat(c->p), flat(from)) < best)) {
      who = c;
      if (by) break;
      best = glm::distance(flat(c->p), flat(from));
    }
  const Json &gu = at(cfg, "guard"), &pa = at(cfg, "parry");
  if (guard_up >= 0 && glm::dot(normalized(flat(from - me)), _aim(a)) >= cosf(rad(num(gu, "arc", 120) * 0.5f))) {
    if (who && (by ? _by_parryable : true) && guard_up <= num(pa, "window", 0.2f)) { // a parry: no damage, it reels and is open
      float s = num(pa, "stagger", 2);
      stagger(a, who, s);
      state(*who).riposte_t = s;
      a.game->sfx("hit_heavy");
      return _count(a, "parried"), false;
    }
    guard -= dmg * num(gu, "per_damage", 4);
    _guard_rest = num(gu, "wait", 0.8f);
    _count(a, "blocked");
    dmg = (int)floorf(dmg * num(gu, "chip", 0.1f));
    if (guard <= 0) guard = 0, broken = true, _stagger_me(a, num(gu, "break", 1.4f)), _count(a, "guard_broken");
    return dmg > 0;
  }
  poise -= who ? kind(*who).poise_dmg : dmg * 3.0f;
  if (poise <= 0) poise = num(at(cfg, "poise"), "max", 30), _stagger_me(a, num(at(cfg, "poise"), "stagger", 0.7f));
  return true;
}

// ---------- a hostile creature fights the same way (Mobs::_think, creatures without data "attacks") ----------
bool Melee::foe(Arena& a, MobP& c, double dt_d, glm::vec3 me, float dist) {
  float dt = (float)dt_d;
  Foe& f = state(*c);
  const MeleeFoe& k = kind(*c);
  glm::vec3 to = flat(me - c->p), dir = normalized(to);
  if (!f.seen) f.seen = true, f.face = dir;
  if (f.phase == "idle" && dist > 0.01f) { // it turns at its own speed: a step round it outpaces it
    float now_y = atan2f(f.face.x, f.face.z), d = remainderf(atan2f(dir.x, dir.z) - now_y, 6.2831853f);
    now_y += std::clamp(d, -k.turn * dt, k.turn * dt);
    f.face = glm::vec3(sinf(now_y), 0, cosf(now_y));
  }
  c->face = f.face;
  Survival& life = a.life;
  if (f.phase == "idle") {
    c->mode = "wander";
    c->dir = dist > k.reach * 0.8f && f.guard_t <= 0 ? dir : glm::vec3(0);
    if (f.cd <= 0 && f.guard_t <= 0 && dist <= k.reach + 0.2f && fabsf(me.y - c->p.y) < 1.6f && !life.dead && glm::dot(f.face, dir) > 0.7f && a.mobs._reach(*c)) {
      f.phase = "wind", f.t = f.swing > 0 ? k.gap : k.windup, c->base_scale = c->scale;
      a.game->sfx("enemy_alert");
    }
    return true;
  }
  c->dir = glm::vec3(0);
  f.t -= dt;
  if (f.phase == "wind") { // the telegraph: it stands and swells
    c->mode = "strike";
    c->scale = c->base_scale * (float)(1.0 + 0.15 * fabs(sin(f.t * 18.0)));
    if (f.t <= 0) c->scale = c->base_scale, f.phase = "live", f.t = k.active, f.hit = false;
    return true;
  }
  if (f.phase == "live") {
    c->mode = "strike";
    if (!f.hit && dist <= k.reach + 0.3f && fabsf(me.y - c->p.y) < 1.6f && !life.dead && glm::dot(f.face, dir) >= cosf(rad(k.arc * 0.5f))) {
      f.hit = true;
      float dmg = k.damage >= 0 ? k.damage : (float)(json_get(c->k(), "damage", 1.0).get<double>() * c->fx.mul("damage"));
      _by = c.get(), _by_parryable = k.parryable;
      int hp = life.hp;
      life.hurt((int)lroundf(dmg), c->p);
      _by = nullptr;
      if (f.phase != "live") return true; // parried: it reels
      if (life.hp < hp) Fx::hit_player(a.mobs, *c, nullptr); // a bite that poisons (effects.h)
    }
    if (f.t <= 0) {
      if (++f.swing < k.string) f.phase = "wind", f.t = k.gap;
      else f.phase = "recover", f.t = k.recover, f.swing = 0;
    }
    return true;
  }
  c->mode = "wander"; // recover: the opening; it stands, cannot turn or guard
  if (f.t <= 0) f.phase = "idle", f.cd = k.every;
  return true;
}

// ---------- the auto-player's duel ----------
glm::vec3 Melee::bot(Arena& a, glm::vec3 go) {
  a.doing = "";
  bot_in = {}, bot_target = nullptr;
  Game& g = *a.game;
  if (a.life.dead) return a.doing = "knocked out: wait to wake at the start", glm::vec3(0);
  glm::vec3 me = g.player.position;
  std::string aim = Ach::aim(g);
  bool hunt = aim == "/killed" || aim.rfind("/melee", 0) == 0;
  MobP t = a.mobs.threat(me, hunt ? 40.0f : a.spec.value("sense", 12.0f));
  if (!t) return go;
  glm::vec3 to = flat(t->p - me), dir = normalized(to);
  float d = glm::length(to);
  std::string x = called(*t), status = " (" + std::to_string(a.life.hp) + "/" + std::to_string(a.life.max_hp) + " health, stamina " + std::to_string((int)std::max(0.0f, stamina)) + ")";
  const Json& b = at(cfg, "bot");
  if (a.life.hp <= a.life.max_hp * num(b, "fight_above", 0.3f)) return a.doing = "run from the " + x + " " + std::to_string((int)d) + " m away" + status, -dir;
  bot_target = t;
  auto it = foes.find(t.get());
  Foe* f = it == foes.end() ? nullptr : &it->second;
  const MeleeFoe& k = kind(*t);
  std::string how = b.value("defend", "dodge");
  if (how == "dodge" && stamina < num(at(cfg, "dodge"), "stamina", 20)) how = "block"; // too tired to roll: the guard
  bool coming = f && (f->phase == "wind" || (f->phase == "live" && !f->hit)) && d < k.reach + 1.0f;
  if (coming) {
    a.doing = "fight the " + x + ": " + how + " its telegraphed swing, then hit it in the opening" + status;
    bool late = f->phase == "live" || f->t <= 0.1f;
    if (how == "dodge" && late) bot_in.dodge = true, dodge_dir = normalized(glm::vec3(-dir.z, 0, dir.x) - dir * 0.3f); // to its side and a little back
    else if (how == "parry") bot_in.block = late;
    else if (how == "block") bot_in.block = true;
    return glm::vec3(0);
  }
  bool open = !t->fx.can_act() || (t->fight && t->fight->recover > 0) || (f && (f->phase == "recover" || f->riposte_t > 0)); // a boss's opening (boss.h) is one too
  if (open) {
    a.doing = "fight the " + x + ": hit it in the opening" + std::string(f && f->riposte_t > 0 ? " while it reels" : " after its swing") + status;
    if (d - kr(*t) < weapon.reach * 0.85f) return bot_in.light = true, dir * 0.2f;
    return dir;
  }
  a.doing = "fight the " + x + ": wait at its reach for its telegraphed swing" + status;
  if (d > k.reach + 2.0f) return g.trav ? g.trav->toward(g, t->p) : dir; // traverse.h: round what is in the way
  if (d < k.reach * 0.6f) return -dir * 0.5f;
  return glm::vec3(0);
}

void Melee::_count(Arena& a, const char* k) {
  Json& s = a.stats["melee"];
  s[k] = s.value(k, 0) + 1;
}

// ---------- on screen: the stamina bar (and the guard bar while it is down or up) over the hearts ----------
void Melee::hud(const Game& g, uint8_t* px, int w, int h) const {
  (void)g;
  float x = 4, len = 87, y = h - 18.0f;
  hud_put_fill(px, w, h, x, y, len, 3, {0.1f, 0.1f, 0.1f, 0.7f});
  hud_put_fill(px, w, h, x, y, len * std::clamp(stamina / stamina_max, 0.0f, 1.0f), 3, stamina < stamina_max * 0.3f ? glm::vec4(0.95f, 0.75f, 0.2f, 1) : glm::vec4(0.35f, 0.85f, 0.35f, 1));
  float gm = num(at(cfg, "guard"), "max", 40);
  if (guard >= gm && guard_up < 0) return;
  hud_put_fill(px, w, h, x, y - 5, len, 3, {0.1f, 0.1f, 0.1f, 0.7f});
  hud_put_fill(px, w, h, x, y - 5, len * std::clamp(guard / gm, 0.0f, 1.0f), 3, broken ? glm::vec4(0.9f, 0.3f, 0.2f, 1) : glm::vec4(0.6f, 0.7f, 0.95f, 1));
}
