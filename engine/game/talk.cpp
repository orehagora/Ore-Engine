// Base dialogue_and_choices (talk.h says what a record turns on). Behaviour here, every line, name and number in the
// record. Drawn with the ui base's pieces (Ui::text_box, Ui::menu, Ui::panel); flags are Progress's store; items and
// money the pack base's; effects are ui actions, so every base's verbs work in a conversation.
// shortcut: not in the block sandbox (it moves its own body and keys; its villagers trade by the use button there);
// upgrade with a hook in Sandbox::tick and a flag store there.
#include "talk.h"
#include "achievements.h"
#include "triggers.h"
#include <future>
#include "game.h"
#include "gd.h"
#include "hud.h"
#include "library.h"
#include "log.h"
#include "pack.h"
#include "progress.h"
#include "ui_kit.h"
#include <SDL3/SDL_scancode.h>
#include <stb_image.h>
#include <algorithm>
#include <map>
using nlohmann::json;

static const glm::vec4 GOLD(1, 0.914f, 0.627f, 1);
static json jv(glm::vec3 v) { return {v.x, v.y, v.z}; }
static json all(const json& j) { return j.is_array() ? j : j.is_string() ? json::array({j}) : json::array(); }
static std::vector<std::string> words(const json& a) { return a.is_string() ? split(a.get<std::string>(), " ") : std::vector<std::string>{}; }

// The game's events, heard by this base. Installed once per Game: the state object outlives levels without "talk",
// so another base's ear wrapped round this one never stacks a dead one per level.

static const TalkState::Person* person(const TalkState& s, const std::string& id) {
  for (auto& p : s.people)
    if (p.id == id) return &p;
  return nullptr;
}
static std::string name_of(const TalkState& s, const std::string& who) { const TalkState::Person* p = person(s, who); return p ? p->name : who; }
static bool within(const Game& g, glm::vec3 at, float r) {
  glm::vec3 d = at - g.player.position;
  return glm::length(glm::vec2(d.x, d.z)) < r && fabsf(d.y) < 2.5f;
}
static const TalkState::Person* in_reach(const Game& g) { // the nearest person within their reach
  const TalkState& s = *g.talk;
  const TalkState::Person* best = nullptr;
  float bd = 1e9f;
  for (auto& p : s.people)
    if (float d = glm::distance(p.at, g.player.position); !p.start.empty() && within(g, p.at, p.reach) && d < bd) best = &p, bd = d;
  return best;
}

// ---------- the graph ----------
bool Talk::cond(const Game& g, const json& c) {
  if (!c.is_object()) return true;
  for (auto& f : all(c.value("flag", json())))
    if (!Progress::flag(g, f.get<std::string>())) return false;
  for (auto& f : all(c.value("not", json())))
    if (Progress::flag(g, f.get<std::string>())) return false;
  return Ui::can(g, c.value("need", json::object()));
}

static bool serves_act(const json& effects, const std::string& aim) { // an effect list that counts towards the achievement aimed at
  for (auto& a : all(effects)) {
    std::vector<std::string> w = words(a);
    if (w.size() < 2) continue;
    if ((w[0] == "give" && (aim == "/ev/got/" + w[1] || (w[1] == "money" && aim == "/money"))) || (w[0] == "flag" && aim == "/ev/flag/" + w[1]) ||
        (w[0] == "add" && aim == "/vars/" + w[1]) || (w[0] == "event" && (aim == "/ev/" + w[1] || (w.size() > 2 && aim == "/ev/" + w[1] + "/" + w[2]))))
      return true;
  }
  return false;
}
static bool serves_choice(const json& c, const std::string& aim) { return aim == "/ev/chose/" + c.value("id", c.value("text", "")) || serves_act(c.value("do", json()), aim); }

// Steps from line `id` to something that serves `aim` (0: nothing does, within 64 lines; conditions further on are not weighed)
static int serves(const TalkState& s, const std::string& id, const std::string& aim) {
  if (aim.empty()) return 0;
  std::vector<std::pair<std::string, int>> todo{{id, 1}};
  std::set<std::string> seen;
  for (size_t i = 0; i < todo.size() && i < 64; i++) {
    auto [at, d] = todo[i];
    if (at.empty() || !s.lines.contains(at) || !seen.insert(at).second) continue;
    const json& L = s.lines[at];
    if (aim == "/ev/said/" + at || serves_act(L.value("do", json()), aim)) return d;
    for (auto& c : L.value("choices", json::array())) {
      if (serves_choice(c, aim)) return d + 1;
      todo.push_back({c.value("go", ""), d + 1});
    }
    todo.push_back({L.value("else", ""), d}), todo.push_back({L.value("next", ""), d + 1});
  }
  return 0;
}

