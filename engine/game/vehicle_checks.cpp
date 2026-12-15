// --sim checks for the vehicle mover (vehicle.h): the handling on made-up ground (time injected, no real waiting),
// then a demo record in the scratch library (the walking sim template with a car, a mount and a boat): getting in and
// out by keys, the chase camera, a live rebuild keeping the ride, and the auto-player earning the vehicle achievements.
// --sim vehicle_pic <dir>: a picture of each kind being ridden, for judging by eye.
#include "vehicle.h"
#include "achievements.h"
#include "game.h"
#include "gdmath.h"
#include "library.h"
#include "ui_kit.h"
#include <SDL3/SDL_scancode.h>
#include <filesystem>
#include <stb_image_write.h>
using nlohmann::json;
using namespace gd;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
glm::mat4 camera(const Game& g);
void sim_achievements(Game& g, json& earned, const double& t);
void tv_frame(Game& g, const Target& target, std::vector<uint8_t>& px); // sim_box.cpp
float solid_floor(const Solid& s, float x, float z, float y, float h);  // vehicle.cpp
glm::vec2 solid_push(const Solid& s, glm::vec3 p, float r);

static const float DT = 1.0f / 60;
static Ride made(const char* kind, float speed = 0, float yaw = 0) {
  static json kinds = read_json(res_path("res://game/vehicles.json"));
  Ride r;
  r.setup({{"kind", kind}}, kinds);
  r.yaw = r.prev_yaw = r.cam_yaw = yaw;
  r.vel = forward_at(yaw) * speed;
  return r;
}
static RideEnv flat() { RideEnv e; e.ground = [](float, float, float) { return 0.0f; }; return e; }
static RideEnv over(std::vector<Solid> solids, std::function<float(float, float)> floor = nullptr) {
  RideEnv e;
  e.ground = [solids, floor](float x, float z, float y) {
    float h = floor ? floor(x, z) : 0.0f;
    for (auto& s : solids) h = solid_floor(s, x, z, y, h);
    return h;
  };
  e.push = [solids](glm::vec3 p, float r) {
    glm::vec2 sum(0);
    for (auto& s : solids) sum += solid_push(s, p + glm::vec3(sum.x, 0, sum.y), r);
    return sum;
  };
  return e;
}
static float slip(const Ride& r) { // degrees between where it points and where it goes
  glm::vec2 v(r.vel.x, r.vel.z), f(forward_at(r.yaw).x, forward_at(r.yaw).z);
  return glm::length(v) < 0.5f ? 0.0f : glm::degrees(acosf(std::clamp(glm::dot(glm::normalize(v), f), -1.0f, 1.0f)));
}
static float yaw_rate(const char* kind, float speed, bool drift, float secs, float* slip_max = nullptr) { // held speed, full right lock
  Ride r = made(kind, speed);
  RideEnv e = flat();
  float y0 = 0;
  int n = (int)(secs * 60);
  for (int i = 0; i < n; i++) {
    if (!drift) r.vel = glm::vec3(forward_at(r.yaw) * speed); // grip turn: the speed held
    if (i == n - 30) y0 = r.yaw;
    r.step(DT, {drift ? 1.0f : 0.0f, 1, drift, false, false}, e);
    if (slip_max) *slip_max = std::max(*slip_max, slip(r));
  }
  return (r.yaw - y0) / 0.5f;
}

