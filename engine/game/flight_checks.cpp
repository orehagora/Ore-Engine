// --sim checks for the flight mover (flight.h): each flying kind's handling on made-up ground (time injected, no real
// waiting), the auto-player flying every kind through three rings and down again, then a demo record in the scratch
// library (the walking sim template with a plane and three rings): getting in, the throttle, the chase and cockpit
// cameras, guns on the nose, a live rebuild keeping the flight, and the auto-player taking off, flying the rings and
// landing by itself for its achievements. --sim flight_pic <dir>: a picture of each kind in the air.
#include "flight.h"
#include "achievements.h"
#include "game.h"
#include "gdmath.h"
#include "guns.h"
#include "library.h"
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

static const float DT = 1.0f / 60, D2R = PI / 180;
static Ride made(const char* kind, json over = json::object()) {
  static json kinds = read_json(res_path("res://game/vehicles.json"));
  Ride r;
  over["kind"] = kind;
  r.setup(over, kinds);
  return r;
}
static RideEnv flat() { RideEnv e; e.ground = [](float, float, float) { return 0.0f; }; return e; }
static Ride aloft(const char* kind, float y, float speed, json over = json::object()) { // in the air, level, flying north
  Ride r = made(kind, over);
  r.pos = r.prev = r.home = {0, y, 0}, r.ground = false, r.vel = forward_at(0) * speed, r.thr = 0.5f;
  return r;
}
static int count(const Ride& r, const char* ev) {
  int n = 0;
  for (auto& [e, w] : r.events) n += e == ev;
  return n;
}

