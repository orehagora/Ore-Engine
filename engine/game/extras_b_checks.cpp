// --sim checks for extras_b.h: each mechanic on its own, time injected.
#include "extras_b.h"
#include <cmath>
using nlohmann::json;
void check(bool ok, const std::string& what); // sim.cpp

static void pure_checks();
static void wired_checks(const json& tmpl);
void Xb::checks(const json& tmpl) { pure_checks(), wired_checks(tmpl); }
static void pure_checks() {
  using namespace Xb;
  XbState s;
  init(s, json::parse(R"({"cheats":{"codes":{"abab":"god"}}})"));
  feed(s, 'a'), feed(s, 'b'), feed(s, 'a');
  bool early = on(s, "god");
  check(!early && feed(s, 'b') == "god" && on(s, "god"), "extras_b cheat-codes: a code switches its effect on");
  feed(s, 'a'), feed(s, 'b'), feed(s, 'a'), feed(s, 'b');
  check(!on(s, "god"), "extras_b cheat-codes: again switches it off");
  init(s, json::parse(R"({"grow":{"min":0.5,"max":2,"speed_exp":1}})"));
  grow(s, 4, 3);
  check(s.gs == 2 && speed(s) == 2, "extras_b grow-shrink: scale is capped and speed follows it");
  step(s, 3.1);
  check(s.gs == 1, "extras_b grow-shrink: back to normal after the time");
  init(s, json::parse(R"({"grip":{"mud":{"grip":0.4,"speed":0.5}}})"));
  check(surface(s, "mud").first == 0.4 && surface(s, "road").second == 1, "extras_b surface-grip: kinds change grip and speed, unknown is 1");
  init(s, json::parse(R"({"cleaning":{"spots":{"a":3},"pay":5}})"));
  double p1 = wipe(s, "a", 2), p2 = wipe(s, "a", 2), p3 = wipe(s, "a", 2);
  check(p1 == 0 && p2 == 5 && p3 == 0 && s.earned == 5, "extras_b cleaning: pay once when the dirt is gone");
  init(s, json::parse(R"({"darkness":{"dps":2,"fuel":1,"burn":1}})"));
  double a = dark(s, true, false, 1), b = dark(s, true, true, 0.5), c = dark(s, true, true, 1), d = dark(s, false, false, 1);
  check(a == 2 && b == 0 && c == 2 && d == 0, "extras_b darkness-hazard: dark hurts, a torch holds it back until the fuel is out");
  init(s, json::parse(R"({"scanner":{"radius":5,"secs":2}})"));
  pulse(s, 0, 0, {{"near", {3, 0}}, {"far", {9, 0}}});
  check(marked(s, "near") && !marked(s, "far"), "extras_b scanner-pulse: marks things in range");
  step(s, 2.1);
  check(!marked(s, "near"), "extras_b scanner-pulse: the mark runs out");
  init(s, json::parse(R"({"escort":{"speed":2,"hp":2,"zone":[10,0,1]}})"));
  free_captive(s, 0, 0);
  for (int i = 0; i < 600; i++) escort(s, 1.0 / 60, 11, 0);
  check(s.saved && !s.dead, "extras_b escort-rescue: the freed captive follows into the zone");
  init(s, json::parse(R"({"escort":{"hp":2,"zone":[10,0,1]}})"));
  free_captive(s, 0, 0), escort_hit(s, 2);
  check(s.dead, "extras_b escort-rescue: the captive can die");
  init(s, json::parse(R"({"reroll":{"tokens":2,"pool":["a","b","c","d","e"],"offer":3,"cost_step":1}})"));
  auto o1 = offers(s);
  bool r1 = reroll(s), r2 = reroll(s);
  check(o1.size() == 3 && r1 && !r2 && s.tokens == 1, "extras_b reroll-offers: a token redraws, the cost rises, no token no reroll");
  init(s, json::parse(R"({"tuning":{"base_power":10,"parts":{"engine":{"cost":10,"stat":"power","per":2,"max":2}}}})"));
  double m = 25;
  bool b1 = buy(s, "engine", m), b2 = buy(s, "engine", m);
  check(b1 && !b2 && m == 15 && stat(s, "power") == 12, "extras_b vehicle-tuning: parts cost money and add to the stat");
  init(s, json::parse(R"({"access":{"flags":{"text_scale":1}}})"));
  s.flags["text_scale"] = 2;
  check(s.flags["text_scale"] == 2 && s.flags.size() == 1, "extras_b accessibility-toggles: a flag is read back");
  init(s, json::parse(R"({"elite":{"chance":0.1,"hp":3,"dmg":2,"aura":"fire"}})"));
  json e = make_elite(s, json::parse(R"({"hp":10,"dmg":1})"), 0.05), n = make_elite(s, json::parse(R"({"hp":10})"), 0.5);
  check(e["hp"] == 30 && e["dmg"] == 2 && e["elite"] == true && n["hp"] == 10, "extras_b elite-variants: a roll under the chance makes a stronger foe");
  init(s, json::parse(R"({"cargo":{"jobs":{"j":{"pay":20,"to":"port","secs":10,"late":0.5}}}})"));
  pickup(s, "j");
  double w = deliver(s, "j", "town");
  step(s, 11);
  double late = deliver(s, "j", "port");
  check(w == 0 && late == 10, "extras_b cargo-delivery: only at the right place, late pays less");
  init(s, json::parse(R"({"blood":{"per_hit":4,"life":1,"decals":1}})"));
  hit(s, 0, 0, false), hit(s, 0, 0, true), hit(s, 0, 0, true);
  size_t made = s.parts.size();
  step(s, 1.5);
  check(made == 28 && s.parts.empty() && s.decals == 1, "extras_b blood-gore-effects: splash parts age away, decals are capped");
  init(s, json::parse(R"({"taunt":{"radius":8,"secs":5}})"));
  add_threat(s, "f", "x", 5), add_threat(s, "f", "y", 9);
  bool t0 = target(s, "f", 0, 0) == "y";
  taunt(s, 0, 0, "x");
  bool t1 = target(s, "f", 3, 0) == "x", t2 = target(s, "f", 50, 0) == "y";
  step(s, 6);
  check(t0 && t1 && t2 && target(s, "f", 3, 0) == "y", "extras_b taunt-aggro: highest threat, a taunt overrides in radius for a time");
  init(s, json::parse(R"({"tag":{"players":["a","b"],"cooldown":2}})"));
  touch(s, "a", "b"), touch(s, "a", "b");
  check(s.it == "b", "extras_b tag-mode: touching passes the role on, the cooldown stops a bounce");
  step(s, 3), touch(s, "a", "b");
  check(s.it == "a" && s.held["b"] > 2.9, "extras_b tag-mode: back after the cooldown, time as chaser counted");
}

