#pragma once
// Base rpg_character_build: experience and levels, attributes, skills and perks, classes, active abilities on
// cooldowns paid from meters (mana, energy, rage), equipment that changes stats, and a character screen. One system
// for role-playing, class-based shooter and action games, in the block sandbox, the walking sim (with or without
// "combat") and screen mode. Switched on by a record's "character" (absent: nothing changes):
//   "character": {"kit": "starter",                  a whole build from game/character.json "kits" (the record's keys win)
//     "curve": {"base": 10, "per": 5} | {"table": [10, 20, 35]},  points each level takes (the sandbox's own curve by default)
//     "xp": {"/killed": 5, "discoveries": 2},       experience per +1 of a stat ("/..." a pointer into the game's stats) or ui value
//     "points": {"start": 0, "per_level": 1},        points to spend: earned by the highest level reached
//     "attributes": {"might": {"called", "start", "feeds": {"damage": 0.1}}},  per point
//     "per_level": {"health": 1},                    feeds per level reached
//     "skills": {"id": {"called", "cost": 1, "ranks": 1, "needs": ["other"], "level": 2, "feeds": {...}, "gives": "ability"}},
//     "abilities": {"id": {"called", "key": "R", "cooldown": 8, "cost": {"mana": 4}, "heal": 6 | "effect": "haste" |
//                   "strike": {"damage": 6, "radius": 3.5, "effect": "slow"} | "do": "<ui action>", "bot": "hurt" | "foe" | "ready",
//                   "free": true (known from the start)}},
//     "meters": {"mana": {"called": "MANA", "max": 10, "start": 10, "regen": 0.5, "colour": "#4080ff"}},
//     "classes": {"id": {"called", "attributes": {"might": 2}, "skills": ["id"], "bot": [...]}}, "class": "id" (none: chosen at the start),
//     "bot": ["skill or attribute id", ...]}        the auto-player's spending order (first one it can buy)
// Feeds: "damage", "taken", "speed" go into the status effects' stat table (Effects::base, so fx.mul() stacks gear,
// buffs and levels in one place); "health" raises the most health; "<meter>_max" a meter's top.
// Gear: a "pack" item with "gear": {"slot": "hand", "feeds": {...}} is worn by "equip <item>" or the character screen.
// Keys: the key table's "character" (K) the character screen, each ability's key. Ui actions: character, learn <skill>, raise <attr>, use <ability>, xp <n>,
// equip <item>, class <id>. Ui values: level, xp, points, a meter's id, attr:<id>. Events: skill, ability, level_up;
// achievement kinds "/level", "/ev/ability/<id>", "/ev/skill/<id>".
#include "sandbox.h"

// A bar that fills over time and is spent (mana, energy, rage; the stamina base can share it).
struct Meter {
  std::string id, called;
  double v = 0, max = 10, regen = 0;
  std::string colour = "#4080ff";
};

struct CharBuild {
  nlohmann::json spec;
  std::string cls, said;                        // the class taken ("" none yet); what the build did last, for the plan line
  std::map<std::string, int> attrs, skills;     // points spent per attribute, ranks learnt per skill
  std::map<std::string, double> ready;          // ability -> cooldown seconds left
  std::map<std::string, std::string> gear;      // slot -> item worn
  std::vector<Meter> meters;
  std::map<std::string, double> last;           // the xp sources' counts at the last look
  int best = 0, spent = 0, base_hp = 0;         // the highest level reached, points spent, health before feeds
  double look_t = 0;
  bool key_c = false, started = false;
  std::map<std::string, bool> held;
  Survival own;                                  // the level and health when the world has none (plain walking sim, screen mode)

  static void load(Game& g);                     // load_record: g.cb from the record's "character" (null without one)
  Survival& life(Game& g);
  int points() const;
  std::set<std::string> abilities() const;       // the ones known now
  std::string can_learn(Game& g, const std::string& skill); // "" when it can be bought now, else why not
  bool learn(Game& g, const std::string& skill);
  bool raise(Game& g, const std::string& attr);
  bool take_class(Game& g, const std::string& id);
  bool equip(Game& g, const std::string& item);
  std::string can_use(Game& g, const std::string& ability); // "" when it can be used now
  bool use(Game& g, const std::string& ability);
  void refresh(Game& g);                         // feeds summed into the stat table, health and meters' tops
  void tick(Game& g, float delta);               // one play step: xp sources, meters, cooldowns, keys, the auto-player
  void open(Game& g);                            // the character screen
  bool shown(const Game& g) const;               // the character screen (or the class choice) is open
  static std::string note(Game& g, const std::string& plan); // the plan line with what the build does
  static void draw(const Game& g, uint8_t* px, int w, int h); // meters, abilities' cooldowns, the level bar
  nlohmann::json save() const;
  void restore(Game& g, const nlohmann::json& j);
};

void charbuild_checks(const nlohmann::json& tmpl); // --sim checks (charbuild_checks.cpp)
int charbuild_pic(const nlohmann::json& tmpl, const std::string& out); // --sim charbuild_pic <out.png> (+ <out>_screen.png)
