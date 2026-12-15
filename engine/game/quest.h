#pragma once
// Base quest_mission_engine: quests and missions as data, built on the trigger table (triggers.h): an objective is a
// trigger condition (or one of the kinds below), every list of actions is a trigger action list, flags are the one store.
// On only when the record has a "quests" array (absent: nothing changes). Walking sim (fixed levels and the endless
// world); see quest_checks for what is proven.
//   "quests": [{"id": "rats", "name": "RAT CELLAR", "main": true (false: a side quest), "needs": ["intro"] (quests done first),
//               "start": cond | [cond, ...] (all at once; absent: as soon as its needs are done; or the trigger action {"quest": "rats"}),
//               "stages": [{"id": "s1", "text": "CLEAR THE CELLAR", "any": false (true: one objective ends the stage),
//                           "time": 90 (seconds, else the quest fails), "next": "s3" | "done", "do": [actions],
//                           "choice": {"text": "SPARE HIM?", "options": [{"id": "spare", "text": "SPARE", "next": "s2", "do": [..], "bot": true}]},
//                           "objectives": [objective, ...]}],
//               "reward": {"money": 20, "items": {"tonic": 1}, "xp": 50}  (money and items into the record's "pack"; xp as event xp <n>
//                          and into the ui var "xp" when the record has one), "do": [actions when done], "fail_do": [actions],
//               "retry": false (true: after failing it can start again), "fail_on_death": false,
//               "mission": {"briefing": "TEXT", "secrets": ["flag", ...], "grade": [{"grade": "S", "time": 60, "kills": 5,
//                           "hurt": 0, "secrets": 2}, ...] (the first whose limits all hold; time and hurt at most, kills and
//                           secrets at least), "else": "C"}  a briefing panel first, a results screen with the grade at the end}]
//   objective: {"text": "DEFEAT 3 RATS", "n": 3, "optional": true, "fail": true (holding it fails the quest), "next": stage id
//               (the branch it takes), "at": [x,y,z] (where the auto-player goes), "bot": false} plus one of
//      {"event": "use", "what": "lever"} counted (any game event)    {"defeat": "zombie"} creatures killed (record "combat")
//      {"boss": "the warden"} event boss_down                         {"have": "gem"} items held (record "pack")
//      {"talk": "mira", "at": [x,y,z], "r": 2.5} event talk (a dialogue base), or walking up to "at" without one
//      {"survive": 30} seconds into the stage                        any trigger condition: enter, look, timer, flag, not, counter
//   "quest_hud": {"at": [-4, 12] (negative: from the right / bottom), "marker": true}; the log opens on the key table's "quest_log" (J)
// Events: quest_start <id>, stage <id>/<stage>, objective <id>/<n>, choice <option id>, quest <id>, quest_failed <id>,
// grade <letter>, xp <n>, talk <name>. A done quest sets the flag "quest_<id>" (doors and triggers can wait for it).
// Achievement kinds: "/ev/quest" (n quests), "/ev/quest/<id>", "/ev/grade/S".
#include <nlohmann/json.hpp>
#include <glm/glm.hpp>
#include <string>
#include <utility>
#include <vector>

struct Game;

struct QuestState {
  nlohmann::json list;                       // the record's "quests"
  nlohmann::json st = nlohmann::json::object(); // per quest id: {"state": locked|open|brief|active|done|failed, "stage", "t", "st", "obj": [{"n", "base", "done"}], "kills", "hurt", "died", "next"}
  nlohmann::json hud = nlohmann::json::object();
  std::string tracked;                       // optional player-selected active quest
  std::string why;                           // what the auto-player does about the quests now
  bool log_key = false;
};

struct Quest {
  static void setup(Game& g);              // load_record, after Trig::setup: on or off by the record's "quests"
  static void start(Game& g);              // _reset: every quest back to its start
  static void tick(Game& g, float dt);     // a play step, after Trig::tick
  static void begin(Game& g, const std::string& id); // start a quest now (the trigger action {"quest": id})
  static std::vector<std::string> log(const Game& g); // the quest log's order: active main, active side, open, done, failed
  static glm::vec3 aim(Game& g, glm::vec3 goal);      // the auto-player: the current objective's place, else goal
  static std::string plan(const Game& g, const std::string& now); // "" or the line the current objective leads
  static void draw(const Game& g, uint8_t* px, int w, int h);     // the tracker and the marker (hud_draw)
  static nlohmann::json dump(const Game& g);
  static void undump(Game& g, const nlohmann::json& j);
};

void quest_checks(const nlohmann::json& walking_sim_rec); // --sim checks: demo records in the scratch library
