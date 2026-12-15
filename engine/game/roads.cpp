// Roads, traffic and law (roads.h). Our own way: a lane is a straight line beside an edge's centre, cut back from each
// junction by the road's half width; a car's place is metres along that line, then a straight leg across the junction
// onto the next lane it picked. Near the player a car is a full vehicle-base ride whose small driver steers at a point a
// few metres ahead on that path and holds a speed (slower for a turn, a car or a person in front, a junction another car
// holds); further away it only slides along the same path at that speed (no mover, no wall or floor looks), and past
// "draw" it is not drawn. People walk the pavements the same way. Police are rides too, routed by road distance.
#include "roads.h"
#include "achievements.h"
#include "game.h"
#include "gdmath.h"
#include "hud.h"
#include "library.h"
#include <SDL3/SDL_scancode.h>
#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>
#include <array>
#include <queue>
using nlohmann::json;
using namespace gd;

float solid_floor(const Solid& s, float x, float z, float y, float h); // vehicle.cpp

static glm::vec2 xz(glm::vec3 p) { return {p.x, p.z}; }
static bool none(glm::vec3 v) { return v.x > 1e29f; }
static glm::vec2 right_of(glm::vec2 f) { return {-f.y, f.x}; } // the right hand of a way along the ground (-z ahead, +x right)
static float yaw_of(glm::vec2 d) { return atan2f(-d.x, -d.y); }
static float num(const json& j, const char* k, float fb) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<float>() : fb; }

// ---------- the graph ----------
std::shared_ptr<Roads> Roads::make(const json& rec) {
  if (!rec.is_object() || !rec.contains("roads") || !rec["roads"].is_object() || rec.value("genre", "") == "Block sandbox") return nullptr;
  auto r = std::make_shared<Roads>();
  r->spec = read_json(res_path("res://game/roads.json"));
  if (!r->spec.is_object()) r->spec = json::object();
  r->spec.erase("_about");
  r->spec.merge_patch(rec["roads"]);
  r->wanted = rec["roads"].contains("wanted");
  const json& s = r->spec;
  r->lanes = std::max(1, (int)num(s, "lanes", 1)), r->lane = num(s, "lane", 3.5f), r->walk = num(s, "walk", 2.5f), r->left = s.value("left", false);
  r->half = r->lanes * r->lane;
  glm::vec3 st = v3(rec.value("start", json{0, 0, 0}));
  if (s.contains("nodes") && s["nodes"].is_array()) {
    for (auto& n : s["nodes"])
      if (n.is_array() && n.size() >= 2) r->nodes.push_back({n[0].get<float>(), n[1].get<float>()});
    for (auto& e : s.value("edges", json::array()))
      if (e.is_array() && e.size() >= 2) r->edges.push_back({e[0].get<int>(), e[1].get<int>(), 0, glm::vec2(0)});
  } else { // a grid town round the start: cells blocks each way, the start in the middle of one
    json gr = s.value("grid", json::object());
    json at = gr.value("at", json{st.x, st.z}), cells = gr.value("cells", json{3, 3});
    int nx = std::max(1, cells[0].get<int>()), nz = std::max(1, cells[1].get<int>());
    float b = num(gr, "block", 48);
    for (int j = 0; j <= nz; j++)
      for (int i = 0; i <= nx; i++) r->nodes.push_back({at[0].get<float>() + (i - nx * 0.5f) * b, at[1].get<float>() + (j - nz * 0.5f) * b});
    for (int j = 0; j <= nz; j++)
      for (int i = 0; i <= nx; i++) {
        int k = j * (nx + 1) + i;
        if (i < nx) r->edges.push_back({k, k + 1, 0, glm::vec2(0)});
        if (j < nz) r->edges.push_back({k, k + nx + 1, 0, glm::vec2(0)});
      }
  }
  std::vector<Edge> ok; // only edges between two real nodes, long enough for a lane between their junctions
  for (Edge e : r->edges) {
    if (e.a < 0 || e.b < 0 || e.a >= (int)r->nodes.size() || e.b >= (int)r->nodes.size() || e.a == e.b) continue;
    glm::vec2 d = r->nodes[e.b] - r->nodes[e.a];
    e.len = glm::length(d);
    if (e.len < 2 * r->half + 4) continue;
    e.f = d / e.len;
    ok.push_back(e);
  }
  r->edges = ok;
  r->links.assign(r->nodes.size(), {});
  for (int i = 0; i < (int)r->edges.size(); i++) r->links[r->edges[i].a].push_back(i), r->links[r->edges[i].b].push_back(i);
  if (r->edges.empty()) return nullptr;
  // the cars' kinds (models load here, off the render thread), the police car last; the people
  json kinds = read_json(res_path("res://game/vehicles.json"));
  for (const json& k : s["traffic"].value("kinds", json::array({"car"}))) {
    Ride v;
    v.setup(k.is_string() ? json{{"kind", k}} : k, kinds);
    if (v.model) r->kinds.push_back(std::move(v));
  }
  if (r->kinds.empty()) return nullptr;
  Ride pol;
  pol.setup(s["wanted"].value("police", json{{"kind", "car"}}), kinds);
  r->kinds.push_back(pol.model ? std::move(pol) : r->kinds[0]);
  json ms = s["people"].value("models", json::array());
  int np = (int)num(s["people"], "count", 0);
  for (int i = 0; i < np && !ms.empty(); i++) {
    Person p;
    if (!p.body.setup(ms[i % ms.size()].get<std::string>(), json::object())) continue;
    p.side = i % 2 ? -1.0f : 1.0f;
    r->people.push_back(std::move(p));
  }
  r->rng.seed((unsigned)num(s["traffic"], "seed", 7));
  return r;
}

