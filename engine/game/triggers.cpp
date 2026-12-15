// Base triggers_cutscenes_qte (triggers.h says what a record turns on). Behaviour here, numbers and names in the record.
#include "triggers.h"
#include "combat.h"
#include "game.h"
#include "library.h"
#include "log.h"
#include "progress.h"
#include "clock.h"
#include "abilities.h"
#include "quest.h"
#include "cams.h"
#include <SDL3/SDL_keyboard.h>
#include <algorithm>
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>
using nlohmann::json;

static json jv(glm::vec3 v) { return {v.x, v.y, v.z}; }
static bool none(glm::vec3 v) { return v.x >= INF; }
static std::string rid(const json& r, size_t i) { return r.value("id", "rule " + std::to_string(i + 1)); }
static json list(const json& j) { return j.is_array() ? j : j.is_null() ? json::array() : json::array({j}); }


// ---------- the flags: the Game's one store (game.h; Progress saves it when the record has "saves") ----------
bool Trig::flag(const Game& g, const std::string& f) { return g.flag(f); }
void Trig::set_flag(Game& g, const std::string& f) { g.set_flag(f); }

// ---------- placed things by id ----------
void Trig::apply(Game& g, TrigState::Thing& t, bool remap) {
  if (t.item >= 0 && t.item < (int)g.level.items.size()) g.level.items[t.item].at[3] = glm::vec4(t.at, 1), g.level.items[t.item].visible = t.shown;
  if (t.solid >= 0 && t.solid < (int)g.level.solids.size()) g.level.solids[t.solid].centre = t.shown ? t.solid_home + t.at - t.origin : glm::vec3(1e6f, -1e4f, 1e6f);
  if (remap) g._grid_at = glm::vec3(INF); // the auto-player's map is made again
}

// what a checkpoint keeps (Progress::part) and a live rebuild starts from
static json kept(const TrigState& s) {
  json things = json::object();
  for (auto& [id, t] : s.things) things[id] = {jv(t.at), t.shown};
  json saved = {{"fired", s.fired}, {"counters", s.counters}, {"set_at", s.set_at}, {"things", things}, {"t", s.t}};
  if (s.ambient != s.base_ambient) saved["ambient"] = jv(s.ambient);
  return saved;
}
static void put(Game& g, const json& j) {
  if (!g.trig || !j.is_object()) return;
  TrigState& s = *g.trig;
  s.fired = j.value("fired", json::array()).get<std::set<std::string>>();
  s.counters = j.value("counters", json::object()), s.set_at = j.value("set_at", json::object()), s.t = j.value("t", s.t);
  s.runs = json::array(), s.qte = s.cam = nullptr, s.moves.clear(), s.fade = s.fade_to = 0, s.on.clear();
  s.caption_line.clear();
  s.caption_duration = 0;
  g.level.env.ambient = s.ambient = j.contains("ambient") ? v3(j["ambient"]) : s.base_ambient;
  for (auto& [id, t] : s.things)
    if (j.contains("things") && j["things"].contains(id)) t.at = v3(j["things"][id][0]), t.shown = j["things"][id][1], Trig::apply(g, t, true);
}
static bool part = Progress::part("triggers", [](Game& g) { return g.trig ? kept(*g.trig) : json(); }, [](Game& g, const json& j, bool) { put(g, j); });

