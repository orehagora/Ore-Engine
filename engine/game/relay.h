#pragma once

#include "world.h"
#include <array>
#include <map>
#include <string_view>

struct Game;

struct Relay {
  struct Surface {
    std::string id;
    glm::vec3 centre, size, normal;
  };
  struct Gate {
    int surface = -1;
    glm::vec3 centre{0}, normal{0}, right{0}, up{0};
  };
  struct Prop {
    glm::vec3 centre{0}, velocity{0};
    bool present = false, held = false, mirror = false;
  };
  struct Ray {
    glm::vec3 from, to;
  };

  static std::shared_ptr<Relay> make(const nlohmann::json& record);
  static std::string look(const nlohmann::json& record);
  bool shows(const char* line) const;
  void die(Game& g) { respawn(g); }
  bool hurt(Game& g, float damage);
  float edge_alpha() const;
  float health = 0;
  void reset(Game& g);
  void tick(Game& g, glm::vec3& movement, float dt);
  void traverse(Game& g, glm::vec3& feet, glm::vec3& velocity, float dt);
  void launch_velocity(glm::vec3 feet, glm::vec3& velocity, float dt);
  void check_launch_contact(Game& g, bool crossed);
  nlohmann::json landing_checks = nlohmann::json::array();
  void append_solids(std::vector<const Solid*>& solids) const;
  void draw() const;
  void render_views(const Game& g, const View& view);
  void draw_windows(const View& view) const;
  void draw_projector(const glm::mat4& camera) const;
  bool ready_to_exit(const Game& g) const;
  bool operational(const Game& g) const;
  bool projector_available() const;
  bool projector_visible(const Game& g) const { return projector_available() && operational(g); }
  static void clear_campaign_projector(const Game& g);
  glm::vec3 channel_colour(size_t channel) const;
  std::string controls_hint() const;
  bool linked() const;
  bool guided() const { return spec.contains("guide"); }
  std::string status() const;
  bool has_use() const { return spec.contains("cube") || spec.contains("control") || spec.contains("pedestals") || spec.contains("chamber_switches"); }
  size_t ball_count() const { return balls.size(); }
  bool shoot(Game& g, int colour, glm::vec3 origin, glm::vec3 direction);
  void release();

  unsigned buttons = 0;
  int traversals = 0, flings = 0, retries = 0;
  std::string chamber, hint;
  std::array<Gate, 2> gates;
  nlohmann::json save() const;
  void restore(Game& g, const nlohmann::json& saved);

private:
  void install_anchors();
  bool anchor(size_t channel, const std::string& surface_id);
  bool transfer(glm::vec3& centre, glm::vec3& velocity, float radius, float half_height,
                float dt, glm::vec3* look = nullptr) const;
  void carry(Game& g);
  void reset_optics(Game& g);
  bool use_optic(Game& g);
  void tick_optics(Game& g, float dt);
  void draw_optics() const;
  void load_optics(Game& g, const nlohmann::json& saved);
  void guide(Game& g, glm::vec3& movement, float dt);
  const Ray* flow_at(glm::vec3 position) const;
  glm::vec3 flow_direction(const Ray& ray) const;
  void update_beam(Game& g);
  void update_scaffold(Game& g, float dt);
  bool use_chamber_switch(Game& g);
  void tick_chamber_devices(Game& g, float dt);
  bool tick_ball(Game& g, float dt);
  void draw_chamber_devices() const;
  void draw_props() const;
  glm::vec3 tint(std::string_view role) const;
  void respawn(Game& g);
  void make_meshes();

  nlohmann::json spec;
  std::map<std::string, glm::vec3, std::less<>> palette;
  nlohmann::json projector_parts, projector_indicators;
  mutable std::array<std::unique_ptr<Model>, 4> projector_views;
  std::vector<Surface> surfaces;
  std::vector<Ray> rays;
  std::vector<Solid> bridges;
  Prop cube;
  struct MobileOptic {
    glm::vec3 p{0}, velocity{0};
    bool disabled = false;
    float seen = 0, clock = 0;
    int shots = 0;
  };
  struct Launcher { float seen = 0, clock = 0; };
  struct Rocket { glm::vec3 centre{0}, velocity{0}; float age = 0; size_t from = 0; };
  std::vector<Launcher> launchers;
  std::vector<Rocket> rockets;
  std::vector<bool> panes_broken;
  std::vector<Solid> panes;
  float hurt_pulse = 0, calm = 0, hit_roll = 0;
  bool healing = false;
  size_t part = 0;
  float scaffold_dir = 1;
  std::vector<float> switch_timers;
  int fly(const Game& g, glm::vec3& centre, glm::vec3& velocity, float radius, float dt, glm::vec3& normal) const;
  bool tick_rockets(Game& g, float dt);
  bool blast(Game& g, glm::vec3 at, const nlohmann::json& source);
  void tick_health(Game& g, float dt);
  bool sees(const Game& g, glm::vec3 from, glm::vec3 to, float range) const;
  glm::vec3 cube_home() const;
  const nlohmann::json* parts() const;
  std::vector<MobileOptic> mobile_optics;
  std::vector<Ray> optical_paths, sentry_sights;
  std::vector<bool> optical_sensors;
  int carried_optic = -1;
  Solid door{};
  Solid ballast{};
  Solid stop_panel{};
  float stop_panel_seconds = 0;
  Solid scaffold{};
  struct GelDrop { glm::vec3 centre, velocity; float age = 0; bool crossed = false; };
  std::vector<GelDrop> gel_drops;
  std::vector<std::string> painted_targets;
  float drip_timer = 0;
  glm::vec3 last_curtain_cargo{0};
  bool saw_curtain_cargo = false;
  float scaffold_fraction = 0, ridden_distance = 0;
  bool scaffold_moving = false;
  std::string active_launch;
  glm::vec3 takeoff{0};
  float launch_age = 0, launch_gravity = 0;
  bool launched_carrying = false;
  bool use_was = false, reset_was = false, clear_was = false, plate_down = false;
  bool receiver_on = false, door_open = false, door_latched = false, coating_on = false, moved_bridge = false;
  bool delivered_ballast = false, incinerated = false, ball_caught = false;
  struct Ball { glm::vec3 centre{0}, velocity{0}; float age = 0; };
  std::vector<Ball> balls;
  float ball_wait = 0;
  bool projector_owned = false, exit_field_crossed = false;
  size_t signal_stage = 0;
  unsigned buttons_were = 0;
  float cooldown = 0, message_time = 0, door_lift = 0;
  float elapsed = 0;
  size_t guide_step = 0;
  float guide_age = 0, guide_settle = 0;
  int guide_crossings = 0;
  std::string message;
  Mesh box, ring, aperture;
  std::array<Target, 2> views{};
  std::array<bool, 2> view_valid{};
  GLuint window_program = 0;
  int view_width = 0, view_height = 0;
};
