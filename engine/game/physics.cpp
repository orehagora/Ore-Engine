// The rigid_body_and_ball_physics base: see physics.h. Our own technique (engine/judging/technique_notes/
// vehicle_physics_and_ball.md section 3): semi-implicit Euler on sub-steps short enough that nothing moves more than
// half its size in one (so a fast ball never passes a wall), contacts pushed straight out and answered with a bounce
// and Coulomb friction; a ball's friction turns its spin, so it rolls and its spin changes how it bounces.
#include "physics.h"
#include "achievements.h"
#include "combat.h"
#include "melee.h"
#include "pack.h"
#include "loot.h"
#include "game.h"
#include "gdmath.h"
#include "library.h"
#include "sandbox.h"
#include "swim.h"
#include <SDL3/SDL_keyboard.h>
#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>
#include <set>
using nlohmann::json;
using namespace gd;

static const glm::vec3 UP{0, 1, 0};
static float fnum(const json& j, const char* k, float fb) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<float>() : fb; }
static glm::vec3 hz(glm::vec3 v) { return {v.x, 0, v.z}; }
static glm::vec3 limit_length(glm::vec3 v, float l) { float n = glm::length(v); return n > l ? v * (l / n) : v; }
static glm::vec3 vec_or(const json& j, const char* k, glm::vec3 fb) { return j.is_object() && j.contains(k) && j[k].is_array() && j[k].size() == 3 ? v3(j[k]) : fb; }

struct Hit { glm::vec3 n{0}; float depth = 0; };

// An overlap of the box (centre c, half size e) with [lo, hi]: out along the axis of least overlap. `open` says whether
// pushing out along an axis and side is allowed (a block's face against another solid block is not a face).
static bool box_box(glm::vec3 c, glm::vec3 e, glm::vec3 lo, glm::vec3 hi, Hit& h, const std::function<bool(int, float)>& open = nullptr) {
  glm::vec3 bc = (lo + hi) * 0.5f, d = c - bc, o = e + (hi - lo) * 0.5f - glm::abs(d);
  if (o.x <= 0 || o.y <= 0 || o.z <= 0) return false;
  int k = -1;
  for (int a = 0; a < 3; a++)
    if ((k < 0 || o[a] < o[k]) && (!open || open(a, d[a] < 0 ? -1.0f : 1.0f))) k = a;
  if (k < 0) return false;
  h.n = glm::vec3(0), h.n[k] = d[k] < 0 ? -1.0f : 1.0f, h.depth = o[k];
  return true;
}
static bool sphere_box(glm::vec3 c, float r, glm::vec3 lo, glm::vec3 hi, Hit& h, const std::function<bool(int, float)>& open = nullptr) {
  glm::vec3 q = glm::clamp(c, lo, hi), d = c - q;
  float d2 = glm::dot(d, d);
  if (d2 >= r * r) return false;
  if (d2 > 1e-12f) {
    float l = sqrtf(d2);
    h.n = d / l, h.depth = r - l;
    return true;
  }
  return box_box(c, glm::vec3(r), lo, hi, h, open); // the centre inside: out the nearest face
}

// The deepest overlap of a body at p with the world (ground, level boxes, blocks).
static bool deepest(const PBody& b, glm::vec3 c, const PhysEnv& env, Hit& best) {
  best.depth = 0;
  bool any = false;
  glm::vec3 e = b.ext();
  auto take = [&](const Hit& h) {
    if (h.depth > best.depth) best = h, any = true;
  };
  if (env.ground) {
    float g = env.ground(c.x, c.z);
    if (g > -1e8f) {
      if (b.sphere) {
        float gx = (env.ground(c.x + 0.05f, c.z) - env.ground(c.x - 0.05f, c.z)) / 0.1f, gz = (env.ground(c.x, c.z + 0.05f) - env.ground(c.x, c.z - 0.05f)) / 0.1f;
        glm::vec3 n = normalized(glm::vec3(-gx, 1, -gz));
        float depth = b.r - (c.y - g) * n.y; // the centre's height over the slope's plane, against the radius
        if (depth > 0) take({n, depth});
      } else if (c.y - e.y < g)
        take({UP, g - (c.y - e.y)});
    }
  }
  for (const auto* list : env.solids)
    for (const Solid& s : *list) {
      glm::vec3 se = s.size * 0.5f;
      float reach = (std::max(se.x, se.z) + std::max(e.x, e.z)) * 1.415f; // turned: within a circle round it
      if (fabsf(s.centre.y - c.y) >= se.y + e.y || fabsf(s.centre.x - c.x) >= reach || fabsf(s.centre.z - c.z) >= reach) continue;
      glm::vec3 l = rotated_y(c - s.centre, -s.yaw);
      Hit h;
      // shortcut: a box body meets a turned level box as if both were turned alike (stacks sit on unturned ones); a real box-box test when levels need it
      if (b.sphere ? sphere_box(l, b.r, -se, se, h) : box_box(l, e, -se, se, h)) take({rotated_y(h.n, s.yaw), h.depth});
    }
  if (env.block) {
    glm::ivec3 lo = floor3(c - e), hi = floor3(c + e - glm::vec3(1e-5f));
    for (int y = lo.y; y <= hi.y; y++)
      for (int z = lo.z; z <= hi.z; z++)
        for (int x = lo.x; x <= hi.x; x++) {
          glm::ivec3 cell(x, y, z);
          if (!env.block(cell)) continue;
          auto open = [&](int a, float s) { glm::ivec3 nb = cell; nb[a] += (int)s; return !env.block(nb); };
          Hit h;
          glm::vec3 clo(cell);
          if (b.sphere ? sphere_box(c, b.r, clo, clo + 1.0f, h, open) : box_box(c, e, clo, clo + 1.0f, h, open)) take(h);
        }
  }
  return any;
}

