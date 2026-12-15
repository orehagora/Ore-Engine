// Base traversal (traverse.h says what a record turns on). Numbers and names in the record, behaviour here.
#include "traverse.h"
#include "achievements.h"
#include "combat.h"
#include "extras_h.h"
#include "game.h"
#include "gdmath.h"
#include "gl.h"
#include "log.h"
#include "ps1.h"
#include "units/air_jump.h"
#include <algorithm>
#include <cmath>
#include <functional>
#include <queue>
#include <unordered_map>
using nlohmann::json;
using namespace gd;

static constexpr int N = Game::MAP;
static constexpr float NONE = -1e9f, DT = 1.0f / 60;
static float num(const json& j, const char* k, float fb) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<float>() : fb; }
static glm::vec3 p3(const json& a) { return {a[0].get<float>(), a[1].get<float>(), a[2].get<float>()}; }
static glm::vec2 xz(glm::vec3 v) { return {v.x, v.z}; }
static float flat(glm::vec3 a, glm::vec3 b) { return glm::length(xz(a) - xz(b)); }
static bool has(float h) { return h > NONE * 0.5f; }
static glm::vec3 limit_length(glm::vec3 v) { float n = glm::length(v); return n > 1 ? v / n : v; }
static const int DX[8] = {0, 1, 0, -1, 1, 1, -1, -1}, DZ[8] = {-1, 0, 1, 0, -1, 1, 1, -1};

std::shared_ptr<Trav> Trav::make(const json& rec) {
  if (!rec.is_object() || !rec.contains("traverse") || !rec["traverse"].is_object() || rec.value("genre", "") == "Block sandbox") return nullptr;
  auto t = std::make_shared<Trav>();
  t->cfg = rec["traverse"];
  return t;
}

void Trav::setup(Game& g) {
  const json& m = g.rec.value("mover", json::object());
  float speed = num(m, "speed", 4) * 0.9f, grav = num(m, "gravity", 22), j1 = num(m, "jump", 1);
  const auto air = AirJump::config(g.rec, {static_cast<int>(num(cfg, "jumps", 1)) - 1, num(cfg, "air_jump", j1)});
  jumps = air.count + 1, air_h = air.height, air_used = 0;
  check = g.rec.contains("start") ? p3(g.rec["start"]) : glm::vec3(0);
  rails.clear(), rail_speed.clear(), anchors.clear();
  for (auto& r : cfg.value("rails", json::array())) {
    std::vector<glm::vec3> pts;
    for (auto& p : r.value("points", json::array())) pts.push_back(p3(p));
    if (pts.size() >= 2) rails.push_back(pts), rail_speed.push_back(num(r, "speed", 9));
  }
  if (g.rec.contains("swing") && g.rec["swing"].is_object())
    for (auto& a : g.rec["swing"].value("anchors", json::array())) anchors.push_back(p3(a["at"]));
  // what each move clears, from the mover's own numbers (the auto-player's jump links)
  bool glide = cfg.contains("glide");
  float fall = num(cfg.value("glide", json::object()), "fall", 1.5f), gs = std::max(speed, num(cfg.value("glide", json::object()), "speed", speed / 0.9f) * 0.9f);
  for (int how = JUMP; how <= GLIDE; how++)
    for (int i = 0; i < 64; i++) {
      reach_t[how][i] = -1;
      if ((how >= DOUBLE && jumps < 2) || (how == GLIDE && !glide)) continue;
      float dh = i / 4.0f - 12, y = 0, vy = sqrtf(2 * grav * j1), x = 0, top = 0;
      bool second = false;
      for (int s = 0; s < 900; s++) {
        if (how >= DOUBLE && !second && vy <= 0.5f) vy = sqrtf(2 * grav * air_h), second = true;
        vy -= grav * DT;
        bool gl = how == GLIDE && second && vy < 0;
        if (gl) vy = std::max(vy, -fall);
        x += (gl ? gs : speed) * DT, y += vy * DT, top = std::max(top, y);
        if (vy < 0 && y <= dh) { reach_t[how][i] = x; break; }
      }
      peak[how] = std::max(peak[how], top);
    }
}

float Trav::reach(int how, float dh) const {
  int i = (int)ceilf((dh + 12) * 4);
  return i < 0 ? reach_t[how][0] : i > 63 ? -1 : reach_t[how][i];
}

