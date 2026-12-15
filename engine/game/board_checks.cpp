// --sim checks for the board_trick_sports base (board.h): each thing in its "includes", time injected.
#include "board.h"
#include "achievements.h"
#include "game.h"
#include "ui_kit.h"
#include "vehicle.h"
#include <SDL3/SDL_scancode.h>
#include <filesystem>
#include <map>
#include <set>
using nlohmann::json;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
void sim_achievements(Game& g, json& earned, const double& t);

static const float DT = 1.0f / 60;
// a fixed level (a 40 x 100 m floor), a board at the start, a ramp 12 m ahead (2 m high over 6 m) and a rail beyond it
static json demo(bool ramp = true, bool rail = true) {
  json b = {{"kind", "board"}, {"ramps", json::array()}, {"rails", json::array()}};
  if (ramp) b["ramps"].push_back({{"at", {0, -14}}, {"size", {4, 6}}, {"yaw", 0}, {"height", 2.0}});
  if (rail) b["rails"].push_back({{"from", {0, -34}}, {"to", {0, -46}}, {"height", 0.6}});
  return {{"title", "BOARD CHECK"}, {"prompt", "board check"}, {"genre", "Walking sim"}, {"fp", false}, {"mover", {{"speed", 4}, {"accel", 30}, {"gravity", 22}, {"jump", 1}}},
          {"cam", {{"offset", {0, 4, 6.5}}}}, {"start", {0, 0.1, 2}}, {"items", {{{"p", {0, -0.25, -40}}, {"s", {40, 0.5, 100}}, {"c", "#668866"}}}},
          {"vehicles", {{{"kind", "board"}, {"at", {0, 0}}}}}, {"board", b}};
}
static std::map<std::string, int> seen;
static void start(Game& g, GodotRng& rng, const json& rec, bool ai) {
  quiet(g, rng);
  g.ready();
  g.ai = ai;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 600 && g.state == "loading"; f++) step(g, DT);
  if (!ai) g.menu_choose(0);
  else
    for (int f = 0; f < 400 && g.state != "play"; f++) step(g, DT);
  seen.clear();
  g.happened = [](const std::string& e, const std::string&) { seen[e]++; };
}
// a human on the board, W held to the ramp's foot: the keys array is the caller's
static void mount(Game& g, uint8_t* keys) {
  g.keys = keys;
  g.rides->enter(g, 0);
  keys[SDL_SCANCODE_W] = 1;
}
static bool in_air(Game& g) { return g.board->air; }
static void ride_until_air(Game& g, int cap = 600) {
  for (int f = 0; f < cap && !in_air(g); f++) step(g, DT);
}

