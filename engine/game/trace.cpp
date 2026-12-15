#include "trace.h"
#include "achievements.h"
#include "clock.h"
#include "game.h"
#include "hud.h"
#include "library.h"
#include "sandbox.h"
#include "seats.h"

#include <SDL3/SDL_scancode.h>
#include <array>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <sstream>

using nlohmann::json;
namespace fs = std::filesystem;

void calm(json& rec);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
void tv_frame(Game& g, const Target& target, std::vector<uint8_t>& px);

namespace {
using Trace::seed;
constexpr int bot_steps = 900, human_steps = 300;
constexpr int width = 276, height = 191;

struct Case {
  std::string name;
  json rec;
};

std::string fingerprint(std::string_view bytes) {
  uint64_t hash = 14695981039346656037ull;
  for (unsigned char byte : bytes) {
    hash ^= byte;
    hash *= 1099511628211ull;
  }
  std::ostringstream out;
  out << std::hex << std::setfill('0') << std::setw(16) << hash;
  return out.str();
}

// This floor keeps movement and fixed-level modules independent of generated terrain.
json fixed_record() {
  return {{"title", "TRACE FLOOR"}, {"genre", "Walking sim"},
          {"items", {{{"p", {0, -0.25, 0}}, {"s", {200, 0.5, 200}}, {"c", "#556655"}}}},
          {"start", {0, 0.1, 0}}, {"goal", {40, 0, -40}}, {"cam", {{"offset", {0, 4, 6.5}}}},
          {"mover", {{"speed", 4}, {"accel", 30}, {"gravity", 22}, {"jump", 1.0}, {"lock", ""}}}};
}

json legacy_fixture(const std::string& id, const Json& library) {
  json rec = fixed_record();
  if (id == "goal-gates" || id == "endless-world") {
    rec = json::parse(library.at("game").at("endless walking simulator through meadows, forests and ruins").dump());
    if (id == "goal-gates") rec["world"]["gate_every"] = 2;
  } else if (id == "checkpoints" || id == "level-flags" || id == "save-slots") {
    rec["items"].push_back({{"glb", "res://assets/level/checkpoint_flag/checkpoint_flag.glb"},
                            {"p", {0, 0, -2}}, {"checkpoint", "trace flag"}, {"save", true}});
    rec["saves"] = {{"slots", 2}};
  } else if (id == "walking-sim-combat") {
    rec["combat"] = json::object();
  } else if (id == "achievements") {
    rec["achievements"] = {{{"id", "trace-goal"}, {"name", "Trace Goal"}, {"at", "/wins"}, {"n", 1}}};
    rec["goal"] = {0, 0, -5};
  } else if (id == "reach-goal" || id == "level-clear") {
    rec["goal"] = {0, 0, -5};
  } else if (id != "level-based") {
    return nullptr;
  }
  return rec;
}

std::vector<Case> cases() {
  const Json library = Lib::read(Lib::PROMPTS, Json::object());
  const auto& games = library.at("game");
  std::vector<Case> result;
  for (const auto& [name, value] : games.items())
    result.push_back({"game/" + name, json::parse(value.dump())});

  const Json data = Mech::data();
  for (const auto& [id, mechanic] : data.at("mech").items()) {
    const size_t before = result.size();
    const Json patches = json_get(mechanic, "record", Json::object());
    for (const auto& base : data.at("bases")) {
      const std::string genre = base.at("genre");
      const bool block = genre == "Block sandbox";
      if (!patches.contains("any") && !patches.contains(genre) && !json_in(id, base.at("has"))) continue;
      json rec = block ? json::parse(Lib::_game_base(library, genre, false).dump()) : fixed_record();
      if (!block && id == "endless-world") rec = legacy_fixture(id, library);
      // Merge the catalogue's overlays in the same order as prompt resolution.
      json patch = json::object();
      for (const std::string& key : {std::string("any"), genre})
        if (patches.contains(key) && patches[key].is_object()) patch.update(json::parse(patches[key].dump()));
      rec.update(patch, true);
      rec["prompt"] = "trace " + id;
      const std::string mode = block ? "block" : rec.contains("world") ? "generated" : "level";
      result.push_back({"mechanic/" + id + "/" + mode, std::move(rec)});
    }
    if (result.size() == before) {
      json rec = legacy_fixture(id, library);
      if (rec.is_null()) throw std::runtime_error("no trace fixture for " + id);
      rec["prompt"] = "trace " + id;
      const std::string mode = rec.contains("world") ? "generated" : "level";
      result.push_back({"mechanic/" + id + "/" + mode, std::move(rec)});
    }
  }
  return result;
}

void scripted_input(Game& game, std::array<uint8_t, SDL_SCANCODE_COUNT>& keys, int frame) {
  keys.fill(0);
  if (frame == 0) game.set_ai(false);
  game.accept = frame % 60 == 0;
  keys[SDL_SCANCODE_RETURN] = game.accept;
  keys[SDL_SCANCODE_W] = frame % 120 < 60;
  keys[SDL_SCANCODE_D] = frame % 120 >= 60;
  keys[SDL_SCANCODE_SPACE] = frame % 45 < 4;
  keys[SDL_SCANCODE_E] = frame % 30 == 15;
  keys[SDL_SCANCODE_1] = frame % 60 == 30;
  if (frame % 30 == 0) game.look({3.0f, -1.0f});
}

struct RecordHooks {
  std::vector<const char*> hooks;

