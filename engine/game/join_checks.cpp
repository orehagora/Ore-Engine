// --sim checks for where two bases meet (wave B merge): a vehicle hits physics bodies, the pack is a continue point's
// part, a pack key item opens a level piece's locked door, riding uses the chase camera over the orbit camera, and a
// goal-less fixed level runs the plain auto-player. Time injected, no real waiting.
#include "game.h"
#include "gdmath.h"
#include "orbit.h"
#include "pack.h"
#include "physics.h"
#include "pieces.h"
#include "progress.h"
#include "vehicle.h"
#include "achievements.h"
#include "clock.h"
#include "combat.h"
#include "guns.h"
#include "ui_kit.h"
#include "talk.h"
#include "triggers.h"
#include "charbuild.h"
#include "platformer.h"
#include "side.h"
#include "top_down.h"
#include "waves.h"
#include "paths.h"
#include "sandbox.h"
#include "library.h"
#include <SDL3/SDL_keyboard.h>
#include <algorithm>
#include <SDL3/SDL_scancode.h>
#include <cstring>
using nlohmann::json;
using namespace gd;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
json record(const std::string& prompt); // sim.cpp
void step(Game& g, float dt);
glm::mat4 camera(const Game& g);

static const float DT = 1.0f / 60;
static json floor_level(const std::string& key) { // a 60 m floor, the walking sim's numbers
  return {{"prompt", key}, {"title", "JOIN CHECK"}, {"genre", "Walking sim"}, {"fp", true}, {"start", {0, 0.1, 0}},
          {"mover", {{"speed", 4}, {"accel", 30}, {"gravity", 22}, {"jump", 1}}}, {"cam", {{"offset", {0, 4, 6.5}}}},
          {"items", {{{"p", {0, -0.25, 0}}, {"s", {60, 0.5, 60}}, {"c", "#556655"}}}}};
}
static void open(Game& g, GodotRng& rng, const json& rec, bool ai) {
  quiet(g, rng);
  g.ready(), g.ai = ai;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, DT);
  if (!ai) g.menu_choose(0), step(g, DT);
  else
    for (int f = 0; f < 400 && g.state != "play"; f++) step(g, DT);
}

