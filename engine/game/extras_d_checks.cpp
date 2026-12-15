// extras_d.h: --sim extras_d_checks. Each mechanic loads a record with only its own key (plus the base it acts through:
// "combat" for health and creatures, "pack" for the wallet) and is watched in a running game. Time is stepped, never waited.
#include "extras_d.h"
#include "combat.h"
#include "pack.h"
#include <SDL3/SDL_scancode.h>
#include <filesystem>
#include <fstream>
using json = nlohmann::json;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);

static const float DT = 1.0f / 60;
static json box(json p, json s, const char* c = "#556655") { return {{"p", p}, {"s", s}, {"c", c}}; }
static json demo(const json& tmpl, const json& extra) { // an 80 m floor, a far goal, combat, the keys in `extra`
  json r = {{"title", "EXTRAS D CHECK"}, {"prompt", "extras d check"}, {"genre", "Walking sim"}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]}, {"start", {0, 0.1, 0}},
            {"goal", {0, 0, -210}}, {"fp", true}, {"combat", {{"health", 20}}}, {"items", json::array({box({0, -0.25, -100}, {80, 0.5, 240})})}};
  for (auto& [k, v] : extra.items()) r[k] = v;
  return r;
}
static void play(Game& g, GodotRng& rng, const json& rec, bool ai) {
  quiet(g, rng);
  g.ready();
  g.ai = ai;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, DT);
  if (!ai) g.menu_choose(0);
  for (int f = 0; f < 200 && g.state != "play"; f++) step(g, DT);
}
static void run(Game& g, float secs) { for (int f = 0; f < (int)roundf(secs * 60); f++) step(g, DT); }
static int count(const std::vector<std::string>& v, const std::string& e) { return (int)std::count(v.begin(), v.end(), e); }
static float flat(glm::vec3 a, glm::vec3 b) { return glm::length(glm::vec2(a.x - b.x, a.z - b.z)); }
// A game on `rec` with its events collected into `said` ("event/who").
struct Rig {
  Game g;
  GodotRng rng{41};
  std::vector<std::string> said;
  uint8_t keys[512] = {};
  Rig(const json& rec, bool ai = false) {
    play(g, rng, rec, ai);
    g.happened = [this](const std::string& e, const std::string& w) { said.push_back(e + "/" + w); };
    g.keys = keys;
    if (g.arena) g.arena->mobs._spawn_t = 1e9;
  }
  ~Rig() { g.free_all(); }
  Arena& A() { return *g.arena; }
  MobP mob(const char* kind, glm::vec3 at) { return A().mobs.spawn(kind, at); }
};

