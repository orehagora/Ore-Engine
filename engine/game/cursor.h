#pragma once
#include "presentation.h"
// Base cursor_world_picking: a free mouse cursor over the 3D view (no avatar under the keys), a camera for it
// (top-down or angled; pans by keys or the picture's edge, zooms on the wheel, turns on Q / E), picking what is under
// the cursor (ground point, grid cell, thing, creature), hover, click and box-drag selection, a right-click order point,
// and click-to-move for an avatar where the record wants one. Walking sim only (fixed levels and the endless world).
// On only with the record's "cursor" object (absent: nothing changes):
//   "cursor": {"camera": {"pitch": 55 (degrees down; 90 = straight down), "yaw": 0, "dist": 18, "zoom": [6, 60],
//                         "zoom_step": 1.15, "pan": 12 (m/s at dist 18), "edge": 6 (px from the picture's edge; 0 off),
//                         "rotate": true (Q / E), "turn": 90 (degrees a second), "bounds": [[x0, z0], [x1, z1]],
//                         "follow": true (the camera rides the avatar; default with "move")},
//              "grid": 1 (cell size in m; 0: no cells), "grid_origin": [0, 0],
//              "select": ["creature"] (what a box-drag takes: "creature", "thing"),
//              "move": "" | "left" | "right" (the button that walks the avatar to the point clicked),
//              "avatar": false (the body drawn; default true with "move")}
// THE CALLS A LATER BASE MAKES (all on the Game):
//   Cursor::under(g)     what is under the cursor now (a Pick; kind "" when the pointer is off the picture)
//   Cursor::selected(g)  what is selected (dead creatures and unloaded things drop out by themselves)
//   Cursor::orders(g)    the orders given since the last call (a right-click: its point, cell, target, the selection)
//   Cursor::boxed(g)     the last box-drag's two ground corners and cells (a grid builder's drag-place)
// Events for achievements: "select" (what was picked), "order" (the target's kind or "ground"): /ev/select, /ev/order.
#include "worldgen.h"
#include <glm/glm.hpp>
#include <nlohmann/json.hpp>
#include <deque>
#include <functional>
#include <memory>
#include <string>
#include <vector>

struct Game;
struct Mob;

struct Pick {
  std::string kind;          // "" nothing (off the picture), "ground", "thing" (a placed model), "creature"
  glm::vec3 point{0};        // where the ray met it
  glm::ivec2 cell{0};        // the grid cell under the point (grid 0: the 1 m cell)
  std::shared_ptr<Mob> mob;  // a combat creature (Arena), else null
  Chunk chunk{INT_MIN, 0};   // a thing or a wandering critter: its world (INT_MIN: the fixed level) and item index
  int item = -1;
  std::string name;          // the creature's or the model's name
  float t = 0;               // metres along the ray
  bool same(const Pick& o) const { return kind == o.kind && mob == o.mob && chunk == o.chunk && item == o.item; }
};

struct Order { glm::vec3 point{0}; glm::ivec2 cell{0}; Pick target; std::vector<Pick> group; };

struct CursorState {
  nlohmann::json spec;
  glm::vec3 focus{0};         // the ground point the camera looks at
  float yaw = 0, pitch = 0.96f, dist = 18, zmin = 6, zmax = 60;
  int w = game_resolution.w, h = game_resolution.h;       // the picture the pointer is in
  glm::vec2 pointer{-1};      // in the picture's pixels (top row 0); the auto-player's own while it plays
  uint32_t buttons = 0, down = 0, up = 0; // held (SDL: left 1, right 4); presses and releases not yet handled
  glm::vec2 press_at{-1}, up_at{-1}, right_at{-1};
  bool shift = false, dragging = false;
  Pick hover;
  std::vector<Pick> sel;
  std::deque<Order> queue;    // given, not yet read by Cursor::orders (32 at most)
  int given = 0;
  Order last;                 // the last order (its marker fades on screen)
  float last_t = 99;
  glm::vec3 box_a{0}, box_b{0};
  bool boxed = false;
  std::string move;           // the avatar's button ("" none)
  bool avatar = false, follow = false;
  glm::vec3 walk_to{1e30f};   // click-to-move: where the avatar walks (1e30: nowhere)
  std::vector<glm::vec2> path;
  float path_t = 0;
  // the auto-player's hand on the mouse
  std::string step, doing;
  float bot_t = 0;
  Pick aim;
  glm::vec2 drag_to{0};
};

struct Cursor {
  static void setup(Game& g);                    // load_record: on with the record's "cursor"
  static void input(Game& g, glm::vec2 pointer, uint32_t buttons, float dt, int w, int h); // the human's mouse and keys, every drawn frame
  static void wheel(Game& g, int steps);         // a wheel step: + zooms in
  static glm::vec3 tick(Game& g, float dt);      // one play step: the auto-player's hand, hover, clicks, orders; the avatar's walk
  static glm::mat4 camera(const Game& g);
  static glm::mat4 proj(int w, int h);           // the picture's projection (main.cpp's non-first-person 50 degrees)
  static Pick pick(const Game& g, glm::vec2 px); // what is under a pixel
  static glm::vec2 screen(const Game& g, glm::vec3 p, bool* front = nullptr); // a world point's pixel
  static void plan(const Game& g, std::string& goal, std::string& how); // the auto-player's goal and plan while it plays by the cursor
  // the calls above for later bases
  static const Pick& under(const Game& g);
  static const std::vector<Pick>& selected(const Game& g);
  static std::vector<Order> orders(Game& g);
  static bool boxed(const Game& g, glm::vec3& a, glm::vec3& b);
  static glm::vec3 at(const Game& g, const Pick& p); // where a picked thing or creature stands now
  // the picture: hover label, cell outline, selection marks, the box being dragged, the last order, the pointer
  using Fill = std::function<void(float x, float y, float w, float h, glm::vec4 c)>;
  using Text = std::function<void(float x, float y, glm::vec4 c, const std::string& t)>;
  static void draw(const Game& g, const Fill& fill, const Text& text);
};

void cursor_checks(const nlohmann::json& tmpl); // --sim checks: the demo records (tmpl: the template walking sim's record)
int cursor_pic(const nlohmann::json& tmpl, const std::string& out); // --sim cursor_pic <out.png>
