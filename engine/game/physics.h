#pragma once
// The rigid_body_and_ball_physics base (library/genres.json "bases"): balls and boxes on the fixed 60 steps, our own
// small solver (no physics library). Balls fall, bounce (restitution), roll with spin and rolling friction; boxes slide,
// stack and are pushed; both can be kicked, carried, thrown, hit by a vehicle or a creature (Physics::strike), break
// on a hard impact and hang on ropes or rods (joints). Bodies at rest fall asleep and cost nothing until something
// touches them. Every step is the same arithmetic in the same order, so the same inputs give the same result.
// Switched on by a record's "physics" object (absent: Game::phys stays null and nothing changes):
//   "physics": {"gravity": 15,
//     "bodies": [{"id": "ball", "kind": "ball", "at": [x, y, z]}, ...]   kinds from game/physics.json, any number over them
//     "goals":  [{"body": "ball", "at": [x, y, z], "size": [w, h, d], "event": "scored"}]  a zone; the body in it scores
//     "joints": [{"a": "lamp", "to": [x, y, z] | "b": "other", "len": 2, "rod": false, "breaks": 6}]  breaks: m/s along it that snaps it
//     "kick": {"speed": 11, "lift": 3, "reach": 0.9, "key": "Q"}, "carry": {"reach": 2.2, "max": 25, "key": "G"},
//     "throw": {"speed": 10, "lift": 3}, "push": {"max": 100, "mass": 20},
//     "relative": true}   "at"s are offsets from where the player starts, their heights over the ground or blocks there
// Keys (human): Q kicks the body in front, or throws the one carried; G picks up / puts down. The walking sim's player
// stands on and walks into boxes (Game::move_and_slide reads `solids`); walking into one pushes it, into a ball
// dribbles it. Events (Game::happened): kicked, thrown, carried, scored, broke, snapped.
#include "world.h"
#include <functional>
#include <glm/gtc/quaternion.hpp>
#include <memory>
#include <nlohmann/json.hpp>
#include <string>
#include <vector>

struct Game;

// What bodies meet, from whatever world they are in.
struct PhysEnv {
  std::function<float(float x, float z)> ground;      // smooth ground height (null, or under -1e8: none)
  std::vector<const std::vector<Solid>*> solids;      // the level's boxes and the near chunks' (y-turned boxes)
  std::function<bool(glm::ivec3 cell)> block;         // the block world: a solid 1 m cell [c, c + 1) (null: none)
  std::function<void(struct PBody& b, float h, float gravity)> water; // swim.h: lift, drag and current in water (null: none)
};

// breakable_containers: a body with "hp" also breaks from the player's swings, shots and blasts (hurt, hit_in, shot);
// on breaking (any way) it shows its "effect" (an assets/effects model, else the creatures' puff) and spills its
// "drops" [[item, fewest, most, chance]] into the walking sim's arena as flying pickups (combat.h Arena::spill).
// "abs": true puts it at its own "at" even in a "relative" record (a level's breakable pieces, pieces.h).
struct PBody {
  std::string id, kind, effect;
  nlohmann::json drops;
  float hp = 0, taken = 0; // hp: hits' damage it takes before it breaks (0: hits do nothing); taken: so far
  bool abs = false;
  bool sphere = true, carry = true, asleep = false, broken = false, touching = false, support = false; // support: resting on the world (or on what does) this sub-step
  glm::vec3 p{0}, v{0}, w{0}, half{0.3f}, start{0}, home{0}; // w: spin (rad/s); half: a box's half size; start: the record's "at", home: where setup put it
  glm::quat q{1, 0, 0, 0};
  float r = 0.3f, mass = 1, bounce = 0.5f, friction = 0.5f, roll = 0.4f, breaks = 0, still = 0; // breaks: impact m/s (0 never)
  const Model* model = nullptr;
  glm::vec3 draw_scale{1};
  float draw_lift = 0; // the model's origin is its bottom: half its height in model units
  float inv() const { return asleep || mass <= 0 ? 0.0f : 1.0f / mass; }
  glm::vec3 ext() const { return sphere ? glm::vec3(r) : half; }
};

