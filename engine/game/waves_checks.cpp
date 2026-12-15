// wave_spawner_director's --sim checks (waves.h): every part of the base with time injected, both worlds, the
// auto-player holding out for three waves; --sim waves_pic <out.png> puts the wave counter on screen.
#include "waves.h"
#include "achievements.h"
#include "combat.h"
#include "game.h"
#include "gdmath.h"
#include "pieces.h"
#include "ps1.h"
#include "sandbox.h"
#include <set>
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

// The demo record: combat's fixed level (a 40 m floor) with "waves" over a small default set.
static json demo(const json& tmpl, const json& waves) {
  json w = {{"list", json::array({{{"spawn", json::array({json::array({"boar", 2}), json::array({"goat", 1})})}, {"every", 1}}, {{"spawn", json::array({json::array({"boar", 1})})}}})},
            {"start", {{"after", 1}}}, {"pause", 2}, {"ring", {8, 14}}};
  for (auto& [k, v] : waves.items()) w[k] = v;
  return {{"title", "WAVES CHECK"}, {"prompt", "waves check"}, {"genre", "Walking sim"}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]}, {"start", {0, 0.1, 0}},
          {"items", {{{"p", {0, -0.25, 0}}, {"s", {40, 0.5, 40}}, {"c", "#556655"}}}},
          {"combat", {{"health", 20}, {"hit", {{"damage", 5}, {"reach", 2.2}, {"every", 0.45}}}}}, {"waves", w}};
}

static void play(Game& g, GodotRng& rng, const json& rec, bool ai) {
  quiet(g, rng);
  g.ready();
  g.ai = ai;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, DT);
  if (!ai) g.menu_choose(0);
}

static void kill_all(Game& g) { // every wave creature out there falls
  Mobs& m = g.arena ? g.arena->mobs : g.box->mobs;
  for (auto& w : g.waves->live)
    if (auto c = w.c.lock()) m.hurt(c, 9999, g.player.position);
}
static int clear_wave(Game& g, float most = 30) { // kill each as it comes until the wave is over; how many were in it
  int n = 0;
  for (int f = 0; f < most * 60 && g.waves->state == "wave"; f++) n += (int)g.waves->live.size(), kill_all(g), step(g, DT);
  return n;
}

