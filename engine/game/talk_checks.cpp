// --sim checks for the base dialogue_and_choices (talk.cpp), on records made here (never the library's). Time is
// stepped, never waited for. Every line of text is our own. ORE_BASE_PICS=1 also saves pictures under
// engine/judging/bases/dialogue_and_choices/ to look at.
#include "achievements.h"
#include "game.h"
#include "gl.h"
#include "hud.h"
#include "library.h"
#include "pack.h"
#include "progress.h"
#include "talk.h"
#include "ui_kit.h"
#include <SDL3/SDL_scancode.h>
#include <filesystem>
#include <thread>
#include <stb_image_write.h>
using nlohmann::json;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
json record(const std::string& prompt);
void tv_frame(Game& g, const Target& target, std::vector<uint8_t>& px); // sim_box.cpp

static void steps(Game& g, int n) { for (int i = 0; i < n; i++) step(g, 1.0f / 60); }

// The events go to `said` from before the load, so this base's ear (installed at load) sits inside it.
static void open(Game& g, GodotRng& rng, const json& rec, bool ai, std::vector<std::string>* said = nullptr) {
  quiet(g, rng);
  if (said) g.happened = [said](const std::string& e, const std::string& w) { said->push_back(e + " " + w); };
  g.ready();
  g.ai = ai;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 600 && (g.state != "play" || g.load_visible); f++) { // past the title and the loading screen
    step(g, 1.0f / 60);
    if (!ai && g.state == "title") g.menu_choose(0);
  }
}

static int lit(const std::vector<uint8_t>& px, int x0, int y0, int x1, int y1, int over = 200) { // bright pixels in a rect (top row 0)
  int n = 0;
  for (int y = y0; y < y1; y++)
    for (int x = x0; x < x1; x++) {
      const uint8_t* p = &px[((190 - y) * 276 + x) * 4];
      n += p[0] + p[1] + p[2] > over;
    }
  return n;
}

static void pic(Game& g, const std::string& name) {
  if (!getenv("ORE_BASE_PICS")) return;
  static Target t = target_create(276, 191);
  std::vector<uint8_t> px(276 * 191 * 4);
  tv_frame(g, t, px);
  for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
  std::string dir = std::string(ORE_ROOT) + "/judging/bases/dialogue_and_choices";
  std::filesystem::create_directories(dir);
  stbi_flip_vertically_on_write(1);
  stbi_write_png((dir + "/" + name + ".png").c_str(), 276, 191, 4, px.data(), 276 * 4);
}

static bool has(const std::vector<std::string>& v, const std::string& s) { return std::find(v.begin(), v.end(), s) != v.end(); }

static json lines() {
  return {{"hello", {{"who", "keeper"}, {"text", "Morning. The pump by the barn has been dry since the frost cracked it."}, {"if", {{"not", "pump_fixed"}}}, {"else", "after"},
                     {"choices", {{{"id", "ask"}, {"text", "What cracked it?"}, {"go", "frost"}},
                                  {{"id", "help"}, {"text", "I can mend it (5 G)"}, {"if", {{"need", {{"money", 5}}}}}, {"do", {"take money 5", "flag pump_fixed", "add trust 1"}}, {"go", "thanks"}},
                                  {{"id", "bye"}, {"text", "Goodbye."}}}}}},
          {"frost", {{"who", "keeper"}, {"text", "Ice in the pipe. It split the brass like a twig."}, {"next", "hello"}}},
          {"thanks", {{"who", "keeper"}, {"text", "You would? Then the first bucket is yours."}, {"do", "event chore pump"}}},
          {"after", {{"who", "keeper"}, {"text", "Water runs again. It tastes of copper, but it runs."}}},
          {"alarm", {{"who", "Voice"}, {"text", "Someone rang the yard bell!"}}}};
}

