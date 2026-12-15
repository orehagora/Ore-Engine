#pragma once
// ps1/ps1_creature.gd: creature motion, one shared set per animation category (the sidecar's "anim"), found by part
// names alone: humanoid (the player's clips through an Actor), blob, quadruped, flyer; static gets none. The world
// calls set_state() and sets velocity; process() moves the parts every drawn frame. Also game/blocky.gd's model.
#include "actor.h"
#include <functional>
#include <memory>

struct Motion {
  std::string anim = "static", state = "idle";
  bool wander = false;              // a critter's slow round where it was placed
  glm::vec3 velocity{0};            // world space, m/s
  const Model* model = nullptr;     // shared (cached) model; per-creature transforms in `local`
  std::shared_ptr<Actor> actor;     // humanoid: rebuilt as an actor playing the player's clips
  std::map<int, glm::mat4> local;   // node -> its transform this frame (model_draw)

  // anim: the category; glb/tints: a humanoid's actor; false when nothing moves
  bool setup(const Model* m, const std::string& anim, bool wander, const std::string& glb = "", const nlohmann::json& tints = nlohmann::json::object(),
             const nlohmann::json& swap = nlohmann::json::object()); // swap: Actor::setup's grafted parts (a composed look)
  void set_state(const std::string& s);
  // placed: the placed node's global transform; cam: the camera; height: the ground under a wandering critter
  void process(float delta, const glm::mat4& placed, glm::vec3 cam, const std::function<float(float, float)>& height = nullptr);
  void draw(const glm::mat4& placed) const;
  nlohmann::json save() const;
  void load(const nlohmann::json& j);

  std::map<int, glm::mat4> rest;
  std::vector<std::pair<int, int>> legs, arms; // leg: [node, set 0/1]; blocky's arms: [arm, the leg it swings with]
  std::vector<std::pair<int, float>> wings, jaws; // [node, side]
  std::vector<int> lids, tails;
  std::vector<std::pair<int, glm::vec3>> glows; // [node, its mesh's middle]
  float leg_len = 0.5f, t = 0, st = 0, open = 0, phase = 0, beat = 0, swing = 0, s = 1, lift = 0, lean = 0, yaw = 0, round = 0;
  glm::vec3 off{0}, home{1e30f};
  std::string before = "idle";
};

// game/blocky.gd build: the built-in "blocky_human", six boxes in flat colours (part -> "#rrggbb", #bcbcbc where none),
// a quadruped whose arms swing with the opposite leg. Cached per colour set.
const Model* blocky_model(const nlohmann::json& colours);
extern const float BLOCKY_SIZE[3];
extern const char* const BLOCKY_PARTS[6];
