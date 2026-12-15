#pragma once

#include <algorithm>
#include <nlohmann/json.hpp>

namespace AirControl {
inline float rate(const nlohmann::json& record, bool pushing, float fallback) {
  const auto control = record.find("air_control");
  if (control == record.end()) return fallback;
  if (*control == false) return 0.0f;
  if (!control->is_object()) return fallback;
  const auto value = control->find(pushing ? "accel" : "friction");
  return value != control->end() && value->is_number() ? std::max(0.0f, value->get<float>()) : fallback;
}
}
