// tower_defence's --sim checks (towers.h): lanes and leaks, lives lost, towers bought and fired, aim and upgrades,
// the player's right-click, the auto-player holding three waves; time injected.
#include "towers.h"
#include "combat.h"
#include "cursor.h"
#include "game.h"
#include "sandbox.h"
#include "waves.h"
#include <map>
#include <set>
using nlohmann::json;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
void sim_achievements(Game& g, json& earned, const double& t);

constexpr float DT = 1.0f / 60;

static json demo(const json& tmpl, const json& towers, const json& waves) {
  json w = {{"list", json::array({{{"spawn", json::array({json::array({"zombie", 2})})}, {"every", 1.5}}})}, {"start", {{"after", 0.5}}}, {"pause", 2}, {"at", "points"}, {"points", {{0, 0, 10}}}};
  for (auto& [k, v] : waves.items()) w[k] = v;
  return {{"title", "TOWERS CHECK"}, {"prompt", "towers check"}, {"genre", "Walking sim"}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]}, {"start", {0, 0.1, 0}},
          {"items", {{{"p", {0, -0.25, 0}}, {"s", {40, 0.5, 40}}, {"c", "#556655"}}}},
          {"combat", {{"health", 20}}}, {"cursor", {{"camera", {{"pitch", 70}, {"dist", 30}}}}}, {"waves", w}, {"towers", towers}};
}

static void play(Game& g, GodotRng& rng, const json& rec, bool ai) {
  quiet(g, rng);
  g.ready();
  g.ai = ai;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, DT);
  if (!ai) g.menu_choose(0);
}

