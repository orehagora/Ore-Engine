// versus_fighting_core (versus.h): two fighters on a fight plane, frame data on the fixed 60 steps, hit and hurt boxes,
// motion and charge inputs, blocking high and low, throws and grapples, rounds, the AI at a skill level, the HUD.
#include "versus.h"
#include "units/ground_move.h"
#include "achievements.h"
#include "game.h"
#include "gdmath.h"
#include "hud.h"
#include "library.h"
#include "log.h"
#include "ui_kit.h"
#include <SDL3/SDL_scancode.h>
#include <algorithm>
using nlohmann::json;
using namespace gd;

static float jn(const json& j, const char* k, float fb) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<float>() : fb; }
float Versus::num(const char* group, const char* k, float fb) const { return jn(group ? cfg.value(group, json::object()) : cfg, k, fb); }
static void tell(Game& g, const std::string& e, const std::string& w) { if (g.happened) g.happened(e, w); }
static const json& file() { static const json f = Lib::read("res://game/versus.json", json::object()); return f; } // read once, in prepare (off the render thread)
static glm::vec2 v2(const json& j, glm::vec2 fb) { return j.is_array() && j.size() >= 2 ? glm::vec2(j[0].get<float>(), j[1].get<float>()) : fb; }

static VsMove read_move(const std::string& id, const json& m) {
  VsMove v;
  v.id = id, v.name = m.value("name", to_upper(id)), v.button = m.value("button", "lp"), v.stance = m.value("stance", "stand");
  v.motion = m.value("motion", ""), v.charge = m.value("charge", ""), v.level = m.value("level", "mid"), v.clip = m.value("clip", "attack");
  v.startup = (int)jn(m, "startup", 5), v.active = (int)jn(m, "active", 3), v.recovery = (int)jn(m, "recovery", 10);
  v.hitstun = (int)jn(m, "hitstun", 15), v.blockstun = (int)jn(m, "blockstun", 10), v.hitstop = (int)jn(m, "hitstop", 6), v.down = (int)jn(m, "down", 0);
  v.hold = (int)jn(m, "hold", 0), v.every = std::max(1, (int)jn(m, "every", 20)), v.mash = (int)jn(m, "mash", 0);
  v.damage = jn(m, "damage", 5), v.chip = jn(m, "chip", 0.15f), v.push = jn(m, "push", 0.4f), v.lunge = jn(m, "lunge", 0), v.range = jn(m, "range", 1), v.tick = jn(m, "tick", 0);
  if (m.contains("box") && m["box"].is_array() && m["box"].size() == 4) v.box = {m["box"][0].get<float>(), m["box"][1].get<float>(), m["box"][2].get<float>(), m["box"][3].get<float>()};
  glm::vec2 iv = v2(m.value("invuln", json()), glm::vec2(0));
  v.invuln = glm::ivec2(iv);
  v.launch = v2(m.value("launch", json()), glm::vec2(0));
  v.grab = m.value("grab", false), v.swap = m.value("swap", false), v.anti_air = m.value("anti_air", false);
  return v;
}

static VsKind read_kind(const json& all, const std::string& id) {
  json k = all.value(id, json::object());
  for (int i = 0; i < 4 && k.contains("from") && k["from"].is_string(); i++) { // "from": a copy of another kind, its own keys over it
    json base = all.value(k["from"].get<std::string>(), json::object());
    k.erase("from"), base.merge_patch(k), k = base;
  }
  VsKind v;
  v.id = id, v.name = k.value("name", to_upper(id)), v.model = k.value("model", "");
  v.health = jn(k, "health", 100), v.walk = jn(k, "walk", 2.4f), v.back = jn(k, "back", 1.8f), v.jump_up = jn(k, "jump_up", 8), v.jump_fwd = jn(k, "jump_fwd", 2.6f);
  v.gravity = jn(k, "gravity", 28), v.width = jn(k, "width", 0.32f);
  v.stand = v2(k.value("stand", json()), v.stand), v.crouch = v2(k.value("crouch", json()), v.crouch);
  const json moves = k.value("moves", json::object()); // kept: a range-for over a temporary's items() dangles
  for (auto& [mid, m] : moves.items()) v.moves.push_back(read_move(mid, m));
  std::stable_sort(v.moves.begin(), v.moves.end(), [](const VsMove& a, const VsMove& b) { return a.motion.size() + a.charge.size() > b.motion.size() + b.charge.size(); });
  if (v.moves.empty()) log_line("versus: fighter '%s' has no moves", id.c_str());
  return v;
}

static VsSkill read_skill(const json& all, const std::string& id) {
  json s = all.value(id, json::object());
  VsSkill v;
  v.react = jn(s, "react", v.react), v.think = jn(s, "think", v.think), v.block = jn(s, "block", v.block), v.low = jn(s, "low", v.low);
  v.special = jn(s, "special", v.special), v.throws = jn(s, "throws", v.throws), v.tech = jn(s, "tech", v.tech), v.mash = jn(s, "mash", v.mash);
  v.punish = jn(s, "punish", v.punish), v.aggro = jn(s, "aggro", v.aggro), v.jump = jn(s, "jump", v.jump), v.anti_air = jn(s, "anti_air", v.anti_air), v.walk_back = jn(s, "walk_back", v.walk_back);
  return v;
}

