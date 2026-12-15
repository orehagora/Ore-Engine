// third_person_melee_combat's --sim checks (melee.h): each part of the base on a fixed floor, time stepped, no waiting.
#include "melee.h"
#include "game.h"
#include "gdmath.h"
#include "gl.h"
#include <SDL3/SDL_scancode.h>
#include <set>
#include <stb_image_write.h>
using nlohmann::json;
using namespace gd;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
void sim_achievements(Game& g, json& earned, const double& t);
void tv_frame(Game& g, const Target& target, std::vector<uint8_t>& px); // sim_box.cpp

static constexpr float DT = 1.0f / 60;

// The demo record: a 40 m floor, creatures placed on it, "melee" merged over the defaults.
static json demo(const json& tmpl, const json& place, const json& melee) {
  return {{"title", "MELEE CHECK"}, {"prompt", "melee check"}, {"genre", "Walking sim"}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]}, {"start", {0, 0.1, 0}}, {"goal", {0, 0, 18}},
          {"items", {{{"p", {0, -0.25, 0}}, {"s", {40, 0.5, 40}}, {"c", "#556655"}}}}, {"combat", {{"health", 20}, {"place", place}}}, {"melee", melee}};
}
static json put(const char* kind, float x, float z) { return {{"kind", kind}, {"at", {x, 0.1, z}}}; }

struct Duel {
  Game g;
  uint8_t keys[512] = {};
  Arena* a = nullptr;
  Melee* m = nullptr;
  Duel(const json& rec, bool ai = false) {
    GodotRng rng(11);
    quiet(g, rng);
    g.ready();
    g.ai = ai;
    g.load_record(Game::prepare(rec));
    for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, DT);
    if (!ai) g.menu_choose(0), g.keys = keys;
    g.yaw = 0; // looking north (-z)
    a = g.arena.get(), m = a ? a->melee.get() : nullptr;
  }
  ~Duel() { g.free_all(); }
  void run(int n) { for (int i = 0; i < n; i++) step(g, DT); }
  void press(int k) { keys[k] = 1, step(g, DT), keys[k] = 0; }
  MobP mob(size_t i) { return i < a->mobs.live.size() ? a->mobs.live[i] : nullptr; }
  int stat(const char* k) { return a->stats["melee"].value(k, 0); }
  // run until the creature's fight state reaches a phase (true) or the steps run out
  bool until(const MobP& c, const char* phase, int most = 600, float t_left = 99) {
    for (int i = 0; i < most; i++) {
      auto it = m->foes.find(c.get());
      if (it != m->foes.end() && it->second.phase == phase && it->second.t <= t_left) return true;
      step(g, DT);
    }
    return false;
  }
};