void Trig::setup(Game& g) {
  g.trig = nullptr;
  // shortcut: off in the block sandbox (it moves its own body and eyes, so no lock or look there); upgrade with a hook in Sandbox::tick
  json rules = g.rec.value("triggers", json::array());
  Cams::rules(g, rules); // fixed_and_bank_cameras: its camera zones are rules of this one table
  bool has = rules.is_array() && (g.rec.contains("triggers") || !rules.empty());
  if (g.box || (!has && !(g.rec.contains("quests") && g.rec["quests"].is_array()))) return; // quests (quest.h) are built on this table
  auto s = std::make_shared<TrigState>();
  g.trig = s;
  s->base_ambient = s->ambient = g.level.env.ambient;
  s->rules = has ? rules : json::array(), s->scenes = g.rec.value("scenes", json::object()), s->react = g.rec.value("bot_react", 0.35f);
  for (const json& it : g.rec.value("items", json::array())) {
    if (!it.is_object() || !it.contains("id") || !it["id"].is_string() || !it.contains("p")) continue;
    TrigState::Thing t;
    t.origin = t.at = v3(it["p"]), t.hidden0 = it.value("hidden", false);
    for (size_t i = 0; i < g.level.items.size(); i++)
      if (glm::distance(glm::vec3(g.level.items[i].at[3]), t.origin) < 0.01f) t.item = (int)i;
    for (size_t k = 0; k < g.level.solids.size(); k++) { // a model's solid stands on its spot (world.cpp); a code-built box has none to move
      const Solid& b = g.level.solids[k];
      if (t.item >= 0 && glm::length(glm::vec2(b.centre.x - t.origin.x, b.centre.z - t.origin.z)) < 0.01f && fabsf(b.centre.y - b.size.y * 0.5f - t.origin.y) < 0.05f) t.solid = (int)k, t.solid_home = b.centre;
    }
    if (t.item < 0) log_line("triggers: item '%s' is not a placed model (only .glb items move, show and hide)", it["id"].get<std::string>().c_str());
    s->things[it["id"].get<std::string>()] = t;
  }
  g.happened.add("triggers", [w = std::weak_ptr<TrigState>(s)](const std::string& e, const std::string& what) { // the game's events, heard by this base
    if (auto p = w.lock()) p->hearing.push_back({e, what});
  });
}

void Trig::start(Game& g) {
  if (!g.trig) return;
  TrigState& s = *g.trig;
  if (!g.prog) g.flags.clear(); // played again: without "saves" the flags start over (as this base's own did)
  s.fired.clear(), s.on.clear(), s.skip.clear(), s.moves.clear(), s.heard.clear(), s.hearing.clear();
  s.caption_line.clear();
  s.caption_duration = 0;
  s.counters = json::object(), s.set_at = json::object(), s.runs = json::array(), s.qte = s.cam = nullptr;
  s.held.assign(s.rules.size(), 0), s.t = s.fade = s.fade_to = s.aim_t = 0, s.target = "";
  g.level.env.ambient = s.ambient = s.base_ambient;
  for (auto& [id, t] : s.things) t.at = t.origin, t.shown = !t.hidden0, apply(g, t, true);
}

// ---------- conditions ----------
static bool holds(Game& g, TrigState& s, const json& c, size_t i, float dt) {
  glm::vec3 me = g.player.position;
  if (c.contains("enter")) {
    glm::vec3 at = v3(c["enter"]);
    if (!c.contains("size")) return glm::length(glm::vec2(at.x - me.x, at.z - me.z)) < c.value("r", 2.0f) && fabsf(at.y - me.y) < 2.5f;
    glm::vec3 h = v3(c["size"]) * 0.5f, d = glm::abs(me - at);
    return d.x <= h.x && d.z <= h.z && me.y >= at.y - h.y - 0.1f && me.y <= at.y + h.y;
  }
  if (c.contains("look")) {
    glm::vec3 d = v3(c["look"]) - (me + glm::vec3(0, Game::EYE, 0)), fwd;
    if (g.fp) fwd = {-sinf(g.yaw) * cosf(g.pitch), sinf(g.pitch), -cosf(g.yaw) * cosf(g.pitch)};
    else fwd = {sinf(g.body_yaw), 0, cosf(g.body_yaw)}, d.y = 0; // third person: where the body faces
    bool on = glm::length(d) <= c.value("range", 12.0f) && glm::length(d) > 0.01f &&
              glm::degrees(acosf(std::clamp(glm::dot(glm::normalize(d), fwd), -1.0f, 1.0f))) <= c.value("within", 15.0f);
    s.held[i] = on ? s.held[i] + dt : 0;
    return on && s.held[i] >= c.value("hold", 0.3f);
  }
  if (c.contains("timer")) {
    std::string since = c.value("since", "");
    if (!since.empty() && !s.set_at.contains(since)) return false;
    return s.t - (since.empty() ? 0.0f : s.set_at[since].get<float>()) >= c["timer"].get<float>();
  }
  if (c.contains("flag")) return Trig::flag(g, c["flag"]);
  if (c.contains("not")) return !Trig::flag(g, c["not"]);
  if (c.contains("counter")) return s.counters.value(c["counter"].get<std::string>(), 0.0) >= c.value("at_least", 1.0);
  if (c.contains("event")) {
    std::string e = c["event"], w = c.value("what", "");
    return std::any_of(s.heard.begin(), s.heard.end(), [&](auto& h) { return h.first == e && (w.empty() || h.second == w); });
  }
  return false;
}

