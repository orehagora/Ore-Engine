#pragma once
// Base swimming_deep_water: water as a volume with depth in both worlds. Switched on by a record's "swim" object
// (absent: nothing changes, still sea water stays a floor and lakes stay flat). Every number has its default in
// game/swim.json "defaults"; the record's own keys win:
//   "swim": {"breath": 15, "deep": 6, "deep_max": 8, "creatures": ["fish"],
//            "water":    [{"at": [x, y, z], "size": [x, y, z]}]               fixed levels: boxes of water (top = surface)
//            "currents": [{"at": [x, y, z], "size": [x, y, z], "flow": [x, z]}] the water there carries you (m/s)}
// Where water is: the block sandbox's still and flowing water cells (still water stops being a floor), the endless
// world's lakes (made deep: the drawn ground under them sinks, a flat surface is drawn over), and the record's boxes.
// The swimmer: Dry, Wade (walks slower), Surface (floats head out, bobs to a float depth, jumps out at a bank), Under
// (dives with the crouch or sneak key, Left Ctrl / Left Shift, rises with Space, floats back up when let go, steers with the look pitch in first
// person). Breath runs down while the eyes are under, refills at the surface; at 0 it hurts every second (the walking
// sim without health puts you back on the last dry ground). Bodies (physics.h) and creatures float by their density;
// "aquatic" creatures (game/swim.json kinds, e.g. fish) live in water and never leave it. A "wet" effect is kept on the
// player while in water (when the effects book has it), and water puts out fire. Events: "swam" (each 10 m afloat),
// "dived" (head 2 m under), "drowned"; achievements /ev/swam, /ev/dived; the auto-players dive or swim for them and
// come up for air.
#include "gd.h"
#include "ps1.h"
#include "world.h"
#include <glm/glm.hpp>
#include <map>
#include <memory>
#include <nlohmann/json.hpp>
#include <string>
#include <vector>

struct Game;
struct Sandbox;
struct Mobs;
struct Mob;
struct Bot;
struct PBody;

struct WaterAt { bool any = false; float surface = -1e9f, floor = -1e9f; glm::vec2 flow{0}; }; // the water column at a point

struct Swim {
  enum St { DRY, WADE, SURFACE, UNDER };
  nlohmann::json cfg;                 // game/swim.json defaults under the record's "swim"
  St st = DRY;
  float climb = 0;                    // a bank in the way this moment: the float spring lets the body rise out
  float depth = 0, breath = 15, breath_max = 15, out_t = 0, drown_t = 0, swum = 0, fish_t = 0;
  bool eye_under = false, dive_told = false, jump_was = false, bot_dive = false, diving = false; // diving: the auto-player wants to go down
  int changes = 0;                    // state changes (the checks' flicker count)
  glm::vec3 dry_at{1e30f}, drift{0}, last{1e30f}; // dry_at: the last dry ground stood on; drift: this step's current
  std::vector<std::string> told;      // events from the last step
  std::map<std::string, float> density; // physics kinds' kg/m3 (game/physics.json "density"; else mass over size)
  Mesh sheet;                         // fixed levels' water tops
  GodotRng rng{11};

  ~Swim() { if (sheet.vao) mesh_free(sheet); }
  static std::shared_ptr<Swim> make(const nlohmann::json& rec); // load_record: null without "swim" (reads game/swim.json)
  static nlohmann::json world_spec(const nlohmann::json& rec);    // prepare: the endless world's spec, "deep" added when on
  static void kinds(const nlohmann::json& rec, Json& creatures);  // Mobs::setup: the water creatures added when on
  float num(const char* k) const;
  bool afloat() const { return st == SURFACE || st == UNDER; }
  float speed_mul() const;
  static WaterAt at(const Game& g, glm::vec3 p);
  // One fixed step of the swimmer at `feet` (tall: body height): the state, vertical speed (no gravity of the caller's
  // while afloat), breath. look: the vertical share of the move under water (first person pitch). Returns the damage due.
  int step(float dt, const WaterAt& w, glm::vec3 feet, float tall, glm::vec3& vel, bool up, bool dive, float look);
  // the worlds' hooks
  bool box_step(Sandbox& b, float dt);           // Sandbox::_move: true while afloat (it skips gravity and its jump)
  bool walk(Game& g, float dt, glm::vec3& v);    // Game::_move, the same for the walking sim's body
  void box_bot(Sandbox& b);                      // Sandbox::tick, after the auto-player's controls: dive, come up for air
  glm::vec3 bot(Game& g, glm::vec3 want);        // Game::physics: the walking sim's auto-player, the same
  glm::vec3 aim(Game& g);                        // game.cpp aimed(): water to walk to for /ev/swam or /ev/dived (INF none)
  std::string how(const Game& g, const std::string& how) const; // the walking sim's plan words
  std::string box_plan(const Game& g, const std::string& line) const; // the sandbox's plan line (air first)
  void creatures(Game& g, Mobs* m, float dt);    // water creatures kept round the player
  static bool mob(Mobs& m, Mob& c, double dt);   // Mobs::_move after gravity: floats or swims it (true: in water)
  void buoy(const Game& g, PBody& b, float h, float gravity); // Physics::step: a body in water
  void tint(const Game& g, struct View& v, glm::vec3 eye) const; // main.cpp: the underwater view
  void draw() const;
  nlohmann::json save() const;
  void load(const nlohmann::json& j);
};

int swim_job(Bot& bot, const std::string& aim); // Bot::_for_goal: walk into water, dive or swim (-1: not this aim)
void swim_checks();                            // --sim checks (swim_checks.cpp)
