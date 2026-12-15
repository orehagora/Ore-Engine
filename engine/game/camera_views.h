#pragma once

#include <algorithm>
#include <cmath>
#include <limits>
#include <nlohmann/json.hpp>
#include <string_view>
#include <vector>

// Optional dimensions use the camera rig's normal settings when omitted.
struct CameraView {
  bool interior = false;
  float distance = 0, height = 0, side = 0, fov = 0;

  static std::vector<CameraView> read(const nlohmann::json& spec, const char* context,
                                     std::string_view inside, std::string_view outside, const CameraView& defaults) {
    std::vector<CameraView> views;
    if (!spec.is_object() || !spec.contains(context) || !spec.at(context).is_array()) return views;
    const auto dimension = [](const auto& entry, const char* key, float fallback, float lo, float hi) {
      const auto v = entry.find(key);
      if (v == entry.end() || !v->is_number()) return fallback;
      const float number = v->template get<float>();
      return std::isfinite(number) ? std::clamp(number, lo, hi) : fallback;
    };
    for (const auto& entry : spec.at(context)) {
      if (!entry.is_object() || !entry.contains("mode") || !entry["mode"].is_string()) continue;
      const std::string mode = entry["mode"];
      const bool front = std::string_view(context) == "foot" && mode == "front";
      if (mode != inside && mode != outside && !front) continue;
      const float distance = dimension(entry, "distance", defaults.distance, 0.2f, 50);
      views.push_back({mode == inside, front ? -distance : distance,
                       dimension(entry, "height", defaults.height, -5, 20),
                       dimension(entry, "side", defaults.side, -5, 5),
                       dimension(entry, "fov", mode == inside ? 70 : defaults.fov, 20, 110)});
    }
    if (views.size() < 2) views.clear();
    return views;
  }
};
