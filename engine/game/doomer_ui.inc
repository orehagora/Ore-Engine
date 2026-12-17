namespace Doomer::UI {
namespace {
constexpr glm::vec4 full{0, 0, Width, Height};
constexpr glm::vec4 start{124, 278, 147, 31};
constexpr glm::vec4 retry{161, 361, 316, 82};
constexpr glm::vec4 results_time{92, 130, 458, 102};

struct Viewport {
  PictureSize fit;
  glm::vec2 offset;
  explicit Viewport(int w, int h)
    : fit(fit_picture({Width, Height}, {w, h})),
      offset((w - fit.w) / 2, (h - fit.h + 1) / 2) {}

  float scale_x() const { return static_cast<float>(fit.w) / Width; }
  float scale_y() const { return static_cast<float>(fit.h) / Height; }
  glm::vec4 rect(glm::vec4 native) const {
    const auto left = roundf(native.x * scale_x());
    const auto top = roundf(native.y * scale_y());
    const auto right = roundf((native.x + native.z) * scale_x());
    const auto bottom = roundf((native.y + native.w) * scale_y());
    return {left + offset.x, top + offset.y, right - left, bottom - top};
  }
};

const MenuPlate& art(const char* filename) {
  return menu_plate(std::string("res://assets/games/doomer_shooter/ui/") + filename, 4);
}

void sprite(Canvas& cv, const Viewport& viewport, const char* filename, glm::vec4 bounds, float brightness = 1) {
  const auto& plate = art(filename);
  if (!plate.pixels.empty()) menu_sprite(cv, plate, viewport.rect(bounds), glm::vec3(brightness));
}

std::string elapsed(std::uint64_t ticks) {
  // Limit only the displayed value and cap before multiplying to avoid overflow.
  const auto hundredths = std::min<std::uint64_t>(359999, std::min<std::uint64_t>(ticks, 216000) * 100 / 60);
  char digits[9];
  snprintf(digits, sizeof(digits), "%02u:%02u.%02u", unsigned(hundredths / 6000),
           unsigned(hundredths / 100 % 60), unsigned(hundredths % 100));
  return digits;
}

struct Numerals {
  int size;
  int outline;
  glm::vec4 field;
  bool right_align = false;
};

void numerals(Canvas& cv, const Viewport& viewport, const Numerals& spec, const std::string& value) {
  static Font* const preferred = lib_font("russo");
  Font* font = preferred ? preferred : default_font();
  if (!font || value.empty()) return;
  const auto field = viewport.rect(spec.field);
  const int outline = std::max(2, int(roundf(spec.outline * viewport.scale_y())));
  for (int size = std::max(1, int(roundf(spec.size * viewport.scale_y()))); size > 0; --size) {
    float digit = 0, punctuation = 0, top = 0, bottom = 0;
    for (char c : std::string_view("0123456789:.")) {
      const auto ink = text_ink(font, size, std::string(1, c), outline);
      auto& slot = c >= '0' && c <= '9' ? digit : punctuation;
      slot = std::max(slot, ink.z - ink.x);
      top = std::min(top, ink.y);
      bottom = std::max(bottom, ink.w);
    }
    // All digits share the widest slot, so the time remains stable as it increments.
    const auto advance = [&](char c) { return c == ':' || c == '.' ? punctuation : digit; };
    float total = 0;
    for (char c : value) total += advance(c);
    if (total > field.z || bottom - top > field.w) continue;
    float x = floorf(field.x + (field.z - total) * (spec.right_align ? 1.f : .5f));
    const float y = floorf(field.y + (field.w - (bottom - top)) * .5f - top);
    if (hud_text_log) hud_text_log->push_back(value);
    for (char c : value) {
      const std::string glyph_text(1, c);
      const auto ink = text_ink(font, size, glyph_text, outline);
      const auto cell = advance(c);
      // Write separate glyph runs for the HD text path without changing the native glyph positions.
      const auto glyph_x = floorf(x + (cell - (ink.z - ink.x)) * .5f - ink.x);
      if (cv.text_layer) {
        cv.text_layer->runs.push_back({font, size, glyph_x + cv.origin.x, y + cv.origin.y,
                                       glm::vec4(1), glyph_text, outline, 0});
      } else {
        raster_text(cv, font, size, glyph_x, y, glm::vec4(1), glyph_text, outline, false, 0);
      }
      x += cell;
    }
    return;
  }
}

void gameplay(Canvas& cv, const Viewport& viewport, const HudState& hud, const std::string& clock) {
  const auto scene = viewport.rect(full);
  float shade = hud.activity == Activity::Paused ? .48f : 0.f;
  if (hud.activity == Activity::Recovering)
    shade = .32f + .26f * std::clamp(hud.damage_ticks / 12.f, 0.f, 1.f);
  cv.fill(scene.x, scene.y, scene.z, scene.w, {0, 0, 0, shade});
  const float impact = std::clamp(hud.damage_ticks / 12.f, 0.f, 1.f);
  if (impact > 0) {
    const auto half = floorf(scene.z * .5f);
    const float side = std::clamp(hud.damage_side, -1.f, 1.f);
    cv.fill(scene.x, scene.y, half, scene.w, {.49f, .06f, .02f, impact * (.12f - .08f * side)});
    cv.fill(scene.x + half, scene.y, scene.z - half, scene.w,
            {.49f, .06f, .02f, impact * (.12f + .08f * side)});
  }
  sprite(cv, viewport, "heart.png", {5, 432, 45, 40});
  sprite(cv, viewport, "ammo.png", {518, 435, 62, 42}, hud.reload_tick > 0 ? .68f : 1.f);
  sprite(cv, viewport, "crosshair.png", {AimX - 15, AimY - 15, 30, 30});
  numerals(cv, viewport, {40, 3, {232, 12, 176, 48}}, clock);
  numerals(cv, viewport, {38, 3, {54, 426, 66, 47}}, std::to_string(std::clamp(hud.health, 0, 100)));
  numerals(cv, viewport, {38, 3, {582, 426, 52, 47}, true}, "0" + std::to_string(std::clamp(hud.ammo, 0, 6)));
}
}

glm::vec4 action_rect(const Game& game, int width, int height) {
  const auto* hud = game.doomer_hud();
  if (!hud || game.ai || hud->activity == Activity::Loading || hud->activity == Activity::LoadFailed) return {};
  const Viewport viewport(width, height);
  if (hud->screen == Screen::Title) return viewport.rect(start);
  if (hud->screen == Screen::Results) return viewport.rect(retry);
  return {};
}

bool click(Game& game, glm::vec2 point, int width, int height, int button) {
  return button == 1 && in_menu_row(action_rect(game, width, height), point) &&
         game.doomer_action(HudAction::Activate);
}

bool pointer(Game& game, glm::vec2 point, int width, int height, bool held, bool was_held, bool focused) {
  if (!game.doomer_hud()) return false;
  const auto bounds = action_rect(game, width, height);
  if (!focused || bounds.z <= 0) {
    game.approved_play_armed = false;
    return bounds.z > 0;
  }
  const bool over = in_menu_row(bounds, point);
  if (held && !was_held) game.approved_play_armed = over;
  if (!held && was_held) {
    const bool activate = game.approved_play_armed && over;
    game.approved_play_armed = false;
    if (activate) game.doomer_action(HudAction::Activate);
  }
  return true;
}

bool draw(const Game& game, std::uint8_t* pixels, int width, int height, glm::vec2 point,
          HudTextLayer* text_layer, glm::ivec2 origin) {
  const auto* hud = game.doomer_hud();
  if (!hud) return false;
  Canvas cv{pixels, width, height, text_layer, origin};
  const Viewport viewport(width, height);
  if (hud->screen == Screen::Gameplay) {
    gameplay(cv, viewport, *hud, hud->timer_enabled ? elapsed(hud->elapsed_ticks) : "");
    return true;
  }

  cv.fill(0, 0, width, height, {0, 0, 0, 1});
  const auto bounds = action_rect(game, width, height);
  const bool over = in_menu_row(bounds, point);
  const bool pressed = (over && game.approved_play_armed) || hud->activity == Activity::Loading;
  const float brightness = pressed ? .72f : over ? 1.08f : 1.f;
  if (hud->screen == Screen::Title) {
    sprite(cv, viewport, "title-background.png", full);
    sprite(cv, viewport, "logo.png", {36, 112, 364, 170});
    sprite(cv, viewport, "start.png", start, brightness);
  } else {
    sprite(cv, viewport, "results-background.png", full);
    sprite(cv, viewport, "results-time-backing.png", results_time);
    sprite(cv, viewport, "retry.png", retry, brightness);
    if (hud->timer_enabled)
      numerals(cv, viewport, {111, 5, results_time}, elapsed(hud->elapsed_ticks));
  }
  return true;
}
}