// ---------- actions ----------
static void begin(TrigState& s, const json& steps, const std::string& scene, bool lock, bool skip) {
  s.runs.push_back({{"id", s.next++}, {"steps", list(steps)}, {"pc", 0}, {"wait", 0.0}, {"scene", scene}, {"lock", lock}, {"skip", skip}, {"cam", false}, {"blocked", false}});
}

static void scene(Game& g, TrigState& s, const std::string& name) {
  if (!s.scenes.contains(name)) return log_line("triggers: no scene '%s'", name.c_str());
  const json& sc = s.scenes[name];
  begin(s, sc.is_array() ? sc : sc.value("steps", json::array()), name, sc.is_array() || sc.value("lock", true), sc.is_array() || sc.value("skip", true));
  g.happened("scene", name);
}

void Trig::act(Game& g, TrigState& s, size_t k, const json& a) {
  auto thing = [&](const json& id) -> TrigState::Thing* {
    auto it = id.is_string() ? s.things.find(id) : s.things.end();
    if (it == s.things.end()) return log_line("triggers: no item with id %s", id.dump().c_str()), nullptr;
    return &it->second;
  };
  glm::vec3 me = g.player.position;
  if (a.contains("weather")) { // the clock base's weather, held for "hours" game hours (nothing without the record's "clock")
    Clock::set_weather(g, a["weather"].get<std::string>(), a.value("hours", 6.0));
  } else if (a.contains("set")) {
    std::string f = a["set"];
    Trig::set_flag(g, f), s.set_at[f] = s.t, g.happened("flag", f);
  } else if (a.contains("add")) {
    std::string n = a["add"];
    s.counters[n] = s.counters.value(n, 0.0) + a.value("n", 1.0), g.happened("counter", n);
  } else if (a.contains("say")) {
    g.hud = a["say"].get<std::string>();
    g.hud_t = a.value("for", 2.0f);
    if (a.value("subtitle", g.rec.value("dialogue_captions", false) && g.hud.find(": ") != std::string::npos)) {
      s.caption_line = g.hud;
      s.caption_duration = g.hud_t;
    } else s.caption_line.clear();
  } else if (a.contains("sound")) g.sfx(a["sound"].get<std::string>());
  else if (a.contains("move")) {
    if (TrigState::Thing* t = thing(a["move"])) {
      glm::vec3 to = a.contains("to") ? v3(a["to"]) : t->at + v3(a.value("by", json{0, 0, 0}));
      float over = a.value("over", 1.0f);
      if (s.fast || over <= 0) t->at = to, apply(g, *t, true);
      else std::erase_if(s.moves, [&](auto& m) { return m.id == a["move"].get<std::string>(); }), s.moves.push_back({a["move"].get<std::string>(), t->at, to, 0, over});
    }
  } else if (a.contains("show") || a.contains("hide")) {
    if (TrigState::Thing* t = thing(a.contains("show") ? a["show"] : a["hide"])) t->shown = a.contains("show"), apply(g, *t, true);
  } else if (a.contains("spawn")) {
    std::string what = a["spawn"];
    if (g.arena && g.arena->mobs.kinds.count(what)) { // in its own look when it names a "model" (Arena::place)
      json p = a;
      p["kind"] = what, p["at"] = a.contains("at") ? a["at"] : json{me.x - sinf(g.yaw) * 4.0f, me.y, me.z - cosf(g.yaw) * 4.0f};
      g.arena->place(p);
    }
    else if (TrigState::Thing* t = thing(what)) t->shown = true, apply(g, *t, true);
  } else if (a.contains("camera")) {
    const json& c = a["camera"];
    if (c == "off") s.cam = nullptr;
    else if (!s.fast && c.is_object()) {
      glm::vec3 base = c.value("rel", false) ? me : glm::vec3(0), from = base + v3(c["from"]), look = base + v3(c.value("look", json{0, 0, 0}));
      s.cam = {{"from", jv(from)}, {"to", jv(c.contains("to") ? base + v3(c["to"]) : from)}, {"look", jv(look)}, {"look_to", jv(c.contains("look_to") ? base + v3(c["look_to"]) : look)},
               {"t", 0.0}, {"over", std::max(0.001f, c.value("over", 2.0f))}};
      s.runs[k]["cam"] = true;
    }
  } else if (a.contains("fade")) {
    float over = a.value("over", 0.5f);
    s.fade_to = a["fade"] == "out" ? 1.0f : 0.0f, s.fade_speed = over > 0 ? 1 / over : 1e9f;
    if (s.fast) s.fade = s.fade_to;
  } else if (a.contains("ambient") && a["ambient"].is_string()) {
    g.level.env.ambient = s.ambient = srgb_to_linear(hex_colour(a["ambient"].get<std::string>())) * .7f;
  } else if (a.contains("wait")) {
    if (!s.fast) s.runs[k]["wait"] = a["wait"].get<float>();
  } else if (a.contains("scene")) scene(g, s, a["scene"].get<std::string>());
  else if (a.contains("qte")) {
    if (s.qte.is_object()) { // one prompt at a time: this list tries again next step
      s.runs[k]["pc"] = s.runs[k]["pc"].get<int>() - 1, s.runs[k]["wait"] = 1e-4;
      return;
    }
    json q = a["qte"];
    std::string key = q.value("key", "e");
    int code = (int)SDL_GetScancodeFromName(key.c_str());
    if (code <= 0 || code >= SDL_SCANCODE_COUNT) log_line("triggers: no key called '%s' for a timed prompt", key.c_str());
    std::string prompt = q.value("prompt", "PRESS " + to_upper(key));
    float window = q.value("window", 1.5f);
    s.qte = {{"run", s.runs[k]["id"]}, {"key", key}, {"code", code}, {"prompt", prompt}, {"need", std::max(1, q.value("presses", 1))}, {"got", 0}, {"window", window}, {"t", 0.0},
             {"pass", q.value("pass", json::array())}, {"fail", q.value("fail", json::array())}, {"down", g.keys && code > 0 && code < SDL_SCANCODE_COUNT && g.keys[code]}};
    s.runs[k]["blocked"] = true, g.hud = prompt, g.hud_t = window, g.sfx("ui");
  } else if (a.contains("level")) {
    const Json& lib = Lib::read_ref(Lib::PROMPTS, Json::object());
    std::string key = a["level"];
    if (lib.contains("game") && lib["game"].contains(key) && lib["game"][key].is_object()) g._want = json::parse(lib["game"][key].dump()); // loaded at the next step, straight into play
    else log_line("triggers: no game '%s' in the library for a level change", key.c_str());
  } else if (a.contains("quest")) Quest::begin(g, a["quest"].get<std::string>()); // quest.h: a rule or a scene starts a quest
  else if (a.contains("view")) Cams::cut(g, a["view"].get<std::string>()); // fixed_and_bank_cameras: cut to that fixed camera
  else if (a.contains("win")) { // as reaching the goal (game.cpp physics)
    g.wins++, g.sfx("level_clear"), g.happened("win", ""), g.state = "win", g._t = 0, g.hud = "LEVEL CLEAR\n\nRUNS: " + std::to_string(g.wins);
  } else if (!Abl::trig_act(g, a)) log_line("triggers: action not known: %s", a.dump().c_str()); // an effect verb (abilities.h)
}

