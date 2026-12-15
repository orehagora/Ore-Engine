// --sim extras_c_checks: one check per mechanic, each loads a walking-sim record with ONLY its own key and watches the
// running game (events heard, flags, state after the 60-a-second step); time is injected (step), nothing waits.
#include "extras_c.h"
#include "game.h"
#include "library.h"
#include "pack.h"
#include "combat.h"
#include "guns.h"
#include "ui_kit.h"
#include "ps1.h"
#include <memory>
void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt = 1.0f / 60);
Xc::json record(const std::string& prompt);

namespace Xc {
namespace {
struct Run { GodotRng rng{11}; Game g; std::vector<std::pair<std::string, std::string>> ev;
  int n(const std::string& e, const std::string& w = "") const { int c = 0; for (auto& [a, b] : ev) c += a == e && (w.empty() || b == w); return c; } };
std::unique_ptr<Run> open(const char* key, const json& cfg) {
  auto r = std::make_unique<Run>(); Game& g = r->g; quiet(g, r->rng); Run* p = r.get();
  g.happened = [p](const std::string& e, const std::string& w) { p->ev.push_back({e, w}); };
  g.ready();
  json rec = record("endless walking simulator through meadows, forests and ruins"); rec[key] = cfg;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 300 && g.state != "title"; f++) step(g);
  g.menu_choose(0);
  for (int f = 0; f < 30; f++) step(g);
  return r;
}
void run(Game& g, double s) { for (int i = 0, n = (int)(s * 60); i < n; i++) step(g); }
std::unique_ptr<Run> open_with(const json& keys) { // the record with these keys, played by the auto-player
  auto r = std::make_unique<Run>(); Game& g = r->g; quiet(g, r->rng); Run* p = r.get();
  g.happened = [p](const std::string& e, const std::string& w) { p->ev.push_back({e, w}); };
  g.ready();
  json rec = record("endless walking simulator through meadows, forests and ruins"); rec.update(keys);
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 300 && g.state != "title"; f++) step(g);
  g.menu_choose(0);
  for (int f = 0; f < 30; f++) step(g);
  return r;
}
json combat() { return {{"health", 20}}; }
json crew(int n) { return {{"relative", true}, {"player_team", -1}, {"teams", {{{"name", "CREW"}, {"kind", "skeleton_warrior"}, {"n", n}, {"at", {0, 0.5, -8}}}}}}; }
int shots(Game& g, double s) { // the repeater (auto) in hand and drawn, then its trigger held for s seconds: shots fired
  g.guns->pick(1);
  for (int i = 0; i < 60; i++) g.guns->trigger = false, g.guns->tick(1.0f / 60);
  int n = 0;
  for (int i = 0; i < (int)(s * 60); i++) { double t = g.guns->_shot_t; g.guns->trigger = true, g.guns->tick(1.0f / 60); n += g.guns->_shot_t != t; }
  return n;
}
}

