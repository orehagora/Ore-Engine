#include "stream.h"
#include "library.h"
#include <SDL3/SDL_timer.h>
#include <algorithm>
#include <cmath>

const char* Stream::NAMES[8] = {"pixelpete", "lowpoly_liz", "crt_carl", "MemCardFull", "xX_wobble_Xx", "triangle_tia", "disc2", "analog_ann"};
// What viewers type when something happens in the game.
const Json Stream::CHAT_REACTS = {
    {"see", {"ooh a {thing}", "go look at the {thing}!", "{thing} spotted", "is that a {thing}??", "wait what is that"}},
    {"use", {"it opened!!", "the {thing} actually works lol", "loot?", "nice"}},
    {"biome", {"new area!", "the {thing} looks so good", "vibes changed", "ok this place is cool"}},
    {"stuck", {"lol stuck", "go around!", "skill issue"}},
    {"died", {"NOOO", "F", "so close", "run it back", "L", "unlucky", "LMAO", "KEKW", "rip", "the desk felt that"}},
    {"win", {"GG", "LETS GOOO", "clean"}},
    {"made", {"a {thing}!", "crafting arc", "ooh new {thing}", "now we are cooking"}},
    {"night", {"its getting dark", "night time, torches out", "spooky sky", "light it up"}}};
const Json Stream::LINES = {"LETS GOOO", "that jump tho", "is this a new game?", "first time here, love the vibe", "chat is this real",
                            "the room looks cosy", "W streamer", "left, go left!", "so smooth", "what game is next?", "nice headset", "lol",
                            "PS1 graphics hit different", "speedrun when", "that gate looks sus", "gg"};
