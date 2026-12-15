#pragma once
// Level sections: a stretch of a fixed level that hands the player to another body or mover and takes them back
// (vehicle_sections). Walking it into a section's start ("at", radius "r") swaps what the player controls; health,
// wallet, flags and achievements stay (the same Game); the hero comes back at "exit". Done once (flag "section:<id>").
// A record's "sections" (also from its "level_file"); absent: Game::sect stays null and nothing changes.
//   {"id", "kind": "race" | "ship" | "helper", "called": "BOARD RACE", "at": [x, y, z], "r": 2.5, "exit": [x, y, z],
//    "reward": {"money": 20 | [30, 15, 5] (by finish place)}}
//   race:   "race": a race_manager_ai spec (race.h: "kind" a ride in "vehicles", "track", "laps", "rivals"): the
//           player and AI riders on that ride; the finish place ends it (event section_place <n>)
//   ship:   "ride": a flying kind in "vehicles" (flight.h); "rings": its stretch (flight.h rings, flown in order, again
//           while targets stand); "targets": [{"at": [x, y, z], "hp": 1}] shot by the craft's nose cannon, which fires
//           by itself at whatever is in its cone ("gun": {"cone": 14, "range": 45, "every": 0.3, "damage": 1});
//           "boss": a "bosses" kind: that creature is a target too (its weak point and phases are boss.h's)
//   helper: "body": a glb at "scale", "height" m tall to the mover (fits under what stops the hero); "helpers": squad
//           allies entries (squad.h) that join for the stretch; "plates": [{"at", "r", "sets": flag}] on while a helper
//           stands on them (the squad's hold order on a plate sends them onto it); the level's own switches and doors
//           (pieces.h) do the rest; "route": [{"at": [x, y, z], "hold": true}] the auto-player's way (data, editable)
// The auto-player walks to each section not done (in order) before the goal, then plays it (race: the race driver;
// ship: the flight bot through the rings; helper: the route). Events section_start, section_done <id>,
// section_place <n>, section_target <id>; achievement kind /ev/section_done/<id> per section.
#include "actor.h"
#include <glm/glm.hpp>
#include <memory>
#include <nlohmann/json.hpp>
#include <set>
#include <string>
#include <vector>

struct Game;
struct Rides;
struct Race;
struct Model;

struct Sections {
  nlohmann::json list;
  std::vector<std::shared_ptr<Race>> races; // per section (null unless a race), made in prepare
  std::vector<Actor> bodies;                 // per section: the helper's body (empty model unless a helper)
  std::vector<std::vector<int>> hp;          // per section: its targets' health now
  const Model *target_model = nullptr, *plate_model = nullptr;
  std::set<std::string> done;
  int active = -1, step = 0, loops = 0;      // step: the route point (helper); loops: times round the rings (ship)
  glm::vec3 hero_at{0};
  float hero_yaw = 0, fire_t = 0;
  Actor hero;                                // the hero's body while a helper body is played
  nlohmann::json own_rings;                  // the record's own "rings", given back after a ship section
  std::string doing, last_order;

  static std::shared_ptr<Sections> make(const nlohmann::json& rec, std::shared_ptr<Rides>& rides); // prepare (off the render thread)
  void setup(Game& g);
  void reset(Game& g);                       // a new game from the menu: nothing done
  void tick(Game& g, float dt);              // after the vehicles and the race moved
  glm::vec3 aim(Game& g) const;              // the auto-player on foot: the next section's start (INF: none)
  glm::vec3 steer(Game& g, glm::vec3 want);  // the auto-player inside a helper section
  void pose(Game& g) const;                  // drawn frames: the helper body at its scale
  void draw(const Game& g) const;            // targets, the waiting hero
  void plan(const Game& g, std::string& goal, std::string& how) const;
  nlohmann::json save(const Game& g) const;
  void load(Game& g, const nlohmann::json& j);
  static nlohmann::json achievements(const nlohmann::json& rec, nlohmann::json list);

  void start(Game& g, int i, bool restore = false);
  void finish(Game& g, int place, bool ok = true);
  int ride_of(const Game& g, const nlohmann::json& s) const;
};

void sections_checks(const nlohmann::json& tmpl); // --sim checks (sections_checks.cpp)
