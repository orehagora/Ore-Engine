#pragma once

#include <nlohmann/json_fwd.hpp>

struct Game;

namespace Secrets {
struct Count {
  int found = 0;
  int total = 0;
};

// Count unique discovery flags. A mission may supply its own list.
Count count(const Game& g, const nlohmann::json& flags);
Count count(const Game& g);
}
