#pragma once
// movement_stances_stamina: stand, sprint, crouch (with the sneak edge guard), prone and slide as stances, each with its
// own speed, body height, eye height, noise and view; a stamina meter that sprinting, sliding, mantling and climbing
// spend and that grows back by rules from data; mantling onto ledges a jump cannot reach; climbing level boxes marked
// "climb" (the block sandbox's ladders stay as they are and cost stamina); leaning in first person; winded (exhausted)
// when the meter runs dry. One system for the walking sim, fixed levels and the block sandbox, first and third person.
//
// Switched on by a record's "stances" object (absent: nothing changes). Every value has a default (stance.cpp DEFAULTS),
// a record's values are merged over it:
//   "stances": {"stand": {"speed": 1, "height": 1, "noise": 6, "fov": 0}, "sprint": {..., "cost": 12 (a second)},
//     "crouch": {..., "edge": true}, "prone": {...}, "slide": {"secs", "cost", "end_speed", ...},
//     "stamina": {"max", "regen" (a second), "delay" (s after spending), "recover" (winded until back to it),
//                 "rest": {"still", "walk", "crouch", "prone"} (regen multipliers)},
//     "winded": {"speed"}, "mantle": {"max", "secs", "cost"}, "climb": {"speed", "cost"}, "lean": {"by", "roll"},
//     "hunger": {"sprint_per_m", "min"} (block sandbox), keys from the key table (game.h: "run", "crouch",
//     "prone", "lean_left", "lean_right"; the block sandbox "sprint" and "sneak"),
//     "bot": {"sprint": true}}   "sprint": false: no sprint stance (a tactical shooter walks with its own quiet key)
// Speeds multiply with the status effects' "speed" stat (Effects::mul) and stamina regrowth with their "stamina" stat.
// Events for achievements: "stance" (sprint, crouch, prone: /ev/stance/sprint), "slide", "mantle", "climb", "winded".
#include "game.h"

struct Stance {
  nlohmann::json cfg;                // DEFAULTS with the record's "stances" merged over
  std::string now = "stand";         // stand, sprint, crouch, prone, slide
  double stamina = 100, max = 100, rest = 0; // rest: seconds since stamina was last spent
  bool winded = false, climbing = false;
  float h = 1, lean = 0;             // the body's height now (part of standing, eased); lean -1 left .. 1 right (eased)
  float noise = 0;                   // metres a sound carries this step (0 standing still): what hearing creatures read
  float slide_t = 0, mantle_t = 0, mantle_secs = 0;
  glm::vec3 slide_dir{0}, mantle_from{0}, mantle_to{0};
  std::vector<Solid> climbable;      // a fixed level's boxes with "climb"
  bool _prone_key = false, _prone_on = false;
  glm::vec3 _ledge{INF};             // the auto-player is heading for this ledge (INF: none)
  float _floor_y = 0;                // the feet's height when last on the floor (a mantle reaches from there)
  float _bot_t = 0;                  // the auto-player holds an asked-for stance this long
  std::string _bot_st;

  Stance(const nlohmann::json& spec, const nlohmann::json& rec);
  // The fixed step, before the world's own mover: picks the stance, spends and regrows stamina, starts and moves a
  // mantle. true: a mantle moved the body this step (skip the world's mover).
  bool step(Game& g, float dt);
  bool spend(double n);              // for other bases (a dodge, a block, a heavy swing): take n if there is that much
  float speed() const;               // the stance's speed multiplier now (winded included; effects are the caller's)
  float eye(float stand_eye) const { return stand_eye * h; }
  float fov() const;                 // degrees added to the view
  bool edge() const;                 // crouched with the sneak edge guard on: do not walk off a ledge
  float climb_speed() const;
  const nlohmann::json& of(const std::string& st) const;
  std::string note(const Game& g) const; // the plan line's part ("" when nothing to say)
};

glm::mat4 stance_camera(const Game& g, glm::mat4 c); // main.cpp camera(): lowered eyes and the lean in first person
void stance_pose(Game& g);                          // Game::process: the body drawn lower, or lying when prone
void stance_checks(const nlohmann::json& tmpl);     // --sim checks (sim.cpp, at the end)
int stance_pic(const nlohmann::json& tmpl, const std::string& dir); // --sim stance_pic <dir>
