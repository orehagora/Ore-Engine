#pragma once
// Base traversal for third-person fixed levels whose edges are drops (open air: plateaus, bridges, ramps, gaps). A
// record's "traverse" object switches it on (absent: Game::trav is null and nothing changes). Its numbers:
//   "jumps": 2, "air_jump": 1           jumps before landing; the air jump's height in m (default the mover's "jump")
//   "glide": {"fall": 1.5, "speed": 5}  hold jump while falling: the fall at most "fall" m/s, "speed" m/s across
//   "kill_y": -6, "fall_damage": 2       below kill_y: back at the last checkpoint passed (else the start), health lost
//   "checkpoints": [[x,y,z]], "checkpoint_r": 2.5
//   "rails": [{"points": [[x,y,z], ...], "speed": 9}]   fall or jump onto one: slide along it to its end; jump off
//                                        (A / D held with the jump hops sideways: onto the next rail, a rail switch)
// Moving platforms are level pieces ("platform", with "path": points it moves through; pieces.h); swing anchors are
// extras_h's "swing" (key 3). The auto-player (Trav::walk): its own map round the player of floor heights from the
// boxes and ramps (no floor: a drop); walk links up ramps and down short drops; jump, double jump and glide links over
// gaps and up ledges its moves clear (worked out from the mover's numbers); rail links end to end; swing links past an
// anchor. Its guard stops it walking off any edge it did not plan to jump. Fights walk round what is in the way
// (Trav::toward). Events: double_jump, glide, grind, fell (swing: extras_h's, ride: the pieces').
#include <glm/glm.hpp>
#include <nlohmann/json.hpp>
#include <memory>
#include <string>
#include <vector>
#include <algorithm>

// The one ride along a straight line (zip lines in standin.cpp and tactical.cpp, tactical's climb ropes): y runs lo..hi
// from a to b; a step moves it dir (+1 toward b) at speed m/s; done when it reaches either end.
inline float line_step(float y, float lo, float hi, int dir, float speed, float dt, bool& done) {
  y += dir * speed * dt;
  done = y >= hi || y <= lo;
  return std::clamp(y, lo, hi);
}
inline glm::vec3 line_at(glm::vec3 a, glm::vec3 b, float y, float lo, float hi) { return a + (b - a) * ((y - lo) / std::max(0.01f, hi - lo)); }

struct Game;

struct Trav {
  enum { WALK, JUMP, DOUBLE, GLIDE, RAIL, SWING };
  struct Hop { glm::vec2 at; int how = WALK, which = -1; float y = 0; }; // a cell centre on the route, how it is reached
  nlohmann::json cfg;
  int jumps = 1, air_used = 0, falls = 0, grinds = 0, rail = -1, rail_seg = 0, rail_dir = 1;
  bool was_held = false, gliding = false;
  float air_h = 1, rail_cd = 0, rail_s = 0;
  glm::vec3 check{0}, last_floor{0}; // last_floor: where the body last stood (a fall's log line says where it left)
  std::vector<std::vector<glm::vec3>> rails;
  std::vector<float> rail_speed;
  std::vector<glm::vec3> anchors; // extras_h's swing anchors
  // the auto-player
  std::vector<Hop> route;
  std::string doing;
  float plan_t = 0, hop_t = 0;
  int hop = -1, stage = 0, swing_cmd = -1; // hop: the move under way (-1 none); swing_cmd: extras_h's hold (1) / let go (0)
  Hop hop_to;
  std::vector<float> h;        // the map: floor height per 1 m cell (-1e9: a drop)
  std::vector<uint8_t> shut, ramp;
  glm::ivec2 org{0};
  float reach_t[4][64] = {};   // JUMP, DOUBLE, GLIDE: the distance cleared landing dh m higher (index (dh + 12) * 4); peak
  float peak[4] = {};
  std::vector<glm::vec2> fight_route;
  glm::vec3 fight_to{1e30f};
  float fight_t = 0;

  static std::shared_ptr<Trav> make(const nlohmann::json& rec); // load_record; null without "traverse"
  void setup(Game& g);
  bool grind(Game& g, float dt);                            // Game::_move: on a rail it moves the body (true)
  void air(Game& g, glm::vec3& v, float gravity, float dt); // Game::_move: the air jump, the glide
  static bool glide(Game& g, glm::vec3& v, const nlohmann::json& gl, bool held, float dt, const glm::vec3* want = nullptr); // want: a bot's heading (else the player's input); the glide step (true: gliding): air(), a kit's passive (tactical.h)
  void after(Game& g);                                      // after the move: checkpoints, the kill height
  glm::vec3 walk(Game& g, glm::vec3 target, float dt);      // Game::_bot: the route, the move it makes
  glm::vec3 toward(Game& g, glm::vec3 target);              // a fight's walk round what is in the way (combat, melee, guns)
  glm::vec3 guard(Game& g, glm::vec3 want);                 // the auto-player's last word: no step off an unplanned edge
  void draw(const Game& g) const;                           // the rails
  nlohmann::json save() const;
  void load(const nlohmann::json& j);
  // the map (public for the checks)
  void build(Game& g);
  float floor_at(const Game& g, glm::vec3 p) const; // the highest floor under p no higher than its feet (-1e9 none)
  float reach(int how, float dh) const;             // metres a move clears landing dh higher (< 0: never)
  std::vector<Hop> path(const Game& g, glm::vec3 from, glm::vec3 to, bool hops);
};

nlohmann::json trav_achievements(const nlohmann::json& rec, nlohmann::json list); // Ach::list: the moves' entries
void traverse_checks(const nlohmann::json& tmpl);                                 // --sim checks