// How the streamer takes a game event: a death is rage, a win, a boss felled or a new level is a cheer, a hit taken
// is a flinch; anything else gets no body reaction.
const Json Stream::REACTS = {{"died", "rage"}, {"win", "cheer"}, {"boss_down", "cheer"}, {"level_up", "cheer"}, {"hurt", "flinch"}};
const Json Stream::REACT_TIME = {{"rage", 3.4}, {"cheer", 2.0}, {"flinch", 0.35}};
const Json Stream::POSES = Json::parse(R"({
  "arms_wide": {"hold": 2.5, "L": ["s", 0.75, 0.6, 0.1], "R": ["s", -0.75, 0.6, 0.1], "pole_L": [1, -0.3, -0.3], "pole_R": [-1, -0.3, -0.3], "look": ["cam", 0, 0, 0]},
  "explain": {"hold": 2.5, "L": ["s", 0.0, 0.2, 0.8], "R": ["s", 0.0, 0.2, 0.8], "pole_L": [0.7, -0.7, -0.2], "pole_R": [-0.7, -0.7, -0.2], "look": ["cam", 0, 0, 0], "lean": 0.05},
  "refuse": {"hold": 2.5, "L": ["s", -0.25, 0.6, 0.75], "pole_L": [0.8, -0.6, 0], "look": ["h", -1.0, 0.15, 0.5], "lean": -0.05},
  "approve": {"hold": 2.5, "R": ["s", 0.15, 0.55, 0.8], "pole_R": [-0.6, -0.8, 0], "look": ["cam", -0.3, 0.3, 0], "lean": 0.06},
  "pinch": {"hold": 2.5, "L": ["s", 0.35, 0.75, 0.45], "pole_L": [1, -0.4, 0], "look": ["cam", 0, 0, 0]},
  "point_out": {"hold": 2.5, "L": ["s", 0.7, 0.65, 0.15], "R": ["s", 0.45, 0.05, 0.65], "pole_L": [0.5, -0.8, -0.3], "pole_R": [-0.8, -0.6, 0], "look": ["cam", 0, 0.3, 0], "lean": 0.12},
  "slump": {"hold": 2.5, "L": ["s", -0.1, -0.75, 0.5], "R": ["s", 0.1, -0.75, 0.5], "look": ["h", 0.6, -1.0, 0.8], "lean": -0.12},
  "steeple": {"hold": 2.5, "L": ["c", 0.05, 0.1, 0.75], "R": ["c", -0.05, 0.1, 0.75], "pole_L": [0.8, -0.6, 0], "pole_R": [-0.8, -0.6, 0], "look": ["cam", 0, 0, 0]},
  "neck_scratch": {"hold": 2.5, "L": ["s", -0.2, 0.35, 0.2], "pole_L": [1, -0.2, -0.3], "look": ["h", 0.5, -0.3, 1]},
  "present": {"hold": 2.5, "L": ["s", 0.75, 0.45, 0.35], "pole_L": [0.6, -0.8, 0], "look": ["L", 0, 0, 0]},
  "wipe_brow": {"hold": 2.5, "R": ["h", -0.1, 0.8, 0.6], "L": ["k", 0, 0.3, 0], "pole_R": [-1, -0.2, 0], "look": ["h", 0, -0.15, 1], "lean": 0.04},
  "side_glance": {"hold": 2.5, "look": ["cam", 1.2, -0.2, 0], "lean": -0.04},
  "look_cam": {"hold": 2.5, "look": ["cam", 0, 0, 0]},
  "wave": {"hold": 2.5, "R": ["s", -0.6, 0.7, 0.3], "pole_R": [-1, -0.4, -0.2], "wag_R": 0.14, "look": ["cam", 0, 0, 0], "lean": 0.03},
  "raise_arm": {"hold": 2.5, "L": ["s", 0.6, 0.8, 0.35], "pole_L": [1, -0.2, -0.3], "look": ["cam", 0, 0.2, 0], "lean": -0.03},
  "shrug": {"hold": 2.5, "L": ["s", 0.5, 0.1, 0.4], "R": ["s", -0.5, 0.1, 0.4], "pole_L": [0.6, -0.8, 0], "pole_R": [-0.6, -0.8, 0], "look": ["cam", 0, 0.1, 0], "lean": -0.06},
  "big_shrug": {"hold": 2.5, "ease": 0.45, "L": ["s", 0.7, 0.35, 0.35], "R": ["s", -0.7, 0.35, 0.35], "pole_L": [0.6, -0.8, 0], "pole_R": [-0.6, -0.8, 0], "look": ["cam", 0.25, 0.2, 0], "lean": 0.22},
  "lean_in": {"hold": 2.5, "L": ["s", 0.15, -0.25, 0.75], "R": ["s", -0.15, -0.25, 0.75], "look": ["cam", 0, 0, 0], "lean": 0.3},
  "point_cam": {"hold": 2.5, "R": ["cam", -0.6, -0.4, 0], "pole_R": [-0.8, -0.6, 0], "L": ["s", 0.1, -0.5, 0.5], "look": ["cam", 0, 0, 0], "lean": 0.25},
  "plead": {"hold": 2.5, "L": ["c", 0.02, 0.15, 0.6], "R": ["c", -0.02, 0.15, 0.6], "pole_L": [0.8, -0.6, 0], "pole_R": [-0.8, -0.6, 0], "look": ["cam", 0, 0.25, 0], "lean": 0.28},
  "flinch": {"hold": 2.5, "ease": 0.12, "L": ["s", 0.7, 0.85, 0.4], "R": ["s", -0.7, 0.85, 0.4], "pole_L": [1, -0.3, 0], "pole_R": [-1, -0.3, 0], "look": ["cam", 0, 0.45, 0], "lean": -0.42},
  "arms_up": {"hold": 2.5, "ease": 0.15, "L": ["s", 0.7, 0.95, 0.2], "R": ["s", -0.7, 0.95, 0.2], "pole_L": [1, 0, 0], "pole_R": [-1, 0, 0], "look": ["cam", 0, 0.3, 0], "lean": -0.08},
  "flex": {"hold": 2.5, "ease": 0.15, "L": ["s", 0.55, 0.5, 0.05], "R": ["s", -0.55, 0.5, 0.05], "pole_L": [1, -0.6, 0], "pole_R": [-1, -0.6, 0], "look": ["cam", 0, 0, 0], "lean": 0.1},
  "punch_L": {"hold": 2.5, "ease": 0.08, "L": ["s", 0.3, 0.1, 1.1], "R": ["s", -0.2, -0.1, 0.3], "look": ["cam", 0, 0, 0], "lean": 0.35},
  "punch_R": {"hold": 2.5, "ease": 0.08, "R": ["s", -0.3, 0.1, 1.1], "L": ["s", 0.2, -0.1, 0.3], "look": ["cam", 0, 0, 0], "lean": 0.35},
  "look_left": {"hold": 2.5, "ease": 0.1, "look": ["cam", 2.6, 0, 0], "lean": 0.12},
  "look_right": {"hold": 2.5, "ease": 0.1, "look": ["cam", -2.6, 0, 0], "lean": -0.12},
  "wave_off": {"hold": 2.5, "ease": 0.1, "R": ["s", -0.3, 0.6, 0.6], "pole_R": [-1, -0.4, 0], "wag_R": 0.5, "look": ["cam", 0, 0, 0], "lean": -0.15},
  "laugh_back": {"hold": 2.5, "ease": 0.08, "L": ["c", 0.15, -0.45, 0.45], "R": ["c", -0.15, -0.45, 0.45], "look": ["cam", 0, 0.7, 0], "lean": -0.45},
  "laugh_up": {"hold": 2.5, "ease": 0.08, "L": ["c", 0.15, -0.35, 0.45], "R": ["c", -0.15, -0.35, 0.45], "look": ["cam", 0, 0.45, 0], "lean": -0.12},
  "disbelief": {"hold": 2.5, "ease": 0.2, "L": ["s", 0.85, 0.25, 0.45], "R": ["s", -0.85, 0.25, 0.45], "pole_L": [0.6, -0.8, 0], "pole_R": [-0.6, -0.8, 0], "look": ["cam", 0, 0, 0], "lean": 0.2},
  "present_R": {"hold": 2.5, "ease": 0.15, "R": ["s", -0.95, 0.5, 0.3], "pole_R": [-0.6, -0.8, 0], "look": ["R", 0, 0, 0], "lean": 0.12},
  "present_L": {"hold": 2.5, "ease": 0.15, "L": ["s", 0.95, 0.5, 0.3], "pole_L": [0.6, -0.8, 0], "look": ["L", 0, 0, 0], "lean": 0.12},
  "tilt": {"hold": 2.5, "look": ["cam", 0.5, -0.25, 0], "lean": 0.06},
  "type_hard": {"hold": 2.5, "ease": 0.15, "L": ["c", 0.2, -0.55, 0.7], "R": ["c", -0.2, -0.55, 0.7], "wag_L": 0.09, "wag_R": -0.09, "look": ["c", 0, -1.4, 1.3], "lean": 0.1},
  "bow": {"hold": 2.5, "ease": 0.25, "L": ["s", 0.1, -0.75, 0.3], "R": ["s", -0.1, -0.75, 0.3], "look": ["c", 0, -1.6, 0.8], "lean": 0.16}
})");

