// extras_j.h: --sim extras_j_checks (and the end of --sim checks). Each mechanic loads a record with ONLY its own key (plus
// the world it needs: combat, pack, platformer) and is seen working in a running game; time is stepped, never waited for.
#include "extras_j.h"
#include "combat.h"
#include "pack.h"
#include "platformer.h"
#include <SDL3/SDL_scancode.h>
#include <tuple>
using nlohmann::json;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);

static const float DT = 1.0f / 60;
static json demo(const json& tmpl, const json& extra) {
  json r = {{"title", "EXTRAS J"}, {"prompt", "extras j check"}, {"genre", "Walking sim"}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]}, {"start", {0, 0.1, 0}}, {"goal", {0, 0, -390}}, {"fp", true},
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
  for (int f = 0; f < 900 && ai && g.state != "play"; f++) step(g, DT);
  g.keys = keys;
}
static void run(Game& g, float secs) { for (int f = 0; f < (int)(secs * 60); f++) step(g, DT); }
static float flat(glm::vec3 a, glm::vec3 b) { return glm::length(glm::vec2(a.x - b.x, a.z - b.z)); }
static void tap(Game& g, uint8_t* keys, SDL_Scancode k) { keys[k] = 1, step(g, DT), keys[k] = 0, step(g, DT); }
struct Ears3 { std::vector<std::string> said; void hear(Game& g) { g.happened = [this](const std::string& e, const std::string& w) { said.push_back(e + "/" + w); }; }
  int n(const std::string& e) const { int c = 0; for (auto& s : said) c += s.rfind(e, 0) == 0; return c; } };

