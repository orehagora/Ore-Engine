// --sim checks for the aim_power_shot base (shot.h): each thing in its "includes", time injected.
#include "shot.h"
#include "achievements.h"
#include "game.h"
#include "physics.h"
#include "ui_kit.h"
#include <SDL3/SDL_scancode.h>
#include <filesystem>
#include <set>
using nlohmann::json;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
void sim_achievements(Game& g, json& earned, const double& t);

static json demo(json phys, json shot = json::object()) { // a fixed level: a 60 m floor, third person, facing +z, "physics" and "shot"
  return {{"title", "SHOT CHECK"}, {"prompt", "shot check"}, {"genre", "Walking sim"}, {"fp", false}, {"mover", {{"speed", 4}, {"accel", 30}, {"gravity", 22}, {"jump", 1}}},
          {"cam", {{"offset", {0, 4, 6.5}}}}, {"start", {0, 0.1, 0}}, {"items", {{{"p", {0, -0.25, 0}}, {"s", {60, 0.5, 60}}, {"c", "#556655"}}}}, {"physics", phys}, {"shot", shot}};
}
static void start(Game& g, GodotRng& rng, const json& rec, bool ai) {
  quiet(g, rng);
  g.ready();
  g.ai = ai;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 600 && g.state == "loading"; f++) step(g, 1.0f / 60);
  if (!ai) g.menu_choose(0);
  else
    for (int f = 0; f < 400 && g.state != "play"; f++) step(g, 1.0f / 60);
}
static json ball_at(json at) { return {{"id", "ball"}, {"kind", "ball"}, {"at", at}, {"model", false}}; }

