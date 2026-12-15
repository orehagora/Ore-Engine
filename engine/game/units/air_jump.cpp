#include "air_jump.h"
#include "../game.h"

std::shared_ptr<AirJump::State> AirJump::State::make(const Game& game) {
  if (game.plat || game.trav || !game.rec.contains("air_jump")) return nullptr;
  const auto mover = game.rec.value("mover", nlohmann::json::object());
  const Config settings = config(game.rec, {0, mover.value("jump", game.box ? 1.25f : 1.0f)});
  return settings.count > 0 && settings.height > 0 ? std::make_shared<State>(State{settings}) : nullptr;
}

void AirJump::State::step(Game& game, bool grounded, bool allowed, float gravity, float& up) {
  allowed = allowed && game.state == "play";
  const bool down = game.want.y > 0;
  const bool pressed = down && !held;
  held = down;
  if (!game.ai || !allowed) bot_armed = false;
  if (grounded) {
    used = 0;
    bot_armed = game.ai && allowed && down;
    return;
  }
  const bool launch = game.ai ? bot_armed && up <= 0.5f : pressed;
  if (!allowed || gravity <= 0 || !launch || !spend(used, settings.count)) return;
  up = std::sqrt(2.0f * gravity * settings.height);
  game.sfx("jump");
  game.happened(used == 1 ? "double_jump" : "triple_jump", "");
}

nlohmann::json AirJump::State::save() const {
  return {{"used", used}, {"held", held}, {"bot_armed", bot_armed}};
}

void AirJump::State::load(const nlohmann::json& data) {
  if (!data.is_object()) return;
  used = std::clamp(data.value("used", 0), 0, settings.count);
  held = data.value("held", false);
  bot_armed = data.value("bot_armed", false);
}
