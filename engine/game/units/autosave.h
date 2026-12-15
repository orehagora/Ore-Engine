#pragma once

#include <algorithm>
#include <nlohmann/json.hpp>

namespace AutoSave {
inline bool manual_only(const nlohmann::json& record) {
  const auto config = record.find("autosave");
  return config != record.end() && config->is_object() && config->value("manual_only", false);
}

inline bool on_leave(const nlohmann::json& record, bool fallback) {
  const auto config = record.find("autosave");
  if (config == record.end() || !config->is_object()) return fallback;
  return !manual_only(record) && config->value("on_leave", fallback);
}

inline float interval(const nlohmann::json& record, float fallback) {
  const auto config = record.find("autosave");
  if (config == record.end()) return fallback;
  if (!config->is_object() || manual_only(record)) return 0.0f;
  const auto every = config->find("every");
  return every != config->end() && every->is_number() ? std::max(0.0f, every->get<float>()) : 0.0f;
}
}
