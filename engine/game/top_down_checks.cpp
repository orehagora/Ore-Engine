// --sim checks for base top_down_mode (top_down.h): time injected (fixed 1/60 s steps), nothing waits for real.
#include "top_down.h"
#include "achievements.h"
#include "combat.h"
#include "game.h"
#include "gl.h"
#include "pieces.h"
#include "gdmath.h"
#include <SDL3/SDL_scancode.h>
#include <glm/gtc/matrix_transform.hpp>
#include <stb_image_write.h>
using json = nlohmann::json;
using namespace gd;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
void sim_achievements(Game& g, json& earned, const double& t);
glm::mat4 camera(const Game& g);                                       // main.cpp
void tv_frame(Game& g, const Target& target, std::vector<uint8_t>& px); // sim_box.cpp

static json jv(glm::vec3 v) { return {v.x, v.y, v.z}; }
static json box(glm::vec3 p, glm::vec3 s, const char* c = "#6e6670") { return {{"p", jv(p)}, {"s", jv(s)}, {"c", c}}; }
// The demo level: a hall (z -6 to 4) and a vault (z -20 to -6) with a door between that opens on the flag "clear:hall".
static json demo(const json& tmpl, const json& top, const json& extra = json::object()) {
  json items = {box({0, -0.25f, -8}, {16, 0.5f, 40}, "#5b6a58"), box({-4.5f, 1.5f, -8}, {0.5f, 3, 24}), box({4.5f, 1.5f, -8}, {0.5f, 3, 24}),
                box({0, 1.5f, 4}, {9, 3, 0.5f}), box({0, 1.5f, -20}, {9, 3, 0.5f}), box({-2.6f, 1.5f, -6}, {3.7f, 3, 0.5f}), box({2.6f, 1.5f, -6}, {3.7f, 3, 0.5f}),
                {{"kind", "door"}, {"p", {0, 0, -6}}, {"flag", "clear:hall"}, {"id", "hall_door"}}};
  json r = {{"title", "TOP DOWN CHECK"}, {"prompt", "top down check"}, {"genre", "Walking sim"}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]},
            {"start", {0, 0.1, 1}}, {"items", items}, {"top_down", top}};
  for (auto& [k, v] : extra.items()) r[k] = v;
  return r;
}
static const json ROOMS = {{{"name", "hall"}, {"at", {-4.5, -6}}, {"size", {9, 10}}}, {{"name", "vault"}, {"at", {-4.5, -20}}, {"size", {9, 14}}}};
static void play(Game& g, GodotRng& rng, const json& rec, bool ai) {
  quiet(g, rng);
  g.ready();
  g.ai = ai;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, 1.0f / 60);
  if (!ai) g.menu_choose(0);
}
static void run(Game& g, int steps) { for (int i = 0; i < steps; i++) step(g, 1.0f / 60); }
static glm::vec3 fwd(const TopDown& t) {
  float y = glm::radians(t.yaw), p = glm::radians(t.pitch);
  return {-sinf(y) * cosf(p), -sinf(p), -cosf(y) * cosf(p)};
}
static glm::vec3 looks_at(const Game& g) { return glm::vec3(camera(g)[3]) + fwd(*g.top) * g.top->dist; } // the camera's focus
static glm::vec2 pixel(const Game& g, glm::vec3 p) {
  glm::vec4 c = glm::perspective(glm::radians(g.top->fov), (float)g.top->w / g.top->h, 0.2f, 120.0f) * glm::inverse(camera(g)) * glm::vec4(p, 1);
  return {(c.x / c.w * 0.5f + 0.5f) * g.top->w, (0.5f - c.y / c.w * 0.5f) * g.top->h};
}
static float flat(glm::vec3 v) { return glm::length(glm::vec2(v.x, v.z)); }

