// --sim checks for extras_a (extras_a.h, extras_a_game.cpp): each mechanic is switched on by its own record key on a floor
// level, then a Ui action, a step or a draw shows the effect in the running game (time stepped, nothing waits).
#include "extras_a.h"
#include "game.h"
#include "hud.h"
#include "combat.h"
#include "library.h"
#include "pack.h"
#include "ui_kit.h"
#include "vehicle.h"
#include <SDL3/SDL_scancode.h>
#include <cmath>
using namespace Extras;
using nlohmann::json;
void check(bool ok, const std::string& what); // sim.cpp
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);

namespace {
uint8_t KEYS_W[512] = {}, KEYS_D[512] = {}, KEYS_NONE[512] = {}; // SDL scancodes held (W: forward, D: right)
struct KeyInit { KeyInit() { KEYS_W[SDL_SCANCODE_W] = 1, KEYS_D[SDL_SCANCODE_D] = 1; } } key_init;
struct ExtrasARun { GodotRng rng{5}; Game g; std::vector<std::pair<std::string, std::string>> ev; };
std::unique_ptr<ExtrasARun> open(const std::string& name, const json& extra) {
  json r = {{"prompt", name}, {"title", "EXTRAS CHECK"}, {"genre", "Walking sim"}, {"fp", true}, {"start", {0, 0.1, 0}}, {"goal", {0, 50, -10}},
            {"mover", {{"speed", 4}, {"accel", 30}, {"gravity", 22}, {"jump", 1}}}, {"cam", {{"offset", {0, 4, 6.5}}}},
            {"items", {{{"p", {0, -0.25, 0}}, {"s", {200, 0.5, 200}}, {"c", "#556655"}}}}};
  for (auto& [k, v] : extra.items()) r[k] = v;
  auto o = std::make_unique<ExtrasARun>();
  ExtrasARun* p = o.get();
  quiet(o->g, o->rng);
  o->g.happened = [p](const std::string& e, const std::string& w) { p->ev.push_back({e, w}); };
  o->g.ready(), o->g.ai = false;
  o->g.load_record(Game::prepare(r));
  for (int f = 0; f < 300 && o->g.state != "title"; f++) step(o->g, 1.0f / 60);
  o->g.menu_choose(0);
  for (int f = 0; f < 30; f++) step(o->g, 1.0f / 60);
  return o;
}
int count(const ExtrasARun& r, const std::string& e, const std::string& w = "") {
  int n = 0;
  for (auto& [a, b] : r.ev) n += a == e && (w.empty() || b == w);
  return n;
}
void steps(Game& g, int n) { for (int i = 0; i < n; i++) step(g, 1.0f / 60); }
std::vector<uint8_t> shot(const Game& g, int w = 64, int h = 48) { // the HUD's own drawing on a mid-grey frame
  std::vector<uint8_t> px((size_t)w * h * 4, 100);
  hud_draw(g, px.data(), w, h, glm::vec2(-1));
  return px;
}
}

