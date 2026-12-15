// --sim checks for guns_hitscan_projectile (guns.h): fire rate, magazine and reload, spread and recoil, hit zones and
// falloff, pierce and walls, bouncing charges and blasts, switching and pickups, a creature that fires a kind, a hit's
// status effect, third person, the auto-players in both worlds, a live rebuild, old records unchanged. Time injected
// (60 steps a second), no real waiting. --sim gun_pic <dir> saves the pictures for judging.
#include "guns.h"
#include "achievements.h"
#include "combat.h"
#include "game.h"
#include "gdmath.h"
#include "library.h"
#include "ps1.h"
#include <SDL3/SDL_scancode.h>
#include <filesystem>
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

static const glm::vec3 UP{0, 1, 0};
static uint8_t g_keys[512];
static void ticks(Game& g, float s) { for (int i = 0, n = (int)lroundf(s * 60); i < n; i++) step(g, 1.0f / 60); }

// The demo record: a fixed level (a 60 m floor, a wall 1 m thick at x 5.5..6.5) with creatures placed in it.
static json demo(const json& tmpl, const json& guns, const json& place = json::array()) {
  json kinds = {{"pin", {{"dmg", 4}, {"spread", 0}, {"rpm", 600}, {"mag", 50}, {"near", 15}, {"range", 60}, {"far_mul", 0.5}, {"ammo", "light"}, {"draw", 0.3}}},
                {"pierce2", {{"dmg", 4}, {"spread", 0}, {"mag", 50}, {"ammo", "light"}, {"pierce", 2}}},
                {"burnshot", {{"dmg", 1}, {"spread", 0}, {"mag", 50}, {"ammo", "light"}, {"effect", "burn"}}},
                {"spray", {{"dmg", 4}, {"spread", 0.6}, {"bloom", 0.6}, {"bloom_max", 3}, {"recover", 8}, {"move_add", 1.5}, {"air_add", 6}, {"first_mul", 0.5}, {"rpm", 300}, {"ammo", "light"}, {"kick", 1.2}}},
                {"auto900", {{"mode", "auto"}, {"rpm", 900}, {"mag", 30}, {"reload", 1.5}, {"ammo", "light"}, {"dmg", 1}, {"spread", 0.5}}}};
  json g = guns;
  for (auto& [k, v] : kinds.items())
    if (!g.contains("kinds") || !g["kinds"].contains(k)) g["kinds"][k] = v;
  return {{"title", "GUNS CHECK"}, {"prompt", "guns check"}, {"genre", "Walking sim"}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]}, {"start", {0, 0.1, 0}}, {"goal", {0, 0, 28}},
          {"items", {{{"p", {0, -0.25, 0}}, {"s", {60, 0.5, 60}}, {"c", "#556655"}}, {{"p", {6, 1, 0}}, {"s", {1, 2, 8}}, {"c", "#888888"}}}},
          {"combat", {{"health", 20}, {"place", place}}}, {"guns", g}};
}

struct GunsRun { GodotRng rng{5}; Game g; };
static std::unique_ptr<GunsRun> play(const json& rec, bool ai = false) {
  auto r = std::make_unique<GunsRun>();
  Game& g = r->g;
  quiet(g, r->rng);
  g.ready();
  g.ai = ai;
  memset(g_keys, 0, sizeof g_keys);
  g.keys = g_keys;
  g.load_record(Game::prepare(rec));
  if (g.box) { // as the sandbox checks start one
    g.box->vox.sync = true;
    if (!ai) g.set_ai(false), g.state = "play", g.load_visible = false;
    return r;
  }
  for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, 1.0f / 60);
  if (!ai) g.menu_choose(0);
  return r;
}

static void look_at(Game& g, glm::vec3 p) { // the human's mouse: the eyes on a point
  glm::vec3 d = p - (g.player.position + UP * Game::EYE);
  g.yaw = atan2f(-d.x, -d.z), g.pitch = atan2f(d.y, glm::length(glm::vec2(d.x, d.z)));
}
static void hold(Game& g, const MobP& c, glm::vec3 at, int steps = 1) {
  for (int i = 0; i < steps; i++) c->p = c->at = at, c->v = glm::vec3(0), step(g, 1.0f / 60), c->p = c->at = at, c->v = glm::vec3(0);
}
static MobP put(Game& g, const char* kind, glm::vec3 at, float hp = 1000) {
  MobP c = g.arena->mobs.spawn(kind, at);
  c->hp = hp;
  return c;
}
static float kh(const Mob& c) { return c.k()["h"].get<float>(); }
static int stat(const Game& g, const char* k) { const Json& s = g.box ? g.box->stats : g.arena->stats; return s.contains(k) ? s[k].get<int>() : 0; }
static float err_deg(const Guns& gs, glm::vec3 eye, glm::vec3 aim) { // how far the last tracer left the aim
  glm::vec3 d = normalized(gs.lines.back().b - eye);
  return glm::degrees(acosf(std::clamp(glm::dot(d, aim), -1.0f, 1.0f)));
}