// ---------- the mover ----------
bool Trav::grind(Game& g, float dt) {
  rail_cd -= dt;
  Body& b = g.player;
  bool held = g.want.y > 0;
  if (rail < 0) { // caught by a rail under the feet while falling onto it
    if (rail_cd > 0 || b.on_floor || b.velocity.y > 0.5f) return false;
    for (int r = 0; r < (int)rails.size() && rail < 0; r++)
      for (int s = 0; s + 1 < (int)rails[r].size(); s++) {
        glm::vec3 a = rails[r][s], c = rails[r][s + 1];
        glm::vec2 d = xz(c) - xz(a);
        float t = std::clamp(glm::dot(xz(b.position) - xz(a), d) / std::max(1e-4f, glm::dot(d, d)), 0.0f, 1.0f);
        glm::vec3 q = glm::mix(a, c, t);
        if (flat(q, b.position) > 0.6f || b.position.y < q.y - 0.35f || b.position.y > q.y + 0.6f) continue;
        rail = r, rail_seg = s, rail_s = t;
        float along = glm::dot(glm::vec2(b.velocity.x, b.velocity.z), d);
        float to_start = glm::distance(q, rails[r].front()), to_end = glm::distance(q, rails[r].back()); // shortcut: straight-line to the ends, fine for gently bent rails
        rail_dir = to_start < 2 ? 1 : to_end < 2 ? -1 : fabsf(along) > 0.1f ? (along > 0 ? 1 : -1) : (to_start < to_end ? 1 : -1); // landed by an end: away from it
        grinds++, g.sfx("land"), g.happened("grind", std::to_string(r));
        break;
      }
    if (rail < 0) return false;
    was_held = held;
  }
  const auto& P = rails[rail];
  float speed = rail_speed[rail];
  glm::vec3 a = P[rail_seg], c = P[rail_seg + 1];
  rail_s += rail_dir * speed * dt / std::max(0.01f, glm::distance(a, c));
  while (rail_s > 1 && rail_seg + 2 < (int)P.size()) rail_s -= 1, rail_seg++; // shortcut: the overshoot carries on at the next segment's scale
  while (rail_s < 0 && rail_seg > 0) rail_s += 1, rail_seg--;
  a = P[rail_seg], c = P[rail_seg + 1];
  glm::vec3 along = normalized(c - a) * (float)rail_dir;
  bool pressed = held && !was_held, end = rail_s > 1 || rail_s < 0;
  was_held = held;
  if (pressed || end) { // off: a jump (sideways with A / D: a rail switch), or thrown off its end
    float grav = num(g.rec.value("mover", json::object()), "gravity", 22);
    glm::vec3 side = glm::normalize(glm::cross(along, glm::vec3(0, 1, 0)) + glm::vec3(1e-6f, 0, 0));
    b.velocity = along * speed + glm::vec3(0, pressed ? sqrtf(2 * grav * num(g.rec.value("mover", json::object()), "jump", 1)) : 2.0f, 0) + side * glm::dot(glm::vec3(g.want.x, 0, g.want.z), side) * 5.0f;
    b.position = glm::mix(a, c, std::clamp(rail_s, 0.0f, 1.0f)) + glm::vec3(0, 0.05f, 0);
    rail = -1, rail_cd = 0.3f, air_used = 0;
    if (pressed) g.sfx("jump");
    return false;
  }
  b.position = glm::mix(a, c, rail_s), b.velocity = along * speed, b.on_floor = false;
  return true;
}

void Trav::air(Game& g, glm::vec3& v, float gravity, float dt) {
  bool held = g.want.y > 0, pressed = held && !was_held;
  was_held = held;
  if (g.player.on_floor) { air_used = 0, gliding = false; return; }
  if (pressed && gravity > 0 && AirJump::spend(air_used, jumps - 1)) {
    gliding = false;
    v.y = sqrtf(2 * gravity * air_h);
    g.sfx("jump"), g.happened("double_jump", "");
    return;
  }
  const bool now = glide(g, v, cfg.value("glide", json()), held, dt);
  if (now && !gliding) g.happened("glide", "");
  gliding = now;
}

bool Trav::glide(Game& g, glm::vec3& v, const json& gl, bool held, float dt, const glm::vec3* want) {
  if (!gl.is_object() || !held || v.y >= 0) return false;
  v.y = std::max(v.y, -num(gl, "fall", 1.5f));
  const glm::vec3 w = want ? *want : g.want;
  glm::vec3 d = limit_length(glm::vec3(w.x, 0, w.z));
  float gs = num(gl, "speed", 5), acc = num(g.rec.value("mover", json::object()), "accel", 30);
  if (glm::length(d) > 0.1f) v.x = move_toward(v.x, d.x * gs, acc * dt), v.z = move_toward(v.z, d.z * gs, acc * dt);
  return true;
}

