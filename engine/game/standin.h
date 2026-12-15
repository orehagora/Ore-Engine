#pragma once
// standin: mechanics that waited for a model, each on its own record key (absent keys: Game::sti is null, nothing
// changes). Each is drawn with the model its "model" key names; until that file exists, with a stand-in: its "stand_in"
// model, else a tinted box. A name is looked for as assets/<props|pickups|enemies|level|actors>/<name>/<name>.glb
// (model_res), so the real model drops in with no code change. Walking sim and fixed levels (the block sandbox has no
// hook). Places: [x, y, z]; in an endless world y is the height over the ground there. Keys and their json:
//   "healing_items": {"item": "potion", "heal": 8, "start": 1, "below": .5, "reach": 1.3, "at": [[x,y,z]], "model": "potion_bottle"}
//        needs "combat": walk over one to take it (into the bag when the record has "pack"); key "heal" (5) drinks one.
//   "farm": {"animals": [{"kind": "cow", "model": "cow", "stand_in": "goat", "at": [x, z], "gives": "milk", "every": 20,
//            "scale": 1, "roam": 2.5}], "reach": 1.8}   animals roam round their place; walking up to a ready one gathers
//        what it gives (the bag with "pack", else a count).
//   "grapple": {"points": [[x,y,z]], "range": 25, "speed": 18, "model": "grappling_hook"}   key "grapple" (6): the point
//        most in front within range pulls you to it on a rope.
//   "zip_lines": {"lines": [{"from": [x,y,z], "to": [x,y,z]}], "speed": 12, "model": "zip_line"}   walking under a
//        line's high end hangs you on it down to the other end.
//   "ghost_hunt": {"ghosts": [[x,y,z]], "range": 24, "reach": 4, "model": "ghost", "detector": "ghost_detector"}
//        EMF 0-5 on the HUD by the nearest hidden ghost; key "reveal" (4) within reach shows it (all: flag ghosts_found).
//   "goal_frames": {"model": "goal_frame"}   needs "physics" goals: a goal frame drawn at each, GOALS n on the HUD.
//   "kart_items": {"boxes": [[x, z]], "every": 3, "items": ["boost", "trap"], "respawn": 4, "boost": 1.5, "slow": .25,
//        "model": "item_crate"}   needs "race": driving through a box gives the next item; key "kart_item" (5 in a
//        ride) uses it: boost, or a trap dropped behind that slows a rival who hits it.
//   "race_track": {"colour": "#38383e", "offroad": .6, "kerb": "track_kerb"}   needs "race": the loop drawn as a road
//        with kerbs at the checkpoints; off it the rides' top speed is "offroad" times.
//   "light_pickups": {"item": "battery", "at": [[x,y,z]], "model": "battery_cell", "reach": 1.3}   with "torch" and
//        "pack": batteries to find for the torch (extras_f) when its light runs low.
//   "summons" (extras_c's key, each entry also "kind", "health", "damage") with "squad": key "summon" (2) casts the
//        first ready one; its "count" helpers join the squad (squad.h add) for "time" s, then go (drop).
//   "housing": {"key": "house_key", "bed": "home", "price": 50}   names what a house is made of (the pack shop's key
//        item, a "locked_door" piece with that key, a bed item with "checkpoint"): the plan line and achievements.
// Events: healed_item, gathered <item>, grappled, zipped, ghost_found, kart_item <item>, trap_hit, battery_found,
// unsummoned <name>. The auto-player uses each (drinks when hurt, fetches, gathers, grapples, rides lines, follows the
// EMF, uses items, collects batteries when low, summons when a foe is near) and its plan line says so.
#include "game.h"
#include "ps1.h"

struct RideEnv;
std::string model_res(const std::string& name); // a res:// path that exists, or a short name found under assets/; "" none

struct StandIn {
  nlohmann::json cfg; // the record's own keys only
  std::set<std::string> held_;
  double t = 0;
  std::string doing;
  struct Spot { glm::vec3 p{0}; bool on = true; float back = 0; };
  // healing items
  std::vector<Spot> potions; int carried = 0, drunk = 0; const Model* potion_m = nullptr;
  // farm
  struct Animal { std::string kind, gives; glm::vec3 home{0}, p{0}; float every = 20, ready = 0, scale = 1, roam = 2.5f, yaw = 0; const Model* m = nullptr; };
  std::vector<Animal> animals; int gathered = 0;
  // grapple
  std::vector<glm::vec3> hooks; std::set<int> hooked; int hook = -1, grapples = 0; const Model* hook_m = nullptr;
  // zip lines
  struct Zip { glm::vec3 a{0}, b{0}; bool used = false; };
  std::vector<Zip> zips; int zip = -1, zipped = 0; float zip_s = 0;
  // ghosts
  std::vector<glm::vec3> ghosts; std::vector<bool> found; int emf = 0, found_n = 0; const Model* ghost_m = nullptr;
  // goal frames
  const Model* goal_m = nullptr; glm::vec3 goal_size{1};
  // kart items and the race track (built once the race has its checkpoints)
  std::vector<Spot> boxes; std::vector<glm::vec3> traps; std::string item; int item_i = 0, used = 0, trapped = 0; float item_t = 0;
  const Model *box_m = nullptr, *kerb_m = nullptr; std::vector<glm::mat4> road_at, kerb_at; bool laid = false;
  // light pickups
  std::vector<Spot> cells; int cells_got = 0; const Model* cell_m = nullptr;
  // summons
  std::vector<std::pair<std::string, std::string>> called; int casts = 0; // (summon, ally name)

  static std::shared_ptr<StandIn> make(const nlohmann::json& rec); // null when the record has none of the keys
  void setup(Game& g);                                             // load_record, after the arena, squad, rides, physics
  glm::vec3 steer(Game& g, glm::vec3 want, float dt);              // every play step: the rules, the auto-player's want
  void road(Game& g, RideEnv& e) const;                            // Rides::env: the race track is the road
  void draw(const Game& g) const;
  std::string note(const Game& g) const;                           // the plan line's part
  bool has(const char* k) const { return cfg.contains(k); }

private:
  bool edge(Game& g, const char* action);
  void lay(Game& g); // the race's boxes, road and kerbs
};

nlohmann::json standin_achievements(const nlohmann::json& rec, nlohmann::json list); // Ach::list: one per key present
void standin_checks(const nlohmann::json& tmpl); // --sim standin_checks (and the end of --sim checks)