static void handling() {
  RideEnv e = flat();
  { // a plane: the take-off run waits for the stall speed, then it climbs away
    Ride p = made("plane");
    float lift_at = -1, t_up = 0, high = 0;
    int offs = 0;
    for (int i = 0; i < 60 * 20; i++) {
      p.step(DT, {1, 0, false, false, false, t_up < 1.5f ? 1.0f : 0.0f}, e);
      if (count(p, "took_off")) offs++, lift_at = glm::length(p.vel);
      if (!p.ground) t_up += DT;
      high = std::max(high, p.pos.y);
    }
    check(offs == 1 && lift_at >= p.num("stall") && high > 40 && p.thr > 0.99f && !p.crashed,
          fmt("flight: a plane on full throttle and back stick rolls to %.0f m/s (stall %.0f) before it leaves the floor once, then climbs to %.0f m", lift_at, p.num("stall"), high));
  }
  { // the stall: slow and nose up, the nose drops and the speed comes back (a soft floor)
    Ride p = aloft("plane", 300, 9);
    p.pitch = 20 * D2R, p.thr = 0;
    float low_pitch = 1, best = 0, fall = 0;
    for (int i = 0; i < 60 * 12; i++) {
      p.step(DT, {}, e);
      low_pitch = std::min(low_pitch, p.pitch), fall = std::min(fall, p.vel.y);
      if (i > 60 * 6) best = std::max(best, glm::length(p.vel));
    }
    check(low_pitch < 0 && best > p.num("stall") * 0.85f && fall > -30 && 300 - p.pos.y < 250 && !p.crashed,
          fmt("flight: a stall at 9 m/s drops the nose (to %.0f deg) and the dive brings the speed back to %.0f m/s; it sinks %.0f m, never faster than %.0f m/s", glm::degrees(low_pitch), best, 300 - p.pos.y, -fall));
  }
  { // banking turns it; the wings level themselves with "assist", stay banked without
    float yaw = 0, rolled = 0, after = 0, after_sim = 0;
    for (int assist : {1, 0}) {
      Ride p = aloft("plane", 200, 40, {{"assist", assist}});
      for (int i = 0; i < 60; i++) p.step(DT, {0, 0, false, false, false, 0, 1}, e);
      if (assist) rolled = p.roll;
      for (int i = 0; i < 180; i++) p.step(DT, {}, e);
      (assist ? after : after_sim) = p.roll, yaw = assist ? p.yaw : yaw;
    }
    check(rolled > 60 * D2R && yaw < -0.5f && fabsf(after) < 0.05f && after_sim > 60 * D2R,
          fmt("flight: right stick banks the plane %.0f deg and turns it right (%.0f deg of heading); let go the wings level (%.1f deg), with assist 0 they stay at %.0f deg (the realistic tuning)",
              glm::degrees(rolled), -glm::degrees(yaw), glm::degrees(after), glm::degrees(after_sim)));
  }
  { // landing: the auto-player sets it down softly; a dive into the floor is a crash, and it starts again at home
    Ride p = aloft("plane", 25, 26);
    p.home = {0, 0, 0};
    int down = 0, crashes = 0;
    float stop = -1;
    for (int i = 0; i < 60 * 60 && stop < 0; i++) {
      p.step(DT, fly_bot(p, glm::vec3(INF), e), e);
      down += count(p, "touched_down"), crashes += count(p, "crashed");
      if (down && glm::length(p.vel) < 0.3f) stop = i * DT;
    }
    Ride h = aloft("plane", 15, 35);
    h.home = {0, 0, 0};
    h.pitch = -35 * D2R;
    int hard = 0;
    for (int i = 0; i < 120 && !h.crashed; i++) h.step(DT, {0, 0, false, false, false, -1}, e), hard += count(h, "crashed"); // stick held forward
    bool wreck = h.crashed;
    for (int i = 0; i < (int)(h.num("crash_reset") * 60) + 2; i++) h.step(DT, {}, e);
    check(down == 1 && crashes == 0 && stop > 0 && hard == 1 && wreck && !h.crashed && h.ground && glm::distance(h.pos, h.home) < 0.01f,
          fmt("flight: the auto-player lands a plane from 25 m (touched down %d, %d crashes) and rolls to a stop in %.0f s; diving into the floor is a crash (%d, wrecked %d), back at the start after %.0f s (%d, on the floor %d, %.2f m from it)", down, crashes, stop, hard, (int)wreck, h.num("crash_reset"), (int)!h.crashed, (int)h.ground, glm::distance(h.pos, h.home)));
  }
  { // walls: fast is a crash, slow slides along
    Solid wall{{0, 2, -30}, {40, 4, 1}, 0};
    RideEnv w = flat();
    w.push = [wall](glm::vec3 p, float r) { return solid_push(wall, p, r); };
    Ride fast = made("plane"), slow = made("plane");
    fast.vel = forward_at(0) * 25.0f, slow.vel = glm::vec3(forward_at(0.3f) * 5.0f);
    slow.yaw = 0.3f;
    int c1 = 0, c2 = 0;
    bool slid = false;
    for (int i = 0; i < 300; i++) {
      fast.step(DT, {0.3f}, w), c1 += count(fast, "crashed");
      if (!slow.crashed) slow.step(DT, {0.3f}, w), c2 += count(slow, "crashed"), slid |= slow.bumped;
    }
    check(c1 == 1 && c2 == 0 && slid, "flight: a plane into a wall at 25 m/s crashes (crash_speed 15); at 5 m/s it slides along it");
  }
  { // a hover craft: holds its height with no input, tilts to move, top speed bound, lift climbs
    Ride c = aloft("copter", 10, 0);
    for (int i = 0; i < 180; i++) c.step(DT, {}, e);
    float held = fabsf(c.pos.y - 10);
    float best = 0, nose = 0;
    glm::vec3 from = c.pos;
    for (int i = 0; i < 300; i++) c.step(DT, {1}, e), best = std::max(best, glm::length(c.vel)), nose = std::min(nose, c.pitch);
    float went = -(c.pos.z - from.z), y0 = c.pos.y;
    for (int i = 0; i < 120; i++) c.step(DT, {0, 0, false, false, false, 0, 0, 1}, e);
    float rate = (c.pos.y - y0) / 2;
    check(held < 0.05f && went > 30 && best <= c.num("top") + 0.5f && nose < -10 * D2R && rate > c.num("climb") * 0.6f,
          fmt("flight: a hover craft holds its height (%.2f m off in 3 s), tilts %.0f deg nose down to fly %.0f m in 5 s (top %.1f of %.0f m/s), lift climbs %.1f m/s", held, -glm::degrees(nose), went, best, c.num("top"), rate));
  }
  { // a space craft: no gravity, drifts on; damping stops it; boost goes over the top
    Ride s = aloft("spacecraft", 50, 0);
    s.vel = {10, 0, 0};
    for (int i = 0; i < 300; i++) s.step(DT, {}, e);
    float drift = glm::distance(s.vel, glm::vec3(10, 0, 0)), drop = fabsf(s.pos.y - 50);
    Ride d = aloft("spacecraft", 50, 0, {{"damping", 0.8}});
    d.vel = {10, 0, 0};
    for (int i = 0; i < 300; i++) d.step(DT, {}, e);
    Ride b = aloft("spacecraft", 50, 0);
    float best = 0;
    for (int i = 0; i < 600; i++) b.step(DT, {1, 0, false, false, true}, e), best = std::max(best, glm::length(b.vel));
    check(drift < 0.01f && drop < 0.01f && glm::length(d.vel) < 0.5f && best > b.num("top") + 10 && best <= b.num("boost_top") + 0.1f,
          fmt("flight: a space craft drifts on unchanged (%.3f m/s off, %.3f m fallen in 5 s); with damping 0.8 it stops (%.2f m/s); boost takes it to %.0f m/s over its %.0f top", drift, drop, glm::length(d.vel), best, b.num("top")));
  }
  { // a glider: a dive trades height for speed; an updraft lifts it; Space launches it off the floor
    Ride g = aloft("glider", 300, 15);
    float h0 = g.pos.y, s0 = glm::length(g.vel);
    for (int i = 0; i < 90; i++) g.step(DT, {0, 0, false, false, false, -1}, e);
    for (int i = 0; i < 60; i++) g.step(DT, {}, e);
    float lost = h0 - g.pos.y, gained = glm::length(g.vel) - s0;
    Ride still = aloft("glider", 300, 16), up = aloft("glider", 300, 16, {{"updrafts", {{0, 0, 2000, 3}}}});
    for (int i = 0; i < 600; i++) still.step(DT, {}, e), up.step(DT, {}, e);
    Ride l = made("glider");
    l.step(DT, {0, 0, false, true}, e);
    int offs = count(l, "took_off");
    for (int i = 0; i < 30; i++) l.step(DT, {}, e), offs += count(l, "took_off");
    check(lost > 10 && gained > 5 && up.pos.y - still.pos.y > 25 && offs == 1,
          fmt("flight: a glider's dive trades %.0f m of height for %.0f m/s; an updraft of 3 m/s holds it %.0f m higher after 10 s; Space launches it off the floor", lost, gained, up.pos.y - still.pos.y));
  }
  { // a jetpack: thrust climbs while there is fuel, then it falls; a fall too fast is a crash; the floor refuels it
    Ride j = made("jetpack");
    float empty = -1, high = 0;
    int crashes = 0;
    for (int i = 0; i < 60 * 3; i++) j.step(DT, {0, 0, false, false, false, 0, 0, 1}, e), high = std::max(high, j.pos.y);
    for (int i = 0; i < 60 * 25 && !j.crashed; i++) {
      j.step(DT, {0, 0, false, false, false, 0, 0, 1}, e), high = std::max(high, j.pos.y), crashes += count(j, "crashed");
      if (empty < 0 && j.fuel <= 0) empty = 3 + i * DT;
    }
    Ride w = made("jetpack");
    w.fuel = 0.2f;
    for (int i = 0; i < 120; i++) w.step(DT, {1}, e);
    check(high > 20 && fabsf(empty - j.num("fuel")) < 0.1f && crashes == 1 && w.fuel > 0.6f && glm::length(w.vel) > 4,
          fmt("flight: a jetpack climbs to %.0f m, its %.0f s of fuel runs out at %.1f s, it falls and the hard landing is a crash (%d); walking on the floor refuels it (%.0f%% after 2 s, %.1f m/s)", high, j.num("fuel"), empty, crashes, w.fuel * 100, glm::length(w.vel)));
  }
}