glm::vec2 Roads::lane_at(int e, int dir, int ln, float s) const {
  const Edge& E = edges[e];
  glm::vec2 f = dir ? -E.f : E.f, from = dir ? nodes[E.b] : nodes[E.a];
  return from + f * (half + s) + right_of(f) * ((left ? -1.0f : 1.0f) * lane * (ln + 0.5f));
}

// A path's point: s m along the edge's line at `off` to its right, cut back `cut` from each node, then across the
// junction straight to the next edge's start (the same offset), then on along that one.
static glm::vec2 line_at(const Roads& R, int e, int dir, float off, float cut, float s) {
  const Roads::Edge& E = R.edges[e];
  glm::vec2 f = dir ? -E.f : E.f, from = dir ? R.nodes[E.b] : R.nodes[E.a];
  return from + f * (cut + s) + right_of(f) * off;
}
static glm::vec2 path_at(const Roads& R, int e, int dir, int ne, int nd, float off, float cut, float s, float* end = nullptr) {
  float L = R.edges[e].len - 2 * cut;
  glm::vec2 a = line_at(R, e, dir, off, cut, L), b = line_at(R, ne, nd, off, cut, 0);
  float J = glm::distance(a, b);
  if (end) *end = L + J;
  if (s <= L) return line_at(R, e, dir, off, cut, s);
  if (s <= L + J) return J < 1e-3f ? b : a + (b - a) * ((s - L) / J);
  return line_at(R, ne, nd, off, cut, std::min(s - L - J, R.edges[ne].len - 2 * cut));
}
static int end_node(const Roads& R, int e, int dir) { return dir ? R.edges[e].a : R.edges[e].b; }

// The next edge at the end of this one: any other (a police car: the one nearer the player by road), back the way it
// came at a dead end.
static void pick(Roads& R, int e, int dir, bool chase, int& ne, int& nd) {
  int n = end_node(R, e, dir);
  std::vector<int> opts;
  for (int o : R.links[n])
    if (o != e) opts.push_back(o);
  if (opts.empty()) return void((ne = e, nd = 1 - dir));
  ne = opts[R.rng() % opts.size()];
  if (chase && R.to_player.size() == R.nodes.size()) {
    float best = 1e30f;
    for (int o : opts) {
      int far_ = R.edges[o].a == n ? R.edges[o].b : R.edges[o].a;
      if (R.edges[o].len + R.to_player[far_] < best) best = R.edges[o].len + R.to_player[far_], ne = o;
    }
  }
  nd = R.edges[ne].a == n ? 0 : 1;
}

int Roads::nearest_node(glm::vec2 p) const {
  int best = 0;
  for (int i = 1; i < (int)nodes.size(); i++)
    if (glm::distance(nodes[i], p) < glm::distance(nodes[best], p)) best = i;
  return best;
}

std::vector<float> Roads::distances(int from) const {
  std::vector<float> d(nodes.size(), 1e30f);
  std::priority_queue<std::pair<float, int>, std::vector<std::pair<float, int>>, std::greater<>> q;
  d[from] = 0, q.push({0, from});
  while (!q.empty()) {
    auto [dd, n] = q.top();
    q.pop();
    if (dd > d[n]) continue;
    for (int e : links[n]) {
      int o = edges[e].a == n ? edges[e].b : edges[e].a;
      if (dd + edges[e].len < d[o]) d[o] = dd + edges[e].len, q.push({d[o], o});
    }
  }
  return d;
}

bool Roads::on(float x, float z, float margin) const {
  glm::vec2 p(x, z);
  for (const Edge& e : edges) {
    glm::vec2 d = p - nodes[e.a];
    float t = glm::dot(d, e.f), side = fabsf(glm::dot(d, right_of(e.f)));
    if (t >= -half - margin && t <= e.len + half + margin && side <= half + margin) return true;
  }
  return false;
}