static void handling() {
  { // throttle: gears in order, top speed, straight
    Ride r = made("car");
    RideEnv e = flat();
    std::vector<int> gears;
    float t95 = -1, top = r.num("top");
    for (int i = 0; i < 600; i++) {
      r.step(DT, {1, 0}, e);
      if (gears.empty() || gears.back() != r.gear) gears.push_back(r.gear);
      if (t95 < 0 && r.forward_speed() >= 0.95f * top) t95 = (i + 1) * DT;
    }
    bool order = (int)gears.size() == (int)r.spec["gears"].size();
    for (size_t i = 0; i < gears.size(); i++) order &= gears[i] == (int)i + 1;
    check(order && t95 > 0 && t95 < 10 && r.forward_speed() <= top + 0.01f && fabsf(r.yaw) < 0.017f,
          fmt("vehicle: full throttle goes up through %zu gears in order, 95%% of top speed %.0f m/s in %.1f s, straight (heading %.2f deg)", gears.size(), top, t95, glm::degrees(r.yaw)));
    float stop = -1, d0 = r.pos.z;
    for (int i = 0; i < 600; i++) {
      r.step(DT, {-1, 0}, e);
      if (stop < 0 && r.forward_speed() <= 0) stop = (i + 1) * DT, d0 = fabsf(r.pos.z - d0);
    }
    check(stop > 0 && stop < 2.0f && fabsf(r.forward_speed() + r.num("reverse")) < 0.01f,
          fmt("vehicle: braking stops it from top speed in %.2f s (%.0f m), holding brake then reverses at %.1f m/s", stop, d0, -r.forward_speed()));
  }
  { // steering: quicker slow than fast; right is right
    float slow = yaw_rate("car", 6, false, 1.5f), fast = yaw_rate("car", 18, false, 1.5f);
    float r_slow = 6 / fabsf(slow), r_fast = 18 / fabsf(fast);
    check(slow < 0 && fast < 0 && r_fast > r_slow * 2, fmt("vehicle: steering lock narrows with speed: full right turns %.1f m wide at 6 m/s, %.1f m at 18 m/s", r_slow, r_fast));
    float grip_slip = 0, drift_slip = 0;
    float grip = yaw_rate("car", 20, false, 1.2f, &grip_slip), drift = yaw_rate("car", 20, true, 1.2f, &drift_slip);
    check(fabsf(drift) > 1.2f * fabsf(grip) && drift_slip > 15 && grip_slip < 8,
          fmt("vehicle: a held drift turns %.2f rad/s against %.2f gripping, the back out %.0f deg (gripping %.1f)", fabsf(drift), fabsf(grip), drift_slip, grip_slip));
    Ride r = made("car", 20);
    RideEnv e = flat();
    for (int i = 0; i < 80; i++) r.step(DT, {1, 1, true}, e); // 1.33 s: stage 2
    int stage = r.stage;
    float best = 0;
    bool told = false;
    for (int i = 0; i < 60; i++) {
      r.step(DT, {1, 0, false}, e);
      for (auto& [ev, w] : r.events) told |= ev == "drift" && w == "car";
      best = std::max(best, r.forward_speed());
    }
    check(stage == 2 && told && best > r.num("top") + 1, fmt("vehicle: let go at drift stage %d: a boost to %.1f m/s over the %.0f m/s top, the drift event told", stage, best, r.num("top")));
    Ride k = made("kart", 15);
    float lift = 0;
    for (int i = 0; i < 30; i++) k.step(DT, {1, 1, true}, e), lift = std::max(lift, k.pos.y);
    check(lift > 0.1f && k.drifting, fmt("vehicle: the kart hops %.2f m as its drift starts (data: hop)", lift));
  }
  { // off a 2 m ledge: in the air, lands once, never under the floor
    Ride r = made("car", 20);
    r.pos.y = 2;
    RideEnv e;
    e.ground = [](float, float z, float) { return z > -20 ? 2.0f : 0.0f; };
    float under = 0, air = 0;
    int landed = 0;
    for (int i = 0; i < 180; i++) {
      r.step(DT, {1, 0}, e);
      under = std::min(under, r.pos.y - e.ground(r.pos.x, r.pos.z, 9));
      air += !r.ground * DT;
      for (auto& [ev, w] : r.events) landed += ev == "landed";
    }
    check(landed == 1 && air > 0.3f && under > -0.01f && r.ground, fmt("vehicle: off a 2 m ledge at 20 m/s: %.2f s in the air, one landing, never under the floor (%.3f m)", air, under));
    Ride j = made("car", 20); // up a 17 degree ramp: the climb carries it into the air at the top
    e.ground = [](float, float z, float) { return z > -10 ? 0.0f : z > -20 ? (-10 - z) * 0.3f : 0.0f; };
    float peak = 0;
    for (int i = 0; i < 180; i++) j.step(DT, {1, 0}, e), peak = j.pos.z < -20 ? std::max(peak, j.pos.y) : peak;
    check(peak > 3.4f, fmt("vehicle: a ramp 3 m high throws it %.2f m over its top", peak - 3));
  }
  { // walls and kerbs
    Solid wall{{0, 1, -10}, {10, 2, 1}, 0}, kerb{{0, 0.15f, -10}, {10, 0.3f, 1}, 0};
    Ride r = made("car", 20);
    RideEnv e = over({wall});
    float closest = 99, after = 0;
    bool hit = false;
    for (int i = 0; i < 120; i++) {
      r.step(DT, {1, 0.1f}, e);
      glm::vec2 q(std::clamp(r.pos.x, -5.0f, 5.0f), std::clamp(r.pos.z, -10.5f, -9.5f));
      closest = std::min(closest, glm::distance(q, glm::vec2(r.pos.x, r.pos.z)));
      if (hit) after = std::max(after, glm::length(glm::vec2(r.vel.x, r.vel.z)));
      hit |= r.bumped;
    }
    check(hit && closest > r.num("radius") - 0.05f && after < 12, fmt("vehicle: into a wall at 20 m/s: stops at its edge (%.2f m from it, radius %.1f), slides on at most %.1f m/s", closest, r.num("radius"), after));
    Ride k = made("car", 12);
    e = over({kerb});
    float high = 0;
    for (int i = 0; i < 120; i++) k.step(DT, {1, 0}, e), high = std::max(high, k.pos.y);
    check(k.pos.z < -14 && high > 0.29f, fmt("vehicle: a 0.3 m kerb is driven over (up %.2f m, on to z %.0f)", high, k.pos.z));
  }
  { // the shore: a boat stays on water, a car out of it; a boat slides more than a car
    RideEnv e = flat();
    e.water = [](float x, float) { return x < 20; };
    Ride b = made("boat", 0, -PI / 2), c = made("car", 0, PI / 2);
    c.pos.x = 25;
    float bx = 0, cx = 99;
    for (int i = 0; i < 600; i++) b.step(DT, {1, 0}, e), c.step(DT, {1, 0}, e), bx = std::max(bx, b.pos.x), cx = std::min(cx, c.pos.x);
    check(bx > 10 && bx < 20 && cx >= 20, fmt("vehicle: a boat sails %.0f m and stops at the shore (x %.1f < 20); a car stops at the water's edge (x %.1f)", bx, bx, cx));
    float bs = 0, cs = 0;
    yaw_rate("boat", 7, false, 0.1f);
    Ride bb = made("boat", 7), cc = made("car", 7);
    RideEnv fl = flat();
    for (int i = 0; i < 90; i++) bb.step(DT, {0.5f, 1}, fl), cc.step(DT, {0.5f, 1}, fl), bs = std::max(bs, slip(bb)), cs = std::max(cs, slip(cc));
    check(bs > 2 * cs && bs > 10, fmt("vehicle: same mover, boat numbers: it slides %.0f deg in a turn where a car slides %.1f", bs, cs));
  }
  { // a mount: jumps, gallops on its breath, tires
    Ride m = made("mount");
    RideEnv e = flat();
    float air = 0;
    int landed = 0;
    m.step(DT, {0, 0, false, true}, e);
    for (int i = 0; i < 120; i++) {
      air += !m.ground * DT;
      m.step(DT, {}, e);
      for (auto& [ev, w] : m.events) landed += ev == "landed" && w == "mount";
    }
    float best = 0, slow = 0, out = -1;
    for (int i = 0; i < 600; i++) {
      m.step(DT, {1, 0, false, false, true}, e);
      best = std::max(best, m.forward_speed());
      if (out < 0 && m.stamina <= 0) out = (i + 1) * DT;
    }
    slow = m.forward_speed();
    check(air > 0.4f && landed == 1 && best > m.num("boost_top") - 0.5f && out > 5 && out < 7 && slow < m.num("top") + 0.3f,
          fmt("vehicle: same mover, mount numbers: Space jumps (%.2f s up), Shift gallops at %.1f m/s for %.1f s of breath, then back to %.1f", air, best, out, slow));
  }
}

