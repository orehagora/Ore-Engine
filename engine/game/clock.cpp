// Base world_clock_calendar_weather (clock.h says what a record turns on). Behaviour here; numbers and names in the
// record's "clock" over DEFAULTS. Per drawn frame: env() is a few multiplies; per rules step: a handful of compares
// (seasons and events are short lists, the weather a hash once a step).
#include "clock.h"
#include "achievements.h"
#include "combat.h"
#include "game.h"
#include "progress.h"
#include "ps1.h"
#include "sandbox.h"
#include <SDL3/SDL_keyboard.h>
#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <ctime>
using nlohmann::json;

static const char* DEFAULTS = R"({
  "day_s": 600, "start": 0.08, "sunrise_h": 6, "speeds": [1, 4, 16], "speed_key": "T", "show": true, "announce": true,
  "real_time": false, "year_starts_month": 3, "catch_up": true, "catch_up_max_days": 7, "seed": 1, "season_days": 7,
  "seasons": [{"name": "spring", "weather": {"clear": 3, "cloudy": 2, "rain": 2, "fog": 1}},
              {"name": "summer", "weather": {"clear": 5, "cloudy": 1, "storm": 1}},
              {"name": "autumn", "weather": {"clear": 2, "cloudy": 2, "rain": 2, "fog": 2}},
              {"name": "winter", "weather": {"clear": 2, "cloudy": 2, "snow": 3, "fog": 1}}],
  "events": [], "night_sky": "#0c1022", "night_ambient": "#2c3450",
  "weather": {"every_h": 6, "blend_h": 0.5, "states": {
    "clear": {}, "cloudy": {"sky": "#8a909a", "dim": 0.25},
    "rain": {"sky": "#5d6570", "dim": 0.45, "fog": [12, 40], "wet": 1},
    "storm": {"sky": "#3a3f4a", "dim": 0.65, "fog": [8, 30], "wet": 1, "wind": 1},
    "fog": {"sky": "#a8acb0", "dim": 0.2, "fog": [4, 18]},
    "snow": {"sky": "#c8ccd4", "dim": 0.3, "fog": [10, 34], "cold": 1}}}
})";

std::function<double()> Clock::now = [] { return std::chrono::duration<double>(std::chrono::system_clock::now().time_since_epoch()).count(); };

static double num(const json& j, const char* k, double fb) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<double>() : fb; }
static const json& cfg(const Game& g) { return g.clk->cfg; }
static bool real(const Game& g) { return cfg(g).value("real_time", false); }
static double& tod(Game& g) { return g.box ? g.box->day : g.clk->own; }
static double tod(const Game& g) { return g.box ? g.box->day : g.clk->own; }
static double sunrise(const Game& g) { return g.clk ? num(cfg(g), "sunrise_h", 6) : 6; }
static double hour_of(double t, double rise) { return fmod(rise + 24.0 * t + 48.0, 24.0); }
static double curve(double t) { return std::clamp(sin(6.283185307179586 * t) * 3.0 + 0.25, 0.0, 1.0); } // the sandbox's sun
static double abs_h(const Game& g) { return (g.clk->day - 1) * 24.0 + Clock::hour(g); }
static const json& wcfg(const Game& g) { // {} when the record turned weather off (or gave it no states)
  static const json none = json::object();
  const json& w = cfg(g)["weather"];
  return w.is_object() && w.contains("states") && w["states"].is_object() && !w["states"].empty() ? w : none;
}
static const json& states(const Game& g) { static const json none = json::object(); const json& w = wcfg(g); return w.empty() ? none : w["states"]; }
static std::string name_of(const json& s) { return s.is_string() ? s.get<std::string>() : s.value("name", ""); }
static int days_of(const Game& g, const json& s) { return std::max(1, (int)num(s, "days", num(cfg(g), "season_days", 7))); }
static int year_len(const Game& g) {
  int n = 0;
  for (auto& s : cfg(g)["seasons"]) n += days_of(g, s);
  return std::max(1, n);
}
static int speeds(const Game& g) { const json& sp = cfg(g)["speeds"]; return sp.is_array() && !sp.empty() ? (int)sp.size() : 1; }
static double speed_x(const Game& g, int i) { const json& sp = cfg(g)["speeds"]; return sp.is_array() && i >= 0 && i < (int)sp.size() && sp[i].is_number() ? sp[i].get<double>() : 1.0; }
static std::string xs(const Game& g, int i) { char b[16]; snprintf(b, sizeof b, "x%g", speed_x(g, i)); return b; }
static std::tm local(double at) {
  std::time_t t = (std::time_t)at;
  std::tm m{};
  localtime_s(&m, &t);
  return m;
}
static void tell(Game& g, const std::string& text) {
  if (!cfg(g).value("announce", true)) return;
  if (g.box) g.box->tell(text, 3.0f);
  else g.hud = text, g.hud_t = 3.0f;
}
static void said(Game& g, const std::string& e, const std::string& w) { if (g.happened) g.happened(e, w); }