void join_checks() {
  GodotRng rng(21);
  static uint8_t keys[512];
  { // a vehicle driven into a ball moves it (Rides::tick -> Physics::strike); riding: the chase camera, not the orbit's
    json r = floor_level("join ride");
    r["vehicles"] = {{{"kind", "car"}, {"at", {0, -3}}, {"yaw", 0}}};
    r["physics"] = {{"bodies", {{{"id", "ball"}, {"kind", "ball"}, {"at", {0, 0.3, -12}}}}}};
    r["orbit"] = json::object();
    Game g;
    open(g, rng, r, false);
    memset(keys, 0, sizeof keys), g.keys = keys;
    bool ok = g.rides && g.phys && g.orbit && !g.rides->list.empty() && !g.phys->bodies.empty();
    float moved = 0, cam_gap = 0;
    bool chase = false;
    if (ok) {
      Ride& car = g.rides->list[0];
      g.phys->bodies[0].p = car.pos + forward_at(car.yaw) * 9.0f + glm::vec3(0, 0.3f, 0);
      glm::vec3 ball0 = g.phys->bodies[0].p;
      g.player.position = car.pos + glm::vec3(2, 0.2f, 0);
      for (int f = 0; f < 5; f++) step(g, DT);
      keys[SDL_SCANCODE_E] = 1, step(g, DT), keys[SDL_SCANCODE_E] = 0, step(g, DT);
      chase = g.rides->riding == 0 && camera(g) == g.rides->camera(g);
      keys[SDL_SCANCODE_W] = 1;
      for (int f = 0; f < 150; f++) step(g, DT);
      keys[SDL_SCANCODE_W] = 0;
      moved = glm::distance(g.phys->bodies[0].p, ball0);
      keys[SDL_SCANCODE_E] = 1, step(g, DT), keys[SDL_SCANCODE_E] = 0, step(g, DT);
      cam_gap = g.rides->riding < 0 && camera(g) == g.orbit->camera(g) ? 0.0f : 1.0f;
    }
    check(ok && chase && cam_gap == 0 && moved > 2, fmt("joins: a car driven into a ball knocks it %.1f m (Physics::strike); riding uses the chase camera, on foot the orbit camera", moved));
    g.free_all();
  }
  { // the pack is a continue point's part: a death puts the wallet and key items back as they were there
    json r = floor_level("join pack");
    r["pack"] = {{"money", 5}}, r["saves"] = json::object();
    Game g;
    open(g, rng, r, false);
    bool on = g.pack && g.prog;
    if (on) g.pack->money = 99, g.pack->keys.insert("red"), Progress::died(g, "a check"), step(g, DT);
    check(on && g.pack->money == 5 && g.pack->keys.empty(), fmt("joins: the pack is a continue point's part (money 99 -> %d after a death back at the start)", on ? (int)g.pack->money : -1));
    g.free_all();
  }
  { // a key item "red" in the pack opens a piece's locked door with "key": "red"
    json r = floor_level("join key");
    r["items"].push_back({{"kind", "locked_door"}, {"p", {0, 0, -4}}, {"key", "red"}, {"id", "door"}});
    r["pack"] = {{"items", {{"red", {{"called", "RED KEY"}, {"key", true}}}}}};
    Game g;
    open(g, rng, r, false);
    bool before = g.pieces && !Pieces::flag(g, "key:red");
    if (g.pack) g.pack->keys.insert("red");
    bool after = Pieces::flag(g, "key:red");
    g.player.position = {0, 0.1f, -2.6f}, g.player.velocity = glm::vec3(0);
    for (int f = 0; f < 120; f++) step(g, DT);
    check(before && after && Pieces::flag(g, "open:door"), "joins: a \"red\" key item in the pack opens a level piece's red locked door");
    g.free_all();
  }
  { // a fixed level with no goal and no world: the plain auto-player walks it (no null world spec read)
    Game g;
    open(g, rng, floor_level("join no goal"), true);
    for (int f = 0; f < 300; f++) step(g, DT);
    check(g.state == "play", "joins: a goal-less fixed level runs the auto-player 5 s (WorldGen::next_gate guards a null world)");
    g.free_all();
  }
}

