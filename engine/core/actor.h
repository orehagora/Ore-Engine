#pragma once
// ps1/ps1_actor.gd: a kit character (rigid parts turning at their joints) with per-part tints, the mouth picture,
// the shared clips of assets/anims with cross-fades, two-bone IK for arms and legs, and a head that looks; and the
// record's "swap": another head, hair, headwear, glasses or accessory grafted on, size words, the glow look.
#include "world.h"
#include <map>

bool clip_ready(const std::string& name); // a clip (assets/anims, or the Mixamo library) loaded now, at a loading moment
std::vector<std::string> actor_clip_names();
float actor_clip_seconds(const std::string& name);
bool head_own(const std::string& part); // ears, mouth and the like: they come with the head model

struct Actor {
  struct Reach { glm::vec3 to, pole; };
  Model model;
  nlohmann::json info;               // the body's sidecar
  std::map<std::string, int> parts;  // part name -> node
  std::map<std::string, Reach> ik;   // "hand_L" | "hand_R" | "foot_L" | "foot_R": global target and pole direction
  glm::mat4 at{1};                   // where the actor stands (Godot: the actor node's transform)
  bool looking = false;
  glm::vec3 look_target{0};          // global
  float mouth = 0;                   // 0 closed .. 1 open
  bool talk_mouth = true;
  float tween = 0;
  std::string clip;
  float time = 0, blend = 0;
  glm::quat look{1, 0, 0, 0};

  bool setup(const std::string& glb_res, const nlohmann::json& tints, const nlohmann::json& swap = nlohmann::json::object());
  void play(const std::string& name, float blend = 0.18f); // cross-fades from whatever the body is doing now
  void update(float dt);
  void pose_change();
  void draw() const { model_draw(model, at * inner_); }
  std::vector<int> head_extras() const; // the headwear grafted on the head (not its face, hair or ears)
  nlohmann::json visible_part_colours() const;
  glm::vec3 joint(const std::string& part) const { auto i = parts.find(part); return glm::vec3(i == parts.end() ? at[3] : global(i->second)[3]); }

private:
  glm::mat4 inner_{1};               // the model root inside the actor: size words scale it round the hips
  glm::vec3 size_{1};
  float mouth_y_ = 0;
  nlohmann::json face_;              // the sidecar of whichever model the head came from (its mouth pictures)
  std::map<int, GLuint> print_tex_; // a printed garment's own sheet while a colour word covers it (set_tints)
  std::map<std::string, int> mats_;  // part name -> node with a material
  std::map<std::string, std::string> colours_; // part -> its own model's colour
  std::map<std::string, glm::vec3> rest_;
  std::map<std::string, glm::quat> from_;
  std::map<int, glm::quat> tween_from_;
  glm::vec3 tween_hips_{0};
  float tween_t_ = 0;
  glm::mat4 global(int node) const;
  void set_global_basis(int node, const glm::mat3& b);
  void aim(int node, glm::vec3 bone, glm::vec3 to, glm::vec3 back);
  void reach(const char* upper, const char* lower, const char* end, glm::vec3 target, glm::vec3 pole);
  void adopt(int root, const nlohmann::json& sidecar, bool with_root);
  void drop(int node);
  std::vector<int> children(int node) const;
  int graft(const Model& donor, int piece, int under); // copies a donor's subtree under one of this model's nodes
  void graft_head(const std::string& donor);
  void graft_onto_head(const std::string& donor, const std::function<bool(const std::string&)>& wanted, bool on_hair = false,
                       const char* at = "head");
  void clear_hair(const std::vector<std::string>& names);
  void tuck_skull(int head);
  void set_tints(const nlohmann::json& tints);
};