// The auto-player flies each kind through three rings, then lands, on made-up flat ground.
static void bots() {
  struct Course { const char* kind; float y, speed; json rings; float secs; };
  std::vector<Course> cs = {
      {"plane", 0, 0, {{{"at", {40, -400}}, {"up", 30}}, {{"at", {-60, -800}}, {"up", 45}}, {{"at", {20, -1200}}, {"up", 30}}}, 180},
      {"copter", 0, 0, {{{"at", {10, -60}}, {"up", 12}}, {{"at", {-20, -120}}, {"up", 18}}, {{"at", {0, -180}}, {"up", 10}}}, 120},
      {"spacecraft", 0, 0, {{{"at", {20, -80}}, {"up", 20}}, {{"at", {-20, -160}}, {"up", 30}}, {{"at", {0, -240}}, {"up", 15}}}, 150},
      {"glider", 200, 18, {{{"at", {20, -300}}, {"up", 170}}, {{"at", {-40, -600}}, {"up", 140}}, {{"at", {0, -900}}, {"up", 110}}}, 240},
      {"jetpack", 0, 0, {{{"at", {3, -15}}, {"up", 5}}, {{"at", {-3, -30}}, {"up", 6}}, {{"at", {0, -45}}, {"up", 5}}}, 90}};
  RideEnv e = flat();
  std::string line;
  bool all = true;
  for (auto& c : cs) {
    Rides R;
    R.list.push_back(c.y > 0 ? aloft(c.kind, c.y, c.speed) : made(c.kind));
    Ride& v = R.list[0];
    R.ring_spec = c.rings;
    fly_rings_setup(R, e);
    int crashes = 0, downs = 0;
    float t = 0, done = -1;
    for (; t < c.secs && done < 0; t += DT) {
      v.step(DT, fly_bot(v, fly_target(R, v), e), e);
      fly_pass(R, v);
      crashes += count(v, "crashed"), downs += count(v, "touched_down");
      R.touched |= count(v, "touched_down") > 0;
      if (R.ring == 3 && v.ground && glm::length(v.vel) < 0.5f) done = t;
    }
    bool ok = R.ring == 3 && done > 0 && crashes == 0 && downs >= 1;
    all &= ok;
    line += fmt("%s %d rings, %s%s; ", c.kind, R.ring, done > 0 ? fmt("down and still at %.0f s", done).c_str() : "not down", crashes ? fmt(", %d crashes", crashes).c_str() : "");
  }
  check(all, "flight: the auto-player flies each kind through 3 rings and lands it without a crash: " + line);
}

