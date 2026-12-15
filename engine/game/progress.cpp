// Base checkpoints_and_saves (progress.h says what a record turns on). Behaviour here, numbers and names in the record.
#include "progress.h"
#include "units/autosave.h"
#include "combat.h"
#include "sandbox.h"
#include "triggers.h"
#include "ui_kit.h"
#include "achievements.h"
#include "game.h"
#include "gl.h"
#include "library.h"
#include "log.h"
#include <algorithm>
#include <climits>
#include <cmath>
#include <fstream>
#include <filesystem>
#include <stb_image_write.h>
using nlohmann::json;

static json jv(glm::vec3 v) { return {v.x, v.y, v.z}; }
static glm::vec3 vj(const json& j) { return {j[0].get<float>(), j[1].get<float>(), j[2].get<float>()}; }
static std::string key_of(const json& r) { return r.value("prompt", r.value("title", "")); }
static bool truthy(const json& j) { return j.is_boolean() ? j.get<bool>() : j.is_number() ? j.get<double>() != 0 : j.is_string(); }
static std::string rule(const ProgState& s) { return s.cfg.value("rule", "checkpoint"); }
static int slots(const ProgState& s) { return std::max(1, s.cfg.value("slots", 1)); }

// ---------- the parts a checkpoint restores ----------
struct PartDef { std::string name; Progress::Get get; Progress::Put put; };
static std::vector<PartDef>& parts() { static std::vector<PartDef> p; return p; }

bool Progress::part(const std::string& name, Get get, Put put) {
  for (auto& p : parts())
    if (p.name == name) return p.get = get, p.put = put, true;
  parts().push_back({name, get, put});
  return true;
}

static json snapshot(Game& g) {
  json s = json::object();
  for (auto& p : parts()) s[p.name] = p.get(g);
  return s;
}
json Progress::parts_now(Game& g, const std::set<std::string>& skip) {
  json s = json::object();
  for (auto& p : parts())
    if (!skip.count(p.name)) s[p.name] = p.get(g);
  return s;
}
void Progress::parts_put(Game& g, const json& j) {
  for (auto& p : parts())
    if (j.contains(p.name) && !j[p.name].is_null()) p.put(g, j[p.name], false);
}

// Taken things out of sight: a fixed level's "take" items by flag, an endless world's pickups by its visited list (also
// after their chunk is made again, which the plain walking sim does not do).
static void hide(Game& g) {
  ProgState& s = *g.prog;
  for (auto& t : s.takes)
    if (t.item >= 0 && t.item < (int)g.level.items.size()) g.level.items[t.item].visible = !g.flags.count(t.id);
  for (auto& [c, list] : g.gen.notables)
    for (auto& n : list)
      if (n.use.value("take", 0.0) != 0)
        if (Placed* p = g.gen.node_at(n)) p->visible = !g.gen.seen.count(n.key);
}

static bool builtin = Progress::part(
                          "player", [](Game& g) { return json{{"p", jv(g.player.position)}, {"yaw", g.yaw}, {"pitch", g.pitch}}; },
                          [](Game& g, const json& j, bool) {
                            g.player.position = vj(j["p"]), g.player.velocity = glm::vec3(0);
                            g.yaw = j.value("yaw", 0.0f), g.pitch = j.value("pitch", 0.0f);
                          }) &&
                      Progress::part(
                          "flags", [](Game& g) { return json(g.flags); },
                          [](Game& g, const json& j, bool) { g.flags = j.get<std::set<std::string>>(), hide(g); }) &&
                      Progress::part(
                          "world",
                          [](Game& g) {
                            json found = json::array();
                            for (auto& c : g.gen.found) found.push_back({c.first, c.second});
                            return json{{"seen", g.gen.seen}, {"found", found}, {"discoveries", g.discoveries}};
                          },
                          [](Game& g, const json& j, bool) {
                            g.gen.seen = j["seen"].get<std::set<std::string>>(), g.gen.found.clear();
                            for (auto& c : j["found"]) g.gen.found.insert({c[0], c[1]});
                            g.discoveries = j.value("discoveries", g.discoveries), g.prog->gates = g.gen.found.size();
                            hide(g);
                          });

static void restore(Game& g, const json& snap, bool died) {
  json keep = g.prog->cfg.value("keep", json::array({"flags", "world"}));
  for (auto& p : parts())
    if (snap.contains(p.name) && !(died && std::find(keep.begin(), keep.end(), json(p.name)) != keep.end())) p.put(g, snap[p.name], died);
  // the auto-player's map, path and stuck watch start again from where it stands
  Progress::bot_again(g);
}

void Progress::bot_again(Game& g) {
  g._safe = g._last_pos = g.player.position, g._grid_at = g._dest = glm::vec3(INF), g._path_t = g._stuck_t = g._fix_t = 0;
}

