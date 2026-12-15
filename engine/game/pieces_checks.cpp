// --sim checks for base placed_levels_keys_switches (pieces.h): time injected; the demo records go into the scratch
// library (level A's exit leads to level B by "next").
#include "pieces.h"
#include "achievements.h"
#include "combat.h"
#include "game.h"
#include "gl.h"
#include "library.h"
#include "log.h"
#include "progress.h"
#include "guns.h"
#include "pack.h"
#include "physics.h"
#include <SDL3/SDL_scancode.h>
#include <algorithm>
#include <cstring>
#include "traverse.h"
#include <filesystem>
#include <stb_image_write.h>
using nlohmann::json;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
void tv_frame(Game& g, const Target& target, std::vector<uint8_t>& px); // sim_box.cpp
void sim_achievements(Game& g, json& earned, const double& t);
std::vector<std::pair<bool, std::string>> expect_lines(json rec, float seconds); // expect.cpp
double goal_time(json rec, bool human, uint64_t seed, float limit, bool* paced); // expect.cpp

static json jv(glm::vec3 v) { return {v.x, v.y, v.z}; }
static json box(glm::vec3 p, glm::vec3 s, const char* c = "#6e6670") { return {{"p", jv(p)}, {"s", jv(s)}, {"c", c}}; }
static json piece(const char* kind, glm::vec3 p, json more = json::object()) {
  more["kind"] = kind, more["p"] = jv(p);
  return more;
}
// Level A: a red key and its locked door, a lever and the door it drives, spikes in the way, a lift up to the exit on
// a ledge; the exit leads on to level B.
static json level_a(const json& mover, const json& cam) {
  json items = {box({0, -0.25f, -14}, {16, 0.5f, 36}, "#5b5560"), box({-4.5f, 1.5f, -14}, {0.5f, 3, 36}), box({4.5f, 1.5f, -14}, {0.5f, 3, 36}),
                box({-2.5f, 1.5f, -6}, {3.5f, 3, 0.5f}), box({2.5f, 1.5f, -6}, {3.5f, 3, 0.5f}), box({-2.5f, 1.5f, -14}, {3.5f, 3, 0.5f}),
                box({2.5f, 1.5f, -14}, {3.5f, 3, 0.5f}), box({0, 1.5f, -26}, {8, 3, 8}, "#6a6258"),
                piece("key", {3, 0.2f, -2}, {{"key", "red"}, {"id", "red_key"}}), piece("locked_door", {0, 0, -6}, {{"key", "red"}, {"id", "red_door"}}),
                piece("switch", {-3.4f, 0, -10}, {{"yaw", 90}, {"sets", "gate"}, {"id", "gate_lever"}}), piece("door", {0, 0, -14}, {{"flag", "gate"}, {"id", "gate_door"}}),
                piece("hazard", {0, 0, -10}, {{"id", "spikes"}}), piece("lift", {0, -1.45f, -20.8f}, {{"to", {0, 2.95f, 0}}, {"id", "lift"}}),
                piece("exit", {0, 3, -27}, {{"next", "pieces check two"}, {"id", "exit"}})};
  json ach = json::array({{{"id", "unlocker"}, {"name", "Unlocker"}, {"at", "/ev/unlock"}, {"n", 1}, {"plan", "open a locked door with its key"}}});
  return {{"prompt", "pieces check"}, {"title", "PIECES CHECK"}, {"genre", "Walking sim"}, {"items", items}, {"start", {0, 0.1, 0}}, {"achievements", ach}, {"mover", mover}, {"cam", cam}};
}
static json small(const std::string& key, json items, const json& mover, const json& cam) { // a 20 m floor round the start
  json all = json::array({box({0, -0.25f, -6}, {20, 0.5f, 28}, "#556655")});
  for (auto& i : items) all.push_back(i);
  return {{"prompt", key}, {"title", to_upper(key)}, {"genre", "Walking sim"}, {"items", all}, {"start", {0, 0.1, 0}}, {"mover", mover}, {"cam", cam}};
}