// The demo record: the walking sim template with a car, a mount and a boat, its own achievements (the vehicle kinds
// the auto-player must earn), put in this run's scratch library.
static json demo() {
  Json lib = Lib::read(Lib::PROMPTS, Json::object());
  json r = json::parse(lib["game"]["endless walking simulator through meadows, forests and ruins"].dump());
  r["prompt"] = "vehicle check", r["title"] = "VEHICLE CHECK";
  for (auto& bm : r["world"]["biomes"]) bm["density"] = bm.value("density", 1.0) * 0.25; // open country to drive in
  r["vehicles"] = {{{"kind", "car"}, {"at", {6, -6}}, {"yaw", 0}}, {{"kind", "mount"}, {"at", {-6, -6}}}, {{"kind", "boat"}, {"at", {0, 0}}}};
  r["achievements"] = {
      {{"id", "behind_the_wheel"}, {"name", "Behind the Wheel"}, {"text", "Get in a car."}, {"at", "/ev/board/car"}, {"plan", "walk to the car and get in"}},
      {{"id", "sideways"}, {"name", "Sideways"}, {"text", "Drift for a boost."}, {"at", "/ev/drift"}, {"plan", "drive fast, hold a drift through a turn and let go for a boost"}},
      {{"id", "saddle_up"}, {"name", "Saddle Up"}, {"text", "Climb on a mount."}, {"at", "/ev/board/mount"}, {"plan", "walk to the mount and climb on"}},
      {{"id", "air_time"}, {"name", "Air Time"}, {"text", "Land a jump."}, {"at", "/ev/landed"}, {"plan", "jump with the mount and land"}},
      {{"id", "cast_off"}, {"name", "Cast Off"}, {"text", "Get in a boat."}, {"at", "/ev/board/boat"}, {"plan", "walk to the boat on the water and get in"}},
      {{"id", "road_trip"}, {"name", "Road Trip"}, {"text", "Travel 500 m in vehicles."}, {"at", "/ev/drove"}, {"n", 5}, {"plan", "drive, ride or sail 500 m"}}};
  lib["game"]["vehicle check"] = Json::parse(r.dump());
  Lib::write(Lib::PROMPTS, lib);
  return json::parse(Lib::read(Lib::PROMPTS, Json::object())["game"]["vehicle check"].dump());
}

