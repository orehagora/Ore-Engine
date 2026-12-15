#pragma once
// Base grid_tactics: the battle loop's units (battle.h) stand on a grid. Each turn a unit has action points (val "ap",
// default the record's "ap" 2): MOVE spends one to walk up to "move" cells (4-way, around walls, cover and other
// units), an ability spends one and reaches targets within its "range" (Manhattan; the def's "range", else the unit's,
// else the record's) that it can see (no wall cell on the line between the two cells). A target beside a cover cell
// that lies nearer the attacker takes "cover_cut" (0.5) less damage (the status store's "taken" multiplier while the
// ability runs). The MOVE panel is the grid itself: a cursor over the cells (keys or the mouse), the reachable ones
// lit; the unit's own cell goes back. The enemy turn planner (also the auto-player's): the best attack it can make
// now, simulated with cover; else the cell that lets it attack next, in cover, nearest a foe; else END TURN.
// Record "tactics": {"size": [8, 6], "walls": [[x, y]], "cover": [[x, y]], "at": {"unit id": [x, y]} (default: the
//   player's side down the left column, the rest down the right), "ap": 2, "move": 3, "range": 1, "cover_cut": 0.5}.
// Ui var "cells_moved"; achievement kind "/vars/cells_moved" (and the battle's "/vars/battles_won").
// shortcut: the grid is the panel's picture, not units moved in the 3D world; a later base can draw it there.
#include <glm/glm.hpp>
#include <string>
#include <vector>

struct Game;
struct BattleCmd;
struct UiCanvas;

struct TacState {
  int w = 8, h = 6;
  std::string map;            // Row-major floor (.), wall (#), cover (+), water (~), chasm (O), mountain (M/m), ice (I/i).
  std::vector<glm::ivec2> at; // by unit index
  double cut = 0.5;
  int plan_cell = -1;         // where the planner's MOVE goes
  struct Defeat { glm::ivec2 cell; double age = 0, duration = 0; glm::vec3 colour; int pieces = 0; };
  std::vector<Defeat> defeats;
  bool moved = false;
  struct Intent { int enemy; std::string ability; glm::ivec2 target, offset; };
  std::vector<Intent> intents;
  struct Reinforcement {
    glm::ivec2 cell;
    std::string id, kind;
    int warn_round, emerge_round;
    bool resolved = false;
  };
  std::vector<Reinforcement> reinforcements;
  std::vector<int> emerged;
  struct PushCue { glm::ivec2 cell, direction; float remaining; bool bump; };
  std::vector<PushCue> pushes;
  std::vector<double> obstacle_hp;
  std::vector<int> building_hp, building_population;
  int mission_enemy_defeats = 0, mission_building_hits = 0;
  bool mission_settled = false, mission_succeeded = false;
};

namespace Tactics {
void setup(Game& g); // after Abl::setup
void tick(Game& g, float delta);
void draw(const Game& g, ::UiCanvas& cv);
bool move_then_act(const Game& g);
int round_limit(const Game& g);
bool ordered_enemy_phase(const Game& g);
bool power_grid_lost(const Game& g);
bool has_next_grid_mission(const Game& g);
void advance_grid_mission(Game& g);
bool settle_mission(Game& g, bool won);
std::string mission_status(const Game& g);
bool island_secured(const Game& g);
bool island_shop_available(const Game& g);
bool island_shop_can_buy(const Game& g);
void open_island_shop(Game& g);
bool reactor_available(const Game& g);
bool reactor_can_upgrade(Game& g);
void open_reactor(Game& g);
bool offer_pilot_carry(Game& g);
bool has_attack_order_view(const Game& g);
void advance_reinforcements(Game& g, int round);
bool has_reinforcements(const Game& g);
void prepare_enemy_intents(Game& g);
glm::ivec2 intended_tile(const Game& g, const TacState::Intent& intent);
bool execute_enemy_intent(Game& g, int enemy);
void push_from(Game& g, int attacker, int target, int cells);
int acts(const Game& g, int u);
glm::ivec2 pos(const Game& g, int u);
std::vector<int> reach(const Game& g, int u); // the cells (y * w + x) a MOVE can end on
bool sight(const Game& g, glm::ivec2 a, glm::ivec2 b);
bool covered(const Game& g, int from, int tgt);
bool can_hit(const Game& g, int u, int tgt, const std::string& def);
// Tile targets use -2 minus the row-major index, leaving -1 for an untargeted ability.
std::vector<int> terrain_targets(const Game& g, int u, const BattleCmd& command);
std::string terrain_name(const Game& g, int target);
bool hit_terrain(Game& g, int target, bool flame = false);
bool can_use_ability(const Game& g, int u, const std::string& ability);
void commands(Game& g, int u, std::vector<BattleCmd>& cmds);      // MOVE first; a skill with nobody in range greyed
void filter(Game& g, int u, const BattleCmd& c, std::vector<int>& ts); // targets in range and sight
void cover(Game& g, int u, int tgt, bool on);                      // around an ability: the target's cover
bool move(Game& g, int u, int cell);
void open_grid(Game& g, int u);                                    // the MOVE panel
int plan(Game& g, int u, int& tgt, std::string& why);
std::string where(const Game& g, int u);                           // " @3,2" for the battle screen
} // namespace Tactics