std::shared_ptr<Versus> Versus::make(const json& rec) {
  if (!rec.is_object() || !rec.contains("versus") || !rec["versus"].is_object()) return nullptr;
  if (rec.value("genre", "") == "Block sandbox") return log_line("versus: walking sim only (the block sandbox has its own body)"), nullptr;
  auto V = std::make_shared<Versus>();
  const json& f = file();
  V->cfg = f.value("defaults", json::object());
  V->cfg.merge_patch(rec["versus"]);
  json kinds = f.value("fighters", json::object()), skills = f.value("skills", json::object());
  kinds.merge_patch(rec["versus"].value("fighters", json::object())), skills.merge_patch(rec["versus"].value("skills", json::object()));
  const char* who[2] = {"you", "foe"};
  const char* sk[2] = {"bot_skill", "skill"};
  for (int i = 0; i < 2; i++) {
    auto& kind = V->f[i].kind;
    kind = read_kind(kinds, V->cfg.value(who[i], i ? "dregmar" : "kestrel"));
    if (rec.contains("ground_jump") && kind.gravity > 0) {
      const float height = GroundMove::jump_height(rec, kind.jump_up * kind.jump_up / (2 * kind.gravity));
      kind.jump_up = sqrtf(2 * kind.gravity * height);
    }
    V->f[i].skill_id = V->cfg.value(sk[i], i ? "fair" : "sharp");
    V->f[i].skill = read_skill(skills, V->f[i].skill_id);
  }
  std::string model = V->f[1].kind.model.empty() ? rec.value("player", "res://assets/actors/cadet/cadet.glb") : V->f[1].kind.model;
  V->foe_body.setup(model, V->cfg.value("foe_tints", json::object()));
  V->rng = GodotRng((uint64_t)jn(V->cfg, "seed", 11));
  return V;
}

json Versus::achievements(const json& rec, json list) {
  if (!rec.is_object() || !rec.contains("versus") || !rec["versus"].is_object() || !list.is_array()) return list;
  for (auto& a : file().value("achievements", json::array())) list.push_back(a);
  return list;
}

// ---------- the bout ----------
static float floor_at(Game& g, float x, float z, float near_y) { // the ground, or the highest box top under the point no higher than a step over near_y
  if (g.has_gen) return g.gen.surface(x, z);
  float best = -1e9f;
  for (const Solid& s : g.level.solids)
    if (fabsf(x - s.centre.x) <= s.size.x * 0.5f && fabsf(z - s.centre.z) <= s.size.z * 0.5f) {
      float top = s.centre.y + s.size.y * 0.5f;
      if (top <= near_y + 0.6f) best = std::max(best, top);
    }
  return best > -1e8f ? best : near_y;
}

void Versus::setup(Game& g) {
  g.fp = false;
  plane = g.rec.contains("side") && g.rec["side"].is_object() ? jn(g.rec["side"], "plane", g.player.position.z) : g.player.position.z; // side_view_mode's plane when it has one
  mid = g.player.position.x, half = num("stage", "width", 11) * 0.5f, ring_out = cfg.value("stage", json::object()).value("ring_out", false);
  for (auto& x : f) x.y = x.floor = g.player.position.y, x.rounds = 0;
  f[0].floor = f[1].floor = floor_at(g, mid, plane, g.player.position.y);
  state = "intro", round = 1, won_by = -1;
  begin_round(g);
}

void Versus::begin_round(Game& g) {
  float gap = num(nullptr, "start_gap", 2.6f);
  for (int i = 0; i < 2; i++) {
    Fighter& F = f[i];
    F.x = mid + (i ? gap : -gap) * 0.5f, F.face = i ? -1.0f : 1.0f;
    F.floor = floor_at(g, F.x, plane, F.floor), F.y = F.floor;
    F.vx = F.vy = 0, F.hp = F.kind.health, F.state = "stand", F.t = F.stun = 0, F.move = nullptr, F.connected = false, F.blocking = false;
    F.combo = 0, F.scale = 1, F.dirs.clear(), F.charge = F.keep = 0, F.queue.clear(), F.doing.clear(), F.hold_dir = 5, F.seen_t = -1;
  }
  state = "intro", t = 0, clock = num("rounds", "time", 60), freeze = 0;
  banner = "ROUND " + std::to_string(round), banner_t = num("rounds", "intro", 1.5f);
  tell(g, "round_start", std::to_string(round));
}