static ClockDate date_of(const Game& g, int day) { // a simulated day's date
  ClockDate d;
  d.day = day;
  int len = year_len(g), i = (day - 1) % len;
  d.year = (day - 1) / len + 1, d.doy = i + 1;
  const json& ss = cfg(g)["seasons"];
  for (size_t k = 0; k < ss.size(); k++) {
    int n = days_of(g, ss[k]);
    if (i < n) { d.season = (int)k, d.sday = i + 1; break; }
    i -= n;
  }
  return d;
}

ClockDate Clock::date(const Game& g) {
  if (!real(g)) return date_of(g, g.clk->day);
  std::tm m = local(now());
  ClockDate d;
  d.day = g.clk->day, d.year = m.tm_year + 1900, d.doy = m.tm_yday + 1, d.month = m.tm_mon + 1, d.mday = m.tm_mday;
  int n = std::max(1, (int)cfg(g)["seasons"].size());
  d.season = ((m.tm_mon + 1 - (int)num(cfg(g), "year_starts_month", 3) + 12) % 12) * n / 12, d.sday = 0; // shortcut: no day-of-season in real time; date events use month + day
  return d;
}

static bool dated(const json& ev, const ClockDate& d, const json& seasons) {
  if (ev.contains("month")) return d.month == (int)num(ev, "month", 0) && d.mday == (int)num(ev, "day", 1);
  if (ev.contains("season")) return d.season < (int)seasons.size() && name_of(seasons[d.season]) == ev.value("season", "") && d.sday == (int)num(ev, "day", 1);
  if (ev.contains("every")) { int e = std::max(1, (int)num(ev, "every", 1)), f = (int)num(ev, "from", 1); return d.day >= f && (d.day - f) % e == 0; }
  return d.doy == (int)num(ev, "day", -1);
}

double Clock::hour(const Game& g) { return hour_of(tod(g), sunrise(g)); }
std::string Clock::season(const Game& g) { const json& ss = cfg(g)["seasons"]; ClockDate d = date(g); return d.season < (int)ss.size() ? name_of(ss[d.season]) : ""; }
std::string Clock::weather(const Game& g) { return g.clk ? g.clk->weather : ""; }
double Clock::wnum(const Game& g, const std::string& key) {
  if (!g.clk || g.clk->weather.empty()) return 0;
  const json& st = states(g);
  return st.contains(g.clk->weather) ? num(st[g.clk->weather], key.c_str(), 0) : 0;
}
std::vector<std::string> Clock::today(const Game& g) {
  std::vector<std::string> out;
  ClockDate d = date(g);
  for (auto& ev : cfg(g)["events"])
    if (dated(ev, d, cfg(g)["seasons"])) out.push_back(ev.value("name", ""));
  return out;
}

static double fade(const Game& g) { return std::clamp((abs_h(g) - g.clk->changed_h) / std::max(1e-6, num(wcfg(g), "blend_h", 0.5)), 0.0, 1.0); }
static double dim(const Game& g, const std::string& w) { const json& st = states(g); return st.contains(w) ? num(st[w], "dim", 0) : 0; }
double Clock::daylight(const Game& g) {
  double sun = g.box ? g.box->daylight() : curve(tod(g)), b = fade(g);
  return sun * (1 - dim(g, g.clk->weather) * b - dim(g, g.clk->was) * (1 - b));
}