void waves_checks(const json& tmpl) {
  GodotRng rng(17);
  {
    Game g, h;
    json plain = demo(tmpl, json::object()), bare = plain;
    plain.erase("waves"), bare.erase("combat");
    play(g, rng, plain, false), play(h, rng, bare, false);
    check(!g.waves && !h.waves, "waves: a record without \"waves\" has none (old records unchanged); a walking sim's waves need \"combat\"");
    g.free_all(), h.free_all();
  }
  { // waves as data: kinds and counts in turn, timing, a ring, the counter, the events, the pause, a lost one comes again
    Game g;
    play(g, rng, demo(tmpl, json::object()), false);
    std::vector<std::string> said;
    g.happened = [&](const std::string& e, const std::string& w) { if (e.rfind("wave", 0) == 0) said.push_back(e + " " + w); };
    Waves& w = *g.waves;
    Mobs& m = g.arena->mobs;
    run(g, 0.9f);
    bool waited = w.wave == 0 && m.live.empty();
    std::vector<float> at;
    std::vector<std::string> kinds;
    for (int f = 0; f < 60 * 4; f++) {
      step(g, DT);
      if (m.live.size() > kinds.size()) at.push_back(f / 60.0f), kinds.push_back(m.live.back()->name);
    }
    float lo = 99, hi = 0, off = 0;
    for (auto& c : m.live) {
      float d = glm::length(glm::vec2(c->p.x - g.player.position.x, c->p.z - g.player.position.z));
      lo = std::min(lo, d), hi = std::max(hi, d), off = std::max(off, fabsf(c->p.y));
    }
    bool order = kinds == std::vector<std::string>{"boar", "goat", "boar"} && at.size() == 3 && fabsf(at[1] - at[0] - 1) < 0.05f && fabsf(at[2] - at[1] - 1) < 0.05f;
    check(waited && w.wave == 1 && order && lo >= 8 && hi <= 14 && off < 0.05f && w.plan("").find("wave 1, 3 left") == 0,
          fmt("waves: wave 1 after the 1 s start: boar, goat, boar 1 s apart (%.2f %.2f s), on the ring 8-14 m (%.1f-%.1f) on the floor (%.3f off); plan '%s'",
              at.size() > 1 ? at[1] - at[0] : 0.0f, at.size() > 2 ? at[2] - at[1] : 0.0f, lo, hi, off, w.plan("").c_str()));
    std::weak_ptr<Mob> lost = m.live[0];
    m.live[0]->p = g.player.position + glm::vec3(70, 0, 0); // past the creatures' 56 m: gone without dying
    step(g, DT), step(g, DT); // gone, then put in again at once (the wave's gap is long over)
    bool back = lost.expired() && w.live.size() == 3 && w.queue.empty() && w.killed == 0;
    w.queue.push_back("goat"); // one still to come, for the rebuild
    json saved = g.save();
    Game h;
    play(h, rng, demo(tmpl, json::object()), false);
    h.load(saved);
    bool kept = h.waves->wave == 1 && h.waves->queue.size() == 1 && h.waves->live.size() == 3 && h.waves->live[0].c.lock() == h.arena->mobs.live[0];
    h.free_all();
    clear_wave(g);
    bool cleared = w.state == "pause" && w.cleared == 1 && w.killed == 4 && g.arena->stats["waves"] == 1 && w.said == "WAVE 1 CLEARED";
    run(g, 1.9f);
    bool paused = w.wave == 1;
    run(g, 0.2f);
    check(back && kept && cleared && paused && w.wave == 2 && said.size() >= 3 && said[0] == "wave_start 1" && said[1] == "wave_cleared 1" && said[2] == "wave_start 2",
          fmt("waves: one lost far off comes again (queue %zu); a live rebuild keeps the wave; cleared (killed %d, stats waves %s), 2 s pause, wave 2 (%zu events)",
              w.queue.size(), w.killed, g.arena->stats["waves"].dump().c_str(), said.size()));
    g.free_all();
  }
  { // spawn points in turn; the sides of a square round the player (a screen's edges)
    Game g, h;
    json one = {{"list", json::array({{{"spawn", json::array({json::array({"boar", 4})})}, {"every", 0.2}}})}, {"start", {{"after", 0}}}};
    json p = one, e = one;
    p["at"] = "points", p["points"] = {{5, 0, 5}, {-5, 0, 5}};
    e["at"] = "edges", e["edge"] = 12;
    play(g, rng, demo(tmpl, p), false), play(h, rng, demo(tmpl, e), false);
    run(g, 1), run(h, 1);
    bool pts = g.arena->mobs.live.size() == 4, edges = h.arena->mobs.live.size() == 4;
    for (size_t i = 0; pts && i < 4; i++) pts = glm::distance(glm::vec2(g.arena->mobs.live[i]->at.x, g.arena->mobs.live[i]->at.z), glm::vec2(i % 2 ? -5 : 5, 5)) < 0.6f;
    for (auto& c : h.arena->mobs.live) edges &= fabsf(std::max(fabsf(c->at.x), fabsf(c->at.z)) - 12) < 0.6f; // just spawned, about where they were put
    check(pts && edges, fmt("waves: \"points\" in turn (5,5) (-5,5) (5,5) (-5,5); \"edges\" on the 12 m square's sides (%zu, %zu)", g.arena->mobs.live.size(), h.arena->mobs.live.size()));
    g.free_all(), h.free_all();
  }
  { // endless: past the list the last wave again, counts round(n * mult^k + add * k) at most max, health * hp^k
    Game g;
    play(g, rng, demo(tmpl, {{"list", json::array({{{"spawn", json::array({json::array({"boar", 2})})}, {"every", 0.1}}})}, {"pause", 0.2}, {"cap", 10},
                             {"endless", {{"mult", 1.5}, {"add", 1}, {"max", 6}, {"hp", 2}}}}), false);
    std::vector<int> n;
    double hp1 = 0, hp3 = 0;
    for (int k = 0; k < 3; k++) {
      for (int f = 0; f < 600 && g.waves->state != "wave"; f++) step(g, DT);
      run(g, 1.5f);
      if (auto c = g.waves->live.empty() ? nullptr : g.waves->live[0].c.lock()) (k == 0 ? hp1 : hp3) = c->hp;
      n.push_back((int)(g.waves->live.size() + g.waves->queue.size()));
      clear_wave(g);
    }
    check(n == std::vector<int>{2, 4, 6} && hp1 > 0 && fabs(hp3 - hp1 * 4) < 1e-6 && g.waves->cleared == 3,
          fmt("waves: endless counts 2, 4 (2x1.5+1), 6 (7 at most 6): %d %d %d; wave 3's health x4 (%.0f against %.0f)", n[0], n[1], n[2], hp3, hp1));
    g.free_all();
  }
  { // the director: calm builds faster, damage peaks it, the peak holds, rest stops spawning until it relaxes, build again
    Game g;
    json d = {{"peak", 0.5}, {"peak_s", 1}, {"rest_s", 2}, {"rest_below", 0.3}, {"hurt", 2}, {"relax", 0.2}, {"low", 0}, {"calm", 0.5}};
    play(g, rng, demo(tmpl, {{"list", json::array({{{"spawn", json::array({json::array({"boar", 20})})}, {"every", 0.5}}})}, {"cap", 20}, {"director", d}}), false);
    std::vector<std::string> moods;
    g.happened = [&](const std::string& e, const std::string& w) { if (e == "director") moods.push_back(w); };
    Waves& w = *g.waves;
    for (int f = 0; f < 600 && w.live.size() < 3; f++) step(g, DT);
    int f0 = 0;
    for (; f0 < 120 && w.live.size() < 4; f0++) step(g, DT);
    bool fast = f0 >= 14 && f0 <= 16; // 0.5 s x 0.5 at intensity 0
    g.arena->life.hurt(6); // 6 of 20: 2 x 0.3 = 0.6
    step(g, DT);
    bool peak = w.mood == "peak" && w.intensity > 0.55f;
    run(g, 1.05f);
    bool rest = w.mood == "rest";
    size_t had = w.live.size();
    run(g, 1.9f);
    bool held = w.live.size() == had && w.mood == "rest";
    run(g, 0.3f);
    bool build = w.mood == "build";
    run(g, 1.2f);
    check(fast && peak && rest && held && build && w.live.size() > had && moods == std::vector<std::string>{"peak", "rest", "build"},
          fmt("waves: director: calm spawns every %.2f s; 6 damage peaks it (%s), held 1 s, rest spawns none for 2 s (%zu), builds again and spawns (%zu)",
              f0 / 60.0f, moods.empty() ? "" : moods[0].c_str(), had, w.live.size()));
    w.spec["director"]["low"] = 0.5, g.arena->life.hp = 8, w.intensity = 0; // 12 of 20 missing: never under 0.5 x 0.6
    run(g, 2);
    bool low = w.intensity >= 0.299f;
    w.spec["director"]["low"] = 0.8, w.mood = "rest", w.mood_t = 0; // missing health keeps it over rest_below: rest_max ends it
    run(g, 26);
    check(low && w.mood != "rest", fmt("waves: director: missing health holds the intensity up (%.2f); a rest ends by rest_max even so (%s)", w.intensity, w.mood.c_str()));
    g.free_all();
  }
  { // win rules: clear all the waves; survive for a time
    Game g, h;
    std::vector<std::string> said;
    play(g, rng, demo(tmpl, {{"pause", 0.5}, {"win", {{"waves", 2}}}}), false);
    g.happened = [&](const std::string& e, const std::string&) { said.push_back(e); };
    for (int k = 0; k < 2; k++) {
      for (int f = 0; f < 600 && g.waves->state != "wave"; f++) step(g, DT);
      clear_wave(g, 40);
    }
    bool all = g.state == "win" && g.waves->state == "won" && g.hud.find("ALL WAVES CLEARED") == 0 && std::count(said.begin(), said.end(), "waves_won") == 1;
    play(h, rng, demo(tmpl, {{"win", {{"survive", 5}}}}), false);
    run(h, 5.5f);
    bool early = h.state == "play";
    run(h, 0.6f);
    check(all && early && h.state == "win" && h.hud.find("SURVIVED") == 0,
          fmt("waves: win by clearing 2 waves (%s, '%s'); win by surviving 5 s from the first wave (%s at 6.1 s)", g.state.c_str(), g.hud.substr(0, 17).c_str(), h.state.c_str()));
    g.free_all(), h.free_all();
  }
  { // an event raid: a flag starts it; "repeat" waits for the flag to go off and on again
    Game g;
    json rec = demo(tmpl, {{"list", json::array({{{"spawn", json::array({json::array({"boar", 1})})}}})}, {"start", {{"after", 0}, {"flag", "horn"}}}, {"repeat", true}});
    rec["saves"] = json::object(); // a flag store (a switch, a plate or the triggers base would set it)
    play(g, rng, rec, false);
    Waves& w = *g.waves;
    run(g, 3);
    bool none = w.wave == 0;
    Pieces::set_flag(g, "horn"), run(g, 0.5f);
    bool on = w.wave == 1;
    clear_wave(g), run(g, 3);
    bool waits = w.state == "wait" && w.cleared == 1 && w.wave == 0;
    Pieces::set_flag(g, "horn", false), step(g, DT), Pieces::set_flag(g, "horn"), run(g, 0.5f);
    check(none && on && waits && w.wave == 1 && w.state == "wave", fmt("waves: a raid waits for its flag, comes when it is set, after the last wave waits for it to be set again (%d cleared)", w.cleared));
    g.free_all();
  }
  { // the block sandbox: a night raid waits for the dark; its creatures stand on the blocks; cleared by kills
    GodotRng r2(3);
    Game g;
    quiet(g, r2);
    g.ready();
    json rec = record("minecraft");
    rec["sandbox"]["day"] = 1e9, rec["sandbox"]["day_start"] = 0.2;
    rec["waves"] = {{"list", json::array({{{"spawn", json::array({json::array({"zombie", 2})})}, {"every", 0.3}}})}, {"start", {{"after", 0}, {"night", true}}}, {"ring", {6, 10}}};
    g.load_record(Game::prepare(rec));
    g.box->vox.sync = true;
    g.set_ai(false), g.state = "play", g.load_visible = false;
    run(g, 2);
    bool day = g.waves->wave == 0;
    g.box->day = 0.75; // midnight
    int seen = 0;
    bool stand = true;
    for (int f = 0; f < 60 * 3 && seen < 2; f++) {
      step(g, DT);
      if ((int)g.waves->live.size() > seen) {
        auto c = g.waves->live.back().c.lock();
        glm::ivec3 under = floor3(c->p) - glm::ivec3(0, 1, 0);
        stand &= g.box->vox.solid(under) && !g.box->vox.solid(floor3(c->p)), seen++;
      }
    }
    std::string line = g.plan();
    clear_wave(g);
    check(day && seen == 2 && stand && g.waves->cleared == 1 && g.box->stats["waves"] == 1 && line.find("Waves: wave 1") != std::string::npos,
          fmt("waves: block sandbox: a night raid waits out the day, then 2 dusk walkers stand on blocks, killed: cleared (plan '...%s')", line.substr(line.size() > 40 ? line.size() - 40 : 0).c_str()));
    g.free_all();
  }
  { // the auto-player holds out three waves (no deaths), hunts each wave's creatures, says so, earns "/waves" 3
    Game g;
    auto wave = [](json spawn) { return json{{"spawn", spawn}}; };
    json list = json::array({wave(json::array({json::array({"zombie", 1})})), wave(json::array({json::array({"zombie", 2})})),
                             wave(json::array({json::array({"zombie", 1}), json::array({"boar", 1})}))});
    json rec = demo(tmpl, {{"list", list}, {"pause", 3}, {"heal", 20}, {"ring", {8, 12}}, {"endless", {{"mult", 1}, {"add", 1}}}});
    rec["achievements"] = {{{"id", "holdout"}, {"name", "Holdout"}, {"at", "/waves"}, {"n", 3}, {"plan", "hold out against the waves"}}};
    play(g, rng, rec, true);
    json earned = json::array();
    double now = 0;
    sim_achievements(g, earned, now);
    std::set<std::string> plans;
    for (int f = 0; f < 60 * 180 && earned.empty(); f++) {
      step(g, DT), now = f / 60.0;
      if (g.state == "play" && f % 30 == 0) plans.insert(g.plan());
    }
    bool says = std::any_of(plans.begin(), plans.end(), [](const std::string& p) { return p.find("Goal: Holdout") == 0 && p.find("now: wave ") != std::string::npos && p.find("fight the") != std::string::npos; });
    bool boar = std::any_of(plans.begin(), plans.end(), [](const std::string& p) { return p.find("fight the boar") != std::string::npos; });
    check(earned.size() == 1 && g.waves->cleared >= 3 && g.arena->life.deaths == 0 && says && boar,
          fmt("waves: the auto-player clears %d waves with %d deaths in %.0f s, hunting a boar too, earns \"Holdout\" (/waves 3); its plan says the wave (%zu lines)",
              g.waves->cleared, g.arena->life.deaths, now, plans.size()));
    g.free_all();
  }
}

int waves_pic(const json& tmpl, const std::string& out) {
  GodotRng rng(5);
  Game g;
  play(g, rng, demo(tmpl, {{"win", {{"waves", 5}}}, {"at", "points"}, {"points", {{1, 0, -5}, {-2, 0, -7}, {2.5, 0, -8}}}, {"every", 0.3}}), false);
  g.yaw = 0, g.pitch = -0.12f;
  run(g, 2.0f);
  Target t = target_create(276, 191);
  std::vector<uint8_t> px(276 * 191 * 4);
  tv_frame(g, t, px);
  for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
  stbi_flip_vertically_on_write(1);
  stbi_write_png(out.c_str(), 276, 191, 4, px.data(), 276 * 4);
  printf("%s: wave %d, %zu out, %zu to come\n", out.c_str(), g.waves->wave, g.waves->live.size(), g.waves->queue.size());
  g.free_all();
  return 0;
}
