#pragma once
// Base ui_hud_and_screen_mode: the 2D pieces any game draws with, in either game type, and a full-screen UI mode.
//
// For other bases (call from hud drawing, i.e. inside a Ui::Draw callback or Ui::draw's walk; all sizes in the TV's pixels):
//   Ui::fill / panel / text / bar / icon / counter / menu / text_box   draw one piece on a UiCanvas
//   Ui::set(g, "hp", 7) / Ui::value(g, "hp")                           a named number the record's widgets show
//   Ui::pop(g, at, "12", colour)                                       a damage number rising from a world point
//   Ui::game_over(g, "GAME OVER") / Ui::open(g, panel)                 a results screen / any panel of buttons
//   Ui::verb("name", run, serves)                                      a new action word for menu items (and the bot)
//
// A record turns the HUD on with "ui" (no "ui" key: nothing changes):
//   "ui": {"screen": true,                 the whole game is panels and buttons: no body, no walking, no mouse look
//          "bg": "#202838",                screen mode's background (default: none, the 3D picture shows)
//          "vars": {"cookies": 0},         named numbers (start values) the widgets show and actions change
//          "hud": [{"kind": "bar" | "counter" | "label" | "icons" | "timer" | "text", "value": "cookies", "max": 10 | "name",
//                   "at": [x, y] (negative: from the right / bottom), "w", "h", "colour", "label", "icon": shape, "text",
//                   "down": 60, "then": "lose"}],
//          "menu": {"at": [x, y], "w": 120, "h": 12, "cols": 1, "items": [{"text": "BAKE", "do": "add cookies 1",
//                   "need": {"cookies": 10}, "icon": "fruit", "bot": true}]},
//          "end": ["cookies", "time"]}     the values a results screen lists
// Actions ("do", a string or a list): add <name> <n>, set <name> <n>, say <text>, win, lose, close, plus every Ui::verb.
// Values: a var; "time" (seconds played), "wins", "discoveries"; in the block sandbox "hp", "hunger", "level"; and what
// Ui::source adds (the pack: "money", "item:<id>"). Achievement kinds: "/vars/<name>" (and "/money" from the pack).
#include <glm/glm.hpp>
#include <nlohmann/json.hpp>
#include <functional>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>

struct Game;

struct UiCanvas {
  const Game& g;
  uint8_t* px; // bottom row first (glReadPixels order), as hud_draw gets it
  int w, h;
  glm::vec2 pointer; // the mouse in the picture's pixels (-1: none)
};

namespace Ui {
struct MenuItem {
  std::string text, right, icon; // icon: an items.json shape name ("" none)
  nlohmann::json colours;         // the icon's colours ({"a": "#rrggbb", ...}; null: gold)
  bool on = true;                 // false: drawn grey, never picked
  int n = 0;                      // > 1: a count drawn on the icon
};
}

// A panel of buttons over the game: the top one of UiState::panels takes the keys, the mouse and the auto-player.
struct UiPanel {
  std::string title, text;
  std::vector<Ui::MenuItem> items;
  int cols = 1, sel = 0;
  std::function<void(Game&, int)> pick;          // an item chosen (Enter, a click, or the auto-player)
  std::function<int(Game&, std::string&)> bot;    // the item the auto-player picks now (-1: none) and why, in its words
  std::function<void(Game&, UiPanel&)> refresh;  // items made again each step (prices, counts); may be null
  std::string art;                               // a ui "art" screen drawn instead of the panel (its "buttons" are the items)
};

struct UiState {
  nlohmann::json spec = nlohmann::json::object(), vars = nlohmann::json::object();
  bool screen = false;
  double clock = 0, bot_t = 0;
  int sel = 0; // the screen menu's picked item
  std::vector<UiPanel> panels;
  struct Pop { glm::vec3 at; bool world; std::string text; glm::vec4 c; double t; };
  std::vector<Pop> pops;
  std::set<int> fired;     // timer widgets whose "then" has run
  std::map<std::string, double> since;
  bool held[6] = {};       // up, down, left, right, Enter: the keys' last state (one move a press)
  std::string why;         // what the auto-player is doing here, for its plan line
  std::string goal;        // a base's own goal line for the plan (an achievement's goal comes first)
  glm::vec2 shake{0};      // a base's screen shake now (pixels): the "art" pictures and all fitted to them move with it
  std::map<std::string, std::shared_ptr<void>> mods; // each UiMod's state, by name (made in its load)
};

