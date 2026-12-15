// strategy_base's --sim checks (rts.h): the start, gathering, production, orders, research, structures, sides out,
// fog from the player's units, the rival AI and the auto-player playing its side; time injected.
#include "rts.h"
#include "combat.h"
#include "cursor.h"
#include "game.h"
#include "map.h"
#include "sandbox.h"
#include "ui_kit.h"
#include <map>
#include <set>
#include <tuple>
using nlohmann::json;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
void sim_achievements(Game& g, json& earned, const double& t);

constexpr float DT = 1.0f / 60;
static void run(Game& g, float s) { for (int i = 0, n = (int)lroundf(s * 60); i < n; i++) step(g, DT); }

static json demo(const json& tmpl, const json& rts) {
  return {{"title", "RTS CHECK"}, {"prompt", "rts check"}, {"genre", "Walking sim"}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]}, {"start", {0, 0.1, 0}},
          {"items", {{{"p", {0, -0.25, 0}}, {"s", {50, 0.5, 30}}, {"c", "#556655"}}}},
          {"combat", {{"health", 20}}}, {"cursor", {{"camera", {{"pitch", 70}, {"dist", 34}}}}}, {"rts", rts}};
}

static void play(Game& g, GodotRng& rng, const json& rec, bool ai) {
  quiet(g, rng);
  g.ready();
  g.ai = ai;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, DT);
  if (!ai) g.menu_choose(0);
}

static std::vector<std::shared_ptr<Mob>> of(Game& g, int side, const std::string& type) {
  std::vector<std::shared_ptr<Mob>> out;
  for (auto& c : g.rts->owned) if (auto u = g.rts->units.find(c.get()); u != g.rts->units.end() && u->second.side == side && u->second.type == type && c->mode != "dead") out.push_back(c);
  return out;
}
static Order order_of(const std::vector<std::shared_ptr<Mob>>& group, glm::vec3 at, std::shared_ptr<Mob> target = nullptr) {
  Order o;
  o.point = at;
  for (auto& c : group) o.group.push_back({"creature", c->p, {}, c, {INT_MIN, 0}, -1, c->name});
  if (target) o.target = {"creature", target->p, {}, target, {INT_MIN, 0}, -1, target->name};
  return o;
}

