// stalker_threat_ai's --sim checks (stalker.h): every part of the base on fixed 60 Hz steps, no real waiting.
#include "stalker.h"
#include "combat.h"
#include "game.h"
#include "gdmath.h"
#include "sandbox.h"
#include "stealth.h"
using nlohmann::json;
using namespace gd;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
void sim_achievements(Game& g, json& earned, const double& t);

// A fixed 60 m floor, the player at the middle, the record's "stalker" as given (and "stealth" when asked).
static json demo(const json& tmpl, const json& stalker, const json& stealth = nullptr) {
  json items = {{{"p", {0, -0.25, 0}}, {"s", {60, 0.5, 60}}, {"c", "#3a3a4a"}}};
  json r = {{"title", "STALKER CHECK"}, {"prompt", "stalker check"}, {"genre", "Walking sim"}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]}, {"start", {0, 0.1, 0}},
            {"goal", {0, 0, 28}}, {"items", items}, {"combat", {{"health", 20}, {"hit", {{"damage", 5}, {"reach", 2.2}, {"every", 0.45}}}}}, {"stalker", stalker}};
  if (!stealth.is_null()) r["stealth"] = stealth;
  return r;
}
static void play(Game& g, GodotRng& rng, const json& rec, bool ai) {
  quiet(g, rng);
  g.ready();
  g.ai = ai;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, 1.0f / 60);
  if (!ai) g.menu_choose(0);
}
static void run(Game& g, float s) { for (int f = 0; f < (int)(s * 60); f++) step(g, 1.0f / 60); }
static std::shared_ptr<Mob> hunter(Game& g) { return g.stalker ? g.stalker->mob.lock() : nullptr; }
static float away(Game& g) { auto c = hunter(g); return c ? glm::length(glm::vec2(c->p.x - g.player.position.x, c->p.z - g.player.position.z)) : -1; }
static void face(Game& g) { if (auto c = hunter(g)) g.yaw = atan2f(-(c->p.x - g.player.position.x), -(c->p.z - g.player.position.z)); }

