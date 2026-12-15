// extras_k.h: --sim extras_k_checks (and the end of --sim checks). Each mechanic loads a record with ONLY its own key
// and is seen working in a running game; time is stepped, never waited for.
#include "extras_k.h"
#include "combat.h"
#include "pack.h"
#include "vehicle.h"
#include <SDL3/SDL_scancode.h>
using nlohmann::json;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);

static const float DT = 1.0f / 60;
static json demo(const json& tmpl, const json& extra) { // a 400 m floor; the extra keys merged in
  json r = {{"title", "EXTRAS K"}, {"prompt", "extras k check"}, {"genre", "Walking sim"}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]}, {"start", {0, 0.1, 0}}, {"goal", {0, 0, -390}}, {"fp", true},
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

void extras_k_checks(const json& tmpl) {
  GodotRng rng(43);
  uint8_t keys[512] = {};
  using SC = SDL_Scancode;
  auto press = [&](Game& g, SC k) { keys[k] = 1, step(g, DT), keys[k] = 0, step(g, DT); };
  { Game g; play(g, rng, tmpl, false); check(!g.xk, "extras_k: a record without its keys has no Xk (old records unchanged)"); g.free_all(); }
  { // falling platforms
    json fp = {{"platforms", {{{"id", "a"}, {"at", {0, 1, -5}}, {"size", {4, 4}}, {"delay", .5}, {"respawn", 3}}}}};
    Game g; Ears2 e; play(g, rng, demo(tmpl, {{"falling_platforms", fp}}), false, keys); e.hear(g);
    g.player.position = glm::vec3(0, 1.05f, -5), run(g, 0.3f);
    float y0 = g.player.position.y; bool held = g.xk->drops == 0 && y0 > 0.9f;
    run(g, 0.6f);
    bool gone = g.xk->drops == 1 && g.level.solids[g.xk->plats[0].slot].centre.y < -100 && g.player.position.y < 0.5f && e.n("platform_fall/a") == 1;
    run(g, 3.2f);
    check(held && gone && g.level.solids[g.xk->plats[0].slot].centre.y > 0, fmt("falling platforms: it holds (y %.2f), drops 0.5 s after the stand (player falls to %.2f), is back after 3 s", y0, g.player.position.y));
    g.free_all();
  }
  { // low gravity
    auto fall = [&](bool low) {
      Game g; play(g, rng, demo(tmpl, low ? json{{"low_gravity", {{"mult", .25}}}} : json::object()), false, keys);
      g.player.position = glm::vec3(0, 30, 0), run(g, 0.8f);
      float y = g.player.position.y; g.free_all(); return 30 - y;
    };
    float n = fall(false), l = fall(true);
    check(l > 0 && l < n * .5f, fmt("low gravity: 0.8 s of falling covers %.1f m in weak gravity, %.1f m normally", l, n));
  }
  { // gravity flip
    Game g; Ears2 e; play(g, rng, demo(tmpl, {{"gravity_flip", {{"ceiling", 6}}}}), false, keys); e.hear(g);
    run(g, 0.3f); press(g, SC((SDL_Scancode)Game::dkey("flip_gravity"))), run(g, 2.0f);
    float top = g.player.position.y; bool up = top > 5.5f && top < 6.5f && g.xk->flipped;
    press(g, SC((SDL_Scancode)Game::dkey("flip_gravity"))), run(g, 2.0f);
    check(up && g.player.position.y < 0.5f && e.n("gravity_flip/") == 2, fmt("gravity flip: Keypad 8 sends the player to the ceiling (y %.1f), again back down (y %.2f)", top, g.player.position.y));
    Game h; play(h, rng, demo(tmpl, {{"gravity_flip", {{"ceiling", 6}}}, {"goal", {0, 9, -60}}}), true), run(h, 1.5f);
    check(h.xk->flips >= 1, "gravity flip: the auto-player flips towards a goal above it");
    g.free_all(), h.free_all();
  }
  { // interconnected map
    json im = {{"gates", {{{"at", {0, 1.5, -6}}, {"size", {10, 3, .5}}, {"flag", "ability:dash"}}}}, {"abilities", {{{"id", "dash"}, {"at", {8, 0, -2}}, {"radius", 1.5}}}}};
    Game g; Ears2 e; play(g, rng, demo(tmpl, {{"interconnected_map", im}}), false, keys); e.hear(g);
    step(g, DT); float shut = g.level.solids[g.xk->gates[0].slot].centre.y;
    g.player.position = glm::vec3(8, 0.1f, -2), run(g, 0.1f);
    check(shut > 1 && g.flag("ability:dash") && g.level.solids[g.xk->gates[0].slot].centre.y < -100 && e.n("ability/dash") == 1, "interconnected map: the gate is solid until the ability's flag, picking it up opens it");
    Game h; play(h, rng, demo(tmpl, {{"interconnected_map", im}}), true), run(h, 6.0f);
    check(h.xk->got.count("dash") == 1, "interconnected map: the auto-player fetches the ability that opens the gate");
    g.free_all(), h.free_all();
  }
  { // leaderboard
    Game g; Ears2 e; play(g, rng, demo(tmpl, {{"leaderboard", {{"size", 8}, {"top", 40}}}, {"combat", combat()}}), false, keys); e.hear(g);
    run(g, 0.1f); int r0 = g.xk->rank_;
    g.arena->stats["killed"]["zombie"] = 100, run(g, 0.1f);
    check(g.xk->rows.size() == 8 && r0 > 1 && g.xk->rank_ == 1 && e.n("rank/1") == 1, fmt("leaderboard: eight rows, the player starts at rank %d and is first with 100 kills", r0));
    g.free_all();
  }
  { // order serving
    json os = {{"every", 1}, {"patience", 20}, {"counter", {0, 0, -3}}, {"orders", {{{"item", "burger"}, {"pay", 10}}}}};
    json rec = demo(tmpl, {{"order_serving", os}, {"pack", {{"slots", 12}}}});
    Game g; Ears2 e; play(g, rng, rec, false, keys); e.hear(g);
    g.player.position = glm::vec3(0, 0.1f, -2.5f), run(g, 0.3f);
    size_t waiting = g.xk->orders.size();
    g.pack->add("burger", 1); double m0 = g.pack->money;
    press(g, SC((SDL_Scancode)Game::dkey("serve")));
    check(waiting == 1 && g.xk->served == 1 && g.pack->money == m0 + 10 && g.pack->count("burger") == 0 && e.n("served/burger") == 1, "order serving: an order comes, Keypad Enter at the counter hands the burger over and pays 10");
    Game h; play(h, rng, rec, true); h.pack->add("burger", 1), h.player.position = glm::vec3(0, 0.1f, -2.5f), run(h, 2.0f);
    check(h.xk->served == 1, "order serving: the auto-player serves an order it can fill");
    g.free_all(), h.free_all();
  }
  { // parkour
    json box = {{"p", {0, .5, -3}}, {"s", {6, 1, 1}}, {"c", "#884422"}};
    auto walk = [&](bool on) {
      json r = demo(tmpl, on ? json{{"parkour", {{"vault", 1.3}}}} : json::object()); r["items"].push_back(box);
      Game g; play(g, rng, r, false, keys); g.yaw = 0;
      keys[SC(SDL_SCANCODE_W)] = 1, run(g, 2.5f), keys[SC(SDL_SCANCODE_W)] = 0;
      float z = g.player.position.z; int v = g.xk ? g.xk->vaults : 0; g.free_all(); return std::make_pair(z, v);
    };
    auto off = walk(false), on = walk(true);
    check(off.first > -2.8f && on.first < -4.0f && on.second >= 1, fmt("parkour: walking into a 1 m box is stopped at z %.1f without it, vaulted over to z %.1f with it", off.first, on.first));
  }
  { // percent damage
    json pd = {{"keep_hp", true}, {"ring", {{"at", {0, 0}}, {"radius", 12}}}};
    Game g; Ears2 e; play(g, rng, demo(tmpl, {{"percent_damage", pd}, {"combat", combat(json::array({zombie(0, -1.6f)}))}}), false, keys); e.hear(g);
    g.yaw = 0; MobP z = g.arena->mobs.live[0]; z->hp = 100; run(g, 0.05f);
    keys[SC(SDL_SCANCODE_F)] = 1, run(g, 0.3f), keys[SC(SDL_SCANCODE_F)] = 0; run(g, 0.5f);
    double pc = g.xk->pct.count(z.get()) ? g.xk->pct[z.get()].pct : 0;
    check(g.xk->knocks >= 1 && pc >= 40 && z->hp == 100 && flat(z->p, g.player.position) > 4.0f, fmt("percent damage: a hit puts %.0f%% on the creature, keeps its health and throws it %.1f m away", pc, flat(z->p, g.player.position)));
    z->p = glm::vec3(0, 0.1f, -30), run(g, 0.2f);
    check(e.n("knock_off/") == 1 && z->hp <= 0, "percent damage: out of the ring is out");
    g.free_all();
  }
  { // photo mode
    Game g; Ears2 e; play(g, rng, demo(tmpl, {{"photo_mode", json::object()}}), false, keys); e.hear(g);
    press(g, SC((SDL_Scancode)Game::dkey("photo_mode")));
    bool on = g.xk->photo_on && !g.hud_visible;
    keys[SC(SDL_SCANCODE_W)] = 1, run(g, 1.0f), keys[SC(SDL_SCANCODE_W)] = 0;
    float moved = flat(g.player.position, glm::vec3(0));
    press(g, SC((SDL_Scancode)Game::dkey("photo_mode")));
    check(on && moved < .3f && g.hud_visible && !g.xk->photo_on && e.n("photo_mode/") == 2, fmt("photo mode: Keypad * hides the HUD and holds the player still (moved %.2f m), again gives both back", moved));
    g.free_all();
  }
  { // photography
    json ph = {{"subjects", {{{"id", "tower"}, {"at", {0, 0, -15}}}, {{"id", "behind"}, {"at", {0, 0, 15}}}}}};
    Game g; Ears2 e; play(g, rng, demo(tmpl, {{"photography", ph}}), false, keys); e.hear(g);
    g.yaw = 0, press(g, SC((SDL_Scancode)Game::dkey("photo")));
    check(g.xk->photos == 1 && g.flag("photo:tower") && !g.flag("photo:behind") && e.n("photo/tower") == 1, "photography: Keypad / photographs what is in front within range (the tower), not what is behind");
    json ph2 = {{"subjects", {{{"id", "far"}, {"at", {25, 0, -30}}}}}, {"range", 22}};
    Game h; play(h, rng, demo(tmpl, {{"photography", ph2}}), true), run(h, 9.0f);
    check(h.xk->photos == 1, "photography: the auto-player walks to a subject, faces it and takes the picture");
    g.free_all(), h.free_all();
  }
  { // population needs
    json pn = {{"pop", 10}, {"every", 1}, {"tax", .2}, {"grow", .1}, {"needs", {{{"id", "food"}, {"per", .1}, {"item", "bread"}}}}};
    Game g; Ears2 e; play(g, rng, demo(tmpl, {{"population_needs", pn}, {"pack", {{"slots", 12}}}}), false, keys); e.hear(g);
    g.pack->add("bread", 5); double m0 = g.pack->money;
    run(g, 1.1f);
    check(g.pack->count("bread") == 4 && g.pack->money > m0 + 1.9 && g.xk->pop > 10 && g.xk->happy > .99f, fmt("population needs: a second eats one bread, the happy town (%d) pays tax %.1f and grows", g.xk->pop, g.pack->money - m0));
    run(g, 6.0f);
    check(g.xk->happy < .1f && g.xk->pop < 15, fmt("population needs: with the bread gone happiness falls to %.1f and people leave (pop %d)", g.xk->happy, g.xk->pop));
    g.free_all();
  }
  { // sim handling
    auto turn = [&](bool on) {
      json r = demo(tmpl, {{"vehicles", {{{"kind", "car"}, {"at", {0, -6}}, {"yaw", 0}}}}}); if (on) r["sim_handling"] = {{"damp", 6}};
      Game g; play(g, rng, r, false, keys); g.rides->enter(g, 0);
      keys[SC(SDL_SCANCODE_W)] = 1, keys[SC(SDL_SCANCODE_A)] = 1, run(g, 3.0f), keys[SC(SDL_SCANCODE_W)] = keys[SC(SDL_SCANCODE_A)] = 0;
      float y = fabsf(g.rides->list[0].yaw); g.free_all(); return y;
    };
    float free_t = turn(false), heavy = turn(true);
    check(heavy < free_t * .6f && free_t > .3f, fmt("sim handling: three seconds of full lock turn the car %.2f rad, %.2f rad with the speed-sensitive steering", free_t, heavy));
  }
  { // social deduction
    json sd = {{"impostors", 1}, {"kill_every", 2}, {"seed", 5}};
    Game g; Ears2 e; play(g, rng, demo(tmpl, {{"social_deduction", sd}}), false, keys); e.hear(g);
    run(g, 2.1f);
    int alive = 0; for (auto& c : g.xk->crew) alive += c.alive;
    press(g, SC((SDL_Scancode)Game::dkey("accuse")));
    check(alive == 5 && e.n("crew_down/") == 1 && e.n("accuse/") == 1 && g.xk->caught + g.xk->wrong == 1, "social deduction: a crew member goes down on the timer, Keypad - puts the most suspect out (right or wrong is told)");
    Game h; play(h, rng, demo(tmpl, {{"social_deduction", sd}}), true), run(h, 12.0f);
    check(h.xk->caught + h.xk->wrong >= 1, "social deduction: the auto-player accuses once the clues point somewhere");
    g.free_all(), h.free_all();
  }
}
