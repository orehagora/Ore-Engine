// --sim box_bot / box_mobs / box_fight: stage 4b-2's parity dumps of the block sandbox's creatures and auto-player,
// written the way engine/tools/godot_sandbox_mobs.gd dumps Godot (keep the two alike; engine/tools/stage4b2_*.py
// diff them). The "minecraft" record, saving off, 1/60 s steps.
//   box_bot <seed> <seconds> <out.json>     the auto-player plays: its decisions, a trace each second, the totals and
//                                           every tick's time
//   box_mobs <seed> <scene> <seconds> <out.json>  the player stands at the start (scene day / night) or in a realm (kiln /
//                                           steppe) with time stopped, kept alive: every creature each second
//   box_fight <script.json> <out.json>      scripted fights: health, drops, experience and events after each step
#include "game.h"
#include "clock.h"
#include "hud.h"
#include <glm/gtc/matrix_transform.hpp>
#include "library.h"
#include "log.h"
#include "sandbox.h"
#include "orbit.h"
#include "top_down.h"
#include "stance.h"
#include "swim.h"
#include "tactical.h"
#include <chrono>
#include <fstream>
#include <thread>
using nlohmann::json;

void quiet(Game& g, GodotRng& rng);
glm::mat4 camera(const Game& g);
void step(Game& g, float dt = 1.0f / 60);
json record(const std::string& prompt);
void sim_achievements(Game& g, json& earned, const double& t); // sim.cpp

static json r3(glm::vec3 v) { return {std::round(v.x * 1000) / 1000, std::round(v.y * 1000) / 1000, std::round(v.z * 1000) / 1000}; }
static int total(const Json& d) { int n = 0; for (auto& [k, v] : d.items()) n += v.get<int>(); return n; }

struct Box {
  GodotRng rng{7};
  Game g;
  std::map<std::string, int> events;
  json log = json::array();
  explicit Box(json rec, bool human) {
    quiet(g, rng);
    g.happened = [this](const std::string& e, const std::string& w) { events[e]++, log.push_back({e, w}); };
    g.ready();
    g.ai = true;
    SandboxWorld::SAVE_DIR = "";
    g.load_record(Game::prepare(rec));
    g.box->vox.sync = true;
    if (human) g.set_ai(false), g.state = "play", g.load_visible = false;
  }
};

static json mob_rows(const Sandbox& b) {
  json out = json::array();
  for (auto& c : b.mobs.live)
    out.push_back({c->name, {(int)floorf(c->p.x), (int)floorf(c->p.y), (int)floorf(c->p.z)}, c->mode, std::round(c->hp * 100) / 100});
  return out;
}

// main.cpp frame(): the picture as the television shows it, the HUD on it, waited for (the worker's read-back)
void tv_frame(Game& g, const Target& target, std::vector<uint8_t>& px, int w, int h) {
  FrameTime draw(FP_DRAW);
  glBindFramebuffer(GL_FRAMEBUFFER, target.fbo);
  glViewport(0, 0, w, h);
  glm::mat4 cam = camera(g);
  View v = g.level.env;
  if (g.box) g.box->env(v);
  Clock::env(g, v);
  if (g.swim) g.swim->tint(g, v, glm::vec3(cam[3])); // as main.cpp
  v.view = glm::inverse(cam), v.proj = glm::perspective(glm::radians((g.top ? g.top->fov : g.orbit ? g.orbit->fov_now() : g.fp ? 70.0f : 50.0f) + (g.stance ? g.stance->fov() : 0.0f)), (float)w / h, 0.2f, 120.0f), v.w = w, v.h = h;
  if (g.tac) g.tac->look_view(g, v, w, h); // as main.cpp: the agent select's preview
  ps1_begin(v);
  g.draw(v.view);
  ps1_end();
  hand_draw(g, cam);
  { FrameTime t(FP_READ); glReadPixels(0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, px.data()); }
  FrameTime hud(FP_HUD);
  hud_draw(g, px.data(), w, h);
}

void tv_frame(Game& g, const Target& target, std::vector<uint8_t>& px) {
  tv_frame(g, target, px, 276, 191);
}

