// squad_companions_and_revive's --sim checks (squad.h): every part of the base with time injected, both worlds, the
// auto-player reviving an ally for an achievement; --sim squad_pic <out.png> puts the squad list and the downed screen on screen.
#include "squad.h"
#include "achievements.h"
#include "combat.h"
#include "game.h"
#include "gdmath.h"
#include "ps1.h"
#include "sandbox.h"
#include <SDL3/SDL_scancode.h>
#include <stb_image_write.h>
using nlohmann::json;
using namespace gd;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
json record(const std::string& prompt);
void sim_achievements(Game& g, json& earned, const double& t);
void tv_frame(Game& g, const Target& target, std::vector<uint8_t>& px); // sim_box.cpp

constexpr float DT = 1.0f / 60;
static void run(Game& g, float s) { for (int i = 0, n = (int)lroundf(s * 60); i < n; i++) step(g, DT); }
static float fd(glm::vec3 a, glm::vec3 b) { return glm::length(glm::vec2(a.x - b.x, a.z - b.z)); }

// The demo record: combat's fixed level (a 40 m floor, a wall 1 x 8 m at x 6) with a squad of one wolf (REX) unless
// `squad` says otherwise; `combat` merged over the base's.
static json demo(const json& tmpl, const json& squad, const json& combat = json::object()) {
  json c = {{"health", 20}, {"hit", {{"damage", 5}, {"reach", 2.2}, {"every", 0.45}}}};
  for (auto& [k, v] : combat.items()) c[k] = v;
  json s = {{"allies", json::array({{{"kind", "wolf"}, {"name", "REX"}, {"at", {2, 0.1, 0}}}})}};
  for (auto& [k, v] : squad.items()) s[k] = v;
  return {{"title", "SQUAD CHECK"}, {"prompt", "squad check"}, {"genre", "Walking sim"}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]}, {"start", {0, 0.1, 0}},
          {"items", {{{"p", {0, -0.25, 0}}, {"s", {40, 0.5, 40}}, {"c", "#556655"}}, {{"p", {6, 1, 0}}, {"s", {1, 2, 8}}, {"c", "#888888"}}}},
          {"combat", c}, {"squad", s}};
}

static void play(Game& g, GodotRng& rng, const json& rec, bool ai) {
  quiet(g, rng);
  g.ready();
  g.ai = ai;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, DT);
  if (!ai) g.menu_choose(0);
  step(g, DT); // the squad comes in with play
}

static std::vector<std::string>* g_said = nullptr;
static void listen(Game& g, std::vector<std::string>& said) {
  g_said = &said;
  g.happened = [](const std::string& e, const std::string& w) { g_said->push_back(w.empty() ? e : e + " " + w); };
}
static int heard(const std::vector<std::string>& s, const std::string& e) { return (int)std::count(s.begin(), s.end(), e); }