static uint64_t mix64(uint64_t x) { // splitmix64
  x += 0x9e3779b97f4a7c15ull;
  x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ull;
  x = (x ^ (x >> 27)) * 0x94d049bb133111ebull;
  return x ^ (x >> 31);
}
static std::string pick(const Game& g, double h) { // the season's weights, by a hash of the seed and the period
  const json& st = states(g);
  const json& ss = cfg(g)["seasons"];
  ClockDate d = Clock::date(g);
  json w = d.season < (int)ss.size() && ss[d.season].is_object() && ss[d.season].contains("weather") ? ss[d.season]["weather"] : json::object();
  if (w.empty())
    for (auto& [k, v] : st.items()) w[k] = 1;
  double total = 0;
  for (auto& [k, v] : w.items()) total += st.contains(k) && v.is_number() ? std::max(0.0, v.get<double>()) : 0;
  if (total <= 0) return "";
  uint64_t period = (uint64_t)(int64_t)floor(h / std::max(0.1, num(wcfg(g), "every_h", 6)));
  double r = (mix64((uint64_t)(int64_t)num(cfg(g), "seed", 1) * 1000003ull + period) >> 11) * (1.0 / 9007199254740992.0) * total;
  for (auto& [k, v] : w.items()) {
    double x = st.contains(k) && v.is_number() ? std::max(0.0, v.get<double>()) : 0;
    if (x > 0 && (r -= x) < 0) return k;
  }
  return "";
}

static void update(Game& g) { // season, weather and calendar after the time moved
  ClockState& s = *g.clk;
  std::string sea = Clock::season(g);
  if (sea != s.season) {
    bool first = s.season.empty();
    s.season = sea;
    said(g, "season", sea);
    if (!first) tell(g, to_upper(sea));
  }
  if (!wcfg(g).empty()) {
    double h = abs_h(g);
    if (!s.forced.empty() && h >= s.forced_until) s.forced.clear();
    std::string w = s.forced.empty() ? pick(g, h) : s.forced;
    if (w != s.weather) {
      s.was = s.weather, s.changed_h = s.weather.empty() ? -1e9 : h; // the first weather is there at once
      s.weather = w;
      said(g, "weather", w);
    }
  }
  const json& evs = cfg(g)["events"];
  if (s.fired.size() != evs.size()) s.fired.assign(evs.size(), 0);
  ClockDate d = Clock::date(g);
  double hr = Clock::hour(g);
  for (size_t i = 0; i < evs.size(); i++)
    if (s.fired[i] != s.day && hr >= num(evs[i], "hour", 0) && dated(evs[i], d, cfg(g)["seasons"])) {
      s.fired[i] = s.day;
      said(g, "calendar", evs[i].value("name", ""));
      tell(g, to_upper(evs[i].value("name", "")) + " TODAY");
    }
  if (g.arena) g.arena->daylight = (float)Clock::daylight(g); // the walking sim's creatures (burn in daylight, leave at dawn)
}

void Clock::setup(Game& g) {
  g.clk = nullptr;
  if (!g.rec.is_object() || !g.rec.contains("clock") || !g.rec["clock"].is_object()) return;
  auto s = std::make_shared<ClockState>();
  const json& r = g.rec["clock"];
  json c = json::parse(DEFAULTS);
  for (auto& [k, v] : r.items())
    if (k == "weather" && v.is_object()) for (auto& [wk, wv] : v.items()) c["weather"][wk] = wv;
    else c[k] = v;
  if (r.contains("weather") && !r["weather"].is_object()) c["weather"] = json::object(); // false: no weather
  if (g.box && !r.contains("day_s")) c["day_s"] = num(g.rec["sandbox"], "day", 600); // the sandbox's own day length
  if (g.box && !r.contains("seed")) c["seed"] = num(g.rec["sandbox"], "seed", 1);
  s->cfg = c;
  s->own = num(c, "start", 0.08);
  s->key = c.contains("speed_key") ? (int)SDL_GetScancodeFromName(c.value("speed_key", "").c_str()) : g.key("time"); // its own key, else the key table's
  g.clk = s;
  if (g.box && r.contains("start") && g.box->saved.empty()) g.box->day = s->own; // else the sandbox's day_start or its save
  s->last_h = hour(g);
  if (real(g)) step(g, 0);
  if (g.box && g.box->saved.is_object() && g.box->saved.contains("clock")) load(g, json::parse(g.box->saved["clock"].dump()), true);
}

bool Clock::aims(const Game& g) {
  std::string a = Ach::aim(g);
  for (const char* p : {"/ev/new_day", "/ev/season", "/ev/weather", "/ev/calendar"})
    if (a.rfind(p, 0) == 0) return g.clk != nullptr;
  return false;
}

