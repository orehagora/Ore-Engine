// --sim spoils_checks (and the end of --sim checks): the fixed-level combat spoils of 30 Nov 2026 (job A of the
// "ratchet and clank" level test): drop tables that fly out and are pulled in, breakable containers (a hit, a swing, a
// shot, a blast), creatures in a look of their own, vendor stock (a gun, ammo, health, weapon levels) and the
// auto-player using them. Time is stepped, never waited for.
#include "combat.h"
#include "game.h"
#include "guns.h"
#include "melee.h"
#include "pack.h"
#include "physics.h"
#include <SDL3/SDL_scancode.h>
using nlohmann::json;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
void sim_achievements(Game& g, json& earned, const double& t);

static const float DT = 1.0f / 60;
static const char* CRATE = "res://assets/level/c_crate/c_crate.glb";
static const char* ROBOT = "res://assets/enemies/robot_guard/robot_guard.glb";

static json demo(const json& tmpl) { // a 40 m floor (top at 0), three containers, a vendor at (8, 8)
  json items = {{{"p", {0, -0.25, 0}}, {"s", {40, 0.5, 40}}, {"c", "#556655"}},
                {{"kind", "breakable"}, {"id", "crate1"}, {"glb", CRATE}, {"p", {3, 0, -3}}, {"drops", {{"money", 4, 4}}}},
                {{"kind", "breakable"}, {"id", "crate2"}, {"glb", CRATE}, {"p", {-3, 0, -3}}, {"drops", {{"money", 3, 3}}}},
                {{"kind", "breakable"}, {"id", "jar1"}, {"glb", "res://assets/level/c_jar/c_jar.glb"}, {"p", {0, 0, -6}}, {"drops", {{"money", 2, 2}}}}};
  json pack = {{"money", 0}, {"money_name", "BOLTS"}, {"hud", true},
               {"items", {{"scatter_gun", {{"gun", "scatter"}, {"ammo", {{"shells", 6}}}, {"price", 5}}}, {"rounds", {{"ammo", {{"heavy", 30}}}, {"price", 2}}},
                          {"nanotech", {{"max_health", 10}, {"price", 3}}}, {"gold", {{"upgrade", "repeater"}, {"price", 4}}}}},
               {"shops", {{"vendor", {{"name", "VENDOR"}, {"at", {8, 8}}, {"reach", 2.5}, {"sells", {"scatter_gun", "rounds", "nanotech", "gold"}}}}}}};
  return {{"title", "SPOILS CHECK"}, {"prompt", "spoils check"}, {"genre", "Walking sim"}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]}, {"fp", true},
          {"start", {0, 0.1, 0}}, {"items", items}, {"pack", pack},
          {"combat", {{"health", 20}, {"hit", {{"damage", 5}, {"reach", 2.2}, {"every", 0.45}}}, {"drops", {{"any", {{"money", 3, 3}}}}},
                      {"drop_models", {{"money", "res://assets/pickups/pk_token/pk_token.glb"}}}, {"magnet", 3}}},
          {"guns", {{"carry", {"sidearm", "repeater"}}, {"ammo", {{"light", 60}, {"heavy", 30}}}, {"levels", {{"repeater", {{{"kills", 2}, {"dmg", 6}}, {{"dmg", 8}}}}}}}}};
}

static void play(Game& g, GodotRng& rng, const json& rec, bool ai, uint8_t* keys = nullptr) {
  quiet(g, rng);
  g.ready();
  g.ai = ai;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, DT);
  if (!ai) g.menu_choose(0);
  if (keys) g.keys = keys;
}

static int broken(const Game& g) {
  int n = 0;
  for (auto& b : g.phys->bodies) n += b.broken;
  return n;
}

static json row(const Game& g, const std::string& item) {
  for (auto& r : g.pack->rows("vendor"))
    if (r["make"] == item) return r;
  return nullptr;
}

