#pragma once
// Base snap_piece_building: floors, walls and ramps snapped to a grid in the walking sim, with stability, tiers and
// piece health. Each piece is solid (g.level.solids), drawn in one mesh, and tells the path finder (Nav::changed).
// On only with the record's "snap" (absent: nothing changes); numbers in game/snap.json "defaults", the record's win:
//   "snap": {"cell": 2 (m), "height": 2 (m a level), "reach": 8 (m a piece may be from the body), "dist": 3 (m ahead the
//            human's aim), "kinds": ["floor", "wall", "ramp"] (the human cycles them), "min": 0.05 (stability to stand),
//            "decay": {"floor": 0.34, "wall": 0.1, "ramp": 0.2} (what a piece takes off the best stability beside it),
//            "tiers": [{"name", "hp", "colour", "cost": {"wood": 2}}] (cost is taken from the pack when the record has one),
//            "break": 25 (a hit's damage), "pieces": [["wall", x, y, z, edge, tier], ...] (placed at the start),
//            "hut": [[kind, x, y, z, edge], ...] (what the auto-player builds, cells from where it starts),
//            "while_frozen": false (true: it also builds in a match's count-in), "plan": its plan line's words}
// Pieces: floor (cell x, level y, z), wall (the edge 0 north -z, 1 east, 2 south, 3 west of that cell), ramp (rises
// toward edge). Pieces share edges: a piece that touches the ground (any edge at height 0) has stability 1, every other
// has the best stability of a piece sharing an edge minus its kind's decay; under "min" it cannot be placed, and when
// a piece goes (health 0) every piece left under "min" falls with it (event snap_collapsed).
// Keys (key table): build Insert (place / upgrade at the aim), break Backspace, piece End (next kind).
// Events: snap_placed (kind), snap_upgraded (kind), snap_broken (kind), snap_collapsed (kind). Achievement view:
// "/snap/pieces", "/snap/floors", "/snap/walls", "/snap/ramps", "/snap/tier" (best), "/snap/placed", "/snap/collapsed",
// "/snap/high" (levels up). A later base: Snap::put / Snap::hurt are the calls; Snap::stab(g, id) the stability.
#include "ps1.h"
#include <glm/glm.hpp>
#include <nlohmann/json.hpp>
#include <string>
#include <vector>

struct Game;

struct Snap {
  struct Piece { int id = 0, x = 0, y = 0, z = 0, e = 0, tier = 0; std::string kind; float hp = 0, s = 0; std::vector<int> solids; };
  nlohmann::json spec;
  std::vector<Piece> list;
  std::vector<int> spare;             // solids of removed pieces, to use again (indices into g.level.solids stay put)
  Mesh mesh;                          // every piece in one mesh (made again when one changes, off the draw)
  int next_id = 1, sel = 0, placed = 0, collapsed = 0, high = 0, step = 0, ax = 0, az = 0;
  float bot_t = 0, hit_t = 0;
  bool dirty = true, anchored = false, was_build = false, was_break = false, was_piece = false;
  std::string doing;                  // the auto-player's line

  static void setup(Game& g);                                  // load_record: on with the record's "snap"
  static void release(Game& g);                                // the mesh goes (a new record)
  static void tick(Game& g, float dt);                         // a play step: the human's keys, the auto-player, the mesh
  static void draw(const Game& g);                             // the pieces (Game::draw)
  static glm::vec3 aim(Game& g);                               // the auto-player's walk while it builds (INF: none)
  static std::string plan(const Game& g);                      // "" or the plan line
  static void ach_view(const Game& g, nlohmann::json& view);
  // for later bases; put returns "" when placed (or upgraded), else why not
  static std::string put(Game& g, const std::string& kind, int x, int y, int z, int e = 0, int tier = 0, bool free = false);
  static bool hurt(Game& g, int id, float damage);             // false: no such piece; at 0 it goes and what it held falls
  static float stab(const Game& g, int id);
  static nlohmann::json dump(const Game& g);
  static void undump(Game& g, const nlohmann::json& j);
};

void snap_checks(const nlohmann::json& tmpl); // --sim checks (snap_checks.cpp)
