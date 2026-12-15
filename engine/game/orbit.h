#pragma once
// third_person_camera_and_aim: a third-person orbit camera for any game with a body (walking sim, fixed levels, the
// block sandbox). The mouse (or the auto-player's eyes) turns it round the player; it is pushed in front of whatever is
// between it and the head (level boxes, tree trunks, the ground, blocks) and eases back out; W walks where it looks
// (first-person controls: Game::fp stays true). An over-the-shoulder aim mode (right button held, or a drawn bow in the
// sandbox) closes in, narrows the view and shows a reticle; a lock-on mode (Tab or the middle button) keeps the camera
// on the best creature in front. Switched on by a record's "orbit" object (absent: nothing changes); every value
// below has its default:
//   "orbit": {"distance": 4, "height": 1.7, "side": 0, "fov": 60, "pitch": [-70, 50], "pad": 0.25, "ease": 6,
//             "aim":  {"distance": 1.6, "height": 1.6, "side": 0.6, "fov": 45, "blend": 0.15},
//             "lock": {"range": 15, "cone": 60, "switch_cone": 90, "leash": 1.5, "settle": 0.5, "turn": 6}}
// Events for achievements: "lock_on" (what was locked on, e.g. /ev/lock_on), "aim" (the creature under the reticle when
// aiming starts on one, e.g. /ev/aim).
#include "camera_views.h"
#include "game.h"
#include "sandbox.h"

// What is under the crosshair / reticle: the one answer later bases (guns, melee, use) ask for. First person: the eye's
// ray; third person: the camera's ray through the middle of the picture, starting level with the head (nothing behind
// the player counts). The nearest of a creature, a block, a level box or the ground within reach.
struct AimHit {
  glm::vec3 from{0}, dir{0, 0, -1}, point{0}; // point: where it hits (from + dir * reach when nothing is hit)
  float t = 0;                                 // distance from `from`
  std::string what = "none";                   // "creature", "block", "solid", "ground" or "none"
  MobP mob;                                    // the creature
  glm::ivec3 cell{0}, normal{0};               // the block and its face
};
AimHit aim_at(const Game& g, float reach = 60.0f);

struct Orbit {
  // settings (the record's "orbit")
  float distance = 4, height = 1.7f, side = 0, fov = 60, pitch_lo = -70, pitch_hi = 50, pad = 0.25f, ease = 6;
  float aim_distance = 1.6f, aim_height = 1.6f, aim_side = 0.6f, aim_fov = 45, aim_blend = 0.15f;
  float lock_range = 15, lock_cone = 60, switch_cone = 90, leash = 1.5f, settle = 0.5f, lock_turn = 6;
  // state (play rules, on the fixed step)
  bool aiming = false, want_aim = false; // want_aim: another base (a gun) asks for aim mode this step
  float blend = 0;                       // 0 the orbit, 1 over the shoulder
  float reach = 0;                       // the camera's eased distance (pushed in at once, back out at `ease` m/s)
  MobP lock;
  float lock_t = 0;
  uint32_t buttons = 0;                  // the game worker's mouse buttons (1 left, 2 middle, 4 right)
  bool _press_was = false;
  mutable glm::mat4 last{1};             // the last camera made (the HUD's lock marker)

  std::vector<CameraView> views;
  size_t view_index = 0;
  bool view_held = false;

  explicit Orbit(const nlohmann::json& spec);
  bool configure_views(const nlohmann::json& spec);
  void select_view(size_t index);
  bool first_person() const { return !views.empty() && views[view_index].interior; }
  bool front_facing() const { return !views.empty() && distance < 0; }
  bool aims_through_camera() const { return !first_person() && !front_facing(); }
  void tick(Game& g, float delta);       // Game::physics, in play: aim mode, lock-on, the camera's distance
  void pose(Game& g, float delta);       // Game::process (drawn frames): the body faces the aim or the lock; its clip in the sandbox
  glm::mat4 camera(const Game& g) const; // main.cpp camera(): the pushed-in pose
  float fov_now() const { return fov + (aim_fov - fov) * blend; }
  bool press(Game& g);                   // the lock button: lock the best creature in front, switch to the next, or let go
  void release(Game& g);
  std::string note(const Game& g) const; // the plan line's camera part ("" when nothing special)
  bool screen(const Game& g, glm::vec3 p, int w, int h, glm::vec2& out) const; // a world point on the picture (top-left origin)
  // the camera's wanted spot before push-in, and the head it looks past
  glm::vec3 head(const Game& g) const;
  glm::vec3 forward(const Game& g) const;
  glm::vec3 wanted(const Game& g) const;
  float clear(const Game& g, glm::vec3 from, glm::vec3 to) const; // how far from `from` towards `to` is free (metres)
  std::vector<MobP>* mobs(const Game& g) const;
};

void orbit_checks(const nlohmann::json& tmpl); // --sim checks (sim.cpp, at the end)
int orbit_pic(const nlohmann::json& tmpl, const std::string& dir); // --sim orbit_pic <dir>: the base on screen
