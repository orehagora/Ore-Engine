#pragma once
// The game's 2D layers over its picture, as game.gd and game/pause.gd build them: the HUD label (title and main menu,
// gate found), the loading screen, and the pause menu; in the block sandbox its own widgets (crosshair, hotbar, bars,
// the bag / crafting / furnace / chest screen, its pause panel, the death screen). Drawn as Godot draws Labels at the
// television's resolution (FreeType, no antialiasing, light hinting; HarfBuzz advances) into the picture read back
// from GL.
#include "game.h"
#include "presentation.h"

struct HudTextLayer;

// Decode the incoming title's images during level preparation.
void hud_preload_menu(const nlohmann::json& record);

// rgba: bottom row first (glReadPixels order); pointer: the mouse in the picture's pixels (hover, the cursor stack)
void hud_draw(const Game& g, uint8_t* rgba, int w, int h, glm::vec2 pointer = glm::vec2(-1),
              HudTextLayer* text_layer = nullptr, glm::ivec2 origin = {});
// Compare the timer's top-center region against expected glyphs over the unbound 640 x 480 HUD.
bool hud_speedrun_glyphs_match(const std::vector<uint8_t>& unbound, const std::vector<uint8_t>& actual,
                               const std::string& expected_time);
void hud_present(Game& g, uint8_t* scene, PictureSize native, PictureSize output,
                 std::vector<uint8_t>& frame, glm::vec2 pointer = glm::vec2(-1));
// A mouse button pressed at a pixel of the game's picture (top row 0; button 1 left, 2 right, 4 / 5 wheel up / down):
// the main menu's item, the pause menu's button or option under it, or a sandbox screen's slot, button or helper row, as its action.
// True when a widget took it.
// game.gd fit_size with Lib.font(font): the size a loading-screen name is drawn at, and how many lines it wraps to
int hud_fit(const std::string& font, const std::string& text, float width, int max_size, int* lines);
bool hud_click(Game& g, glm::vec2 at, int w, int h, const std::function<void(const std::string&)>& act, int button = 1, bool shift = false);
std::vector<glm::vec4> hud_menu_rows(const Game& g, int w, int h);
// The pause menu's controls page moved by W/S or the wheel (by: rows; false when no list is open to take it)
bool hud_scroll(Game& g, int by);
// The pause menu laid out (every page, its list at the top and the bottom) for a w x h picture with no screen: ""
// when the panel lies inside the frame less its margin and every row inside the panel, else what does not
std::string hud_pause_check(Game& g, int w, int h);
// ui_kit.cpp draws with these: a box, a line of Silkscreen (top at y), a 16 x 16 picture (top row first)
void hud_put_fill(uint8_t* px, int w, int h, float x, float y, float fw, float fh, glm::vec4 c);
void hud_put_text(uint8_t* px, int w, int h, int size, float x, float y, glm::vec4 c, const std::string& t, int outline);
void hud_put_rgba(uint8_t* px, int w, int h, const uint8_t* rgba, int pw, int ph, float x, float y, float alpha);
float hud_text_w(int size, const std::string& t);
int hud_text_h(int size);
std::string hud_pick_named_font(const std::string& preferred, const std::string& value);
void hud_put_named_text(uint8_t* px, int w, int h, const std::string& font, int size, float x, float y,
                        glm::vec4 color, const std::string& value, int outline);
float hud_named_text_w(const std::string& font, int size, const std::string& value);
int hud_named_text_h(const std::string& font, int size);
bool hud_ember_court(const Game& g);
extern std::vector<std::string>* hud_text_log;
bool hud_ember_icon(uint8_t* px, int w, int h, const std::string& id, float x, float y, int size, bool dim = false);
// Shared art for the tactical lobby and draft screen.
void hud_tactical_background(uint8_t* pixels, int width, int height, float brightness);
void hud_tactical_button(uint8_t* pixels, int width, int height, glm::vec4 rect, bool focused, bool active);
// Palette and button used by catalog title menus and the screens they open.
bool hud_menu_accent(const Game& g, glm::vec3& accent);
void hud_menu_button(const Game& g, uint8_t* pixels, int width, int height, glm::vec4 rect, glm::vec3 accent, bool focused, bool active);
