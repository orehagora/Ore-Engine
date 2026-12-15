// adventure_interaction's --sim checks (adventure.h): the parser, the key, the rules and the auto-player, on fixed 60 Hz steps.
#include "adventure.h"
#include "game.h"
#include "gdmath.h"
#include "pack.h"
#include "sandbox.h"
#include "triggers.h"
#include <SDL3/SDL_scancode.h>
using nlohmann::json;
using namespace gd;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
void sim_achievements(Game& g, json& earned, const double& t);

// A floor, a bag (key items) and five spots: a note to read and take, a rope and a hook that make a grapple, a gate the
// grapple opens, a clerk the note is shown to.
static json demo(const json& tmpl) {
  json items = {{{"p", {0, -0.25, 0}}, {"s", {60, 0.5, 60}}, {"c", "#3a4a3a"}}};
  json pack = {{"items", {{"note", {{"called", "NOTE"}, {"key", true}}}, {"rope", {{"called", "ROPE"}, {"key", true}}}, {"hook", {{"called", "HOOK"}, {"key", true}}}, {"grapple", {{"called", "GRAPPLE"}, {"key", true}}}}}};
  json spots = {
      {{"id", "note"}, {"name", "NOTE"}, {"at", {4, 0, 6}}, {"look", "A folded note."}, {"read", "THE CLERK TOOK THE LEDGER."}, {"take", "note"}},
      {{"id", "rope"}, {"name", "ROPE"}, {"at", {-5, 0, 5}}, {"look", "A coil of rope."}, {"take", "rope"}},
      {{"id", "hook"}, {"name", "HOOK"}, {"at", {-6, 0, -4}}, {"look", "An iron hook."}, {"take", "hook"}},
      {{"id", "gate"}, {"name", "GATE"}, {"at", {0, 0, 12}}, {"look", "A high gate."}, {"use", {{"grapple", {{"do", json::array({{{"set", "gate_open"}}})}, {"say", "OVER THE GATE."}}}}}},
      {{"id", "clerk"}, {"name", "CLERK"}, {"at", {6, 0, -6}}, {"look", "A nervous clerk."}, {"present", {{"note", {{"do", json::array({{{"set", "clerk_talks"}}})}, {"say", "HE ADMITS IT."}}}}}}};
  return {{"title", "ADVENTURE CHECK"}, {"prompt", "adventure check"}, {"genre", "Walking sim"}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]}, {"start", {0, 0.1, 0}},
          {"goal", {0, 0, 28}}, {"items", items}, {"pack", pack}, {"triggers", json::array()},
          {"adventure", {{"spots", spots}, {"recipes", json::array({{{"a", "rope"}, {"b", "hook"}, {"gives", "grapple"}, {"say", "ROPE ON HOOK."}}})}}}};
}
static void play(Game& g, GodotRng& rng, const json& rec, bool ai) {
  quiet(g, rng);
  g.ready();
  g.ai = ai;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, 1.0f / 60);
  if (!ai) g.menu_choose(0);
}
static void run(Game& g, float s) { for (int f = 0; f < (int)(s * 60); f++) step(g, 1.0f / 60); }

