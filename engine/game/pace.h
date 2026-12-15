#pragma once
// Human pace for the walking-sim auto-player (TRIALS_PLAN.md "Human pace"): the record's "bot": {"pace": "human", ...}
// or `--sim ... pace human`. It walks (walk share of the mover's speed), stands and looks round on entering a new zone,
// now and then takes a side path (or walks into a dead end), breaks containers it passes, pauses at shops and on menu
// choices, reacts late when a fight starts and loses attack windows (misses). Every number is data: library/tune.json
// "human_pace", then the record's "bot". Seeded ("seed"), so a run repeats. A record's "built_until": [x0, z0, x1, z1]
// keeps the auto-player inside built content in either pace. Null (no Pace) = the fast pace, unchanged.
#include "world.h"
#include <nlohmann/json.hpp>
#include <glm/glm.hpp>
#include <memory>
#include <set>

struct Game;

struct Pace {
  nlohmann::json cfg;
  bool human = false;
  float pause_t = 0, detour_t = 0, react_t = 0, miss_t = 0, fight_t = 0, break_t = 0, still_t = 0;
  glm::vec3 anchor{0}; // where it last made headway (rethink_s without 1.5 m of it: a side path)
  glm::vec3 detour{0};
  bool fighting = false, holding = false, lingered = false; // lingered: it holds the stuck net off (Game::_linger)
  int breaking = -1;
  std::set<std::pair<int, int>> zones;
  std::set<std::string> shops;
  std::set<int> tried; // breakables it went for
  GodotRng rng{1};
  float num(const char* k) const { return cfg.value(k, 0.0f); }
  static std::shared_ptr<Pace> make(const nlohmann::json& rec); // null: fast pace and no built_until
  glm::vec3 steer(Game& g, glm::vec3 want, float dt);             // after the bot chain, before the edge guard
  bool late(Game& g, float dt);                                   // in a fight: true while it has not reacted yet or is in a miss
  float choice_s() const { return human ? num("choice_s") : 0.0f; } // added to the menu wait
};
