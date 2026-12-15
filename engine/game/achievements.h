#pragma once
// Achievements: each game type's list is "achievements" on its entry in library/genres.json "bases" (a record's own
// "achievements" replaces it). An entry {"id", "name", "text", "at", "n", "plan"} is earned when the number at "at"
// (a JSON pointer into the sandbox's stats plus {"ev": event tally, "level", "slept", "discoveries", "wins"}) reaches
// n (default 1); an object there is summed, or with "distinct" its keys are counted. Progress is kept per prompt in
// user_file("achievements.json"). Live play (Ach::on from the game worker) and the --sim box_bot / walk runs only:
// the other sims and checks keep their event lines. The auto-players aim at `goal` (the first entry not earned); a walking sim's starting biome counts in /ev/biome here only (no event, so no line changes).
#include <nlohmann/json.hpp>
#include <deque>
#include <string>

struct Game;

struct AchState {
  std::string key; // the prompt the list and progress below belong to
  nlohmann::json list, earned = nlohmann::json::object(), tally = nlohmann::json::object(); // earned: id -> {"by": "bot" | "human"}
  nlohmann::json goal;     // the entry the auto-player aims at (null: none left)
  double t = 0;
  bool dirty = false;
  std::deque<std::string> toasts;
  float toast_left = 0;
};

namespace Ach {
nlohmann::json list(const nlohmann::json& rec);
bool achievable(const nlohmann::json& rec); // every entry has "proven" (the proof tool writes it, never this code)
std::string aim(const Game& g);             // the goal entry's "at" ("" with achievements off or none left)
bool has_list(const Game& g);
bool showing_list(const Game& g);
void list_key(Game& g);
void hear(Game& g);                         // its listener on g.happened (Ach::on, and load_record again: one of it)
void on(Game& g);                           // wrap g.happened once (after ready) to count every event
void tick(Game& g, float delta);            // once a second in play: earn, tell, save; g.ach_goal / ach_plan / ach_have
} // namespace Ach