// ---------- the save file: levels.json, beside the level reached ----------
static bool write(Game& g, const json* automatic = nullptr) {
  ProgState& s = *g.prog;
  std::string file = user_file("levels.json");
  json p = read_json(file); // small; read and written only at a continue point, a save or a level's start
  if (!p.is_object()) p = json::object();
  if (!p["#saves"].is_object()) p["#saves"] = json::object();
  json next = s.file;
  const int n = next.value("n", 0) + 1;
  next["n"] = n;
  json payload = {{"level", key_of(g.rec)}, {"at", automatic ? "autosave" : s.at},
                  {"reached", s.reached}, {"parts", automatic ? *automatic : s.snap}, {"n", n}};
  if (automatic) {
    if (s.autosave_slots > 1) {
      json history = json::array();
      if (next.contains("auto") && next["auto"].is_object()) history.push_back(next["auto"]);
      for (const auto& old : next.value("auto_history", json::array())) {
        if ((int)history.size() >= s.autosave_slots - 1) break;
        if (old.is_object()) history.push_back(old);
      }
      next["auto_history"] = std::move(history);
    }
    next["auto"] = std::move(payload);
  } else {
    if (!next["slots"].is_array()) next["slots"] = json::array();
    while ((int)next["slots"].size() <= s.slot) next["slots"].push_back(nullptr);
    next["slots"][s.slot] = std::move(payload);
    next["last"] = s.slot;
  }
  p["#saves"][g.chain] = next;
  if (!write_atomic(file, p.dump(1))) return false;
  s.file = std::move(next);
  return true;
}

static bool used(const ProgState& s, int i) { return s.file.contains("slots") && i >= 0 && i < (int)s.file["slots"].size() && s.file["slots"][i].is_object(); }

static void put_back(Game& g, const json& sl) { // a saved slot put back
  ProgState& s = *g.prog;
  restore(g, sl.value("parts", json::object()), false);
  s.at = sl.value("at", "start"), s.reached = sl.value("reached", json::array()).get<std::set<std::string>>();
  s.snap = snapshot(g), s.started = true; // parts a newer base added since are taken as they are now
}

static bool auto_enabled(const ProgState& s) {
  return s.autosave_every > 0 || s.autosave_on_leave || !s.autosave_events.empty();
}

// ---------- the hooks ----------
void Progress::setup(Game& g) {
  std::shared_ptr<ProgState> old = g.prog;
  const auto saves = g.rec.find("saves");
  const bool manual = saves != g.rec.end() && saves->is_object();
  const float automatic = AutoSave::interval(g.rec, 0);
  const bool on_leave = AutoSave::on_leave(g.rec, false);
  const bool manual_only = AutoSave::manual_only(g.rec);
  const auto config = g.rec.find("autosave");
  std::map<std::string, std::set<std::string>> events;
  if (!manual_only && config != g.rec.end() && config->is_object()) {
    const auto configured_events = config->find("events");
    if (configured_events != config->end() && configured_events->is_object()) {
      for (const auto& [name, details] : configured_events->items()) {
        if (name.empty() || name == "saved" || name == "save_failed" || !details.is_array()) continue;
        if (std::all_of(details.begin(), details.end(), [](const json& detail) { return detail.is_string(); }))
          events.emplace(name, details.get<std::set<std::string>>());
      }
    }
  }
  if (g.box || (!manual && automatic <= 0 && !on_leave && events.empty())) return void(g.prog = nullptr);
  auto s = std::make_shared<ProgState>();
  g.prog = s;
  s->cfg = manual ? *saves : json{{"rule", "point"}};
  s->autosave_every = automatic;
  s->autosave_on_leave = on_leave;
  s->manual_only = manual_only;
  s->autosave_events = std::move(events);
  if (auto_enabled(*s)) {
    const auto copies = config->find("slots");
    if (copies != config->end() && copies->is_number_integer())
      s->autosave_slots = (int)std::clamp(copies->get<double>(), 1.0, 10.0);
  }
  json p = read_json(user_file("levels.json"));
  s->file = p.is_object() && p.contains("#saves") && p["#saves"].is_object() && p["#saves"].contains(g.chain) && p["#saves"][g.chain].is_object() ? p["#saves"][g.chain]
                                                                                                                                                   : json{{"n", 0}, {"slots", json::array()}};
  s->slot = std::clamp(s->file.value("last", 0), 0, slots(*s) - 1);
  if (old && g._go == 2) s->slot = old->slot, s->pending = old->pending; // the next level of this game, or a slot's level
  for (const json& it : g.rec.value("items", json::array())) {
    if (!it.is_object() || !(it.contains("checkpoint") || truthy(it.value("take", json())))) continue;
    glm::vec3 at = v3(it.value("p", json{0, 0, 0}));
    std::string glb = it.value("glb", "box"), stem = glb.substr(glb.find_last_of('/') + 1);
    stem = stem.substr(0, stem.find('.'));
    std::string id = it.value("id", stem + "@" + std::to_string((int)roundf(at.x)) + "," + std::to_string((int)roundf(at.z)));
    if (it.contains("checkpoint")) {
      float yaw = glm::radians(it.value("yaw", 0.0f));
      glm::vec3 ahead(-sinf(yaw), 0, -cosf(yaw)); // where a body facing `yaw` looks (game.cpp's convention)
      s->points.push_back({it["checkpoint"].is_string() ? it["checkpoint"].get<std::string>() : id, at, at + ahead * it.value("spawn", 1.5f) + glm::vec3(0, 0.1f, 0), yaw,
                           truthy(it.value("save", json()))});
      continue;
    }
    int item = -1;
    for (size_t i = 0; i < g.level.items.size(); i++)
      if (glm::distance(glm::vec3(g.level.items[i].at[3]), at) < 0.01f) item = (int)i;
    s->takes.push_back({id, it.value("name", stem), at, item});
  }
}