// Authored nodes own progression. An optional question can only supply display and speech text.
static std::future<std::string> answer;
static std::weak_ptr<int> answering;

static std::string speaker(const TalkState& s) {
  return s.lines.at(s.line).value("who", s.who);
}

static const json* profile(const TalkState& s) {
  const auto people = s.spec.find("people");
  if (people == s.spec.end()) return nullptr;
  const auto actor = people->find(speaker(s));
  if (actor == people->end()) return nullptr;
  const auto brief = actor->find("behaviour");
  return brief != actor->end() && brief->is_object() ? &*brief : nullptr;
}

static bool can_chat(const Game& g) {
  return !g.ai && !g.pause_on && g.state == "play" && Talk::open(g)
      && !(g.trig && std::any_of(g.trig->runs.begin(), g.trig->runs.end(),
            [](const json& run) { return !run.value("scene", "").empty(); }))
      && !g.talk->lines.at(g.talk->line).value("cutscene", false)
      && profile(*g.talk);
}

static void finish_reply(TalkState& s, std::string text) {
  if (text.empty()) text = s.lines.at(s.line).value("text", "");
  s.reply = text;
  s.recent.push_back({{"player", s.draft}, {"speaker", text}});
  if (s.recent.size() > 3) s.recent.erase(s.recent.begin());
  s.pending.reset();
  if (Talk::voice) Talk::voice(text);
}

bool Talk::chat_key(Game& g, int key) {
  if (!can_chat(g)) return false;
  TalkState& s = *g.talk;
  if (s.pending && key == SDL_SCANCODE_ESCAPE) {
    s.pending.reset();
    return true;
  }
  if (!s.composing) {
    if (key != SDL_SCANCODE_TAB) return false;
    if (!s.pending) s.composing = true, s.reply.clear(), s.draft.clear();
    return true;
  }
  if (key == SDL_SCANCODE_BACKSPACE && !s.draft.empty()) {
    size_t at = s.draft.size() - 1;
    while (at && (static_cast<unsigned char>(s.draft[at]) & 0xc0) == 0x80) --at;
    s.draft.erase(at);
  }
  if (key == SDL_SCANCODE_ESCAPE) s.composing = false;
  if ((key == SDL_SCANCODE_RETURN || key == SDL_SCANCODE_KP_ENTER) && !s.draft.empty()) {
    s.composing = false;
    if (answer.valid() && answer.wait_for(std::chrono::seconds(0)) != std::future_status::ready) {
      finish_reply(s, "");
      return true;
    }
    const auto& line = s.lines.at(s.line);
    json context = {{"world", s.spec.value("world", g.rec.value("title", ""))},
                    {"speaker", name_of(s, speaker(s))}, {"profile", *profile(s)},
                    {"current_cue", line.value("text", "")}, {"scene", line.value("scene", "")},
                    {"recent", s.recent}, {"player", s.draft}};
    s.pending = std::make_shared<int>(0);
    answering = s.pending;
    answer = std::async(std::launch::async, [request = ask, context = std::move(context)] {
      return request ? request(context) : std::string{};
    });
  }
  return true;
}

void Talk::chat_text(Game& g, const std::string& text) {
  if (can_chat(g) && g.talk->composing && g.talk->draft.size() + text.size() <= 120)
    g.talk->draft += text;
}

static void reset_question(TalkState& s) {
  s.pending.reset();
  s.composing = false;
  s.draft.clear();
  s.reply.clear();
}

static void end(Game& g) {
  TalkState& s = *g.talk;
  reset_question(s);
  if (Talk::voice) Talk::voice("");
  std::string who = s.who;
  s.line = "", s.choices.clear(), s.who = "", s.aim_t = -1.5f; // the auto-player does not start again at once (achievements tick once a second)
  if (!g.ai && g.fp && g.mouse && !Ui::wants_mouse(g)) g.mouse(true);
  if (g.sfx) g.sfx("ui_back");
  g.happened("talk_end", who);
}