// the mechanics in play: each one's effect on the running game, used by the auto-player (the live hooks in extras_c_game.cpp)
static void live_checks() {
  { auto r = open_with({{"pack", {{"slots", 6}}}, {"brew", {{"recipes", {{{"in", {"herb", "water"}}, {"out", "potion"}}}}, {"give", {{"herb", 1}, {"water", 1}}}}}}); Game& g = r->g; run(g, 4);
    auto o = open_with({{"pack", {{"slots", 6}}}}); run(o->g, 4);
    check(g.pack->count("potion") == 1 && g.pack->count("herb") == 0 && r->n("brewed", "potion") == 1 && o->g.pack->count("potion") == 0, "brew live: the auto-player brews the bag's herb and water into a potion (none without \"brew\")"); }
  { auto r = open_with({{"quiz", {{"questions", {{{"q", "2+2"}, {"choices", {"3", "4"}}, {"answer", 1}}, {{"q", "sky"}, {"choices", {"blue", "red"}}, {"answer", 0}}}}}}}); Game& g = r->g; run(g, 12);
    check(g.xc->quiz->done() && Ui::value(g, "quiz_right") == 2 && r->n("quiz", "right") == 2, "quiz live: each question is asked on a panel, the auto-player answers, the score counts 2 right"); }
  { auto r = open_with({{"pet_care", {{"decay", {{"hunger", 0.1}, {"clean", 0.02}, {"fun", 0.02}}}}}}); Game& g = r->g; run(g, 15);
    double low = 1; for (auto& [n, v] : g.xc->pet->need) low = std::min(low, v);
    check(low > 0 && g.xc->pet->health == 1 && Ui::value(g, "pet_hunger") > 0, "pet live: a hunger that empties in 10 s is kept up by the auto-player's feeding, cleaning and play (HUD bars)"); }
  { auto r = open_with({{"combat", combat()}, {"guns", json::object()}, {"overheat", {{"rate", 0.25}, {"cool", 0.5}, {"resume", 0.2}}}}); Game& g = r->g;
    auto o = open_with({{"combat", combat()}, {"guns", json::object()}});
    bool armed = g.guns && g.guns->armed() && o->g.guns && o->g.guns->armed();
    int hot = armed ? shots(g, 1) : 0, cold = armed ? shots(o->g, 1) : 0;
    check(armed && hot == 4 && cold > hot && r->n("overheat", "locked") >= 1, fmt("overheat live: four shots heat the gun and it locks (%d shots in 1 s, %d without \"overheat\")", hot, cold)); }
  { auto r = open_with({{"combat", combat()}, {"guns", json::object()}, {"dual_wield", json::object()}}); Game& g = r->g;
    auto o = open_with({{"combat", combat()}, {"guns", json::object()}});
    bool armed = g.guns && g.guns->armed() && o->g.guns && o->g.guns->armed();
    int two = armed ? shots(g, 0.5) : 0, one = armed ? shots(o->g, 0.5) : 0;
    check(armed && two >= one * 2 - 1 && one > 0 && r->n("dual") >= 1, fmt("dual wield live: two guns fire twice as often (%d shots in 0.5 s, %d with one)", two, one)); }
  { auto r = open_with({{"combat", combat()}, {"suits", {{"fire", {{"hits", 1}}}}}}); Game& g = r->g;
    auto at = g.xc->stands[0]; g.player.position = glm::vec3(at[0] + 0.9f, g.player.position.y, at[2]); run(g, 0.2); // beside the stand (it is solid)
    bool worn = g.xc->suit->name == "fire"; int hp = g.arena->life.hp; g.arena->life.hurt(3); run(g, 1);
    bool kept = g.arena->life.hp == hp && g.xc->suit->name.empty(); g.arena->life.hurt(3); run(g, 1);
    check(worn && kept && g.arena->life.hp == hp - 3 && r->n("suit", "lost") == 1, fmt("suits live: walking into the stand puts the fire suit on (%d), it takes the first hit and is lost (%d), the next hit hurts (%d of %d)", worn, kept, g.arena->life.hp, hp)); }
  { auto r = open_with({{"sit", json::object()}}); Game& g = r->g; auto s = g.xc->seats[0];
    for (int i = 0; i < 600 && !r->n("sat"); i++) step(g);
    run(g, 2); // held in the seat
    bool sat = r->n("sat") == 1;
    float in_seat = glm::length(glm::vec2(g.player.position.x - s[0], g.player.position.z - s[2]));
    run(g, 3);
    check(sat && r->n("stood") == 1 && in_seat < 0.1f, fmt("sit live: the auto-player walks to the bench, sits (%d) held in the seat (%.2f m off it 2 s later), stands up after a while (%d)", r->n("sat"), in_seat, r->n("stood"))); }
  { auto r = open_with({{"pack", {{"money", 200}}}, {"bribe", {{"base", 50}, {"per_heat", 25}, {"chance", 1}}}}); Game& g = r->g; g.set_flag("wanted"); run(g, 4);
    check(!g.flag("wanted") && g.pack->money == 125 && r->n("bribed") == 1, "bribe live: wanted, the auto-player pays 75 from the wallet and is wanted no more"); }
  { auto r = open_with({{"combat", combat()}, {"instrument", {{"songs", {{{"name", "heal"}, {"notes", "CEG"}, {"effect", "heal"}}}}}}}); Game& g = r->g; g.arena->life.hurt(5); run(g, 12);
    check(g.flag("song_heal") && g.arena->life.hp == g.arena->life.max_hp && r->n("song", "heal") == 1, "instrument live: the auto-player plays C E G on the notes panel, the song heals"); }
  { auto r = open_with({{"maze", {{"w", 4}, {"h", 4}, {"seed", 3}}}}); Game& g = r->g; size_t route = g.xc->maze_path.size();
    for (int i = 0; i < 90 * 60 && !g.flag("maze_out"); i++) step(g);
    check(g.flag("maze_out") && route >= 8 && r->n("maze", "out") == 1, fmt("maze live: a 4 x 4 maze of walls is built round the start, the auto-player walks its %d-cell route out", (int)route - 1)); }
  { auto r = open_with({{"combat", combat()}, {"bots", crew(3)}, {"spectate", json::object()}}); Game& g = r->g; run(g, 1);
    g.arena->life.hurt(1000); run(g, 0.2);
    View v; Xc::view(g, v); glm::vec3 eye = glm::vec3(glm::inverse(v.view)[3]);
    bool near = false; for (auto& m : g.arena->mobs.live) near |= m->brain && glm::distance(eye, m->p) < 6;
    check(g.xc->watching >= 0 && near && r->n("spectating") >= 1, "spectate live: down, the camera follows a living bot from behind"); }
  { auto r = open_with({{"combat", combat()}, {"bots", crew(4)}, {"vote", {{"every", 3}}}}); Game& g = r->g; run(g, 1); // a round at 3 s of play
    size_t before = 0; for (auto& m : g.arena->mobs.live) before += m->brain != nullptr;
    run(g, 2.5);
    size_t after = 0; for (auto& m : g.arena->mobs.live) after += m->brain && m->hp > 0;
    check(before == 4 && after == 3 && g.xc->votes == 1, fmt("vote live: a round over the four bots, the auto-player votes, the most voted leaves (%d -> %d)", (int)before, (int)after)); }
  { // creature-animation (motion.cpp): a hurt creature plays its hit, a killed one its death, in its category's set
    auto r = open_with({{"combat", {{"health", 20}, {"place", {{{"kind", "zombie"}, {"at", {0, 0.5, -6}}}}}}}}); Game& g = r->g;
    MobP m; for (auto& c : g.arena->mobs.live) if (c->moves) m = c;
    std::string cat = m ? m->anim.anim : "", hit, die;
    if (m) g.arena->mobs.hurt(m, 1, m->p, false), hit = m->anim.state, g.arena->mobs.hurt(m, 1e6f, m->p, false), die = m->anim.state;
    check(m && cat != "static" && hit == "hit" && die == "die", "creature animation: a placed zombie's " + cat + " set plays hit when hurt and die when killed"); }
}