// ---------- the road ground: one mesh, laid in prepare (its GL buffers promised to the render thread) ----------
void Roads::lay(const std::function<float(float, float)>& ground) {
  std::vector<Vertex> v;
  std::vector<uint32_t> idx;
  auto colour = [&](const char* k, const char* fb) {
    std::array<uint8_t, 4> c;
    vertex_colour(c.data(), srgb_to_linear(hex_colour(spec.value("colours", json::object()).value(k, fb))), 1);
    return c;
  };
  auto road = colour("road", "#6e6e76"), line = colour("line", "#d8c048"), pave = colour("walk", "#8c8a84"), edge = colour("edge", "#e8e8e0");
  auto quad = [&](glm::vec2 p[4], float up, const std::array<uint8_t, 4>& c) {
    uint32_t base = (uint32_t)v.size();
    for (int k = 0; k < 4; k++) {
      Vertex x{{p[k].x, ground(p[k].x, p[k].y) + up, p[k].y}, {0, 1, 0}};
      x.uv = p[k] * 0.25f;
      std::copy(c.begin(), c.end(), x.col);
      v.push_back(x);
    }
    for (int i : {0, 2, 1, 0, 3, 2}) idx.push_back(base + i); // counter-clockwise seen from above
  };
  const float STEP = 2; // the ground's own cell: the strip bends with it
  for (const Edge& e : edges) {
    glm::vec2 r = right_of(e.f), a = nodes[e.a];
    float t0 = half, t1 = e.len - half;
    for (float t = t0; t < t1 - 1e-3f; t += STEP) {
      float u = std::min(t + STEP, t1);
      auto strip = [&](float o0, float o1, float up, const std::array<uint8_t, 4>& c) {
        glm::vec2 p[4] = {a + e.f * t + r * o0, a + e.f * t + r * o1, a + e.f * u + r * o1, a + e.f * u + r * o0};
        quad(p, up, c);
      };
      strip(-half, half, 0.12f, road);
      strip(-half - walk, -half, 0.2f, pave), strip(half, half + walk, 0.2f, pave);
      if (fmodf(t - t0, 2 * STEP) < STEP * 0.5f) strip(-0.1f, 0.1f, 0.13f, line); // the middle line, dashed
      for (int k = 1; k < lanes; k++) strip(lane * k - 0.07f, lane * k + 0.07f, 0.13f, edge), strip(-lane * k - 0.07f, -lane * k + 0.07f, 0.13f, edge);
    }
  }
  for (glm::vec2 n : nodes) { // each junction a square of road in 2 m tiles
    for (float x = -half; x < half - 1e-3f; x += STEP)
      for (float z = -half; z < half - 1e-3f; z += STEP) {
        float x1 = std::min(x + STEP, half), z1 = std::min(z + STEP, half);
        glm::vec2 p[4] = {n + glm::vec2(x, z1), n + glm::vec2(x1, z1), n + glm::vec2(x1, z), n + glm::vec2(x, z)};
        quad(p, 0.12f, road);
      }
  }
  mesh = mesh_create(v, idx);
}

// shortcut: the road lies on the ground it is laid over (lifted only over water, road_wrap); a raised road or bridge would need its own heights

// ---------- the world the rides meet: the vehicle base's, with the roads in it ----------
glm::vec2 Roads::push(glm::vec3 p, float r, const Ride* self) const {
  glm::vec2 sum(0);
  for (const Car& c : cars) {
    if (&c.ride == self) continue;
    glm::vec2 d = xz(p) + sum - xz(c.ride.pos);
    float rr = r + c.ride.num("radius", 1.1f), dd = glm::length(d);
    if (dd < rr && dd > 1e-4f && fabsf(p.y - c.ride.pos.y) < 2.5f) sum += d / dd * (rr - dd);
  }
  return sum;
}

static const float LIFT = (float)WorldGen::WATER_LEVEL + 0.15f; // a road over a lake stands just over its top

void road_wrap(Game& g, RideEnv& e) { // vehicle.cpp Rides::env: roads are ground and road, never water; the cars are in the way
  Game* gp = &g;
  auto ground = e.ground;
  auto water = e.water, road = e.road;
  auto pushed = e.push;
  if (g.has_gen && ground) e.ground = [gp, ground](float x, float z, float y) { float h = ground(x, z, y); return gp->roads->on(x, z) ? std::max(h, LIFT) : h; };
  if (water) e.water = [gp, water](float x, float z) { return water(x, z) && !gp->roads->on(x, z); };
  e.road = [gp, road](float x, float z) { return gp->roads->on(x, z) || (road && road(x, z)); };
  e.push = [gp, pushed](glm::vec3 p, float r) {
    Roads& R = *gp->roads;
    glm::vec2 s = pushed ? pushed(p, r) : glm::vec2(0);
    glm::vec2 c = R.push(p + glm::vec3(s.x, 0, s.y), r, R.stepping);
    if (glm::length(c) > 1e-4f && !R.stepping) R.rammed = true; // the player's ride ran into a car
    if (R.stepping) { // a road car also keeps out of the player (on foot or in a ride)
      glm::vec2 d = xz(p) + s + c - xz(gp->player.position);
      float rr = r + (gp->rides && gp->rides->riding >= 0 ? gp->rides->list[gp->rides->riding].num("radius", 1) : 0.4f), dd = glm::length(d);
      if (dd < rr && dd > 1e-4f) c += d / dd * (rr - dd);
    }
    return s + c;
  };
}

static RideEnv env_of(Game& g) { return Rides().env(g); } // the vehicle base's world (wrapped by road_wrap since g.roads is set)

RideIn Roads::drive(const Ride& v, glm::vec3 to, float speed) {
  RideIn in;
  glm::vec3 w = to - v.pos;
  float d = angle_difference(v.yaw, atan2f(-w.x, -w.z)), vf = v.forward_speed();
  in.steer = std::clamp(-d * 2.5f, -1.0f, 1.0f);
  if (vf < speed - 0.3f) in.throttle = std::min(1.0f, (speed - vf) * 0.4f + 0.3f);
  else if (vf > speed + 0.5f && vf > 0.6f) in.throttle = -std::min(1.0f, (vf - speed) * 0.25f + 0.1f); // brakes (never so far it reverses)
  return in;
}

// ---------- traffic ----------
static void place(Roads& R, Roads::Car& c) {
  float y = c.ride.pos.y;
  glm::vec2 p = R.lane_at(c.edge, c.dir, c.lane, c.s), q = R.lane_at(c.edge, c.dir, c.lane, c.s + 1);
  c.ride.pos = {p.x, y, p.y};
  c.ride.yaw = c.ride.prev_yaw = c.ride.cam_yaw = c.ride.prev_cam = yaw_of(q - p);
  c.ride.prev = c.ride.pos, c.ride.vel = glm::vec3(0), c.ride.ground = true;
}