void top_down_checks(const json& tmpl) {
  GodotRng rng(31);
  uint8_t keys[512] = {};
  {
    Game g;
    play(g, rng, tmpl, false);
    check(!g.top && g.fp == tmpl.value("fp", true), "top-down: a record without \"top_down\" has none (old records unchanged)");
    g.free_all();
  }
  { // the camera: 60 degrees down, 14 m back, over the avatar; W walks up the picture; turned 90 degrees, W walks west
    Game g;
    play(g, rng, demo(tmpl, json::object()), false);
    g.keys = keys;
    run(g, 5);
    glm::vec3 c(camera(g)[3]), want = g.player.position + glm::vec3(0, 1, 0) - fwd(*g.top) * 14.0f;
    bool placed = !g.fp && glm::distance(c, want) < 0.01f && glm::length(glm::vec3(camera(g)[2]) + fwd(*g.top)) < 1e-4f;
    glm::vec3 from = g.player.position;
    keys[SDL_SCANCODE_W] = 1, run(g, 30), keys[SDL_SCANCODE_W] = 0;
    glm::vec3 north = g.player.position - from;
    run(g, 30), g.top->yaw = 90, from = g.player.position; // stopped first
    keys[SDL_SCANCODE_W] = 1, run(g, 30), keys[SDL_SCANCODE_W] = 0;
    glm::vec3 west = g.player.position - from;
    check(placed && north.z < -1.0f && fabsf(north.x) < 0.05f && west.x < -1.0f && fabsf(west.z) < 0.05f,
          fmt("top-down: the camera sits 14 m back at 60 degrees over the avatar (off %.3f m); W walks up the picture (north %.2f m), with the camera turned 90 degrees west (%.2f m; off %.3f, %.3f; axis %d)",
              glm::distance(c, want), -north.z, -west.x, north.x, west.z, (int)placed));
    g.free_all();
  }
  { // bounds: the camera stays inside; a level narrower than the view is centred
    Game g;
    play(g, rng, demo(tmpl, {{"bounds", {{-4.5, -20}, {4.5, 4}}}}), false);
    g.player.position = glm::vec3(3.5f, 0.1f, 2.5f);
    run(g, 2);
    glm::vec3 f = looks_at(g);
    float up = 14 * tanf(glm::radians(25.0f)), hz = up / sinf(glm::radians(60.0f));
    check(fabsf(f.x) < 0.01f && fabsf(f.z - (4 - hz)) < 0.01f, fmt("top-down bounds: the camera is held in the level (looks at x %.2f, z %.2f with the avatar at 3.5, 2.5)", f.x, f.z));
    g.free_all();
  }
  { // eight ways: any walk turns to the nearest of eight, as fast as asked
    Game g;
    play(g, rng, demo(tmpl, {{"move", "eight"}}), true);
    glm::vec3 a = g.top->steer(g, {0.9f, 0, -0.3f}, 1.0f / 60), b = g.top->steer(g, {0.5f, 0, -0.6f}, 1.0f / 60);
    check(fabsf(a.x - 0.9487f) < 1e-3f && fabsf(a.z) < 1e-4f && fabsf(b.x - 0.5523f) < 1e-3f && fabsf(b.z + 0.5523f) < 1e-3f,
          fmt("top-down eight ways: (0.9, -0.3) walks (%.3f, %.3f), (0.5, -0.6) walks (%.3f, %.3f)", a.x, a.z, b.x, b.z));
    g.free_all();
  }
  { // grid steps: a tap ends on a cell centre; a wall cell is never entered; "keep" runs on to the next wall
    Game g;
    json rec = demo(tmpl, {{"move", "grid"}});
    rec["items"].push_back(box({3.5f, 1.5f, 1.5f}, {1, 3, 1}, "#886644"));
    play(g, rng, rec, false);
    g.keys = keys;
    keys[SDL_SCANCODE_D] = 1, run(g, 24), keys[SDL_SCANCODE_D] = 0, run(g, 60);
    glm::vec3 tap = g.player.position;
    keys[SDL_SCANCODE_D] = 1, run(g, 60), keys[SDL_SCANCODE_D] = 0, run(g, 10);
    glm::vec3 wall = g.player.position;
    keys[SDL_SCANCODE_W] = 1, run(g, 30), keys[SDL_SCANCODE_W] = 0, run(g, 60);
    glm::vec3 up = g.player.position;
    g.top->keep = true;
    keys[SDL_SCANCODE_A] = 1, run(g, 1), keys[SDL_SCANCODE_A] = 0, run(g, 180);
    glm::vec3 kept = g.player.position;
    auto on = [](float v) { return fabsf(v - (floorf(v) + 0.5f)) < 1e-3f; };
    check(fabsf(tap.x - 2.5f) < 1e-3f && fabsf(tap.z - 1.5f) < 1e-3f && fabsf(wall.x - 2.5f) < 1e-3f && on(up.z) && up.z < -0.4f && fabsf(up.x - 2.5f) < 1e-3f &&
              fabsf(kept.x + 3.5f) < 1e-3f && on(kept.z) && flat(g.player.velocity) < 0.01f,
          fmt("top-down grid: a 0.4 s tap from x 0.5 stops on the centre %.3f; the wall cell at 3.5 is not entered (%.3f); W ends on a centre (z %.3f); with keep a tap runs west to the wall (x %.3f)",
              tap.x, wall.x, up.z, kept.x));
    g.free_all();
  }
  { // mouse aim: the avatar faces the point under the pointer while it walks north; the pointer's point is the right one
    Game g;
    play(g, rng, demo(tmpl, {{"aim", "mouse"}}), false);
    g.keys = keys;
    run(g, 2);
    glm::vec3 east = g.player.position + glm::vec3(3, 1.1f, 0);
    g.top->pointer = pixel(g, east);
    glm::vec3 under = g.top->ground(g, g.top->pointer);
    keys[SDL_SCANCODE_W] = 1, run(g, 30), keys[SDL_SCANCODE_W] = 0;
    check(glm::distance(under, east) < 0.05f && fabsf(g.body_yaw - (float)PI / 2) < 0.2f && g.player.velocity.z < -1.0f,
          fmt("top-down mouse aim: the pointer's ground point is %.3f m off; walking north the body faces east (yaw %.2f)", glm::distance(under, east), g.body_yaw));
    g.free_all();
  }
  { // arrow-key aim: the arrows face and attack (not walk); WASD walks
    Game g;
    play(g, rng, demo(tmpl, {{"aim", "keys"}}, {{"combat", {{"health", 20}, {"place", json::array({{{"kind", "boar"}, {"at", {-1.6, 0.1, 1}}}})}}}}), false);
    g.keys = keys;
    run(g, 2);
    glm::vec3 from = g.player.position;
    double hp = g.arena->mobs.live[0]->hp;
    keys[SDL_SCANCODE_LEFT] = 1, run(g, 3), keys[SDL_SCANCODE_LEFT] = 0;
    bool still = flat(g.player.position - from) < 0.05f, west = fabsf(g.body_yaw + (float)PI / 2) < 0.05f, hit = g.arena->mobs.live[0]->hp < hp;
    keys[SDL_SCANCODE_W] = 1, keys[SDL_SCANCODE_RIGHT] = 1, run(g, 20), keys[SDL_SCANCODE_W] = keys[SDL_SCANCODE_RIGHT] = 0;
    check(still && west && hit && g.player.position.z < from.z - 0.5f && fabsf(g.body_yaw - (float)PI / 2) < 0.05f,
          fmt("top-down arrow aim: LEFT faces west and hits the boar (hp %.0f -> %.0f) without walking; W with RIGHT walks north facing east", hp, g.arena->mobs.live[0]->hp));
    g.free_all();
  }
  { // click-to-move: a right click on the floor walks the avatar there; keys take over
    Game g;
    play(g, rng, demo(tmpl, {{"click", "right"}}), false);
    g.keys = keys;
    run(g, 2);
    glm::vec3 spot = glm::vec3(2, g.player.position.y + 1.1f, -2);
    g.top->pointer = pixel(g, spot), g.top->buttons = 4, run(g, 1), g.top->buttons = 0, run(g, 150);
    glm::vec3 there = g.player.position;
    g.top->buttons = 4, run(g, 1), g.top->buttons = 0, keys[SDL_SCANCODE_S] = 1, run(g, 2), keys[SDL_SCANCODE_S] = 0;
    check(flat(there - spot) < 0.35f && g.top->walk_to.x > 1e29f, fmt("top-down click-to-move: a right click walks to (2, -2) (%.2f m off); a key cancels the walk", flat(there - spot)));
    g.free_all();
  }
  { // rooms: walking into the vault slides the camera there (the avatar waits), then holds it inside the vault
    Game g;
    play(g, rng, demo(tmpl, {{"rooms", ROOMS}, {"slide", 0.5}}), false);
    std::vector<std::string> said;
    g.happened = [&](const std::string& e, const std::string& w) { if (e == "room" || e == "room_clear") said.push_back(e + " " + w); };
    g.keys = keys;
    keys[SDL_SCANCODE_W] = 1;
    float mid = 0, z0 = 0, z1 = 0;
    for (int f = 0; f < 400 && g.top->room.name != "vault"; f++) step(g, 1.0f / 60);
    glm::vec3 before = looks_at(g);
    run(g, 6), z0 = g.player.position.z, mid = looks_at(g).z, run(g, 12), z1 = g.player.position.z;
    run(g, 40);
    keys[SDL_SCANCODE_W] = 0;
    glm::vec3 after = looks_at(g);
    bool order = said.size() >= 3 && said[0] == "room hall" && said[1] == "room_clear hall" && said[2] == "room vault";
    check(order && g.top->room.name == "vault" && mid < before.z - 0.1f && mid > after.z + 0.1f && fabsf(z0 - z1) < 1e-4f && fabsf(after.z + 13) < 0.05f && fabsf(after.x) < 0.05f,
          fmt("top-down rooms: hall (no creatures: clear, its door opens), then the vault; the camera slides (z %.2f -> %.2f -> %.2f), the avatar waits meanwhile, then the camera is held on the vault's middle",
              before.z, mid, after.z));
    g.free_all();
  }
  { // a grid of screens with no slide: the camera flips at once
    Game g;
    play(g, rng, demo(tmpl, {{"screen", {9, 8}}, {"grid_origin", {-4.5, -4}}, {"slide", 0}}), false);
    run(g, 2);
    std::string a = g.top->room.name;
    float z = looks_at(g).z;
    g.player.position = glm::vec3(0, 0.1f, -4.5f), run(g, 1);
    check(a == "0,0" && fabsf(z) < 0.01f && g.top->room.name == "0,-1" && fabsf(looks_at(g).z + 8) < 0.01f,
          fmt("top-down screens: the screen 0,0 is centred (z %.2f); one step north of its edge the camera is on screen 0,-1 at once (z %.2f)", z, looks_at(g).z));
    g.free_all();
  }
  { // the auto-player: aims at and fights the hall's creature, which opens the door; clicks its way; earns the room achievement
    Game g;
    json rec = demo(tmpl, {{"rooms", ROOMS}, {"aim", "mouse"}, {"click", "right"}},
                    {{"goal", {0, 0, -16}}, {"combat", {{"health", 20}, {"hit", {{"damage", 5}, {"reach", 2.2}, {"every", 0.45}}}, {"place", json::array({{{"kind", "zombie"}, {"at", {2, 0.1, -3}}}})}}}});
    rec["achievements"] = {{{"id", "rooms"}, {"name", "Room To Room"}, {"at", "/ev/room"}, {"distinct", true}, {"n", 2}, {"plan", "walk into a second room"}}};
    play(g, rng, rec, true);
    json earned = json::array();
    double now = 0;
    sim_achievements(g, earned, now);
    Watch w;
    bool aims = false, clicks = false, rooms = false;
    for (int f = 0; f < 60 * 60 && (earned.empty() || g.wins == 0); f++) {
      step(g, 1.0f / 60), now = f / 60.0;
      w.frame(g, 1.0 / 60, false, false);
      aims |= w.line.find("aims at the") != std::string::npos, clicks |= w.line.find("clicked a spot") != std::string::npos;
      rooms |= w.line.find("Top-down: in room hall") != std::string::npos;
    }
    check(earned.size() == 1 && earned[0]["id"] == "rooms" && g.wins >= 1 && Pieces::flag(g, "clear:hall") && aims && clicks && rooms,
          fmt("top-down auto-player: fights the hall's zombie facing it, the hall clears and its door opens, clicks its way to the vault's goal (%d wins) and earns \"Room To Room\" at %.0f s; the plan line says so",
              g.wins, now));
    g.free_all();
  }
  { // the auto-player steps the grid to a goal
    Game g;
    play(g, rng, demo(tmpl, {{"move", "grid"}}, {{"goal", {-2.5, 0, -2.5}}}), true);
    Watch w;
    bool said = false;
    int f = 0;
    for (; f < 60 * 30 && g.wins == 0; f++) step(g, 1.0f / 60), w.frame(g, 1.0 / 60, false, false), said |= w.line.find("steps the grid") != std::string::npos;
    check(g.wins >= 1 && said, fmt("top-down grid: the auto-player steps the grid to the goal in %.1f s; the plan line says so", f / 60.0f));
    g.free_all();
  }
  { // the endless world: the camera rides over the walking auto-player
    Game g;
    json rec = tmpl;
    rec["top_down"] = {{"pitch", 70}};
    play(g, rng, rec, true);
    glm::vec3 from = g.player.position;
    int bad = 0, frames = 0;
    for (int f = 0; f < 60 * 30; f++) {
      step(g, 1.0f / 60);
      if (g.state != "play") continue;
      frames++, bad += glm::distance(glm::vec3(camera(g)[3]), g.player.position + glm::vec3(0, 1, 0) - fwd(*g.top) * 14.0f) > 0.01f;
    }
    check(frames > 1500 && bad == 0 && flat(g.player.position - from) > 10, fmt("top-down in the endless world: 30 s of the auto-player (%.0f m), the camera over it every frame (%d off)", flat(g.player.position - from), bad));
    g.free_all();
  }
}

