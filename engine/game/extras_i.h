#pragma once
// extras_i: fourteen small mechanics (library/titles/MECHANICS_LEFT.md, "no code found" entries 29-42), each switched on
// by its own record key and none needing another (absent keys: Game::xi is null, nothing changes). One state, one step:
//   "decorating":   {"spots": [{"id","at","radius": 4}], "items": [{"id","name","cost","comfort": 1}], "regen": .3}   key "decorate" (Keypad 8): buys the next item from the wallet; comfort heals
//   "diplomacy":    {"offer": 5, "range": 6, "kinds": []}   key "parley" (Keypad .): a hostile creature in range, paid off, goes peaceful
//   "energy_shield": {"max": 20, "regen": 4, "delay": 2.5}   absorbs the damage the player takes, then comes back after a pause
//   "factions":     {"list": [{"id","kinds": [],"rep": 0,"rivals": []}], "kill": -10, "rival": 3, "friend": 20, "foe": -20}   kills move standing; friends go peaceful, foes turn angry
//   "level_select": {"levels": [{"id","name","at","clear": [x,y,z]}], "reach": 4}   key "level_next" (Keypad +): the next level that is open (the one before it cleared)
//   "overworld_map": {"nodes": [{"id","name","at","links": []}], "reach": 3}   key "world_next" (Keypad -): along a link from the node you are on
//   "vehicle_building": {"parts": [{"item","speed": .15}], "max": 4}   key "vbuild" (Keypad Enter): a ridden vehicle takes parts from the bag, and is faster
//   "vehicle_combat": {"damage": 3, "range": 18, "every": .6, "cone": .85}   key "vfire" (Keypad *): a ridden vehicle shoots what is ahead
//   "active_time":  {"fill": 5, "damage": 6, "reach": 3}   key "atb" (Keypad /): the gauge fills, full it strikes the nearest foe
//   "zero_gravity": {"mul": 0, "thrust": 6, "zones": [{"at","radius"}]}   no zones: everywhere; jump held pushes up
//   "territory":    {"zones": [{"id","at","radius": 6,"hold": 4,"pay": 1}], "every": 5}   stand in one with no foe about to take it; owned ones pay the wallet
//   "camera_shake": {"hurt": .15, "hit": .05, "decay": 6}   the picture shakes when hurt or striking
//     "blasts": {"explosion": {"max": .4, "range": 40}}       and when a placed sound (Game::sfx_at) of a blast plays near, less with distance
//   "item_synergies": {"sets": [{"id","items": [],"stat","mag"}]}   carrying every item of a set gives its effect
//   "match_clock":  {"periods": 2, "secs": 60, "flag": "time_up", "freeze": false}   countdown by periods, the flag when the last ends
// Walking sim and fixed levels. Events (achievements/triggers hear them): decorate, parley, shield, faction, level, node,
// vbuild, vfire, atb, synergy, territory, period, match_end. Saved through Progress::part("extras_i").
#include "game.h"
#include "ps1.h"

struct Xi {
  nlohmann::json cfg;                 // the record's own keys only
  std::set<std::string> held_, done;  // actions down last step; decor placed "spot:item", owned zones, cleared levels, visited nodes (prefixed)
  double t = 0;
  // decorating
  float comfort = 0, heal_acc = 0;
  // diplomacy
  int parleys = 0;
  // energy_shield
  float shield = 0, sh_wait = 0; int broke = 0, told = 0;
  // factions
  std::map<std::string, float> rep; std::map<std::string, int> kills_seen;
  // level_select / overworld_map
  std::string at_level, at_node; float hop_cd = 0; int hop_n = 0;
  // vehicle_building
  std::map<const void*, std::pair<int, float>> parts; int built = 0; // per ride: parts fitted, speed gained
  // vehicle_combat
  float vf_cd = 0; int vshots = 0;
  // active_time
  float atb = 0; int strikes = 0;
  // zero_gravity
  bool zero = false;
  // territory
  std::map<std::string, float> cap; float pay_t = 0;
  // camera_shake
  float shake = 0; int last_hp = -1; double last_hit = 0; int jolts = 0;
  void jolt(const std::string& sound, float dist);            // "blasts": {sound: {"max", "range"}}: a blast heard near the player shakes it
  // item_synergies
  std::set<std::string> syn_on;
  // match_clock
  float left = 0; int period = 0; bool over = false;

  static std::shared_ptr<Xi> make(const nlohmann::json& rec); // null when the record has none of the keys
  void setup(Game& g);                                        // load_record, after the arena (effect kinds go in its book)
  glm::vec3 steer(Game& g, glm::vec3 want, float dt);         // every play step: all the rules, the new want
  int absorb(int dmg);                                        // Survival::hurt: what the shield lets through
  float gravity_mul() const { return zero ? num_(cfg["zero_gravity"], "mul", 0) : 1.0f; }
  void view(const Game& g, View& v) const;                    // the shake (main.cpp)
  void draw(const Game& g) const;                             // decorations, territory flags
  std::string note(const Game& g) const;                      // the plan line's part
  nlohmann::json save() const;
  void restore(const nlohmann::json& j);
  bool has(const char* k) const { return cfg.contains(k); }
  static float num_(const nlohmann::json& j, const char* k, float fb) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<float>() : fb; }

private:
  bool edge(Game& g, const char* action);
};

void extras_i_checks(const nlohmann::json& tmpl); // --sim extras_i_checks (and the end of --sim checks)