void Progress::hear(Game& g) {
  if (!g.prog || g.prog->autosave_events.empty()) return;
  g.happened.add("autosave", [state = std::weak_ptr<ProgState>(g.prog), &g](const std::string& name, const std::string& detail) {
    const auto active = state.lock();
    if (!active || active != g.prog || (g.state != "play" && g.state != "win")) return;
    const auto match = active->autosave_events.find(name);
    if (match != active->autosave_events.end() && (match->second.empty() || match->second.count(detail)))
      active->autosave_pending = true;
  });
}

void Progress::start(Game& g) {
  if (!g.prog) return;
  ProgState& s = *g.prog;
  s.at = "start", s.reached.clear(), s.skip.clear(), s.started = false, s.since = 99, s.target = "", s.gates = g.gen.found.size();
  s.snap = snapshot(g);
  s.autosave_age = 0;
  s.autosave_pending = false;
  if (s.pending.is_object() && s.pending.value("level", "") == key_of(g.rec)) put_back(g, s.pending), s.pending = nullptr;
  g.menu_sel = (int)menu(g).size() - 1, g._menu_hud(); // CONTINUE (the last item) picked first
}

static void touch(Game& g, const ProgState::Point& p) {
  ProgState& s = *g.prog;
  s.at = p.name, s.reached.insert(p.name);
  s.snap = snapshot(g);
  s.snap["player"] = {{"p", jv(p.spawn)}, {"yaw", p.yaw}, {"pitch", 0}}; // back here, facing its way
  bool saved = !s.manual_only && (rule(s) != "point" || p.save) && write(g);
  g.sfx("checkpoint");
  g.happened("checkpoint", p.name);
  if (saved) g.happened("saved", p.name);
  std::string say = saved ? "CHECKPOINT\nSAVED" : "CHECKPOINT";
  g.hud = g.hud_t > 0 && !g.hud.empty() && g.hud.rfind("CHECKPOINT", 0) != 0 ? g.hud + "\n" + say : say, g.hud_t = 1.5f;
}

static void save_automatic(Game& g) {
  const auto current = snapshot(g);
  g.happened(write(g, &current) ? "saved" : "save_failed", "autosave");
}

static bool safe_for_autosave(Game& g) {
  return !g.pause_on && !Trig::locked(g) && !(g.arena && g.arena->life.dead) &&
         (g.player.on_floor || (g.ui && g.ui->screen));
}

void Progress::autosave(Game& g, float dt) {
  if (!g.prog || g.prog->autosave_every <= 0 || g.state != "play" || g.pause_on) return;
  auto& state = *g.prog;
  state.autosave_age += dt;
  if (!state.autosave_pending && state.autosave_age >= state.autosave_every && safe_for_autosave(g)) {
    state.autosave_age = 0;
    save_automatic(g);
  }
}

bool Progress::flush_autosave_event(Game& g) {
  if (!g.prog || !g.prog->autosave_pending || (g.state != "play" && g.state != "win") || !safe_for_autosave(g)) return false;
  g.prog->autosave_pending = false;
  g.prog->autosave_age = 0;
  save_automatic(g);
  return true;
}

void Progress::save_before_leaving(Game& g) {
  if (flush_autosave_event(g) || !AutoSave::on_leave(g.rec, g.box != nullptr)) return;
  if (g.box) {
    if (g.box->clock > 1.0f) g.box->world.save();
  } else if (g.prog && g.prog->autosave_on_leave && (g.state == "play" || g.state == "win") &&
             !Trig::locked(g) && !(g.arena && g.arena->life.dead)) {
    save_automatic(g);
  }
}

