// --sim checks for roads, traffic and law (roads.h): a demo record in the scratch library (the walking sim template with
// a grid town and the wanted level), time injected, no real waiting: the graph and its ground, props kept off it, cars on
// their lanes taking junctions one at a time and stopping for what is in front, far cars slid without the mover, people
// on the pavements stepping aside and knocked down, taking a car, stars, police that come and bust you or lose you, a
// fixed level's roads, the cost per step, and the auto-player earning both achievements by itself.
// --sim road_pic <dir>: a junction with traffic and people, and a getaway with the stars up, for judging by eye.
#include "roads.h"
#include "achievements.h"
#include "game.h"
#include "gdmath.h"
#include "library.h"
#include <SDL3/SDL_scancode.h>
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

static const float DT = 1.0f / 60;

static json demo(const json& tmpl, const json& roads) {
  Json lib = Lib::read(Lib::PROMPTS, Json::object());
  json r = tmpl;
  r["prompt"] = "road check", r["title"] = "ROAD CHECK";
  r["roads"] = roads;
  r["achievements"] = Roads::achievements(r, json::array()); // only this base's: the auto-player aims at them
  lib["game"]["road check"] = Json::parse(r.dump());
  Lib::write(Lib::PROMPTS, lib);
  return json::parse(Lib::read(Lib::PROMPTS, Json::object())["game"]["road check"].dump());
}

static void open_game(Game& g, GodotRng& rng, const json& rec, bool ai) {
  quiet(g, rng);
  g.ready();
  g.ai = ai;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 300 && g.state != "title"; f++) step(g, DT);
  g.menu_choose(0);
}

static float lane_off(const Roads& R, const Roads::Car& c) { // how far a car is from the middle of its lane line (or the junction leg)
  glm::vec2 p(c.ride.pos.x, c.ride.pos.z), best(1e9f);
  float d = 1e9f;
  for (int e : {c.edge, c.next})
    for (int dir : {0, 1})
      for (float s = -R.half; s <= R.seg(e) + R.half; s += 0.25f) d = std::min(d, glm::distance(p, R.lane_at(e, dir, c.lane, s)));
  return d;
}

