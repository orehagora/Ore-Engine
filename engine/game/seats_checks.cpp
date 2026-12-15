// --sim checks for base local_multiplayer_split_screen (seats.h): time injected (fixed 1/60 s steps), nothing waits
// for real. The draw-cost check times real GL pictures (glFinish) and only reports and bounds them.
#include "seats.h"
#include "presentation.h"
#include "log.h"
#include "achievements.h"
#include "game.h"
#include "gl.h"
#include "hud.h"
#include <SDL3/SDL_scancode.h>
#include <chrono>
#include <filesystem>
#include <glm/gtc/matrix_transform.hpp>
#include <stb_image_write.h>
using json = nlohmann::json;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
glm::mat4 camera(const Game& g); // main.cpp

static json jv(glm::vec3 v) { return {v.x, v.y, v.z}; }
static json box(glm::vec3 p, glm::vec3 s, const char* c = "#6e6670") { return {{"p", jv(p)}, {"s", jv(s)}, {"c", c}}; }
// The demo level: a floor, a low wall half way, the goal 14 m north of the start.
static json demo(const json& tmpl, const json& seats) {
  json items = {box({0, -0.25f, -8}, {20, 0.5f, 40}, "#5b6a58"), box({0, 1, -7}, {3, 2, 0.5f})};
  return {{"title", "SEATS CHECK"}, {"prompt", "seats check"}, {"genre", "Walking sim"}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]},
          {"start", {0, 0.1, 0}}, {"goal", {0, 0.1, -14}}, {"items", items}, {"seats", seats}};
}
static void play(Game& g, GodotRng& rng, const json& rec, bool ai, std::vector<std::string>* said = nullptr) {
  quiet(g, rng);
  if (said) g.happened = [said](const std::string& e, const std::string& w) { said->push_back(e + ":" + w); };
  g.ready();
  g.ai = ai;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, 1.0f / 60);
  if (!ai) g.menu_choose(0);
  for (int f = 0; f < 200 && g.state != "play"; f++) step(g, 1.0f / 60);
}
static void run(Game& g, int steps) { for (int i = 0; i < steps; i++) step(g, 1.0f / 60); }
static bool has(const std::vector<std::string>& said, const std::string& e) { return std::find(said.begin(), said.end(), e) != said.end(); }
static float flat(glm::vec3 a, glm::vec3 b) { return glm::length(glm::vec2(a.x - b.x, a.z - b.z)); }

// The picture as the game worker makes it (main.cpp frame and post), into `px` (bottom row first).
static void shoot(Game& g, const Target& t, int w, int h, std::vector<uint8_t>& px) {
  glBindFramebuffer(GL_FRAMEBUFFER, t.fbo);
  glViewport(0, 0, w, h);
  View v = g.level.env;
  glm::mat4 cam = camera(g);
  v.view = glm::inverse(cam), v.proj = glm::perspective(glm::radians(g.fp ? 70.0f : 50.0f), (float)w / h, 0.2f, 120.0f), v.w = w, v.h = h;
  if (!(g.seats && Seats::draw(g, v, w, h, 1))) ps1_begin(v), g.draw(v.view), ps1_end();
  px.resize((size_t)w * h * 4);
  glReadPixels(0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, px.data());
  if (g.seats) Seats::hud(g, px.data(), w, h, glm::vec2(-1));
  else hud_draw(g, px.data(), w, h);
}

