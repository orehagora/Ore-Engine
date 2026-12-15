// standin.h: --sim standin_checks (and the end of --sim checks). Each mechanic loads a flat test level with ONLY its own
// keys (plus what it needs) and is seen working in a running game, by a key press or the auto-player; time is stepped.
#include "standin.h"
#include "combat.h"
#include "extras_c.h"
#include "extras_f.h"
#include "pack.h"
#include "physics.h"
#include "pieces.h"
#include "progress.h"
#include "race.h"
#include "squad.h"
#include "ui_kit.h"
#include "vehicle.h"
#include <SDL3/SDL_scancode.h>
using nlohmann::json;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);

static const float DT = 1.0f / 60;
static json demo(const json& tmpl, const json& extra) {
  json r = {{"title", "STAND IN"}, {"prompt", "standin check"}, {"genre", "Walking sim"}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]}, {"start", {0, 0.1, 0}}, {"goal", {0, 0, -390}}, {"fp", true},
            {"items", {{{"p", {0, -0.25, 0}}, {"s", {400, 0.5, 400}}, {"c", "#556655"}}}}};
  for (auto& [k, v] : extra.items())
    if (k == "items") for (auto& it : v) r["items"].push_back(it);
    else r[k] = v;
  return r;
}
static json combat(json place = json::array(), int hp = 20) { return {{"health", hp}, {"hit", {{"damage", 5}, {"reach", 2.2}, {"every", 0.45}}}, {"place", place}}; }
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
static void at(Game& g, glm::vec3 p) { g.player.position = p, g.player.velocity = glm::vec3(0); }
static void press(Game& g, uint8_t* keys, SDL_Scancode k) { keys[k] = 1, step(g, DT), keys[k] = 0, step(g, DT); }
struct Ears4 { std::vector<std::string> said; void hear(Game& g) { g.happened = [this](const std::string& e, const std::string& w) { said.push_back(e + "/" + w); }; }
  int n(const std::string& e) const { int c = 0; for (auto& s : said) c += s.rfind(e, 0) == 0; return c; } };
static float drive(Game& g, uint8_t* keys, int i, float secs) { // in ride i, W held: how far it went
  g.player.position = g.rides->list[i].pos, g.rides->enter(g, i);
  glm::vec3 a = g.rides->list[i].pos;
  keys[SDL_SCANCODE_W] = 1, run(g, secs), keys[SDL_SCANCODE_W] = 0;
  return glm::length(glm::vec2(g.rides->list[i].pos.x - a.x, g.rides->list[i].pos.z - a.z));
}