// frames: as the game worker runs it (chunks on their threads, every tick drawn with the HUD), from dusk: item 6's run
int box_bot(uint64_t seed, float seconds, const std::string& out, bool frames_too) {
  json rec = record("minecraft");
  rec["sandbox"]["seed"] = (double)seed;
  if (frames_too) rec["sandbox"]["day_start"] = 0.40;
  Box run(rec, false);
  Game& g = run.g;
  Sandbox& b = *g.box;
  json earned = json::array();
  double now = 0;
  sim_achievements(g, earned, now);
  Target target = target_create(276, 191);
  std::vector<uint8_t> px(276 * 191 * 4);
  int most_mobs = 0;
  if (frames_too) b.vox.sync = false;
  size_t log0 = Lib::read("res://library/bot_log.json", Json::array()).size();
  json decisions = json::array(), trace = json::array();
  std::string task = "\x01";
  std::vector<double> ms;
  json long_ticks = json::array(); // frame_report's line for each tick over 20 ms
  int last_work = 0;
  double idle = 0, longest_idle = 0;
  glm::vec3 anchor = g.player.position;
  bool realm = false;
  Watch watch; // the takeover agent's no-progress flag (game.cpp), as live play raises it
  json flags = json::array();
  double longest_stall = 0;
  int frames = (int)lroundf(seconds * 60);
  for (int f = 0; f < frames; f++) {
    auto t0 = std::chrono::steady_clock::now();
    { FrameTime t(FP_SIM); step(g); }
    if (frames_too) tv_frame(g, target, px), most_mobs = std::max(most_mobs, (int)b.mobs.live.size());
    ms.push_back(std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count());
    if (std::string l = frame_report(ms.back()); frames_too && !l.empty()) long_ticks.push_back(l);
    double t = (f + 1) / 60.0;
    now = t;
    if (getenv("TRACE_FROM") && t >= atof(getenv("TRACE_FROM")) && t <= atof(getenv("TRACE_TO")))
      printf("T %.4f %s pos %.4f %.4f %.4f yaw %.4f pitch %.4f want %.3f %.3f %.3f mining %d sel %d held %s look %d,%d,%d id %d inv %d %d %d %d around %s vel %.2f %.2f %.2f floor %d\n", t, b.bot.task.c_str(), g.player.position.x, g.player.position.y,
             g.player.position.z, g.yaw, g.pitch, g.want.x, g.want.y, g.want.z, (int)b.mining, b.sel, b.held().c_str(), b.look().cell.x, b.look().cell.y, b.look().cell.z, b.look().id, b.count("cobble"), b.count("dirt"), b.count("stone_bricks"), b.count("planks"), b.bot._around().c_str(), b.vel.x, b.vel.y, b.vel.z, (int)b.on_floor);
    if (b.bot.task != task) task = b.bot.task, decisions.push_back({std::round(t * 1000) / 1000, task, r3(g.player.position)});
    int work = total(b.stats["mined"]) + b.stats["placed"].get<int>() + total(b.stats["crafted"]);
    if (work != last_work || glm::distance(g.player.position, anchor) > 3.0f) last_work = work, anchor = g.player.position, idle = 0;
    else longest_idle = std::max(longest_idle, idle += 1.0 / 60);
    realm = realm || b.realm.here != "";
    if (watch.frame(g, 1.0 / 60, false, false) == "stalled") flags.push_back({{"t", std::round(t)}, {"pos", r3(g.player.position)}, {"task", b.bot.task}});
    longest_stall = std::max(longest_stall, watch.stalled);
    if ((f + 1) % 60 == 0)
      trace.push_back({{"t", (int)lround(t)}, {"pos", r3(g.player.position)}, {"task", b.bot.task}, {"yaw", std::round(g.yaw * 1000) / 1000}, {"hp", b.life.hp},
                       {"hunger", std::round(b.life.hunger * 100) / 100}, {"day", std::round(b.day * 10000) / 10000}, {"mobs", b.mobs.live.size()}, {"note", b.bot.note}, {"here", b.realm.here}});
  }
  Json blog = Lib::read("res://library/bot_log.json", Json::array());
  double worst = 0, low_rate = 1e9, sum = 0;
  for (size_t i = 0; i < ms.size(); i++) {
    worst = std::max(worst, ms[i]), sum += ms[i];
    if (i % 60 == 59) low_rate = std::min(low_rate, 60000.0 / std::max(sum, 1e-3)), sum = 0;
  }
  json res = {{"seed", seed}, {"seconds", seconds}, {"mined", total(b.stats["mined"])}, {"placed", b.stats["placed"]}, {"crafted", json::parse(b.stats["crafted"].dump())},
              {"killed", json::parse(b.stats["killed"].dump())}, {"deaths", b.life.deaths}, {"stuck_waits", g.stuck_waits}, {"bot_log_new", (int)(blog.size() - log0)},
              {"longest_idle_s", longest_idle}, {"longest_stall_s", longest_stall}, {"no_progress_flags", flags}, {"realm", realm}, {"huts", b.bot.huts}, {"slept", b.life.slept}, {"level", b.life.level()}, {"stats", json::parse(b.stats.dump())}, {"events", run.events}, {"decisions", decisions},
              {"trace", trace}, {"tick_ms_max", worst}, {"lowest_tick_rate", low_rate}, {"most_creatures", most_mobs},
              {"ticks_over_33ms", std::count_if(ms.begin(), ms.end(), [](double x) { return x > 33; })}, {"long_ticks", long_ticks}, {"earned", earned}};
  for (auto& s : b.inv) res["inv"].push_back(s.empty() ? json() : json{s.item, s.n}); // the bag at the end
  std::ofstream(out) << res.dump(1);
  printf("seed %llu: %.0f s, mined %d, placed %d, crafted %d, deaths %d, stuck %d, huts %d, longest idle %.1f s, longest stall %.1f s, %zu no-progress flags, realm %d, worst tick %.2f ms\n",
         (unsigned long long)seed, seconds, total(b.stats["mined"]), b.stats["placed"].get<int>(), total(b.stats["crafted"]), b.life.deaths, g.stuck_waits, b.bot.huts, longest_idle,
         longest_stall, flags.size(), (int)realm, worst);
  printf("earned %zu achievements: %s\n", earned.size(), earned.dump().c_str());
  g.free_all();
  return 0;
}

