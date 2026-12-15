#pragma once
// The vehicle mover base (library/genres.json "bases" "vehicle_mover"): a car, kart, ridden animal or boat as one arcade
// mover tuned by data (game/vehicles.json kinds, a record's "vehicles" entries over them). Ride is the mover alone
// (any world: what it stands on comes in a RideEnv); Rides is a game's vehicles, getting in and out, the driving
// auto-player and the chase camera. A record without "vehicles" has no Rides (Game::rides stays null), so old games
// are unchanged.
#include "motion.h"
#include <functional>
#include <memory>
#include <nlohmann/json.hpp>
#include <string>
#include <vector>

struct Game;
struct UiCanvas;

// What a mover meets, from whatever world it is in.
struct RideEnv {
  std::function<float(float x, float z, float y)> ground; // the floor under (x, z) that something at height y stands on (-1e9: none)
  std::function<bool(float x, float z)> water;           // open water at (x, z)
  std::function<glm::vec2(glm::vec3 p, float r)> push;   // the shove (x, z) that takes a circle of radius r at p out of solid things
  std::function<bool(float x, float z)> road;            // on a trail (null: everywhere; off it top speed is "offroad" times)
};

struct RideIn { float throttle = 0, steer = 0; bool drift = false, jump = false, boost = false; float pitch = 0, roll = 0, lift = 0; }; // throttle -1 brake/reverse .. 1; steer -1 left .. 1 right; flight (flight.h): pitch +1 nose up, roll +1 right, lift +1 up

struct Ride {
  nlohmann::json spec; // the kind's numbers with the record entry's over them
  std::string kind;
  const Model* model = nullptr;
  Motion motion; // a ridden animal's legs (its sidecar's "anim"); nothing for a car or a boat
  bool moves = false;
  glm::vec3 home{0}, pos{0}, vel{0}, prev{0};
  float home_yaw = 0, yaw = 0, prev_yaw = 0, cam_yaw = 0, prev_cam = 0, steer = 0, spin = 0, t = 0;
  bool ground = true, drifting = false, bumped = false, galloping = false, on_road = true;
  float air = 0, drift_t = 0, boost_t = 0, stamina = 1, driven = 0, left_t = 0, back_t = 0;
  int stage = 0, gear = 1, drift_dir = 0, shifted = 0;
  std::vector<std::pair<std::string, std::string>> events; // happened this step: (event, what)
  float pitch = 0, roll = 0, thr = 0, fuel = 1, sink = 0, agl = 0, crash_t = 0; // flight (flight.h): radians, throttle setting, fuel share, height over the floor
  bool crashed = false;
  float grip_mul = 1, top_mul = 1; // extras_b: the surface under it (surface-grip) and bought parts (vehicle-tuning); 1 without
  bool flies() const { return spec.contains("fly"); } // a flight kind (flight.h): its own step
  glm::vec3 nose() const;

  void setup(const nlohmann::json& entry, const nlohmann::json& kinds);
  float num(const char* k, float fb = 0) const;
  void step(float dt, const RideIn& in, const RideEnv& env);
  float forward_speed() const;
  float top() const; // top speed now (boost, gallop)
  glm::mat4 at(glm::vec3 p, float yaw) const;
};

#include "camera_views.h"
#include <optional>

struct RideSpeedReadout {
  int speed = 0, limit = -1;
  float revs = -1;
  std::string unit;
};

struct Rides {
  std::vector<Ride> list;
  int riding = -1;
  int aimed = -1;     // the vehicle the auto-player walks to
  float stuck = 0;    // the auto-player: seconds it has pushed without getting anywhere
  glm::vec3 stuck_at{0};
  bool e_held = false, used = false; // used: something moved since setup (the menu puts them back)
  float drift_hold = 0;
  nlohmann::json ring_spec;     // the record's "rings" (flight.h); rings: where they are once set up (x, y, z, radius)
  std::vector<glm::vec4> rings;
  std::vector<glm::vec3> ring_n; // each ring's facing
  int ring = 0;                  // the next ring to fly through
  bool cockpit = false, c_held = false, touched = false; // C: the cockpit camera (flight kinds); touched: landed since the rings were set up
  std::optional<RideSpeedReadout> speedometer(const Game& g) const;
  void hud(const Game& g, UiCanvas& cv) const; // active vehicle instruments (flight.cpp)

  static std::shared_ptr<Rides> make(const nlohmann::json& rec); // in prepare (off the render thread); null without "vehicles"
  void setup(Game& g);                         // each on the ground (or water) where the record puts it
  bool tick(Game& g, float dt);                // every step: in and out, and the ridden one moved; true when it moved the player
  glm::vec3 aim(Game& g);                      // the auto-player: the vehicle to walk to and get in (INF: none)
  std::string plan(const Game& g, const std::string& how) const; // the plan line while riding or walking to a vehicle
  void process(Game& g, float dt, glm::vec3 cam); // every drawn frame: legs, the rider's body
  void draw(const Game& g) const;              // the vehicles, the rider or the walking body (game.cpp's body draw)
  glm::mat4 camera(const Game& g) const;       // the chase camera while riding
  bool enter(Game& g, int i);
  void leave(Game& g);
  nlohmann::json save() const;
  void load(const nlohmann::json& j);
  RideEnv env(Game& g) const;

  std::vector<CameraView> views;
  size_t view_index = 0;
  void configure_views(const nlohmann::json& spec);
  void select_view(size_t index);
  const CameraView* view() const { return views.empty() ? nullptr : &views[view_index]; }
};

void vehicle_checks();                            // --sim checks
int vehicle_pic(const std::string& dir);          // --sim vehicle_pic <dir>: pictures of the three kinds being ridden
