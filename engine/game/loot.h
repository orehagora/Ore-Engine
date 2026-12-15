#pragma once
// Base loot_rarity_generator: random items rolled from drop tables, with rarity tiers, affixes and level bands. A rolled
// item is an ordinary "pack" item (pack.h) with extra data: its id "<base>#<n>" goes into the pack's items with
// "called" (rarity, affixes before, base, affixes after), "colours" (the rarity's), "stack" 1, "price", "sell",
// "gear" {slot, feeds} (worn through charbuild.h, so its feeds reach the stat table) and "loot" {base, rarity, level,
// affixes, score}. Every roll comes from one GodotRng seeded by the record (a seed gives the same loot). Switched on by
// a record's "loot" (absent: nothing changes); numbers default from game/loot.json "defaults", the record's keys win:
//   "loot": {"seed": 1, "per_level": 0.1 (feeds and price grow this share a level over 1), "follow_level": true (the
//            character's level adds to an item's),
//     "rarities": [{"id", "called", "weight", "affixes": n | [lo, hi], "power" (feeds x), "colour", "level" (lowest item level)}],
//     "bases": {"id": {"called", "shape", "slot", "feeds": {"damage": 0.2}, "price", "level": [lo, hi]}},
//     "affixes": {"id": {"called", "at": "before" | "after", "feeds", "slots": [...], "level": [lo, hi], "weight": 1}},
//     "tables": {"<creature kind>" | "any" | "<name>": {"chance": 0.35, "rolls": 1, "level": [lo, hi], "bases": [...],
//                "weights": {"rare": 30}, "money": [lo, hi], "money_chance": 1}}}
// Where loot comes from: a walking sim combat creature's death (its kind's table, else "any"; beside its own drops,
// which are unchanged) leaves the items on the floor, tinted by rarity; walked over they go into the pack. A pack
// pickup {"loot": "<table>"} (a chest) and the ui action "loot <table>" put a roll straight into the pack.
// Events: loot (the rarity's id), so achievements "/ev/loot/<rarity>"; the game's list gains game/loot.json's.
// Not in the block sandbox (its bag holds only items.json items and reads no gear feeds).
#include "sandbox.h"

struct Loot {
  nlohmann::json spec;
  GodotRng rng{1};
  int made = 0;                 // items rolled so far (the next id's number)
  nlohmann::json kept;          // the rolled items' pack entries, put back after a live rebuild or a save
  std::string doing;            // the auto-player's words ("" nothing to do about loot)

  static void load(Game& g);    // load_record, after Pack::load and CharBuild::load: g.loot (null without "loot")
  nlohmann::json table(const std::string& name) const; // the named table, else "any", else null
  std::string roll_item(Game& g, int level, const nlohmann::json& t); // one item into the pack's items (not the bag); its id
  std::vector<std::pair<std::string, int>> roll(Game& g, const std::string& table_name); // a table's whole roll: ids and money
  std::string give(Game& g, const std::string& table_name);  // a roll straight into the pack; the words said
  bool picked(Game& g, const std::string& item, int n);      // an arena drop walked over: true when it was loot
  glm::vec4 tint(const Game& g, const std::string& item) const; // a floor drop's colour (gold for money and others)
  double score(const Game& g, const std::string& item) const;
  void tick(Game& g, float delta);                          // the auto-player wears the best it carries
  glm::vec3 bot(Game& g, glm::vec3 go);                     // the auto-player: loot on the floor, a creature to hunt for it
  nlohmann::json save() const;
  void restore(Game& g, const nlohmann::json& j);
  static nlohmann::json achievements(const nlohmann::json& rec, nlohmann::json list); // Ach::list: game/loot.json's added
};

void loot_checks(const nlohmann::json& tmpl);                    // --sim checks (loot.cpp)
int loot_pic(const nlohmann::json& tmpl, const std::string& out); // --sim loot_pic <out.png>