void Clock::step(Game& g, double dt) {
  ClockState& s = *g.clk;
  double& t = tod(g);
  int n = speeds(g);
  if (g.ai) s.speed = aims(g) ? n - 1 : 0; // the auto-player hurries time only for a clock goal
  else if (g.keys && !g.typing && s.key > 0 && s.key < 512) {
    bool k = g.keys[s.key];
    if (k && !s.held) s.speed = (s.speed + 1) % n, tell(g, "TIME " + to_upper(xs(g, s.speed)));
    s.held = k;
  }
  if (real(g)) {
    double at = now();
    std::tm m = local(at), mid = m;
    mid.tm_hour = 12, mid.tm_min = mid.tm_sec = 0;
    t = fmod((m.tm_hour + m.tm_min / 60.0 + m.tm_sec / 3600.0 - sunrise(g)) / 24.0 + 2.0, 1.0);
    int d = (int)(_mkgmtime(&mid) / 86400);
    if (d != s.day) {
      bool first = s.day == 1 && s.season.empty();
      s.day = d;
      if (!first) said(g, "new_day", std::to_string(d));
    }
  } else {
    t = (float)fmod(t + (float)(dt * speed_x(g, s.speed)) / (float)std::max(1e-3, num(cfg(g), "day_s", 600)), 1.0); // the sandbox's own sum, in its floats
    double h = hour(g);
    // the 0.01: not the float rounding of a time set from outside
    if (h < s.last_h - 0.01) s.day++, said(g, "new_day", std::to_string(s.day)); // past midnight (also a sleep through it)
  }
  s.last_h = hour(g);
  update(g);
}

void Clock::advance(Game& g, double hours) {
  if (!g.clk || hours <= 0 || real(g)) return;
  double H = abs_h(g) + hours;
  int day = (int)floor(H / 24.0) + 1;
  double hr = H - (day - 1) * 24.0;
  g.clk->day = day;
  tod(g) = fmod((hr - sunrise(g)) / 24.0 + 2.0, 1.0);
  g.clk->last_h = hour(g);
}

void Clock::set_weather(Game& g, const std::string& state, double hours) {
  if (!g.clk) return;
  g.clk->forced = state, g.clk->forced_until = abs_h(g) + hours;
  update(g);
}

void Clock::env(const Game& g, View& v) {
  if (!g.clk) return;
  const json& c = cfg(g);
  double t = tod(g);
  float light = (float)(g.box ? g.box->daylight() : curve(t));
  if (!g.box) { // the walking sim: the sandbox's own sky, light and turning sun (the sandbox does this itself)
    v.sky = glm::mix(hex_colour(c.value("night_sky", "#0c1022")), v.sky, light);
    v.ambient = glm::mix(srgb_to_linear(hex_colour(c.value("night_ambient", "#2c3450"))) * 0.7f, v.ambient, light);
    glm::mat4 r = glm::rotate(glm::rotate(glm::mat4(1), glm::radians(30.0f), {0, 1, 0}), (float)(-6.283185307179586 * t), {1, 0, 0});
    v.sun = glm::vec3(r * glm::vec4(0, 0, 1, 0)) * light;
  }
  const json& st = states(g);
  double b = fade(g);
  auto look = [&](const std::string& w, float k) { // one weather's look at weight k
    if (k <= 0 || !st.contains(w)) return;
    const json& s = st[w];
    if (s.contains("sky")) v.sky = glm::mix(v.sky, hex_colour(s["sky"]) * (0.15f + 0.85f * light), k);
    float d = (float)num(s, "dim", 0) * k;
    v.ambient *= 1 - d * 0.5f, v.sun *= 1 - d;
    if (s.contains("fog") && s["fog"].is_array() && s["fog"].size() == 2) {
      float f0 = s["fog"][0].get<float>(), f1 = s["fog"][1].get<float>();
      if (v.fog.z <= 0) v.fog = glm::vec3(f0, f1, k);
      else v.fog.x = glm::mix(v.fog.x, std::min(v.fog.x, f0), k), v.fog.y = glm::mix(v.fog.y, std::min(v.fog.y, f1), k), v.fog.z = std::max(v.fog.z, k);
    }
  };
  look(g.clk->was, (float)(1 - b));
  look(g.clk->weather, (float)b);
}