// ---------- wired: a record with the key, the running game, the effect observed ----------
#include "combat.h"
#include "game.h"
#include "pack.h"
#include <SDL3/SDL_scancode.h>
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);

static json demo(const json& tmpl, const json& extra, const json& place = json::array()) {
  json r = {{"title", "XB CHECK"}, {"prompt", "extras_b check"}, {"genre", "Walking sim"}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]}, {"start", {0, 0.1, 0}}, {"goal", {0, 0, 18}},
            {"items", {{{"p", {0, -0.25, 0}}, {"s", {40, 0.5, 40}}, {"c", "#556655"}}}},
            {"combat", {{"health", 20}, {"place", place}}}, {"pack", {{"money", 0}}}};
  for (auto& [k, v] : extra.items()) r[k] = v;
  return r;
}
static uint8_t KEYS[512];
static void play(Game& g, GodotRng& rng, const json& rec) {
  quiet(g, rng);
  g.ready();
  g.ai = false;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, 1.0f / 60);
  g.menu_choose(0);
  memset(KEYS, 0, sizeof KEYS), g.keys = KEYS;
}
static void run(Game& g, int n) { for (int i = 0; i < n; i++) step(g, 1.0f / 60); }
static void tap(Game& g, int sc) { KEYS[sc] = 1, run(g, 2), KEYS[sc] = 0, run(g, 2); }
static json X(const char* s) { return json::parse(s); }
static json foe(double z) { return json::array({json{{"kind", "zombie"}, {"at", json::array({0, 0.1, z})}}}); }