static bool spawn(Roads& R, Game& g, bool police, float lo, float hi) {
  glm::vec2 P = xz(g.player.position);
  for (int tries = 0; tries < 40; tries++) {
    Roads::Car c;
    c.police = police;
    if (police) { // a node lo..hi m from the player (the nearest such), heading out along one of its edges
      int best = -1;
      for (int n = 0; n < (int)R.nodes.size(); n++) {
        float d = glm::distance(R.nodes[n], P);
        if (d >= lo && d <= hi && (best < 0 || R.rng() % 2)) best = n;
      }
      if (best < 0) { // a small town: its furthest node
        best = 0;
        for (int n = 1; n < (int)R.nodes.size(); n++) best = glm::distance(R.nodes[n], P) > glm::distance(R.nodes[best], P) ? n : best;
      }
      R.to_player = R.distances(R.nearest_node(P)), R.route_t = 1;
      c.edge = R.links[best][0];
      for (int e : R.links[best]) { // heading off along the edge that leads to the player by road
        auto far_of = [&](int k) { return R.edges[k].a == best ? R.edges[k].b : R.edges[k].a; };
        if (R.edges[e].len + R.to_player[far_of(e)] < R.edges[c.edge].len + R.to_player[far_of(c.edge)]) c.edge = e;
      }
      c.dir = R.edges[c.edge].a == best ? 0 : 1, c.s = 0;
    } else {
      c.edge = R.rng() % R.edges.size(), c.dir = R.rng() % 2, c.lane = R.rng() % R.lanes;
      c.s = std::uniform_real_distribution<float>(0, R.seg(c.edge))(R.rng);
    }
    glm::vec2 p = R.lane_at(c.edge, c.dir, c.lane, c.s);
    float d = glm::distance(p, P);
    bool clear = police || (d >= lo && d <= hi);
    for (auto& o : R.cars) clear &= glm::distance(xz(o.ride.pos), p) > 10;
    if (!clear) continue;
    c.ride = R.kinds[police ? R.kinds.size() - 1 : R.rng() % (R.kinds.size() - 1)];
    c.ride.pos.y = env_of(g).ground(p.x, p.y, 1e9f);
    if (c.ride.pos.y < -1e8f) c.ride.pos.y = 0;
    place(R, c);
    c.id = ++R.ids;
    pick(R, c.edge, c.dir, police, c.next, c.ndir);
    R.cars.push_back(std::move(c));
    return true;
  }
  return false;
}

void Roads::setup(Game& g) {
  Roads& R = *g.roads;
  if (!g.rides) {
    g.rides = std::make_shared<Rides>(); // a car taken off the street becomes one of the game's rides
    g.rides->configure_views(g.rec.value("camera_views", json(false)));
  }
  R.cars.clear(), R.locks.clear(), R.heat = R.cool_t = R.bust_t = 0, R.stars = 0, R.steal = -1, R.flee = glm::vec3(1e30f);
  R.rng.seed((unsigned)num(R.spec["traffic"], "seed", 7));
  int n = (int)num(R.spec["traffic"], "count", 12);
  for (int i = 0; i < n; i++) spawn(R, g, false, 12, 1e9f); // not on top of the start
  for (Person& p : R.people) {
    p.edge = R.rng() % R.edges.size(), p.dir = R.rng() % 2, p.down = p.dodge = 0;
    p.s = std::uniform_real_distribution<float>(0, R.edges[p.edge].len - 2 * (R.half + R.walk * 0.5f))(R.rng);
    pick(R, p.edge, p.dir, false, p.next, p.ndir);
  }
}

void Roads::crime(Game& g, const std::string& what, float add) {
  if (!wanted) return;
  if (add < 0) add = num(spec["wanted"].value("crimes", json::object()), what.c_str(), 0);
  if (add <= 0) return;
  for (const json& w : spec["wanted"].value("seen_only", json::array())) // a crime only a police car in sight counts
    if (w == what) {
      bool seen = false;
      for (const Car& c : cars) seen |= c.police && glm::distance(xz(c.ride.pos), xz(g.player.position)) < num(spec["wanted"], "sight", 60);
      if (!seen) return;
    }
  heat = std::min(heat + add, num(spec["wanted"], "max", 5)), cool_t = 0;
  int s = (int)ceilf(heat - 1e-3f);
  if (s > stars) g.happened("wanted", std::to_string(s));
  stars = s;
}

static void take(Roads& R, Game& g, int i) { // the car becomes the player's ride; another comes onto the roads far off
  Roads::Car c = std::move(R.cars[i]);
  R.cars.erase(R.cars.begin() + i);
  for (auto it = R.locks.begin(); it != R.locks.end();) it = it->second.first == c.id ? R.locks.erase(it) : std::next(it);
  c.ride.home = c.ride.pos, c.ride.home_yaw = c.ride.yaw;
  g.rides->list.push_back(std::move(c.ride));
  g.rides->enter(g, (int)g.rides->list.size() - 1);
  g.rides->e_held = true; // this press is spent: the vehicle base must not read it as getting out
  g.happened("stole", g.rides->list.back().kind);
  if (!g.ai) g.hud = "CAR TAKEN", g.hud_t = 1.5f;
  R.crime(g, "steal");
  spawn(R, g, false, 80, 1e9f);
}

