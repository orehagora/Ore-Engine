// extras_f.h: --sim extras_f_checks (and the end of --sim checks). Each mechanic loads a record with ONLY its own key
// and is seen working in a running game; time is stepped, never waited for.
#include "extras_f.h"
#include "combat.h"
#include "vehicle.h"
#include <SDL3/SDL_scancode.h>
using nlohmann::json;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);

static const float DT = 1.0f / 60;
// A 400 m floor; `combat` (zombies placed) and `key` merged in.
static json demo(const json& tmpl, const json& extra) {
  json r = {{"title", "EXTRAS F"}, {"prompt", "extras f check"}, {"genre", "Walking sim"}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]}, {"start", {0, 0.1, 0}}, {"goal", {0, 0, -390}}, {"fp", true},
            {"items", {{{"p", {0, -0.25, 0}}, {"s", {400, 0.5, 400}}, {"c", "#556655"}}}}};
  for (auto& [k, v] : extra.items()) r[k] = v;
  return r;
}
static json combat(json place = json::array()) { return {{"health", 20}, {"hit", {{"damage", 5}, {"reach", 2.2}, {"every", 0.45}}}, {"place", place}}; }
static json zombie(float x, float z) { return {{"kind", "zombie"}, {"at", {x, 0.1, z}}}; }
static void play(Game& g, GodotRng& rng, const json& rec, bool ai, uint8_t* keys = nullptr) {
  quiet(g, rng);
  g.ready();
  g.ai = ai;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, DT);
  if (!ai) g.menu_choose(0);
  for (int f = 0; f < 900 && ai && g.state != "play"; f++) step(g, DT); // the auto-player starts itself
  g.keys = keys;
}
static void run(Game& g, float secs) { for (int f = 0; f < (int)(secs * 60); f++) step(g, DT); }
static float flat(glm::vec3 a, glm::vec3 b) { return glm::length(glm::vec2(a.x - b.x, a.z - b.z)); }
struct Ears2 { std::vector<std::string> said; void hear(Game& g) { g.happened = [this](const std::string& e, const std::string& w) { said.push_back(e + "/" + w); }; }
  int n(const std::string& e) const { int c = 0; for (auto& s : said) c += s.rfind(e, 0) == 0; return c; } };