static void wired_checks(const json& tmpl) {
  GodotRng rng(11);
  { // cheat-codes: typing g-o-d keeps the player at full health
    Game g; play(g, rng, demo(tmpl, {{"extras_b", X(R"({"cheats":{"codes":{"god":"god"}}})")}}));
    g.arena->life.hp = 5;
    run(g, 2);
    bool hurt = g.arena->life.hp == 5;
    tap(g, SDL_SCANCODE_G), tap(g, SDL_SCANCODE_O), tap(g, SDL_SCANCODE_D);
    g.arena->life.hp = 5, run(g, 2);
    check(hurt && g.arena->life.hp == g.arena->life.max_hp, "extras_b cheat-codes (wired): typing the code in the running game fills the health, before it nothing does");
    g.free_all();
  }
  { // grow-shrink: the flag grows the player, who then walks faster
    auto speed_after = [&](bool flag) {
      Game g; play(g, rng, demo(tmpl, {{"extras_b", X(R"({"grow":{"factor":2,"secs":5,"speed_exp":1,"max":2}})")}}));
      if (flag) g.set_flag("grow");
      KEYS[SDL_SCANCODE_W] = 1, run(g, 90);
      float v = glm::length(glm::vec2(g.player.velocity.x, g.player.velocity.z));
      g.free_all();
      return v;
    };
    float a = speed_after(false), b = speed_after(true);
    check(a > 2 && b > a * 1.8f, fmt("extras_b grow-shrink (wired): the grow flag doubles the walking speed (%.1f against %.1f m/s)", b, a));
  }
  { // darkness-hazard: the dark flag hurts at the record's rate; a lit torch holds it off until the fuel runs out
    Game g; play(g, rng, demo(tmpl, {{"extras_b", X(R"({"darkness":{"dps":2,"fuel":2,"burn":1}})")}}));
    g.set_flag("dark"), run(g, 120);
    int hp = g.arena->life.hp;
    g.arena->life.hp = 20, g.set_flag("lit"), run(g, 60);
    bool held = g.arena->life.hp == 20;
    run(g, 120);
    check(hp <= 17 && hp >= 15 && held && g.arena->life.hp < 20 && g.flag("torch_out"), fmt("extras_b darkness-hazard (wired): the dark hurts (%d of 20 after 2 s), the torch holds it off, then the fuel is out", hp));
    g.free_all();
  }
  { // scanner-pulse: the scan flag marks a creature in range
    Game g; play(g, rng, demo(tmpl, {{"extras_b", X(R"({"scanner":{"radius":10,"secs":3}})")}}, foe(-6)));
    g.set_flag("scan"), run(g, 2);
    check(g.flag("scanned") && !g.xb->marks.empty(), "extras_b scanner-pulse (wired): the pulse marks the creature six metres away");
    g.free_all();
  }
  { // elite-variants: with chance 1 a placed foe has three times the health of the same foe without the key
    auto hp = [&](bool on) {
      Game g;
      json ex = json::object();
      if (on) ex["extras_b"] = X(R"({"elite":{"chance":1,"hp":3}})");
      play(g, rng, demo(tmpl, ex, foe(-12))), run(g, 3);
      double h = g.arena->mobs.live.empty() ? 0 : g.arena->mobs.live[0]->hp;
      g.free_all();
      return h;
    };
    double a = hp(false), b = hp(true);
    check(a > 0 && fabs(b - 3 * a) < 1e-6, fmt("extras_b elite-variants (wired): the elite foe has %.0f health, the plain one %.0f", b, a));
  }
  { // cleaning, cargo, escort, reroll: through the "use" events the game already says
    Game g; play(g, rng, demo(tmpl, {{"extras_b", X(R"({"cleaning":{"spots":{"stain":2},"pay":5},"cargo":{"jobs":{"crate":{"pay":20,"to":"port","secs":60}}},
      "escort":{"name":"captive","hp":1,"zone":[0,0,3]},"reroll":{"tokens":1,"pool":["a","b","c"],"offer":2}})")}}));
    g.happened("use", "stain"), g.happened("use", "stain");
    bool clean = g.flag("cleaned:stain") && g.pack->money == 5;
    g.happened("use", "crate"), g.happened("use", "port");
    bool cargo = g.flag("delivered:crate") && g.pack->money == 25;
    g.happened("use", "captive"), run(g, 5);
    bool esc = g.flag("escort_saved") && !g.flag("escort_dead");
    g.happened("use", "reroll");
    check(clean && cargo && esc && g.flag("rerolled") && g.xb->tokens == 0 && g.xb->shown.size() == 2,
          fmt("extras_b cleaning, cargo-delivery, escort-rescue, reroll-offers (wired): used things pay the wallet, the captive reaches the zone, a token redraws the offers (%d %d %d %d tokens %d shown %d money %.0f)", clean, cargo, esc, (int)g.flag("rerolled"), g.xb->tokens, (int)g.xb->shown.size(), g.pack->money));
    g.free_all();
  }
  { // accessibility-toggles: the record's flags set the options the game already has
    Game g; play(g, rng, demo(tmpl, {{"extras_b", X(R"({"access":{"flags":{"invert_y":true,"look":2}}})")}}));
    check(g.invert_y && fabs(g.look_speed - 0.006f) < 1e-6, "extras_b accessibility-toggles (wired): inverted look and the look scale reach the game's options");
    g.free_all();
  }
  { // blood-gore-effects (wired): a hit creature sprays drops that age away; a killed one leaves a pool; without "blood" nothing
    Game g; play(g, rng, demo(tmpl, {{"extras_b", X(R"({"blood":{"per_hit":5,"life":1}})")}}, foe(-3)));
    Game h; play(h, rng, demo(tmpl, {{"extras_b", X(R"({"cleaning":{"spots":{"stain":1}}})")}}, foe(-3)));
    run(g, 1), run(h, 1);
    MobP c = g.arena->mobs.live.at(0), d = h.arena->mobs.live.at(0);
    g.arena->mobs.hurt(c, 1, g.player.position), h.arena->mobs.hurt(d, 1, h.player.position);
    size_t sprayed = g.xb->parts.size();
    run(g, 80);
    size_t aged = g.xb->parts.size();
    g.arena->mobs.hurt(c, 999, g.player.position);
    check(sprayed == 5 && aged == 0 && g.xb->pools.size() == 1 && g.xb->parts.size() == 15 && h.xb->parts.empty(),
          fmt("extras_b blood-gore-effects (wired): a hit sprays %zu drops that are gone after 1 s (%zu); the killing blow 15 more and a pool (%zu); without \"blood\" none", sprayed, aged, g.xb->pools.size()));
    g.free_all(), h.free_all();
  }
  { // taunt-aggro (wired): a zombie on the pet wolf; F17 (the auto-player: by itself) taunts and the zombie is the player's
    json rec = demo(tmpl, {{"extras_b", X(R"({"taunt":{"radius":8,"secs":5,"cooldown":8}})")}, {"squad", X(R"({"allies":[{"kind":"wolf","name":"REX","offset":[4,0,0]}]})")}}, foe(-12));
    auto on_wolf = [](Game& g) { // the zombie put 1.5 m beside the wolf, 4 m from the player
      MobP z, w;
      for (auto& m : g.arena->mobs.live) (m->tame ? w : z) = m;
      if (z && w) z->p = z->at = w->p + glm::vec3(0, 0, 1.5f);
      return z;
    };
    Game g; play(g, rng, rec);
    run(g, 30);
    MobP z = on_wolf(g);
    std::string before = z ? Xb::target(*g.xb, z->name, z->p.x, z->p.z) : "?";
    tap(g, g.key("taunt"));
    bool taunted = z && Xb::target(*g.xb, z->name, z->p.x, z->p.z) == "player" && Xb::note(g).find("Taunting") != std::string::npos;
    Game h; play(h, rng, rec);
    std::vector<std::string> heard;
    h.ai = true, h.happened = [&](const std::string& e, const std::string&) { heard.push_back(e); };
    run(h, 30);
    for (int i = 0; i < 60 && std::find(heard.begin(), heard.end(), "taunt") == heard.end(); i++) on_wolf(h), run(h, 1);
    check(before.empty() && taunted && std::find(heard.begin(), heard.end(), "taunt") != heard.end(),
          fmt("extras_b taunt-aggro (wired): a zombie on the wolf is nobody's until F17 taunts (then the player's, the plan says so: %d); the auto-player taunts by itself when a foe is on an ally", (int)taunted));
    g.free_all(), h.free_all();
  }
  { // tag-mode (wired): two AI runners; the auto-player is it, chases one down and tags it; the runner then chases
    Game g; play(g, rng, demo(tmpl, {{"extras_b", X(R"({"tag":{"players":["you","a","b"],"cooldown":1.5}})")}}));
    std::vector<std::string> tags;
    g.ai = true, g.happened = [&](const std::string& e, const std::string& w) { if (e == "tag") tags.push_back(w); };
    std::string plan;
    for (int i = 0; i < 60 * 60 && tags.size() < 1; i++) { run(g, 1); if (i == 60) plan = Xb::note(g); }
    float d0 = 0, d1 = 0;
    if (!tags.empty() && g.xb->runners.count(tags[0])) { // the new it chases: nearer the player a moment later (the player stands)
      g.ai = false;
      MobP r = g.xb->runners[tags[0]];
      d0 = glm::distance(r->p, g.player.position), run(g, 60), d1 = glm::distance(r->p, g.player.position);
    }
    check(g.xb->runners.size() == 2 && !tags.empty() && tags[0] != "you" && plan.find("Tag: I am it; chase") != std::string::npos && (d1 < d0 || d1 < 1.5f || g.xb->it == "you"),
          fmt("extras_b tag-mode (wired): two runners, the auto-player chases (plan '%s') and tags %s; the runner now it closes in (%.1f -> %.1f m)", plan.c_str(), tags.empty() ? "nobody" : tags[0].c_str(), d0, d1));
    g.free_all();
  }
}
