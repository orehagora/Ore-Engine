// --sim checks for cover_shooting (cover.h): old records unchanged; the player snaps to cover, is hidden from the front
// and open from the side, pops out by aiming, blind fires; a bot picks cover facing its foe, hides and pops out in
// turns, is shielded while hidden and leaves when flanked; a bot flanks a player who stays hidden; the auto-player takes
// cover, blind fires, pops out and earns the cover achievement. Time injected (60 steps a second), no real waiting.
#include "achievements.h"
#include "bots.h"
#include "combat.h"
#include "cover.h"
#include "game.h"
#include "gdmath.h"
#include "guns.h"
#include "orbit.h"
#include <SDL3/SDL_scancode.h>
#include <filesystem>
using nlohmann::json;
using namespace gd;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
void sim_achievements(Game& g, json& earned, const double& t);

static uint8_t g_keys[512];

// The demo record: a 60 m floor; the player's cover P0 at (0, -2) facing -z, the far side's Q at (0, -14) facing +z.
static json demo(const json& tmpl, const json& bots, bool cover = true) {
  json r = {{"title", "COVER CHECK"}, {"prompt", "cover check"}, {"genre", "Walking sim"}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]}, {"start", {0, 0.1, 0}}, {"goal", {20, 0, 28}},
            {"items", {{{"p", {0, -0.25, 0}}, {"s", {60, 0.5, 60}}, {"c", "#556655"}}}},
            {"combat", {{"health", 20}}}, {"guns", {{"carry", {"repeater"}}, {"ammo", {{"heavy", 300}}}}}, {"orbit", json::object()}, {"bots", bots}};
  if (cover) r["cover"] = {{"flank_after", 2}, {"points", {{{"at", {0, 0, -2}}, {"face", {0, -1}}}, {{"at", {0, 0, -14}}, {"face", {0, 1}}}}}};
  return r;
}
static const json RED_V_BLUE = {{"player_team", -1}, {"teams", {{{"name", "RED"}, {"n", 0}}, {{"name", "BLUE"}, {"n", 0}}}}};
static const json PLAYER_BLUE = {{"player_team", 1}, {"teams", {{{"name", "RED"}, {"n", 0}}, {{"name", "BLUE"}, {"n", 0}}}}};

struct CoverRun { GodotRng rng{5}; Game g; };
static std::unique_ptr<CoverRun> play(const json& rec, bool ai = false) {
  auto r = std::make_unique<CoverRun>();
  Game& g = r->g;
  quiet(g, r->rng);
  g.ready();
  g.ai = ai;
  memset(g_keys, 0, sizeof g_keys);
  g.keys = g_keys;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, 1.0f / 60);
  if (!ai) g.menu_choose(0);
  return r;
}
static void ticks(Game& g, float s) { for (int i = 0, n = (int)lroundf(s * 60); i < n; i++) step(g, 1.0f / 60); }
static MobP bot(Game& g, glm::vec3 at, int team, float yaw) {
  Mobs& m = g.arena->mobs;
  MobP c = m.spawn("zombie", at);
  c->hp = 1000;
  m.bots->attach(m, *c, team, "normal", "repeater");
  c->brain->goal = glm::vec3(INFF), c->brain->yaw = yaw, c->brain->max_hp = 1000;
  return c;
}
static void press_cover(Game& g) {
  g_keys[(SDL_Scancode)Game::dkey("cover")] = 1, step(g, 1.0f / 60);
  g_keys[(SDL_Scancode)Game::dkey("cover")] = 0, step(g, 1.0f / 60);
}
static float flat(glm::vec3 a, glm::vec3 b) { return glm::length(glm::vec2(a.x - b.x, a.z - b.z)); }

static void player(const json& tmpl) {
  auto o = play(demo(tmpl, RED_V_BLUE, false));
  check(!o->g.arena->mobs.cover, "cover: no \"cover\", no cover (old records unchanged)");
  auto r = play(demo(tmpl, PLAYER_BLUE));
  Game& g = r->g;
  Mobs& m = g.arena->mobs;
  Cover& cv = *m.cover;
  g.arena->life.hp = g.arena->life.max_hp = 1000;
  g.player.position = {0.9f, 0.1f, -1.2f};
  press_cover(g);
  ticks(g, 0.5f);
  bool snapped = cv.at == 0 && flat(g.player.position, cv.points[0].at) < 0.15f;
  MobP red = bot(g, {0, 0.1f, -12}, 0, 0); // facing +z, the player in front of it beyond the cover
  float hp = g.arena->life.hp;
  ticks(g, 2);
  bool front = Cover::hidden(m, nullptr, {0, 1.5f, -12}), side = Cover::hidden(m, nullptr, {12, 1.5f, -2});
  int hidden_shots = red->brain->shots;
  float blind = cv.blind_shot(g);
  g.orbit->buttons = 4; // aim: pop out
  ticks(g, 4); // it sees, takes its own cover, peeks, reacts
  bool popped = cv.out && cv.pops == 1 && !Cover::hidden(m, nullptr, {0, 1.5f, -12});
  int out_shots = red->brain->shots;
  float blind_out = cv.blind_shot(g);
  g.orbit->buttons = 0;
  step(g, 1.0f / 60), step(g, 1.0f / 60);
  bool back = !cv.out && Cover::hidden(m, nullptr, {0, 1.5f, -12});
  press_cover(g);
  check(snapped && front && !side && hidden_shots == 0 && hp == 1000 && blind == cv.blind && popped && out_shots > 0 && blind_out == 0 && back && cv.at == -1 && cv.takes == 1,
        fmt("cover: Caps Lock snaps the player onto the point; hidden from the front (a bot facing it fires %d shots in 2 s), open from the side; blind fire +%.0f deg; "
            "aiming pops out (the bot then fires %d), letting go hides again, Caps Lock leaves [%d%d%d %.0f %d%d%d %d %d]",
            hidden_shots, blind, out_shots, snapped, front, side, hp, popped, back, cv.at, cv.takes, cv.pops));
}