static void busted(Roads& R, Game& g) {
  g.happened("busted", std::to_string(R.stars));
  R.heat = 0, R.stars = 0, R.cool_t = R.bust_t = 0;
  R.cars.erase(std::remove_if(R.cars.begin(), R.cars.end(), [](auto& c) { return c.police; }), R.cars.end());
  if (g.rides && g.rides->riding >= 0) g.rides->leave(g);
  if (R.spec["wanted"].value("respawn", true)) {
    glm::vec3 s = v3(g.rec.value("start", json{0, 0, 0}));
    float h = env_of(g).ground(s.x, s.z, 1e9f);
    g.player.position = {s.x, h > -1e8f ? h + 0.1f : s.y, s.z}, g.player.velocity = glm::vec3(0);
  }
  if (g.sfx) g.sfx("ui_back");
  g.hud = "BUSTED", g.hud_t = 2.5f;
}

void Roads::tick(Game& g, float dt) {
  Roads& R = *g.roads;
  const json& T = R.spec["traffic"];
  const json& W = R.spec["wanted"];
  RideEnv env = env_of(g);
  glm::vec3 P = g.player.position;
  bool riding = g.rides && g.rides->riding >= 0;
  const Ride* mine = riding ? &g.rides->list[g.rides->riding] : nullptr;
  float close_ = num(T, "near", 70), gap = num(T, "gap", 7.5f), hold = num(T, "hold", 5), stop = num(T, "stop", 8);
  for (auto& [n, l] : R.locks) l.second += dt;
  if (R.wanted && R.stars > 0 && (R.route_t -= dt) <= 0) R.to_player = R.distances(R.nearest_node(xz(P))), R.route_t = 1;
  for (Car& c : R.cars) {
    Ride& v = c.ride;
    bool chase = c.police && R.stars > 0;
    float L = R.seg(c.edge), end = 0;
    glm::vec2 start = R.lane_at(c.edge, c.dir, c.lane, 0), f = c.dir ? -R.edges[c.edge].f : R.edges[c.edge].f;
    path_at(R, c.edge, c.dir, c.next, c.ndir, (R.left ? -1.0f : 1.0f) * R.lane * (c.lane + 0.5f), R.half, 0, &end);
    float dist = glm::distance(xz(v.pos), xz(P));
    bool full = dist < close_;
    if (full) c.s = glm::dot(xz(v.pos) - start, f);
    glm::vec2 leg0 = R.lane_at(c.edge, c.dir, c.lane, L), leg = R.lane_at(c.next, c.ndir, c.lane, 0) - leg0; // the junction leg (a U-turn's goes sideways)
    float J = std::max(glm::length(leg), 1e-3f);
    if (full ? c.s > L - 1 && glm::dot(xz(v.pos) - leg0, leg / J) > 0.6f * J : c.s > end) { // on to the next edge
      c.s = full ? 0 : c.s - end;
      c.edge = c.next, c.dir = c.ndir;
      pick(R, c.edge, c.dir, chase, c.next, c.ndir);
      L = R.seg(c.edge), start = R.lane_at(c.edge, c.dir, c.lane, 0), f = c.dir ? -R.edges[c.edge].f : R.edges[c.edge].f;
      if (full) c.s = glm::dot(xz(v.pos) - start, f);
      path_at(R, c.edge, c.dir, c.next, c.ndir, (R.left ? -1.0f : 1.0f) * R.lane * (c.lane + 0.5f), R.half, 0, &end);
    }
    if (c.held >= 0 && c.held != end_node(R, c.edge, c.dir) && c.s > 2) { // through the junction: it is free again
      if (auto it = R.locks.find(c.held); it != R.locks.end() && it->second.first == c.id) R.locks.erase(it);
      c.held = -1;
    }
    // the speed it wants: the road's, slower into a turn, stopped for a junction someone holds or what is in front
    float want = chase ? num(W, "speed", 18) : num(T, "speed", 10);
    glm::vec2 nf = c.ndir ? -R.edges[c.next].f : R.edges[c.next].f;
    if (glm::dot(f, nf) < 0.8f && L - c.s < 15) want = std::min(want, num(T, "turn_speed", 5));
    int n = end_node(R, c.edge, c.dir);
    if (!chase && R.links[n].size() >= 2 && L - c.s < stop && c.s < L) { // a corner too: two turning cars' legs would cross
      auto it = R.locks.find(n);
      if (it == R.locks.end() || it->second.first == c.id || it->second.second > hold) {
        if (it == R.locks.end() || it->second.first != c.id) R.locks[n] = {c.id, 0.0f};
        c.held = n;
      } else want = std::min(want, std::max(0.0f, L - c.s - 1.0f) * 0.8f);
    }
    glm::vec2 fw = full ? xz(forward_at(v.yaw)) : f, rt = right_of(fw);
    auto ahead = [&](glm::vec2 o, float keep, float wide) {
      glm::vec2 d = o - xz(v.pos);
      float a = glm::dot(d, fw);
      if (a > 0 && a < 30 && fabsf(glm::dot(d, rt)) < wide) want = std::min(want, std::max(0.0f, (a - keep) * 0.9f));
    };
    if (chase) {
      if (dist < 9) want = std::min(want, std::max(0.0f, dist - 4.5f) * 1.5f); // up close it pulls in beside you
    } else {
      for (const Car& o : R.cars)
        if (&o != &c && (o.edge == c.edge || o.edge == c.next) && glm::distance(xz(o.ride.pos), xz(v.pos)) < 30) ahead(xz(o.ride.pos), gap, 2.0f);
      ahead(xz(P), mine ? gap : 5.0f, 2.2f); // the player: in the way on foot or in a car
      if (full)
        for (const Person& p : R.people)
          if (p.down <= 0) ahead(xz(p.pos), 4.5f, 1.6f);
    }
    if (full) {
      float look = std::max(6.0f, fabsf(v.forward_speed()) * 0.7f);
      glm::vec2 to = path_at(R, c.edge, c.dir, c.next, c.ndir, (R.left ? -1.0f : 1.0f) * R.lane * (c.lane + 0.5f), R.half, c.s + look);
      glm::vec3 aim(to.x, 0, to.y);
      if (chase && dist < num(W, "direct", 40)) aim = P; // close: straight at you
      if (!c.close_) v.vel = glm::vec3(fw.x, 0, fw.y) * c.speed, v.prev = v.pos; // from sliding to driving: at the speed it had
      R.stepping = &v;
      v.step(dt, drive(v, aim, want), env);
      R.stepping = nullptr;
      c.speed = std::max(0.0f, v.forward_speed());
    } else { // far: along its path at the speed it wants, on the ground (no mover)
      c.speed = move_toward(c.speed, want, 6 * dt);
      c.s += c.speed * dt;
      glm::vec2 p = path_at(R, c.edge, c.dir, c.next, c.ndir, (R.left ? -1.0f : 1.0f) * R.lane * (c.lane + 0.5f), R.half, c.s),
                q = path_at(R, c.edge, c.dir, c.next, c.ndir, (R.left ? -1.0f : 1.0f) * R.lane * (c.lane + 0.5f), R.half, c.s + 1.5f);
      v.prev = v.pos, v.prev_yaw = v.yaw;
      float h = env.ground(p.x, p.y, v.pos.y + 1.0f);
      v.pos = {p.x, h > -1e8f ? h : v.pos.y, p.y};
      if (glm::distance(p, q) > 1e-3f) v.yaw = yaw_of(q - p);
      v.vel = glm::vec3(forward_at(v.yaw) * c.speed), v.ground = true;
    }
    c.close_ = full;
  }
  // the player ran into a car (once a second): a crime with the police about
  R.hit_t -= dt;
  if (R.rammed && mine && fabsf(mine->forward_speed()) > 4 && R.hit_t <= 0) R.hit_t = 1, g.happened("rammed", ""), R.crime(g, "hit_car");
  R.rammed = false;
  // people on the pavements: step aside from a car coming at them, knocked down by the player's
  float pv = num(R.spec["people"], "speed", 1.4f), cut = R.half + R.walk * 0.5f;
  for (Person& p : R.people) {
    if (p.down > 0) {
      if ((p.down -= dt) <= 0) { // up again somewhere else
        p.edge = R.rng() % R.edges.size(), p.s = 0;
        pick(R, p.edge, p.dir, false, p.next, p.ndir);
      }
      continue;
    }
    float end = 0;
    path_at(R, p.edge, p.dir, p.next, p.ndir, p.side * cut, cut, 0, &end);
    if ((p.s += pv * dt) > end) p.s -= end, p.edge = p.next, p.dir = p.ndir, pick(R, p.edge, p.dir, false, p.next, p.ndir);
    glm::vec2 a = path_at(R, p.edge, p.dir, p.next, p.ndir, p.side * cut, cut, p.s), b = path_at(R, p.edge, p.dir, p.next, p.ndir, p.side * cut, cut, p.s + 0.5f);
    glm::vec2 fwd = glm::distance(a, b) > 1e-4f ? glm::normalize(b - a) : glm::vec2(0, -1);
    bool danger = false;
    if (mine && glm::length(xz(mine->vel)) > 5) {
      glm::vec2 d = xz(p.pos) - xz(mine->pos), mv = glm::normalize(xz(mine->vel));
      danger = glm::length(d) < 7 && glm::dot(d, mv) > 0 && fabsf(glm::dot(d, right_of(mv))) < 2.5f;
    }
    p.dodge = danger ? std::min(2.5f, p.dodge + 3 * dt) : std::max(0.0f, p.dodge - dt);
    a += right_of(fwd) * p.side * p.dodge; // out, away from the road
    float h = env.ground(a.x, a.y, p.pos.y + 1.0f);
    p.pos = {a.x, (h > -1e8f ? h : p.pos.y) + 0.2f, a.y}, p.yaw = atan2f(fwd.x, fwd.y);
    if (mine && glm::length(xz(mine->vel)) > 4 && glm::distance(xz(p.pos), xz(mine->pos)) < mine->num("radius", 1) + 0.4f) {
      p.down = num(R.spec["people"], "knock", 4);
      g.happened("knocked", "");
      if (g.sfx) g.sfx("hurt");
      R.crime(g, "hit_person");
    }
  }
  // taking a car: the use key next to a slow one (the auto-player: the one it walked to)
  bool e_now = !g.ai && g.held("use"), pressed = e_now && !R.e_held;
  R.e_held = e_now;
  if (!riding && g.state == "play") {
    int best = -1;
    float bd = 1e30f;
    for (int i = 0; i < (int)R.cars.size(); i++) {
      const Car& c = R.cars[i];
      float d = glm::distance(xz(c.ride.pos), xz(P));
      if (!c.police && c.speed < 3 && d < c.ride.num("reach", 2.6f) + c.ride.num("radius", 1.1f) && d < bd) bd = d, best = i;
    }
    bool mine_key = g.use_mine("steal", best >= 0 ? bd : 1e30f);
    if (best >= 0 && ((pressed && mine_key) || (g.ai && R.steal >= 0 && R.cars[best].id == R.steal))) take(R, g, best);
    else if (best >= 0 && mine_key && !g.ai && g.hud_t <= 0 && g.hud.empty()) g.hud = g.key_name("use") + ": TAKE CAR", g.hud_t = 0.1f;
  } else g.use_mine("steal", 1e30f);
  // the law: police come for every star, lose a star out of their sight for cool s, busted when they box you in
  if (!R.wanted) return;
  int chasing = 0;
  float seen = 1e30f;
  for (const Car& c : R.cars)
    if (c.police) chasing++, seen = std::min(seen, glm::distance(xz(c.ride.pos), xz(P)));
  float sight = num(W, "sight", 60);
  if (R.stars > 0) {
    for (int k = chasing; k < R.stars * (int)num(W, "per_star", 1); k++) spawn(R, g, true, sight + num(W, "spawn_lo", 5), sight + num(W, "spawn_hi", 35)); // just out of sight: they see you before cool runs out
    if (seen < sight) R.cool_t = 0;
    else if ((R.cool_t += dt) >= num(W, "cool", 6)) {
      R.heat = (float)(R.stars - 1), R.cool_t = 0, R.stars--;
      if (R.stars <= 0) {
        R.heat = 0;
        g.happened("evaded", "");
        if (g.sfx) g.sfx("level_clear");
        if (!g.ai) g.hud = "LOST THEM", g.hud_t = 2;
      }
    }
    float slow = mine ? fabsf(mine->forward_speed()) : glm::length(xz(g.player.velocity));
    R.bust_t = seen < num(W, "bust_r", 6) && slow < 3 ? R.bust_t + dt : 0;
    if (R.bust_t >= num(W, "bust_t", 2)) busted(R, g);
  } else if (chasing) // nothing to chase: police out of sight go
    R.cars.erase(std::remove_if(R.cars.begin(), R.cars.end(), [&](auto& c) { return c.police && glm::distance(xz(c.ride.pos), xz(P)) > sight; }), R.cars.end());
}

