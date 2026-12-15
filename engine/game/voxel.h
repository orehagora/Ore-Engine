#pragma once
// game/voxel.gd: the block sandbox's world: 1 m blocks in chunks of 16 x 16 columns, 48 high, made around the player
// from the seed and dropped behind; the same seed is the same world as Godot's. Blocks are game/sandbox/blocks.json
// (ids in file order). Data and meshes are made on worker threads (never more than MAX_JOBS at once, below-normal
// priority); finished meshes go to GL on the render thread a few at a time (update), the old mesh drawn until then.
// Names are voxel.gd's (its "_" members are public: sandbox.gd reads them too).
#include "gd.h"
#include "worldgen.h"
#include <array>
#include <atomic>
#include <memory>
#include <thread>

struct CellLess { bool operator()(const glm::ivec3& a, const glm::ivec3& b) const { return a.x != b.x ? a.x < b.x : a.y != b.y ? a.y < b.y : a.z < b.z; } };
using Cells = std::map<int, int>; // index in a chunk (x + z * W + y * AREA) -> block id
struct Aabb { glm::vec3 position, size; };

struct Voxel {
  static constexpr int W = 16, H = 48, AREA = W * W, MAX_JOBS = 3;
  struct Made { std::vector<uint8_t> d; std::vector<glm::ivec3> trees; };            // generate's {"d", "trees"}
  struct Arrays { std::vector<Vertex> v; std::vector<uint32_t> idx; double ms = 0; }; // mesh_arrays (ms: Ore's timing)
  struct Hit { glm::ivec3 cell{0}, normal{0}; int id = -1; float t = 0; };          // ray's dictionary; id -1 = {}
  struct Img { int w = 0, h = 0; std::vector<uint8_t> rgb; };                         // an Image (FORMAT_RGB8)

  // declared first: moving a new world in waits for the old one's jobs before anything else changes
  struct Job { bool mesh = false; Cells edits; std::thread t; std::atomic<bool> done{false}; Made made; Arrays arrays; ~Job() { if (t.joinable()) t.join(); } };
  std::map<Chunk, std::unique_ptr<Job>> _jobs;

  nlohmann::json spec, realms;
  std::vector<nlohmann::json> defs; // block definitions by id
  std::map<std::string, int> ids;   // block name -> id
  std::map<Chunk, std::vector<uint8_t>> data;
  std::map<Chunk, Cells> edits;      // what was mined and placed, kept for the session when the chunk is dropped
  std::map<Chunk, std::vector<glm::ivec3>> trees; // the lowest log of each tree
  std::map<glm::ivec3, int, CellLess> lights;     // torches and lamps
  std::map<glm::ivec3, int, CellLess> facing;     // quarter turns of a model block
  std::map<int, std::string> models;              // block id -> .glb
  std::map<Chunk, Mesh> meshes;
  std::map<Chunk, std::vector<Placed>> model_nodes; // each chunk's model blocks (Godot: the mesh's children)
  std::map<Chunk, int> faces;                     // faces drawn
  std::map<Chunk, std::pair<double, int>> mesh_stats; // Ore: the last mesh's making time (ms, off-thread) and triangles
  bool sync = false; // tests: build everything at once on the calling thread
  GLuint tex = 0;    // the material's texture array
  std::vector<Img> images;
  int crack_layer = 0, radius = 4, water = 17;
  std::map<Chunk, Cells> structures; // planned buildings, laid over the seed's blocks (filled by `plan`)
  std::function<void()> plan;        // called once the noise is set, before the first chunks (empty: no structures)
  std::function<void(glm::ivec3)> edited; // every set_block (creature_navigation: paths through it are made again)
  glm::vec3 target{-9999.0f};        // the shader's looked-at block (lowest corner) and mining progress 0..1
  float crack = 0;

  std::set<Chunk> _dirty; // chunks whose mesh must be made again (an edit)
  std::vector<int> _lay;          // id * 6 + face -> texture layer
  std::vector<GdColor> _tint;     // id * 6 + face -> colour (alpha 0 = glows)
  std::vector<uint8_t> _solid, _opaque, _small, _cross, _level;
  std::vector<glm::vec3> _scale, _centre;
  std::vector<std::vector<Aabb>> _parts;
  FastNoiseLite _temp, _moist, _hills, _rolls, _ridge, _cave_a, _cave_b, _hall, _rn, _rn2;
  int _melt = -2;
  std::vector<glm::vec2> _at;
  std::array<std::array<glm::vec3, 4>, 6> _corner;
  std::array<std::array<glm::vec2, 4>, 6> _uv;
  Chunk _here{1 << 20, 0};
  std::map<Chunk, Arrays> _ready; // made meshes waiting for GL (render thread)

  Voxel() = default;
  Voxel(Voxel&&) = default; // only with no jobs running (setup leaves none)
  Voxel& operator=(Voxel&&) = default;
  ~Voxel() { _jobs.clear(); } // nothing may still be writing into a job when the world goes away

  void setup(const nlohmann::json& s, glm::vec3 around); // any thread (GL objects are promised off the render thread)
  void _textures();
  static Img _ore(const Img& grey, GdColor stone, GdColor fleck, uint32_t seed);
  static Img _cracks(int stage);
  static std::vector<Aabb> form_boxes(const nlohmann::json& d);
  static Chunk chunk_of(glm::vec3 at);
  std::vector<float> weights(double x, double z) const;
  int top(int x, int z) const;
  std::string realm_at(double x) const;
  int _realm_floor(int x, int z, const nlohmann::json& r) const;
  Made _realm_chunk(Chunk c, const Cells& changed, const nlohmann::json& r) const;
  int _top(int x, int z, const std::vector<float>& w) const;
  static int _biome(const std::vector<float>& w);
  Made generate(Chunk c, const Cells& changed) const; // any thread: reads only
  void _pond(std::vector<uint8_t>& d, const std::vector<int>& tops, Chunk c) const;
  void _caves(std::vector<uint8_t>& d, const std::vector<int>& tops, int ox, int oz, GodotRng& rng) const;
  Arrays mesh_arrays(const std::vector<uint8_t>& d, const std::array<std::vector<uint8_t>, 4>& nb) const; // any thread
  int _cell(const std::vector<uint8_t>& d, const std::array<std::vector<uint8_t>, 4>& nb, int x, int y, int z) const;
  int get_block(glm::ivec3 c) const; // -1 where the world is not made yet
  bool solid(glm::ivec3 c) const;
  void set_block(glm::ivec3 c, int id); // render thread (game thread)
  int surface(int x, int z) const;
  Hit ray(glm::vec3 from, glm::vec3 dir, float reach, bool fluids = false) const;
  void update(glm::vec3 around); // every frame, render thread: jobs in and out, far chunks dropped, meshes to GL
  bool _remesh();
  void _start_data(Chunk c);
  void _start_mesh(Chunk c);
  void _run(Chunk c, std::unique_ptr<Job> job, std::function<void()> work);
  void _finish(Chunk c, Job& job);
  void _place(Chunk c, Arrays& arrays); // a made mesh to GL (render thread, or promised off it)
  void _models(Chunk c);
  bool _ready_around(Chunk c) const;
  void draw() const;  // between ps1_begin and ps1_end
  void free_all();    // render thread: waits for the jobs, frees every GL object
};
