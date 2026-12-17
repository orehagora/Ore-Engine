#pragma once

#include "../contracts.h"
#include "presentation.h"
#include "ps1.h"
#include <functional>
#include <optional>

namespace roof_market {

enum class CameraMode { Gameplay, MatchedCell, InspectCell };
struct JointPose {
  float stride{}, wing{}, tail{}, lean{}, attack{};
};

// Pure sampled joint angles. The snapshot's clock owns pose advancement.
JointPose animate_pose(const ViewSnapshot&, const Pose&);
::View view_camera(const CampaignSpec&, const ViewSnapshot&, CameraMode = CameraMode::Gameplay);

// The caller owns the current Ore GL context and a 640 x 480 framebuffer.
class NativeScene {
public:
  NativeScene();
  ~NativeScene();
  NativeScene(const NativeScene&) = delete;
  NativeScene& operator=(const NativeScene&) = delete;
  void draw(const CampaignSpec&, const ViewSnapshot&, CameraMode = CameraMode::Gameplay) const;
private:
  struct Geometry;
  std::unique_ptr<Geometry> geometry_;
};

struct UiPresentation {
  std::optional<UiAction> focus, pressed;
  // Optional reviewed overlays, already fitted to these buttons. The caller
  // only supplies entries whose independent element review has passed.
  std::map<UiAction, std::string> approved_focus_art, approved_pressed_art;
};
class NativeInterface {
public:
  explicit NativeInterface(std::string asset_root = "res://assets/games/roof_market_verification/");
  ~NativeInterface();
  NativeInterface(const NativeInterface&) = delete;
  NativeInterface& operator=(const NativeInterface&) = delete;
  // Bottom-up RGBA. Text alone can be composed after the native layer is expanded.
  void draw(const CampaignSpec&, const ViewSnapshot&, const UiPresentation&, uint8_t* native,
            bool hd_text = false) const;
  void draw_hd_text(const CampaignSpec&, const ViewSnapshot&, uint8_t* frame) const;
  std::vector<std::string> missing_resources() const;
private:
  struct Art;
  std::unique_ptr<Art> art_;
};

std::optional<UiAction> view_hit_target(const std::vector<UiTarget>&, glm::dvec2 logical);
std::optional<glm::dvec2> view_pointer(glm::dvec2 drawable, PictureSize output);

// Pass the accepted cue batch once. Music describes the desired transport
// state; the host mixer keeps its playheads across calls and interruptions.
void present_sound(const CampaignSpec&, const ViewSnapshot&, const std::function<void(const std::string&)>&,
                   const std::function<void(const std::string&, bool paused)>& music = {});

} // namespace roof_market