void shot_checks() {
  GodotRng rng(17);
  { // the arc maths: the speed Shot::solve gives lands the straight arc on the target
    float v = 0, v2 = 0;
    bool ok = Shot::solve(12, 1.5f, 15, 40, v);
    float c = cosf(glm::radians(40.0f)), s = sinf(glm::radians(40.0f)), t = 12 / (v * c);
    glm::vec3 p = Shot::at({0, 0, 0}, {0, v * s, v * c}, 15, t);
    check(ok && fabsf(p.y - 1.5f) < 0.01f && fabsf(p.z - 12) < 0.01f && !Shot::solve(12, 20, 15, 40, v2),
          fmt("shot: solve gives %.2f m/s for 12 m, 1.5 m up at 40 degrees; the arc ends %.2f up, %.2f out (target 1.5, 12); a target above the angle has no speed", v, p.y, p.z));
  }
  { // the human: hold the shot key, the gauge rises and falls, let go: the strike leaves at the gauge's speed along the heading and loft
    Game g;
    json rec = demo({{"relative", true}, {"bodies", {ball_at({0, 0.3, 1.2})}}}, {{"loft", {30, 45}}});
    start(g, rng, rec, false);
    uint8_t keys[512] = {};
    g.keys = keys;
    check(g.shot && g.phys, "shot: a record with \"shot\" and \"physics\" gets the shot base");
    int z = g.key("shot");
    keys[z] = 1;
    for (int f = 0; f < 30; f++) step(g, 1.0f / 60);
    float mid = g.shot->power, hi = mid;
    for (int f = 0; f < 60; f++) step(g, 1.0f / 60), hi = std::max(hi, g.shot->power);
    float back = g.shot->power;
    check(mid > 0.35f && mid < 0.55f && hi >= 0.99f && back < 0.99f && g.shot->charging, fmt("shot: held 0.5 s the gauge reads %.2f, it tops out at %.2f and runs back down (%.2f at 1.5 s)", mid, hi, back));
    float p = g.shot->power, want = g.shot->speed(p);
    keys[z] = 0;
    step(g, 1.0f / 60);
    const PBody& b = g.phys->bodies[0];
    float hz = glm::length(glm::vec2(b.v.x, b.v.z)), exp_h = want * cosf(glm::radians(30.0f)), exp_u = want * sinf(glm::radians(30.0f));
    check(g.shot->shots == 1 && b.v.z > 0 && fabsf(hz - exp_h) < exp_h * 0.04f && fabsf(b.v.y - exp_u) < 0.5f + exp_u * 0.1f,
          fmt("shot: let go at %.2f: the ball leaves at %.1f m/s over %.1f up (wanted %.1f over %.1f), straight ahead", p, hz, b.v.y, exp_h, exp_u));
    keys[g.key("loft")] = 1;
    step(g, 1.0f / 60);
    keys[g.key("loft")] = 0;
    check(g.shot->loft() == 45, "shot: the loft key cycles the angle to the next one");
    // the preview is the arc it takes: half a second on, the ball is where Shot::at says
    Game h;
    start(h, rng, rec, false);
    glm::vec3 from = h.phys->bodies[0].p;
    h.shot->fire(h, 0, {0, 0, 1}, 40, 14);
    glm::vec3 v0 = h.phys->bodies[0].v;
    for (int f = 0; f < 30; f++) step(h, 1.0f / 60);
    glm::vec3 want_p = Shot::at(from, v0, h.phys->gravity, 0.5f), got = h.phys->bodies[0].p;
    check(glm::distance(want_p, got) < 0.4f && fabsf(glm::length(v0) - 14) < 0.3f,
          fmt("shot: the strike sends it at %.2f m/s (asked 14); half a second on it is %.2f m from the previewed arc", glm::length(v0), glm::distance(want_p, got)));
    g.free_all(), h.free_all();
  }
  { // the gauge draws (a bar on the picture)
    Game g;
    start(g, rng, demo({{"relative", true}, {"bodies", {ball_at({0, 0.3, 1.2})}}}), false);
    g.shot->charging = true, g.shot->power = 0.7f;
    int w = 320, h = 180;
    std::vector<uint8_t> px(w * h * 4, 0);
    UiCanvas cv{g, px.data(), w, h, glm::vec2(-1)};
    g.shot->hud(g, cv);
    long lit = 0;
    for (size_t i = 3; i < px.size(); i += 4) lit += px[i] != 0;
    check(lit > 100, fmt("shot: the power gauge draws %ld pixels at 0.7", lit));
    g.free_all();
  }
  { // the auto-player walks to the ball, solves the arc to the goal, strikes it and earns the achievement; its plan says so
    Game g;
    start(g, rng, demo({{"relative", true}, {"bodies", {ball_at({1, 0.3, -3})}}, {"goals", {{{"body", "ball"}, {"at", {0, 1, -15}}, {"size", {4, 2.5, 1.5}}}}}}), true);
    json earned = json::array();
    double t = 0;
    sim_achievements(g, earned, t);
    std::set<std::string> plans;
    int f = 0;
    for (; f < 90 * 60 && g.phys->scored == 0; f++, t += 1.0 / 60) step(g, 1.0f / 60), plans.insert(g.plan());
    for (int k = 0; k < 60; k++) step(g, 1.0f / 60);
    std::string said;
    for (auto& s : plans)
      if (s.find("aim ") != std::string::npos) said = s;
    check(g.phys->scored >= 1 && g.shot->shots >= 1 && g.ach->earned.contains("shot_home") && g.ach->earned.contains("first_shot") && !said.empty(),
          fmt("shot: the auto-player scores after %.1f s and %d shot(s), earns Dead Eye and Tee Off; its plan: \"%s\"", f / 60.0f, g.shot->shots, said.c_str()));
    g.free_all();
    std::filesystem::remove(user_file("achievements.json"));
  }
  { // a goal out of one shot's range: it shoots as far as it can and goes on from where the ball stops
    Game g;
    json wide = demo({{"relative", true}, {"bodies", {ball_at({1, 0.3, -3})}}, {"goals", {{{"body", "ball"}, {"at", {0, 1.5, -27}}, {"size", {6, 3, 2}}}}}}, {{"power", {{"max", 14}}}});
    wide["items"][0]["p"] = {0, -0.25, -40}, wide["items"][0]["s"] = {60, 0.5, 120}; // a floor the ball cannot roll off
    start(g, rng, wide, true);
    int f = 0;
    for (; f < 240 * 60 && g.phys->scored == 0; f++) step(g, 1.0f / 60);
    check(g.phys->scored >= 1 && g.shot->shots >= 1, fmt("shot: a goal 24 m out, past a 14 m/s club's 13 m, is still scored: %d shots (%.0f s)", g.shot->shots, f / 60.0f));
    g.free_all();
  }
}
