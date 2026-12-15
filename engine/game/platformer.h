#pragma once
// Base platformer_movement: the walking sim's body as a platformer's, a move set picked by data. A record's
// "platformer" object switches it on (absent: Game::_move is as before, so old games are unchanged); every number is in
// game/platformer.json "defaults" under the record's own keys. Works in third person, first person and with the body
// locked to a side-view plane (the mover's "lock"). The moves:
//   ground speed builds by "accel" fading with speed ("accel_fade"), stops by "friction"; Shift runs ("run" x speed);
//   air control "air_accel" / "air_friction"; falling gravity x "fall", capped at "max_fall"
//   jump to "height" when held, letting go early cuts the rise ("cut"); "coyote" s after leaving a floor and a press
//   "buffer" s before landing still jump; "jumps" 2 or 3: jumps in the air ("air_height" x height); "chain": a jump
//   within "chain_window" s of landing at "chain_speed" goes higher ("chain_heights", the third is a triple jump)
//   "wall_slide" m/s: the most you fall pressed against a wall; "wall_jump": jump while touching one kicks off it
//   "ledge": falling while pressed against a box side whose top is "ledge_min".."ledge_max" over the feet hangs on its
//   edge; jump (or keep pressing for "ledge_wait" s) climbs on top, Ctrl or pulling away lets go
//   "dash" (X): "dash_speed" for "dash_time" s, "air_dashes" in the air, then "dash_wait" s before the next
//   "pound" (Ctrl, key "crouch", in the air): hangs "pound_hang" s, drops at "pound_speed"; landing hurts creatures in "pound_radius"
//   "stomp": landing on a creature's head hurts it through the combat base ("stomp_damage") and bounces you
//   "crouch" (Ctrl held, key "crouch"): body "crouch_height" tall, "crouch_speed" x speed, stays down under a ceiling;
//   "slide": Ctrl while running over "slide_min" slides at "slide_speed" for "slide_time" s
//   springs: a level piece of kind "spring" (game/level_parts.json) throws you up its "bounce" m (else "spring")
//   moving platforms (pieces.h) carry you; jumping off one keeps its speed
// Events for achievements: double_jump, triple_jump, wall_jump, ledge, dash, slide, pound, stomp, spring.
#include <nlohmann/json.hpp>
#include <glm/glm.hpp>
#include <memory>
#include <set>
#include <string>

struct Game;

struct Plat {
  struct In { glm::vec3 dir{0}; bool held = false, pressed = false, run = false, crouch = false, crouch_pressed = false, dash = false, grab = false; float up = 0; };
  nlohmann::json p;     // the numbers
  float height = 1.7f;  // the body's height now (Game::move_and_slide)
  std::string move;     // under way: "", "dash", "slide", "crouch", "pound", "ledge"
  std::string doing;    // the auto-player's words for the move it makes ("" none)
  float coyote = 0, buffer = 0, chain_t = 0, wall_t = 0, move_t = 0, dash_wait = 0, ledge_cd = 0, hang_t = 0;
  int air_jumps = 0, air_dashes = 0, chain = 0, bot_jump = 0;
  bool was_held = false, was_crouch = false, was_dash = false, cut = false;
  float grip = -1, dead_t = 0, freeze = 0;
  bool tired = false;
  int room = -1, leg = 0, stage = 0, deaths = 0;
  nlohmann::json snap;
  std::set<std::string> snap_flags;
  glm::vec3 wall_n{0}, dash_dir{0}, edge{0}, last_end{1e30f}, carry{0};

  static std::shared_ptr<Plat> make(const nlohmann::json& rec); // load_record; null without "platformer"
  float num(const char* k) const;
  bool on(const char* k) const { return num(k) > 0; }
  float reach() const; // the highest box top over the feet it can get onto (the auto-player)
  glm::vec3 step(Game& g, float dt); // Game::_move: reads the input, moves the body; returns the flat direction it was pushed
  In human(Game& g);
  In bot(Game& g);
};

nlohmann::json plat_achievements(const nlohmann::json& rec, nlohmann::json list); // Ach::list: the moves' entries added
void platformer_checks(const nlohmann::json& tmpl); // --sim checks
