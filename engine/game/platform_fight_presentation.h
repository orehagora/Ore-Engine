#pragma once
#include <cstdint>
#include <string>

namespace PlatformFight {
struct State;
void follow_camera(State& state);
struct FighterMarker { float x=0, y=0; bool visible=false; };
FighterMarker fighter_marker(const State& state,int seat);
bool tournament_hud(const State& state);
void tournament_caption(uint8_t* pixels, int width, int height, const std::string& text);
}