struct PJoint { int a = -1, b = -1; glm::vec3 to{0}, to_now{0}; float len = 1, breaks = 0; bool rod = false, broken = false; }; // b < 0: hung from `to`
struct PGoal { int body = -1; glm::vec3 at{0}, at_now{0}, size{3, 2, 1}; std::string event = "scored"; }; // body < 0: any body

struct Physics {
  static constexpr int MAX_SUB = 8;
  nlohmann::json spec;
  std::vector<PBody> bodies;
  std::vector<PJoint> joints;
  std::vector<PGoal> goals;
  std::vector<Solid> solids; // the boxes as the walking sim's player meets them (rebuilt every step)
  glm::vec3 hold_to{0};      // where the carried body is drawn to
  float gravity = 15;
  int held = -1, scored = 0, steps = 0;
  double kick_t = 0;
  bool q_was = false, g_was = false;
  std::vector<std::pair<std::string, std::string>> events; // happened in the last step: (event, body id)
  std::string goal_line, doing;                              // the auto-player's goal and what it does now ("" none)

  static std::shared_ptr<Physics> make(const nlohmann::json& rec); // in prepare (off the render thread); null without "physics"
  void setup(Game* g);                              // every body back at its start (with "relative": round the player, on its ground)
  void step(float dt, const PhysEnv& env);          // one fixed step of the bodies alone (no player)
  void tick(Game& g, float dt);                     // a play step: the player's push, keys, carrying, goals, then step
  glm::vec3 bot(Game& g, glm::vec3 want);           // the auto-player: walk behind the ball and kick it, or carry the box, to a goal
  // A vehicle, creature or anything moving: a sphere of radius r at `at` moving at `vel` with `mass` hits the bodies it
  // overlaps this step (pushed out, given the impulse, woken, maybe broken). Returns how many it hit.
  int strike(glm::vec3 at, float r, glm::vec3 vel, float mass);
  bool hurt(Game& g, int i, float dmg);                     // a hit on a body with "hp": true when it broke now
  int hit_in(Game& g, glm::vec3 at, float r, float dmg);    // a blast: every body with "hp" within r
  float shot(Game& g, glm::vec3 from, glm::vec3 dir, float len, float dmg); // the first body with "hp" on the line takes it; its distance (len: none)
  int target(const Game& g, float range, bool money_only) const; // the auto-player: the nearest unbroken body with "hp" (and drops), -1 none
  void smashed(Game& g, const PBody& b);                    // its effect and drops
  int wanted(Game& g) const;                                // the auto-player: the body with "hp" its goal wants broken (-1 none)
  glm::vec3 aim(Game& g, glm::vec3 fallback) const;         // Game::_bot: its path's end (that body), else fallback
  bool kick(int i, glm::vec3 dir, float speed, float lift);
  int nearest(glm::vec3 from, glm::vec3 facing, float reach, bool carry_only) const;
  bool grab(int i);
  void release(glm::vec3 vel);
  int find(const std::string& id) const;
  int awake() const;
  void draw() const;
  nlohmann::json save() const;
  void load(const nlohmann::json& j);
  PhysEnv env(Game& g) const;
  glm::vec3 hold_at(const Game& g) const;
  void wake(PBody& b) { b.asleep = false, b.still = 0; }

private:
  void _contacts(PBody& b, const PhysEnv& env, float h);
  void _pair(PBody& a, PBody& b);
  void _joints();
  void _impact(PBody& b, float speed);
  bool _supported(const PBody& b, const PhysEnv& env) const;
};

void physics_checks();                       // --sim checks (sim.cpp, at the end)
int physics_pic(const std::string& dir);     // --sim physics_pic <dir>: balls, a stack and a carried crate on screen
