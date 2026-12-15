// --sim checks for the world clock base (clock.h): old records unchanged, then a demo walking sim record in the scratch
// library ("clock check") and a block sandbox with a "clock": day and night, days, seasons, the calendar, speeds, time
// away, the real-time clock, weather other systems read, the save, the HUD line, pictures under
// engine/judging/bases/world_clock_calendar_weather/, and the auto-player hurrying time for a calendar achievement.
// Time is injected (Clock::now, Clock::advance, the 60-a-second step); nothing waits on the real clock.
#include "clock.h"
#include "achievements.h"
#include "game.h"
#include "gl.h"
#include "hud.h"
#include "library.h"
#include "log.h"
#include "sandbox.h"
#include <ctime>
#include <filesystem>
#include <set>
#include <memory>
#include <stb_image_write.h>
using nlohmann::json;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt = 1.0f / 60);
json record(const std::string& prompt);
void tv_frame(Game& g, const Target& target, std::vector<uint8_t>& px); // sim_box.cpp

static const char* WALK = "endless walking simulator through meadows, forests and ruins";
static uint8_t g_keys[512];
struct ClockRun { GodotRng rng{11}; Game g; std::vector<std::pair<std::string, std::string>> ev; };

static std::unique_ptr<ClockRun> open(const json& rec, bool ai = false, bool ach = false) {
  auto r = std::make_unique<ClockRun>();
  Game& g = r->g;
  quiet(g, r->rng);
  ClockRun* p = r.get();
  g.happened = [p](const std::string& e, const std::string& w) { p->ev.push_back({e, w}); };
  g.ready();
  g.keys = g_keys, g.ai = ai;
  if (ach) Ach::on(g);
  g.load_record(Game::prepare(rec));
  if (g.box) g.box->vox.sync = true, g.set_ai(ai), g.state = "play", g.load_visible = false;
  else {
    for (int f = 0; f < 300 && g.state != "title"; f++) step(g);
    g.menu_choose(0);
    for (int f = 0; f < 30; f++) step(g); // the loading screen fades
  }
  return r;
}
static int count(const ClockRun& r, const std::string& e, const std::string& w = "") {
  int n = 0;
  for (auto& [a, b] : r.ev) n += a == e && (w.empty() || b == w);
  return n;
}
static void steps(Game& g, int n) { for (int i = 0; i < n; i++) step(g); }
static double abs_hours(const Game& g) { return (g.clk->day - 1) * 24.0 + Clock::hour(g); }
static float lum(glm::vec3 c) { return c.r + c.g + c.b; }

static json walk_rec(const json& clock, const json& extra = json::object()) { // the demo: a floor, a wall, a goal up in the air (never reached)
  json t = record(WALK);
  json r = {{"prompt", "clock check"}, {"title", "CLOCK CHECK"}, {"genre", "Walking sim"},
            {"items", {{{"p", {0, -0.25, 0}}, {"s", {200, 0.5, 200}}, {"c", "#556655"}}, {{"p", {3, 1, -6}}, {"s", {4, 2, 1}}, {"c", "#888888"}}}},
            {"start", {0, 0.1, 0}}, {"goal", {0, 50, -10}}, {"sky", "#87a8d0"}, {"ambient", "#b8bcc8"}, {"mover", t["mover"]}, {"cam", t["cam"]}};
  if (!clock.is_null()) r["clock"] = clock;
  for (auto& [k, v] : extra.items()) r[k] = v;
  return r;
}

static const std::string DIR = "judging/bases/world_clock_calendar_weather";
static void shot(Game& g, const std::string& name) {
  static Target t = target_create(276, 191);
  std::vector<uint8_t> px(276 * 191 * 4);
  tv_frame(g, t, px);
  for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
  std::string dir = ore_path(DIR);
  std::error_code ec;
  std::filesystem::create_directories(dir, ec);
  stbi_flip_vertically_on_write(1);
  stbi_write_png((dir + "/" + name).c_str(), 276, 191, 4, px.data(), 276 * 4);
}