void checks() {
  { auto r = open("spectate", {{"alive", {true, false, true, false}}}); Game& g = r->g;
    check(r->g.xc && Xc::act(g, "spectate", "1") == "0" && Xc::act(g, "spectate", "1") == "2" && Xc::act(g, "spectate", "-1") == "0", "spectate: record key -> the game follows the next living seat"); }
  { auto r = open("brew", {{"recipes", {{{"in", {"herb", "water"}}, {"out", "potion"}}}}}); Game& g = r->g;
    check(Xc::act(g, "brew", "water,herb") == "potion" && r->n("brewed", "potion") == 1 && Xc::act(g, "brew", "herb").empty(), "brew: items in any order make a potion, event heard"); }
  { auto r = open("vote", {{"abstain", true}}); Game& g = r->g;
    check(Xc::act(g, "vote", "0.1,0.9,0.2") == "1" && r->n("vote_out", "1") == 1 && Xc::act(g, "vote", "0.5,0.5") == "-1", "vote: AI ballots remove the most suspected, a tie removes nobody"); }
  { auto r = open("summons", {{"spirit", {{"count", 2}, {"time", 5}, {"cooldown", 8}}}}); Game& g = r->g;
    bool a = Xc::act(g, "cast", "spirit") == "spirit", b = Xc::act(g, "cast", "spirit").empty(); run(g, 6); bool c = r->g.xc->sm->count("spirit") == 0; run(g, 3);
    check(a && b && c && Xc::act(g, "cast", "spirit") == "spirit", "summons: cast, cooldown, expiry through the play step"); }
  { auto r = open("pet_care", {{"decay", {{"hunger", 0.5}, {"clean", 0}, {"fun", 0}}}, {"hurt_s", 1}}); Game& g = r->g; run(g, 4);
    bool hurt = r->g.xc->pet->health < 1 && r->n("pet_mood") >= 1; Xc::act(g, "care", "hunger"); Xc::act(g, "care", "hunger");
    check(hurt && r->g.xc->pet->need["hunger"] > 0.5, "pet_care: neglect hurts the pet over play time, feeding refills"); }
  { auto r = open("overheat", {{"rate", 0.5}, {"cool", 1}, {"resume", 0.3}}); Game& g = r->g;
    bool a = Xc::act(g, "fire") == "ok", b = Xc::act(g, "fire") == "ok", c = Xc::act(g, "fire").empty(); run(g, 1);
    check(a && b && c && r->n("overheat", "locked") == 1 && r->n("overheat", "cooled") == 1 && Xc::act(g, "fire") == "ok", "overheat: full heat locks the weapon, play time cools it"); }
  { auto r = open("quiz", {{"questions", {{{"q", "2+2"}, {"choices", {"3", "4"}}, {"answer", 1}}, {{"q", "capital"}, {"text", "Paris"}}}}}); Game& g = r->g;
    Xc::act(g, "answer", "1"); Xc::act(g, "answer", "paris");
    check(r->n("quiz", "right") == 2 && r->g.xc->quiz->done(), "quiz: choice and typed answers are heard as right"); }
  { auto r = open("suits", {{"fire", {{"hits", 1}, {"time", 3}}}}); Game& g = r->g; Xc::act(g, "wear", "fire");
    bool a = Xc::act(g, "hit") == "absorbed"; Xc::act(g, "wear", "fire"); run(g, 4);
    check(a && r->n("suit", "lost") == 1 && Xc::act(g, "hit").empty(), "suits: the suit absorbs a hit, then runs out of time"); }
  { auto r = open("sit", {{"radius", 2}, {"seats", json::array({json::array({50, 0, 50}), json::array({0, 0, 0})})}}); Game& g = r->g; g.player.position = glm::vec3(0, 0, 0);
    Xc::act(g, "stand"), r->ev.clear(); // the auto-player may have sat down already (the live hook): from standing
    bool a = Xc::act(g, "sit") == "1"; Xc::act(g, "stand"); g.player.position = glm::vec3(20, 0, 0);
    check(a && r->n("sat") == 1 && Xc::act(g, "sit").empty() && r->g.xc->sit->seat == -1, "sit: the nearest seat in reach, none out of reach"); }
  { auto r = open("bribe", {{"base", 50}, {"per_heat", 25}, {"chance", 1}, {"wallet", 120}, {"heat", 2}}); Game& g = r->g;
    bool a = Xc::act(g, "bribe") == "clear"; bool b = Xc::act(g, "bribe").empty();
    check(a && b && r->g.xc->wallet == 20 && r->n("bribed") == 1, "bribe: pays the price (base + heat), heat cleared, a poor player refused"); }
  { json rec = record("endless walking simulator through meadows, forests and ruins"); rec["pack"] = {{"slots", 6}, {"money", 100}};
    auto r = std::make_unique<Run>(); Game& g = r->g; quiet(g, r->rng); g.ready(); rec["bribe"] = {{"base", 40}, {"chance", 1}, {"heat", 0}}; g.load_record(Game::prepare(rec));
    for (int f = 0; f < 300 && g.state != "title"; f++) step(g);
    check(g.pack && g.xc && Xc::act(g, "bribe") == "clear" && g.pack->money == 60 && Xc::act(g, "bribe") == "clear" && Xc::act(g, "bribe").empty() && g.pack->money == 20, "bribe: spends the pack's wallet (g.pack money), refuses when short"); }
  { auto r = open("instrument", {{"songs", {{{"name", "rain"}, {"notes", "CDE"}}}}}); Game& g = r->g; for (char n : std::string("GCDE")) Xc::act(g, "note", std::string(1, n));
    check(r->n("song", "rain") == 1 && g.flag("song_rain"), "instrument: notes in order play a song, its flag is set"); }
  { auto r = open("dual_wield", {{"cooldown", {0.5, 0.2}}}); Game& g = r->g; bool a = Xc::act(g, "fire_dual", "both") == "2"; run(g, 0.3);
    check(a && Xc::act(g, "fire_dual", "0").empty() && Xc::act(g, "fire_dual", "1") == "1", "dual_wield: each hand has its own cooldown through play time"); }
  { auto r = open("maze", {{"w", 9}, {"h", 7}}); Game& g = r->g; bool ok = true; for (int s = 1; s <= 5; s++) ok &= Xc::act(g, "maze", std::to_string(s)) == "solvable";
    check(ok && r->n("maze", "solvable") == 5, "maze: every seeded maze is solvable"); }
  { auto r = open("code_lock", {{"code", "42"}, {"tries", 2}, {"lock_s", 5}}); Game& g = r->g; for (char d : std::string("1112")) Xc::act(g, "digit", std::string(1, d));
    Xc::act(g, "digit", "4"); Xc::act(g, "digit", "2"); bool still = !g.flag("code_open"); run(g, 6); Xc::act(g, "digit", "4"); Xc::act(g, "digit", "2");
    run(g, 0.1);
    check(still && g.flag("code_open") && r->n("unlocked", "42") == 1, "code_lock: wrong tries lock it for a time, then the code sets the flag"); }
  { bool ok = Spectate::next({true, false}, 0) == 0 && tally({0, 1}, 2) == -1; check(ok, "extras_c: logic helpers (spectate wrap, tie)"); }
  live_checks();
}
}