static void run(Game& g, TrigState& s, size_t k, float dt) {
  if (s.runs[k]["blocked"]) return;
  if (float w = s.runs[k]["wait"]; w > 0) s.runs[k]["wait"] = w - dt;
  while (!s.runs[k]["blocked"] && s.runs[k]["wait"].get<float>() <= 0 && s.runs[k]["pc"].get<size_t>() < s.runs[k]["steps"].size()) {
    size_t pc = s.runs[k]["pc"];
    s.runs[k]["pc"] = pc + 1;
    json a = s.runs[k]["steps"][pc]; // a copy: an action may add lists (runs moves in memory)
    if (a.is_object()) Trig::act(g, s, k, a);
  }
}

static void resolve(Game& g, TrigState& s, bool pass) {
  json q = s.qte;
  s.qte = nullptr;
  if (g.hud == q["prompt"].get<std::string>()) g.hud = "", g.hud_t = 0;
  g.happened("qte", pass ? "pass" : "fail");
  json b = q[pass ? "pass" : "fail"];
  b = b.is_string() ? json::array({{{"scene", b}}}) : list(b);
  for (auto& r : s.runs)
    if (r["id"] == q["run"]) { // the branch goes in where the prompt was
      json out = json::array();
      size_t pc = r["pc"];
      for (size_t i = 0; i < r["steps"].size(); i++) {
        if (i == pc) for (auto& x : b) out.push_back(x);
        out.push_back(r["steps"][i]);
      }
      if (pc >= r["steps"].size()) for (auto& x : b) out.push_back(x);
      r["steps"] = out, r["blocked"] = false;
      return;
    }
  begin(s, b, "", false, false);
}