// ---------- loading ----------
std::shared_ptr<Physics> Physics::make(const json& rec) {
  if (!rec.is_object() || !rec.contains("physics") || !rec["physics"].is_object()) return nullptr;
  auto ph = std::make_shared<Physics>();
  Physics& P = *ph;
  P.spec = rec["physics"];
  P.gravity = fnum(P.spec, "gravity", 15);
  json kinds = read_json(Lib::path_of("res://game/physics.json"));
  kinds = kinds.is_object() && kinds.contains("kinds") ? kinds["kinds"] : json::object();
  json own = P.spec.value("kinds", json::object()); // held: a range-for over a temporary's items() reads freed memory
  for (auto& [k, v] : own.items()) kinds[k] = v; // a record's own kinds
  int n = 0;
  for (const json& e : P.spec.value("bodies", json::array())) {
    if (!e.is_object()) continue;
    PBody b;
    b.kind = e.value("kind", "ball");
    json s = kinds.contains(b.kind) && kinds[b.kind].is_object() ? kinds[b.kind] : json::object();
    for (auto& [k, v] : e.items()) s[k] = v;
    b.id = s.value("id", b.kind + (n ? std::to_string(n) : ""));
    b.sphere = s.value("shape", "ball") != "box";
    b.r = fnum(s, "r", 0.3f);
    b.half = vec_or(s, "size", glm::vec3(0.9f)) * 0.5f;
    b.mass = fnum(s, "mass", 1), b.bounce = fnum(s, "bounce", 0.5f), b.friction = fnum(s, "friction", 0.5f), b.roll = fnum(s, "roll", 0.4f);
    b.breaks = fnum(s, "breaks", 0), b.carry = s.value("carry", true);
    b.hp = fnum(s, "hp", 0), b.abs = s.value("abs", false), b.effect = s.value("effect", "fx_puff"), b.drops = s.value("drops", json::array());
    b.start = vec_or(s, "at", glm::vec3(0));
    if (s.contains("model") && s["model"].is_string()) {
      std::string m = s["model"];
      b.model = load_glb(m, s.value("tints", json::object()));
      json side = sidecar(m);
      glm::vec3 size = vec_or(side, "size", glm::vec3(1));
      size = glm::max(size, glm::vec3(0.01f));
      b.draw_scale = b.sphere ? glm::vec3(2 * b.r / std::max({size.x, size.y, size.z})) : b.half * 2.0f / size;
      b.draw_lift = size.y * 0.5f;
    }
    P.bodies.push_back(b), n++;
  }
  for (const json& e : P.spec.value("goals", json::array())) {
    PGoal g;
    g.body = P.find(e.value("body", "")), g.at = vec_or(e, "at", glm::vec3(0)), g.size = vec_or(e, "size", g.size), g.event = e.value("event", "scored");
    P.goals.push_back(g);
  }
  for (const json& e : P.spec.value("joints", json::array())) {
    PJoint j;
    j.a = P.find(e.value("a", "")), j.b = P.find(e.value("b", "")), j.to = vec_or(e, "to", glm::vec3(0));
    if (j.a < 0) continue;
    j.len = fnum(e, "len", glm::distance(P.bodies[j.a].start, j.b >= 0 ? P.bodies[j.b].start : j.to));
    j.breaks = fnum(e, "breaks", 0), j.rod = e.value("rod", false);
    P.joints.push_back(j);
  }
  return ph;
}

int Physics::find(const std::string& id) const {
  for (size_t i = 0; i < bodies.size(); i++)
    if (bodies[i].id == id) return (int)i;
  return -1;
}