Versus::In Versus::human(const Game& g) const {
  In in;
  if (!g.keys || g.typing) return in;
  auto k = [&](int a, int b) { return (int)(g.keys[a] || g.keys[b]); };
  int right = k(SDL_SCANCODE_D, SDL_SCANCODE_RIGHT) - k(SDL_SCANCODE_A, SDL_SCANCODE_LEFT);
  int up = (k(SDL_SCANCODE_W, SDL_SCANCODE_UP) || g.held("jump")) ? 1 : k(SDL_SCANCODE_S, SDL_SCANCODE_DOWN) ? -1 : 0;
  in.dir = 5 + right * (int)f[0].face + 3 * up;
  const char* acts[5] = {"fight_lp", "fight_hp", "fight_lk", "fight_hk", "fight_throw"};
  for (int i = 0; i < 5; i++)
    if (g.held(acts[i])) in.held |= 1u << i;
  return in;
}

bool Versus::motion_ok(const Fighter& me, const std::string& m) const {
  int window = (int)num("input", "motion", 18), buffer = (int)num("input", "buffer", 8), want = (int)m.size() - 1;
  for (int i = 0; i < (int)me.dirs.size() && i < window && want >= 0; i++)
    if (me.dirs[i] == m[want] - '0') {
      if (want == (int)m.size() - 1 && i > buffer) return false; // the last direction is too old for this press
      want--;
    }
  return want < 0;
}

static unsigned bit(const std::string& b) { return b == "lp" ? 1 : b == "hp" ? 2 : b == "lk" ? 4 : b == "hk" ? 8 : b == "throw" ? 16 : 0; }
static bool grounded(const Versus::Fighter& F) { return F.y <= F.floor + 0.01f && F.state != "air"; }
static bool free_to_act(const Versus::Fighter& F) { return F.state == "stand" || F.state == "crouch" || F.state == "air"; }

// one fighter's input this step: the direction history, charge, a move started, walking, crouching, jumping, the guard
static const VsMove* control(Versus& V, Versus::Fighter& me, Versus::In in) {
  me.dirs.push_front(in.dir);
  if (me.dirs.size() > 40) me.dirs.pop_back();
  int C = (int)V.num("input", "charge", 40);
  if (in.dir == 1 || in.dir == 4 || in.dir == 7) me.charge++;
  else {
    if (me.charge >= C) me.keep = (int)V.num("input", "keep", 8);
    me.charge = 0;
  }
  bool charged = me.charge >= C || me.keep > 0;
  if (me.keep > 0) me.keep--;
  unsigned pressed = in.held & ~me.was;
  me.was = in.held;
  if (me.state == "held") {
    for (unsigned b = pressed; b; b &= b - 1) me.mashed++;
    return nullptr;
  }
  if (!free_to_act(me) && me.state != "blockstun") return nullptr;
  me.blocking = grounded(me) && (in.dir == 4 || in.dir == 1) && (me.state != "air");
  if (me.state == "blockstun") return nullptr;
  bool down = in.dir <= 3, air = me.state == "air";
  if (pressed)
    for (const VsMove& m : me.kind.moves) {
      if (!(pressed & bit(m.button)) || m.stance != (air ? "air" : down ? "crouch" : "stand")) continue;
      if (!m.motion.empty() && !V.motion_ok(me, m.motion)) continue;
      if (!m.charge.empty() && !(charged && (in.dir == 6 || in.dir == 3 || in.dir == 9))) continue;
      if (!m.charge.empty()) me.charge = me.keep = 0;
      me.state = "move", me.move = &m, me.t = 0, me.connected = false, me.blocking = false;
      if (!air) me.vx = 0;
      return &m;
    }
  if (air) return nullptr;
  if (in.dir >= 7 && me.kind.jump_up > 0) { // a jump: straight up, forward or back
    me.state = "air", me.vy = me.kind.jump_up, me.vx = (in.dir == 9 ? me.kind.jump_fwd : in.dir == 7 ? -me.kind.jump_fwd * 0.85f : 0) * me.face, me.blocking = false;
  } else if (down) me.state = "crouch", me.vx = 0;
  else me.state = "stand", me.vx = (in.dir == 6 ? me.kind.walk : in.dir == 4 ? -me.kind.back : 0) * me.face;
  return nullptr;
}

// the step's motion: the move's frames, stun running out, a fall, the floor
static void advance(Game& g, Versus& V, Versus::Fighter& me) {
  me.t++;
  if (me.move && me.state == "move") {
    const VsMove& m = *me.move;
    if (m.stance != "air") me.vx = me.t <= m.startup + m.active ? m.lunge * me.face : 0;
    if (me.t >= m.total()) me.state = me.y > me.floor + 0.01f ? "air" : "stand", me.move = nullptr;
  }
  if ((me.state == "hitstun" || me.state == "blockstun" || me.state == "down") && --me.stun <= 0 && grounded(me) && me.y <= me.floor + 0.01f)
    me.state = "stand", me.combo = 0, me.scale = 1;
  me.x += me.vx / 60;
  if (me.y > me.floor + 0.001f || me.vy > 0) {
    me.vy -= me.kind.gravity / 60, me.y += me.vy / 60;
    if (me.y <= me.floor) {
      me.y = me.floor, me.vy = 0;
      if (me.state == "air") me.state = "stand", me.vx = 0;
      if (me.state == "move" && me.move && me.move->stance == "air") me.state = "stand", me.move = nullptr, me.vx = 0; // landing ends an air move
      if (me.state == "hitstun" && me.down_after > 0) me.state = "down", me.stun = me.down_after, me.down_after = 0, me.vx = 0;
    }
  } else if (me.state == "hitstun" || me.state == "blockstun" || me.state == "down") me.vx *= 0.8f; // the push slides out
  if (!V.ring_out || me.state == "stand" || me.state == "crouch" || me.state == "move" || me.state == "air") me.x = std::clamp(me.x, V.mid - V.half + me.kind.width, V.mid + V.half - me.kind.width); // ring out: only a hit carries a fighter over the edge
  me.floor = floor_at(g, me.x, V.plane, me.floor);
  if (me.y < me.floor) me.y = me.floor;
}