void stalker_checks(const json& tmpl) {
  GodotRng rng(41);
  std::map<std::string, std::string> heard;
  auto ears = [&](Game& g) { heard.clear(), g.happened = [&](const std::string& e, const std::string& w) { heard[e] = w; }; };
  json base = {{"kind", "zombie"}, {"start", 20}};
  {
    Game g, h;
    play(g, rng, demo(tmpl, base), false);
    json r = demo(tmpl, base);
    r.erase("stalker");
    play(h, rng, r, false);
    run(g, 1);
    check(g.stalker && !h.stalker && hunter(g) && away(g) > 15 && away(g) < 25, fmt("stalker: a record's \"stalker\" puts one hunter %.1f m away (any kind of creature, here the zombie); without it nothing changes", away(g)));
    h.free_all(), g.free_all();
  }
  { // it cannot be killed; looked at it stands still, looked away from it closes in (and nearer is faster)
    Game g;
    play(g, rng, demo(tmpl, base), false);
    run(g, 1);
    auto c = hunter(g);
    g.arena->mobs.hurt(c, 5000, g.player.position);
    run(g, 0.2f);
    bool alive = c->mode != "dead" && c->hp > 100;
    g.yaw = atan2f(-(c->p.x - g.player.position.x), -(c->p.z - g.player.position.z)); // eyes on it
    float a = away(g);
    for (int f = 0; f < 240; f++) face(g), step(g, 1.0f / 60);
    float held = away(g);
    g.yaw += 3.14159f; // eyes away
    for (int f = 0; f < 180; f++) step(g, 1.0f / 60), g.yaw = g.yaw;
    float closed = away(g);
    check(alive && fabsf(held - a) < 0.6f && closed < held - 1.0f, fmt("stalker: it cannot be killed; stands still while looked at (%.1f m to %.1f m in 4 s), closes in when looked away from (to %.1f m in 3 s)", a, held, closed));
    g.free_all();
  }
  { // static and sanity grow as it nears; the catch: jumpscare, you are down, then you wake and the night starts over, the hunter far again
    Game g;
    json r = demo(tmpl, base);
    play(g, rng, r, false);
    ears(g);
    run(g, 1);
    float far_stat = g.stalker->stat;
    bool near_told = false, scared = false;
    float min_san = 100, top_stat = 0;
    int f = 0;
    for (; f < 60 * 90 && !heard.count("caught"); f++) {
      step(g, 1.0f / 60);
      min_san = std::min(min_san, g.stalker->sanity), top_stat = std::max(top_stat, g.stalker->stat);
    }
    near_told = heard.count("stalker_near") > 0;
    scared = g.stalker->scare > 0 && g.arena->life.dead;
    float caught_at = f / 60.0f;
    for (int k = 0; k < 60 * 30 && (g.arena->life.dead || g.stalker->caught); k++) step(g, 1.0f / 60);
    run(g, 1);
    check(far_stat < 0.2f && top_stat > 0.7f && min_san < 90 && near_told && scared && heard["caught"] == "reached" && !g.arena->life.dead && !g.stalker->caught && g.stalker->sanity > 90 && away(g) > 15,
          fmt("stalker: static %.2f far, %.2f near; sanity down to %.0f; caught at %.1f s (jumpscare shown, you are down); you wake, sanity %.0f, the hunter %.1f m off again", far_stat, top_stat, min_san, caught_at, g.stalker->sanity, away(g)));
    g.free_all();
  }
  { // hearing and hiding are stealth.h's: standing in a hide spot, it comes to you and cannot catch you
    Game g;
    json r = demo(tmpl, {{"kind", "zombie"}, {"start", 14}, {"sanity", {{"drain", 0.2}}}}, {{"hide", json::array({json{{"at", json::array({0, 0, 0})}, {"r", 2}}})}, {"kinds", json::array({"none"})}});
    play(g, rng, r, false);
    ears(g);
    float nearest = 99;
    for (int f = 0; f < 60 * 50; f++) step(g, 1.0f / 60), nearest = std::min(nearest, away(g));
    check(g.stealth && g.stealth->hidden && nearest < 3 && !heard.count("caught") && !g.arena->life.dead, fmt("stalker: in a hide spot (stealth.h) it came to %.1f m and could not catch you in 50 s", nearest));
    g.free_all();
  }
  { // the auto-player runs from it (its plan says so) and outlasts the night, earning "Outlast It"
    Game g;
    json r = demo(tmpl, {{"kind", "zombie"}, {"start", 14}, {"survive", 40}});
    json listed = stalker_achievements(r, json::array());
    r["achievements"] = listed;
    play(g, rng, r, true);
    json earned = json::array();
    double now = 0;
    sim_achievements(g, earned, now);
    bool ran = false;
    int caught = 0;
    auto was = g.happened; // the achievements' own ears stay on
    heard.clear(), g.happened = [&, was](const std::string& e, const std::string& w) { heard[e] = w; if (was) was(e, w); };
    for (int f = 0; f < 60 * 80 && earned.empty(); f++) {
      step(g, 1.0f / 60), now = f / 60.0;
      if (f % 15 == 0) ran |= g.plan().find("run from it") != std::string::npos;
    }
    check(listed.size() == 1 && earned.size() == 1 && ran && !heard.count("caught"),
          fmt("stalker: the auto-player runs from it (plan says so) and outlasts the night, earning \"Outlast It\" (/ev/survived) at %.1f s without being caught", now));
    g.free_all();
  }
  { // the same record fragment in the block world: refused without nothing to hunt with is not needed; a block sandbox accepts it
    json r = {{"genre", "Block sandbox"}, {"stalker", base}};
    check(Stalker::make(r) && !Stalker::make(json::object()) && !Stalker::make({{"genre", "Walking sim"}, {"stalker", base}}), "stalker: a block sandbox takes the record at once; a walking sim only with \"combat\"; no record key, no hunter");
  }
}