void Trig::tick(Game& g, float dt) {
  if (!g.trig || g.state != "play") return;
  TrigState& s = *g.trig;
  s.t += dt, s.lead = 0;
  s.heard.swap(s.hearing), s.hearing.clear();
  if (s.fade != s.fade_to) s.fade = s.fade < s.fade_to ? std::min(s.fade_to, s.fade + s.fade_speed * dt) : std::max(s.fade_to, s.fade - s.fade_speed * dt);
  if (s.cam.is_object()) s.cam["t"] = s.cam["t"].get<float>() + dt;
  for (auto m = s.moves.begin(); m != s.moves.end();) {
    TrigState::Thing& t = s.things[m->id];
    float u = std::min(1.0f, (m->t += dt) / m->over);
    t.at = glm::mix(m->from, m->to, u * u * (3 - 2 * u)), apply(g, t, u >= 1);
    m = u >= 1 ? s.moves.erase(m) : m + 1;
  }
  for (size_t i = 0; i < s.rules.size(); i++) {
    const json& r = s.rules[i];
    std::string id = rid(r, i);
    bool once = r.value("once", true), all = true;
    if (once && s.fired.count(id)) continue;
    for (auto& c : list(r.value("when", json::array()))) all = holds(g, s, c, i, dt) && all; // every one looked at (a look's hold counts on)
    if (!all) { s.on.erase(id); continue; }
    if (!once && !s.on.insert(id).second) continue; // again only after it stopped holding
    s.fired.insert(id), g.happened("trigger", id);
    begin(s, r.value("do", json::array()), "", false, false);
  }
  if (s.qte.is_object()) { // the timed prompt: the human's key going down, or the auto-player after its reaction time
    json& q = s.qte;
    float t = q["t"].get<float>() + dt;
    int code = q["code"], got = q["got"];
    bool press = false;
    q["t"] = t;
    if (g.ai) press = t >= s.react + got * 0.12f;
    else if (g.keys && !g.typing && code > 0 && code < SDL_SCANCODE_COUNT) press = g.keys[code] && !q["down"].get<bool>(), q["down"] = g.keys[code] != 0;
    if (press) q["got"] = ++got;
    if (got >= q["need"].get<int>() || t >= q["window"].get<float>()) resolve(g, s, got >= q["need"].get<int>());
  }
  if (!g.ai && g.accept && !s.qte.is_object() && g.rec.value("cutscene_skip", json(true)) != false)
    // Enter / Space skips a skippable locked scene, up to its next prompt.
    for (size_t k = 0; k < s.runs.size(); k++)
      if (s.runs[k]["lock"] && s.runs[k]["skip"] && !s.runs[k]["blocked"]) {
        if (s.runs[k]["cam"]) s.cam = nullptr, s.runs[k]["cam"] = false;
        s.fast = true, s.runs[k]["wait"] = 0.0, run(g, s, k, 0), s.fast = false;
        g.accept = false;
        break;
      }
  for (size_t k = 0; k < s.runs.size(); k++) run(g, s, k, dt);
  for (size_t k = 0; k < s.runs.size();) {
    json& r = s.runs[k];
    if (r["blocked"] || r["wait"].get<float>() > 0 || r["pc"].get<size_t>() < r["steps"].size()) { k++; continue; }
    if (r["cam"]) s.cam = nullptr;
    if (r["scene"] != "") g.happened("scene_end", r["scene"].get<std::string>());
    s.runs.erase(k);
  }
  // the auto-player's errands: the nearest rule it can set off by walking there or looking (its other conditions hold)
  std::string best;
  glm::vec3 me = g.player.position, at(INF);
  float range = 0;
  for (size_t i = 0; i < s.rules.size() && !locked(g) && !s.qte.is_object(); i++) {
    const json& r = s.rules[i];
    std::string id = rid(r, i);
    if (!r.value("bot", true) || !r.value("once", true) || s.fired.count(id) || s.skip.count(id)) continue;
    glm::vec3 p(INF);
    bool ready = true;
    float rg = 0;
    for (auto& c : list(r.value("when", json::array())))
      if (c.contains("enter") || c.contains("look")) p = v3(c.contains("enter") ? c["enter"] : c["look"]), rg = c.contains("look") ? c.value("range", 12.0f) : 0;
      else ready = ready && !c.contains("event") && holds(g, s, c, i, 0);
    if (ready && !none(p) && glm::distance(p, me) < glm::distance(at, me)) best = id, at = p, range = rg;
  }
  if (best != s.target) s.target = best, s.aim_t = 0;
  else if (!best.empty() && g.ai && (s.aim_t += dt) > 25.0f) s.skip.insert(best), s.target = ""; // one it cannot reach is left alone
  bool look = !s.target.empty() && range > 0 && g.fp && glm::distance(at, me) < range * 0.8f;
  if (g.ai && look) g._glance = at - glm::vec3(0, 0.8f, 0), g._linger = 0.25f, s.looking = true; // stand and turn the eyes to it (game.cpp _aim)
  else if (s.looking) g._linger = 0, g._glance = glm::vec3(INF), s.looking = false;
  s.target_at = at;
}