static void enter(Game& g, std::string id) {
  TalkState& s = *g.talk;
  for (int hop = 0; hop < 16; hop++) {
    if (id.empty()) return end(g);
    if (!s.lines.contains(id) || !s.lines[id].is_object()) return log_line("talk: no line '%s'", id.c_str()), end(g);
    const json& L = s.lines[id];
    if (!L.contains("if") || Talk::cond(g, L["if"])) break;
    id = L.value("else", "");
    if (hop == 15) return end(g);
  }
  const json L = s.lines[id]; // a copy: its effects may start another line
  if (s.line.empty() || speaker(s) != L.value("who", s.who)) s.recent = json::array();
  reset_question(s);
  s.line = id, s.shown = 0, s.bot_t = 0, s.sel = 0, s.choices.clear();
  std::string who = name_of(s, L.value("who", ""));
  if (!who.empty() && (s.speakers.empty() || s.speakers.back() != L.value("who", ""))) {
    s.speakers.push_back(L.value("who", ""));
    if (s.speakers.size() > 2) s.speakers.erase(s.speakers.begin());
  }
  if (L.contains("voice_sound") && g.sfx) {
    if (Talk::voice) Talk::voice("");
    g.sfx(L.at("voice_sound").get<std::string>());
  } else if (Talk::voice && (!who.empty() || !s.who.empty())) Talk::voice(L.value("text", ""));
  s.log.push_back((who.empty() ? "" : who + ": ") + L.value("text", ""));
  while ((int)s.log.size() > std::max(1, s.spec.value("log", 6))) s.log.erase(s.log.begin());
  json ch = L.value("choices", json::array());
  for (int i = 0; i < (int)ch.size(); i++)
    if (Talk::cond(g, ch[i].value("if", json()))) s.choices.push_back(i);
  g.happened("said", id);
  Ui::act(g, L.value("do", json()));
}

void Talk::start(Game& g, const std::string& line, const std::string& who) {
  if (!g.talk || !g.talk->on || line.empty()) return;
  TalkState& s = *g.talk;
  if (s.line.empty() && !g.ai && g.fp && g.mouse) g.mouse(false); // the pointer free for the choices
  s.recent = json::array();
  s.who = who, s.speakers.clear();
  if (!who.empty()) s.talked.insert(who), g.happened("talked", who), g.happened("talk", who); // "talk": what quests and triggers hear (quest.h)
  if (g.sfx) g.sfx("ui_select");
  enter(g, line);
}

static void advance(Game& g, int i) { // the line read: a choice taken (i), or the next line
  TalkState& s = *g.talk;
  if (s.line.empty()) return;
  const json L = s.lines[s.line];
  std::string go = L.value("next", "");
  if (!s.choices.empty()) {
    if (i < 0 || i >= (int)s.choices.size()) return;
    const json c = L["choices"][s.choices[i]];
    std::string id = c.value("id", c.value("text", ""));
    s.picked.insert(s.line + "/" + id), s.log.push_back("> " + c.value("text", ""));
    if (g.sfx) g.sfx("ui_select");
    g.happened("chose", id), g.happened("choice", id); // "choice": a quest's branch hears it (quest.h)
    Ui::act(g, c.value("do", json()));
    go = c.value("go", "");
  }
  if (s.line.empty()) return; // an effect ended it
  go.empty() ? end(g) : enter(g, go);
}

static void bark(Game& g, const std::string& who, std::string text) {
  TalkState& s = *g.talk;
  if (text.empty())
    if (const TalkState::Person* p = person(s, who)) text = p->bark;
  if (text.empty()) return;
  if (Talk::voice) Talk::voice(text);
  std::string name = name_of(s, who);
  s.bark = (name.empty() ? "" : name + ": ") + text, s.bark_t = s.spec.value("bark_for", 2.5f);
  s.log.push_back(s.bark);
  while ((int)s.log.size() > std::max(1, s.spec.value("log", 6))) s.log.erase(s.log.begin());
  g.happened("bark", who);
}

