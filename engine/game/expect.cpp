// A game record's "expect" block, checked by playing it with the auto-player (achievements on, time injected):
//   {"goal": true, "falls": 0, "stuck": 0, "achievements": [ids], "plans": ["words in its plan|or these"],
//    "min": {"<stat>": n}, "max": {"<stat>": n}, "within_s": n}
// A stat is a JSON pointer ("/guns/repeater", "broken"; a leading / is optional) into: the arena's stats (killed, hurt,
// deaths, got/...), "ev" (the achievement tally), wins, falls, stuck, discoveries, max_hp, hp, broken (containers
// smashed), dressed (creature kinds in a look of their own), guns/<gun> (its level), achievements (how many earned).
// --sim expect "<prompt>" [seconds] prints one ok/FAIL line per entry and a RESULT line; --sim checks runs every
// library record that has the block (pieces_checks.cpp).
#include "achievements.h"
#include "combat.h"
#include "game.h"
#include "guns.h"
#include "library.h"
#include "log.h"
#include "physics.h"
#include "traverse.h"
#include "pace.h"
#include <algorithm>
#include <filesystem>
#include <set>
#include <utility>
#include <vector>
using nlohmann::json;

void quiet(Game& g, GodotRng& rng); // sim.cpp
void step(Game& g, float dt);
void sim_achievements(Game& g, json& earned, const double& t);
json record(const std::string& prompt);
std::string fmt(const char* f, ...);

static json view_of(Game& g, const json& earned) {
  json v = g.arena ? json::parse(g.arena->stats.dump()) : json::object();
  if (g.ach) v["ev"] = json::parse(g.ach->tally.dump());
  v["wins"] = g.wins, v["falls"] = g.falls + (g.trav ? g.trav->falls : 0), v["stuck"] = g.stuck_waits, v["discoveries"] = g.discoveries;
  v["achievements"] = earned.size();
  if (g.arena) v["max_hp"] = g.arena->life.max_hp, v["hp"] = g.arena->life.hp;
  int broken = 0;
  if (g.phys)
    for (auto& b : g.phys->bodies) broken += b.broken && b.hp > 0;
  v["broken"] = broken;
  if (g.guns) {
    v["guns"] = json::object();
    for (auto& c : g.guns->carry) v["guns"][c] = g.guns->level.count(c) ? g.guns->level.at(c) : 1;
  }
  return v;
}

static double at(const json& v, std::string ptr) {
  if (ptr.empty() || ptr[0] != '/') ptr = "/" + ptr;
  try {
    json::json_pointer p(ptr);
    return v.contains(p) && v[p].is_number() ? v[p].get<double>() : 0.0;
  } catch (...) { return 0.0; }
}

