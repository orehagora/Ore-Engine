#pragma once
// Base checkpoints_and_saves: continue points and respawning at them, per-level flags (taken items, anything a base
// names), save slots and save rules, for the walking sim's fixed levels and endless world. The block sandbox keeps its
// own save (sandbox_world.cpp). On only when the record has a "saves" object (absent: the game runs exactly as before):
//   "saves": {"slots": 1, "rule": "checkpoint" | "anywhere" | "point", "radius": 1.5, "keep": ["flags", "world"],
//             "at_gates": false}
//   rule: checkpoint = every continue point saves; anywhere = also the pause menu's SAVE NOW; point = only continue
//   points with "save": true (a desk, a radio: the item's model says which) save.
//   keep: the parts a death does NOT roll back to the continue point (things finished stay finished).
//   at_gates: an endless world's found gate becomes the continue point.
// Fixed-level items: "checkpoint": "<name>" (or true: named by its id), "save": true, "spawn": metres in front of it
// along its "yaw" where you come back (1.5); "take": true is picked up on touch and stays taken (flag = its "id", else
// <glb>@x,z). Saves live in user_file("levels.json") beside the level reached, under "#saves" -> chain -> slots.
//
// WHAT A CHECKPOINT RESTORES is a list of parts. A later base adds its own state with ONE call (any .cpp, e.g. at
// static init):  Progress::part("health", get, put);  get returns the state as json; put(g, j, died) puts it back
// (died: a respawn after a death or fall; false: a slot loaded). Touching a continue point (or a save) snapshots every
// part; a death puts every part back from it except those in "keep"; loading a slot puts every part back.
// Built in: "player" (where you stand and look), "flags", "world" (an endless world's used things and found gates).
#include <nlohmann/json.hpp>
#include <glm/glm.hpp>
#include <functional>
#include <map>
#include <set>
#include <string>
#include <vector>

struct Game;

struct ProgState {
  struct Point { std::string name; glm::vec3 at, spawn; float yaw; bool save; };
  struct Take { std::string id, name; glm::vec3 at; int item; }; // item: index in Game::level.items (-1: not drawn)
  nlohmann::json cfg;                 // the record's "saves"
  std::vector<Point> points;
  std::vector<Take> takes;
  std::string at = "start";           // the continue point reached
  nlohmann::json snap;                // every part as it was there
  std::set<std::string> reached, skip; // the flags are the Game's (game.h g.flags), saved here as the part "flags"
  nlohmann::json file;                // levels.json "#saves"[chain]: {"last", "n", "slots": [slot or null]}
  nlohmann::json pending;             // a slot to put back once its level is up
  int slot = 0, deaths = 0;
  size_t gates = 0;
  float autosave_every = 0, autosave_age = 0;
  float since = 99, aim_t = 0, hide_t = 0; // since: seconds since the last respawn (a creature base: no births near you for 2 s)
  bool started = false;
  std::string target;                 // what the auto-player walks to before the goal ("" none)
  glm::vec3 target_at{0};
  int autosave_slots = 1;
  bool autosave_on_leave = false, manual_only = false;
  std::map<std::string, std::set<std::string>> autosave_events;
  bool autosave_pending = false;
};

struct Progress {
  static constexpr float FADE = 0.4f; // the black after a respawn
  using Get = std::function<nlohmann::json(Game&)>;
  using Put = std::function<void(Game&, const nlohmann::json&, bool died)>;
  static bool part(const std::string& name, Get get, Put put); // THE call a later base makes (returns true for static init)
  static void died(Game& g, const std::string& why);          // a later base's death: back to the continue point
  static bool flag(const Game& g, const std::string& f);
  static void set_flag(Game& g, const std::string& f);
  // the hooks in game.cpp / hud.cpp
  static void setup(Game& g);           // load_record, before _reset: on or off by the record
  static void hear(Game& g);
  static void start(Game& g);           // end of _reset: the level's start is the first continue point
  static void autosave(Game& g, float dt); // screen mode can reach this without a world movement step
  static bool flush_autosave_event(Game& g);
  static void save_before_leaving(Game& g);
  static void tick(Game& g, float dt);  // physics in play, after the move
  static std::string save_now(Game& g); // the pause menu's SAVE NOW
  static std::vector<std::string> menu(const Game& g);
  static std::string resume(Game& g, const std::string& item); // CONTINUE / SLOT n: the level to load ("" = put back here)
  static void fresh(Game& g);           // NEW GAME: a new slot (the first empty, else the oldest)
  static glm::vec3 aim(Game& g, glm::vec3 goal); // the auto-player: a continue point or item to take first, else goal
  static std::string plan(const Game& g);        // "" or the auto-player's plan line while this base leads it
  static void bot_again(Game& g);                // after a respawn: the auto-player's map, path and stuck watch start again
  static nlohmann::json dump(const Game& g);     // a live rebuild keeps the moment
  static void undump(Game& g, const nlohmann::json& j);
  // roguelike_run: every part but those in `skip` as it is now (what a floor hands to the next), and putting such a set back
  static nlohmann::json parts_now(Game& g, const std::set<std::string>& skip);
  static void parts_put(Game& g, const nlohmann::json& j);
};

void progress_checks(const nlohmann::json& mover, const nlohmann::json& cam); // --sim checks: the demo records in the scratch library
void progress_gate_check(nlohmann::json walking_sim_rec);                     // --sim checks: the endless world
