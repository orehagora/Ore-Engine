#pragma once
// Base management_economy: named resources with stores and caps; producers and consumers turning resources into others
// at rates (per second, or per turn); costs that grow as you buy more; upgrades and unlocks with prerequisites; income,
// upkeep, loans and bankruptcy as a lose rule; demand, price and a satisfaction rating as simple curves; time-away
// progress; prestige resets; and the panel to run it (buy buttons, rates, a ledger). Either game type; screen mode
// (ui "screen": true) makes it an idle game by itself. On only with the record's "economy" (absent: nothing changes).
//   "economy": {"per": "second" | "turn", "main": "coins" (what the panel's title and the auto-player grow; default
//               "money" if named, else the first resource), the key table's "economy" (O: opens the panel outside screen mode),
//               "panel": true (screen mode: the panel is the screen), "hud": true (a line per resource when the
//               record's ui has no "hud"), "offline_max_h": 8, "offline_rate": 1, "autosave_s": 30,
//     "resources": {"coins": {"called": "COINS", "start": 0, "cap": 500, "show": true, "negative": false}},
//     "click": {"called": "DIG", "gives": {"coins": 1}},
//     "producers": [{"id": "mill", "called": "MILL", "cost": {"coins": 10}, "growth": 1.15, "step": 0, "max": 0,
//                    "makes": {"flour": 1}, "uses": {"wheat": 1}, "upkeep": {"money": 0.1}, "cap": {"flour": 50},
//                    "start": 0, "locked": false, "need": {"own:farm": 1}}],          (an object of id -> def works too)
//     "upgrades": [{"id": "gloves", "called": "GLOVES", "cost": {"coins": 50}, "after": ["..."], "need": {...},
//                   "times": {"mill": 2}, "all": {"coins": 1.5}, "click": 2, "unlock": ["vault"], "keep": false}],
//     "income": {"money": 1}, "upkeep": {"money": 2},                                  flat, per second (or turn)
//     "market": {"lemonade": {"called", "price": 2, "fair": 2, "demand": 1, "elastic": 1.5, "step": 0.25,
//                             "into": "money", "demand_by": "own:stand", "ease": 0.2}},
//     "loans": {"bank": {"called": "BANK", "amount": 100, "interest": 0.1, "every": 60, "res": "money"}},
//     "bankrupt": {"res": "money", "below": 0, "grace": 10},                           seconds (or turns) in the red: lose
//     "prestige": {"called": "REBIRTH", "res": "stars", "from": "coins", "scale": 1000, "power": 0.5, "bonus": 0.1}}
// A cost after n bought is cost * growth^n + step * n. Numbers are doubles: whole numbers are exact up to 2^53 (9e15),
// past that 15-16 significant digits (what an idle game shows: 1.23M ... 1.23e45, Ui::num). The pack's wallet IS the
// resource "money" (Pack::money), never a second wallet.
// Ui values (HUD widgets, "need"): a resource's name; "rate:<r>", "earned:<r>" (since the last prestige), "total:<r>",
// "own:<p>", "cost:<p>", "debt", "rating", "rating:<good>", "price:<good>", "prestige", "turn". Ui::set on a resource
// name changes the store (so ui "add coins 1" and a menu item's "cost" work on it).
// Ui actions: click, buy <id>, borrow <loan>, repay <loan>, price <good> <+n|-n>, prestige, turn, gain <r> <n>,
// own <producer> <n> (a gift or a placed building: Econ::own), econ (the panel), ledger.
// Achievement kinds: /econ/<r> (held), /earned/<r>, /total/<r>, /rate/<r>, /own/<p>, /upgrades, /rating, /prestige,
// /turn, and the events /ev/bought/<id>, /ev/prestige, /ev/borrowed, /ev/repaid, /ev/bankrupt, /ev/away_income.
// The auto-player buys what pays back soonest (time to afford + cost / the rate it adds), clicks while it saves,
// borrows when a buy repays the loan's interest, repays, sets prices to the fair price, prestiges, ends turns.
#include <nlohmann/json.hpp>
#include <map>
#include <set>
#include <string>
#include <vector>

struct Game;

struct EconState {
  nlohmann::json spec;                             // the record's "economy" over DEFAULTS
  std::vector<nlohmann::json> prods, ups;          // in the record's order (each with "id")
  std::map<std::string, double> store, earned, total, own, debt, loan_t, price, rating;
  std::set<std::string> bought;                    // upgrades owned
  double points = 0, broke_t = 0, save_t = 0, bot_t = 0, t = 0;
  int turns = 0;
  bool over = false, held = false;                 // over: bankrupt (until PLAY AGAIN)
  std::vector<std::string> acts;                   // the panel's items' actions, made with its items
  std::string why;                                 // the auto-player's last reason
};

namespace Econ {
void load(Game& g);                                // load_record, after Ui::load and Pack::load
void tick(Game& g, float dt);                      // the rules step, either game type
double get(const Game& g, const std::string& res);
double add(Game& g, const std::string& res, double n); // up to the cap; returns what went in (or out)
void own(Game& g, const std::string& producer, int n); // a gift, or a placed building that produces (grid_build_mode)
double rate(const Game& g, const std::string& res);    // net per second (per turn)
void step(Game& g, double dt);                     // dt seconds (or one turn) of production, sales, upkeep, loans
void away(Game& g, double seconds);                // time away: production at offline_rate, capped at offline_max_h
std::string best(const Game& g, std::string& why); // the auto-player's next action ("" wait) and why, in its words
bool aims(const Game& g);                          // the achievement aimed at is the economy's
std::string plan(const Game& g);                   // a walking sim / sandbox plan line ("" when no economy goal)
void open(Game& g);                                // the panel
void ach_view(const Game& g, nlohmann::json& view);
nlohmann::json save(const Game& g);
void restore(Game& g, const nlohmann::json& j);
void checks();                                     // --sim checks (economy_checks.cpp)
} // namespace Econ