// The auto-player's choice: one that serves the achievement aimed at (fewest steps), else one not taken yet, else the first.
static int bot_pick(Game& g, std::string& why) {
  TalkState& s = *g.talk;
  const json& L = s.lines[s.line];
  std::string aim = Ach::aim(g);
  int best = -1, steps = 1 << 20;
  for (int i = 0; i < (int)s.choices.size(); i++) {
    const json& c = L["choices"][s.choices[i]];
    int d = serves_choice(c, aim) ? 1 : serves(s, c.value("go", ""), aim);
    if (d > 0 && d < steps) best = i, steps = d;
  }
  std::string how = " (it leads to the goal)";
  if (best < 0)
    for (int i = 0; i < (int)s.choices.size() && best < 0; i++)
      if (const json& c = L["choices"][s.choices[i]]; !s.picked.count(s.line + "/" + c.value("id", c.value("text", "")))) best = i, how = " (not asked yet)";
  for (int i = 0; i < (int)s.choices.size() && best < 0; i++) // everything asked: the way out, so a talk never goes round for ever
    if (L["choices"][s.choices[i]].value("go", "").empty()) best = i, how = " (to leave)";
  if (best < 0) best = 0, how = "";
  why = "choose '" + L["choices"][s.choices[best]].value("text", "") + "'" + how;
  return best;
}

// ---------- the hooks ----------
json Talk::fill(json rec) {
  if (!rec.is_object() || !rec.contains("talk") || !rec["talk"].is_object() || rec.value("genre", "") == "Block sandbox") return rec;
  json& t = rec["talk"];
  glm::vec3 base = t.value("relative", false) ? v3(rec.value("start", json{0, 0, 0})) : glm::vec3(0);
  if (!rec.contains("saves")) rec["saves"] = {{"rule", "point"}}; // flags are kept over a respawn and in a slot; "point" with no save points writes no file
  if (rec.value("ui", json::object()).value("screen", false) && rec.value("items", json::array()).empty()) // screen mode's unseen body stands on
    rec["items"] = json::array({{{"p", jv(v3(rec.value("start", json{0, 0, 0})) - glm::vec3(0, 0.35f, 0))}, {"s", {4, 0.5, 4}}, {"c", "#000000"}}}); // a floor, so no fall in the loading screen respawns it (Progress's fade waits for a walking step)
  if (t.contains("people") && t["people"].is_object())
    for (auto& [id, p] : t["people"].items()) {
      if (!p.is_object() || !p.contains("at")) continue;
      p["at"] = jv(v3(p["at"]) + base);
      if (p.contains("glb")) {
        if (!rec.contains("items") || !rec["items"].is_array()) rec["items"] = json::array();
        rec["items"].push_back({{"glb", p["glb"]}, {"p", p["at"]}, {"yaw", p.value("yaw", 0.0)}});
      }
    }
  t.erase("relative");
  return rec;
}

static const bool registered = [] {
  Ui::verb("flag", [](Game& g, const std::vector<std::string>& w) {
    if (w.size() < 2) return;
    Progress::set_flag(g, w[1]), g.happened("flag", w[1]);
  }, [](const Game&, const std::vector<std::string>& w, const std::string& aim) { return w.size() > 1 && aim == "/ev/flag/" + w[1] ? 3 : 0; });
  Ui::verb("unflag", [](Game& g, const std::vector<std::string>& w) { if (w.size() > 1) g.set_flag(w[1], false); });
  Ui::verb("take", [](Game& g, const std::vector<std::string>& w) { if (g.pack && w.size() > 1) g.pack->take(w[1], w.size() > 2 ? atoi(w[2].c_str()) : 1); });
  Ui::verb("event", [](Game& g, const std::vector<std::string>& w) {
    std::string what;
    for (size_t i = 2; i < w.size(); i++) what += (i > 2 ? " " : "") + w[i];
    if (w.size() > 1) g.happened(w[1], what);
  }, [](const Game&, const std::vector<std::string>& w, const std::string& aim) { return w.size() > 1 && (aim == "/ev/" + w[1] || (w.size() > 2 && aim == "/ev/" + w[1] + "/" + w[2])) ? 3 : 0; });
  Ui::verb("talk", [](Game& g, const std::vector<std::string>& w) { if (w.size() > 1) Talk::start(g, w[1]); },
           [](const Game& g, const std::vector<std::string>& w, const std::string& aim) { return g.talk && w.size() > 1 && serves(*g.talk, w[1], aim) ? 3 : 0; });
  Ui::on_restart([](Game& g) { // PLAY AGAIN: the conversations from the start
    if (!g.talk) return;
    TalkState& s = *g.talk;
    s.line = s.who = s.target = "", s.choices.clear(), s.talked.clear(), s.picked.clear(), s.nearby.clear(), s.skip.clear(), s.log.clear(), s.tries.clear(), s.started = false;
  });
  return true;
}();

