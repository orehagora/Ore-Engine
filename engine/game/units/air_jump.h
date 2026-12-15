#pragma once

#include <nlohmann/json.hpp>
#include <algorithm>
#include <cmath>
#include <limits>
#include <memory>

struct Game;

namespace AirJump {
struct Config {
  int count; // extra jumps, excluding the ground jump
  float height;
};

inline Config config(const nlohmann::json& record, Config fallback) {
  auto it = record.find("air_jump");
  if (it == record.end()) return fallback;
  if (*it == false) return {0, fallback.height};
  if (!it->is_object()) return fallback;
  auto count = it->find("count"), height = it->find("height");
  return {count != it->end() && count->is_number()
            ? static_cast<int>(std::clamp(count->get<double>(), 0.0, double(std::numeric_limits<int>::max() - 1)))
            : 1,
          height != it->end() && height->is_number()
            ? std::max(0.0f, height->get<float>())
            : fallback.height};
}

struct State {
  Config settings;
  int used = 0;
  bool held = false, bot_armed = false;

  static std::shared_ptr<State> make(const Game& game);
  void step(Game& game, bool grounded, bool allowed, float gravity, float& up);
  nlohmann::json save() const;
  void load(const nlohmann::json& data);
};

template <typename Count>
inline bool spend(int& used, Count count) {
  if (used >= count || used == std::numeric_limits<int>::max()) return false;
  ++used;
  return true;
}
}
