#pragma once
// extras_k: fourteen more small mechanics (library/titles/MECHANICS_LEFT.md, "no code found", entries 57-71; trivia is the
// quiz of extras_c), each on its own record key; absent keys: Game::xk is null, nothing changes. One state, one step (Xk::steer):
//   "falling_platforms": {"platforms": [{"id","at": [x,y,z top centre],"size": [w,d],"delay": .6,"respawn": 4}]}   stood on, it drops, then is back
//   "gravity_flip":      {"ceiling": 6, "bot": true}   key "flip_gravity" (Keypad 8): up to a ceiling `ceiling` m over the flip, and back
//   "low_gravity":       {"mult": .35, "when": "always" | "flag:<f>"}   falls and jumps in weak gravity
//   "interconnected_map": {"gates": [{"at","size","flag"}], "abilities": [{"id","at","radius"}]}   a gate is solid until its flag; an ability's flag "ability:<id>"
//   "leaderboard":       {"size": 8, "names": [..], "seed": 7, "stat": "kills" | "money", "top": 40}   AI rows round the player's score, best kept in the save
//   "order_serving":     {"every": 15, "patience": 40, "max": 3, "counter": [x,y,z], "radius": 2.5, "orders": [{"item","pay"}]}   key "serve" (Keypad Enter); needs "pack"
//   "parkour":           {"vault": 1.3, "reach": .8}   walking into a low box vaults it
//   "percent_damage":    {"per_hp": 10, "base": 2, "knock": .08, "keep_hp": true, "ring": {"at": [x,z], "radius": r}}   hits raise a % and throw further; out of the ring is out
//   "photo_mode":        {"hide_hud": true, "bot_every": 40}   key "photo_mode" (Keypad *): holds the player, hides the HUD
//   "photography":       {"subjects": [{"id","at"}], "creatures": true, "range": 25, "cone": .85}   key "photo" (Keypad /): flags "photo:<id>"
//   "population_needs":  {"pop": 10, "cap": 60, "every": 5, "tax": .2, "grow": .1, "needs": [{"id","per","item"}]}   needs met from the bag (or flag "supply:<id>"); happiness pays tax
//   "shrinking_zone":    {"at": [x,z], "radius": 60, "min": 6, "start": 15, "rate": 1, "damage": 1, "every": 1}   outside the ring costs health
//   "sim_handling":      {"damp": 1.5}   a ridden vehicle turns slower the faster it goes
//   "social_deduction":  {"crew": [names], "impostors": 1, "kill_every": 25, "seed": 3}   key "accuse" (Keypad -): the most suspect is put out
// Walking sim and fixed levels (the block sandbox has no hook). Events: platform_fall, gravity_flip, ability, rank, served,
// order_lost, vault, knock_off, photo_mode, photo, pop, zone_out, accuse, crew_down.
#include "game.h"
#include "ps1.h"

struct Xk {
  nlohmann::json cfg; // the record's own keys only
  std::set<std::string> held_;
  double t = 0;
  struct Plat { std::string id; glm::vec3 at; glm::vec2 size; float delay = .6f, respawn = 4, stand = 0, down = 0; int slot = -1; bool go = false; };
  std::vector<Plat> plats; int drops = 0;
  bool flipped = false; float flip_y = 0, flip_cd = 0; int flips = 0;
  struct Gate { glm::vec3 at, size; std::string flag; int slot = -1; };
  std::vector<Gate> gates; std::set<std::string> got;
  struct Row { std::string name; int score = 0; };
  std::vector<Row> rows; int best = 0, rank_ = 0;
  struct Order { std::string item; int pay = 0; float left = 0; };
  std::vector<Order> orders; float order_t = 0; int served = 0, lost = 0;
  float vault_cd = 0; int vaults = 0;
  struct Pct { double hp = 0, pct = 0; }; std::map<const void*, Pct> pct; int knocks = 0;
  bool low_on_ = false; float shot_t = 0, acc_t = 0;
  bool photo_on = false, hud_was = true; float photo_t = 0, snap_t = 0; int snaps = 0;
  std::set<std::string> shot; int photos = 0;
  int pop = 0; float pop_t = 0, happy = 1; double earned = 0;
  float zone_r = 1e9f, zone_hit = 0; int zone_hits = 0;
  float yaw_was = 0; bool yaw_set = false;
  struct Crew { std::string name; bool alive = true, bad = false; int clues = 0; };
  std::vector<Crew> crew; float kill_t = 0; int caught = 0, wrong = 0;

  static std::shared_ptr<Xk> make(const nlohmann::json& rec); // null when the record has none of the keys
  void setup(Game& g);                                        // load_record, after the arena
  glm::vec3 steer(Game& g, glm::vec3 want, float dt);         // every play step: all the rules, the new want
  float gmul() const;                                         // gravity now: 1, weak, or -1 flipped
  void draw(const Game& g) const;                             // platforms, the zone's ring
  std::string note(const Game& g) const;                      // the plan line's part
  bool has(const char* k) const { return cfg.contains(k); }

private:
  bool edge(Game& g, const char* action);
};

void extras_k_checks(const nlohmann::json& tmpl); // --sim extras_k_checks (and the end of --sim checks)