void spoils_checks(const json& tmpl) {
  GodotRng rng(13);
  uint8_t keys[512] = {};
  {
    Game g;
    auto rec = demo(tmpl);
    rec["ranged_enemies"] = {{"range_guard", {{"model", "blocky_human"}, {"at", {0, 0.1, -9}},
                                            {"health", 13}, {"speed", 2}, {"range", {8, 12}},
                                            {"notice_range", 30}, {"fire_range", 14},
                                            {"reload", 2.5}, {"bolt_speed", 9}, {"ranged_los", true}}}};
    play(g, rng, rec, false, keys);
    step(g, DT);
    auto& mobs = g.arena->mobs;
    auto it = std::find_if(mobs.live.begin(), mobs.live.end(), [](const MobP& actor) { return actor->name == "range_guard"; });
    if (it == mobs.live.end()) {
      check(false, "ranged enemy: a configured actor is placed");
    } else {
      const auto enemy = *it;
      const bool fired_slowly = !mobs.bolts.empty() && std::abs(glm::length(mobs.bolts.front().v) - 9) < 0.2f;
      g.player.position = {0, 0.1f, -7};
      step(g, DT);
      const bool retreated = enemy->dir.z < -0.5f;
      mobs.bolts.clear();
      enemy->cool = 0;
      g.player.position = {0, 0.1f, 9};
      step(g, DT);
      check(fired_slowly && retreated && enemy->dir.z > 0.5f && mobs.bolts.empty() &&
            enemy->k().value("path", "") == "builtin:blocky_human",
            "ranged enemy: placeholder retreats, fires at the configured speed and holds fire out of range");
    }
    g.free_all();
  }
  {
    Game g;
    auto rec = demo(tmpl);
    rec["player"] = "res://assets/actors/missing-test-model.glb";
    rec["combat"]["kinds"]["placeholder_guard"] = {{"model", "missing-test-model"}, {"behaviour", "hostile"},
        {"health", 13}, {"damage", 3}, {"speed", 3}, {"h", 1.7}, {"r", 0.3}, {"spawn", "none"}};
    play(g, rng, rec, false, keys);
    check(!g.body.model.nodes.empty(), "missing player model uses the cadet placeholder");
    auto guard = g.arena->mobs.spawn("placeholder_guard", {0, 0.1f, -3});
    const auto start = guard ? guard->p : glm::vec3(0);
    for (int frame = 0; frame < 80; ++frame) step(g, DT);
    check(guard && guard->k().value("path", "") == "builtin:blocky_human" && guard->hp == 13 &&
          g.arena->mobs.hostile(*guard) && glm::distance(start, guard->p) > 0.2f,
          "placeholder enemy keeps its configured health and chases the player");
    g.free_all();
  }
  { // a level's breakable pieces are physics bodies; the bare hit breaks one, its bolts fly out, land, are pulled in and paid
    Game g;
    play(g, rng, demo(tmpl), false, keys);
    bool bodies = g.phys && g.phys->bodies.size() == 3 && g.phys->bodies[0].hp == 1 && g.phys->bodies[0].abs && !g.level.items[0].visible;
    g.player.position = glm::vec3(3, 0.1f, -0.8f), g.yaw = 0;
    step(g, DT);
    keys[SDL_SCANCODE_F] = 1, step(g, DT), keys[SDL_SCANCODE_F] = 0;
    size_t flying = 0;
    for (auto& d : g.arena->drops) flying += d.v != glm::vec3(0) && d.item == "money";
    float low = 9;
    g.player.position = glm::vec3(-6, 0.1f, 6); // away, so the landing is seen before the magnet
    for (int f = 0; f < 110; f++) { // up, out and down: none sinks under the floor
      step(g, DT);
      for (auto& d : g.arena->drops) low = std::min(low, d.at.y);
    }
    bool landed = !g.arena->drops.empty();
    for (auto& d : g.arena->drops) landed &= d.v == glm::vec3(0) && fabsf(d.at.y - 0.2f) < 0.05f;
    glm::vec3 at = g.arena->drops.empty() ? glm::vec3(0) : g.arena->drops[0].at;
    g.player.position = at + glm::vec3(2.6f, -0.1f, 0); // in the magnet's 3 m, out of the 1.6 m reach
    for (int f = 0; f < 120 && !g.arena->drops.empty(); f++) step(g, DT);
    for (int f = 0; f < 120 && !g.arena->drops.empty(); f++) g.player.position = g.arena->drops[0].at - glm::vec3(0, 0.1f, 0), step(g, DT);
    check(bodies && g.phys->bodies[0].broken && broken(g) == 1 && flying == 4 && low > 0.1f && landed && g.arena->drops.empty() && g.pack->money == 4 &&
              g.arena->stats["got"]["money"] == 4,
          fmt("spoils: a breakable piece is a physics body (its world model hidden); the bare hit breaks crate1, its 4 bolts fly out in %zu pieces "
              "(lowest %.2f m), land on the floor, the magnet pulls them in, the wallet holds %.0f", flying, low, g.pack->money));
    g.free_all();
  }
  { // a melee swing breaks one, a player's shot another, a blast the third
    Game g;
    json rec = demo(tmpl);
    rec["melee"] = {{"weapon", "sword"}};
    play(g, rng, rec, false, keys);
    bool model = g.arena->melee && g.arena->melee->weapon.model;
    g.player.position = glm::vec3(-3, 0.1f, -1.5f), g.yaw = 0;
    step(g, DT);
    keys[SDL_SCANCODE_F] = 1, step(g, DT), keys[SDL_SCANCODE_F] = 0;
    for (int f = 0; f < 40; f++) step(g, DT);
    bool swung = g.phys->bodies[1].broken;
    glm::vec3 from(0, 1.5f, -2), to = g.phys->bodies[2].p;
    g.guns->trace(g.guns->kinds["sidearm"], from, glm::normalize(to - from), nullptr, 1, true);
    bool shot = g.phys->bodies[2].broken;
    g.phys->setup(&g); // all whole again
    g.guns->_explode(g.guns->kinds["frag"] , glm::vec3(0, 0.5f, -4.5f), nullptr);
    check(model && swung && shot && broken(g) == 3, fmt("spoils: the sword (its model %s) swing breaks crate2, a sidearm shot the jar, a frag's blast all three (%d)", model ? "read" : "missing", broken(g)));
    g.free_all();
  }
  { // creatures in a look of their own: a record's place and a level's creature piece; a live rebuild keeps it
    Game g;
    json rec = demo(tmpl);
    rec["combat"]["place"] = {{{"kind", "zombie"}, {"at", {0, 0.1, -14}}, {"model", ROBOT}, {"tint", "#8a96a6"}}};
    rec["items"].push_back({{"kind", "creature"}, {"id", "c9"}, {"creature", "zombie"}, {"model", ROBOT}, {"p", {6, 0.1, -14}}});
    play(g, rng, rec, false, keys);
    int dressed = 0;
    for (auto& c : g.arena->mobs.live) dressed += c->name == "zombie" && c->look.value("model", "") == ROBOT && c->scale.y < 1.0f;
    json saved = g.save();
    Game h;
    play(h, rng, rec, false);
    h.load(saved);
    int kept = 0;
    for (auto& c : h.arena->mobs.live) kept += c->look.value("model", "") == ROBOT;
    check(dressed == 2 && kept == 2, fmt("spoils: two dusk walkers placed in the robot look keep their kind (dressed %d, scaled to its height); a live rebuild keeps the look (%d)", dressed, kept));
    h.free_all(), g.free_all();
  }
  { // vendor stock: a gun joins the carried ones (once), ammo fills, health rises, the repeater levels up; a rebuild keeps them
    Game g;
    play(g, rng, demo(tmpl), false, keys);
    g.pack->money = 100;
    Guns& gs = *g.guns;
    bool gun = g.pack->trade(g, row(g, "scatter_gun")) && std::count(gs.carry.begin(), gs.carry.end(), "scatter") == 1 && gs.ammo["shells"] == 6 && g.pack->count("scatter_gun") == 0;
    std::string owned = g.pack->lacks(row(g, "scatter_gun"));
    bool ammo = g.pack->trade(g, row(g, "rounds")) && gs.ammo["heavy"] == 60;
    bool health = g.pack->trade(g, row(g, "nanotech")) && g.arena->life.max_hp == 30;
    float d1 = gs.kinds["repeater"].dmg;
    g.pack->trade(g, row(g, "gold"));
    float d2 = gs.kinds["repeater"].dmg;
    g.pack->trade(g, row(g, "gold"));
    std::string top = g.pack->lacks(row(g, "gold"));
    json saved = g.save();
    Game h;
    play(h, rng, demo(tmpl), false);
    h.load(saved);
    check(gun && owned == "owned" && ammo && health && d1 == 3 && d2 == 6 && gs.kinds["repeater"].dmg == 8 && gs.level["repeater"] == 3 && top == "top level" && g.pack->money == 100 - 5 - 2 - 3 - 8 &&
              h.guns->kinds["repeater"].dmg == 8 && h.guns->level["repeater"] == 3 && h.arena->life.max_hp == 30 && std::count(h.guns->carry.begin(), h.guns->carry.end(), "scatter") == 1,
          fmt("spoils: the vendor's scatter joins the guns (then \"%s\"), rounds fill to %d, nanotech makes 30 health, two gold upgrades take the repeater %.0f -> %.0f -> %.0f "
              "(then \"%s\"); a live rebuild keeps level %d and 30 health", owned.c_str(), gs.ammo["heavy"], d1, d2, gs.kinds["repeater"].dmg, top.c_str(), h.guns->level["repeater"]));
    h.free_all();
    Game k; // the repeater levels from use: two kills with it
    json rec = demo(tmpl);
    rec["combat"]["place"] = {{{"kind", "zombie"}, {"at", {0, 0.1, -14}}}, {{"kind", "zombie"}, {"at", {4, 0.1, -14}}}};
    play(k, rng, rec, false, keys);
    std::vector<std::string> said;
    k.happened = [&](const std::string& e, const std::string& w) { if (e == "gun_level") said.push_back(w); };
    for (auto c : std::vector<MobP>(k.arena->mobs.live)) k.guns->hurt_at(k.guns->kinds["repeater"], c, c->p + glm::vec3(0, 0.8f, 0), k.player.position, 99, false, true);
    check(k.guns->level["repeater"] == 2 && k.guns->kinds["repeater"].dmg == 6 && said.size() == 1, fmt("spoils: two kills with the repeater raise it to level %d (dmg %.0f, gun_level told %zu)", k.guns->level["repeater"], k.guns->kinds["repeater"].dmg, said.size()));
    k.free_all(), g.free_all();
  }
  { // the auto-player: bolts wanted, it breaks the containers and picks the bolts up, then buys nanotech at the vendor
    Game g;
    json rec = demo(tmpl);
    rec["achievements"] = {{{"id", "bolts"}, {"name", "Bolts"}, {"at", "/got/money"}, {"n", 9}, {"plan", "break containers for bolts"}},
                           {{"id", "nano"}, {"name", "Nano"}, {"at", "/ev/bought/nanotech"}, {"n", 1}, {"plan", "buy nanotech"}}};
    play(g, rng, rec, true);
    json earned = json::array();
    double now = 0;
    sim_achievements(g, earned, now);
    bool broke = false, picked = false, vendor = false;
    for (int f = 0; f < 60 * 90 && earned.size() < 2; f++) {
      step(g, DT), now = f / 60.0;
      if (g.state != "play" || f % 15) continue;
      std::string p = g.plan();
      broke |= p.find("break it") != std::string::npos, picked |= p.find("pick up the BOLTS") != std::string::npos, vendor |= p.find("walk to the vendor") != std::string::npos;
    }
    check(earned.size() == 2 && earned[0]["id"] == "bolts" && earned[1]["id"] == "nano" && broke && picked && vendor && g.arena->life.max_hp == 30,
          fmt("spoils: the auto-player breaks the containers (plan said so: %d), picks up the bolts (%d), earns Bolts and walks to the vendor (%d) for Nano at %.0f s (%s, %d most health)",
              broke, picked, vendor, now, earned.dump().c_str(), g.arena->life.max_hp));
    g.free_all();
  }
}