void Progress::tick(Game& g, float dt) {
  if (!g.prog || g.state != "play") return;
  ProgState& s = *g.prog;
  s.since += dt;
  if (!s.started) {
    s.started = true;
    s.snap = snapshot(g);
    if (!s.manual_only && rule(s) != "point") write(g);
  }
  glm::vec3 me = g.player.position;
  float r = s.cfg.value("radius", 2.0f);
  auto within = [&](glm::vec3 a) { return glm::length(glm::vec2(a.x - me.x, a.z - me.z)) < r && fabsf(a.y - me.y) < 2.5f; };
  for (auto& p : s.points)
    if (s.at != p.name && within(p.at)) { touch(g, p); break; }
  for (auto& t : s.takes)
    if (!g.flags.count(t.id) && within(t.at)) {
      g.flags.insert(t.id);
      if (t.item >= 0) g.level.items[t.item].visible = false;
      g.sfx("pickup_coin"), g.happened("use", t.name);
    }
  if (s.cfg.value("at_gates", false) && g.gen.found.size() > s.gates) {
    s.gates = g.gen.found.size();
    touch(g, {"gate " + std::to_string(s.gates), me, me, g.yaw, false});
  }
  if (g.has_gen && (s.hide_t += dt) > 0.5f) s.hide_t = 0, hide(g);
  // the auto-player's errands before the goal: continue points not reached and things not taken, nearest first; one it
  // cannot reach in 25 s is left alone
  std::string best, id;
  glm::vec3 at(INF);
  auto consider = [&](const std::string& what, const std::string& key, glm::vec3 p) {
    if (!s.skip.count(key) && glm::distance(p, me) < glm::distance(at, me)) best = what, id = key, at = p;
  };
  for (auto& p : s.points)
    if (!s.reached.count(p.name)) consider("the continue point '" + p.name + "'" + (rule(s) != "point" || p.save ? " (it saves)" : ""), p.name, p.at);
  for (auto& t : s.takes)
    if (!g.flags.count(t.id)) consider("the " + t.name + " to take", t.id, t.at);
  if (best != s.target) s.target = best, s.aim_t = 0;
  else if (!id.empty() && g.ai && (s.aim_t += dt) > 25.0f) s.skip.insert(id), s.target = "";
  s.target_at = at;
  autosave(g, dt);
}

void Progress::died(Game& g, const std::string& why) {
  if (!g.prog) return;
  ProgState& s = *g.prog;
  s.autosave_pending = false;
  s.deaths++, s.since = 0;
  restore(g, s.snap, true);
  g.happened("respawn", why + " at " + s.at);
}

bool Progress::flag(const Game& g, const std::string& f) { return g.flag(f); } // the store is the Game's (game.h); Progress saves it
void Progress::set_flag(Game& g, const std::string& f) { g.set_flag(f); }

std::string Progress::save_now(Game& g) {
  if (!g.prog) return "SAVING IS OFF";
  ProgState& s = *g.prog;
  if (rule(s) == "point") return "SAVE AT A SAVE POINT";
  if (rule(s) != "anywhere") return "IT SAVES AT CHECKPOINTS";
  s.at = "saved", s.snap = snapshot(g); // a death comes back here too
  return write(g) ? "SAVED" : "COULD NOT SAVE";
}

std::vector<std::string> Progress::menu(const Game& g) {
  const ProgState& s = *g.prog;
  std::vector<std::string> m{"NEW GAME"};
  bool any = false;
  for (int i = 0; i < slots(s); i++)
    if (used(s, i)) {
      any = true;
      if (slots(s) > 1) m.push_back("SLOT " + std::to_string(i + 1));
    }
  if (auto_enabled(s) && s.file.contains("auto") && s.file["auto"].is_object()) {
    const auto history = s.file.value("auto_history", json::array());
    for (int i = std::min((int)history.size(), s.autosave_slots - 1); i > 0; --i)
      m.push_back("AUTOSAVE " + std::to_string(i + 1));
    m.push_back("AUTOSAVE");
  }
  if (any) m.push_back("CONTINUE");
  return m;
}

std::string Progress::resume(Game& g, const std::string& item) {
  ProgState& s = *g.prog;
  json sl;
  if (item == "AUTOSAVE" || item.starts_with("AUTOSAVE ")) {
    if (!auto_enabled(s)) return "";
    if (item == "AUTOSAVE") {
      sl = s.file.value("auto", json());
    } else {
      const int i = atoi(item.c_str() + 9) - 2;
      const auto history = s.file.value("auto_history", json::array());
      if (i < 0 || i >= (int)history.size() || i >= s.autosave_slots - 1) return "";
      sl = history[i];
    }
    if (!sl.is_object()) return "";
  } else {
    int i = item == "CONTINUE" ? s.file.value("last", 0) : item.starts_with("SLOT ") ? atoi(item.c_str() + 5) - 1 : -1;
    if (!used(s, i)) return "";
    sl = s.file["slots"][i];
    s.slot = i;
  }
  if (sl.value("level", "") != key_of(g.rec)) return s.pending = sl, sl.value("level", "");
  put_back(g, sl);
  return "";
}

void Progress::fresh(Game& g) {
  ProgState& s = *g.prog;
  int pick = -1, oldest = INT_MAX;
  for (int i = 0; i < slots(s) && pick < 0; i++)
    if (!used(s, i)) pick = i;
  for (int i = 0; i < slots(s) && pick < 0; i++) oldest = std::min(oldest, s.file["slots"][i].value("n", 0));
  for (int i = 0; i < slots(s) && pick < 0; i++)
    if (s.file["slots"][i].value("n", 0) == oldest) pick = i;
  s.slot = std::max(0, pick), s.pending = nullptr, s.started = false;
}