static void push_away(Versus& V, Versus::Fighter& att, Versus::Fighter& def, float push) {
  float wall = att.face > 0 ? V.mid + V.half - def.kind.width : V.mid - V.half + def.kind.width;
  if (fabsf(def.x - wall) < 0.05f && !V.ring_out) att.vx = -12 * push * att.face; // the foe is cornered: the attacker slides back
  else def.vx = 12 * push * att.face;
}

// the grab resolved: damage, the fall, sides swapped
static void throw_done(Game& g, Versus& V, Versus::Fighter& att, Versus::Fighter& def, bool me) {
  const VsMove& m = *att.move;
  def.hp -= m.damage, def.state = "down", def.stun = std::max(m.down, 20), def.vx = 0;
  if (m.swap) std::swap(att.x, def.x), att.face = -att.face, def.face = -def.face;
  att.state = "move", att.t = m.startup + m.active; // its recovery runs
  if (me) tell(g, "throw", m.id);
  (void)V;
}

static void grabs(Game& g, Versus& V, Versus::Fighter& att, Versus::Fighter& def, bool me) {
  if (att.state != "holding" || !att.move) return;
  const VsMove& m = *att.move;
  int tech = (int)V.num("input", "tech", 8);
  att.t++, def.t++;
  def.x = att.x + att.face * 0.6f;
  if (att.t <= tech && (def.was & Versus::THROW) && def.mashed > 0) { // the throw button in the window: broken
    att.state = def.state = "stand", att.move = nullptr, def.mashed = 0;
    att.vx = -6 * att.face, def.vx = 6 * att.face;
    tell(g, "tech", me ? "foe" : "you");
    return;
  }
  if (att.t <= tech) return void(def.mashed = 0); // presses before the hold count only as a break
  if (m.hold > 0 && att.t < tech + m.hold) {
    if ((att.t - tech) % m.every == 0) def.hp -= m.tick;
    if (m.mash > 0 && def.mashed >= m.mash) { // mashed free
      att.state = "move", att.t = m.startup + m.active, def.state = "stand", def.vx = 6 * att.face;
      tell(g, "escape", me ? "foe" : "you");
    }
    return;
  }
  throw_done(g, V, att, def, me);
}

static void hits(Game& g, Versus& V, Versus::Fighter& att, Versus::Fighter& def, bool me) {
  if (att.state != "move" || !att.move || att.connected) return;
  const VsMove& m = *att.move;
  if (att.t <= m.startup || att.t > m.startup + m.active) return;
  if (def.state == "down" || def.state == "held" || def.state == "holding") return;
  if (def.state == "move" && def.move && def.t >= def.move->invuln.x && def.t <= def.move->invuln.y && def.move->invuln.y > 0) return; // invulnerable steps
  if (m.grab) {
    bool open = grounded(def) && (def.state == "stand" || def.state == "crouch" || def.state == "move");
    if (!open || fabsf(def.x - att.x) > m.range) return;
    att.connected = true, att.state = "holding", att.t = 0, def.state = "held", def.t = 0, def.move = nullptr, def.mashed = 0, def.vx = att.vx = 0;
    if (m.hold > 0 && me) tell(g, "grapple", m.id);
    return;
  }
  float x0 = att.face > 0 ? att.x + m.box.x : att.x - m.box.x - m.box.z, x1 = x0 + m.box.z, y0 = att.y + m.box.y, y1 = y0 + m.box.w;
  bool low = def.state == "crouch" || (def.state == "move" && def.move && def.move->stance == "crouch") || (def.blocking && def.dirs.size() && def.dirs[0] == 1);
  glm::vec2 hb = low ? def.kind.crouch : def.kind.stand;
  if (x1 < def.x - hb.x * 0.5f || x0 > def.x + hb.x * 0.5f || y1 < def.y || y0 > def.y + hb.y) return;
  att.connected = true;
  int guard = def.blocking ? (def.dirs.size() && def.dirs[0] == 1 ? 2 : 1) : 0;
  bool blocked = guard && (def.state == "stand" || def.state == "crouch" || def.state == "blockstun") &&
                 (m.level == "mid" || (m.level == "low" && guard == 2) || (m.level == "high" && guard == 1));
  if (blocked) {
    def.hp -= m.damage * m.chip, def.state = "blockstun", def.stun = m.blockstun, def.move = nullptr;
    push_away(V, att, def, m.push);
    V.freeze = m.hitstop / 2;
    tell(g, "blocked", me ? "foe" : "you");
    return;
  }
  bool juggle = def.state == "hitstun";
  def.combo = juggle ? def.combo + 1 : 1;
  if (!juggle) def.scale = 1;
  def.hp -= m.damage * def.scale;
  def.scale = std::max(V.num("scaling", "min", 0.4f), def.scale * V.num("scaling", "per_hit", 0.85f));
  bool aloft = def.y > def.floor + 0.05f;
  def.state = "hitstun", def.stun = m.hitstun, def.move = nullptr, def.blocking = false;
  if (m.launch.y > 0 || aloft) def.vy = std::max(m.launch.y, aloft ? 4.0f : 0.0f), def.vx = std::max(m.launch.x, aloft ? 2.0f : 0.0f) * att.face, def.y += 0.01f, def.down_after = std::max(m.down, 30);
  else if (m.down > 0) def.state = "down", def.stun = m.down;
  if (def.vy <= 0) push_away(V, att, def, m.push);
  V.freeze = m.hitstop;
  if (me) {
    tell(g, "hit", m.id);
    if (def.combo >= 2) tell(g, "combo", std::to_string(def.combo));
    if (m.special()) tell(g, "special", m.id), V.last_move = m.name;
  }
}

