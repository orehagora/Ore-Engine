#pragma once
// Shared by the checks of the bases that live on the ui screen (board, rhythm, fishing): a run of one record in screen
// mode (keys from an array the check owns, so a press is exact), steps, a picture of the TV. Time is stepped; nothing waits.
#include "achievements.h"
#include "game.h"
#include "gl.h"
#include "library.h"
#include "log.h"
#include "ui_kit.h"
#include <SDL3/SDL_scancode.h>
#include <filesystem>
#include <memory>
#include <stb_image_write.h>

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
nlohmann::json record(const std::string& prompt);
void tv_frame(Game& g, const Target& target, std::vector<uint8_t>& px); // sim_box.cpp

namespace screen_check {
struct Run { GodotRng rng{11}; Game g; };
inline uint8_t* keys() { static uint8_t k[512]; return k; }

inline std::unique_ptr<Run> open(const nlohmann::json& rec, bool ai = false) {
  auto r = std::make_unique<Run>();
  Game& g = r->g;
  quiet(g, r->rng);
  g.ready();
  g.ai = false;
  if (ai) Ach::on(g);
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 300 && g.state != "title"; f++) step(g, 1.0f / 60);
  g.menu_choose(0);
  for (int f = 0; f < 30; f++) step(g, 1.0f / 60);
  g.set_ai(ai);
  std::fill(keys(), keys() + 512, 0);
  g.keys = keys();
  return r;
}
inline void steps(Game& g, int n) { for (int i = 0; i < n; i++) step(g, 1.0f / 60); }
inline void press(Game& g, int sc) { keys()[sc] = 1, steps(g, 2), keys()[sc] = 0, steps(g, 2); }

// a walking sim's record (a floor, a goal never reached) in screen mode with the base's key
inline nlohmann::json rec_of(const std::string& key, const nlohmann::json& base, const nlohmann::json& extra = nlohmann::json::object()) {
  nlohmann::json t = record("endless walking simulator through meadows, forests and ruins");
  nlohmann::json r = {{"prompt", key + " check"}, {"title", key + " CHECK"}, {"genre", "Walking sim"},
                      {"items", {{{"p", {0, -0.25, 0}}, {"s", {200, 0.5, 200}}, {"c", "#556655"}}}},
                      {"start", {0, 0.1, 0}}, {"goal", {0, 50, -10}}, {"sky", "#87a8d0"}, {"ambient", "#b8bcc8"}, {"mover", t["mover"]}, {"cam", t["cam"]},
                      {"ui", {{"screen", true}, {"bg", "#14161e"}}}, {key, base}};
  for (auto& [k, v] : extra.items()) r[k] = v;
  return r;
}

inline void shot(Game& g, const std::string& dir, const std::string& name) {
  static Target t = target_create(276, 191);
  std::vector<uint8_t> px(276 * 191 * 4);
  tv_frame(g, t, px);
  for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
  std::error_code ec;
  std::string d = ore_path("judging/bases/" + dir);
  std::filesystem::create_directories(d, ec);
  stbi_flip_vertically_on_write(1);
  stbi_write_png((d + "/" + name).c_str(), 276, 191, 4, px.data(), 276 * 4);
}

// the auto-player plays the record with one achievement ("at", n) until it is earned (by "bot"); the first plan line holding `says`
inline std::string bot_earns(const nlohmann::json& rec, const std::string& at, int n, const std::string& says, double secs, int& frames, bool& ok, const std::string& pic_dir = "", const std::string& pic = "", double pic_at = 20) {
  std::filesystem::remove(user_file("achievements.json"));
  nlohmann::json r = rec;
  r["achievements"] = {{{"id", "goal"}, {"name", "Goal"}, {"at", at}, {"n", n}, {"plan", "play it"}}};
  auto a = open(r, true);
  Game& g = a->g;
  std::string said;
  int f = 0;
  for (; f < 60 * secs && !g.ach->earned.contains("goal"); f++) {
    step(g, 1.0f / 60);
    if (said.empty() && g.plan().find(says) != std::string::npos) said = g.plan();
    if (!pic.empty() && f == (int)(60 * pic_at)) shot(g, pic_dir, pic);
  }
  frames = f;
  ok = g.ach->earned.contains("goal") && g.ach->earned["goal"]["by"] == "bot" && !said.empty();
  g.free_all();
  std::filesystem::remove(user_file("achievements.json"));
  std::filesystem::remove(user_file("levels.json"));
  return said;
}
} // namespace screen_check