static void walking(const json& tmpl) {
  { // old records: no "guns", nothing
    auto r = play(demo(tmpl, json::object()));
    json rec = demo(tmpl, json::object());
    rec.erase("guns");
    auto o = play(rec);
    check(r->g.guns && !o->g.guns && o->g.arena, "guns: a walking sim with \"combat\" but no \"guns\" has no weapons (old records unchanged); with \"guns\": {} the default set");
  }
  { // 900 rpm held 2 s: exactly 30 shots, the magazine empty at the 30th, the reload 1.5 s (within a step), from the reserve
    auto r = play(demo(tmpl, {{"carry", {"auto900"}}, {"ammo", {{"light", 100}}}}));
    Game& g = *&r->g;
    Arena& a = *g.arena;
    Guns& gs = *g.guns;
    ticks(g, 0.5f);
    g.pitch = 0.6f; // into the sky
    int empty_at = -1;
    for (int f = 0; f < 120; f++) {
      a.swing = true, step(g, 1.0f / 60);
      if (empty_at < 0 && gs.mag["auto900"] == 0) empty_at = stat(g, "shots");
    }
    int shots = stat(g, "shots"), f = 0;
    a.swing = true, step(g, 1.0f / 60), a.swing = false; // a pull on the empty one starts the reload
    for (; f < 200 && gs.mag["auto900"] == 0; f++) step(g, 1.0f / 60);
    check(shots == 30 && empty_at == 30 && abs(f - 90) <= 1 && gs.ammo["light"] == 70,
          fmt("guns: 900 rpm held 2 s at 60 steps a second fires %d shots (the magazine empty at shot %d); the reload takes %d steps (1.5 s = 90), %d light rounds left", shots, empty_at, f, gs.ammo["light"]));
  }
  {
    json rec = demo(tmpl, {{"carry", {"auto900"}}, {"ammo", {{"light", 3}}}});
    rec["ammo_clip_reload"] = {{"on_empty", false}, {"kinds", {{"auto900", {{"capacity", 2}, {"seconds", 0.25}}}}}};
    auto r = play(rec);
    Game& g = r->g;
    Guns& gs = *g.guns;
    ticks(g, 0.5f);
    g.pitch = 0.6f;
    for (int i = 0; i < 24; i++) g.arena->swing = true, step(g, 1.0f / 60);
    bool dry = stat(g, "shots") == 2 && gs.in_mag(*gs.cur()) == 0 && gs.reserve(*gs.cur()) == 3 && gs.reload_t <= 0;
    g_keys[SDL_SCANCODE_R] = 1, step(g, 1.0f / 60), g_keys[SDL_SCANCODE_R] = 0;
    ticks(g, 0.15f);
    bool waiting = gs.reload_t > 0 && gs.in_mag(*gs.cur()) == 0 && gs.reserve(*gs.cur()) == 3;
    ticks(g, 0.12f);
    check(dry && waiting && gs.in_mag(*gs.cur()) == 2 && gs.reserve(*gs.cur()) == 1,
          "guns: a configured 2-round manual-only magazine takes 0.25 s to refill from reserve");
    rec["ammo_clip_reload"] = false;
    auto off = play(rec);
    Game& d = off->g;
    ticks(d, 0.5f);
    d.pitch = 0.6f;
    for (int i = 0; i < 48; i++) d.arena->swing = true, step(d, 1.0f / 60);
    check(stat(d, "shots") == 3 && d.guns->in_mag(*d.guns->cur()) == 0 && d.guns->reserve(*d.guns->cur()) == 0 && d.guns->reload_t <= 0,
          "guns: without magazines the same gun fires three shots directly from reserve and stops");
  }
  {
    json rec = demo(tmpl, {{"carry", {"auto900", "repeater"}}, {"ammo", {{"light", 0}, {"heavy", 1}}}});
    rec["ammo_unlimited"] = {{"kinds", {"auto900"}}};
    rec["ammo_clip_reload"] = {{"auto_after_last_shot", true}, {"kinds", {{"auto900", {{"capacity", 2}, {"seconds", 0.3}}}}}};
    auto r = play(rec);
    Game& g = r->g;
    Guns& gs = *g.guns;
    ticks(g, 0.5f);
    g.pitch = 0.6f;
    for (int i = 0; i < 9 && stat(g, "shots") < 2; ++i) g.arena->swing = true, step(g, 1.0f / 60);
    bool waited = stat(g, "shots") == 2 && gs.in_mag(*gs.cur()) == 0 && gs.reload_t > 0.29;
    ticks(g, 0.35f);
    bool refilled = gs.in_mag(*gs.cur()) == 2 && gs.ammo["light"] == 0 && gs.plan().find("unlimited reserve") != std::string::npos;
    const auto& other = gs.kinds.at("repeater");
    bool selective = gs.spend(other, 1) && !gs.spend(other, 1);
    check(waited && refilled && selective,
          "guns: the last shot starts a timed refill from unlimited reserve and another weapon still uses carried rounds");
  }
  {
    json rec = demo(tmpl, {{"carry", {"pin", "repeater"}}, {"ammo", {{"light", 10}, {"heavy", 8}}}});
    rec["ammo_clip_reload"] = {{"kinds", {{"pin", {{"capacity", 3}, {"seconds", 1}}}}}};
    rec["reload_timing"] = {{"good", {0.3, 0.75}}, {"perfect", {0.48, 0.57}},
                            {"quick_seconds", 0.15}, {"jam_seconds", 0.5}, {"bonus_damage", 2}};
    auto press_reload = [](Game& g) {
      g_keys[SDL_SCANCODE_R] = 1;
      step(g, 1.0f / 60);
      g_keys[SDL_SCANCODE_R] = 0;
    };

    auto r = play(rec);
    Game& g = r->g;
    Guns& gs = *g.guns;
    ticks(g, 0.5f);
    gs.mag["pin"] = 1;
    press_reload(g);
    ticks(g, 0.5f);
    press_reload(g);
    check(gs.reload_t == 0 && gs.in_mag(*gs.cur()) == 3 && gs.reserve(*gs.cur()) == 8 &&
              gs.boosted_rounds["pin"] == 2,
          "guns: a perfect input refills immediately and boosts only the rounds drawn from reserve");
    g.pitch = 0.6f;
    gs.pick(1);
    ticks(g, 0.6f);
    g.arena->swing = true;
    step(g, 1.0f / 60);
    const bool other_kept_bonus = gs.boosted_rounds["pin"] == 2;
    gs.pick(0);
    ticks(g, 0.6f);
    const glm::vec3 target(0, 0.1f, -10);
    MobP zombie = put(g, "zombie", target);
    float damage[3] = {};
    for (float& hit : damage) {
      const float old_hp = zombie->hp;
      look_at(g, target + UP * (kh(*zombie) * 0.6f));
      g.arena->swing = true;
      hold(g, zombie, target);
      hit = old_hp - zombie->hp;
      hold(g, zombie, target, 9);
    }
    zombie->hp = 0;
    check(other_kept_bonus && gs.boosted_rounds.empty() && std::abs(damage[0] - 8) < 0.1f &&
              std::abs(damage[1] - 8) < 0.1f && std::abs(damage[2] - 4) < 0.1f,
          "guns: a weapon swap preserves boosted rounds, and the old round deals normal damage");

    press_reload(g);
    ticks(g, 0.35f);
    press_reload(g);
    const bool shortened = gs.reload_t > 0 && gs.reload_t < 0.2;
    ticks(g, 0.2f);
    check(shortened && gs.in_mag(*gs.cur()) == 3 && gs.boosted_rounds.empty(),
          "guns: good timing shortens the reload without awarding perfect-timing damage");

    gs.mag["pin"] = 1;
    press_reload(g);
    ticks(g, 0.13f);
    press_reload(g);
    const bool jammed = gs.reload_t > 1.3;
    ticks(g, 0.86f);
    press_reload(g);
    const int before = stat(g, "shots");
    g.arena->swing = true;
    step(g, 1.0f / 60);
    const bool blocked = gs.reload_t > 0 && stat(g, "shots") == before;
    ticks(g, 0.6f);
    check(jammed && blocked && stat(g, "shots") == before && gs.in_mag(*gs.cur()) == 3 && gs.boosted_rounds.empty(),
          "guns: a miss adds a firing lockout and the reload accepts only one timing attempt");

    auto automatic = play(rec);
    Game& bot = automatic->g;
    Guns& bot_guns = *bot.guns;
    ticks(bot, 0.5f);
    bot_guns.mag["pin"] = 1;
    bot.ai = true;
    ticks(bot, 0.65f);
    check(bot_guns.reload_t == 0 && bot_guns.mag["pin"] == 3 && bot_guns.boosted_rounds["pin"] == 2,
          fmt("guns: the auto-player starts its own reload and uses the same timing window (remaining %.2f s, loaded %d, boosted %d)",
              bot_guns.reload_t, bot_guns.mag["pin"], bot_guns.boosted_rounds["pin"]));

    rec["reload_timing"] = false;
    auto off = play(rec);
    Guns& plain = *off->g.guns;
    ticks(off->g, 0.5f);
    plain.mag["pin"] = 1;
    press_reload(off->g);
    ticks(off->g, 0.5f);
    press_reload(off->g);
    const bool still_waiting = plain.reload_t > 0.4 && plain.in_mag(*plain.cur()) == 1;
    ticks(off->g, 0.6f);
    check(still_waiting && plain.in_mag(*plain.cur()) == 3 && plain.boosted_rounds.empty(),
          "guns: turning timing off restores the unmodified magazine reload");
  }
  {
    auto r = play(demo(tmpl, {{"carry", {"crossbow"}}, {"ammo", {{"bolts", 1}}}}));
    Game& g = r->g;
    Guns& gs = *g.guns;
    ticks(g, 0.5f);
    g.pitch = 0.6f;
    g.arena->swing = true;
    step(g, 1.0f / 60);
    bool fired = gs.cur() && gs.in_mag(*gs.cur()) == 0 && !gs.flying.empty() && gs.flying[0].kind == "crossbow";
    g_keys[SDL_SCANCODE_R] = 1, step(g, 1.0f / 60), g_keys[SDL_SCANCODE_R] = 0;
    bool loads = gs.reload_t > 2;
    ticks(g, 2.2f);
    check(fired && loads && gs.in_mag(*gs.cur()) == 1 && gs.ammo["bolts"] == 0,
          "guns: the crossbow fires a bolt and reloads its single slot from carried bolts");
  }
  { // spread: 200 first shots all within the cone x first_mul; at run speed the mean error is over twice standing; the
    // sustained spray blooms; recoil kicks the view up and eases back
    auto r = play(demo(tmpl, {{"carry", {"spray"}}, {"ammo", {{"light", 2000}}}}));
    Game& g = r->g;
    Arena& a = *g.arena;
    Guns& gs = *g.guns;
    ticks(g, 0.5f);
    glm::vec3 home = g.player.position; // standing on the floor
    const GunKind& k = gs.kinds["spray"];
    auto shoot = [&](bool run, int n, float& worst) {
      float sum = 0;
      for (int i = 0; i < n; i++) {
        g.yaw = 0, g.pitch = 0.4f, gs.kick = gs.kick_yaw = 0, gs.bloom = 0;
        glm::vec3 eye = g.player.position + UP * Game::EYE, aim(-sinf(g.yaw) * cosf(g.pitch), sinf(g.pitch), -cosf(g.yaw) * cosf(g.pitch));
        g_keys[SDL_SCANCODE_D] = run;
        int was = stat(g, "shots");
        a.swing = true, step(g, 1.0f / 60), a.swing = false;
        float e = stat(g, "shots") == was + 1 && !gs.lines.empty() ? err_deg(gs, eye, aim) : 180.0f; // a shot not fired counts as a miss
        sum += e, worst = std::max(worst, e);
        for (int j = 0; j < 12; j++) g.player.position = home, step(g, 1.0f / 60); // the trigger let go between shots: each is a first shot
      }
      g_keys[SDL_SCANCODE_D] = 0;
      return sum / n;
    };
    for (int j = 0; j < 30; j++) g_keys[SDL_SCANCODE_D] = 1, g.player.position = home, step(g, 1.0f / 60); // up to run speed
    float wr = 0, ws = 0, moving = shoot(true, 100, wr);
    for (int j = 0; j < 30; j++) step(g, 1.0f / 60);
    float standing = shoot(false, 200, ws);
    gs.bloom = 0, g.pitch = 0;
    for (int i = 0; i < 8; i++) a.swing = true, step(g, 1.0f / 60), a.swing = false, step(g, 1.0f / 60), ticks(g, 0.2f);
    double bloomed = gs.bloom;
    float p0 = g.pitch;
    ticks(g, 0.3f);
    a.swing = true, step(g, 1.0f / 60), a.swing = false;
    float kicked = g.pitch;
    ticks(g, 0.5f);
    check(ws <= k.spread * k.first_mul + 0.01f && moving > 2 * standing && bloomed > 1.0 && glm::degrees(kicked - p0) > 1.0f && fabsf(g.pitch - p0) < 0.002f,
          fmt("guns: first shots stay in the %.2f deg cone (worst of 200 %.3f); running, the mean error is %.3f deg vs %.3f standing; 8 quick shots bloom to %.2f deg; a shot kicks the view %.2f deg up, eased back after 0.5 s",
              k.spread * k.first_mul, ws, moving, standing, bloomed, glm::degrees(kicked - p0)));
  }
  { // hit zones and falloff: a dusk walker 10 m off takes 16 at the head (x4), 4 at the body, 3 at the legs; 4 x falloff at 28 m
    auto r = play(demo(tmpl, {{"carry", {"pin", "pierce2", "burnshot"}}, {"ammo", {{"light", 500}}}}));
    Game& g = r->g;
    Arena& a = *g.arena;
    Guns& gs = *g.guns;
    glm::vec3 at(0, 0.1f, -10);
    MobP z = put(g, "zombie", at);
    hold(g, z, at, 30);
    float h = kh(*z), got[3];
    float shares[3] = {0.93f, 0.6f, 0.2f};
    for (int i = 0; i < 3; i++) {
      double was = z->hp;
      look_at(g, at + UP * h * shares[i]);
      a.swing = true, hold(g, z, at), a.swing = false, hold(g, z, at, 10);
      got[i] = (float)(was - z->hp);
    }
    int heads = stat(g, "head");
    glm::vec3 far_at(0, 0.1f, -28);
    double was = z->hp;
    hold(g, z, far_at, 2);
    look_at(g, far_at + UP * h * 0.6f);
    a.swing = true, hold(g, z, far_at), a.swing = false, hold(g, z, far_at, 10);
    float t = glm::length(far_at - g.player.position) - 0.4f, want = 4 * gs.kinds["pin"].falloff(t), at28 = (float)(was - z->hp);
    check(fabsf(got[0] - 16) < 0.01f && fabsf(got[1] - 4) < 0.01f && fabsf(got[2] - 3) < 0.01f && heads == 1 && fabsf(at28 - want) < 0.1f,
          fmt("guns: hit zones on a dusk walker 10 m off: head %.1f (x4), body %.1f, legs %.1f (x0.75); at 28 m the body shot falls off to %.2f (wanted %.2f)", got[0], got[1], got[2], at28, want));
    // pierce: two in a line, the pierce-2 kind hurts both, the plain one only the first; the wall stops every shot
    MobP y = put(g, "zombie", glm::vec3(0, 0.1f, -12));
    glm::vec3 a1(0, 0.1f, -8), a2(0, 0.1f, -12);
    auto both = [&](int slot) {
      g_keys[SDL_SCANCODE_1 + slot] = 1, step(g, 1.0f / 60), g_keys[SDL_SCANCODE_1 + slot] = 0;
      for (int i = 0; i < 25; i++) z->p = a1, y->p = a2, z->v = y->v = glm::vec3(0), step(g, 1.0f / 60);
      double w1 = z->hp, w2 = y->hp;
      look_at(g, a1 + UP * h * 0.6f);
      a.swing = true;
      for (int i = 0; i < 2; i++) z->p = a1, y->p = a2, z->v = y->v = glm::vec3(0), step(g, 1.0f / 60), a.swing = false;
      return std::pair<double, double>{w1 - z->hp, w2 - y->hp};
    };
    auto p1 = both(0), p2 = both(1);
    glm::vec3 behind(9, 0.1f, 0);
    z->p = behind, y->p = glm::vec3(0, 0.1f, 25);
    hold(g, z, behind, 15); // the last shot's wait over
    was = z->hp;
    look_at(g, behind + UP * h * 0.6f);
    a.swing = true, hold(g, z, behind), a.swing = false;
    float line = glm::length(gs.lines.empty() ? glm::vec3(99) : gs.lines.back().b - (g.player.position + UP * Game::EYE));
    hold(g, z, behind, 30);
    check(p1.first > 3.9 && p1.second == 0 && p2.first > 3.9 && p2.second > 3.9 && z->hp == was && line < 5.7f,
          fmt("guns: pierce 1 hurts the first of two in a line (%.1f, %.1f), pierce 2 both (%.1f, %.1f); one behind the wall is not hurt, the shot stops %.1f m out at the wall", p1.first, p1.second, p2.first, p2.second, line));
    // a hit's status effect from data
    z->p = a1;
    hold(g, z, a1, 2);
    g_keys[SDL_SCANCODE_3] = 1, step(g, 1.0f / 60), g_keys[SDL_SCANCODE_3] = 0, hold(g, z, a1, 25);
    look_at(g, a1 + UP * h * 0.6f);
    a.swing = true, hold(g, z, a1), a.swing = false;
    bool burning = std::any_of(z->fx.live.begin(), z->fx.live.end(), [](auto& e) { return e.kind == "burn"; });
    check(burning, "guns: a kind's \"effect\" (burn) is given to the creature it hits (status_effects)");
  }
  { // a frag thrown at the wall 5.5 m off bounces back, settles, never inside a solid, goes off at its fuse; a blast at
    // half its radius does a quarter of its damage; none to a body behind the wall
    auto r = play(demo(tmpl, {{"carry", {"frag"}}, {"ammo", {{"frags", 3}}}}));
    Game& g = r->g;
    Arena& a = *g.arena;
    Guns& gs = *g.guns;
    ticks(g, 0.4f);
    g.yaw = -PI / 2, g.pitch = 0.15f; // facing +x
    a.swing = true, step(g, 1.0f / 60), a.swing = false;
    bool thrown = gs.flying.size() == 1 && gs.ammo["frags"] == 2, back = false, inside = false;
    float settle = -1;
    for (int f = 0; f < 60 * 4 && !gs.flying.empty(); f++) {
      step(g, 1.0f / 60);
      if (gs.flying.empty()) break;
      back |= gs.flying[0].v.x < 0;
      inside |= a.hits(gs.flying[0].p, 0, 0);
      if (settle < 0 && gs.flying[0].rest) settle = f / 60.0f;
    }
    check(thrown && back && !inside && settle > 0 && settle < 2.2f && gs.flying.empty(),
          fmt("guns: a thrown frag bounces back off the wall, settles %.2f s after the throw, never inside a solid, and goes off at its 2.2 s fuse", settle));
    MobP z = put(g, "zombie", glm::vec3(0, 0.1f, -10));
    float h = kh(*z), r0 = z->k()["r"].get<float>();
    glm::vec3 mid = z->p + UP * h * 0.5f, at = mid + glm::vec3(2 + r0, 0, 0);
    double was = z->hp;
    int n = gun_blast(a.mobs, at, 4, 16, false, false, true);
    float quarter = (float)(was - z->hp);
    z->p = glm::vec3(8, 0.1f, 0);
    was = z->hp;
    int none = gun_blast(a.mobs, glm::vec3(4, 0.9f, 0), 4.5f, 16, false, false, true);
    float walled = (float)(was - z->hp);
    int open = gun_blast(a.mobs, glm::vec3(4, 0.9f, 0), 4.5f, 16, false, false, false);
    check(n == 1 && fabsf(quarter - 4) < 0.05f && none == 0 && walled == 0 && open == 1,
          fmt("guns: a blast of 16 at half its radius does %.2f (a quarter: the fall-off squared); a body behind the wall takes %.0f (the same blast with no wall test: hurt)", quarter, walled));
  }
  { // switching, draw time, R reload from the reserve, ammo and gun pickups walked over
    json rec = demo(tmpl, {{"carry", {"pin", "auto900"}}, {"ammo", {{"light", 40}}}, {"pickups", {{{"ammo", "light"}, {"n", 25}, {"at", {0, 0.1, -3}}}, {{"gun", "scatter"}, {"at", {0, 0.1, -5}}}}}});
    auto r = play(rec);
    Game& g = r->g;
    Arena& a = *g.arena;
    Guns& gs = *g.guns;
    ticks(g, 0.5f);
    g.pitch = 0.5f;
    g_keys[SDL_SCANCODE_2] = 1, step(g, 1.0f / 60), g_keys[SDL_SCANCODE_2] = 0;
    int s0 = stat(g, "shots");
    for (int f = 0; f < 6; f++) a.swing = true, step(g, 1.0f / 60);
    int during = stat(g, "shots") - s0;
    for (int f = 0; f < 30; f++) a.swing = true, step(g, 1.0f / 60);
    a.swing = false, step(g, 1.0f / 60);
    int fired = 30 - gs.in_mag(gs.kinds["auto900"]);
    g_keys[SDL_SCANCODE_R] = 1, step(g, 1.0f / 60), g_keys[SDL_SCANCODE_R] = 0;
    ticks(g, 1.6f);
    bool reloaded = gs.in_mag(gs.kinds["auto900"]) == 30 && gs.ammo["light"] == 40 - fired;
    for (int f = 0; f < 120 && !gs.pickups.empty(); f++) g.player.position = gs.pickups[0].at, step(g, 1.0f / 60);
    check(gs.sel == 1 && during == 0 && fired > 3 && fired == stat(g, "shots") - s0 && reloaded && gs.ammo["light"] == 65 - fired && gs.carry.size() == 3 && gs.carry[2] == "scatter",
          fmt("guns: key 2 brings out the second gun (no shot in its draw time, %d shots after); R reloads %d rounds from the reserve; walked over, 25 light rounds and a scatter gun are picked up (carry %zu)", fired, fired, gs.carry.size()));
    json saved = g.save();
    auto h = play(rec);
    h->g.load(saved);
    check(h->g.guns->sel == 1 && h->g.guns->ammo == gs.ammo && h->g.guns->carry == gs.carry && h->g.guns->pickups.empty(),
          fmt("guns: a live rebuild keeps the slot, magazines, ammo, carried guns and the pickups taken (%d light)", h->g.guns->ammo["light"]));
  }
  { // creatures that fire a kind: a dusk walker with a sidearm shoots from range; a bone archer fires it instead of bolts
    auto r = play(demo(tmpl, {{"carry", json::array()}, {"armed", {{"zombie", {{"gun", "sidearm"}, {"every", 1.0}, {"range", {0, 16}}, {"error", 1}}}}}}));
    Game& g = r->g;
    Arena& a = *g.arena;
    MobP z = put(g, "zombie", glm::vec3(0, 0.1f, -13), 16);
    int f = 0;
    for (; f < 60 * 5 && a.life.hp == 20; f++) step(g, 1.0f / 60);
    float off = glm::distance(z->p, g.player.position);
    bool shot = a.life.hp < 20 && off > 4 && !g.guns->lines.empty();
    auto s = play(demo(tmpl, {{"carry", json::array()}, {"armed", {{"skeleton_warrior", {{"gun", "sidearm"}, {"error", 1}}}}}}));
    MobP sk = s->g.arena->mobs.spawn("skeleton_warrior", glm::vec3(0, 0.1f, -9));
    int bolts = 0;
    for (int i = 0; i < 60 * 8 && s->g.arena->life.hp == 20; i++) step(s->g, 1.0f / 60), bolts = std::max(bolts, (int)s->g.arena->mobs.bolts.size());
    check(shot && s->g.arena->life.hp < 20 && bolts == 0,
          fmt("guns: an armed dusk walker shoots the player from %.1f m with the sidearm (health %d after %.1f s); an armed bone archer fires it instead of bolts (health %d, bolts %d)", off, a.life.hp, f / 60.0f,
              s->g.arena->life.hp, bolts));
  }
  { // third person: the shot leaves where the body faces
    json rec = demo(tmpl, {{"carry", {"pin"}}, {"ammo", {{"light", 50}}}});
    rec["fp"] = false;
    auto r = play(rec);
    Game& g = r->g;
    Arena& a = *g.arena;
    glm::vec3 at(0, 0.1f, 9);
    MobP z = put(g, "zombie", at);
    hold(g, z, at, 30);
    g.body_yaw = 0, g.pitch = 0; // facing +z, level
    double was = z->hp;
    a.swing = true, hold(g, z, at), a.swing = false;
    check(!g.fp && was - z->hp > 3.9, fmt("guns: third person, the shot leaves the chest where the body faces (%.1f to the dusk walker ahead)", was - z->hp));
  }
}