bool Trig::test(Game& g, const json& c, size_t slot, float dt) {
  if (!g.trig) return false;
  TrigState& s = *g.trig;
  size_t i = s.rules.size() + slot; // a look's hold time kept past the rules' own
  if (s.held.size() <= i) s.held.resize(i + 1, 0);
  return holds(g, s, c, i, dt);
}

void Trig::run_steps(Game& g, const json& steps) {
  if (g.trig && !list(steps).empty()) begin(*g.trig, steps, "", false, false);
}

void Trig::frame(Game& g, float dt) {
  if (g.trig) g.trig->lead = std::min(g.trig->lead + dt, 1.0f / 60);
}

bool Trig::locked(const Game& g) {
  return g.trig && std::any_of(g.trig->runs.begin(), g.trig->runs.end(), [](const json& r) { return r["lock"].get<bool>(); });
}

bool Trig::camera(const Game& g, glm::mat4& out) {
  if (!g.trig || !g.trig->cam.is_object()) return false;
  const json& c = g.trig->cam;
  float u = std::clamp((c["t"].get<float>() + g.trig->lead) / c["over"].get<float>(), 0.0f, 1.0f);
  u = u * u * (3 - 2 * u);
  glm::vec3 eye = glm::mix(v3(c["from"]), v3(c["to"]), u), look = glm::mix(v3(c["look"]), v3(c["look_to"]), u);
  if (glm::length(look - eye) < 1e-3f) look = eye + glm::vec3(0, 0, -1);
  out = glm::inverse(glm::lookAt(eye, look, {0, 1, 0}));
  return true;
}

