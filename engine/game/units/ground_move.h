#pragma once

#include <algorithm>
#include <nlohmann/json.hpp>

namespace GroundMove {

inline float jump_height(const nlohmann::json& record, float fallback) {
  const auto rule = record.find("ground_jump");
  if (rule == record.end()) return fallback;
  if (*rule == false) return 0;
  return rule->is_object() ? std::max(0.0f, rule->value("height", fallback)) : fallback;
}

struct Run {
  float speed;
  bool instant;
};

inline bool run_on_hold(const nlohmann::json& record) {
  const auto rule = record.find("ground_run");
  return rule != record.end() && rule->is_object() && rule->value("hold", false);
}

inline Run run(const nlohmann::json& record, float fallback, bool held) {
  const auto rule = record.find("ground_run");
  if (rule == record.end() || !rule->is_object() || (rule->value("hold", false) && !held)) return {fallback, false};
  return {std::max(0.0f, rule->value("speed", fallback)), rule->value("instant", false)};
}

} // namespace GroundMove
