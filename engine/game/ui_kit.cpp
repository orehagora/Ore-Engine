#include "ui_kit.h"
#include "achievements.h"
#include "game.h"
#include "units/failure_policy.h"
#include "gd.h"
#include "hud.h"
#include "doomer_ui.h"
#include "library.h"
#include "sandbox.h"
#include "top_down.h"
#include "tactical.h"
#include "relay.h"
#include "guns.h"
#include "match.h"
#include "clock.h"
#include "race.h"
#include "versus.h"
#include "economy.h"
#include "pack.h"
#include "towers.h"
#include "combat.h"
#include "traverse.h"
#include <optional>
#include <stb_image.h>
#include <SDL3/SDL_scancode.h>
#include <glm/gtc/matrix_transform.hpp>
#include <map>
#include <mutex>
#include <tuple>
using nlohmann::json;

glm::mat4 camera(const Game& g); // main.cpp

// ---------- drawing pieces (Silkscreen, the sandbox HUD's font; hud.cpp draws the glyphs) ----------
static glm::vec4 col(const json& j, const char* k, const std::string& fb) { return glm::vec4(hex_colour(j.is_object() && j.contains(k) && j[k].is_string() ? j[k].get<std::string>() : fb), 1); }
static const glm::vec4 GOLD(1, 0.914f, 0.627f, 1), GREY(0.48f, 0.455f, 0.4f, 1), INK(0.91f, 0.88f, 0.78f, 1);

void Ui::fill(UiCanvas& cv, float x, float y, float w, float h, glm::vec4 c) { hud_put_fill(cv.px, cv.w, cv.h, x, y, w, h, c); }

void Ui::panel(UiCanvas& cv, float x, float y, float w, float h) {
  fill(cv, x, y, w, h, {0.07f, 0.06f, 0.08f, 0.9f});
  glm::vec4 e(0.541f, 0.478f, 0.353f, 1);
  fill(cv, x, y, w, 1, e), fill(cv, x, y + h - 1, w, 1, e), fill(cv, x, y, 1, h, e), fill(cv, x + w - 1, y, 1, h, e);
}

float Ui::text_w(const Game&, const std::string& t, int size) { return hud_text_w(size, t); }

std::string Ui::fit_words(const Game& g, const std::string& t, float wmax, int size) {
  auto join = [](const std::vector<std::string>& w) { std::string s; for (auto& x : w) s += (s.empty() ? "" : " ") + x; return s; };
  std::vector<std::string> w;
  for (size_t i = 0, j; i < t.size(); i = j + 1) { j = t.find(' ', i); if (j == std::string::npos) j = t.size(); if (j > i) w.push_back(t.substr(i, j - i)); }
  if (text_w(g, t, size) <= wmax || w.empty()) return t;
  const bool number = t.find_first_of("0123456789") != std::string::npos;
  if (number) {
    for (auto& x : w) if (x.size() > 2 && x.find_first_of("0123456789") == std::string::npos) x = x.substr(0, 2);
    return join(w);
  }
  while (w.size() > 1 && text_w(g, join(w), size) > wmax) w.pop_back();
  return join(w);
}

float Ui::text(UiCanvas& cv, float x, float y, const std::string& t, glm::vec4 c, int size, int align, float w) {
  float tw = hud_text_w(size, t);
  hud_put_text(cv.px, cv.w, cv.h, size, x + (align == 1 ? floorf((w - tw) / 2) : align == 2 ? w - tw : 0), y, c, t, 2);
  return tw;
}

void Ui::bar(UiCanvas& cv, float x, float y, float w, float h, float part, glm::vec4 c, const std::string& label) {
  if (!label.empty()) x += text(cv, x, y + floorf((h - hud_text_h(8)) / 2), label) + 3;
  fill(cv, x, y, w, h, {0, 0, 0, 0.75f});
  fill(cv, x + 1, y + 1, roundf((w - 2) * std::clamp(part, 0.0f, 1.0f)), h - 2, c);
}

static const Icon* icon_of(const std::string& shape, const json& colours) {
  static const json shapes = Lib::read("res://game/sandbox/items.json", Json::object())["shapes"].is_object() ? json::parse(Lib::read("res://game/sandbox/items.json", Json::object())["shapes"].dump()) : json::object();
  static std::map<std::string, Icon> cache;
  json c = colours.is_object() ? colours : json{{"a", "#e8c040"}, {"h", "#fff4b0"}, {"d", "#8a6a20"}, {"b", "#6a4a20"}};
  std::string key = shape + c.dump();
  if (auto it = cache.find(key); it != cache.end()) return &it->second;
  if (!shapes.contains(shape)) return nullptr;
  return &(cache[key] = Sandbox::_shape_icon(Json::parse(shapes[shape].dump()), Json::parse(c.dump())));
}

void Ui::icon(UiCanvas& cv, const std::string& shape, float x, float y, const json& colours, float alpha) {
  if (const Icon* ic = shape.empty() ? nullptr : icon_of(shape, colours)) hud_put_rgba(cv.px, cv.w, cv.h, ic->rgba.data(), 16, 16, x, y, alpha);
}

void Ui::counter(UiCanvas& cv, float x, float y, const std::string& shape, const std::string& value, glm::vec4 c) {
  if (!shape.empty()) icon(cv, shape, x, y), x += 17;
  text(cv, x, y + 4, value, c);
}

static int draw_choices(UiCanvas* cv, float x, float y, float cw, float ch,
                        const std::vector<Ui::MenuItem>& items, int cols, int sel, glm::vec2 at,
                        const glm::vec3* accent) {
  using namespace Ui;
  cols = std::max(1, cols);
  int hit = -1;
  for (int i = 0; i < (int)items.size(); i++) {
    const MenuItem& m = items[i];
    float cx = x + i % cols * (cw + 1), cy = y + i / cols * (ch + 1);
    bool over = at.x >= cx && at.y >= cy && at.x < cx + cw && at.y < cy + ch;
    if (over) hit = i;
    if (!cv) continue;
    if (accent) {
      hud_menu_button(cv->g, cv->px, cv->w, cv->h, {cx, cy, cw, ch}, *accent,
                      m.on && (i == sel || over), false);
    } else {
      fill(*cv, cx, cy, cw, ch, over && m.on ? glm::vec4(1, 1, 1, 0.14f) : glm::vec4(0, 0, 0, 0.45f));
      if (i == sel) fill(*cv, cx, cy, cw, 1, GOLD), fill(*cv, cx, cy + ch - 1, cw, 1, GOLD), fill(*cv, cx, cy, 1, ch, GOLD), fill(*cv, cx + cw - 1, cy, 1, ch, GOLD);
    }
    float tx = cx + 2;
    if (!m.icon.empty()) icon(*cv, m.icon, cx + 2, cy + floorf((ch - 16) / 2), m.colours, m.on ? 1.0f : 0.4f), tx += 18;
    if (m.n > 1) text(*cv, cx + 2, cy + ch - 9, std::to_string(m.n), glm::vec4(1), 8, 2, 16);
    glm::vec4 c = !m.on ? GREY : i == sel ? (accent ? glm::vec4(*accent, 1) : GOLD) : INK;
    float ty = cy + floorf((ch - hud_text_h(8)) / 2);
    if (cols == 1 || m.icon.empty()) text(*cv, tx, ty, m.text, c);
    if (!m.right.empty()) text(*cv, cx, ty, m.right, c, 8, 2, cw - 3);
  }
  return hit;
}

int Ui::menu(UiCanvas* cv, float x, float y, float cw, float ch, const std::vector<MenuItem>& items, int cols, int sel, glm::vec2 at) {
  return draw_choices(cv, x, y, cw, ch, items, cols, sel, at, nullptr);
}

int Ui::menu_move(int sel, int n, int cols, int dx, int dy) {
  if (n <= 0) return 0;
  cols = std::max(1, cols);
  int s = sel + dx + dy * cols;
  return s < 0 || s >= n ? sel : s;
}

static std::vector<std::string> wrap(const std::string& t, float w, int size = 8) {
  std::vector<std::string> out;
  for (auto& para : split(t, "\n")) {
    out.push_back("");
    for (auto& word : split(para, " ")) {
      std::string& l = out.back();
      if (!l.empty() && hud_text_w(size, l + " " + word) > w) out.push_back(word);
      else l += (l.empty() ? "" : " ") + word;
    }
  }
  return out;
}

void Ui::text_box(UiCanvas& cv, float x, float y, float w, float h, const std::string& t, int size) {
  panel(cv, x, y, w, h);
  float lh = (float)hud_text_h(size) + 2;
  float ty = y + 4;
  for (auto& l : wrap(t, w - 8, size))
    if (ty + lh <= y + h) text(cv, x + 4, ty, l, glm::vec4(1), size), ty += lh;
}

// ---------- state ----------
namespace {
struct VerbE { Ui::Verb run; Ui::Serves serves; };
std::map<std::string, VerbE>& verbs() { static std::map<std::string, VerbE> v; return v; }
std::vector<std::function<bool(const Game&, const std::string&, double&)>>& sources() { static std::vector<std::function<bool(const Game&, const std::string&, double&)>> s; return s; }
std::vector<std::function<void(Game&)>>& resets() { static std::vector<std::function<void(Game&)>> r; return r; }
std::vector<std::function<bool(Game&, const std::string&, double)>>& sinks() { static std::vector<std::function<bool(Game&, const std::string&, double)>> s; return s; }
}
namespace { std::vector<Ui::Mod>& mods() { static std::vector<Ui::Mod> m; return m; } }
void Ui::mod(Mod m) { mods().push_back(m); }
void Ui::sink(std::function<bool(Game&, const std::string&, double)> f) { sinks().push_back(f); }
void Ui::verb(const std::string& name, Verb run, Serves serves) { verbs()[name] = {run, serves}; }
void Ui::source(std::function<bool(const Game&, const std::string&, double&)> f) { sources().push_back(f); }
void Ui::on_restart(std::function<void(Game&)> f) { resets().push_back(f); }

UiState& Ui::of(Game& g) {
  if (!g.ui) g.ui = std::make_shared<UiState>();
  return *g.ui;
}

void Ui::load(Game& g) {
  g.ui = nullptr;
  const auto spec = g.rec.find("ui"), timer = g.rec.find("timer_hud");
  const bool has_ui = spec != g.rec.end() && spec->is_object();
  const bool has_timer = timer != g.rec.end() && timer->is_object();
  const auto currency = g.rec.find("currency_hud");
  const bool has_currency = currency != g.rec.end() && currency->is_object() && currency->value("enabled", true);
  if (!has_ui && !has_timer && !has_currency) return;
  UiState& u = of(g);
  if (has_ui) u.spec = *spec;
  u.vars = u.spec.value("vars", json::object());
  u.screen = u.spec.value("screen", false);
  if (u.screen) g.fp = false; // no mouse look; the follow camera's body is not drawn (Game::draw)
  if (u.screen && !g.rec.contains("cam")) g.rec["cam"] = {{"offset", {0, 4, 6.5}}}; // the camera() a third-person view reads
  for (auto& m : mods()) if (m.load) m.load(g); // the bases on the screen read their record keys
  icon_of("heart", nullptr); // items.json read now, behind the loading screen, not on the first drawn frame
}

double Ui::value(const Game& g, const std::string& name) {
  if (g.ui && g.ui->vars.contains(name) && g.ui->vars[name].is_number()) return g.ui->vars[name].get<double>();
  double v = 0;
  for (auto& s : sources())
    if (s(g, name, v)) return v;
  if (name == "time") return g.ui ? g.ui->clock : 0;
  if (name == "wins") return g.wins;
  if (name == "discoveries") return g.discoveries;
  if (g.box && name == "hp") return g.box->life.hp;
  if (g.box && name == "hunger") return g.box->life.hunger;
  if (g.box && name == "level") return g.box->life.level();
  return 0;
}

void Ui::set(Game& g, const std::string& name, double v) {
  for (auto& s : sinks())
    if (s(g, name, v)) return;
  of(g).vars[name] = v;
}

bool Ui::can(const Game& g, const json& need) {
  if (need.is_object())
    for (auto& [k, n] : need.items())
      if (n.is_number() && value(g, k) < n.get<double>()) return false;
  return true;
}

static std::vector<std::string> words(const json& a) { return a.is_string() ? split(a.get<std::string>(), " ") : std::vector<std::string>{}; }
static double num_of(const std::vector<std::string>& w, size_t i, double fb = 1) { return w.size() > i ? atof(w[i].c_str()) : fb; }

void Ui::act(Game& g, const json& what) {
  if (what.is_array()) {
    for (auto& a : what) act(g, a);
    return;
  }
  if (what.is_object()) { // {"verb": "arg"}: the same as "verb arg" (a dialogue line's {"quest": id})
    for (auto& [k, v] : what.items()) act(g, k + " " + (v.is_string() ? v.get<std::string>() : v.dump()));
    return;
  }
  std::vector<std::string> w = words(what);
  if (w.empty()) return;
  const std::string& v = w[0];
  if (v == "add" && w.size() > 1) set(g, w[1], value(g, w[1]) + num_of(w, 2));
  else if (v == "set" && w.size() > 1) set(g, w[1], num_of(w, 2, 0));
  else if (v == "say") open(g, {"", what.get<std::string>().substr(4), std::vector<Ui::MenuItem>{Ui::MenuItem{"OK"}}, 1, 0, [](Game& g, int) { close(g); }, [](Game&, std::string& why) { return why = "read the message and go on", 0; }});
  else if (v == "close") close(g);
  else if (v == "win") g.wins++, g.sfx("level_clear"), g.happened("win", ""), game_over(g, "YOU WIN");
  else if (v == "lose") {
    if (Failure::terminal(g.rec)) g.sfx("game_over"), g.happened("game_over", ""), game_over(g, "GAME OVER");
  }
  else if (auto it = verbs().find(v); it != verbs().end()) it->second.run(g, w);
}

void Ui::pop(Game& g, glm::vec3 at, const std::string& t, glm::vec4 c, bool world) { of(g).pops.push_back({at, world, t, c, of(g).clock}); }

void Ui::open(Game& g, UiPanel p) {
  UiState& u = of(g);
  if (u.panels.empty() && g.fp && !g.ai && g.mouse) g.mouse(false); // the pointer free for the buttons
  u.panels.push_back(std::move(p));
  if (g.sfx) g.sfx("ui_select");
}

void Ui::close(Game& g) {
  if (!g.ui || g.ui->panels.empty()) return;
  g.ui->panels.pop_back();
  if (g.ui->panels.empty() && g.fp && !g.ai && g.mouse) g.mouse(true);
  if (g.sfx) g.sfx("ui_back");
}

std::string Ui::num(double v) {
  char b[48];
  static const char* SUF[] = {"M", "B", "T", "Qa", "Qi", "Sx", "Sp", "Oc", "No", "Dc"};
  double a = fabs(v);
  if (a >= 1e6 && a < 1e36) {
    int k = 0;
    while (a >= 1e9 && k < 9) a /= 1e3, v /= 1e3, k++;
    snprintf(b, sizeof b, "%.2f%s", v / 1e6, SUF[k]);
  } else if (a >= 1e36) snprintf(b, sizeof b, "%.2e", v);
  else snprintf(b, sizeof b, fabs(v - round(v)) < 0.01 ? "%.0f" : "%.1f", v);
  return b;
}
static std::string nice(double v) { return Ui::num(v); }