// The auto-player in the walking sim: Marksman (/head 3) with the sidearm, Demolition (/blasted 2) with the rocket tube,
// out of rounds it walks to a pickup; its plan says each.
static void walking_bot(const json& tmpl) {
  auto run = [&](const json& guns, const json& place, const char* id, const char* at, int n, float secs, std::string& said, double& now) {
    json rec = demo(tmpl, guns, place);
    rec["prompt"] = std::string("guns bot ") + id;
    rec["achievements"] = {{{"id", id}, {"name", id}, {"at", at}, {"n", n}, {"plan", "shoot what comes"}}};
    auto r = play(rec, true);
    Game& g = r->g;
    json earned = json::array();
    now = 0;
    sim_achievements(g, earned, now);
    for (int f = 0; f < 60 * secs && earned.empty(); f++) {
      step(g, 1.0f / 60), now = f / 60.0;
      if (g.state == "play" && g.guns->doing.find("with the") != std::string::npos && (said.empty() || (said.rfind("Goal: " + std::string(id), 0) != 0 && !g.ach_goal.empty()))) said = g.plan(); // with the goal once it is known
    }
    std::filesystem::remove(user_file("achievements.json"));
    return earned.size() == 1;
  };
  std::string s1, s2;
  double t1, t2;
  json place = json::array({{{"kind", "zombie"}, {"at", {0, 0.1, -14}}}, {{"kind", "zombie"}, {"at", {-3, 0.1, -16}}}, {{"kind", "zombie"}, {"at", {3, 0.1, -18}}}});
  bool head = run({{"carry", {"sidearm"}}, {"ammo", {{"light", 60}}}}, place, "marksman", "/head", 3, 60, s1, t1);
  check(head && s1.find("Goal: marksman") == 0 && s1.find("shoot the dusk walker") != std::string::npos && s1.find("sidearm") != std::string::npos,
        fmt("guns: the auto-player earns Marksman (3 head hits) with the sidearm at %.0f s; plan: %s", t1, s1.c_str()));
  json pair = json::array({{{"kind", "zombie"}, {"at", {0, 0.1, -14}}}, {{"kind", "zombie"}, {"at", {1.2, 0.1, -14.5}}}});
  bool boom = run({{"carry", {"sidearm", "rocket_tube"}}, {"ammo", {{"light", 60}, {"rockets", 4}}}}, pair, "demolition", "/blasted", 2, 60, s2, t2);
  check(boom && s2.find("rocket tube") != std::string::npos, fmt("guns: the auto-player earns Demolition (2 hurt by blasts) with the rocket tube at %.0f s; plan: %s", t2, s2.c_str()));
  { // dry: it walks to the ammo, then shoots
    json rec = demo(tmpl, {{"carry", {"sidearm"}}, {"ammo", {{"light", 0}}}, {"pickups", {{{"ammo", "light"}, {"n", 24}, {"at", {8, 0.1, -10}}}}}});
    auto r = play(rec, true);
    Game& g = r->g;
    g.guns->mag["sidearm"] = 0;
    std::string said;
    int f = 0;
    for (; f < 60 * 20 && !g.guns->pickups.empty(); f++) {
      step(g, 1.0f / 60);
      if (said.empty() && g.guns->doing.rfind("out of rounds", 0) == 0) said = g.plan();
    }
    ticks(g, 2);
    check(g.guns->pickups.empty() && said.find("walk to the light rounds") != std::string::npos && g.guns->mag["sidearm"] == 12,
          fmt("guns: out of rounds, the auto-player walks to the light rounds (%.1f s), then reloads (%d in the sidearm); plan: %s", f / 60.0f, g.guns->mag["sidearm"], said.c_str()));
  }
}

