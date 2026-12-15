#include "air_jump.h"
#include "fall_damage.h"
#include "../combat.h"
#include "../game.h"
#include "../sandbox.h"
#include <SDL3/SDL_scancode.h>
#include <array>

using nlohmann::json;
void check(bool ok, const std::string& what);
void quiet(Game& game, GodotRng& rng);
void step(Game& game, float dt);

void air_jump_checks(json walk, json block) {
  walk.erase("world");
  walk["start"] = {0, 0.1, 0};
  walk["items"] = {{{"p", {0, -0.25, 0}}, {"s", {40, 0.5, 40}}, {"c", "#556655"}},
                   {{"p", {0, 2.85, -1.4}}, {"s", {2, 0.3, 1.8}}, {"c", "#556655"}}};
  block.erase("mechanic_overlays");
  {
    json side = walk;
    side["items"].erase(1);
    side["mover"]["lock"] = "z";
    side["platformer"] = {{"cut", 0.42}};
    side["ground_run"] = {{"speed", 6.0}, {"instant", true}};
    side["ground_jump"] = {{"height", 1.4}};
    const auto play = [&](bool enabled, int hold) {
      json rec = side;
      if (!enabled) rec["ground_jump"] = rec["ground_run"] = false;
      Game game;
      GodotRng rng(17);
      quiet(game, rng);
      game.ready();
      game.ai = false;
      game.load_record(Game::prepare(rec));
      for (int frame = 0; frame < 960 && game.state == "loading"; ++frame) step(game, 1.0f / 60);
      game.menu_choose(0);
      std::array<uint8_t, SDL_SCANCODE_COUNT> keys{};
      game.keys = keys.data();
      for (int i = 0; i < 10; ++i) step(game, 1.0f / 60);
      game.yaw = 0;
      const float base = game.player.position.y;
      keys[SDL_SCANCODE_D] = keys[SDL_SCANCODE_RSHIFT] = 1;
      step(game, 1.0f / 60);
      keys[SDL_SCANCODE_RSHIFT] = 0;
      const float speed = std::abs(game.player.velocity.x);
      keys[SDL_SCANCODE_D] = 0;
      float peak = 0;
      for (int i = 0; i < 65; ++i) {
        keys[game.key("jump")] = i < hold;
        step(game, 1.0f / 60);
        peak = std::max(peak, game.player.position.y - base);
      }
      game.free_all();
      return std::pair{speed, peak};
    };
    const auto [speed, high] = play(true, 36);
    const auto [short_speed, low] = play(true, 2);
    const auto [walk_speed, off] = play(false, 36);
    check(speed > 5.9f && short_speed > 5.9f && walk_speed < 2 &&
          high > 1.3f && high < 1.5f && low > 0.1f && low < 0.8f && off < 0.03f,
          "platformer ground movement: first-step speed " + std::to_string(speed) + ", disabled pace " + std::to_string(walk_speed) +
          ", jump peaks with long hold, short hold and disabled launch " + std::to_string(high) + ", " +
          std::to_string(low) + ", " + std::to_string(off));
  }
  for (json rec : {walk, block}) {
    rec["air_jump"] = {{"count", 1}, {"height", 0.8}};
    Game game;
    GodotRng rng(17);
    quiet(game, rng);
    game.ready();
    game.ai = false;
    int extras = 0;
    game.happened = [&](const std::string& event, const std::string&) { if (event == "double_jump") ++extras; };
    game.load_record(Game::prepare(rec));
    for (int frame = 0; frame < 960 && game.state == "loading"; ++frame) step(game, 1.0f / 60);
    game.menu_choose(0);
    if (game.box) {
      auto& vox = game.box->vox;
      const int x = (int)std::floor(game.player.position.x);
      const int z = (int)std::floor(game.player.position.z);
      const int y = vox.surface(x, z);
      vox.set_block({x, y, z}, vox.ids.at("stone"));
      for (int h = 1; h <= 5; ++h) vox.set_block({x, y + h, z}, 0);
      game.player.position = {x + 0.5f, y + 1.01f, z + 0.5f};
      game.box->mobs._spawn_t = 1e9;
      game.box->mobs.live.clear();
    }
    std::array<uint8_t, SDL_SCANCODE_COUNT> keys{};
    game.keys = keys.data();
    const auto tick = [&](int frames) { for (int frame = 0; frame < frames; ++frame) step(game, 1.0f / 60); };
    const auto press = [&](int frames) { keys[game.key("jump")] = 1; tick(frames); keys[game.key("jump")] = 0; };
    tick(20);
    const float starting_y = game.player.position.y;
    game.rec["ground_jump"] = false;
    press(1);
    check(std::abs(game.player.position.y - starting_y) < 0.03f,
          std::string(game.box ? "block" : "walking") + " ground jump: disabling the setting prevents launch");
    tick(2);
    game.rec["ground_jump"] = {{"height", 0.65}};
    press(1);
    float apex = game.player.position.y;
    for (int i = 0; i < 40; ++i) {
      tick(1);
      apex = std::max(apex, game.player.position.y);
    }
    check(apex - starting_y > 0.55f && apex - starting_y < 0.78f,
          std::string(game.box ? "block" : "walking") + " ground jump: an enabled profile sets the actual height");
    game.rec.erase("ground_jump");
    extras = 0;
    tick(20);
    press(5);
    tick(5);
    press(3);
    tick(1);
    press(1);
    const std::string mode = game.box ? "block" : "walking";
    const auto saved = game.save();
    check(game.air_jump && extras == 1 && saved["air_jump"].value("used", 0) == 1,
          mode + " air jump: human input uses one extra jump and saves the spent charge");
    if (game.air_jump) game.air_jump->used = 0;
    game.load(saved);
    check(game.air_jump && game.air_jump->used == 1, mode + " air jump: restore retains the spent charge mid-jump");
    tick(100);
    press(4);
    tick(4);
    press(1);
    check(extras == 2, mode + " air jump: landing refills the charge");
    tick(100);
    const glm::vec3 landing = game.player.position;
    const auto steer = [&](json control, bool pushing) {
      game.rec["air_control"] = std::move(control);
      game.player.position = landing + glm::vec3(0, 4, 0);
      game.player.velocity = {pushing ? 0.0f : 1.0f, 0, 0};
      game.player.on_floor = false;
      if (game.box) {
        game.box->vel = game.player.velocity;
        game.box->on_floor = false;
      }
      keys[SDL_SCANCODE_D] = pushing;
      tick(3);
      keys[SDL_SCANCODE_D] = 0;
      return std::abs(game.box ? game.box->vel.x : game.player.velocity.x);
    };
    const json control = {{"accel", 12}, {"friction", 4}};
    const bool steered = steer(control, true) > 0.5f;
    const bool coasted = steer(false, true) < 0.001f;
    const bool braked = steer(control, false) < 0.9f;
    check(steered && coasted && braked, mode + " air control: steering, opt-out and release friction");
    game.player.position = landing;
    if (game.box) {
      const glm::vec3 floor = landing;
      auto& body = *game.box;
      for (bool enabled : {false, true}) {
        game.rec["fall_damage"] = enabled;
        game.player.position = floor + glm::vec3(0, 7, 0);
        body.vel = {};
        body.on_floor = false;
        int health = body.life.hp;
        tick(70);
        check(body.on_floor && (enabled ? body.life.hp < health : body.life.hp == health),
              enabled ? "fall damage: block collision applies damage" : "fall damage: disabled block collision keeps health");
      }
      const auto cell = glm::ivec3(glm::floor(floor));
      body.vox.set_block(cell, body.vox.ids.at("ladder"));
      game.rec["ladder_climb"] = {{"speed", 1.8}, {"sneak_hold", true}};
      game.player.position = floor, body.vel = {};
      const bool detected = body._on_ladder(floor);
      const int sneak = game.key("sneak");
      keys[sneak] = 1;
      tick(4);
      keys[sneak] = 0;
      const bool held = std::abs(game.player.position.y - floor.y) < 0.02f;
      game.rec["ladder_climb"] = false;
      check(detected && held && !body._on_ladder(floor),
            "block ladder: placed blocks hold when sneaking and obey the opt-out");
    } else {
      const json ladder = {{"speed", 2.5}, {"zones", {{{"base", {0, 0, 0}}, {"height", 3}, {"reach", 0.65}, {"walk_off", true}}}}};
      game.rec["ladder_climb"] = ladder;
      game.player.position = {0, 0, 0}, game.player.velocity = {}, game.yaw = 0;
      keys[SDL_SCANCODE_W] = 1;
      tick(30);
      keys[SDL_SCANCODE_W] = 0;
      const float climbed = game.player.position.y;
      tick(10);
      const bool held = std::abs(game.player.position.y - climbed) < 0.02f;
      keys[SDL_SCANCODE_S] = 1;
      tick(12);
      keys[SDL_SCANCODE_S] = 0;
      const float back = game.player.position.y;
      game.rec["ladder_climb"] = false;
      tick(18);
      check(climbed > 1.1f && climbed < 1.4f && held && back < climbed - 0.4f &&
            game.player.position.y < 0.1f, "walking ladder: climbing, holding, descending and toggling off");
      game.rec["ladder_climb"] = ladder;
      keys[SDL_SCANCODE_W] = 1;
      tick(104);
      keys[SDL_SCANCODE_W] = 0;
      check(game.player.position.z < -0.7f && std::abs(game.player.position.y - 3.0f) < 0.05f && game.player.on_floor,
            "walking ladder: forward movement carries the player onto the upper shelf");
      game.rec["goal"] = {0, 3, -12};
      game.player.position = {0, 0, 0}, game.player.velocity = {};
      game.set_ai(true);
      tick(95);
      check(game.player.position.z < -0.5f && game.player.position.y > 2.9f,
            "walking ladder: the auto-player climbs and walks off the top");
    }
    game.free_all();

    rec["air_jump"] = false;
    game.load_record(Game::prepare(rec));
    check(!game.air_jump, mode + " air jump: false removes the standalone mechanic");
    game.free_all();
  }

  const json enabled = {{"safe_distance", 2.0}, {"damage_per_unit", 2.0}};
  check(FallDamage::points({{"fall_damage", enabled}}, 2.0f, false) == 0 &&
        FallDamage::points({{"fall_damage", enabled}}, 4.0f, false) == 6 &&
        FallDamage::points({{"fall_damage", false}}, 10.0f, true) == 0,
        "fall damage: threshold, damage rate and explicit opt-out");
  for (bool active : {false, true}) {
    Game falling;
    GodotRng rng(3);
    quiet(falling, rng);
    falling.ready();
    walk["combat"] = {{"health", 20}};
    walk["fall_damage"] = active ? enabled : json(false);
    falling.load_record(Game::prepare(walk));
    falling.state = "play";
    falling.ai = false;
    std::array<uint8_t, SDL_SCANCODE_COUNT> keys{};
    falling.keys = keys.data();
    falling.player.position = {0, 0.2f, 0};
    falling.player.velocity = {0, -14, 0}; // enough speed to land this step and exceed the threshold
    falling.player.on_floor = false;
    step(falling, 1.0f / 60);
    check(falling.player.on_floor && (active ? falling.arena->life.hp < 20 : falling.arena->life.hp == 20),
          active ? "fall damage: walking collision applies configured damage" : "fall damage: disabled walking collision keeps health");
    falling.free_all();
  }

  Game game;
  GodotRng rng(7);
  quiet(game, rng);
  game.ai = true;
  game.state = "play";
  game.want.y = 1;
  int extras = 0;
  game.happened = [&](const std::string& event, const std::string&) { if (event == "double_jump") ++extras; };
  AirJump::State state{{1, 0.8f}};
  float up = 5.0f;
  state.step(game, true, true, 22.0f, up);
  state.step(game, false, true, 22.0f, up);
  game.want.y = 0;
  up = 0.0f;
  state.step(game, false, true, 22.0f, up);
  check(extras == 1 && up > 5.0f, "air jump: auto-player follows its ground jump with an air jump at the apex");
}
