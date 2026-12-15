// --sim checks for the rigid_body_and_ball_physics base (physics.h): each thing in its "includes", time injected.
#include "physics.h"
#include "achievements.h"
#include "game.h"
#include "gdmath.h"
#include "gl.h"
#include "library.h"
#include "sandbox.h"
#include <SDL3/SDL_scancode.h>
#include <filesystem>
#include <set>
#include <stb_image_write.h>
using nlohmann::json;
using namespace gd;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
json record(const std::string& prompt);
void tv_frame(Game& g, const Target& target, std::vector<uint8_t>& px); // sim_box.cpp
void sim_achievements(Game& g, json& earned, const double& t);

static const float DT = 1.0f / 60;

// A body with no model (the checks need none): kind, where, and any numbers over the kind.
static json body(const char* kind, json at, json more = json::object()) {
  json b = {{"kind", kind}, {"at", at}, {"model", false}};
  for (auto& [k, v] : more.items()) b[k] = v;
  return b;
}
static std::shared_ptr<Physics> world(json phys) { return Physics::make({{"physics", phys}}); }
static std::vector<Solid> FLOOR = {{{0, -0.25f, 0}, {40, 0.5f, 40}, 0}};
static PhysEnv flat(const std::vector<Solid>* more = nullptr) {
  PhysEnv e;
  e.solids.push_back(&FLOOR);
  if (more) e.solids.push_back(more);
  return e;
}
static std::shared_ptr<Physics> started(json phys) {
  auto p = world(phys);
  p->setup(nullptr);
  return p;
}

// The demo record: a fixed level (a 40 m floor, a wall east), third person, the record's "physics" as given.
static json demo(json phys) {
  return {{"title", "PHYSICS CHECK"}, {"prompt", "physics check"}, {"genre", "Walking sim"}, {"fp", false},
          {"mover", {{"speed", 4}, {"accel", 30}, {"gravity", 22}, {"jump", 1}}}, {"cam", {{"offset", {0, 4, 6.5}}}}, {"start", {0, 0.1, 0}},
          {"items", {{{"p", {0, -0.25, 0}}, {"s", {40, 0.5, 40}}, {"c", "#556655"}}, {{"p", {6, 1, 0}}, {"s", {1, 2, 8}}, {"c", "#888888"}}}}, {"physics", phys}};
}
static void play(Game& g, GodotRng& rng, const json& rec, bool ai) {
  quiet(g, rng);
  g.ready();
  g.ai = ai;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, DT);
  if (!ai) g.menu_choose(0);
  else
    for (int f = 0; f < 400 && g.state != "play"; f++) step(g, DT);
}

// The same scene, the same inputs: a pile of balls and boxes, a pendulum, a kick and a strike.
static std::string replay() {
  auto p = started({{"bodies", {body("ball", {0, 2, 0}), body("ball", {0.2, 3, 0.1}), body("crate", {1.5, 0.45, 0}), body("crate", {1.5, 1.5, 0.1}),
                                body("pot", {-1.5, 1, 0}), body("ball", {3, 3, 0}, {{"id", "bob"}})}},
                    {"joints", {{{"a", "bob"}, {"to", {3, 5, 0}}, {"len", 2}}}}});
  PhysEnv e = flat();
  for (int f = 0; f < 300; f++) {
    if (f == 50) p->strike({-1, 0.4f, 0}, 0.8f, {9, 0, 0}, 900);
    if (f == 100) p->kick(0, {1, 0, 1}, 11, 3);
    p->step(DT, e);
  }
  return p->save().dump();
}