void exit_checks(const json& mover, const json& cam) {
  json rec = small("exit check", json::array({piece("exit", {0, 0, -6}, {{"id", "opening"}})}), mover, cam);
  const json prepared = Pieces::fill(rec);
  check(prepared["goal"] == json({0, 0, -6}) && !prepared["items"][1].contains("glb") &&
        !prepared["items"][1].contains("s"), "exit: a bare exit has a goal and no gate or box geometry");

  GodotRng rng(7);
  Game g;
  quiet(g, rng), g.ready();
  g.ai = false;
  g.load_record(Game::prepare(rec));
  for (int i = 0; i < 240 && g.state == "loading"; ++i) step(g, 1.0f / 60);
  g.menu_choose(0);
  g.player.position = {0, 0.1f, -6};
  for (int i = 0; i < 3; ++i) step(g, 1.0f / 60);
  check(g.level.solids.size() == 1 && g.level.items.empty() && g.state == "win" && g.wins == 1,
        "exit: walking through the invisible opening clears the level exactly once");
  rec["items"][1]["glb"] = "res://assets/level/goal_arch/goal_arch.glb";
  check(Pieces::fill(rec)["items"][1]["glb"] == rec["items"][1]["glb"],
        "exit: the record can choose its own visible model");
  g.free_all();

  const Json library = Lib::read(Lib::PROMPTS, Json::object());
  json world = json::parse(library.at("game").at("endless walking simulator through meadows, forests and ruins").at("world").dump());
  world["gate_every"] = 1;
  WorldGen gen;
  gen.setup(world, {0, 0, 0});
  const glm::vec3 goal = gen.next_gate({0, 0, 0});
  const auto has_model = [&](const WorldGen& w, const char* glb) {
    const auto& chunk = w.chunks.at(w.chunk_of(goal));
    return std::any_of(chunk.items.begin(), chunk.items.end(), [&](const Placed& item) { return item.glb == glb; });
  };
  constexpr const char* arch = "res://assets/level/stone_arch_gate/stone_arch_gate.glb";
  check(goal.x < INF && !has_model(gen, arch), "exit: a generated goal has no automatic arch");
  gen.free_all();
  world["gate"] = arch;
  WorldGen authored;
  authored.setup(world, {0, 0, 0});
  check(has_model(authored, arch), "exit: a generated goal can use a model authored in the record");
  authored.free_all();
}

