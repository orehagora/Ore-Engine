#pragma once
#include "presentation.h"
// Base top_down_mode: a direct-control top-down or angled game. The camera looks down on the avatar from a fixed angle
// and follows it, held inside the level's bounds or the room it is in; walking into the next room slides (or flips)
// the camera there. Movement on the ground plane, free, in eight directions, or one grid cell at a time (mazes, tile
// games); facing and aiming apart from walking where the record asks (the mouse pointer on the ground, or the arrow
// keys, which also attack while held); click-to-move. Walking sim (fixed levels and the endless world); creatures,
// pickups, level pieces and physics bodies work as before (they face body_yaw when the camera is not first person).
// On only with the record's "top_down" object (absent: nothing changes). Every value has its default:
//   "top_down": {"pitch": 60 (degrees down; 90 straight down), "yaw": 0 (0: the camera south of the avatar, up the
//                screen is north, -z), "dist": 14, "fov": 50, "look": 1 (m over the feet the camera looks at),
//                "move": "free" | "eight" | "grid", "grid": 1 (cell size, m), "grid_origin": [0, 0], "keep": false
//                (grid: keep going the last way, maze style), "aim": "move" | "mouse" | "keys", "click": "" | "left" |
//                "right" (that button walks the avatar to the spot), "bounds": [[x0, z0], [x1, z1]],
//                "rooms": [{"name": "hall", "at": [x0, z0], "size": [w, d]}, ...] or "screen": [w, d] (a grid of
//                screen-sized rooms from "grid_origin"), "slide": 0.5 (s to the next room; 0 flips), "freeze": true}
// A room's creatures all down sets the flag "clear:<room>" (a level piece's door with that "flag" opens: locked rooms).
// Events for achievements: "room" (the room entered, e.g. {"at": "/ev/room", "distinct": true}), "room_clear".
#include "paths.h"
#include <glm/glm.hpp>
#include <nlohmann/json.hpp>
#include <set>
#include <string>

struct Game;

struct TopDown {
  struct Room { std::string name; glm::vec2 lo{0}, hi{0}; };
  // settings
  float pitch = 60, yaw = 0, dist = 14, fov = 50, look = 1, grid = 1, slide = 0.5f;
  glm::vec2 origin{0}, screen{0};
  std::string move = "free", aim_by = "move", click;
  bool keep = false, freeze = true, has_bounds = false;
  Room bounds;
  std::vector<Room> rooms;
  // state (play rules, on the fixed step)
  glm::vec3 aim{0};                 // the way the avatar faces and attacks (ground plane, unit; 0: where it walks)
  glm::vec3 walk_to{1e30f};         // click-to-move's spot (1e30: none)
  Route route;                      // its path there round walls when the record has "nav" (creature_navigation)
  glm::vec3 step_dir{0}, step_to{0}; // grid: the way it steps and the cell centre it steps to
  bool stepping = false;
  Room room;                        // the room it is in (name "" none)
  std::set<std::string> seen, cleared;
  glm::vec3 slide_from{0};
  float slide_t = 99, click_t = 0, stuck_t = 0;
  glm::vec2 pointer{-1};            // the human's mouse in the picture's pixels (top row 0)
  int w = game_resolution.w, h = game_resolution.h;
  uint32_t buttons = 0, _was = 0;

  explicit TopDown(const nlohmann::json& spec);
  static void setup(Game& g);                         // load_record: on with the record's "top_down"
  glm::vec3 steer(Game& g, glm::vec3 want, float dt); // the step's walk (human or auto-player) as this mode moves
  void after(Game& g);                                // after the body moved: it faces the aim
  glm::mat4 camera(const Game& g) const;
  glm::vec3 ground(const Game& g, glm::vec2 px) const; // the point under a pixel at the avatar's waist height
  Room room_of(glm::vec3 p) const;
  std::string note(const Game& g) const;              // the plan line's part ("" when nothing to say)
};

void top_down_checks(const nlohmann::json& tmpl);                 // --sim checks (sim.cpp, at the end)
int top_down_pic(const nlohmann::json& tmpl, const std::string& dir); // --sim top_down_pic <dir>
