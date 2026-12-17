#pragma once

#include <cstdint>
#include <glm/vec2.hpp>
#include <glm/vec4.hpp>

struct Game;
struct HudTextLayer;

namespace Doomer::UI {
// Picture pixels use top-left coordinates; the frame buffer uses GL row order.
glm::vec4 action_rect(const Game& game, int width, int height);
bool click(Game& game, glm::vec2 point, int width, int height, int button);
bool pointer(Game& game, glm::vec2 point, int width, int height, bool held, bool was_held, bool focused);
bool draw(const Game& game, std::uint8_t* pixels, int width, int height, glm::vec2 point,
          HudTextLayer* text_layer, glm::ivec2 origin);
}