static const json* result_config(const Game& g, std::string_view source) {
  const auto cfg = g.rec.find("results_screen");
  if (cfg == g.rec.end() || !cfg->is_object() || cfg->value("source", "stage") != source) return nullptr;
  return &*cfg;
}

bool Ui::results_enabled(const Game& g, const char* source) {
  return result_config(g, source) != nullptr;
}

static std::string result_value(const json& value, const std::string& format) {
  if (value.is_string()) return value.get<std::string>();
  if (!value.is_number()) return "";
  const double number = value.get<double>();
  if (format == "time") {
    const auto centis = static_cast<int>(std::clamp(round(number * 100), 0.0, 35999999.0));
    char shown[24];
    snprintf(shown, sizeof shown, "%d:%02d.%02d", centis / 6000, centis / 100 % 60, centis % 100);
    return shown;
  }
  return Ui::num(number) + (format == "percent" ? "%" : "");
}

std::string Ui::result_lines(const Game& g, const char* source, const json& metrics) {
  const auto cfg = result_config(g, source);
  if (!cfg) return "";
  const auto fields = cfg->find("fields");
  if (fields == cfg->end() || !fields->is_array()) return "";
  std::string lines;
  for (const auto& field : *fields) {
    if (!field.is_string() && !field.is_object()) continue;
    const std::string key = field.is_string() ? field.get<std::string>() : field.value("key", "");
    const auto entry = metrics.find(key);
    if (entry == metrics.end()) continue;
    const std::string label = field.is_object() ? field.value("label", "") : "";
    const std::string format = field.is_object() ? field.value("format", "") : "";
    const std::string displayed = result_value(*entry, format);
    if (displayed.empty()) continue;
    if (!lines.empty()) lines += "\n";
    lines += (label.empty() ? to_upper(replace_all(key, "_", " ")) : label) + " " + displayed;
  }
  return lines;
}

void Ui::result_panel(Game& g, const std::string& title, const std::string& lines, const std::string& action,
                      std::function<void(Game&)> on_continue) {
  result_panel(g, title, lines, std::vector<std::string>{action}, 0, [go = std::move(on_continue)](Game& g, int) { go(g); });
}

void Ui::result_panel(Game& g, const std::string& title, const std::string& lines, const std::vector<std::string>& actions,
                      int bot_pick, std::function<void(Game&, int)> on_pick) {
  of(g).panels.clear();
  std::vector<MenuItem> items;
  for (const auto& action : actions) items.push_back(MenuItem{action});
  const int pick = std::clamp(bot_pick, 0, std::max(0, (int)actions.size() - 1));
  const std::string chosen = actions.empty() ? "" : to_lower(actions[pick]);
  open(g, {title, lines, items, std::max(1, (int)items.size()), 0, std::move(on_pick),
           [pick, chosen](Game&, std::string& why) { why = "read the result and choose " + chosen; return pick; }});
}

static json score_metrics(const Game& g) {
  json data = {{"time", g.human_s + g.bot_s}, {"score", Ui::value(g, "score")}};
  if (g.speedrun_timer_enabled()) data["speedrun_time"] = g.speedrun_time_text();
  if (g.arena) {
    const auto count = [&](const char* stat) {
      const auto it = g.arena->stats.find(stat);
      double number = 0;
      if (it != g.arena->stats.end() && it->is_object())
        for (const auto& v : *it)
          if (v.is_number()) number += v.get<double>();
      return number;
    };
    data["kills"] = count("killed");
    data["items"] = count("got");
    data["deaths"] = g.arena->life.deaths + g.falls + (g.trav ? g.trav->falls : 0);
  }
  if (g.pack) data["money"] = g.pack->money;
  return data;
}

bool Ui::showing_stage_results(const Game& g) {
  return g.state == "win" && g.flag("results_open") && g.ui && !g.ui->panels.empty();
}

bool Ui::stage_results(Game& g, float delta) {
  if (g.flag("results_acknowledged")) return false;
  if (!showing_stage_results(g)) {
    const char* source = g.race && result_config(g, "race") ? "race" :
                         g.versus && result_config(g, "versus") ? "versus" : "stage";
    if (!result_config(g, source)) return false;
    json data = score_metrics(g);
    std::string title = "STAGE RESULTS";
    if (std::string_view(source) == "race" && !g.race->racers.empty()) {
      const auto& player = g.race->racers.front();
      data["place"] = player.place, data["time"] = player.time;
      if (player.best > 0) data["best_lap"] = player.best;
      if (g.race->spec.contains("finish_prizes"))
        data["score"] = value(g, "race_score"), data["reward"] = value(g, "race_reward");
      if (g.race->spec.contains("medals")) {
        const auto& medals = g.race->spec["medals"];
        const int i = (int)value(g, "race_medal");
        data["medal"] = i >= 0 && i < (int)medals.size() ? medals[i].value("label", "") : "NONE";
        data["best"] = value(g, "race_best");
      }
      title = "RACE RESULTS";
    }
    if (std::string_view(source) == "versus") {
      data["rounds_won"] = g.versus->f[0].rounds, data["rounds_lost"] = g.versus->f[1].rounds;
      title = "BOUT WON";
    }
    const std::string lines = result_lines(g, source, data);
    if (lines.empty()) return false;
    g.set_flag("results_open");
    result_panel(g, title, lines, "CONTINUE", [](Game& g) {
      close(g);
      g.set_flag("results_open", false);
      g.set_flag("results_acknowledged");
    });
    g.ui->bot_t = 0;
  }
  play(g, delta);
  return true;
}

void Ui::game_over(Game& g, const std::string& title) {
  std::string lines;
  if (g.ui && g.ui->mods.contains("rhythm") && result_config(g, "rhythm")) {
    json data = json::object();
    for (const char* key : {"score", "maxcombo", "perfect", "great", "good", "misses", "accuracy"}) data[key] = value(g, key);
    constexpr const char* grade[] = {"C", "B", "A", "S"};
    data["grade"] = grade[std::clamp((int)value(g, "rank"), 0, 3)];
    lines = result_lines(g, "rhythm", data);
  }
  if (lines.empty())
    for (auto& n : of(g).spec.value("end", json::array()))
      if (n.is_string()) lines += (lines.empty() ? "" : "\n") + to_upper(n.get<std::string>()) + ": " + nice(value(g, n));
  result_panel(g, title, lines, "PLAY AGAIN", [](Game& g) { restart(g); });
  if (art_rect(g, "game_over", "", 320, 240).z > 0) g.ui->panels.back().art = "game_over"; // the record's results picture
}

void Ui::restart(Game& g) { restart(g, json::object()); }

void Ui::restart(Game& g, const json& starting_vars) {
  UiState& u = of(g);
  u.vars = u.spec.value("vars", json::object()), u.clock = 0, u.sel = 0, u.pops.clear(), u.fired.clear(), u.since.clear();
  if (starting_vars.is_object()) u.vars.update(starting_vars);
  while (!u.panels.empty()) close(g);
  g.player.position = v3(g.rec.value("start", json{0, 0, 0})), g.player.velocity = glm::vec3(0);
  for (auto& r : resets()) r(g);
  for (auto& m : mods()) if (m.load) m.load(g);
}

// The menu the keys, the mouse and the auto-player work on now: the top panel's, else screen mode's.
struct Cur { std::vector<Ui::MenuItem> items; int cols = 1; int* sel = nullptr; json spec; };
static Cur current(Game& g) {
  Cur c;
  UiState& u = *g.ui;
  if (!u.panels.empty()) return c.items = u.panels.back().items, c.cols = u.panels.back().cols, c.sel = &u.panels.back().sel, c;
  if (!u.screen) return c;
  c.spec = u.spec.value("menu", json::object());
  c.cols = c.spec.value("cols", 1), c.sel = &u.sel;
  for (auto& m : c.spec.value("items", json::array())) {
    Ui::MenuItem it{m.value("text", ""), m.value("right", ""), m.value("icon", "")};
    it.colours = m.value("colours", json());
    it.on = Ui::can(g, m.value("need", json::object())) && Ui::can(g, m.value("cost", json::object()));
    c.items.push_back(it);
  }
  return c;
}

static void choose(Game& g, int i) {
  UiState& u = *g.ui;
  if (!u.panels.empty()) {
    UiPanel& p = u.panels.back();
    if (i < 0 || i >= (int)p.items.size()) return;
    if (!p.items[i].on) return g.sfx("ui_denied");
    p.sel = i;
    auto pick = p.pick; // the panel may close itself
    if (pick) pick(g, i);
    return;
  }
  json items = u.spec.value("menu", json::object()).value("items", json::array());
  if (i < 0 || i >= (int)items.size()) return;
  const json& m = items[i];
  json cost = m.value("cost", json::object());
  if (!Ui::can(g, m.value("need", json::object())) || !Ui::can(g, cost)) return g.sfx("ui_denied");
  u.sel = i;
  for (auto& [k, n] : cost.items()) Ui::set(g, k, Ui::value(g, k) - n.get<double>());
  g.sfx("ui_select");
  Ui::act(g, m.value("do", json()));
}

namespace {
struct ShopGroup { const char* key; const char* label; const char* compact; };
constexpr ShopGroup shop_groups[] = {{"sidearm", "SIDEARMS", "SIDE"}, {"smg", "SMGS", "SMGS"}, {"shotgun", "SHOTGUNS", "SHOT"},
                                    {"rifle", "RIFLES", "RIFLES"}, {"marksman", "MARKSMAN", "SCOPED"},
                                    {"heavy", "HEAVY", "HEAVY"}, {"shield", "ARMOUR", "ARMOUR"}};
constexpr int shop_group_count = (int)std::size(shop_groups);

bool shop_panel(const Game& g, const UiPanel& panel) {
  return g.tactical_hub() && panel.title == "BUY" && g.tac->spec.value("hub", false);
}

int shop_category(const Game& g) {
  return std::clamp(g.ui->vars.value("tactical_shop_category", 3), 0, shop_group_count - 1);
}

std::vector<int> shop_slots(const Game& g, int category) {
  std::vector<int> slots;
  const auto& guns = g.tac->spec.at("buy");
  if (std::string_view(shop_groups[category].key) == "shield") {
    for (int i = 0; i < (int)g.tac->spec.at("shields").size(); ++i) slots.push_back((int)guns.size() + 1 + i);
  } else {
    for (int i = 0; i < (int)guns.size(); ++i)
      if (guns[i].value("tier", "") == shop_groups[category].key) slots.push_back(i + 1);
  }
  return slots;
}

int shop_columns(size_t items) { return items > 4 ? 3 : 2; }

void select_shop_tab(Game& g, UiPanel& panel, int category) {
  const auto slots = shop_slots(g, category);
  if (slots.empty()) return;
  g.ui->vars["tactical_shop_category"] = category;
  panel.sel = slots.front();
  g.sfx("ui_move");
}

int ability_start(const Game& g) {
  return 1 + (int)g.tac->spec.at("buy").size() + (int)g.tac->spec.at("shields").size();
}

int cs_guns(const Game& g) {
  const int me = g.match ? g.match->my_seat() : -1;
  int n = 0;
  for (const auto& row : g.tac->spec.at("buy")) {
    const std::string sd = row.value("side", "");
    n += sd.empty() || me < 0 || sd[0] == g.tac->side_of(g, me);
  }
  return n;
}

void move_shop_focus(Game& g, UiPanel& panel, int dx, int dy) {
  if (g.tac->spec.contains("shop_grid")) {
    const int ng = cs_guns(g), n = (int)panel.items.size(), cols = g.tac->spec["shop_grid"].value("cols", 3);
    if (panel.sel >= 1 && panel.sel <= ng) {
      const int i = panel.sel - 1;
      if (dy > 0 && i + cols >= ng && n > ng + 1) panel.sel = ng + 1;
      else panel.sel = 1 + Ui::menu_move(i, ng, cols, dx, dy);
    } else if (panel.sel > ng) {
      if (dy < 0) panel.sel = ng;
      else if (dx) panel.sel = std::clamp(panel.sel + dx, ng + 1, n - 1);
    } else panel.sel = 1;
    return;
  }
  const auto slots = shop_slots(g, shop_category(g));
  if (slots.empty()) return;
  const int first_ability = ability_start(g), abilities = (int)panel.items.size() - first_ability;
  if (panel.sel >= first_ability) {
    if (dy < 0) panel.sel = slots.back();
    else if (dx) panel.sel = first_ability + std::clamp(panel.sel - first_ability + dx, 0, abilities - 1);
  } else {
    const auto selected = std::find(slots.begin(), slots.end(), panel.sel);
    const int previous = selected == slots.end() ? 0 : (int)(selected - slots.begin());
    const int columns = shop_columns(slots.size());
    if (dy > 0 && previous + columns >= (int)slots.size() && abilities > 0) panel.sel = first_ability;
    else panel.sel = slots[Ui::menu_move(previous, (int)slots.size(), columns, dx, dy)];
  }
}
} // namespace

// The auto-player's press on screen mode's menu: the item whose actions serve the achievement aimed at most.
static int bot_screen(Game& g, std::string& why) {
  std::string aim = Ach::aim(g);
  json items = g.ui->spec.value("menu", json::object()).value("items", json::array());
  Cur c = current(g);
  int best = -1, score = 0;
  for (int i = 0; i < (int)items.size(); i++) {
    if (!c.items[i].on) continue;
    json d = items[i].value("do", json());
    int s = items[i].value("bot", false) ? 1 : 0;
    for (auto& a : d.is_array() ? d : json::array({d})) {
      std::vector<std::string> w = words(a);
      if (w.empty()) continue;
      if (w[0] == "add" && w.size() > 1 && aim == "/vars/" + w[1] && num_of(w, 2) > 0) s = std::max(s, 3);
      else if (auto it = verbs().find(w[0]); it != verbs().end() && it->second.serves) s = std::max(s, it->second.serves(g, w, aim));
    }
    if (s > score) score = s, best = i;
  }
  if (best < 0) // nothing serves the aim: the first item it may press
    for (int i = 0; i < (int)c.items.size() && best < 0; i++)
      if (c.items[i].on) best = i;
  why = best < 0 ? "wait: no button can be pressed now" : "press " + c.items[best].text + (score >= 2 ? " (it brings the goal closer)" : "");
  return best;
}