static void sandbox(const json&) {
  { // the old block world: no gun items
    auto r = play(record("minecraft"));
    check(!r->g.guns && !r->g.box->items.count("sidearm"), "guns: the block sandbox record without \"guns\" has no gun items (unchanged)");
  }
  json rec = record("minecraft");
  rec["prompt"] = "guns sandbox check", rec["title"] = "GUNS SANDBOX CHECK";
  rec["sandbox"]["day"] = 1e9, rec["sandbox"]["day_start"] = 0.12;
  rec["sandbox"]["creatures"]["zombie"] = {{"burns_in_daylight", false}};
  rec["guns"] = {{"carry", {"sidearm"}}, {"ammo", {{"light", 40}}}};
  { // the human: the bag holds them; a held gun fires on the mine button (no block is dug), R reloads from the bag
    auto r = play(rec);
    Game& g = r->g;
    Sandbox& b = *g.box;
    ticks(g, 1);
    b.mobs._spawn_t = 1e9;
    b.mobs.live.clear();
    glm::ivec3 ft = b.feet(); // air round the player, a dirt floor (nothing in the line of fire)
    b.vox.sync = false;
    for (int dz = -8; dz < 9; dz++)
      for (int dx = -8; dx < 9; dx++) {
        for (int dy = 0; dy < 8; dy++) b.vox.set_block(ft + glm::ivec3(dx, dy, dz), 0);
        b.vox.set_block(ft + glm::ivec3(dx, -1, dz), b.vox.ids["dirt"]);
      }
    b.vox.sync = true;
    ticks(g, 0.5f);
    int slot = -1;
    for (int i = 0; i < 9; i++)
      if (b.inv[i].item == "sidearm") slot = i;
    bool bag = slot >= 0 && b.count("light") == 40;
    if (slot >= 0) b.select(slot);
    ticks(g, 0.5f);
    glm::vec3 me = g.player.position, at = me + glm::vec3(0, 0, -5);
    at.y = (float)ft.y;
    MobP boar = b.mobs.spawn("boar", at);
    boar->hp = 1000;
    for (int i = 0; i < 5; i++) boar->p = at, boar->v = glm::vec3(0), step(g, 1.0f / 60);
    look_at(g, at + UP * kh(*boar) * 0.6f);
    double was = boar->hp;
    int mined = b.stats["mined"].size();
    for (int i = 0; i < 3; i++) b._lmb = true, boar->p = at, step(g, 1.0f / 60), b._lmb = false, boar->p = at, boar->v = glm::vec3(0), ticks(g, 0.25f);
    float hurt = (float)(was - boar->hp);
    g_keys[SDL_SCANCODE_R] = 1, step(g, 1.0f / 60), g_keys[SDL_SCANCODE_R] = 0;
    ticks(g, 1.4f);
    check(bag && hurt > 11.9f && stat(g, "shots") == 3 && stat(g, "hits") == 3 && (int)b.stats["mined"].size() == mined && g.guns->mag["sidearm"] == 12 && b.count("light") == 37,
          fmt("guns: block sandbox: the sidearm and 40 light rounds in the bag; 3 shots on the mine button hurt a boar 5 m off by %.0f (nothing dug); R reloads 3 from the bag (%d left)", hurt, b.count("light")));
  }
  { // the auto-player fights with the gun in hand and says so; Gunner (/hits 3)
    json r2 = rec;
    r2["achievements"] = {{{"id", "gunner"}, {"name", "Gunner"}, {"at", "/hits"}, {"n", 3}, {"plan", "shoot what comes"}}};
    std::filesystem::remove(user_file("achievements.json"));
    auto r = play(r2, true);
    Game& g = r->g;
    Sandbox& b = *g.box;
    Ach::on(g);
    ticks(g, 3);
    b.mobs._spawn_t = 1e9;
    std::string said;
    int t = 0, came = 0;
    for (; t < 90 && !g.ach->earned.contains("gunner"); t++) {
      if (b.mobs.live.empty() && came < 4) { // dusk walkers come one after another, 7 m off
        glm::vec3 me = g.player.position;
        int x = (int)floorf(me.x) + 7, z = (int)floorf(me.z);
        b.mobs.spawn("zombie", glm::vec3(x + 0.5f, b.vox.surface(x, z) + 1.0f, z + 0.5f)), came++;
      }
      for (int i = 0; i < 60; i++) {
        step(g, 1.0f / 60);
        if (said.empty() && b.bot.task == "fight" && b.held() == "sidearm") said = g.plan();
      }
    }
    check(g.ach->earned.contains("gunner") && said.find("with the sidearm") != std::string::npos && g.stuck_waits == 0,
          fmt("guns: the block sandbox auto-player shoots dusk walkers with the sidearm (%d came) and earns Gunner (3 hits) in %d s; plan: %s", came, t, said.c_str()));
    std::filesystem::remove(user_file("achievements.json"));
  }
}

