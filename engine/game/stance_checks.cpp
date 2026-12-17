// movement_stances_stamina: the --sim checks and pictures (stance.h). Time is stepped, never waited for.
#include "stance.h"
#include "guns.h"
#include "achievements.h"
#include "combat.h"
#include "gl.h"
#include "sandbox.h"
#include <SDL3/SDL_scancode.h>
#include <stb_image_write.h>
using nlohmann::json;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
void sim_achievements(Game& g, json& earned, const double& t);
json record(const std::string& prompt);
glm::mat4 camera(const Game& g); // main.cpp
void tv_frame(Game& g, const Target& target, std::vector<uint8_t>& px); // sim_box.cpp

static const float DT = 1.0f / 60;
static json box(json p, json s, const char* c = "#888888") { return {{"p", p}, {"s", s}, {"c", c}}; }
// The demo record: an 80 m floor, stances on with their defaults; `items` added, `extra` merged over.
static json demo(const json& tmpl, const json& items = json::array(), const json& extra = json::object()) {
  json r = {{"title", "STANCE CHECK"}, {"prompt", "stance check"}, {"genre", "Walking sim"}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]}, {"start", {0, 0.1, 0}},
            {"goal", {0, 0, -210}}, {"fp", true}, {"stances", json::object()}, {"items", json::array({box({0, -0.25, -100}, {80, 0.5, 240}, "#556655")})}};
  if (items.is_object()) r["items"].push_back(items); // {box(...)}: one braced json is that json, not a list
  else for (auto& it : items) r["items"].push_back(it);
  for (auto& [k, v] : extra.items()) r[k] = v;
  return r;
}
static void play(Game& g, GodotRng& rng, const json& rec, bool ai) {
  quiet(g, rng);
  g.ready();
  g.ai = ai;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, DT);
  if (!ai) g.menu_choose(0);
}
static float flat(glm::vec3 v) { return glm::length(glm::vec2(v.x, v.z)); }
static float run(Game& g, float secs) { // steps; the flat distance walked
  glm::vec3 a = g.player.position;
  for (int f = 0; f < (int)roundf(secs * 60); f++) step(g, DT);
  return flat(g.player.position - a);
}
static void play_box(Game& g, GodotRng& rng, json rec, bool ai) { // the block sandbox, no save, chunks made at once
  quiet(g, rng);
  g.ready();
  g.ai = ai;
  SandboxWorld::SAVE_DIR = "";
  g.load_record(Game::prepare(rec));
  g.box->vox.sync = true;
  for (int f = 0; f < 3000 && g.state == "loading"; f++) step(g, DT);
  g.accept = true, step(g, DT);
}