bool Ui::play(Game& g, float delta) {
  if (!g.ui || g.pause_on) return false;
  UiState& u = *g.ui;
  const bool active = g.state == "play" && !Ach::showing_list(g);
  if (active) {
    u.clock += delta;
    std::erase_if(u.pops, [&](const UiState::Pop& p) { return u.clock - p.t > 1.0; });
    json hud = u.spec.value("hud", json::array());
    for (int i = 0; i < (int)hud.size(); i++) {
      if (hud[i].value("kind", "") != "timer" || !hud[i].contains("down") || u.fired.count(i)) continue;
      const std::string after = hud[i].value("after", "");
      if (!after.empty() && !g.flag(after)) continue;
      const double start = after.empty() ? 0 : u.since.try_emplace(after, u.clock).first->second;
      if (u.clock - start < hud[i]["down"].get<double>()) continue;
      if (hud[i].value("on_zero", "") == "death") {
        if (after.empty()) u.fired.insert(i);
        u.since.erase(after);
        g.happened("timer_zero", "death");
        if (g.relay) g.relay->die(g);
        else restart(g);
        break;
      }
      u.fired.insert(i), act(g, hud[i].value("then", json()));
    }
  }
  if (!u.panels.empty() && u.panels.back().refresh) u.panels.back().refresh(g, u.panels.back());
  if (active && u.panels.empty()) for (auto& m : mods()) if (m.step) m.step(g, delta);
  if (!u.screen && u.panels.empty()) return false;
  Cur c = current(g);
  int n = (int)c.items.size();
  if (!g.ai && !g.typing && g.keys) {
    const uint8_t* k = g.keys;
    bool now[5] = {k[SDL_SCANCODE_W] || k[SDL_SCANCODE_UP], k[SDL_SCANCODE_S] || k[SDL_SCANCODE_DOWN], k[SDL_SCANCODE_A] || k[SDL_SCANCODE_LEFT], k[SDL_SCANCODE_D] || k[SDL_SCANCODE_RIGHT]};
    int dx[4] = {0, 0, -1, 1}, dy[4] = {-1, 1, 0, 0};
    const bool shop = !u.panels.empty() && shop_panel(g, u.panels.back());
    for (int i = 0; i < 4; i++)
      if (now[i] && !u.held[i] && c.sel) {
        if (shop) move_shop_focus(g, u.panels.back(), dx[i], dy[i]);
        else *c.sel = menu_move(*c.sel, n, c.cols, dx[i], dy[i]);
        g.sfx("ui_move");
      }
    if (shop && !g.tac->spec.contains("shop_grid")) {
      const int keys[] = {SDL_SCANCODE_Q, SDL_SCANCODE_E};
      for (int i = 0; i < 2; ++i) {
        if (k[keys[i]] && !u.held[4 + i]) {
          const int next = (shop_category(g) + (i == 0 ? shop_group_count - 1 : 1)) % shop_group_count;
          select_shop_tab(g, u.panels.back(), next);
        }
        u.held[4 + i] = k[keys[i]] != 0;
      }
    }
    std::copy(now, now + 4, u.held);
  }
  if (!g.ai && g.accept && c.sel) choose(g, *c.sel);
  if (g.ai && (u.bot_t += delta) >= u.spec.value("bot_every", 0.35)) {
    u.bot_t = 0;
    int i = !u.panels.empty() ? (u.panels.back().bot ? u.panels.back().bot(g, u.why) : -1) : u.goal.empty() ? bot_screen(g, u.why) : -1; // a base's own goal: it plays itself (its Mod::step)
    if (i >= 0) choose(g, i);
  }
  return true;
}

bool Ui::wants_mouse(const Game& g) { return showing_stage_results(g) || (g.ui && g.state == "play" && (g.ui->screen || !g.ui->panels.empty())); }

// One walk over the ui's rects for a picture (cv) or a click (cv null): the item under `at`.
struct Hit { int i = -1; bool panel = false; };
static glm::vec4 g_panel_rect(0); // the last panel laid out (x, y, w, h): Ui::panel_fit
static bool agent_panel(const Game& g, const UiPanel& p) {
  return g.tac && g.tac->phase == "select" && p.title == "AGENT SELECT";
}

struct AgentLayout {
  float margin, top, bust, detail_x, sidebar_x, sidebar_w, roster_y, roster_w, roster_h;
  int columns, rows, capacity, first, last;
  AgentLayout(int w, int h, int count, int cols, int selected) :
    margin(floorf(w * 0.05f)), top(floorf(h * 0.22f)), bust(floorf(h * 0.39f)),
    detail_x(margin + bust + floorf(w * 0.025f)), sidebar_x(floorf(w * 0.72f)),
    sidebar_w(w - margin - sidebar_x), roster_y(floorf(h * 0.64f)),
    roster_w(w - 2 * margin), roster_h(floorf(h * 0.32f)), columns(std::max(1, cols)),
    rows(std::clamp((count + columns - 1) / columns, 1, 2)), capacity(columns * rows),
    first(std::clamp(selected, 0, std::max(0, count - 1)) / capacity * capacity),
    last(std::min(first + capacity, count)) {}
  glm::vec4 card(int i) const { return tile(i - first, columns, rows); }
  glm::vec4 tile(int i, int cols, int rows) const {
    float step_x = roster_w / cols, step_y = roster_h / rows;
    return {margin + (i % cols) * step_x, roster_y + (i / cols) * step_y, step_x - 3, step_y - 2};
  }
  glm::vec4 lock_in() const { return {sidebar_x, top + bust * 0.76f, sidebar_w, bust * 0.24f}; }
  glm::vec4 page_button(int direction) const {
    float size = floorf(top * 0.4f);
    return {margin + roster_w - (direction < 0 ? 2 * size + 3 : size), floorf(top * 0.225f), size, size};
  }
};

static bool agent_hit(glm::vec4 box, glm::vec2 at) {
  return at.x >= box.x && at.x < box.x + box.z && at.y >= box.y && at.y < box.y + box.w;
}

static void shop_icon(UiCanvas& cv, const std::string& path, glm::vec4 bounds, float alpha, const std::string& sheet = "") {
  if (path.empty() || bounds.z < 1 || bounds.w < 1) return;
  struct Image { int w = 0, h = 0; std::vector<uint8_t> pixels; };
  static std::map<std::string, Image> images;
  auto [cached, added] = images.try_emplace(path + "|" + sheet);
  auto& img = cached->second;
  if (added) {
    if (auto* raw = stbi_load(res_path(path).c_str(), &img.w, &img.h, nullptr, 4)) {
      img.pixels.assign(raw, raw + (size_t)img.w * img.h * 4);
      stbi_image_free(raw);
      if (path.find("/ore-tactical/shop/") == std::string::npos && path.find("/icons/ability/") == std::string::npos) // coloured art keeps its colours
        for (size_t i = 0; i < img.pixels.size(); i += 4)
          img.pixels[i] = img.pixels[i + 1] = img.pixels[i + 2] = 246;
      int sw = 0, sh = 0; // D7: the gun's sheet (its body, the top three quarters) through the white silhouette
      if (auto* tex = sheet.empty() ? nullptr : stbi_load(res_path(sheet).c_str(), &sw, &sh, nullptr, 4)) {
        for (int y = 0; y < img.h; y++)
          for (int x = 0; x < img.w; x++) {
            uint8_t* p = &img.pixels[((size_t)y * img.w + x) * 4];
            const uint8_t* t = tex + ((size_t)(y * sh * 3 / 4 / img.h) * sw + x * sw / img.w) * 4;
            for (int c = 0; c < 3; c++) p[c] = (uint8_t)std::min(255, p[c] * t[c] * 2 / 255);
          }
        stbi_image_free(tex);
      }
    }
  }
  if (img.pixels.empty()) return;
  const float scale = std::min(bounds.z / img.w, bounds.w / img.h);
  const int width = std::max(1, (int)floorf(img.w * scale)), height = std::max(1, (int)floorf(img.h * scale));
  std::vector<uint8_t> pixels((size_t)width * height * 4);
  for (int row = 0; row < height; ++row)
    for (int col = 0; col < width; ++col) {
      const size_t src = ((size_t)(row * img.h / height) * img.w + col * img.w / width) * 4;
      const size_t dst = ((size_t)row * width + col) * 4;
      std::copy_n(img.pixels.data() + src, 4, pixels.data() + dst);
    }
  hud_put_rgba(cv.px, cv.w, cv.h, pixels.data(), width, height,
               floorf(bounds.x + (bounds.z - width) / 2), floorf(bounds.y + (bounds.w - height) / 2), alpha);
}

static const json* art_of(const Game& g);
static Hit show_cs_shop(const Game& g, UiCanvas* cv, const UiPanel& panel, glm::vec2 at, int w, int h) {
  const json& spec = g.tac->spec;
  const int least = art_of(g) ? art_of(g)->value("min_px", 12) : 12, ng = cs_guns(g), count = (int)panel.items.size();
  const glm::vec4 cream(0.97f, 0.94f, 0.88f, 1), amber(1, 0.76f, 0.38f, 1), muted(0.65f, 0.65f, 0.72f, 1), red(1, 0.4f, 0.35f, 1), green(0.5f, 0.95f, 0.6f, 1);
  const json shorts = spec["shop_grid"].value("short", json::object());
  g_panel_rect = glm::vec4(0, 12, w, h - 14.0f);
  if (cv) Ui::art(*cv, "buy_menu");
  auto line = [&](glm::vec4 b, float y, const std::string& t, glm::vec4 c, int align = 1) {
    if (cv && !t.empty()) Ui::text(*cv, b.x + 4, y, Ui::fit_words(g, t, b.z - 8, least), c, least, align, b.z - 8);
  };
  const json grid = spec["shop_grid"].value("slots", json());
  const glm::vec4 row = Ui::art_rect(g, "buy_menu", "ARMOUR ROW", w, h);
  const bool own_slots = grid.is_array() && grid.size() == 2 && row.z > 0;
  auto slot_at = [&](int j) {
    if (!own_slots) return Ui::art_rect(g, "buy_menu", j ? "SLOT:" + std::to_string(j) : "SLOT", w, h);
    const int cols = std::max(1, grid[0].get<int>()), rows = std::max(1, grid[1].get<int>());
    if (j >= cols * rows) return glm::vec4(0);
    const float cw = row.z / cols, ch = row.w / rows;
    return glm::vec4(floorf(row.x + (j % cols) * cw) + 2, floorf(row.y + (j / cols) * ch) + 2, floorf(cw) - 4, floorf(ch) - 4);
  };
  const int seat = g.match->my_seat();
  const int coins = seat >= 0 && seat < (int)g.tac->money.size() ? (int)g.tac->money[seat] : 0;
  const bool shake = g.tac->clock - g.tac->buy_t < 8.0 / 60 && !g.tac->buy_ok;
  int hit = -1;
  const float th = (float)hud_text_h(least);
  auto cell = [&](glm::vec4 b, int index, bool slot) {
    if (b.z <= 0 || index >= count) return;
    const Ui::MenuItem& item = panel.items[index];
    const bool hover = agent_hit(b, at), sel = hover || index == panel.sel;
    if (hover) hit = index;
    if (sel && shake) b.x += (int)(g.tac->clock * 60) % 2 ? 4 : -4;
    if (!cv) return;
    if (slot && own_slots) Ui::panel(*cv, b.x, b.y, b.z, b.w);
    if (sel) Ui::fill(*cv, b.x, b.y, b.z, b.w, glm::vec4(0.36f, 0.27f, 0.12f, 0.55f)), Ui::fill(*cv, b.x, b.y + b.w - 2, b.z, 2, amber);
    std::string sheet;
    if (g.guns && item.icon.find("/shop/") != std::string::npos) {
      std::string id = item.icon.substr(item.icon.rfind('/') + 1);
      id = id.substr(0, id.rfind('.'));
      if (auto it = g.guns->kinds.find(id); it != g.guns->kinds.end()) sheet = it->second.sheet;
    }
    const bool owned = item.right == "OWNED" || item.right == "FULL";
    const float alpha = item.on || owned ? 1.0f : 0.42f;
    const glm::vec4 ink = sel && shake ? red : owned ? cream : item.on ? amber : muted;
    if (slot) {
      if (b.w - 2 * th - 12 >= 10) shop_icon(*cv, item.icon, {b.x + 4, b.y + 4, b.z - 8, b.w - 2 * th - 12}, alpha);
      const std::string sh = shorts.value(item.text, item.text);
      line(b, b.y + b.w - 2 * th - 7, sh, item.on || owned ? cream : muted);
      line(b, b.y + b.w - th - 4, owned ? "HAVE" : item.right, ink);
    } else {
      auto names = wrap(item.text, b.z - 8, least);
      if (names.size() > 2) names.resize(2);
      const float name_y = b.y + b.w - names.size() * (th + 3) - 1;
      line(b, b.y + 4, owned ? "HAVE" : item.right, ink, 2);
      shop_icon(*cv, item.icon, {b.x + 4, b.y + th + 7, b.z - 8, name_y - b.y - th - 9}, alpha, sheet);
      for (size_t k = 0; k < names.size(); k++) line(b, name_y + k * (th + 3), names[k], item.on || owned ? cream : muted, 0);
    }
  };
  for (int i = 0; i < ng; i++) cell(Ui::art_rect(g, "buy_menu", i ? "CELL:" + std::to_string(i) : "CELL", w, h), 1 + i, false);
  if (own_slots && cv) Ui::fill(*cv, row.x, row.y, row.z, row.w, glm::vec4(0.05f, 0.05f, 0.06f, 1));
  for (int j = 0; ng + 1 + j < count; j++) cell(slot_at(j), ng + 1 + j, true);
  if (const glm::vec4 c = Ui::art_rect(g, "buy_menu", "CURRENCY", w, h); c.z > 0 && cv) {
    const Ui::MenuItem* s = panel.sel > 0 && panel.sel < count ? &panel.items[panel.sel] : nullptr;
    const int price = s ? atoi(s->right.c_str()) : 0;
    const float step = std::max(th + 4, (c.w - 4) / 4);
    line(c, c.y + 2, "$" + std::to_string(coins) + (coins < spec.value("eco_below", 1500) ? "  ECO" : ""), amber);
    line(c, c.y + 2 + step, s ? s->text : "", cream);
    if (s && price > 0) line(c, c.y + 2 + 2 * step, "AFTER BUY $" + std::to_string(coins - price), coins >= price ? green : red);
    const int secs = std::max(0, (int)ceil(g.match->num("rounds", "freeze", 20) - g.match->t));
    if (g.tac->clock - g.tac->buy_t < spec.value("buy_flash_s", 0.6)) line(c, c.y + 2 + 3 * step, g.tac->buy_ok ? "BOUGHT" : "NOT ENOUGH $", g.tac->buy_ok ? green : red);
    else line(c, c.y + 2 + 3 * step, std::to_string(secs) + " S  " + g.key_name("buy") + " CLOSE", muted);
  }
  if (const glm::vec4 lo = Ui::art_rect(g, "buy_menu", "TEAM LOADOUTS", w, h); lo.z > 0 && cv && seat >= 0) {
    const Tac& tc = *g.tac;
    int k = 0;
    for (int i = 0; i < (int)g.match->seats.size() && k < 5; i++) {
      const auto& st = g.match->seats[i];
      if (st.team != g.match->seats[seat].team) continue;
      const float y = lo.y + 2 + k++ * (lo.w - 4) / 5;
      std::string gun = i < (int)tc.gun_of.size() && !tc.gun_of[i].empty() ? tc.gun_of[i] : "";
      if (g.guns && g.guns->kinds.count(gun)) gun = g.guns->kinds.at(gun).name.empty() ? gun : g.guns->kinds.at(gun).name;
      line({lo.x, y, lo.z * 0.6f, 0}, y, to_upper(st.player ? "YOU" : st.name), st.player ? amber : cream, 0);
      line({lo.x + lo.z * 0.6f, y, lo.z * 0.4f, 0}, y, "$" + std::to_string(i < (int)tc.money.size() ? (int)tc.money[i] : 0), amber, 2);
      line(lo, y + th + 3, to_upper(gun.empty() ? "PISTOL" : gun) + (i < (int)tc.kit.size() && tc.kit[i] ? " KIT" : ""), muted, 0);
    }
  }
  return {hit, true};
}

