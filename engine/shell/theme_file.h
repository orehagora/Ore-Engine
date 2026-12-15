#pragma once
// A shell theme's theme.json words (assets/menus/themes/README.md): shared by the shell and ore_tests, no ImGui here.
#include <nlohmann/json.hpp>
#include <cstdint>
#include <string>

namespace theme {
inline constexpr const char* colour_keys[] = {"canvas", "panel", "inset", "raised", "edge", "shadow", "text", "muted", "rail",
                                              "accent", "accent_surface", "hover_surface", "active_surface", "ready", "warning", "danger"};
inline constexpr const char* optional_colour_keys[] = {"field_tint", "button_text"};
// The theme's PNGs: file, width, height (missing ones fall back to code-drawn widgets).
struct Picture { const char* file; int width, height; };
inline constexpr Picture pictures[] = {{"frame.png", 960, 540}, {"button.png", 360, 80}, {"active.png", 360, 80},
                                       {"header.png", 360, 80}, {"eye.png", 64, 64},    {"pick.png", 64, 64},
                                       {"refresh.png", 64, 64}, {"person.png", 64, 64}};

// "#rrggbb" -> opaque IM_COL32 order (0xAABBGGRR); false for anything else.
inline bool parse_hex(const nlohmann::json& value, uint32_t& out) {
  if (!value.is_string()) return false;
  const std::string s = value.get<std::string>();
  if (s.size() != 7 || s[0] != '#') return false;
  uint32_t rgb = 0;
  for (size_t i = 1; i < 7; ++i) {
    const char c = s[i];
    const int digit = c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : c >= 'A' && c <= 'F' ? c - 'A' + 10 : -1;
    if (digit < 0) return false;
    rgb = rgb << 4 | (uint32_t)digit;
  }
  out = 0xFF000000u | (rgb & 0xFF) << 16 | (rgb & 0xFF00) | (rgb >> 16 & 0xFF);
  return true;
}
}
