#pragma once
#include "presentation.h"
// Base side_view_mode: a 2D side view for the walking sim (fixed levels, or the endless world's hills seen from the
// side). The player, creatures (combat, via mover.lock "z"), their drops and the level's pieces live on one plane
// (z = "plane"); play runs along x, up is y. Switched on by a record's "side" object (absent: nothing changes). Every
// value has its default:
//   "side": {"plane": <start z>, "climb": 3,
//            "cam":   {"distance": 11, "rise": 1, "ahead": 2, "ahead_speed": 3, "dead": [1, 1.2], "ease": 4,
//                      "slide": 14, "no_back": false, "screens": [w, h]},
//            "bounds": [x0, y0, x1, y1],              the camera never shows past it; the player stays inside x
//            "rooms":  [[x0, y0, x1, y1], ...],       the camera keeps to the room the player is in, slides to the next
//            "tiles":  {"rows": ["   =====  E", "S ###   ####"], "at": [x, y], "size": 1, "depth": 2, "key": {...}}}
// Camera: dead zone ("dead" half-widths round the focus), look-ahead ("ahead" m the way the player faces, eased at
// "ahead_speed" m/s), the focus eases to the floor height when standing; "no_back" never scrolls back (and the left
// edge of the view is a wall); "screens" flips screen by screen; a room or screen change slides at "slide" m/s.
// Tiles: each row is one "size" cell high, the last row's bottom-left at "at"; runs of the same block merge into one
// box. Default key: '#' ground, '=' thin platform, 'H' ladder, '^' hazard piece, 'E' exit piece, 'S' the start; the
// record's "key" adds or replaces ({"z": {"kind": "creature", "creature": "zombie"}} - any item, "p" is set). Tiles are
// laid out once into "items" (marked "from": "side"); after that the items are the level (the level editor edits them).
// Bounds default to the tiles' extent. Items: "thin": true is stood on from above and jumped up through (S drops
// through); "ladder": true is climbed with W / S (its top is a thin floor). Both are ghost boxes (drawn, not walls).
// Events for achievements: "room" (the room or screen entered, distinct: /ev/room), "climb" (a ladder climbed).
// For platformer_movement: the body is Game::player on the plane; `on_floor`, `climbing`, `on_thin`, `facing` and
// `updown` (W -1 / S +1, taken out of the walk) are here; the move itself stays Game::_move.
#include <nlohmann/json.hpp>
#include <glm/glm.hpp>
#include <string>
#include <vector>

struct Game;

struct Side {
  static constexpr float FOV = 50; // main.cpp's third-person view
  // settings
  float plane = 0, climb = 3;
  float distance = 11, rise = 1, ahead = 2, ahead_speed = 3, ease = 4, slide = 14;
  glm::vec2 dead{1, 1.2f}, screens{0};
  bool no_back = false, has_bounds = false;
  glm::vec4 bounds{0};               // x0 y0 x1 y1
  std::vector<glm::vec4> rooms;
  std::vector<glm::vec4> thins, ladders; // x0 y0 x1 y1 on the plane
  // state: play rules (fixed step)
  float facing = 1, updown = 0, back = -1e9f, drop_t = 0; // back: no_back's furthest camera x
  bool climbing = false, on_thin = false, jump_off = false;
  int room = -1, cam_room = -2;
  std::string doing, jumped;         // the auto-player's plan part; its last jump's reason
  float stuck_t = 0, stuck_x = 0, jumped_t = 0;
  // state: the camera (drawn frames)
  glm::vec2 focus{0}, cam{0};
  float lead = 0, aspect = float(game_resolution.w) / game_resolution.h;
  bool snapped = false, sliding = false;

  explicit Side(const nlohmann::json& rec);
  static nlohmann::json fill(nlohmann::json rec); // Game::prepare and the editor's ed_rec (off the render thread): tiles, lock, bounds
  void input(Game& g);                            // _move, first: W / S out of the walk, a ladder grabbed, jump off it
  void after(Game& g, glm::vec3 was, float dt);           // _move, after move_and_slide: the plane, ladders, thin floors, bounds
  void follow(const Game& g, float dt);                // Game::process: the camera's focus (dead zone, look-ahead, rooms)
  glm::mat4 camera(const Game& g, float aspect);  // main.cpp camera()
  glm::vec3 bot(Game& g, float dt);               // Game::_bot: run, jump walls, gaps and spikes, climb, drop through
  glm::vec2 half_view() const;                    // the view's half width and height at the plane
  int room_of(glm::vec2 p) const;
  float floor_at(const Game& g, float x, float y) const; // the highest floor at x no higher than y (-1e9: none)
};

void side_checks(const nlohmann::json& tmpl);                       // --sim checks (sim.cpp, at the end)
int side_pic(const nlohmann::json& tmpl, const std::string& dir);   // --sim side_pic <dir>