static Hit show_shop(const Game& g, UiCanvas* cv, const UiPanel& panel, glm::vec2 at, int w, int h) {
  if (g.tac->spec.contains("shop_grid") && Ui::art_rect(g, "buy_menu", "CELL", w, h).z > 0) return show_cs_shop(g, cv, panel, at, w, h);
  const int category = shop_category(g);
  const auto items = shop_slots(g, category);
  const int columns = shop_columns(items.size());
  const int rows = std::max(1, ((int)items.size() + columns - 1) / columns);
  const int abilities = ability_start(g), count = (int)panel.items.size();
  float margin = 7, gap = 3, width = w - margin * 2;
  float tabs_y = 38, items_y = 56, footer_y = h - 58.0f, items_bottom = footer_y - 4, items_x = margin, items_w = width, tabs_x = margin, tabs_w = width;
  // the record's "buy_menu" picture (screen_art): the shop laid into its boxes (tabs in the armour row, guns in the grid, abilities in the bottom row)
  const glm::vec4 art_grid = Ui::art_rect(g, "buy_menu", "WEAPON GRID", w, h), art_row = Ui::art_rect(g, "buy_menu", "ABILITY BUY ROW", w, h);
  const glm::vec4 art_tabs = Ui::art_rect(g, "buy_menu", "ARMOUR ROW", w, h), art_cash = Ui::art_rect(g, "buy_menu", "CURRENCY", w, h);
  const bool art = art_grid.z > 0 && art_row.z > 0 && art_tabs.z > 0;
  if (art) {
    margin = art_row.x, width = art_row.z, items_x = art_grid.x, items_w = art_grid.z, items_y = art_grid.y, items_bottom = art_grid.y + art_grid.w;
    tabs_x = art_tabs.x, tabs_w = art_tabs.z, tabs_y = art_tabs.y + std::max(0.0f, floorf((art_tabs.w - 14) / 2)), footer_y = art_row.y - 12;
  }
  const float item_step_y = (items_bottom - items_y) / rows;
  const float item_step_x = (items_w + gap) / columns;
  const float tab_width = (tabs_w + gap) / shop_group_count;
  const glm::vec4 cream(0.97f, 0.94f, 0.88f, 1), amber(1, 0.76f, 0.38f, 1), muted(0.65f, 0.65f, 0.72f, 1);
  const glm::vec4 divider(0.35f, 0.32f, 0.45f, 0.95f), slate(0.18f, 0.17f, 0.26f, 0.92f);
  auto fill_box = [&](glm::vec4 box, glm::vec4 colour) {
    if (cv) Ui::fill(*cv, box.x, box.y, box.z, box.w, colour);
  };
  auto label = [&](glm::vec4 box, const std::string& text, glm::vec4 colour, int size, int align, int least = 5) { // least: the smallest size; under it the line is cut
    if (!cv) return;
    while (size > least && hud_text_w(size, text) > box.z) --size;
    std::string t = text;
    while (t.size() > 1 && hud_text_w(size, t) > box.z) t.pop_back();
    Ui::text(*cv, box.x, box.y, t, colour, size, align, box.z);
  };
  g_panel_rect = {margin, 12, width, h - 18.0f};
  if (art && cv) Ui::art(*cv, "buy_menu");
  else fill_box({0, 0, (float)w, (float)h}, {0.035f, 0.03f, 0.065f, 0.83f});
  if (!art) label({margin, 12, width * .40f, 0}, "ARMORY", cream, 15, 0);
  const auto player = std::find_if(g.match->seats.begin(), g.match->seats.end(), [](const auto& seat) { return seat.player; });
  const int seat = (int)(player - g.match->seats.begin());
  const int coins = seat < (int)g.tac->money.size() ? (int)g.tac->money[seat] : 0;
  const int seconds = std::max(0, (int)ceil(g.match->num("rounds", "freeze", 20) - g.match->t));
  if (art && art_cash.z > 0) label({art_cash.x, art_cash.y + 1, art_cash.z, 0}, std::to_string(coins) + " CR  " + std::to_string(seconds) + "S", amber, 9, 1);
  if (const glm::vec4 lo = Ui::art_rect(g, "buy_menu", "TEAM LOADOUTS", w, h); art && cv && lo.z > 0 && player != g.match->seats.end()) { // the five team seats: gun and credits
    const Tac& tc = *g.tac;
    int k = 0;
    for (int i = 0; i < (int)g.match->seats.size() && k < 5; i++) {
      const auto& s = g.match->seats[i];
      if (s.team != player->team) continue;
      const float y = lo.y + 2 + k++ * (lo.w - 4) / 5;
      std::string gun = i < (int)tc.gun_of.size() && !tc.gun_of[i].empty() ? tc.gun_of[i] : "sidearm";
      if (gun.starts_with("ry_")) gun = gun.substr(3);
      gun = gun.substr(0, gun.find('_')); // the gun's first word: readable at the box's size
      // F2: two lines a seat at the HUD's readable size (8): the name and credits over the gun
      const float line = (float)hud_text_h(8) + 1;
      label({lo.x + 2, y, lo.z * 0.62f, 0}, to_upper(s.player ? "YOU" : s.name), s.player ? amber : cream, 8, 0, 8);
      label({lo.x + lo.z * 0.64f, y, lo.z * 0.34f, 0}, std::to_string(i < (int)tc.money.size() ? (int)tc.money[i] : 0), amber, 8, 2, 8);
      label({lo.x + 2, y + line, lo.z - 4, 0}, to_upper(gun), muted, 8, 0, 8);
    }
  }
  else {
    label({width * .43f, 14, width * .32f, 0}, std::to_string(coins) + " CREDITS", amber, 9, 1);
    label({width * .43f, 25, width * .32f, 0}, std::to_string(seconds) + " SEC", muted, 7, 1);
  }
  const glm::vec4 close(w - margin - 43, 10, 43, 19);
  fill_box(close, agent_hit(close, at) ? divider : slate);
  label({close.x, 16, close.z, 0}, g.key_name("buy") + " CLOSE", cream, 7, 1);
  int hit = agent_hit(close, at) ? 0 : -1;
  for (int i = 0; i < shop_group_count; ++i) {
    const glm::vec4 box(tabs_x + i * tab_width, tabs_y, tab_width - gap, 14);
    const bool active = i == category, hover = agent_hit(box, at);
    fill_box(box, active ? glm::vec4(0.36f, 0.26f, 0.19f, 1) : hover ? divider : slate);
    if (active) fill_box({box.x, box.y + box.w - 1, box.z, 1}, amber);
    label({box.x + 1, box.y + 3, box.z - 2, 0}, w < 360 ? shop_groups[i].compact : shop_groups[i].label, active ? amber : cream, 7, 1);
    if (hover) hit = count + i;
  }
  auto card = [&](glm::vec4 box, int index, const Ui::MenuItem& item, bool compact) {
    const bool hover = agent_hit(box, at), selected = hover || index == panel.sel;
    const bool owned = item.right == "OWNED" || item.right == "FULL";
    fill_box(box, selected ? glm::vec4(0.30f, 0.25f, 0.31f, 0.98f) : slate);
    fill_box({box.x, box.y, box.z, 1}, selected ? amber : divider);
    std::string sheet; // the gun's own sheet (Guns' kind), named by the icon's file
    if (g.guns && item.icon.find("/shop/") != std::string::npos) {
      std::string id = item.icon.substr(item.icon.rfind('/') + 1);
      id = id.substr(0, id.rfind('.'));
      if (auto it = g.guns->kinds.find(id); it != g.guns->kinds.end()) sheet = it->second.sheet;
    }
    if (cv) shop_icon(*cv, item.icon, {box.x + 4, box.y + 3, box.z - 8, box.w - 15}, item.on || owned || index < 0 ? 1.0f : 0.42f, sheet);
    const float baseline = box.y + box.w - 9, price_width = compact ? 24 : std::min(33.0f, box.z * .31f);
    label({box.x + 3, baseline, box.z - (compact ? 6 : price_width + 7), 0}, item.text, cream, 7, 0);
    label({box.x + box.z - price_width - 3, compact ? box.y + 4 : baseline, price_width, 0}, item.right,
          owned ? cream : item.on ? amber : muted, 7, 2);
    if (compact && item.n > 0)
      label({box.x + 3, box.y + 4, 15, 0}, std::to_string(item.n), amber, 7, 0);
    if (hover && index >= 0) hit = index;
  };
  for (int i = 0; i < (int)items.size(); ++i) {
    const glm::vec4 box(items_x + i % columns * item_step_x, items_y + i / columns * item_step_y,
                        item_step_x - gap, item_step_y - gap);
    card(box, items[i], panel.items[items[i]], false);
  }
  if (!art) { // the buy picture labels its own ability row in its header strip
    fill_box({margin, footer_y, width, 1}, divider);
    label({margin, footer_y + 3, width * .46f, 0}, "ABILITY CHARGES", amber, 8, 0);
    label({margin + width * .46f, footer_y + 3, width * .54f, 0}, "Q/E TABS   ENTER BUY", muted, 7, 2);
  }
  const float ability_step = (width + gap) / (count - abilities + 1);
  const auto slot = [&](int i) { return glm::vec4(margin + i * ability_step, footer_y + 14, ability_step - gap, art ? std::min(36.0f, art_row.w) : 36.0f); };
  for (int i = abilities; i < count; ++i) card(slot(i - abilities), i, panel.items[i], true);
  if (seat < (int)g.tac->agent_of.size()) {
    static const json no_agents = json::array();
    const auto& roster = g.tac->spec.contains("agents") ? g.tac->spec["agents"] : no_agents;
    const int agent = g.tac->agent_of[seat];
    if (agent >= 0 && agent < (int)roster.size()) {
      const auto ultimate = g.tac->w.defs.value(roster[agent].value("ult", ""), json::object());
      const int cost = ultimate.value("ult", 7);
      Ui::MenuItem item{"ULTIMATE", std::to_string(std::min((int)g.tac->ult[seat], cost)) + "/" + std::to_string(cost),
                        ultimate.value("icon", "")};
      item.on = false;
      card(slot(count - abilities), -1, item, true);
    }
  }
  // a buy's answer (guide B: feedback on every press): BOUGHT or a red refusal, for the record's tactical "buy_flash_s"
  if (cv && g.tac->clock - g.tac->buy_t < g.tac->spec.value("buy_flash_s", 0.0)) {
    const bool ok = g.tac->buy_ok;
    fill_box({margin, footer_y - 15, width, 12}, ok ? glm::vec4(0.1f, 0.4f, 0.3f, 0.9f) : glm::vec4(0.5f, 0.1f, 0.1f, 0.9f));
    label({margin, footer_y - 13, width, 0}, ok ? "BOUGHT" : "NOT ENOUGH CREDITS OR FULL", ok ? cream : glm::vec4(1, 0.85f, 0.8f, 1), 8, 1);
  }
  return {hit, true};
}

static void agent_portrait(UiCanvas& cv, const std::string& id, float x, float y, int size) {
  struct Portrait { int w = 0, h = 0; std::vector<uint8_t> pixels; };
  static std::map<std::string, Portrait> portraits;
  const std::string safe = "abcdefghijklmnopqrstuvwxyz0123456789_-";
  if (size <= 0 || id.empty() || id.find_first_not_of(safe) != std::string::npos) return;
  auto [it, added] = portraits.try_emplace(id);
  auto& portrait = it->second;
  if (added) {
    int channels;
    for (const char* folder : {"res://assets/menus/ore-tactical/portraits/", "res://assets/menus/agents/"}) {
      std::string file = res_path(folder + id + ".jpg");
      if (auto* src = stbi_load(file.c_str(), &portrait.w, &portrait.h, &channels, 4)) {
        portrait.pixels.assign(src, src + (size_t)portrait.w * portrait.h * 4);
        stbi_image_free(src);
        break;
      }
    }
  }
  if (portrait.pixels.empty()) return;
  // Centre the crop so the face stays visible at either in-game viewport size.
  int side = std::min(portrait.w, portrait.h);
  int sx = (portrait.w - side) / 2, sy = (portrait.h - side) / 2;
  std::vector<uint8_t> thumb((size_t)size * size * 4);
  for (int row = 0; row < size; row++)
    for (int col = 0; col < size; col++) {
      auto begin = portrait.pixels.begin() + ((size_t)(sy + row * side / size) * portrait.w + sx + col * side / size) * 4;
      std::copy_n(begin, 4, thumb.begin() + ((size_t)row * size + col) * 4);
    }
  hud_put_rgba(cv.px, cv.w, cv.h, thumb.data(), size, size, x, y, 1.0f);
}

static int agent_label_size(const std::string& label, float width, int preferred = 8) {
  while (preferred > 5 && hud_text_w(preferred, label) > width) preferred--;
  return preferred;
}

static void map_preview(UiCanvas& cv, const json& map, float x, float y, float width, float height, glm::vec4 accent) {
  const auto& rows = map.value("rows", json::array());
  if (!rows.is_array() || rows.empty() || !rows.front().is_string()) return;
  size_t cols = rows.front().get_ref<const std::string&>().size();
  if (!cols) return;
  float cell = std::min(width / cols, height / rows.size());
  x += (width - cell * cols) / 2;
  for (size_t row = 0; row < rows.size(); row++) {
    const auto& line = rows[row].get_ref<const std::string&>();
    for (size_t col = 0; col < line.size(); col++) {
      char c = line[col];
      if (c == ' ') continue;
      auto colour = c == 'A' || c == 'B' || c == 'C' ? accent :
                    c == '#' || c == 'W' ? glm::vec4(0.30f, 0.41f, 0.53f, 1) : glm::vec4(0.16f, 0.29f, 0.38f, 1);
      Ui::fill(cv, x + col * cell, y + row * cell, std::max(1.0f, cell), std::max(1.0f, cell), colour);
    }
  }
}