int box_mobs(uint64_t seed, const std::string& scene, float seconds, const std::string& out) {
  json rec = record("minecraft");
  rec["sandbox"]["seed"] = (double)seed;
  rec["sandbox"]["day"] = 1e9; // time stands still
  rec["sandbox"]["day_start"] = scene == "night" ? 0.75 : 0.25;
  Box run(rec, true);
  Game& g = run.g;
  Sandbox& b = *g.box;
  if (scene == "kiln" || scene == "steppe") { // through to the realm's middle, the chunks there made first
    b.realm.here = "";
    b.realm.travel(scene);
    for (int f = 0; f < 600 && !b.ready_to_show(); f++) step(g), std::this_thread::sleep_for(std::chrono::microseconds(300));
  }
  json rows = json::array();
  for (int f = 0, n = (int)lroundf(seconds * 60); f < n; f++) {
    g.want = glm::vec3(0);
    b.life.hp = Survival::MAX; // kept alive: the scene stays where it is
    step(g);
    if ((f + 1) % 60 == 0) rows.push_back({{"t", (f + 1) / 60}, {"p", r3(g.player.position)}, {"hp", b.life.hp}, {"mobs", mob_rows(b)}});
  }
  json res = {{"seed", seed}, {"scene", scene}, {"rows", rows}, {"events", run.log}};
  std::ofstream(out) << res.dump(1);
  printf("%s seed %llu: %zu creatures at the end\n", scene.c_str(), (unsigned long long)seed, b.mobs.live.size());
  g.free_all();
  return 0;
}