void adventure_checks(const json& tmpl) {
  GodotRng rng(31);
  std::map<std::string, std::string> heard;
  {
    Game g, h;
    play(g, rng, demo(tmpl), false);
    json r = demo(tmpl);
    r.erase("adventure");
    play(h, rng, r, false);
    check(g.adv && !h.adv && g.key("examine") == (SDL_Scancode)Game::dkey("examine"), "adventure: a record's \"adventure\" turns hotspots on (examine on /); without it nothing changes");
    h.free_all(), g.free_all();
  }
  { // the parser: every verb, a wrong try, and the rules' trigger actions through the one flag store
    Game g;
    play(g, rng, demo(tmpl), false);
    g.happened = [&](const std::string& e, const std::string& w) { heard[e] = w; };
    Adv& a = *g.adv;
    std::string l = a.command(g, "look at the clerk");
    std::string rd = a.command(g, "read note");
    a.command(g, "take note"), a.command(g, "take the rope"), a.command(g, "get hook");
    bool bag = g.pack->count("note") == 1 && g.pack->count("rope") == 1;
    std::string bad = a.command(g, "use rope on gate"), mk = a.command(g, "combine rope with hook");
    bool made = g.pack->count("grapple") == 1 && g.pack->count("rope") == 0 && heard["combine"] == "grapple";
    run(g, 0.2f);
    std::string wrong = a.command(g, "present grapple to clerk");
    a.command(g, "show note to clerk"), a.command(g, "use grapple on gate"), run(g, 0.2f);
    check(l == "A nervous clerk." && rd == "THE CLERK TOOK THE LEDGER." && bag && bad == "Nothing happens." && mk == "ROPE ON HOOK." && made && wrong == "Nothing happens." &&
              Trig::flag(g, "clerk_talks") && Trig::flag(g, "gate_open") && Trig::flag(g, "looked_clerk") && Trig::flag(g, "read_note") && heard["use"] == "gate" && heard["present"] == "clerk" &&
              g.pack->count("grapple") == 0 && g.pack->count("note") == 0 && a.gone.count("note"),
          fmt("adventure: the parser looks, reads, takes, combines, uses and presents (\"%s\" / \"%s\" / \"%s\"); a wrong try says nothing happens; a rule sets its flags and uses its item up", l.c_str(), rd.c_str(), mk.c_str()));
    g.free_all();
  }
  { // the key: the nearest spot in reach, its own choice (take, else use what is carried, else read, else look); a far one is not reached
    Game g;
    play(g, rng, demo(tmpl), false);
    uint8_t keys[512] = {};
    g.keys = keys;
    g.player.position = glm::vec3(-5, 0.1f, 4);
    keys[(SDL_Scancode)Game::dkey("examine")] = 1, run(g, 0.1f), keys[(SDL_Scancode)Game::dkey("examine")] = 0, run(g, 0.1f);
    bool took = g.pack->count("rope") == 1 && g.adv->gone.count("rope");
    g.player.position = glm::vec3(-20, 0.1f, 20);
    int none = g.adv->near(g);
    check(took && none == -1 && g.adv->near(g, 40) >= 0, "adventure: F takes the rope at the spot the body stands by; far from every spot nothing is in reach");
    g.free_all();
  }
  { // the auto-player: takes, combines, uses, presents and looks, earns its achievements; its plan names the spot
    Game g;
    json rec = demo(tmpl);
    json listed = adventure_achievements(rec, json::array());
    rec["achievements"] = listed;
    play(g, rng, rec, true);
    json earned = json::array();
    double now = 0;
    sim_achievements(g, earned, now);
    std::set<std::string> plans;
    for (int f = 0; f < 60 * 150 && earned.size() < listed.size(); f++) {
      step(g, 1.0f / 60), now = f / 60.0;
      if (f % 15 == 0) plans.insert(g.plan());
    }
    bool said = false;
    for (auto& p : plans) said |= p.find("take the item at") != std::string::npos || p.find("present the evidence") != std::string::npos;
    check(listed.size() == 4 && earned.size() == 4 && Trig::flag(g, "gate_open") && said,
          fmt("adventure: the auto-player took, combined, used and presented (%zu of %zu achievements, flags gate_open %d clerk_talks %d) by %.1f s; its plan names the spot (%zu lines)", earned.size(), listed.size(),
              (int)Trig::flag(g, "gate_open"), (int)Trig::flag(g, "clerk_talks"), now, plans.size()));
    g.free_all();
  }
  { // the block sandbox has its own bag: the record is refused, nothing changes there
    json r = demo(tmpl);
    r["genre"] = "Block sandbox";
    check(!Adv::make(r) && !Adv::make(json::object()), "adventure: not built in the block sandbox (its own bag); no record key, no hotspots");
  }
}