void door_checks(const json& mover, const json& cam) {
  json rec = small("interactable doors", json::array(), mover, cam);
  rec["door_interactions"] = {
    {"manual", {{"p", {0, 0, -3}}, {"activation", "use"}, {"time", 0.2}}},
    {"drag", {{"p", {4, 0, -3}}, {"activation", "drag"}, {"time", 0.2}, {"drag_rate", 0.01}}},
    {"locked", {{"p", {-4, 0, -3}}, {"activation", "flags"}, {"requires", {"a", "b"}}, {"time", 0.2}}},
    {"sensor", {{"p", {0, 0, -9}}, {"activation", "proximity"}, {"close_delay", 0.35}, {"time", 0.2}}},
  };
  GodotRng rng(3);
  Game g;
  quiet(g, rng);
  g.ready();
  g.ai = false;
  uint8_t keys[512] = {};
  g.keys = keys;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 200 && g.state == "loading"; ++f) step(g, 1.0f / 60);
  g.menu_choose(0);
  if (!g.pieces || g.pieces->list.size() != 4) {
    check(false, "doors: named interactions create four door pieces");
    g.free_all();
    return;
  }
  auto door = [&](const char* name) -> Pieces::Piece& {
    return *std::find_if(g.pieces->list.begin(), g.pieces->list.end(), [&](const Pieces::Piece& pc) { return pc.id == name; });
  };
  auto blocked = [&](const char* name) {
    return g.level.solids[door(name).solid].centre.y > -900;
  };
  auto hold = [&](glm::vec3 at, bool grab, float dt) {
    g.player.position = at;
    keys[SDL_SCANCODE_E] = grab;
    Pieces::tick(g, dt);
  };
  std::vector<std::string> events;
  g.happened = [&](const std::string& event, const std::string& id) { events.push_back(event + ":" + id); };

  hold({0, 0.1f, -2}, false, 0.2f);
  const bool never_auto = blocked("manual");
  hold({0, 0.1f, -2}, true, 0.2f);
  hold({0, 0.1f, -2}, true, 0.2f);
  const bool opened = !blocked("manual");
  hold({0, 0.1f, -3}, false, 0.2f);
  hold({0, 0.1f, -3}, true, 0.2f);
  const bool held_open = !blocked("manual");
  hold({0, 0.1f, -1}, false, 0.2f);
  check(never_auto && opened && held_open && blocked("manual") &&
            std::count(events.begin(), events.end(), "door_open:manual") == 1 &&
            std::count(events.begin(), events.end(), "door_close:manual") == 1,
        "doors: a held input opens once and a close request waits for the occupied doorway to clear");

  hold({4, 0.1f, -2}, true, 0.2f);
  const float yaw = g.yaw;
  g.look({43, 0});
  hold({4, 0.1f, -2}, true, 0.2f);
  const bool partway = fabsf(door("drag").s - 0.43f) < 0.02f && blocked("drag") && g.yaw == yaw;
  g.look({56, 0});
  hold({4, 0.1f, -2}, true, 0.2f);
  hold({4, 0.1f, -2}, false, 0.2f);
  check(partway && !blocked("drag") && door("drag").s > 0.9f, "doors: dragging consumes mouse motion and can stop partway");

  g.set_flag("a");
  hold({0, 0.1f, 0}, false, 0.2f);
  const bool needs_both = blocked("locked");
  g.set_flag("b");
  hold({0, 0.1f, -8}, false, 0.2f);
  const bool both = !blocked("locked") && !blocked("sensor");
  hold({0, 0.1f, -6}, false, 0.15f);
  const bool delay = !blocked("sensor");
  hold({0, 0.1f, -6}, false, 0.3f);
  check(needs_both && both && delay && blocked("sensor"), "doors: both flags are required and a proximity door waits before closing");
  g.free_all();
}

