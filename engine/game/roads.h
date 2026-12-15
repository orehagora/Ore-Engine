#pragma once
// Roads, traffic and law (library/genres.json "bases" "road_network_traffic"): a road graph (a grid town or the record's
// own nodes and edges) laid as road ground over the endless world or a fixed level; traffic cars that are the vehicle
// base's rides driven by a small lane driver (junctions taken one car at a time, a gap kept to whatever is ahead);
// people walking the pavements; and, with "wanted", crimes, wanted stars and police that chase you along the roads.
// Numbers in game/roads.json, the record's "roads" over them. A record without "roads" has none (Game::roads null).
#include "vehicle.h"
#include "game.h"
#include "actor.h"
#include <map>
#include <memory>
#include <random>

void road_wrap(Game& g, RideEnv& e); // vehicle.cpp Rides::env: the roads in the world rides meet

struct Roads {
  nlohmann::json spec;
  struct Edge { int a, b; float len; glm::vec2 f; }; // f: the way from a to b
  std::vector<glm::vec2> nodes;
  std::vector<std::vector<int>> links; // node -> its edges
  std::vector<Edge> edges;
  float half = 3.5f, lane = 3.5f, walk = 2.5f;
  int lanes = 1;
  bool left = false, wanted = false;
  Mesh mesh;

  // a car (traffic or police) on its lane: edge, direction (0 a to b), lane; s metres along its segment, then the junction
  struct Car { Ride ride; int id = 0, edge = 0, dir = 0, lane = 0, next = 0, ndir = 0, held = -1; float s = 0, speed = 0; bool police = false, close_ = false; };
  std::vector<Car> cars;
  struct Person { Actor body; int edge = 0, dir = 0, next = 0, ndir = 0; float s = 0, side = 1, down = 0, dodge = 0, yaw = 0; glm::vec3 pos{0}; bool drawn = false; std::string clip; };
  std::vector<Person> people;
  std::map<int, std::pair<int, float>> locks; // junction node -> (car id, seconds held)
  std::vector<float> to_player, to_flee;      // the road distance from each node to the player (police routes), to the auto-player's way out
  float heat = 0, cool_t = 0, bust_t = 0, route_t = 0, hit_t = 0, flee_t = 0;
  int stars = 0, ids = 0, steal = -1; // steal: the traffic car the auto-player walks to
  glm::vec3 flee{1e30f}, road_to{1e30f};
  std::mt19937 rng{7};
  const Ride* stepping = nullptr; // the road car the mover is stepping now (null: the player's ride)
  bool rammed = false, e_held = false;
  std::vector<Ride> kinds; // made once (models loaded off the render thread): traffic kinds, then the police car

  static std::shared_ptr<Roads> make(const nlohmann::json& rec); // in prepare: the graph, models, people (null without "roads")
  void lay(const std::function<float(float, float)>& ground);      // in prepare: heights and the road ground's mesh
  static void setup(Game& g);                 // load_record: traffic and people put on the roads
  static void tick(Game& g, float dt);         // every play step: drivers, people, crimes, police
  static void process(Game& g, float dt, glm::vec3 cam); // every drawn frame: the people's clips
  static void draw(const Game& g);
  static void hud(const Game& g, uint8_t* px, int w, int h); // the wanted stars
  static glm::vec3 aim(Game& g, glm::vec3 target); // the auto-player: a car to take, the way out of the police's sight
  static std::string plan(const Game& g, const std::string& how);
  static glm::vec3 steer(Game& g, glm::vec3 want); // the auto-player on the run in a car: along the road to aim's next junction
  static nlohmann::json achievements(const nlohmann::json& rec, nlohmann::json list); // Ach::list: roads.json's added
  nlohmann::json save() const;
  void load(const nlohmann::json& j);

  // for other bases (a race, deliveries, missions)
  void crime(Game& g, const std::string& what, float add = -1); // add < 0: the record's crimes table
  bool on(float x, float z, float margin = 0) const;            // on the road (pavements with margin = walk)
  glm::vec2 lane_at(int edge, int dir, int lane, float s) const; // s m from the lane's start
  float seg(int edge) const { return edges[edge].len - 2 * half; } // a lane's length between the two junctions
  int nearest_node(glm::vec2 p) const;
  std::vector<float> distances(int from) const; // road metres from one node to each (Dijkstra)
  glm::vec2 push(glm::vec3 p, float r, const Ride* self) const; // the cars as round things in the way
  static RideIn drive(const Ride& v, glm::vec3 to, float speed); // the small driver: steer to a point, hold a speed
};

void road_checks(const nlohmann::json& tmpl);                   // --sim checks
int road_pic(const nlohmann::json& tmpl, const std::string& dir); // --sim road_pic <dir>