void extras_j_checks(const json& tmpl) {
  GodotRng rng(43);
  uint8_t keys[512] = {};
  using SC = SDL_Scancode;
  { Game g; play(g, rng, tmpl, false); check(!g.xj, "extras_j: a record without its keys has no Xj (old records unchanged)"); g.free_all(); }
  { // real time with pause: the walker stands still while paused, the keys still answer
    auto walked = [&](bool pause) {
      Game g; play(g, rng, demo(tmpl, {{"real_time_pause", json::object()}, {"combat", combat(json::array({zombie(0, -8)}))}}), false, keys);
      MobP z = g.arena->mobs.live[0]; z->hp = 100; glm::vec3 a = z->p;
      if (pause) tap(g, keys, SC((SDL_Scancode)Game::dkey("tpause")));
      bool was = g.xj->paused; run(g, 1.0f); float d = flat(z->p, a);
      if (pause) tap(g, keys, SC((SDL_Scancode)Game::dkey("tpause")));
      bool ended = !g.xj->paused; g.free_all(); return std::make_tuple(d, was, ended);
    };
    auto [d0, w0, e0] = walked(false); auto [d1, w1, e1] = walked(true);
    check(!w0 && w1 && e1 && d0 > 1.0f && d1 < 0.1f, fmt("real-time pause: a creature walks %.1f m in a second, %.2f m while paused; the same key resumes", d0, d1));
    Game h; Ears3 e; play(h, rng, demo(tmpl, {{"real_time_pause", {{"bot_s", 1.0}}}, {"combat", combat()}}), true); e.hear(h);
    h.arena->life.hp = 3, run(h, 0.5f); bool on = h.xj->paused; run(h, 1.5f);
    check(on && !h.xj->paused && h.xj->pauses == 1 && e.n("rt_pause/on") == 1 && e.n("rt_pause/off") == 1, "real-time pause: the auto-player at low health pauses for its thinking time, then goes on");
    h.free_all();
  }
  { // bullet time
    auto walked = [&](bool held, float& energy) {
      Game g; play(g, rng, demo(tmpl, {{"bullet_time", {{"scale", 0.25}}}, {"combat", combat(json::array({zombie(0, -9)}))}}), false, keys);
      MobP z = g.arena->mobs.live[0]; z->hp = 100; glm::vec3 a = z->p;
      keys[SC((SDL_Scancode)Game::dkey("slowmo"))] = held; run(g, 1.0f); float d = flat(z->p, a); keys[SC((SDL_Scancode)Game::dkey("slowmo"))] = 0;
      energy = g.xj->slow_e; g.free_all(); return d;
    };
    float e0 = 0, e1 = 0, d0 = walked(false, e0), d1 = walked(true, e1);
    check(d0 > 1.0f && d1 < 0.5f * d0 && e1 < e0, fmt("bullet time: held, the creature covers %.1f m in a second instead of %.1f; the meter drains (%.2f)", d1, d0, e1));
    Game h; play(h, rng, demo(tmpl, {{"bullet_time", json::object()}, {"combat", combat(json::array({zombie(0, -6)}))}}), true); h.arena->mobs.live[0]->hp = 100; run(h, 1.0f);
    check(h.xj->slows >= 1, "bullet time: the auto-player slows the world when a hostile creature is near");
    h.free_all();
  }
  { // treasure maps
    json maps = {{"maps", {{{"id", "x"}, {"at", {0, 0, -10}}, {"loot", {{"money", 50}}}}, {{"id", "y"}, {"at", {20, 0, 0}}, {"item", "map_y"}, {"loot", {{"money", 7}}}}}}};
    Game g; Ears3 e; play(g, rng, demo(tmpl, {{"treasure_maps", maps}, {"pack", {{"money", 0}}}}), false, keys); e.hear(g);
    tap(g, keys, SC((SDL_Scancode)Game::dkey("dig"))); int away = g.pack->count("money");
    g.player.position = glm::vec3(0, 0.1f, -10), tap(g, keys, SC((SDL_Scancode)Game::dkey("dig")));
    int mid = g.pack->count("money");
    g.player.position = glm::vec3(20, 0.1f, 0), tap(g, keys, SC((SDL_Scancode)Game::dkey("dig"))); // no map item: nothing here
    check(away == 0 && mid == 50 && g.flag("dug_x") && g.pack->count("money") == 50 && e.n("dig/x") == 1 && !g.flag("dug_y"), fmt("treasure maps: Keypad / away from the mark digs nothing, on it gives the loot (money %d), a map you do not hold is not read", mid));
    Game h; play(h, rng, demo(tmpl, {{"treasure_maps", {{"maps", json::array({json{{"id", "x"}, {"at", {0, 0, -10}}, {"loot", {{"money", 50}}}}})}}}, {"pack", {{"money", 0}}}}), true); run(h, 6.0f);
    check(h.flag("dug_x") && h.pack->count("money") == 50, "treasure maps: the auto-player walks to the mark and digs");
    g.free_all(), h.free_all();
  }
  { // wall run
    auto vy_after = [&](bool on, bool jump) {
      json rec = demo(tmpl, {{"platformer", json::object()}}); if (on) rec["wall_run"] = json::object();
      Game g; play(g, rng, rec, false, keys);
      keys[SC(SDL_SCANCODE_SPACE)] = jump;
      g.player.position = glm::vec3(0, 6, 0), g.player.velocity = glm::vec3(0, 0, -6);
      for (int f = 0; f < 30; f++) g.plat->wall_t = 0.2f, g.player.velocity.x = 0, g.player.velocity.z = -6, step(g, DT);
      keys[SC(SDL_SCANCODE_SPACE)] = 0;
      float y = g.player.position.y, wr = on ? (float)g.xj->wallruns : 0; g.free_all(); return std::make_pair(y, wr);
    };
    auto off = vy_after(false, true), held = vy_after(true, true), nokey = vy_after(true, false);
    check(held.second == 1 && off.second == 0 && held.first > nokey.first + 2.0f, fmt("wall run: against a wall in the air, jump held, the body is at y %.1f after half a second instead of %.1f (no key: %.1f)", held.first, off.first, nokey.first));
  }
  { // breakable blocks
    json bl = {{"blocks", json::array({json{{"at", {0, 2.4, -3}}, {"gives", {{"money", 5}}}}})}};
    Game g; Ears3 e; play(g, rng, demo(tmpl, {{"breakable_blocks", bl}, {"pack", {{"money", 0}}}, {"combat", combat()}}), false, keys); e.hear(g);
    g.player.position = glm::vec3(3, 0.1f, -3), g.player.velocity.y = 9, run(g, 0.4f); bool aside = g.xj->broken == 0; // a jump beside it: nothing
    g.player.position = glm::vec3(0, 0.1f, -3), g.player.velocity.y = 9; float vy = 0;
    for (int f = 0; f < 40 && !g.xj->broken; f++) step(g, DT), vy = g.player.velocity.y;
    check(aside && g.xj->broken == 1 && g.pack->count("money") == 5 && vy < 0 && e.n("block_broken/") == 1, fmt("breakable blocks: a jump under the block breaks it, bumps the head down (vy %.1f) and pays 5", vy));
    Game h; play(h, rng, demo(tmpl, {{"breakable_blocks", bl}, {"pack", {{"money", 0}}}, {"combat", combat()}}), true); run(h, 6.0f);
    check(h.xj->broken == 1, "breakable blocks: the auto-player walks under a block and jumps to break it");
    g.free_all(), h.free_all();
  }
  { // city zoning
    json zn = {{"plots", json::array({json{{"at", {0, 0, -3}}}})}, {"grow", 6}};
    Game g; Ears3 e; play(g, rng, demo(tmpl, {{"city_zoning", zn}, {"pack", {{"money", 100}}}, {"combat", combat()}}), false, keys); e.hear(g);
    tap(g, keys, SC((SDL_Scancode)Game::dkey("zone"))); int away = g.xj->zoned;
    g.player.position = glm::vec3(0, 0.1f, -3), tap(g, keys, SC((SDL_Scancode)Game::dkey("zone")));
    int paid = g.pack->count("money"); run(g, 7.0f);
    check(away == 0 && g.xj->zoned == 1 && paid == 60 && g.xj->plots[0].level == 3 && g.pack->count("money") > paid && e.n("zone/com") == 1 && e.n("zone_grown/") == 3,
          fmt("city zoning: Keypad * on a plot costs 40 (the first kind in turn, wallet 100 -> %d), it grows 3 levels and pays income (wallet %d)", paid, g.pack->count("money")));
    Game h; play(h, rng, demo(tmpl, {{"city_zoning", zn}, {"pack", {{"money", 100}}}, {"combat", combat()}}), true); run(h, 4.0f);
    check(h.xj->zoned == 1 && h.xj->plots[0].kind == "ind", "city zoning: the auto-player walks to the empty plot and zones it with the dearest kind it can pay");
    g.free_all(), h.free_all();
  }
  { // checking papers
    json dc = json::parse(R"({"pay":5,"max_cites":2,"rules":{"required":["passport","permit"],"today":10},"visitors":[
      {"name":"Ann","papers":{"passport":{"name":"Ann","expiry":12},"permit":{"name":"Ann","expiry":11}}},
      {"name":"Bo","papers":{"passport":{"name":"Bo","expiry":12},"permit":{"name":"Bo","expiry":9}}}]})");
    Game g; Ears3 e; play(g, rng, demo(tmpl, {{"document_checking", dc}, {"pack", {{"money", 0}}}}), false, keys); e.hear(g);
    step(g, DT); bool shown = g.hud.rfind("VISITOR Ann", 0) == 0;
    tap(g, keys, SC((SDL_Scancode)Game::dkey("approve")));  // Ann's papers are in order: right
    tap(g, keys, SC((SDL_Scancode)Game::dkey("approve")));  // Bo's permit is out of date: letting him in is wrong
    check(shown && g.xj->right == 1 && g.xj->cites == 1 && g.pack->count("money") == 5 && e.n("doc_ok/Ann") == 1 && e.n("doc_cite/Bo") == 1 && g.flag("docs_done"),
          "document checking: the papers are on the HUD, allowing a valid visitor pays 5, allowing one with an expired permit is a citation");
    Game h; play(h, rng, demo(tmpl, {{"document_checking", dc}, {"pack", {{"money", 0}}}}), true); run(h, 5.0f);
    check(h.xj->right == 2 && h.xj->cites == 0 && h.pack->count("money") == 10 && h.flag("docs_done"), "document checking: the auto-player applies the rules to every visitor and decides right");
    g.free_all(), h.free_all();
  }
}
