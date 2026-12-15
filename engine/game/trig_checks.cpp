// --sim checks for the base triggers_cutscenes_qte (triggers.h): demo records in the scratch library, time stepped.
#include "achievements.h"
#include "combat.h"
#include "game.h"
#include "gl.h"
#include "library.h"
#include "log.h"
#include "progress.h"
#include "triggers.h"
#include <SDL3/SDL_scancode.h>
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <stb_image_write.h>
using nlohmann::json;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
void tv_frame(Game& g, const Target& target, std::vector<uint8_t>& px); // sim_box.cpp
glm::mat4 camera(const Game& g);                                         // main.cpp

static json demo(const std::string& key, const json& mover, const json& cam) {
  json floor = {{"p", {0, -0.25, 0}}, {"s", {40, 0.5, 40}}, {"c", "#556655"}};
  json gate = {{"glb", "res://assets/level/door_dungeon/door_dungeon.glb"}, {"p", {3, 0, -6}}, {"id", "gate"}};
  json lamp = {{"glb", "res://assets/level/street_lamp/street_lamp.glb"}, {"p", {-3, 0, -8}}, {"id", "lamp"}, {"hidden", true}};
  json rules = json::array({
      {{"id", "hall"}, {"when", {{"enter", {0, 0, -4}}, {"r", 1.5}}}, {"do", {{{"set", "in_hall"}}, {{"sound", "door"}}, {{"move", "gate"}, {"by", {0, 3, 0}}, {"over", 0.5}}, {{"scene", "ambush"}}}}},
      {{"id", "painting"}, {"when", {{"look", {-6, 1.6, -3}}, {"within", 12}, {"range", 12}, {"hold", 0.3}}}, {"do", {{{"show", "lamp"}}, {{"add", "score"}}}}},
      {{"id", "late"}, {"when", {{"timer", 2}, {"since", "in_hall"}}}, {"do", {{{"set", "late"}}}}},
      {{"id", "chain"}, {"when", {{{"counter", "score"}, {"at_least", 6}}, {{"flag", "dodged"}}}}, {"do", {{{"set", "all_done"}}}}},
      {{"id", "heard"}, {"when", {{"event", "qte"}, {"what", "pass"}}}, {"do", {{{"set", "heard_pass"}}}}},
      {{"id", "trap"}, {"bot", false}, {"once", false}, {"when", {{"enter", {8, 0, 0}}, {"r", 1}}}, {"do", {{{"add", "trapped"}}}}}});
  json ambush = {{"steps",
                  {{{"fade", "out"}, {"over", 0.2}}, {{"wait", 0.25}}, {{"fade", "in"}, {"over", 0.2}},
                   {{"camera", {{"from", {4, 3, -1}}, {"to", {3, 2.5, 0}}, {"look", {0, 1, -6}}, {"over", 1.5}}}}, {{"say", "LOOK OUT!"}, {"for", 1}}, {{"wait", 1.0}},
                   {{"qte", {{"key", "e"}, {"window", 1.5}, {"prompt", "PRESS E"}, {"pass", {{{"set", "dodged"}}, {{"add", "score"}, {"n", 5}}}}, {"fail", "hurt"}}}}, {{"wait", 0.3}}}}};
  json hurt = json::array({{{"set", "hit"}}, {{"say", "OUCH"}, {"for", 1}}});
  json ach = json::array({{{"id", "quick_hands"}, {"name", "Quick Hands"}, {"at", "/ev/qte/pass"}, {"n", 1}, {"plan", "press the timed prompt in time"}}});
  return {{"prompt", key}, {"title", to_upper(key)}, {"genre", "Walking sim"}, {"items", {floor, gate, lamp}}, {"start", {0, 0.1, 0}}, {"goal", {0, 0, -16}},
          {"triggers", rules}, {"scenes", {{"ambush", ambush}, {"hurt", hurt}}}, {"achievements", ach}, {"mover", mover}, {"cam", cam}};
}

static float shot(Game& g, const std::string& name) { // the TV picture, saved for looking at; returns its share of near-black pixels
  static Target t = target_create(276, 191);
  std::vector<uint8_t> px(276 * 191 * 4);
  tv_frame(g, t, px);
  int n = 0;
  for (size_t i = 0; i < px.size(); i += 4) n += px[i] < 12 && px[i + 1] < 12 && px[i + 2] < 12, px[i + 3] = 255;
  std::string dir = ore_path("judging/bases/triggers_cutscenes_qte");
  std::error_code ec;
  std::filesystem::create_directories(dir, ec);
  stbi_flip_vertically_on_write(1);
  stbi_write_png((dir + "/" + name).c_str(), 276, 191, 4, px.data(), 276 * 4);
  return n / (276.0f * 191.0f);
}

