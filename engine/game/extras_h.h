#pragma once
// extras_h: twelve small mechanics (library/titles/MECHANICS_LEFT.md, "no code found", entries 15-28), each switched on by its
// own record key and none needing another (no key: Game::xh is null, nothing changes). One state, one step (Xh::steer):
//   "lockpick":     {"locks": [{"id","name","at","reach": 2,"secs": 2.5,"gives": {item: n}}], "bot_range": 40}   hold key "pick" (Keypad 8)
//   "swing":        {"anchors": [{"at": [x,y,z]}], "reach": 14, "boost": 3, "hold": 1.4}   hold key "swing" (3) under an anchor
//   "open_world":   {"landmarks": [{"id","name","at": [x,z],"r": 18,"gives": {item: n}}], "bot_range": 50}   found by walking near
//   "time_rewind":  {"secs": 5, "speed": 2}   hold key "rewind" (Keypad *): back along the last secs (position, health)
//   "single_screen": {"half": [hx, hz], "center": [x, z]}   the camera fixed over the whole screen, the body kept on it
//   "ball_rolling": {"radius": .5, "grow": .06, "accel": 1.2, "max": 2.4, "things": [{"at": [x,z],"size": 1}], "bot_range": 25}
//   "one_hit":      {}   any damage to the player kills
//   "oxygen":       {"secs": 30, "zones": [{"at": [x,z],"r": 10}], "inside": true (zones are airless; false: they are bubbles), "damage": 1, "refill": 8, "tank": "tank"}
//   "auto_fire":    {"range": 12, "damage": 2, "every": .6}   hits the nearest hostile in sight by itself
//   "conveyors":    {"belts": [{"at": [x,z],"size": [w,d],"dir": [dx,dz],"speed": 3}]}   carry the player and creatures
//   "interiors":    {"buildings": [{"id","name","at": [x,z],"size": [w,d],"h": 3}]}   roof shown from outside, flag in_<id> inside
//   "ads":          {"zoom": 2.2, "slow": .5, "secs": .15}   hold key "ads" (Keypad -): narrower view, slower walk
// Walking sim and fixed levels (the block sandbox has no hook). Events: lockpick, swing, discover, rewind, roll, one_hit,
// oxygen, auto_fire, enter, exit, ads. (hub-world and detective-evidence are the triggers' "level" action and the adventure's "present".)
#include "game.h"
#include "ps1.h"

struct Xh {
  nlohmann::json cfg; // the record's own keys only
  std::set<std::string> held_;
  double t = 0;
  // lockpick
  std::set<std::string> picked; std::string pick_id; float pick_t = 0; int picks = 0;
  // swing
  bool sw_on = false, glide = false; glm::vec3 sw_a{0}, sw_p{0}, sw_v{0}; float sw_len = 0, sw_t = 0, sw_cd = 0, glide_t = 0, sw_floor = 0; glm::vec3 glide_v{0}; int swings = 0;
  // open_world
  std::set<std::string> found;
  // time_rewind
  struct Snap { glm::vec3 p; int hp; };
  std::vector<Snap> hist; float hist_t = 0, rew_cd = 0, rew_acc = 0; bool rewinding = false; int rewinds = 0;
  // single_screen (the centre it was fixed on)
  glm::vec2 centre{0};
  // ball_rolling
  struct Thing { glm::vec2 at; float size = 1; bool gone = false; };
  std::vector<Thing> things; float ball_r = 0.5f, roll = 1; int rolled = 0; float spin = 0;
  // one_hit
  int last_hp = -1, one_hits = 0;
  // oxygen
  double air = 0, dmg_acc = 0; int gasps = 0; bool suffering = false;
  // auto_fire
  float fire_cd = 0; int shots = 0;
  // interiors
  std::string inside; int entered = 0;
  // conveyors
  int carried = 0;
  // ads
  int stop = 0; bool ads_press = false;
  float ads = 0; bool ads_hold = false, mouse_ads = false; // mouse_ads: the human's right button (main.cpp)
  // what steer() found for the walk speed this step
  float mult = 1;

  static std::shared_ptr<Xh> make(const nlohmann::json& rec); // null when the record has none of the keys
  void setup(Game& g);
  glm::vec3 steer(Game& g, glm::vec3 want, float dt); // every play step, after want is chosen: all the rules, the new want
  float speed() const { return mult; }                // the walking speed multiplier now
  void view(const Game& g, View& v) const;            // the ads zoom and the fixed single-screen camera (main.cpp)
  void draw(const Game& g) const;                     // locks, belts, roofs, the ball and its things
  std::string note(const Game& g) const;              // the plan line's part
  bool has(const char* k) const { return cfg.contains(k); }
};

void extras_h_checks(const nlohmann::json& tmpl); // --sim extras_h_checks (and the end of --sim checks)
