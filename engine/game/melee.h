#pragma once
// third_person_melee_combat: an action-combat move set on top of walking_sim_combat_core (combat.h) for the walking sim
// (endless world or fixed levels, any camera; with the record's "orbit" the lock-on target is what you swing at).
// Switched on by a record's "melee" object next to its "combat" (absent: nothing changes). game/melee.json holds every
// number; the record's "melee" is merged over it:
//   "weapon": "sword"                      the one in hand; "weapons": {id: {reach, speed (time divisor), damage, poise,
//                                          "model" (a glb drawn in hand, third person; "tints", "length" m), (breakables too: physics.h)
//                                          "light": [moves of the string, the last is the finisher], "heavy": move}}
//   a move: {wind, active, recover, arc (degrees swept across the active time), mult (x damage), poise (x weapon poise),
//            stamina, lunge (m/s forward while winding)}
//   "stamina" {max, regen /s, wait s after a spend, guarding x regen}   (see spend() below)
//   "poise" {max, regen /s, stagger s}     the player's: creature hits take "poise_dmg"; at 0 a stagger
//   "guard" {max, regen, wait, arc, chip (share of damage still taken), per_damage (guard lost per damage point), walk
//            (x speed while guarding), break (stagger s when the guard runs out), back_at (share it must refill to)}
//   "parry" {window (s after raising the guard), stagger (s the attacker reels), riposte (x the next hit on it)}
//   "backstab" {arc (the cone behind a creature's facing), mult, stagger}; "punish": x damage in a creature's recovery; "knock": share of the bare hit's push
//   "dodge" {secs, iframes [from, to], speed m/s, stamina}; "attack_walk" x speed while swinging; "chain_reset" s
//   "foe": how hostile creatures without data "attacks" fight: {windup (the telegraph: it stands and swells), active,
//          recover (the punish window: it stands, cannot block or turn), every, reach, arc, poise, poise_dmg, string
//          (swings in a row), gap (windup between them), turn (rad/s), parryable, damage (default the kind's),
//          block {chance when you start a swing in front of it, secs, guard, regen}};  "foes": {kind: overrides}
//   "bot" {defend: dodge | block | parry, fight_above (share of health)}
// Keys (the human, the key table "hit", "heavy", "block", "dodge"): F or the left button light, H heavy, C held guard
// (raised just before a blow lands: a parry), Left Alt dodge. Creatures with data "attacks" (tallerman, boomer) keep their own swings; every creature blow still meets the
// player's dodge, guard and parry (Survival::hurt), and every creature has poise.
// Stagger is the status-effect stun (effects.h kind "stagger", added to the arena's book): a staggered creature or
// player does nothing until it ends.
// Stats for achievements (record pointers "/melee/<name>"): hits, punished (hits in a creature's recovery), dodged,
// blocked, parried, ripostes, backstabs, staggers (creatures staggered), guard_breaks, finishers.
#include "combat.h"
#include <map>

struct MeleeMove { float wind = 0.12f, active = 0.14f, recover = 0.28f, arc = 110, mult = 1, poise = 1, stamina = 15, lunge = 0; };
struct MeleeWeapon { float reach = 2, speed = 1, damage = 4, poise = 8, model_s = 1; std::vector<MeleeMove> light; MeleeMove heavy; const Model* model = nullptr; };
struct MeleeFoe {   // how a creature kind fights (the "foe" defaults with its "foes" entry over them)
  float windup = 0.7f, active = 0.15f, recover = 1, every = 1.2f, reach = 1.9f, arc = 100, poise = 20, poise_dmg = 12, gap = 0.3f, turn = 5, damage = -1, stagger = 1.2f;
  float block_chance = 0.3f, block_secs = 0.9f, guard = 14, guard_regen = 4;
  int string = 1;
  bool parryable = true;
};

