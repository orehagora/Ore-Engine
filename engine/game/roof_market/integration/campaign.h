#pragma once

#include "../contracts.h"
#include <SDL3/SDL_scancode.h>
#include <filesystem>

namespace roof_market {

CampaignSpec load_campaign(const std::filesystem::path&);
int native_entry(int argc, char** argv);
ActionMask keyboard_action(SDL_Scancode);

} // namespace roof_market