void Physics::setup(Game* g) {
  held = -1, scored = 0, steps = 0, kick_t = 0, events.clear(), doing = goal_line = "";
  bool rel = spec.value("relative", false) && g;       // "at" as offsets from where the player starts, on its ground
  glm::vec3 o = rel ? g->player.position : glm::vec3(0);
  auto ground = [&](glm::vec3 p) -> float {             // the ground (or block top) under p, or p.y's own base
    if (!rel) return 0;
    if (g->box) {
      for (int y = (int)floorf(p.y) + 8; y > (int)floorf(p.y) - 24; y--)
        if (g->box->vox.solid({(int)floorf(p.x), y, (int)floorf(p.z)})) return y + 1.0f - o.y;
      return 0;
    }
    return g->has_gen ? g->gen.surface(p.x, p.z) - o.y : 0;
  };
  for (PBody& b : bodies) {
    b.p = b.abs ? b.start : o + b.start, b.p.y += b.abs ? 0 : ground(b.p), b.home = b.p;
    b.v = b.w = glm::vec3(0), b.q = glm::quat(1, 0, 0, 0), b.asleep = b.broken = b.touching = false, b.still = 0, b.taken = 0;
  }
  for (PGoal& gl : goals) gl.at_now = o + gl.at, gl.at_now.y += ground(gl.at_now);
  for (PJoint& j : joints) j.broken = false, j.to_now = o + j.to;
  solids.clear();
}

// ---------- the step ----------
void Physics::_impact(PBody& b, float speed) {
  if (b.breaks > 0 && speed > b.breaks && !b.broken) b.broken = true, events.push_back({"broke", b.id});
}

void Physics::_contacts(PBody& b, const PhysEnv& env, float) {
  for (int it = 0; it < 4; it++) {
    Hit c;
    if (!deepest(b, b.p, env, c)) break;
    b.p += c.n * c.depth, b.touching = true, b.support |= c.n.y > 0.7f;
    float vn = glm::dot(b.v, c.n);
    if (vn >= 0) continue;
    _impact(b, -vn);
    float jn = -vn * (1 + (-vn > 1.0f ? b.bounce : 0.0f)); // slow touches rest instead of bouncing for ever
    b.v += c.n * jn;
    glm::vec3 rc = -c.n * b.r, vc = b.sphere ? b.v + glm::cross(b.w, rc) : b.v, vt = vc - c.n * glm::dot(vc, c.n);
    float lt = glm::length(vt);
    if (lt < 1e-6f) continue;
    if (b.sphere) { // friction at the contact point turns the ball: 2/7 of the slip stops it rolling without slipping
      glm::vec3 dv = -vt / lt * std::min(lt * (2.0f / 7.0f), b.friction * jn);
      b.v += dv, b.w += glm::cross(rc, dv) * (2.5f / (b.r * b.r));
    } else
      b.v -= vt / lt * std::min(lt, b.friction * jn);
  }
}

void Physics::_pair(PBody& a, PBody& b) {
  Hit h; // n from b to a
  if (a.sphere && b.sphere) {
    glm::vec3 d = a.p - b.p;
    float l = glm::length(d), rr = a.r + b.r;
    if (l >= rr) return;
    h.n = l > 1e-6f ? d / l : UP, h.depth = rr - l;
  } else if (a.sphere) {
    if (!sphere_box(a.p, a.r, b.p - b.half, b.p + b.half, h)) return;
  } else if (b.sphere) {
    if (!sphere_box(b.p, b.r, a.p - a.half, a.p + a.half, h)) return;
    h.n = -h.n;
  } else if (!box_box(a.p, a.half, b.p - b.half, b.p + b.half, h))
    return;
  glm::vec3 vr = a.v - b.v;
  float vn = glm::dot(vr, h.n);
  if (a.asleep != b.asleep && -vn > 0.6f) wake(a), wake(b); // a hard knock wakes a sleeper; a soft one rests on it
  bool ka = held >= 0 && &a == &bodies[held], kb = held >= 0 && &b == &bodies[held];
  float ia = ka ? 0 : a.inv(), ib = kb ? 0 : b.inv();
  PBody* low = h.n.y > 0.7f ? &b : h.n.y < -0.7f ? &a : nullptr; // resting on something held up holds like the ground (a stack settles in one pass)
  bool rest = low && (low->support || low->asleep) && -vn < 2.0f;
  if (rest) (low == &a ? ia : ib) = 0, (low == &a ? b : a).support = true;
  float sum = ia + ib;
  if (sum <= 0) return;
  a.p += h.n * (h.depth * ia / sum), b.p -= h.n * (h.depth * ib / sum);
  a.touching = b.touching = true;
  if (vn >= 0) return;
  _impact(a, -vn), _impact(b, -vn);
  float j = -(1 + (-vn > 1.0f ? std::min(a.bounce, b.bounce) : 0.0f)) * vn / sum;
  a.v += h.n * (j * ia), b.v -= h.n * (j * ib);
  glm::vec3 vt = vr - h.n * vn;
  float lt = glm::length(vt);
  if (lt < 1e-6f) return;
  float jt = std::min(lt / sum, sqrtf(a.friction * b.friction) * j);
  a.v -= vt / lt * (jt * ia), b.v += vt / lt * (jt * ib);
}