void board_checks() {
  GodotRng rng(29);
  { // the pure parts
    check(Board::clean(0) && Board::clean(3.14159f) && Board::clean(6.4f) && !Board::clean(1.57f) && !Board::clean(4.7f), "board: a landing is clean within 0.8 rad of a half turn (0, 180, 360 yes; 90 and 270 no)");
    float a = 0.02f, b = 0.02f;
    int fell = -1;
    for (int i = 0; i < 600; i++) {
      a += Board::lean(a, i / 60.0f, 1, 0, 0.9f, 1.2f, 3.0f) / 60;
      b += Board::lean(b, i / 60.0f, 1, -std::clamp(b * 6, -1.0f, 1.0f), 0.9f, 1.2f, 3.0f) / 60;
      if (fell < 0 && fabsf(a) >= 1) fell = i;
    }
    check(fell > 0 && fell < 300 && fabsf(b) < 0.6f, fmt("board: left alone the lean passes the rail's edge after %.1f s; held against it (A and D) it stays within %.2f", fell / 60.0f, fabsf(b)));
  }
  {
    Game g;
    start(g, rng, demo(), false);
    Board& B = *g.board;
    float h = B.floor(0, -14, 1e9f, 0), foot = B.floor(0, -11.05f, 1e9f, 0), side = B.floor(2.5f, -14, 1e9f, 0), tall = B.floor(0, -16.5f, 0.3f, 0);
    check(fabsf(h - (B.base + 1.0f)) < 0.01f && foot < B.base + 0.05f && fabsf(side) < 0.01f && fabsf(tall) < 0.01f,
          fmt("board: the ramp is %.2f m high in the middle, %.2f at its foot; nothing beside it (%.2f); a rise above the rider's height is a wall, not floor (%.2f)", h, foot, side, tall));
    g.free_all();
  }
  { // a human takes the ramp: it follows the rise, leaves the lip airborne, flips and spins in the air, lands clean, and the combo banks
    Game g;
    start(g, rng, demo(true, false), false);
    uint8_t keys[512] = {};
    mount(g, keys);
    Ride& r = g.rides->list[0];
    float top = 0;
    for (int f = 0; f < 600 && !in_air(g); f++) step(g, DT), top = std::max(top, r.pos.y);
    float lip = r.pos.y;
    check(in_air(g) && top > g.board->base + 1.8f && g.rides->riding == 0, fmt("board: up the ramp the board climbs to %.2f m and leaves the lip airborne (%.2f m, %.1f m/s)", top, lip, glm::length(glm::vec2(r.vel.x, r.vel.z))));
    keys[g.key("trick")] = 1; // the flip
    for (int f = 0; f < 3; f++) step(g, DT);
    keys[g.key("trick")] = 0;
    keys[SDL_SCANCODE_D] = 1; // a half turn: 0.33 s at 540 deg/s
    for (int f = 0; f < 20; f++) step(g, DT);
    keys[SDL_SCANCODE_D] = 0;
    float turned = g.board->spin;
    for (int f = 0; f < 240 && g.board->air; f++) step(g, DT);
    keys[SDL_SCANCODE_W] = 0;
    check(!g.board->air && g.board->bails == 0 && g.board->chain.size() == 2 && seen["trick"] == 2, fmt("board: landed clean after a flip and %.0f degrees of spin: %zu tricks in the combo (trick events %d, bails %d)", turned * 57.3f, g.board->chain.size(), seen["trick"], g.board->bails));
    for (int f = 0; f < 240 && seen["combo"] == 0; f++) step(g, DT);
    check(seen["combo"] == 1 && g.board->score == (150 + 100) * 2, fmt("board: the window closes and the combo banks (150 + 100) x 2 = 500: score %d", g.board->score));
    g.free_all();
  }
  { // a bad landing: a quarter turn and out, the combo is lost and the rider is stunned
    Game g;
    start(g, rng, demo(true, false), false);
    uint8_t keys[512] = {};
    mount(g, keys);
    ride_until_air(g);
    keys[g.key("trick")] = 1;
    for (int f = 0; f < 3; f++) step(g, DT);
    keys[g.key("trick")] = 0;
    keys[SDL_SCANCODE_D] = 1;
    for (int f = 0; f < 10; f++) step(g, DT);
    keys[SDL_SCANCODE_D] = 0;
    for (int f = 0; f < 240 && g.board->air; f++) step(g, DT);
    check(g.board->bails == 1 && seen["bail"] == 1 && g.board->chain.empty() && g.board->stun > 0 && g.board->score == 0, fmt("board: a quarter turn at the landing is a bail (bails %d, stun %.1f s), the combo is gone (score %d)", g.board->bails, g.board->stun, g.board->score));
    g.free_all();
  }
  { // the rail: the auto-player rides the course (ramp, then rail), tricks off the ramp, ollies onto the rail, holds the balance, banks a combo
    Game g;
    start(g, rng, demo(), true);
    json earned = json::array();
    double t = 0;
    sim_achievements(g, earned, t);
    std::set<std::string> plans;
    int f = 0;
    for (; f < 120 * 60 && !(seen["grind"] >= 1 && seen["combo"] >= 1 && seen["trick"] >= 3); f++, t += DT) {
      step(g, DT);
      if (f % 30 == 0) plans.insert(g.plan());
    }
    for (int k = 0; k < 60; k++) step(g, DT); // the achievement tally runs on the next step
    std::string said;
    for (auto& p : plans)
      if (p.find("flip") != std::string::npos || p.find("ride the course") != std::string::npos) said = p;
    check(seen["grind"] >= 1 && seen["trick"] >= 3 && seen["combo"] >= 1 && g.board->score > 0, fmt("board: the auto-player in %.0f s: %d tricks, %d grinds, %d combos, %d bails, score %d; plan \"%s\"", f / 60.0f, seen["trick"], seen["grind"], seen["combo"], g.board->bails, g.board->score, said.c_str()));
    check(g.ach->earned.contains("first_trick") && g.ach->earned.contains("first_grind") && g.ach->earned.contains("combo_two"), "board: the auto-player earns First Trick, Grinder and Combo");
    g.free_all();
    std::filesystem::remove(user_file("achievements.json"));
  }
  { // the score and the balance bar draw
    Game g;
    start(g, rng, demo(), false);
    uint8_t keys[512] = {};
    mount(g, keys);
    g.board->score = 1200, g.board->grind = 0, g.board->bal = 0.4f;
    int w = 320, h = 180;
    std::vector<uint8_t> px(w * h * 4, 0);
    UiCanvas cv{g, px.data(), w, h, glm::vec2(-1)};
    g.board->hud(g, cv);
    long lit = 0;
    for (size_t i = 3; i < px.size(); i += 4) lit += px[i] != 0;
    check(lit > 200, fmt("board: the score and the balance bar draw %ld pixels", lit));
    g.free_all();
  }
}