// One {ok, line} per entry of rec["expect"] (none when the record has no block).
std::vector<std::pair<bool, std::string>> expect_lines(json rec, float seconds) {
  std::vector<std::pair<bool, std::string>> out;
  json e = rec.value("expect", json::object());
  if (!e.is_object() || e.empty()) return out;
  std::string name = rec.value("prompt", rec.value("title", ""));
  float limit = e.value("within_s", seconds > 0 ? seconds : 300.0f);
  std::error_code ec;
  std::filesystem::remove(user_file("levels.json"), ec); // a fresh start: no continue point from an earlier run
  Game g;
  GodotRng rng(1);
  quiet(g, rng), g.ready(), g.ai = true, g.load_record(Game::prepare(rec));
  json earned = json::array();
  double now = 0, goal_t = -1;
  sim_achievements(g, earned, now);
  json want = e.value("achievements", json::array()), plans = e.value("plans", json::array());
  std::vector<bool> plan_seen(plans.size());
  std::set<std::string> dressed;
  auto has = [&](const json& id) { return std::any_of(earned.begin(), earned.end(), [&](const json& x) { return x["id"] == id; }); };
  auto done = [&] { return (!e.value("goal", false) || g.wins > 0) && std::all_of(want.begin(), want.end(), has); };
  for (int f = 0; f < (int)(limit * 60) && !done(); f++) {
    step(g, 1.0f / 60), now = (f + 1) / 60.0;
    if (goal_t < 0 && g.wins > 0) goal_t = now;
    if (g.state != "play" || f % 15) continue;
    std::string p = g.plan();
    for (size_t i = 0; i < plans.size(); i++) {
      std::string alts = plans[i].get<std::string>();
      for (size_t a = 0, b; !plan_seen[i] && a <= alts.size(); a = b + 1) {
        b = std::min(alts.find('|', a), alts.size());
        plan_seen[i] = p.find(alts.substr(a, b - a)) != std::string::npos;
      }
    }
    if (g.arena)
      for (auto& c : g.arena->mobs.live)
        if (c->look.is_object()) dressed.insert(c->name);
  }
  json v = view_of(g, earned);
  v["dressed"] = dressed.size();
  std::string where = fmt("at %.0f %.0f %.0f, %.0f s: %s", g.player.position.x, g.player.position.y, g.player.position.z, now, g.plan().c_str());
  if (e.contains("goal"))
    out.push_back({(g.wins > 0) == e.value("goal", false), e.value("goal", false) ? (g.wins > 0 ? fmt("goal reached at %.1f s", goal_t) : "goal not reached in " + fmt("%.0f s", limit) + " (" + where + ")") : "no goal wanted"});
  if (e.contains("falls")) out.push_back({v["falls"].get<double>() <= e["falls"].get<double>(), fmt("falls %d (at most %d)", v["falls"].get<int>(), e["falls"].get<int>())});
  if (e.contains("stuck")) out.push_back({v["stuck"].get<double>() <= e["stuck"].get<double>(), fmt("stuck waits %d (at most %d)", v["stuck"].get<int>(), e["stuck"].get<int>())});
  for (auto& id : want) {
    double t = -1;
    for (auto& x : earned)
      if (x["id"] == id) t = x["t"].get<double>();
    out.push_back({t >= 0, "achievement " + id.get<std::string>() + (t >= 0 ? fmt(" earned at %.1f s", t) : " not earned (" + where + ")")});
  }
  for (size_t i = 0; i < plans.size(); i++) out.push_back({plan_seen[i], "plan said \"" + plans[i].get<std::string>() + "\"" + (plan_seen[i] ? "" : " never")});
  for (const char* side : {"min", "max"}) {
    json bounds = e.value(side, json::object()); // kept: a temporary's items() would dangle
    for (auto& [k, n] : bounds.items()) {
      double have = at(v, k);
      bool ok = side[1] == 'i' ? have >= n.get<double>() : have <= n.get<double>();
      out.push_back({ok, fmt("%s %s %g (%s %g)", side, k.c_str(), have, side[1] == 'i' ? "at least" : "at most", n.get<double>())});
    }
  }
  for (auto& l : out) l.second = name + ": " + l.second;
  g.free_all();
  return out;
}

// The first win's time (-1: none within `limit` s) with achievements on as in --sim walk; human: "bot": {"pace": "human", "seed": seed}.
double goal_time(json rec, bool human, uint64_t seed, float limit, bool* paced) {
  if (human) rec["bot"] = {{"pace", "human"}, {"seed", seed}};
  std::error_code ec;
  std::filesystem::remove(user_file("levels.json"), ec), std::filesystem::remove(user_file("bot_memory.json"), ec); // each run from the same start: no continue point, no fixes learned by an earlier run
  Game g;
  GodotRng rng(seed);
  quiet(g, rng), g.ready(), g.ai = true, g.load_record(Game::prepare(rec));
  json earned = json::array();
  double now = 0, t = -1;
  sim_achievements(g, earned, now);
  if (paced) *paced = g.pace != nullptr;
  for (int f = 0; f < (int)(limit * 60) && t < 0; f++) step(g, 1.0f / 60), now = (f + 1) / 60.0, t = g.wins > 0 ? now : -1;
  if (t < 0) printf("goal_time: %s pace, no goal in %.0f s: %s at %.0f %.0f %.0f, %d stuck waits, %d falls, %zu achievements; %s\n", human ? "human" : "fast", limit, g.state.c_str(), g.player.position.x, g.player.position.y, g.player.position.z, g.stuck_waits, g.falls + (g.trav ? g.trav->falls : 0), earned.size(), g.plan().c_str());
  g.free_all();
  return t;
}

int expect_main(const std::string& prompt, float seconds) {
  json rec = record(prompt);
  auto lines = expect_lines(rec, seconds);
  int fails = lines.empty();
  if (lines.empty()) printf("FAIL %s: the record has no \"expect\" block\n", prompt.c_str());
  for (auto& [ok, l] : lines) printf("%s %s\n", ok ? "ok" : "FAIL", l.c_str()), fails += !ok;
  printf("RESULT %s\n", fails ? "FAIL" : "PASS");
  return fails ? 1 : 0;
}