void melee_checks(const json& tmpl) {
  {
    json rec = demo(tmpl, json::array({put("zombie", 0, -1.6f)}), json::object());
    rec.erase("melee");
    Duel d(rec);
    check(d.a && !d.m, "melee: a combat record without \"melee\" keeps the bare hit (old records unchanged)");
  }
  { // the swept arc: three boars across the front are each hit once by one light swing, one off to the side is not; nothing lands in the windup
    Duel d(demo(tmpl, json::array({put("boar", -0.86f, -1.23f), put("boar", 0, -1.5f), put("boar", 0.86f, -1.23f), put("boar", 1.5f, -0.26f)}), json::object()));
    for (size_t i = 0; i < 4; i++) d.mob(i)->hp = 100;
    d.press(SDL_SCANCODE_F);
    d.run(4);
    bool none_yet = d.stat("hits") == 0;
    d.run(40);
    double h[4];
    for (size_t i = 0; i < 4; i++) h[i] = d.mob(i)->hp;
    check(none_yet && h[0] == 96 && h[1] == 96 && h[2] == 96 && h[3] == 100 && d.stat("hits") == 3,
          fmt("melee: one light swing (110 degrees) hits the three boars in front once each (%.0f %.0f %.0f), not the one at 80 degrees (%.0f), none in its windup", h[0], h[1], h[2], h[3]));
  }
  { // the string: three chained light swings (the last the finisher), poise broken on the third (a stagger: the stun stat), then a heavy; stamina spent
    Duel d(demo(tmpl, json::array({put("zombie", 0, -1.5f)}), json::object()));
    MobP z = d.mob(0);
    z->hp = 100;
    d.run(1);
    d.m->state(*z).cd = 99, d.m->state(*z).phase = "idle", z->scale = z->base_scale; // it does not swing back here
    d.press(SDL_SCANCODE_F), d.run(19);
    double one = z->hp;
    d.press(SDL_SCANCODE_F), d.run(16);
    double two = z->hp;
    bool up = z->fx.can_act();
    d.press(SDL_SCANCODE_F), d.run(30);
    double three = z->hp;
    bool reeled = !z->fx.can_act();
    float st = d.m->stamina;
    check(one == 96 && fabs(two - 91.6) < 0.01 && fabs(three - 85.2) < 0.01 && up && reeled && d.stat("finishers") == 1 && d.stat("staggers") == 1 && st > 49 && st < 51,
          fmt("melee: a three-swing string does 4, 4.4, 6.4 (%.1f left), the finisher breaks its poise and it reels, stamina %.1f of 100 after 50 spent", three, st));
    d.run(150);
    glm::vec3 was = d.g.player.position;
    d.press((SDL_Scancode)Game::dkey("heavy")), d.run(60);
    check(fabs(z->hp - 76.4) < 0.01 && d.g.player.position.z < was.z - 0.3f, fmt("melee: the heavy swing does 8.8 (%.1f left) and lunges forward %.2f m", z->hp, was.z - d.g.player.position.z));
    d.m->stamina = 10;
    d.run(1);
    d.press(SDL_SCANCODE_F);
    bool went = d.m->mt >= 0 && d.m->stamina < 0;
    for (int i = 0; i < 120 && d.m->mt >= 0; i++) d.run(1);
    d.press(SDL_SCANCODE_F);
    check(went && d.m->mt < 0 && !d.m->spend(1), fmt("melee: stamina 10 still takes one 15-cost swing (to %.0f), the next press is refused", d.m->stamina));
  }
  { // the dodge: rolled just before the telegraphed blow lands, it passes through (i-frames); the next one, not dodged, hits
    Duel d(demo(tmpl, json::array({put("zombie", 0, -1.6f)}), json::object()));
    MobP z = d.mob(0);
    bool wound = d.until(z, "wind", 600, 0.1f);
    d.press(SDL_SCANCODE_LALT);
    d.until(z, "recover");
    int after = d.a->life.hp, dodged = d.stat("dodged");
    for (int i = 0; i < 60 * 8 && d.a->life.hp == after; i++) d.run(1);
    check(wound && after == 20 && dodged == 1 && d.a->life.hp == 16, fmt("melee: a dodge just before the swing lands takes no damage (%d, dodged %d); the next swing, not dodged, hits (%d)", after, dodged, d.a->life.hp));
  }
  { // the guard: held, each blow costs guard and no health (chip under 1 point); the third breaks it and the player reels
    Duel d(demo(tmpl, json::array({put("zombie", 0, -1.6f)}), json::object()));
    MobP z = d.mob(0);
    d.keys[SDL_SCANCODE_C] = 1;
    d.until(z, "recover");
    float g1 = d.m->guard;
    int b1 = d.stat("blocked");
    bool reeled = false;
    for (int i = 0; i < 60 * 12 && !reeled; i++) d.run(1), reeled = d.stat("guard_broken") == 1;
    check(b1 == 1 && fabs(g1 - 24) < 0.01f && d.stat("blocked") == 3 && reeled && !d.a->life.fx.can_act() && d.m->broken && d.a->life.hp == 20,
          fmt("melee: a raised guard takes a blow for 16 guard (%.0f left), no health; the third blow breaks it and the player reels (health %d)", g1, d.a->life.hp));
  }
  { // the parry: the guard raised just before the blow lands: no damage, the creature reels, the riposte does 3x
    Duel d(demo(tmpl, json::array({put("zombie", 0, -1.6f)}), json::object()));
    MobP z = d.mob(0);
    d.until(z, "wind", 600, 0.08f);
    d.keys[SDL_SCANCODE_C] = 1;
    d.run(20);
    d.keys[SDL_SCANCODE_C] = 0;
    bool parried = d.stat("parried") == 1 && d.a->life.hp == 20 && !z->fx.can_act() && d.m->foes[z.get()].riposte_t > 0;
    d.press(SDL_SCANCODE_F), d.run(20);
    check(parried && z->hp == 4 && d.stat("ripostes") == 1, fmt("melee: a parry (guard raised 0.08 s before) takes no damage and the dusk walker reels; the riposte does 12 (%.0f of 16 left)", z->hp));
  }
  { // the backstab: from behind a creature facing away, 2.5x and it reels; in its recovery it counts as a punish
    Duel d(demo(tmpl, json::array({put("zombie", 0, -1.5f)}), json::object()));
    MobP z = d.mob(0);
    z->hp = 100;
    d.run(1);
    Melee::Foe& f = d.m->state(*z);
    f.face = glm::vec3(0, 0, -1), f.phase = "recover", f.t = 2;
    d.press(SDL_SCANCODE_F), d.run(20);
    check(z->hp == 90 && d.stat("backstabs") == 1 && d.stat("punished") == 1 && !z->fx.can_act(), fmt("melee: a backstab in its opening does 10 (%.0f left) and it reels", z->hp));
  }
  { // a creature's guard: it raises it when a swing starts in front of it; the guard takes the blows, the third breaks it and it reels
    Duel d(demo(tmpl, json::array({put("zombie", 0, -1.5f)}), {{"foes", {{"zombie", {{"block", {{"chance", 1}, {"guard", 10}}}}}}}}));
    MobP z = d.mob(0);
    d.run(1);
    d.m->state(*z).cd = 99, d.m->state(*z).phase = "idle", z->scale = z->base_scale;
    d.press(SDL_SCANCODE_F), d.run(19), d.press(SDL_SCANCODE_F), d.run(16), d.press(SDL_SCANCODE_F), d.run(30);
    check(z->hp == 16 && d.stat("foe_blocks") == 3 && d.stat("guard_breaks") == 1 && !z->fx.can_act(), fmt("melee: the dusk walker guards all three swings (health %.0f), the third breaks its guard and it reels", z->hp));
  }
  { // the player's poise: the third unguarded blow in a row staggers the player
    Duel d(demo(tmpl, json::array({put("zombie", 0, -1.6f)}), json::object()));
    MobP z = d.mob(0);
    bool reel[3];
    for (int i = 0; i < 3; i++) d.m->_by = z.get(), d.a->life.hurt(4, z->p), d.m->_by = nullptr, reel[i] = !d.a->life.fx.can_act();
    check(!reel[0] && !reel[1] && reel[2] && d.a->life.hp == 8 && d.stat("staggered") == 1, fmt("melee: the player's poise (30) breaks on the third 12-poise blow and the player reels (health %d)", d.a->life.hp));
  }
  { // weapon kinds as data: a boar 2.6 m ahead is out of the sword's reach, in the spear's; the dagger's string is four swings
    Duel d(demo(tmpl, json::array({put("boar", 0, -2.6f)}), json::object()));
    MobP b = d.mob(0);
    b->hp = 100;
    d.press(SDL_SCANCODE_F), d.run(40);
    double sword = b->hp;
    d.m->wield("spear");
    b->p = glm::vec3(0, 0.1f, -2.6f);
    d.press(SDL_SCANCODE_F), d.run(40);
    double spear = b->hp;
    d.m->wield("dagger");
    check(sword == 100 && spear == 96 && d.m->weapon.light.size() == 4 && d.m->weapon.reach < 1.5f, fmt("melee: weapons are data: the sword misses at 2.6 m (%.0f), the spear hits (%.0f); the dagger strings 4 swings", sword, spear));
  }
  { // a stun from the status effects stops a swing starting
    Duel d(demo(tmpl, json::array(), json::object()));
    d.a->life.fx.apply("stun");
    d.press(SDL_SCANCODE_F);
    check(d.m->mt < 0 && d.stat("hits") == 0, "melee + effects: stunned (game/effects.json \"stun\"), the swing does not start");
  }
  for (const char* how : {"dodge", "block", "parry"}) { // the auto-player wins a duel by its defence, then the opening; its plan says so
    json rec = demo(tmpl, json::array({put("zombie", 0, -8)}), {{"bot", {{"defend", how}}}});
    rec["achievements"] = {{{"id", "opener"}, {"name", "Opener"}, {"at", "/melee/punished"}, {"n", 2}, {"plan", "hit them in the opening"}}};
    Duel d(rec, true);
    json earned = json::array();
    double now = 0;
    sim_achievements(d.g, earned, now);
    std::set<std::string> plans;
    MobP z = d.mob(0);
    int f = 0;
    for (; f < 60 * 60 && (z->mode != "dead" || earned.empty()); f++) {
      step(d.g, DT), now = f / 60.0;
      if (d.g.state == "play" && f % 10 == 0) plans.insert(d.g.plan());
    }
    std::string want = std::string(how) + " its telegraphed swing, then hit it in the opening";
    bool said = std::any_of(plans.begin(), plans.end(), [&](const std::string& p) { return p.find("Goal: Opener") == 0 && p.find(want) != std::string::npos; });
    const char* stat = !strcmp(how, "dodge") ? "dodged" : !strcmp(how, "block") ? "blocked" : "parried";
    check(z->mode == "dead" && earned.size() == 1 && said && d.stat(stat) >= 1 && d.a->life.hp > 10,
          fmt("melee: the auto-player duels a dusk walker by %s (%s %d, punished %d) and wins in %.0f s with %d health; earns \"Opener\"; its plan says \"%s\"", how, stat, d.stat(stat), d.stat("punished"), f / 60.0, d.a->life.hp, want.c_str()));
  }
}

int melee_pic(const json& tmpl, const std::string& out) {
  Duel d(demo(tmpl, json::array({put("zombie", 0.3f, -2.2f)}), json::object()));
  MobP z = d.mob(0);
  d.g.pitch = -0.12f;
  d.until(z, "wind", 600, 0.35f); // mid-telegraph: swollen
  d.m->stamina = 60, d.m->guard = 22, d.m->guard_up = 0.3f;
  Target t = target_create(276, 191);
  std::vector<uint8_t> px(276 * 191 * 4);
  tv_frame(d.g, t, px);
  for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
  stbi_flip_vertically_on_write(1);
  stbi_write_png(out.c_str(), 276, 191, 4, px.data(), 276 * 4);
  printf("%s: phase %s, stamina %.0f, guard %.0f\n", out.c_str(), d.m->foes[z.get()].phase.c_str(), d.m->stamina, d.m->guard);
  return 0;
}