void stance_checks(const json& tmpl) {
  GodotRng rng(31);
  using SC = SDL_Scancode;
  for (const bool enabled : {false, true}) {
    json rec = demo(tmpl);
    rec.erase("stances");
    rec["mover"] = {{"jump", 0.65}, {"gravity", 22}};
    if (enabled) rec.update(json{{"jump_stamina", 10}}); // binding.json
    Game g;
    uint8_t keys[SDL_SCANCODE_COUNT] = {};
    play(g, rng, rec, false);
    g.keys = keys;
    int jumps = 0;
    g.sfx = [&](const std::string& sound) { if (sound == "jump") ++jumps; };
    for (int frame = 0; frame < 20; ++frame) step(g, DT);
    const auto tap_jump = [&] {
      keys[g.key("jump")] = 1;
      step(g, DT);
      keys[g.key("jump")] = 0;
    };
    bool took_off = g.state == "play" && g.player.on_floor;
    for (int attempt = 0; attempt < 10; ++attempt) {
      tap_jump();
      took_off &= !g.player.on_floor && g.player.velocity.y > 0;
      if (attempt == 0) tap_jump(); // pressing again in midair must not spend
      for (int frame = 0; frame < 60 && !g.player.on_floor; ++frame) step(g, DT);
      took_off &= g.player.on_floor;
    }
    check(took_off && jumps == 10 && !g.stance && g.jump_stamina.stamina == (enabled ? 0 : 100),
          enabled ? "jump stamina: each ground takeoff spends exactly 10, with no charge for an airborne press"
                  : "jump stamina absent: ground jumps leave stamina untouched");
    tap_jump();
    check(enabled ? jumps == 10 && g.player.on_floor : jumps == 11 && !g.player.on_floor,
          enabled ? "jump stamina: an empty pool blocks takeoff" : "jump stamina absent: the eleventh jump still launches");
    if (enabled) {
      for (int frame = 0; frame < 95; ++frame) step(g, DT);
      tap_jump();
      check(jumps == 11 && !g.player.on_floor, "jump stamina: recovery allows another ground jump");
    }
    g.free_all();
  }
  { // absent: nothing changes
    Game g;
    play(g, rng, tmpl, false);
    check(!g.stance && g.stand == 1, "stances: a record without \"stances\" has none (old records unchanged)");
    g.free_all();
  }
  { // sprint drains stamina; dry it winds you (slower, no sprint) until it grows back to 30 after a second's rest
    Game g;
    play(g, rng, demo(tmpl), false);
    std::vector<std::string> said;
    g.happened = [&](const std::string& e, const std::string& w) { said.push_back(e + "/" + w); };
    uint8_t keys[512] = {};
    g.keys = keys, g.yaw = 0;
    keys[SDL_SCANCODE_W] = 1, run(g, 0.5f);
    float walk = run(g, 1.0f);
    keys[SDL_SCANCODE_LSHIFT] = 1, run(g, 0.5f);
    Stance& s = *g.stance;
    double before = s.stamina;
    float sprint = run(g, 1.0f), noise = s.noise;
    double used = before - s.stamina;
    bool sprinted = s.now == "sprint" && std::count(said.begin(), said.end(), "stance/sprint") == 1;
    int f = 0;
    for (; f < 60 * 20 && !s.winded; f++) step(g, DT);
    run(g, 0.5f);
    float winded = run(g, 1.0f);
    check(fabsf(walk - 4.0f) < 0.05f && fabsf(sprint - 6.4f) < 0.05f && fabsf(used - 12) < 0.3 && noise == 14 && sprinted,
          fmt("stances: Shift sprints at 1.6x (%.2f m/s, walking %.2f), 12 stamina a second (%.1f), noise 14 m; told \"stance\" sprint once", sprint, walk, used));
    check(s.winded && s.now == "stand" && fabsf(winded - 3.2f) < 0.05f && std::count(said.begin(), said.end(), "winded/") == 1 && f > 60 * 5,
          fmt("stances: out of stamina after %.1f s more: winded (told once), Shift held walks at 0.8x (%.2f m/s) and cannot sprint", f / 60.0f, winded));
    keys[SDL_SCANCODE_W] = keys[SDL_SCANCODE_LSHIFT] = 0;
    s.spend(s.stamina); // emptied by a spend: winded, the wait starts now
    run(g, 0.9f);
    double waited = s.stamina;
    run(g, 0.6f);
    double grew = s.stamina;
    for (f = 0; f < 600 && s.winded; f++) step(g, DT);
    check(waited < 0.01 && grew > 12 && grew < 18 && !s.winded && s.stamina >= 30 && s.stamina < 31.5,
          fmt("stances: stamina waits 1 s, then grows 30 a second standing still (%.1f after 1.5 s); winded ends at 30", grew));
    g.free_all();
  }
  { // crouch: half speed, eyes and body at 0.6; fits under a bar a standing body cannot pass; stands only where there is room
    Game g;
    play(g, rng, demo(tmpl, {box({0, 1.8, -6}, {80, 1.2, 2})}), false); // the bar: 1.2 m to 2.4 m over the floor, z -7 to -5
    uint8_t keys[512] = {};
    g.keys = keys, g.yaw = 0;
    keys[SDL_SCANCODE_W] = 1;
    run(g, 3.0f);
    float stopped = g.player.position.z;
    keys[SDL_SCANCODE_LCTRL] = 1;
    run(g, 0.5f);
    float crouched = run(g, 1.0f), cnoise = g.stance->noise;
    float eye = glm::vec3(camera(g)[3]).y - g.player.position.y;
    g.player.position = {0, 0, -4.6f}; // back in front of the bar (the speed run went under it)
    for (int f = 0; f < 240 && g.player.position.z > -6; f++) step(g, DT);
    keys[SDL_SCANCODE_W] = keys[SDL_SCANCODE_LCTRL] = 0;
    run(g, 0.5f);
    bool stays = g.stance->now == "crouch" && g.player.position.z < -5.5f;
    keys[SDL_SCANCODE_W] = 1;
    for (int f = 0; f < 240 && g.player.position.z > -8; f++) step(g, DT);
    run(g, 0.5f);
    check(stopped > -5.0f && fabsf(crouched - 2.0f) < 0.05f && fabsf(eye - 0.96f) < 0.01f && cnoise == 2,
          fmt("stances: standing stops at the low bar (z %.2f); Ctrl crouches: 0.5x (%.2f m/s), eyes at %.2f m, noise 2 m", stopped, crouched, eye));
    check(stays && g.player.position.z < -7.5f && g.stance->now == "stand" && g.stand == 1,
          fmt("stances: crouched under the bar with Ctrl let go it stays down (no room); past it, it stands (z %.2f, height %.2f)", g.player.position.z, g.stand));
    g.free_all();
  }
  { // prone: the key toggles; 0.22x, height 0.32, noise 0.5; again stands
    Game g;
    play(g, rng, demo(tmpl), false);
    uint8_t keys[512] = {};
    g.keys = keys, g.yaw = 0;
    keys[(SDL_Scancode)Game::dkey("prone")] = 1, step(g, DT), keys[(SDL_Scancode)Game::dkey("prone")] = 0;
    keys[SDL_SCANCODE_W] = 1, run(g, 1.0f);
    float crawl = run(g, 1.0f), noise = g.stance->noise, h = g.stand;
    g.rec["prone"] = {{"aim_scale", 0.65}};
    glm::vec3 from, direction;
    gun_aim(g, from, direction, 40);
    const bool low_origin = from.y - g.player.position.y < Game::EYE * 0.5f;
    keys[(SDL_Scancode)Game::dkey("prone")] = 1, step(g, DT), keys[(SDL_Scancode)Game::dkey("prone")] = 0, run(g, 0.5f);
    check(fabsf(crawl - 0.88f) < 0.03f && fabsf(h - 0.32f) < 0.01f && noise == 0.5f && g.stance->now == "stand",
          fmt("stances: P lies prone (%.2f m/s, height %.2f, noise %.1f m); again stands up", crawl, h, noise));
    g.rec["prone"] = false;
    keys[Game::dkey("prone")] = 1;
    run(g, 0.4f);
    check(low_origin && g.stance->now == "stand", "prone: shots use the lowered origin and opt-out prevents lying down");
    g.free_all();
  }
  { // slide: Ctrl while sprinting: 10 stamina, a burst that slows over 0.75 s, low; ends crouched (Ctrl held)
    Game g;
    play(g, rng, demo(tmpl), false);
    bool told = false;
    g.happened = [&](const std::string& e, const std::string&) { told |= e == "slide"; };
    uint8_t keys[512] = {};
    g.keys = keys, g.yaw = 0;
    keys[SDL_SCANCODE_W] = keys[SDL_SCANCODE_LSHIFT] = 1, run(g, 1.0f);
    double before = g.stance->stamina;
    keys[SDL_SCANCODE_LCTRL] = 1, step(g, DT);
    bool sliding = g.stance->now == "slide";
    step(g, DT), step(g, DT), step(g, DT);
    float first = flat(g.player.velocity);
    run(g, 0.2f);
    float low = g.stand;
    run(g, 0.6f);
    check(told && sliding && fabsf(before - g.stance->stamina - 10) < 1 && first > 6.5f && low < 0.8f && g.stance->now == "crouch",
          fmt("stances: Ctrl while sprinting slides (%.2f m/s at first, height %.2f, 10 stamina), then crouches", first, low));
    g.free_all();
  }
  { // mantle: Space at a 1.6 m ledge climbs onto it (10 stamina); a 0.8 m one is just jumped; a 2.5 m one is out of reach
    int mantles = 0;
    auto at = [&](float tall, glm::vec3& end) {
      Game g;
      play(g, rng, demo(tmpl, {box({0, tall / 2, -4}, {8, tall, 2})}), false);
      g.happened = [&](const std::string& e, const std::string&) { mantles += e == "mantle"; };
      uint8_t keys[512] = {};
      g.keys = keys, g.yaw = 0;
      keys[SDL_SCANCODE_W] = keys[SDL_SCANCODE_SPACE] = 1;
      bool on = false;
      end = glm::vec3(0, -1, 0);
      for (int f = 0; f < 120 && !(on && g.stance->mantle_t <= 0); f++) step(g, DT), on |= g.stance->mantle_t > 0, end.y = std::max(end.y, g.player.position.y);
      end.x = g.player.position.x, end.z = g.player.position.z;
      if (on) end.y = g.player.position.y;
      double s = g.stance->stamina;
      g.free_all();
      return s;
    };
    glm::vec3 a, b, c;
    double sa = at(1.6f, a);
    int ma = mantles;
    at(0.8f, b);
    int mb = mantles - ma;
    at(2.5f, c);
    int mc = mantles - ma - mb;
    check(ma == 1 && fabsf(a.y - 1.61f) < 0.03f && a.z < -2.9f && sa < 100 && mb == 0 && b.y > 0.7f && mc == 0 && c.y < 1.3f && c.z > -3.0f,
          fmt("stances: Space at a 1.6 m ledge mantles onto it (y %.2f, z %.2f, stamina %.0f); a 0.8 m one is jumped (top %.2f, no mantle); 2.5 m is out of reach (top %.2f)", a.y, a.z, sa, b.y, c.y));
  }
  { // climbing: a box marked "climb" is climbed (8 stamina a second) and mantled over at the top
    Game g;
    json wall = box({0, 2.5, -4}, {8, 5, 2});
    wall["climb"] = true;
    play(g, rng, demo(tmpl, {wall}), false);
    std::vector<std::string> said;
    g.happened = [&](const std::string& e, const std::string&) { said.push_back(e); };
    uint8_t keys[512] = {};
    g.keys = keys, g.yaw = 0;
    keys[SDL_SCANCODE_W] = 1;
    float high = 0;
    bool climbing = false;
    for (int f = 0; f < 60 * 6 && !(std::count(said.begin(), said.end(), "mantle") && g.stance->mantle_t <= 0); f++) step(g, DT), climbing |= g.stance->climbing, high = std::max(high, g.player.position.y);
    check(climbing && said.size() >= 2 && said[0] == "climb" && std::count(said.begin(), said.end(), "mantle") == 1 && fabsf(g.player.position.y - 5.01f) < 0.03f && g.stance->stamina < 100,
          fmt("stances: walking into a \"climb\" box climbs it and mantles over the top (y %.2f, stamina %.0f)", g.player.position.y, g.stance->stamina));
    g.free_all();
  }
  { // leaning: Y / U move the eyes 0.35 m sideways and roll the view; a wall beside the head stops it short
    Game g;
    play(g, rng, demo(tmpl, {box({-0.6, 1, 3}, {0.4, 2, 2})}), false); // a post left of a spot 3 m behind
    uint8_t keys[512] = {};
    g.keys = keys, g.yaw = 0;
    keys[(SDL_Scancode)Game::dkey("lean_right")] = 1, run(g, 0.5f);
    glm::mat4 c = camera(g);
    g.rec["lean_peek"] = true;
    glm::vec3 from, direction;
    gun_aim(g, from, direction, 40);
    const bool origin_follows_eyes = glm::distance(from, glm::vec3(c[3])) < 0.001f;
    float right = glm::vec3(c[3]).x - g.player.position.x, roll = glm::vec3(c[0]).y;
    keys[(SDL_Scancode)Game::dkey("lean_right")] = 0, run(g, 0.5f);
    float back = glm::vec3(camera(g)[3]).x - g.player.position.x;
    g.player.position = {0, 0.1f, 3}, keys[(SDL_Scancode)Game::dkey("lean_left")] = 1, run(g, 0.5f);
    float left = glm::vec3(camera(g)[3]).x - g.player.position.x;
    check(fabsf(right - 0.35f) < 0.01f && roll < -0.05f && fabsf(back) < 0.01f && left < -0.01f && left > -0.25f,
          fmt("stances: U leans the eyes %.2f m right and rolls the view; let go, back (%.2f); beside a post Y leans only %.2f m", right, back, left));
    g.rec["lean_peek"] = false;
    run(g, 0.5f);
    check(origin_follows_eyes && std::abs(g.stance->lean) < 0.01f,
          "lean peek: shots follow the view and the opt-out recenters it while the lean key is held");
    g.free_all();
  }
  { // status effects stack with the stances (Effects::mul): haste 1.3x on a sprint; a "stamina" stat effect speeds regrowth
    Game g;
    json fx = {{"kinds", {{"second_wind", {{"stat", "stamina"}, {"mag", 1}, {"secs", 60}}}}}};
    play(g, rng, demo(tmpl, json::array(), {{"combat", {{"health", 20}}}, {"effects", fx}}), false);
    uint8_t keys[512] = {};
    g.keys = keys, g.yaw = 0;
    g.arena->life.fx.apply("haste");
    keys[SDL_SCANCODE_W] = keys[SDL_SCANCODE_LSHIFT] = 1, run(g, 0.5f);
    float fast = run(g, 1.0f);
    keys[SDL_SCANCODE_W] = keys[SDL_SCANCODE_LSHIFT] = 0;
    g.stance->stamina = 20, g.stance->rest = 0;
    run(g, 1.2f);
    double a = g.stance->stamina;
    run(g, 0.5f);
    double plain = g.stance->stamina - a;
    g.arena->life.fx.apply("second_wind"), step(g, DT);
    a = g.stance->stamina;
    run(g, 0.5f);
    double wind = g.stance->stamina - a;
    check(fabsf(fast - 4 * 1.6f * 1.3f) < 0.06f && fabsf(plain - 15) < 0.6 && fabsf(wind - 30) < 1.2,
          fmt("stances: haste and sprint multiply (%.2f m/s = 4 x 1.6 x 1.3); a \"stamina\" effect doubles regrowth (%.1f -> %.1f in 0.5 s)", fast, plain, wind));
    g.free_all();
  }
  { // spend: what another base (a dodge, a block) asks for
    Game g;
    play(g, rng, demo(tmpl), false);
    Stance& s = *g.stance;
    bool a = s.spend(25), b = s.spend(500);
    check(a && !b && s.stamina == 75 && s.rest == 0, "stances: spend(25) takes it (75 left), spend(500) is refused and takes nothing");
    g.free_all();
  }
  std::string saves = SandboxWorld::SAVE_DIR;
  { // the block sandbox: Ctrl sprints (more hunger), not at 6 hunger; Shift sneaks and does not walk off an edge; a 2-block wall is mantled
    Game g;
    json rec = record("minecraft");
    rec["stances"] = json::object();
    play_box(g, rng, rec, false);
    Sandbox& b = *g.box;
    uint8_t keys[512] = {};
    g.keys = keys;
    glm::ivec3 f = b.feet();
    int stone = b.vox.ids["stone"];
    auto clear = [&] {
      for (int dx = -4; dx <= 4; dx++)
        for (int dz = -24; dz <= 4; dz++) {
          b.vox.set_block(f + glm::ivec3(dx, -1, dz), stone);
          for (int dy = 0; dy < 5; dy++) b.vox.set_block(f + glm::ivec3(dx, dy, dz), 0);
        }
    };
    auto home = [&] { g.player.position = glm::vec3(f) + glm::vec3(0.5f, 0, 0.5f), b.vel = glm::vec3(0), g.yaw = 0, g.pitch = 0; };
    clear(), home();
    keys[SDL_SCANCODE_W] = 1, run(g, 0.5f);
    double h0 = b.life.hunger;
    float walk = run(g, 1.0f);
    double walk_food = h0 - b.life.hunger;
    home(), keys[SDL_SCANCODE_LCTRL] = 1, run(g, 0.5f);
    h0 = b.life.hunger;
    float sprint = run(g, 1.0f);
    double sprint_food = h0 - b.life.hunger;
    home(), b.life.hunger = 6, run(g, 0.5f);
    float hungry = run(g, 1.0f);
    b.life.hunger = 20;
    keys[SDL_SCANCODE_LCTRL] = 0;
    check(fabsf(walk - 4.3f) < 0.05f && fabsf(sprint - 6.88f) < 0.06f && sprint_food > walk_food * 2 && fabsf(hungry - 4.3f) < 0.05f && g.stance->now == "stand",
          fmt("stances in the block sandbox: Ctrl sprints %.2f m/s (walk %.2f), %.3f hunger a second against %.3f; at 6 hunger it cannot (%.2f)", sprint, walk, sprint_food, walk_food, hungry));
    clear();
    for (int dx = -4; dx <= 4; dx++) b.vox.set_block(f + glm::ivec3(dx, -1, -3), 0), b.vox.set_block(f + glm::ivec3(dx, -2, -3), 0); // a hole 2 deep at z-3
    home(), keys[SDL_SCANCODE_LSHIFT] = 1, run(g, 3.0f);
    float sneak_y = g.player.position.y - f.y, sneak_z = g.player.position.z - f.z;
    keys[SDL_SCANCODE_LSHIFT] = 0, run(g, 1.0f);
    float fell = g.player.position.y - f.y;
    check(fabsf(sneak_y) < 0.01f && sneak_z > -2.31f && sneak_z < -2.0f && fell < -0.9f,
          fmt("stances in the block sandbox: Shift sneaks to the hole's edge and stops (z %.2f, y %.2f); let go, it falls in (y %.2f)", sneak_z, sneak_y, fell));
    clear();
    for (int dx = -4; dx <= 4; dx++)
      for (int dz = -6; dz <= -3; dz++) b.vox.set_block(f + glm::ivec3(dx, 0, dz), stone), b.vox.set_block(f + glm::ivec3(dx, 1, dz), stone); // a wall 2 high
    home(), keys[SDL_SCANCODE_SPACE] = 1;
    bool on = false;
    for (int i = 0; i < 120 && !(on && g.stance->mantle_t <= 0); i++) step(g, DT), on |= g.stance->mantle_t > 0;
    keys[SDL_SCANCODE_W] = keys[SDL_SCANCODE_SPACE] = 0;
    check(fabsf(g.player.position.y - f.y - 2.01f) < 0.05f && g.player.position.z < f.z - 2.0f,
          fmt("stances in the block sandbox: Space at a two-block wall mantles onto it (y %+.2f)", g.player.position.y - f.y));
    g.free_all();
  }
  { // the auto-player in the walking sim: sprints on its way (and is winded), crouches, slides and mantles for achievements; says so
    Game g;
    json rec = demo(tmpl, {box({14, 0.8, -6}, {6, 1.6, 6})}); // a block off to the side: sought out and mantled
    rec["achievements"] = {{{"id", "low"}, {"name", "Keeping Low"}, {"at", "/ev/stance/crouch"}, {"n", 2}, {"plan", "crouch twice"}},
                           {{"id", "slid"}, {"name", "Baseball Slide"}, {"at", "/ev/slide"}, {"n", 1}, {"plan", "slide while sprinting"}},
                           {{"id", "over"}, {"name", "Over The Top"}, {"at", "/ev/mantle"}, {"n", 1}, {"plan", "climb onto a ledge"}}};
    play(g, rng, rec, true);
    json earned = json::array();
    double now = 0;
    sim_achievements(g, earned, now);
    Watch w;
    bool legs = false, ledge = false, sprinted = false;
    for (int f = 0; f < 60 * 40; f++) {
      step(g, DT), now = f / 60.0;
      w.frame(g, 1.0 / 60, false, false);
      legs |= w.line.find("Legs: sprinting") != std::string::npos;
      ledge |= w.line.find("Legs: heading for a ledge") != std::string::npos;
      sprinted |= g.stance->now == "sprint";
    }
    check(earned.size() == 3 && legs && ledge && sprinted,
          fmt("stances: the auto-player sprints, crouches twice, slides, then heads for the wall and mantles it: %d of 3 earned (last at %.1f s); the line over the TV says \"Legs: sprinting\" and \"heading for a ledge\"",
              (int)earned.size(), earned.empty() ? 0.0 : earned.back()["t"].get<double>()));
    g.free_all();
  }
  { // the auto-player in the block sandbox sprints while it walks, and stops when winded
    Game g;
    json rec = record("minecraft");
    rec["stances"] = json::object();
    play_box(g, rng, rec, true);
    bool sprinted = false;
    double low = 100;
    for (int f = 0; f < 60 * 60; f++) step(g, DT), sprinted |= g.stance->now == "sprint", low = std::min(low, g.stance->stamina);
    check(sprinted && low < 70, fmt("stances in the block sandbox: the auto-player sprints on its way (stamina down to %.0f in 60 s)", low));
    g.free_all();
  }
  SandboxWorld::SAVE_DIR = saves;
}