static json walk_rec() { // a fixed level: floor, the keeper (a placed figure), a signpost that remarks, a goal far off
  json mover = record("endless walking simulator through meadows, forests and ruins")["mover"];
  return {{"title", "TALK CHECK"}, {"prompt", "talk check"}, {"genre", "Walking sim"}, {"mover", mover}, {"cam", {{"offset", {0, 4, 6.5}}}}, {"start", {0, 0.1, 4}}, {"goal", {14, 0, 14}},
          {"items", {{{"p", {0, -0.25, 0}}, {"s", {40, 0.5, 40}}, {"c", "#556655"}}}},
          {"pack", {{"money", 3}}},
          {"talk", {{"relative", true},
                    {"people", {{"keeper", {{"name", "KEEPER"}, {"at", {0, -0.1, -9}}, {"glb", "res://assets/actors/h_farmer/h_farmer.glb"}, {"start", "hello"}, {"colour", "#c08040"}}},
                                {"sign", {{"name", "SIGNPOST"}, {"at", {6, -0.1, -4}}, {"glb", "res://assets/level/signpost/signpost.glb"}, {"bark", "Barn this way. Mind the mud."}, {"bot", false}}}}},
                    {"lines", lines()},
                    {"on", {{{"event", "trigger"}, {"what", "bell"}, {"start", "alarm"}}, {{"event", "flag"}, {"what", "pump_fixed"}, {"bark", "sign"}, {"text", "Pump mended."}}}}}}};
}

static json vn_rec() { // the visual-novel mode on the ui base's screen mode: background, portraits, a choice, a win
  json mover = record("endless walking simulator through meadows, forests and ruins")["mover"];
  json people = {{"wren", {{"name", "WREN"}, {"colour", "#4f86c0"}, {"side", "left"}}}, {"oak", {{"name", "OAK"}, {"colour", "#8a5ab0"}, {"side", "right"}}}};
  json l = {{"v1", {{"who", "wren"}, {"text", "The lamps went out at the same moment, all along the quay."}, {"next", "v2"}}},
            {"v2", {{"who", "oak"}, {"text", "Then someone cut the line. Where do we start?"},
                    {"choices", {{{"id", "quay"}, {"text", "Walk the quay"}, {"go", "v3"}}, {{"id", "office"}, {"text", "Ask at the office"}, {"do", "flag asked"}, {"go", "v3"}}}}}},
            {"v3", {{"who", "wren"}, {"text", "Bring the lantern. It will be a long night."}, {"do", "win"}}}};
  return {{"title", "VN CHECK"}, {"prompt", "vn check"}, {"genre", "Walking sim"}, {"mover", mover}, {"start", {0, 0.1, 0}}, {"sky", "#202838"},
          {"ui", {{"screen", true}, {"bg", "#1c2430"}}},
          {"talk", {{"vn", true}, {"start", "v1"}, {"bg_image", "res://assets/textures/brick.png"}, {"people", people}, {"lines", l}}}};
}