void Extras::checks() {
  { auto r = open("x select", {{"select", {{"heroes", {"ore", "tall", "boom"}}}}}); Game& g = r->g;
    Ui::act(g, "hero next"); Ui::act(g, "hero pick");
    check(g.ex && count(*r, "hero", "tall") == 1 && !open("x none", {})->g.ex, "character-select: hero next + pick in a running game fire the hero event; no key, no state"); }
  { json pk = {{"items", {{"rock", {{"called", "ROCK"}, {"shape", "ingot"}}}}}, {"slots", 12}, {"stack", 20}};
    float d[2];
    for (int heavy = 0; heavy < 2; heavy++) {
      auto r = open("x carry", {{"pack", pk}, {"carry", {{"limit", 4}, {"weights", {{"rock", 1}}}, {"slow", 0.5}}}}); Game& g = r->g;
      g.pack->add("rock", heavy ? 10 : 1); g.keys = KEYS_W; glm::vec3 a = g.player.position; steps(g, 60); d[heavy] = glm::distance(a, g.player.position);
    }
    check(d[0] > 1 && d[1] < d[0] * 0.75f, "carry-weight: 10 rocks over the limit make the same walk shorter than 1 rock " + std::to_string(d[0]) + " / " + std::to_string(d[1])); }
  { auto r = open("x replay", {{"replay", {{"lap_s", 2}}}}); Game& g = r->g; g.keys = KEYS_D;
    steps(g, 90); g.keys = KEYS_NONE; float farx = 0; for (int i = 0; i < 120; i++) step(g, 1.0f / 60), farx = std::max(farx, std::abs(g.ex->gx));
    check(g.ex && g.ex->rep.t.size() > 5 && farx > 0.5f, "replay-ghost: the first lap is recorded, then the ghost runs it from the start " + std::to_string(g.ex ? g.ex->rep.t.size() : -1) + " " + std::to_string(g.ex ? g.ex->gx : 0) + " px " + std::to_string(g.player.position.x) + " t " + std::to_string(g.ex ? g.ex->t : -1) + " lastx " + std::to_string(g.ex && !g.ex->rep.x.empty() ? g.ex->rep.x.back() : -1)); }
  { auto r = open("x custom", {{"customise", {{"slots", {{"hair", {"red", "blue"}}}}}}}); Game& g = r->g;
    Ui::act(g, "custom hair 1");
    check(count(*r, "custom", "hair") == 1 && g.ex->cust.at["hair"] == 1 && g.hud == "hair blue", "character-customiser: the custom action cycles a slot and shows the choice"); }
  { auto r = open("x board", {{"dice_board", {{"spaces", {{{"effect", ""}}, {{"effect", ""}}, {{"effect", ""}}, {{"effect", ""}}, {{"effect", ""}}, {{"effect", ""}}, {{"effect", ""}}, {{"effect", ""}}}}}}}); Game& g = r->g;
    for (int i = 0; i < 3; i++) Ui::act(g, "roll");
    check(count(*r, "roll") == 3 && g.ex->board.pos + 8 * g.ex->board.laps >= 3 && g.hud.rfind("ROLL", 0) == 0, "board-movement-dice: three rolls move the piece round the board"); }
  { auto r = open("x dice", {{"dice_board", {{"bot_every", 2}, {"spaces", {{{"effect", ""}}, {{"effect", ""}}, {{"effect", ""}}}}}}}); Game& g = r->g;
    for (int f = 0; f < 60 * 3; f++) step(g, 1.0f / 60);
    int human = count(*r, "roll");
    g.ai = true;
    for (int f = 0; f < 60 * 7; f++) step(g, 1.0f / 60);
    int d = 0;
    for (auto& [e, w] : r->ev) if (e == "roll") d = atoi(w.c_str());
    check(human == 0 && count(*r, "roll") >= 3 && d >= 1 && d <= 6, "dice: nobody rolls for the player; the auto-player rolls every 2 s (" + std::to_string(count(*r, "roll")) + " rolls in 7 s, the last a " + std::to_string(d) + " of 1-6)"); }
  { json sp = json::array(); // board-world: the spaces drawn in a ring (space 0 at the top), the piece on its space; once round is a lap
    for (int i = 0; i < 8; i++) sp.push_back({{"effect", ""}});
    auto r = open("x board world", {{"dice_board", {{"spaces", sp}, {"board", json::object()}}}}), off = open("x board plain", {{"dice_board", {{"spaces", sp}}}});
    Game& g = r->g;
    auto top = [](const Game& g) { auto px = shot(g); size_t i = ((size_t)(24 - 15) * 64 + 32) * 4; return px[i] != 100 || px[i + 1] != 100; }; // space 0: 0.32 * 48 above the middle
    bool drawn = top(g), plain = !top(off->g);
    for (int i = 0; i < 10; i++) Ui::act(g, "roll");
    check(drawn && plain && count(*r, "lap") >= 1 && g.ex->lap_said == g.ex->board.laps,
          "board-world: \"board\" draws the spaces in a ring (without it none), ten rolls go round it: lap events " + std::to_string(count(*r, "lap"))); }
  { json combat = {{"place", {{{"kind", "zombie"}, {"at", {0, 0, -6}}}}}}; double hp[2] = {0, 0};
    for (int on = 0; on < 2; on++) {
      json ex = {{"combat", combat}};
      if (on) ex["damage_types"] = {{"kind", "fire"}, {"table", {{"zombie", {{"fire", 2}}}}}};
      auto r = open("x dmg", ex); Game& g = r->g;
      if (!g.arena || g.arena->mobs.live.empty()) { hp[on] = -1; continue; }
      double h0 = g.arena->mobs.live[0]->hp; g.arena->mobs.hurt(g.arena->mobs.live[0], 3, g.player.position, false); hp[on] = h0 - g.arena->mobs.live[0]->hp;
    }
    check(hp[0] > 0 && std::abs(hp[1] - 2 * hp[0]) < 1e-6, "damage-types-resist: a fire hit on a zombie weak to fire does double through Mobs::hurt"); }
  { auto r = open("x breed", {{"breeding", {{"grow_s", 5}, {"baby", 1}}}}); Game& g = r->g;
    Ui::act(g, "breed cow pig"); int born = count(*r, "born", "cow"); steps(g, 400);
    check(born == 1 && count(*r, "grown", "cow") == 1 && g.ex->babies[0].adult, "breeding-family: two parents make a baby that grows up while the game runs"); }
  { auto r = open("x ping", {{"pings", {{"ttl", 3}, {"max", 2}}}}); Game& g = r->g;
    Ui::act(g, "ping"); Ui::act(g, "ping"); Ui::act(g, "ping"); size_t n = g.ex->pings.size(); steps(g, 240);
    check(n == 2 && g.ex->pings.empty() && count(*r, "ping") == 3, "ping-markers: pings from the player's spot, capped at 2, gone after their time"); }
  { json lang = {{"default", "en"}, {"text", {{"fr", {{"HERO ore", "HEROS ore"}}}, {"en", json::object()}}}};
    auto a = open("x lang", {{"language", lang}}); a->g.hud = "HERO ore", a->g.hud_t = 5; auto p0 = shot(a->g);
    Ui::act(a->g, "language fr"); auto p1 = shot(a->g); auto p2 = shot(open("x lang0", {})->g);
    check(a->g.ex->lang == "fr" && p0 != p1, "subtitles-language: the shown line is drawn again in the chosen language"); (void)p2; }
  { auto r = open("x evo", {{"evolve", {{"forms", {{{"at", 5}, {"mult", 2}}}}}}}); Game& g = r->g;
    steps(g, 3); bool low = r->g.ex->form == -1 && count(*r, "evolve") == 0; Ui::set(g, "level", 6); steps(g, 3);
    check(low && g.ex->form == 0 && count(*r, "evolve") == 1 && Extras::speed(g) == 2.0f, "transform-evolve: reaching the level changes the form once and doubles the speed"); }
  { auto r = open("x gacha", {{"gacha", {{"prizes", {{{"id", "junk"}, {"weight", 9}}, {{"id", "gem"}, {"weight", 1}}}}, {"pity", 5}, {"pity_prize", "gem"}}},
                              {"pack", {{"items", {{"junk", {{"shape", "ingot"}}}, {"gem", {{"shape", "ingot"}}}}}, {"slots", 12}, {"stack", 99}}}}); Game& g = r->g;
    for (int i = 0; i < 40; i++) Ui::act(g, "pull");
    check(count(*r, "pull") == 40 && count(*r, "pull", "gem") >= 8 && g.pack->count("junk") + g.pack->count("gem") == 40, "slot-machine-gacha: forty pulls give weighted prizes into the bag, the pity prize at least every fifth"); }
  { auto r = open("x veh", {{"vehicles", {{{"kind", "car"}, {"at", {6, -6}}, {"yaw", 0}}}}, {"vehicle_damage", {{"hp", 100}, {"per_speed", 2}, {"min_speed", 5}, {"slow", 0.5}}}}); Game& g = r->g;
    bool ok = g.rides && !g.rides->list.empty();
    if (ok) { Ride& v = g.rides->list[0]; v.bumped = true, v.vel = {0, 0, -30}; Extras::ride(g, v, 30); ok = g.ex->wreck.hp == 40 && count(*r, "crash") == 1 && glm::length(v.vel) < 30 * 0.8f; }
    check(ok, "vehicle-damage: a 30 m/s bump costs 60 hp, fires crash and slows the car"); }
  { auto r = open("x wear", {{"wardrobe", {{"slots", {{"head", {{"cap", "head_cap"}, {"crown", "head_crown"}}}}}}}}); Game& g = r->g;
    Ui::act(g, "wear head crown"); Ui::act(g, "wear head sock");
    check(count(*r, "wear", "crown") == 1 && wear_part(g.rec, g.ex->wear, "head") == "head_crown" && count(*r, "wear") == 1, "wearable-cosmetics: the wear action equips a listed item and refuses others"); }
  { auto r = open("x tourney", {{"bracket", {{"entrants", {"a", "b", "c", "d"}}}}}); Game& g = r->g;
    for (int i = 0; i < 3; i++) Ui::act(g, "tourney");
    check(count(*r, "tourney") == 3 && count(*r, "champion") == 1 && !bracket_champion(g.ex->br).empty(), "tournament-bracket: three matches from four entrants end in one champion"); }
  { auto on = open("x filt", {{"filters", {{"play", {{"tint", {0.5, 1, 1}}}}}}}); auto off = open("x filt0", {}); auto a = shot(on->g), b = shot(off->g);
    check(a[0] < b[0] && a[1] == b[1], "screen-filters: the play state's tint darkens red in the drawn HUD frame and nothing else"); }
}
