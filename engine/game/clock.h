#pragma once
// Base world_clock_calendar_weather: one clock for every game type. On only when the record has a "clock" object
// (absent: nothing changes; the block sandbox keeps its own `day` timing exactly). Every key is optional; the defaults
// are DEFAULTS in clock.cpp:
//   "clock": {"day_s": 600 (real seconds per day; the block sandbox's own "day" when not given), "start": 0.08,
//             "sunrise_h": 6, "speeds": [1, 4, 16], "speed_key": "T", "show": true, "announce": true,
//             "real_time": false, "year_starts_month": 3, "catch_up": true, "catch_up_max_days": 7, "seed": 1,
//             "season_days": 7, "seasons": [{"name", "days", "weather": {state: weight}}],
//             "events": [{"name", "day" (day of the year) | "season" + "day" | "every" + "from" | "month" + "day", "hour"}],
//             "weather": {"every_h": 6, "blend_h": 0.5, "states": {name: {"sky", "dim", "fog": [near, far], any numbers}}}
//                        (false: no weather), "night_sky", "night_ambient"}
// Time of day t: 0 sunrise, 0.25 noon, 0.5 sunset, 0.75 midnight (the sandbox's `day`, which the clock moves when the
// sandbox has one). A day starts at midnight. Weather changes every "every_h" game hours, picked from the season's
// weights by a hash of the seed and the period (no state to save, the same weather after a reload).
// Events the stream and achievements hear: "new_day" (day number), "season" (name), "weather" (state), "calendar"
// (event name), "away" (whole days passed while the game was shut). Speeds move the clock only, not the rules' step.
#include <nlohmann/json.hpp>
#include <string>
#include <vector>
#include <functional>

struct Game;
struct View;

struct ClockState {
  nlohmann::json cfg;           // the record's "clock" over DEFAULTS
  double own = 0.08;            // time of day when no sandbox holds it
  int day = 1, speed = 0;       // speed: index into "speeds"
  double last_h = 0;            // the hour seen at the last step (a smaller one = past midnight)
  std::vector<int> fired;       // per calendar event: the day it last fired
  std::string season, weather, was; // was: the weather before the change (its look fades out over blend_h)
  double changed_h = -1e9;      // game hours when the weather changed
  std::string forced;           // set_weather: held until forced_until (game hours)
  double forced_until = 0;
  int key = 0;                  // the speed key's scancode
  bool held = false;
};

struct ClockDate { int day = 1, year = 1, doy = 1, season = 0, sday = 1, month = 0, mday = 0; }; // month/mday: real-time only

namespace Clock {
extern std::function<double()> now; // seconds since 1970 (checks inject it; never real waiting)
// the hooks
void setup(Game& g);                             // load_record, after the sandbox / arena setup: on or off by the record
void step(Game& g, double dt);                   // the walking sim's play step; the sandbox's _day (instead of its own line)
void env(const Game& g, View& v);                // the picture: day and night (walking sim), the weather's look (both)
std::string plan(const Game& g);                 // "" or the auto-player's step while a clock goal leads it
std::string line(const Game& g);                 // the HUD's clock line ("" when hidden)
nlohmann::json save(const Game& g);
void load(Game& g, const nlohmann::json& j, bool catch_up); // catch_up: time away advances the clock (a saved game opened)
// what other systems ask
double hour(const Game& g);                      // 0..24
ClockDate date(const Game& g);
std::string season(const Game& g);
std::string weather(const Game& g);
double wnum(const Game& g, const std::string& key); // a number in the weather state's data ("wet", "wind", "cold"); 0 if none
std::vector<std::string> today(const Game& g);      // the calendar events dated today
double daylight(const Game& g);                     // the sun 0..1 dimmed by the weather
void set_weather(Game& g, const std::string& state, double hours); // a trigger or cutscene holds a weather
void advance(Game& g, double hours);                // jump the clock forward (sleep, time away); events of skipped days are not fired
bool aims(const Game& g);                           // the auto-player's achievement goal is a clock event
void checks();                                      // --sim checks
} // namespace Clock
