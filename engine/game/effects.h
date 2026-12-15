#pragma once
// Status effects (base `status_effects`): timed conditions on anything with health, from data only. Kinds live in
// game/effects.json "kinds" (a record's "effects" "kinds" add or replace some); a record's "effects" says what gives
// them (creature bites, items eaten or swung, blocks stood in). With no such data nothing ever starts, so old records
// play exactly as before.
//
// A kind: "hp" points per pulse (-1 poison, +1 healing) every "every" s for "secs" s ("pct": hp is a fraction of max
// health, at least 1; "grow": hp added after each pulse; "floor": never takes health below it), or "stat" + "mag" held
// while it lasts ("speed", "damage", "taken" add to a 1.0 multiplier; "stun" > 0 = cannot act). "stack": refresh |
// add (stacks up to "max_stacks", the level multiplied) | extend | independent; "group": one kind of a group at a
// time (the newest wins); "then_immune": s of immunity after it ends (no stun-lock); "cured_by": tags ("water",
// "cure") or "all"; "tag": what an immunity names besides the id; "harm": a bad one (the screen tints, the auto-player
// cures it); "tint" colour; "flames": a creature shows flame boxes.
//
// Turn games: call tick(1.0) once a turn with secs and every in turns.
// Any world: an owner keeps one Effects, sets `book`, calls tick on its fixed step with its health, multiplies its
// speed / damage / damage taken by mul(), skips acting while !can_act(), and calls clear() when it dies.
#include "gd.h"
#include <functional>
#include <map>
#include <string>
#include <vector>

struct FxKind {
  std::string id, stat, stack = "refresh", group, tag, tint = "#ffffff";
  double hp = 0, mag = 0, every = 1, secs = 5, floor = 0, grow = 0, then_immune = 0;
  int max_stacks = 1;
  bool pct = false, harm = false, flames = false;
  std::vector<std::string> cured_by;
};

struct FxBook {
  std::map<std::string, FxKind> kinds;
  Json cfg = Json::object(); // the record's "effects": items, creatures, blocks, player
  void load(const nlohmann::json& rec);           // game/effects.json + rec["effects"] (a file read: load at loading time)
  void add(const std::string& id, const Json& k);
  const FxKind* kind(const std::string& id) const { auto it = kinds.find(id); return it == kinds.end() ? nullptr : &it->second; }
};

struct Effects {
  struct Inst { std::string kind, from; double hp = 0, mag = 0, left = 0, pulse = 0, applied = 0; int stacks = 1; };
  const FxBook* book = nullptr;
  std::vector<Inst> live, queued;                 // queued: applied while ticking, merged at the next tick
  std::map<std::string, double> sum, guard;       // sum: stat -> total of what is live; guard: kind -> immune s left
  std::vector<std::string> immune;                // kind ids or tags this owner never takes
  std::map<std::string, double> base;             // rpg_character_build: attributes, levels, skills and gear (charbuild.h); kept through clear()
  bool ticking = false, cleared = false;

  bool empty() const { return live.empty() && queued.empty(); }
  // A spec: "poison", or {"kind", "secs", "mag" | "hp"} overriding the kind's. false: unknown, immune or guarded.
  bool apply(const Json& spec, const std::string& from = "");
  std::vector<std::string> cure(const std::string& tag); // the kinds removed (tag: an id, a cured_by tag, "all", "harm")
  void clear();
  // hp, max_hp: the owner's health now; change(+heal / -harm) gets each pulse's whole amount, already kept above floor
  // and under max. Stops at once when the owner dies (change makes hp 0) or clears it.
  void tick(double dt, double hp, double max_hp, const std::function<void(double)>& change);
  double get(const std::string& stat) const { auto it = sum.find(stat), b = base.find(stat); return (it == sum.end() ? 0.0 : it->second) + (b == base.end() ? 0.0 : b->second); }
  double mul(const std::string& stat) const;      // 1 + sum, clamped (speed 0.1..3, others 0..10); exactly 1 with none
  bool can_act() const { return get("stun") <= 0; }
  bool flames() const;
  const Inst* worst() const;                      // the harmful one with the most time left (nullptr: none)
  Json save() const;
  void load(const Json& j);             // the sums rebuilt from what is live, never read back

private:
  void _merge(Inst in);
  void _set_level(Inst& e);
  void _drop(size_t i);
};

// The block sandbox's hooks (effects.cpp), each a line where it is called. The creature ones take Mobs, so they work
// in the walking sim's arena too (combat.h; no blocks there to stand in).
struct Sandbox;
struct Mob;
struct Mobs;
struct Survival;
namespace Fx {
void player_tick(Sandbox& b, double dt);                        // Survival::tick, alive and awake
void life_tick(Survival& life, double dt);                       // the pulses on a player's health (player_tick; the arena's Survival::tick)
int mob_tick(Mobs& m, Mob& c, double dt);                        // Mobs::update before _think: 0 as before, 1 stunned, 2 fell
void own(Mobs& m, Mob& c);                                     // a creature's effects: the book and its immunities (once)
void hit_player(Mobs& m, const Mob& c, const Json* attack);    // a creature's blow landed on the player
void hit_mob(Sandbox& b, Mob& c, const std::string& item);       // the player's blow (item in hand) landed on a creature
void ate(Sandbox& b, const std::string& item);                   // the player ate it
bool eats_full(const Sandbox& b, const std::string& item);       // an effect food may be eaten at full hunger
std::string cure_for(const Sandbox& b, std::string* what = nullptr); // a carried food that cures a harmful effect on the player ("" none)
// Damage types: a hit's type (an attack's "type", else the creature kind's, else the record's effects.creatures.<name>
// "type"; the player's: effects.items.<item> "type", the walking sim's combat.hit "type") multiplies the damage by the
// target's "taken_<type>" stat: data "taken": {"fire": 2} (weak) / 0.5 (resists) / 0 (immune) on a creature kind,
// effects.creatures.<name> or effects.player; any status effect kind with "stat": "taken_<type>" changes it too.
std::string type_of(const Mobs& m, const Mob& c, const Json* attack);
std::string item_type(const Sandbox& b, const std::string& item);
double taken(Mobs& m, Mob& c, const std::string& type);         // 1 for no type; event "weak_hit" when over 1
void resist(Effects& fx, const Json& who);                       // who's "taken" into fx.base (the player's at setup)
void checks();                                                   // --sim checks
} // namespace Fx