// ---------- the third merge's joins: one list of listeners, guns through the orbit camera, damage numbers, a trigger
// that starts a boss fight and sets the weather, a boss's defeat flag opening a level door ----------
void join_checks_c() {
  GodotRng rng(22);
  { // ten records loaded in a row leave one listener of each kind (achievements, triggers), and an event counts once
    Game g;
    quiet(g, rng);
    g.ready();
    Ach::on(g);
    json r = floor_level("join ears");
    r["triggers"] = {{{"id", "t"}, {"when", {{"timer", 99}}}, {"do", {{{"set", "late"}}}}}};
    for (int i = 0; i < 10; i++) g.load_record(Game::prepare(r));
    size_t a = g.happened.count("achievements"), t = g.happened.count("triggers"), n = g.happened.list.size();
    g.ach->tally = json::object();
    g.happened("use", "coin");
    int counted = g.ach->tally["use"].value("coin", 0);
    check(a == 1 && t == 1 && n == 2 && counted == 1, fmt("listeners: ten load_records leave one achievements and one triggers listener (%zu, %zu of %zu); an event is counted %d time(s)", a, t, n, counted));
    g.free_all();
  }
  { // guns aim where the orbit camera's reticle points (aim_at), not where the body faces
    json r = floor_level("join guns orbit");
    r["combat"] = json::object(), r["guns"] = json::object(), r["orbit"] = json::object();
    Game g;
    open(g, rng, r, false);
    bool ok = g.guns && g.orbit;
    float off = 1;
    if (ok) {
      g.body_yaw = 2.0f, g.yaw = 0.3f, g.pitch = -0.1f;
      for (int f = 0; f < 3; f++) step(g, DT);
      glm::vec3 from, dir;
      gun_aim(g, from, dir, 80);
      AimHit a = aim_at(g, 80);
      off = glm::length(dir - glm::normalize(a.point - from));
    }
    check(ok && off < 1e-3f, fmt("guns + orbit: the shot leaves the eyes towards the orbit reticle's point (off by %.4f)", off));
    g.free_all();
  }
  { // damage numbers: a hit on a creature pops its damage when the record's "ui" asks for them, and not otherwise
    int with = -1, without = -1;
    for (bool on : {true, false}) {
      json r = floor_level("join numbers");
      r["combat"] = {{"place", {{{"kind", "zombie"}, {"at", {0, 0, -6}}}}}};
      if (on) r["ui"] = {{"damage_numbers", true}};
      Game g;
      open(g, rng, r, false);
      if (g.arena && !g.arena->mobs.live.empty()) {
        g.arena->mobs.hurt(g.arena->mobs.live[0], 3, g.player.position, false);
        (on ? with : without) = g.ui ? (int)std::count_if(g.ui->pops.begin(), g.ui->pops.end(), [](const UiState::Pop& p) { return p.text == "3" && p.world; }) : 0;
      }
      g.free_all();
    }
    check(with == 1 && without == 0, fmt("damage numbers: a hit of 3 pops \"3\" over the creature with \"ui\": {\"damage_numbers\": true} (%d), none without (%d)", with, without));
  }
  { // a trigger starts a boss fight (spawns the record's boss) and sets the weather; the boss's defeat flag opens a door
    json r = floor_level("join boss door");
    r["combat"] = json::object(), r["clock"] = json::object();
    r["bosses"] = {{"warden", {{"kind", "zombie"}, {"health", 4}, {"flag", "warden_down"}, {"phases", {{{"until", 0}, {"attacks", {"slam"}}}}},
                               {"attacks", {{"slam", {{"shape", "mark"}, {"at", "player"}, {"radius", 2}, {"windup", 5}, {"damage", 1}, {"recover", 1}}}}}}}};
    r["triggers"] = {{{"id", "gate"}, {"when", {{"timer", 0.2}}}, {"do", {{{"spawn", "warden"}, {"at", {0, 0, -7}}}, {{"weather", "rain"}, {"hours", 4}}}}}};
    r["items"].push_back({{"kind", "door"}, {"id", "boss_door"}, {"p", {6, 0, -10}}, {"flag", "warden_down"}});
    Game g;
    open(g, rng, r, false);
    for (int f = 0; f < 30; f++) step(g, DT);
    MobP boss;
    if (g.arena)
      for (auto& m : g.arena->mobs.live)
        if (m->name == "warden") boss = m;
    std::string sky = g.clk ? Clock::weather(g) : "";
    int door = -1;
    if (g.pieces)
      for (size_t i = 0; i < g.pieces->list.size(); i++)
        if (g.pieces->list[i].id == "boss_door") door = (int)i;
    bool shut = door >= 0 && !Pieces::flag(g, "warden_down");
    for (int f = 0; f < 600 && boss && boss->mode != "dead"; f++) {
      if (f % 20 == 0) g.arena->mobs.hurt(boss, 2, boss->p + glm::vec3(0, 0, 1), false);
      step(g, DT);
    }
    for (int f = 0; f < 120; f++) step(g, DT);
    bool opened = door >= 0 && Pieces::flag(g, "warden_down") && g.pieces->list[door].on;
    check(boss && boss->fight && sky == "rain" && shut && boss->mode == "dead" && opened,
          fmt("trigger + boss + clock + pieces: a timer rule spawns the boss (%s) and sets rain (%s); its defeat flag opens the level's flag door (shut before: %d, open after: %d)",
              boss ? "yes" : "no", sky.c_str(), (int)shut, (int)opened));
    g.free_all();
  }
}