void Talk::setup(Game& g) {
  (void)registered;
  bool want = !g.box && g.rec.is_object() && g.rec.contains("talk") && g.rec["talk"].is_object();
  if (!want) {
    if (g.talk) *g.talk = TalkState{};
    return;
  }
  if (!g.talk) g.talk = std::make_shared<TalkState>();
  else *g.talk = TalkState{};
  g.happened.add("talk", [p = std::weak_ptr<TalkState>(g.talk)](const std::string& e, const std::string& w) { // what the game says, for barks and lines started by events
    if (auto s = p.lock(); s && s->on && s->heard.size() < 64) s->heard.push_back({e, w});
  });
  TalkState& s = *g.talk;
  s.on = true, s.spec = g.rec["talk"], s.lines = s.spec.value("lines", json::object());
  const char* palette[] = {"#c08040", "#4f86c0", "#8a5ab0", "#4a9a5a", "#c05050"};
  int i = 0;
  json people = s.spec.value("people", json::object()); // kept: a range-for over a temporary's items() dangles
  for (auto& [id, p] : people.items()) {
    if (!p.is_object()) continue;
    s.people.push_back({id, p.value("name", to_upper(id)), p.value("start", ""), p.value("bark", ""), p.contains("at") ? v3(p["at"]) : glm::vec3(INF),
                        p.value("reach", 2.2f), p.value("bark_reach", 5.0f), glm::vec4(hex_colour(p.value("colour", palette[i++ % 5])), 1),
                        p.value("side", "left") == "right", p.value("bot", true)});
  }
  if (g.has_gen) // an endless world: people (and their models) stand on its ground
    for (auto& p : s.people) {
      if (p.at.x >= INF) continue;
      float dy = (float)g.gen.height(p.at.x, p.at.z) - p.at.y;
      for (auto& it : g.level.items)
        if (glm::length(glm::vec2(it.at[3].x - p.at.x, it.at[3].z - p.at.z)) < 0.01f) it.at[3].y += dy;
      for (auto& b : g.level.solids)
        if (glm::length(glm::vec2(b.centre.x - p.at.x, b.centre.z - p.at.z)) < 0.01f) b.centre.y += dy;
      p.at.y += dy;
    }
  if (std::string f = s.spec.value("bg_image", ""); !f.empty()) { // read here, behind the loading screen
    int c = 0;
    if (uint8_t* d = stbi_load(Lib::path_of(f).c_str(), &s.bg_w, &s.bg_h, &c, 4)) s.bg.assign(d, d + s.bg_w * s.bg_h * 4), stbi_image_free(d);
    else log_line("talk: no picture '%s'", f.c_str());
  }
}

bool Talk::open(const Game& g) { return g.talk && g.talk->on && !g.talk->line.empty(); }
bool Talk::wants_mouse(const Game& g) { return g.talk && g.talk->on && g.state == "play" && (open(g) || in_reach(g)); }

