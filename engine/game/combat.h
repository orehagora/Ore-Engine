#pragma once
// walking_sim_combat_core: health, hurt, knock back, death and waking up again, hostile creatures, their attacks and
// drops in the walking sim (endless smooth world or a fixed level, any camera). Nothing new is invented: the creatures
// are the block sandbox's Mobs (one AI, game/sandbox/creatures.json traits) and the player's health is its Survival;
// this is only the ground they stand on and the few things a walking sim lacks (where creatures come from, a bare hit,
// drops as counted pickups). Switched on by a record's "combat" object (absent: nothing changes):
//   "combat": {"health": 20, "respawn": [x, y, z] (default the start), "seed": 1,
//              "place": [{"kind": "zombie", "at": [x, y, z]}, ...]     creatures put in a fixed level at its start
//              "spawn": {"kinds": ["zombie"], "every": 4, "cap": 4, "ring": [14, 28]}  an endless world's, round the player
//              "hit": {"damage": 2, "reach": 2.2, "every": 0.45}        the bare hit (F or the left button) a melee base replaces
//              "fight_above": 0.5, "sense": 12                        the auto-player fights above this share of health, else runs
//              "creatures": {...}                                      the sandbox's per-creature overrides, as its "sandbox" spec
//              "drops": {"<kind>" | "any": [[item, fewest, most, chance]]}  pickups that fly out of a killed creature (beside its own)
//              "drop_models": {"money" | item: glb}                    a pickup's model (else the spinning gold box)
//              "magnet": 2.5}                                          m: a landed pickup this near slides to the player
// A "place" entry (or a level's creature piece) may give its own "model", "tint" and "scale" (Mobs::dress).
// Picked-up "money" and the "pack" items go into the pack (pack.h); stats "got" counts every pickup.
// Stats for achievements (a pointer into them, e.g. "/killed"): killed {kind: n}, hurt, deaths, got {item: n}.
#include "sandbox.h"

struct Melee; // melee.h (third_person_melee_combat): the record's "melee"

struct Arena {
  struct Drop { std::string item; int n = 0; glm::vec3 at{0}; double t = 0; glm::vec3 v{0}; }; // v: flying out (0 at rest)
  struct Look { const Model* m = nullptr; float s = 1; };
  Game* game = nullptr;
  nlohmann::json spec;
  Mobs mobs;
  Survival life;
  std::shared_ptr<Melee> melee; // third_person_melee_combat (melee.h): null without the record's "melee"
  FxBook fxbook;          // status effects (effects.h): game/effects.json + the record's "effects"; nothing starts without it
  std::vector<Drop> drops;
  std::map<std::string, Look> drop_looks; // "drop_models", read in prepare
  Json stats = {{"killed", Json::object()}, {"hurt", 0}, {"deaths", 0}, {"got", Json::object()}};
  glm::vec3 home{0};      // where waking up puts you; with the record's "saves" the last continue point's spawn (progress.h)
  std::string _at = "start"; // the continue point home was last moved to
  float daylight = 0;     // no sun rules on a walking sim (no burning, leaving at dawn); a clock base may set it
  bool swing = false;     // the left button held (the game worker)
  std::string doing;      // the auto-player's words for what it does about a creature ("" none near)
  double clock = 0, _hit_t = 0, _spawn_t = 0;
  GLuint white = 0;
  Route _route;           // the auto-player's path to the creature it fights (the record's "nav", paths.h)
  Route _walk;            // the auto-player's path to its goal when the record's "nav" has "bot" (Game::_bot)
  std::shared_ptr<struct SolidGrid> _grid; // the level's boxes on a grid for the creatures' tests (combat.cpp each_solid)

  void prepare(const nlohmann::json& rec); // off the render thread: the creature kinds and their models
  void setup(Game& g);                     // load_record: the player's health, the placed creatures
  void free_all();
  void tick(float delta);                  // one play step, before the body moves
  glm::vec3 bot(glm::vec3 go);             // the auto-player's walk, changed when a creature is near (fights or runs)
  bool strike(glm::vec3 facing);           // the bare hit: the nearest live creature within reach and 60 degrees of facing (else a breakable, physics.h)
  nlohmann::json table(const std::string& kind) const;  // its "drops" list ("any" else; empty)
  void spill(const nlohmann::json& list, glm::vec3 at); // a drops list rolled: pickups fly out from `at`
  MobP place(const nlohmann::json& p);     // a "place" entry (or a trigger's spawn): the creature, in its own look if it gives one
  glm::vec3 gather(glm::vec3 go);          // the auto-player: walk to a pickup near (money or a pack item), else `go`
  glm::vec3 facing() const;
  void respawn();                          // Survival::_wake: back at home with full health
  void render() const;
  // the smooth world for Mobs: the floor under a point (ground or a box top no higher than a step over it), solids
  float floor_at(glm::vec3 p) const;
  void slide(Mob& c, double delta);        // Mobs::_move's body on smooth ground: walls stop it, it rides the ground
  bool hits(glm::vec3 p, float r, float h) const;
  bool clear(glm::vec3 from, glm::vec3 to) const;
  nlohmann::json save() const;
  void load(const nlohmann::json& j);
};

void combat_checks(const nlohmann::json& tmpl); // --sim checks (sim.cpp, at the end); tmpl: the template walking sim's record
int combat_pic(const nlohmann::json& tmpl, const std::string& out); // --sim combat_pic <out.png>: the base on screen (+ <out>_down.png knocked out)
