#pragma once
// Base boss_phases: a boss fight as data on ANY creature kind, in the block sandbox and the walking sim's combat arena
// (both run the same Mobs). It generalises the old `boss` behaviour (Mobs::_boss now runs this; a kind with only
// "attacks" is one phase of them) and leaves the dragon (behaviour "dragon") exactly as it was. Switched on by a
// record's "bosses" object (absent: nothing changes), each entry a new creature kind made from an existing one:
//   "bosses": {"rot_king": {"kind": "zombie",                  the creature it is made from (model, size, drops)
//      "called": "the rot king", "health": 90, "scale": 1.5,   any trait of the kind can be given here too
//      "at": [x, y, z] | "ahead": 14,                          where it waits (or put it with combat "place")
//      "arena": {"radius": 12},                                shuts round it when you step in, opens when it falls
//      "phases": [{"until": 0.6, "pick": "sequence" | "weighted", "attacks": ["slam", "fan"], "speed": 1,
//                  "after": 0,                                 seconds: the phase also ends on its timer (th06)
//                  "invuln": 2, "summon": [["zombie", 2]], "clear_adds": false, "clear_bolts": true,
//                  "enrage": {"after": 40, "below": 0.15, "speed": 1.5}}, ...],    last phase "until": 0
//      "attacks": {"slam": {"shape": "mark", "at": "player" | "self", "radius": 2.5, "windup": 1.2 (the telegraph),
//                           "damage": 5, "knock": 6, "recover": 1.6 (the opening), "every": 0, "weight": 1,
//                           "range": [0, 30], "no_repeat": true, "guard": false (no damage taken while winding)},
//                  "fan": {"shape": "bolts", "bolts": 5, "spread": 0.2, ...}, "call": {"shape": "summon", "summon": [...]},
//                  any Mobs data attack shape too: "target" (a blow in reach), "area" (round itself), "ranged"},
//      "weak": {"from": "behind" | "any", "during": "recover" | "always", "mult": 2}, "armour": 1,
//      "parts": [{"kind": "slime", "offset": [0, 0, 1.6], "mult": 2, "health": 0, "opens": false}],
//                                                              bodies of several creatures: hits on a part go to the
//                                                              boss (x mult); own "health" breaks it, "opens" gates
//      "grace": 0, "cap": 0, "reset_on_death": true,
//      "reward": [["gold", 5]], "flag": "rot_king_down"}}      given when it falls (+ the kind's drops, "boss_down")
// A creatures.json kind with "behaviour": "boss" may carry the same object as its "boss" trait.
// Events: boss_start (the arena shuts / it is first seen), boss_phase, boss_enrage, boss_down. Stats: "bosses" {name: n}.
#include "sandbox.h"

struct Canvas;

struct Fight { // a boss's (or one of its parts') fight state, on Mob::fight
  int phase = 0, seq = 0;
  double phase_t = 0, invuln = 0, recover = 0, grace = 0;
  bool enraged = false, locked = false, started = false;
  std::string last;                      // the attack used last (no_repeat)
  glm::vec3 home{0}, facing{0, 0, -1};   // the arena's middle; where it faces while it winds up and recovers
  glm::vec3 mark{0};                     // the telegraphed spot of a winding "mark" attack
  float mark_r = 0;                      // its radius (0: nothing marked)
  std::vector<std::string> queue;        // adds still to come, one a step
  std::vector<std::weak_ptr<Mob>> adds, parts;
  std::weak_ptr<Mob> owner;              // a part: the boss it belongs to
  float mult = 1;                        // a part: damage passed on to the boss
  bool opens = false;                    // a part: the boss takes no damage while this part stands
};

namespace Boss {
const Json& spec(const Mob& c);                                    // its "boss" object (null when none)
void kinds(Mobs& m, const nlohmann::json& rec);                    // Mobs::setup: the record's "bosses" made into kinds
void tick(Mobs& m, double dt);                                     // Mobs::update: waiting bosses appear, arenas shut
void think(Mobs& m, MobP& c, double dt, glm::vec3 me, float dist, glm::vec3 to); // Mobs::_boss
bool hurt(Mobs& m, const MobP& c, double& dmg, glm::vec3 from, bool& knock); // Mobs::hurt: false = no damage (invulnerable, a part)
void fallen(Mobs& m, Mob& c);                                      // Mobs::hurt at 0: reward, adds and parts go, arena opens
bool part(const Mob& c);                                           // a part rides its boss: no ground rules
void render(const Mobs& m, GLuint white);                          // the telegraph marks and the shut arena
MobP shown(const Mobs& m, glm::vec3 me, bool encounter_only = false);                           // the boss the bar shows (a boss or dragon within 40 m)
std::vector<float> ticks(const Mob& c);                            // the bar's phase marks (shares of health)
struct Advice { bool on = false; glm::vec3 go{0}, face{0}; bool swing = false; std::string words; }; // go: walk; swing: hit towards face
Advice advise(const Mobs& m, glm::vec3 me, float reach, float range = 40); // the auto-player: read the telegraphs
Json save(const Mobs& m, const Mob& c);                          // Mobs::save, per creature with a fight
void load(Mobs& m, const Json& j);                               // Mobs::load, after every creature is back
std::string choose(Mobs& m, Mob& c, Fight& f, const Json& b, const Json& ph, float dist); // the phase's next attack ("" none ready)
void checks(const nlohmann::json& tmpl);                           // --sim checks (at the end; boss_checks.cpp)
}
int boss_pic(const nlohmann::json& tmpl, const std::string& out); // --sim boss_pic <out.png> (boss_checks.cpp)