// The demo record: the walking sim template with a plane and three rings ahead, its own flight achievements.
static json demo(bool every_kind = false) {
  Json lib = Lib::read(Lib::PROMPTS, Json::object());
  json r = json::parse(lib["game"]["endless walking simulator through meadows, forests and ruins"].dump());
  r["prompt"] = "flight check", r["title"] = "FLIGHT CHECK";
  for (auto& bm : r["world"]["biomes"]) bm["density"] = 0.0; // open country to take off from and land on
  r["vehicles"] = {{{"kind", "plane"}, {"at", {6, -8}}, {"yaw", 0}}}; // shortcut: the bot does not steer round trees on its runs, so the demo is open meadow (an airfield piece would do it)
  if (every_kind)
    for (const char* k : {"copter", "spacecraft", "glider", "jetpack"}) r["vehicles"].push_back({{"kind", k}, {"at", {6 + 8 * (int)r["vehicles"].size(), -8}}, {"yaw", 0}});
  r["rings"] = every_kind ? json{{{"at", {10, -60}}, {"up", 10}, {"r", 6}}, {{"at", {0, -110}}, {"up", 14}, {"r", 6}}, {{"at", {10, -160}}, {"up", 12}, {"r", 6}}}
                          : json{{{"at", {40, -400}}, {"up", 35}}, {{"at", {-40, -750}}, {"up", 45}}, {{"at", {30, -1100}}, {"up", 35}}};
  r["achievements"] = {
      {{"id", "wheels_up"}, {"name", "Wheels Up"}, {"text", "Take off."}, {"at", "/ev/took_off"}, {"plan", "get in the plane, open the throttle and pull up past the stall speed"}},
      {{"id", "ring_run"}, {"name", "Ring Run"}, {"text", "Fly through three rings."}, {"at", "/ev/ring"}, {"n", 3}, {"plan", "fly through the rings in order"}},
      {{"id", "greaser"}, {"name", "Greaser"}, {"text", "Land softly."}, {"at", "/ev/touched_down"}, {"plan", "line up, sink slowly and touch down"}}};
  lib["game"]["flight check"] = Json::parse(r.dump());
  Lib::write(Lib::PROMPTS, lib);
  return json::parse(Lib::read(Lib::PROMPTS, Json::object())["game"]["flight check"].dump());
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
  json rec = demo();
  {
    Game g;
    uint8_t keys[512] = {};
    open_game(g, rng, rec, false);
    g.keys = keys;
    Rides& R = *g.rides;
    Ride& p = R.list[0];
    bool placed = R.rings.size() == 3 && p.flies() && fabsf(p.pos.y - g.gen.surface(p.pos.x, p.pos.z)) < 0.3f && R.rings[0].y - g.gen.surface(40, -400) > 34;
    g.player.position = p.pos + glm::vec3(3, 0.2f, 0);
    auto press = [&](int k) { keys[k] = 1, step(g, DT), keys[k] = 0, step(g, DT); };
    for (int f = 0; f < 10; f++) step(g, DT);
    press(SDL_SCANCODE_E);
    bool in = R.riding == 0 && g.hud.find("W/S: THROTTLE") != std::string::npos;
    keys[SDL_SCANCODE_W] = 1;
    for (int f = 0; f < 120; f++) step(g, DT);
    keys[SDL_SCANCODE_W] = 0;
    float thr = p.thr;
    glm::vec3 chase(camera(g)[3]);
    press(SDL_SCANCODE_C);
    glm::vec3 seat(camera(g)[3]), look = -glm::vec3(camera(g)[2]);
    press(SDL_SCANCODE_C);
    glm::vec3 back(camera(g)[3]);
    check(placed && in && thr > 0.99f && glm::distance(chase, p.pos) > 8 && glm::distance(seat, p.pos) < 2.5f && glm::dot(look, p.nose()) > 0.99f && glm::distance(back, p.pos) > 8,
          fmt("flight demo: a plane on the ground and three rings %.0f m up; E gets in (hint told), W opens the throttle (%.0f%%), the chase camera sits %.0f m back, C puts it in the cockpit (%.1f m from the seat, looking down the nose), C again back out",
              R.rings.empty() ? 0.0f : R.rings[0].y - g.gen.surface(40, -400), thr * 100, glm::distance(chase, p.pos), glm::distance(seat, p.pos)));
    keys[SDL_SCANCODE_DOWN] = 1;
    for (int f = 0; f < 60 * 12; f++) step(g, DT);
    keys[SDL_SCANCODE_DOWN] = 0;
    bool up = !p.ground && p.agl > 5;
    json saved = g.save();
    glm::vec3 kept = p.pos;
    float pitch = p.pitch;
    glm::vec3 from, dir;
    gun_aim(g, from, dir, 80);
    for (int f = 0; f < 30; f++) step(g, DT);
    g.load(saved);
    check(glm::dot(dir, p.nose()) > 0.999f && glm::distance(from, p.pos) < 4 && up && R.riding == 0 && glm::distance(p.pos, kept) < 0.01f && fabsf(p.pitch - pitch) < 1e-4f,
          fmt("flight demo: the record's guns fire from the plane's nose (guns: true, %.3f, %.1f m out); held back stick takes it up to %.0f m; a live rebuild's saved moment keeps it there, nose and all (riding %d, %.2f m, %.4f rad)", glm::dot(dir, p.nose()), glm::distance(from, p.pos), p.agl, R.riding, glm::distance(p.pos, kept), fabsf(p.pitch - pitch)));
    g.free_all();
  }
  // the auto-player: take off, the three rings, land, by itself
  Game b;
  open_game(b, rng, rec, true);
  json earned = json::array();
  double now = 0;
  sim_achievements(b, earned, now);
  std::set<std::string> said;
  int f = 0;
  int crashes = 0;
  for (; f < 60 * 600 && earned.size() < rec["achievements"].size(); f++) {
    step(b, DT), now = f * DT;
    if (b.rides->riding >= 0) crashes += count(b.rides->list[b.rides->riding], "crashed");
    if (f % 60 == 0 && b.state == "play")
      for (const char* k : {"walk to the plane", "take off", "fly through ring", "line up and land"})
        if (b.plan().find(k) != std::string::npos) said.insert(k);
  }
  std::string ids, lines;
  for (auto& e : earned) ids += e["id"].get<std::string>() + " " + std::to_string((int)e["t"].get<double>()) + "s, ";
  for (auto& s : said) lines += s + "; ";
  check(earned.size() == rec["achievements"].size(), fmt("flight: the auto-player takes off, flies the three rings and lands by itself in %.0f s (%d crashes): %s", f * DT, crashes, ids.c_str()));
  check(said.size() == 4, fmt("flight: its goal and plan line says what it does (%zu of 4: %s)", said.size(), lines.c_str()));
  b.free_all();
  std::filesystem::remove(user_file("achievements.json"));
  Lib::write(Lib::PROMPTS, was);
}

void flight_checks() {
  handling();
  bots();
  game_checks();
}

int flight_pic(const std::string& dir) {
  std::filesystem::create_directories(dir);
  Json was = Lib::read(Lib::PROMPTS, Json::object());
  json rec = demo(true);
  Game g;
  GodotRng rng(5);
  uint8_t keys[512] = {};
  open_game(g, rng, rec, true);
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
    for (int f = 0; f < 60 * 7 && R.riding == i; f++) step(g, DT); // the auto-player flies it at the rings
    g.hud = "", g.hud_t = 0;
    shoot(v.kind);
    if (i == 0) R.cockpit = true, shoot("plane_cockpit"), R.cockpit = false;
    if (R.riding >= 0) R.leave(g);
    R.setup(g);
  }
  g.free_all();
  Lib::write(Lib::PROMPTS, was);
  return 0;
}
