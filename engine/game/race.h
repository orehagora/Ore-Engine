#pragma once
// Base race_manager_ai (library/genres.json "bases"): a race on a loop of checkpoints. A walking sim record's "race"
// (numbers and names in game/race.json "defaults", the record's keys win) puts the player's vehicle (the vehicle
// mover's, vehicle.h) on a starting grid with rival rides, counts down, counts laps only through every checkpoint in
// order (backwards over one takes it away again), keeps the places, warns WRONG WAY, and ends with the results.
// Rivals are rides driven by the racing driver below: it fills a RideIn (so it can drive any ground kind), follows
// the line of checkpoints in its own lane, slows for bends, and is rubber-banded by its gap to the player; one lost
// off the line or stuck is put back on it. The auto-player races through the same line (Race::bot gives the vehicle
// mover's driver its way). A record without "race" has none (Game::race null): nothing changes for old games.
// Roads, junctions and traffic are road_network_traffic's: a track here is only its checkpoints.
#include "vehicle.h"
#include <memory>
#include <nlohmann/json.hpp>
#include <string>
#include <vector>

struct Game;
struct UiCanvas;

struct Racer {
  std::string name;
  bool player = false;
  int passed = 0;          // checkpoints crossed in order (the first crossing of the start line is 1)
  glm::vec3 last{0};       // where it was a step ago (the line tests run from here to now)
  bool done = false, wrong = false;
  float m = 0, time = 0, best = 0, lap_start = 0, wrong_t = 0, lost_t = 0, lane = 0, skill = 1, band = 1;
  int resets = 0, place = 0; // m: how far it had come at the last step (Race::meters)
};

struct Race {
  nlohmann::json spec;
  std::vector<glm::vec3> pts, dir; // the checkpoints in order (pts[0] the start and finish line) and the way across each
  std::vector<float> s;            // the distance round the loop to each checkpoint
  float len = 0, width = 12;
  int laps = 3;
  std::vector<Ride> cars;     // the rivals' rides
  std::vector<Racer> racers;  // [0] the player, then one per rival
  int car = -1;               // the player's ride in Game::rides
  std::string phase = "off";  // grid (the count-down), race, done (the player finished: the results), off
  float clock = 0, count = 0, end_t = 0;
  bool armed = false;
  const Model *marker = nullptr, *flag = nullptr;
  std::vector<glm::mat4> marks, flags; // drawn each frame (made in setup)

  static std::shared_ptr<Race> make(const nlohmann::json& rec, std::shared_ptr<Rides>& rides); // prepare (off the render thread); null without "race"
  void track(glm::vec3 start);         // the checkpoints from "track" or "oval"
  void setup(Game& g);                 // the grid, the player in its vehicle, the count-down
  void tick(Game& g, float dt);        // every rules step after the vehicles moved
  glm::vec3 bot(Game& g, glm::vec3 want) const; // the auto-player's way while it races
  void plan(const Game& g, std::string& goal, std::string& how) const;
  void draw(const Game& g) const;      // the rivals and the checkpoint markers
  void hud(const Game& g, UiCanvas& cv) const; // place, lap, time, count-down, WRONG WAY, results
  nlohmann::json save() const;
  void load(Game& g, const nlohmann::json& j);

  // the track's sums (also for the checks)
  float meters(const Racer& r, glm::vec3 p) const;     // how far it has come since the start line (negative on the grid)
  glm::vec3 point_at(float m, float lane) const;       // the line's point m round the loop, lane -1 left .. 1 right of the middle
  glm::vec3 way_at(float m) const;                     // the line's direction there
  int cross(const Racer& r, glm::vec3 a, glm::vec3 b, float* frac = nullptr) const; // +1 over its next checkpoint forwards, -1 back over its last, 0 neither
  glm::vec3 aim(const Racer& r, glm::vec3 p, float look) const; // where a driver heads: look m along its lane, or back to the line when off it
  RideIn drive(const Racer& r, const Ride& v, float top) const; // the racing driver: one step's input for a ride
  Ride* ride_of(Game& g, int i);
  int lap(const Racer& r) const { return r.passed > 0 ? std::min(laps, (r.passed - 1) / (int)pts.size() + 1) : 1; }
};

void race_checks(const nlohmann::json& tmpl);                       // --sim checks
int race_pic(const nlohmann::json& tmpl, const std::string& dir);   // --sim race_pic <dir>