void Versus::frame(Game& g, In mine) {
  step_n++;
  if (banner_t > 0) banner_t -= 1.0f / 60;
  if (freeze > 0) return void(freeze--); // hit-stop: both stand still a few steps
  t += 1.0f / 60;
  bool fight = state == "fight";
  In in[2] = {fight ? (f[0].bot ? brain(f[0], f[1]) : mine) : In{}, fight ? brain(f[1], f[0]) : In{}};
  if (state == "intro" && t >= num("rounds", "intro", 1.5f)) state = "fight", t = 0, banner = "FIGHT", banner_t = 0.8f;
  for (int i = 0; i < 2; i++) {
    if (state == "fight") control(*this, f[i], in[i]);
    else if (f[i].was = 0, f[i].blocking = false; f[i].state == "stand" || f[i].state == "crouch") f[i].vx = 0; // between rounds: nobody walks
  }
  for (auto& F : f) advance(g, *this, F);
  for (int i = 0; i < 2; i++) grabs(g, *this, f[i], f[1 - i], i == 0);
  // push boxes: the bodies never pass through each other on the ground
  float gap = f[0].kind.width + f[1].kind.width, dx = f[1].x - f[0].x;
  if (fabsf(dx) < gap && fabsf(f[0].y - f[1].y) < 1.2f && f[0].state != "held" && f[1].state != "held") {
    float s = dx >= 0 ? 1.0f : -1.0f, over = (gap - fabsf(dx)) * 0.5f;
    f[0].x -= s * over, f[1].x += s * over;
    if (!ring_out) for (auto& F : f) F.x = std::clamp(F.x, mid - half + F.kind.width, mid + half - F.kind.width);
  }
  for (int i = 0; i < 2; i++) hits(g, *this, f[i], f[1 - i], i == 0);
  for (int i = 0; i < 2; i++) // each faces the other while it may turn
    if ((f[i].state == "stand" || f[i].state == "crouch") && fabsf(f[1 - i].x - f[i].x) > 0.05f) f[i].face = f[1 - i].x > f[i].x ? 1.0f : -1.0f;
  if (state == "fight") {
    if (num("rounds", "time", 60) > 0) clock -= 1.0f / 60;
    bool out = false;
    for (int i = 0; ring_out && i < 2; i++)
      if (fabsf(f[i].x - mid) > half && f[i].hp > 0) f[i].hp = 0, out = true, tell(g, "ring_out", i ? "foe" : "you"); // over the edge: out
    bool ko0 = f[0].hp <= 0, ko1 = f[1].hp <= 0;
    if (ko0 || ko1 || (num("rounds", "time", 60) > 0 && clock <= 0)) { // time 0: no clock
      for (auto& F : f) F.hp = std::max(0.0f, F.hp);
      float s0 = f[0].hp / f[0].kind.health, s1 = f[1].hp / f[1].kind.health;
      won_by = ko0 && ko1 ? -1 : ko1 ? 0 : ko0 ? 1 : s0 > s1 ? 0 : s1 > s0 ? 1 : -1;
      banner = out ? "RING OUT" : ko0 || ko1 ? "K.O." : "TIME", banner_t = num("rounds", "between", 2.5f);
      tell(g, ko0 || ko1 ? "ko" : "time_up", won_by == 0 ? "you" : won_by == 1 ? "foe" : "draw");
      if (won_by >= 0) f[won_by].rounds++, tell(g, won_by == 0 ? "round_won" : "round_lost", std::to_string(round));
      for (int i = 0; i < 2; i++)
        if (f[i].hp <= 0) f[i].state = "down", f[i].stun = 9999;
      state = "end", t = 0;
    }
  } else if (state == "end" && t >= num("rounds", "between", 2.5f)) {
    int need = (int)num("rounds", "win", 2);
    if (f[0].rounds >= need || f[1].rounds >= need) {
      bool mine_won = f[0].rounds >= need;
      state = "over", t = 0, banner = (mine_won ? f[0] : f[1]).kind.name + " WINS", banner_t = num("rounds", "between", 2.5f);
      tell(g, mine_won ? "versus_won" : "versus_lost", f[1].kind.name);
      if (mine_won) { // the game's win: LEVEL CLEAR, then the bout again (Game::physics "win")
        g.wins++;
        if (g.sfx) g.sfx("level_clear");
        tell(g, "win", "");
        g.state = "win", g._t = 0, g.hud = f[0].kind.name + " WINS\n\nBOUTS WON: " + std::to_string(g.wins);
      } else {
        const std::string lines = Ui::result_lines(g, "versus", json{{"rounds_won", f[0].rounds}, {"rounds_lost", f[1].rounds}});
        if (!lines.empty()) Ui::result_panel(g, "BOUT LOST", lines, "CONTINUE", [](Game& g) { Ui::close(g); });
      }
    } else round++, begin_round(g);
  }
}