namespace Ui {
// drawing pieces
void fill(UiCanvas& cv, float x, float y, float w, float h, glm::vec4 c);
void panel(UiCanvas& cv, float x, float y, float w, float h);                                   // dark box, gold edge
float text(UiCanvas& cv, float x, float y, const std::string& t, glm::vec4 c = glm::vec4(1), int size = 8, int align = 0, float w = 0); // align 0 left, 1 centre, 2 right in w; returns its width
float text_w(const Game& g, const std::string& t, int size = 8);
// A label fitted to wmax at `size` without cutting a word: a word with a number keeps its number (the other words
// shorten to two letters: "SHIELD 25" -> "SH 25"); a name loses its last words ("LANTERN RELAY" -> "LANTERN"); else as it is
std::string fit_words(const Game& g, const std::string& t, float wmax, int size = 8);
void bar(UiCanvas& cv, float x, float y, float w, float h, float part, glm::vec4 c, const std::string& label = "");
void icon(UiCanvas& cv, const std::string& shape, float x, float y, const nlohmann::json& colours = nullptr, float alpha = 1); // 16 x 16
void counter(UiCanvas& cv, float x, float y, const std::string& shape, const std::string& value, glm::vec4 c = glm::vec4(1));
// A list (cols 1) or grid of items, each cell cw x ch from (x, y): the picked one framed gold, the one under the
// pointer lit. Returns the item under `at` (-1 none); cv null: hit test only.
int menu(UiCanvas* cv, float x, float y, float cw, float ch, const std::vector<MenuItem>& items, int cols, int sel, glm::vec2 at);
std::string panel_fit(const Game& g, int w, int h); // the open panel laid out for a w x h frame: "" inside it and under the top line, else what does not fit
int menu_move(int sel, int n, int cols, int dx, int dy);
void text_box(UiCanvas& cv, float x, float y, float w, float h, const std::string& t, int size = 8); // wrapped at spaces, "\n" breaks

// state (g.ui is made on load when the record has "ui", or on first use)
UiState& of(Game& g);
void load(Game& g);                                   // load_record: the record's "ui" read (screen mode turns the body off)
double value(const Game& g, const std::string& name); // 0 when unknown
void set(Game& g, const std::string& name, double v);
bool can(const Game& g, const nlohmann::json& need);  // every {name: n} in need is at least n
void act(Game& g, const nlohmann::json& what);        // run an action string or list
void pop(Game& g, glm::vec3 at, const std::string& t, glm::vec4 c = glm::vec4(1, 0.9f, 0.3f, 1), bool world = true);
void open(Game& g, UiPanel p);
void close(Game& g);
void game_over(Game& g, const std::string& title);
bool results_enabled(const Game& g, const char* source);
std::string result_lines(const Game& g, const char* source, const nlohmann::json& metrics);
void result_panel(Game& g, const std::string& title, const std::string& lines, const std::string& action,
                  std::function<void(Game&)> on_continue);
void result_panel(Game& g, const std::string& title, const std::string& lines, const std::vector<std::string>& actions,
                  int bot_pick, std::function<void(Game&, int)> on_pick);
bool stage_results(Game& g, float delta);
bool showing_stage_results(const Game& g);    // results: the title, the record's "end" values, PLAY AGAIN
void restart(Game& g);                                // vars back to their start, panels shut, the player at the start
void restart(Game& g, const nlohmann::json& starting_vars); // seed selected variables before mechanics rebuild
// play: one rules step in state "play" (the clock, timers, keys, the auto-player's presses). True: the ui owns this
// step (screen mode, or a panel open), so the body does not walk.
bool play(Game& g, float delta);
bool wants_mouse(const Game& g);                      // screen mode or a panel open: clicks come to the ui
int choice_at(const Game& g, glm::vec2 at, int w, int h);
bool click(Game& g, glm::vec2 at, int w, int h, int button);
bool native_timer(const Game& g, const char* source);
bool native_currency(const Game& g, const char* source);
void draw(const Game& g, uint8_t* px, int w, int h, glm::vec2 pointer);
std::string plan(Game& g);                            // "Goal: ... Plan: ..." while the ui drives the auto-player ("" otherwise)
void ach_view(const Game& g, nlohmann::json& view);   // "/vars/..." and the sources' names for achievements
nlohmann::json save(const Game& g);
void restore(Game& g, const nlohmann::json& j);

// extension points for other bases (register once, e.g. from a static initialiser)
using Verb = std::function<void(Game&, const std::vector<std::string>&)>;
// serves: how well this action helps the achievement aimed at ("/vars/x", "/ev/bought/y", ...): 0 not at all
using Serves = std::function<int(const Game&, const std::vector<std::string>&, const std::string& aim)>;
void verb(const std::string& name, Verb run, Serves serves = nullptr);
void source(std::function<bool(const Game&, const std::string&, double&)> f); // a value by name; true when it knows it
void on_restart(std::function<void(Game&)> f);                                // PLAY AGAIN: a base puts its own state back
void sink(std::function<bool(Game&, const std::string&, double)> f);          // Ui::set by name goes to a base that owns it (true: taken)
// A base that lives on the ui screen (the board, the chart, the pond): load runs when the record is read (and on PLAY AGAIN),
// step each rules step while no panel is open, draw under the HUD widgets. Its state goes in UiState::mods.
// click (may be null): a left click at a picture pixel while no panel is open; true when the base took it
struct Mod { std::function<void(Game&)> load; std::function<void(Game&, float)> step; std::function<void(const Game&, UiCanvas&)> draw; std::function<bool(Game&, glm::vec2, int, int)> click; };
void mod(Mod m);
// A record's ui "art": whole-screen pictures with their boxes measured in the picture's pixels (Ui::art_rect, Ui::art).
//   "art": {"menu" | "hud" | "game_over": "res://...png" (title menu, play, results), "boxes": "res://...json" ({screen: {BOX:
//          [x, y, w, h]}, "number_areas": {screen: {BOX: [x, y, w, h]}}}), "numbers": {screen: {BOX: "<var>"}} (the var's value
//          in the box's number area), "buttons": {screen: [BOX, ...]} (menu items, in order), "see_through": {screen: [BOX, ...]}
//          (left undrawn: the 3D picture shows there, e.g. the grid board's blocks), "crop": [x, y, w, h] (the part of every picture
//          fitted into the view, the rest of the picture round it; absent: the whole picture, letterboxed)}
glm::vec4 art_rect(const Game& g, const std::string& screen, const std::string& box, int w, int h); // the picture fitted whole into w x h (box "": the picture itself; "#BOX": a number area; "@n": the n-th button); z 0: none
bool art(UiCanvas& cv, const std::string& screen, int sel = -1, const std::vector<std::string>& hide = {}); // draws the screen's picture, numbers and the picked button's frame; false: no art
int art_button(const Game& g, const std::string& screen, glm::vec2 at, int w, int h); // the button under `at` (-1 none)
bool picture_slice(UiCanvas& cv, const std::string& res, glm::ivec4 slice, glm::vec4 rect, float alpha = 1, bool mirror = false);
bool picture(UiCanvas& cv, const std::string& res, glm::vec4 rect, float alpha = 1); // a png fitted into rect (decoded once); false: no file
bool picture_contain(UiCanvas& cv, const std::string& res, glm::vec4 rect);
glm::vec4 approved_play_rect(const Game& g, int w, int h);
bool approved_title(UiCanvas& cv);
bool approved_title_pointer(Game& g, glm::vec2 at, int w, int h, bool held, bool was_held, bool moved, bool focused);
//   "see_through_black": [screen, ...] (or ["*"] for all): that picture's black is left undrawn and no letterbox bars
std::string num(double v); // a value as the HUD shows it: 12, 1.5, 123456; from a million 1.23M, 4.5B ... then 1.23e45
} // namespace Ui
