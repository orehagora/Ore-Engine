#pragma once

#include <cstdint>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>
#include <glm/vec3.hpp>
#include <nlohmann/json.hpp>

struct Game;

namespace roof_market {

inline constexpr int ticks_per_second = 120;
inline constexpr int viewport_width = 640, viewport_height = 480;
inline constexpr char title[] = "a 2d platformer made in the ore engine inspired by mario bros 1";
using Json = nlohmann::json;
using Vec3 = glm::dvec3;

// Every typed spatial coordinate is in stage space. Source records retain
// their original units and origins for provenance and actor-specific rules.
struct Bounds { Vec3 min{}, max{}; };
struct CollisionShape {
  std::string id, cell, kind, mask;
  Bounds bounds;
  std::vector<glm::dvec2> profile;
  Json data;
};
struct Stage {
  std::string id, entry_cell, next;
  int world{}, number{}, clock_seconds{};
  Vec3 spawn{};
  Json data;
};
struct Cell {
  std::string id, stage, chart;
  double origin_x{};
  Bounds bounds;
  Json data;
};
struct Edge {
  std::string id, from, to, kind, feature;
  Bounds aperture;
  Vec3 arrival{};
  bool has_aperture{}, has_arrival{}, walk{}, carry_velocity{};
  int prefix_required{-1}, prefix_after{-1}, lock_ticks{};
  int prefix_forbidden{-1};
  Json data;
};
struct Source {
  std::string id, cell, kind, feature;
  Vec3 pivot{}, visual_offset{};
  Bounds bounds;
  bool has_pivot{}, has_bounds{};
  Json data;
};
struct CampaignSpec {
  std::vector<Stage> stages;
  std::map<std::string, Cell> cells;
  std::map<std::string, Edge> edges;
  std::map<std::string, CollisionShape> shapes;
  std::map<std::string, Source> encounters, rewards;
  std::map<std::string, bool> features;
  Json cases, tables, screens;
  bool enabled(const std::string& key) const {
    auto feature = features.find(key);
    return feature != features.end() && feature->second;
  }
};

enum class Action : std::uint32_t {
  Left=1u<<0, Right=1u<<1, Run=1u<<2, Jump=1u<<3, Climb=1u<<4,
  Consent=1u<<5, Crouch=1u<<6, Fire=1u<<7, Back=1u<<8, Keys=1u<<9,
  Accept=1u<<10, Pointer=1u<<11
};
using ActionMask = std::uint32_t;
constexpr ActionMask bit(Action action) { return static_cast<ActionMask>(action); }
enum class ActionOwner { None, Attempt, Locked, Menu };
struct InputFrame {
  ActionMask pressed{}, released{}, held{};
  ActionOwner owner{ActionOwner::None};
  glm::dvec2 pointer{}; // 640 x 480 logical coordinates, top-left origin
  bool pointer_inside{};
  bool fresh(Action action) const { return (pressed & bit(action)) != 0; }
  bool down(Action action) const { return (held & bit(action)) != 0; }
};
enum class Form { Base, Grown, Ranged };
enum class Motion { Air, Ground, Wet, Climb, Crouch };
enum class Screen { Title, Loading, Play, Pause, Keys, GameOver, Ending };
struct Pose {
  std::string id, cell, phase;
  Vec3 position{}, velocity{};
  double facing{1.0};
  bool visible{true};
};
struct AttemptState {
  std::string stage, cell, support;
  Vec3 position{}, velocity{};
  Form form{Form::Base};
  Motion motion{Motion::Air};
  double facing{1.0};
  std::uint64_t tick{}, visit{};
  int clock_ticks{}, lock_ticks{}, prefix{}, kiln_hits{};
  bool harder{}, grounded{};
  std::set<std::string> paid;
  std::map<std::string, Pose> poses;
  // Runtime-owned transient source and movement state. Cleared on retry.
  Json runtime = Json::object();
};
enum class EventKind {
  Contact, Lethal, Hurt, ShotHit, Stomp, ShellHit, Pickup, Credit, Life,
  Transfer, Checkpoint, KilnBridge, KilnRanged, Clear, Timeout, Sound, Achievement
};
struct AttemptEvent {
  double toi{}; // fraction of active step, (0, 1]
  EventKind kind{EventKind::Contact};
  std::string source, phase, edge, cue;
  int ordinal{}, score{}, discs{}, lives{};
  bool eligible{true}, independent{true};
  Json data;
};
struct AttemptTransaction {
  std::uint64_t tick{}, visit{}; // active step's opening tick and owning visit
  std::vector<AttemptEvent> events;
};
struct Camera {
  Vec3 eye{}, target{};
  double fov{50.0};
  glm::dvec2 span{24.0, 18.0}; // orthographic horizontal and vertical extent
};
enum class UiAction { Play, Keys, Resume, Back, Continue, Home, Replay };
struct UiTarget {
  UiAction action{};
  glm::dvec2 min{}, max{};
};
struct Counters {
  std::int64_t lives{}, score{}, discs{}, time{}, best{};
  std::string stage;
};
struct ViewSnapshot {
  Screen screen{Screen::Title}, keys_from{Screen::Title};
  std::string stage, cell;
  Pose courier;
  Form form{Form::Base};
  Motion motion{Motion::Air};
  std::vector<Pose> poses;
  Camera camera;
  std::vector<UiTarget> targets;
  Counters counters;
  std::uint64_t tick{}, screen_ticks{};
  std::uint64_t visit{};
  bool harder{}, shortcut_used{}, continued{};
  std::vector<std::string> cues, toasts;
  std::string presentation_phase, music;
  bool replay_available{}, continue_available{}, music_paused{}, hd_text{};
  UiAction focus{UiAction::Play};
};

// Runtime owns movement, swept eligibility, residual time, active tick and
// physical mutations. Integration owns the clock budget and all receipt keys.
// A transfer draft must name its edge. Clear names the terminal edge; kiln
// latch drafts name the kiln cell, and a later clear dispatches its edge.
// Credit-bearing events carry their stable source, phase/ordinal and reserved
// delta. Achievement drafts name the award in cue, with source as the cause.
AttemptTransaction step_attempt(const CampaignSpec&, AttemptState&, const InputFrame&);

// Integration passes snapshots by const reference; only the view defines hit
// rectangles. The caller routes the returned action through session policy.
std::vector<UiTarget> view_targets(const CampaignSpec&, const ViewSnapshot&);
int run_native_view(const CampaignSpec&, class Session&);

class Session {
public:
  enum class AttemptStatus { Inactive, Active, Failed, Cleared };

  explicit Session(const CampaignSpec&, const std::string& profile_path = {});
  ~Session();
  Session(const Session&) = delete;
  Session& operator=(const Session&) = delete;
  void step(const InputFrame&);
  void apply_session_event(const AttemptTransaction&);
  ViewSnapshot snapshot() const;
  // The campaign must outlive both the live session and any prediction forks.
  std::unique_ptr<Session> fork_for_prediction() const;
  const AttemptState& attempt_state() const;
  AttemptStatus attempt_status() const;
  void configure_verification(bool hd_text, const std::string& input_trace,
                              const std::string& report_path);

private:
  struct State;
  explicit Session(std::unique_ptr<State>);
  std::unique_ptr<State> state_;
};

} // namespace roof_market