void extras_d_checks(const json& tmpl) {
  { // absent: nothing changes
    Rig r(demo(tmpl, json::object()));
    check(!r.g.xd, "extras_d: a record without any of its keys has no extras (old records unchanged)");
  }

  { // 46 shrinking-zone: the ring closes; outside hurts a second at a time (creatures too); the auto-player walks back in
    Rig r(demo(tmpl, {{"shrink_zone", {{"radius", 12}, {"min", 3}, {"secs", 10}, {"damage", 2}, {"center", {0, 0}}}}}));
    run(r.g, 11);
    ExtrasD& x = *r.g.xd;
    int hp = r.A().life.hp;
    check(fabsf(x.zr - 3) < 0.1f && r.g.flag("zone_shut") && count(r.said, "zone_shut/") == 1 && hp == 20, fmt("shrinking-zone: the ring closed from 12 m to %.1f m in 10 s (flag zone_shut, told once), the player at the centre keeps %d health", x.zr, hp));
    r.g.player.position = {8, 0.1f, 0};
    MobP z = r.mob("zombie", {-9, 0.1f, 0});
    z->hp = 100;
    run(r.g, 2.2f);
    check(r.A().life.hp <= 16 && count(r.said, "zone_out/") == 1 && z->hp < 100, fmt("shrinking-zone: outside the ring costs 2 health a second (%d left, told once), a creature outside is hurt too (%.0f of 100)", r.A().life.hp, z->hp));
    Rig b(demo(tmpl, {{"shrink_zone", {{"radius", 12}, {"min", 3}, {"secs", 1}, {"center", {0, 0}}}}}), true);
    b.g.player.position = {10, 0.1f, 0};
    run(b.g, 3);
    check(flat(b.g.player.position, {0, 0, 0}) < 8, fmt("shrinking-zone: the auto-player outside the ring walks back in (%.1f m from the centre after 3 s, was 10)", flat(b.g.player.position, {0, 0, 0})));
  }

  { // 47 arrest-jail: "wanted" and a cop's touch put the player in the cell; the key pays the bail, the auto-player does too, or the time is served
    json jail = {{"cell", {20, 0.1, 0}}, {"secs", 5}, {"bail", 10}, {"cops", {"zombie"}}};
    json pack = {{"slots", 12}, {"stack", 9}, {"money", 30}};
    {
      Rig r(demo(tmpl, {{"jail", jail}, {"pack", pack}}));
      r.mob("zombie", {1, 0.1f, 0})->hp = 100;
      run(r.g, 0.5f);
      check(!r.g.xd->jailed && count(r.said, "arrested/zombie") == 0, "arrest-jail: a cop beside a player who is not wanted arrests nobody");
      r.g.set_flag("wanted");
      run(r.g, 0.5f);
      bool jailed = r.g.xd->jailed && flat(r.g.player.position, {20, 0, 0}) < 2 && !r.g.flag("wanted") && r.g.flag("jailed");
      glm::vec3 at = r.g.player.position;
      r.keys[SDL_SCANCODE_W] = 1;
      run(r.g, 1);
      bool held = flat(r.g.player.position, at) < 0.2f; // W held: a cell does not walk
      r.keys[SDL_SCANCODE_W] = 0;
      r.keys[(SDL_Scancode)Game::dkey("bail")] = 1;
      run(r.g, 0.2f);
      check(jailed && held && !r.g.xd->jailed && r.g.pack->money == 20 && count(r.said, "bailed/") == 1 && count(r.said, "arrested/zombie") == 1,
            fmt("arrest-jail: wanted + a zombie's touch = arrested into the cell 20 m off (held: W does not walk); 7 pays the bail (wallet 30 to %.0f), set free", r.g.pack->money));
    }
    {
      Rig r(demo(tmpl, {{"jail", jail}, {"pack", pack}}), true);
      r.mob("zombie", {1, 0.1f, 0})->hp = 100;
      r.g.set_flag("wanted");
      run(r.g, 3);
      check(count(r.said, "arrested/zombie") == 1 && count(r.said, "bailed/") == 1 && r.g.pack->money == 20, "arrest-jail: the auto-player pays the bail itself a second after the cell door shuts");
    }
    {
      json broke = pack;
      broke["money"] = 0;
      Rig r(demo(tmpl, {{"jail", jail}, {"pack", broke}}));
      r.mob("zombie", {1, 0.1f, 0})->hp = 100;
      r.g.set_flag("wanted");
      run(r.g, 4.5f);
      bool still = r.g.xd->jailed;
      run(r.g, 1.5f);
      check(still && !r.g.xd->jailed && count(r.said, "released/") == 1 && count(r.said, "bailed/") == 0, "arrest-jail: with no money the 5 s are served (still jailed at 4.5 s, released by 6 s)");
    }
  }

  { // 48 high-score-stats: a table across runs, best first, kept to the top few, saved in a file
    std::filesystem::remove(user_file("high_scores.json"));
    Rig r(demo(tmpl, {{"title", "SCORE CHECK"}, {"high_scores", {{"keep", 3}, {"par", 60}}}}));
    int top = 0;
    for (int k : {2, 5, 1, 3}) {
      r.A().stats["killed"] = {{"boar", k}};
      r.g.happened("win", "");
      top = std::max(top, k);
    }
    json all;
    { std::ifstream f(user_file("high_scores.json")); f >> all; }
    json l = all["SCORE CHECK"];
    check(l.size() == 3 && l[0]["kills"] == 5 && l[1]["kills"] == 3 && l[2]["kills"] == 2 && count(r.said, "high_score/" + std::to_string(l[0]["score"].get<int>())) == 1,
          fmt("high-score-stats: four finished runs (kills 2, 5, 1, 3) leave the best three in the file, best first (%s); one new best told", l.dump().c_str()));
    r.g.happened("died", "");
    json again;
    { std::ifstream f2(user_file("high_scores.json")); f2 >> again; }
    check(again["SCORE CHECK"].size() == 3, "high-score-stats: a death adds its run to the table too, the table stays at its limit");
    std::filesystem::remove(user_file("high_scores.json"));
  }

  { // 49 cage-trap: holds the player (the use key struggles) or a creature, for a time
    json cage = {{"at", {0, 0.1, -3}}, {"r", 1.4}, {"secs", 4}};
    Rig r(demo(tmpl, {{"cages", {cage}}}));
    r.g.yaw = 0;
    r.keys[SDL_SCANCODE_W] = 1;
    run(r.g, 1.5f);
    glm::vec3 at = r.g.player.position;
    run(r.g, 1);
    bool held = flat(r.g.player.position, at) < 0.05f && count(r.said, "caged/player") == 1;
    int f = 0;
    for (; f < 600 && count(r.said, "freed/player") == 0; f++) r.keys[SDL_SCANCODE_E] = (f % 4) < 2, step(r.g, DT); // mashing E
    check(held && f < 120, fmt("cage-trap: walking into the cage holds the player (W held, no movement); mashing E frees them in %.1f s instead of 4", f / 60.0f));
    Rig m(demo(tmpl, {{"cages", {{{"at", {10, 0.1, 10}}, {"r", 1.4}, {"secs", 3}}}}}));
    MobP z = m.mob("zombie", {10.4f, 0.1f, 10});
    z->hp = 100;
    run(m.g, 2);
    bool pinned = flat(z->p, {10, 0, 10}) < 0.1f && count(m.said, "caged/zombie") == 1;
    run(m.g, 1.5f);
    check(pinned && count(m.said, "freed/zombie") == 1, "cage-trap: a creature that walks in is pinned for the 3 s, then freed (told caged and freed)");
  }

  { // 50 trade-routes: buy goods at one end, sell at the other, through the pack's wallet and bag; the auto-player hauls
    json route = {{"from", {0, 0.1, -6}}, {"to", {0, 0.1, -16}}, {"good", "grain"}, {"buy", 3}, {"sell", 9}, {"n", 5}, {"r", 2}, {"trips", 1}};
    json pack = {{"slots", 12}, {"stack", 9}, {"money", 20}};
    Rig r(demo(tmpl, {{"routes", {route}}, {"pack", pack}}));
    r.g.player.position = {0, 0.1f, -6};
    run(r.g, 0.2f);
    bool bought = r.g.pack->count("grain") == 5 && r.g.pack->money == 5;
    r.g.player.position = {0, 0.1f, -16};
    run(r.g, 0.2f);
    check(bought && r.g.pack->count("grain") == 0 && r.g.pack->money == 50 && count(r.said, "route_sold/grain") == 1, fmt("trade-routes: 5 grain bought at the depot (wallet 20 to 5), sold at the market for 9 each (wallet %.0f)", r.g.pack->money));
    Rig b(demo(tmpl, {{"routes", {route}}, {"pack", pack}}), true);
    int f = 0;
    for (; f < 60 * 40 && count(b.said, "route_sold/grain") == 0; f++) step(b.g, DT);
    check(count(b.said, "route_sold/grain") == 1 && b.g.pack->money == 50, fmt("trade-routes: the auto-player walks to the depot, buys, carries it to the market and sells (profit 30) in %.1f s", f / 60.0f));
  }

  { // 51 body-temperature: cold builds from the weather, slows and hurts; gear and a warm place cure it; the auto-player seeks the warmth
    json T = {{"ambient", -20}, {"comfort", 20}, {"rate", 0.2}, {"gear", {{"coat", 40}}}, {"zones", {{{"at", {15, 0.1, 0}}, {"r", 3}, {"temp", 40}}}}};
    Rig r(demo(tmpl, {{"temperature", T}, {"pack", {{"slots", 12}, {"stack", 9}}}}));
    r.g.yaw = 0;
    r.keys[SDL_SCANCODE_W] = 1;
    float a = r.g.player.position.z;
    run(r.g, 1);
    float warm = a - r.g.player.position.z;
    run(r.g, 7);
    a = r.g.player.position.z;
    run(r.g, 1);
    float cold = a - r.g.player.position.z;
    r.keys[SDL_SCANCODE_W] = 0;
    check(r.g.xd->heat == "cold" && count(r.said, "cold/") == 1 && r.A().life.hp < 20 && cold < warm * 0.8f,
          fmt("body-temperature: at -20 the body falls to %.1f (told cold once), walking slows (%.2f m/s, warm %.2f) and health drops (%d)", r.g.xd->body, cold, warm, r.A().life.hp));
    r.g.pack->add("coat", 1);
    run(r.g, 25);
    check(r.g.xd->heat.empty() && r.g.xd->body > 33, fmt("body-temperature: a coat in the bag (+40) warms the body back to %.1f", r.g.xd->body));
    Rig b(demo(tmpl, {{"temperature", T}, {"pack", {{"slots", 12}, {"stack", 9}}}}), true);
    run(b.g, 14);
    check(b.g.player.position.x > 5, fmt("body-temperature: the cold auto-player heads for the warm spot (x %.1f, spot at 15)", b.g.player.position.x));
  }

  { // 52 jamming: creatures inside a jammer cannot attack or follow; "jam" starts the carried one for a time
    Rig c(demo(tmpl, {{"jammers", json::array()}, {"jammer", {{"r", 8}, {"secs", 4}, {"cooldown", 6}}}}));
    c.mob("zombie", {1.5f, 0.1f, 0})->hp = 100;
    run(c.g, 4);
    int free_hp = c.A().life.hp;
    Rig r(demo(tmpl, {{"jammers", json::array({{{"at", {0, 0.1, 0}}, {"r", 8}}})}}));
    r.mob("zombie", {6.5f, 0.1f, 0})->hp = 100; // walks up from outside the ring of 8 m
    run(r.g, 6);
    check(free_hp < 20 && r.A().life.hp == 20, fmt("jamming: the same zombie beside the player hurts them without a jammer (%d of 20 left) and not inside one (%d)", free_hp, r.A().life.hp));
    Rig d(demo(tmpl, {{"jammer", {{"r", 8}, {"secs", 2}, {"cooldown", 6}}}}));
    d.g.happened("jam", "");
    d.mob("zombie", {6.5f, 0.1f, 0})->hp = 100;
    bool on = d.g.xd->jams.size() == 1;
    run(d.g, 1.5f);
    int hp = d.A().life.hp;
    run(d.g, 1);
    check(on && hp == 20 && d.g.xd->jams.empty(), fmt("jamming: the event \"jam\" starts the carried jammer at the player: safe while it runs (%d), gone after its 2 s", hp));
    Rig b(demo(tmpl, {{"jammer", {{"r", 8}, {"secs", 3}, {"cooldown", 6}}}}), true);
    b.mob("zombie", {3, 0.1f, 0})->hp = 100;
    run(b.g, 1);
    check(count(b.said, "jam/") >= 1, "jamming: the auto-player switches its jammer on when a hostile creature is within 6 m");
  }

  { // 53 reputation-karma: choices move a score; its thresholds set the flags that gate talk, triggers and endings
    Rig r(demo(tmpl, {{"karma", {{"events", {{"killed", -1}, {"helped", 2}, {"killed:villager", -3}}}}}}));
    r.g.happened("helped", ""), r.g.happened("helped", "");
    bool good = r.g.flag("karma_good") && r.g.xd->karma == 4;
    r.g.happened("killed", "villager");
    bool mid = !r.g.flag("karma_good") && !r.g.flag("karma_bad") && r.g.xd->karma == 1;
    r.g.happened("killed", "villager"), r.g.happened("killed", "villager");
    check(good && mid && r.g.flag("karma_bad") && r.g.xd->karma == -5 && count(r.said, "karma_good/") == 1 && count(r.said, "karma_bad/") == 1,
          fmt("reputation-karma: two good deeds make karma %d (flag karma_good), a killed villager (-3) takes it off, three make it %d (flag karma_bad); each told once", 4, r.g.xd->karma));
  }

  { // 54 starting-loadout: a set bag and wallet when the run begins, once
    Rig r(demo(tmpl, {{"loadout", {{"items", {{"sword", 1}, {"apple", 3}}}, {"money", 50}, {"hp", 30}}}, {"pack", {{"slots", 12}, {"stack", 9}}}}));
    check(r.g.pack->count("sword") == 1 && r.g.pack->count("apple") == 3 && r.g.pack->money == 50 && r.A().life.max_hp == 30 && count(r.said, "loadout/") == 0,
          fmt("starting-loadout: the run starts with the sword, 3 apples, %.0f in the wallet and 30 health", r.g.pack->money));
    ExtrasD::setup(r.g);
    check(r.g.pack->count("apple") == 3, "starting-loadout: a bag that already holds things is not given the kit again");
  }

  { // 55 surface-gels: patches that speed, stick or bounce; a thrown gel lands ahead; the auto-player throws too
    json gels = {{{"kind", "speed"}, {"at", {0, 0.1, -3}}, {"r", 3}}, {{"kind", "stick"}, {"at", {0, 0.1, -30}}, {"r", 3}}, {{"kind", "bounce"}, {"at", {20, 0.1, 0}}, {"r", 3}}};
    Rig r(demo(tmpl, {{"gels", gels}}));
    r.g.yaw = 0;
    auto walk = [&](glm::vec3 at) { r.g.player.position = at; r.g.player.velocity = glm::vec3(0); run(r.g, 0.2f); r.keys[SDL_SCANCODE_W] = 1; float a = r.g.player.position.z; run(r.g, 0.6f); r.keys[SDL_SCANCODE_W] = 0; return (a - r.g.player.position.z) / 0.6f; };
    float fast = walk({0, 0.1f, -1}), slow = walk({0, 0.1f, -28}), plain = walk({0, 0.1f, -60});
    check(fast > plain * 1.4f && slow < plain * 0.6f, fmt("surface-gels: the speed gel walks at %.1f m/s, the stick gel at %.1f, bare floor %.1f", fast, slow, plain));
    r.g.player.position = {20, 0.1f, 0};
    float top = 0;
    for (int f = 0; f < 40; f++) step(r.g, DT), top = std::max(top, r.g.player.position.y);
    check(top > 1.0f && count(r.said, "gel_bounce/") >= 1, fmt("surface-gels: landing on the bounce gel throws the player up (%.1f m)", top));
    Rig t(demo(tmpl, {{"gel", {{"kind", "speed"}, {"every", 2}}}}));
    t.keys[(SDL_Scancode)Game::dkey("gel")] = 1;
    run(t.g, 0.2f);
    float away = t.g.xd->gels.empty() ? -1 : flat(t.g.xd->gels[0].at, t.g.player.position);
    check(t.g.xd->gels.size() == 1 && away > 3 && away < 5 && count(t.said, "gel_thrown/speed") == 1, fmt("surface-gels: key 0 throws a gel %.1f m ahead (once; the next waits its 2 s)", away));
    Rig b(demo(tmpl, {{"gel", {{"kind", "speed"}, {"every", 2}}}}), true);
    run(b.g, 1);
    check(count(b.said, "gel_thrown/speed") >= 1, "surface-gels: the auto-player throws gels as it walks");
  }

  { // 56 boomerang: out, hurting what it passes, and back to the thrower's hand
    json bm = {{"damage", 3}, {"range", 8}, {"speed", 20}, {"cooldown", 1}};
    Rig r(demo(tmpl, {{"boomerang", bm}}));
    r.g.yaw = 0;
    MobP z = r.mob("zombie", {0, 0.1f, -5});
    z->hp = 30;
    r.keys[(SDL_Scancode)Game::dkey("boomerang")] = 1;
    run(r.g, 0.1f);
    r.keys[(SDL_Scancode)Game::dkey("boomerang")] = 0;
    bool flying = r.g.xd->boom;
    run(r.g, 2);
    check(flying && count(r.said, "boomerang_hit/zombie") >= 1 && z->hp < 30 && !r.g.xd->boom && count(r.said, "boomerang_caught/") == 1,
          fmt("boomerang: 9 throws it 8 m ahead, it hurts the zombie in its path (hit %d times, %.0f of 30 left), returns and is caught", count(r.said, "boomerang_hit/zombie"), z->hp));
    Rig b(demo(tmpl, {{"boomerang", bm}}), true);
    MobP zb = b.mob("zombie", {0, 0.1f, -5});
    zb->hp = 30;
    run(b.g, 2);
    check(count(b.said, "boomerang_hit/zombie") >= 1, "boomerang: the auto-player throws it at a hostile creature within range");
  }

  { // 57 faction-infighting: creatures of different factions fight each other; one faction does not
    json F = {{"factions", {{"zombie", "red"}, {"skeleton_warrior", "blue"}}}, {"range", 6}, {"damage", 2}, {"every", 0.5}};
    Rig r(demo(tmpl, {{"infighting", F}}));
    r.g.player.position = {0, 0.1f, 0};
    MobP a = r.mob("zombie", {30, 0.1f, -40}), b = r.mob("skeleton_warrior", {32, 0.1f, -40});
    a->hp = b->hp = 50;
    run(r.g, 4);
    Rig c(demo(tmpl, {{"infighting", F}}));
    MobP a2 = c.mob("zombie", {30, 0.1f, -40}), b2 = c.mob("zombie", {32, 0.1f, -40});
    a2->hp = b2->hp = 50;
    run(c.g, 4);
    check(a->hp < 50 && b->hp < 50 && count(r.said, "infighting/zombie/skeleton_warrior") >= 1 && a2->hp == 50 && b2->hp == 50,
          fmt("faction-infighting: a red zombie and a blue skeleton 2 m apart hurt each other (%.0f and %.0f of 50); two reds do not (%.0f, %.0f)", a->hp, b->hp, a2->hp, b2->hp));
  }

  { // 58 killstreaks: a reward at a count of kills without dying; dying starts the count again
    Rig r(demo(tmpl, {{"killstreaks", {{"at", {{"2", {{"say", "DOUBLE"}, {"heal", 5}, {"money", 10}}}}}}}, {"pack", {{"slots", 12}, {"stack", 9}}}}));
    r.A().life.hp = 10;
    for (int i = 0; i < 2; i++) {
      MobP m = r.mob("boar", {20.0f + i * 3, 0.1f, -30});
      r.A().mobs.hurt(m, 999, r.g.player.position);
      run(r.g, 0.1f);
    }
    check(r.g.xd->streak == 2 && r.A().life.hp == 15 && r.g.pack->money == 10 && count(r.said, "killstreak/2") == 1, fmt("killstreaks: two kills in a row give the reward (health 10 to %d, +10 money, told once)", r.A().life.hp));
    r.A().life.hurt(999);
    run(r.g, 0.2f);
    check(r.g.xd->streak == 0, "killstreaks: dying starts the count at nothing");
  }

  { // 59 emotes-gestures: a key plays the next gesture clip, standing still; the auto-player gestures when idle for a while
    json E = {{"dance", {{"clip", "cheer"}, {"secs", 0.8}}}, {"wave", {{"clip", "wave"}, {"secs", 1.2}}}};
    Rig r(demo(tmpl, {{"emotes", E}}));
    r.g.yaw = 0;
    r.keys[(SDL_Scancode)Game::dkey("emote")] = 1;
    run(r.g, 0.1f);
    r.keys[(SDL_Scancode)Game::dkey("emote")] = 0;
    r.keys[SDL_SCANCODE_W] = 1;
    glm::vec3 at = r.g.player.position;
    run(r.g, 0.3f);
    bool still = flat(r.g.player.position, at) < 0.05f && r.g.body.clip == "cheer" && r.g.flag("emoting");
    run(r.g, 1);
    check(still && count(r.said, "emote/dance") == 1 && !r.g.flag("emoting") && flat(r.g.player.position, at) > 0.5f,
          "emotes-gestures: 8 plays \"dance\" (the cheer clip) with W held and no walking, then the walk goes on");
    r.keys[SDL_SCANCODE_W] = 0;
    r.keys[(SDL_Scancode)Game::dkey("emote")] = 1;
    run(r.g, 0.1f);
    check(count(r.said, "emote/wave") == 1, "emotes-gestures: the next press plays the next gesture (wave)");
    Rig b(demo(tmpl, {{"emotes", E}}), true);
    run(b.g, 9);
    check(count(b.said, "emote/dance") >= 1, "emotes-gestures: the auto-player gestures after 6 s");
  }

  { // 60 tutorial-prompts: one hint at a time, ticked off by walking, an event or time; the auto-player is not stuck on one
    json T = {{{"say", "Walk with W"}, {"moved", 3}}, {{"say", "Hit with F"}, {"event", "hit"}}, {{"say", "Look around"}, {"secs", 2}}};
    Rig r(demo(tmpl, {{"tutorial", T}}));
    r.g.yaw = 0;
    run(r.g, 2);
    check(r.g.xd->step == 0 && count(r.said, "tutorial_done/0") == 0, "tutorial-prompts: standing still does not tick the walking hint");
    r.keys[SDL_SCANCODE_W] = 1;
    run(r.g, 1.2f);
    r.keys[SDL_SCANCODE_W] = 0;
    bool first = count(r.said, "tutorial_done/0") == 1 && r.g.xd->step == 1;
    r.g.happened("hit", "");
    run(r.g, 0.1f);
    run(r.g, 2.2f);
    check(first && count(r.said, "tutorial_done/1") == 1 && count(r.said, "tutorial_done/2") == 1 && r.g.flag("tutorial_complete") && count(r.said, "tutorial_complete/") == 1,
          "tutorial-prompts: walking 3 m, then the \"hit\" event, then 2 s tick the three hints off in order; tutorial_complete told once");
    Rig b(demo(tmpl, {{"tutorial", T}}), true);
    run(b.g, 40);
    check(b.g.flag("tutorial_complete"), "tutorial-prompts: the auto-player gets through all hints (the event hint gives way after 15 s)");
  }
}