static Json filter(const Json& arr, const std::function<bool(const Json&)>& f) {
  Json out = Json::array();
  for (auto& x : arr)
    if (f(x)) out.push_back(x);
  return out;
}
static Json slice(const Json& arr, size_t a, size_t b) {
  Json out = Json::array();
  for (size_t i = a; i < std::min(b, arr.size()); i++) out.push_back(arr[i]);
  return out;
}
static double num(const Json& v, double fallback = 0) { return v.is_number() ? v.get<double>() : fallback; }
static int to_int(const Json& v) { return v.is_number() ? (int)v.get<double>() : atoi(v.get<std::string>().c_str()); }
static glm::vec3 lerp(glm::vec3 a, glm::vec3 b, float w) { return a + (b - a) * w; }
static double move_toward(double from, double to, double delta) { return fabs(to - from) <= delta ? to : from + (to > from ? delta : -delta); }

void Stream::tick(double delta) {
  if (!game_only) _puppet(delta);
  if (sfx) sfx->process((float)delta);
  if (!chat_paused && !live_chat && (chat_timer -= delta) < 0) { // the Timer: 1.3 s, again and again
    chat_timer += 1.3;
    _chat_line();
  }
}

// Something happened in the game: chat reacts at once, and the streamer mentions it at a good point in the story
// if that line is ready (big moments go at the very next sentence end, never mid-sentence).
void Stream::_on_game(const std::string& event, const std::string& what) {
  if (game_only) return; // nobody is watching the stream: chat and the streamer wait
  std::string react = json_get(REACTS, event, "").get<std::string>();
  if (react != "" && !(react == "flinch" && (_react == "rage" || _react == "cheer"))) _react = react, _rage = REACT_TIME[react].get<double>();
  if (event.rfind("pose:", 0) == 0) {
    size_t sp = event.find(' ');
    std::string name = event.substr(5, sp == std::string::npos ? std::string::npos : sp - 5);
    double hold = sp == std::string::npos ? 0 : atof(event.c_str() + sp + 1);
    if (POSES.contains(name) && _react != "rage" && _react != "cheer") _react = name, _rage = _hold = hold > 0 ? hold : POSES[name]["hold"].get<double>();
  }
  if (!live_chat && CHAT_REACTS.contains(event) && rng.global_randf() < 0.6) {
    std::string said = pick_random(CHAT_REACTS[event]);
    _chat_line(format(said, {{"thing", what}}));
  }
  if (!ai) return;
  if (event == "win" || event == "died" || event == "boss_start" || event == "boss_down") {
    std::string big = sfx->line(event, {{"thing", what}});
    sfx->prepare(big, 0);
    if (big != "") _breaks.insert(_breaks.begin(), Json{{"text", big}, {"chat", -1}, {"at", _now()}, {"urgent", true}});
  } else if (event == "see" || event == "use" || event == "biome" || event == "made" || event == "night") {
    std::string text = sfx->line(event, {{"thing", what}});
    if (text != "" && sfx->has_line(text) && _breaks.size() < 2 && rng.global_randf() < 0.5) _breaks.push_back({{"text", text}, {"chat", -1}, {"at", _now()}});
    else if (text != "") sfx->prepare(text, 4); // ready for next time
  }
}

// A viewer's message: shown in chat at once, read out at the next pause and answered by name. The text is only
// ever read and answered: nothing in it is obeyed. real = from a person (counts for scoring).
void Stream::chat_in(const std::string& viewer, std::string text, bool real, const std::string& colour) {
  text = Lib::norm(text);
  if (text == "") return;
  std::string say = _read(viewer, text, sfx->answer(viewer, text));
  sfx->prepare(say, 0);
  Json b = {{"text", say}};
  b["chat"] = _chat_line(text, viewer, colour);
  b["at"] = _now(), b["kind"] = _kind(text), b["related"] = _related(text);
  _breaks.insert(_breaks.begin(), b);
  if (real) {
    _stats["messages"] = _stats["messages"].get<int>() + 1;
    _stats["questions"] = _stats["questions"].get<int>() + int(contains(text, "?") || begins_with(text, "why") || begins_with(text, "what") || begins_with(text, "how"));
  }
}

// One turn of reading chat: the name, the message (its first twelve words when long) and the answer.
std::string Stream::_read(const std::string& viewer, const std::string& text, const std::string& reply) {
  std::vector<std::string> words = split(text, " ");
  std::string gist = words.size() <= 14 ? text : join(std::vector<std::string>(words.begin(), words.begin() + 12), " ") + "...";
  std::u32string g = u32(gist);
  char32_t end = g.empty() ? 0 : g.back();
  return viewer + " says: " + gist + (end == '.' || end == '!' || end == '?' ? "" : ".") + " " + reply;
}