static void draw_agent_screen(UiCanvas& cv, const UiPanel& panel, const AgentLayout& l) {
  using namespace Ui;
  const Tac& tac = *cv.g.tac;
  const auto& spec = tac.spec;
  const auto& agents = spec.at("agents");
  const bool locked = tac.select_t >= 0;
  const int selected = std::clamp(locked ? tac.pick : panel.sel, 0, (int)agents.size() - 1);
  const auto& agent = agents[selected];
  const glm::vec4 coral(hex_colour("#ffd180"), 1), cream(hex_colour("#fff0d8"), 1);
  const glm::vec4 muted(hex_colour("#cec4d7"), 1), slate(hex_colour("#201e31"), 0.96f);
  const float top = cv.h * 0.035f;
  const int heading = std::clamp(cv.h / 12, 12, 20), body = std::max(7, cv.h / 23);
  hud_tactical_background(cv.px, cv.w, cv.h, 1.0f);
  fill(cv, l.margin, cv.h * 0.18f, l.roster_w, 1, coral);
  text(cv, l.margin, top, "AGENT SELECT", cream, heading);
  std::string status = "CHOOSE AN AGENT";
  if (locked) {
    int seconds = (int)std::ceil(spec.value("select_s", 3.0) - tac.select_t);
    status = "MATCH IN " + std::to_string(std::max(0, seconds));
  }
  text(cv, l.margin, cv.h * 0.125f, status, coral, body);
  if (locked) text(cv, l.margin, cv.h * 0.125f, "YOUR TEAM", muted, body, 2, l.roster_w);
  else if ((int)panel.items.size() > l.capacity) {
    for (int direction : {-1, 1}) {
      const auto box = l.page_button(direction);
      const bool enabled = direction < 0 ? l.first > 0 : l.last < (int)panel.items.size();
      hud_tactical_button(cv.px, cv.w, cv.h, box, enabled && agent_hit(box, cv.pointer), false);
      text(cv, box.x, box.y + floorf((box.w - hud_text_h(body)) / 2), direction < 0 ? "<" : ">", enabled ? cream : muted, body, 1, box.z);
    }
    const auto prev = l.page_button(-1);
    text(cv, l.margin, prev.y + floorf((prev.w - hud_text_h(body)) / 2),
         std::to_string(l.first / l.capacity + 1) + "/" + std::to_string(((int)panel.items.size() + l.capacity - 1) / l.capacity),
         muted, body, 2, prev.x - l.margin - 5);
  }

  fill(cv, l.margin, l.top, l.bust + 2, l.bust + 2, coral);
  agent_portrait(cv, agent.value("id", ""), l.margin + 1, l.top + 1, (int)l.bust);
  const float briefing_w = l.sidebar_x - l.detail_x - cv.w * 0.02f;
  fill(cv, l.detail_x, l.top, briefing_w, l.bust + 2, slate);
  fill(cv, l.detail_x, l.top, briefing_w, 1, coral);
  std::string name = to_upper(agent.value("name", ""));
  std::string role = agent.value("role", "");
  role = to_upper(spec.value("roles", json::object()).value(role, role));
  const float x = l.detail_x + 4, label_w = briefing_w - 8;
  text(cv, x, l.top + 4, name, cream, agent_label_size(name, label_w, heading));
  text(cv, x, l.top + l.bust * 0.25f, role, coral, agent_label_size(role, label_w, body));
  fill(cv, x, l.top + l.bust * 0.39f, label_w, 1, glm::vec4(hex_colour("#47536a"), 1));
  float kit_y = l.top + l.bust * 0.46f;
  auto ability_line = [&](const std::string& key, bool ultimate) {
    const auto& definitions = spec.at("abilities");
    const auto definition = definitions.find(key);
    auto label = (ultimate ? "ULT: " : "") + to_upper(definition == definitions.end() ? key : definition->value("name", key));
    const int icon_size = std::max(7, hud_text_h(body));
    const float gap = hud_ember_icon(cv.px, cv.w, cv.h, key, x, kit_y, icon_size) ? icon_size + 2 : 0;
    text(cv, x + gap, kit_y, label, ultimate ? coral : muted, agent_label_size(label, label_w - gap, body),
         0, label_w - gap);
    kit_y += hud_text_h(body) + 2;
  };
  for (const auto& id : agent.value("kit", json::array())) ability_line(id.get<std::string>(), false);
  ability_line(agent.value("ult", ""), true);

  fill(cv, l.sidebar_x, l.top, l.sidebar_w, l.bust * 0.71f, slate);
  fill(cv, l.sidebar_x, l.top, l.sidebar_w, 1, coral);
  const auto& maps = spec.at("maps");
  if (tac.map >= 0 && tac.map < (int)maps.size()) {
    const auto& map = maps[tac.map];
    const auto label = map.value("name", "");
    text(cv, l.sidebar_x + 3, l.top + 4, label, cream, agent_label_size(label, l.sidebar_w - 6, body), 1, l.sidebar_w - 6);
    map_preview(cv, map, l.sidebar_x + 3, l.top + l.bust * 0.23f, l.sidebar_w - 6, l.bust * 0.42f, coral);
  }
  auto lock = l.lock_in();
  hud_tactical_button(cv.px, cv.w, cv.h, lock, !locked && agent_hit(lock, cv.pointer), true);
  auto label = locked ? "LOCKED IN" : "LOCK IN";
  text(cv, lock.x, lock.y + floorf((lock.w - hud_text_h(body)) / 2), label, cream, body, 1, lock.z);

  auto draw_tile = [&](glm::vec4 box, int index, bool active, bool hover) {
    const auto& entry = agents[index];
    fill(cv, box.x, box.y, box.z, box.w, slate);
    if (active || hover) fill(cv, box.x, box.y, box.z, box.w, active ? coral : muted);
    int size = (int)std::min(box.z - 4, box.w - 11);
    agent_portrait(cv, entry.value("id", ""), box.x + (box.z - size) / 2, box.y + 2, size);
    std::string label = to_upper(entry.value("name", ""));
    int label_size = agent_label_size(label, box.z - 2, body);
    float label_y = box.y + box.w - hud_text_h(label_size) - 1;
    fill(cv, box.x + 1, label_y - 1, box.z - 2, box.y + box.w - label_y, {0.06f, 0.09f, 0.15f, 1});
    float label_x = box.x + floorf((box.z - hud_text_w(label_size, label)) / 2);
    hud_put_text(cv.px, cv.w, cv.h, label_size, label_x, label_y, cream, label, 0);
  };
  if (!locked) {
    for (int i = l.first; i < l.last; i++)
      draw_tile(l.card(i), i, i == selected, agent_hit(l.card(i), cv.pointer));
  } else {
    const Match& match = *cv.g.match;
    std::vector<int> team;
    for (int i = 0; i < (int)match.seats.size(); i++) {
      if (match.seats[i].team != match.my || i >= (int)tac.agent_of.size() || tac.agent_of[i] < 0 ||
          tac.agent_of[i] >= (int)agents.size()) continue;
      if (match.seats[i].player) team.insert(team.begin(), i);
      else team.push_back(i);
    }
    for (int i = 0; i < (int)team.size(); i++)
      draw_tile(l.tile(i, (int)team.size(), 1), tac.agent_of[team[i]], match.seats[team[i]].player, false);
  }
}

// the record's "character_select" picture (screen_art): the roster as tiles in its grid box, the pick's kit with its icons, the map,
// the lock-in in its confirm box. A character's tile is a plain colour with the name (the portraits wait for in-game renders).
static int agent_art(const Game& g, UiCanvas* cv, const UiPanel& panel, glm::vec2 at, int w, int h) {
  using namespace Ui;
  const Tac& tac = *g.tac;
  const auto& agents = tac.spec.at("agents");
  const int count = (int)agents.size();
  const bool locked = tac.select_t >= 0;
  const int selected = std::clamp(locked ? tac.pick : panel.sel, 0, count - 1);
  const glm::vec4 grid = art_rect(g, "character_select", "CHARACTER GRID", w, h), ok = art_rect(g, "character_select", "CONFIRM PICK", w, h);
  const int cols = 7, rows = std::max(1, (count + cols - 1) / cols);
  auto tile = [&](int i) { const float sx = grid.z / cols, sy = grid.w / rows; return glm::vec4(grid.x + i % cols * sx, grid.y + i / cols * sy, sx - 2, sy - 2); };
  int hit = -1;
  if (!locked) {
    if (agent_hit(ok, at)) hit = count;
    for (int i = 0; i < count; i++) if (agent_hit(tile(i), at)) hit = i;
  }
  if (!cv) return hit;
  // the CHARACTER PREVIEW's model area holds the 3D pass (Tac::look_view): kept through the picture drawn over it
  const glm::vec4 pr = tac.look >= 0 ? Tac::look_rect(g, w, h) : glm::vec4(0);
  const int px0 = std::max(0, (int)pr.x), px1 = std::min(w, (int)(pr.x + pr.z)), py0 = std::max(0, (int)pr.y), py1 = std::min(h, (int)(pr.y + pr.w));
  std::vector<uint8_t> kept;
  for (int y = py0; y < py1 && px1 > px0; y++) kept.insert(kept.end(), cv->px + ((size_t)(h - 1 - y) * w + px0) * 4, cv->px + ((size_t)(h - 1 - y) * w + px1) * 4);
  art(*cv, "character_select");
  for (int y = py0, k = 0; y < py1 && px1 > px0; y++, k++) std::copy_n(kept.begin() + (size_t)k * (px1 - px0) * 4, (px1 - px0) * 4, cv->px + ((size_t)(h - 1 - y) * w + px0) * 4);
  const glm::vec4 gold(1, 0.82f, 0.45f, 1), cream(1, 0.96f, 0.88f, 1), muted(0.7f, 0.72f, 0.78f, 1);
  auto shade = [](const std::string& id) { unsigned hsh = 2166136261u; for (char c : id) hsh = (hsh ^ (uint8_t)c) * 16777619u;
    return glm::vec4(0.25f + (hsh & 255) / 600.0f, 0.25f + (hsh >> 8 & 255) / 600.0f, 0.3f + (hsh >> 16 & 255) / 600.0f, 1); };
  for (int i = 0; i < count; i++) {
    const glm::vec4 b = tile(i);
    const std::string id = agents[i].value("id", "");
    if (!picture(*cv, "res://assets/games/valorant/match/portraits/" + id + ".png", b)) fill(*cv, b.x, b.y, b.z, b.w, shade(id)); // its own body's render (--sim valorant_looks)
    if (i == selected) fill(*cv, b.x, b.y, b.z, 1, gold), fill(*cv, b.x, b.y + b.w - 1, b.z, 1, gold), fill(*cv, b.x, b.y, 1, b.w, gold), fill(*cv, b.x + b.z - 1, b.y, 1, b.w, gold);
  } // portrait only: the highlighted agent's name is shown once, in the CHARACTER PREVIEW
  const json& a = agents[selected];
  if (glm::vec4 r = art_rect(g, "character_select", "CHARACTER PREVIEW", w, h); r.z > 0) {
    if (pr.z <= 0) fill(*cv, r.x + r.z * 0.15f, r.y + r.w * 0.08f, r.z * 0.7f, r.w * 0.62f, shade(a.value("id", ""))); // no 3D pass: a plain tile
    const std::string name = to_upper(a.value("name", "")), role = to_upper(a.value("role", "")); // bottom left, beside the body (look_view)
    text(*cv, r.x + 4, r.y + r.w - 26, name, gold, agent_label_size(name, r.z * 0.46f, 12), 0, r.z * 0.46f);
    text(*cv, r.x + 4, r.y + r.w - 11, role, muted, agent_label_size(role, r.z * 0.46f, 8), 0, r.z * 0.46f);
  }
  if (glm::vec4 r = art_rect(g, "character_select", "ABILITY PREVIEW", w, h); r.z > 0) {
    std::vector<std::string> ids;
    for (auto& k : a.value("kit", json::array())) ids.push_back(k);
    if (a.contains("ult")) ids.push_back(a["ult"]);
    const json passive = a.value("passive", json::object()); // a passive with its own icon heads the list (D9)
    const bool has_passive = passive.is_object() && passive.contains("icon");
    if (has_passive) ids.insert(ids.begin(), "");
    const float row = r.w / std::max<size_t>(4, ids.size());
    for (size_t k = 0; k < ids.size(); k++) {
      const json d = ids[k].empty() ? passive : tac.spec.value("abilities", json::object()).value(ids[k], json::object()); // the kit's words (w.defs fill at the match)
      const glm::vec4 icon(r.x + 2, r.y + k * row + 1, row - 2, row - 2);
      if (!picture(*cv, d.value("icon", ""), icon)) fill(*cv, icon.x, icon.y, icon.z, icon.w, glm::vec4(0.3f, 0.35f, 0.4f, 1));
      text(*cv, r.x + row + 4, r.y + k * row + row * 0.5f - 4, to_upper(d.value("name", ids[k])) + (ids[k].empty() ? "  (PASSIVE)" : ""),
           k + 1 == ids.size() ? gold : ids[k].empty() ? muted : cream, 7, 0, r.z - row - 6);
    }
  }
  if (glm::vec4 r = art_rect(g, "character_select", "MAP NAME", w, h); r.z > 0) {
    std::string t = g.rec.value("title", "");
    if (size_t d = t.find(" - "); d != std::string::npos) t = t.substr(d + 3);
    text(*cv, r.x, r.y + r.w * 0.5f - 5, to_upper(t), cream, 9, 1, r.z);
  }
  if (glm::vec4 r = art_rect(g, "character_select", "SELECT TIMER", w, h); r.z > 0)
    text(*cv, r.x, r.y + r.w * 0.5f - 5, locked ? "LOCKED" : std::to_string(selected + 1) + "/" + std::to_string(count), locked ? gold : cream, 9, 1, r.z);
  if (glm::vec4 r = art_rect(g, "character_select", "TEAM PICKS", w, h); r.z > 0) {
    const float row = r.w / 5;
    text(*cv, r.x + 2, r.y + 2, "YOU  " + to_upper(a.value("name", "")), gold, 7, 0, r.z - 4);
    for (int k = 1; k < 5; k++) text(*cv, r.x + 2, r.y + 2 + k * row, locked ? "ALLY  LOCKED" : "ALLY  PICKING", muted, 7, 0, r.z - 4);
  }
  if (ok.z > 0 && (locked || agent_hit(ok, at))) fill(*cv, ok.x, ok.y + ok.w - 2, ok.z, 2, gold); // the baked CONFIRM PICK: lit when pointed at or locked
  return hit;
}