static void check_view_culling(const Target& target) {
  constexpr int w = 276, h = 191;
  glBindFramebuffer(GL_FRAMEBUFFER, target.fbo);
  glViewport(0, 0, w, h);
  View view;
  view.w = w;
  view.h = h;
  view.ambient = glm::vec3(1);
  view.proj = glm::perspective(glm::radians(60.0f), (float)w / h, 0.2f, 120.0f);
  const Model* crate = load_glb("res://assets/_build/crate/crate.glb", json());
  World world;
  for (glm::vec3 at : {glm::vec3(0, -0.4f, -5), glm::vec3(4, -0.4f, -5), glm::vec3(-35, 0, -5),
                       glm::vec3(40, 0, -10), glm::vec3(0, 0, 5), glm::vec3(0, 0, -160)}) {
    const glm::mat4 transform = glm::rotate(glm::translate(glm::mat4(1), at), 0.4f, {0, 1, 0});
    world.items.push_back({crate, transform});
  }
  auto capture = [&](bool cull, int& draws) {
    ps1_begin(view);
    if (cull) world_draw(world);
    else for (const Placed& p : world.items) model_draw(*p.model, p.at);
    ps1_end();
    int triangles;
    ps1_counts(draws, triangles);
    std::vector<uint8_t> pixels(w * h * 4);
    glReadPixels(0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, pixels.data());
    return pixels;
  };
  int before, after, reverse_before, reverse_after;
  const auto reference = capture(false, before);
  const auto culled = capture(true, after);
  view.view = glm::rotate(glm::mat4(1), glm::radians(180.0f), {0, 1, 0});
  const auto reverse_reference = capture(false, reverse_before);
  const auto reverse_culled = capture(true, reverse_after);
  check(reference == culled && reverse_reference == reverse_culled && reference != reverse_reference &&
        after > 0 && after < before && reverse_after > 0 && reverse_after < reverse_before,
        fmt("view culling: pixel-identical in both directions, with %d vs %d draws forward and %d vs %d backward",
            after, before, reverse_after, reverse_before));

  Bounds box;
  box.include(glm::vec3(-0.5f));
  box.include(glm::vec3(0.5f));
  const glm::mat4 identity(1);
  view.view = identity;
  ps1_begin(view);
  const bool crosses_near = ps1_visible(box, glm::translate(identity, {0, 0, -0.4f}));
  const bool beyond_far = !ps1_visible(box, glm::translate(identity, {0, 0, -130}));
  view.proj = glm::ortho(-2.0f, 2.0f, -2.0f, 2.0f, 0.1f, 10.0f);
  ps1_begin(view);
  const bool side_edge = ps1_visible(box, glm::translate(identity, {2.5f, 0, -5}));
  const bool outside_side = !ps1_visible(box, glm::translate(identity, {2.6f, 0, -5}));
  check(crosses_near && beyond_far && side_edge && outside_side,
        "view culling: keeps near-plane intersections and orthographic edge bounds, rejects bounds beyond the view");
}