static void open_game(Game& g, GodotRng& rng, const json& rec, bool ai) {
  quiet(g, rng);
  g.ready();
  g.ai = ai;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 300 && g.state != "title"; f++) step(g, DT);
  g.menu_choose(0);
}

static void game_checks() {
  Json was = Lib::read(Lib::PROMPTS, Json::object());
  GodotRng rng(5);
  {
    Game g;
    open_game(g, rng, json::parse(was["game"]["endless walking simulator through meadows, forests and ruins"].dump()), true);
    check(!g.rides && !g.save().contains("rides"), "vehicle: a record without \"vehicles\" has none (nothing changes for old games)");
    g.free_all();
  }
  json rec = demo();
  Game g;
  uint8_t keys[512] = {};
  open_game(g, rng, rec, false);
  g.keys = keys;
  Rides& R = *g.rides;
  bool placed = R.list.size() == 3 && g.gen.ground(R.list[2].pos.x, R.list[2].pos.z).second == 2 && R.list[1].moves;
  for (auto& v : R.list) placed &= fabsf(v.pos.y - g.gen.surface(v.pos.x, v.pos.z)) < 0.3f;
  check(placed && g.state == "play", fmt("vehicle demo: a car, a mount (legs moving: %d) and a boat on the nearest water (%.0f m out) stand on the ground", (int)R.list[1].moves, glm::length(glm::vec2(R.list[2].pos.x, R.list[2].pos.z))));
  Ride& car = R.list[0];
  for (int k = 0; k < 16; k++) { // the human points it at open ground (40 m clear)
    float y = k * PI / 8;
    bool clear = true;
    for (float d = 2; d < 40 && clear; d += 1) clear = glm::length(R.env(g).push(car.pos + forward_at(y) * d + glm::vec3(0, 0.35f, 0), 1.2f)) < 1e-4f;
    if (clear) { car.yaw = car.prev_yaw = car.cam_yaw = car.prev_cam = y; break; }
  }
  g.player.position = car.pos + glm::vec3(3, 0.2f, 0);
  auto press = [&](int k) { keys[k] = 1, step(g, DT), keys[k] = 0, step(g, DT); };
  for (int f = 0; f < 10; f++) step(g, DT);
  press(SDL_SCANCODE_E);
  bool in = R.riding == 0 && g.hud.find("E: OUT") == 0;
  glm::vec3 from = g.player.position;
  keys[SDL_SCANCODE_W] = 1;
  for (int f = 0; f < 180; f++) step(g, DT);
  keys[SDL_SCANCODE_W] = 0;
  glm::vec3 eye(camera(g)[3]);
  float drove = glm::length(glm::vec2(g.player.position.x - from.x, g.player.position.z - from.z)), back = glm::dot(eye - g.player.position, forward_at(car.yaw));
  check(in && drove > 15 && g.player.position == car.pos && back < -4 && glm::distance(eye, g.player.position) < 10,
        fmt("vehicle: E next to the car gets in; W drives the player %.0f m in 3 s; the chase camera sits %.1f m behind", drove, -back));
  keys[SDL_SCANCODE_S] = 1;
  for (int f = 0; f < 120; f++) step(g, DT);
  keys[SDL_SCANCODE_S] = 0;
  json saved = g.save();
  glm::vec3 kept = car.pos;
  press(SDL_SCANCODE_E);
  glm::vec3 out = g.player.position;
  bool clear = R.riding < 0 && glm::length(R.env(g).push(out + glm::vec3(0, 0.1f, 0), 0.3f)) < 1e-4f && glm::distance(out, car.pos) > car.num("radius");
  keys[SDL_SCANCODE_W] = 1;
  for (int f = 0; f < 60; f++) step(g, DT);
  keys[SDL_SCANCODE_W] = 0;
  float walked = glm::length(glm::vec2(g.player.position.x - out.x, g.player.position.z - out.z));
  check(clear && walked > 2.5f && walked < 4.5f, fmt("vehicle: E again gets out beside the car (%.1f m from it, clear of things); then W walks again (%.1f m in 1 s)", glm::distance(out, car.pos), walked));
  g.load(saved);
  check(R.riding == 0 && glm::distance(car.pos, kept) < 0.01f && g.player.position == car.pos, "vehicle: a live rebuild's saved moment keeps the player in the car where it was");
  g.free_all();

  // the auto-player: its achievements one after another, by itself
  Game b;
  open_game(b, rng, rec, true);
  json earned = json::array();
  double now = 0;
  sim_achievements(b, earned, now);
  std::set<std::string> said;
  int f = 0;
  for (; f < 60 * 600 && earned.size() < rec["achievements"].size(); f++) {
    step(b, DT), now = f * DT;
    if (f % 120 == 0 && b.state == "play")
      for (const char* k : {"walk to the car", "drive the car", "ride the mount", "sail the boat", "hold a drift", "jump now and then"})
        if (b.plan().find(k) != std::string::npos) said.insert(k);
  }
  std::string ids;
  for (auto& e : earned) ids += e["id"].get<std::string>() + " " + std::to_string((int)e["t"].get<double>()) + "s, ";
  check(earned.size() == rec["achievements"].size() && b.ach->earned.size() == earned.size(), fmt("vehicle: the auto-player earns all %zu vehicle achievements by itself in %.0f s: %s", rec["achievements"].size(), f * DT, ids.c_str()));
  std::string lines;
  for (auto& s : said) lines += s + "; ";
  check(said.size() == 6, fmt("vehicle: its goal and plan line says what it does with them (%zu of 6: %s)", said.size(), lines.c_str()));
  b.free_all();
  std::filesystem::remove(user_file("achievements.json"));
  Lib::write(Lib::PROMPTS, was);
}