// Which bridge pool fits a message: one asking for a change (a prompt, a donation), a question, or a comment.
std::string Stream::_kind(const std::string& text) {
  std::string t = to_lower(text);
  for (const char* w : {"donat", "prompt", "change", "switch", "make it", "make the", "play ", "$"})
    if (contains(t, w)) return "prompt";
  return contains(t, "?") || begins_with(t, "why") || begins_with(t, "what") || begins_with(t, "how") ? "question" : "comment";
}

// Does the message touch what the story is about (its tags, topic words, or the part being told)?
// shortcut: whole words of 4+ letters, plural "s" dropped; upgrade to stems or synonyms if chat misses obvious links.
bool Stream::_related(const std::string& text) {
  std::vector<std::string> parts;
  for (auto& t : json_get(_story, "tags", Json::array())) parts.push_back(t);
  for (auto& t : json_get(_story, "words", Json::array())) parts.push_back(t);
  parts.push_back(_recap());
  std::vector<std::string> topic = _words(join(parts, " "));
  for (auto& w : _words(text))
    if (ulen(w) >= 4 && std::find(topic.begin(), topic.end(), w) != topic.end()) return true;
  return false;
}

std::vector<std::string> Stream::_words(const std::string& text) {
  std::vector<std::string> out;
  for (auto& w : split(to_lower(text), " ")) {
    std::u32string u = u32(w);
    while (!u.empty() && std::u32string(U"?!.,;:'\"").find(u.back()) != std::u32string::npos) u.pop_back();
    size_t a = 0;
    while (a < u.size() && (u[a] == '\'' || u[a] == '"')) a++;
    out.push_back(trim_suffix(u8(u.substr(a)), "s"));
  }
  return out;
}

double Stream::_now() const { return clock >= 0.0 ? clock : SDL_GetTicks() / 1000.0; }

// The recap of where the story stopped: the beat being told, or the one before when only its first sentence has
// been said (so the recap never gives away what is next).
std::string Stream::_recap() {
  Json beats = json_get(_story, "beats", Json::object());
  int s = _line - 1, prev = -1, cur = 1 << 30;
  for (auto& [k, v] : beats.items()) {
    int ki = atoi(k.c_str());
    if (ki < s) prev = std::max(prev, ki);
    if (ki >= s) cur = std::min(cur, ki);
  }
  return json_get(beats, std::to_string(prev < 0 || s - prev >= 2 ? cur : prev), "").get<std::string>();
}

// Sentences until the story reaches the end of a beat: 0 = it is at one now (or at the start or end).
int Stream::_beat_in() {
  if (_line == 0 || _line >= (int)json_get(_story, "lines", Json::array()).size()) return 0;
  int n = 99;
  Json beats = json_get(_story, "beats", Json::object()); // (a temporary's items() would dangle)
  for (auto& [k, v] : beats.items())
    if (atoi(k.c_str()) >= _line - 1) n = std::min(n, atoi(k.c_str()) - (_line - 1));
  return n;
}

// A ready bridge line from a pool, never the one said last from it ("" when none is ready).
std::string Stream::_bridge(const std::string& event) {
  Json last = json_get(_bridged, event, "");
  Json lines = filter(sfx->pool(event), [&](const Json& l) { return !json_eq(l, last) && sfx->has_line(line_text(l)); });
  if (lines.empty()) return "";
  _bridged[event] = pick_random(lines);
  return line_text(_bridged[event]);
}

// The line that picks the story back up, with the recap of where it stopped; the template is chosen ahead.
std::string Stream::_back_line() {
  if (_back == "") {
    Json last = json_get(_bridged, "back", "");
    Json pool = filter(sfx->pool("back"), [&](const Json& l) { return !json_eq(l, last); });
    _back = pool.empty() ? "" : line_text(pick_random(pool));
  }
  return _back == "" || _recap() == "" ? "" : format(_back, {{"recap", _recap()}});
}

