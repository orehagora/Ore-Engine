#pragma once
// ps1/ps1_world.gd: a room or a level from a record's items, .glb models read at run time and dressed with their
// sidecar's part colours. Plus the two bits of Godot that seeded content depends on (its RNG and Array hash).
#include "ps1.h"
#include <glm/gtc/quaternion.hpp>
#include <array>
#include <initializer_list>
#include <map>
#include <nlohmann/json.hpp>

std::string res_path(const std::string& res); // "res://a/b" -> <Godot project>/a/b
nlohmann::json read_json(const std::string& path); // null when missing or broken
glm::vec3 v3(const nlohmann::json& a);

struct Node {
  std::string name;
  int parent; // index into Model::nodes (parents come first), -1 at the top
  glm::vec3 pos, scale;
  glm::quat rot;
  Mesh mesh; // count 0: no mesh
  Material mat;
  bool visible = true;           // false hides its children too (an actor's dropped piece)
  bool has_basis = false;        // a full 3x3 set from a global basis (IK on a scaled actor): may hold shear
  glm::mat3 basis{1};
  std::vector<Vertex> verts;     // the mesh's vertices and indices, kept for its box and reshaping (actors)
  std::vector<uint32_t> idx;
  size_t surface0 = 0;           // vertices of its first primitive (Godot's surface 0)
  std::vector<int> skin;
  std::vector<glm::mat4> inverse_bind;
  std::vector<glm::uvec4> joints;
  std::vector<glm::vec4> weights;
};
struct Model { std::vector<Node> nodes; Bounds placed_bounds; };
Model model_read(const std::string& glb); // nodes, meshes and each mesh's own texture; untinted
const Model& model_cached(const std::string& glb); // model_read once per file (copies share the GL meshes)
const Model* load_glb(const std::string& res, const nlohmann::json& tints); // World.load_glb: dressed and cached
glm::mat4 node_local(const Node& n);
// local: nodes whose own transform is replaced this draw (a part being turned, a creature's motion)
void model_draw(const Model& m, const glm::mat4& at, const std::map<int, glm::mat4>* local = nullptr);
GLuint texture_file(const std::string& path); // a picture file, mipmapped, cached by path

struct Placed {
  const Model* model;
  glm::mat4 at;
  std::string glb;
  float scale = 1;
  bool visible = true;              // a pickup once collected
  std::map<int, glm::mat4> local;   // see model_draw
  nlohmann::json c;                 // the item's part colours (a humanoid creature's actor takes them)
};
void placed_draw(const Placed& p);
struct Solid { glm::vec3 centre, size; float yaw; }; // a CollisionShape3D BoxShape3D (yaw in radians)
struct Slope { glm::vec3 p; float yaw, width, run, top; }; // a ramp (sidecar "slope"): from p.y at its +z end up to p.y + top at its -z end
float slope_floor(const Slope& s, float x, float z); // its surface over (x, z); -1e9 off it
struct Effect { std::string name; glm::vec3 at; double t = 0; }; // an effect playing: assets/effects/<name>/<name>.glb
struct BlockTriangle {
  std::array<glm::vec3, 3> points;
  glm::vec3 normal;
};
struct BlockPrismSide {
  glm::vec2 start, end, outward;
};
struct BlockCollider {
  glm::vec3 low, high;
  std::vector<BlockTriangle> triangles;
  std::vector<BlockPrismSide> prism_sides;
};
struct World {
  std::vector<Placed> items;
  std::vector<Solid> solids; // ps1_world.gd build(rec, solid = true): glb items with a sidecar "solid" (or "solid_boxes"), boxes not "ghost"
  std::vector<Slope> slopes; // glb items with a sidecar "slope", not "ghost" (the mover walks up them)
  std::vector<Effect> fx;        // effects spawned in play (fx_spawn), drawn by world_draw, aged by fx_step
  Mesh boxes; // every box item in one mesh, drawn with world_material()
  Mesh panes; // box items with "glass": 1 (still solid unless "ghost"), drawn see-through
  std::vector<std::pair<Mesh, Material>> grid_meshes;
  std::vector<BlockCollider> grid_colliders;
  View env;   // sky, ambient, sun, fog (camera left to the caller)
};
World world_build(const nlohmann::json& rec);
void world_draw(const World& w);
void world_free(World& w);
// Effects: each model's sidecar "fx" {life, scale [from, to], rise} says how it plays (grows and rises, then gone).
void fx_preload(); // every assets/effects model read in; call at a free moment (loading), so a spawn or a draw reads no file
bool fx_spawn(World& w, const std::string& name, glm::vec3 at); // false (nothing spawned) when that model is not there
void fx_step(World& w, double dt);
bool fx_draw(const std::string& name, glm::vec3 at, double t); // false when that model is not there (the caller draws its own) // the code-built pieces' mesh (models stay cached)
const Material& world_material(); // the shared grey noise texture of code-built pieces
void box_add(std::vector<Vertex>& v, std::vector<uint32_t>& idx, glm::vec3 p, glm::vec3 s, const uint8_t col[4]);
void vertex_colour(uint8_t out[4], glm::vec3 linear, float alpha); // stored as Godot stores it: 8 bits, truncated

// Godot's RandomNumberGenerator (PCG32: seed, randf, randf_range, randi_range).
struct GodotRng {
  uint64_t state = 0, inc = (1442695040888963407ULL << 1) | 1;
  explicit GodotRng(uint64_t seed);
  uint32_t next();
  float randf();
  float range(float from, float to) { return randf() * (to - from) + from; }
  double randd();
  double global_randf() { return next() / 4294967296.0; } // GDScript's global randf() (Math::randf): one draw, not RandomPCG::randf's two
  double range_d(double from, double to) { return randd() * (to - from) + from; } // GDScript randf_range (Math::random(double))
  int range(int from, int to);
};
uint32_t godot_hash(std::initializer_list<int64_t> ints, const char* tail = nullptr); // GDScript hash([a, b, c(, "tail")])
uint32_t godot_hash_cell(int x, int y, int z, int64_t i); // GDScript hash([Vector3i(x, y, z), i])
nlohmann::json sidecar(const std::string& glb_res); // <model>.json beside a .glb (cached; null when none)
