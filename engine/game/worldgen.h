#pragma once
// game/worldgen.gd: the endless world (a record's "world") as square chunks made around the player and dropped behind:
// one coloured ground sheet each and things on a jittered grid, all from the seed, so the same record gives the same
// place as in Godot; goal gates when "gate_every" asks for them; the things worth walking up to.
#include "world.h"
#include <FastNoiseLite.h>
#include <atomic>
#include <map>
#include <memory>
#include <set>
#include <thread>

using Chunk = std::pair<int, int>; // Vector2i
constexpr float INF = 1e30f;       // Vector3.INF stands for "none" (a vector with x == INF)

struct Notable { glm::vec3 at; std::string name; nlohmann::json use; std::string key; };

struct WorldGen {
  // declared first: a world moved in waits for the old one's chunk build (as Voxel's jobs)
  struct Job { Chunk c; World w; std::vector<Notable> notes; std::vector<float> corners; std::thread t; std::atomic<bool> done{false}; ~Job() { if (t.joinable()) t.join(); } };
  std::unique_ptr<Job> job_;
  static inline bool threads = false; // the game worker: update's one chunk is made on a thread (Voxel's way); tests and --sim make it in place
  WorldGen() = default;
  WorldGen(WorldGen&&) = default; // only with no chunk being made (setup leaves none)
  WorldGen& operator=(WorldGen&&) = default;
  ~WorldGen() { job_.reset(); } // nothing may still be building into this world when it goes away
  nlohmann::json spec;
  std::map<Chunk, World> chunks;
  std::set<Chunk> found;  // gates the player has reached
  bool changed = false;   // a chunk was added or removed (the path-finder rebuilds its map)
  std::map<Chunk, std::vector<Notable>> notables;
  std::set<std::string> seen; // "x,z" of notables the player has already visited
  std::function<bool(double x, double z)> keep_clear; // road_network_traffic: no props here (read on the chunk thread: immutable data only)
  void setup(const nlohmann::json& s, glm::vec3 around);
  Chunk chunk_of(glm::vec3 at) const;
  void update(glm::vec3 around, int budget = 1); // on the render thread: it frees GL meshes; a budget over 1 makes them all here and now
  const Notable* next_notable(glm::vec3 from, float within = 9999) const;
  const Notable* next_notable_ahead(glm::vec3 from, glm::vec3 heading) const;
  Placed* node_at(const Notable& n);
  bool has_gate(Chunk c) const;
  glm::vec3 gate_at(Chunk c);
  glm::vec3 next_gate(glm::vec3 from);
  static constexpr double WATER_LEVEL = -1.7; // the water's surface (worldgen.cpp WATER)
  double height(double x, double z);
  float surface(float x, float z); // the ground's collision: the drawn triangles where the chunk is made, else height()
  std::pair<int, int> ground(double x, double z);
  void free_all(); // every chunk's GL meshes (render thread)
  std::vector<float> weights(double x, double z);

private:
  float size_ = 16;
  double deep_ = 0, deep_max_ = 8; // swimming_deep_water: how much deeper lakes are made (0: flat water, as before)
  std::vector<Chunk> queue_;
  std::map<Chunk, std::vector<float>> corners_; // each chunk's (n+1) x (n+1) corner heights
  FastNoiseLite temp_, moist_, dense_, hills_, bumps_, trail_, grain_;
  std::vector<glm::vec2> at_;
  glm::vec3 start_{0};
  std::map<std::string, float> feet_;
  double raw_height(double x, double z, const std::vector<float>& w);
  double thicket(double x, double z);
  glm::vec4 colour(double x, double z);
  float foot(const std::string& glb);
  World build(int cx, int cz, std::vector<Notable>& notes, std::vector<float>& corners); // any thread (one at a time): GL objects promised
};