// cockpit-view for a car, surface-grip and vehicle-tuning (extras_b): what each changes in the ride
static void ride_extras() {
  { // the mover alone: half the top speed and grip on a surface that gives half (top_mul, grip_mul)
    float top[2], side[2];
    for (int k = 0; k < 2; k++) {
      Ride r = made("car");
      r.top_mul = r.grip_mul = k ? 0.5f : 1.0f;
      RideEnv e = flat();
      RideIn in;
      in.throttle = 1;
      for (int f = 0; f < 600; f++) r.step(DT, in, e);
      top[k] = r.forward_speed();
      glm::vec3 right = rotated_y({1, 0, 0}, r.yaw);
      r.vel += right * 5.0f;
      r.step(DT, RideIn{}, e);
      side[k] = glm::dot(r.vel, rotated_y({1, 0, 0}, r.yaw));
    }
    check(fabsf(top[1] - top[0] * 0.5f) < 0.3f && side[1] > side[0], fmt("vehicle surface-grip: on a half-grip half-speed surface a car tops out at %.1f m/s (%.1f on the road) and keeps more of a sideways slide (%.2f vs %.2f m/s)", top[1], top[0], side[1], side[0]));
  }
  Json was = Lib::read(Lib::PROMPTS, Json::object());
  GodotRng rng(5);
  json rec = demo();
  rec["cockpit"] = true;
  rec["extras_b"] = {{"grip", {{"road", {{"grip", 1}, {"speed", 1}}}, {"offroad", {{"grip", 0.4}, {"speed", 0.5}}}}},
                     {"tuning", {{"base_power", 10}, {"parts", {{"engine", {{"stat", "power"}, {"per", 5}, {"max", 1}}}}}}}};
  Game g;
  uint8_t keys[512] = {};
  open_game(g, rng, rec, false);
  g.keys = keys;
  Rides& R = *g.rides;
  R.enter(g, 0), step(g, DT);
  float in_seat = glm::distance(glm::vec3(camera(g)[3]), g.player.position);
  keys[g.key("cockpit")] = 1, step(g, DT), keys[g.key("cockpit")] = 0, step(g, DT);
  float chase = glm::distance(glm::vec3(camera(g)[3]), g.player.position);
  check(in_seat < 2 && !R.cockpit && chase > 4, fmt("vehicle cockpit-view: a record's \"cockpit\": true puts the camera in the seat (%.1f m from it); C goes back to the chase camera (%.1f m)", in_seat, chase));
  Ride& car = R.list[0];
  g.happened("bought", "engine"), g.happened("bought", "engine"), step(g, DT); // the second is over its max
  float surf = car.on_road ? 1.0f : 0.5f;
  check(fabsf(car.top_mul - surf * 1.5f) < 1e-3f && car.grip_mul == (car.on_road ? 1.0f : 0.4f) && g.flag("tuned:engine"),
        fmt("vehicle-tuning: an engine bought in a shop (max 1) takes power 10 to 15: the car's top speed x %.2f (surface x %.1f); grip x %.1f", car.top_mul, surf, car.grip_mul));
  g.free_all();
  Lib::write(Lib::PROMPTS, was);
}

