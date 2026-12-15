#pragma once
// Base roguelike_run: generated floors and run structure for the walking sim. A record's "run" object turns it on (no
// "run": nothing changes); numbers and names default from game/run.json "defaults", the record's keys win:
//   "run": {"floors": 3, "rooms": 5, "grow": 1, "size": [12, 12], "wall": 3, "door": 2.4, "seed": 1,
//           "special": ["treasure"], "colours": {...}, "chest": glb, "spawn": {"kinds": [[...] per floor], "count": [1, 2],
//           "per_floor": 1}, "choose": 3, "offers": [...], "unlocks": [...], "not_carried": [...]}
// Each floor is a fixed level made in Game::prepare (off the render thread) from the run's seed: rooms on a grid joined
// by door gaps (a seeded walk from the start room), the farthest room holds the stairs (a level piece "exit"), special
// rooms (a treasure room: a chest, entering it offers "choose" of the "offers", pick one), the rest are fight rooms whose
// creatures are level piece "creature"s (combat's "place"). With the record's "top_down" its "rooms" are written too.
// A run: the stairs load the next floor (the same record, floor + 1) carrying every checkpoint part (progress.h) but
// "not_carried", the most health, the effects and the ui vars; the last floor's stairs win the run. A death (combat)
// ends it: permadeath, nothing of the run is kept. Either way the run summary opens over the first floor of the next
// run, and what lasts between runs (runs, wins, best floor, kills, unlocked ids) is kept in user_file("levels.json")
// "#runs" -> game. An unlock's "start" actions run at each later run's start; an offer with "needs" is offered only
// once that id is unlocked. Run n's seed is made from "seed" and n, so the same seed and run number replay the same run.
// Ui actions: heal <n>, max_health <n>, effect <kind> [secs]. Ui values: floor, floors, run. Events: floor <n>,
// run_room <kind>, run_pick <id>, run_over won|died, run_unlock <id> (achievements /ev/floor/2, /ev/run_pick, ...).
// Hooks for later bases (register once, at static init):
//   Run::spawner(f)  what a fight room spawns: f(room, floor, rng) returns level items to add (the wave base, a boss)
//   Run::rewarder(f) what a treasure room offers: f(game, room, rng) returns offers {id, text, do} (loot, card bases);
//                    an empty answer keeps the run's own "offers". loot.cpp's: with "run" {"loot_offers": "<table>"} and a
//                    record "loot", three rolled items. "boss": "<kind>" puts that kind by the last floor's stairs.
#include <nlohmann/json.hpp>
#include <glm/glm.hpp>
#include <cstdint>
#include <functional>
#include <set>
#include <string>
#include <vector>

struct Game;

struct RunState {
  struct Room { std::string kind; glm::vec2 lo, hi; bool seen = false, given = false; };
  nlohmann::json cfg, now; // cfg: run.json's defaults under the record's "run"; now: this run (floor, seed, kills, picks...)
  std::vector<Room> rooms;
  float time = 0, aim_t = 0;
  int in = -1, target = -1;  // the room stood in, the room the auto-player walks to (-1 none)
  std::set<int> skip;        // treasure rooms it gave up on
  bool told = false;         // the floor's first play step (its event and banner)
};

struct Run {
  using Spawner = std::function<nlohmann::json(const nlohmann::json& room, int floor, uint64_t& rng)>;
  using Rewarder = std::function<nlohmann::json(Game&, const nlohmann::json& room, uint64_t& rng)>;
  static void spawner(Spawner f);
  static void rewarder(Rewarder f);
  static nlohmann::json config(const nlohmann::json& rec);                  // run.json defaults under the record's "run"
  static nlohmann::json floor(const nlohmann::json& cfg, uint64_t seed, int n); // the generator (pure): {rooms, items, start, exit}
  static nlohmann::json fill(nlohmann::json rec); // Game::prepare: the floor laid out as level items (a file read: off the render thread)
  static void setup(Game& g);                     // end of load_record: what the floor before handed on, the summary
  static void tick(Game& g, float dt);            // physics in play: rooms entered, treasure, the auto-player's errand
  static nlohmann::json next(Game& g);            // the stairs taken: the next floor's record, or after the last a new run's
  static bool died(Game& g);                      // Arena::respawn: the run is over (true: handled)
  static glm::vec3 aim(Game& g, glm::vec3 goal);  // the auto-player: an unopened treasure room first, else goal
  static void plan(const Game& g, std::string& goal, std::string& how);
  static nlohmann::json achievements(const nlohmann::json& rec, nlohmann::json list); // Ach::list: the run's kinds added
};

void run_checks(const nlohmann::json& tmpl);                      // --sim checks
int run_pic(const nlohmann::json& tmpl, const std::string& out);  // --sim run_pic <out.png>: a floor and the pick-one screen
