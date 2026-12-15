#pragma once

#include <algorithm>
#include <cmath>
#include <limits>
#include <nlohmann/json.hpp>

namespace FallDamage {
inline bool enabled(const nlohmann::json& record, bool fallback) {
  const auto it = record.find("fall_damage");
  if (it == record.end()) return fallback;
  if (it->is_boolean()) return it->get<bool>();
  if (!it->is_object()) return false;
  const auto flag = it->find("enabled");
  return flag == it->end() || (flag->is_boolean() && flag->get<bool>());
}

inline int points(const nlohmann::json& record, float distance, bool fallback) {
  if (!enabled(record, fallback)) return 0;
  const auto it = record.find("fall_damage");
  const auto number = [&](const char* key, float default_value) {
    if (it == record.end() || !it->is_object()) return default_value;
    const auto value = it->find(key);
    return value != it->end() && value->is_number() ? std::max(0.0f, value->get<float>()) : default_value;
  };
  const float safe = number("safe_distance", 3.5f);
  if (distance <= safe) return 0;
  const double damage = std::floor((number("offset", 1.0f) + distance - safe) * number("damage_per_unit", 1.0f));
  return static_cast<int>(std::min(damage, static_cast<double>(std::numeric_limits<int>::max())));
}
}
