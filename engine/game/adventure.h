#pragma once
// Base adventure_interaction: look, take, use an item on a target, combine two items, present evidence and read a
// document at hotspots placed in the level. No second system: items are the record's "pack" items (pack.h, key items
// included), what a use or a present DOES is a trigger action list (triggers.h: set a flag, show or move a thing, say,
// open a scene, win), the flags are the one flag store. Walking sim only (the block sandbox has its own bag).
// On only with the record's "adventure" object (and "pack"; absent: nothing changes). Every text and number is data:
//   "adventure": {"reach": 2.2,                                          metres from a spot that the key and the bot act
//     "spots": [{"id": "desk", "name": "DESK", "at": [x, y, z], "r": 2, "look": "text", "read": "document text",
//                "take": "item" | {"item": "x", "n": 1},               goes into the bag; the spot (and the placed
//                                                                       model with the same "id") is gone
//                "use": {"key": [actions] | {"do": [actions], "say": "text", "keep": false}},   item used on it
//                "present": {"photo": [actions] | {...same...}},         evidence shown to it (a person, a witness)
//                "needs": "flag"}],                                       only there once the flag is set
//     "recipes": [{"a": "rope", "b": "hook", "gives": "grapple", "say": "text"}],  two items made one (both used up
//                unless "keep": true); a key item is held once
//     "no": "Nothing happens."}                                          the reply to a try that does nothing
// The player: / (key "examine") acts on the nearest spot in reach (take it; else use a carried item that has a rule
// there; else present one; else read; else look); with the cursor base, a right-click on a spot does the same. A
// parser: Adv::command(g, "look at desk" | "take key" | "use key on door" | "combine rope with hook" | "present photo
// to clerk" | "read note"); the reply is also said on screen. The auto-player takes, combines, uses and presents what
// its goal needs, then looks at the rest, and says so in its plan.
// Events (and achievements /ev/examine /ev/read /ev/use /ev/combine /ev/present /ev/got): "what" is the spot (or the
// made item); trigger rules may wait for {"event": "use", "what": "door"}.
#include <glm/glm.hpp>
#include <nlohmann/json.hpp>
#include <memory>
#include <set>
#include <string>
#undef near // windows.h defines near and far as nothing

struct Game;

struct Adv {
  nlohmann::json spec;
  std::set<std::string> gone, looked, done; // spots taken; spots looked at; "item>spot" rules done
  std::string last, doing;                   // the last reply; the auto-player's words
  float cool = 0;
  bool _press = false;

  static std::shared_ptr<Adv> make(const nlohmann::json& rec); // null without "adventure" + "pack" (or in the block sandbox)
  void setup(Game& g);
  void tick(Game& g, float dt);                    // the key, the cursor's right-click, the auto-player's acts
  std::string command(Game& g, const std::string& text); // the parser; returns (and says) the reply
  bool look(Game& g, const std::string& id), read(Game& g, const std::string& id), take(Game& g, const std::string& id);
  bool use(Game& g, const std::string& item, const std::string& id), present(Game& g, const std::string& item, const std::string& id);
  bool combine(Game& g, const std::string& a, const std::string& b);
  bool act(Game& g, const std::string& id);        // the key's choice of the above
  int near(const Game& g, float reach = -1) const; // index of the nearest spot in reach (-1 none)
  const nlohmann::json* spot(const std::string& id) const;
  bool here(const Game& g, const nlohmann::json& s) const; // not gone and its "needs" flag set
  glm::vec3 aim(Game& g, glm::vec3 goal);          // the auto-player: the spot its next step is at (else goal)
  nlohmann::json save() const;
  void load(const nlohmann::json& j);
  void _say(Game& g, const std::string& t);
  bool _rule(Game& g, const nlohmann::json& table, const std::string& item, const std::string& id, const char* event);
};

nlohmann::json adventure_achievements(const nlohmann::json& rec, nlohmann::json list); // Ach::list: + look, use, combine, present ones
void adventure_checks(const nlohmann::json& tmpl);                                   // --sim checks (adventure_checks.cpp)