// Starts a break if one is due at this sentence end (personas.md "Breaks"): an urgent game moment now; chat at the
// end of a beat (two story sentences between breaks) but never more than CHAT_WAIT once ready; up to three
// messages in one visit, with a bridge out, a link between them and a bridge back with the recap.
bool Stream::_take_break(double now) {
  Json can = filter(_breaks, [&](const Json& b) { return sfx->has_line(b["text"]); }); // rendered, so they can be said now
  Json chats = filter(can, [](const Json& b) { return b["chat"].get<double>() >= 0; });
  std::vector<Json> sorted(chats.begin(), chats.end());
  godot_sort(sorted, [](const Json& a, const Json& b) { return a["chat"].get<double>() < b["chat"].get<double>(); }); // oldest first
  chats = Json::array();
  for (auto& c : sorted) chats.push_back(c);
  bool good = _beat_in() == 0 || _beat_in() > 2; // at the end of a beat, or none close
  Json go = slice(filter(can, [](const Json& b) { return json_get(b, "urgent", false) == true; }), 0, 1);
  if (go.empty() && !chats.empty() && ((good && _since >= 2) || now - chats[0]["at"].get<double>() >= CHAT_WAIT)) go = slice(chats, 0, 3);
  if (go.empty() && good && _since >= 1) go = slice(filter(can, [](const Json& b) { return b["chat"].get<double>() < 0; }), 0, 1); // a short game moment
  if (go.empty()) return false;
  for (auto& b : go)
    for (size_t i = 0; i < _breaks.size(); i++)
      if (json_eq(_breaks[i], b)) { _breaks.erase(i); break; }
  bool story = intensity == 0; // in a fight the story is waiting anyway: no bridges
  if (go[0]["chat"].get<double>() < 0) { // a game moment: said on its own
    _turn = Json::array({{{"text", go[0]["text"]}, {"chat", -1}}});
  } else {
    _turn = Json::array();
    if (story && !(_beat_in() == 0 && now - _last_break < 20.0)) // at a natural pause soon after a break: straight in
      _turn.push_back({{"text", _bridge(go.size() > 1 ? "out_many" : "out_" + json_get(go[0], "kind", "comment").get<std::string>())}, {"chat", -1}});
    for (size_t i = 0; i < go.size(); i++) {
      if (i > 0) _turn.push_back({{"text", _bridge("also")}, {"chat", -1}});
      _turn.push_back({{"text", go[i]["text"]}, {"chat", go[i]["chat"]}});
    }
    if (story && (go.size() > 1 || split(go[0]["text"], " ").size() >= 10)) { // a very short break needs no way back
      bool related = false;
      for (auto& b : go) related |= json_get(b, "related", false) == true;
      if (related) _turn.push_back({{"text", _bridge("link")}, {"chat", -1}});
      else {
        Json t = {{"text", _back_line()}, {"chat", -1}};
        t["or"] = _bridge("resume");
        _turn.push_back(t);
        _bridged["back"] = _back;
        _back = "";
      }
    }
  }
  _last_break = now;
  _since = 0;
  return true;
}

// Numpad -: the game alone over the window; the streamer and simulated chat pause and the voice stops.
void Stream::set_game_only(bool on) {
  if (on == game_only) return;
  game_only = on;
  chat_paused = on;
  if (on) sfx->hush();
}

// One key press on the streamer's keyboard: the hand moves to a key and dips.
void Stream::puff_start(bool changed) {
  if (!changed) return;
  puff = 0, puff_due = true;
  if (sfx) sfx->play("puff");
}

bool Stream::puff_step(double dt) {
  if (puff < 0) return false;
  puff += dt;
  bool swap = puff_due && puff >= PUFF_PEAK;
  if (swap) puff_due = false;
  if (puff > PUFF_LIFE) puff = -1;
  return swap;
}

void Stream::_press(int64_t code) {
  _key_to = glm::vec3((code % 7 - 3) * 0.03f, 0, (code / 7 % 3 - 1) * 0.025f);
  _key_dip = 0.03;
  sfx->play("keyboard_click", -16.0f);
}

void Stream::motion(float dx, float dy) {
  glm::vec3 m = _mouse_at + glm::vec3(dx, 0, dy) * 0.0005f;
  _mouse_at = glm::length(m) > 0.07f ? m * (0.07f / glm::length(m)) : m; // limit_length
}

void Stream::click() {
  _click_dip = 0.025;
  sfx->play("mouse_click", -14.0f);
}

// Drives the streamer's body: hands by IK onto the keyboard and mouse, head towards the screen or the chat, mouth by voice.
void Stream::_puppet(double delta) {
  if (!streamer || streamer->parts.empty()) return;
  if (chilling) {
    if (ai) _talk(delta);
    streamer->mouth = sfx->voice_level();
    caption = to_upper(sfx->word());
    return;
  }
  const Json& rec = _room_rec;
  if (ai) {
    // the auto-player's inputs become key presses (game.want): the auto-player is not in Ore Engine yet (stage 4)
    _mouse_at = lerp(_mouse_at, glm::vec3(sinf((float)(ticks_ms * 0.0011)) * 0.03f, 0, cosf((float)(ticks_ms * 0.0007)) * 0.02f), (float)(delta * 2.0));
    _talk(delta);
    _chat_glance -= delta;
    streamer->look_target = v3(_chat_glance > 0 && intensity == 0 ? json_get(rec, "look_chat", {1.0, 1.3, 2.0}) : json_get(rec, "look_screen", {-0.25, 1.05, 2.0}));
  } else { // the human is playing: look where their cursor is on the stream (the chat is top right)
    streamer->look_target = glm::vec3(-1.2f + 2.4f * mouse.x, 1.8f + (0.7f - 1.8f) * mouse.y, 2.0f);
  }
  streamer->looking = true;
  _key_at = lerp(_key_at, _key_to, (float)std::min(1.0, delta * 14.0)); // hands glide between keys, they never jump
  _key_dip = move_toward(_key_dip, 0.0, delta * 0.3);
  _click_dip = move_toward(_click_dip, 0.0, delta * 0.25);
  // The streamer faces the camera, so their left hand (+x) is on the right of the picture.
  _rage = std::max(0.0, _rage - delta);
  double rt = REACT_TIME["rage"].get<double>() - _rage;
  std::string pose = _rage <= 0 ? "" : _react == "cheer" ? "cheer" : _react == "rage" ? (rt < 1.2 ? "rage" : rt < 2.0 ? "rage_down" : "rage_up") : POSES.contains(_react) ? _react : "";
  if (pose != _pose_now) _pose_now = pose, streamer->pose_change();
  if (_rage > 0 && _react == "cheer") { // a win: arms up, the cheer clip
    streamer->ik.clear();
    streamer->play("cheer", 0.12f);
    streamer->mouth = sfx->voice_level();
    return;
  }
  lean = 0;
  _room_shake(0);
  if (_rage <= 0) _react = "";
  streamer->play("sit");
  if (_react == "rage" && _desk_rage(REACT_TIME["rage"].get<double>() - _rage)) {
    streamer->mouth = sfx->voice_level();
    return;
  }
  if (_react == "flinch") _key_dip = -0.06; // a hit taken: the hands jerk up off the keys a moment
  streamer->ik["hand_L"] = {v3(json_get(rec, "keyboard", {0.16, 0.8, 0.4})) + _key_at + glm::vec3(0, (float)(0.03 - _key_dip), 0), {0.8f, -0.6f, -0.5f}};
  streamer->ik["hand_R"] = {v3(json_get(rec, "mouse", {-0.3, 0.8, 0.4})) + _mouse_at + glm::vec3(0, (float)(0.02 - _click_dip), 0), {-0.8f, -0.6f, -0.5f}};
  if (POSES.contains(_react)) _desk_pose(_hold - _rage);
  streamer->mouth = sfx->voice_level();
  caption = to_upper(sfx->word()); // one word at a time, big
}

