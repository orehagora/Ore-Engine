#pragma once

#include "gd.h"

namespace Mech {
// Compose explicit catalogue selections over a fresh authored record. The catalogue can be an array or an ID-indexed object.
struct Composition {
  Json record;
  std::vector<std::string> issues, enabled;
};

Composition compose(Json base, const Json& catalogue);
}