void rts_checks(const json& tmpl) {
  GodotRng rng(29);
  json still = {{"ai", {{"think", 9999}}}}; // the rival AI asleep, for the checks of one part each
  { // off
    Game g;
    play(g, rng, [&] { json r = demo(tmpl, still); r.erase("rts"); return r; }(), false);
    check(!g.rts, "rts: a record without \"rts\" has none");
    g.free_all();
  }
  { // the start, gathering by order, training by the key, a move order, research
    Game g;
    std::map<std::string, int> ev;
    play(g, rng, demo(tmpl, still), false);
    g.happened = [&](const std::string& e, const std::string&) { ev[e]++; };
    Rts& R = *g.rts;
    bool start = of(g, 0, "hall").size() == 1 && of(g, 1, "hall").size() == 1 && of(g, 0, "worker").size() == 2 && of(g, 1, "worker").size() == 2;
    double gold0 = R.stock(g, 0, "gold"), node0 = R.nodes[0].left;
    g.cursor->queue.push_back(order_of(of(g, 0, "worker"), R.nodes[0].at)), run(g, 20);
    double gathered = R.stock(g, 0, "gold") - gold0;
    bool gather = gathered >= 20 && R.nodes[0].left <= node0 - gathered && ev["rts_gathered"] >= 2;
    uint8_t keys[512] = {};
    g.keys = keys;
    g.cursor->sel = {{"creature", of(g, 0, "hall")[0]->p, {}, of(g, 0, "hall")[0], {INT_MIN, 0}, -1, "hall"}};
    keys[g.key("train")] = 1, step(g, DT), keys[g.key("train")] = 0;
    bool paid = R.units[of(g, 0, "hall")[0].get()].queue.size() == 1; // paid for and queued
    run(g, 4.5f);
    bool trained = of(g, 0, "worker").size() == 3 && ev["rts_trained"] == 1;
    auto w = of(g, 0, "worker").back();
    glm::vec3 to = w->p + glm::vec3(0, 0, -6);
    g.cursor->queue.push_back(order_of({w}, to)), run(g, 8);
    bool moved = glm::length(glm::vec2(w->p.x - to.x, w->p.z - to.z)) < 1.0f;
    R.stock(g, 0, "gold", 200);
    double dmg0 = R.stat(0, "soldier", "damage", 0);
    keys[g.key("research")] = 1, step(g, DT), keys[g.key("research")] = 0;
    bool studying = R.sides[0].studying == "blades";
    run(g, 10.5f);
    check(start && gather && paid && trained && moved && studying && R.sides[0].known.count("blades") && R.stat(0, "soldier", "damage", 0) == dmg0 + 1 && ev["rts_research"] == 1,
          fmt("rts: each side starts with a hall and 2 workers (%s); ordered to a node they gather %.0f gold (node %.0f -> %.0f); Insert at the selected hall trains a worker "
              "(queued %s, out %s); a move order walks it there (%s); Delete researches blades (%s, gold %.0f): soldier damage %.0f -> %.0f",
              start ? "yes" : "no", gathered, node0, R.nodes[0].left, paid ? "yes" : "no", trained ? "yes" : "no", moved ? "yes" : "no", studying ? "started" : R.sides[0].studying.c_str(), R.stock(g, 0, "gold"), dmg0, R.stat(0, "soldier", "damage", 0)));
    g.keys = nullptr;
    g.free_all();
  }
  { // structures: building one; an attack order hurts a foe's structure; a side with none left is out, the last side in wins
    Game g;
    std::map<std::string, int> ev;
    json r = still;
    r["start"] = {{"structures", {"hall"}}, {"units", json::array({json::array({"soldier", 3})})}};
    play(g, rng, demo(tmpl, r), false);
    g.happened = [&](const std::string& e, const std::string&) { ev[e]++; };
    Rts& R = *g.rts;
    R.stock(g, 0, "gold", 100);
    for (auto& c : of(g, 1, "soldier")) g.arena->mobs.hurt(c, 9999, c->p, false); // RED's hall stands alone
    bool built = R.build(g, 0, "barracks") && of(g, 0, "barracks").size() == 1 && ev["rts_built"] == 1;
    auto hall = of(g, 1, "hall")[0];
    double hp0 = hall->hp;
    g.cursor->queue.push_back(order_of(of(g, 0, "soldier"), hall->p, hall));
    bool hurt = false;
    for (int f = 0; f < 60 * 90 && !R.over; f++) step(g, DT), hurt |= hall->hp < hp0;
    check(built && hurt && R.sides[1].out && ev["rts_out"] == 1 && ev["win"] == 1 && R.over,
          fmt("rts: a barracks is built for 100 gold (%s); 3 soldiers ordered at RED's hall hurt it (%s) and bring it down: RED is out, BLUE wins (%d)", built ? "yes" : "no", hurt ? "yes" : "no", ev["win"]));
    g.free_all();
  }
  { // fog: with the map's fog the player's units are eyes; a RED unit far from them is hidden, then seen when one walks up
    Game g;
    json rec = demo(tmpl, still);
    rec["map"] = {{"fog", {{"sight", 8}, {"explore", 8}, {"hide_world", true}}}};
    rec["start"] = {0, 0.1, 12};
    play(g, rng, rec, false);
    run(g, 0.5f);
    auto foe = of(g, 1, "worker")[0];
    bool hidden = Map::hidden(g, foe->p), mine = Map::seen(g, of(g, 0, "worker")[0]->p);
    g.cursor->queue.push_back(order_of(of(g, 0, "worker"), foe->p + glm::vec3(-3, 0, 0)));
    run(g, 25);
    check(g.map && hidden && mine && !Map::hidden(g, foe->p), fmt("rts: fog: BLUE's workers are eyes (seen %s); RED's far worker is hidden (%s) until BLUE's walk up to it (%s)",
                                                                mine ? "yes" : "no", hidden ? "yes" : "no", Map::hidden(g, foe->p) ? "still hidden" : "seen"));
    g.free_all();
  }
  for (const auto& [player_out, enemy_out, winner] : {
         std::make_tuple(false, true, "BLUE"), std::make_tuple(true, false, "RED"), std::make_tuple(true, true, "DRAW")}) {
    Game g;
    json rec = demo(tmpl, still);
    rec["results_screen"] = {{"source", "rts"}, {"fields", json::array({"winner", {{"key", "time"}, {"format", "time"}},
                              "surviving_units", "structures", "enemy_sides_defeated"})}};
    play(g, rng, rec, false);
    auto player_hall = of(g, 0, "hall").front();
    auto enemy_hall = of(g, 1, "hall").front();
    auto worker = of(g, 0, "worker").front();
    for (const auto& mob : {player_out ? player_hall : nullptr, enemy_out ? enemy_hall : nullptr, worker})
      if (mob) g.arena->mobs.hurt(mob, 9999, mob->p, false);
    g.rts->tick(g, 2.5f);
    const std::string expected = std::string("WINNER ") + winner + "\nTIME 0:02.50\nSURVIVING UNITS 1\nSTRUCTURES " +
                                 (player_out ? "0" : "1") + "\nENEMY SIDES DEFEATED " + (enemy_out ? "1" : "0");
    const bool fields = g.ui && !g.ui->panels.empty() && g.ui->panels.back().text == expected;
    g.accept = true;
    Ui::play(g, DT);
    g.accept = false;
    const bool replayed = !g.rts->over && g.rts->elapsed == 0 && g.ui->panels.empty() &&
                          of(g, 0, "hall").size() == 1 && of(g, 1, "hall").size() == 1 &&
                          of(g, 0, "worker").size() == 2 && g.arena->mobs.live.size() == 6;
    check(fields && replayed, std::string("rts results: reports ") + winner + ", elapsed time and surviving forces; Play Again rebuilds the match");
    g.free_all();
  }
  { // the rival AI: workers, a barracks, soldiers, research, an attack on BLUE
    Game g;
    std::map<std::string, int> ev;
    play(g, rng, demo(tmpl, {{"ai", {{"workers", 3}, {"army", 2}, {"think", 1}}}}), false);
    g.happened = [&](const std::string& e, const std::string&) { ev[e]++; };
    Rts& R = *g.rts;
    auto hall = of(g, 0, "hall")[0];
    double hp0 = hall->hp;
    bool attacked = false;
    for (int f = 0; f < 60 * 240 && !(attacked && R.sides[1].known.count("blades")); f++) step(g, DT), attacked |= hall->mode == "dead" || hall->hp < hp0 || of(g, 0, "worker").size() < 2;
    check(attacked && R.count(1, "worker") >= 3 && R.count(1, "barracks") >= 1 && ev["rts_built"] >= 1 && R.sides[1].known.count("blades"),
          fmt("rts: RED's AI keeps 3 workers (%d), builds a barracks (%d), researches blades (%s), trains soldiers and attacks BLUE (%s)",
              R.count(1, "worker"), R.count(1, "barracks"), R.sides[1].known.count("blades") ? "yes" : "no", attacked ? "yes" : "no"));
    g.free_all();
  }
  { // the auto-player plays BLUE by the same brain, says so, earns "/ev/rts_trained" 3
    Game g;
    json rec = demo(tmpl, {{"ai", {{"workers", 3}, {"army", 3}, {"think", 1}}}});
    rec["achievements"] = {{{"id", "muster"}, {"name", "Muster"}, {"at", "/ev/rts_trained"}, {"n", 3}, {"plan", "train three units"}}};
    play(g, rng, rec, true);
    json earned = json::array();
    double now = 0;
    sim_achievements(g, earned, now);
    std::set<std::string> plans;
    for (int f = 0; f < 60 * 120 && earned.empty(); f++) {
      step(g, DT), now = f / 60.0;
      if (g.state == "play" && f % 30 == 0) plans.insert(g.plan());
    }
    bool says = false;
    for (auto& p : plans) says |= p.find("train a ") != std::string::npos && p.find("gold ") != std::string::npos;
    check(earned.size() == 1 && says, fmt("rts: the auto-player plays BLUE by the strategy brain, trains 3 (\"Muster\" earned: %zu) and its plan says so (%zu lines)", earned.size(), plans.size()));
    g.free_all();
  }
}