static void graph_and_traffic(const json& tmpl) {
  Json was = Lib::read(Lib::PROMPTS, Json::object());
  GodotRng rng(5);
  {
    Game g;
    open_game(g, rng, tmpl, true);
    check(!g.roads && !g.save().contains("roads") && Roads::achievements(tmpl, json::array()).empty(), "roads: a record without \"roads\" has none (no road, no traffic, no achievements: nothing changes for old games)");
    g.free_all();
  }
  json rec = demo(tmpl, {{"wanted", json::object()}});
  Game g;
  uint8_t keys[512] = {};
  open_game(g, rng, rec, false);
  g.keys = keys;
  Roads& R = *g.roads;
  int junctions = 0;
  for (auto& l : R.links) junctions += l.size() >= 3;
  std::vector<float> d0 = R.distances(0);
  bool sym = true;
  for (int n = 0; n < (int)R.nodes.size(); n++) sym &= fabsf(R.distances(n)[0] - d0[n]) < 0.01f;
  glm::vec3 st = v3(rec.value("start", json{0, 0, 0}));
  check(R.nodes.size() == 16 && R.edges.size() == 24 && junctions == 12 && sym && fabsf(d0[15] - 6 * 48) < 0.01f && R.on(R.nodes[5].x, R.nodes[5].y) && !R.on(st.x, st.z) && R.mesh.count > 0,
        fmt("roads: a 3 x 3 grid town round the start: %zu nodes, %zu edges, %d junctions, road distances both ways (corner to corner %.0f m), the start off the road in a block, road ground laid (%d indices)",
            R.nodes.size(), R.edges.size(), junctions, d0[15], R.mesh.count));
  int props = 0, on_road = 0;
  for (auto& [c, w] : g.gen.chunks)
    for (auto& it : w.items) {
      glm::vec3 p(it.at[3]);
      props++, on_road += R.on(p.x, p.z, R.walk);
    }
  check(props > 20 && on_road == 0, fmt("roads: the endless world puts no props on the roads or pavements (%d props near, %d on them)", props, on_road));
  // a minute of traffic, the player standing in a block
  std::vector<glm::vec3> from;
  for (auto& c : R.cars) from.push_back(c.ride.pos);
  size_t n0 = R.cars.size();
  float worst = 0, closest = 1e9f, slid = 0;
  int both = 0, near_steps = 0, far_steps = 0, waited = 0;
  std::set<int> lockers;
  for (int f = 0; f < 60 * 60; f++) {
    step(g, DT);
    for (auto& [n, l] : R.locks) lockers.insert(l.first);
    for (size_t i = 0; i < R.cars.size(); i++) {
      const Roads::Car& c = R.cars[i];
      if (f % 30 == 0) worst = std::max(worst, lane_off(R, c));
      (c.close_ ? near_steps : far_steps)++;
      waited += c.speed < 0.2f;
      for (size_t j = i + 1; j < R.cars.size(); j++) closest = std::min(closest, glm::distance(c.ride.pos, R.cars[j].ride.pos));
    }
    for (int n = 0; n < (int)R.nodes.size(); n++) {
      if (R.links[n].size() < 3) continue;
      int in = 0;
      for (auto& c : R.cars) in += fabsf(c.ride.pos.x - R.nodes[n].x) < R.half - 0.5f && fabsf(c.ride.pos.z - R.nodes[n].y) < R.half - 0.5f;
      both += in > 1;
    }
  }
  for (size_t i = 0; i < R.cars.size() && i < from.size(); i++) slid += glm::distance(R.cars[i].ride.pos, from[i]);
  check(R.cars.size() == n0 && n0 == 12 && worst < 1.6f && closest > 2.0f && slid > 12 * 60,
        fmt("traffic: %zu cars drive a minute on their lanes (at most %.2f m off the lane or junction leg), never into each other (closest %.1f m centre to centre: side by side in two lanes), %.0f m apart from where they began", R.cars.size(), worst, closest, slid));
  check(lockers.size() >= 6 && both == 0 && waited > 0, fmt("traffic: junctions are taken one car at a time (%zu cars held one; never two in a junction: %d steps), the others wait at the line (%d car-steps stopped)", lockers.size(), both, waited));
  check(near_steps > 0 && far_steps > 0, fmt("traffic: cars within %.0f m drive as the vehicle mover (%d car-steps), further ones slide along their lane (%d car-steps)", R.spec["traffic"].value("near", 70.0f), near_steps, far_steps));
  { // a car stops for the player standing in its lane, and for nothing else goes on
    Roads::Car* c = nullptr;
    for (auto& k : R.cars) if (k.close_ && k.speed > 5 && R.seg(k.edge) - k.s > 30) { c = &k; break; }
    if (!c) for (auto& k : R.cars) if (R.seg(k.edge) - k.s > 30) { c = &k; break; }
    glm::vec2 front = R.lane_at(c->edge, c->dir, c->lane, c->s + 22);
    g.player.position = {front.x, c->ride.pos.y + 0.1f, front.y};
    int id = c->id;
    for (int f = 0; f < 300; f++) step(g, DT);
    Roads::Car* k = nullptr;
    for (auto& o : R.cars) if (o.id == id) k = &o;
    float gap = k ? glm::distance(k->ride.pos, g.player.position) : 0;
    check(k && k->speed < 0.3f && gap > 3 && gap < 9, fmt("traffic: a car stops %.1f m short of the player standing in its lane (%.2f m/s)", gap, k ? k->speed : -1));
    // E next to it takes it: the player drives it, the car leaves the traffic, another one comes, one wanted star
    glm::vec3 side = k->ride.pos + rotated_y({1, 0, 0}, k->ride.yaw) * 2.5f;
    g.player.position = side;
    keys[SDL_SCANCODE_E] = 1, step(g, DT), keys[SDL_SCANCODE_E] = 0, step(g, DT);
    size_t traffic = 0;
    for (auto& o : R.cars) traffic += !o.police;
    bool in = g.rides->riding >= 0 && traffic == n0;
    for (auto& o : R.cars) in &= o.id != id;
    check(in && R.stars == 1 && g.rides->list.size() == 1, fmt("crime: E beside the stopped car takes it (riding %d, %zu traffic cars on the roads again), one wanted star (%d)", g.rides->riding, traffic, R.stars));
  }
  { // police come from out of sight for the star; standing still they box you in: busted, back at the start
    float sight = R.spec["wanted"].value("sight", 60.0f), first = 0;
    for (auto& c : R.cars) if (c.police) first = glm::distance(c.ride.pos, g.player.position);
    int pol = 0;
    for (auto& c : R.cars) pol += c.police;
    bool busted = false;
    float came = 0, nearest = 1e9f;
    g.happened = [&](const std::string& e, const std::string&) { busted |= e == "busted"; };
    for (int f = 0; f < 60 * 90 && !busted; f++) {
      step(g, DT), came = f * DT;
      for (auto& c : R.cars) if (c.police) nearest = std::min(nearest, glm::distance(c.ride.pos, g.player.position));
    }
    check(pol == 1 && first > sight && busted && R.stars == 0 && g.rides->riding < 0 && glm::distance(glm::vec2(g.player.position.x, g.player.position.z), glm::vec2(st.x, st.z)) < 1,
          fmt("police: one car comes for one star from out of sight (%.0f m), drives the roads to the player standing still and busts them in %.0f s (it came within %.1f m): no stars, out of the car, back at the start", first, came, nearest));
  }
  { // in a car, driving into a person knocks them down (a crime); people walk the pavements and step aside
    Roads::Person* p = &R.people[0];
    float worst_p = 0;
    for (int f = 0; f < 600; f++) {
      step(g, DT);
      for (auto& q : R.people) {
        glm::vec2 x(q.pos.x, q.pos.z);
        float m = 1e9f;
        for (auto& e : R.edges) {
          glm::vec2 d = x - R.nodes[e.a];
          float t = std::clamp(glm::dot(d, e.f), 0.0f, e.len);
          m = std::min(m, glm::distance(x, R.nodes[e.a] + e.f * t));
        }
        bool crossing = false; // crossing a junction: in its square
        for (auto& n : R.nodes) crossing |= glm::distance(n, x) < (R.half + R.walk) * 1.42f;
        if (q.down <= 0 && !crossing) worst_p = std::max(worst_p, fabsf(m - (R.half + R.walk * 0.5f)));
      }
    }
    check(worst_p < 1.0f, fmt("people: %zu walk the pavements (at most %.2f m off the pavement's middle, out of the junctions they cross)", R.people.size(), worst_p));
    for (auto& q : R.people) // one walking along x: the car comes down its pavement from behind
      if (q.down <= 0 && fabsf(R.edges[q.edge].f.x) > 0.9f) { p = &q; break; }
    float walk_x = (p->dir ? -R.edges[p->edge].f.x : R.edges[p->edge].f.x) > 0 ? 1.0f : -1.0f;
    g.rides->enter(g, 0);
    Ride& v = g.rides->list[0];
    v.pos = v.prev = p->pos + glm::vec3(-16 * walk_x, 0, 0), v.yaw = v.prev_yaw = v.cam_yaw = v.prev_cam = walk_x > 0 ? -PI / 2 : PI / 2, v.vel = glm::vec3(18 * walk_x, 0, 0);
    g.player.position = v.pos;
    float knocked = 0, stepped = 0;
    keys[SDL_SCANCODE_W] = 1;
    for (int f = 0; f < 90 && p->down <= 0; f++) step(g, DT), stepped = std::max(stepped, p->dodge);
    keys[SDL_SCANCODE_W] = 0;
    knocked = p->down;
    check(knocked > 0 && R.stars >= 1, fmt("people: the player's car driven at a person at speed: they try to step aside (%.1f m) and are knocked down (%.1f s), a crime (%d star)", stepped, knocked, R.stars));
    json saved = g.save();
    R.heat = 0, R.stars = 0;
    g.load(saved);
    check(R.stars >= 1, "roads: a live rebuild's saved moment keeps the wanted level");
  }
  g.free_all();

  // the cost: 64 cars, the player in the middle of the town (part near), then every one near (the worst case)
  for (float close_ : {70.0f, 1e9f}) {
    json r2 = rec;
    r2["roads"]["traffic"] = {{"count", 64}, {"near", close_}};
    r2["roads"]["grid"] = {{"cells", {5, 5}}, {"block", 48}};
    Game h;
    open_game(h, rng, r2, false);
    for (int f = 0; f < 60; f++) step(h, DT);
    int n_near = 0;
    for (auto& c : h.roads->cars) n_near += c.close_;
    auto t0 = std::chrono::steady_clock::now();
    for (int f = 0; f < 300; f++) Roads::tick(h, DT);
    double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count() / 300;
    check(h.roads->cars.size() == 64 && ms < (close_ < 1e8f ? 2.0 : 8.0), fmt("traffic cost: %zu cars, %d of them near (the full mover), %d people: %.3f ms a rule step, %.3f ms a near car (60 steps a second; bound %s)", h.roads->cars.size(), n_near, (int)h.roads->people.size(), ms, ms / std::max(1, n_near), close_ < 1e8f ? "2 ms" : "8 ms, the worst case"));
    h.free_all();
  }

  // a fixed level: a flat floor with a hand-made loop of roads (nodes and edges)
  {
    json lv = tmpl;
    lv.erase("world");
    lv["title"] = "ROAD LEVEL", lv["prompt"] = "road level check", lv["start"] = {0, 1, 0};
    lv["items"] = json::array({{{"p", {0, -0.5, 0}}, {"s", {200, 1, 200}}, {"c", "#557755"}}});
    lv["roads"] = json::object({{"nodes", {{-40, -40}, {40, -40}, {40, 40}, {-40, 40}, {0, -40}}}, {"edges", {{0, 4}, {4, 1}, {1, 2}, {2, 3}, {3, 0}, {4, 3}}}, {"traffic", {{"count", 6}}}, {"people", {{"count", 2}}}});
    Game h;
    open_game(h, rng, lv, false);
    std::vector<glm::vec3> a;
    for (auto& c : h.roads->cars) a.push_back(c.ride.pos);
    float hmax = 0, moved = 1e9f;
    for (int f = 0; f < 60 * 20; f++) {
      step(h, DT);
      for (auto& c : h.roads->cars) hmax = std::max(hmax, fabsf(c.ride.pos.y));
    }
    for (size_t i = 0; i < a.size(); i++) moved = std::min(moved, glm::distance(a[i], h.roads->cars[i].ride.pos));
    check(!h.has_gen && h.roads->edges.size() == 6 && h.roads->cars.size() == 6 && moved > 20 && hmax < 0.2f,
          fmt("roads: a fixed level's own nodes and edges: %zu edges, %zu cars drive (each at least %.0f m in 20 s) on its floor (at most %.2f m off it)", h.roads->edges.size(), h.roads->cars.size(), moved, hmax));
    h.free_all();
  }

  // the auto-player: takes a car, gets a star, loses the police, by itself, and says so
  Game b;
  open_game(b, rng, rec, true);
  json earned = json::array();
  double now = 0;
  sim_achievements(b, earned, now);
  std::set<std::string> said;
  int f = 0;
  for (; f < 60 * 600 && earned.size() < rec["achievements"].size(); f++) {
    step(b, DT), now = f * DT;
    if (f % 30 == 0 && b.state == "play")
      for (const char* k : {"step into the road in front of the", "lose the police"})
        if (b.plan().find(k) != std::string::npos) said.insert(k);
  }
  std::string ids;
  for (auto& e : earned) ids += e["id"].get<std::string>() + " " + std::to_string((int)e["t"].get<double>()) + "s, ";
  check(earned.size() == 2 && b.ach->earned.size() == 2, fmt("roads: the auto-player earns both road achievements by itself in %.0f s: %s", f * DT, ids.c_str()));
  check(said.size() == 2, fmt("roads: its goal and plan line says what it does (%zu of 2: stopping a car to take it, losing the police)", said.size()));
  b.free_all();
  std::filesystem::remove(user_file("achievements.json"));
  Lib::write(Lib::PROMPTS, was);
}