static std::string two(int n) { return (n < 10 ? "0" : "") + std::to_string(n); }
std::string Clock::line(const Game& g) {
  if (!g.clk || !cfg(g).value("show", true)) return "";
  static const char* MON[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
  ClockDate d = date(g);
  int mins = (int)(hour(g) * 60 + 1e-6) % 1440, h = mins / 60, m = mins % 60;
  std::string out = real(g) ? std::to_string(d.mday) + " " + MON[std::clamp(d.month - 1, 0, 11)]
                            : "Day " + std::to_string(d.day) + (d.year > 1 ? ", year " + std::to_string(d.year) : "") + ", " + season(g) + " " + std::to_string(d.sday);
  out += ", " + two(h) + ":" + two(m);
  if (!g.clk->weather.empty()) out += ", " + g.clk->weather;
  if (!real(g) && g.clk->speed > 0) out += ", " + xs(g, g.clk->speed);
  return out;
}

std::string Clock::plan(const Game& g) {
  if (!g.ai || !aims(g)) return "";
  std::string a = Ach::aim(g);
  std::string fast = real(g) ? "wait on the real clock" : "speed time up (" + xs(g, speeds(g) - 1) + ")";
  if (a.rfind("/ev/calendar", 0) == 0) {
    std::string want = a.size() > 13 ? a.substr(13) : "";
    const json& evs = cfg(g)["events"];
    for (size_t i = 0; i < evs.size() && !real(g); i++)
      if (want.empty() || evs[i].value("name", "") == want)
        for (int k = 0; k < 2 * year_len(g); k++) // the next day it falls on, not counting today's once it has been
          if (dated(evs[i], date_of(g, g.clk->day + k), cfg(g)["seasons"]) && !(k == 0 && i < g.clk->fired.size() && g.clk->fired[i] == g.clk->day))
            return fast + " and wait for the " + evs[i].value("name", "") + (k == 0 ? " today" : " in " + std::to_string(k) + (k == 1 ? " day" : " days"));
    return fast + " and wait for " + (want.empty() ? std::string("the next date on the calendar") : "the " + want);
  }
  if (a.rfind("/ev/season", 0) == 0) return fast + " until the season after " + g.clk->season;
  if (a.rfind("/ev/weather", 0) == 0) return fast + " until the weather turns (" + g.clk->weather + " now)";
  return fast + " until day " + std::to_string(g.clk->day + 1);
}

json Clock::save(const Game& g) {
  const ClockState& s = *g.clk;
  return {{"t", tod(g)}, {"day", s.day}, {"speed", s.speed}, {"fired", s.fired}, {"season", s.season}, {"weather", s.weather}, {"was", s.was},
          {"changed_h", s.changed_h}, {"forced", s.forced}, {"forced_until", s.forced_until}, {"wall", now()}};
}

void Clock::load(Game& g, const json& j, bool catch_up) {
  if (!g.clk || !j.is_object()) return;
  ClockState& s = *g.clk;
  tod(g) = num(j, "t", tod(g)), s.day = (int)num(j, "day", 1), s.speed = (int)num(j, "speed", 0);
  if (j.contains("fired") && j["fired"].is_array()) s.fired = j["fired"].get<std::vector<int>>();
  s.season = j.value("season", ""), s.weather = j.value("weather", ""), s.was = j.value("was", "");
  s.changed_h = num(j, "changed_h", -1e9), s.forced = j.value("forced", ""), s.forced_until = num(j, "forced_until", 0);
  s.last_h = hour(g);
  if (!catch_up || real(g) || !cfg(g).value("catch_up", true) || !j.contains("wall")) return;
  double away = now() - num(j, "wall", now()), day_s = std::max(1e-3, num(cfg(g), "day_s", 600));
  double hours = std::min(away / day_s * 24.0, num(cfg(g), "catch_up_max_days", 7) * 24.0);
  if (hours <= 0) return;
  advance(g, hours);
  int days = (int)(hours / 24.0);
  if (days > 0) said(g, "away", std::to_string(days)), tell(g, "AWAY " + std::to_string(days) + (days == 1 ? " DAY" : " DAYS"));
}

// a walking sim's continue points and save slots keep the clock (a death never turns time back)
static bool part = Progress::part(
    "clock", [](Game& g) { return g.clk ? Clock::save(g) : json(); },
    [](Game& g, const json& j, bool died) { if (!died) Clock::load(g, j, true); });