static Hit walk(const Game& g, UiCanvas* cv, glm::vec2 at, int w, int h) {
  const UiState& u = *g.ui;
  Hit hit;
  glm::vec3 tint;
  const glm::vec3* accent = cv && hud_menu_accent(g, tint) ? &tint : nullptr;
  const glm::vec4 heading = accent ? glm::vec4(*accent, 1) : GOLD;
  Game& gm = const_cast<Game&>(g);
  if (!u.panels.empty()) {
    const UiPanel& p = u.panels.back();
    if (shop_panel(g, p) && !p.items.empty()) return show_shop(g, cv, p, at, w, h);
    if (!p.art.empty() && Ui::art_rect(g, p.art, "", w, h).z > 0) { // the panel is a picture: its buttons are its items
      if (cv) {
        Ui::art(*cv, p.art, p.sel);
        glm::vec4 ink(1, 0.97f, 0.88f, 1);
        if (glm::vec4 bn = Ui::art_rect(g, p.art, "BANNER", w, h); bn.z > 0 && !p.title.empty()) {
          int size = 32;
          while (size > 12 && Ui::text_w(g, p.title, size) > bn.z - 8) size--;
          Ui::text(*cv, bn.x, bn.y + floorf((bn.w - hud_text_h(size)) / 2), p.title, ink, size, 1, bn.z);
        }
        std::vector<std::string> ls = split(p.text, "\n");
        if (glm::vec4 nb = Ui::art_rect(g, p.art, "NOTE", w, h); nb.z > 0 && ls.size() > 2)
          for (size_t i = 2; i < ls.size(); i++) Ui::text(*cv, nb.x, nb.y + (i - 2) * (hud_text_h(16) + 4), ls[i], ink, 16, 1, nb.z);
        const int least = art_of(g)->value("min_px", 8);
        for (int i = 0; i < (int)p.items.size(); i++) {
          const glm::vec4 b = Ui::art_rect(g, p.art, "@" + std::to_string(i), w, h);
          if (b.z <= 0 || p.items[i].icon.find('/') == std::string::npos) continue;
          const float th = (float)hud_text_h(least);
          Ui::picture(*cv, p.items[i].icon, {b.x + 2, b.y + 2, b.z - 4, b.w - th - 8}, 1.0f);
          Ui::text(*cv, b.x, b.y + b.w - th - 3, Ui::fit_words(g, p.items[i].text, b.z - 4, least), i == p.sel ? glm::vec4(1, 0.92f, 0.45f, 1) : ink, least, 1, b.z);
        }
        if (p.sel >= 0 && p.sel < (int)p.items.size() && p.items[p.sel].icon.find('/') != std::string::npos) {
          if (glm::vec4 pv = Ui::art_rect(g, p.art, "PREVIEW", w, h); pv.z > 0) Ui::picture(*cv, p.items[p.sel].icon, {pv.x + 2, pv.y + 2, pv.z - 4, pv.w - 4}, 1.0f);
          if (glm::vec4 sn = Ui::art_rect(g, p.art, "STAGE NAME", w, h); sn.z > 0) {
            int size = std::max(least, std::min(28, (int)(sn.w * 0.35f)));
            while (size > least && Ui::text_w(g, p.items[p.sel].text, size) > sn.z - 6) size--;
            Ui::text(*cv, sn.x, sn.y + 4, p.items[p.sel].text, ink, size, 1, sn.z);
            if (!ls.empty()) Ui::text(*cv, sn.x, sn.y + sn.w - hud_text_h(least) - 4, Ui::fit_words(g, ls[0], sn.z - 6, least), glm::vec4(1, 0.76f, 0.38f, 1), least, 1, sn.z);
          }
        }
      }
      g_panel_rect = glm::vec4(0, 12, w, h - 14.0f);
      return {Ui::art_button(g, p.art, at, w, h), true};
    }
    if (agent_panel(g, p) && !p.items.empty() && (int)p.items.size() == (int)g.tac->spec.at("agents").size() && Ui::art_rect(g, "character_select", "", w, h).z > 0) {
      g_panel_rect = glm::vec4(0, 12, w, h - 14.0f);
      return {agent_art(g, cv, p, at, w, h), true};
    }
    if (agent_panel(g, p) && !p.items.empty()) {
      const int count = (int)p.items.size();
      AgentLayout layout(w, h, count, p.cols, p.sel);
      g_panel_rect = {layout.margin, floorf(h * 0.18f), layout.roster_w, h * 0.78f};
      if (cv) draw_agent_screen(*cv, p, layout);
      if (g.tac->select_t < 0) {
        if (agent_hit(layout.lock_in(), at)) return {count, true};
        if (layout.first > 0 && agent_hit(layout.page_button(-1), at)) return {count + 1, true};
        if (layout.last < count && agent_hit(layout.page_button(1), at)) return {count + 2, true};
        for (int i = layout.first; i < layout.last; i++)
          if (agent_hit(layout.card(i), at)) return {i, true};
      }
      return {-1, true};
    }
    bool grid = p.cols > 1;
    float cw = grid ? 20 : 90, ch = grid ? 20 : 11;
    for (auto& m : p.items)
      if (!grid) {
        ch = std::max(ch, m.icon.empty() ? 11.0f : 18.0f);
        cw = std::max(cw, (m.icon.empty() ? 0 : 18) + hud_text_w(8, m.text) + (m.right.empty() ? 0 : 8 + hud_text_w(8, m.right)) + 6);
      }
    int rows = ((int)p.items.size() + p.cols - 1) / std::max(1, p.cols);
    std::vector<std::string> lines = p.text.empty() ? std::vector<std::string>{} : wrap(p.text, std::max(cw * p.cols, 180.0f));
    float lw = std::max({cw * p.cols + p.cols - 1, hud_text_w(8, p.title), 100.0f});
    for (auto& l : lines) lw = std::max(lw, hud_text_w(8, l));
    float lh = (float)hud_text_h(8) + 2, cap = grid ? lh : 0; // a grid names the picked item under it
    float pw = lw + 8, ph = 4 + (p.title.empty() ? 0 : lh + 2) + lines.size() * lh + (lines.empty() ? 0 : 3) + rows * (ch + 1) + cap + 4;
    // fit the frame: below the top HUD line (a match's score), a list too long for it shows a window of rows round the pick
    const float TOP = 12, BOTTOM = 2;
    int first = 0, shown = rows;
    if (!grid && ph > h - TOP - BOTTOM && rows > 1) {
      float fixed = ph - rows * (ch + 1);
      shown = std::clamp((int)((h - TOP - BOTTOM - fixed) / (ch + 1)), 1, rows);
      first = std::clamp(p.sel - shown / 2, 0, rows - shown);
      ph = fixed + shown * (ch + 1);
    }
    float x = floorf((w - pw) / 2), y = floorf((h - ph) / 2), ty;
    if (y < TOP && h - ph >= TOP + BOTTOM) y = TOP;
    if (y + ph > h) y = std::max(0.0f, h - ph);
    g_panel_rect = glm::vec4(x, y, pw, ph);
    ty = y + 4;
    if (accent) {
      Ui::fill(*cv, x, y, pw, ph, {0.055f, 0.078f, 0.12f, 0.95f});
      Ui::fill(*cv, x, y, pw, 2, heading);
    } else if (cv) {
      Ui::panel(*cv, x, y, pw, ph);
    }
    if (!p.title.empty()) {
      if (cv) Ui::text(*cv, x + 4, ty, p.title, heading);
      ty += lh + 2;
    }
    for (auto& l : lines) {
      if (cv) Ui::text(*cv, x + 4, ty, l);
      ty += lh;
    }
    ty += lines.empty() ? 0 : 3;
    if (shown < rows) { // the window: its rows, the pick and the hit moved by `first`
      std::vector<Ui::MenuItem> view(p.items.begin() + first, p.items.begin() + first + shown);
      int r = draw_choices(cv, x + 4, ty, cw, ch, view, p.cols, p.sel - first, at, accent);
      hit = {r >= 0 ? r + first : -1, true};
    } else
      hit = {draw_choices(cv, x + 4, ty, cw, ch, p.items, p.cols, p.sel, at, accent), true};
    if (cv && grid && p.sel >= 0 && p.sel < (int)p.items.size()) Ui::text(*cv, x + 4, ty + rows * (ch + 1) + 1, p.items[p.sel].text + (p.items[p.sel].right.empty() ? "" : "  " + p.items[p.sel].right), GOLD);
    return hit;
  }
  if (!u.screen) return hit;
  Cur c = current(gm);
  json m = c.spec;
  json pos = m.value("at", json::array());
  float cw = m.value("w", 120.0f), ch = m.value("h", 12.0f);
  int cols = std::max(1, c.cols), rows = ((int)c.items.size() + cols - 1) / cols;
  float mw = cols * (cw + 1), mh = rows * (ch + 1);
  float x = pos.size() == 2 ? pos[0].get<float>() : floorf((w - mw) / 2), y = pos.size() == 2 ? pos[1].get<float>() : floorf((h - mh) / 2);
  if (x < 0) x += w - mw;
  if (y < 0) y += h - mh;
  hit.i = draw_choices(cv, x, y, cw, ch, c.items, cols, u.sel, at, accent);
  return hit;
}

std::string Ui::panel_fit(const Game& g, int w, int h) {
  if (!g.ui || g.ui->panels.empty()) return "no panel open";
  walk(g, nullptr, glm::vec2(-1), w, h);
  glm::vec4 r = g_panel_rect;
  char why[160] = "";
  if (r.x < 0 || r.x + r.z > w) snprintf(why, sizeof why, "%s is %.0f wide in a %d wide frame", g.ui->panels.back().title.c_str(), r.z, w);
  else if (r.y < 12 || r.y + r.w > h) snprintf(why, sizeof why, "%s runs from y %.0f to %.0f in a %d high frame (the top 12 is the score line)", g.ui->panels.back().title.c_str(), r.y, r.y + r.w, h);
  return why;
}

int Ui::choice_at(const Game& g, glm::vec2 at, int w, int h) {
  return wants_mouse(g) && !g.pause_on ? walk(g, nullptr, at, w, h).i : -1;
}

bool Ui::click(Game& g, glm::vec2 at, int w, int h, int button) {
  if (!wants_mouse(g) || g.pause_on || button != 1) return false;
  if (g.ui->panels.empty())
    for (auto& m : mods()) if (m.click && m.click(g, at, w, h)) return true;
  int choice = choice_at(g, at, w, h);
  if (choice >= 0) {
    if (!g.ui->panels.empty() && shop_panel(g, g.ui->panels.back()) && choice >= (int)g.ui->panels.back().items.size()) {
      auto& panel = g.ui->panels.back();
      select_shop_tab(g, panel, choice - (int)panel.items.size());
    } else if (!g.ui->panels.empty() && agent_panel(g, g.ui->panels.back())) {
      auto& panel = g.ui->panels.back();
      const int count = (int)panel.items.size();
      if (choice == count) choose(g, panel.sel);
      else {
        if (choice < count) panel.sel = choice;
        else {
          const AgentLayout layout(w, h, count, panel.cols, panel.sel);
          panel.sel = choice == count + 1 ? layout.first - layout.capacity : layout.last;
        }
        g.sfx("ui_move");
      }
    } else {
      choose(g, choice);
    }
  }
  return choice >= 0 || !g.ui->panels.empty(); // an open panel takes every click
}

bool Ui::native_timer(const Game& g, const char* source) {
  const auto timer = g.rec.find("timer_hud");
  if (timer == g.rec.end()) return true;
  return *timer != false && (!timer->is_object() || timer->value("source", "play") != source);
}

struct TimerReading {
  double seconds, total = 0;
  bool countdown = false;
};

static std::optional<TimerReading> timer_reading(const Game& g, const json& cfg) {
  const double elapsed = g.ui->clock;
  const std::string source = cfg.value("source", "play");
  if (source == "play") return TimerReading{elapsed};
  if (source == "limit") {
    const auto widgets = g.ui->spec.find("hud");
    if (widgets == g.ui->spec.end() || !widgets->is_array()) return {};
    const std::string id = cfg.value("timer_id", "");
    for (const auto& item : *widgets)
      if (item.is_object() && item.value("kind", "") == "timer" && item.contains("down") &&
          item["down"].is_number() && (id.empty() || item.value("id", "") == id)) {
        const double total = item["down"].get<double>();
        return TimerReading{total - elapsed, total, true};
      }
  }
  if (source == "round" && g.versus) {
    const double total = g.versus->num("rounds", "time", 60);
    if (total > 0) return TimerReading{g.versus->clock, total, true};
  }
  if (source == "match" && g.match && g.match->state == "round") {
    const double total = g.match->num("rounds", "time", 90);
    if (total > 0) return TimerReading{g.match->round_remaining(), total, true};
  }
  if (source == "race" && g.race && g.race->phase != "off" && !g.race->racers.empty()) {
    const auto& player = g.race->racers.front();
    return TimerReading{player.done ? player.time : g.race->clock};
  }
  if (source == "world" && (g.clk || g.box)) return TimerReading{Clock::hour(g) * 3600};
  return {};
}

static float anchored_left(const UiCanvas& cv, const std::string& anchor, float inset, float width) {
  if (anchor == "top_left" || anchor == "bottom_left") return std::min(inset, std::max(0.0f, cv.w - width));
  if (anchor == "top_center" || anchor == "bottom_center") return std::max(0.0f, (cv.w - width) / 2);
  return std::max(0.0f, cv.w - width - inset);
}

bool Ui::native_currency(const Game& g, const char* source) {
  const auto hud = g.rec.find("currency_hud");
  if (hud == g.rec.end()) return true;
  return *hud != false && (!hud->is_object() || hud->value("source", "wallet") != source);
}

static void draw_currency(UiCanvas& cv, const json& cfg) {
  const Game& g = cv.g;
  const std::string source = cfg.value("source", "wallet");
  const std::string resource = cfg.value("resource", "money");
  double amount;
  std::string label = cfg.value("label", "");
  if (source == "tower" && g.towers) {
    amount = g.towers->balance(g);
    if (label.empty()) label = "GOLD";
  } else if (source == "wallet" && g.pack) {
    amount = g.pack->money;
    if (label.empty()) label = g.pack->called("money");
  } else if (source == "economy" && g.econ && g.econ->spec["resources"].contains(resource)) {
    amount = Econ::get(g, resource);
    if (label.empty()) label = resource == "money" && g.pack ? g.pack->called("money") : to_upper(resource);
  } else return;
  std::string line = Ui::num(amount) + " " + label;
  const std::string anchor = cfg.value("anchor", "top_right");
  const float inset = std::max(0.0f, cfg.value("inset", 4.0f));
  const float offset = std::max(0.0f, cfg.value("y", 4.0f));
  const float edge = static_cast<float>(std::max(0, cv.h - 8));
  const float y = anchor.starts_with("bottom") ? std::max(0.0f, edge - offset) : std::min(offset, edge);
  Ui::text(cv, anchored_left(cv, anchor, inset, hud_text_w(8, line)), y, line, col(cfg, "colour", "#ffffff"));
}

static void draw_timer(UiCanvas& cv, const json& cfg) {
  const auto reading = timer_reading(cv.g, cfg);
  if (!reading) return;
  const std::string format = cfg.value("format", "minutes"), anchor = cfg.value("anchor", "top_right");
  const float inset = std::max(0.0f, cfg.value("inset", 4.0f));
  const float y = std::clamp(cfg.value("y", 4.0f), 0.0f, static_cast<float>(std::max(0, cv.h - 16)));
  const glm::vec4 colour = col(cfg, "colour", "#ffffff");
  const auto left = [&](float width) { return anchored_left(cv, anchor, inset, width); };
  if (format == "bar") {
    if (reading->total <= 0) return;
    const float width = std::clamp(cfg.value("width", 90.0f), 1.0f, static_cast<float>(std::max(1, cv.w)));
    Ui::bar(cv, left(width), y, width, 5, static_cast<float>(std::clamp(reading->seconds / reading->total, 0.0, 1.0)), colour);
    return;
  }
  const int seconds = static_cast<int>(std::clamp(reading->countdown ? ceil(reading->seconds) : floor(reading->seconds), 0.0, 359999.0));
  std::string text = cfg.value("label", "");
  if (!text.empty()) text += " ";
  if (format == "seconds") text += std::to_string(seconds);
  else {
    char time[24];
    if (cfg.value("source", "play") == "world") snprintf(time, sizeof time, "%02d:%02d", seconds / 3600, seconds / 60 % 60);
    else snprintf(time, sizeof time, "%d:%02d", seconds / 60, seconds % 60);
    text += time;
  }
  const int size = std::clamp(cfg.value("size", 8), 8, 16);
  Ui::text(cv, left(hud_text_w(size, text)), y, text, colour, size);
}

