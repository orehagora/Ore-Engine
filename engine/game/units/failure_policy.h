#pragma once
#include <nlohmann/json.hpp>

namespace Failure {
inline bool option(const nlohmann::json& record, const char* name, bool fallback) {
  const auto policy = record.find("failure_policy");
  if (policy == record.end() || !policy->is_object()) return fallback;
  const auto value = policy->find(name);
  return value != policy->end() && value->is_boolean() ? value->get<bool>() : fallback;
}
inline bool damage(const nlohmann::json& record) { return option(record, "damage", true); }
inline bool show_health(const nlohmann::json& record) { return option(record, "show_health", damage(record)); }
inline bool terminal(const nlohmann::json& record) { return option(record, "terminal", true); }
inline bool objectives(const nlohmann::json& record) { return option(record, "objective_failure", terminal(record)); }
inline bool checkpoint(const nlohmann::json& record) { return option(record, "checkpoint", false); }
}