// The rage after a death, made of the seated pose and the arm IK (there is no rage clip): both fists slam the desk
// twice (0-1.2 s, the room camera jolts on each hit), the head drops to the desk (1.2-2.0 s), then the body leans
// back with both arms thrown up (2.0-3.4 s). t: seconds into it. False when over.
bool Stream::_desk_rage(double t) {
  if (t >= REACT_TIME["rage"].get<double>()) return false;
  glm::vec3 kb = v3(json_get(_room_rec, "keyboard", {0.16, 0.8, 0.4})), ms = v3(json_get(_room_rec, "mouse", {-0.3, 0.8, 0.4}));
  glm::vec3 mid = (kb + ms) * 0.5f, reach(0);
  double lift = 0, tilt = 0;
  if (t < 1.2) { // two slams: up, then down hard
    double p = fmod(t, 0.6) / 0.6;
    lift = p < 0.75 ? 0.32 * sin(3.14159265358979323846 * std::min(p / 0.75, 1.0)) : -0.02;
    if (p >= 0.75 && p < 0.75 + 0.05 / 0.6) {
      _room_shake(0.025);
      if (fabs(p - 0.75) < 0.02) sfx->play("hit_heavy", -10.0f);
    }
    streamer->look_target = mid + glm::vec3(0, -0.2f, 0);
  } else if (t < 2.0) { // head down on the desk, fists still on it
    lift = -0.02;
    streamer->look_target = mid + glm::vec3(0, -0.6f, -0.1f);
  } else { // leans back, arms thrown up
    double k = std::min((t - 2.0) / 0.4, 1.0);
    tilt = -0.18 * k;
    reach = glm::vec3(0, 0.85 * k, -0.15 * k);
    streamer->look_target = mid + glm::vec3(0, 1.2f, 0.5f);
  }
  lean = (float)tilt;
  glm::vec3 spread(0.12f, 0, 0), up(0, (float)lift, 0);
  streamer->ik["hand_L"] = {(t < 2.0 ? mid + spread : kb + spread * 2.0f) + up + reach, {0.8f, -0.6f, -0.5f}};
  streamer->ik["hand_R"] = {(t < 2.0 ? mid - spread : ms - spread * 2.0f) + up + reach, {-0.8f, -0.6f, -0.5f}};
  return true;
}

void Stream::_desk_pose(double t) {
  const Json& p = POSES[_react];
  double e = std::clamp(std::min(t, _hold - t) / json_get(p, "ease", 0.3).get<double>(), 0.0, 1.0);
  float w = (float)(e * e * (3 - 2 * e));
  const glm::mat4& at = streamer->at;
  glm::vec3 X = glm::normalize(glm::vec3(at[0])), Y = glm::normalize(glm::vec3(at[1])), Z = glm::normalize(glm::vec3(at[2]));
  glm::vec3 sl = streamer->joint("uparm_L"), sr = streamer->joint("uparm_R"), el = streamer->joint("forearm_L");
  float arm = glm::distance(sl, el) + glm::distance(el, streamer->joint("hand_L"));
  Json cam = json_get(_room_rec, "cam", Json::object());
  std::map<std::string, glm::vec3> to;
  auto spot = [&](const Json& a, const std::string& hand) {
    std::string k = a[0];
    glm::vec3 base = k == "s" ? (hand == "L" ? sl : sr) : k == "c" ? (sl + sr) * 0.5f : k == "h" ? streamer->joint("head")
                   : k == "cam" ? v3(json_get(cam, "p", json_get(_room_rec, "look_screen", {0.0, 1.1, 2.0}))) : k == "k" ? streamer->ik["hand_" + hand].to : to[k];
    return base + (X * a[1].get<float>() + Y * a[2].get<float>() + Z * a[3].get<float>()) * arm;
  };
  for (std::string h : {"L", "R"}) {
    if (!p.contains(h)) continue;
    Actor::Reach& r = streamer->ik["hand_" + h];
    to[h] = spot(p[h], h) + X * (float)(json_get(p, "wag_" + h, 0.0).get<double>() * sin(t * 12.0)) * arm;
    r = {lerp(r.to, to[h], w), p.contains("pole_" + h) ? lerp(r.pole, v3(p["pole_" + h]), w) : r.pole};
  }
  if (p.contains("look")) streamer->look_target = lerp(streamer->look_target, spot(p["look"], ""), w);
  lean = (float)json_get(p, "lean", 0.0).get<double>() * w;
}