// ---------- ui "art": whole-screen pictures with measured boxes (ui_kit.h) ----------
static const json* art_of(const Game& g) {
  auto ui = g.rec.find("ui");
  if (ui == g.rec.end() || !ui->is_object()) { // a game without a ui screen keeps its pictures in "screen_art" (same keys)
    auto sa = g.rec.find("screen_art");
    return sa != g.rec.end() && sa->is_object() ? &*sa : nullptr;
  }
  auto a = ui->find("art");
  return a != ui->end() && a->is_object() ? &*a : nullptr;
}

static const json* art_at(const json* j, const std::string& k) {
  if (!j || !j->is_object()) return nullptr;
  auto it = j->find(k);
  return it == j->end() ? nullptr : &*it;
}

struct ArtPic { int w = 0, h = 0; std::vector<uint8_t> px; }; // RGBA, top row first
static std::mutex g_art_lock; // the HUD may draw off the rules' thread

static const ArtPic& art_pic(const std::string& res) { // decoded once (the grid board's load asks first, a free moment)
  static std::map<std::string, ArtPic> pics;
  { std::lock_guard l(g_art_lock); if (auto it = pics.find(res); it != pics.end()) return it->second; }
  ArtPic p;
  if (auto* d = stbi_load(res_path(res).c_str(), &p.w, &p.h, nullptr, 4)) p.px.assign(d, d + (size_t)p.w * p.h * 4), stbi_image_free(d);
  std::lock_guard l(g_art_lock);
  return pics.try_emplace(res, std::move(p)).first->second;
}

static const json& art_boxes(const std::string& res) {
  static std::map<std::string, json> files;
  std::lock_guard l(g_art_lock);
  auto it = files.find(res);
  return it != files.end() ? it->second : files.emplace(res, read_json(res_path(res))).first->second;
}

static const ArtPic& art_scaled(const std::string& res, int w, int h) { // box-filtered to w x h once, kept per size
  static std::map<std::tuple<std::string, int, int>, ArtPic> sized;
  { std::lock_guard l(g_art_lock); if (auto it = sized.find({res, w, h}); it != sized.end()) return it->second; }
  const ArtPic& s = art_pic(res);
  ArtPic p{w, h, std::vector<uint8_t>((size_t)w * h * 4)};
  for (int y = 0; y < h; y++)
    for (int x = 0; x < w; x++) {
      int x0 = x * s.w / w, x1 = std::max(x0 + 1, (x + 1) * s.w / w), y0 = y * s.h / h, y1 = std::max(y0 + 1, (y + 1) * s.h / h);
      unsigned sum[4] = {}, n = 0;
      for (int sy = y0; sy < y1; sy++)
        for (int sx = x0; sx < x1; sx++, n++)
          for (int c = 0; c < 4; c++) sum[c] += s.px[((size_t)sy * s.w + sx) * 4 + c];
      for (int c = 0; c < 4; c++) p.px[((size_t)y * w + x) * 4 + c] = (uint8_t)(sum[c] / n);
    }
  std::lock_guard l(g_art_lock);
  return sized.try_emplace({res, w, h}, std::move(p)).first->second;
}

static std::vector<std::string> art_list(const Game& g, const char* what, const std::string& screen) {
  std::vector<std::string> v;
  if (const json* l = art_at(art_at(art_of(g), what), screen); l && l->is_array())
    for (auto& b : *l) if (b.is_string()) v.push_back(b);
  return v;
}

static const json* inline_screen(const Game& g, const std::string& screen) {
  const json* pic = art_at(art_of(g), screen);
  const json* bd = art_at(art_at(art_at(art_of(g), "box_data"), "screens"), screen);
  return (!pic || !pic->is_string()) && bd && bd->is_object() && bd->contains("size") ? bd : nullptr;
}

glm::vec4 Ui::art_rect(const Game& g, const std::string& screen, const std::string& box, int w, int h) {
  const json* pic = art_at(art_of(g), screen);
  const json* inl = inline_screen(g, screen);
  if ((!inl && (!pic || !pic->is_string())) || w <= 0 || h <= 0) return glm::vec4(0);
  ArtPic none;
  if (inl) none.w = (*inl)["size"][0].get<int>(), none.h = (*inl)["size"][1].get<int>();
  const ArtPic& p = inl ? none : art_pic(pic->get<std::string>());
  if (!inl && p.px.empty()) return glm::vec4(0);
  glm::vec4 c(0, 0, p.w, p.h); // "crop": the part fitted into the view
  const json* cr = art_at(art_of(g), "crop");
  if (cr && cr->is_object()) cr = art_at(cr, screen);
  if (cr && cr->is_array() && cr->size() == 4) c ={(*cr)[0].get<float>(), (*cr)[1].get<float>(), (*cr)[2].get<float>(), (*cr)[3].get<float>()};
  glm::vec2 sh = g.ui ? g.ui->shake : glm::vec2(0);
  float s = std::min(w / c.z, h / c.w), ox = floorf((w - c.z * s) / 2 - c.x * s + sh.x), oy = floorf((h - c.w * s) / 2 - c.y * s + sh.y);
  if (box.empty()) return {ox, oy, floorf(p.w * s), floorf(p.h * s)};
  if (box[0] == '@') { // "@n": the screen's n-th button
    std::vector<std::string> b = art_list(g, "buttons", screen);
    int n = atoi(box.c_str() + 1);
    return n >= 0 && n < (int)b.size() ? art_rect(g, screen, b[n], w, h) : glm::vec4(0);
  }
  const json& all = inl ? *art_at(art_of(g), "box_data") : art_boxes(art_of(g)->value("boxes", ""));
  if (const json* list = art_at(art_at(art_at(&all, "screens"), screen), "boxes"); list && list->is_array()) { // the picture maker's file:
    // {"screens": {screen: {"boxes": [{"label", "write_area": [x0, y0, x1, y1]}]}}}; "LABEL:n" is the n-th box of that label
    const size_t colon = box.rfind(':');
    const std::string want = colon == std::string::npos ? box : box.substr(0, colon);
    int skip = colon == std::string::npos ? 0 : atoi(box.c_str() + colon + 1);
    for (auto& b : *list)
      if (b.is_object() && b.value("label", "") == want && skip-- == 0) {
        const json& r = b.contains("write_area") && b["write_area"].is_array() ? b["write_area"] : b.value("inside", json::array());
        if (!r.is_array() || r.size() < 4) return glm::vec4(0);
        const float x0 = r[0].get<float>(), y0 = r[1].get<float>();
        return {ox + x0 * s, oy + y0 * s, (r[2].get<float>() - x0) * s, (r[3].get<float>() - y0) * s};
      }
    return glm::vec4(0);
  }
  const json* r = box[0] == '#' ? art_at(art_at(art_at(&all, "number_areas"), screen), box.substr(1)) : art_at(art_at(&all, screen), box);
  if (!r || !r->is_array() || r->size() != 4) return glm::vec4(0);
  return {ox + (*r)[0].get<float>() * s, oy + (*r)[1].get<float>() * s, (*r)[2].get<float>() * s, (*r)[3].get<float>() * s};
}

bool Ui::art(UiCanvas& cv, const std::string& screen, int sel, const std::vector<std::string>& hide) {
  const Game& g = cv.g;
  glm::vec4 r = art_rect(g, screen, "", cv.w, cv.h);
  if (r.z <= 0) return false;
  if (const json* inl = inline_screen(g, screen)) {
    bool clear = false;
    if (const json* k = art_at(art_of(g), "see_through_black"); k && k->is_array())
      for (auto& e : *k) clear |= e.is_string() && e.get<std::string>() == screen;
    const glm::vec4 metal(0.22f, 0.23f, 0.25f, 0.92f), amber = art_at(art_at(art_of(g), "accent"), screen) ? glm::vec4(hex_colour(art_of(g)->at("accent").value(screen, "#e0a030")), 1) : glm::vec4(0.88f, 0.63f, 0.19f, 1);
    if (!clear) fill(cv, 0, 0, (float)cv.w, (float)cv.h, glm::vec4(0.09f, 0.09f, 0.1f, 1));
    std::map<std::string, int> seen;
    int n = 0;
    for (auto& b : inl->value("boxes", json::array())) {
      const std::string lb = b.value("label", "");
      const int k = seen[lb]++;
      if (std::find(hide.begin(), hide.end(), lb) != hide.end()) continue;
      const glm::vec4 in = art_rect(g, screen, k ? lb + ":" + std::to_string(k) : lb, cv.w, cv.h);
      const bool on = sel >= 0 && n++ == sel;
      if (!clear) fill(cv, in.x, in.y, in.z, in.w, glm::vec4(0.14f, 0.15f, 0.16f, 1));
      fill(cv, in.x - 2, in.y - 2, in.z + 4, 2, metal), fill(cv, in.x - 2, in.y + in.w, in.z + 4, 2, metal);
      fill(cv, in.x - 2, in.y, 2, in.w, metal), fill(cv, in.x + in.z, in.y, 2, in.w, metal);
      fill(cv, in.x - 3, in.y - 3, in.z + 6, 1, on ? glm::vec4(1) : amber), fill(cv, in.x - 3, in.y + in.w + 2, in.z + 6, 1, on ? glm::vec4(1) : amber);
      if (b.value("text", false)) {
        const int size = std::clamp((int)(in.w * 0.3f), 8, 32);
        text(cv, in.x, in.y + floorf((in.w - size) * 0.5f), lb, on ? glm::vec4(1) : amber, size, 1, in.z);
      }
    }
    return true;
  }
  const ArtPic& p = art_scaled(art_of(g)->value(screen, ""), (int)r.z, (int)r.w);
  std::vector<glm::vec4> holes;
  for (auto& b : art_list(g, "see_through", screen)) holes.push_back(art_rect(g, screen, b, cv.w, cv.h));
  bool clear = false; // "see_through_black": [screen, ...]: the picture's black is not drawn (the 3D view shows)
  if (const json* k = art_at(art_of(g), "see_through_black"); k && k->is_array())
    for (auto& e : *k) clear |= e.is_string() && (e.get<std::string>() == screen || e.get<std::string>() == "*");
  if (clear) { // a see-through picture keeps only each box's frame (its fill would hide the 3D view); a box in "hide" (empty) goes whole
    std::map<std::string, int> seen;
    if (const json* l = art_at(art_at(art_at(&art_boxes(art_of(g)->value("boxes", "")), "screens"), screen), "boxes"); l && l->is_array())
      for (auto& b : *l) {
        if (!b.is_object()) continue;
        const std::string lb = b.value("label", "");
        const int n = seen[lb]++;
        glm::vec4 in = art_rect(g, screen, n ? lb + ":" + std::to_string(n) : lb, cv.w, cv.h);
        if (in.z <= 0) continue;
        if (std::find(hide.begin(), hide.end(), lb) != hide.end()) { // F2: the whole frame goes (its "inside" box, not the write area, and the frame's width round it)
          const float s = r.z / std::max(1, art_pic(art_of(g)->value(screen, "")).w), m = 14.0f * s;
          if (const json& ins = b.value("inside", json::array()); ins.is_array() && ins.size() == 4)
            in = {r.x + ins[0].get<float>() * s, r.y + ins[1].get<float>() * s, (ins[2].get<float>() - ins[0].get<float>()) * s, (ins[3].get<float>() - ins[1].get<float>()) * s};
          in += glm::vec4(-m, -m, 2 * m, 2 * m);
        }
        holes.push_back(in);
      }
  }
  glm::vec4 bar = g.ui ? col(g.ui->spec, "bg", "#000000") : glm::vec4(0, 0, 0, 1); // letterbox bars
  if (!clear) { // letterbox bars (a see-through picture has none)
    if (r.y > 0) fill(cv, 0, 0, (float)cv.w, r.y, bar);
    if (r.y + r.w < cv.h) fill(cv, 0, r.y + r.w, (float)cv.w, cv.h - r.y - r.w, bar);
    if (r.x > 0) fill(cv, 0, r.y, r.x, r.w, bar);
    if (r.x + r.z < cv.w) fill(cv, r.x + r.z, r.y, cv.w - r.x - r.z, r.w, bar);
  }
  for (int y = 0; y < p.h; y++) {
    int ty = (int)r.y + y;
    if (ty < 0 || ty >= cv.h) continue;
    uint8_t* row = cv.px + (size_t)(cv.h - 1 - ty) * cv.w * 4; // bottom row first
    glm::vec4 cut[16];
    int n = 0;
    for (auto& o : holes) if (n < 16 && ty >= o.y && ty < o.y + o.w) cut[n++] = o; // the boxes this row crosses
    for (int x = 0, tx = (int)r.x; x < p.w && tx < cv.w; x++, tx++) {
      if (tx < 0 || std::any_of(cut, cut + n, [&](const glm::vec4& o) { return tx >= o.x && tx < o.x + o.z; })) continue;
      const uint8_t* q = &p.px[((size_t)y * p.w + x) * 4];
      if (clear && q[0] + q[1] + q[2] < 36) continue;
      memcpy(row + tx * 4, q, 3), row[tx * 4 + 3] = 255;
    }
  }
  if (const json* nums = art_at(art_at(art_of(g), "numbers"), screen); nums && nums->is_object())
    for (auto& [box, var] : nums->items()) {
      glm::vec4 a = art_rect(g, screen, "#" + box, cv.w, cv.h);
      if (a.z <= 0 || !var.is_string()) continue;
      int size = std::clamp((int)(a.w * 0.6f), 8, 48);
      text(cv, a.x, a.y + floorf((a.w - hud_text_h(size)) / 2), num(value(g, var.get<std::string>())), glm::vec4(1, 0.97f, 0.88f, 1), size, 1, a.z);
    }
  if (const json* lb = art_at(art_at(art_of(g), "labels"), screen); lb && lb->is_object())
    for (auto& [box, word] : lb->items()) {
      const glm::vec4 a = art_rect(g, screen, box, cv.w, cv.h);
      if (a.z <= 0 || !word.is_string()) continue;
      const int least = art_of(g)->value("min_px", 8);
      int size = std::max(least, std::min(48, (int)(a.w * 0.5f)));
      while (size > least && hud_text_w(size, word.get<std::string>()) > a.z - 8) size--;
      const glm::vec4 c = art_at(art_at(art_of(g), "accent"), screen) ? glm::vec4(hex_colour(art_of(g)->at("accent").value(screen, "#e0a030")), 1) : glm::vec4(1, 0.97f, 0.88f, 1);
      const std::string wd = word.get<std::string>();
      const auto ls = hud_text_w(size, wd) > a.z - 8 ? wrap(wd, a.z - 8, size) : std::vector<std::string>{wd};
      const float lh = hud_text_h(size) + 3.0f, y0 = a.y + floorf((a.w - ls.size() * lh + 3) / 2);
      for (size_t i = 0; i < ls.size(); i++) text(cv, a.x, y0 + i * lh, fit_words(g, ls[i], a.z - 8, size), c, size, 1, a.z);
    }
  if (glm::vec4 b = sel >= 0 ? art_rect(g, screen, "@" + std::to_string(sel), cv.w, cv.h) : glm::vec4(0); b.z > 0) { // the picked button: a bright frame round its box
      glm::vec4 c(1, 0.92f, 0.45f, 1);
      fill(cv, b.x - 2, b.y - 2, b.z + 4, 2, c), fill(cv, b.x - 2, b.y + b.w, b.z + 4, 2, c), fill(cv, b.x - 2, b.y, 2, b.w, c), fill(cv, b.x + b.z, b.y, 2, b.w, c);
    }
  return true;
}