void standin_checks(const json& tmpl) {
  GodotRng rng(47);
  uint8_t keys[512] = {};
  { Game g; play(g, rng, tmpl, false); check(!g.sti, "standin: a record without its keys has none (old records unchanged)"); g.free_all(); }

  { // healing items: taken from the floor, drunk with B for its heal; the auto-player drinks when low
    Game g; Ears4 e; play(g, rng, demo(tmpl, {{"combat", combat()}, {"healing_items", {{"start", 0}, {"heal", 6}, {"at", {{0, 0.3, -4}}}}}}), false, keys); e.hear(g);
    step(g, DT);
    Survival& L = g.arena->life;
    L.hurt(10);
    int hurt = L.hp;
    press(g, keys, (SDL_Scancode)Game::dkey("heal"));
    int none = L.hp;
    at(g, {0, 0.1f, -4}), step(g, DT);
    int carried = (int)Ui::value(g, "potions");
    press(g, keys, (SDL_Scancode)Game::dkey("heal"));
    Game h; play(h, rng, demo(tmpl, {{"combat", combat()}, {"healing_items", {{"start", 1}}}}), true);
    h.arena->life.hurt(14), step(h, DT), step(h, DT);
    check(none == hurt && carried == 1 && L.hp == hurt + 6 && Ui::value(g, "potions") == 0 && e.n("healed_item") == 1 && h.sti->drunk == 1 && g.sti->potion_m,
          fmt("healing items: 5 without one does nothing (%d hp); walked over, one is carried; 5 drinks it: %d -> %d hp; the auto-player drinks one under half health (%d); drawn as the potion bottle", none, hurt, L.hp, h.sti->drunk));
    g.free_all(), h.free_all();
  }

  { // mounts: the kind wants "horse"; until it is made the boar stands in at its own scale and is ridden
    Game g; play(g, rng, demo(tmpl, {{"vehicles", {{{"kind", "mount"}, {"at", {3, -3}}}, {{"kind", "motorbike"}, {"at", {-3, -3}}}}}}), false, keys);
    Ride& m = g.rides->list[0];
    bool boar = m.spec.value("model", "").find("boar") != std::string::npos && m.num("scale", 1) == 1.6f && m.model, horse = !model_res("horse").empty();
    float went = drive(g, keys, 0, 3);
    g.rides->leave(g), run(g, 0.5f);
    float bike = drive(g, keys, 1, 3);
    check((horse || boar) && went > 5 && bike > went && g.rides->list[1].model,
          fmt("mounts and motorbikes: the mount is the %s (scale %.1f) and rides %.1f m in 3 s; the motorbike (its own model) goes %.1f m", horse ? "horse" : "boar standing in for the horse", m.num("scale", 1), went, bike));
    g.free_all();
  }

  { // mechs: a slow walker you pilot that tramples what it walks into (extras_f vehicle_ram)
    json z = json::array({{{"kind", "zombie"}, {"at", {0, 0.1, -9}}}});
    Game g; play(g, rng, demo(tmpl, {{"combat", combat(z)}, {"vehicles", {{{"kind", "mech"}, {"at", {0, -2}}, {"yaw", 0}}}}, {"vehicle_ram", {{"min_speed", 2}, {"radius", 3}}}}), false, keys);
    step(g, DT);
    auto c = g.arena->mobs.live.empty() ? nullptr : g.arena->mobs.live[0];
    double hp0 = c ? c->hp : 0;
    float went = drive(g, keys, 0, 4);
    float top = 0;
    for (int f = 0; f < 60; f++) keys[SDL_SCANCODE_W] = 1, step(g, DT), top = std::max(top, glm::length(glm::vec2(g.rides->list[0].vel.x, g.rides->list[0].vel.z)));
    keys[SDL_SCANCODE_W] = 0;
    check(g.rides->list[0].model && c && (c->hp < hp0 || c->mode == "dead") && top <= 6.5f && went > 2,
          fmt("mechs: piloted (%.1f m, top %.1f m/s), walking into the zombie hurts it (%.0f -> %.0f hp)", went, top, hp0, c ? c->hp : 0.0));
    g.free_all();
  }

  { // farm animals: a ready cow gives milk to whoever walks up, then waits; the auto-player goes to them
    json pack = {{"items", {{"milk", {{"called", "MILK"}}}}}};
    json farm = {{"animals", {{{"kind", "cow"}, {"at", {0, -6}}, {"gives", "milk"}, {"every", 30}, {"roam", 0}}}}};
    Game g; Ears4 e; play(g, rng, demo(tmpl, {{"pack", pack}, {"farm", farm}}), false, keys); e.hear(g);
    step(g, DT);
    int before = g.pack->count("milk");
    at(g, {0, 0.1f, -5}), step(g, DT), step(g, DT);
    int one = g.pack->count("milk");
    run(g, 1);
    Game h; play(h, rng, demo(tmpl, {{"pack", pack}, {"farm", {{"animals", {{{"kind", "sheep"}, {"at", {6, -12}}, {"gives", "wool"}}}}}}}), true);
    for (int f = 0; f < 20 * 60 && h.sti->gathered == 0; f++) step(h, DT);
    check(before == 0 && one == 1 && g.pack->count("milk") == 1 && e.n("gathered/milk") == 1 && h.sti->gathered == 1 && g.sti->animals[0].m,
          fmt("farm animals: walking up to the cow (the goat standing in) gives 1 milk, then it waits; the auto-player walks to a sheep for its wool (%d)", h.sti->gathered));
    g.free_all(), h.free_all();
  }

  { // grappling hook: 6 pulls you up to the point in front; the auto-player grapples to one in range
    json gr = {{"points", {{0, 5, -10}, {12, 5, 10}}}, {"range", 25}};
    Game g; Ears4 e; play(g, rng, demo(tmpl, {{"grapple", gr}}), false, keys); e.hear(g);
    g.yaw = 0, step(g, DT);
    run(g, 0.5f);
    bool still = g.sti->grapples == 0 && g.player.position.y < 1;
    keys[(SDL_Scancode)Game::dkey("grapple")] = 1, step(g, DT), keys[(SDL_Scancode)Game::dkey("grapple")] = 0;
    float top = 0;
    for (int f = 0; f < 120 && g.sti->grapples == 0; f++) step(g, DT), top = std::max(top, g.player.position.y);
    Game h; play(h, rng, demo(tmpl, {{"grapple", gr}}), true);
    run(h, 3);
    check(still && g.sti->grapples == 1 && top > 4.5f && fabsf(g.player.position.z + 10) < 1 && e.n("grappled") == 1 && h.sti->grapples >= 1,
          fmt("grappling hook: 6 pulls the player up the rope to the point in front (up to %.1f m, z %.1f); the auto-player grapples too (%d)", top, g.player.position.z, h.sti->grapples));
    g.free_all(), h.free_all();
  }

  { // zip lines: under the high end you hang on and ride down to the far end; the auto-player walks to one
    json zl = {{"lines", {{{"from", {0, 3.5, -3}}, {"to", {0, 2, -30}}}}}, {"speed", 12}};
    Game g; Ears4 e; play(g, rng, demo(tmpl, {{"zip_lines", zl}}), false, keys); e.hear(g);
    step(g, DT);
    at(g, {0, 0.1f, -3}), step(g, DT);
    bool on = g.sti->zip == 0;
    run(g, 3);
    Game h; play(h, rng, demo(tmpl, {{"zip_lines", {{"lines", {{{"from", {5, 3.5, -8}}, {"to", {5, 2, -30}}}}}}}}), true);
    run(h, 8);
    check(on && g.sti->zipped == 1 && g.player.position.z < -28 && e.n("zipped") == 1 && h.sti->zipped == 1,
          fmt("zip lines: under the high end the player hangs on and rides to the far end (z %.1f); the auto-player walks to it and rides it (%d)", g.player.position.z, h.sti->zipped));
    g.free_all(), h.free_all();
  }

  { // ghost hunting: the EMF meter rises as the hidden ghost gets nearer; 4 shows it only within reach
    json gh = {{"ghosts", {{0, 1, -30}}}, {"range", 24}, {"reach", 4}};
    Game g; Ears4 e; play(g, rng, demo(tmpl, {{"ghost_hunt", gh}}), false, keys); e.hear(g);
    step(g, DT);
    int away = g.sti->emf;
    at(g, {0, 0.1f, -14}), step(g, DT);
    int mid = g.sti->emf;
    press(g, keys, (SDL_Scancode)Game::dkey("reveal"));
    bool missed = g.sti->found_n == 0;
    at(g, {0, 0.1f, -28}), step(g, DT);
    int close = g.sti->emf;
    press(g, keys, (SDL_Scancode)Game::dkey("reveal"));
    Game h; play(h, rng, demo(tmpl, {{"ghost_hunt", {{"ghosts", {{8, 1, -16}}}}}}), true);
    for (int f = 0; f < 20 * 60 && h.sti->found_n == 0; f++) step(h, DT);
    check(away == 0 && mid > 0 && close > mid && missed && g.sti->found_n == 1 && g.flag("ghosts_found") && e.n("ghost_found") == 1 && h.sti->found_n == 1,
          fmt("ghost hunting: EMF %d far, %d at 16 m, %d close; 4 reveals it only within reach; the auto-player follows the meter and reveals it (%d)", away, mid, close, h.sti->found_n));
    g.free_all(), h.free_all();
  }

  { // scoring goals: a goal frame stands at the physics goal; a ball in it counts on the GOALS counter
    json ph = {{"relative", true}, {"bodies", {{{"id", "ball"}, {"kind", "ball"}, {"at", {1, 0.3, -4}}}}}, {"goals", {{{"body", "ball"}, {"at", {0, 1, -15}}, {"size", {4, 2.5, 1.5}}}}}};
    Game g; play(g, rng, demo(tmpl, {{"physics", ph}, {"goal_frames", json::object()}}), false, keys);
    step(g, DT);
    double zero = Ui::value(g, "goals");
    g.phys->bodies[0].p = g.phys->goals[0].at_now, g.phys->bodies[0].v = glm::vec3(0), g.phys->bodies[0].asleep = false;
    run(g, 0.2f);
    check(zero == 0 && g.phys->scored == 1 && Ui::value(g, "goals") == 1 && g.sti->goal_m,
          fmt("scoring goals: the goal frame model stands at the goal; the ball in it scores and GOALS shows %.0f", Ui::value(g, "goals")));
    g.free_all();
  }

  { // kart items and the race track: boxes on the track give items the auto-player uses; the loop is a drawn road
    json race = {{"laps", 1}, {"rivals", 2}, {"oval", {{"rx", 30}, {"rz", 20}, {"points", 10}}}};
    Game g; Ears4 e; play(g, rng, demo(tmpl, {{"race", race}, {"kart_items", {{"every", 2}}}, {"race_track", json::object()}}), true); e.hear(g);
    for (int f = 0; f < 40 * 60 && g.sti->used < 2; f++) step(g, DT);
    RideEnv env = g.rides->env(g);
    glm::vec3 p0 = g.race->pts[0], c = g.race->pts[0] - glm::vec3(30, 0, 0);
    Ride* me = g.race->ride_of(g, 0);
    bool road = env.road && env.road(p0.x, p0.z) && !env.road(c.x, c.z);
    Game h; play(h, rng, demo(tmpl, {{"race", race}}), true);
    run(h, 1);
    RideEnv plain = h.rides->env(h);
    check(!g.sti->boxes.empty() && g.sti->used >= 2 && e.n("kart_item") >= 2 && g.sti->road_at.size() == g.race->pts.size() && road && me && me->num("offroad", 1) == 0.6f && !plain.road,
          fmt("kart items and race track: %zu boxes on the track, the auto-player used %d items; the oval is a road of %zu pieces (on it road, the infield not; off it 0.6 x top speed); a race without them has no road", g.sti->boxes.size(), g.sti->used, g.sti->road_at.size()));
    g.free_all(), h.free_all();
  }
  { // kart trap: dropped behind, a rival who drives over it is slowed
    json race = {{"laps", 1}, {"rivals", 1}, {"countdown", 0.1}};
    Game g; Ears4 e; play(g, rng, demo(tmpl, {{"race", race}, {"kart_items", {{"items", {"trap"}}, {"boxes", json::array()}}}}), false, keys); e.hear(g);
    run(g, 1);
    g.player.position = g.race->ride_of(g, 0)->pos, g.rides->enter(g, g.race->car), step(g, DT);
    g.sti->item = "trap";
    keys[Game::dkey("kart_item")] = 1, step(g, DT), keys[Game::dkey("kart_item")] = 0;
    bool dropped = g.sti->traps.size() == 1;
    Ride& r = g.race->cars[0];
    r.pos = g.sti->traps.empty() ? r.pos : g.sti->traps[0], r.vel = glm::vec3(0, 0, -10);
    step(g, DT);
    check(dropped && g.sti->trapped == 1 && glm::length(r.vel) < 4 && e.n("trap_hit") == 1, fmt("kart items: 5 drops the trap behind; the rival on it is slowed to %.1f m/s", glm::length(r.vel)));
    g.free_all();
  }

  { // limited light: the torch runs down; a battery found on the floor goes in the bag and the torch swaps it in
    json rec = {{"torch", {{"battery", 10}, {"drain", 1}, {"recharge", 30}}}, {"pack", {{"items", {{"battery", {{"called", "BATTERY"}}}}}}}, {"light_pickups", {{"at", {{0, 0.3, -5}}}}}};
    Game g; Ears4 e; play(g, rng, demo(tmpl, rec), false, keys); e.hear(g);
    step(g, DT);
    press(g, keys, (SDL_Scancode)Game::dkey("torch"));
    run(g, 9);
    double low = g.xf->battery;
    at(g, {0, 0.1f, -5}), run(g, 0.2f);
    double after = g.xf->battery;
    Game h; play(h, rng, demo(tmpl, {{"torch", {{"battery", 10}}}, {"pack", rec["pack"]}, {"light_pickups", {{"at", {{4, 0.3, -8}}}}}}), true);
    for (int f = 0; f < 20 * 60 && h.sti->cells_got == 0; f++) step(h, DT);
    check(low < 2 && after > 8 && g.sti->cells_got == 1 && e.n("battery_found") == 1 && h.sti->cells_got == 1,
          fmt("limited light: the torch ran down to %.1f s; the battery picked up went into the bag and the torch swapped it in (%.1f s); the auto-player fetches one when low (%d)", low, after, h.sti->cells_got));
    g.free_all(), h.free_all();
  }

  { // summons: 2 calls two wolves into the squad for 5 s, then they go; the auto-player summons when a foe is near
    json sm = {{"wolf pack", {{"kind", "wolf"}, {"count", 2}, {"time", 5}, {"cooldown", 8}}}};
    Game g; Ears4 e; play(g, rng, demo(tmpl, {{"combat", combat()}, {"squad", {{"allies", json::array()}}}, {"summons", sm}}), false, keys); e.hear(g);
    run(g, 0.5f);
    size_t none = g.squad->allies.size();
    press(g, keys, (SDL_Scancode)Game::dkey("summon"));
    auto wolves = [](Game& x) { int k = 0; for (auto& c : x.arena->mobs.live) k += c->name == "wolf"; return k; };
    size_t two = g.squad->allies.size();
    int mobs = wolves(g);
    run(g, 6);
    Game n; play(n, rng, demo(tmpl, {{"combat", combat()}, {"summons", sm}}), false);
    json z = json::array({{{"kind", "zombie"}, {"at", {0, 0.1, -8}}}});
    Game h; play(h, rng, demo(tmpl, {{"combat", combat(z)}, {"squad", {{"allies", json::array()}}}, {"summons", sm}}), true);
    run(h, 2);
    check(none == 0 && two == 2 && mobs == 2 && g.squad->allies.empty() && wolves(g) == 0 && e.n("summoned") == 1 && e.n("unsummoned") == 2 && !n.sti && h.sti->casts >= 1,
          fmt("summons: 2 brings 2 wolves into the squad, after 5 s they are gone again (%zu left); without a squad nothing is called; the auto-player summons with a zombie near (%d)", g.squad->allies.size(), h.sti->casts));
    g.free_all(), n.free_all(), h.free_all();
  }

  { // housing: the house key is bought with the wallet; the door opens only for it; the bed is the wake point
    json rec = {{"pack", {{"money", 60}, {"items", {{"house_key", {{"called", "HOUSE KEY"}, {"key", true}, {"price", 50}}}}}, {"shops", {{"estate", {{"name", "ESTATE AGENT"}, {"sells", {"house_key"}}}}}}}},
                {"saves", json::object()}, {"housing", {{"key", "house_key"}, {"bed", "home"}}},
                {"items", {{{"kind", "locked_door"}, {"id", "house_door"}, {"key", "house_key"}, {"p", {0, 0, -10}}},
                           {{"glb", "res://assets/props/bed/bed.glb"}, {"p", {0, 0, -14}}, {"checkpoint", "home"}}}}};
    Game g; Ears4 e; play(g, rng, demo(tmpl, rec), false, keys); e.hear(g);
    step(g, DT);
    auto door = [&]() { for (auto& p : g.pieces->list) if (p.id == "house_door") return p.on; return false; };
    at(g, {0, 0.1f, -8.6f}), run(g, 0.5f);
    bool shut = !door();
    json row;
    for (auto& r : g.pack->rows("estate")) if (r.value("make", "") == "house_key") row = r;
    bool bought = !row.is_null() && g.pack->trade(g, row);
    at(g, {0, 0.1f, -8.4f}), run(g, 1);
    bool open = door();
    at(g, {0, 0.1f, -14}), run(g, 0.5f);
    json ach = standin_achievements(g.rec, json::array());
    check(shut && bought && open && g.pack->money == 10 && g.prog && g.prog->at == "home" && e.n("checkpoint/home") >= 1 && ach.size() == 2 && g.sti->note(g).find("own the house") != std::string::npos,
          fmt("housing: the door stays shut without the key; the key bought for 50 (%.0f left) opens it; the bed sets the wake point (%s); two achievements, the plan line says it is owned", g.pack->money, g.prog ? g.prog->at.c_str() : "-"));
    g.free_all();
  }
}
