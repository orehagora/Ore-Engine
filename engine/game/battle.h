#pragma once
// Base turn_based_battle_loop: a party against enemies on the effect interpreter's units (abilities.h, no second
// effect system). Each round every living unit takes a turn, fastest first (val "speed"; ties in unit order): its
// statuses tick (Abl::turn_start), then it has "actions" actions (default 1). A unit of the player's side picks from
// a panel of commands (its "skills" pile: ability ids) and then a target; any other side is the AI. The AI and the
// auto-player pick the same way: every command on every target simulated (Abl::score), the best kept. The panel's
// text is the battle screen (each unit's health, shield and statuses, the last things done); a side with nobody
// standing ends it: a results panel (or the game-over screen) and the record's "win" / "lose" ui actions.
//
// Record "battle": {"start": true (at load; false: Battle::start, e.g. the party's encounters), "actions": 1,
//   "commands": "skills", "side": 0, "pace": 0.5 (seconds the AI waits before acting), "end": "results" |
//   "game_over" (default: game_over in screen mode), "win": ui actions, "lose": ui actions}
// A def's "aim": "foe" (default) | "ally" | "none" (self or every target: no target list).
// Ui vars "battles_won", "battles_lost", "rounds"; events "battle_won", "battle_lost". Achievement kind
// "/vars/battles_won". Without "battle" (and "cards", "tactics", "party") nothing changes.
#include <nlohmann/json.hpp>
#include <memory>
#include <string>
#include <vector>

struct Game;

struct BattleCmd {
  std::string text, right, kind = "ability", id; // kind: ability | end (and what other bases add: move, catch)
  bool on = true;
};

struct BattlePhaseSnapshot;
struct BattleMoveUndo;

struct BattleState {
  nlohmann::json spec;
  std::string phase = "idle"; // idle | turn | over
  std::vector<int> order;     // this round's units, fastest first
  int at = -1, round = 0, acts = 0, side = 0;
  double wait = 0;
  size_t mine = 0;                // the ui panel count with ours at the bottom of them (0: none open)
  std::vector<std::string> lines; // the last things done, for the screen
  bool won = false;
  bool player_phase = false;
  int ally_count = 0;
  std::vector<int> ally_actions;
  std::vector<bool> ally_moved;
  std::shared_ptr<BattlePhaseSnapshot> phase_start;
  std::vector<std::shared_ptr<BattleMoveUndo>> move_undo;
  int resets_left = 0;
};

namespace Battle {
void setup(Game& g);        // load_record, after Abl::setup
void start(Game& g);        // a battle with the effect world's units as they stand
void tick(Game& g, float dt);
int unit(const Game& g);    // whose turn (-1: none)
std::vector<BattleCmd> commands(Game& g, int u);
bool needs_target(const Game& g, const BattleCmd& c);
std::vector<int> targets(Game& g, int u, const BattleCmd& c);
void act(Game& g, int u, const BattleCmd& c, int tgt); // one action: the effects, the turn's actions left
int plan(Game& g, int u, int& tgt, std::string& why);   // the AI's and the auto-player's command (-1: none) and target
std::string name(const Game& g, int u);
void say(Game& g, const std::string& line);            // a line on the battle screen
bool has_pending_actions(const Game& g);
void close(Game& g);                                   // the battle's panels shut (they open again next step)
} // namespace Battle
