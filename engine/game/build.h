#pragma once
// Base grid_build_mode: placing, rotating and removing buildings, roads, rails, walls and machines on a grid with the
// cursor (cursor_world_picking), with costs and a ghost preview. Walking sim with a "cursor" (fixed levels and the
// endless world); the block sandbox has its own block placing. On only with the record's "build" (absent: nothing changes):
//   "build": {"grid": the cursor's "grid" (else 1) m a cell, "origin": the cursor's "grid_origin",
//             "kinds": ["road", "house", {"id": "mill", "cost": {"money": 30}}, ...]   ids from game/build.json "kinds"
//                       (an object's own keys win; an id the json lacks is a new kind),
//             "area": [[x0, z0], [x1, z1]] (cells; absent: anywhere), "refund": 0.5 (of the cost back on removal),
//             "start": [{"id": "road", "cell": [x, z], "rot": 0}] (built at the start, free),
//             "plan": [{"id": "house", "cell": [x, z], "rot": 1}] (what the auto-player builds first, in order),
//             "bot": {"max": 8 (buildings it places by itself), "at": [x, z] (the cell it builds round), "line": 4}}
//   a kind: {"called": "HOUSE", "class": "building" | "road" | "rail" | "wall" | "machine", "model": "res://...glb"
//            (fitted to its cells) or "box": "#rrggbb" (a box "h" m tall), "size": [w, d] cells, "h": 2 (the solid's
//            height), "solid": true (walls to the body, creatures and picking), "line": false (a drag lays a row of
//            cells: roads, rails, walls), "cost": {"money": 10, "wood": 2} (the economy's resources, else the pack's
//            wallet and bag; free without either), "producer": "<economy producer id>" (Econ::own +1 / -1)}
// Keys (the key table): build_next "]", build_prev "[" (the tool: each kind, then none = the cursor selects as before),
// build_rotate "\" (a quarter turn). With a tool: left click places (drag: a row for "line" kinds), right click removes.
// Events: "built" / "removed" / "rotated" (the kind's id): achievement kinds /ev/built, /ev/built/<id>, /ev/removed.
// Saved through Progress::part("build") and the live rebuild. A change tells Nav::changed and the auto-player's map.
#include "cursor.h"
#include <glm/glm.hpp>
#include <memory>
#include <nlohmann/json.hpp>
#include <string>
#include <vector>

struct Game;
struct Model;

struct BuildKind {
  std::string id, called, cls, box;
  nlohmann::json d, cost;
  const Model* model = nullptr;
  std::vector<std::shared_ptr<Model>> ghost; // the model tinted green (fits) and red (does not)
  glm::ivec2 size{1};
  float h = 1;
  bool solid = true, line = false;
};

struct BuildState {
  nlohmann::json spec;
  std::vector<BuildKind> kinds;
  struct Built { int kind; glm::ivec2 cell; int rot; float y; };
  std::vector<Built> list;
  float cell = 1;
  glm::vec2 origin{0};
  size_t solids0 = 0;       // g.level.solids before the first building's
  int tool = -1, rot = 0, ghost_rot = 0; // the kind in hand (-1: none), its turn, the ghost's (a row's own way)
  bool held[3] = {};        // build_next, build_prev, build_rotate last step
  bool pressing = false;    // a left press with a tool, not yet let go
  glm::ivec2 from{0};       // where it was pressed
  std::vector<glm::ivec2> ghost; // the cells the tool would take now (each a footprint's corner)
  bool fits = false;
  std::string why;          // why the ghost does not fit ("" it does)
  int placed = 0, removed = 0;
  // the auto-player's hand
  std::string step, doing;
  float bot_t = 0;
  int bot_kind = 0, bot_done = 0, rot_want = 0;
  glm::ivec2 aim_a{0}, aim_b{0};
  bool driving = false;
};

struct Build {
  static void preload(const nlohmann::json& rec);   // Game::prepare (off the render thread): the kinds' models read
  static void setup(Game& g);                       // load_record, after Cursor::setup
  static void tick(Game& g, float dt);              // a play step, before Cursor::tick: keys, the auto-player's hand, clicks
  static bool driving(const Game& g);               // the auto-player's hand is the builder's this step (the cursor's waits)
  static void draw(const Game& g);                  // Game::draw: the buildings and the ghost
  static void hud(const Game& g, const Cursor::Fill& fill, const Cursor::Text& text); // the footprint outline, the tool line
  static void plan(const Game& g, std::string& goal, std::string& how);
  static bool place(Game& g, int kind, glm::ivec2 cell, int rot, bool pay = true); // one building; false: it does not fit or is not paid for
  static bool remove(Game& g, glm::ivec2 cell);     // the building on that cell (refund)
  static std::string fits(const Game& g, int kind, glm::ivec2 cell, int rot);     // "" or why not
  static nlohmann::json save(const Game& g);
  static void load(Game& g, const nlohmann::json& j);
  static nlohmann::json achievements(const nlohmann::json& rec, nlohmann::json list); // Ach::list: the build goals
  static void remap(Game& g);              // the auto-player's map (click-to-move) is made again (game.h friend)
};

void build_checks(const nlohmann::json& tmpl);                    // --sim checks (build_checks.cpp)
int build_pic(const nlohmann::json& tmpl, const std::string& out); // --sim build_pic <out.png>