glm::vec3 Progress::aim(Game& g, glm::vec3 goal) { return g.prog && !g.prog->target.empty() ? g.prog->target_at : goal; }

std::string Progress::plan(const Game& g) {
  if (!g.prog) return "";
  const ProgState& s = *g.prog;
  if (s.since < 3.0f)
    return "back at " + (s.at == "start" ? std::string("the level's start") : "the continue point '" + s.at + "'") + " (" + std::to_string(s.deaths) + (s.deaths == 1 ? " death" : " deaths") + "); walk on";
  if (s.target.empty()) return "";
  glm::vec3 d = s.target_at - g.player.position;
  return "walk to " + s.target + " " + std::to_string((int)glm::length(glm::vec2(d.x, d.z))) + " m away, then on to the goal";
}

json Progress::dump(const Game& g) {
  const ProgState& s = *g.prog;
  return {{"at", s.at}, {"snap", s.snap}, {"flags", g.flags}, {"reached", s.reached}, {"slot", s.slot}, {"deaths", s.deaths}, {"started", s.started}, {"gates", s.gates}};
}

void Progress::undump(Game& g, const json& j) {
  if (!g.prog || !j.is_object()) return;
  ProgState& s = *g.prog;
  s.at = j.value("at", "start"), s.snap = j.value("snap", json::object()), g.flags = j["flags"].get<std::set<std::string>>();
  s.reached = j["reached"].get<std::set<std::string>>(), s.slot = j.value("slot", 0), s.deaths = j.value("deaths", 0), s.started = j.value("started", true);
  s.gates = j.value("gates", (size_t)0);
  hide(g);
}

// ---------- --sim checks ----------
void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
void tv_frame(Game& g, const Target& target, std::vector<uint8_t>& px); // sim_box.cpp

static const char* FLAG = "res://assets/level/checkpoint_flag/checkpoint_flag.glb";

static json demo(const std::string& key, const json& saves, const json& mover, const json& cam) {
  json flag_a = {{"glb", FLAG}, {"p", {4, 0, -7}}, {"yaw", 90}, {"checkpoint", "ledge"}};
  json flag_b = {{"glb", FLAG}, {"p", {-4, 0, -12}}, {"checkpoint", "tower"}, {"save", true}};
  json coin = {{"glb", "res://assets/pickups/coin/coin.glb"}, {"p", {0, 0.3, -3}}, {"take", true}, {"id", "coin_1"}, {"name", "coin"}};
  json floor = {{"p", {0, -0.25, 0}}, {"s", {40, 0.5, 40}}, {"c", "#556655"}};
  json ach = json::array({{{"id", "waypoints"}, {"name", "Waypoints"}, {"at", "/ev/checkpoint"}, {"distinct", true}, {"n", 2}, {"plan", "touch two continue points"}}});
  return {{"prompt", key}, {"title", to_upper(key)}, {"genre", "Walking sim"}, {"items", {floor, coin, flag_a, flag_b}}, {"start", {0, 0.1, 0}}, {"goal", {0, 0, -18}},
          {"saves", saves}, {"achievements", ach}, {"mover", mover}, {"cam", cam}};
}

static void shot(Game& g, const std::string& name, float* dark = nullptr) { // the TV picture, saved for looking at
  static Target t = target_create(276, 191);
  std::vector<uint8_t> px(276 * 191 * 4);
  tv_frame(g, t, px);
  if (dark) { // the share of near-black pixels
    int n = 0;
    for (size_t i = 0; i < px.size(); i += 4) n += px[i] < 12 && px[i + 1] < 12 && px[i + 2] < 12;
    *dark = n / (276.0f * 191.0f);
  }
  for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
  std::string dir = ore_path("judging/bases/checkpoints_and_saves");
  std::error_code ec;
  std::filesystem::create_directories(dir, ec);
  stbi_flip_vertically_on_write(1);
  stbi_write_png((dir + "/" + name).c_str(), 276, 191, 4, px.data(), 276 * 4);
}