void seats_checks(const json& tmpl) {
  GodotRng rng(41);
  uint8_t keys[512] = {};
  {
    Game g;
    play(g, rng, tmpl, true);
    check(!g.seats && Ach::list(tmpl).dump().find("seat_goal") == std::string::npos, "seats: a record without \"seats\" has none, and no seat achievements (old records unchanged)");
    g.free_all();
  }
  { // split, both seats played by the auto-player: each its own body, both run for the goal, seat 2's arrival told
    std::filesystem::remove(user_file("achievements.json")); // the sim's scratch library
    Game g;
    std::vector<std::string> said;
    play(g, rng, demo(tmpl, {{"count", 2}}), true, &said);
    Ach::on(g);
    g.keys = keys;
    Seats& S = *g.seats;
    glm::vec3 a0 = g.player.position, a1 = S.seat[1].player.position, goal(0, 0.1f, -14);
    float apart = flat(a0, a1);
    int f = 0;
    for (; f < 60 * 30 && !has(said, "seat_goal:P2"); f++) step(g, 1.0f / 60);
    for (int k = 0; k < 60 * 10 && !g.ach->earned.contains("seat_goal"); k++) step(g, 1.0f / 60); // counted once a second, in play (seat 1 may have won the level meanwhile)
    for (int k = 0; k < 60 * 10 && g.state != "play"; k++) step(g, 1.0f / 60);
    check(has(said, "seat_goal:P2") && apart > 1.4f && g.ach && g.ach->earned.contains("seat_goal") && g.ach->earned["seat_goal"].value("by", "") == "bot",
          fmt("split seats: two bodies %.1f m apart at the start; the auto-player plays seat 2 to the goal (14 m) in %.1f s (seat_goal), earning 'Couch Rival' by the bot; seat 1 ran %.1f m", apart,
              f / 60.0f, flat(a0, goal) - flat(g.player.position, goal)));
    S.seat[1].player.position = glm::vec3(3, 0.1f, 0);
    check(Seats::note(g).find("P2 (auto-player) runs for the goal, 14 m to go") != std::string::npos, "split seats: the goal line names each seat's player and plan:" + Seats::note(g));
    g.free_all();
  }
  { // no human second player (owner, 29 Nov 2026): keys a second player might press (WASD, the keypad, IJKL) never take
    // seat 2 over; the human's walk moves seat 1 only, and seat 2 runs on as the auto-player
    Game g;
    play(g, rng, demo(tmpl, {{"count", 2}}), false);
    g.keys = keys;
    Seats& S = *g.seats;
    run(g, 30);
    glm::vec3 a0 = g.player.position, a1 = S.seat[1].player.position;
    for (int k : {SDL_SCANCODE_W, SDL_SCANCODE_KP_8, SDL_SCANCODE_I}) keys[k] = 1;
    run(g, 60);
    for (int k : {SDL_SCANCODE_W, SDL_SCANCODE_KP_8, SDL_SCANCODE_I}) keys[k] = 0;
    float moved0 = flat(a0, g.player.position), moved1 = flat(a1, S.seat[1].player.position);
    check(moved0 > 1 && moved1 > 1 && Seats::note(g).find("P2 (auto-player)") != std::string::npos,
          fmt("seats: W walks seat 1 %.1f m; seat 2 stays the auto-player whatever is pressed (it walked %.1f m on its own): %s", moved0, moved1, Seats::note(g).c_str()));
    g.free_all();
  }
  { // the shares of the picture
    Seats s;
    auto area = [](const std::vector<Seats::Rect>& r) { int a = 0; for (auto& q : r) a += q.w * q.h; return a; };
    s.count = 2;
    auto stack = s.rects(276, 191);
    s.split = "side";
    auto side = s.rects(276, 191);
    s.count = 4;
    auto four = s.rects(276, 191);
    s.count = 3;
    auto three = s.rects(276, 191);
    s.view = "shared";
    auto one = s.rects(276, 191);
    check(stack.size() == 2 && stack[1].y == 95 && stack[0].w == 276 && area(stack) == 276 * 191 && side[1].x == 138 && area(side) == 276 * 191 && four.size() == 4 && area(four) == 276 * 191 &&
              three.size() == 3 && one.size() == 1 && one[0].w == 276,
          "split shares: two stacked (276 x 95 over 276 x 96) or side by side (138 + 138 wide), three or four in a 2 x 2 grid; shared and hot seat one picture");
  }
  { // drawn: each half of a two-way split shows its own seat (sky over ground, a black line between); the cost of 1, 2, 4 views
    Target t = target_create(276, 191);
    check_view_culling(t);
    std::vector<uint8_t> px;
    Game g;
    play(g, rng, demo(tmpl, {{"count", 2}}), true);
    run(g, 60);
    shoot(g, t, 276, 191, px);
    auto at = [&](int x, int y) { const uint8_t* p = &px[((size_t)(190 - y) * 276 + x) * 4]; return glm::ivec3(p[0], p[1], p[2]); }; // y: top row 0
    bool line = at(100, 95) == glm::ivec3(0) && at(200, 95) == glm::ivec3(0);
    bool top = at(138, 5) != glm::ivec3(0) && at(138, 5) != at(138, 90), bottom = at(138, 100) != glm::ivec3(0) && at(138, 100) != at(138, 185);
    check(line && top && bottom, fmt("split picture: both views drawn (sky %d,%d,%d over ground %d,%d,%d on top), a black line between them", at(138, 5).x, at(138, 5).y, at(138, 5).z, at(138, 90).x, at(138, 90).y, at(138, 90).z));
    g.free_all();
    // the cost of a frame with 1, 2, 4 views at the legacy small viewport and the shipping game resolution:
    // every seat's rule step (step: the fixed 60 a second) + the draw + the read back + the HUD, the median of 31
    const int counts[3] = {1, 2, 4}, sizes[2][2] = {{276, 191}, {game_resolution.w, game_resolution.h}};
    double ms[2][3], cpu[2][3];
    int draws[3];
    for (int z = 0; z < 2; z++) {
      Target tz = target_create(sizes[z][0], sizes[z][1]);
      for (int k = 0; k < 3; k++) { // the endless world (the heaviest picture)
        json rec = tmpl;
        if (counts[k] > 1) rec["seats"] = {{"count", counts[k]}};
        Game e;
        play(e, rng, rec, true);
        run(e, 240); // its chunks made round the seats
        shoot(e, tz, sizes[z][0], sizes[z][1], px), glFinish();
        std::vector<double> each, own; // one frame at a time (glReadPixels waits for it); the medians, so a PC-wide stall is not counted
        for (int f = 0; f < 31; f++) {
          auto t0 = std::chrono::steady_clock::now();
          double c0 = thread_cpu_ms();
          step(e, 1.0f / 60);
          shoot(e, tz, sizes[z][0], sizes[z][1], px);
          own.push_back(thread_cpu_ms() - c0);
          each.push_back(std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count());
        }
        std::nth_element(each.begin(), each.begin() + 15, each.end()), std::nth_element(own.begin(), own.begin() + 15, own.end());
        ms[z][k] = each[15], cpu[z][k] = own[15];
        int tris;
        ps1_counts(draws[k], tris);
        e.free_all();
      }
    }
    for (int z = 0; z < 2; z++)
      printf("seats frame cost (%d x %d, endless world, rule step + draw + read back + HUD, median of 31): 1 view %.2f ms (%.2f cpu), 2 views %.2f ms (%.2f cpu), 4 views %.2f ms (%.2f cpu) (draw calls of the last view: %d, %d, %d)\n",
             sizes[z][0], sizes[z][1], ms[z][0], cpu[z][0], ms[z][1], cpu[z][1], ms[z][2], cpu[z][2], draws[0], draws[1], draws[2]);
    // judged on the thread's own CPU time (as the frame checks are), so other programs loading the PC cannot fail it; the wall time is printed
    check(cpu[1][1] < 1000.0 / 60 && cpu[1][2] < 1000.0 / 60, fmt("split views hold 60 fps at the default 640 x 480: 2 views %.2f ms cpu, 4 views %.2f ms cpu (under 16.7 ms); 276 x 191: %.2f, %.2f ms cpu",
                                                                cpu[1][1], cpu[1][2], cpu[0][1], cpu[0][2]));
  }
  { // shared: one camera keeps every seat in the picture; a seat past the leash is held to it
    Game g;
    play(g, rng, demo(tmpl, {{"count", 3}, {"view", "shared"}, {"leash", 6}}), true);
    Seats& S = *g.seats;
    run(g, 60 * 3);
    glm::mat4 vp = glm::perspective(glm::radians(50.0f), 276.0f / 191, 0.2f, 120.0f) * glm::inverse(camera(g));
    bool inside = true;
    std::vector<glm::vec3> at = {g.player.position, S.seat[1].player.position, S.seat[2].player.position};
    for (glm::vec3 p : at) {
      glm::vec4 c = vp * glm::vec4(p + glm::vec3(0, 1, 0), 1);
      inside = inside && c.w > 0 && fabsf(c.x / c.w) < 1 && fabsf(c.y / c.w) < 1;
    }
    S.seat[2].player.position = g.player.position + glm::vec3(30, 0, 0);
    run(g, 1);
    glm::vec3 mid = (g.player.position + S.seat[1].player.position) / 2.0f; // the other two
    check(!g.fp && inside && flat(S.seat[2].player.position, mid) < 6.5f, fmt("shared camera: all three seats in the one picture; a seat put 30 m off is held %.1f m from the others' middle (leash 6)", flat(S.seat[2].player.position, mid)));
    g.free_all();
  }
  { // hot seat: turns of 2 s; the seat waiting stands where it is; the auto-player plays seat 2's turn; then seat 1's again
    Game g;
    std::vector<std::string> said;
    play(g, rng, demo(tmpl, {{"count", 2}, {"view", "hotseat"}, {"turn", 2}}), true, &said);
    Seats& S = *g.seats;
    run(g, 60 * 2 + 2);
    bool passed = has(said, "turn:P2") && S.live == 1 && g.ai;
    glm::vec3 wait0 = S.seat[0].player.position, play1 = g.player.position;
    std::string line = Seats::note(g);
    run(g, 60);
    bool waited = glm::distance(wait0, S.seat[0].player.position) < 1e-4f, moved = flat(play1, g.player.position) > 1;
    run(g, 61);
    check(passed && waited && moved && S.live == 0 && has(said, "turn:P1") && line.find("Hot seat: P2's turn (auto-player)") != std::string::npos &&
              Ach::list(demo(tmpl, {{"view", "hotseat"}})).dump().find("seat_turns") != std::string::npos && Ach::list(demo(tmpl, json::object())).dump().find("seat_turns") == std::string::npos,
          fmt("hot seat: after 2 s P2's turn (the auto-player walks it %.1f m) while P1 waits where it stood; then P1's turn again; a hot seat game's list has 'Pass The Pad': %s", flat(play1, g.player.position), line.c_str()));
    g.free_all();
  }
  { // hot seat: the seat playing reaches the goal: its turn ends there (no level clear while another seat has the turn)
    Game g;
    std::vector<std::string> said;
    play(g, rng, demo(tmpl, {{"count", 2}, {"view", "hotseat"}, {"turn", 0.2}}), true, &said);
    Seats& S = *g.seats;
    run(g, 20); // P2's turn
    S.turn_s = 60;
    int f = 0;
    for (; f < 60 * 30 && !has(said, "seat_goal:P2"); f++) step(g, 1.0f / 60);
    check(has(said, "seat_goal:P2") && S.live == 0 && g.state == "play", fmt("hot seat: P2 (the auto-player) reaches the goal in %.1f s: told (seat_goal), the turn passes to P1, no level clear (%s)", f / 60.0f, g.state.c_str()));
    g.free_all();
  }
}

// --sim seats_pic <dir>: split2.png (two seats one over the other), split4.png (four in a 2 x 2 grid), shared.png (three
// seats, one camera), hotseat.png (P2's turn), all on the endless walking world.
int seats_pic(const json& tmpl, const std::string& dir) {
  GodotRng rng(7);
  Target t = target_create(276, 191);
  std::vector<uint8_t> px;
  for (auto [name, seats] : {std::pair{"split2.png", json{{"count", 2}}}, std::pair{"split4.png", json{{"count", 4}}}, std::pair{"shared.png", json{{"count", 3}, {"view", "shared"}, {"leash", 8}}},
                             std::pair{"hotseat.png", json{{"count", 2}, {"view", "hotseat"}, {"turn", 3}}}}) {
    json rec = tmpl;
    rec["seats"] = seats;
    Game g;
    play(g, rng, rec, true);
    run(g, 60 * 4);
    shoot(g, t, 276, 191, px);
    for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
    stbi_flip_vertically_on_write(1);
    stbi_write_png((dir + "/" + name).c_str(), 276, 191, 4, px.data(), 276 * 4);
    printf("%s/%s\n", dir.c_str(), name);
    g.free_all();
  }
  return 0;
}