// ---------- drawn frames ----------
void Roads::process(Game& g, float dt, glm::vec3) {
  Roads& R = *g.roads;
  float close_ = num(R.spec["people"], "near", 45), far_ = num(R.spec["people"], "draw", 70);
  for (Person& p : R.people) {
    float d = glm::distance(xz(p.pos), xz(g.player.position));
    p.drawn = d < far_;
    if (!p.drawn) continue;
    glm::mat4 at = glm::rotate(glm::translate(glm::mat4(1), p.pos), p.yaw, {0, 1, 0});
    if (p.down > 0) at = glm::rotate(glm::translate(at, {0, 0.25f, 0}), -1.5708f, {1, 0, 0}); // lying on the ground
    p.body.at = at;
    std::string clip = p.down > 0 ? "idle" : "walk";
    if (clip != p.clip) p.body.play(clip), p.clip = clip;
    if (d < close_) p.body.update(dt); // further: held in its last pose
  }
}

void Roads::draw(const Game& g) {
  const Roads& R = *g.roads;
  if (R.mesh.count) ps1_draw(R.mesh, world_material(), glm::mat4(1));
  float far_ = num(R.spec["traffic"], "draw", 180);
  for (const Car& c : R.cars)
    if (glm::distance(xz(c.ride.pos), xz(g.player.position)) < far_) model_draw(*c.ride.model, glm::scale(c.ride.at(c.ride.pos, c.ride.yaw), glm::vec3(c.ride.num("scale", 1))));
  for (const Person& p : R.people)
    if (p.drawn) p.body.draw();
}