void progress_checks(const json& mover, const json& cam) {
  Json lib = Lib::read(Lib::PROMPTS, Json::object()), was = lib;
  const char* KEY = "checkpoint check";
  json recs = {{KEY, demo(KEY, {{"slots", 2}}, mover, cam)},
               {"checkpoint roll", demo("checkpoint roll", {{"keep", json::array()}}, mover, cam)},
               {"checkpoint point", demo("checkpoint point", {{"rule", "point"}}, mover, cam)},
               {"checkpoint anywhere", demo("checkpoint anywhere", {{"rule", "anywhere"}}, mover, cam)}};
  recs["periodic save check"] = demo("periodic save check", {{"rule", "anywhere"}}, mover, cam);
  recs["periodic save check"]["autosave"] = {{"every", 1.0}};
  recs["rotating save check"] = demo("rotating save check", {{"rule", "anywhere"}}, mover, cam);
  recs["rotating save check"]["autosave"] = {{"every", 1.0}, {"slots", 3}};
  recs["leave save check"] = demo("leave save check", {{"rule", "point"}}, mover, cam);
  recs["leave save check"]["autosave"] = {{"on_leave", true}};
  recs["manual only check"] = demo("manual only check", {{"rule", "anywhere"}}, mover, cam);
  recs["manual only check"]["autosave"] = {{"manual_only", true}, {"every", 1.0}, {"on_leave", true}};
  for (auto& [k, r] : recs.items()) lib["game"][k] = Json::parse(r.dump());
  Lib::write(Lib::PROMPTS, lib);
  std::string file = user_file("levels.json");
  std::error_code ec;
  std::filesystem::remove(file, ec), std::filesystem::remove(user_file("achievements.json"), ec);
  GodotRng rng(5);
  std::vector<std::pair<std::string, std::string>> said;
  auto open = [&](Game& g, const std::string& key, bool ai) {
    quiet(g, rng);
    g.happened = [&](const std::string& e, const std::string& w) { said.push_back({e, w}); };
    g.ready();
    g.ai = ai;
    if (ai) Ach::on(g);
    g.load_record(Game::prepare(recs[key]));
    for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, 1.0f / 60);
  };
  auto heard = [&](const std::string& e, const std::string& w) { return std::find(said.begin(), said.end(), std::pair{e, w}) != said.end(); };
  auto play = [&](Game& g, int item) { g.menu_choose(item), step(g, 1.0f / 60); };
  auto at = [&](Game& g, glm::vec3 p) { g.player.position = p, g.player.velocity = glm::vec3(0); for (int f = 0; f < 3; f++) step(g, 1.0f / 60); };
  auto coin_shown = [](Game& g) { return g.prog->takes[0].item >= 0 && g.level.items[g.prog->takes[0].item].visible; };

  { // off: a record without "saves" runs as before
    Game z;
    json r = recs[KEY];
    r.erase("saves");
    quiet(z, rng), z.ready(), z.load_record(Game::prepare(r));
    check(!z.prog && z.menu_items().size() == 1, "checkpoints: off without \"saves\" in the record (no state, the menu as before)");
    z.free_all();
  }
  { // the auto-player: takes the coin, touches both continue points on its way, then wins; earns the achievement
    Game g;
    open(g, KEY, true);
    bool planned = false;
    for (int f = 0; f < 60 * 60 && g.wins < 1; f++) {
      step(g, 1.0f / 60);
      if (f % 20 == 0 && g.state == "play") planned |= g.plan().find("walk to the continue point '") != std::string::npos;
    }
    json p = read_json(file);
    json slot = p["#saves"][KEY]["slots"][0];
    check(g.wins >= 1 && g.prog->reached.size() == 2 && Progress::flag(g, "coin_1") && !coin_shown(g) && planned && heard("checkpoint", "ledge") && heard("checkpoint", "tower"),
          fmt("checkpoints: the auto-player takes the coin, touches 'ledge' and 'tower' on its way (its plan says so), then reaches the goal (%d wins)", g.wins));
    check(g.ach->earned.contains("waypoints") && g.ach->earned["waypoints"]["by"] == "bot", "checkpoints: the auto-player earns the continue-point achievement (/ev/checkpoint, 2 distinct)");
    check(slot.value("at", "") == "tower" && slot.value("level", "") == KEY && slot["parts"]["flags"] == json::array({"coin_1"}) && p.contains("#saves"),
          fmt("checkpoints: every continue point saves into levels.json \"#saves\" slot 1 (at '%s')", slot.value("at", "").c_str()));
    g.free_all();
  }
  static int hp = 10;
  static bool hp_died = false;
  Progress::part("test_hp", [](Game&) { return json(hp); }, [](Game&, const json& j, bool died) { hp = j.get<int>(), hp_died = died; }); // a later base's one call
  glm::vec3 ledge(2.5f, 0.1f, -7); // 1.5 m in front of the flag at (4, 0, -7) turned 90 degrees
  { // a death: back at the continue point, facing its way, within a short black; the registered part comes back
    Game h;
    open(h, KEY, false);
    bool menu = h.menu_items() == std::vector<std::string>{"NEW GAME", "SLOT 1", "CONTINUE"};
    play(h, 0); // NEW GAME: the empty second slot
    for (int f = 0; f < 30; f++) step(h, 1.0f / 60); // the loading screen fades out
    at(h, {3, 0.1f, -7.5f});
    shot(h, "checkpoint.png");
    bool told = h.hud == "CHECKPOINT\nSAVED" && h.prog->at == "ledge" && h.prog->slot == 1;
    hp = 3;
    at(h, {0, 0.1f, -2.5f}); // the coin, after the continue point
    int falls = h.falls;
    h.player.position.y = -20;
    step(h, 1.0f / 60);
    float err = glm::distance(h.player.position, ledge), yaw = fabsf(glm::degrees(h.yaw) - 90);
    float black = 0, later = 1;
    shot(h, "respawn.png", &black);
    for (int f = 0; f < 30; f++) step(h, 1.0f / 60);
    shot(h, "respawn_after.png", &later);
    check(menu && told && err < 0.05f && yaw < 1 && h.falls == falls + 1 && h.prog->since < 1,
          fmt("checkpoints: a fall puts you back at 'ledge' facing its way (%.3f m, %.2f deg off); the menu offered NEW GAME, SLOT 1, CONTINUE", err, yaw));
    check(black > 0.9f && later < 0.5f, fmt("checkpoints: under a second of black after a respawn (%.0f%% black at once, %.0f%% after 0.5 s)", black * 100, later * 100));
    check(hp == 10 && hp_died && Progress::flag(h, "coin_1") && !coin_shown(h),
          "checkpoints: a part registered with one call (Progress::part) comes back from the continue point; the coin taken after it stays taken (keep: flags)");
    check(Progress::plan(h).empty() == false && h.plan().find("back at the continue point 'ledge'") != std::string::npos, "checkpoints: the plan line says where it came back");
    h.free_all();
  }
  { // keep: [] rolls taken things back too
    Game r;
    open(r, "checkpoint roll", false);
    play(r, 0), at(r, {3, 0.1f, -7.5f}), at(r, {0, 0.1f, -2.5f});
    bool took = Progress::flag(r, "coin_1");
    r.player.position.y = -20, step(r, 1.0f / 60);
    check(took && !Progress::flag(r, "coin_1") && coin_shown(r), "checkpoints: with \"keep\": [] a death rolls the coin back (it shows again)");
    r.free_all();
  }
  { // a restart: CONTINUE (the auto-player's pick) is the last save; SLOT 1 the first
    Game k;
    open(k, KEY, true);
    for (int f = 0; f < 600 && k.state != "play"; f++) step(k, 1.0f / 60);
    float err = glm::distance(glm::vec2(k.player.position.x, k.player.position.z), glm::vec2(ledge.x, ledge.z)); // the floor snap takes the 0.1 m
    bool cont = k.prog->slot == 1 && k.prog->at == "ledge" && Progress::flag(k, "coin_1") == false && err < 0.05f;
    k.free_all();
    Game m;
    open(m, KEY, false);
    std::vector<std::string> items = m.menu_items();
    play(m, 1); // SLOT 1
    check(cont && items.size() == 4 && items[1] == "SLOT 1" && items[2] == "SLOT 2" && m.prog->at == "tower" && m.prog->reached.size() == 2 && !coin_shown(m),
          fmt("checkpoints: after a restart CONTINUE is the last save ('ledge', %.3f m off, coin back); SLOT 1 is the auto-player's ('tower', coin taken)", err));
    m.free_all();
  }
  { // the save rules
    Game q;
    open(q, "checkpoint point", false);
    play(q, 0);
    bool none = !read_json(file)["#saves"].contains("checkpoint point");
    at(q, {3, 0.1f, -7.5f});
    bool plain = q.hud == "CHECKPOINT" && !read_json(file)["#saves"].contains("checkpoint point");
    std::string now = Progress::save_now(q);
    at(q, {-4, 0.1f, -10.5f});
    check(none && plain && now == "SAVE AT A SAVE POINT" && q.hud == "CHECKPOINT\nSAVED" && read_json(file)["#saves"]["checkpoint point"]["slots"][0].value("at", "") == "tower",
          "checkpoints: rule \"point\" saves only at a save point (\"save\": true); SAVE NOW says so");
    q.free_all();
    Game a;
    open(a, "checkpoint anywhere", false);
    play(a, 0);
    at(a, {5, 0.1f, 5});
    std::string ok = Progress::save_now(a);
    glm::vec3 here = a.player.position;
    a.player.position.y = -20, step(a, 1.0f / 60);
    check(ok == "SAVED" && glm::distance(a.player.position, here) < 0.05f && a.prog->at == "saved", "checkpoints: rule \"anywhere\": SAVE NOW saves where you stand, and a death comes back there");
    a.free_all();
  }
  {
    Game active;
    open(active, "periodic save check", false);
    play(active, 0);
    at(active, {4, 0.1f, 4});
    const auto manual_position = active.player.position;
    const bool wrote_manual = Progress::save_now(active) == "SAVED";
    const auto manual_slot = active.prog->file["slots"][0];

    active.player.position = {7, 2, 5};
    active.player.on_floor = false;
    Progress::autosave(active, 2);
    const bool waited_until_landing = !active.prog->file.contains("auto");
    active.player.position.y = 0;
    active.player.on_floor = true;
    Progress::autosave(active, 0.01f);
    const bool separate = active.prog->file["slots"][0] == manual_slot && active.prog->file.contains("auto");
    active.free_all();

    Game resumed;
    open(resumed, "periodic save check", false);
    const auto items = resumed.menu_items();
    const auto automatic = std::find(items.begin(), items.end(), "AUTOSAVE");
    if (automatic != items.end()) play(resumed, (int)(automatic - items.begin()));
    const bool restored = glm::distance(resumed.player.position, glm::vec3(7, 0, 5)) < 0.1f;
    Progress::resume(resumed, "CONTINUE");
    check(wrote_manual && waited_until_landing && separate && restored &&
          glm::distance(resumed.player.position, manual_position) < 0.1f,
          "autosave: waits for landing and resumes separately without overwriting the manual save");
    resumed.free_all();
  }
  {
    Game active;
    open(active, "rotating save check", false);
    play(active, 0);
    at(active, {3, 0.1f, 5});
    check(Progress::save_now(active) == "SAVED", "autosave history: a manual save is available");
    const auto manual_slot = active.prog->file["slots"][0];
    for (int x : {4, 5, 6, 7}) {
      active.player.position = {float(x), 0, 5};
      active.player.on_floor = true;
      Progress::autosave(active, 1.0f);
    }
    const auto persisted = read_json(file)["#saves"]["rotating save check"];
    const bool limited = persisted["auto_history"].size() == 2 && persisted["slots"][0] == manual_slot;
    active.free_all();

    Game resumed;
    open(resumed, "rotating save check", false);
    const auto items = resumed.menu_items();
    const auto oldest = std::find(items.begin(), items.end(), "AUTOSAVE 3");
    if (oldest != items.end()) play(resumed, (int)(oldest - items.begin()));
    const bool older = glm::distance(resumed.player.position, glm::vec3(5, 0, 5)) < 0.1f;
    Progress::resume(resumed, "AUTOSAVE");
    check(limited && older && glm::distance(resumed.player.position, glm::vec3(7, 0, 5)) < 0.1f,
          "autosave history: four writes keep three selectable snapshots and preserve the manual slot");
    resumed.free_all();
  }
  {
    Game active;
    open(active, "leave save check", false);
    play(active, 0);
    active.player.position = {7, 0, 5};
    Progress::autosave(active, 120);
    const bool no_timer = !active.prog->file.contains("auto");
    active.load_record(Game::prepare(recs["manual only check"]));

    Game resumed;
    open(resumed, "leave save check", false);
    const auto items = resumed.menu_items();
    const auto automatic = std::find(items.begin(), items.end(), "AUTOSAVE");
    if (automatic != items.end()) play(resumed, (int)(automatic - items.begin()));
    check(no_timer && automatic != items.end() && glm::distance(resumed.player.position, glm::vec3(7, 0, 5)) < 0.1f,
          "autosave on leave: changing scenarios writes the old scenario and it can resume with no timer");
    resumed.free_all();
    active.free_all();
  }
  {
    Game active;
    open(active, "manual only check", false);
    play(active, 0);
    at(active, active.prog->points.front().at);
    Progress::autosave(active, 120);
    Progress::save_before_leaving(active);
    const bool reached = !active.prog->reached.empty();
    const bool unsaved = !active.prog->file.contains("auto") && active.prog->file["slots"].empty();
    check(reached && unsaved && Progress::save_now(active) == "SAVED" && used(*active.prog, 0),
          "manual only: checkpoint respawn remains available and only an explicit save makes a slot");
    active.free_all();
  }
  { // a crash half-way through a save leaves a stray temp file: the last good save still loads
    { std::ofstream(file + ".tmp999") << "{\"#saves\": {\"checkpoint check\": {\"sl"; }
    Game c;
    open(c, KEY, false);
    check(c.menu_items().size() == 4 && used(*c.prog, 0) && used(*c.prog, 1), "checkpoints: a save cut off half-way (a stray temp file) never touches the last good one");
    c.free_all();
    std::filesystem::remove(file + ".tmp999", ec);
  }
  Lib::write(Lib::PROMPTS, was);
  std::filesystem::remove(file, ec), std::filesystem::remove(user_file("achievements.json"), ec);
}