static void speedometer_checks() {
  Game g;
  g.state = "play";
  g.rec = {{"speedometer", {{"source", "ground"}, {"unit", "km/h"}, {"revs", true}, {"limit", 80},
                           {"zones", json::array({{{"bounds", {-4, -6, 4, 1}}, {"limit", 50}}})}}}};
  Rides rides;
  rides.list.push_back(made("car"));
  rides.riding = 0;
  auto& car = rides.list[0];
  car.pos = {0, 0, -2};
  car.vel = {3, 20, -4};
  const auto ground = rides.speedometer(g);
  car.pos.z = -10;
  car.gear = 3;
  const auto highway = rides.speedometer(g);
  std::vector<uint8_t> enabled(320 * 180 * 4), disabled(enabled.size());
  UiCanvas on{g, enabled.data(), 320, 180, glm::vec2(-1)}, off{g, disabled.data(), 320, 180, glm::vec2(-1)};
  rides.hud(g, on);
  g.rec["speedometer"] = false;
  rides.hud(g, off);
  check(ground && highway && ground->speed == 18 && ground->limit == 50 && highway->limit == 80 &&
            ground->unit == "KM/H" && ground->revs > highway->revs && !rides.speedometer(g) && enabled != disabled,
        "vehicle HUD: horizontal speed ignores vertical motion, current speed limits follow zones, and revs fall after an upshift");
  g.rec["speedometer"] = {{"source", "air"}, {"unit", "kt"}};
  const bool no_ground = !rides.speedometer(g);
  rides.list[0] = made("plane");
  rides.list[0].vel = {3, 4, 12};
  const auto flight = rides.speedometer(g);
  check(no_ground && flight && flight->speed == 25 && flight->unit == "KT", "airspeed HUD: live flight velocity converts to knots");
  g.free_all();
}

