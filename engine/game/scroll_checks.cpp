// forced_scroll_stage's --sim checks (scroll.h): every part of the base with time injected (no real waiting), its three
// demo stages (an endless runner, a flappy side view, a top-down shoot-em-up with waves and bullet patterns) and the
// auto-player using each; --sim scroll_pic <dir> puts them on screen.
#include "scroll.h"
#include "achievements.h"
#include "combat.h"
#include "game.h"
#include "gdmath.h"
#include "ps1.h"
#include "sandbox.h"
#include "side.h"
#include "waves.h"
#include <SDL3/SDL_scancode.h>
#include <set>
#include <stb_image_write.h>
using nlohmann::json;
using namespace gd;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
void sim_achievements(Game& g, json& earned, const double& t);
void tv_frame(Game& g, const Target& target, std::vector<uint8_t>& px); // sim_box.cpp
glm::mat4 camera(const Game& g);                                        // main.cpp

constexpr float DT = 1.0f / 60;
static void run(Game& g, float s) { for (int i = 0, n = (int)lroundf(s * 60); i < n; i++) step(g, DT); }
static json with(json base, const json& more) { for (auto& [k, v] : more.items()) base[k] = v; return base; }
static json shell(const json& tmpl, const std::string& title) {
  return {{"title", title}, {"prompt", "scroll check " + title}, {"genre", "Walking sim"}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]}, {"start", {0, 0.1, 0}}, {"fp", false}, {"sky", "#6a8cc8"}};
}
// The three demo stages (the scratch records the checks and the pictures play).
static json runner(const json& tmpl, const json& more = json::object()) {
  json r = shell(tmpl, "SCROLL RUNNER");
  r["scroll"] = with({{"speed", 6}, {"lanes", {-2, 0, 2}}, {"segments", "runner"}}, more);
  return r;
}
static json flappy(const json& tmpl, const json& more = json::object()) {
  json r = shell(tmpl, "SCROLL FLAPPY");
  r["side"] = json::object();
  r["scroll"] = with({{"speed", 4}, {"flap", 6}, {"lift", 3}, {"ceiling", 9}, {"floor", "fail"}, {"segments", "gates"}}, more);
  return Side::fill(r);
}
static json shmup(const json& tmpl, const json& more = json::object()) {
  json r = shell(tmpl, "SCROLL SHMUP");
  r["top_down"] = json::object();
  r["items"] = {{{"p", {0, -0.25, -190}}, {"s", {30, 0.5, 400}}, {"c", "#4a5a6a"}}};
  r["combat"] = {{"health", 20}, {"hit", {{"damage", 5}, {"reach", 2.2}, {"every", 0.45}}}};
  r["guns"] = json::object();
  r["waves"] = {{"at", "scroll"}, {"start", {{"after", 0}}}, {"pause", 1}, {"cap", 6},
                {"list", {{{"spawn", json::array({json::array({"zombie", 2})})}, {"dist", 10}}, {{"spawn", json::array({json::array({"zombie", 3})})}, {"dist", 40}}, {{"spawn", json::array({json::array({"zombie", 3})})}, {"dist", 70}}}}};
  r["scroll"] = with({{"mode", "window"}, {"speed", 3}, {"face", true}, {"window", {4, 4, 6}},
                      {"patterns", {{{"kind", "zombie"}, {"shape", "fan"}, {"count", 3}, {"arc", 40}, {"every", 2}, {"speed", 6}}}}}, more);
  return r;
}
static void play(Game& g, GodotRng& rng, const json& rec, bool ai) {
  quiet(g, rng);
  g.ready();
  g.ai = ai;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, DT);
  if (!ai) g.menu_choose(0);
  for (int f = 0; f < 200 && g.state != "play"; f++) step(g, DT); // the auto-player picks NEW GAME itself
}
static int live(const Scroll& s) { int n = 0; for (auto& b : s.slots) n += b.seg >= 0; return n; }