void pieces_checks(const json& mover, const json& cam) {
  exit_checks(mover, cam);
  Json lib = Lib::read(Lib::PROMPTS, Json::object()), was = lib;
  std::error_code ec;
  { // off: no record in the library has a piece, so fill changes none of them and nothing is on
    int same = 0, all = 0;
    for (auto& [k, r] : lib["game"].items()) {
      json j = json::parse(r.dump());
      all++, same += Pieces::fill(j) == j;
    }
    Game z;
    GodotRng rng(3);
    quiet(z, rng), z.ready(), z.load_record(Game::prepare(small("pieces off", json::array(), mover, cam)));
    check(same == all && all > 0 && !z.pieces, fmt("pieces: off without an item \"kind\" (fill leaves all %d library games as they are, nothing on)", all));
    z.free_all();
  }
  if (lib["game"].contains("ratchet and clank")) { // a record's "level_file": the saved level record fills start, goal and items
    json r = json::parse(lib["game"]["ratchet and clank"].dump());
    Game v;
    GodotRng rng(1);
    quiet(v, rng), v.ready(), v.ai = true, v.load_record(Game::prepare(r));
    size_t n = v.rec.value("items", json::array()).size();
    std::string plan;
    for (int f = 0; f < 60 * 10 && plan.empty(); f++) // the crossing itself is its record's "expect" run below
      if (step(v, 1.0f / 60), v.state == "play") plan = v.plan();
    check(!r.contains("items") && n > 150 && v.pieces && v.trav && !plan.empty() && v.pack && v.pack->spec.value("hud", false),
          fmt("pieces: \"ratchet and clank\" loads its open-air island from its level_file (%zu items, traverse on, the bag on the HUD); the auto-player shows its plan (\"%s\")", n, plan.c_str()));
    v.free_all();
  }
  // every library game with an "expect" block (expect.cpp): played by the auto-player, each entry one check (the island's
  // spoils, vendor, goal and falls were here as code until 30 Nov 2026; they are its record's "expect" now)
  for (auto& [k, r] : lib["game"].items())
    if (r.contains("expect"))
      for (auto& [ok, line] : expect_lines(json::parse(r.dump()), 0)) check(ok, "expect: " + line);
  if (lib["game"].contains("ratchet and clank")) { // human pace (pace.h) on the island: reaches the goal, slower, the same each time
    json r = json::parse(lib["game"]["ratchet and clank"].dump());
    bool fast_paced = true, human_paced = false;
    double fast = goal_time(r, false, 1, 600, &fast_paced), human = goal_time(r, true, 1, 1200, &human_paced), again = goal_time(r, true, 1, 1200, nullptr);
    check(!fast_paced && human_paced && fast > 0 && human > fast + 20 && again == human,
          fmt("pace: \"ratchet and clank\" fast pace (no Pace) reaches the goal at %.1f s, human pace at %.1f s, the same seed again at %.1f s", fast, human, again));
  }
  json a = level_a(mover, cam), b = small("pieces check two", json::array({piece("exit", {0, 0, -8})}), mover, cam);
  lib["game"]["pieces check"] = Json::parse(a.dump()), lib["game"]["pieces check two"] = Json::parse(b.dump());
  Lib::write(Lib::PROMPTS, lib);
  std::filesystem::remove(user_file("levels.json"), ec), std::filesystem::remove(user_file("achievements.json"), ec);
  GodotRng rng(7);
  std::vector<std::pair<std::string, std::string>> said;
  auto heard = [&](const std::string& e) { return std::any_of(said.begin(), said.end(), [&](auto& p) { return p.first == e; }); };
  static uint8_t keys[512];
  auto open = [&](Game& g, const json& rec, bool ai) {
    quiet(g, rng);
    said.clear();
    g.happened = [&](const std::string& e, const std::string& w) { said.push_back({e, w}); };
    g.ready(), g.ai = ai;
    if (ai) Ach::on(g);
    g.load_record(Game::prepare(rec));
    for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, 1.0f / 60);
    if (!ai) g.menu_choose(0), step(g, 1.0f / 60);
    memset(keys, 0, sizeof keys), g.keys = keys, g.yaw = 0, g.pitch = 0; // yaw 0: W walks to -z
  };
  auto at = [&](Game& g, glm::vec3 p) { g.player.position = p, g.player.velocity = glm::vec3(0); for (int f = 0; f < 3; f++) step(g, 1.0f / 60); };
  auto hold = [&](Game& g, int key, float secs) { keys[key] = 1; for (int f = 0; f < secs * 60; f++) step(g, 1.0f / 60); keys[key] = 0; };
  auto find = [](Game& g, const std::string& id) -> Pieces::Piece& { for (auto& p : g.pieces->list) if (p.id == id) return p; return g.pieces->list[0]; };
  auto shut = [&](Game& g, const std::string& id) { const Pieces::Piece& p = find(g, id); return g.level.solids[p.solid].centre.y > -100; };

  { // the auto-player: fetches the key, opens the locked door, pulls the lever, goes round the spikes, rides the lift, takes the exit to level B
    Game g;
    open(g, a, true);
    bool key_plan = false, lever_plan = false, lift_plan = false, b_loaded = false;
    for (int f = 0; f < 60 * 120 && !b_loaded; f++) {
      step(g, 1.0f / 60);
      std::string p = g.state == "play" ? g.plan() : "";
      key_plan |= p.find("fetch the red key") != std::string::npos, lever_plan |= p.find("pull the lever 'gate'") != std::string::npos;
      lift_plan |= p.find("ride the lift") != std::string::npos;
      b_loaded = g.rec.value("prompt", "") == "pieces check two";
    }
    check(g.wins >= 1 && b_loaded && key_plan && lever_plan && lift_plan && !heard("hazard"),
          fmt("pieces: the auto-player fetches the red key, opens its door, pulls the lever, goes round the spikes, rides the lift up and takes the exit to the next level (its plan says each: %d %d %d; %d wins, level B %s)",
              key_plan, lever_plan, lift_plan, g.wins, b_loaded ? "loaded" : "not loaded"));
    check(g.ach && g.ach->earned.contains("unlocker") && g.ach->earned["unlocker"]["by"] == "bot", "pieces: the auto-player earns the locked-door achievement (/ev/unlock)");
    g.free_all();
  }
  { // the keyword builder's "level_kit": a whole starter level (an endless world record becomes it), played through by the auto-player
    json r = {{"prompt", "pieces kit"}, {"genre", "Walking sim"}, {"level_kit", "starter"}, {"world", {{"seed", 1}}}, {"mover", mover}, {"cam", cam}};
    Game k;
    open(k, r, true);
    for (int f = 0; f < 60 * 90 && k.wins < 1; f++) step(k, 1.0f / 60);
    check(k.wins >= 1 && !k.has_gen && k.pieces && k.pieces->list.size() == 6 && Pieces::flag(k, "open:red_door") && Pieces::flag(k, "gate"),
          fmt("pieces: \"level_kit\": \"starter\" is a fixed level of key, locked door, lever, door, spikes and exit, and the auto-player plays it through (%d wins)", k.wins));
    k.free_all();
  }
  { // a locked door holds you back without its key and says so; with the key it opens; the picture
    Game h;
    open(h, a, false);
    at(h, {0, 0.1f, -3});
    hold(h, SDL_SCANCODE_W, 1.5f);
    bool held = h.player.position.z > -5.6f && h.hud.find("LOCKED") != std::string::npos && shut(h, "red_door");
    at(h, {3, 0.1f, -2}); // the key
    bool got = Pieces::flag(h, "key:red") && !h.level.items[find(h, "red_key").item].visible;
    at(h, {0, 0.1f, -4});
    hold(h, SDL_SCANCODE_W, 1.0f);
    check(held && got && heard("unlock") && h.player.position.z < -7, fmt("pieces: the locked door stops you and says LOCKED without the red key; picked up, the key opens it (z %.1f; %d %d %d)", h.player.position.z, held, got, heard("unlock")));
    // the lever and a named flag (the triggers base's way in): either drives the gate door
    Pieces::set_flag(h, "gate"), step(h, 1.0f / 60);
    bool by_flag = !shut(h, "gate_door");
    Pieces::set_flag(h, "gate", false), step(h, 1.0f / 60);
    bool off = shut(h, "gate_door");
    at(h, {-2.6f, 0.1f, -10});
    for (int f = 0; f < 40; f++) step(h, 1.0f / 60);
    check(by_flag && off && Pieces::flag(h, "gate") && !shut(h, "gate_door") && find(h, "gate_lever").s > 0.9f,
          "pieces: a named flag set and cleared by another base opens and shuts the gate door; walking into the lever sets it (the handle turns)");
    at(h, {2.2f, 0.1f, -6.8f}), h.yaw = 0.12f, h.pitch = -0.22f; // the spikes, the lever, the open gate door
    static Target t = target_create(276, 191);
    std::vector<uint8_t> px(276 * 191 * 4);
    tv_frame(h, t, px);
    for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
    std::string dir = ore_path("judging/bases/placed_levels_keys_switches");
    std::filesystem::create_directories(dir, ec);
    stbi_flip_vertically_on_write(1);
    stbi_write_png((dir + "/level_a.png").c_str(), 276, 191, 4, px.data(), 276 * 4);
    at(h, {0, 0.1f, -10}); // spikes with no health and no saves: back to the start
    check(heard("hazard") && glm::distance(h.player.position, glm::vec3(0, 0.1f, 0)) < 0.2f, "pieces: the spikes send you back to the level's start (no health, no saves)");
    h.free_all();
  }
  { // with "saves": the lever's flag is Progress's and survives a death; the spikes are that death
    json r = a;
    r["saves"] = json::object(), r["prompt"] = "pieces saves";
    Game s;
    open(s, r, false);
    at(s, {-2.6f, 0.1f, -10});
    bool on = Progress::flag(s, "gate");
    at(s, {0, 0.1f, -10});
    check(on && heard("respawn") && Progress::flag(s, "gate") && !shut(s, "gate_door"), "pieces: with \"saves\" the lever's flag is kept in Progress's store: the spikes are a death and the gate stays open after the respawn");
    s.free_all();
  }
  { // with "combat": spikes with damage take health; a creature piece is the combat base's placed creature
    json r = small("pieces combat", json::array({piece("hazard", {0, 0, -3}, {{"damage", 3}}), piece("creature", {6, 0.1f, -14}, {{"creature", "zombie"}})}), mover, cam);
    Game c;
    open(c, r, false);
    int hp = c.arena ? c.arena->life.hp : -1;
    at(c, {0, 0.1f, -3});
    check(c.arena && c.arena->life.hp == hp - 3 && c.arena->mobs.live.size() == 1 && !c.level.items[c.pieces->list[1].item].visible && c.rec["combat"]["place"].size() == 1,
          fmt("pieces: spikes with damage 3 take 3 health in a combat game (%d -> %d); a creature piece is placed as the combat base's zombie", hp, c.arena ? c.arena->life.hp : -1));
    c.free_all();
  }
  { // a crate pushed onto a plate opens the door it drives; off the plate it shuts (hold)
    json r = small("pieces push", json::array({piece("pushable", {0, 0, -3}, {{"id", "crate"}}), piece("plate", {0, 0, -6}, {{"sets", "p1"}}),
                                              piece("door", {5, 0, -6}, {{"flag", "p1"}, {"id", "pd"}})}), mover, cam);
    Game p;
    open(p, r, false);
    at(p, {0, 0.1f, -2.2f});
    hold(p, SDL_SCANCODE_W, 2.0f);
    float z = find(p, "crate").at.z;
    bool opened = Pieces::flag(p, "p1") && !shut(p, "pd");
    hold(p, SDL_SCANCODE_W, 1.5f);
    check(opened && z < -5.5f && !Pieces::flag(p, "p1") && shut(p, "pd"), fmt("pieces: walked into, the crate slides (to z %.2f) onto the plate and the door opens; pushed on past it, the door shuts again", z));
    p.free_all();
    r["items"].push_back(box({-3, 1.5f, -9}, {14, 3, 0.5f})), r["items"].push_back(box({8, 1.5f, -9}, {4, 3, 0.5f})); // a wall with the door in its gap
    r["items"].push_back(piece("exit", {5, 0, -12})), r["prompt"] = "pieces push bot"; // the exit behind that door
    r["items"][3]["p"] = jv({5, 0, -9});
    Game q;
    open(q, r, true);
    bool planned = false;
    for (int f = 0; f < 60 * 60 && q.wins < 1; f++) step(q, 1.0f / 60), planned |= q.state == "play" && q.plan().find("push the crate onto the plate") != std::string::npos;
    check(q.wins >= 1 && planned, fmt("pieces: the auto-player pushes the crate onto the plate (its plan says so), then goes through the door to the exit (%d wins)", q.wins));
    q.free_all();
  }
  { // a moving platform carries you; a one-way gate lets you through one way only
    json r = small("pieces move", json::array({piece("platform", {-6, -1.45f, -4}, {{"to", {6, 0, 0}}, {"id", "plat"}}), piece("one_way", {4, 0, -4}, {{"id", "gate"}})}), mover, cam);
    Game m;
    open(m, r, false);
    at(m, {-6, 0.1f, -4});
    for (int f = 0; f < 60 * 3; f++) step(m, 1.0f / 60);
    float x = m.player.position.x, px_ = find(m, "plat").at.x;
    check(x > -5 && fabsf(x - px_) < 0.3f, fmt("pieces: the platform carries you along (x -6 -> %.2f, the platform at %.2f)", x, px_));
    at(m, {4, 0.1f, -2});
    hold(m, SDL_SCANCODE_W, 1.5f);
    float through = m.player.position.z;
    hold(m, SDL_SCANCODE_S, 1.5f);
    check(through < -5 && m.player.position.z < -4.3f, fmt("pieces: the one-way gate lets you through along its facing (z %.1f) but not back (z %.1f)", through, m.player.position.z));
    m.free_all();
  }
  Lib::write(Lib::PROMPTS, was);
  std::filesystem::remove(user_file("levels.json"), ec), std::filesystem::remove(user_file("achievements.json"), ec);
}
