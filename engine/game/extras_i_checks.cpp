// extras_i.h: --sim extras_i_checks (and the end of --sim checks). Each mechanic loads a record with ONLY its own key
// and is seen working in a running game; time is stepped, never waited for.
#include "extras_i.h"
#include "combat.h"
#include "vehicle.h"
#include "pack.h"
#include <SDL3/SDL_scancode.h>
using nlohmann::json;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);

static const float DT = 1.0f / 60;
// A 400 m floor; `combat` (zombies placed) and `key` merged in.
static json demo(const json& tmpl, const json& extra) {
  json r = {{"title", "EXTRAS I"}, {"prompt", "extras i check"}, {"genre", "Walking sim"}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]}, {"start", {0, 0.1, 0}}, {"goal", {0, 0, -390}}, {"fp", true},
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

void extras_i_checks(const json& tmpl) {
  GodotRng rng(43);
  uint8_t keys[512] = {};
  using SC = SDL_Scancode;
  auto press = [&](Game& g, SC k) { keys[k] = 1; step(g, DT); keys[k] = 0; step(g, DT); };
  json pk = {{"money", 20}};
  { Game g; play(g, rng, tmpl, false); check(!g.xi, "extras_i: a record without its keys has no Xi (old records unchanged)"); g.free_all(); }
  { // decorating
    json d = {{"spots", {{{"id", "home"}, {"at", {0, 0, -4}}, {"radius", 4}}}}, {"items", {{{"id", "rug"}, {"name", "Rug"}, {"cost", 5}, {"comfort", 2}}, {{"id", "lamp"}, {"cost", 5}}}}, {"regen", 0.5}};
    Game g; Ears2 e; play(g, rng, demo(tmpl, {{"decorating", d}, {"pack", pk}, {"combat", combat()}}), false, keys); e.hear(g);
    g.player.position = glm::vec3(0, 0.1f, -4), press(g, SC((SDL_Scancode)Game::dkey("decorate")));
    g.arena->life.hp = 5, run(g, 3);
    check(g.pack->money == 15 && g.xi->comfort == 2 && e.n("decorate/home:rug") == 1 && g.arena->life.hp >= 7, fmt("decorating: Keypad 8 at the spot buys the rug (wallet %.0f), comfort 2 heals at home (hp 5 -> %d)", g.pack->money, g.arena->life.hp));
    Game h; play(h, rng, demo(tmpl, {{"decorating", d}, {"pack", pk}, {"combat", combat()}, {"start", {0, 0.1, 10}}}), true); run(h, 8);
    check(h.xi->done.count("d:home:rug"), "decorating: the auto-player walks to the spot and furnishes it");
    g.free_all(), h.free_all();
  }
  { // diplomacy
    json d = {{"offer", 5}, {"range", 6}};
    Game g; Ears2 e; play(g, rng, demo(tmpl, {{"diplomacy", d}, {"pack", pk}, {"combat", combat(json::array({zombie(0, -3)}))}}), false, keys); e.hear(g);
    MobP z = g.arena->mobs.live[0]; bool was = g.arena->mobs.hostile(*z);
    press(g, SC((SDL_Scancode)Game::dkey("parley")));
    check(was && !g.arena->mobs.hostile(*z) && g.pack->money == 15 && e.n("parley/zombie") == 1, "diplomacy: Keypad . pays the zombie off for 5: it is no longer hostile");
    Game h; play(h, rng, demo(tmpl, {{"diplomacy", d}, {"pack", pk}, {"combat", combat(json::array({zombie(0, -4)}))}}), true); run(h, 1);
    check(h.xi->parleys == 1, "diplomacy: the auto-player buys a foe off");
    g.free_all(), h.free_all();
  }
  { // energy shield
    Game g; Ears2 e; play(g, rng, demo(tmpl, {{"energy_shield", {{"max", 8}, {"regen", 4}, {"delay", 2}}}, {"combat", combat()}}), false); e.hear(g);
    g.arena->life.hurt(5), step(g, DT);
    bool held = g.arena->life.hp == 20 && fabs(g.xi->shield - 3) < 0.1f;
    g.arena->life.hurt(5), step(g, DT);
    bool broke = g.arena->life.hp == 18 && g.xi->shield <= 0 && e.n("shield/break") == 1;
    run(g, 3);
    check(held && broke && g.xi->shield > 3, fmt("energy shield: takes 5 of 8 (hp stays 20), the next 5 break it and 2 get through (hp 18), then it comes back (%.1f)", g.xi->shield));
    g.free_all();
  }
  { // factions
    json f = {{"list", {{{"id", "undead"}, {"kinds", {"zombie"}}, {"rep", 25}}, {{"id", "beasts"}, {"kinds", {"boar"}}, {"rep", -25}}}}};
    Game g; play(g, rng, demo(tmpl, {{"factions", f}, {"combat", combat({zombie(30, -30), {{"kind", "boar"}, {"at", {-30, 0.1, -30}}}})}}), false); run(g, 0.2f);
    MobP z, b;
    for (auto& m : g.arena->mobs.live) (m->name == "zombie" ? z : b) = m;
    check(z && b && !g.arena->mobs.hostile(*z) && g.arena->mobs.hostile(*b) && g.flag("friend:undead") && g.flag("foe:beasts"), "factions: a liked faction's zombie is peaceful, a hated faction's boar turns hostile, flags set");
    Game h; play(h, rng, demo(tmpl, {{"factions", {{"list", {{{"id", "undead"}, {"kinds", {"zombie"}}}}}}}, {"combat", combat(json::array({zombie(0, -3)}))}}), false); run(h, 0.1f);
    MobP v = h.arena->mobs.live[0]; h.arena->mobs.hurt(v, 999, h.player.position, true); run(h, 0.5f);
    check(h.xi->rep["undead"] == -10, fmt("factions: a kill costs the faction 10 standing (%.0f)", h.xi->rep["undead"]));
    g.free_all(), h.free_all();
  }
  { // level select
    json l = {{"levels", {{{"id", "a"}, {"at", {0, 0.1, -10}}, {"clear", {0, 0, -20}}}, {{"id", "b"}, {"at", {50, 0.1, 0}}}}}};
    Game g; Ears2 e; play(g, rng, demo(tmpl, {{"level_select", l}}), false, keys); e.hear(g);
    press(g, SC(g.key("level_next")));
    bool a = flat(g.player.position, glm::vec3(0, 0, -10)) < 2 && g.xi->at_level == "a";
    press(g, SC(g.key("level_next")));
    bool locked = flat(g.player.position, glm::vec3(0, 0, -10)) < 2; // b is shut until a is cleared
    g.player.position = glm::vec3(0, 0.1f, -20), step(g, DT);
    press(g, SC(g.key("level_next")));
    check(a && locked && g.flag("cleared_a") && flat(g.player.position, glm::vec3(50, 0, 0)) < 3 && e.n("level/clear:a") == 1, "level select: the key goes to level a; b stays shut until a is cleared, then it opens");
    g.free_all();
  }
  { // overworld map
    json m = {{"nodes", {{{"id", "a"}, {"at", {0, 0.1, -10}}, {"links", {"b", "c"}}}, {{"id", "b"}, {"at", {40, 0.1, -10}}, {"links", {"a"}}}, {{"id", "c"}, {"at", {-40, 0.1, -10}}, {"links", {"a"}}}}}};
    Game g; Ears2 e; play(g, rng, demo(tmpl, {{"overworld_map", m}, {"start", {0, 0.1, -10}}}), false, keys); e.hear(g);
    step(g, DT), press(g, SC((SDL_Scancode)Game::dkey("world_next")));
    bool b = flat(g.player.position, glm::vec3(40, 0, -10)) < 2;
    press(g, SC((SDL_Scancode)Game::dkey("world_next")));
    check(b && flat(g.player.position, glm::vec3(0, 0, -10)) < 2 && e.n("node/b") == 1 && g.flag("node_b"), "overworld map: the key walks a link from node a to b, and back along b's only link");
    Game h; play(h, rng, demo(tmpl, {{"overworld_map", m}, {"start", {0, 0.1, -10}}}), true); run(h, 4);
    check(h.xi->done.count("node:b") + h.xi->done.count("node:c") >= 1, "overworld map: the auto-player takes links on its own");
    g.free_all(), h.free_all();
  }
  { // vehicle building and combat
    json items = {{"items", {{"wheel", {{"called", "WHEEL"}, {"price", 2}}}}}};
    auto car = [&](json extra) { extra["vehicles"] = {{{"kind", "car"}, {"at", {0, -6}}, {"yaw", 0}}}; extra["combat"] = combat(json::array({zombie(0, -16)})); return demo(tmpl, extra); };
    auto drive = [&](bool fit) {
      Game g; play(g, rng, car({{"vehicle_building", {{"parts", {{{"item", "wheel"}, {"speed", 0.3}}}}}}, {"pack", items}}), false, keys);
      g.rides->enter(g, 0); g.pack->add("wheel", 2);
      if (fit) press(g, SC((SDL_Scancode)Game::dkey("vbuild")));
      Ride& r = g.rides->list[0]; float z0 = r.pos.z;
      for (int i = 0; i < 30; i++) r.vel = glm::vec3(0, 0, -12), step(g, DT);
      float d = z0 - r.pos.z; int n = g.xi->built; g.free_all();
      return std::make_pair(d, n);
    };
    auto fit = drive(true), plain = drive(false);
    check(fit.second == 1 && fit.first > plain.first + 0.5f, fmt("vehicle building: a wheel from the bag fitted with Keypad Enter makes the car cover %.1f m instead of %.1f in half a second", fit.first, plain.first));
    Game g; Ears2 e; play(g, rng, car({{"vehicle_combat", json::object()}}), false, keys); e.hear(g);
    g.rides->enter(g, 0); MobP z = g.arena->mobs.live[0]; z->hp = 100; z->p = g.rides->list[0].pos + glm::vec3(0, 0, -10);
    press(g, SC((SDL_Scancode)Game::dkey("vfire"))); double hp1 = z->hp; press(g, SC((SDL_Scancode)Game::dkey("vfire")));
    check(hp1 == 97 && z->hp == 97 && e.n("vfire/zombie") == 1, fmt("vehicle combat: Keypad * shoots the zombie ahead for 3 (hp %.0f), the next press waits for the reload", hp1));
    Game h; play(h, rng, car({{"vehicle_combat", json::object()}}), true); h.rides->enter(h, 0); MobP w = h.arena->mobs.live[0]; w->hp = 100; w->p = h.rides->list[0].pos + glm::vec3(0, 0, -10); step(h, DT);
    check(h.xi->vshots >= 1, "vehicle combat: the auto-player's vehicle fires at a foe ahead");
    g.free_all(), h.free_all();
  }
  { // active time
    json a = {{"fill", 2}, {"damage", 6}, {"reach", 3}};
    Game g; Ears2 e; play(g, rng, demo(tmpl, {{"active_time", a}, {"combat", combat(json::array({zombie(0, -2)}))}}), false, keys); e.hear(g);
    MobP z = g.arena->mobs.live[0]; z->hp = 100; run(g, 1); press(g, SC((SDL_Scancode)Game::dkey("atb"))); bool early = z->hp == 100;
    run(g, 1.2f); press(g, SC((SDL_Scancode)Game::dkey("atb")));
    check(early && z->hp == 94 && g.xi->atb < 0.2f && e.n("atb/zombie") == 1, fmt("active time: the gauge half full does nothing; full, Keypad / strikes for 6 (hp %.0f) and empties", z->hp));
    Game h; play(h, rng, demo(tmpl, {{"active_time", a}, {"combat", combat(json::array({zombie(0, -2)}))}}), true); h.arena->mobs.live[0]->hp = 100; run(h, 3);
    check(h.xi->strikes >= 1, "active time: the auto-player strikes when the gauge is full");
    g.free_all(), h.free_all();
  }
  { // zero gravity
    auto fly = [&](bool zero) {
      Game g; play(g, rng, demo(tmpl, zero ? json{{"zero_gravity", json::object()}} : json::object()), false, keys);
      keys[SC(SDL_SCANCODE_SPACE)] = 1, run(g, 0.4f); keys[SC(SDL_SCANCODE_SPACE)] = 0, run(g, 2);
      float y = g.player.position.y; g.free_all(); return y;
    };
    float up = fly(true), down = fly(false);
    check(up > 2 && down < 0.5f, fmt("zero gravity: jump held floats up and stays there (y %.1f) where gravity would have landed it (y %.1f)", up, down));
  }
  { // territory
    json t = {{"zones", {{{"id", "z"}, {"at", {0, 0, -5}}, {"radius", 6}, {"hold", 2}, {"pay", 3}}}}, {"every", 1}};
    Game g; play(g, rng, demo(tmpl, {{"territory", t}, {"pack", {{"money", 0}}}}), false); g.player.position = glm::vec3(0, 0.1f, -4);
    run(g, 2.5f); bool own = g.flag("owned_z"); run(g, 3);
    check(own && g.pack->money >= 6, fmt("territory: standing in the zone 2 s takes it, then it pays the wallet (%.0f after 3 s)", g.pack->money));
    Game h; play(h, rng, demo(tmpl, {{"territory", t}, {"combat", combat(json::array({zombie(0, -8)}))}}), false); h.player.position = glm::vec3(0, 0.1f, -4); h.arena->mobs.live[0]->hp = 999; run(h, 3);
    check(!h.flag("owned_z"), "territory: a foe in the zone stops it being taken");
    json t2 = t; t2["zones"][0]["at"] = {30, 0, 0};
    Game b; play(b, rng, demo(tmpl, {{"territory", t2}, {"pack", {{"money", 0}}}}), true); run(b, 16);
    check(b.flag("owned_z"), "territory: the auto-player walks to a zone and holds it");
    g.free_all(), h.free_all(), b.free_all();
  }
  { // camera shake
    Game g; play(g, rng, demo(tmpl, {{"camera_shake", {{"hurt", 0.2}, {"decay", 6}}}, {"combat", combat()}}), false);
    View v; View a = v; step(g, DT), g.xi->view(g, a); bool still = a.view == v.view;
    g.arena->life.hurt(3), step(g, DT); View b = v; g.xi->view(g, b); float s = g.xi->shake;
    run(g, 2); View c = v; g.xi->view(g, c);
    check(still && s > 0.15f && b.view != v.view && c.view == v.view, fmt("camera shake: still until hurt, then the view shakes (%.2f) and settles within 2 s", s));
    g.free_all();
  }
  { // item synergies
    json s = {{"sets", {{{"id", "kit"}, {"items", {"flint", "wood"}}, {"stat", "damage"}, {"mag", 0.5}}}}};
    json pi = {{"items", {{"flint", {{"called", "FLINT"}}}, {"wood", {{"called", "WOOD"}}}}}};
    Game g; Ears2 e; play(g, rng, demo(tmpl, {{"item_synergies", s}, {"pack", pi}, {"combat", combat()}}), false); e.hear(g);
    g.pack->add("flint", 1), run(g, 0.3f); double one = g.arena->life.fx.mul("damage");
    g.pack->add("wood", 1), run(g, 0.3f); double both = g.arena->life.fx.mul("damage");
    g.pack->take("wood", 1), run(g, 1); double gone = g.arena->life.fx.mul("damage");
    check(one == 1 && fabs(both - 1.5) < 1e-6 && gone == 1 && e.n("synergy/kit") == 1, fmt("item synergies: flint alone nothing, flint + wood damage x%.1f, drop one and it ends", both));
    g.free_all();
  }
  { // match clock
    json c = {{"periods", 2}, {"secs", 2}, {"flag", "time_up"}, {"freeze", true}};
    Game g; Ears2 e; play(g, rng, demo(tmpl, {{"match_clock", c}}), false); e.hear(g);
    run(g, 2.2f); bool mid = g.xi->period == 1 && !g.xi->over && !g.flag("time_up") && e.n("period/1") == 1;
    run(g, 2); bool end = g.xi->over && g.flag("time_up") && e.n("match_end") == 1;
    Game h; play(h, rng, demo(tmpl, {{"match_clock", c}}), true); run(h, 5); glm::vec3 p = h.player.position; run(h, 3);
    check(mid && end && flat(p, h.player.position) < 0.6f, "match clock: period 1 ends at 2 s, period 2 at 4 s sets the flag; a frozen player stands still after");
    g.free_all(), h.free_all();
  }
}