  explicit RecordHooks(const std::string& dir) {
    Trace::user_dir = &dir;
    Trace::hooks = &hooks;
  }

  RecordHooks(const RecordHooks&) = delete;
  RecordHooks& operator=(const RecordHooks&) = delete;

  ~RecordHooks() {
    Trace::hooks = nullptr;
    Trace::user_dir = nullptr;
  }
};

void run_case(Case& entry, const std::string& user_dir, const Target& target, std::ostream& out) {
  fs::create_directory(user_dir);
  RecordHooks recording(user_dir);
  auto& hooks = recording.hooks;

  std::array<uint8_t, SDL_SCANCODE_COUNT> keys{};
  json events = json::array();
  GodotRng rng(seed);
  Game game;
  quiet(game, rng);
  game.keys = keys.data();
  game.happened = [&](const std::string& event, const std::string& what) { events.push_back({event, what}); };
  game.ready();
  game.ai = true;
  calm(entry.rec);
  Ach::on(game);
  game.load_record(Game::prepare(entry.rec));
  std::vector<uint8_t> pixels(width * height * 4);
  int playing = 0;
  for (int frame = 0; frame < bot_steps + human_steps; ++frame) {
    if (frame >= bot_steps) scripted_input(game, keys, frame - bot_steps);
    step(game, 1.0f / 60.0f);
    gl_upload(1e9);
    if (game.state == "play") ++playing;
    // Sample scene draw order once a second. Driver-specific 3D pixels are excluded from the hash.
    if (frame % 60 == 0) tv_frame(game, target, pixels);
    // The HUD is composited on transparent black so the hash covers only that layer.
    std::fill(pixels.begin(), pixels.end(), 0);
    if (game.seats) Seats::hud(game, pixels.data(), width, height, {-1, -1});
    else hud_draw(game, pixels.data(), width, height);
    const std::string plan = game.plan();
    json state = game.save();
    if (game.box) state["box"] = json::parse(game.box->save().dump());
    out << json{{"tick", frame}, {"hooks", hooks}, {"state", fingerprint(state.dump())},
                {"plan", fingerprint(plan)}, {"events", events},
                {"hud", fingerprint({reinterpret_cast<const char*>(pixels.data()), pixels.size()})}}.dump() << '\n';
    hooks.clear();
    events.clear();
  }
  game.free_all();
  out << json{{"end", entry.name}, {"play_ticks", playing}, {"hooks", hooks}}.dump() << '\n';
}
}

int trace_main(const std::string& directory, const std::string& filter) {
  std::string current;
  try {
    const fs::path dir = fs::absolute(directory);
    auto entries = cases();
    std::erase_if(entries, [&](const Case& entry) { return !entry.name.starts_with(filter); });
    if (entries.empty()) throw std::runtime_error("no trace cases match '" + filter + "'");
    fs::create_directories(dir);
    const fs::path output = dir / "trace.jsonl";
    const fs::path partial = dir / "trace.partial.jsonl";
    if (fs::exists(output) || fs::exists(partial)) throw std::runtime_error("use a fresh trace directory");
    std::ofstream out(partial, std::ios::binary);
    out.exceptions(std::ios::badbit | std::ios::failbit);
    out << json{{"version", 1}, {"seed", seed}, {"bot_steps", bot_steps}, {"human_steps", human_steps},
                {"tune", fingerprint(Lib::read("res://library/tune.json", Json::object()).dump())}}.dump() << '\n';

    // The worker is absent in --sim. The shell snapshots tune.json in the scratch library.
    WorldGen::threads = false;
    Clock::now = [] { return 1704067200.0; };
    Lib::dry = true;

    const Target target = target_create(width, height);
    size_t index = 0;
    for (auto& entry : entries) {
      current = entry.name;
      printf("TRACE %s\n", current.c_str());
      out << json{{"case", current}, {"record", fingerprint(entry.rec.dump())}}.dump() << '\n' << std::flush;
      run_case(entry, Lib::path_of(Lib::ROOT) + "/trace_" + std::to_string(++index), target, out);
      out.flush();
    }
    out.close();
    fs::rename(partial, output);
    printf("RESULT PASS (%zu trace cases)\n", entries.size());
    return 0;
  } catch (const std::exception& error) {
    fprintf(stderr, "trace %s: %s\nRESULT FAIL\n", current.c_str(), error.what());
    return 1;
  }
}
