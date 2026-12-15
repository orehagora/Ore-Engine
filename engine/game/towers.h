#pragma once
// Base tower_defence: enemies walking waypoint lanes to a goal, towers placed on spots with targeting and upgrades,
// leaks and lives. Walking sim with "combat" (the creatures) and usually "waves" (who comes, when) and "cursor" (the
// player's clicks); on only with the record's "towers" (absent: nothing changes):
//   "towers": {"lanes": [[[x, y, z], ...], ...],  waypoints; every hostile creature walks one (in turn) from its
//                                                  first point (put there as it appears) to its last, the goal
//              "spots": [[x, y, z], ...],          where a tower may stand
//              "lives": 20, "leak": 1,             lives at the start; lost per creature reaching the goal (a kind's
//                                                  "leak" in "combat" "creatures" overrides)
//              "money": 100, "bounty": 5,          gold at the start; gold per kill
//              "reach": 1.5,                       how near a right-click must be to a spot
//              "creeps": {"kind": "wolf", "every": 12, "count": 2, "damage": 2, "hit_every": 1, "reach": 1.6},
//                                                  MOBA lanes (absent: none): every `every` s `count` of our creeps
//                                                  (tamed) start at each lane's goal and walk it backwards; ours and
//                                                  theirs stop and fight where they meet; ours through to a lane's
//                                                  first point is a push (event lane_push, /ev/lane_push)
//              "kinds": {"arrow": {"cost": 50, "range": 6, "damage": 2, "every": 0.8, "aim": "first" | "last" |
//                                  "strong" | "near", "splash": 0, "colour": [r, g, b],
//                                  "up": [{"cost": 40, "damage": 3, "range": 7}, ...]}}}  each upgrade changes the
//                                                  numbers it names
// The player: Page Up (key "tower_kind") picks the kind to build; a right-click on a free spot builds it, on a tower
// upgrades it. The auto-player builds where a tower covers most of the lanes and upgrades when it cannot build.
// Losing every life is a loss (Ui "lose"); the waves' own win rule is the win.
// Events: tower_built (kind), tower_up (kind), leak (lives left), td_lost. Stats: "towers" (built) in the arena's.
// THE JOIN HOOK: Towers::wallet, when set (the money economy base), holds the gold instead of "money": it is called
// with the gold to add (0 to read) and returns the balance after.
#include <nlohmann/json.hpp>
#include <glm/glm.hpp>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

struct Game;
struct Mob;
struct Mobs;

struct Towers {
  struct Tower { int spot = -1; std::string kind; int level = 0; float cool = 0; };
  struct Walker { int lane = 0, leg = 1; bool ours = false; };
  nlohmann::json spec;
  std::vector<std::vector<glm::vec3>> lanes;
  std::vector<glm::vec3> spots;
  std::vector<Tower> built;
  std::map<const Mob*, Walker> walkers;
  int lives = 20, next_lane = 0, leaks = 0, sel = 0, pushes = 0;
  double money = 0;
  float bot_t = 0, creep_t = 0;
  bool key_was = false, lost = false;
  std::string doing;

  static std::function<double(Game&, double add)> wallet;
  static std::shared_ptr<Towers> make(const nlohmann::json& rec); // null without "towers" (or "combat")
  void start();
  void tick(Game& g, float dt);
  static bool think(Mobs& m, std::shared_ptr<Mob>& c, double dt); // creatures.cpp: a lane walker's step (false: not one)
  double gold(Game& g, double add = 0);
  nlohmann::json stats(const Tower& t) const;     // its kind's numbers at its level
  std::vector<std::string> kinds() const;
  bool build(Game& g, int spot, const std::string& kind);
  bool upgrade(Game& g, int tower);
  int at(int spot) const;                         // the tower on a spot (-1: free)
  float cover(int spot, float range) const;       // metres of lane within range of a spot
  std::string goal() const;
  std::string plan(const std::string& how) const;
  double balance(const Game& g) const;
  void draw(const Game& g, uint8_t* px, int w, int h) const;
  nlohmann::json save(const Game& g) const;
  void load(Game& g, const nlohmann::json& j);
};

void towers_checks(const nlohmann::json& tmpl); // --sim checks / --sim towers_checks (towers_checks.cpp)