void towers_checks(const json& tmpl) {
  GodotRng rng(23);
  { // off: no "towers", nothing
    Game g;
    play(g, rng, [&] { json r = demo(tmpl, json::object(), json::object()); r.erase("towers"); return r; }(), false);
    check(!g.towers, "towers: a record without \"towers\" has none");
    g.free_all();
  }
  { // a lane: each creature is put at its start, walks it, leaks at the goal: a life gone; the last life lost is a loss
    Game g;
    std::map<std::string, int> ev;
    play(g, rng, demo(tmpl, {{"lanes", {{{-6, 0, 2}, {6, 0, 2}}}}, {"spots", {{0, 0, -6}}}, {"lives", 2}}, json::object()), false);
    g.happened = [&](const std::string& e, const std::string&) { ev[e]++; };
    float start_x = 99;
    for (int f = 0; f < 60 * 60 && ev["td_lost"] == 0; f++) {
      step(g, DT);
      if (start_x > 90) for (auto& c : g.arena->mobs.live) if (g.towers->walkers.count(c.get())) start_x = c->p.x;
    }
    check(start_x < -5 && ev["leak"] == 2 && g.towers->lives == 0 && g.towers->lost && ev["td_lost"] == 1 && ev["game_over"] == 1,
          fmt("towers: a wave's creatures start at the lane's first point (x %.1f), walk to its goal and leak (%d leaks), 2 lives gone: the game is lost (%d)", start_x, ev["leak"], ev["td_lost"]));
    g.free_all();
  }
  for (bool on : {true, false}) { // lanes (MOBA): our creeps start at the lane's goal, walk it back, fight theirs where they meet, then push through
    Game g;
    std::map<std::string, int> ev;
    json t = {{"lanes", {{{-8, 0, 0}, {8, 0, 0}}}}, {"lives", 50}};
    if (on) t["creeps"] = {{"kind", "wolf"}, {"every", 4}, {"count", 1}, {"damage", 4}};
    play(g, rng, demo(tmpl, t, json::object()), false);
    g.happened = [&](const std::string& e, const std::string&) { ev[e]++; };
    float start_x = -99;
    bool fought = false;
    for (int f = 0; f < 60 * 60 && ev["lane_push"] == 0; f++) {
      step(g, DT);
      for (auto& c : g.arena->mobs.live) {
        auto w = g.towers->walkers.find(c.get());
        if (w == g.towers->walkers.end()) continue;
        if (w->second.ours && start_x < -90) start_x = c->p.x;
        if (!w->second.ours && c->hp < c->kind->k.value("health", 99.0)) fought = true; // no towers, no player blows: only our creeps hurt them
      }
    }
    if (on)
      check(start_x > 6 && fought && ev["lane_push"] >= 1 && g.towers->pushes >= 1 && g.towers->goal().find("push the lanes") == 0,
            fmt("towers lanes: our creeps start at the lane's goal (x %.1f), fight the wave where they meet (%s), push through (%d pushes); the goal says so: %s", start_x, fought ? "hurt" : "untouched", g.towers->pushes, g.towers->goal().c_str()));
    else
      check(start_x < -90 && !fought && ev["lane_push"] == 0, "towers lanes: without \"creeps\" no creeps of ours and no fights");
    g.free_all();
  }
  { // a tower: bought with gold, fires at what is in range, a kill pays the bounty; upgrades change its numbers; aims
    Game g;
    json k = {{"bolt", {{"cost", 30}, {"range", 5}, {"damage", 4}, {"every", 0.5}, {"aim", "strong"}, {"up", {{{"cost", 20}, {"damage", 20}, {"range", 6}}}}}}};
    play(g, rng, demo(tmpl, {{"lanes", {{{-8, 0, 0}, {8, 0, 0}}}}, {"spots", {{-7, 0, 2}, {0, 0, 30}}}, {"money", 60}, {"bounty", 7}, {"kinds", k}},
                      {{"list", json::array({{{"spawn", json::array({json::array({"skeleton_warrior", 1}), json::array({"zombie", 1})})}, {"every", 0.2}}})}}), false);
    Towers& T = *g.towers;
    bool far_ = T.cover(1, 5) == 0, near = T.cover(0, 5) > 4;
    bool built = T.build(g, 0, "bolt"), twice = T.build(g, 0, "bolt");
    bool up = T.upgrade(g, 0);
    json s = T.stats(T.built[0]);
    T.built[0].cool = 1.0f; // both out before the first shot, so the aim picks between them
    bool poor = !T.upgrade(g, 0) && !T.build(g, 1, "bolt"); // no more levels; 10 gold left
    double before = T.gold(g);
    std::set<std::string> first;
    for (int f = 0; f < 60 * 40 && g.waves->cleared == 0 && T.leaks == 0; f++) {
      step(g, DT);
      for (auto& c : g.arena->mobs.live) if (c->hp < c->kind->k.value("health", 99.0) && first.empty()) first.insert(c->name);
    }
    check(near && far_ && built && !twice && up && s["damage"] == 20 && s["range"] == 6 && poor && g.waves->cleared == 1 && T.leaks == 0 && T.gold(g) == before + 14,
          fmt("towers: a spot's lane cover (%s), bought for 30 (not twice on one spot), upgraded for 20 (damage 20, range 6), no gold for more; it kills the wave before a leak "
              "(cleared %d, leaks %d), each kill pays 7 (gold %.0f -> %.0f)", near && far_ ? "near yes, far none" : "wrong", g.waves->cleared, T.leaks, before, T.gold(g)));
    std::string hit = first.empty() ? "" : *first.begin();
    double hz = g.arena->mobs.kinds["zombie"]->k.value("health", 0.0), hs = g.arena->mobs.kinds["skeleton_warrior"]->k.value("health", 0.0);
    check(!hit.empty() && (hz == hs || hit == (hs > hz ? "skeleton_warrior" : "zombie")), fmt("towers: aim \"strong\" hits the healthier creature first, not the one ahead (%s; zombie %.0f, skeleton %.0f)", hit.c_str(), hz, hs));
    g.free_all();
  }
  { // the player: Page Up picks the next kind; a right-click on a spot builds it there, again on it upgrades
    Game g;
    play(g, rng, demo(tmpl, {{"money", 500}}, {{"start", {{"after", 99}}}}), false);
    Towers& T = *g.towers;
    int sel = T.sel;
    uint8_t keys[512] = {};
    g.keys = keys;
    keys[g.key("tower_kind")] = 1, step(g, DT), keys[g.key("tower_kind")] = 0, step(g, DT);
    std::string kind = T.kinds()[T.sel];
    Order o;
    o.point = T.spots[2] + glm::vec3(0.4f, 0, 0);
    g.cursor->queue.push_back(o), step(g, DT);
    bool built = T.at(2) >= 0 && T.built[T.at(2)].kind == kind;
    g.cursor->queue.push_back(o), step(g, DT);
    check(T.sel != sel && built && T.built[0].level == (T.spec["kinds"][kind].value("up", json::array()).empty() ? 0 : 1),
          "towers: Page Up picks the next kind (" + kind + "), a right-click by spot 3 builds it, a second upgrades it");
    g.keys = nullptr;
    g.free_all();
  }
  { // the auto-player: builds on the spots covering most lane, upgrades, holds three waves, earns "/ev/tower_built" 3; says so
    Game g;
    json wave = {{"spawn", json::array({json::array({"zombie", 3})})}, {"every", 1.5}};
    json rec = demo(tmpl, {{"money", 120}, {"bounty", 15}}, {{"list", {wave, wave, wave}}, {"win", {{"waves", 3}}}});
    rec["achievements"] = {{{"id", "builder"}, {"name", "Tower Builder"}, {"at", "/ev/tower_built"}, {"n", 3}, {"plan", "build three towers"}}};
    play(g, rng, rec, true);
    json earned = json::array();
    double now = 0;
    sim_achievements(g, earned, now);
    std::set<std::string> plans;
    for (int f = 0; f < 60 * 240 && g.waves->cleared < 3 && !g.towers->lost; f++) {
      step(g, DT), now = f / 60.0;
      if (g.state == "play" && f % 30 == 0) plans.insert(g.plan());
    }
    bool says = false, ups = false;
    for (auto& p : plans) says |= p.find("build a ") != std::string::npos && p.find("towers, ") != std::string::npos, ups |= p.find("upgrade the") != std::string::npos;
    check(g.waves->cleared == 3 && g.towers->lives > 0 && earned.size() == 1 && g.towers->built.size() >= 3 && says,
          fmt("towers: the auto-player builds %zu towers (upgrades: %s), holds 3 waves (cleared %d, %d lives left) and earns \"Tower Builder\" (%zu); its plan says the build (%zu lines)",
              g.towers->built.size(), ups ? "yes" : "no", g.waves->cleared, g.towers->lives, earned.size(), plans.size()));
    g.free_all();
  }
}