void extras_f_checks(const json& tmpl) {
  GodotRng rng(41);
  uint8_t keys[512] = {};
  using SC = SDL_Scancode;
  { Game g; play(g, rng, tmpl, false); check(!g.xf, "extras_f: a record without its keys has no Xf (old records unchanged)"); g.free_all(); }
  { // fast travel
    json ft = {{"points", {{{"id", "a"}, {"name", "Camp"}, {"at", {0, 0, -60}}}, {{"id", "b"}, {"at", {80, 0, 0}}}}}, {"bot_min", 60}};
    Game g; Ears2 e; play(g, rng, demo(tmpl, {{"fast_travel", ft}}), false, keys); e.hear(g);
    glm::vec3 far(0);
    g.player.position = glm::vec3(0, 0.1f, -58), step(g, DT);
    bool found = g.xf->found.count("a") && !g.xf->found.count("b");
    g.player.position = glm::vec3(-100, 0.1f, 100), keys[SC((SDL_Scancode)Game::dkey("travel"))] = 1, step(g, DT), keys[SC((SDL_Scancode)Game::dkey("travel"))] = 0;
    check(found && flat(g.player.position, glm::vec3(0, 0, -60)) < 3 && e.n("fast_travel/a") == 1, fmt("fast travel: a point walked near is found, [ jumps to it from far away (%.1f m off), the event is told", flat(g.player.position, glm::vec3(0, 0, -60))));
    ft["bot_min"] = 30;
    Game h; play(h, rng, demo(tmpl, {{"fast_travel", ft}, {"goal", {0, 0, -300}}}), true);
    h.xf->found.insert("a"), h.player.position = glm::vec3(0, 0.1f, 0), run(h, 0.2f);
    check(flat(h.player.position, glm::vec3(0, 0, -60)) < 6, fmt("fast travel: the auto-player far from its goal jumps to the found point nearest it (%.1f m from it)", flat(h.player.position, glm::vec3(0, 0, -60))));
    g.free_all(), h.free_all();
  }
  { // screen warp
    Game g; Ears2 e; play(g, rng, demo(tmpl, {{"screen_warp", {{"when", "flag:wobble"}}}}), false); e.hear(g);
    View v; v.proj = glm::perspective(1.0f, 1.5f, 0.1f, 100.0f);
    glm::mat4 p0 = v.proj; run(g, 0.5f);
    View a = v; g.xf->view(g, a);
    bool still = a.proj == p0 && a.view == glm::mat4(1);
    g.set_flag("wobble"), run(g, 1.1f);
    View b = v; g.xf->view(g, b);
    check(still && g.xf->warp > 0.9f && (b.proj != p0 || b.view != glm::mat4(1)) && e.n("warp/on") == 1, fmt("screen warp: the picture is left alone until the flag, then the lens and horizon wobble (strength %.2f)", g.xf->warp));
    g.free_all();
  }
  { // vehicle ram
    json rec = demo(tmpl, {{"vehicle_ram", json::object()}, {"combat", combat(json::array({zombie(0, -9)}))}, {"vehicles", {{{"kind", "car"}, {"at", {0, -6}}, {"yaw", 0}}}}});
    Game g; Ears2 e; play(g, rng, rec, false, keys); e.hear(g);
    g.rides->enter(g, 0);
    Ride& r = g.rides->list[0];
    MobP z = g.arena->mobs.live[0];
    z->hp = 100;
    z->p = r.pos + glm::vec3(0, 0, -1.5f);
    r.vel = glm::vec3(0, 0, -12);
    step(g, DT);
    check(g.xf->rams == 1 && z->hp < 100 - 5 && e.n("ram/") == 1, fmt("vehicle ram: a car at speed hits the creature in its path for %.1f (hp 100 -> %.1f), once", 100 - z->hp, z->hp));
    g.free_all();
  }
  { // charge tackle
    Game g; Ears2 e; play(g, rng, demo(tmpl, {{"charge_tackle", json::object()}, {"combat", combat(json::array({zombie(0, -3.2f)}))}}), false, keys); e.hear(g);
    g.yaw = 0; MobP z = g.arena->mobs.live[0]; z->hp = 100;
    keys[SC((SDL_Scancode)Game::dkey("charge"))] = 1, step(g, DT), keys[SC((SDL_Scancode)Game::dkey("charge"))] = 0;
    float fast = 0; for (int f = 0; f < 20; f++) step(g, DT), fast = std::max(fast, glm::length(glm::vec2(g.player.velocity.x, g.player.velocity.z)));
    check(g.xf->tackles == 1 && fast > 6.0f && z->hp < 100 && e.n("charge/hit:zombie") == 1, fmt("charge tackle: ] runs at %.1f m/s (walking 4) and knocks the creature in the way (hp %.1f)", fast, z->hp));
    Game h; play(h, rng, demo(tmpl, {{"charge_tackle", json::object()}, {"combat", combat(json::array({zombie(0, -5)}))}}), true); h.arena->mobs.live[0]->hp = 100;
    run(h, 1.2f);
    check(h.xf->tackles >= 1, "charge tackle: the auto-player charges a hostile creature it sees");
    g.free_all(), h.free_all();
  }
  { // time loop
    Game g; Ears2 e; play(g, rng, demo(tmpl, {{"time_loop", {{"secs", 2}}}, {"combat", combat()}}), false); e.hear(g);
    g.set_flag("knowledge"), g.player.position = glm::vec3(30, 0.1f, 30), g.arena->life.hp = 5;
    run(g, 2.1f);
    check(g.xf->loops == 1 && flat(g.player.position, glm::vec3(0)) < 3 && g.arena->life.hp == 20 && g.flag("knowledge") && g.flag("loop_1") && e.n("loop/1") == 1, "time loop: when the time runs out the player is back at the start with full health, the flags kept, the loop counted");
    g.free_all();
  }
  { // wrap
    Game g; Ears2 e; play(g, rng, demo(tmpl, {{"wrap_world", {{"half", 20}}}}), false); e.hear(g);
    g.player.position = glm::vec3(20.5f, 0.1f, 0), step(g, DT);
    check(g.xf->wraps == 1 && g.player.position.x < -18 && g.player.position.x > -21 && e.n("wrap/") == 1, fmt("wrap-around world: leaving the east edge comes in at the west (x %.1f)", g.player.position.x));
    g.free_all();
  }
  { // docking
    json st = {{"stations", {{{"id", "s1"}, {"at", {0, 0, -6}}, {"radius", 8}, {"hold", 1.0}}}}};
    Game g; Ears2 e; play(g, rng, demo(tmpl, {{"docking", st}, {"vehicles", {{{"kind", "car"}, {"at", {0, -6}}, {"yaw", 0}}}}}), false, keys); e.hear(g);
    g.rides->enter(g, 0);
    Ride& r = g.rides->list[0]; r.fuel = 0.2f; run(g, 2.0f);
    check(g.xf->docks == 1 && r.fuel > 0.9f && g.flag("docked_s1") && e.n("dock/s1") == 1, fmt("docking: a slow ride at the station is held and refuelled (fuel 0.2 -> %.2f), the flag and event set", r.fuel));
    g.free_all();
  }
  { // hyperspace
    json hs = {{"charge", 2}, {"targets", {{{"id", "far"}, {"at", {100, 0, 100}}}}}};
    Game g; Ears2 e; play(g, rng, demo(tmpl, {{"hyperspace", hs}}), false, keys); e.hear(g);
    keys[SC((SDL_Scancode)Game::dkey("hyperjump"))] = 1; run(g, 1.0f);
    bool held = flat(g.player.position, glm::vec3(0)) < 3 && g.xf->hy_charge > 0.8f;
    run(g, 1.3f); keys[SC((SDL_Scancode)Game::dkey("hyperjump"))] = 0;
    check(held && g.xf->jumps == 1 && flat(g.player.position, glm::vec3(100, 0, 100)) < 3 && e.n("hyperspace/far") == 1, "hyperspace: the key held charges for 2 s (nothing moves), then the player is at the target system");
    Game h; play(h, rng, demo(tmpl, {{"hyperspace", hs}, {"goal", {110, 0, 100}}}), true); run(h, 2.5f);
    check(flat(h.player.position, glm::vec3(100, 0, 100)) < 12, "hyperspace: the auto-player far from its goal charges and jumps");
    g.free_all(), h.free_all();
  }
  { // torch
    Game g; Ears2 e; play(g, rng, demo(tmpl, {{"torch", {{"battery", 3}, {"drain", 1}}}}), false, keys); e.hear(g);
    View v; g.xf->view(g, v);
    bool dark = v.lights.empty();
    keys[SC((SDL_Scancode)Game::dkey("torch"))] = 1, step(g, DT), keys[SC((SDL_Scancode)Game::dkey("torch"))] = 0, run(g, 1.0f);
    View on; g.xf->view(g, on);
    bool lit = on.lights.size() == 1 && g.xf->battery < 2.1 && g.xf->battery > 1.8;
    run(g, 2.5f);
    check(dark && lit && !g.xf->torch_on && g.xf->battery == 0 && e.n("torch/dead") == 1, "torch: Keypad 5 lights the view and drains the battery 1 a second; empty, it goes out");
    Game h; play(h, rng, demo(tmpl, {{"torch", json::object()}}), true); run(h, 0.5f);
    check(h.xf->torch_on, "torch: the auto-player lights it in the dark");
    g.free_all(), h.free_all();
  }
  { // hold to charge
    auto hit = [&](float hold) {
      Game g; play(g, rng, demo(tmpl, {{"hold_charge", json::object()}, {"combat", combat(json::array({zombie(0, -1.8f)}))}}), false, keys);
      g.yaw = 0; MobP z = g.arena->mobs.live[0]; z->hp = 100;
      keys[SC((SDL_Scancode)Game::dkey("hold_charge"))] = 1, run(g, hold), keys[SC((SDL_Scancode)Game::dkey("hold_charge"))] = 0, step(g, DT);
      float d = (float)(100 - z->hp); g.free_all(); return d;
    };
    float tap = hit(0.4f), full = hit(1.4f);
    check(tap > 3 && full > 2.0f * tap && full < 13, fmt("hold to charge: a short hold hits for %.1f, a full one for %.1f (x3)", tap, full));
    Game h; play(h, rng, demo(tmpl, {{"hold_charge", json::object()}, {"combat", combat(json::array({zombie(0, -2.0f)}))}}), true); h.arena->mobs.live[0]->hp = 100; run(h, 3.0f);
    check(h.xf->charged_hits >= 1, "hold to charge: the auto-player charges and releases on a creature in reach");
    h.free_all();
  }
  { // slipstream
    auto drive = [&](bool pace, float& drafted) {
      json sl = {{"boost", 0.3}}; if (pace) sl["pacers"] = {{{"ride", 1}, {"speed", 14}}};
      Game g; play(g, rng, demo(tmpl, {{"slipstream", sl}, {"vehicles", {{{"kind", "car"}, {"at", {0, -6}}, {"yaw", 0}}, {{"kind", "car"}, {"at", {0, -30}}, {"yaw", 0}}}}}), false, keys);
      g.rides->enter(g, 0);
      Ride& r = g.rides->list[0], &o = g.rides->list[1];
      glm::vec3 n = r.nose(); o.pos = r.pos + glm::vec3(n.x, 0, n.z) * 8.0f;
      glm::vec3 a = r.pos;
      for (int f = 0; f < 60; f++) r.vel = glm::vec3(n.x, 0, n.z) * 10.0f, step(g, DT);
      drafted = g.xf->draft_secs; float d = flat(r.pos, a); g.free_all(); return d;
    };
    float d0 = 0, d1 = 0, a = drive(false, d0), b = drive(true, d1);
    check(d0 == 0 && d1 > 0.5f && b > a + 1.0f, fmt("slipstream: close behind a moving ride the car covers %.1f m in a second, %.1f m with no ride ahead (%.1f s in the draft)", b, a, d1));
  }
  { // card draft
    json cd = {{"every_kills", 3}, {"pool", {{{"id", "might"}, {"name", "MIGHT"}, {"stat", "damage"}, {"mag", 0.5}, {"secs", 30}}, {{"id", "mend"}, {"name", "MEND"}, {"heal", 5}, {"score", 2}}, {{"id", "swift"}, {"name", "SWIFT"}, {"stat", "speed"}, {"mag", 0.3}}}}};
    Game g; Ears2 e; play(g, rng, demo(tmpl, {{"card_draft", cd}, {"combat", combat()}}), false, keys); e.hear(g);
    step(g, DT); bool none = g.xf->offer.empty();
    g.arena->stats["killed"]["zombie"] = 3, step(g, DT);
    bool shown = g.xf->offer.size() == 3 && g.hud.rfind("CARD", 0) == 0;
    keys[SC(SDL_SCANCODE_1)] = 1, step(g, DT), keys[SC(SDL_SCANCODE_1)] = 0, step(g, DT);
    check(none && shown && g.xf->drafts == 1 && g.xf->taken[0] == "might" && g.arena->life.fx.mul("damage") > 1.4 && e.n("card/might") == 1, "card draft: three kills show three cards, key 1 takes MIGHT and the damage multiplier rises");
    Game h; play(h, rng, demo(tmpl, {{"card_draft", cd}, {"combat", combat()}}), true); h.arena->life.hp = 10;
    h.arena->stats["killed"]["zombie"] = 3, run(h, 2.5f);
    check(h.xf->drafts == 1 && h.xf->taken[0] == "mend" && h.arena->life.hp == 15, "card draft: the auto-player takes the best-scored card after 2 s");
    g.free_all(), h.free_all();
  }
  { // extra action
    auto hits = [&](bool on) {
      json r = demo(tmpl, {{"combat", combat(json::array({zombie(0, -1.6f)}))}}); if (on) r["extra_action"] = {{"max", 1}};
      Game g; play(g, rng, r, false, keys);
      g.yaw = 0; MobP z = g.arena->mobs.live[0]; z->hp = 100;
      keys[SC(SDL_SCANCODE_F)] = 1, run(g, 0.3f), keys[SC(SDL_SCANCODE_F)] = 0;
      int n = (int)((100 - z->hp) / 5 + 0.5); g.free_all(); return n;
    };
    int off = hits(false), on = hits(true);
    check(off == 1 && on == 2, fmt("extra action: one swing within 0.3 s without it (%d hit), a second at once with it (%d hits)", off, on));
  }
  { // double damage
    json dd = {{"mult", 2}, {"secs", 10}, {"pickups", {{{"at", {0, 0, -2}}, {"respawn", 20}}}}};
    Game g; Ears2 e; play(g, rng, demo(tmpl, {{"double_damage", dd}, {"combat", combat(json::array({zombie(0, -12)}))}}), false, keys); e.hear(g);
    double before = g.arena->life.fx.mul("damage");
    g.player.position = glm::vec3(0, 0.1f, -2), step(g, DT); step(g, DT);
    double during = g.arena->life.fx.mul("damage");
    run(g, 11.0f);
    check(before == 1 && fabs(during - 2) < 1e-6 && fabs(g.arena->life.fx.mul("damage") - 1) < 1e-6 && g.xf->doubles >= 1 && e.n("double_damage/") >= 1, fmt("double damage: the pickup gives x%.1f damage for 10 s, then it is back to x1", during));
    Game h; play(h, rng, demo(tmpl, {{"double_damage", dd}, {"combat", combat(json::array({zombie(0, -14)}))}, {"goal", {0, 0, 390}}}), true); h.arena->mobs.live[0]->hp = 100;
    run(h, 3.0f);
    check(h.xf->doubles >= 1, "double damage: the auto-player walks to the pickup when a creature is about");
    g.free_all(), h.free_all();
  }
}
