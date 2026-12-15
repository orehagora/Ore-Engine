#pragma once
// The Xbox controller as keys (engine/judging/KEYS.md "Controller"): the shell ORs these scancodes into the keyboard's
// and sends their presses, so every game reads the pad through its one key table; the key list names the button.
// The right trigger is the left mouse button and the right stick is mouse look (shell/main.cpp read_pad).
#include <SDL3/SDL_gamepad.h>
#include <SDL3/SDL_scancode.h>
#include <SDL3/SDL_events.h>
#include <cstdint>
#include <cmath>

constexpr float kPadDeadzone = 0.35f;
struct PadKey { SDL_GamepadButton button; SDL_GamepadAxis axis; int dir; SDL_Scancode key; const char* name; }; // axis: past the deadzone toward dir
inline constexpr PadKey kPadKeys[] = {
  {SDL_GAMEPAD_BUTTON_SOUTH, SDL_GAMEPAD_AXIS_INVALID, 0, SDL_SCANCODE_SPACE, "A"},
  {SDL_GAMEPAD_BUTTON_EAST, SDL_GAMEPAD_AXIS_INVALID, 0, SDL_SCANCODE_LCTRL, "B"},
  {SDL_GAMEPAD_BUTTON_WEST, SDL_GAMEPAD_AXIS_INVALID, 0, SDL_SCANCODE_E, "X"},
  {SDL_GAMEPAD_BUTTON_NORTH, SDL_GAMEPAD_AXIS_INVALID, 0, SDL_SCANCODE_Q, "Y"},
  {SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, SDL_GAMEPAD_AXIS_INVALID, 0, SDL_SCANCODE_Z, "LB"},
  {SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, SDL_GAMEPAD_AXIS_INVALID, 0, SDL_SCANCODE_R, "RB"},
  {SDL_GAMEPAD_BUTTON_LEFT_STICK, SDL_GAMEPAD_AXIS_INVALID, 0, SDL_SCANCODE_LSHIFT, "LS CLICK"},
  {SDL_GAMEPAD_BUTTON_RIGHT_STICK, SDL_GAMEPAD_AXIS_INVALID, 0, SDL_SCANCODE_F, "RS CLICK"},
  {SDL_GAMEPAD_BUTTON_START, SDL_GAMEPAD_AXIS_INVALID, 0, SDL_SCANCODE_ESCAPE, "MENU"},
  {SDL_GAMEPAD_BUTTON_BACK, SDL_GAMEPAD_AXIS_INVALID, 0, SDL_SCANCODE_TAB, "VIEW"},
  {SDL_GAMEPAD_BUTTON_INVALID, SDL_GAMEPAD_AXIS_LEFT_TRIGGER, 1, SDL_SCANCODE_LALT, "LT"},
  {SDL_GAMEPAD_BUTTON_DPAD_UP, SDL_GAMEPAD_AXIS_INVALID, 0, SDL_SCANCODE_W, "D-PAD"},
  {SDL_GAMEPAD_BUTTON_DPAD_LEFT, SDL_GAMEPAD_AXIS_INVALID, 0, SDL_SCANCODE_A, "D-PAD"},
  {SDL_GAMEPAD_BUTTON_DPAD_DOWN, SDL_GAMEPAD_AXIS_INVALID, 0, SDL_SCANCODE_S, "D-PAD"},
  {SDL_GAMEPAD_BUTTON_DPAD_RIGHT, SDL_GAMEPAD_AXIS_INVALID, 0, SDL_SCANCODE_D, "D-PAD"},
  {SDL_GAMEPAD_BUTTON_INVALID, SDL_GAMEPAD_AXIS_LEFTY, -1, SDL_SCANCODE_W, "LEFT STICK"},
  {SDL_GAMEPAD_BUTTON_INVALID, SDL_GAMEPAD_AXIS_LEFTX, -1, SDL_SCANCODE_A, "LEFT STICK"},
  {SDL_GAMEPAD_BUTTON_INVALID, SDL_GAMEPAD_AXIS_LEFTY, 1, SDL_SCANCODE_S, "LEFT STICK"},
  {SDL_GAMEPAD_BUTTON_INVALID, SDL_GAMEPAD_AXIS_LEFTX, 1, SDL_SCANCODE_D, "LEFT STICK"},
};
inline void pad_gate(uint8_t* held, uint8_t* latch, int n, bool fresh) {
  for (int k = 0; k < n; k++) {
    if (fresh) latch[k] |= held[k];
    latch[k] &= held[k];
    held[k] &= !latch[k];
  }
}
constexpr float kStickFire = 0.60f, kStickRelease = 0.30f;
inline int pad_stick(float x, float y, int held) {
  const float m = std::hypot(x, y);
  if (held) return m > kStickRelease ? held : 0;
  if (m < kStickFire) return 0;
  return std::abs(x) >= std::abs(y) ? (x > 0 ? 1 : 2) : (y < 0 ? 3 : 4);
}
inline bool pad_event(uint32_t type) { return type >= SDL_EVENT_JOYSTICK_AXIS_MOTION && type < SDL_EVENT_FINGER_DOWN; }
inline bool pad_to_game(bool has_pad, bool window_focus, bool customiser, bool level_edit, int focus, bool typing, bool game_ready) {
  return has_pad && window_focus && !customiser && !level_edit && focus != 1 && !typing && game_ready;
}
inline const char* pad_name(int scancode) { // the button on that key, or nullptr
  for (const PadKey& p : kPadKeys)
    if (p.key == scancode) return p.name;
  return nullptr;
}