void Physics::_joints() {
  for (PJoint& j : joints) {
    if (j.broken) continue;
    PBody& A = bodies[j.a];
    PBody* B = j.b >= 0 ? &bodies[j.b] : nullptr;
    if (A.broken || (B && B->broken)) { j.broken = true; continue; }
    glm::vec3 d = A.p - (B ? B->p : j.to_now);
    float l = glm::length(d), err = l - j.len;
    if (l < 1e-6f || (!j.rod && err <= 0)) continue;
    glm::vec3 n = d / l;
    float vn = glm::dot(A.v - (B ? B->v : glm::vec3(0)), n);
    if (j.breaks > 0 && fabsf(vn) > j.breaks) { // yanked harder than it holds (m/s along it)
      j.broken = true, events.push_back({"snapped", A.id});
      continue;
    }
    if (fabsf(err) > 0.01f) wake(A);
    if (B && fabsf(err) > 0.01f) wake(*B);
    float ia = held == j.a ? 0 : A.inv(), ib = B && held != j.b ? B->inv() : 0, sum = ia + ib;
    if (sum <= 0) continue;
    A.p -= n * (err * ia / sum);
    if (B) B->p += n * (err * ib / sum);
    if (j.rod || vn > 0) {
      A.v -= n * (vn * ia / sum);
      if (B) B->v += n * (vn * ib / sum);
    }
  }
}

bool Physics::_supported(const PBody& b, const PhysEnv& env) const {
  Hit h;
  glm::vec3 below = b.p - glm::vec3(0, 0.05f, 0), e = b.ext();
  if (deepest(b, below, env, h)) return true;
  for (const PBody& o : bodies) {
    if (&o == &b || o.broken) continue;
    glm::vec3 d = glm::abs(o.p - below), s = e + o.ext();
    if (d.x < s.x && d.y < s.y && d.z < s.z) return true;
  }
  for (const PJoint& j : joints)
    if (!j.broken && (&bodies[j.a] == &b || (j.b >= 0 && &bodies[j.b] == &b))) return true; // hanging
  return false;
}

void Physics::step(float dt, const PhysEnv& env) {
  steps++;
  float most = 0; // sub-steps: the fastest awake body moves at most half its smallest size in one
  for (const PBody& b : bodies)
    if (!b.broken && !b.asleep) {
      glm::vec3 e = b.ext();
      most = std::max(most, glm::length(b.v) * dt / (0.5f * std::min({e.x, e.y, e.z})));
    }
  int n = std::clamp((int)ceilf(most), 1, MAX_SUB);
  float h = dt / n;
  for (PBody& b : bodies) b.touching = false;
  std::vector<int> ord(bodies.size()); // lowest first, so support climbs a stack
  for (int s = 0; s < n; s++) {
    for (int i = 0; i < (int)ord.size(); i++) ord[i] = i, bodies[i].support = false;
    std::stable_sort(ord.begin(), ord.end(), [&](int x, int y) { return bodies[x].p.y - bodies[x].ext().y < bodies[y].p.y - bodies[y].ext().y; });
    for (int i = 0; i < (int)bodies.size(); i++) {
      PBody& b = bodies[i];
      if (b.broken || b.asleep) continue;
      if (i == held) b.v = limit_length((hold_to - b.p) / dt, 20.0f), b.w *= 0.9f; // carried: drawn to the hands, no gravity
      else {
        b.v.y -= gravity * h;
        if (env.water) env.water(b, h, gravity); // floats or sinks by its density (swim.h)
      }
      b.v = limit_length(b.v, 60.0f); // the speed cap: with MAX_SUB sub-steps a 0.3 m ball still moves under its radius
      b.p += b.v * h;
      if (float wl = glm::length(b.w); b.sphere && wl > 1e-6f) b.q = glm::normalize(glm::angleAxis(wl * h, b.w / wl) * b.q);
    }
    for (int it = 0; it < 3; it++) { // the world, then each pair from the bottom up, then the ropes; the world again last
      for (PBody& b : bodies)
        if (!b.broken && !b.asleep) _contacts(b, env, h);
      if (it == 2) break; // no sub-step ends inside a wall
      for (size_t i = 0; i < ord.size(); i++)
        for (size_t j = i + 1; j < ord.size(); j++) {
          PBody &a = bodies[ord[i]], &b = bodies[ord[j]];
          if (a.broken || b.broken || (a.asleep && b.asleep)) continue;
          glm::vec3 d = glm::abs(a.p - b.p), r = a.ext() + b.ext();
          if (d.x < r.x && d.y < r.y && d.z < r.z) _pair(a, b);
        }
      _joints();
    }
    for (PBody& b : bodies)
      if (b.sphere && b.touching && !b.asleep) { // rolling slows it (and its spin) a little each second
        float k = std::max(0.0f, 1.0f - b.roll * h);
        b.v.x *= k, b.v.z *= k, b.w *= k;
      }
  }
  for (int i = 0; i < (int)bodies.size(); i++) {
    PBody& b = bodies[i];
    if (b.broken) continue;
    if (b.asleep) { // now and then: still lying on something? (what was under it may have gone)
      if ((steps + i) % 30 == 0 && !_supported(b, env)) wake(b);
      continue;
    }
    if (i != held && b.touching && glm::length(b.v) < 0.08f && glm::length(b.w) < 0.4f) b.still += dt;
    else b.still = 0;
    if (b.still > 0.5f) b.asleep = true, b.v = b.w = glm::vec3(0);
    if (b.p.y < -200) b.p = b.home, b.v = b.w = glm::vec3(0); // fell out of the world
  }
}

