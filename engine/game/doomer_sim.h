#pragma once
#include "doomer_state.h"
#include "world.h"
#include <limits>
#include <optional>

struct Game;

namespace Doomer {
constexpr float Dt = 1.f / 60, Radius = .30f, Hull = 1.75f, ShotRange = 18.f;
constexpr float NoHit = std::numeric_limits<float>::infinity();

struct Input {
  glm::vec2 move{0}, look{0};
  bool jump = false, fire = false, reload = false;
};

struct Box {
  glm::vec3 p, half;
  float yaw = 0;
  bool movement = true, shots = true, visible = true;
  std::string id, material, glb;
  glm::vec3 model_offset{0}, model_scale{1};
};
struct Sentinel {
  std::string id, glb;
  glm::vec3 p, normal, facing;
  int windup, recovery, damage;
  int hp = 96, visible_ticks = 0, attack = 0, hit_response_ticks = 0;
  int barrel = -1, locked_barrel = -1, held_attack = 0, shutdown_elapsed = 0;
  bool target_locked = false, lock_valid = false, released = false, flash = false;
  glm::vec3 locked{0}, hit_at{0}, flash_at{0};
  glm::vec3 at(glm::vec3 tyn) const;
};

struct SentinelBarrelPose {
  glm::mat4 carriage, barrel; // local to root and carriage, respectively
  glm::vec3 lip, axis; // world space
};
glm::mat4 sentinel_instance(const Sentinel& e);
SentinelBarrelPose sentinel_barrel(const Sentinel& e, int side, int tick, int release_tick);
int sentinel_pose_tick(const Sentinel& e, int release_tick);
float sentinel_hit_blend(const Sentinel& e);

struct Stage {
  int number = 1;
  glm::vec3 start{0}, goal{0}, normal{0,0,-1};
  float yaw = 0, width = 3.4f, height = 2.9f;
  bool timed = false;
  std::string next, replay, held_glb;
  std::optional<glm::vec3> audio_vent;
  std::vector<Box> boxes;
  std::vector<Sentinel> sentinels;
};
struct Round {
  glm::vec3 p, dir;
  float travel;
  int damage; // 0 is a player nail
};
struct Contact {
  float t = NoHit;
  glm::vec3 normal{0};
  int target = -1;
  const Box* surface = nullptr;
  bool armour = false;
};
struct Runtime {
  HudState hud;
  Stage stage;
  std::vector<Sentinel> enemies;
  std::vector<Round> rounds;
  World world;
  Mesh effect_mesh;
  Input input, held;
  bool jump_edge = false, fire_edge = false, reload_edge = false;
  bool inhibit_jump = true, inhibit_fire = true, inhibit_reload = true;
  bool grounded = false, pause_arrival = false, pending_replay = false;
  int grace = 0, jump_buffer = 0, recovery = 0, spawn_grace = 0;
  float footstep_distance = 0;
  int deaths = 0, cooldown = 0, empty_delay = 0, recoil = 0, transfer_ticks = 0;
  bool fresh_fire = false;
  bool entry_pending = false;
  double crossing_adjustment = 0; // fractional correction in 60 Hz ticks
  const Model* held_model = nullptr;
  std::vector<const Model*> sentinel_models;

  ~Runtime();
  bool configure(const nlohmann::json& rec, bool render);
  void spawn(Game& g);
  void sample(const Input& in);
  void flush();
  void step(Game& g);
  void draw(const Game& g, const glm::mat4& view) const;
  void prepare_render();
  Contact world_cast(glm::vec3 p, glm::vec3 d, float radius, bool movement) const;
  Contact nail_cast(glm::vec3 p, glm::vec3 d, float radius) const;
  bool muzzle_clear(const Sentinel& e, int side, glm::vec3 aim) const;
  float gate_time(glm::vec3 from, glm::vec3 to) const;
  void move(Game& g, bool jump);
  void weapon(Game& g, bool press, bool reload);
  void sentinels(Game& g);
  float projectiles(Game& g, glm::vec3 previous, float terminal);
};

glm::vec2 threat_mix(const Runtime& runtime, const Game& game, glm::vec3 source);
}