bool Versus::play(Game& g, float delta) {
  Versus& V = *g.versus;
  if (g.pause_on) return true;
  if (V.state == "over" && (g.state == "play" && (V.f[0].rounds > V.f[1].rounds || V.t >= V.num("rounds", "between", 2.5f)))) { // a new bout
    for (auto& F : V.f) F.rounds = 0;
    V.round = 1, V.begin_round(g);
  }
  V.f[0].bot = g.ai;
  V.aim = g.ai ? Ach::aim(g) : "";
  In mine = V.human(g);
  V.acc += delta * 60;
  int n = (int)floorf(V.acc + 1e-3f);
  V.acc -= n;
  for (int i = 0; i < n && i < 4; i++) V.frame(g, mine);
  Fighter& F = V.f[0];
  g.player.position = glm::vec3(F.x, F.y, V.plane), g.player.velocity = glm::vec3(F.vx, F.vy, 0), g.player.on_floor = F.y <= F.floor + 0.01f;
  g.body_yaw = F.face > 0 ? 1.5707963f : -1.5707963f;
  return true;
}

// ---------- the brain: the opponent always, the player's fighter while the auto-player plays ----------
static void queue_motion(Versus::Fighter& me, const std::string& motion, unsigned b) {
  for (char c : motion) me.queue.push_back({c - '0', 0}), me.queue.push_back({c - '0', 0});
  me.queue.back().held = b;
  me.queue.push_back({motion.back() - '0', 0}); // let go, so the next press counts
}