bool Talk::tick(Game& g, float dt) {
  if (!g.talk || !g.talk->on) return false;
  TalkState& s = *g.talk;
  s.t += dt, s.bark_t -= dt;
  auto heard = std::move(s.heard);
  s.heard.clear();
  for (auto& [e, w] : heard) // an event starts a conversation or a bark ("on"), e.g. a trigger's
    for (auto& o : s.spec.value("on", json::array()))
      if (o.value("event", "") == e && (!o.contains("what") || o["what"] == w)) {
        if (o.contains("start") && s.line.empty()) start(g, o["start"].get<std::string>(), o.value("who", ""));
        if (o.contains("bark")) bark(g, o["bark"].get<std::string>(), o.value("text", ""));
      }
  bool vn = s.spec.value("vn", false);
  if (vn && !s.started) s.started = true, start(g, s.spec.value("start", ""));
  if ((s.composing || s.pending) && !can_chat(g)) reset_question(s);
  if (s.pending && answering.lock() == s.pending && answer.valid() &&
      answer.wait_for(std::chrono::seconds(0)) == std::future_status::ready)
    finish_reply(s, answer.get());
  if (!g.ai && (s.composing || s.pending)) return true;
  const uint8_t* k = !g.ai && !g.typing ? g.keys : nullptr;
  const TalkState::Person* near_one = s.line.empty() ? in_reach(g) : nullptr;
  bool mine = g.use_mine("talk", !s.line.empty() ? 0.0f : near_one ? glm::distance(near_one->at, g.player.position) : 1e30f); // the use key: the nearest thing that answers it (a vehicle too)
  bool now[5] = {k && (k[SDL_SCANCODE_W] || k[SDL_SCANCODE_UP]), k && (k[SDL_SCANCODE_S] || k[SDL_SCANCODE_DOWN]), k && mine && g.held("use"), k && g.held("log")};
  bool edge[5];
  for (int i = 0; i < 5; i++) edge[i] = now[i] && !s.held[i], s.held[i] = now[i];
  if (s.line.empty()) {
    if (vn) return false;
    for (auto& p : s.people) { // barks by walking near
      if (p.bark.empty() || p.at.x >= INF) continue;
      if (within(g, p.at, p.bark_reach) && s.nearby.insert(p.id).second) bark(g, p.id, "");
      else if (!within(g, p.at, p.bark_reach + 1)) s.nearby.erase(p.id);
    }
    // the auto-player's errand: someone whose talk serves the achievement aimed at, else someone not talked to yet
    std::string aim = Ach::aim(g), best;
    glm::vec3 at(INF);
    for (int pass = 0; pass < 2 && best.empty(); pass++)
      for (auto& p : s.people) {
        bool ok = pass == 0 ? !aim.empty() && (aim == "/ev/talked/" + p.id || serves(s, p.start, aim)) : !s.talked.count(p.id);
        if (ok && p.bot && !p.start.empty() && p.at.x < INF && !s.skip.count(p.id) && glm::distance(p.at, g.player.position) < glm::distance(at, g.player.position)) best = p.id, at = p.at;
      }
    if (best != s.target) s.target = best, s.aim_t = std::min(s.aim_t, 0.0f);
    s.target_at = at;
    if (!best.empty() && g.ai && (s.aim_t += dt) > 30.0f) s.skip.insert(best), s.target = ""; // cannot be reached: left alone
    const TalkState::Person* here = in_reach(g);
    if (here && g.ai && here->id == s.target && s.aim_t >= 0) {
      if (s.talked.count(here->id) && ++s.tries[here->id] >= 3) s.skip.insert(here->id); // talked again and again for nothing: the last time
      start(g, here->start, here->id);
    } else if (here && edge[2]) start(g, here->start, here->id);
    return open(g);
  }
  const json& L = s.lines[s.line];
  float n = (float)L.value("text", "").size(), speed = s.spec.value("speed", 40.0f);
  s.shown = speed <= 0 ? n : std::min(n, s.shown + dt * speed);
  bool done = s.shown >= n;
  int c = (int)s.choices.size();
  if (edge[3]) s.show_log = !s.show_log;
  if (done && c) {
    if (edge[0]) s.sel = std::max(0, s.sel - 1), g.sfx("ui_move");
    if (edge[1]) s.sel = std::min(c - 1, s.sel + 1), g.sfx("ui_move");
    for (int i = 0; k && i < std::min(c, 5); i++)
      if (g.press("reply", i)) return advance(g, i), true; // a number picks at once (the key table's 1-5; more: the arrows)
  }
  if (!g.ai && (g.accept || edge[2])) {
    if (!done) s.shown = n; // skip: the whole line at once
    else advance(g, s.sel);
  }
  if (g.ai && open(g)) {
    if (!done) s.why = "read " + (name_of(s, L.value("who", "")).empty() ? std::string("the line") : name_of(s, L.value("who", "")) + "'s line");
    else if ((s.bot_t += dt) >= s.spec.value("bot_read", 0.5f)) {
      int i = c ? bot_pick(g, s.why) : 0;
      if (!c) s.why = "go on";
      advance(g, i);
    }
  }
  return true;
}

// ---------- drawing (hud_draw, after the ui base's layer) ----------
struct Box { float x, y, w, h, cx, cy, cw; };
static Box layout(const TalkState& s, int w, int h) {
  Box b{6, h - 58.0f, w - 12.0f, 52, 0, 0, 0};
  const json& L = s.lines[s.line];
  for (int i : s.choices) b.cw = std::max(b.cw, hud_text_w(8, L["choices"][i].value("text", "")) + 8);
  b.cw = std::min(b.cw, b.w - 8), b.cx = b.x + b.w - b.cw - 4, b.cy = b.y - 14 - s.choices.size() * 12.0f;
  if (s.spec.value("vn", false)) b.cx = floorf((w - b.cw) / 2), b.cy = 30; // between the portraits
  return b;
}
static std::vector<Ui::MenuItem> items(const TalkState& s) {
  std::vector<Ui::MenuItem> out;
  for (int i : s.choices) out.push_back({s.lines[s.line]["choices"][i].value("text", "")});
  return out;
}