// ---------- the fourth merge's joins: one flag store, one key table, and where the wave C bases meet ----------
void join_checks_d() {
  GodotRng rng(23);
  static uint8_t keys[512];
  std::vector<std::string> said;
  auto ear = [&](Game& g) { said.clear(), g.happened.add("join check", [&](const std::string& e, const std::string&) { said.push_back(e); }); };
  auto heard = [&](const char* e) { return (int)std::count(said.begin(), said.end(), std::string(e)); };
  auto run = [&](Game& g, float s, const std::function<bool()>& until = nullptr) { for (int f = 0; f < (int)(s * 60) && !(until && until()); f++) step(g, DT); };
  { // one flag store on Game: a flag set by any route is seen by every other, with and without "saves"
    std::string miss;
    for (bool saves : {false, true}) {
      json r = floor_level("join flags");
      r["items"].push_back({{"kind", "door"}, {"p", {0, 0, -10}}, {"flag", "f_door"}, {"id", "gate"}});
      r["triggers"] = {{{"id", "t"}, {"when", {{"timer", 99}}}, {"do", {{{"set", "late"}}}}}};
      if (saves) r["saves"] = json::object();
      Game g;
      open(g, rng, r, false);
      std::vector<std::pair<std::string, std::function<void(Game&, const std::string&)>>> sets = {
          {"progress", [](Game& g, const std::string& f) { Progress::set_flag(g, f); }}, {"pieces", [](Game& g, const std::string& f) { Pieces::set_flag(g, f); }},
          {"triggers", [](Game& g, const std::string& f) { Trig::set_flag(g, f); }},     {"dialogue", [](Game& g, const std::string& f) { Ui::act(g, "flag " + f); }},
          {"boss", [](Game& g, const std::string& f) { g.set_flag(f); }}}; // Boss::fallen's own call
      for (auto& [who, set] : sets) {
        std::string f = "f_" + who;
        set(g, f);
        if (!(Progress::flag(g, f) && Pieces::flag(g, f) && Trig::flag(g, f) && Talk::cond(g, {{"flag", f}}) && g.flag(f))) miss += who + (saves ? " (saves) " : " ");
      }
      if (!g.pieces || !g.trig || (g.prog != nullptr) != saves) miss += "setup ";
      json kept = g.save();
      g.flags.clear(), g.load(kept);
      if (!Pieces::flag(g, "f_boss") || !Trig::flag(g, "f_dialogue")) miss += saves ? "rebuild (saves) " : "rebuild ";
      g.free_all();
    }
    check(miss.empty(), "one flag store: a flag set by Progress, a level piece, a trigger, dialogue and a boss is seen by each of them and by dialogue's conditions, with and without \"saves\", and a live rebuild keeps them: " + miss);
  }
  { // one key table: every default is one of the owner's play keys (or kept: Space, Tab, F12); in every mechanic's own game
    // (both worlds) and in one with all of them, every live action is on a play key, a chord or the panel, and no two share
    // one where both act; a record's "keys" moves one; the nearest use wins
    std::string clash;
    Game d;
    auto allowed = [](const Game::KeyAction& a, int c) {
      return Game::normal_key(c) || (Game::kept_key(c) && Game::kept_key((int)SDL_GetScancodeFromName(a.key))) ||
             (c == SDL_SCANCODE_J && !strcmp(a.action, "achievement_list"));
    };
    for (auto& a : Game::key_actions())
      for (int i = 0; i < a.span; i++)
        if (!allowed(a, d.key(a.action) + i)) clash += std::string(a.action) + " (default not a play key) ";
    json kit = Lib::read("res://game/character.json", json::object())["kits"]["starter"]["abilities"]; // an ability's own key (both worlds)
    for (auto& [id, ab] : kit.items())
      if (!Game::normal_key((int)SDL_GetScancodeFromName(ab.value("key", "").c_str()))) clash += id + " (not a play key) ";
    auto unique = [&](const Game& g) { // the live actions' keys in this game, where they can act at once
      std::string bad;
      const bool both_hands = g.keyboard_only_play();
      std::vector<std::tuple<int, int, std::string>> on;
      if (g.cb)
        for (auto& id : g.cb->abilities()) on.push_back({(int)SDL_GetScancodeFromName(g.cb->spec.value("abilities", json::object()).value(id, json::object()).value("key", "").c_str()), 3, id});
      for (auto& a : Game::key_actions()) {
        if (!a.live(g) || std::find(g.overflow.begin(), g.overflow.end(), a.action) != g.overflow.end()) continue;
        for (int i = 0, b = g.bind(a.action); i < a.span; i++) {
          int m = g.key_mod(a.action);
          const int c = g.key(a.action) + i;
          if ((!allowed(a, c) && !(both_hands && Game::right_play_key(c))) || (m && !Game::normal_key(m)))
            bad += std::string(a.action) + " (not a play key) ";
          for (auto& [k, w, n] : on)
            if (k == b + i && (w & a.where)) bad += n + "=" + a.action + " ";
          on.push_back({b + i, a.where, a.action});
        }
      }
      return bad;
    };
    json mech = json::parse(Lib::read("res://library/mechanics.json", Json::object()).dump()).value("mechanics", json::array());
    json all[2] = {floor_level("join keys all"), record("minecraft")}, box = record("minecraft");
    int games[2] = {0, 0}, live[2] = {0, 0}, panel[2] = {0, 0}, spilled = 0;
    bool chord_ok = false, pick_ok = false;
    std::string on_panel[2], chorded[2];
    for (auto& m : mech) { // each mechanic's own game, in its world (walking sim, block sandbox), then all of each world's in one
      json w = m.value("record", json::object());
      if (!w.is_object()) continue;
      for (int world = 0; world < 2; world++) {
        const char* genre = world ? "Block sandbox" : "Walking sim";
        if (!w.contains(genre) && !(world == 0 && w.contains("any"))) continue;
        json r = world ? box : floor_level("join keys " + m.value("id", ""));
        for (const char* k : {"any", genre})
          if (w.contains(k) && w[k].is_object()) r.merge_patch(w[k]), all[world].merge_patch(w[k]);
        Game g;
        quiet(g, rng), g.ready(), g.load_record(Game::prepare(r));
        if (std::string b = unique(g); !b.empty()) clash += m.value("id", "") + ": " + b;
        spilled += (int)g.overflow.size(), games[world]++, g.free_all();
      }
    }
    for (int world = 0; world < 2; world++) {
      Game g;
      quiet(g, rng), g.ready(), g.load_record(Game::prepare(all[world]));
      for (auto& a : Game::key_actions()) live[world] += a.live(g);
      panel[world] = (int)g.overflow.size();
      for (auto& o : g.overflow) (world ? on_panel[1] : on_panel[0]) += o + " ";
      for (auto& a : Game::key_actions()) if (a.live(g) && g.key_mod(a.action)) chorded[world] += g.key_name(a.action) + "=" + a.action + " ";
      if (std::string b = unique(g); !b.empty()) clash += std::string(world ? "box" : "walking sim") + " all at once: " + b;
      if (world == 0) {
        uint8_t k[512] = {};
        g.keys = k;
        for (auto& a : Game::key_actions()) // a chord fires with its modifier, and the plain action on its key does not
          if (int m = g.key_mod(a.action); m && !chord_ok) {
            int c = g.key(a.action);
            k[m] = 1, k[c] = 1;
            bool with = g.held(a.action), plain = false;
            for (auto& o : Game::key_actions()) plain |= o.live(g) && !g.key_mod(o.action) && g.key(o.action) == c && g.held(o.action);
            k[m] = 0;
            chord_ok = with && !plain && !g.held(a.action), k[c] = 0;
          }
        if (!g.overflow.empty()) g.panel_open = true, g.panel_pick(0), pick_ok = g.held(g.overflow[0]) && !g.panel_open;
        g.keys = nullptr;
      }
      g.free_all();
    }
    json r = floor_level("join keys");
    r["platformer"] = {{"dash", true}}, r["keys"] = {{"dash", "V"}}; // its default: Left Alt
    Game g;
    open(g, rng, r, false);
    ear(g);
    memset(keys, 0, sizeof keys), g.keys = keys;
    keys[SDL_SCANCODE_W] = 1, run(g, 0.3f), keys[SDL_SCANCODE_LALT] = 1, run(g, 0.1f), keys[SDL_SCANCODE_LALT] = 0;
    int by_x = heard("dash");
    run(g, 0.6f), keys[SDL_SCANCODE_V] = 1, run(g, 0.1f), keys[SDL_SCANCODE_V] = keys[SDL_SCANCODE_W] = 0;
    std::vector<std::string> lines = g.key_lines();
    bool listed = std::find(lines.begin(), lines.end(), "V: DASH") != lines.end();
    g.use_near.clear();
    g.use_mine("talk", 2.0f);
    bool ride = g.use_mine("ride", 1.0f), talk = g.use_mine("talk", 2.0f), none = g.use_mine("ride", 1e30f);
    check(clash.empty() && games[0] > 300 && games[1] > 40 && spilled == 0 && chord_ok && pick_ok && by_x == 0 && heard("dash") == 1 && listed && ride && !talk && !none,
          fmt("one key table: every key one of the owner's play keys and no shared keys among live actions in %d walking sim and %d block sandbox mechanics' games (%d on the panel; clashes: %s); all in one game: %d live actions in the walking sim (%d on the MORE ACTIONS panel), %d in the block sandbox (%d); a chord fires only with its modifier (%d), a panel pick acts (%d); \"keys\": {\"dash\": \"V\"} dashes on V not Left Alt (%d, %d) and the controls page says V: DASH (%d); a vehicle 1 m off takes the use key from a person 2 m off",
              games[0], games[1], spilled, clash.empty() ? "none" : clash.substr(0, 400).c_str(), live[0], panel[0], live[1], panel[1], (int)chord_ok, (int)pick_ok, by_x, heard("dash"), (int)listed));
    g.free_all();
    printf("      keys, all at once: walking sim chords: %s| panel: %s| block sandbox chords: %s| panel: %s\n", chorded[0].c_str(), on_panel[0].c_str(), chorded[1].c_str(), on_panel[1].c_str());
  }
  { // right-side bindings go through the same action table and are recalculated on every record load
    json bout = floor_level("join keyboard bout");
    bout["versus"] = json::object();
    bout["keys"] = {{"fight_lp", "J"}, {"fight_hp", "Shift+;"}, {"fight_lk", ","}, {"fight_hk", "."}};
    Game g;
    open(g, rng, bout, false);
    uint8_t held[512] = {};
    g.keys = held;
    held[SDL_SCANCODE_J] = held[SDL_SCANCODE_SEMICOLON] = held[SDL_SCANCODE_COMMA] = held[SDL_SCANCODE_PERIOD] = 1;
    bool fight = g.keyboard_only_play() && g.held("fight_lp") && g.held("fight_lk") && g.held("fight_hk") && !g.held("fight_hp");
    held[SDL_SCANCODE_LSHIFT] = 1;
    fight = fight && g.held("fight_hp");
    json stage = floor_level("join keyboard stage");
    stage["keyboard_only_play"] = true;
    stage["fp"] = false;
    stage["platformer"] = {{"dash", true}};
    stage["keys"] = {{"dash", "M"}};
    g.load_record(Game::prepare(stage));
    bool opted_in = g.keyboard_only_play() && g.key("dash") == SDL_SCANCODE_M;
    stage["top_down"] = {{"aim", "mouse"}};
    g.load_record(Game::prepare(stage));
    bool blocked = !g.keyboard_only_play() && g.key("dash") == Game::dkey("dash");
    stage.erase("top_down");
    stage["fp"] = true;
    g.load_record(Game::prepare(stage));
    check(fight && opted_in && blocked && !g.keyboard_only_play() && g.key("dash") == Game::dkey("dash"),
          "right-side play keys: versus accepts letters and punctuation with or without a chord, keyboard-only records opt in, mouse aim and mouse look restore the standard binding");
    g.keys = nullptr;
    g.free_all();
  }
  { // level pieces tell the path finder: a door opening is a change to the creatures' graph (Nav::changed)
    json r = floor_level("join nav door");
    r["combat"] = {{"spawn", {{"cap", 0}}}}, r["nav"] = {{"kinds", "all"}};
    r["items"].push_back({{"kind", "door"}, {"p", {0, 0, -6}}, {"flag", "open_it"}, {"id", "gate"}});
    Game g;
    open(g, rng, r, false);
    int before = g.arena ? g.arena->mobs.nav.changes : -1;
    g.set_flag("open_it"), run(g, 0.2f);
    int after = g.arena ? g.arena->mobs.nav.changes : -1;
    check(g.arena && g.arena->mobs.nav.on && after > before, fmt("pieces + nav: a door opening tells the path finder (changes %d -> %d)", before, after));
    g.free_all();
  }
  { // a wave entry can be a boss kind: it comes with the wave and its fight starts
    json r = floor_level("join boss wave");
    r["combat"] = {{"spawn", {{"cap", 0}}}}, r["bosses"] = {{"rot_king", {{"kind", "zombie"}, {"health", 40}}}};
    r["waves"] = {{"list", json::array({{{"spawn", json::array({json::array({"rot_king", 1})})}}})}, {"start", {{"after", 0.5}}}, {"ring", {6, 8}}};
    Game g;
    open(g, rng, r, false);
    ear(g);
    MobP boss;
    run(g, 12, [&] {
      if (g.arena)
        for (auto& c : g.arena->mobs.live)
          if (c->name == "rot_king" && c->fight) boss = c;
      return boss && heard("boss_start");
    });
    check(g.waves && boss && heard("wave_start") == 1 && heard("boss_start") == 1,
          fmt("waves + bosses: a wave's [\"rot_king\", 1] brings the boss and its fight starts (wave %d, boss %d, fight start %d; waves %s, %zu queued; out: %s)", heard("wave_start"), (int)(bool)boss, heard("boss_start"),
              g.waves ? g.waves->state.c_str() : "-", g.waves ? g.waves->queue.size() : 0, [&] { std::string t; if (g.arena) for (auto& c : g.arena->mobs.live) t += c->name + " "; return t; }().c_str()));
    g.free_all();
  }
  { // the platformer's moves on the side view's plane: a wall jump and a ledge climb in a "side" record
    auto side = [&](json items) {
      json r = floor_level("join side platformer");
      for (auto& i : items) r["items"].push_back(i);
      r["side"] = json::object(), r["platformer"] = {{"wall_jump", true}, {"wall_slide", 2.5}, {"ledge", true}};
      return r;
    };
    Game g;
    open(g, rng, side({{{"p", {3, 3, 0}}, {"s", {1, 6, 6}}, {"c", "#7a7068"}}}), false); // a wall, its face at x = 2.5
    ear(g);
    memset(keys, 0, sizeof keys), g.keys = keys;
    keys[SDL_SCANCODE_D] = 1, run(g, 0.8f);
    int phase = 0;
    float z_off = 0;
    run(g, 2.5f, [&] {
      z_off = std::max(z_off, fabsf(g.player.position.z));
      if (phase == 0) keys[SDL_SCANCODE_SPACE] = 1, phase = 1;
      else if (phase == 1 && g.player.velocity.y < -2.0f && g.plat->wall_t > 0) keys[SDL_SCANCODE_SPACE] = 0, phase = 2;
      else if (phase == 2) keys[SDL_SCANCODE_SPACE] = 1, phase = 3;
      return heard("wall_jump") > 0;
    });
    memset(keys, 0, sizeof keys);
    int walls = heard("wall_jump");
    g.free_all();
    Game h;
    open(h, rng, side({{{"p", {4, 1.2, 0}}, {"s", {2, 2.4, 6}}, {"c", "#7a7068"}}}), false); // a 2.4 m box, its side at x = 3
    ear(h);
    memset(keys, 0, sizeof keys), h.keys = keys;
    h.player.position = {1.5f, 0.1f, 0};
    keys[SDL_SCANCODE_D] = 1;
    bool hung = false;
    run(h, 1.5f, [&] {
      keys[SDL_SCANCODE_SPACE] = !hung;
      if (!hung && h.plat->move == "ledge") hung = true, keys[SDL_SCANCODE_D] = 0;
      return hung;
    });
    keys[SDL_SCANCODE_SPACE] = 0, run(h, 0.3f), keys[SDL_SCANCODE_SPACE] = 1, run(h, 0.05f), keys[SDL_SCANCODE_SPACE] = 0, run(h, 0.3f);
    memset(keys, 0, sizeof keys);
    check(walls == 1 && z_off < 1e-3f && hung && heard("ledge") == 1 && fabsf(h.player.position.y - 2.4f) < 0.05f && h.player.position.x > 3.0f,
          fmt("side + platformer: a wall jump on the plane (%d, off the plane %.4f m) and a ledge caught and climbed (%d, feet at %.2f m, x %.2f)", walls, z_off, heard("ledge"), h.player.position.y, h.player.position.x));
    h.free_all();
  }
  { // top-down with "nav": click-to-move walks round a wall (without it, it gives up at the wall); a creature in the room paths round it too
    auto td = [&](bool nav, bool creature) {
      json r = floor_level("join top-down nav");
      r["items"].push_back({{"p", {0, 1, -4}}, {"s", {8, 2, 0.5}}, {"c", "#888888"}});
      r["top_down"] = {{"click", "left"}, {"rooms", {{{"name", "yard"}, {"at", {-20, -20}}, {"size", {40, 40}}}}}};
      r["combat"] = {{"spawn", {{"cap", 0}}}, {"health", 1000}};
      if (creature) r["combat"]["place"] = {{{"kind", "zombie"}, {"at", {0, 0, -8}}}};
      if (nav) r["nav"] = {{"kinds", "all"}, {"bot", false}};
      return r;
    };
    float walked[2] = {0, 0};
    for (int nav = 0; nav < 2; nav++) {
      Game g;
      open(g, rng, td(nav, false), false);
      memset(keys, 0, sizeof keys), g.keys = keys;
      if (g.top) g.top->walk_to = {0, 0.1f, -8};
      run(g, 10, [&] { return glm::length(glm::vec2(g.player.position.x, g.player.position.z + 8)) < 0.5f; });
      walked[nav] = glm::length(glm::vec2(g.player.position.x, g.player.position.z + 8));
      g.free_all();
    }
    Game c;
    open(c, rng, td(true, true), false);
    memset(keys, 0, sizeof keys), c.keys = keys;
    float closest = 99;
    run(c, 12, [&] {
      if (c.arena)
        for (auto& m : c.arena->mobs.live) closest = std::min(closest, glm::length(glm::vec2(m->p.x - c.player.position.x, m->p.z - c.player.position.z)));
      return closest < 2;
    });
    check(walked[1] < 0.5f && walked[0] > 1.0f && closest < 2,
          fmt("top-down + nav: a click 8 m behind a wall is walked to round it (%.2f m off; %.2f without \"nav\"); a zombie behind it reaches the player (%.1f m)", walked[1], walked[0], closest));
    c.free_all();
  }
  { // dialogue with a character build: a condition on level and on an attribute, and an effect that gives experience
    json r = floor_level("join talk build");
    r["combat"] = {{"spawn", {{"cap", 0}}}}, r["character"] = {{"kit", "starter"}, {"class", "fighter"}};
    r["talk"] = {{"people", json::object()}, {"lines", json::object()}};
    Game g;
    open(g, rng, r, false);
    bool on = g.cb && g.talk && g.talk->on;
    int lv = on ? g.cb->life(g).level() : 0, might = on ? (int)Ui::value(g, "attr:might") : 0; // its class's points too
    json need_lv = {{"need", {{"level", lv + 1}}}}, need_attr = {{"need", {{"attr:might", might + 1}}}};
    bool before = on && !Talk::cond(g, need_lv) && !Talk::cond(g, need_attr);
    if (on) Ui::act(g, "xp 500"), run(g, 0.1f), g.cb->raise(g, "might");
    check(before && Talk::cond(g, need_lv) && Talk::cond(g, need_attr),
          fmt("talk + character: \"need\": {\"level\": %d} and {\"attr:might\": %d} hold only after the effect \"xp 500\" (level %d now) and a raised MIGHT", lv + 1, might + 1,
              on ? g.cb->life(g).level() : -1));
    g.free_all();
  }
}