// --sim top_down_pic <dir>: rooms.png (the angled camera on the hall, a zombie, the shut door), grid.png (straight down
// on a grid level), iso.png (an isometric-style view: 35 degrees down, turned 45, narrow lens).
int top_down_pic(const json& tmpl, const std::string& dir) {
  GodotRng rng(5);
  Target t = target_create(276, 191);
  std::vector<uint8_t> px(276 * 191 * 4);
  auto shoot = [&](Game& g, const std::string& name) {
    tv_frame(g, t, px);
    for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
    stbi_flip_vertically_on_write(1);
    stbi_write_png((dir + "/" + name).c_str(), 276, 191, 4, px.data(), 276 * 4);
    printf("%s/%s\n", dir.c_str(), name.c_str());
  };
  json fight = {{"combat", {{"health", 999}, {"place", json::array({{{"kind", "zombie"}, {"at", {2, 0.1, -3}}}})}}}};
  for (auto [name, top] : {std::pair{"rooms.png", json{{"rooms", ROOMS}, {"aim", "mouse"}}}, std::pair{"grid.png", json{{"pitch", 90}, {"dist", 12}, {"move", "grid"}}},
                           std::pair{"iso.png", json{{"pitch", 35}, {"yaw", 45}, {"fov", 20}, {"dist", 36}}}}) {
    Game g;
    play(g, rng, demo(tmpl, top, fight), false);
    run(g, 30);
    shoot(g, name);
    g.free_all();
  }
  return 0;
}