// --sim stance_pic <dir>: crouch.png (crouched under the low bar, the stamina bar showing), prone.png, lean.png (leaning
// past a post), third.png (the third-person orbit body crouched).
int stance_pic(const json& tmpl, const std::string& dir) {
  GodotRng rng(5);
  Target t = target_create(276, 191);
  std::vector<uint8_t> px(276 * 191 * 4);
  auto shoot = [&](Game& g, const std::string& name) {
    tv_frame(g, t, px);
    for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
    stbi_flip_vertically_on_write(1);
    stbi_write_png((dir + "/" + name).c_str(), 276, 191, 4, px.data(), 276 * 4);
    printf("%s/%s: %s, height %.2f, stamina %.0f\n", dir.c_str(), name.c_str(), g.stance->now.c_str(), g.stand, g.stance->stamina);
  };
  json items = {box({0, 1.8, -4}, {6, 1.2, 1.5}, "#9a7a50"), box({-0.9, 1, -1.5}, {0.4, 2, 0.4}, "#606a80"), box({3, 0.8, -7}, {3, 1.6, 2}, "#7a6a90")};
  uint8_t keys[512] = {};
  {
    Game g;
    play(g, rng, demo(tmpl, items), false);
    g.keys = keys, g.yaw = 0, g.pitch = 0.05f;
    keys[SDL_SCANCODE_W] = keys[SDL_SCANCODE_LSHIFT] = 1, run(g, 0.6f);
    keys[SDL_SCANCODE_W] = keys[SDL_SCANCODE_LSHIFT] = 0, keys[SDL_SCANCODE_LCTRL] = 1;
    g.player.position = {0, 0.1f, -2.0f}, run(g, 0.5f);
    shoot(g, "crouch.png");
    keys[SDL_SCANCODE_LCTRL] = 0, keys[(SDL_Scancode)Game::dkey("prone")] = 1, step(g, DT), keys[(SDL_Scancode)Game::dkey("prone")] = 0, run(g, 0.5f);
    shoot(g, "prone.png");
    keys[(SDL_Scancode)Game::dkey("prone")] = 1, step(g, DT), keys[(SDL_Scancode)Game::dkey("prone")] = 0;
    g.player.position = {-0.2f, 0.1f, -0.9f}, g.pitch = 0, keys[(SDL_Scancode)Game::dkey("lean_left")] = 1, run(g, 0.6f);
    shoot(g, "lean.png");
    g.free_all();
  }
  {
    Game g;
    play(g, rng, demo(tmpl, items, {{"orbit", json::object()}}), false);
    keys[(SDL_Scancode)Game::dkey("lean_left")] = 0;
    g.keys = keys, g.yaw = 0.5f, g.pitch = -0.25f, keys[SDL_SCANCODE_LCTRL] = 1, run(g, 0.6f);
    shoot(g, "third.png");
    g.free_all();
  }
  return 0;
}