int box_fight(const std::string& script, const std::string& out) {
  json sc = json::parse(read_text(script));
  json results = json::array();
  for (auto& fight : sc["fights"]) {
    json rec = record("minecraft");
    rec["sandbox"]["day"] = 1e9;
    rec["sandbox"]["day_start"] = fight.value("day", 0.25);
    Box run(rec, true);
    Game& g = run.g;
    Sandbox& b = *g.box;
    b.mobs._spawn_t = 1e9, b.mobs.live.clear();
    for (auto& s : b.inv) s = {};
    if (fight.contains("realm")) {
      b.realm.travel(fight["realm"]);
      for (int f = 0; f < 600 && !b.ready_to_show(); f++) step(g), std::this_thread::sleep_for(std::chrono::microseconds(300));
      for (int f = 0; f < 4; f++) step(g);
    }
    glm::ivec3 f0 = b.feet();
    for (auto& it : fight.value("give", json::array())) b.add(it[0], it[1].get<int>());
    if (fight.contains("armour")) b.armour = {fight["armour"], 1, b.items[fight["armour"]].uses};
    MobP c;
    glm::vec3 spot(0);
    json steps = json::array();
    for (auto& s : fight["steps"]) {
      if (s.contains("spawn")) {
        spot = glm::vec3(f0) + glm::vec3(s["spawn"][1].get<float>() + 0.5f, s["spawn"][2].get<float>(), s["spawn"][3].get<float>() + 0.5f);
        c = b.mobs.spawn(s["spawn"][0], spot);
        c->t = 99.0;
      }
      if (s.contains("dragon")) // the realm's dragon, as realms.gd _dragon brings it
        for (auto& m : b.mobs.live)
          if (json_get(m->k(), "behaviour", "") == "dragon") c = m;
      if (s.contains("select"))
        for (int i = 0; i < Sandbox::SLOTS; i++)
          if (b.inv[i].item == s["select"].get<std::string>()) { if (i >= 9) b.swap(i, b.sel); else b.select(i); break; }
      if (s.contains("ring")) { // the use button on the nearest bell stone
        glm::ivec3 best(0, -999, 0);
        for (int dx = -16; dx <= 16; dx++)
          for (int dz = -16; dz <= 16; dz++)
            for (int dy = -4; dy <= 4; dy++)
              if (glm::ivec3 q = f0 + glm::ivec3(dx, dy, dz); b.vox.get_block(q) == b.vox.ids["bell_stone"] && (best.y == -999 || glm::distance(glm::vec3(q), glm::vec3(f0)) < glm::distance(glm::vec3(best), glm::vec3(f0)))) best = q;
        if (best.y > -999) b.realm.ring(best);
      }
      int frames = s.value("frames", 1);
      bool pin = s.value("pin", false), aim = s.value("aim", false), near = s.value("near", false);
      std::string hold = s.value("hold", "");
      for (int i = 0; i < frames; i++) {
        if (s.value("heal", false)) b.life.hp = Survival::MAX; // the fight goes on to its end
        if (c && pin) c->p = spot, c->v = glm::vec3(0);
        if (c && near && c->mode != "dead") { // the player beside it (a dragon resting by its bell)
          glm::vec3 to = c->p - g.player.position;
          to.y = 0;
          if (glm::length(to) > 2.5f) g.player.position = c->p - glm::normalize(to) * 2.5f, b.vel = glm::vec3(0);
        }
        if (c && aim && c->mode != "dead") {
          glm::vec3 d = c->p + glm::vec3(0, json_get(c->k(), "h", 1.0).get<float>() * 0.5f, 0) - b.eye();
          g.yaw = atan2f(-d.x, -d.z), g.pitch = atan2f(d.y, glm::length(glm::vec2(d.x, d.z)));
        }
        b._lmb = hold == "LMB", b._rmb = hold == "RMB";
        step(g);
      }
      b._lmb = b._rmb = false;
      json inv = json::object();
      for (auto& sl : b.inv)
        if (!sl.empty()) inv[sl.item] = inv.value(sl.item, 0) + sl.n;
      steps.push_back({{"step", s.value("name", "")}, {"hp", b.life.hp}, {"deaths", b.life.deaths}, {"xp", b.life.xp}, {"inv", inv}, {"mobs", mob_rows(b)},
                       {"events", run.log}, {"down", json(b.realm.down)}});
      run.log = json::array();
    }
    results.push_back({{"fight", fight["name"]}, {"steps", steps}});
    g.free_all();
  }
  std::ofstream(out) << results.dump(1);
  printf("%zu fights\n", results.size());
  return 0;
}
