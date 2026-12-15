#pragma once

#include <algorithm>
#include <nlohmann/json.hpp>

namespace LadderClimb {
inline bool enabled(const nlohmann::json& record) {
  const auto rule = record.find("ladder_climb");
  return rule == record.end() || *rule != false;
}

inline float speed(const nlohmann::json& rule, float fallback) {
  if (!rule.is_object()) return fallback;
  const auto value = rule.find("speed");
  return value != rule.end() && value->is_number() ? std::max(0.0f, value->get<float>()) : fallback;
}
}