Versus::In Versus::brain(Fighter& me, const Fighter& foe) {
  In out;
  const VsSkill& s = me.skill;
  bool mine = &me == &f[0];
  float dist = fabsf(foe.x - me.x);
  auto roll = [&](float p) { return rng.randf() < p; };
  if (!me.queue.empty()) { // what it planned (a motion, a charge) or a check scripted, first
    out = me.queue.front(), me.queue.pop_front();
    return out;
  }
  if (me.state == "held") { // break the throw, then mash
    if (!me.rolled) me.rolled = true, me.will_block = roll(s.tech);
    bool press = (me.will_block && me.t < (int)num("input", "tech", 8) && me.t >= 2) || (me.t > (int)num("input", "tech", 8) && roll(s.mash / 60.0f * 2));
    me.doing = me.will_block && me.t < 10 ? "break the throw with the throw button" : "mash buttons to break free of the hold";
    out.held = press && !(me.was & THROW) ? THROW : 0;
    return out;
  }
  me.rolled = false;
  // the foe's attack: seen once it has run `react` steps; block it (low for a low) by the skill's chance
  if (foe.state == "move" && foe.move && !foe.move->grab && foe.t <= foe.move->startup + foe.move->active && dist < foe.move->reach() + 0.8f) {
    int start = step_n - foe.t;
    if (foe.t >= (int)s.react && me.seen_t != start) {
      me.seen_t = start, me.will_block = roll(s.block);
      me.hold_dir = foe.move->level == "low" ? (roll(s.low) ? 1 : 4) : foe.move->level == "high" ? (roll(s.low) ? 4 : 1) : (roll(0.5f) ? 4 : 1);
    }
    if (me.seen_t == start && me.will_block) {
      me.doing = std::string("block the ") + foe.kind.name + "'s " + foe.move->name + (me.hold_dir == 1 ? " low" : " standing");
      out.dir = me.hold_dir;
      return out;
    }
  }
  if (me.state == "blockstun") return out.dir = me.hold_dir, out;
  if (!free_to_act(me) || me.state == "air") return out;
  auto best = [&](auto ok) -> const VsMove* { // the fastest of my moves that fits
    const VsMove* b = nullptr;
    for (auto& m : me.kind.moves)
      if (ok(m) && (!b || m.startup < b->startup)) b = &m;
    return b;
  };
  auto use = [&](const VsMove& m, const std::string& why) {
    me.doing = why;
    int d = m.stance == "crouch" ? 2 : 5;
    if (!m.motion.empty()) queue_motion(me, m.motion, bit(m.button));
    else if (!m.charge.empty()) {
      for (int i = 0, n = (int)num("input", "charge", 40) + 2; i < n; i++) me.queue.push_back({4, 0});
      me.queue.push_back({6, bit(m.button)}), me.queue.push_back({6, 0});
    } else me.queue.push_back({d, bit(m.button)}), me.queue.push_back({d, 0});
    out = me.queue.front(), me.queue.pop_front();
  };
  bool want_special = mine && aim == "/ev/special", want_throw = mine && aim == "/ev/throw";
  // punish: the foe stands in its recovery and something of mine lands before it ends
  if (foe.state == "move" && foe.move && foe.t > foe.move->startup + foe.move->active) {
    int left = foe.move->total() - foe.t;
    if (const VsMove* m = best([&](const VsMove& m) { return m.stance != "air" && m.motion.empty() && m.charge.empty() && !m.grab && m.startup < left && m.reach() + 0.2f >= dist; }); m && me.seen_t != -2 - (step_n - foe.t)) {
      me.seen_t = -2 - (step_n - foe.t);
      if (roll(s.punish)) return use(*m, "punish the " + foe.move->name + "'s recovery with " + m->name), out;
    }
  }
  // anti-air: the foe jumps in close
  if (foe.state == "air" && dist < 2.2f && me.think_t <= 0)
    if (const VsMove* m = best([](const VsMove& m) { return m.anti_air; }); m) {
      me.think_t = (int)s.think;
      if (roll(s.anti_air)) return use(*m, "meet the jump-in with " + m->name + " (" + m->motion + " + " + m->button + ")"), out;
    }
  if (--me.think_t > 0) return out.dir = me.hold_dir, out;
  me.think_t = (int)s.think;
  const VsMove* poke = best([&](const VsMove& m) { return m.stance == "stand" && !m.grab && !m.special(); });
  float reach = poke ? poke->reach() + me.kind.width : 1.0f;
  if (want_throw && dist > 0.9f) return me.hold_dir = 6, me.doing = "walk in close for a throw", out.dir = 6, out;
  if (dist > reach + 0.3f) {
    if (roll(s.jump)) return me.hold_dir = 5, me.doing = "jump in", out.dir = 9, out;
    if (want_special || roll(s.special * 0.5f))
      if (const VsMove* m = best([](const VsMove& m) { return !m.motion.empty() && !m.anti_air && !m.grab; }); m && dist < m->reach() + 2.5f)
        return use(*m, "input " + m->motion + " + " + m->button + ": " + m->name + " from range"), out;
    return me.hold_dir = 6, me.doing = "close in to " + std::string(poke ? poke->name : "hitting") + " range", out.dir = 6, out;
  }
  if (const VsMove* g = best([](const VsMove& m) { return m.grab; }); g && dist <= g->range && (want_throw || roll(s.throws)))
    if (const VsMove* m = roll(0.5f) ? best([](const VsMove& m) { return m.grab && m.hold > 0; }) : g; m)
      return use(*m, std::string(m->hold ? "clinch with " : "throw with ") + m->name + (m->motion.empty() ? "" : " (" + m->motion + " + throw)")), out;
  if (want_special || roll(s.aggro)) {
    if ((want_special || roll(s.special)))
      if (const VsMove* m = best([&](const VsMove& m) { return m.special() && !m.grab && !m.anti_air && m.reach() + 0.4f >= dist; }); m)
        return use(*m, "input " + (m->motion.empty() ? "charge " + m->charge : m->motion) + " + " + m->button + ": " + m->name), out;
    std::vector<const VsMove*> list;
    for (auto& m : me.kind.moves)
      if (!m.special() && !m.grab && m.stance != "air" && m.reach() + me.kind.width >= dist) list.push_back(&m);
    if (!list.empty()) {
      const VsMove* m = list[(size_t)(rng.randf() * list.size()) % list.size()];
      return use(*m, std::string("attack with ") + m->name + (m->level == "low" ? " (low)" : m->level == "high" ? " (overhead)" : "")), out;
    }
  }
  me.hold_dir = roll(s.walk_back) ? 4 : 5;
  me.doing = me.hold_dir == 4 ? "step back and guard" : "wait for an opening";
  out.dir = me.hold_dir;
  return out;
}

// ---------- drawing ----------
static const char* clip_of(const Versus& V, const Versus::Fighter& F, int i) {
  if (V.state == "over" && V.f[i].rounds > V.f[1 - i].rounds) return "cheer";
  if (F.state == "move" || F.state == "holding") return F.move ? F.move->clip.c_str() : "attack";
  if (F.state == "hitstun" || F.state == "blockstun" || F.state == "held") return "hit";
  if (F.state == "down") return "die";
  if (F.state == "air") return "jump";
  return fabsf(F.vx) > 0.1f ? "walk" : "idle";
}
static bool low_pose(const Versus::Fighter& F) { return F.state == "crouch" || (F.move && F.state == "move" && F.move->stance == "crouch") || (F.blocking && F.dirs.size() && F.dirs[0] == 1); }

