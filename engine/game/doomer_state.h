#pragma once
#include <cstdint>

namespace Doomer {
enum class Screen { Title, Gameplay, Results };
enum class Activity { Ready, Playing, Recovering, Loading, Paused, LoadFailed };

// Read-only presentation snapshot. Simulation owns all values and transitions.
struct HudState {
  Screen screen = Screen::Title;
  Activity activity = Activity::Ready;
  std::uint64_t elapsed_ticks = 0; // 60 Hz; floor to centiseconds for display
  int stage = 1;
  int health = 100;
  int ammo = 6;
  int reload_tick = 0; // 0 idle; 1..48 active, magazine commits at 48
  int damage_ticks = 0; // 12 at impact, then counts down
  float damage_side = 0; // -1 left, +1 right, 0 centre
  bool assisted = false;
  bool timer_enabled = false;
  int recovery_ticks = 0;
};

inline constexpr int AimX = 335, AimY = 274;
inline constexpr int Width = 640, Height = 480;
inline constexpr float VerticalFov = 59.840444f;

enum class HudAction { Activate }; // START on Title, RETRY on Results
}