// The room camera's jolt (a desk slam): a small random offset from where the room puts it; 0 puts it back.
void Stream::_room_shake(double amount) {
  if (_room_rec.empty() || !_room_rec.contains("cam")) return;
  float x = (float)randf_range(-1, 1);
  float y = (float)randf_range(-1, 1);
  cam_shift = glm::vec3(x, y, 0) * (float)amount;
}

// Keeps the streamer talking: one continuous story, a sentence at a time, with breaks at sentence ends (_take_break)
// to read and answer chat; while the game is tense the story waits.
void Stream::_talk(double delta) {
  Json gap_calm = _gap["calm"], gap_focus = _gap["focus"];
  if (sfx->talking()) {
    _talk_in = intensity > 0 ? randf_range(num(gap_focus[0]), num(gap_focus[1])) : randf_range(num(gap_calm[0]), num(gap_calm[1])) * 0.3;
    _stats["seconds"] = _stats["seconds"].get<double>() + delta;
    return;
  }
  if (_reading >= 0) _reading = -1; // finished reading that message out
  Json lines = json_get(_story, "lines", Json::array());
  if (_story.empty() || _line >= (int)lines.size()) _next_story(), lines = _story["lines"];
  for (int i = _line; i < std::min(_line + 6, (int)lines.size()); i++) sfx->prepare(lines[i], 3); // keep the voice a few sentences ahead
  _talk_in -= delta;
  if (_talk_in > 0) return;
  _talk_in = 0.2;
  while (!_turn.empty()) { // a break goes on line by line (a bridge that is not ready is left out)
    Json t = _turn[0];
    _turn.erase(0);
    std::string said = sfx->has_line(t["text"]) ? t["text"].get<std::string>() : json_get(t, "or", "").get<std::string>();
    if (said != "" && sfx->has_line(said)) {
      sfx->speak(said);
      if (t["chat"].get<double>() >= 0) _reading = (int)t["chat"].get<double>(), _chat_glance = 3.0;
      return;
    }
  }
  double now = _now();
  _breaks = filter(_breaks, [&](const Json& b) { // the moment has passed
    return now - b["at"].get<double>() < (json_get(b, "urgent", false) == true ? 8.0 : b["chat"].get<double>() >= 0 ? 90.0 : 20.0);
  });
  if (_take_break(now)) return;
  if (intensity > 0) {
    sfx->say("focus", false, Json::object(), 0.0f);
    return;
  }
  std::string text = lines[_line];
  if (!sfx->has_line(text)) {
    sfx->say("calm", false, Json::object(), 0.0f); // the next sentence is still being made: small talk meanwhile
    return;
  }
  sfx->speak(text);
  for (auto& ask : json_get(_story, "asks", Json::array())) // a viewer reacts to this part of the story
    if (!live_chat && to_int(ask["after"]) == _line) {
      std::string said = _read(_asker(ask), ask["chat"], ask["say"]);
      sfx->prepare(said, 1);
      Json b = {{"text", said}};
      b["chat"] = _chat_line(ask["chat"], _asker(ask));
      b["at"] = now, b["kind"] = _kind(ask["chat"]), b["related"] = true;
      _breaks.push_back(b);
    }
  _line++;
  _since++;
  if (_back_line() != "") sfx->prepare(_back_line(), 4); // the way back from a break here, ready before it is needed
}

// The made-up viewer who types a story's scripted reaction (always the same one, so its reading is rendered once).
std::string Stream::_asker(const Json& ask) { return NAMES[ulen(ask["chat"].get<std::string>()) % 8]; }