int Physics::awake() const {
  int n = 0;
  for (const PBody& b : bodies) n += !b.broken && !b.asleep;
  return n;
}

// ---------- what hits them ----------
int Physics::strike(glm::vec3 at, float r, glm::vec3 vel, float mass) {
  int hits = 0;
  for (int i = 0; i < (int)bodies.size(); i++) {
    PBody& b = bodies[i];
    if (b.broken || i == held) continue;
    Hit h;
    if (b.sphere) {
      glm::vec3 d = b.p - at;
      float l = glm::length(d);
      if (l >= r + b.r) continue;
      h.n = l > 1e-6f ? d / l : UP, h.depth = r + b.r - l;
    } else if (sphere_box(at, r, b.p - b.half, b.p + b.half, h))
      h.n = -h.n; // from the striker into the box
    else
      continue;
    wake(b);
    b.p += h.n * h.depth;
    float vr = glm::dot(vel - b.v, h.n);
    if (vr > 0) {
      _impact(b, vr);
      float j = (1 + b.bounce) * vr / (1.0f / b.mass + (mass > 0 ? 1.0f / mass : 0.0f));
      b.v += h.n * (j / b.mass);
    }
    hits++;
  }
  return hits;
}

// ---------- breakable_containers: hits break bodies with "hp" ----------
bool Physics::hurt(Game& g, int i, float dmg) {
  if (i < 0 || i >= (int)bodies.size() || bodies[i].broken || bodies[i].hp <= 0) return false;
  PBody& b = bodies[i];
  g.sfx("hit_heavy");
  if ((b.taken += dmg) < b.hp) return false;
  b.broken = true;
  if (held == i) held = -1;
  smashed(g, b);
  g.happened("broke", b.id); // as an impact's break (tick reports those), so "/ev/broke" counts both
  return true;
}

int Physics::hit_in(Game& g, glm::vec3 at, float r, float dmg) {
  int n = 0;
  for (int i = 0; i < (int)bodies.size(); i++)
    if (!bodies[i].broken && bodies[i].hp > 0 && glm::distance(bodies[i].p, at) < r + glm::length(bodies[i].ext())) n += hurt(g, i, dmg);
  return n;
}

float Physics::shot(Game& g, glm::vec3 from, glm::vec3 dir, float len, float dmg) {
  int best = -1;
  float t = len;
  for (int i = 0; i < (int)bodies.size(); i++) {
    const PBody& b = bodies[i];
    glm::vec3 at, e = b.ext();
    if (!b.broken && b.hp > 0 && ray_box(b.p - e, e * 2.0f, from, dir, at) && glm::distance(from, at) < t) t = glm::distance(from, at), best = i;
  }
  if (best >= 0) hurt(g, best, dmg);
  return t;
}

int Physics::target(const Game& g, float range, bool money_only) const {
  int k = -1;
  float best = range;
  for (int i = 0; i < (int)bodies.size(); i++) {
    const PBody& b = bodies[i];
    float d = glm::length(hz(b.p - g.player.position));
    if (b.broken || b.hp <= 0 || d >= best || fabsf(b.p.y - g.player.position.y) > 2.5f) continue;
    bool money = false;
    for (auto& x : b.drops) money |= x.is_array() && !x.empty() && x[0] == "money";
    if (!money_only || money) best = d, k = i;
  }
  return k;
}

void Physics::smashed(Game& g, const PBody& b) {
  if (!fx_spawn(g.level, b.effect, b.p) && g.arena) g.arena->mobs._puff(b.p); // the effect model when there is one (world.h), else the puff
  if (g.arena && !b.drops.empty()) g.arena->spill(b.drops, b.p);
}

bool Physics::kick(int i, glm::vec3 dir, float speed, float lift) {
  if (i < 0 || i >= (int)bodies.size() || bodies[i].broken) return false;
  PBody& b = bodies[i];
  if (i == held) held = -1;
  float k = std::min(1.0f, fnum(spec.value("kick", json::object()), "mass", 5) / b.mass); // a heavy thing hardly moves
  wake(b);
  b.v += (normalized(hz(dir)) * speed + UP * lift) * k;
  if (b.sphere) b.w = glm::cross(UP, hz(b.v)) / b.r; // it leaves rolling
  _impact(b, speed * k);
  events.push_back({"kicked", b.id});
  return true;
}