void scroll_checks(const json& tmpl) {
  GodotRng rng(23);
  uint8_t keys[512] = {};
  {
    Game g;
    play(g, rng, shell(tmpl, "PLAIN"), false);
    json list = json::array({{{"id", "x"}}});
    check(!g.scroll && scroll_achievements(shell(tmpl, "PLAIN"), list) == list, "scroll: a record without \"scroll\" has no stage (old records unchanged) and no stage achievements");
    g.free_all();
  }
  { // push: the stage drives the body forward; A / D step lanes; segments come ahead and go behind as solid level boxes
    Game g;
    play(g, rng, runner(tmpl), false);
    g.keys = keys;
    Scroll& s = *g.scroll;
    run(g, 1.0f);
    float a1 = s.along(g.player.position);
    keys[SDL_SCANCODE_W] = 1; // walking along is the stage's: W does nothing
    run(g, 1.0f);
    keys[SDL_SCANCODE_W] = 0;
    float a2 = s.along(g.player.position);
    keys[SDL_SCANCODE_A] = 1, step(g, DT), keys[SDL_SCANCODE_A] = 0;
    run(g, 0.8f);
    float l = s.side_of(g.player.position);
    int solid = 0;
    for (int i = 0; i < (int)s.slots.size(); i++) solid += s.slots[i].seg >= 0 && s.slots[i].solid && g.level.solids[s.first + i].centre.y > -100;
    bool ahead = false;
    for (auto& b : s.slots) ahead |= b.seg >= 0 && b.a1 > s.s + 40;
    check(g.scroll && a1 > 4.5f && fabsf(a2 - a1 - 6.0f) < 0.4f && fabsf(l + 2) < 0.15f && s.lane == 0 && live(s) > 6 && solid > 4 && ahead,
          fmt("scroll runner: the stage drives the body (%.1f m in the first second, %.2f m in the next with W held: 6 m/s); A steps to the left lane (across %.2f); %d boxes laid ahead (%d solid level boxes, some 40 m on)",
              a1, a2 - a1, l, live(s), solid));
    run(g, 6.0f); // the first segments are behind now: gone
    bool culled = true;
    for (auto& b : s.slots) culled &= b.seg < 0 || b.a1 >= s.s - 14.01f;
    std::vector<std::string> said;
    g.happened = [&](const std::string& e, const std::string& w) { said.push_back(e + " " + w); };
    float before = s.s;
    int f0 = s.fails;
    for (int f = 0; f < 60 * 30 && s.fails == f0; f++) before = s.s, step(g, DT); // standing in one lane: a wall or a hurdle comes
    bool failed = std::find_if(said.begin(), said.end(), [](const std::string& x) { return x.rfind("failed", 0) == 0; }) != said.end();
    check(culled && s.fails == f0 + 1 && failed && s.s < before && fabsf(s.along(g.player.position)) < 0.2f,
          fmt("scroll runner: boxes 14 m behind are taken away; standing in a lane it fails (%d, %s) and without combat the run starts again (stage %.1f m, body at the start)", s.fails,
              said.empty() ? "" : said.back().c_str(), s.s));
    g.free_all();
  }
  { // the runner's auto-player: lanes round walls, jumps hurdles and gaps, never fails for a while; plan and achievements
    Game g;
    play(g, rng, runner(tmpl), true);
    json earned = json::array();
    double now = 0;
    sim_achievements(g, earned, now);
    std::set<std::string> plans;
    int jumps = 0;
    g.happened.add("count", [&](const std::string& e, const std::string&) { jumps += e == "failed" ? 100 : 0; });
    bool was_floor = true;
    for (int f = 0; f < 60 * 45; f++) {
      step(g, DT), now = f / 60.0;
      if (f % 20 == 0) plans.insert(g.plan());
      if (g.scroll->doing.find("jump the") != std::string::npos) plans.insert(g.scroll->doing);
      if (was_floor && !g.player.on_floor) jumps++;
      was_floor = g.player.on_floor;
    }
    bool lane_line = false, jump_line = false;
    for (auto& p : plans) lane_line |= p.find("lane") != std::string::npos, jump_line |= p.find("jump the") != std::string::npos;
    bool far_ = false;
    for (auto& e : earned) far_ |= e["id"] == "scroll_far";
    check(g.scroll->fails == 0 && g.scroll->s > 250 && g.scroll->passed >= 15 && jumps >= 2 && lane_line && jump_line && far_,
          fmt("scroll runner auto-player: 45 s, %.0f m, %d segments passed, %d fails, %d jumps; its plan names lanes and jumps (%d %d); earns Far Along (%d earned): %s", g.scroll->s, g.scroll->passed,
              g.scroll->fails, jumps % 100, (int)lane_line, (int)jump_line, (int)earned.size(), plans.empty() ? "" : plans.begin()->c_str()));
    g.free_all();
  }
  { // flappy: hovers until the first press; each press flaps (in the air too); falling or landing fails; the auto-player threads gates
    Game g;
    play(g, rng, flappy(tmpl), false);
    g.keys = keys;
    Scroll& s = *g.scroll;
    run(g, 1.0f);
    glm::vec3 hover = g.player.position;
    bool waited = s.waiting && s.s == 0 && fabsf(hover.y - 3.1f) < 0.01f;
    keys[SDL_SCANCODE_SPACE] = 1, step(g, DT);
    float vy = g.player.velocity.y;
    bool started = !s.waiting;
    run(g, 0.3f); // held: one flap only
    keys[SDL_SCANCODE_SPACE] = 0, step(g, DT);
    keys[SDL_SCANCODE_SPACE] = 1, step(g, DT), keys[SDL_SCANCODE_SPACE] = 0;
    float vy2 = g.player.velocity.y;
    for (int f = 0; f < 60 * 5 && s.fails == 0; f++) step(g, DT);
    check(waited && started && fabsf(vy - 6) < 0.5f && fabsf(vy2 - 6) < 0.5f && s.fails == 1 && s.waiting && g.side && !g.side->has_bounds,
          fmt("scroll flappy: hovers at the lift (%.2f m) until the first press; each press flaps up (%.1f, %.1f m/s, in the air too); left alone it fails (%d) and waits at the start again (%d %d %d)", hover.y, vy, vy2, s.fails, (int)waited, (int)s.waiting, (int)(g.side && !g.side->has_bounds)));
    g.free_all();
    Game h;
    play(h, rng, flappy(tmpl), true);
    std::set<std::string> plans;
    std::string why;
    h.happened.add("why", [&](const std::string& e, const std::string& w) { if (e == "failed") why += w + fmt(" at %.1f m (y %.1f); ", h.scroll->s, h.player.position.y); });
    for (int f = 0; f < 60 * 40; f++) {
      step(h, DT);
      if (f % 30 == 0) plans.insert(h.plan());
    }
    bool gap_line = false;
    for (auto& p : plans) gap_line |= p.find("to the gap") != std::string::npos;
    check(h.scroll->fails == 0 && h.scroll->passed >= 20 && gap_line, fmt("scroll flappy auto-player: 40 s, %d gates passed, %d fails; its plan flaps to each gap: %d %s", h.scroll->passed, h.scroll->fails, (int)gap_line, why.substr(0, 200).c_str()));
    h.free_all();
  }
  { // window: the camera rides the stage, its back edge pushes the body; waves wait for their distance and come from ahead;
    // the zombies fire their fan; the auto-player dodges and shoots, and loses less health than a player standing still
    Game g;
    play(g, rng, shmup(tmpl), false);
    Scroll& s = *g.scroll;
    run(g, 2.0f);
    glm::vec3 c0 = glm::vec3(camera(g)[3]);
    bool none_yet = g.waves->wave == 0;
    run(g, 2.0f);
    glm::vec3 c1 = glm::vec3(camera(g)[3]);
    float back = s.along(g.player.position) - s.s;
    for (int f = 0; f < 60 * 3 && g.waves->wave == 0; f++) step(g, DT);
    float first_ahead = -1;
    for (int f = 0; f < 60 * 3 && first_ahead < 0; f++) {
      step(g, DT);
      for (auto& w : g.waves->live) if (auto c = w.c.lock()) first_ahead = s.along(c->p) - s.s;
    }
    int fan = 0;
    for (int f = 0; f < 60 * 8 && fan == 0; f++) {
      step(g, DT);
      for (auto& b : g.arena->mobs.bolts) fan += b.fall == 0;
    }
    check(none_yet && fabsf((c0.z - c1.z) - 6.0f) < 0.3f && fabsf(back + 4) < 0.05f && g.waves->wave == 1 && s.s >= 10 && first_ahead > 14 && fan == 3,
          fmt("scroll window: the camera rides the stage (%.2f m in 2 s at 3 m/s), the window's back edge pushes a still body (%.2f m behind), wave 1 waits for 10 m (began at %.1f m) and comes %.1f m ahead; the zombies fire a 3-bullet fan (%d)",
              c0.z - c1.z, back, s.s, first_ahead, fan));
    for (int f = 0; f < 60 * 25; f++) step(g, DT);
    int still_lost = 20 - g.arena->life.hp + 20 * (int)g.arena->stats["deaths"].get<int>();
    g.free_all();
    Game h;
    GodotRng r2(23);
    play(h, r2, shmup(tmpl), true);
    std::set<std::string> plans;
    for (int f = 0; f < 60 * 32; f++) {
      step(h, DT);
      if (f % 20 == 0) plans.insert(h.plan());
    }
    int bot_lost = 20 - h.arena->life.hp + 20 * (int)h.arena->stats["deaths"].get<int>();
    bool dodge = false, shoot = false;
    for (auto& p : plans) dodge |= p.find("dodge") != std::string::npos, shoot |= p.find("shoot") != std::string::npos;
    check(bot_lost < still_lost && h.waves->cleared >= 1 && dodge && shoot && h.scroll->s > 90,
          fmt("scroll window auto-player: 32 s (%.0f m), %d waves cleared, it lost %d health against a still player's %d; its plan dodges and shoots (%d %d)", h.scroll->s, h.waves->cleared, bot_lost, still_lost,
              (int)dodge, (int)shoot));
    h.free_all();
  }
  { // the end of the stage is a win; the achievements a stage adds; a live rebuild keeps the stage
    Game g;
    play(g, rng, runner(tmpl, {{"length", 60}}), true);
    std::vector<std::string> said;
    g.happened = [&](const std::string& e, const std::string&) { said.push_back(e); };
    for (int f = 0; f < 60 * 15 && g.state == "play"; f++) step(g, DT);
    json ach = scroll_achievements(runner(tmpl, {{"length", 60}}), json::array());
    bool clear = std::find(said.begin(), said.end(), "stage_clear") != said.end() && std::find(said.begin(), said.end(), "win") != said.end();
    check(g.state == "win" && clear && g.hud.rfind("STAGE CLEAR", 0) == 0 && ach.size() == 3 && scroll_achievements(shmup(tmpl), json::array()).size() == 1,
          fmt("scroll: 60 m of stage ends in a win (%s, stage_clear and win told); a stage with segments and a length adds 3 achievements, a plain window stage 1", g.state.c_str()));
    g.free_all();
    Game a, b;
    play(a, rng, runner(tmpl), true);
    run(a, 8);
    json saved = a.save();
    play(b, rng, runner(tmpl), true);
    b.load(saved);
    check(fabsf(b.scroll->s - a.scroll->s) < 1e-3f && live(*b.scroll) == live(*a.scroll) && b.scroll->next == a.scroll->next,
          fmt("scroll: a live rebuild keeps the stage (%.1f m, %d boxes)", b.scroll->s, live(*b.scroll)));
    a.free_all(), b.free_all();
  }
}

// --sim scroll_pic <dir>: runner.png, flappy.png, shmup.png, each with the auto-player a few seconds in.
int scroll_pic(const json& tmpl, const std::string& dir) {
  GodotRng rng(5);
  Target t = target_create(276, 191);
  std::vector<uint8_t> px(276 * 191 * 4);
  auto shoot = [&](const json& rec, float secs, const std::string& name) {
    Game g;
    play(g, rng, rec, true);
    run(g, secs);
    tv_frame(g, t, px);
    for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
    stbi_flip_vertically_on_write(1);
    stbi_write_png((dir + "/" + name).c_str(), 276, 191, 4, px.data(), 276 * 4);
    printf("%s/%s: %.0f m, %d passed, %d fails: %s\n", dir.c_str(), name.c_str(), g.scroll->s, g.scroll->passed, g.scroll->fails, g.plan().c_str());
    g.free_all();
  };
  shoot(runner(tmpl), 6, "runner.png");
  shoot(flappy(tmpl), 6, "flappy.png");
  shoot(shmup(tmpl), 9, "shmup.png");
  return 0;
}
