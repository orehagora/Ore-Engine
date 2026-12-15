#pragma once
// extras_f: fourteen small mechanics (library/titles/MECHANICS_TO_CODE.md, entries 76-89), each switched on by its own
// record key and none needing another (absent keys: Game::xf is null, nothing changes). One state, one step:
//   "fast_travel":  {"points": [{"id","name","at"}], "found": 6 m, "bot_min": 60 m}   key "travel" ([) jumps to the next found point
//   "screen_warp":  {"stretch": .06, "roll": .03, "speed": 2, "when": "always" | "flag:<f>" | "low_hp"}   the picture wobbles (View)
//   "vehicle_ram":  {"min_speed": 5, "per_speed": .6, "radius": 2.4, "every": .5, "slow": .85}   a ridden vehicle hurts what it hits
//   "charge_tackle": {"speed": 2.2, "secs": .45, "damage": 3, "reach": 1.7, "cooldown": 1.8}   key "charge" (])
//   "time_loop":    {"secs": 90, "loops": 0}   the clock runs out: back at the start, health full, flags and bag kept
//   "wrap_world":   {"half": 120 | [hx, hz]}   leaving one edge enters the opposite one (player and rides)
//   "docking":      {"stations": [{"id","at","radius": 8,"speed": 6,"refuel": .5,"hold": 1.5}]}   a slow ride near one is held and refuelled
//   "hyperspace":   {"charge": 2, "cooldown": 4, "targets": [{"id","at"}], "bot_min": 80}   hold key "hyperjump" (Keypad 9)
//   "torch":        {"battery": 60, "drain": 1, "range": 14, "item": "battery", "recharge": 30}   key "torch" (Keypad 5); a light on the view
//   "hold_charge":  {"secs": 1.2, "mult": 3, "damage": 4, "reach": 2.4, "slow": .6}   hold key "hold_charge" (Keypad 7), release to hit
//   "slipstream":   {"range": 14, "boost": .25, "min": 6, "pacers": [{"ride": 1, "speed": 14}]}   close behind a moving ride is faster
//   "card_draft":   {"pool": [{"id","name","stat","mag","secs"} | {"give": {item: n}} | {"heal": n}], "shown": 3, "every_kills": 3}   keys 1-3
//   "extra_action": {"max": 1, "every": 6}   a second bare hit at once after one, a charge back every `every` s
//   "double_damage": {"mult": 2, "secs": 10, "pickups": [{"at": [x,y,z], "respawn": 20}]}   a timed damage multiplier (effects.h)
// Walking sim and fixed levels (the block sandbox has no hook). Events (achievements/triggers hear them): fast_travel,
// warp, ram, charge, loop, wrap, dock, hyperspace, torch, charged_hit, slipstream, card, extra_action, double_damage.
#include "game.h"
#include "ps1.h"

struct Xf {
  nlohmann::json cfg; // the record's own keys only
  std::set<std::string> held_; // actions down last step (edge presses)
  double t = 0;
  // fast_travel
  std::set<std::string> found; int ft_i = -1; float ft_cd = 0;
  // screen_warp
  float warp = 0;
  // vehicle_ram
  std::map<const void*, double> ram_cd; int rams = 0;
  // charge_tackle
  float ch_t = 0, ch_cd = 0; glm::vec3 ch_dir{0}; std::set<const void*> ch_hit; int tackles = 0;
  // time_loop
  float loop_left = 0; int loops = 0;
  // wrap_world
  int wraps = 0;
  // docking
  std::string docked; float dock_t = 0; int docks = 0;
  // hyperspace
  float hy_charge = 0, hy_cd = 0; int hy_i = 0, jumps = 0;
  // torch
  bool torch_on = false; double battery = 0;
  // hold_charge
  float hc = 0; bool hc_held = false; int charged_hits = 0;
  // slipstream
  bool draft = false; float draft_secs = 0;
  // card_draft
  struct Card { std::string id, name; nlohmann::json def; };
  std::vector<Card> offer; int kills_at = 0, drafts = 0; float offer_t = 0; std::vector<std::string> taken;
  // extra_action
  int extra = 0; float extra_t = 0; double last_hit = 0; int extras = 0;
  // double_damage
  struct Pick { glm::vec3 at; float respawn = 20, left = 0; };
  std::vector<Pick> picks; int doubles = 0;

  static std::shared_ptr<Xf> make(const nlohmann::json& rec); // null when the record has none of the keys
  void setup(Game& g);                                        // load_record, after the arena (its effect book gets the kinds)
  glm::vec3 steer(Game& g, glm::vec3 want, float dt);         // every play step, after want is chosen: all the rules, the new want
  float speed() const;                                        // the walking speed multiplier now
  void view(const Game& g, View& v) const;                    // the picture's wobble and the torch's light (main.cpp)
  void draw(const Game& g) const;                             // double-damage pickups
  std::string note(const Game& g) const;                      // the plan line's part
  bool has(const char* k) const { return cfg.contains(k); }

private:
  bool edge(Game& g, const char* action);
  void travel(Game& g, glm::vec3 to, const char* ev, const std::string& what);
  void cards(Game& g, float dt);
};

void extras_f_checks(const nlohmann::json& tmpl); // --sim extras_f_checks (and the end of --sim checks)