static void auto_aim(const json& tmpl) { // a shot 8 degrees beside a zombie 10 m off hits it with "auto_aim", misses without
  double hp[2];
  std::string said;
  for (int on = 0; on < 2; on++) {
    json guns = {{"carry", {"pin"}}};
    if (on) guns["auto_aim"] = {{"cone", 12}};
    auto r = play(demo(tmpl, guns));
    Game& g = r->g;
    ticks(g, 0.5f);
    glm::vec3 at{0, 0.1f, -10};
    MobP c = put(g, "zombie", at);
    look_at(g, at + glm::vec3(1.4f, kh(*c) * 0.5f, 0));
    g.arena->swing = true, hold(g, c, at), g.arena->swing = false;
    hold(g, c, at, 20);
    hp[on] = c->hp;
    if (on) said = g.guns->plan();
  }
  check(hp[0] == 1000 && hp[1] < 1000 && said.find("auto-aim") != std::string::npos,
        fmt("guns auto-aim: a shot 8 degrees beside a zombie misses without \"auto_aim\" (hp %.0f), hits with a 12 degree cone (hp %.0f); the plan says so: %s", hp[0], hp[1], said.c_str()));
}

void gun_checks(const json& tmpl) {
  {
    Guns::Projectiles projectiles;
    for (int i = 0; i < 64; ++i) projectiles.acquire()->t = i;
    Guns::Shot* released = &projectiles[16];
    const Guns::Shot* next = &projectiles[17];
    const bool capped = projectiles.acquire() == nullptr;
    projectiles.release(16);
    const bool ordered = &projectiles[16] == next && projectiles[16].t == 17 && projectiles[62].t == 63;
    const bool reused = projectiles.acquire() == released && &projectiles[63] == released;
    check(capped && ordered && reused, "projectile pool: 64-shot cap, stable firing order, and reuse of the released slot");
  }
  std::string was = SandboxWorld::SAVE_DIR;
  SandboxWorld::SAVE_DIR = ""; // no saving
  walking(tmpl);
  walking_bot(tmpl);
  sandbox(tmpl);
  auto_aim(tmpl);
  SandboxWorld::SAVE_DIR = was;
}