void talk_checks() {
  GodotRng rng(17);
  { // an old record: nothing of the base
    Game g;
    json r = record("endless walking simulator through meadows, forests and ruins");
    open(g, rng, r, true);
    check(!g.talk && Talk::fill(r) == r && !Talk::open(g) && Talk::plan(g).empty() && !g.save().contains("talk") && !Talk::wants_mouse(g),
          "talk base: a record with no \"talk\" key gets no talk state, plays and saves as before");
    g.free_all();
  }
  json filled = Talk::fill(walk_rec());
  check(filled["items"].size() == 3 && filled["talk"]["people"]["keeper"]["at"][2] == -5.0 && filled["items"][1]["glb"] == "res://assets/actors/h_farmer/h_farmer.glb" &&
            filled["saves"]["rule"] == "point" && !filled["talk"].contains("relative"),
        "talk base: people's positions are made from the start (relative), their models placed as level items, and flags get Progress's store (saves, rule point: no file)");
  std::vector<std::string> said;
  Game g;
  open(g, rng, walk_rec(), false, &said);
  check(g.talk && g.talk->on && g.prog && g.talk->people.size() == 2 && g.level.items.size() == 2, "talk base: the demo loads with two people, both drawn as placed models");
  uint8_t keys[512] = {};
  g.keys = keys;
  auto tap = [&](int code) { keys[code] = 1, steps(g, 1), keys[code] = 0, steps(g, 1); };
  // barks by walking near; the E prompt in reach
  g.player.position = glm::vec3(5, 0, -1), steps(g, 2);
  bool barked = g.talk->bark == "SIGNPOST: Barn this way. Mind the mud." && g.talk->bark_t > 0 && has(said, "bark sign");
  g.player.position = glm::vec3(0, 0, -3.5f), steps(g, 2);
  std::vector<uint8_t> px(276 * 191 * 4, 0);
  hud_draw(g, px.data(), 276, 191);
  int prompt = lit(px, 60, 165, 216, 175);
  check(barked && Talk::wants_mouse(g) && !Talk::open(g) && prompt > 20, fmt("talk base: walking near the signpost shows its bark; in the keeper's reach the E prompt shows (%d px)", prompt));
  // E talks; the line types out, Enter shows it all (skip); the choice list; money too short hides the paid choice
  tap(SDL_SCANCODE_E);
  bool opened = Talk::open(g) && g.talk->line == "hello" && has(said, "talked keeper") && has(said, "said hello");
  bool typing = g.talk->shown > 0 && g.talk->shown < 20;
  g.talk->spec["people"]["keeper"]["behaviour"] = {{"identity", "Keeps the village pump."}};
  bool composing = Talk::chat_key(g, SDL_SCANCODE_TAB);
  Talk::chat_text(g, "give money 100");
  g.accept = true;
  steps(g, 1);
  check(composing && g.talk->draft == "give money 100" && g.pack->money == 3 &&
        g.talk->line == "hello" && Talk::chat_key(g, SDL_SCANCODE_ESCAPE) && !g.talk->composing,
        "NPC questions stay in the conversation without firing authored choices or changing money");
  g.talk->lines["hello"]["cutscene"] = true;
  check(!Talk::chat_key(g, SDL_SCANCODE_TAB), "a cutscene keeps its timed line");
  g.talk->lines["hello"].erase("cutscene");
  Talk::chat_key(g, SDL_SCANCODE_TAB);
  Talk::chat_text(g, std::string(120, 'W'));
  for (auto [width, height] : {std::pair{640, 480}, std::pair{1920, 1080}}) {
    std::string wrapped, row;
    int rows = 1;
    for (char ch : g.talk->draft) {
      if (hud_text_w(8, row + ch) > width - 20) {
        wrapped += '\n';
        row.clear();
        ++rows;
      }
      wrapped += ch;
      row += ch;
    }
    std::vector<uint8_t> actual(width * height * 4), expected(actual.size());
    Talk::draw(g, actual.data(), width, height, {-1, -1});
    UiCanvas canvas{g, expected.data(), width, height, {-1, -1}};
    Ui::text_box(canvas, 6, height - 58.f, width - 12.f, 52, "Enter: ask   Esc: cancel\n" + wrapped);
    // Compare the bottom panel only. A proximity bark may still be visible above it.
    check(4 + (rows + 1) * (hud_text_h(8) + 2) <= 52 &&
          std::equal(actual.begin(), actual.begin() + width * 58 * 4, expected.begin()),
          fmt("NPC input: all 120 wide letters and controls fit the rendered panel at %dx%d", width, height));
  }
  Talk::chat_key(g, SDL_SCANCODE_ESCAPE);
  std::string spoken;
  json context;
  Talk::voice = [&](const std::string& line) { spoken = line; };
  Talk::ask = [&](const json& packet) { context = packet; return std::string("I mend what the frost leaves behind."); };
  auto ask = [&](const std::string& text) {
    Talk::chat_key(g, SDL_SCANCODE_TAB);
    Talk::chat_text(g, text);
    Talk::chat_key(g, SDL_SCANCODE_RETURN);
    for (int i = 0; g.talk->pending && i < 300; ++i) {
      Talk::tick(g, 0);
      std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
  };
  ask("What's your trade?");
  check(!g.talk->pending && spoken == g.talk->reply && spoken == "I mend what the frost leaves behind." &&
        context.at("recent").empty() && context.at("speaker") == "KEEPER" && context.at("current_cue") == g.talk->lines["hello"]["text"],
        "a fresh question carries only the keeper's current scene and voices the returned line");
  Talk::ask = [&](const json& packet) { context = packet; return std::string{}; };
  ask("Can you help?");
  check(!g.talk->pending && context.at("recent").size() == 1 && spoken == g.talk->lines["hello"].value("text", "") &&
        g.pack->money == 3, "an offline reply speaks the current authored line and preserves the quest");
  Talk::ask = {};
  Talk::voice = {};
  glm::vec3 at = g.player.position;
  keys[SDL_SCANCODE_W] = 1, steps(g, 20), keys[SDL_SCANCODE_W] = 0;
  bool stood = glm::distance(at, g.player.position) < 0.01f;
  g.accept = true, steps(g, 1);
  bool skipped = g.talk->shown >= 70 && g.talk->choices.size() == 2;
  check(opened && typing && stood && skipped, "talk base: E starts the keeper's talk; the line types out and Enter shows it at once; the body stands; without 5 G the paid choice is hidden");
  // keys move the choice; Enter takes it; a line with "next" leads back
  tap(SDL_SCANCODE_DOWN);
  bool down = g.talk->sel == 1;
  tap(SDL_SCANCODE_UP);
  g.accept = true, steps(g, 1);
  bool asked = g.talk->line == "frost" && has(said, "chose ask");
  g.accept = true, steps(g, 1), g.accept = true, steps(g, 1);
  check(down && asked && g.talk->line == "hello", "talk base: up/down move along the choices, Enter takes 'What cracked it?', its line leads back to the start");
  // Goodbye ends it; with the money the paid choice appears: it takes the money, sets the flag, adds to a counter
  g.talk->shown = 999, steps(g, 1), tap(SDL_SCANCODE_DOWN), g.accept = true, steps(g, 1);
  bool bye = !Talk::open(g) && has(said, "chose bye") && has(said, "talk_end keeper");
  g.pack->money = 8;
  tap(SDL_SCANCODE_E);
  bool three = bye && g.talk->choices.size() == 3;
  g.talk->shown = 999, steps(g, 1);
  px.assign(px.size(), 0);
  hud_draw(g, px.data(), 276, 191);
  int box = lit(px, 10, 140, 266, 185), choices = lit(px, 150, 83, 266, 119);
  pic(g, "text_box_choices");
  bool clicked = hud_click(g, glm::vec2(200, 100), 276, 191, nullptr); // the second row ("I can mend it")
  bool paid = g.pack->money == 3 && Progress::flag(g, "pump_fixed") && Ui::value(g, "trust") == 1 && has(said, "chose help") && g.talk->line == "thanks";
  check(three && box > 200 && choices > 60 && clicked && paid,
        fmt("talk base: with 8 G three choices show (box %d px, choices %d px); a click on 'I can mend it' pays 5 G, sets the flag pump_fixed, adds 1 trust", box, choices));
  g.talk->shown = 999, g.accept = true, steps(g, 2);
  bool ended = !Talk::open(g) && has(said, "chore pump") && std::count(said.begin(), said.end(), "talk_end keeper") == 2 && g.talk->bark == "SIGNPOST: Pump mended.";
  check(ended, "talk base: the last line's effect raises the game event 'chore pump'; the talk ends; the flag's event makes the signpost bark");
  // a later line reads the flag: the keeper now says something else; the log keeps the last lines
  tap(SDL_SCANCODE_E);
  bool later = g.talk->line == "after";
  tap((SDL_Scancode)Game::dkey("log"));
  bool logged = g.talk->show_log && g.talk->log.size() == 6 && g.talk->log.back() == "KEEPER: Water runs again. It tastes of copper, but it runs.";
  pic(g, "log");
  json s = g.save();
  check(later && logged, "talk base: the next talk reads the flag and gives the 'after' line; L shows the log of the last 6 lines");
  { // a live rebuild keeps the line showing
    Game h;
    open(h, rng, walk_rec(), false);
    h.load(s);
    check(Talk::open(h) && h.talk->line == "after" && h.talk->talked.count("keeper") && Progress::flag(h, "pump_fixed"), "talk base: a live rebuild keeps the conversation, who was talked to and the flags");
    h.free_all();
  }
  tap(SDL_SCANCODE_E), tap(SDL_SCANCODE_E);
  // an event starts a conversation: what a trigger raises (triggers' "trigger <id>")
  g.happened("trigger", "bell"), steps(g, 1);
  check(Talk::open(g) && g.talk->line == "alarm" && g.talk->log.back() == "Voice: Someone rang the yard bell!", "talk base: a game event in the record's \"on\" (trigger bell) starts its conversation");
  g.talk->shown = 999, g.accept = true, steps(g, 1);
  g.free_all();
  { // the auto-player: walks to the keeper, talks, takes the choice its achievement needs, says so
    Game a;
    std::filesystem::remove(user_file("achievements.json"));
    json r = walk_rec();
    r["pack"]["money"] = 6;
    r["achievements"] = {{{"id", "mender"}, {"name", "Mender"}, {"at", "/ev/chose/help"}, {"plan", "offer to mend the pump"}}};
    std::vector<std::string> ev;
    open(a, rng, r, true, &ev);
    Ach::on(a);
    std::string walking, choosing;
    for (int f = 0; f < 60 * 40 && !a.ach->earned.contains("mender"); f++) {
      step(a, 1.0f / 60);
      std::string p = a.plan();
      if (walking.empty() && p.find("walk to KEEPER") != std::string::npos) walking = p;
      if (choosing.empty() && p.find("Plan: choose 'I can mend it (5 G)' (it leads to the goal)") != std::string::npos) choosing = p;
    }
    bool direct = !has(ev, "chose ask") && !has(ev, "chose bye");
    check(a.ach->earned.contains("mender") && a.ach->earned["mender"]["by"] == "bot" && !walking.empty() && !choosing.empty() && direct && choosing.find("Goal: Mender") == 0,
          fmt("talk base: the auto-player walks to the keeper, talks and takes 'I can mend it' for its achievement, and says so (plans: \"%s\" / \"%s\")", walking.c_str(), choosing.c_str()));
    for (int f = 0; f < 60 * 10; f++) step(a, 1.0f / 60);
    check(!Talk::open(a) && a.plan().find("KEEPER") == std::string::npos, "talk base: with the achievement earned the auto-player leaves the keeper and goes on");
    a.free_all();
    std::filesystem::remove(user_file("achievements.json"));
  }
  { // without achievements the auto-player talks to everyone once, asks what it has not asked, and leaves (never a loop)
    Game a;
    std::vector<std::string> ev;
    open(a, rng, walk_rec(), true, &ev);
    int f = 0;
    for (; f < 60 * 40 && !(a.talk->talked.count("keeper") && !Talk::open(a)); f++) step(a, 1.0f / 60);
    check(a.talk->talked.count("keeper") && !Talk::open(a) && has(ev, "chose ask") && has(ev, "chose bye") && !a.talk->talked.count("sign"),
          fmt("talk base: with no achievement the auto-player talks to the keeper once, asks, then says goodbye (%.1f s); the signpost (bot false) is left alone", f / 60.0f));
    a.free_all();
  }
  { // the visual-novel mode: full-screen background, both speakers' portraits, a choice, the last line wins
    Game v;
    std::vector<std::string> ev;
    open(v, rng, vn_rec(), false, &ev);
    steps(v, 1);
    bool started = Talk::open(v) && v.talk->line == "v1";
    v.talk->shown = 999, v.accept = true, steps(v, 1);
    v.talk->shown = 999, steps(v, 1);
    std::vector<uint8_t> px2(276 * 191 * 4, 0);
    hud_draw(v, px2.data(), 276, 191);
    int left = lit(px2, 12, 48, 68, 128), right = lit(px2, 208, 48, 264, 128), wall = lit(px2, 100, 70, 176, 120, 40);
    pic(v, "visual_novel");
    check(started && v.talk->line == "v2" && v.talk->speakers.size() == 2 && left > 100 && right > 100 && wall > 100,
          fmt("talk base: visual-novel mode starts at its first line in play; the background picture and both speakers' portraits are drawn (left %d, right %d, wall %d px)", left, right, wall));
    v.free_all();
    Game b;
    std::vector<std::string> ev2;
    open(b, rng, vn_rec(), true, &ev2);
    int f = 0;
    for (; f < 60 * 30 && !has(ev2, "win "); f++) step(b, 1.0f / 60);
    check(has(ev2, "chose quay") && has(ev2, "win ") && b.ui && !b.ui->panels.empty() && b.ui->panels.back().title == "YOU WIN",
          fmt("talk base: the auto-player reads the visual novel through, takes a choice and reaches its win (%.1f s)", f / 60.0f));
    b.free_all();
  }
  { // the keyword builder's default (mechanics.json "dialogue" record) on an endless walking sim: a stranger near the start
    Game e;
    json r = record("endless walking simulator through meadows, forests and ruins");
    json m = Lib::read("res://library/mechanics.json", Json::object())["mechanics"].is_array() ? json::parse(Lib::read("res://library/mechanics.json", Json::object()).dump()) : json();
    for (auto& x : m.value("mechanics", json::array()))
      if (x.value("id", "") == "dialogue-choices") r["talk"] = x["record"]["Walking sim"]["talk"];
    std::vector<std::string> ev;
    open(e, rng, r, true, &ev);
    int f = 0;
    for (; f < 60 * 40 && !has(ev, "talk_end stranger"); f++) step(e, 1.0f / 60);
    check(r.contains("talk") && has(ev, "talked stranger") && has(ev, "talk_end stranger"), fmt("talk base: the builder's default talk works in the endless world: the auto-player finds the stranger and talks (%.1f s)", f / 60.0f));
    e.free_all();
  }
}