void road_checks(const json& tmpl) { graph_and_traffic(tmpl); }

int road_pic(const json& tmpl, const std::string& dir) {
  std::filesystem::create_directories(dir);
  Json was = Lib::read(Lib::PROMPTS, Json::object());
  json rec = demo(tmpl, {{"wanted", json::object()}, {"people", {{"count", 12}}}, {"traffic", {{"count", 20}}}});
  Game g;
  GodotRng rng(5);
  uint8_t keys[512] = {};
  open_game(g, rng, rec, false);
  g.keys = keys;
  Target t = target_create(276, 191);
  std::vector<uint8_t> px(276 * 191 * 4);
  auto shoot = [&](const std::string& name) {
    tv_frame(g, t, px);
    for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
    stbi_flip_vertically_on_write(1);
    stbi_write_png((dir + "/" + name + ".png").c_str(), 276, 191, 4, px.data(), 276 * 4);
    printf("%s/%s.png\n", dir.c_str(), name.c_str());
  };
  Roads& R = *g.roads;
  for (int f = 0; f < 60 * 20; f++) step(g, DT);
  glm::vec2 n = R.nodes[5], at = n + glm::vec2(R.half + R.walk * 0.5f, R.half + 14); // on a pavement, looking at a junction
  g.player.position = {at.x, (float)g.gen.height(at.x, at.y), at.y};
  glm::vec2 d = n - at;
  g.yaw = atan2f(-d.x, -d.y) + 0.3f, g.pitch = -0.12f;
  for (int f = 0; f < 30; f++) step(g, DT);
  g.hud = "", g.hud_t = 0;
  shoot("junction");
  // a getaway: a car taken, the stars up, the chase camera
  R.cars[0].speed = 0, R.cars[0].ride.vel = glm::vec3(0);
  g.player.position = R.cars[0].ride.pos + glm::vec3(1, 0, 1);
  R.crime(g, "hit_person"), R.crime(g, "hit_person");
  keys[SDL_SCANCODE_E] = 1, step(g, DT), keys[SDL_SCANCODE_E] = 0;
  keys[SDL_SCANCODE_W] = 1;
  for (int f = 0; f < 150; f++) step(g, DT);
  g.hud = "", g.hud_t = 0;
  shoot("getaway");
  g.free_all();
  Lib::write(Lib::PROMPTS, was);
  return 0;
}