int Physics::nearest(glm::vec3 from, glm::vec3 facing, float reach, bool carry_only) const {
  int best = -1;
  float bd = INFF, carry_max = fnum(spec.value("carry", json::object()), "max", 25);
  for (int i = 0; i < (int)bodies.size(); i++) {
    const PBody& b = bodies[i];
    if (b.broken || i == held || (carry_only && (!b.carry || b.mass > carry_max))) continue;
    glm::vec3 d = hz(b.p - from), e = b.ext();
    float gap = glm::length(d) - std::max(e.x, e.z) - 0.3f;
    if (b.p.y + e.y < from.y - 0.3f || b.p.y - e.y > from.y + 2.0f || gap > reach) continue;
    if (gap > 0.2f && glm::dot(normalized(d), facing) < 0.3f) continue; // behind, unless right at the feet
    if (gap < bd) bd = gap, best = i;
  }
  return best;
}

bool Physics::grab(int i) {
  if (i < 0 || i >= (int)bodies.size() || bodies[i].broken || !bodies[i].carry) return false;
  held = i, wake(bodies[i]);
  events.push_back({"carried", bodies[i].id});
  return true;
}

void Physics::release(glm::vec3 vel) {
  if (held < 0) return;
  bodies[held].v = vel, wake(bodies[held]);
  held = -1;
}

// ---------- in a game ----------
PhysEnv Physics::env(Game& g) const {
  PhysEnv e;
  if (g.test_ground) e.ground = g.test_ground;
  else if (g.has_gen) e.ground = [&g](float x, float z) { return g.gen.surface(x, z); };
  e.solids.push_back(&g.level.solids);
  if (g.has_gen) { // the chunks round each awake body (an asleep one never asks)
    std::set<Chunk> near;
    for (const PBody& b : bodies)
      if (!b.broken && !b.asleep) {
        Chunk c = g.gen.chunk_of(b.p);
        for (int dz = -1; dz <= 1; dz++)
          for (int dx = -1; dx <= 1; dx++) near.insert({c.first + dx, c.second + dz});
      }
    for (const Chunk& c : near)
      if (auto it = g.gen.chunks.find(c); it != g.gen.chunks.end()) e.solids.push_back(&it->second.solids);
  }
  if (g.box) e.block = [&g, wat = g.swim ? g.box->vox.ids.at("water") : -9](glm::ivec3 c) { return g.box->vox.solid(c) && g.box->vox.get_block(c) != wat; }; // deep water is no floor (swim.h)
  if (g.swim) e.water = [&g](PBody& b, float h, float grav) { g.swim->buoy(g, b, h, grav); };
  return e;
}

static glm::vec3 facing(const Game& g) { return g.fp ? glm::vec3(-sinf(g.yaw), 0, -cosf(g.yaw)) : glm::vec3(sinf(g.body_yaw), 0, cosf(g.body_yaw)); }
static glm::vec3 aiming(const Game& g) { return g.fp ? glm::vec3(-sinf(g.yaw) * cosf(g.pitch), sinf(g.pitch), -cosf(g.yaw) * cosf(g.pitch)) : facing(g); }

glm::vec3 Physics::hold_at(const Game& g) const {
  glm::vec3 e = held >= 0 ? bodies[held].ext() : glm::vec3(0.3f);
  return g.player.position + UP * (g.fp ? Game::EYE - 0.35f : 1.1f) + facing(g) * (0.3f + std::max(e.x, e.z) + 0.45f);
}

