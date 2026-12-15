#pragma once
// Base triggers_cutscenes_qte: one trigger-and-action table from the record. A rule waits for its conditions, then runs
// its actions in order; a scripted scene (cutscene) is a named list of the same actions, and a timed button prompt
// (QTE) is one action that branches the list it is in. On only when the record has a "triggers" array (absent: the
// game runs exactly as before). Walking sim (fixed levels and the endless world); see trig_checks for what is proven.
//   "triggers": [{"id": "hall", "when": cond | [cond, ...] (all at once), "do": [action, ...],
//                 "once": true (false: again each time the conditions start to hold), "bot": true (false: the
//                 auto-player never walks to it, a trap)}]
//   cond: {"enter": [x,y,z], "r": 2} (round, 2.5 m tall) or {"enter": [x,y,z], "size": [w,h,d]} (a box round it)
//         {"look": [x,y,z], "within": 15 (degrees), "range": 12, "hold": 0.3 (seconds the eyes stay on it)}
//         {"timer": s, "since": "flag"} (s seconds of play since the level started, or since this base set the flag)
//         {"flag": "name"}  {"not": "name"}  {"counter": "name", "at_least": n}
//         {"event": "use", "what": "lever"} (any game event: use, see, win, checkpoint, killed... and this base's own
//         trigger <id>, scene <name>, scene_end <name>, qte pass|fail; "what" left out: any)
//   action: {"set": "flag"}  {"add": "counter", "n": 1}  {"say": "TEXT", "for": 2}  {"sound": "door"}
//           {"move": "item id", "to": [x,y,z] | "by": [dx,dy,dz], "over": 1}  a placed .glb item (with "id") and its
//           solid box; {"show": id} {"hide": id} (items with "hidden": true start hidden)
//           {"spawn": "zombie", "at": [x,y,z]} a creature (the record's "combat"), else {"spawn": id} shows that item
//           {"camera": {"from": [..], "to": [..], "look": [..], "look_to": [..], "over": 2, "rel": false}}
//             the scripted camera, held until its list ends or {"camera": "off"}; rel: points from the player
//           {"fade": "out" | "in", "over": 0.5}  {"wait": s}  {"scene": "name"}  {"weather": "rain", "hours": 6} (clock.h)
//           {"ambient": "#rrggbb"} changes the scene's fill until reset or another ambient action.
//           {"qte": {"key": "e", "window": 1.5, "presses": 1, "prompt": "PRESS E", "pass": [..] | "scene", "fail": ..}}
//           {"level": "game key"} (another record of the library, straight into play)  {"win": true}  {"quest": "id"} (quest.h)
//   "scenes": {"name": {"steps": [action, ...], "lock": true, "skip": true}} (or just the list): a locked scene holds
//             the player and the idle takeover, shows black bars; Enter/Space skips a skippable one up to its prompt
//   "bot_react": 0.35  seconds the auto-player takes to press a timed prompt (and 0.12 s between presses)
// Flags live in Progress's store (progress.h) when the record has "saves", else here (flag / set_flag below).
#include <nlohmann/json.hpp>
#include <glm/glm.hpp>
#include <map>
#include <set>
#include <string>
#include <vector>

struct Game;

struct TrigState {
  struct Thing { int item = -1, solid = -1; glm::vec3 origin{0}, at{0}, solid_home{0}; bool shown = true, hidden0 = false; };
  struct Move { std::string id; glm::vec3 from, to; float t = 0, over = 1; };
  nlohmann::json rules, scenes;
  std::vector<float> held;                  // per rule: seconds its look condition has held
  std::set<std::string> fired, on, skip; // on: once-false rules holding now (flags: the Game's store, game.h)
  nlohmann::json counters = nlohmann::json::object(), set_at = nlohmann::json::object();
  std::map<std::string, Thing> things;      // record items by "id"
  std::vector<Move> moves;
  std::vector<std::pair<std::string, std::string>> heard, hearing; // game events of the last step, of this one
  nlohmann::json runs = nlohmann::json::array(); // running lists: {id, steps, pc, wait, scene, lock, skip, cam, blocked}
  nlohmann::json qte;                       // the timed prompt showing (null: none)
  nlohmann::json cam;                       // the scripted camera (null: the game's own)
  std::string caption_line;                 // full timed say action, also used to distinguish it from HUD prompts
  float caption_duration = 0;
  float t = 0, fade = 0, fade_to = 0, fade_speed = 0, lead = 0, aim_t = 0, react = 0.35f;
  int next = 0;
  std::string target;                       // what the auto-player walks to (a rule's place) or "" none
  glm::vec3 target_at{0};
  glm::vec3 base_ambient{0}, ambient{0};
  bool fast = false, looking = false;       // fast: a skip runs the rest at once; looking: the auto-player stands to look
};

struct Trig {
  static void setup(Game& g);            // load_record, after Progress::setup: on or off by the record's "triggers"
  static void start(Game& g);            // _reset, before Progress::start: every rule armed, items back in place
  static void tick(Game& g, float dt);   // a play step, before the body moves
  static void frame(Game& g, float dt);  // a drawn frame: the scripted camera's in-between
  static bool locked(const Game& g);     // a locked scene runs: the body stands still, no idle takeover
  static bool camera(const Game& g, glm::mat4& out); // main.cpp camera(): the scripted camera when one is on
  static glm::vec3 aim(Game& g, glm::vec3 goal);      // the auto-player: a rule's place first, else goal
  static std::string plan(const Game& g);            // "" or what the auto-player does about this base now
  static bool flag(const Game& g, const std::string& f);   // the one flag store (Progress's when it is on)
  static void set_flag(Game& g, const std::string& f);
  static bool test(Game& g, const nlohmann::json& cond, size_t slot, float dt); // one condition of the table for another base (quest.h); slot: its own look hold
  static void run_steps(Game& g, const nlohmann::json& steps);                        // an action list of the table, run as a rule's
  static nlohmann::json dump(const Game& g);          // a live rebuild keeps the moment
  static void undump(Game& g, const nlohmann::json& j);
  // inside triggers.cpp (they reach the game's private parts: its map, the level asked for)
  static void apply(Game& g, TrigState::Thing& t, bool remap);
  static void act(Game& g, TrigState& s, size_t k, const nlohmann::json& a);
};

void trig_checks(const nlohmann::json& mover, const nlohmann::json& cam); // --sim checks: demo records in the scratch library
void trig_world_check(nlohmann::json walking_sim_rec);                     // --sim checks: the endless world
