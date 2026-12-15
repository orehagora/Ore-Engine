#include "relay.h"
#include "game.h"
#include "ui_kit.h"
#include <SDL3/SDL_scancode.h>

using nlohmann::json;
using glm::vec3;

void check(bool ok, const std::string& what);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);

namespace {
json base;

json chamber(const json& relay) {
  json rec = base;
  rec.erase("world");
  rec.erase("economy");
  rec["fp"] = true;
  rec["relay"] = relay;
  rec["start"] = {0, 0.1, 0};
  rec["goal"] = {0, 0, 14};
  rec["items"] = {
      {{"p", {0, -0.25, 0}}, {"s", {40, 0.5, 40}}, {"c", "#555555"}},
      {{"p", {0, 2, -6}}, {"s", {4, 4, 0.5}}, {"c", "#eeeeee"}, {"relay_surface", "light_a"}, {"relay_normal", {0, 0, 1}}},
      {{"p", {6, 2, 0}}, {"s", {0.5, 4, 4}}, {"c", "#eeeeee"}, {"relay_surface", "light_b"}, {"relay_normal", {-1, 0, 0}}},
      {{"p", {-6, 2, 0}}, {"s", {0.5, 4, 4}}, {"c", "#333333"}}};
  return rec;
}

std::vector<std::string> events;

void open(Game& g, GodotRng& rng, const json& rec) {
  quiet(g, rng);
  g.ready();
  g.ai = false;
  g.load_record(Game::prepare(rec));
  for (int i = 0; i < 240 && g.state == "loading"; ++i) step(g, 1.0f / 60);
  g.menu_choose(0);
  events.clear();
  g.happened = [](const std::string& e, const std::string& id) { events.push_back(e + ":" + id); };
}

bool heard(const std::string& e) { return std::find(events.begin(), events.end(), e) != events.end(); }
int times(const std::string& e) { return (int)std::count(events.begin(), events.end(), e); }

void title(Game& g, GodotRng& rng, const json& rec) {
  quiet(g, rng);
  g.ready();
  g.ai = false;
  g.load_record(Game::prepare(rec));
  for (int i = 0; i < 240 && g.state == "loading"; ++i) step(g, 1.0f / 60);
  events.clear();
  g.happened = [](const std::string& e, const std::string& id) { events.push_back(e + ":" + id); };
}

void run(Game& g, float seconds) {
  for (int i = 0; i < int(seconds * 60 + .5f); ++i) step(g, 1.0f / 60);
}

float saved(Game& g, const char* key) { return g.relay->save().value(key, -1.f); }

bool link(Game& g) {
  const vec3 eye = g.player.position + vec3(0, Game::EYE, 0);
  return g.relay->shoot(g, 0, eye, glm::normalize(vec3(0, 2, -5.75f) - eye)) &&
         g.relay->shoot(g, 1, eye, glm::normalize(vec3(5.75f, 2, 0) - eye)) && g.relay->linked();
}

vec3 fling(Game& g) {
  vec3 feet{0, 2 - 0.85f, -5.75f + 0.35f}, velocity{0, 0, -10};
  g.relay->traverse(g, feet, velocity, 1.0f / 60);
  return velocity;
}
}

