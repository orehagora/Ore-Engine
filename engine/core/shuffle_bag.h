#pragma once
#include "world.h"
#include <algorithm>
#include <nlohmann/json.hpp>
#include <string>
#include <vector>

// Draw a stable option ID, keeping the shuffled remainder across calls and reloads.
// A changed option pool starts a fresh bag.
inline std::string draw_three_copy_bag(nlohmann::json& state, const std::string& group,
                                       const std::vector<std::string>& options, GodotRng& rng) {
  if (options.empty()) return {};
  auto pool = options;
  std::sort(pool.begin(), pool.end());
  pool.erase(std::unique(pool.begin(), pool.end()), pool.end());
  if (pool.size() == 1) return pool.front();
  if (!state.is_object()) state = nlohmann::json::object();
  auto& bag = state[group];
  if (!bag.is_object() || !bag.contains("pool") || bag["pool"] != pool ||
      !bag.contains("remaining") || !bag["remaining"].is_array() || bag["remaining"].empty()) {
    auto remaining = pool;
    remaining.insert(remaining.end(), pool.begin(), pool.end());
    remaining.insert(remaining.end(), pool.begin(), pool.end());
    for (int i = (int)remaining.size() - 1; i > 0; --i)
      std::swap(remaining[i], remaining[rng.range(0, i)]);
    bag = {{"pool", pool}, {"remaining", remaining}};
  }
  auto& remaining = bag["remaining"];
  const auto chosen = remaining.back();
  remaining.erase(remaining.size() - 1);
  return chosen.is_string() ? chosen.get<std::string>() : options.front();
}