void Roads::hud(const Game& g, uint8_t* px, int w, int h) {
  const Roads& R = *g.roads;
  if (!R.wanted || R.stars <= 0 || g.state != "play") return;
  int mx = (int)num(R.spec["wanted"], "max", 5);
  bool flash = R.cool_t > 0 && fmodf(R.cool_t, 0.5f) < 0.25f; // out of sight: the stars blink while they fade
  for (int i = 0; i < mx; i++) {
    float x = w - 10.0f - (mx - i) * 9.0f, y = 14;
    hud_put_fill(px, w, h, x - 1, y - 1, 8, 8, glm::vec4(0, 0, 0, 0.7f));
    if (i < R.stars && !flash) hud_put_fill(px, w, h, x, y, 6, 6, glm::vec4(1, 0.82f, 0.2f, 1));
  }
  hud_put_text(px, w, h, 8, w - 10.0f - mx * 9.0f - hud_text_w(8, "WANTED") - 4, 13, glm::vec4(1, 1, 1, 1), "WANTED", 2);
}

// ---------- the auto-player ----------
glm::vec3 Roads::aim(Game& g, glm::vec3 target) {
  Roads& R = *g.roads;
  R.steal = -1, R.road_to = glm::vec3(1e30f);
  if (!g.ai || g.state != "play") return target;
  bool riding = g.rides && g.rides->riding >= 0;
  std::string a = Ach::aim(g);
  bool evade = a.rfind("/ev/evaded", 0) == 0 && R.wanted;
  if (riding && R.stars > 0 && R.wanted) { // out of the police's sight: the junction furthest from every police car
    if ((R.flee_t -= 1.0f / 60) <= 0 || none(R.flee)) {
      R.flee_t = 1.5f;
      float best = -1;
      for (glm::vec2 n : R.nodes) {
        float d = glm::distance(n, xz(g.player.position));
        if (d < 30 || d > 160) continue;
        float m = 1e30f;
        for (const Car& c : R.cars)
          if (c.police) m = std::min(m, glm::distance(xz(c.ride.pos), n));
        if (m > best) best = m, R.flee = {n.x, g.player.position.y, n.y};
      }
      if (!none(R.flee)) R.to_flee = R.distances(R.nearest_node(xz(R.flee)));
    }
    if (none(R.flee) || R.to_flee.size() != R.nodes.size()) return target;
    // there along the roads (a car is slow through the trees): onto the nearest road, then junction by junction
    glm::vec2 P = xz(g.player.position);
    int ne = 0;
    float nd = 1e30f;
    for (int i = 0; i < (int)R.edges.size(); i++) {
      const Edge& e = R.edges[i];
      float t = std::clamp(glm::dot(P - R.nodes[e.a], e.f), 0.0f, e.len), d = glm::distance(P, R.nodes[e.a] + e.f * t);
      if (d < nd) nd = d, ne = i;
    }
    const Edge& e = R.edges[ne];
    if (nd > R.half + 1) { // off the road: to its nearest point, a little on the way
      float t = std::clamp(glm::dot(P - R.nodes[e.a], e.f), 0.0f, e.len);
      glm::vec2 q = R.nodes[e.a] + e.f * t;
      return R.road_to = {q.x, g.player.position.y, q.y};
    }
    auto score = [&](int n) { return glm::distance(P, R.nodes[n]) + R.to_flee[n]; };
    int to = score(e.a) < score(e.b) ? e.a : e.b;
    if (glm::distance(P, R.nodes[to]) < 9) { // at the junction: on to the neighbour nearer the way out
      int best = -1;
      float bv = 1e30f;
      for (int k : R.links[to]) {
        int o = R.edges[k].a == to ? R.edges[k].b : R.edges[k].a;
        if (R.edges[k].len + R.to_flee[o] < bv) bv = R.edges[k].len + R.to_flee[o], best = o;
      }
      if (best >= 0 && R.to_flee[to] > 1) to = best;
    }
    return R.road_to = {R.nodes[to].x, g.player.position.y, R.nodes[to].y};
  }
  R.flee = glm::vec3(1e30f);
  if (riding && evade && R.stars == 0) { // a getaway needs a crime: out, and take another car
    if (g.rides->list[g.rides->riding].driven > 30) g.rides->leave(g);
    else return target;
    riding = false;
  }
  if (riding || !(a.rfind("/ev/stole", 0) == 0 || evade)) return target;
  int best = -1;
  for (int i = 0; i < (int)R.cars.size(); i++)
    if (!R.cars[i].police && (best < 0 || glm::distance(R.cars[i].ride.pos, g.player.position) < glm::distance(R.cars[best].ride.pos, g.player.position))) best = i;
  if (best < 0) return target;
  const Car& c = R.cars[best];
  R.steal = c.id;
  if (g.rides) g.rides->aimed = -1; // not the parked ride the vehicle base picked
  float d = glm::distance(xz(c.ride.pos), xz(g.player.position));
  if (c.speed < 1 || d < 7) return c.ride.pos;
  return c.ride.pos + forward_at(c.ride.yaw) * std::min(12.0f, d); // into the road in front of it: it stops
}