void Trav::after(Game& g) {
  Body& b = g.player;
  float r = num(cfg, "checkpoint_r", 2.5f);
  if (b.on_floor) last_floor = b.position;
  if (b.on_floor)
    for (auto& c : cfg.value("checkpoints", json::array()))
      if (glm::vec3 p = p3(c); glm::distance(p, b.position) < r && p != check) check = p, g.happened("checkpoint", "");
  if (g.arena) // a creature knocked off the island is gone (else the auto-player aims at it below the edge for ever)
    for (size_t i = 0; i < g.arena->mobs.live.size(); i++)
      if (MobP c = g.arena->mobs.live[i]; c->mode != "dead" && c->p.y < num(cfg, "kill_y", -6)) g.arena->mobs.hurt(c, 1e6f, c->p, false);
  if (b.position.y >= num(cfg, "kill_y", -6)) return;
  falls++, g.falls++;
  log_line("traverse: fell at %.1f %.1f (last on floor %.1f %.1f %.1f), back at the checkpoint", b.position.x, b.position.z, last_floor.x, last_floor.y, last_floor.z);
  b.position = check + glm::vec3(0, 0.1f, 0), b.velocity = glm::vec3(0);
  rail = -1, hop = -1, swing_cmd = -1, route.clear(), plan_t = 0;
  if (g.xh) g.xh->sw_on = false, g.xh->glide = false;
  if (int d = (int)num(cfg, "fall_damage", 0); d > 0 && g.arena) g.arena->life.hurt(d);
  g.sfx("hurt"), g.happened("fell", "");
  g.hud = "FELL: BACK AT THE CHECKPOINT", g.hud_t = 1.5f;
}

// ---------- the map ----------
float Trav::floor_at(const Game& g, glm::vec3 p) const {
  float best = NONE;
  for (const Solid& s : g.level.solids) {
    float top = s.centre.y + s.size.y * 0.5f;
    if (s.centre.y < -100 || top > p.y + 0.15f || top <= best) continue;
    glm::vec3 l = rotated_y(p - s.centre, -s.yaw);
    if (fabsf(l.x) <= s.size.x * 0.5f && fabsf(l.z) <= s.size.z * 0.5f) best = top;
  }
  for (const Slope& s : g.level.slopes)
    if (float f = slope_floor(s, p.x, p.z); f <= p.y + 0.5f) best = std::max(best, f); // a ramp rising ahead is floor too
  return best;
}

struct Link { int from, to, how, which; float y; };
static std::vector<Link> g_links; // shortcut: one auto-player per process (the game worker's), rebuilt with the map
static std::unordered_multimap<int, int> g_link_at;

