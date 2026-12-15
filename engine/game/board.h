#pragma once
// Base board_trick_sports: a rider on a board (a ride kind of the vehicle mover, vehicle.h: "kind": "board" in game/vehicles.json,
// so slopes, ollies, landings and the chase camera are the mover's) with ramps, tricks, rail grinds, balance and a combo
// score. Switched on by a record's "board" object next to "vehicles" holding a board kind (absent: Game::board stays null
// and nothing changes). Walking sim only (the vehicle mover is not in the block sandbox); flat ground at the board's start height.
//   "board": {"kind": "board",                         the ride kind that is a board
//     "ramps": [{"at": [x, z], "size": [width, length], "yaw": 0, "height": 1.5}],   a wedge rising along forward_at(yaw); absolute coordinates
//     "rails": [{"from": [x, z], "to": [x, z], "height": 0.6}],
//     "spin_rate": 540, "flip_time": 0.45, "min_air": 0.2, "window": 2.0,            deg/s, s a flip takes, air a trick needs, s a combo stays open
//     "points": {"flip": 150, "spin": 100, "grind": 100, "grind_s": 80},             per flip, per half turn, a grind's start, per second on a rail
//     "balance": {"drift": 0.9, "unstable": 1.2, "control": 3.0}}                    the rail's lean: pushed by drift and itself, held by A and D
// Human: Space ollies (the mover's), Space again in the air flips (key table "trick"), A and D in the air spin, a clean
// landing needs the spin within a bit of a half turn and the flip done; a landing on a rail (low, descending, along it)
// starts a grind: A and D hold the lean in the middle or the rider falls. Tricks in a row (each within `window` seconds
// of the last landing) are a combo: the sum times the number of tricks, banked when the window closes; a bail loses it
// and stuns for a second. Auto-player: rides the course (each ramp, each rail, again), ollies onto rails, flips and
// spins in the air by the air time it has, balances. Events: trick (name), grind, combo (multiplier), bail, landed_trick.
// Achievement kinds "/ev/trick", "/ev/grind", "/ev/combo".
#include <glm/glm.hpp>
#include <memory>
#include <nlohmann/json.hpp>
#include <string>
#include <vector>

struct Game;
struct UiCanvas;
struct Ride;

struct Board {
  struct Ramp { glm::vec2 at{0}, size{4, 6}; float yaw = 0, height = 1.5f; };
  struct Rail { glm::vec3 a{0}, b{0}; float h = 0.6f; };
  nlohmann::json spec;
  std::string kind = "board";
  std::vector<Ramp> ramps;
  std::vector<Rail> rails;
  float base = 0;                                   // the ground the course stands on
  // the run
  bool air = false, flipped = false, spin_hold = false;
  double air_t = 0, flip_t = -1, window = 0, stun = 0, grind_t = 0;
  float spin = 0, spin_to = 0, yaw0 = 0, cam0 = 0, bal = 0; // spin: radians turned in this air; spin_to: the auto-player's target; bal: -1..1
  int grind = -1, grind_dir = 1, tricks = 0, bails = 0, grinds = 0, best = 0, score = 0, stage = 0, next = 0, flips = 0;
  float grind_s = 0, grind_v = 0, feat_t = 0;
  glm::vec3 tgt{0}, ent{0}, fdir{0, 0, -1}; // the auto-player: where it rides, the rail's near end, the feature's heading
  bool rail_feat = false;
  int halves = 0;
  bool t_was = false, jumped = false;
  std::vector<std::pair<std::string, int>> chain;   // the combo so far: trick, points
  std::vector<std::pair<std::string, int>> in_air;  // done in this air, counted when it lands clean
  std::string said, goal_line, doing;
  double said_t = 0;

  static std::shared_ptr<Board> make(const nlohmann::json& rec); // null without "board" and "vehicles"
  float num(const char* group, const char* k, float fb) const;
  void setup(Game& g);                              // after the vehicles: the ground the course stands on
  float floor(float x, float z, float y, float h) const; // the ramps' surface over the ground height h (the mover's env.ground asks)
  void tick(Game& g, float dt);                     // after the mover's step
  glm::vec3 aim(Game& g);                           // the auto-player riding: where to ride (INF: not riding a board)
  void render(const Game& g) const;                 // ramps and rails
  void hud(const Game& g, UiCanvas& cv) const;
  // pure helpers (checked on their own)
  static bool clean(float spin, float tol = 0.8f);  // within tol radians of a half turn: a landing that keeps its footing
  static float lean(float bal, float t, float phase, float steer, float drift, float unstable, float control); // d(balance)/dt
  static nlohmann::json achievements(const nlohmann::json& rec, nlohmann::json list);

private:
  void _land(Game& g, Ride& r, bool onto_rail);
  void _bank(Game& g);
  void _bail(Game& g, Ride& r, const std::string& why);
  void _add(Game& g, const std::string& name, int pts);
  void _grind(Game& g, Ride& r, float dt);
  bool _rail_under(const Ride& r, int& which, float& s) const;
};

void board_checks(); // --sim checks (at the end; board_checks.cpp)