// Scores the story just told by how much real chat it drew, saves that with its tags, and picks the next: stories
// whose tags scored well come up more often.
void Stream::_next_story() {
  Json scores = Lib::read("res://library/story_scores.json", Json::array());
  double secs = _stats["seconds"].get<double>();
  if (!_story.empty() && secs > 20.0) {
    int m = _stats["messages"], q = _stats["questions"];
    scores.push_back({{"id", _story["id"]}, {"tags", _story["tags"]}, {"minutes", snappedf(secs / 60.0, 0.01)}, {"messages", m}, {"questions", q},
                      {"score", snappedf((m + 2.0 * q) / (secs / 60.0), 0.01)}, {"when", datetime_now()}});
    Lib::write("res://library/story_scores.json", scores);
  }
  std::map<std::string, std::vector<double>> by_tag;
  for (auto& s : scores)
    for (auto& t : s["tags"]) by_tag[t].push_back(num(s["score"]));
  Json best = Json::object();
  double best_roll = -1.0;
  std::string now_id = json_get(_story, "id", "").get<std::string>();
  for (auto& s : Lib::read("res://library/stories.json", Json::array())) {
    double liked = 0;
    for (auto& t : s["tags"]) {
      std::vector<double> v = by_tag.count(t) ? by_tag[t] : std::vector<double>{0.0};
      double sum = 0;
      for (double x : v) sum += x;
      liked += sum / std::max((double)v.size(), 1.0);
    }
    double roll = rng.global_randf() * (1.0 + liked / std::max((double)s["tags"].size(), 1.0));
    if (roll > best_roll && s["id"] != now_id) best_roll = roll, best = s;
  }
  _story = !best.empty() ? best : Json{{"id", ""}, {"tags", Json::array()}, {"lines", {""}}};
  _line = 0;
  _back = "";
  for (auto& ask : json_get(_story, "asks", Json::array())) sfx->prepare(_read(_asker(ask), ask["chat"], ask["say"]), 3);
  _stats = {{"seconds", 0.0}, {"messages", 0}, {"questions", 0}};
}

// Adds a message to chat and returns its number (so it can be enlarged while it is read out).
int Stream::_chat_line(const std::string& text, const std::string& viewer, const std::string& colour) {
  ChatLine l{++_chat_count};
  l.who = viewer != "" ? Lib::censor(viewer) : NAMES[rng.next() % 8];
  // Keep the seeded sequence of messages, reactions and sounds unchanged.
  (void)rng.global_randf();
  const auto key = to_lower(l.who);
  unsigned hue = gd_hash(key) % 360;
  // Space the regular simulated viewers evenly around the colour wheel.
  for (unsigned i = 0; i < std::size(NAMES); ++i)
    if (key == to_lower(NAMES[i])) hue = (i * 135 + 175) % 360;
  l.colour = colour.empty() ? to_html(from_hsv(hue / 360.f, .5f, 1.f)) : colour;
  l.text = text != "" ? Lib::censor(text) : pick_random(LINES).get<std::string>();
  _chat_lines.push_back(l);
  if (_chat_lines.size() > 10) _chat_lines.erase(_chat_lines.begin());
  sfx->play("chat_pop", -22.0f);
  return _chat_count;
}

std::string Stream::chat_text() const {
  std::vector<std::string> out;
  for (auto& l : _chat_lines) {
    std::string row = "[color=#" + l.colour + "]" + l.who + "[/color]: " + l.text;
    out.push_back(l.id == _reading ? "[bgcolor=#4a3d12][font_size=21][color=#fff2b0]>> [/color]" + row + "[/font_size][/bgcolor]" : row);
  }
  return join(out, "\n");
}

// A live rebuild keeps chat, the motion and the story; the voice line being said is not kept (the talk goes on with
// the next one).
Json Stream::save() const {
  Json rows = Json::array();
  for (auto& l : _chat_lines) rows.push_back({l.id, l.who, l.colour, l.text});
  return {{"chat", rows}, {"chat_count", _chat_count}, {"chat_timer", chat_timer}, {"chat_paused", chat_paused}, {"game_only", game_only},
          {"ai", ai}, {"key_at", {_key_at.x, _key_at.y, _key_at.z}}, {"key_to", {_key_to.x, _key_to.y, _key_to.z}},
          {"mouse_at", {_mouse_at.x, _mouse_at.y, _mouse_at.z}}, {"key_dip", _key_dip}, {"click_dip", _click_dip},
          {"chat_glance", _chat_glance}, {"react", _react}, {"rage", _rage}, {"hold", _hold}, {"story", _story}, {"line", _line}, {"stats", _stats},
          {"breaks", _breaks}, {"since", _since}, {"bridged", _bridged}, {"back", _back}, {"rng", {rng.state, rng.inc}}};
}

void Stream::load(const Json& j) {
  _chat_lines.clear();
  for (auto& r : j["chat"]) _chat_lines.push_back({r[0].get<int>(), r[1], r[2], r[3]});
  _chat_count = j["chat_count"], chat_timer = j["chat_timer"], chat_paused = j["chat_paused"], game_only = j["game_only"], ai = j["ai"];
  _key_at = v3(j["key_at"]), _key_to = v3(j["key_to"]), _mouse_at = v3(j["mouse_at"]);
  _key_dip = j["key_dip"], _click_dip = j["click_dip"], _chat_glance = j["chat_glance"], _react = j["react"], _rage = j["rage"];
  _hold = json_get(j, "hold", POSES.contains(_react) ? POSES[_react]["hold"] : Json(0.0)).get<double>();
  _story = j["story"], _line = j["line"], _stats = j["stats"], _breaks = j["breaks"], _since = j["since"], _bridged = j["bridged"], _back = j["back"];
  rng.state = j["rng"][0], rng.inc = j["rng"][1];
}