void Trav::build(Game& g) {
  glm::vec3 me = g.player.position;
  org = glm::ivec2((int)floorf(me.x), (int)floorf(me.z)) - N / 2;
  h.assign(N * N, NONE), shut.assign(N * N, 0), ramp.assign(N * N, 0);
  std::vector<const Solid*> ss;
  for (const Solid& s : g.level.solids) if (s.centre.y > -100) ss.push_back(&s);
  std::sort(ss.begin(), ss.end(), [](const Solid* a, const Solid* b) { return a->centre.y + a->size.y * 0.5f < b->centre.y + b->size.y * 0.5f; });
  auto cells = [&](const Solid& s, float pad, const std::function<void(int, float)>& fn) {
    float c = fabsf(cosf(s.yaw)), sn = fabsf(sinf(s.yaw)), hx = s.size.x * 0.5f, hz = s.size.z * 0.5f;
    float ex = c * hx + sn * hz + pad, ez = sn * hx + c * hz + pad;
    for (int z = (int)floorf(s.centre.z - ez); z <= (int)floorf(s.centre.z + ez); z++)
      for (int x = (int)floorf(s.centre.x - ex); x <= (int)floorf(s.centre.x + ex); x++) {
        int gx = x - org.x, gz = z - org.y;
        if (gx < 0 || gz < 0 || gx >= N || gz >= N) continue;
        glm::vec3 l = rotated_y(glm::vec3(x + 0.5f, 0, z + 0.5f) - s.centre, -s.yaw);
        float d = glm::length(glm::vec2(l.x, l.z) - glm::vec2(std::clamp(l.x, -hx, hx), std::clamp(l.z, -hz, hz)));
        if (d <= pad) fn(gz * N + gx, d);
      }
  };
  for (const Solid* s : ss) { // floors: the highest top over each cell centre, things far overhead left out
    float top = s->centre.y + s->size.y * 0.5f, bottom = s->centre.y - s->size.y * 0.5f;
    cells(*s, 0, [&](int i, float) { if (!has(h[i]) || bottom <= h[i] + 1.7f) h[i] = std::max(h[i], top); });
  }
  for (const Slope& r : g.level.slopes) {
    float e = std::max(r.width, r.run);
    for (int z = (int)floorf(r.p.z - e); z <= (int)floorf(r.p.z + e); z++)
      for (int x = (int)floorf(r.p.x - e); x <= (int)floorf(r.p.x + e); x++) {
        int gx = x - org.x, gz = z - org.y;
        if (gx < 0 || gz < 0 || gx >= N || gz >= N) continue;
        if (float f = slope_floor(r, x + 0.5f, z + 0.5f); has(f) && f >= h[gz * N + gx] - 0.05f) h[gz * N + gx] = f, ramp[gz * N + gx] = 1;
      }
  }
  for (const Solid* s : ss) { // the body's room: a cell centre within its radius of a wall is shut (a 2 m opening stays open)
    float top = s->centre.y + s->size.y * 0.5f, bottom = s->centre.y - s->size.y * 0.5f;
    cells(*s, 0.3f, [&](int i, float d) { if (d > 0 && has(h[i]) && !ramp[i] && top > h[i] + 0.2f && bottom < h[i] + 1.7f) shut[i] = 1; });
  }
  float kill = num(cfg, "kill_y", -6);
  for (float& f : h) if (f < kill + 0.3f) f = NONE;
  // rail and swing links
  g_links.clear(), g_link_at.clear();
  auto walkable = [&](int i) { return i >= 0 && has(h[i]) && !shut[i]; };
  auto cell = [&](glm::vec2 p) { int x = (int)floorf(p.x) - org.x, z = (int)floorf(p.y) - org.y; return x < 0 || z < 0 || x >= N || z >= N ? -1 : z * N + x; };
  auto centre = [&](int i) { return glm::vec2(i % N + org.x + 0.5f, i / N + org.y + 0.5f); };
  auto nearest = [&](glm::vec2 p, float within, float below) { // the walkable cell nearest p with its floor at most `below`
    int best = -1;
    float bd = within;
    for (int dz = -3; dz <= 3; dz++)
      for (int dx = -3; dx <= 3; dx++) {
        int i = cell(p + glm::vec2(dx, dz));
        if (walkable(i) && h[i] <= below + 0.05f && glm::length(centre(i) - p) < bd) bd = glm::length(centre(i) - p), best = i;
      }
    return best;
  };
  float jump_up = peak[jumps >= 2 ? DOUBLE : JUMP] - 0.25f;
  for (int r = 0; r < (int)rails.size(); r++)
    for (int e = 0; e < 2; e++) {
      const auto& P = rails[r];
      glm::vec3 s = e ? P.back() : P.front(), t = e ? P.front() : P.back(), t_in = e ? P[1] : P[P.size() - 2];
      int from = nearest(xz(s), 2.5f, s.y), to = nearest(xz(t) + glm::normalize(xz(t) - xz(t_in) + glm::vec2(1e-6f)) * 1.5f, 3.0f, t.y);
      if (from >= 0 && to >= 0 && s.y - h[from] < jump_up) g_links.push_back({from, to, RAIL, r * 2 + e, s.y});
    }
  float sw_reach = g.rec.contains("swing") ? num(g.rec["swing"], "reach", 14) : 14;
  for (int k = 0; k < (int)anchors.size(); k++)
    for (int d8 = 0; d8 < 8; d8++) {
      glm::vec2 d = glm::normalize(glm::vec2((float)DX[d8], (float)DZ[d8])), A = xz(anchors[k]);
      int a = -1, b = -1, between = 0;
      for (int s = 1; s <= 10 && a < 0; s++) if (int i = cell(A - d * (float)s); walkable(i)) a = i;
      for (int s = 1; s <= 12 && b < 0; s++) if (int i = cell(A + d * (float)s); walkable(i)) b = i; else between++;
      if (a < 0 || b < 0 || !between || fabsf(h[b] - h[a]) > 1.5f || anchors[k].y < h[a] + 2.2f) continue;
      if (glm::length(anchors[k] - glm::vec3(centre(a).x, h[a], centre(a).y)) > sw_reach) continue;
      g_links.push_back({a, b, SWING, k, anchors[k].y});
    }
  for (int i = 0; i < (int)g_links.size(); i++) g_link_at.insert({g_links[i].from, i});
}