void squad_checks(const json& tmpl) {
  GodotRng rng(23);
  {
    Game g, h;
    json plain = demo(tmpl, json::object()), bare = plain;
    plain.erase("squad"), bare.erase("combat");
    play(g, rng, plain, false), play(h, rng, bare, false);
    check(!g.squad && !h.squad && g.arena && g.arena->mobs.live.empty(), "squad: a record without \"squad\" has none (old records unchanged); a walking sim's squad needs \"combat\"");
    g.free_all(), h.free_all();
  }
  { // follow by Nav round the wall; a live rebuild keeps the one ally (no second one spawned)
    Game g;
    play(g, rng, demo(tmpl, json::object()), false);
    Squad& s = *g.squad;
    MobP rex = s.allies.size() == 1 ? s.allies[0].c : nullptr;
    bool on = rex && rex->tame && s.order == "follow" && g.key_lines().size() > 1;
    g.player.position = glm::vec3(10, 0.1f, 0); // the far side of the wall
    size_t path = 0;
    int f = 0;
    for (; f < 60 * 12 && fd(rex->p, g.player.position) > 4.0f; f++) step(g, DT), path = std::max(path, rex->route.pts.size());
    check(on && fd(rex->p, g.player.position) <= 4.0f && path > 2 && rex->route.state > 0,
          fmt("squad: the ally REX spawns tamed and follows round the wall by a Nav path (%zu points), within 4 m in %.1f s", path, f / 60.0f));
    json j = g.save();
    Game h;
    play(h, rng, demo(tmpl, json::object()), false);
    h.load(j);
    int tame = h.arena->mobs.count("tame");
    check(tame == 1 && h.squad->allies.size() == 1 && h.squad->allies[0].c && h.squad->allies[0].c->tame && fd(h.squad->allies[0].c->p, rex->p) < 0.5f,
          fmt("squad: a live rebuild keeps the ally where it was (%d tamed creatures)", tame));
    g.free_all(), h.free_all();
  }
  { // fight: a dusk walker placed near the ally goes for it (nearer than the player); the ally kills it; kills counted
    Game g;
    std::vector<std::string> said;
    play(g, rng, demo(tmpl, {{"allies", json::array({{{"kind", "wolf"}, {"name", "REX"}, {"at", {2, 0.1, 0}}, {"health", 30}, {"damage", 5}}})}}, {{"place", json::array({{{"kind", "zombie"}, {"at", {4, 0.1, -7}}}})}}), false);
    listen(g, said);
    MobP rex = g.squad->allies[0].c, z;
    for (auto& c : g.arena->mobs.live)
      if (!c->tame) z = c;
    double hp0 = rex->hp;
    int f = 0;
    for (; f < 60 * 25 && z->mode != "dead"; f++) step(g, DT);
    check(z->mode == "dead" && rex->hp < hp0 && g.arena->life.hp == 20 && g.arena->stats["killed"].value("zombie", 0) == 1,
          fmt("squad: a dusk walker goes for the nearer ally (REX %.0f/%.0f health, the player untouched), REX kills it in %.1f s", rex->hp, hp0, f / 60.0f));
    g.free_all();
  }
  { // heal: a healer ally mends the player under 60% of health
    Game g;
    std::vector<std::string> said;
    play(g, rng, demo(tmpl, {{"allies", json::array({{{"kind", "h_healer"}, {"name", "MIRA"}, {"heals", true}, {"at", {1.5, 0.1, 1}}}})}}), false);
    listen(g, said);
    g.arena->life.hp = 8;
    run(g, 7);
    check(g.arena->life.hp >= 12 && heard(said, "healed you") >= 1 && squad_achievements(g.rec, json::array()).size() == 3,
          fmt("squad: the healer MIRA mends the player from 8 to %d health (\"healed\" %d); a game with a healer gains 3 achievements", g.arena->life.hp, heard(said, "healed you")));
    g.free_all();
  }
  { // orders by the key: hold stays put while the player walks off; attack sends it at the creature in front; then follow
    Game g;
    std::vector<std::string> said;
    play(g, rng, demo(tmpl, {{"allies", json::array({{{"kind", "wolf"}, {"name", "REX"}, {"at", {2, 0.1, 0}}, {"health", 40}, {"damage", 6}}})}}), false);
    listen(g, said);
    uint8_t keys[512] = {};
    g.keys = keys;
    auto press = [&](int k) { keys[k] = 1, step(g, DT), keys[k] = 0, step(g, DT); };
    MobP rex = g.squad->allies[0].c;
    run(g, 0.5f);
    press(g.key("order"));
    glm::vec3 held = rex->p;
    g.player.position = glm::vec3(-10, 0.1f, 8);
    run(g, 4);
    float off = fd(rex->p, held);
    bool stays = g.squad->order == "hold" && off < 1.5f;
    MobP z = g.arena->mobs.spawn("zombie", glm::vec3(-10, 0.1f, -2)); // in front of the player (looking -z)
    g.yaw = 0;
    press(g.key("order"));
    bool sent = g.squad->order == "attack" && g.squad->target.lock() == z;
    int f = 0;
    for (; f < 60 * 25 && z->mode != "dead"; f++) step(g, DT);
    step(g, DT);
    check(stays && sent && z->mode == "dead" && g.squad->order == "follow" && heard(said, "squad_order hold") == 1 && heard(said, "squad_order attack") == 1,
          fmt("squad: H holds REX where it stood (%.1f m off after 4 s), H again sends it at the dusk walker in front: dead in %.1f s, then it follows again", off, f / 60.0f));
    g.free_all();
  }
  { // the player downed: no knock out; REX comes and revives it at 30% health
    Game g;
    std::vector<std::string> said;
    play(g, rng, demo(tmpl, json::object()), false);
    listen(g, said);
    g.player.position = glm::vec3(-6, 0.1f, 0);
    g.arena->life.hurt(50);
    bool down = g.squad->me_down && g.arena->life.dead && heard(said, "downed") == 1 && heard(said, "died") == 0;
    int f = 0;
    for (; f < 60 * 15 && g.squad->me_down; f++) step(g, DT);
    check(down && !g.arena->life.dead && g.arena->life.hp == 6 && heard(said, "revived you") == 1 && heard(said, "died") == 0 && g.arena->life.deaths == 0 && fd(g.player.position, glm::vec3(-6, 0, 0)) < 0.5f,
          fmt("squad: at 0 health the player is downed (not knocked out), REX walks over and revives it in %.1f s with %d health where it fell", f / 60.0f, g.arena->life.hp));
    g.free_all();
  }
  { // no one comes in time: bled out, knocked out as before; with every ally down: knocked out at once
    Game g;
    std::vector<std::string> said;
    play(g, rng, demo(tmpl, {{"downed", {{"bleed", 2}, {"revive", 100}}}}), false);
    listen(g, said);
    g.arena->life.hurt(50);
    run(g, 2.2f);
    bool bled = heard(said, "downed") == 1 && heard(said, "died") == 1 && g.arena->life.dead && !g.squad->me_down;
    run(g, 3.5f);
    g.arena->mobs.hurt(g.squad->allies[0].c, 999, g.player.position); // REX down too
    g.arena->life.hurt(50);
    check(bled && heard(said, "ally_down REX") == 1 && heard(said, "downed") == 1 && heard(said, "died") == 2 && !g.squad->me_down,
          fmt("squad: bled out after 2 s is knocked out (\"died\"); with no ally up a fall knocks out at once (died %d)", heard(said, "died")));
    g.free_all();
  }
  { // an ally downed: not killed; the player holds J beside it 3 s: back up at 30%; left alone it bleeds out and is lost
    Game g;
    std::vector<std::string> said;
    play(g, rng, demo(tmpl, {{"downed", {{"bleed", 6}}}}), false);
    listen(g, said);
    uint8_t keys[512] = {};
    g.keys = keys;
    MobP rex = g.squad->allies[0].c;
    g.arena->mobs.hurt(rex, 999, g.player.position);
    bool down = rex->mode == "dead" && heard(said, "ally_down REX") == 1 && g.arena->stats["killed"].value("wolf", 0) == 0;
    g.player.position = rex->p + glm::vec3(1, 0, 0);
    keys[(SDL_Scancode)Game::dkey("revive")] = 1;
    int f = 0;
    for (; f < 60 * 5 && rex->mode == "dead"; f++) step(g, DT);
    keys[(SDL_Scancode)Game::dkey("revive")] = 0;
    double back_hp = rex->hp;
    bool back = rex->mode != "dead" && heard(said, "revived REX") == 1 && fabs(rex->hp - 4) < 0.6 && f > 170;
    g.arena->mobs.hurt(rex, 999, g.player.position);
    g.player.position = rex->p + glm::vec3(8, 0, 0);
    run(g, 6.5f);
    check(down && back && g.squad->allies[0].lost && heard(said, "ally_lost REX") == 1,
          fmt("squad: REX downed (not a kill), held J beside it %.1f s revives it at %.0f health; downed again and left, it bleeds out and is lost", f / 60.0f, back_hp));
    g.free_all();
  }
  { // the auto-player: gives orders, walks to a downed ally round the wall, revives it, says so, earns the achievement
    Game g;
    json rec = demo(tmpl, {{"allies", json::array({{{"kind", "wolf"}, {"name", "REX"}, {"at", {9, 0.1, 0}}}})}, {"downed", {{"bleed", 60}}}});
    rec["achievements"] = {{{"id", "back"}, {"name", "Back On Your Feet"}, {"at", "/ev/revived"}, {"n", 1}, {"plan", "revive a downed teammate"}}};
    play(g, rng, rec, true);
    json earned = json::array();
    double now = 0;
    sim_achievements(g, earned, now);
    std::vector<std::string> said;
    g.happened.add("check", [&](const std::string& e, const std::string& w) { said.push_back(w.empty() ? e : e + " " + w); });
    for (int f = 0; f < 60 * 15 && (g.state != "play" || g.squad->allies.empty()); f++) step(g, DT); // the auto-player picks NEW GAME
    run(g, 1);
    if (g.squad->allies.empty()) return check(false, "squad: the auto-player's game never started play");
    g.arena->mobs.hurt(g.squad->allies[0].c, 999, g.player.position);
    std::string line;
    for (int f = 0; f < 60 * 30 && earned.empty(); f++) {
      step(g, DT), now = f / 60.0;
      if (f % 20 == 0 && g.plan().find("revive REX") != std::string::npos) line = g.plan();
    }
    bool ordered = std::any_of(said.begin(), said.end(), [](const std::string& s) { return s.rfind("squad_order", 0) == 0; });
    check(earned.size() == 1 && heard(said, "revived REX") == 1 && ordered && line.find("Goal: Back On Your Feet") == 0,
          fmt("squad: the auto-player walks round the wall to the downed REX, revives it and earns \"Back On Your Feet\" (/ev/revived) in %.0f s; orders given %d; plan '%s'", now, (int)ordered, line.substr(0, 110).c_str()));
    g.free_all();
  }
  { // the block sandbox: the ally stands on blocks, follows, is downed and revived, and the player is downed and revived there too
    GodotRng r2(3);
    Game g;
    quiet(g, r2);
    g.ready();
    json rec = record("minecraft");
    rec["sandbox"]["day"] = 1e9, rec["sandbox"]["day_start"] = 0.2;
    rec["squad"] = {{"allies", json::array({{{"kind", "wolf"}, {"name", "REX"}}})}};
    std::vector<std::string> said;
    g.load_record(Game::prepare(rec));
    g.box->vox.sync = true;
    g.set_ai(false), g.state = "play", g.load_visible = false;
    listen(g, said);
    run(g, 2);
    MobP rex = g.squad && g.squad->allies.size() ? g.squad->allies[0].c : nullptr;
    bool stands = rex && g.box->vox.solid(floor3(rex->p) - glm::ivec3(0, 1, 0)) && !g.box->vox.solid(floor3(rex->p));
    glm::vec3 to = g.player.position + glm::vec3(8, 0, 0);
    to.y = (float)g.box->vox.surface((int)floorf(to.x), (int)floorf(to.z)) + 1.0f;
    g.box->spawn(to);
    run(g, 6);
    float near = rex ? fd(rex->p, g.player.position) : 99;
    g.box->life.hurt(50);
    bool down = g.squad && g.squad->me_down && g.box->life.dead && heard(said, "died") == 0;
    for (int f = 0; f < 60 * 12 && g.squad && g.squad->me_down; f++) step(g, DT);
    check(stands && near < 5.0f && down && !g.box->life.dead && heard(said, "revived you") == 1 && g.plan().size() > 0,
          fmt("squad: block sandbox: REX stands on blocks, follows 8 m (%.1f m off), the player downed at 0 health is revived by it (%d health)", near, g.box->life.hp));
    // the sandbox's auto-player: REX downed 5 m off; it walks over and holds revive, its plan says so
    g.set_ai(true);
    run(g, 1);
    g.box->mobs.hurt(rex, 999, g.player.position);
    std::string line;
    int f = 0;
    for (; f < 60 * 25 && rex->mode == "dead"; f++) {
      step(g, DT);
      if (f % 20 == 0 && g.plan().find("revive REX") != std::string::npos) line = g.plan();
    }
    check(rex->mode != "dead" && heard(said, "revived REX") == 1 && !line.empty() && g.box->bot.task == "revive",
          fmt("squad: block sandbox: the auto-player revives the downed REX in %.1f s, plan '%s'", f / 60.0f, line.substr(0, 90).c_str()));
    g.free_all();
  }
}

