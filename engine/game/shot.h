#pragma once
// Base aim_power_shot: a shot aimed with a heading and a loft angle and struck with a power gauge, with the arc drawn
// before it is played (golf swing, slingshot, artillery). The ball is the physics base's (physics.h): a shot is
// Physics::strike on a body, not a second ball model. Switched on by a record's "shot" object, on top of "physics"
// (absent: Game::shot stays null and nothing changes):
//   "shot": {"reach": 2.2, "mass": 8,                 the club: how near the player must stand to the ball; kg
//            "power": {"min": 4, "max": 24, "rate": 0.9},     speed m/s at 0 and at 1; gauge runs 0..1..0 at rate per second
//            "loft": [25, 40, 55],                    elevation angles (degrees) to cycle through; the first at the start
//            "body": "",                              the body to play (empty: the nearest ball in reach)
//            "preview": 22}                           dots of the arc drawn (0: none)
// Human: hold the shot key (End, key table "shot") near the ball: the gauge rises and falls; let go to strike it along
// the way the body faces; the loft key (Keypad 6) cycles the angle. The arc preview (no bounces) shows where it lands.
// Auto-player: walks to the ball, solves the arc to the first physics goal (angle from the loft list, the speed that
// lands it there), strikes it, says so in its plan, and walks to the ball again when it falls short. Events: shot.
// Achievement kind "/ev/scored" (a shot into a goal) and "/ev/shot" (a first shot). Worlds: either (the walking sim's
// auto-player plays it; the block sandbox's own auto-player ignores bodies, so only a human shoots there).
#include <glm/glm.hpp>
#include <memory>
#include <nlohmann/json.hpp>
#include <string>
#include <vector>

struct Game;
struct UiCanvas;

struct Shot {
  nlohmann::json spec;
  float power = 0, dir = 1;           // the gauge 0..1 and the way it moves
  int loft_i = 0, shots = 0;          // the angle in use, shots played
  bool charging = false, p_was = false;
  double cool = 0;
  glm::vec3 aim{0, 0, 1};             // the heading of the last or the next shot
  std::string goal_line, doing;       // the auto-player's goal and what it does now ("" none)

  static std::shared_ptr<Shot> make(const nlohmann::json& rec); // null without "shot"
  float num(const char* group, const char* k, float fb) const;
  float speed(float p) const;                                      // m/s for a gauge reading
  std::vector<float> lofts() const;
  float loft() const { auto l = lofts(); return l[loft_i % l.size()]; }
  // The straight arc: where a body struck from `from` at `v` is after t seconds under gravity (no bounce, no drag).
  static glm::vec3 at(glm::vec3 from, glm::vec3 v, float gravity, float t) { return from + v * t + glm::vec3(0, -0.5f * gravity * t * t, 0); }
  // The speed that lands an arc at angle `deg` on a target `len` away flat and `dy` higher; false: it cannot (target above the angle).
  static bool solve(float len, float dy, float gravity, float deg, float& speed);
  int ball(const Game& g) const;                                   // the body in reach (-1 none)
  bool fire(Game& g, int body, glm::vec3 heading, float deg, float speed); // the strike
  void tick(Game& g, float dt);                                    // the human's keys, the clock
  glm::vec3 bot(Game& g, glm::vec3 want);                          // the auto-player (a walking direction)
  void render(const Game& g) const;                                // the arc preview
  void hud(const Game& g, UiCanvas& cv) const;                     // the gauge and the angle
  static nlohmann::json achievements(const nlohmann::json& rec, nlohmann::json list);
};

void shot_checks();                                                // --sim checks (at the end; shot.cpp)