void physics_checks() {
  GodotRng rng(13);
  {
    Game g;
    json plain = demo({});
    plain.erase("physics");
    play(g, rng, plain, false);
    check(!g.phys, "physics: a record without \"physics\" has no bodies (old records unchanged)");
    g.free_all();
  }
  { // gravity and a bounce: dropped 5 m (bottom) with bounce 0.6, the first rebound peaks at 0.36 x 5 m, then it rests and sleeps
    auto p = started({{"bodies", {body("ball", {0, 5.3, 0}, {{"bounce", 0.6}})}}});
    PhysEnv e = flat();
    PBody& b = p->bodies[0];
    float peak = 0, lowest = 99, slept = -1;
    int phase = 0; // 0 falling, 1 going up after the first bounce, 2 after its peak
    for (int f = 0; f < 60 * 8; f++) {
      p->step(DT, e);
      lowest = std::min(lowest, b.p.y - b.r);
      if (phase == 0 && b.v.y > 0) phase = 1;
      if (phase == 1) peak = std::max(peak, b.p.y - b.r), phase = b.v.y < 0 ? 2 : 1;
      if (b.asleep && slept < 0) slept = f / 60.0f;
    }
    check(peak > 1.6f && peak < 2.0f && lowest > -0.01f && b.asleep && slept > 0 && slept < 7,
          fmt("physics: a ball dropped 5 m (bounce 0.6) first bounces back to %.2f m (1.6-2.0), never below the floor (%.3f), asleep after %.1f s", peak, lowest, slept));
  }
  { // never through a wall: 200 balls (r 0.11) shot at 60 m/s at a 0.2 m wall from 6 m, random angles
    std::vector<Solid> wall = {{{0, 2, 0}, {0.2f, 4, 30}, 0}};
    PhysEnv e = flat(&wall);
    GodotRng r(99);
    int through = 0;
    for (int t = 0; t < 200; t++) {
      auto p = started({{"gravity", 0}, {"bodies", {body("ball", {-6, 1.5, 0}, {{"r", 0.11}})}}});
      float a = (float)r.range_d(-1.1, 1.1), up = (float)r.range_d(-0.2, 0.2);
      p->bodies[0].v = glm::vec3(cosf(a), up, sinf(a)) * 60.0f;
      for (int f = 0; f < 40; f++) p->step(DT, e), through += p->bodies[0].p.x > 0;
    }
    check(through == 0, fmt("physics: 200 balls fired at 60 m/s at a 0.2 m wall: %d steps found one past it (sub-steps, never tunnels)", through));
  }
  check(replay() == replay(), "physics: the same scene and the same kicks give the same result to the bit, run twice (deterministic)");
  { // rolling: a ball sent along the floor rolls without slipping within a second, slows with rolling friction, stops and sleeps
    auto p = started({{"bodies", {body("ball", {0, 0.3, 0})}}});
    PhysEnv e = flat();
    PBody& b = p->bodies[0];
    b.v = {6, 0, 0};
    for (int f = 0; f < 60; f++) p->step(DT, e);
    float slip = glm::length(b.v + glm::cross(b.w, glm::vec3(0, -b.r, 0))), v1 = b.v.x;
    int f = 60;
    for (; f < 60 * 25 && !b.asleep; f++) p->step(DT, e);
    check(slip < 0.05f && v1 < 6 && v1 > 3 && b.asleep && b.p.x > 8 && fabsf(b.p.y - b.r) < 0.01f,
          fmt("physics: a ball sent at 6 m/s rolls (slip %.3f m/s after 1 s, speed %.2f), stops and sleeps after %.1f s, %.1f m on", slip, v1, f / 60.0f, b.p.x));
  }
  { // spin where it matters: topspin leaves the bounce faster forward than backspin
    auto p = started({{"bodies", {body("ball", {0, 2, 0}), body("ball", {0, 2, 5})}}});
    PhysEnv e = flat();
    p->bodies[0].v = p->bodies[1].v = {5, -5, 0};
    p->bodies[0].w = {0, 0, -30}, p->bodies[1].w = {0, 0, 30};
    for (int f = 0; f < 30; f++) p->step(DT, e);
    float top = p->bodies[0].v.x, back = p->bodies[1].v.x;
    check(top > back + 1.5f, fmt("physics: a topspin ball comes off the floor at %.2f m/s forward, a backspin one at %.2f", top, back));
  }
  { // stacking and sleeping: three crates settle into a still stack, then cost nothing
    auto p = started({{"bodies", {body("crate", {0, 0.46, 0}), body("crate", {0, 1.4, 0}), body("crate", {0, 2.35, 0})}}});
    PhysEnv e = flat();
    for (int f = 0; f < 60 * 3; f++) p->step(DT, e);
    PBody& top = p->bodies[2];
    check(p->awake() == 0 && fabsf(top.p.y - 2.25f) < 0.03f && fabsf(top.p.x) < 0.01f && fabsf(top.p.z) < 0.01f,
          fmt("physics: three crates stack (top at %.3f m, 2.25 wanted, %.3f off centre) and all fall asleep (%d awake)", top.p.y, fabsf(top.p.x) + fabsf(top.p.z), p->awake()));
    p->bodies[0].broken = true; // the bottom one goes: the others notice within half a second and fall
    for (int f = 0; f < 60 * 2; f++) p->step(DT, e);
    check(fabsf(p->bodies[1].p.y - 0.45f) < 0.03f && fabsf(top.p.y - 1.35f) < 0.03f,
          fmt("physics: the bottom crate taken away, the sleepers wake and drop onto the floor (%.2f, %.2f)", p->bodies[1].p.y, top.p.y));
  }
  { // the block world: rests on block tops, bounces off a block wall, slides across block seams
    PhysEnv e;
    e.block = [](glm::ivec3 c) { return c.y < 0 || (c.x == 5 && c.y < 3); };
    auto p = started({{"bodies", {body("ball", {0.5, 3, 0.5}), body("crate", {2.5, 3, 3.5}), body("ball", {1.5, 0.3, -2.5})}}});
    p->bodies[2].v = {8, 0, 0};
    float reached = 0, vback = 0;
    for (int f = 0; f < 60 * 3; f++) p->step(DT, e), reached = std::max(reached, p->bodies[2].p.x), vback = std::min(vback, p->bodies[2].v.x);
    glm::vec3 crate0 = p->bodies[1].p;
    p->bodies[1].v = {3, 0, 0}, p->wake(p->bodies[1]);
    for (int f = 0; f < 60; f++) p->step(DT, e);
    check(fabsf(p->bodies[0].p.y - 0.3f) < 0.02f && fabsf(crate0.y - 0.45f) < 0.02f && reached < 5 - 0.3f + 0.01f && vback < -2 && p->bodies[1].p.x - crate0.x > 0.45f, // friction 0.6 x 15: 3 m/s stops in 0.5 m
          fmt("physics: block world: a ball rests on the blocks (%.3f), a crate too (%.3f); a ball rolled at a block wall stops at %.2f and comes back (%.1f m/s); a crate slides %.2f m over block seams",
              p->bodies[0].p.y, crate0.y, reached, vback, p->bodies[1].p.x - crate0.x));
  }
  { // smooth ground: a ball on a slope rolls down it, on the ground
    PhysEnv e;
    e.ground = [](float x, float) { return -0.3f * x; };
    auto p = started({{"bodies", {body("ball", {0, 0.32, 0})}}});
    PBody& b = p->bodies[0];
    for (int f = 0; f < 120; f++) p->step(DT, e);
    float off = (b.p.y - (-0.3f * b.p.x)) * cosf(atanf(0.3f)) - b.r;
    check(b.p.x > 2 && fabsf(off) < 0.02f && glm::length(b.w) > 1, fmt("physics: smooth ground: a ball rolls %.1f m down a slope in 2 s, touching it (%.3f), spinning", b.p.x, off));
  }
  { // joints: a pendulum on a 2 m rope swings through and never stretches; a weak rope snaps when struck
    auto p = started({{"bodies", {body("ball", {2, 3, 0}, {{"id", "bob"}}), body("ball", {2, 3, 4}, {{"id", "weak"}})}},
                      {"joints", {{{"a", "bob"}, {"to", {0, 3, 0}}, {"len", 2}}, {{"a", "weak"}, {"to", {0, 3, 4}}, {"breaks", 6}}}}});
    PhysEnv e = flat();
    float longest = 0, left = 0;
    for (int f = 0; f < 240; f++) p->step(DT, e), longest = std::max(longest, glm::distance(p->bodies[0].p, glm::vec3(0, 3, 0))), left = std::min(left, p->bodies[0].p.x);
    glm::vec3 away = normalized(p->bodies[1].p - glm::vec3(0, 3, 4));
    p->strike(p->bodies[1].p - away * 0.8f, 0.6f, away * 25.0f, 1000); // knocked straight away from where it hangs
    bool snapped = false;
    for (int f = 0; f < 30; f++) {
      p->step(DT, e);
      for (auto& [ev, id] : p->events) snapped |= ev == "snapped" && id == "weak";
    }
    check(longest < 2.02f && left < -1.5f && snapped && p->joints[1].broken && !p->joints[0].broken,
          fmt("physics: a ball on a 2 m rope swings to x %.2f, never farther than %.3f m; a weak rope snaps when struck", left, longest));
  }
  { // breakage: a pot survives a gentle drop, breaks when thrown at a wall
    std::vector<Solid> wall = {{{3, 1, 0}, {0.4f, 2, 4}, 0}};
    PhysEnv e = flat(&wall);
    auto p = started({{"bodies", {body("pot", {0, 1.25, 0}), body("pot", {0, 1, 2})}}});
    p->bodies[1].v = {12, 1, -1.5f};
    std::string broke;
    for (int f = 0; f < 120; f++) {
      p->step(DT, e);
      for (auto& [ev, id] : p->events) broke += ev == "broke" ? id + " " : "";
      p->events.clear();
    }
    check(!p->bodies[0].broken && p->bodies[1].broken && broke == "pot1 ", fmt("physics: a pot dropped 1 m stays whole, one thrown at a wall at 12 m/s breaks (broke: %s)", broke.c_str()));
  }
  { // being hit: what a vehicle calls; a heavy boulder gets less of the same hit
    auto p = started({{"bodies", {body("ball", {0, 0.3, 0}), body("boulder", {0, 0.8, 6})}}});
    PhysEnv e = flat();
    int h1 = p->strike({-0.9f, 0.4f, 0}, 0.7f, {15, 0, 0}, 1200), h2 = p->strike({-1.4f, 0.8f, 6}, 0.7f, {15, 0, 0}, 1200);
    float ball = p->bodies[0].v.x, boulder = p->bodies[1].v.x;
    p->step(DT, e);
    check(h1 == 1 && h2 == 1 && ball > 15 && boulder > 1 && boulder < ball * 0.7f, fmt("physics: a car-sized strike at 15 m/s sends the ball off at %.1f m/s, the 300 kg boulder at %.1f", ball, boulder));
  }
  { // the player walks into a crate and pushes it; can stand on it (a box is floor to the walking sim's body)
    Game g;
    play(g, rng, demo({{"bodies", {body("crate", {0, 0.45, -1.5})}}}), false);
    uint8_t keys[512] = {};
    g.keys = keys;
    keys[SDL_SCANCODE_W] = 1;
    for (int f = 0; f < 120; f++) step(g, DT);
    keys[SDL_SCANCODE_W] = 0;
    PBody& c = g.phys->bodies[0];
    float moved = -1.5f - c.p.z, gap = c.p.z + c.half.z - g.player.position.z; // the crate's near face to the player's middle
    check(moved > 2.0f && gap < -0.25f && gap > -1.0f, fmt("physics: walking into a crate for 2 s pushes it %.1f m (the player behind it, %.2f)", moved, gap));
    c.p = {0, 0.45f, g.player.position.z - 2}, c.v = glm::vec3(0);
    g.player.position = c.p + glm::vec3(0, 0.46f, 0), g.player.velocity = glm::vec3(0);
    for (int f = 0; f < 30; f++) step(g, DT);
    check(fabsf(g.player.position.y - 0.9f) < 0.02f && g.player.on_floor, fmt("physics: the player stands on a crate (feet at %.2f)", g.player.position.y));
    g.free_all();
  }
  { // the human kicks a ball (Q), picks up a crate (G), walks with it and throws it (Q)
    Game g;
    play(g, rng, demo({{"bodies", {body("ball", {0, 0.3, -0.9}), body("crate", {3, 0.45, -1.4})}}}), false);
    std::vector<std::string> said;
    g.happened = [&](const std::string& e, const std::string& w) { said.push_back(e + " " + w); };
    uint8_t keys[512] = {};
    g.keys = keys;
    g.body_yaw = (float)PI; // facing -z
    step(g, DT);
    keys[SDL_SCANCODE_Q] = 1, step(g, DT), keys[SDL_SCANCODE_Q] = 0, step(g, DT);
    float kicked = glm::length(g.phys->bodies[0].v);
    g.player.position = {3, 0.1f, 0}, g.body_yaw = (float)PI;
    step(g, DT);
    keys[SDL_SCANCODE_G] = 1, step(g, DT), keys[SDL_SCANCODE_G] = 0;
    bool held = g.phys->held == 1;
    keys[SDL_SCANCODE_W] = 1;
    for (int f = 0; f < 60; f++) step(g, DT);
    keys[SDL_SCANCODE_W] = 0;
    PBody& c = g.phys->bodies[1];
    float follow = glm::distance(c.p, g.phys->hold_to), up = c.p.y;
    for (int f = 0; f < 20; f++) step(g, DT);
    keys[SDL_SCANCODE_Q] = 1, step(g, DT), keys[SDL_SCANCODE_Q] = 0;
    float z0 = g.player.position.z;
    for (int f = 0; f < 120; f++) step(g, DT);
    std::string all;
    for (auto& s : said) all += s + ", ";
    check(kicked > 8 && held && follow < 0.3f && up > 1.0f && g.phys->held < 0 && c.p.z < z0 - 4 && fabsf(c.p.y - 0.45f) < 0.03f &&
              all.find("kicked ball") != std::string::npos && all.find("carried crate") != std::string::npos && all.find("thrown crate") != std::string::npos,
          fmt("physics: Q kicks the ball (%.1f m/s); G picks up the crate, it is carried %.2f m from the hands at %.2f m up; Q throws it %.1f m ahead (%s)", kicked, follow, up, z0 - c.p.z, all.c_str()));
    g.free_all();
  }
  { // the live rebuild keeps the moment
    Game g, h;
    json rec = demo({{"bodies", {body("ball", {0, 2, -3}), body("crate", {2, 2, -3})}}});
    play(g, rng, rec, false), play(h, rng, rec, false);
    for (int f = 0; f < 20; f++) step(g, DT);
    h.phys->load(g.phys->save());
    bool same = h.phys->save() == g.phys->save();
    step(g, DT), step(h, DT);
    check(same && glm::distance(g.phys->bodies[0].p, h.phys->bodies[0].p) < 1e-5f, "physics: saved mid-fall and loaded again, both go on the same");
    g.free_all(), h.free_all();
  }
  { // the auto-player kicks the ball into the goal, says so, and earns the achievement for it
    Game g;
    json rec = demo({{"bodies", {body("ball", {1, 0.3, -3})}}, {"goals", {{{"body", "ball"}, {"at", {0, 1, -14}}, {"size", {4, 2, 1.5}}}}}});
    rec["achievements"] = {{{"id", "first_goal"}, {"name", "First Goal"}, {"at", "/ev/scored"}, {"plan", "score a goal"}}};
    play(g, rng, rec, true);
    json earned = json::array();
    double t = 0;
    sim_achievements(g, earned, t);
    std::set<std::string> plans;
    int f = 0;
    for (; f < 60 * 60 && g.phys->scored == 0; f++, t += DT) {
      step(g, DT);
      plans.insert(g.plan());
    }
    for (int k = 0; k < 90; k++) step(g, DT);
    std::string kicking;
    for (auto& s : plans)
      if (s.find("kick the ball") != std::string::npos) kicking = s;
    check(g.phys->scored >= 1 && !earned.empty() && g.ach->earned.contains("first_goal") && g.ach->earned["first_goal"]["by"] == "bot" && !kicking.empty(),
          fmt("physics: the auto-player scores after %.1f s, earns First Goal (by bot); its plan: \"%s\"", f / 60.0f, kicking.c_str()));
    g.free_all();
    std::filesystem::remove(user_file("achievements.json"));
  }
  { // the auto-player carries a crate into a zone
    Game g;
    play(g, rng, demo({{"bodies", {body("crate", {-3, 0.45, -4})}}, {"goals", {{{"body", "crate"}, {"at", {3, 0.5, -9}}, {"size", {2, 2, 2}}, {"event", "delivered"}}}}}), true);
    std::string carrying;
    int f = 0;
    for (; f < 60 * 40 && g.phys->scored == 0; f++) {
      step(g, DT);
      if (std::string s = g.plan(); s.find("carry the crate") != std::string::npos) carrying = s;
    }
    check(g.phys->scored == 1 && !carrying.empty(), fmt("physics: the auto-player picks up the crate and carries it into the zone in %.1f s (\"%s\")", f / 60.0f, carrying.c_str()));
    g.free_all();
  }
  { // the endless smooth world with what the keyword builder writes for "ball physics": the ball sits on the ground there, the auto-player scores
    json set, all = json::parse(Lib::read("res://library/mechanics.json", Json::object()).dump());
    for (auto& m : all["mechanics"])
      if (m.value("id", "") == "ball-physics") set = m.value("record", json::object()).value("any", json::object());
    json rec = record("endless walking simulator through meadows, forests and ruins");
    rec["physics"] = set["physics"];
    Game g;
    play(g, rng, rec, true);
    PBody& b = g.phys->bodies[0];
    float lift = b.p.y - b.r - g.gen.surface(b.p.x, b.p.z);
    int f = 0;
    for (; f < 60 * 60 && g.phys->scored == 0; f++) step(g, DT);
    check(g.phys && fabsf(lift) < 0.05f && g.phys->scored == 1, fmt("physics: in the endless world the builder's ball starts on the ground (%.3f) and the auto-player scores in %.1f s", lift, f / 60.0f));
    g.free_all();
  }
  { // the block world: bodies dropped round the player land on the blocks and rest there
    GodotRng r2(3);
    Game g;
    quiet(g, r2);
    g.ready();
    json rec = record("minecraft");
    rec["physics"] = {{"relative", true}, {"bodies", {body("ball", {0, 2, -3}), body("crate", {2, 2, -3})}}};
    g.load_record(Game::prepare(rec));
    g.box->vox.sync = true;
    g.set_ai(false), g.state = "play", g.load_visible = false;
    g.phys->setup(&g); // on the made blocks
    for (int f = 0; f < 60 * 4; f++) step(g, DT);
    PBody &b = g.phys->bodies[0], &c = g.phys->bodies[1];
    float bo = b.p.y - b.r - roundf(b.p.y - b.r), co = c.p.y - c.half.y - roundf(c.p.y - c.half.y);
    check(fabsf(bo) < 0.02f && fabsf(co) < 0.02f && b.asleep && c.asleep && glm::distance(b.p, b.home) < 3,
          fmt("physics: in the block world a ball and a crate fall onto the blocks and rest on them (%.3f, %.3f off a block top), asleep", bo, co));
    g.free_all();
  }
  { // destructible-props: an achievement for a broken prop: the auto-player picks up the pot and smashes it down
    Game g;
    json rec = demo({{"bodies", {body("pot", {-2, 0.25, -5})}}});
    rec["achievements"] = {{{"id", "smash"}, {"name", "Smash"}, {"at", "/ev/broke"}, {"plan", "break a pot"}}};
    play(g, rng, rec, true);
    json earned = json::array();
    double t = 0;
    sim_achievements(g, earned, t);
    std::string said;
    int f = 0;
    for (; f < 60 * 30 && earned.empty(); f++, t += DT) {
      step(g, DT);
      if (std::string s = g.plan(); s.find("smash it") != std::string::npos) said = s;
    }
    check(g.phys->bodies[0].broken && !earned.empty() && !said.empty(), fmt("physics destructible-props: the auto-player carries the pot and smashes it in %.1f s, earning Smash (\"%s\")", f / 60.0f, said.c_str()));
    g.free_all();
    std::filesystem::remove(user_file("achievements.json"));
  }
}