std::vector<Trav::Hop> Trav::path(const Game& g, glm::vec3 from, glm::vec3 to, bool hops) {
  if (h.size() != (size_t)N * N) return {};
  auto cell = [&](glm::vec2 p) { int x = (int)floorf(p.x) - org.x, z = (int)floorf(p.y) - org.y; return x < 0 || z < 0 || x >= N || z >= N ? -1 : z * N + x; };
  auto centre = [&](int i) { return glm::vec2(i % N + org.x + 0.5f, i / N + org.y + 0.5f); };
  auto walkable = [&](int i) { return i >= 0 && has(h[i]) && !shut[i]; };
  auto open_near = [&](glm::vec3 p, int rings, float near_y) { // the walkable cell nearest p (rings round it), nearest in height first
    glm::vec2 q(p.x, p.z);
    int best = -1;
    float bd = 1e9f;
    for (int dz = -rings; dz <= rings; dz++)
      for (int dx = -rings; dx <= rings; dx++) {
        int i = cell(q + glm::vec2(dx, dz));
        if (!walkable(i)) continue;
        float d = glm::length(centre(i) - q) + fabsf(h[i] - near_y) * 2;
        if (d < bd) bd = d, best = i;
      }
    return best;
  };
  int a = open_near(from, 2, from.y), b = open_near(to, 4, to.y); // b < 0: off the map or no floor there: as near as it gets
  if (a < 0) return {};
  const json& m = g.rec.value("mover", json::object());
  float walk_speed = num(m, "speed", 4);
  std::vector<float> cost(N * N, 1e30f);
  std::vector<int> prev(N * N, -1), how(N * N, WALK), which(N * N, -1);
  std::vector<uint8_t> closed(N * N, 0);
  using Q = std::pair<float, int>;
  std::priority_queue<Q, std::vector<Q>, std::greater<Q>> open;
  glm::vec2 goal = b >= 0 ? centre(b) : glm::vec2(to.x, to.z);
  cost[a] = 0, open.push({glm::length(centre(a) - goal), a});
  auto surf = [&](glm::vec2 p, float fb) { float best = NONE; for (const Slope& s : g.level.slopes) best = std::max(best, slope_floor(s, p.x, p.y)); return has(best) ? best : fb; };
  auto relax = [&](int from_, int to_, float c, int kind, int w) {
    if (cost[from_] + c < cost[to_]) cost[to_] = cost[from_] + c, prev[to_] = from_, how[to_] = kind, which[to_] = w, open.push({cost[to_] + glm::length(centre(to_) - goal), to_});
  };
  while (!open.empty()) {
    int p = open.top().second;
    open.pop();
    if (closed[p]) continue;
    closed[p] = 1;
    if (p == b) break;
    int x = p % N, z = p / N;
    float hp = h[p];
    auto at = [&](int dx, int dz) { int nx = x + dx, nz = z + dz; return nx < 0 || nz < 0 || nx >= N || nz >= N ? -1 : nz * N + nx; };
    for (int d = 0; d < 8; d++) {
      int q = at(DX[d], DZ[d]);
      float dist = d < 4 ? 1.0f : 1.41421356f;
      bool corner_ok = d < 4 || (walkable(at(DX[d], 0)) && walkable(at(0, DZ[d])));
      if (walkable(q) && corner_ok) { // walk: level, down a short drop, or up a ramp no steeper than the mover takes
        float dh = h[q] - hp;
        bool ok = dh <= 0.09f && dh >= -3.0f;
        if (!ok && dh > 0 && (ramp[p] || ramp[q])) {
          ok = true;
          glm::vec2 s0 = centre(p), s1 = centre(q);
          float last = hp;
          for (int k = 1; k <= 16 && ok; k++) { // 1/16 steps: a ramp's side edge is a ledge the mover cannot step (game.cpp STEP)
            float y = k == 16 ? h[q] : surf(glm::mix(s0, s1, k / 16.0f), k < 8 ? hp : h[q]);
            ok = y - last <= 0.09f + dist / 16, last = y;
          }
        }
        if (ok) { relax(p, q, dist + std::max(0.0f, dh) * 0.5f, WALK, -1); continue; }
      }
      if (!hops) continue;
      bool gap = false;
      for (int k = 1; k <= 14; k++) { // a jump: over a gap to the first floor past it, or up a ledge next to it
        int c = at(DX[d] * k, DZ[d] * k);
        if (c < 0) break;
        if (!walkable(c)) {
          if (has(h[c]) && h[c] > hp - 0.5f) break; // a wall, or the floor beside one: not a gap
          gap = true;
          continue;
        }
        float dh = h[c] - hp, len = dist * k;
        if (!gap && (k > 1 || dh <= 0.09f)) break; // floor all the way: a walk
        int kind = -1;
        for (int m2 = JUMP; m2 <= GLIDE && kind < 0; m2++)
          if (gap ? reach(m2, dh) >= len : peak[m2] >= dh + 0.15f) kind = m2;
        if (kind >= 0) relax(p, c, len + kind, kind, -1);
        break;
      }
    }
    if (hops)
      for (auto [it, end] = g_link_at.equal_range(p); it != end; ++it) {
        const Link& l = g_links[it->second];
        float len = glm::length(centre(l.to) - centre(l.from));
        if (l.how == RAIL) {
          const auto& P = rails[l.which / 2];
          float rl = 0;
          for (size_t s = 0; s + 1 < P.size(); s++) rl += glm::distance(P[s], P[s + 1]);
          len = rl * walk_speed / std::max(0.1f, rail_speed[l.which / 2]) + 1;
        }
        relax(p, l.to, len + 2, l.how, l.which);
      }
  }
  if (b < 0 || !closed[b]) { // the cell it reached nearest the target
    b = a;
    for (int i = 0; i < N * N; i++)
      if (closed[i] && glm::length(centre(i) - goal) < glm::length(centre(b) - goal) - 0.01f) b = i;
  }
  std::vector<Hop> out;
  for (int p = b; p >= 0; p = prev[p]) out.push_back({centre(p), how[p], which[p], h[p]});
  std::reverse(out.begin(), out.end());
  out[0].how = WALK;
  return out;
}