struct Melee {
  struct In { bool light = false, heavy = false, block = false, dodge = false; };
  struct Foe {      // one creature's fight state
    std::string phase = "idle"; // idle, wind (the telegraph), live (its blade can land), recover (the opening)
    float t = 0, cd = 0, poise = 0, guard = 0, guard_t = 0, riposte_t = 0;
    int swing = 0;
    bool hit = false, seen = false;
    glm::vec3 face{0, 0, 1};
  };
  Json cfg;
  MeleeWeapon weapon;
  std::string weapon_id;
  // the player
  float stamina = 100, stamina_max = 100, _rest = 0;
  float poise = 30, guard = 40, guard_up = -1, _guard_rest = 0; // guard_up: s since the guard was raised (<0 down)
  bool broken = false;
  int chain = -1;               // the light string's move now (-1 none)
  bool heavy = false;           // the move now is the heavy one
  float mt = -1, _since = 9;    // s into the move (<0 none); s since the last move ended
  glm::vec3 mface{0, 0, -1};    // the move's facing, fixed when it starts
  std::vector<const Mob*> struck; // one hit per creature per move
  std::vector<int> struck_bodies; // ... and per breakable body (physics.h)
  bool bot_swing = false;       // the auto-player's light swing at a breakable (Physics::bot), taken by the next tick
  In queued;                    // a press during a move, done when it may chain
  float dodge_t = -1;           // s into a dodge (<0 none)
  glm::vec3 dodge_dir{0};
  In bot_in, _was;              // the auto-player's presses this step; the human's held keys last step
  MobP bot_target;
  // creatures
  std::map<const Mob*, Foe> foes;
  std::map<std::string, MeleeFoe> kinds;
  const Mob* _by = nullptr;     // the creature whose blow is being taken now
  bool _by_parryable = true;
  GodotRng rng{7};

  void prepare(Arena& a, const nlohmann::json& rec); // Arena::prepare (a file read: off the render thread)
  void setup(Arena& a);
  void wield(const std::string& id);                 // another base (a bag, a pickup) changes the weapon
  // The stamina meter in one place: spend n if any is left (the last action may take it below 0), false when empty.
  // With the record's "stances" on, the stances' meter is the one spent (Stance::spend: refused when short).
  bool spend(float n);
  struct Stance* stance = nullptr;                   // the game's stances (stance.h; null: this meter)
  void tick(Arena& a, float dt);                     // Arena::tick, instead of the bare hit
  glm::vec3 steer(Arena& a, glm::vec3 want);   // Game::physics: the walk during a dodge, a swing, the guard
  bool take(Arena& a, int& dmg, glm::vec3 from);     // Survival::hurt: false = no damage (dodged, blocked, parried)
  bool foe(Arena& a, MobP& c, double dt, glm::vec3 me, float dist); // Mobs::_think: true = it fought this step
  glm::vec3 bot(Arena& a, glm::vec3 go);             // Arena::bot: the auto-player's duel
  void stagger(Arena& a, const MobP& c, float secs);
  const MeleeFoe& kind(const Mob& c);
  Foe& state(const Mob& c);
  bool dodging() const;
  bool busy() const { return mt >= 0 || dodge_t >= 0; }
  const MeleeMove* now() const { return mt < 0 ? nullptr : heavy ? &weapon.heavy : &weapon.light[chain]; }
  void hud(const Game& g, uint8_t* px, int w, int h) const; // hud.cpp arena_ui: stamina and guard bars over the hearts
  void render(const Arena& a) const;                 // the weapon's model in hand (Arena::render): swept through a move; at rest when no gun is out

private:
  void _start(Arena& a, bool heavy_move);
  void _sweep(Arena& a, float t0, float t1);
  void _hit(Arena& a, const MobP& c);
  void _stagger_me(Arena& a, float secs);
  glm::vec3 _aim(const Arena& a) const;
  void _count(Arena& a, const char* k);
};

void melee_checks(const nlohmann::json& tmpl);                   // --sim checks (sim.cpp, at the end)
int melee_pic(const nlohmann::json& tmpl, const std::string& out); // --sim melee_pic <out.png>