void vehicle_checks() {
  speedometer_checks();
  handling();
  game_checks();
  ride_extras();
}

int vehicle_pic(const std::string& dir) {
  std::filesystem::create_directories(dir);
  json rec = demo();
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
  Rides& R = *g.rides;
  for (int i = 0; i < (int)R.list.size(); i++) {
    Ride& v = R.list[i];
    g.player.position = v.pos + glm::vec3(0, 0.5f, 0);
    step(g, DT);
    R.enter(g, i);
    keys[SDL_SCANCODE_W] = 1, keys[SDL_SCANCODE_D] = i == 0;
    for (int f = 0; f < 100; f++) step(g, DT);
    keys[SDL_SCANCODE_SPACE] = i == 0; // the car drifts in its picture
    for (int f = 0; f < 30; f++) step(g, DT);
    g.hud = "", g.hud_t = 0; // the E hint would cover the rider
    shoot(v.kind);
    keys[SDL_SCANCODE_W] = keys[SDL_SCANCODE_D] = keys[SDL_SCANCODE_SPACE] = 0;
    for (int f = 0; f < 90; f++) step(g, DT);
    R.leave(g);
    { // on foot to its right, looking at it: its front is on the picture's right
      glm::vec3 side = gd::rotated_y({1, 0, 0}, v.yaw);
      g.player.position = v.pos + side * (v.num("length", 3) * 0.6f + 2.0f), g.player.position.y = g.gen.height(g.player.position.x, g.player.position.z);
      glm::vec3 d = v.pos - g.player.position;
      g.yaw = atan2f(-d.x, -d.z), g.pitch = -0.25f;
      step(g, DT);
      shoot(v.kind + "_parked");
    }
  }
  g.free_all();
  return 0;
}