// ---------- the auto-player ----------
static const char* WORDS[] = {"walk", "jump", "double jump", "jump, double jump and glide", "grind the rail", "swing on the rope"};

// A kit ramp is entered from its foot or top only (its sides are ledges): the next step aims at the next cell, not two
// ahead, when either of them is on a ramp, so the corner is not cut over a ramp's side.
static bool ramp_cell(const Trav& t, glm::vec2 p) {
  int x = (int)floorf(p.x) - t.org.x, z = (int)floorf(p.y) - t.org.y;
  return x >= 0 && z >= 0 && x < N && z < N && !t.ramp.empty() && t.ramp[z * N + x];
}

glm::vec3 Trav::walk(Game& g, glm::vec3 target, float dt) {
  Body& b = g.player;
  glm::vec3 me = b.position;
  auto run_hop = [&]() -> glm::vec3 {
    hop_t += dt;
    float vy = b.velocity.y;
    glm::vec3 to(hop_to.at.x - me.x, 0, hop_to.at.y - me.z), dir = glm::length(to) > 0.3f ? normalized(to) : to / 0.3f;
    bool held = false;
    if (hop == JUMP) held = hop_t < 0.2f;
    else if (hop == DOUBLE || hop == GLIDE) {
      if (stage == 0) { held = true; if (hop_t > 0.05f && !b.on_floor && vy < 2) stage = 1; }
      else if (stage == 1) { if (vy <= 0.5f) stage = 2, held = true; }
      else held = hop == GLIDE || stage++ < 3; // the press; a glide keeps it held
    } else if (hop == RAIL) {
      const auto& P = rails[hop_to.which / 2];
      glm::vec3 s = hop_to.which % 2 ? P.back() : P.front();
      if (rail >= 0) stage = 1, dir = glm::vec3(0);
      else if (stage == 0) held = b.on_floor || hop_t < 0.2f, dir = normalized(glm::vec3(s.x - me.x, 0, s.z - me.z));
    } else if (hop == SWING) {
      glm::vec3 A = anchors[hop_to.which];
      bool on = g.xh && g.xh->sw_on;
      if (stage == 0) { swing_cmd = 1, dir = normalized(glm::vec3(A.x - me.x, 0, A.z - me.z)); if (on) stage = 1; }
      else if (stage == 1) { // let go once the rope lifts the body past the anchor
        glm::vec3 fwd = normalized(glm::vec3(hop_to.at.x - A.x, 0, hop_to.at.y - A.z));
        bool past = glm::dot(me - A, fwd) > 0.5f, high = me.y - g.xh->sw_floor > 0.6f || (me.y - g.xh->sw_floor > 0.2f && vy < 0);
        if (!on || (past && high) || hop_t > 3) swing_cmd = 0, stage = 2;
      } else swing_cmd = 0, held = !b.on_floor && b.velocity.y < 0 && cfg.contains("glide");
    }
    if (hop_t > 0.25f && b.on_floor && rail < 0 && !(g.xh && g.xh->sw_on)) hop = -1, swing_cmd = -1, plan_t = 0; // landed: the route again
    else if (hop_t > 6) hop = -1, swing_cmd = -1, plan_t = 0;
    return dir + glm::vec3(0, held ? 1.0f : 0.0f, 0);
  };
  auto start = [&](const Hop& n) {
    hop = n.how, hop_to = n, stage = 0, hop_t = 0;
    doing = std::string(WORDS[n.how]) + (n.how == RAIL || n.how == SWING ? " across the gap" : " to the floor " + std::to_string((int)flat(glm::vec3(n.at.x, 0, n.at.y), me)) + " m ahead") + ", then on to the target";
    return run_hop();
  };
  if (hop >= 0) return run_hop();
  if (rail >= 0) return doing = "grind the rail to its end", glm::vec3(0);
  plan_t -= dt;
  if (plan_t <= 0) {
    plan_t = 0.33f;
    build(g), route.clear();
    std::string aim = Ach::aim(g);
    int want = aim == "/ev/grind" ? RAIL : aim == "/ev/swing" ? SWING : -1;
    if (want >= 0) { // an achievement move: the nearest link of that kind first
      const Link* best = nullptr;
      for (const Link& l : g_links)
        if (l.how == want && (!best || glm::length(glm::vec2(l.from % N + org.x, l.from / N + org.y) - xz(me)) < glm::length(glm::vec2(best->from % N + org.x, best->from / N + org.y) - xz(me)))) best = &l;
      if (best) {
        glm::vec2 c(best->from % N + org.x + 0.5f, best->from / N + org.y + 0.5f);
        if (glm::length(c - xz(me)) < 0.8f && b.on_floor) return start({glm::vec2(best->to % N + org.x + 0.5f, best->to / N + org.y + 0.5f), want, best->which, h[best->to]});
        route = path(g, me, glm::vec3(c.x, h[best->from], c.y), true);
        if (route.empty() || glm::length(route.back().at - c) > 0.8f) route.clear(); // no way to it yet: the usual target
      }
    }
    if (route.empty()) route = path(g, me, target, true);
    g._path.clear();
    for (auto& r : route) g._path.push_back(r.at);
    if (b.on_floor && ((aim == "/ev/double_jump" && jumps >= 2) || (aim == "/ev/glide" && cfg.contains("glide"))))
      return start({xz(me), aim == "/ev/glide" ? GLIDE : DOUBLE, -1, me.y}); // made where it stands: it lands where it took off
  }
  while (route.size() > 1 && glm::length(route[1].at - xz(me)) < 0.5f && route[1].how == WALK && fabsf(route[1].y - me.y) < 0.5f) route.erase(route.begin()); // passed
  if (route.size() < 2) {
    doing = route.empty() ? "no way found: walk straight at the target (stopping at edges)" : "";
    return normalized(glm::vec3(target.x - me.x, 0, target.z - me.z));
  }
  const Hop& n = route[1];
  if (n.how == WALK) {
    glm::vec2 next = route.size() > 2 && route[2].how == WALK && !ramp_cell(*this, n.at) && !ramp_cell(*this, route[2].at) ? route[2].at : n.at;
    doing = "follow the path round what is in the way, " + std::to_string((int)flat(target, me)) + " m to go";
    for (auto& r : route) if (r.how != WALK) { doing += ", then " + std::string(WORDS[r.how]); break; }
    return normalized(glm::vec3(next.x - me.x, 0, next.y - me.z));
  }
  glm::vec3 dir = normalized(glm::vec3(n.at.x - me.x, 0, n.at.y - me.z));
  bool go = false;
  if (n.how == RAIL) {
    const auto& P = rails[n.which / 2];
    glm::vec3 s = n.which % 2 ? P.back() : P.front();
    dir = normalized(glm::vec3(s.x - me.x, 0, s.z - me.z)), go = b.on_floor && flat(s, me) < 1.6f;
  } else if (n.how == SWING) {
    glm::vec3 A = anchors[n.which];
    go = b.on_floor && glm::length(route[0].at - xz(me)) < 0.6f, dir = go ? dir : normalized(glm::vec3(route[0].at.x - me.x, 0, route[0].at.y - me.z));
  } else {
    bool edge = !has(floor_at(g, me + dir * 0.6f)) || floor_at(g, me + dir * 0.6f) < me.y - 0.3f;
    go = b.on_floor && (edge || (n.y > me.y + 0.09f && flat(glm::vec3(n.at.x, 0, n.at.y), me) < 1.3f));
  }
  doing = std::string("run at the edge to ") + WORDS[n.how] + " across, " + std::to_string((int)flat(target, me)) + " m to go";
  return go ? start(n) : dir;
}

