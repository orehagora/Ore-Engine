#pragma once
// creature_navigation: path finding for creatures (and the walking sim's auto-player) in both worlds behind one
// interface. A request (from, to, a body of a size) is answered by A* over "stand points" spread over the rule steps
// (a shared budget of node expansions a step, round robin, so a dozen requests never land in one step); a Route
// follows the answer and asks again when the goal moved, the level changed on it, it made no progress, or a timer
// ran out (each timer jittered). Group steering: creatures that find paths push apart. Movers: "fly", "swim" and
// "burrow" kinds move in 3D through their medium with no gravity (walkers keep Mobs::_move).
// World graphs: the block sandbox's voxels (a stand cell: air for the body's height over a solid block; one-block
// hops, drops of up to `drop` blocks, no corner cutting) and the walking sim's smooth ground and fixed levels
// (Arena::floor_at / hits on a 0.5 m grid). Switched on by a record's "nav" (absent: no creature changes):
//   "nav": {"kinds": "hostile" | "all" | ["zombie", ...],   kinds that find paths (a kind's own "paths": true too)
//           "movers": {"zombie": "fly"},                      a kind's mover by name (a kind's own "moves" too)
//           "bot": true,                                       the walking sim's auto-player paths to creatures
//           "budget": 400 (150 on smooth ground), "nodes": 2000, "radius": 24, "refresh": 3, "moved": 2, "stuck": 1, "jitter": 0.3,
//           "spread": 1.2, "push": 1.5, "drop": 3, "weight": 1.2}
// The level changed (a door, a lift, a moving platform, a block edit): Nav::changed(lo, hi). Block edits call it
// themselves (Voxel::edited); a base that moves level geometry calls it with the box it touched.
#include <glm/glm.hpp>
#include <nlohmann/json.hpp>
#include <cstdint>
#include <deque>
#include <map>
#include <memory>
#include <unordered_map>
#include <vector>

struct Voxel;
struct Arena;
struct Mob;
struct Mobs;

enum NavMover { NAV_WALK, NAV_FLY, NAV_SWIM, NAV_BURROW };
struct NavBody { float r = 0.3f, h = 1.0f; int mover = NAV_WALK; };

struct NavWorld { // one world's walkable graph
  float cell = 1;
  int drop = 3;
  virtual ~NavWorld() = default;
  virtual bool snap(glm::vec3 p, const NavBody& b, glm::vec3& at) const = 0;                     // the graph point at / near p
  virtual bool step(glm::vec3 from, glm::ivec3 d, const NavBody& b, glm::vec3& to) const = 0;   // one move (d: compass, or up/down for movers)
  virtual bool free(glm::vec3 p, const NavBody& b) const = 0;                                    // a mover's body fits at p in its medium
  virtual bool open(glm::vec3 p, const NavBody& b) const = 0;                                    // nothing solid in the body at p
};

struct Route { // one follower's path and timers
  std::vector<glm::vec3> pts;
  size_t i = 0;
  int job = -1, seen = 0, state = 0; // state: 0 not asked yet, 1 reaches the goal, 2 gets as near as it can, 3 no way at all
  glm::vec3 goal{1e30f}, lo{0}, hi{0};
  double repath_t = 0, stuck_t = 0, best = 1e30;
};

struct Nav {
  struct Cfg { int budget = 400, nodes = 2000, drop = 3; float radius = 24, refresh = 3, moved = 2, stuck = 1, jitter = 0.3f, spread = 1.2f, push = 1.5f, weight = 1.2f; bool bot = true; };
  struct Node { glm::vec3 p; float g; int64_t parent; bool closed; };
  struct Job {
    glm::vec3 from, to;
    NavBody b;
    std::vector<std::pair<float, int64_t>> open; // a min-heap of (f, key); stale entries skipped
    std::unordered_map<int64_t, Node> nodes;
    int64_t start = 0, best = 0;
    bool snapped = false; // the goal sits on the graph (else only the nearest point can be reached)
    float best_h = 1e30f;
    int expanded = 0, state = 0, age = 0;        // state 0 running, else Route::state
    std::vector<glm::vec3> pts;
  };
  Cfg cfg;
  struct Link { glm::vec3 from, to; float cost; }; // a one-way edge off the ground graph (a teleporter pad): its cost in metres of walking
  std::vector<Link> links;                       // set by the base that owns them (tactical.cpp: the map's pads); empty: no change
  void set_links(std::vector<Link> l);           // a change re-asks the paths near them
  bool on = false; // the record has "nav"
  std::unique_ptr<NavWorld> world;
  std::map<int, Job> jobs; // oldest first
  int _next = 1, spent = 0, most = 0; // spent: expansions in the last step; most: the most in any step
  std::deque<std::pair<glm::vec3, glm::vec3>> _changes;
  int changes = 0;    // every Nav::changed so far (the last 64 boxes are kept)
  uint32_t _jit = 1;  // its own jitter numbers: the creatures' random draws are never touched

  void setup(const nlohmann::json& rec, Voxel* vox, Arena* arena);
  int ask(glm::vec3 from, glm::vec3 to, const NavBody& b);   // a request; answered over the next steps
  bool done(int id) const;
  Job take(int id);                                          // the answer (and the request is gone)
  void step();                                               // once a rule step: spend the budget
  bool reach(glm::vec3 from, glm::vec3 to, const NavBody& b); // can I get there at all: answered now (at most cfg.nodes expansions)
  void changed(glm::vec3 lo, glm::vec3 hi);                  // the level changed in this box: paths through it are made again
  glm::vec3 follow(Route& r, glm::vec3 me, glm::vec3 goal, const NavBody& b, double dt); // the way to walk now (0: stand)
  // creatures (creatures.cpp hooks): which kinds use it, the steer between _think and _move, the movers' body
  static int mover_of(const Mob& c);
  static bool paths_of(const Mob& c);
  static NavBody body_of(const Mob& c);
  void steer(Mobs& m, Mob& c, double dt);
  void glide(Mob& c, glm::vec3 want, double dt);
  void apply(const nlohmann::json& rec, Mobs& m); // the record's kinds and movers onto the creature kinds

  int _expand(Job& j, int n);
  void _finish(Job& j, int state);
  float _h(glm::vec3 a, glm::vec3 b) const;
  int64_t _key(glm::vec3 p) const;
};

void nav_checks(const nlohmann::json& tmpl); // --sim checks (sim.cpp, at the end); tmpl: the template walking sim's record
