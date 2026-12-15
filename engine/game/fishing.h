#pragma once
// Base fishing_minigame: cast, wait for a bite, hook, and a reel-in tension game, on the ui screen (a record's "ui" with
// "screen": true: a side view of a shore and a pond). On only with the record's "fishing" (absent: nothing changes); numbers are data:
//   "fishing": {"seed": 1, "cast_max": 100 (metres a full cast reaches), "charge_s": 1.2, "bite_wait": [1.5, 4], "hook_window": 0.8,
//               "reel": 10 (metres a second), "reel_up": 0.5, "relax": 0.8 (tension a second reeling / letting go),
//               "snap": 1.0, "slack_s": 3 (seconds of slack line before it gets away), "min_cast": 8, "bot": {"reaction": 0.25, "ease": 0.72, "resume": 0.5},
//               "fish": {"perch": {"called": "PERCH", "item": "perch", "pull": 0.3, "stamina": 3, "weight": 1.2, "rarity": 4, "range": [10, 90]}}}
// Play (one button, Space or the left mouse): hold in the idle pose to charge the cast, let go to cast. After a wait the float
// dips: press Space inside the hook window to hook it. Then HOLD to reel, LET GO to ease: reeling raises the tension,
// letting go lowers it, a fish running pulls it up and away. Tension to the snap value breaks the line; slack for slack_s lets the
// fish go; the lure at the shore lands it. Which fish bite depends on how far you cast (each kind's "range" in metres, picked by rarity).
// A caught fish is a pack item (the kind's "item", Ui "give"; needs the record's "pack" with that item) and the event "caught" (/ev/caught/<kind>).
// Ui vars: caught, snapped, escaped, casts, species (kinds caught), best (heaviest, tenths of a kg), weight (total, tenths), tension and
// charge (percent). The auto-player charges to a seeded power, waits, hooks after its reaction time, reels while the tension is under
// "ease" and lets go above it, and says each of these in its plan line.
#include <nlohmann/json.hpp>
#include <string>
#include <vector>

struct Game;

struct FishKind {
  std::string id, called, item;
  double pull = 0.3, stamina = 3, weight = 1, rarity = 1, rmin = 0, rmax = 1e9;
};

struct FishingState {
  nlohmann::json spec;
  std::vector<FishKind> kinds;
  std::string phase = "idle"; // idle, charge, wait, bite, fight
  std::string msg;            // the last result, shown for a moment
  double charge = 0, cast_d = 0, dist = 0, timer = 0, tension = 0, stamina = 0, slack = 0, run_t = 0, msg_t = 0, want = 0.6, react = 0;
  double cast_max = 100, charge_s = 1.2, wait[2] = {1.5, 4}, window = 0.8, reel = 10, reel_up = 0.5, relax = 0.8, snap = 1.0, slack_s = 3, min_cast = 8;
  double ease = 0.72, resume = 0.5, reaction = 0.25;
  bool running = false, prev = false, reeling = false;
  int fish = -1, caught = 0, snapped = 0, escaped = 0, casts = 0, last_caught = -1;
  unsigned species = 0;
  double best = 0, total = 0;
  uint32_t rng = 1;
  double time = 0;
};

namespace Fishing {
void make(FishingState& s, const nlohmann::json& spec);
// one rules step with the button's state; returns the event: "" | "cast" | "bite" | "hooked" | "caught" | "snapped" | "escaped" | "nothing"
std::string update(FishingState& s, double dt, bool button);
bool bot_button(FishingState& s, double dt); // the auto-player's button this step
std::string bot_says(const FishingState& s);
void checks();                               // --sim fishing_checks (fishing_checks.cpp)
} // namespace Fishing