glm::vec3 Trav::toward(Game& g, glm::vec3 target) {
  glm::vec3 me = g.player.position, straight = normalized(glm::vec3(target.x - me.x, 0, target.z - me.z));
  if ((fight_t -= DT) <= 0 || glm::distance(target, fight_to) > 1.5f) {
    fight_t = 0.17f, fight_to = target;
    if (h.empty()) build(g);
    fight_route.clear();
    for (auto& r : path(g, me, target, false)) fight_route.push_back(r.at);
  }
  while (fight_route.size() > 1 && glm::length(fight_route[1] - xz(me)) < 0.5f) fight_route.erase(fight_route.begin());
  if (fight_route.size() < 2) return straight;
  glm::vec2 next = fight_route[std::min<size_t>(2, fight_route.size() - 1)];
  if (ramp_cell(*this, fight_route[1]) || ramp_cell(*this, next)) next = fight_route[1];
  return normalized(glm::vec3(next.x - me.x, 0, next.y - me.z));
}

glm::vec3 Trav::guard(Game& g, glm::vec3 want) {
  Body& b = g.player;
  glm::vec3 f(want.x, 0, want.z);
  if (!g.ai || hop >= 0 || rail >= 0 || !b.on_floor || glm::length(f) < 0.05f) return want;
  float fl = floor_at(g, b.position + normalized(f) * 0.35f);
  if (!has(fl) || fl < b.position.y - 3.0f || fl < num(cfg, "kill_y", -6) + 0.3f) want.x = want.z = 0, doing = "stop at the edge: no floor that way";
  return want;
}