// The endless world: a found gate is the continue point (at_gates); run from sim.cpp with the walking sim template.
void progress_gate_check(json rec) {
  rec["world"]["gate_every"] = 3, rec["saves"] = {{"at_gates", true}}, rec["prompt"] = "checkpoint gates";
  std::error_code ec;
  Game g;
  GodotRng rng(9);
  quiet(g, rng);
  g.ready();
  g.ai = true;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 60 * 240 && g.wins < 1; f++) step(g, 1.0f / 60);
  for (int f = 0; f < 5; f++) step(g, 1.0f / 60);
  glm::vec3 gate = vj(g.prog->snap["player"]["p"]);
  g.player.position += glm::vec3(20, 0, 20); // walked on; the ground here is a height sheet, so no fall: another base's death
  Progress::died(g, "a test");
  check(g.wins >= 1 && g.prog->at == "gate 1" && glm::distance(g.player.position, gate) < 0.05f && g.hud.find("CHECKPOINT") != std::string::npos,
        fmt("checkpoints: in the endless world a found gate is the continue point; a death comes back to it (%d gates, at '%s', %.3f m off, hud '%s')", g.wins, g.prog->at.c_str(), glm::distance(g.player.position, gate), g.hud.c_str()));
  g.free_all();
  std::filesystem::remove(user_file("levels.json"), ec);
}
