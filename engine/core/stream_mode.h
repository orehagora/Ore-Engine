#pragma once
// The owner's stream mode (Ore Studio's top bar, saved as library/tune.json "stream_mode"):
//   Game engine  - the Ore game on the television and the game can be changed (prompts, F5, paid game prompts)
//   Game playing - the Ore game runs but cannot be changed; game changes wait until Game engine again
//   Hud engine   - no game worker; the television is key green for OBS, Ore runs only the stream around it
#include <string>

enum class StreamMode { GameEngine, GamePlaying, HudEngine, JustChilling };

inline const char* stream_mode_key(StreamMode m) {
  if (m == StreamMode::JustChilling) return "just_chilling";
  return m == StreamMode::GamePlaying ? "game_playing" : m == StreamMode::HudEngine ? "hud_engine" : "game_engine";
}
inline const char* stream_mode_label(StreamMode m) { // the button text in Studio's top bar and the play screen's tabs
  if (m == StreamMode::JustChilling) return "Just Chilling";
  return m == StreamMode::GamePlaying ? "Game playing" : m == StreamMode::HudEngine ? "Hud engine" : "Game engine";
}
inline StreamMode stream_mode_parse(const std::string& s) { // anything unknown is today's behaviour
  if (s == "just_chilling") return StreamMode::JustChilling;
  return s == "game_playing" ? StreamMode::GamePlaying : s == "hud_engine" ? StreamMode::HudEngine : StreamMode::GameEngine;
}
inline bool stream_game_may_change(StreamMode m) { return m == StreamMode::GameEngine; }
inline bool stream_game_worker_runs(StreamMode m) { return m != StreamMode::HudEngine && m != StreamMode::JustChilling; }