// ---------- drawn, saved ----------
static GLuint white_tex() {
  static GLuint tx = 0;
  if (!tx) {
    uint8_t px[4] = {255, 255, 255, 255};
    tx = texture_create(px, 1, 1);
  }
  return tx;
}

void Trav::draw(const Game&) const {
  Material m;
  m.tex = white_tex(), m.tint = hex_colour(cfg.value("rail_colour", "#b0b8c0")), m.unsnapped = true;
  for (auto& P : rails)
    for (size_t s = 0; s + 1 < P.size(); s++) {
      glm::vec3 a = P[s], c = P[s + 1], z = normalized(c - a), x = glm::normalize(glm::cross(glm::vec3(0, 1, 0), z) + glm::vec3(1e-6f, 0, 0)), y = glm::cross(z, x);
      glm::mat4 at(glm::vec4(x * 0.08f, 0), glm::vec4(y * 0.08f, 0), glm::vec4(z * glm::distance(a, c), 0), glm::vec4((a + c) * 0.5f, 1));
      ps1_draw(godot_mesh(false, 0), m, at);
    }
}

json Trav::save() const { return {jumps - 1 - air_used, rail, rail_seg, rail_s, rail_dir, check.x, check.y, check.z, falls, grinds}; }
void Trav::load(const json& j) {
  if (!j.is_array() || j.size() < 10) return;
  air_used = std::max(0, jumps - 1 - j[0].get<int>()); // saved as remaining jumps
  rail = j[1], rail_seg = j[2], rail_s = j[3], rail_dir = j[4], check = {j[5].get<float>(), j[6].get<float>(), j[7].get<float>()}, falls = j[8], grinds = j[9];
  if (rail >= (int)rails.size()) rail = -1;
}

json trav_achievements(const json& rec, json list) {
  if (!rec.is_object() || !rec.contains("traverse") || !rec["traverse"].is_object() || !list.is_array()) return list;
  const json& t = rec["traverse"];
  auto add = [&](const char* id, const char* name, const char* text, const char* at, const char* plan) {
    for (auto& e : list) if (e.value("at", "") == at) return; // one entry per move (the platformer's double jump, a board's grind)
    list.push_back({{"id", id}, {"name", name}, {"text", text}, {"at", at}, {"plan", plan}});
  };
  if (AirJump::config(rec, {static_cast<int>(num(t, "jumps", 1)) - 1, 1.0f}).count > 0) add("trav_double", "Second Wind", "Jump again in the air.", "/ev/double_jump", "jump, then jump again at the top");
  if (t.contains("glide")) add("trav_glide", "Drifter", "Glide down with the jump held.", "/ev/glide", "jump twice and hold the jump while falling");
  if (!t.value("rails", json::array()).empty()) add("trav_grind", "Rail Rider", "Grind a rail.", "/ev/grind", "jump onto a rail and slide along it");
  if (rec.contains("swing") && rec["swing"].is_object()) add("trav_swing", "Swingshot", "Swing across on a rope.", "/ev/swing", "hold the swing key under an anchor, let go past it");
  return list;
}
