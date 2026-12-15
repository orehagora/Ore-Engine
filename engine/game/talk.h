#pragma once
// Base dialogue_and_choices: conversations as data. A graph of lines (speaker, text, choices) with conditions on flags,
// counters, items and money, and effects; talking to a placed character or thing (E, or a click, within its reach);
// a text box with a name plate, typed-out text, skip, a choice list by keys and mouse; barks (one-line remarks) by
// proximity or event; a log of the last lines; a visual-novel mode (full-screen background, placeholder portraits) on
// the ui base's screen mode. On only when the record has a "talk" object (absent: the game runs exactly as before).
// Walking sim (fixed levels and the endless world) and screen mode; not the block sandbox (see talk.cpp).
//   "talk": {"people": {"keeper": {"name": "KEEPER", "at": [x,y,z], "reach": 2.2, "start": "line id", "glb": "res://..",
//                       "yaw": 0, "colour": "#c08040", "side": "left" | "right", "bark": "one line", "bark_reach": 5,
//                       "bot": true (false: the auto-player never walks to them)}},
//            "lines": {"id": {"who": "keeper" (a person, else the name shown; "" none), "text": "...",
//                             "if": cond, "else": "line id" (cond false: that line instead; none: the talk ends),
//                             "do": effects, "next": "line id",
//                             "choices": [{"id": "ask", "text": "...", "if": cond, "do": effects, "go": "line id"}]}},
//            "on": [{"event": "trigger", "what": "hall", "start": "line id"} | {"event": .., "bark": "keeper", "text": ".."}],
//            "relative": false (true: "at" is from the record's start), "speed": 40 (letters a second), "log": 6,
//            "vn": false (true: full-screen, starts at "start" in play), "start": "line id", "bg": "#1c2030",
//            "bg_image": "res://...png" (tiled), "bot_read": 0.5 (seconds the auto-player reads a typed line)}
//   cond: {"flag": "f" | [..], "not": "f" | [..], "need": {"money": 5, "item:gem": 1, "trust": 2}} (all must hold;
//         flags are Progress's store, counters the ui base's vars, items and money the pack base's)
//   effects: ui actions (a string or a list): "flag f", "unflag f", "give <item> [n]" / "take <item> [n]" (item
//            "money": the wallet), "add <var> <n>", "event <name> [what]" (any game event: a trigger can hear it),
//            "talk <line id>", "win", ... (ui_kit.h). A trigger starts a conversation by an "on" entry for its event.
// Events: talked <person>, said <line id>, chose <choice id>, talk_end <person>, bark <person>; achievement kinds
// "/ev/talked/<person>", "/ev/chose/<choice id>", "/ev/said/<line id>".
#include <nlohmann/json.hpp>
#include <glm/glm.hpp>
#include <map>
#include <functional>
#include <memory>
#include <set>
#include <string>
#include <vector>

struct Game;

struct TalkState {
  struct Person { std::string id, name, start, bark; glm::vec3 at; float reach, bark_reach; glm::vec4 colour; bool right, bot; };
  nlohmann::json spec, lines;
  std::vector<Person> people;
  std::string draft, reply;
  bool composing = false;
  std::shared_ptr<int> pending;  // identifies this question across scene and conversation changes
  nlohmann::json recent = nlohmann::json::array();
  bool on = false;          // the record has "talk" (the state outlives a level without one: its ear stays put)
  std::string line, who;    // the line showing ("" none) and the person talked to
  std::vector<int> choices; // the line's choices whose condition holds now
  float shown = 0, t = 0, bot_t = 0, aim_t = 0;
  int sel = 0;
  bool started = false, show_log = false, held[5] = {};
  std::vector<std::string> log, speakers;         // speakers: the last two names (portraits)
  std::set<std::string> talked, picked, nearby, skip; // nearby: people whose bark was said this visit
  std::map<std::string, int> tries; // the auto-player's talks with each person for an achievement (over 3: left alone)
  std::vector<std::pair<std::string, std::string>> heard;
  std::string why, target, bark; // bark: the remark showing (bark_t seconds left)
  float bark_t = 0;
  glm::vec3 target_at{0};
  std::vector<uint8_t> bg;  // bg_image, read at load
  int bg_w = 0, bg_h = 0;
};

struct Talk {
  static inline std::function<void(const std::string&)> voice;
  static inline std::function<std::string(const nlohmann::json&)> ask;
  static bool chat_key(Game& g, int scancode);
  static void chat_text(Game& g, const std::string& text);
  static nlohmann::json fill(nlohmann::json rec); // prepare (off the render thread): people's models placed, positions made absolute
  static void setup(Game& g);                     // load_record, before Progress::setup
  static bool tick(Game& g, float dt);            // a play step: true while a conversation holds the body
  static bool open(const Game& g);
  static bool wants_mouse(const Game& g);         // a conversation open, or someone in reach (a click talks)
  static bool click(Game& g, glm::vec2 at, int w, int h, int button);
  static void draw(const Game& g, uint8_t* px, int w, int h, glm::vec2 pointer);
  static void start(Game& g, const std::string& line, const std::string& who = "");
  static glm::vec3 aim(Game& g, glm::vec3 goal);  // the auto-player: someone to talk to first, else goal
  static std::string plan(const Game& g);         // the whole "Goal: .. Plan: .." while a conversation is open
  static std::string how(const Game& g);          // "" or the walk to someone to talk to
  static nlohmann::json dump(const Game& g);
  static void undump(Game& g, const nlohmann::json& j);
  static bool cond(const Game& g, const nlohmann::json& c);
};

void talk_checks(); // --sim checks: demo records in the scratch library (talk_checks.cpp)