glm::vec3 Trig::aim(Game& g, glm::vec3 goal) { return g.trig && !g.trig->target.empty() ? g.trig->target_at : goal; }

std::string Trig::plan(const Game& g) {
  if (!g.trig) return "";
  const TrigState& s = *g.trig;
  if (s.qte.is_object()) {
    char t[64];
    snprintf(t, sizeof t, " (%.1f s left)", s.qte["window"].get<float>() - s.qte["t"].get<float>());
    return "press " + to_upper(s.qte["key"].get<std::string>()) + " for the timed prompt '" + s.qte["prompt"].get<std::string>() + "' in time" + t;
  }
  for (auto& r : s.runs)
    if (r["lock"]) return "watch the scene '" + r["scene"].get<std::string>() + "' (it holds the player)";
  if (s.target.empty()) return "";
  bool look = false;
  for (size_t i = 0; i < s.rules.size(); i++)
    if (rid(s.rules[i], i) == s.target)
      for (auto& c : list(s.rules[i].value("when", json::array()))) look = look || c.contains("look");
  int m = (int)glm::length(glm::vec2(s.target_at.x - g.player.position.x, s.target_at.z - g.player.position.z));
  return (look ? "look at what the trigger '" : "walk into the trigger '") + s.target + "' watches, " + std::to_string(m) + " m away, then on";
}

json Trig::dump(const Game& g) {
  const TrigState& s = *g.trig;
  json moves = json::array();
  for (auto& m : s.moves) moves.push_back({m.id, jv(m.from), jv(m.to), m.t, m.over});
  json j = kept(s);
  if (!s.caption_line.empty() && s.caption_line == g.hud && g.hud_t > 0) {
    j["caption_line"] = s.caption_line;
    j["caption_duration"] = s.caption_duration;
  }
  j.update({{"on", s.on}, {"skip", s.skip}, {"runs", s.runs}, {"qte", s.qte}, {"cam", s.cam}, {"fade", {s.fade, s.fade_to, s.fade_speed}}, {"moves", moves}, {"next", s.next}});
  return j;
}

void Trig::undump(Game& g, const json& j) {
  if (!g.trig || !j.is_object()) return;
  put(g, j);
  TrigState& s = *g.trig;
  s.caption_line = j.value("caption_line", "");
  s.caption_duration = j.value("caption_duration", 0.f);
  s.on = j.value("on", json::array()).get<std::set<std::string>>(), s.skip = j.value("skip", json::array()).get<std::set<std::string>>();
  s.runs = j.value("runs", json::array()), s.qte = j.value("qte", json()), s.cam = j.value("cam", json()), s.next = j.value("next", 0);
  // Older snapshots retain the active scene's actions and remaining HUD time.
  if (s.caption_line.empty() && g.rec.value("dialogue_captions", false) && !g.hud.empty() && g.hud_t > 0) {
    // A standalone say may already have left the run list in an older save.
    if (g.hud.find(": ") != std::string::npos) {
      s.caption_line = g.hud;
      s.caption_duration = g.hud_t;
    }
    for (const auto& run : s.runs) {
      const auto& steps = run.at("steps");
      size_t next = std::min(run.value("pc", size_t{0}), steps.size());
      while (next > 0) {
        const auto& step = steps[--next];
        if (!step.is_object() || step.value("say", "") != g.hud ||
            !step.value("subtitle", g.hud.find(": ") != std::string::npos)) continue;
        s.caption_line = g.hud;
        s.caption_duration = step.value("for", 2.f);
        break;
      }
    }
  }
  if (j.contains("fade")) s.fade = j["fade"][0], s.fade_to = j["fade"][1], s.fade_speed = j["fade"][2];
  for (auto& m : j.value("moves", json::array())) s.moves.push_back({m[0].get<std::string>(), v3(m[1]), v3(m[2]), m[3].get<float>(), m[4].get<float>()});
}