void relay_early_checks(json walk) {
  base = walk;
  GodotRng rng(11);
  Game g;
  open(g, rng, chamber(json::object()));
  const vec3 eye = g.player.position + vec3(0, Game::EYE, 0);
  check(g.relay && link(g), "relay portals: two fired portals land on the light panels and link");
  check(!g.relay->shoot(g, 0, eye, glm::normalize(vec3(-5.75f, 2, 0) - eye)) && g.relay->gates[0].surface >= 0,
        "relay portals: a dark unmarked wall refuses a portal and keeps the old one");
  g.free_all();
  json plain = chamber(json::object());
  plain.erase("relay");
  open(g, rng, plain);
  check(!g.relay, "relay portals: a record without relay has no portal system");
  g.free_all();

  open(g, rng, chamber(json::object()));
  link(g);
  const vec3 out = fling(g);
  check(g.relay->traversals == 1 && glm::length(out) > 9.9f && glm::dot(glm::normalize(out), g.relay->gates[1].normal) > 0.99f,
        "relay momentum: speed is kept through a portal and turned to the exit's facing");
  g.free_all();
  open(g, rng, chamber({{"keep_momentum", false}}));
  link(g);
  const vec3 slow = fling(g);
  check(g.relay->traversals == 1 && glm::length(slow) <= 2.01f,
        "relay momentum: keep_momentum false still crosses but drops the speed");
  g.free_all();

  json field = {{"cube", {{"p", {3, 0.4, 3}}}}, {"zones", {{{"mode", "scrub"}, {"p", {0, 1, 3}}, {"s", {2, 2, 2}}}, {{"mode", "scrub"}, {"p", {3, 0.4, 3}}, {"s", {1, 1, 1}}}}}};
  open(g, rng, chamber(field));
  const bool linked_before = link(g);
  g.player.position = {0, 0.1f, 3};
  step(g, 1.0f / 60);
  check(linked_before && !g.relay->linked() && heard("relay:scrub") && heard("relay:ballast_scrubbed"),
        "relay field: crossing the field clears both portals and destroys the ballast back to its spawn");
  g.free_all();
  open(g, rng, chamber(json::object()));
  link(g);
  step(g, 1.0f / 60);
  check(g.relay->linked() && !heard("relay:scrub"), "relay field: without a field zone the portals stay");
  g.free_all();

  json ball = {{"energy_ball", {{"p", {0, 2, -3}}, {"dir", {0, 0, -1}}, {"speed", 6}, {"life", 8}, {"catcher", {4, 2, 0}}}}};
  open(g, rng, chamber(ball));
  check(!g.relay->ready_to_exit(g), "relay energy ball: the exit waits for the catcher");
  link(g);
  for (int i = 0; i < 120 && !g.flag("ball_caught"); ++i) step(g, 1.0f / 60);
  check(g.flag("ball_caught") && heard("relay:ball_caught") && g.relay->ready_to_exit(g),
        "relay energy ball: the ball crosses the linked portals into the catcher and powers it");
  g.free_all();
  ball["energy_ball"]["life"] = 0.4;
  open(g, rng, chamber(ball));
  for (int i = 0; i < 60; ++i) step(g, 1.0f / 60);
  check(heard("relay:ball_spent") && !g.flag("ball_caught"), "relay energy ball: an unlinked ball bounces and dies after its lifetime");
  g.free_all();
  json hit = {{"energy_ball", {{"p", {0, 1.1, -2}}, {"dir", {0, 0, 1}}, {"speed", 6}, {"catcher", {4, 2, 0}}}}};
  open(g, rng, chamber(hit));
  for (int i = 0; i < 60 && !heard("relay:ball_hit"); ++i) step(g, 1.0f / 60);
  check(heard("relay:ball_hit") && heard("relay:reset"), "relay energy ball: the ball hurts the player back to the checkpoint");
  g.free_all();
  open(g, rng, chamber(json::object()));
  for (int i = 0; i < 30; ++i) step(g, 1.0f / 60);
  check(g.relay->ball_count() == 0 && g.relay->ready_to_exit(g) && g.relay->status().find("charge") == std::string::npos,
        "relay energy ball: off, no ball, no catcher gate and no plan line");
  g.free_all();

  json furnace = {{"cube", {{"p", {3, 1.2, 3}}}}, {"incinerator", {{"p", {3, 0.3, 3}}, {"s", {1.4, 0.8, 1.4}}}}};
  open(g, rng, chamber(furnace));
  check(!g.relay->ready_to_exit(g), "relay incinerator: the exit waits for the ballast");
  for (int i = 0; i < 90 && !g.flag("incinerated"); ++i) step(g, 1.0f / 60);
  check(g.flag("incinerated") && heard("relay:incinerated") && g.relay->ready_to_exit(g),
        "relay incinerator: the dropped ballast falls in and ends the objective");
  g.free_all();
  open(g, rng, chamber({{"incinerator", {{"p", {3, 0.3, 3}}, {"s", {1.4, 0.8, 1.4}}}}}));
  for (int i = 0; i < 30; ++i) step(g, 1.0f / 60);
  check(!g.flag("incinerated") && g.relay->ready_to_exit(g), "relay incinerator: without carried objects it refuses cleanly and blocks nothing");
  g.free_all();
  open(g, rng, chamber({{"cube", {{"p", {3, 1.2, 3}}}}}));
  for (int i = 0; i < 90; ++i) step(g, 1.0f / 60);
  check(!g.flag("incinerated") && g.relay->ready_to_exit(g), "relay incinerator: off, the ballast lands and nothing waits for it");
  g.free_all();

  json saving = {{"cube", {{"p", {3, 1.2, 3}}}}, {"incinerator", {{"p", {3, 0.3, 3}}, {"s", {1.4, 0.8, 1.4}}}},
                 {"energy_ball", {{"p", {0, 2, -3}}, {"dir", {1, 0, 0}}, {"speed", 2}, {"life", 30}, {"catcher", {4, 2, 3}}}}};
  open(g, rng, chamber(saving));
  for (int i = 0; i < 90 && !g.flag("incinerated"); ++i) step(g, 1.0f / 60);
  for (int i = 0; i < 10; ++i) step(g, 1.0f / 60);
  const json before = g.relay->save();
  g.relay->restore(g, before);
  const json after = g.relay->save();
  check(g.flag("incinerated") && before.value("incinerated", false) && before["balls"].size() == 1 &&
            after["balls"] == before["balls"] && after["incinerated"] == before["incinerated"] && after["ball_caught"] == before["ball_caught"],
        "relay save: the incinerator, catcher and a ball in flight come back the same after a load");
  g.free_all();

  json gas = chamber(json::object());
  gas.erase("relay");
  gas["ui"] = {{"hud", {{{"kind", "timer"}, {"label", "GAS"}, {"down", 2}, {"after", "gas"}, {"then", "lose"}}}}};
  gas["triggers"] = {{{"id", "valve"}, {"when", {{"enter", {0, 0, -4}}, {"r", 1.5}}}, {"do", {{{"set", "gas"}}}}}};
  open(g, rng, gas);
  for (int i = 0; i < 240; ++i) step(g, 1.0f / 60);
  check(!heard("game_over:") && g.state == "play", "gas countdown: before its trigger the clock does not run");
  g.player.position = {0, 0.1f, -4};
  for (int i = 0; i < 60; ++i) step(g, 1.0f / 60);
  check(g.flag("gas") && !heard("game_over:"), "gas countdown: the trigger starts it and it is still counting");
  for (int i = 0; i < 90; ++i) step(g, 1.0f / 60);
  check(heard("game_over:"), "gas countdown: at zero the run fails");
  g.free_all();
  gas["ui"]["hud"][0].erase("after");
  gas["ui"]["hud"][0]["down"] = 600;
  open(g, rng, gas);
  for (int i = 0; i < 240; ++i) step(g, 1.0f / 60);
  check(!heard("game_over:") && g.state == "play", "gas countdown: off (no after key) the plain time limit is unchanged");
  g.free_all();

  json looked = chamber(json::object());
  looked["relay_look"] = "portal";
  looked["next"] = "no such stage";
  open(g, rng, looked);
  const bool no_plate = g.transfer_screen.empty();
  g.player.position = {0, 0.1f, 14};
  step(g, 1.0f / 60);
  check(Relay::look(looked) == "portal" && no_plate && g.state == "win" && g.hud.empty(),
        "portal on look: relay_look portal has no loading plate and the next room continues with no clear banner");
  g.free_all();
  json older = chamber(json::object());
  older["relay_campaign"] = "portal2";
  open(g, rng, older);
  const bool plate = g.transfer_screen == "entry";
  g.free_all();
  json flat = chamber(json::object());
  flat["next"] = "no such stage";
  open(g, rng, flat);
  g.player.position = {0, 0.1f, 14};
  step(g, 1.0f / 60);
  check(Relay::look(older) == "portal2" && plate && Relay::look(flat).empty() && g.hud.rfind("LEVEL CLEAR", 0) == 0,
        "portal off look: portal 2 records keep their plates without relay_look, a plain record keeps the clear banner");
  g.free_all();

  open(g, rng, chamber({{"hud", {{"name", false}, {"status", false}, {"hint", false}, {"plan_line", false}}}}));
  check(!g.relay->shows("name") && !g.relay->shows("status") && !g.relay->shows("hint") && !g.relay->shows("plan_line"),
        "portal on hud: each relay HUD line can be switched off");
  g.free_all();
  open(g, rng, chamber(json::object()));
  check(g.relay->shows("name") && g.relay->shows("status") && g.relay->shows("hint") && g.relay->shows("plan_line"),
        "portal off hud: without relay.hud every line is shown as before");
  g.free_all();

  open(g, rng, chamber({{"health", json::object()}}));
  const bool survived = !g.relay->hurt(g, 8);
  const float after_hit = g.relay->health;
  run(g, 0.5f);
  const float waiting = g.relay->health;
  run(g, 1.0f);
  const bool healed = heard("relay:heal") && g.relay->health > 92.5f;
  g.relay->hurt(g, 60);
  run(g, 2.0f);
  const float regained = g.relay->health;
  g.relay->hurt(g, g.relay->health - 50);
  run(g, 0.5f);
  const float edge = g.relay->edge_alpha();
  const bool dead = g.relay->hurt(g, 500);
  check(survived && after_hit == 92 && waiting == 92 && healed && regained >= 89 && fabsf(edge - 0.35f) < 0.01f &&
            dead && heard("relay:died") && heard("relay:reset") && g.relay->health == 100,
        "portal on health: a hit takes 8 to 92, regen waits 1 s then refills, out of fire 2 s regains 50, edge 0.35 at half, 0 is death");
  g.free_all();
  open(g, rng, chamber(json::object()));
  check(g.relay->edge_alpha() == 0 && g.relay->hurt(g, 8) && heard("relay:reset"),
        "portal off health: no red edge and any hit is the old instant restart");
  g.free_all();

  json guard = {{"health", json::object()},
                {"turrat", {{{"id", "t1"}, {"p", {0, 0.35, -4}}, {"facing", {0, 0, 1}}, {"range", 14}, {"cone_deg", 30},
                             {"spot_delay", 0.8}, {"burst", 3}, {"damage", 8}, {"hit_chance", 1}}}}};
  open(g, rng, chamber(guard));
  run(g, 0.75f);
  const bool quiet_start = !heard("sentry_spot:t1") && g.relay->health == 100;
  run(g, 0.45f);
  check(quiet_start && heard("sentry_spot:t1") && times("sentry_shot:t1") == 3 && g.relay->health == 76 && !heard("relay:reset"),
        "portal on turrat: spots after 0.8 s then a burst of 3 shots of 8 into health");
  g.free_all();
  json push = {{"health", json::object()},
               {"turrat", {{{"id", "t1"}, {"p", {0, 0.35, -1.5}}, {"facing", {0, 0, 1}}, {"spot_delay", 0.8}, {"required", true}}}},
               {"guide", {{{"use", true}, {"aim", {0, 0.32, -1.5}}}, {{"wait", 30}}}}};
  open(g, rng, chamber(push));
  const bool gated = !g.relay->ready_to_exit(g);
  g.ai = true;
  run(g, 0.6f);
  const bool pushed = g.flag("disabled_t1") && heard("sentry_tipped:t1") && g.relay->ready_to_exit(g);
  g.free_all();
  json crush = guard;
  crush["cube"] = {{"p", {0, 2.4, -4}}};
  open(g, rng, chamber(crush));
  run(g, 0.6f);
  check(gated && pushed && heard("sentry_crushed:t1") && g.flag("disabled_t1"),
        "portal on turrat: E knocks it over, a falling cube crushes it, required gates the exit until it is down");
  g.free_all();
  json old_sentry = {{"optics", {{"objects", {{{"id", "s1"}, {"role", "sentry"}, {"p", {0, 0.35, -4}}, {"facing", {0, 0, 1}}, {"range", 7}}}}}}};
  open(g, rng, chamber(old_sentry));
  run(g, 0.1f);
  const bool instant = heard("relay:reset");
  g.free_all();
  open(g, rng, chamber(json::object()));
  run(g, 1.0f);
  check(instant && !heard("sentry_spot:t1") && !g.flag("disabled_t1") && g.relay->ready_to_exit(g),
        "portal off turrat: the old sentry without health still restarts at once; no turrat, no sentry and no flags");
  g.free_all();

  json launcher = {{"health", json::object()},
                   {"rockets", {{{"id", "r1"}, {"p", {0, 0.5, 5}}, {"spot_delay", 0.2}, {"speed", 8}, {"period", 9},
                                 {"target", {{"p", {3.5, 1.75, 0}}, {"r", 1}, {"flag", "boss_hit"}}}}}}};
  open(g, rng, chamber(launcher));
  const bool linked_pair = link(g);
  int fired_at = -1, hit_at = -1;
  for (int i = 0; i < 240 && hit_at < 0; ++i) {
    step(g, 1.0f / 60);
    if (fired_at < 0 && heard("rocket_fired:r1")) fired_at = i, g.player.position = {3, 0.1f, 4};
    if (g.flag("boss_hit")) hit_at = i;
  }
  const float flight = (hit_at - fired_at) / 60.f;
  check(linked_pair && fired_at >= 0 && heard("rocket_crossed:r1") && heard("rocket_target:boss_hit") && flight > 1.3f && flight < 1.75f &&
            g.relay->health == 100,
        "portal on rockets: a rocket fired at the player passes the portal pair at 8 m/s and sets the hit zone flag (linked " +
            std::to_string(linked_pair) + ", fired " + std::to_string(fired_at) + ", hit " + std::to_string(hit_at) + ", crossed " +
            std::to_string(heard("rocket_crossed:r1")) + ", blasts " + std::to_string(times("rocket_blast:r1")) + ", health " +
            std::to_string(int(g.relay->health)) + ")");
  g.free_all();
  open(g, rng, chamber(launcher));
  run(g, 1.0f);
  check(heard("rocket_blast:r1") && g.relay->health == 40 && !g.flag("boss_hit"),
        "portal on rockets: a rocket that reaches the player explodes for 60 damage");
  g.free_all();
  open(g, rng, chamber(json::object()));
  run(g, 2.0f);
  check(!heard("rocket_fired:r1") && !heard("rocket_blast:r1") && g.relay->ready_to_exit(g),
        "portal off rockets: no launcher, nothing fires");
  g.free_all();

  json pane = launcher;
  pane["glass"] = {{{"id", "gp"}, {"p", {4.5, 1.5, 0}}, {"s", {0.1, 3, 2}}, {"flag", "glass_broken"}}};
  open(g, rng, chamber(pane));
  const vec3 eye_at = g.player.position + vec3(0, Game::EYE, 0);
  const bool refused = !g.relay->shoot(g, 0, eye_at, glm::normalize(vec3(4.5f, 1.5f, 0) - eye_at));
  const bool paired = g.relay->shoot(g, 0, eye_at, glm::normalize(vec3(0, 2, -5.75f) - eye_at)) &&
                      g.relay->shoot(g, 1, vec3(3, 2, 3), glm::normalize(vec3(5.75f, 2, 0) - vec3(3, 2, 3)));
  for (int i = 0; i < 240 && !g.flag("glass_broken"); ++i) {
    step(g, 1.0f / 60);
    if (heard("rocket_fired:r1")) g.player.position = {3, 0.1f, 4};
  }
  std::vector<const Solid*> solids_after;
  g.relay->append_solids(solids_after);
  check(refused && paired && g.flag("glass_broken") && heard("glass_broken:gp") && !g.flag("boss_hit") && solids_after.empty(),
        "portal on glass: the pane refuses portals, a redirected rocket breaks it, its flag is set and the pane is gone (refused " +
            std::to_string(refused) + ", paired " + std::to_string(paired) + ", crossed " + std::to_string(heard("rocket_crossed:r1")) +
            ", blasts " + std::to_string(times("rocket_blast:r1")) + ", solids " + std::to_string(solids_after.size()) + ")");
  g.free_all();
  open(g, rng, chamber(launcher));
  std::vector<const Solid*> no_panes;
  g.relay->append_solids(no_panes);
  check(no_panes.empty() && !g.flag("glass_broken"), "portal off glass: no pane, no flag");
  g.free_all();

  json bulbs = {{"cube", {{"p", {3, 1.2, 3}}}},
                {"incinerator", {{"p", {3, 0.3, 3}}, {"s", {1.4, 0.8, 1.4}},
                                 {"parts", {{{"p", {3, 1.2, 3}}}, {{"p", {3, 1.2, 3}}}, {{"p", {3, 1.2, 3}}, {"after", "go3"}}, {{"p", {3, 1.2, 3}}}}}}}};
  open(g, rng, chamber(bulbs));
  run(g, 3.0f);
  const bool held_back = g.flag("incinerated_2") && !g.flag("incinerated_3") && !heard("relay:part_3") && !g.relay->ready_to_exit(g);
  const json mid = g.relay->save();
  g.relay->restore(g, mid);
  const bool kept = g.relay->save()["part"] == mid["part"] && g.flag("incinerated_2");
  g.set_flag("go3");
  run(g, 3.0f);
  const auto first = std::find(events.begin(), events.end(), "relay:incinerated_1");
  const auto last = std::find(events.begin(), events.end(), "relay:incinerated_4");
  check(held_back && kept && first < last && last != events.end() && g.flag("incinerated") && g.relay->ready_to_exit(g),
        "portal on parts: four parts burn in order (incinerated_1..4), the third waits for its flag, save keeps the count");
  g.free_all();
  json carried = {{"cube", {{"p", {0, 1, -1.2}}}}, {"incinerator", {{"p", {3, 0.3, 3}}, {"s", {1.4, 0.8, 1.4}}}},
                  {"guide", {{{"use", true}, {"aim", {0, 0.32, -1.2}}}, {{"walk", {2.2, 0.1, 2.2}}},
                             {{"use", true}, {"aim", {3, 0.3, 3}}}, {{"flag", "incinerated"}}, {{"wait", 30}}}}};
  open(g, rng, chamber(carried));
  run(g, 0.3f);
  g.ai = true;
  run(g, 6.0f);
  check(g.flag("incinerated") && heard("relay:ballast") && !heard("relay:reset"),
        "portal on guide carry: the auto-player picks up the cube, carries it and drops it into the incinerator");
  g.free_all();
  open(g, rng, chamber(furnace));
  run(g, 1.5f);
  check(g.flag("incinerated") && !g.flag("incinerated_1") && !heard("relay:part_1"), "portal off parts: the single incinerated cube works as before");
  g.free_all();

  json flood = chamber(json::object());
  flood["ui"] = {{"hud", {{{"kind", "timer"}, {"label", "GAS"}, {"down", 1}, {"after", "gas"}, {"on_zero", "death"}}}}};
  flood["triggers"] = {{{"id", "valve"}, {"when", {{"enter", {0, 0, -4}}, {"r", 1.5}}}, {"do", {{{"set", "gas"}}}}}};
  open(g, rng, flood);
  g.player.position = {0, 0.1f, -4};
  run(g, 0.5f);
  const bool counting = g.flag("gas") && !heard("timer_zero:death");
  run(g, 1.0f);
  const bool died = times("timer_zero:death") == 1 && heard("relay:reset") && !heard("game_over:") && g.state == "play";
  run(g, 1.1f);
  check(counting && died && times("timer_zero:death") == 2, "portal on onzero: at zero the stage restarts and the timer runs again");
  g.free_all();
  flood["ui"]["hud"][0].erase("on_zero");
  flood.erase("relay");
  flood["ui"]["hud"][0]["then"] = "lose";
  open(g, rng, flood);
  g.player.position = {0, 0.1f, -4};
  run(g, 3.0f);
  check(!heard("timer_zero:death") && !heard("relay:reset") && heard("game_over:"), "portal off onzero: the timer reaches 0, runs then once and stops");
  g.free_all();

  json lift = {{"scaffold", {{"p", {0, 0.1, 5}}, {"s", {2, 0.2, 2}}, {"to", {4, 0.1, 5}}, {"speed", 2}, {"enabled_by", "go"}, {"ping_pong", true}}}};
  open(g, rng, chamber(lift));
  g.set_flag("go");
  run(g, 2.2f);
  const bool there = heard("relay:scaffold_arrived");
  run(g, 0.8f);
  const float back = saved(g, "scaffold_fraction");
  g.set_flag("go", false);
  run(g, 2.0f);
  const float rest = saved(g, "scaffold_fraction");
  run(g, 1.0f);
  check(there && back < 0.9f && rest == 0 && saved(g, "scaffold_fraction") == 0,
        "portal on pingpong: the platform goes there and back, and when switched off it finishes the leg and stops at an end");
  g.free_all();
  lift["scaffold"].erase("ping_pong");
  open(g, rng, chamber(lift));
  g.set_flag("go");
  run(g, 3.0f);
  g.set_flag("go", false);
  run(g, 1.0f);
  check(saved(g, "scaffold_fraction") == 1, "portal off pingpong: the platform goes one way as before");
  g.free_all();

  json pedestal = {{"chamber_switches", {{{"id", "s1"}, {"p", {0, 1.5, -1.5}}, {"seconds", 12}}}},
                   {"guide", {{{"use", true}, {"aim", {0, 1.5, -1.5}}}, {{"wait", 40}}}}};
  open(g, rng, chamber(pedestal));
  g.ai = true;
  run(g, 11.5f);
  const bool on_still = g.flag("s1");
  run(g, 1.3f);
  check(on_still && !g.flag("s1") && heard("switch_off:s1"), "portal on timedswitch: the pressed switch clears its flag after 12 s");
  g.free_all();
  pedestal["chamber_switches"][0].erase("seconds");
  open(g, rng, chamber(pedestal));
  g.ai = true;
  run(g, 13.0f);
  check(g.flag("s1") && !heard("switch_off:s1"), "portal off timedswitch: the switch latches as before");
  g.free_all();

  open(g, rng, chamber({{"zones", {{{"mode", "hazard"}, {"p", {0, 0.5, 3}}, {"s", {2, 1, 2}}}}}}));
  g.player.position = {0, 0.1f, 3};
  step(g, 1.0f / 60);
  check(heard("relay:hazard") && heard("relay:reset"), "portal on hazard: touching the toxic zone restarts within a step");
  g.free_all();
  open(g, rng, chamber(json::object()));
  g.player.position = {0, 0.1f, 3};
  step(g, 1.0f / 60);
  check(!heard("relay:hazard") && !heard("relay:reset"), "portal off hazard: no zone, nothing happens there");
  g.free_all();

  open(g, rng, chamber({{"guide", {{{"flag", "never"}, {"timeout", 12}}}}}));
  g.ai = true;
  run(g, 10.0f);
  const bool patient = !heard("relay:reset");
  run(g, 2.8f);
  check(patient && heard("relay:reset"), "portal on guide timeout: an action with timeout 12 waits 12 s before the restart");
  g.free_all();
  open(g, rng, chamber({{"guide", {{{"flag", "never"}}}}}));
  g.ai = true;
  run(g, 8.8f);
  check(heard("relay:reset"), "portal off guide timeout: the default 8 s timeout is unchanged");
  g.free_all();

  static uint8_t held_keys[512] = {};
  json paused = chamber(json::object());
  paused["keys"] = {{"relay_pause", "1"}, {"jump", "Left Shift"}};
  paused["relay_look"] = "portal";
  paused["quiet_controls"] = true;
  open(g, rng, paused);
  g.keys = held_keys;
  held_keys[SDL_SCANCODE_1] = 1;
  step(g, 1.0f / 60);
  const bool now_paused = g.pause_on;
  held_keys[SDL_SCANCODE_1] = 0;
  step(g, 1.0f / 60);
  held_keys[SDL_SCANCODE_1] = 1;
  step(g, 1.0f / 60);
  held_keys[SDL_SCANCODE_1] = 0;
  held_keys[SDL_SCANCODE_SPACE] = 1;
  const bool space_jumps = g.held("jump");
  held_keys[SDL_SCANCODE_SPACE] = 0;
  held_keys[SDL_SCANCODE_LSHIFT] = 1;
  const bool shift_jumps = g.held("jump");
  held_keys[SDL_SCANCODE_LSHIFT] = 0;
  check(now_paused && !g.pause_on && g.key("jump") == SDL_SCANCODE_LSHIFT && shift_jumps && !space_jumps,
        "portal on keys: 1 pauses and resumes, jump is Left Shift and Space does not jump");
  g.keys = nullptr;
  g.free_all();
  open(g, rng, chamber(json::object()));
  g.keys = held_keys;
  held_keys[SDL_SCANCODE_1] = 1;
  step(g, 1.0f / 60);
  held_keys[SDL_SCANCODE_1] = 0;
  check(!g.pause_on && g.key("jump") == SDL_SCANCODE_SPACE, "portal off keys: no pause key and jump stays on its default");
  g.keys = nullptr;
  g.free_all();

  json picker = chamber(json::object());
  picker["prompt"] = "portal check";
  picker["chamber_select"] = {{{"label", "00"}, {"stage", "stage zero"}, {"name", "ROOM 00"}},
                              {{"label", "01"}, {"stage", "stage one"}}, {{"label", "02"}, {"stage", "stage two"}}};
  title(g, rng, picker);
  write_atomic(user_file("relay_reached.json"), json({{g.chain, json::array({"stage two"})}}).dump());
  const auto front_items = g.menu_items();
  g.menu_choose(1);
  const bool grid = g.ui && !g.ui->panels.empty() && g.ui->panels.back().items.size() == 4 && g.ui->panels.back().cols == 6;
  const auto& cells = grid ? g.ui->panels.back().items : std::vector<Ui::MenuItem>{};
  check(front_items == std::vector<std::string>{"PLAY", "CHAMBER SELECT"} && grid && cells[0].on && !cells[1].on && cells[2].on &&
            cells[3].text == "BACK",
        "portal on select: the title has PLAY and CHAMBER SELECT; reached cells are open and locked ones refuse focus");
  g.free_all();
  open(g, rng, picker);
  g.player.position = {0, 0.1f, 14};
  step(g, 1.0f / 60);
  const json reached = json_get(read_json(user_file("relay_reached.json")), g.chain);
  check(heard("win:") && reached.is_array() && reached.size() >= 2, "portal on select: a cleared stage is added to the reached list");
  g.free_all();
  title(g, rng, chamber(json::object()));
  const auto plain_items = g.menu_items();
  check(std::find(plain_items.begin(), plain_items.end(), "CHAMBER SELECT") == plain_items.end(),
        "portal off select: without chamber_select the title has no chamber page");
  g.free_all();

  json ending = chamber({{"result", {{"title", "OUT"}, {"lines", "TIME {time}  DEATHS {deaths}"}}}});
  open(g, rng, ending);
  g.player.position = {0, 0.1f, 14};
  step(g, 1.0f / 60);
  step(g, 1.0f / 60);
  const bool panel = g.ui && !g.ui->panels.empty() && g.ui->panels.back().items.size() == 2 &&
                     g.ui->panels.back().items[0].text == "PLAY AGAIN" && g.ui->panels.back().items[1].text == "MENU" &&
                     g.ui->panels.back().title == "OUT" && g.ui->panels.back().text.find("TIME 0:00:0") == 0;
  check(g.state == "win" && panel, "portal on result: the last stage ends on a result panel with PLAY AGAIN and MENU");
  g.free_all();
  open(g, rng, chamber(json::object()));
  g.player.position = {0, 0.1f, 14};
  step(g, 1.0f / 60);
  step(g, 1.0f / 60);
  check(g.state == "win" && (!g.ui || g.ui->panels.empty()) && g.hud.rfind("LEVEL CLEAR", 0) == 0,
        "portal off result: the win ends as before with no panel");
  g.free_all();
}