int squad_pic(const json& tmpl, const std::string& out) {
  GodotRng rng(5);
  Game g;
  json rec = demo(tmpl, {{"allies", json::array({{{"kind", "wolf"}, {"name", "REX"}, {"at", {1.5, 0.1, -3}}}, {{"kind", "h_healer"}, {"name", "MIRA"}, {"heals", true}, {"at", {-1.5, 0.1, -3}}}})}});
  play(g, rng, rec, false);
  g.yaw = 0, g.pitch = -0.15f;
  run(g, 0.5f);
  g.arena->mobs.hurt(g.squad->allies[1].c, 999, g.player.position); // MIRA down
  run(g, 0.5f);
  Target t = target_create(276, 191);
  std::vector<uint8_t> px(276 * 191 * 4);
  auto shot = [&](const std::string& file) {
    tv_frame(g, t, px);
    for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
    stbi_flip_vertically_on_write(1);
    stbi_write_png(file.c_str(), 276, 191, 4, px.data(), 276 * 4);
  };
  shot(out);
  g.arena->life.hurt(50); // the player downed: the downed screen
  run(g, 0.3f);
  std::string down = out.substr(0, out.size() - 4) + "_down.png";
  shot(down);
  printf("%s, %s: %zu allies, order %s, downed %d\n", out.c_str(), down.c_str(), g.squad->allies.size(), g.squad->order.c_str(), (int)g.squad->me_down);
  g.free_all();
  return 0;
}
