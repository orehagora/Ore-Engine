// extras_h.h: --sim extras_h_checks (and the end of --sim checks). Each mechanic loads a record with ONLY its own key
// and is seen working in a running game; time is stepped, never waited for.
#include "extras_h.h"
#include "combat.h"
#include <SDL3/SDL_scancode.h>
using nlohmann::json;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);

static const float DT = 1.0f / 60;
static json demo(const json& tmpl, const json& extra) { // a 400 m floor, the goal reach_out away
  json r = {{"title", "EXTRAS H"}, {"prompt", "extras h check"}, {"genre", "Walking sim"}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]}, {"start", {0, 0.1, 0}}, {"goal", {0, 0, -390}}, {"fp", true},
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
struct Ears3 { std::vector<std::string> said; void hear(Game& g) { g.happened = [this](const std::string& e, const std::string& w) { said.push_back(e + "/" + w); }; }
  int n(const std::string& e) const { int c = 0; for (auto& s : said) c += s.rfind(e, 0) == 0; return c; } };

void extras_h_checks(const json& tmpl) {
  GodotRng rng(43);
  uint8_t keys[512] = {};
  using SC = SDL_Scancode;
  { Game g; play(g, rng, tmpl, false); check(!g.xh, "extras_h: a record without its keys has no Xh (old records unchanged)"); g.free_all(); }
  { // swinging
    json sw = {{"anchors", {{{"at", {0, 5, -3}}}}}};
    Game g; Ears3 e; play(g, rng, demo(tmpl, {{"swing", sw}}), false, keys); e.hear(g);
    g.yaw = 0, keys[SC((SDL_Scancode)Game::dkey("use"))] = 1;
    float worst = 0, reach_out = 0; glm::vec3 a(0, 5, -3);
    step(g, DT); float len = glm::length(g.player.position - a);
    for (int f = 0; f < 50; f++) step(g, DT), worst = std::max(worst, glm::length(g.player.position - a) - len), reach_out = std::max(reach_out, flat(g.player.position, glm::vec3(0, 0, 0)));
    glm::vec3 at_release = g.player.position; keys[SC((SDL_Scancode)Game::dkey("use"))] = 0;
    run(g, 0.4f);
    float carried = flat(g.player.position, at_release);
    check(g.xh->swings == 1 && worst < 0.3f && reach_out > 2.5f && carried > 0.8f && e.n("swing/release") == 1, fmt("swinging: held under an anchor the body is never %.2f m past its rope length and swings %.1f m out; let go it carries on %.1f m in 0.4 s", worst, reach_out, carried));
    Game h; play(h, rng, demo(tmpl, {{"swing", {{"anchors", {{{"at", {0, 6, -6}}}}}}}}), true);
    run(h, 3.0f);
    check(h.xh->swings >= 1, "swinging: the auto-player grabs an anchor that lies towards its goal");
    g.free_all(), h.free_all();
  }
  { // open world
    json ow = {{"landmarks", {{{"id", "tower"}, {"name", "TOWER"}, {"at", {0, -30}}}}}, {"bot_range", 50}};
    Game g; Ears3 e; play(g, rng, demo(tmpl, {{"open_world", ow}}), false); e.hear(g);
    run(g, 0.3f); bool none = g.xh->found.empty();
    g.player.position = glm::vec3(0, 0.1f, -20), step(g, DT);
    check(none && g.xh->found.count("tower") && g.flag("found_tower") && g.hud.find("TOWER") != std::string::npos && e.n("discover/tower") == 1, "open world: walking within a landmark's radius discovers it once (flag, text, event)");
    ow["landmarks"][0]["at"] = {30, -20};
    Game h; play(h, rng, demo(tmpl, {{"open_world", ow}}), true);
    run(h, 10.0f);
    check(h.xh->found.count("tower"), "open world: the auto-player detours to a landmark within its range");
    g.free_all(), h.free_all();
  }
  { // time rewind
    json rw = {{"secs", 5}, {"speed", 2}};
    Game g; Ears3 e; play(g, rng, demo(tmpl, {{"time_rewind", rw}, {"combat", combat()}}), false, keys); e.hear(g);
    for (int f = 0; f < 120; f++) { g.player.position = glm::vec3(f * 0.1f, 0.1f, 0); if (f == 60) g.arena->life.hp = 5; step(g, DT); }
    float x0 = g.player.position.x;
    keys[SC((SDL_Scancode)Game::dkey("rewind"))] = 1; run(g, 1.0f); keys[SC((SDL_Scancode)Game::dkey("rewind"))] = 0;
    check(x0 > 11 && g.player.position.x < x0 - 6 && g.xh->rewinds == 1 && e.n("rewind/start") == 1, fmt("time rewind: held, the body goes back along the last seconds (x %.1f -> %.1f)", x0, g.player.position.x));
    Game h; play(h, rng, demo(tmpl, {{"time_rewind", rw}, {"combat", combat()}}), true);
    run(h, 3.0f); h.arena->life.hp = 5; run(h, 1.0f);
    check(h.xh->rewinds >= 1 && h.arena->life.hp > 5, fmt("time rewind: the auto-player rewinds when its health is low (hp 5 -> %d)", h.arena->life.hp));
    g.free_all(), h.free_all();
  }
  { // single screen
    Game g; play(g, rng, demo(tmpl, {{"single_screen", {{"half", {10, 8}}, {"center", {0, 0}}}}}), false);
    g.player.position = glm::vec3(50, 0.1f, -50), step(g, DT);
    View v; v.proj = glm::perspective(1.0f, 1.5f, 0.1f, 100.0f); v.view = glm::lookAt(glm::vec3(5, 2, 5), glm::vec3(0, 0, -5), glm::vec3(0, 1, 0));
    g.xh->view(g, v);
    glm::vec3 eye = glm::vec3(glm::inverse(v.view)[3]);
    check(fabsf(g.player.position.x - 10) < 0.01f && fabsf(g.player.position.z + 8) < 0.01f && fabsf(eye.x) < 0.1f && fabsf(eye.z) < 0.1f && eye.y > 8, fmt("single screen: the body is stopped at the screen's edge and the camera hangs fixed %.1f m over its middle", eye.y));
    g.free_all();
  }
  { // ball rolling
    json br = {{"things", {{{"at", {0, -3}}, {"size", 1}}, {{"at", {0, -30}}, {"size", 4}}}}, {"bot_range", 25}};
    auto roll = [&](bool on) {
      json r = demo(tmpl, {}); if (on) r["ball_rolling"] = br;
      Game g; play(g, rng, r, false, keys); g.yaw = 0;
      keys[SC(SDL_SCANCODE_W)] = 1; run(g, 1.5f); keys[SC(SDL_SCANCODE_W)] = 0;
      float d = flat(g.player.position, glm::vec3(0)); int n = on ? g.xh->rolled : 0, left = on ? (int)std::count_if(g.xh->things.begin(), g.xh->things.end(), [](auto& t) { return !t.gone; }) : 0;
      g.free_all(); return std::make_tuple(d, n, left);
    };
    auto [off, n0, l0] = roll(false); auto [on, n1, l1] = roll(true);
    (void)n0, (void)l0;
    check(on > off * 1.15f && n1 == 1 && l1 == 1, fmt("ball rolling: the ball gathers speed (%.1f m in 1.5 s, %.1f without), picks up the small thing and leaves the too-big one", on, off));
    json bb = {{"things", {{{"at", {12, -8}}, {"size", 1}}}}, {"bot_range", 25}};
    Game h; play(h, rng, demo(tmpl, {{"ball_rolling", bb}}), true);
    run(h, 8.0f);
    check(h.xh->rolled == 1, "ball rolling: the auto-player rolls to a thing it can pick up");
    h.free_all();
  }
  { // one hit
    auto hurt = [&](bool on) {
      json r = demo(tmpl, {{"combat", combat()}}); if (on) r["one_hit"] = json::object();
      Game g; play(g, rng, r, false, keys); step(g, DT);
      g.arena->life.hurt(3), step(g, DT), step(g, DT);
      int hp = g.arena->life.hp; bool dead = g.arena->life.dead || g.arena->life.deaths > 0; g.free_all(); return std::make_pair(hp, dead);
    };
    auto [hp0, d0] = hurt(false); auto [hp1, d1] = hurt(true);
    check(!d0 && hp0 == 17 && d1, fmt("one hit: 3 damage leaves %d health without it, and is a death with it", hp0));
  }
  { // oxygen
    json ox = {{"secs", 5}, {"zones", {{{"at", {2, 0}}, {"r", 10}}}}, {"damage", 2}};
    Game g; Ears3 e; play(g, rng, demo(tmpl, {{"oxygen", ox}, {"combat", combat()}}), false); e.hear(g);
    run(g, 6.5f); double air = g.xh->air; int hp = g.arena->life.hp;
    g.player.position = glm::vec3(40, 0.1f, 0), run(g, 1.0f);
    check(air == 0 && hp < 20 && g.xh->gasps >= 1 && e.n("oxygen/out") == 1 && g.xh->air > 4.9, fmt("oxygen: in the airless zone the air runs out (hp 20 -> %d), outside it refills (%.1f of 5)", hp, g.xh->air));
    ox["secs"] = 8;
    Game h; play(h, rng, demo(tmpl, {{"oxygen", ox}, {"combat", combat()}}), true);
    run(h, 8.0f);
    check(flat(h.player.position, glm::vec3(2, 0, 0)) > 10 && h.arena->life.hp >= 18, "oxygen: the auto-player leaves the airless zone before the air is gone");
    g.free_all(), h.free_all();
  }
  { // auto fire
    Game g; Ears3 e; play(g, rng, demo(tmpl, {{"auto_fire", {{"range", 12}, {"damage", 2}}}, {"combat", combat(json::array({zombie(0, -7)}))}}), false); e.hear(g);
    MobP z = g.arena->mobs.live[0]; z->hp = 100; run(g, 1.0f);
    check(g.xh->shots >= 1 && z->hp < 100 && e.n("auto_fire/zombie") >= 1, fmt("auto-fire: with no button held the nearest hostile in range is hit (hp 100 -> %.1f, %d shots)", z->hp, g.xh->shots));
    g.free_all();
  }
  { // conveyors
    Game g; play(g, rng, demo(tmpl, {{"conveyors", {{"belts", {{{"at", {0, 0}}, {"size", {30, 4}}, {"dir", {1, 0}}, {"speed", 3}}}}}}}), false);
    run(g, 2.0f);
    check(g.player.position.x > 4.5f && g.player.position.x < 7.5f && fabsf(g.player.position.z) < 0.5f, fmt("conveyors: standing still on a 3 m/s belt the body is carried %.1f m in 2 s", g.player.position.x));
    g.free_all();
  }
  { // interiors
    json in = {{"buildings", {{{"id", "hut"}, {"name", "HUT"}, {"at", {0, -10}}, {"size", {6, 6}}}}}};
    Game g; Ears3 e; play(g, rng, demo(tmpl, {{"interiors", in}}), false); e.hear(g);
    step(g, DT); bool out = g.xh->inside.empty() && !g.flag("in_hut");
    g.player.position = glm::vec3(1, 0.1f, -10), step(g, DT); bool inn = g.flag("in_hut") && g.xh->inside == "hut";
    g.player.position = glm::vec3(9, 0.1f, -10), step(g, DT);
    check(out && inn && !g.flag("in_hut") && e.n("enter/hut") == 1 && e.n("exit/hut") == 1, "interiors: stepping into a building's footprint sets its flag (roof off the picture) and the enter event, leaving clears them");
    g.free_all();
  }
  { // aim down sights
    Game g; Ears3 e; play(g, rng, demo(tmpl, {{"ads", {{"zoom", 2}, {"slow", 0.5}, {"secs", 0.1}}}}), false, keys); e.hear(g);
    View v; v.proj = glm::perspective(1.0f, 1.5f, 0.1f, 100.0f); float p0 = v.proj[1][1];
    step(g, DT); View a = v; g.xh->view(g, a);
    keys[SC(g.key("ads"))] = 1; run(g, 0.3f);
    View b = v; g.xh->view(g, b);
    check(a.proj[1][1] == p0 && fabsf(b.proj[1][1] / p0 - 2) < 0.01f && fabsf(g.xh->speed() - 0.5f) < 0.01f && e.n("ads/on") == 1, fmt("aim down sights: held, the view narrows x%.2f and the walk slows to x%.2f", b.proj[1][1] / p0, g.xh->speed()));
    keys[SC(g.key("ads"))] = 0;
    Game h; play(h, rng, demo(tmpl, {{"ads", json::object()}, {"combat", combat(json::array({zombie(0, -15)}))}}), true); h.arena->mobs.live[0]->hp = 100;
    run(h, 0.5f);
    check(h.xh->ads > 0.9f, "aim down sights: the auto-player sights a hostile in range");
    g.free_all(), h.free_all();
  }
}