// --sim physics_pic <dir>: the base on screen (walking sim): a ball in the air, a stack, a pot, a boulder, a carried crate.
int physics_pic(const std::string& dir) {
  GodotRng rng(5);
  Game g;
  json b = json::array({{{"kind", "ball"}, {"at", {-1.2, 1.6, -3}}}, {{"kind", "crate"}, {"at", {1.6, 0.45, -4.5}}}, {{"kind", "crate"}, {"at", {1.6, 1.36, -4.5}}},
                        {{"kind", "crate"}, {"at", {1.6, 2.27, -4.5}}}, {{"kind", "pot"}, {"at", {-0.4, 0.25, -5}}}, {{"kind", "boulder"}, {"at", {-3.5, 0.8, -7}}},
                        {{"kind", "crate"}, {"at", {0, 0.45, -1.2}}, {"id", "held"}}});
  play(g, rng, demo({{"bodies", b}}), false);
  g.body_yaw = (float)PI;
  g.phys->grab(g.phys->find("held"));
  for (int f = 0; f < 50; f++) step(g, DT);
  g.phys->bodies[0].p = {-1.2f, 1.4f, -3}, g.phys->bodies[0].v = {0, 2, 0};
  Target t = target_create(276, 191);
  std::vector<uint8_t> px(276 * 191 * 4);
  std::filesystem::create_directories(dir);
  tv_frame(g, t, px);
  for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
  stbi_flip_vertically_on_write(1);
  std::string out = dir + "/bodies.png";
  stbi_write_png(out.c_str(), 276, 191, 4, px.data(), 276 * 4);
  printf("%s: %zu bodies, %d awake, held %d\n", out.c_str(), g.phys->bodies.size(), g.phys->awake(), g.phys->held);
  g.free_all();
  return 0;
}