void Physics::tick(Game& g, float dt) {
  events.clear();
  kick_t -= dt;
  const json kk = spec.value("kick", json::object()), ck = spec.value("carry", json::object()), tk = spec.value("throw", json::object()), pk = spec.value("push", json::object());
  glm::vec3 pp = g.player.position, pv = g.box ? g.box->vel : g.player.velocity, face = facing(g);
  float H = g.box ? Sandbox::TALL : 1.7f, R = 0.3f;
  if (!g.ai && !g.typing && g.keys) { // the human: Q kicks or throws, G picks up or puts down
    auto press = [&](const json& k, const char* action) { return k.contains("key") ? g.keys[SDL_GetScancodeFromName(k.value("key", "").c_str())] != 0 : g.held(action); }; // its own "key", else the key table's
    bool q = press(kk, "kick"), gk = press(ck, "carry");
    if (gk && !g_was) {
      if (held >= 0) release(pv);
      else grab(nearest(pp, face, fnum(ck, "reach", 2.2f), true));
    }
    if (q && !q_was && kick_t <= 0) {
      if (held >= 0) {
        int i = held;
        release(pv + aiming(g) * fnum(tk, "speed", 10) + UP * fnum(tk, "lift", 3));
        events.push_back({"thrown", bodies[i].id});
      } else if (int i = nearest(pp, face, fnum(kk, "reach", 0.9f), false); i >= 0)
        kick(i, bodies[i].p - pp, fnum(kk, "speed", 11), fnum(kk, "lift", 3));
      kick_t = 0.3;
    }
    q_was = q, g_was = gk;
  }
  // the player's body pushes what it walks into: a box as fast as it walks (slower if heavy), a ball a little faster
  float speed = fnum(g.rec.value("mover", json::object()), "speed", 4), push_max = fnum(pk, "max", 100), push_mass = fnum(pk, "mass", 20);
  for (int i = 0; i < (int)bodies.size(); i++) {
    PBody& b = bodies[i];
    glm::vec3 e = b.ext();
    if (b.broken || i == held || b.mass > push_max || b.p.y + e.y < pp.y + 0.05f || b.p.y - e.y > pp.y + H) continue; // stood on, or overhead
    glm::vec3 q = b.sphere ? b.p : glm::clamp(pp, b.p - b.half, b.p + b.half), d = hz(q - pp);
    float l = glm::length(d), gap = l - (b.sphere ? b.r : 0) - R;
    if (gap > 0.06f) continue;
    glm::vec3 n = l > 1e-4f ? d / l : normalized(hz(b.p - pp));
    float push = std::max(glm::dot(hz(pv), n), glm::dot(hz(g.want) * speed, n)) * std::min(1.0f, push_mass / b.mass) * (b.sphere ? 1.2f : 1.0f);
    if (push <= 0.05f) continue;
    if (gap < 0) b.p -= n * gap; // the body gives way, never the player
    if (float vn = glm::dot(b.v, n); vn < push) b.v += n * (push - vn), wake(b);
  }
  hold_to = hold_at(g);
  step(dt, env(g));
  if (held >= 0 && glm::distance(bodies[held].p, hold_to) > 2.5f) release(bodies[held].v); // caught on something: let go
  for (PGoal& gl : goals) // a body in a goal scores and goes back to its start
    for (int i = 0; i < (int)bodies.size(); i++) {
      PBody& b = bodies[i];
      if (b.broken || (gl.body >= 0 && gl.body != i) || glm::any(glm::greaterThan(glm::abs(b.p - gl.at_now), gl.size * 0.5f))) continue;
      scored++, events.push_back({gl.event, b.id});
      if (held == i) held = -1;
      b.p = b.home, b.v = b.w = glm::vec3(0), b.asleep = false;
      std::string say = to_upper(gl.event) + "! " + std::to_string(scored);
      if (g.box) g.box->tell(say);
      else g.hud = say, g.hud_t = 2.0f;
    }
  solids.clear();
  if (!g.box)
    for (int i = 0; i < (int)bodies.size(); i++)
      if (!bodies[i].broken && i != held && (!bodies[i].sphere || bodies[i].mass > push_max)) // a ball too heavy to push stops the body as a cube
        solids.push_back({bodies[i].p, bodies[i].ext() * 2.0f, 0});
  for (auto& [e, id] : events) {
    if (e == "broke" && find(id) >= 0) smashed(g, bodies[find(id)]); // an impact's break: its effect and drops too
    g.happened(e, id);
  }
}

// ---------- the auto-player ----------
// breakable_containers: the body the auto-player's goal wants broken (a break; money: one with money in it), else a
// money one beside its way; -1 none, or while it fights or picks something up
int Physics::wanted(Game& g) const {
  if (!g.arena || !g.arena->doing.empty() || (g.loot && !g.loot->doing.empty())) return -1;
  std::string a = Ach::aim(g);
  if (a.rfind("/ev/broke", 0) == 0) return target(g, 60, false);
  bool money = a == "/money" || a.rfind("/got/money", 0) == 0 || (g.pack && g.pack->short_of_money(g));
  return target(g, money ? 60.0f : 3.5f, true);
}

glm::vec3 Physics::aim(Game& g, glm::vec3 fallback) const {
  int k = wanted(g);
  return k >= 0 ? bodies[k].p : fallback;
}