void trig_checks(const json& mover, const json& cam) {
  Json lib = Lib::read(Lib::PROMPTS, Json::object()), was = lib;
  const char* KEY = "trigger check";
  json recs = {{KEY, demo(KEY, mover, cam)}};
  recs["trigger saves"] = demo("trigger saves", mover, cam), recs["trigger saves"]["saves"] = json::object();
  recs["trigger two"] = demo("trigger two", mover, cam), recs["trigger two"]["triggers"] = json::array();
  recs["trigger jump"] = demo("trigger jump", mover, cam);
  recs["trigger jump"]["triggers"] = json::array({{{"when", {{"timer", 0.1}}}, {"do", {{{"level", "trigger two"}}}}}});
  recs["trigger fight"] = demo("trigger fight", mover, cam), recs["trigger fight"]["combat"] = json::object();
  recs["trigger fight"]["triggers"] = json::array({{{"when", {{"timer", 0.1}}}, {"do", {{{"spawn", "zombie"}, {"at", {0, 0.1, -10}}}, {{"wait", 0.2}}, {{"win", true}}}}}});
  for (auto& [k, r] : recs.items()) lib["game"][k] = Json::parse(r.dump());
  Lib::write(Lib::PROMPTS, lib);
  std::error_code ec;
  std::filesystem::remove(user_file("levels.json"), ec), std::filesystem::remove(user_file("achievements.json"), ec);
  GodotRng rng(7);
  std::vector<std::pair<std::string, std::string>> said;
  static uint8_t keys[SDL_SCANCODE_COUNT];
  auto open = [&](Game& g, const std::string& key, bool ai) {
    quiet(g, rng);
    g.happened = [&](const std::string& e, const std::string& w) { said.push_back({e, w}); };
    g.ready();
    g.ai = ai, g.keys = keys;
    if (ai) Ach::on(g);
    g.load_record(Game::prepare(recs[key]));
    for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, 1.0f / 60);
    if (!ai) g.menu_choose(0), step(g, 1.0f / 60);
  };
  auto heard = [&](const std::string& e, const std::string& w) { return std::find(said.begin(), said.end(), std::pair{e, w}) != said.end(); };
  auto at = [&](Game& g, glm::vec3 p) { g.player.position = p, g.player.velocity = glm::vec3(0); for (int f = 0; f < 2; f++) step(g, 1.0f / 60); };
  auto until = [&](Game& g, const std::function<bool()>& done, int most) { for (int f = 0; f < most && !done(); f++) step(g, 1.0f / 60); };
  auto F = [](const Game& g, const char* f) { return Trig::flag(g, f); };
  std::fill(std::begin(keys), std::end(keys), 0);

  { // off: a record without "triggers" runs as before, and nothing listens to its events
    Game z;
    json r = recs[KEY];
    r.erase("triggers");
    quiet(z, rng), z.ready(), z.load_record(Game::prepare(r));
    check(!z.trig && !Trig::locked(z) && Trig::plan(z).empty(), "triggers: off without \"triggers\" in the record (no state)");
    z.free_all();
  }
  { // the human: a zone sets a flag, plays a sound, moves the door and starts the locked scene; its fade, camera, bars,
    // timed prompt (pressed in time), branch, counters, chained rules, a heard event, a timer after a flag, a look
    Game h;
    open(h, KEY, false);
    TrigState& s = *h.trig;
    float lamp_hidden = !h.level.items[s.things["lamp"].item].visible;
    glm::vec3 solid0 = h.level.solids[s.things["gate"].solid].centre;
    at(h, {0, 0.1f, -4});
    bool fired = F(h, "in_hall") && heard("trigger", "hall") && heard("scene", "ambush") && Trig::locked(h);
    keys[SDL_SCANCODE_W] = 1;
    glm::vec3 still = h.player.position;
    until(h, [&] { return s.fade >= 1; }, 30);
    float black = shot(h, "fade.png");
    keys[SDL_SCANCODE_W] = 0;
    auto flat = [](glm::vec3 a, glm::vec3 b) { return glm::length(glm::vec2(a.x - b.x, a.z - b.z)); };
    bool held = flat(h.player.position, still) < 0.05f;
    until(h, [&] { return s.cam.is_object() && s.cam["t"].get<float>() > 0.6f; }, 120);
    glm::mat4 c = camera(h);
    float bars = shot(h, "cutscene.png");
    glm::vec3 gate = glm::vec3(h.level.items[s.things["gate"].item].at[3]), solid = h.level.solids[s.things["gate"].solid].centre;
    check(fired && held && black > 0.9f, fmt("triggers: walking into the zone sets the flag, starts the locked scene (W does nothing: %.3f m), the fade goes black (%.0f%%)",
                                              flat(h.player.position, still), black * 100));
    check(fabsf(gate.y - 3) < 0.01f && fabsf(solid.y - solid0.y - 3) < 0.01f, fmt("triggers: the door moved 3 m up over 0.5 s, its solid box with it (%.2f, %.2f)", gate.y, solid.y - solid0.y));
    check(glm::distance(glm::vec3(c[3]), {3.5f, 2.75f, -0.5f}) < 0.7f && bars > 0.18f && h.hud == "LOOK OUT!" && h.plan().find("watch the scene 'ambush'") != std::string::npos,
          fmt("triggers: the scripted camera moves between its points (at %.1f, %.1f, %.1f), black bars (%.0f%% black), the scene's line, the plan says so", c[3][0], c[3][1], c[3][2], bars * 100));
    Watch w;
    std::string take = w.frame(h, 400, false, false);
    check(take.empty() && w.idle == 0, "triggers: no idle takeover while a cutscene runs");
    json mid = h.save(); // a live rebuild in the middle of the scene
    until(h, [&] { return s.qte.is_object(); }, 120);
    std::string plan = h.plan();
    shot(h, "qte.png");
    keys[SDL_SCANCODE_E] = 1, step(h, 1.0f / 60), keys[SDL_SCANCODE_E] = 0;
    step(h, 1.0f / 60);
    check(plan.find("press E for the timed prompt 'PRESS E'") != std::string::npos && h.hud.empty() && F(h, "dodged") && !F(h, "hit") && s.counters["score"] == 5 && heard("qte", "pass") && F(h, "heard_pass"),
          "triggers: the timed prompt shows PRESS E with its time bar; E in time takes the pass branch (flag, +5), the event rule hears it: " + plan + fmt(" [hud '%s' %d %d %s %d %d]", h.hud.c_str(), F(h, "dodged"), F(h, "hit"), s.counters.dump().c_str(), heard("qte", "pass"), F(h, "heard_pass")));
    h.yaw = atan2f(6.0f, -1.0f), h.pitch = atan2f(1.6f - 0.1f - Game::EYE, sqrtf(37.0f)); // at the spot (-6, 1.6, -3)
    until(h, [&] { return F(h, "all_done"); }, 60);
    check(lamp_hidden && h.level.items[s.things["lamp"].item].visible && s.counters["score"] == 6 && F(h, "all_done"), "triggers: looking at the spot shows the hidden lamp (+1); counter 6 and the flag together set off the chained rule");
    until(h, [&] { return !Trig::locked(h); }, 120);
    until(h, [&] { return F(h, "late"); }, 120);
    check(!Trig::locked(h) && s.cam.is_null() && heard("scene_end", "ambush") && F(h, "late"), "triggers: the scene ends (the game's camera back, unlocked); the rule 2 s after the flag fired");
    at(h, {8, 0.1f, 0}), at(h, {6, 0.1f, 0}), at(h, {8, 0.1f, 0}), at(h, {8.2f, 0.1f, 0});
    check(s.counters["trapped"] == 2, fmt("triggers: a once-false rule fires each time its zone is entered again (%g)", s.counters["trapped"].get<double>()));
    Game r;
    open(r, KEY, false);
    r.load(mid);
    check(Trig::locked(r) && r.trig->cam.is_object() && F(r, "in_hall") && r.trig->runs[0]["scene"] == "ambush" && glm::vec3(r.level.items[r.trig->things["gate"].item].at[3]).y > 0.5f,
          "triggers: a live rebuild keeps the scene where it was (camera, flag, the door half-way)");
    r.free_all(), h.free_all();
  }
  { // too slow: the fail branch (a scene by name); Enter skips the scene up to its prompt
    Game f;
    open(f, KEY, false);
    at(f, {0, 0.1f, -4});
    f.rec["cutscene_skip"] = false;
    f.accept = true, step(f, 1.0f / 60);
    check(!f.trig->qte.is_object() && Trig::locked(f), "cutscenes: disabling skip keeps the scene running when accept is pressed");
    f.rec["cutscene_skip"] = true;
    f.accept = true, step(f, 1.0f / 60);
    bool skipped = f.trig->qte.is_object() && f.trig->fade == 0 && f.trig->cam.is_null();
    until(f, [&] { return !f.trig->qte.is_object(); }, 200);
    until(f, [&] { return F(f, "hit"); }, 30);
    check(skipped && F(f, "hit") && !F(f, "dodged") && heard("qte", "fail") && heard("scene", "hurt"), "triggers: Enter skips the scene to its timed prompt; no key in time takes the fail branch (the scene 'hurt')");
    f.free_all();
  }
  { // the auto-player: walks into the zone, watches, presses in time, looks at the spot, then the goal; earns the achievement
    Game b;
    open(b, KEY, true);
    std::set<std::string> plans;
    for (int f = 0; f < 60 * 60 && b.wins < 1; f++) {
      step(b, 1.0f / 60);
      if (b.state == "play")
        for (const char* p : {"walk into the trigger 'hall'", "watch the scene 'ambush'", "press E for the timed prompt", "look at what the trigger 'painting'"})
          if (b.plan().find(p) != std::string::npos) plans.insert(p);
    }
    check(b.wins >= 1 && F(b, "dodged") && F(b, "all_done") && plans.size() == 4 && b.ach->earned.contains("quick_hands") && b.ach->earned["quick_hands"]["by"] == "bot",
          fmt("triggers: the auto-player sets off the zone, watches, presses in time, looks at the spot, reaches the goal; its plan said each (%zu of 4); earns /ev/qte/pass", plans.size()) + [&] { std::string t; for (auto& p : plans) t += " | " + p; return t; }());
    b.free_all();
  }
  { // with "saves": the flags are Progress's; a death rolls the rules and the door back to the continue point
    Game p;
    open(p, "trigger saves", false);
    at(p, {0, 0.1f, -4});
    bool one = Progress::flag(p, "in_hall") && Trig::flag(p, "in_hall") && p.flag("in_hall");
    Progress::died(p, "a test");
    step(p, 1.0f / 60);
    check(one && !p.trig->fired.count("hall") && !Trig::locked(p) && glm::vec3(p.level.items[p.trig->things["gate"].item].at[3]).y < 0.01f && Progress::flag(p, "in_hall"),
          "triggers: with \"saves\" a rule's flag is Progress's (one store); a death rolls rules, the scene and the door back (the flag kept)");
    p.free_all();
  }
  { // a level change and a creature spawned (with "combat"), then a win
    Game j;
    open(j, "trigger jump", false);
    until(j, [&] { return j.rec.value("prompt", "") == "trigger two" && j.state == "play"; }, 400);
    bool jumped = j.rec.value("prompt", "") == "trigger two" && j.state == "play";
    j.free_all();
    Game k;
    open(k, "trigger fight", false);
    until(k, [&] { return k.state == "win"; }, 60);
    check(jumped && k.arena && k.arena->mobs.live.size() == 1 && k.state == "win" && k.wins == 1, "triggers: a rule changes the level (straight into play); another spawns a creature, then wins the level");
    k.free_all();
  }
  Lib::write(Lib::PROMPTS, was);
  std::filesystem::remove(user_file("levels.json"), ec), std::filesystem::remove(user_file("achievements.json"), ec);
}

// The endless world: a rule hears the found gate (event win) and a timer; run from sim.cpp with the walking sim template.
void trig_world_check(json rec) {
  rec["world"]["gate_every"] = 3, rec["prompt"] = "trigger world";
  rec["triggers"] = json::array({{{"when", {{"event", "win"}}}, {"do", {{{"set", "gate"}}, {{"say", "A GATE"}}}}}, {{"when", {{"timer", 1}}}, {"do", {{{"set", "second"}}}}}});
  Game g;
  GodotRng rng(9);
  quiet(g, rng);
  g.ready();
  g.ai = true;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 60 * 240 && !Trig::flag(g, "gate"); f++) step(g, 1.0f / 60);
  check(g.wins >= 1 && Trig::flag(g, "gate") && Trig::flag(g, "second"), fmt("triggers: in the endless world a rule hears the found gate and a timer runs (%d gates)", g.wins));
  g.free_all();
}
