#pragma once
// Base fixed_and_bank_cameras: fixed cameras that cut as the body walks from zone to zone (rooms seen from set
// angles), and a seated bank of security cameras flipped on a monitor. Walking sim (fixed levels and the endless
// world); off in the block sandbox and with "side", "top_down" or "cursor" (their camera wins). On only with the
// record's "cams" object (absent: nothing changes). Every value has its default:
//   "cams": {"views": {"hall": {"at": [x,y,z] (the eye), "look": [x,y,z], "track": false (true: turns to keep the body in view)}},
//            "zones": [{"view": "hall", "at": [x,y,z] (the box's middle), "size": [8, 4, 8]}]: each zone is a rule of the
//                     triggers table (triggers.h) whose action is {"view": "hall"}, so any trigger rule can cut too,
//            "start": the view first shown (default: the zone holding the start, else the first zone's),
//            "grid": 16   no "views": one tracking corner camera per grid x grid m cell over the level's items (or 96 m
//                         round the start), at most 64; "cut": false makes no zones for them (a bank only),
//            "move": "camera" (W walks away from the camera showing; "hold": true keeps the old camera's way until every
//                    direction key is let go, so a cut never turns the walk round) | "tank" (A / D turn the body "turn"
//                    180 deg/s, W walks where it faces, S backs at "back" 0.6 of the speed; the auto-player turns, then walks),
//            "tour": true  the auto-player walks into each zone whose camera it has not seen before going on to the goal,
//            "bank": {"cams": [view names] (default every view, at most 9), "seat": [x,y,z] (none: anywhere), "reach": 1.5,
//                     "look": 1.0 (seconds the auto-player watches each)}}
// Keys (the one key table): "monitor" M puts the monitor up / down, "cam_prev" [ and "cam_next" ] flip while it is up
// (the body stays still meanwhile). Events: "view" <name> on a cut, "bank" up | down, "bank_cam" <name>; achievements
// {"at": "/ev/view", "distinct": true} and {"at": "/ev/bank_cam", "distinct": true} (cams_achievements).
#include <glm/glm.hpp>
#include <nlohmann/json.hpp>
#include <map>
#include <set>
#include <string>
#include <vector>

struct Game;

struct Cams {
  struct View { glm::vec3 at{0}, look{0}; bool track = false; };
  struct Zone { std::string view; glm::vec3 at{0}, size{0}; };
  // settings
  std::map<std::string, View> views;
  std::vector<Zone> zones;
  std::vector<std::string> bank;
  glm::vec3 seat{1e30f};
  std::string move = "camera", first;
  float reach = 1.5f, look_s = 1.0f, turn = 180, back = 0.6f;
  bool hold = true, tour = true;
  // state (play rules, on the fixed step)
  std::string view;             // the fixed camera showing ("" none yet: the game's own)
  std::set<std::string> seen, flipped, skip;
  glm::vec3 basis{0, 0, -1};    // the ground way W walks (the camera it was pressed under, held until let go)
  float heading = 0, watch = 0, target_t = 0;
  int on = -1;                  // the bank camera on the monitor (-1: the monitor is down)
  bool bank_done = false;
  bool was[3] = {};
  std::string target;           // the auto-player's errand: a zone whose camera it has not seen ("" none)
  glm::vec3 target_at{1e30f};

  static void setup(Game& g);                                // load_record, before Trig::setup: on with the record's "cams"
  static void rules(const Game& g, nlohmann::json& rules);   // Trig::setup: the zones join the one trigger table
  static void cut(Game& g, const std::string& name);         // the trigger action {"view": name}
  static glm::vec3 aim(const Game& g, glm::vec3 goal);       // the auto-player: the seat, then an unseen zone, else goal
  void start(Game& g);                                       // _reset: the first view, nothing seen, the monitor down
  glm::vec3 steer(Game& g, glm::vec3 want, float dt);        // the step's walk under a fixed camera; the monitor
  void after(Game& g);                                       // after the body moved: tank keeps its facing
  const std::string& showing() const;                        // the view on screen ("" none: the game's own camera)
  glm::mat4 camera(const Game& g) const;
  std::string plan(const Game& g, const std::string& how) const;
  void flip(Game& g, int i);                                 // the monitor to bank camera i (-1: down)
  void hud(const Game& g, uint8_t* px, int w, int h) const;  // hud_draw: the feed look while the monitor is up
};

nlohmann::json cams_achievements(const nlohmann::json& rec, nlohmann::json list); // Ach::list: one per part the record has on
void cams_checks(const nlohmann::json& tmpl);                                      // --sim checks (sim.cpp, at the end)
int cams_pic(const nlohmann::json& tmpl, const std::string& dir);                  // --sim cams_pic <dir>