static void bots_use(const json& tmpl) {
  auto r = play(demo(tmpl, RED_V_BLUE));
  Game& g = r->g;
  Mobs& m = g.arena->mobs;
  Cover& cv = *m.cover;
  MobP red = bot(g, {2, 0.1f, -17}, 0, 0), blue = bot(g, {0, 0.1f, 2}, 1, (float)PI);
  bool took = false, hid = false, peeked = false, shielded = false;
  for (int f = 0; f < 60 * 6; f++) {
    blue->p = blue->at = {0, 0.1f, 2}, blue->v = glm::vec3(0); // blue stands where it is (beyond the player's point)
    step(g, 1.0f / 60);
    Brain& b = *red->brain;
    bool at_q = b.cover == 1 && flat(red->p, cv.points[1].at) < 0.9f;
    took |= at_q, hid |= at_q && b.hid, peeked |= at_q && !b.hid && took;
    if (at_q && b.hid && !shielded) { // a shot from blue's side while it hides: no harm
      double before = red->hp;
      g.guns->trace(g.guns->kinds["repeater"], blue->p + glm::vec3(0, 1.4f, 0), normalized(red->p + glm::vec3(0, 0.8f, 0) - blue->p - glm::vec3(0, 1.4f, 0)), blue.get(), 1, false);
      shielded = red->hp == before && Cover::hidden(m, red.get(), blue->p + glm::vec3(0, 1.4f, 0));
    }
  }
  bool flanked = false;
  for (int f = 0; f < 60 && !flanked; f++) { // blue goes round the side: the cover is no good, red leaves it
    blue->p = blue->at = {10, 0.1f, -14}, blue->v = glm::vec3(0);
    step(g, 1.0f / 60);
    flanked = red->brain->cover == -1;
  }
  check(took && hid && peeked && shielded && flanked,
        fmt("cover: a bot runs to the free point facing its foe, hides and pops out in turns, a shot from the front passes it while hidden, it leaves when the foe gets round the side (%s) [%d%d%d%d%d cover %d]",
            red->brain->doing.c_str(), took, hid, peeked, shielded, flanked, red->brain->cover));
}

static void flank(const json& tmpl) {
  auto r = play(demo(tmpl, PLAYER_BLUE));
  Game& g = r->g;
  Mobs& m = g.arena->mobs;
  Cover& cv = *m.cover;
  g.arena->life.hp = g.arena->life.max_hp = 100000;
  g.player.position = {0, 0.1f, -2};
  MobP a = bot(g, {-1, 0.1f, -16}, 0, 0), b = bot(g, {1.5f, 0.1f, -16}, 0, 0);
  ticks(g, 1.5f); // they see the player in the open
  cv.take(g, 0);
  int both = 0;
  MobP who;
  bool seen = false;
  for (int f = 0; f < 60 * 30 && !seen; f++) {
    step(g, 1.0f / 60);
    both = std::max(both, (int)(a->brain->flank.x < INFF * 0.5f) + (int)(b->brain->flank.x < INFF * 0.5f));
    if (!who && cv.flanks) who = a->brain->flank.x < INFF * 0.5f ? a : b;
    if (who)
      for (auto& s : who->brain->seen) seen |= s.player && s.now && cv.at == 0 && !cv.out;
  }
  check(cv.flanks >= 1 && both == 1 && seen, fmt("cover: with the player hidden 2 s, one bot (never both) flanks round the cover and sees the player in it (%d flanks) [a %.1f %.1f %s, b %.1f %.1f %s]", cv.flanks, a->p.x, a->p.z, a->brain->doing.c_str(), b->p.x, b->p.z, b->brain->doing.c_str()));
}

static void auto_player(const json& tmpl) {
  json b = {{"player_team", 1}, {"teams", {{{"name", "RED"}, {"kind", "zombie"}, {"n", 2}, {"at", {0, 0.1, -20}}, {"skill", "easy"}, {"health", 30}}, {{"name", "BLUE"}, {"n", 0}}}}};
  json rec = demo(tmpl, b);
  rec["prompt"] = "cover auto-player";
  rec["achievements"] = {{{"id", "take_cover"}, {"name", "Take Cover"}, {"at", "/ev/cover/blind_fire"}, {"n", 1}, {"plan", "blind fire from cover"}}};
  auto r = play(rec, true);
  Game& g = r->g;
  Cover& cv = *g.arena->mobs.cover;
  json earned = json::array();
  double now = 0;
  sim_achievements(g, earned, now);
  std::string said;
  for (int f = 0; f < 60 * 40 && (earned.empty() || cv.pops == 0); f++) {
    step(g, 1.0f / 60), now = f / 60.0;
    std::string p = g.plan();
    if (said.empty() && p.find("cover") != std::string::npos) said = p;
  }
  std::filesystem::remove(user_file("achievements.json"));
  check(earned.size() == 1 && cv.takes >= 1 && cv.blind_shots > 0 && cv.pops > 0 && !said.empty(),
        fmt("cover: the auto-player takes cover from two bots, blind fires (%d shots), pops out (%d times), earns Take Cover at %.0f s; plan: %s", cv.blind_shots, cv.pops, now, said.c_str()));
}

void cover_checks(const json& tmpl) {
  player(tmpl);
  bots_use(tmpl);
  flank(tmpl);
  auto_player(tmpl);
}