int gun_pic(const json& tmpl, const std::string& dir) {
  std::filesystem::create_directories(dir);
  Target t = target_create(276, 191);
  std::vector<uint8_t> px(276 * 191 * 4);
  auto shoot = [&](Game& g, const std::string& name) {
    tv_frame(g, t, px);
    for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
    stbi_flip_vertically_on_write(1);
    stbi_write_png((dir + "/" + name).c_str(), 276, 191, 4, px.data(), 276 * 4);
  };
  json place = json::array({{{"kind", "zombie"}, {"at", {0.8, 0.1, -9}}}, {{"kind", "skeleton_warrior"}, {"at", {-3, 0.1, -14}}}});
  json guns = {{"carry", {"repeater", "frag"}}, {"pickups", {{{"ammo", "heavy"}, {"n", 30}, {"at", {1.5, 0.1, -3}}}, {{"gun", "scatter"}, {"at", {-1.5, 0.1, -4}}}}}};
  {
    auto r = play(demo(tmpl, guns, place));
    Game& g = r->g;
    ticks(g, 0.5f);
    g.yaw = 0.05f, g.pitch = -0.05f;
    for (int f = 0; f < 10; f++) g.arena->swing = true, step(g, 1.0f / 60);
    shoot(g, "first_person.png");
    g.guns->pick(1);
    ticks(g, 0.4f);
    g.pitch = 0.25f;
    g.arena->swing = true, step(g, 1.0f / 60), g.arena->swing = false;
    ticks(g, 0.15f);
    shoot(g, "frag.png");
  }
  {
    json rec = demo(tmpl, guns, place);
    rec["fp"] = false;
    auto r = play(rec);
    Game& g = r->g;
    ticks(g, 0.5f);
    g.body_yaw = PI;
    for (int f = 0; f < 8; f++) g.arena->swing = true, step(g, 1.0f / 60);
    shoot(g, "third_person.png");
  }
  printf("gun_pic: 3 pictures in %s\n", dir.c_str());
  return 0;
}