// The normal text box wraps words. Split an overwide typed word on UTF-8 boundaries first.
static std::string fit_words(const std::string& text, float width) {
  std::string result, word;
  for (size_t at = 0; at < text.size();) {
    size_t next = at + 1;
    while (next < text.size() && (static_cast<unsigned char>(text[next]) & 0xc0) == 0x80) ++next;
    auto ch = text.substr(at, next - at);
    if (ch == " " || ch == "\n") word.clear();
    else {
      if (!word.empty() && hud_text_w(8, word + ch) > width) {
        result += '\n';
        word.clear();
      }
      word += ch;
    }
    result += ch;
    at = next;
  }
  return result;
}

static void portrait(UiCanvas& cv, const TalkState::Person* p, const std::string& name, bool right, bool lit) { // a placeholder: a coloured figure and the initial
  float pw = 60, ph = 84, x = right ? cv.w - pw - 10 : 10, y = cv.h - 62 - ph;
  glm::vec4 c = p ? p->colour : glm::vec4(0.6f, 0.6f, 0.6f, 1);
  Ui::panel(cv, x, y, pw, ph);
  Ui::fill(cv, x + 8, y + 40, pw - 16, ph - 41, c);
  Ui::fill(cv, x + 18, y + 8, pw - 36, 30, glm::mix(c, glm::vec4(1), 0.45f));
  Ui::text(cv, x + 18, y + 18, name.substr(0, 1), glm::vec4(0, 0, 0, 1), 8, 1, pw - 36);
  if (!lit) Ui::fill(cv, x, y, pw, ph, glm::vec4(0, 0, 0, 0.55f));
}

void Talk::draw(const Game& g, uint8_t* px, int w, int h, glm::vec2 pointer) {
  if (!g.talk || !g.talk->on || g.state != "play") return;
  const TalkState& s = *g.talk;
  UiCanvas cv{g, px, w, h, pointer};
  bool vn = s.spec.value("vn", false);
  bool captions = s.spec.value("captions", g.rec.value("dialogue_captions", true));
  if (captions && s.bark_t > 0) { // a bark: a small box at the top
    float bw = std::min(hud_text_w(8, s.bark) + 8, w - 16.0f), bh = (hud_text_w(8, s.bark) + 8 > bw ? 2 : 1) * (hud_text_h(8) + 2.0f) + 6; // one or two wrapped lines
    Ui::text_box(cv, floorf((w - bw) / 2), 8, bw, bh, s.bark);
  }
  if (s.line.empty()) {
    if (const TalkState::Person* p = vn || g.ai ? nullptr : in_reach(g)) {
      std::string t = g.key_name("use") + ": TALK TO " + p->name;
      Ui::text(cv, 0, h - 22.0f, t, GOLD, 8, 1, (float)w);
    }
    return;
  }
  const json& L = s.lines[s.line];
  std::string who = L.value("who", ""), name = name_of(s, who);
  if (vn) { // the full-screen scene: the background, the last two speakers (the one talking lit)
    if (s.bg_w > 0)
      for (int y = 0; y < h; y += s.bg_h)
        for (int x = 0; x < w; x += s.bg_w) hud_put_rgba(px, w, h, s.bg.data(), s.bg_w, s.bg_h, (float)x, (float)y, 1);
    else Ui::fill(cv, 0, 0, (float)w, (float)h, glm::vec4(hex_colour(s.spec.value("bg", "#1c2030")), 1));
    for (auto& sp : s.speakers) {
      const TalkState::Person* p = person(s, sp);
      portrait(cv, p, name_of(s, sp), p ? p->right : &sp != &s.speakers.front(), sp == who);
    }
  }
  Box b = layout(s, w, h);
  std::string text = L.value("text", "");
  if (s.composing || s.pending) {
    Ui::text_box(cv, b.x, b.y, b.w, b.h, s.pending ? "Waiting for reply   Esc: cancel"
      : "Enter: ask   Esc: cancel\n" + fit_words(s.draft, b.w - 8));
    return;
  }
  if (can_chat(g)) Ui::text(cv, b.x + b.w - hud_text_w(8, "Tab: ask") - 4, b.y - 10, "Tab: ask", GOLD);
  if (captions) Ui::text_box(cv, b.x, b.y, b.w, b.h, s.reply.empty() ? text.substr(0, (size_t)s.shown) : fit_words(s.reply, b.w - 8));
  if (!name.empty()) {
    const TalkState::Person* p = person(s, who);
    Ui::panel(cv, b.x + 4, b.y - 11, hud_text_w(8, name) + 8, 12);
    Ui::text(cv, b.x + 8, b.y - 9, name, p ? glm::mix(p->colour, glm::vec4(1), 0.5f) : GOLD);
  }
  bool done = s.shown >= text.size();
  if (done && !s.choices.empty()) Ui::menu(&cv, b.cx, b.cy, b.cw, 11, items(s), 1, s.sel, pointer);
  else if (done && fmodf(s.t, 0.8f) < 0.5f) Ui::text(cv, b.x + b.w - 10, b.y + b.h - 11, ">", GOLD);
  if (captions && s.show_log && !s.log.empty()) {
    float lh = (float)hud_text_h(8) + 2;
    Ui::panel(cv, 6, 4, w - 12.0f, 6 + lh * s.log.size());
    for (size_t i = 0; i < s.log.size(); i++) Ui::text(cv, 10, 7 + lh * i, s.log[i].size() > 44 ? s.log[i].substr(0, 42) + ".." : s.log[i]);
  }
}