std::string Roads::plan(const Game& g, const std::string& how) {
  const Roads& R = *g.roads;
  char b[220];
  bool riding = g.rides && g.rides->riding >= 0;
  float seen = 1e30f;
  for (const Car& c : R.cars)
    if (c.police) seen = std::min(seen, glm::distance(c.ride.pos, g.player.position));
  if (R.wanted && R.stars > 0 && riding && !none(R.flee)) {
    snprintf(b, sizeof b, "lose the police (%d star%s, the nearest police car %d m away): drive for the junction %d m off, out of their sight %.0f of %.0f s", R.stars, R.stars > 1 ? "s" : "",
             seen < 1e29f ? (int)seen : 0, (int)glm::distance(R.flee, g.player.position), R.cool_t, num(R.spec["wanted"], "cool", 6));
    return b;
  }
  if (R.steal >= 0)
    for (const Car& c : R.cars)
      if (c.id == R.steal) {
        snprintf(b, sizeof b, "step into the road in front of the %s %d m away so it stops, then take it", c.ride.kind.c_str(), (int)glm::distance(c.ride.pos, g.player.position));
        return b;
      }
  if (R.wanted && R.stars > 0) return snprintf(b, sizeof b, "wanted (%d star%s): keep out of the police's sight, then ", R.stars, R.stars > 1 ? "s" : ""), b + how;
  return how;
}

json Roads::achievements(const json& rec, json list) {
  if (!rec.is_object() || !rec.contains("roads") || !rec["roads"].is_object() || !list.is_array() || rec.value("genre", "") == "Block sandbox") return list;
  json f = read_json(res_path("res://game/roads.json"));
  for (json e : f.is_object() ? f.value("achievements", json::array()) : json::array())
    if (!e.value("wanted", false) || rec["roads"].contains("wanted")) e.erase("wanted"), list.push_back(e);
  return list;
}

json Roads::save() const { return {{"heat", heat}, {"stars", stars}, {"cool", cool_t}}; }
void Roads::load(const json& j) {
  if (!j.is_object()) return;
  heat = j.value("heat", 0.0f), stars = j.value("stars", 0), cool_t = j.value("cool", 0.0f);
}

// The auto-player in a car on the run: straight along the road to the next junction of its way out (the walking
// path round trees would take it off the road); anything else as it was.
glm::vec3 Roads::steer(Game& g, glm::vec3 want) {
  const Roads& R = *g.roads;
  if (!g.ai || none(R.road_to) || !(g.rides && g.rides->riding >= 0)) return want;
  glm::vec3 d = R.road_to - g.player.position;
  d.y = 0;
  return glm::length(d) > 0.5f ? normalized(d) : want;
}
