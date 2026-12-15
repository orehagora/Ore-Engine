// --sim checks for base factory_logistics (factory.h): time injected (fixed 1/60 s steps), nothing waits for real. Machines
// make items, belts carry them, a chest hands them to the economy, power slows the lot, the auto-player builds it.
#include "factory.h"
#include "economy.h"
#include "game.h"
using json = nlohmann::json;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);

static json machine(const char* id, const char* kind, int cx, bool built = true) { return {{"id", id}, {"kind", kind}, {"at", {cx, 0}}, {"built", built}}; }
static json belt(const char* a, const char* b, bool built = true) { return {{"from", a}, {"to", b}, {"built", built}}; }
// gen at cell 0, miner 1, furnace 3, chest 5 (cells of 2 m, row z = 0)
static json demo(const json& tmpl, bool built, bool power = true, bool out_belt = true) {
  json ms = {machine("gen", "generator", 0, built && power), machine("m1", "miner", 1, built), machine("f1", "furnace", 3, built), machine("c1", "chest", 5, built)};
  json bs = json::array({belt("m1", "f1", built)});
  if (out_belt) bs.push_back(belt("f1", "c1", built));
  json prods = json::array();
  for (const char* k : {"miner", "furnace", "chest", "generator"}) prods.push_back({{"id", k}, {"called", k}, {"cost", json::object()}});
  json res = {{"ore", {{"called", "ORE"}, {"cap", 1000}}}, {"plate", {{"called", "PLATE"}, {"cap", 1000}}}};
  return {{"title", "FACTORY CHECK"}, {"prompt", "factory check"}, {"genre", "Walking sim"}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]}, {"start", {0, 0.1, 6}},
          {"goal", {0, 0.1, -40}}, {"sky", "#86b4e0"}, {"items", {{{"p", {0, -0.25, -10}}, {"s", {60, 0.5, 80}}, {"c", "#556655"}}}},
          {"economy", {{"main", "plate"}, {"resources", res}, {"producers", prods}}}, {"factory", {{"machines", ms}, {"belts", bs}}}};
}
static void play(Game& g, GodotRng& rng, const json& rec, bool ai) {
  quiet(g, rng);
  g.ready();
  g.ai = ai;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, 1.0f / 60);
  if (!ai) g.menu_choose(0);
  for (int f = 0; f < 200 && g.state != "play"; f++) step(g, 1.0f / 60);
}
static void run(Game& g, float s) { for (int i = 0, n = (int)(s * 60); i < n; i++) step(g, 1.0f / 60); }

void factory_checks(const json& tmpl) {
  GodotRng rng(47);
  {
    Game g;
    play(g, rng, demo(tmpl, true), false);
    check(g.factory != nullptr && g.econ->own["furnace"] == 1 && g.econ->own["miner"] == 1, "factory: the record's \"factory\" switches it on; its machines are the economy's producers (Econ::own)");
    run(g, 60);
    double plates = Econ::get(g, "plate");
    check(plates >= 10 && plates <= 20 && g.factory->delivered["plate"] == (int)plates, fmt("factory: ore from a miner over a belt into a furnace, plates over a belt into a chest and the economy: %.0f plates in 60 s (3 s a plate)", plates));
    check(Econ::get(g, "ore") == 0 && g.factory->made["ore"] > g.factory->made["plate"], "factory: no ore in the economy's store (it is on machines and belts), more ore made than plates");
    json v = json::object();
    Factory::ach_view(g, v);
    check(v["factory"]["machines"] == 4 && v["factory"]["belts"] == 2 && v["factory"]["delivered"] == (int)plates && v["factory"]["power"] == 1.0, "factory: the achievement view counts machines, belts, deliveries, power");
    json saved = Factory::dump(g);
    run(g, 20);
    int later = g.factory->delivered["plate"];
    Factory::undump(g, saved);
    check(g.factory->delivered["plate"] == (int)plates && later > (int)plates, "factory: the saved state puts the counts and the belts' items back");
  }
  { // short of power every machine stops
    Game g;
    play(g, rng, demo(tmpl, true, false), false);
    run(g, 20);
    check(g.factory->power == 0 && g.factory->made.empty(), "factory: no generator, no power, nothing is made");
  }
  { // a full machine stops, a belt backs up: no chest to take the plates
    Game g;
    play(g, rng, demo(tmpl, true, true, false), false);
    run(g, 80);
    int held = 0;
    for (auto& [r, n] : g.factory->machines[2].out) held += n;
    check(held == 4 && g.factory->made["plate"] <= 5 && g.factory->made["ore"] <= 24, fmt("factory: a furnace with nowhere to put plates stops at its buffer and backs the belt up: %d held, %d plates, %d ore made", held, g.factory->made["plate"], g.factory->made["ore"]));
  }
  { // the auto-player walks to each machine, places it, lays the belts, and the line runs
    Game g;
    play(g, rng, demo(tmpl, false), true);
    bool said = false;
    for (int i = 0; i < 60 * 150 && g.state == "play"; i++) {
      step(g, 1.0f / 60);
      said |= Factory::plan(g).find("build the factory") != std::string::npos;
    }
    int ms = 0, bs = 0;
    for (auto& m : g.factory->machines) ms += m.built;
    for (auto& b : g.factory->belts) bs += b.built;
    check(said && ms == 4 && bs == 2 && g.factory->delivered["plate"] > 0, fmt("factory: the auto-player says it, places 4 machines and 2 belts and the line delivers: %d machines, %d belts, %d plates, plan said %d", ms, bs, g.factory->delivered["plate"], (int)said));
  }
}
