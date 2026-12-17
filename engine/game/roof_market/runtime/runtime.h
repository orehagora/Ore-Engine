#pragma once

#include <glm/vec2.hpp>
#include "../contracts.h"

// Trial source can be linked into the host's verification runner.
namespace roof_market {
ViewSnapshot attempt_view(const CampaignSpec&, const AttemptState&);
std::vector<std::string> runtime_checks();
}