int Ui::art_button(const Game& g, const std::string& screen, glm::vec2 at, int w, int h) {
  for (int i = 0, n = (int)art_list(g, "buttons", screen).size(); i < n; i++)
    if (glm::vec4 b = art_rect(g, screen, "@" + std::to_string(i), w, h); b.z > 0 && at.x >= b.x && at.x < b.x + b.z && at.y >= b.y && at.y < b.y + b.w) return i;
  return -1;
}

bool Ui::picture_slice(UiCanvas& cv, const std::string& res, glm::ivec4 src, glm::vec4 r, float opacity, bool mirror) {
  const ArtPic& p = art_pic(res);
  if (p.px.empty() || r.z < 1 || r.w < 1 || src.x < 0 || src.y < 0 || src.z < 1 || src.w < 1 ||
      src.x + src.z > p.w || src.y + src.w > p.h) return false;
  const int width = int(r.z), height = int(r.w);
  for (int y=0; y<height; ++y) {
    int ty = int(r.y)+y;
    if (ty < 0 || ty >= cv.h) continue;
    uint8_t* row = cv.px + size_t(cv.h-1-ty)*cv.w*4;
    const int sy = src.y+y*src.w/height;
    for (int x=0; x<width; ++x) {
      int tx = int(r.x)+x;
      if (tx < 0 || tx >= cv.w) continue;
      const int sx = src.x+(mirror ? width-1-x : x)*src.z/width;
      const auto* q = p.px.data()+(size_t(sy)*p.w+sx)*4;
      const float alpha = q[3]/255.f*opacity;
      for (int c=0;c<3;++c) row[tx*4+c] = uint8_t(row[tx*4+c]*(1-alpha)+q[c]*alpha);
    }
  }
  return true;
}

bool Ui::picture(UiCanvas& cv, const std::string& res, glm::vec4 r, float a) {
  if (r.z < 1 || r.w < 1 || res.empty() || art_pic(res).px.empty()) return false; // missing file: the caller draws its plain stand-in
  const ArtPic& p = art_scaled(res, (int)r.z, (int)r.w);
  for (int y = 0; y < p.h; y++) {
    const int ty = (int)r.y + y;
    if (ty < 0 || ty >= cv.h) continue;
    uint8_t* row = cv.px + (size_t)(cv.h - 1 - ty) * cv.w * 4;
    for (int x = 0, tx = (int)r.x; x < p.w && tx < cv.w; x++, tx++) {
      if (tx < 0) continue;
      const uint8_t* q = &p.px[((size_t)y * p.w + x) * 4];
      const float k = q[3] / 255.0f * a;
      for (int c = 0; c < 3; c++) row[tx * 4 + c] = (uint8_t)(row[tx * 4 + c] * (1 - k) + q[c] * k);
    }
  }
  return true;
}

bool Ui::picture_contain(UiCanvas& cv, const std::string& res, glm::vec4 rect) {
  const auto& source = art_pic(res);
  if (source.px.empty()) return false;
  const float scale = std::min(rect.z / source.w, rect.w / source.h);
  const float width = std::max(1.f, std::floor(source.w * scale));
  const float height = std::max(1.f, std::floor(source.h * scale));
  return picture(cv, res, {std::floor(rect.x + (rect.z - width) / 2),
                           std::floor(rect.y + (rect.w - height) / 2), width, height});
}

struct ApprovedTitle {
  std::string dir;
  glm::ivec4 title{}, play{}, hit{};
  bool ready = false;
};

static ApprovedTitle load_approved_title(const char* title) {
  ApprovedTitle out;
  out.dir = std::string("res://assets/games/") + title + "/main-menu/";
  const Json config = read_json(res_path(out.dir + "manifest.json"));
  if (!config.is_object() || config.value("title", "") != title || json_get(config, "viewport") != Json::array({640, 480})) return out;
  const auto assets = json_get(config, "assets");
  auto placement = [&](const char* file, int w = 0, int h = 0) {
    const auto& image = art_pic(out.dir + file);
    const auto box = json_get(json_get(assets, file), "placement");
    if (image.px.empty() || !box.is_array() || box.size() != 4) return glm::ivec4(0);
    const auto r = box.get<std::array<int, 4>>();
    if (r[0] < 0 || r[1] < 0 || r[2] > 640 || r[3] > 480 ||
        r[2] - r[0] != image.w || r[3] - r[1] != image.h ||
        (w && (image.w != w || image.h != h))) return glm::ivec4(0);
    return glm::ivec4(r[0], r[1], r[2], r[3]);
  };
  out.title = placement("title.png");
  out.play = placement("play-selected.png");
  const auto hit = json_get(config, "play_hit_rect");
  if (!hit.is_array() || hit.size() != 4) return out;
  const auto r = hit.get<std::array<int, 4>>();
  out.hit = {r[0], r[1], r[2], r[3]};
  out.ready = placement("background.png", 640, 480).z == 640 && out.title.z > 0 && out.play.z > 0 &&
              placement("play-idle.png") == out.play && placement("play-pressed.png") == out.play &&
              out.hit.x >= out.play.x && out.hit.y >= out.play.y && out.hit.z <= out.play.z &&
              out.hit.w <= out.play.w && out.hit.x < out.hit.z && out.hit.y < out.hit.w;
  return out;
}

static const ApprovedTitle* approved_title_for(const Game& g) {
  if (g.state != "title" || g.front >= 0 || !g.hud_visible || g.hud_t > 0 || g.rec.is_null() ||
      (g.tac && g.tac->results_up)) return nullptr;
  const auto prompt = g.rec.value("prompt", "");
  if (prompt == "tetris") {
    static const auto tetris = load_approved_title("tetris");
    return tetris.ready ? &tetris : nullptr;
  }
  if (prompt == "valorant") {
    static const auto valorant = load_approved_title("valorant");
    return valorant.ready ? &valorant : nullptr;
  }
  return nullptr;
}

static glm::vec4 approved_rect(glm::ivec4 edges, int w, int h) {
  const float scale = std::min(w / 640.f, h / 480.f);
  const glm::vec2 offset{std::floor((w - 640 * scale) / 2), std::floor((h - 480 * scale) / 2)};
  const glm::vec2 top_left = glm::round(glm::vec2(edges.x, edges.y) * scale);
  const glm::vec2 bottom_right = glm::round(glm::vec2(edges.z, edges.w) * scale);
  return {offset + top_left, bottom_right - top_left};
}

static bool approved_contains(glm::vec4 rect, glm::vec2 at) {
  return at.x >= rect.x && at.x < rect.x + rect.z && at.y >= rect.y && at.y < rect.y + rect.w;
}

glm::vec4 Ui::approved_play_rect(const Game& g, int w, int h) {
  const auto* menu = approved_title_for(g);
  return menu ? approved_rect(menu->hit, w, h) : glm::vec4(0);
}

bool Ui::approved_title(UiCanvas& cv) {
  const auto* menu = approved_title_for(cv.g);
  if (!menu) return false;
  const bool hover = approved_contains(approved_rect(menu->hit, cv.w, cv.h), cv.pointer);
  const char* play = cv.g.approved_play_armed && hover ? "play-pressed.png" :
                     hover || !cv.g.approved_pointer_mode ? "play-selected.png" : "play-idle.png";
  fill(cv, 0, 0, cv.w, cv.h, {0, 0, 0, 1});
  picture(cv, menu->dir + "background.png", approved_rect({0, 0, 640, 480}, cv.w, cv.h));
  picture(cv, menu->dir + "title.png", approved_rect(menu->title, cv.w, cv.h));
  picture(cv, menu->dir + play, approved_rect(menu->play, cv.w, cv.h));
  return true;
}

bool Ui::approved_title_pointer(Game& g, glm::vec2 at, int w, int h, bool held, bool was_held, bool moved, bool focused) {
  if (g.doomer_hud()) return Doomer::UI::pointer(g, at, w, h, held, was_held, focused);
  const auto button = approved_play_rect(g, w, h);
  if (button.z <= 0 || !focused || g.ai || g.load_visible) {
    g.approved_play_armed = false;
    if (g.state != "title") g.approved_pointer_mode = false;
    return button.z > 0;
  }
  if (moved || held != was_held) g.approved_pointer_mode = true;
  const bool over = approved_contains(button, at);
  if (held && !was_held) g.approved_play_armed = over;
  if (!held && was_held) {
    const bool activate = g.approved_play_armed && over;
    g.approved_play_armed = false;
    if (activate) g.menu_choose(0);
  }
  return true;
}

void Ui::draw(const Game& g, uint8_t* px, int w, int h, glm::vec2 pointer) {
  if (!g.ui || (g.state != "play" && !showing_stage_results(g))) return;
  const UiState& u = *g.ui;
  UiCanvas cv{g, px, w, h, pointer};
  if (showing_stage_results(g)) {
    walk(g, &cv, pointer, w, h);
    return;
  }
  if (!u.panels.empty() && agent_panel(g, u.panels.back())) {
    walk(g, &cv, pointer, w, h);
    return;
  }
  if (u.screen && !art(cv, "hud") && u.spec.contains("bg")) fill(cv, 0, 0, (float)w, (float)h, col(u.spec, "bg", "#202838")); // "art": the play picture instead
  for (auto& m : mods()) if (m.draw) m.draw(g, cv);
  json hud = u.spec.value("hud", json::array());
  auto sub = [&](std::string t) { // "{name}" -> its value
    for (size_t a; (a = t.find('{')) != std::string::npos;) {
      size_t b = t.find('}', a);
      if (b == std::string::npos) break;
      t = t.substr(0, a) + nice(value(g, t.substr(a + 1, b - a - 1))) + t.substr(b + 1);
    }
    return t;
  };
  for (auto& wd : hud) {
    std::string kind = wd.value("kind", ""), name = wd.value("value", ""), label = wd.value("label", "");
    double v = value(g, name), most = wd.contains("max") ? (wd["max"].is_string() ? value(g, wd["max"]) : wd["max"].get<double>()) : 1;
    float ww = wd.value("w", kind == "bar" ? 60.0f : kind == "text" ? 140.0f : 0.0f), hh = wd.value("h", kind == "bar" ? 5.0f : kind == "text" ? 30.0f : 16.0f);
    std::string shown = kind == "timer" ? "" : sub(wd.value("text", label.empty() ? nice(v) : label + " " + nice(v)));
    if (kind == "timer") {
      if (!wd.value("show", true)) continue;
      const auto since = u.since.find(wd.value("after", ""));
      if (wd.contains("after") && since == u.since.end()) continue;
      const double run = u.clock - (since == u.since.end() ? 0 : since->second);
      double s = std::max(0.0, wd.contains("down") ? wd["down"].get<double>() - run : run);
      char t[16];
      snprintf(t, sizeof t, "%d:%02d", (int)s / 60, (int)s % 60);
      shown = (label.empty() ? "" : label + " ") + t;
    }
    if (kind == "counter" || kind == "label" || kind == "timer") ww = hud_text_w(8, shown) + (wd.contains("icon") ? 17 : 0);
    if (kind == "icons") ww = 9.0f * (float)std::clamp(v, 0.0, 20.0);
    if (kind == "bar" && !label.empty()) ww += hud_text_w(8, label) + 3;
    json at = wd.value("at", json{4, 4});
    float x = at[0].get<float>(), y = at[1].get<float>();
    if (x < 0) x += w - ww;
    if (y < 0) y += h - hh;
    glm::vec4 c = col(wd, "colour", kind == "bar" ? "#d8402a" : "#ffffff");
    if (kind == "bar") bar(cv, x, y, ww - (label.empty() ? 0 : hud_text_w(8, label) + 3), hh, most > 0 ? (float)(v / most) : 0, c, label);
    else if (kind == "counter" || kind == "timer") counter(cv, x, y, wd.value("icon", ""), shown, c);
    else if (kind == "label") text(cv, x, y, shown, c);
    else if (kind == "icons") // lives: one mark each (a 16 px icon shrunk to every second pixel is not readable: 8 px marks)
      for (int i = 0; i < (int)std::clamp(v, 0.0, 20.0); i++) icon(cv, wd.value("icon", "heart"), x + i * 17, y, wd.value("colours", json()));
    else if (kind == "text") text_box(cv, x, y, ww, hh, sub(wd.value("text", "")));
  }
  const auto timer = g.rec.find("timer_hud");
  if (timer != g.rec.end() && timer->is_object()) draw_timer(cv, *timer);
  const auto currency = g.rec.find("currency_hud");
  if (currency != g.rec.end() && currency->is_object() && currency->value("enabled", true))
    draw_currency(cv, *currency);
  if (!u.pops.empty()) {
    glm::mat4 view = glm::inverse(camera(g)), proj = glm::perspective(glm::radians(g.top ? g.top->fov : g.fp ? 70.0f : 50.0f), (float)w / h, 0.2f, 120.0f);
    for (auto& p : u.pops) {
      float age = (float)(u.clock - p.t);
      glm::vec2 s(p.at.x, p.at.y);
      if (p.world) {
        glm::vec4 clip = proj * view * glm::vec4(p.at, 1);
        if (clip.w <= 0.01f) continue;
        s = glm::vec2((clip.x / clip.w * 0.5f + 0.5f) * w, (0.5f - clip.y / clip.w * 0.5f) * h);
      }
      text(cv, s.x - hud_text_w(8, p.text) / 2, s.y - 12 * age, p.text, glm::vec4(glm::vec3(p.c), p.c.a * (1 - age)));
    }
  }
  walk(g, &cv, pointer, w, h);
}

std::string Ui::plan(Game& g) {
  if (!g.ui || (!g.ui->screen && g.ui->panels.empty())) return "";
  std::string goal = !g.ach_goal.empty() ? g.ach_goal : g.ui->panels.empty() && !g.ui->goal.empty() ? g.ui->goal : g.ui->panels.empty() ? "Goal: play the screen's buttons" : "Goal: " + to_lower(g.ui->panels.back().title.empty() ? std::string("read the message") : g.ui->panels.back().title);
  return goal + ". Plan: " + (g.ui->why.empty() ? std::string("choose a button") : g.ui->why) + ".";
}

void Ui::ach_view(const Game& g, json& view) {
  if (g.ui) view["vars"] = g.ui->vars, view["time"] = g.ui->clock;
  double m = 0;
  for (auto& s : sources())
    if (s(g, "money", m)) view["money"] = m;
}

json Ui::save(const Game& g) {
  if (!g.ui) return nullptr;
  return {{"vars", g.ui->vars}, {"clock", g.ui->clock}, {"sel", g.ui->sel}, {"fired", g.ui->fired}};
}

void Ui::restore(Game& g, const json& j) {
  if (!g.ui || !j.is_object()) return;
  g.ui->vars = j.value("vars", g.ui->vars), g.ui->clock = j.value("clock", 0.0), g.ui->sel = j.value("sel", 0);
  for (auto& f : j.value("fired", json::array())) g.ui->fired.insert(f.get<int>());
}