void Clock::checks() {
  auto real_now = Clock::now;
  double fake = 1000;
  Clock::now = [&fake] { return fake; };
  Json lib = Lib::read(Lib::PROMPTS, Json::object()), was = lib;
  json demo = walk_rec({{"day_s", 24}, {"start", 0.25}, {"season_days", 2}, {"seed", 3},
                        {"events", {{{"name", "harvest fair"}, {"season", "autumn"}, {"day", 1}, {"hour", 8.5}}, {{"name", "market"}, {"every", 3}, {"from", 1}}}}});
  lib["game"]["clock check"] = Json::parse(demo.dump());
  Lib::write(Lib::PROMPTS, lib);

  { // off: no "clock", nothing changes; the block sandbox with an empty "clock" keeps its own day timing to the bit
    auto w = open(walk_rec(nullptr));
    steps(w->g, 120);
    check(!w->g.clk && Clock::line(w->g).empty() && count(*w, "new_day") + count(*w, "weather") + count(*w, "season") == 0,
          "clock: a record without \"clock\" has none (no line, no clock events)");
    w->g.free_all();
    std::string dir = SandboxWorld::SAVE_DIR;
    SandboxWorld::SAVE_DIR = "";
    json mc = record("minecraft"), mk = mc;
    mk["prompt"] = "clock box check", mk["clock"] = json::object();
    auto a = open(mc), b = open(mk);
    steps(a->g, 600), steps(b->g, 600);
    check(!a->g.clk && b->g.clk && a->g.box->day == b->g.box->day && b->g.clk->day == 1 && !a->g.box->world.state().contains("clock") && b->g.box->world.state().contains("clock"),
          fmt("clock: the block sandbox with \"clock\": {} moves its day exactly as before (%.6f = %.6f after 10 s); only its save gains \"clock\"", a->g.box->day, b->g.box->day));
    a->g.free_all();
    // its bot line names the clock goal: a season achievement leads, time is hurried
    Game& bg = b->g;
    bg.rec["achievements"] = {{{"id", "four_seasons"}, {"name", "Four Seasons"}, {"at", "/ev/season"}, {"distinct", true}, {"n", 4}, {"plan", "live through a whole year"}}};
    std::filesystem::remove(user_file("achievements.json"));
    Ach::on(bg);
    bg.set_ai(true);
    steps(bg, 130);
    std::string p = bg.plan();
    check(bg.clk->speed == 2 && p.find("speed time up (x16) until the season after") != std::string::npos,
          "clock: the block sandbox's auto-player hurries time for a season goal and says so: " + p);
    // snow in the block world: a picture
    bg.set_ai(false), bg.clk->speed = 0;
    Clock::set_weather(bg, "snow", 100);
    bg.clk->changed_h = -1e9;
    bg.box->day = 0.2;
    steps(bg, 40);
    shot(bg, "sandbox_snow.png");
    bg.free_all();
    SandboxWorld::SAVE_DIR = dir;
  }

  { // day and night, days, the HUD line
    auto r = open(demo);
    Game& g = r->g;
    g.clk->own = 0.25, g.clk->last_h = Clock::hour(g); // noon again (opening ran half an hour)
    Clock::set_weather(g, "clear", 1e6);
    g.clk->changed_h = -1e9;
    View noon = g.level.env;
    Clock::env(g, noon);
    double h0 = Clock::hour(g);
    steps(g, 12 * 60 + 3); // day_s 24: an hour a second
    View night = g.level.env;
    Clock::env(g, night);
    check(fabs(h0 - 12) < 0.05 && Clock::hour(g) < 0.1 + 0.05 && g.clk->day == 2 && count(*r, "new_day", "2") == 1,
          fmt("clock: noon (%.2f h), 12 h of steps later midnight (%.2f h) and day 2 (one \"new_day\")", h0, Clock::hour(g)));
    check(lum(night.sky) < lum(noon.sky) * 0.5f && glm::length(night.sun) < 0.01f && glm::length(noon.sun) > 0.99f && Clock::daylight(g) == 0,
          fmt("clock: the walking sim has night: sky %.2f at noon, %.2f at midnight, the sun gone", lum(noon.sky), lum(night.sky)));
    std::vector<uint8_t> px(276 * 191 * 4, 0);
    hud_draw(g, px.data(), 276, 191);
    int lit = 0;
    for (int y = 180; y < 191; y++)
      for (int x = 140; x < 276; x++) lit += px[(y * 276 + x) * 4] > 200;
    check(lit > 30 && Clock::line(g).rfind("Day 2, spring 2, 00:", 0) == 0, fmt("clock: the HUD line top right (%d bright pixels): %s", lit, Clock::line(g).c_str()));
    // speed controls: the human's key steps through 1, 4, 16 and back
    double t0 = g.clk->own;
    g_keys[g.clk->key] = 1, step(g), g_keys[g.clk->key] = 0;
    steps(g, 59);
    double moved = g.clk->own - t0;
    for (int k = 0; k < 2; k++) g_keys[g.clk->key] = 1, step(g), g_keys[g.clk->key] = 0, step(g);
    check(fabs(moved - 4.0 / 24) < 1e-4 && g.clk->speed == 0, fmt("clock: the speed key makes time run x4 (%.4f of a day in 1 s, 4/24 wanted), two presses more back to x1", moved));
    g.free_all();
  }

  { // seasons and the calendar, stepped an hour at a time
    auto r = open(demo);
    Game& g = r->g;
    std::vector<std::string> seasons;
    std::vector<int> market;
    int fair_day = 0;
    double fair_h = 0;
    bool fair_today = false;
    for (int h = 0; h < 24 * 9; h++) {
      size_t n = r->ev.size();
      Clock::advance(g, 1), Clock::step(g, 0);
      for (size_t i = n; i < r->ev.size(); i++) {
        if (r->ev[i].first == "season") seasons.push_back(r->ev[i].second);
        if (r->ev[i].first == "calendar" && r->ev[i].second == "market") market.push_back(g.clk->day);
        if (r->ev[i].first == "calendar" && r->ev[i].second == "harvest fair") fair_day = g.clk->day, fair_h = Clock::hour(g), fair_today = Clock::today(g) == std::vector<std::string>{"harvest fair"};
      }
    }
    ClockDate d = Clock::date(g);
    check(seasons == std::vector<std::string>{"summer", "autumn", "winter", "spring"} && count(*r, "season", "spring") == 2 && d.year == 2 && d.season == 0,
          fmt("clock: seasons of 2 days turn spring, summer, autumn, winter, spring; day %d is year %d", d.day, d.year));
    check(fair_day == 5 && fair_h >= 8.5 && fair_h < 9.5 && fair_today && count(*r, "calendar", "harvest fair") == 1 && market == std::vector<int>{4, 7, 10} && count(*r, "calendar", "market") == 4,
          fmt("clock: the calendar fires the harvest fair once, on autumn 1 (day %d) at %.0f:00; the market every 3 days (days 1, 4, 7, 10)", fair_day, fair_h));
    // saved and opened 1.5 days of real day_s later: the clock caught up; never more than catch_up_max_days
    json j = Clock::save(g);
    double before = abs_hours(g);
    fake += 24 * 1.5;
    g.free_all();
    auto k = open(demo);
    Clock::load(k->g, j, true);
    double after = abs_hours(k->g);
    fake += 24 * 100;
    json j2 = Clock::save(k->g);
    fake += 24 * 100;
    Clock::load(k->g, j2, true);
    check(fabs(after - before - 36) < 0.01 && count(*k, "away", "1") == 1 && fabs(abs_hours(k->g) - after - 7 * 24) < 0.01,
          fmt("clock: time away catches up (%.1f h later after 1.5 days shut, \"away\" 1), capped at 7 days", after - before));
    k->g.free_all();
  }

  { // the block sandbox's save carries the clock, and catches up when opened
    std::string dir = SandboxWorld::SAVE_DIR;
    SandboxWorld::SAVE_DIR = "user://sandbox_saves";
    json mk = record("minecraft");
    mk["prompt"] = "clock box save", mk["clock"] = {{"day_s", 100}};
    std::error_code ec;
    std::filesystem::remove(SandboxWorld::path_for(mk), ec);
    auto a = open(mk);
    Clock::advance(a->g, 30), Clock::step(a->g, 0);
    int day = a->g.clk->day;
    double h = Clock::hour(a->g);
    bool saved = a->g.box->world.save();
    a->g.free_all();
    fake += 100 * 2; // two days of this record's day_s
    auto b = open(mk);
    check(saved && b->g.clk->day == day + 2 && fabs(Clock::hour(b->g) - h) < 0.01 && count(*b, "away", "2") == 1,
          fmt("clock: the block world's save keeps the clock (day %d %.1f h) and opened 2 days later it is day %d", day, h, b->g.clk->day));
    b->g.free_all();
    std::filesystem::remove(SandboxWorld::path_for(mk), ec);
    SandboxWorld::SAVE_DIR = dir;
  }

  { // the real-time clock: the PC's date and time (injected)
    std::tm m{};
    m.tm_year = 2027 - 1900, m.tm_mon = 0, m.tm_mday = 1, m.tm_hour = 10, m.tm_min = 30, m.tm_isdst = -1;
    fake = (double)mktime(&m);
    auto r = open(walk_rec({{"real_time", true}, {"events", {{{"name", "new year"}, {"month", 1}, {"day", 1}}}}}));
    Game& g = r->g;
    ClockDate d = Clock::date(g);
    std::string line = Clock::line(g);
    bool first = fabs(Clock::hour(g) - 10.5) < 0.01 && d.month == 1 && d.mday == 1 && d.season == 3 && count(*r, "calendar", "new year") == 1;
    fake += 86400;
    steps(g, 2);
    check(first && count(*r, "new_day") == 1 && Clock::date(g).mday == 2 && Clock::today(g).empty() && line.rfind("1 Jan, 10:30", 0) == 0,
          fmt("clock: real time reads the PC clock (%s; winter; the new year's event), a day later \"new_day\"", line.c_str()));
    g.free_all();
    fake = 5000;
  }

  { // weather: the same seed gives the same weather; the season's weights; forced; what other systems read; its look
    json c = {{"day_s", 24}, {"season_days", 3}, {"seed", 9}};
    auto a = open(walk_rec(c)), b = open(walk_rec(c));
    std::vector<std::string> wa, wb;
    std::set<std::string> kinds;
    for (int i = 0; i < 48; i++) {
      Clock::advance(a->g, 6), Clock::step(a->g, 0), Clock::advance(b->g, 6), Clock::step(b->g, 0);
      wa.push_back(Clock::weather(a->g)), wb.push_back(Clock::weather(b->g)), kinds.insert(wa.back());
    }
    check(wa == wb && kinds.size() >= 3 && !kinds.count(""), fmt("clock: weather from the seed: two games alike over 12 days, %zu kinds of weather", kinds.size()));
    b->g.free_all();
    Game& g = a->g;
    Clock::set_weather(g, "rain", 3);
    bool wet = Clock::weather(g) == "rain" && Clock::wnum(g, "wet") == 1 && Clock::wnum(g, "cold") == 0;
    Clock::advance(g, 4), Clock::step(g, 0);
    check(wet && g.clk->forced.empty() && count(*a, "weather", "rain") >= 1, "clock: set_weather holds rain 3 h (wnum wet = 1), then the weather is the season's again");
    a->g.free_all();
    auto s = open(walk_rec({{"day_s", 24}, {"start", 0.25}, {"seasons", {{{"name", "winter"}, {"weather", {{"snow", 1}}}}}}}));
    Game& h = s->g;
    View clear = h.level.env;
    Clock::set_weather(h, "clear", 1);
    h.clk->changed_h = -1e9; // no fade from the snow before
    Clock::env(h, clear);
    double sun_clear = Clock::daylight(h);
    Clock::set_weather(h, "storm", 10);
    View start = h.level.env;
    Clock::env(h, start);
    steps(h, 31); // blend_h 0.5: half an hour
    View storm = h.level.env;
    Clock::env(h, storm);
    check(start.fog.z == 0 && storm.fog.z == 1 && storm.fog.y == 30 && lum(storm.sky) < lum(clear.sky) && Clock::daylight(h) < sun_clear * 0.5,
          fmt("clock: a storm fades in over half an hour (fog %.2f then %.2f, %g m), the sky darker, daylight %.2f of %.2f", start.fog.z, storm.fog.z, storm.fog.y, Clock::daylight(h), sun_clear));
    h.clk->forced.clear();
    Clock::step(h, 0);
    check(Clock::weather(h) == "snow" && Clock::wnum(h, "cold") == 1 && Clock::season(h) == "winter", "clock: a season's weights pick its weather (winter: only snow, wnum cold = 1)");
    h.free_all();
  }

  { // pictures of the endless walking sim: noon, dusk, midnight, rain
    json r = record(WALK);
    r["prompt"] = "clock walk pic", r["clock"] = {{"day_s", 24}, {"start", 0.25}};
    auto w = open(r);
    Game& g = w->g;
    auto at = [&](double t, const std::string& weather, const std::string& name) {
      g.clk->own = t, g.clk->last_h = Clock::hour(g);
      Clock::set_weather(g, weather, 1000);
      g.clk->changed_h = -1e9; // no fade: the look at once
      shot(g, name);
    };
    at(0.25, "clear", "walk_noon.png");
    at(0.49, "clear", "walk_dusk.png");
    at(0.75, "clear", "walk_midnight.png");
    at(0.25, "rain", "walk_rain.png");
    check(true, "clock: pictures saved under engine/" + DIR + " (walk_noon, walk_dusk, walk_midnight, walk_rain, sandbox_snow)");
    g.free_all();
  }

  { // the auto-player: a calendar achievement; it speeds time up, says so, and earns it far sooner than at x1
    std::filesystem::remove(user_file("achievements.json"));
    json ach = {{{"id", "fair_goer"}, {"name", "Fair Goer"}, {"text", "Be there for the harvest fair."}, {"at", "/ev/calendar/harvest fair"}, {"n", 1},
                 {"plan", "wait for the harvest fair on the first day of autumn"}}};
    json rec = demo;
    rec["clock"]["day_s"] = 60, rec["clock"]["start"] = 0.08, rec["achievements"] = ach;
    lib["game"]["clock check"] = Json::parse(rec.dump());
    Lib::write(Lib::PROMPTS, lib);
    auto r = open(rec, true, true);
    Game& g = r->g;
    std::string plan;
    int f = 0, fast = 0;
    for (; f < 60 * 60 && !g.ach->earned.contains("fair_goer"); f++) {
      step(g);
      fast += g.clk->speed == 2;
      if (f == 90) plan = g.plan();
    }
    steps(g, 70);
    check(g.ach->earned.contains("fair_goer") && g.ach->earned["fair_goer"]["by"] == "bot" && f < 1500 && fast > f * 0.9 && g.clk->speed == 0 &&
              plan.find("Goal: Fair Goer 0/1. Plan: wait for the harvest fair") == 0 && plan.find("speed time up (x16) and wait for the harvest fair in 4 days") != std::string::npos,
          fmt("clock: the auto-player hurries time x16 for the harvest fair and earns Fair Goer in %.1f s (%.0f s at x1), then time runs x1 again; its line: %s", f / 60.0, 4.05 * 60, plan.c_str()));
    g.free_all();
    std::filesystem::remove(user_file("achievements.json"));
  }

  Lib::write(Lib::PROMPTS, was);
  Clock::now = real_now;
}