glm::vec3 Physics::bot(Game& g, glm::vec3 want) {
  doing = goal_line = "";
  if (int k = wanted(g); k >= 0) { // walk up to it (the path goes there: aim) and swing until it breaks
    const PBody& b = bodies[k];
    glm::vec3 to = hz(b.p - g.player.position);
    float reach = g.arena->melee ? g.arena->melee->weapon.reach : fnum(g.arena->spec.value("hit", json::object()), "reach", 2.2f), d = glm::length(to);
    goal_line = "break the " + b.id + " for what is in it";
    if (d - std::max(b.half.x, b.half.z) < reach * 0.8f) {
      g.body_yaw = atan2f(to.x, to.z), doing = "swing at the " + b.id + " to break it";
      if (g.fp) g.yaw = atan2f(-to.x, -to.z); // the first-person facing (melee.h, combat.h facing)
      if (g.arena->melee) g.arena->melee->bot_swing = true;
      else g.arena->strike(normalized(to));
      return glm::vec3(0);
    }
    doing = "walk to the " + b.id + " " + std::to_string((int)d) + " m away to break it";
    return d < 4 ? normalized(to) : want;
  }
  if (goals.empty() && Ach::aim(g).rfind("/ev/broke", 0) == 0) { // an achievement asks for a broken prop: carry the nearest and smash it down
    int k = -1;
    for (int j = 0; j < (int)bodies.size(); j++)
      if (!bodies[j].broken && bodies[j].breaks > 0 && bodies[j].carry && (k < 0 || glm::length(hz(bodies[j].p - g.player.position)) < glm::length(hz(bodies[k].p - g.player.position)))) k = j;
    if (k < 0) return want;
    goal_line = "break the " + bodies[k].id;
    if (held == k) return doing = "smash the " + bodies[k].id + " down", release(facing(g) * 3.0f - UP * (bodies[k].breaks + 4)), glm::vec3(0);
    doing = "walk to the " + bodies[k].id + " and pick it up to smash it";
    if (nearest(g.player.position, normalized(hz(bodies[k].p - g.player.position)), fnum(spec.value("carry", json::object()), "reach", 2.2f), true) == k) grab(k);
    return normalized(hz(bodies[k].p - g.player.position));
  }
  if (goals.empty()) return want;
  const PGoal& gl = goals[0];
  int i = gl.body;
  if (i < 0) i = nearest(g.player.position, facing(g), INFF, false);
  if (i < 0 || bodies[i].broken) return want;
  PBody& b = bodies[i];
  glm::vec3 P = g.player.position, to_goal = hz(gl.at_now - b.p);
  float carry_max = fnum(spec.value("carry", json::object()), "max", 25);
  goal_line = "get the " + b.id + " to the goal (" + std::to_string(scored) + " so far)";
  auto go = [&](glm::vec3 at) { return normalized(hz(at - P)); };
  int left = (int)glm::length(to_goal);
  if (!b.sphere && b.carry && b.mass <= carry_max) { // carry it there
    if (held == i) {
      doing = "carry the " + b.id + " to the goal, " + std::to_string(left) + " m to go";
      return go(gl.at_now);
    }
    if (held >= 0) release(g.player.velocity);
    doing = "walk to the " + b.id + " and pick it up";
    if (nearest(P, go(b.p), fnum(spec.value("carry", json::object()), "reach", 2.2f), true) == i) grab(i);
    return go(b.p);
  }
  // kick it there: get behind it on the line to the goal (round it if on the wrong side), then kick
  glm::vec3 dir = normalized(to_goal), side = glm::cross(UP, dir), from = hz(P - b.p);
  float behind_d = b.r + 0.3f + 0.45f; // out of touch, so lining up never dribbles it
  glm::vec3 aim = b.p - dir * behind_d;
  if (glm::dot(normalized(from), dir) > -0.5f) { // on the goal's side or beside it: walk round
    aim = b.p + side * (glm::dot(from, side) < 0 ? -1.0f : 1.0f) * (b.r + 1.0f) - dir * (b.r + 0.6f);
    doing = "walk round the " + b.id + " to get behind it";
    return go(aim);
  }
  if (glm::length(hz(aim - P)) > 0.3f) {
    doing = "line up behind the " + b.id + ", " + std::to_string(left) + " m from the goal";
    return go(aim);
  }
  if (kick_t <= 0) {
    const json kk = spec.value("kick", json::object());
    kick(i, dir, fnum(kk, "speed", 11), fnum(kk, "lift", 3)), kick_t = 0.6;
  }
  doing = "kick the " + b.id + " at the goal, " + std::to_string(left) + " m";
  return dir;
}

// ---------- drawing and the live rebuild ----------
void Physics::draw() const {
  for (const PBody& b : bodies) {
    if (b.broken || !b.model) continue;
    glm::mat4 at = glm::translate(glm::mat4(1), b.p) * glm::mat4_cast(b.q);
    model_draw(*b.model, glm::translate(glm::scale(at, b.draw_scale), glm::vec3(0, -b.draw_lift, 0)));
  }
}

json Physics::save() const {
  json bs = json::array(), js = json::array();
  for (const PBody& b : bodies)
    bs.push_back({b.p.x, b.p.y, b.p.z, b.v.x, b.v.y, b.v.z, b.w.x, b.w.y, b.w.z, b.q.w, b.q.x, b.q.y, b.q.z, b.asleep, b.broken, b.still, b.home.x, b.home.y, b.home.z});
  for (const PJoint& j : joints) js.push_back(j.broken);
  return {{"bodies", bs}, {"joints", js}, {"held", held}, {"scored", scored}, {"steps", steps}, {"kick_t", kick_t}};
}

void Physics::load(const json& j) {
  for (size_t i = 0; i < bodies.size() && i < j["bodies"].size(); i++) {
    const json& x = j["bodies"][i];
    PBody& b = bodies[i];
    b.p = {x[0], x[1], x[2]}, b.v = {x[3], x[4], x[5]}, b.w = {x[6], x[7], x[8]}, b.q = glm::quat(x[9].get<float>(), x[10].get<float>(), x[11].get<float>(), x[12].get<float>());
    b.asleep = x[13], b.broken = x[14], b.still = x[15], b.home = {x[16], x[17], x[18]};
  }
  for (size_t i = 0; i < joints.size() && i < j["joints"].size(); i++) joints[i].broken = j["joints"][i];
  held = j["held"], scored = j["scored"], steps = j["steps"], kick_t = j["kick_t"];
}