void Versus::process(Game& g, float delta) {
  g.body.play(clip_of(*this, f[0], 0));
  if (low_pose(f[0])) g.body.at = g.body.at * glm::scale(glm::mat4(1), glm::vec3(1, 0.62f, 1)); // crouched: the body squashed (no crouch clip)
  const Fighter& F = f[1];
  foe_body.at = glm::rotate(glm::translate(glm::mat4(1), glm::vec3(F.x, F.y, plane)), F.face > 0 ? 1.5707963f : -1.5707963f, glm::vec3(0, 1, 0));
  if (low_pose(F)) foe_body.at = foe_body.at * glm::scale(glm::mat4(1), glm::vec3(1, 0.62f, 1));
  foe_body.play(clip_of(*this, F, 1));
  foe_body.update(delta);
}

void Versus::render() const { foe_body.draw(); }

glm::mat4 Versus::camera(const Game&) const {
  float m = (f[0].x + f[1].x) * 0.5f, spread = fabsf(f[0].x - f[1].x), y = std::max(f[0].floor, f[1].floor);
  const json cam = cfg.value("stage", json::object()).value("camera", json::object());
  float d = jn(cam, "distance", 6.5f) + spread * jn(cam, "spread", 0.7f);
  glm::vec3 eye(m, y + jn(cam, "rise", 1.2f), plane + d), at(m, y + 1.0f, plane);
  return glm::inverse(glm::lookAt(eye, at, glm::vec3(0, 1, 0)));
}

void Versus::hud(const Game& g, uint8_t* px, int w, int h) const {
  UiCanvas cv{g, px, w, h, glm::vec2(-1)};
  glm::vec4 white(1), gold(1, 0.85f, 0.3f, 1), dark(0.12f, 0.1f, 0.1f, 0.9f), lost(0.6f, 0.12f, 0.1f, 1), life(1, 0.8f, 0.15f, 1);
  float bw = floorf(w * 0.5f - 26), bh = 7, y = 5;
  int need = (int)num("rounds", "win", 2);
  for (int i = 0; i < 2; i++) {
    const Fighter& F = f[i];
    float x = i ? w - 6 - bw : 6, part = std::clamp(F.hp / F.kind.health, 0.0f, 1.0f);
    Ui::fill(cv, x - 1, y - 1, bw + 2, bh + 2, dark);
    Ui::fill(cv, x, y, bw, bh, lost);
    Ui::fill(cv, i ? x + bw * (1 - part) : x, y, bw * part, bh, life); // both drain toward the middle
    Ui::text(cv, x, y + bh + 2, F.kind.name + (F.bot && i == 0 ? " (AUTO)" : ""), white, 8, i ? 2 : 0, bw);
    for (int r = 0; r < need; r++) // round pips
      Ui::fill(cv, i ? x + bw - 6 - r * 8 : x + r * 8, y + bh + 12, 5, 5, F.rounds > r ? gold : dark);
    if (f[1 - i].combo >= 2 && f[1 - i].state == "hitstun") Ui::text(cv, x, h * 0.3f, std::to_string(f[1 - i].combo) + " HITS", gold, 8, i ? 2 : 0, bw);
  }
  if (Ui::native_timer(g, "round") && num("rounds", "time", 60) > 0) {
    std::string c = std::to_string(std::max(0, (int)ceilf(clock)));
    hud_put_text(px, w, h, 16, floorf((w - hud_text_w(16, c)) / 2), 2, white, c, 3);
  }
  if (banner_t > 0 && !banner.empty()) hud_put_text(px, w, h, 16, floorf((w - hud_text_w(16, banner)) / 2), floorf(h * 0.38f), gold, banner, 3);
}

std::string Versus::plan(const Game& g) const {
  char b[160];
  snprintf(b, sizeof b, "win the bout against %s (%s skill): round %d, rounds %d-%d, %d%% to %d%%, %d s left", f[1].kind.name.c_str(), f[1].skill_id.c_str(), round, f[0].rounds, f[1].rounds,
           (int)(100 * f[0].hp / f[0].kind.health), (int)(100 * f[1].hp / f[1].kind.health), std::max(0, (int)ceilf(clock)));
  std::string how = state == "intro" ? "wait for the round to start" : state == "fight" ? (f[0].doing.empty() ? "size up the foe" : f[0].doing) : "wait for the next round";
  if (ring_out && state == "fight") how += ", and knock it over the ring's edge";
  if (!g.ai) how = "the human fights; the auto-player would " + how;
  return (g.ach_goal.empty() ? "Goal: " + std::string(b) : g.ach_goal + " (" + b + ")") + ". Plan: " + how + ".";
}