bool Talk::click(Game& g, glm::vec2 at, int w, int h, int button) {
  if (!g.talk || !g.talk->on || button != 1 || g.state != "play" || g.pause_on) return false;
  TalkState& s = *g.talk;
  if (s.line.empty()) {
    const TalkState::Person* p = s.spec.value("vn", false) ? nullptr : in_reach(g);
    if (p) start(g, p->start, p->id);
    return p != nullptr;
  }
  if (s.composing || s.pending) return true;
  float n = (float)s.lines[s.line].value("text", "").size();
  if (s.shown < n) return s.shown = n, true;
  if (s.choices.empty()) return advance(g, 0), true;
  Box b = layout(s, w, h);
  if (int i = Ui::menu(nullptr, b.cx, b.cy, b.cw, 11, items(s), 1, s.sel, at); i >= 0) advance(g, i);
  return true; // an open conversation takes every click
}

// ---------- the auto-player ----------
glm::vec3 Talk::aim(Game& g, glm::vec3 goal) { return g.talk && g.talk->on && !g.talk->target.empty() ? g.talk->target_at : goal; }

std::string Talk::plan(const Game& g) {
  if (!open(g)) return "";
  const TalkState& s = *g.talk;
  std::string with = name_of(s, s.who.empty() ? s.lines[s.line].value("who", "") : s.who);
  std::string goal = !g.ach_goal.empty() ? g.ach_goal : "Goal: talk" + (with.empty() ? std::string() : " with " + with);
  return goal + ". Plan: " + (s.why.empty() ? std::string("read the line") : s.why) + ".";
}

std::string Talk::how(const Game& g) {
  if (!g.talk || !g.talk->on || g.talk->target.empty() || open(g)) return "";
  const TalkState& s = *g.talk;
  glm::vec3 d = s.target_at - g.player.position;
  return "walk to " + name_of(s, s.target) + " " + std::to_string((int)glm::length(glm::vec2(d.x, d.z))) + " m away and talk with them";
}

json Talk::dump(const Game& g) {
  const TalkState& s = *g.talk;
  return {{"line", s.line}, {"who", s.who}, {"shown", s.shown}, {"sel", s.sel}, {"talked", s.talked}, {"picked", s.picked}, {"log", s.log}, {"started", s.started}, {"speakers", s.speakers}};
}

void Talk::undump(Game& g, const json& j) {
  if (!g.talk || !g.talk->on || !j.is_object()) return;
  TalkState& s = *g.talk;
  reset_question(s);
  s.recent = json::array();
  s.talked = j.value("talked", json::array()).get<std::set<std::string>>(), s.picked = j.value("picked", json::array()).get<std::set<std::string>>();
  s.log = j.value("log", json::array()).get<std::vector<std::string>>(), s.speakers = j.value("speakers", json::array()).get<std::vector<std::string>>();
  s.started = j.value("started", false), s.who = j.value("who", "");
  std::string line = j.value("line", "");
  if (line.empty() || !s.lines.contains(line)) return;
  s.line = line, s.shown = j.value("shown", 0.0f), s.sel = j.value("sel", 0), s.choices.clear();
  json ch = s.lines[line].value("choices", json::array());
  for (int i = 0; i < (int)ch.size(); i++)
    if (cond(g, ch[i].value("if", json()))) s.choices.push_back(i); // its effects already ran
}
