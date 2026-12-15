#pragma once
// Base forced_scroll_stage: a stage that runs forward on its own (shoot-em-up, rail shooter, endless runner, flappy),
// in the walking sim (fixed levels or the endless world), any camera: the side view, top-down or the follow camera.
// Switched on by a record's "scroll" object (absent: nothing changes); every value has its default in game/scroll.json:
//   "scroll": {"mode": "push" | "window",  push: the body is driven forward at the stage's speed (runner, flappy);
//                                           window: the camera rides the stage and the body moves freely inside a
//             "window": [back, front, half], box that far behind, ahead and across the stage point (shmup, rails)
//             "speed": 6, "ramp": 0, "max": 12, m/s, + ramp each second up to max
//             "dir": [x, z],                the way it runs (side view [1, 0], else [0, -1]: up the picture / away)
//             "lanes": [-2, 0, 2],          A / D step a lane across (endless runner)
//             "flap": 0, "lift": 0,         m/s up on each jump press, in the air too (flappy); start that high, hovering
//                                           until the first press
//             "ceiling": 0, "floor": "",    the top (m over the start; 0 none); "fail": landing on anything fails
//             "catch": 3, "pit": 4,         push: that far behind the stage point, or that far under the start, fails
//             "length": 0,                  the end (win "STAGE CLEAR"); 0 endless
//             "fail_damage": 4, "grace": 1, with "combat" a fail costs health; without it the run starts again
//             "face": false,                the body always faces the way it runs (a ship firing forward)
//             "spawn_ahead": 14, "mark": 50, waves' "at": "scroll" come this far ahead; event "distance" every mark m
//             "segments": "runner" | {...}, the segment generator (game/scroll.json "segments"): templates
//                     {"len", "weight", "rise": [lo, hi], "shift": [lo, hi], "boxes": [{"at", "size", "hurt", "solid",
//                     "lane", "floor", "c"}]} laid ahead ("ahead" m) from "start", taken away "behind" m back, "calm"
//                     first segments with only their floor boxes, "seed", at most "pool" boxes at once
//             "patterns": [{"kind": "zombie", "shape": "aimed" | "fan" | "ring" | "spiral", "count", "arc", "aim",
//                           "spin", "speed", "every", "range", "damage", "life"}]}  bullet patterns the kind fires
// The spawn timeline is the waves base: a wave's "dist" m holds it until the stage has run that far, and "at":
// "scroll" sends it from just ahead of the stage (waves.cpp). Bullets are the creatures' bolts (no fall for patterns).
// Segment boxes are slots at the end of the level's solids (walls, floors and creature collision as any level box).
// Events: distance (every mark), passed (a segment got past), failed (why), stage_clear; achievements game/scroll.json.
#include <nlohmann/json.hpp>
#include <glm/glm.hpp>
#include <memory>
#include <string>
#include <vector>
#include "world.h"

struct Game;

struct Scroll {
  struct Box { int seg = -1; float a0 = 0, a1 = 0, l0 = 0, l1 = 0, y0 = 0, y1 = 0; bool hurt = false, solid = true; glm::vec3 colour{1}; };
  nlohmann::json p;                  // the settings: game/scroll.json defaults with the record's keys over them
  nlohmann::json seg;                // the segment generator's (null: none)
  bool window = false, face = false, floor_fails = false, side = false;
  float speed = 6, ramp = 0, top = 12, catch_ = 3, pit = 4, flap = 0, lift = 0, ceiling = 0, length = 0, fail_damage = 4, grace = 1, ahead_at = 14, mark_every = 50;
  glm::vec3 dir{0, 0, -1}, across{1, 0, 0}, origin{0}, win{4, 4, 6};
  std::vector<float> lanes;
  // state (play rules, on the fixed step)
  float s = 0, v = 0, best = 0, next = 0, hurt_t = 0, mark = 0, banner = 0;
  int lane = 0, fails = 0, passed = 0, segs = 0, first = -1;
  bool waiting = false, up_was = false, dead_was = false, pressed = false;
  int lane_in = 0;
  std::vector<Box> slots;
  std::vector<float> ends;           // segments' far ends not yet passed
  GodotRng rng{1};
  std::string doing, said;

  static std::shared_ptr<Scroll> make(Game& g);      // load_record (after the level's pieces): null without "scroll"
  static float dist(const Game& g);                  // how far the stage has run (INF without one: waves' "dist")
  static glm::vec3 ahead(const Game& g, float u);    // waves' "at": "scroll": just ahead, u (-1..1) across
  static glm::vec3 view(const Game& g);              // what the camera follows: the stage point (window) or the body
  float along(glm::vec3 p) const { return glm::dot(p - origin, dir); }
  float side_of(glm::vec3 p) const { return glm::dot(p - origin, across); }
  void restart(Game& g);                             // Game::_reset, a fail without combat, waking up after a knock-out
  void tick(Game& g, float dt);                      // the play step: the stage runs, segments come and go, patterns fire
  glm::vec3 steer(Game& g, glm::vec3 want, float dt); // the walk this step: lanes and no walking along (human), the auto-player
  void drive(Game& g, glm::vec3& vel);               // _move: the forced speed, a flap, the hover before the first press
  void after(Game& g, float dt);                     // after the body moved: the window, fails, passed, distance, facing
  void draw(const Game& g) const;
  void hud(const Game& g, uint8_t* px, int w, int h) const;
  void plan(const Game& g, std::string& goal, std::string& how) const;
  nlohmann::json save() const;
  void load(Game& g, const nlohmann::json& j);
  // inside
  void fail(Game& g, const std::string& why);
  void place(Game& g, int i, const Box& b);
  void lay(Game& g);                                 // the segment generator
  glm::vec3 bot(Game& g);
};

nlohmann::json scroll_achievements(const nlohmann::json& rec, nlohmann::json list); // Ach::list: the base's, for a record with "scroll"
void scroll_checks(const nlohmann::json& tmpl);                    // --sim checks (scroll_checks.cpp)
int scroll_pic(const nlohmann::json& tmpl, const std::string& dir); // --sim scroll_pic <dir>
