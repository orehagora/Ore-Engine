// boss_phases' --sim checks and picture (boss.h): every part of the base proven on fixed 60 Hz steps, no real waiting.
#include "boss.h"
#include "hud.h"
#include "combat.h"
#include "game.h"
#include "gdmath.h"
#include "ps1.h"
#include "progress.h"
#include <stb_image_write.h>
#include "gl.h"
using nlohmann::json;
using namespace gd;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
void sim_achievements(Game& g, json& earned, const double& t);
json record(const std::string& prompt);
void tv_frame(Game& g, const Target& target, std::vector<uint8_t>& px); // sim_box.cpp

static const Json NUL;
static std::string js(const Json& j, const char* k) { return j.is_object() && j.contains(k) && j[k].is_string() ? j[k].get<std::string>() : ""; }
static float flen(glm::vec3 v) { return glm::length(glm::vec2(v.x, v.z)); }
static json at3(float x, float z) { return {x, 0.1, z}; }

// The demo: a fixed 60 m floor with the given bosses (and creatures) put in it; the walking sim's combat on.
static json demo(const json& tmpl, const json& bosses, const json& place) {
  return {{"title", "BOSS CHECK"}, {"prompt", "boss check"}, {"genre", "Walking sim"}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]}, {"start", {0, 0.1, 0}}, {"goal", {0, 0, 25}},
          {"items", {{{"p", {0, -0.25, 0}}, {"s", {60, 0.5, 60}}, {"c", "#556655"}}}},
          {"combat", {{"health", 20}, {"hit", {{"damage", 5}, {"reach", 2.2}, {"every", 0.45}}}, {"place", place}}}, {"bosses", bosses}};
}
static json put(const char* kind, json at) { return {{"kind", kind}, {"at", at}}; }
static void play(Game& g, GodotRng& rng, const json& rec, bool ai) {
  quiet(g, rng);
  g.ready();
  g.ai = ai;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, 1.0f / 60);
  if (!ai) g.menu_choose(0);
}
static void run(Game& g, float s) {
  for (int i = 0, n = (int)lroundf(s * 60); i < n; i++) step(g, 1.0f / 60);
}
static MobP find(Mobs& m, const std::string& name) {
  for (auto& c : m.live)
    if (c->name == name && c->mode != "dead") return c;
  return nullptr;
}
static int live_n(Mobs& m, const std::string& name) {
  int n = 0;
  for (auto& c : m.live) n += c->name == name && c->mode != "dead";
  return n;
}
static json mark(float r, float windup, float dmg, float recover, json range = {0, 14}) {
  return {{"shape", "mark"}, {"at", "player"}, {"radius", r}, {"windup", windup}, {"damage", dmg}, {"recover", recover}, {"every", 0}, {"range", range}};
}

// The demo boss the auto-player beats: marked slams and stomps, a bolt fan, an opening after each, hurt double in it.
static json rot_king() {
  json stomp = mark(3.2f, 1.0f, 4, 1.6f, {0, 3.5});
  stomp["at"] = "self";
  json fan = {{"shape", "bolts"}, {"bolts", 5}, {"spread", 0.22}, {"damage", 1}, {"windup", 0.7}, {"recover", 1.2}, {"every", 3}, {"range", {4, 20}}};
  json slam = mark(2.4f, 1.2f, 5, 1.8f);
  slam["weight"] = 2;
  return {{"kind", "zombie"}, {"called", "the rot king"}, {"health", 60}, {"scale", 1.5}, {"speed", 1.6}, {"arena", {{"radius", 12}}},
          {"weak", {{"during", "recover"}, {"mult", 2}}}, {"armour", 0.5},
          {"phases", {{{"until", 0.5}, {"pick", "sequence"}, {"attacks", {"slam", "stomp"}}},
                      {{"until", 0}, {"pick", "weighted"}, {"attacks", {"slam", "stomp", "fan"}}, {"speed", 1.2}, {"invuln", 2}, {"enrage", {{"after", 40}, {"speed", 1.4}}}}}},
          {"attacks", {{"slam", slam}, {"stomp", stomp}, {"fan", fan}}}, {"reward", {{"gold_coin", 3}}}, {"flag", "rot_king_down"}};
}

void Boss::checks(const json& tmpl) {
  GodotRng rng(23);
  { // no "bosses": nothing changes; the dragon is as it was
    Game g;
    play(g, rng, demo(tmpl, json::object(), json::array()), false);
    bool none = true;
    for (auto& [n, k] : g.arena->mobs.kinds) none &= !k->k.contains("boss");
    const Json& d = g.arena->mobs.kinds.count("dragon_red") ? g.arena->mobs.kinds["dragon_red"]->k : NUL;
    check(none && js(d, "behaviour") == "dragon" && !d.contains("boss"), "boss: a record without \"bosses\" makes no boss (no creature kind changes; the dragon stays a dragon)");
    g.free_all();
  }
  { // a boss made from any kind: its own name, health and size; it waits "ahead" and appears there; never in a spawn pool
    Game g;
    json b = rot_king();
    b["ahead"] = 10;
    play(g, rng, demo(tmpl, {{"rot_king", b}}, json::array()), false);
    Mobs& m = g.arena->mobs;
    run(g, 0.1f);
    MobP c = find(m, "rot_king");
    const Json& k = m.kinds["rot_king"]->k;
    check(c && js(k, "behaviour") == "boss" && js(k, "spawn") == "boss" && k["h"].get<double>() > m.kinds["zombie"]->k["h"].get<double>() * 1.4 && c->hp == 60 &&
              fabsf(c->p.z + 10) < 0.5f && fabsf(c->p.y) < 0.05f && std::find(m._names.begin(), m._names.end(), "rot_king") == m._names.end() && js(m.kinds["zombie"]->k, "behaviour") == "hostile",
          fmt("boss: \"rot_king\" made from the dusk walker (h %.2f, 60 health), waiting 10 m ahead on the floor (z %.2f), in no spawn pool; the dusk walker unchanged", k["h"].get<double>(), c ? c->p.z : 0.0f));
    g.free_all();
  }
  { // health phases: overkill clamps at the share, the safe beat takes nothing, adds come one a step and go with a phase
    Game g;
    json b = {{"kind", "zombie"}, {"health", 90},
              {"phases", {{{"until", 0.6}, {"attacks", json::array()}}, {{"until", 0.3}, {"attacks", json::array()}, {"summon", {{"boar", 2}}}}, {{"until", 0}, {"attacks", json::array()}, {"clear_adds", true}, {"summon", {{"boar", 1}}}}}}};
    play(g, rng, demo(tmpl, {{"tester", b}}, json::array({put("tester", at3(0, -6))})), false);
    std::vector<std::string> said;
    g.happened = [&](const std::string& e, const std::string& w) { said.push_back(e + ":" + w); };
    Mobs& m = g.arena->mobs;
    run(g, 0.05f);
    MobP c = find(m, "tester");
    glm::vec3 me = g.player.position;
    m.hurt(c, 45, me);
    double clamp = c->hp;
    step(g, 1.0f / 60);
    int phase = c->fight->phase;
    m.hurt(c, 10, me);
    double beat = c->hp;
    run(g, 2.1f);
    int adds = live_n(m, "boar");
    m.hurt(c, 10, me);
    double after = c->hp;
    m.hurt(c, 40, me);
    run(g, 0.1f);
    bool gone = c->fight->phase == 2 && live_n(m, "boar") == 1 && c->hp == 27;
    check(clamp == 54 && phase == 1 && beat == 54 && adds == 2 && after == 44 && gone && std::count(said.begin(), said.end(), "boss_phase:zombie 2") + std::count(said.begin(), said.end(), "boss_phase:dusk walker 2") == 1,
          fmt("boss: 45 on 90 stops at the 0.6 share (%.0f), phase 2 begins; 10 in its safe beat takes nothing (%.0f); its 2 adds came (%d); then 10 hurts (%.0f); phase 3 clears the adds and brings 1 (%s)", clamp, beat, adds, after, gone ? "yes" : "no"));
    g.free_all();
  }
  { // a phase on a timer: it ends after its seconds and the health drops to its share
    Game g;
    json b = {{"kind", "zombie"}, {"health", 40}, {"phases", {{{"until", 0.5}, {"after", 3}, {"attacks", json::array()}}, {{"until", 0}, {"attacks", json::array()}}}}};
    play(g, rng, demo(tmpl, {{"clock", b}}, json::array({put("clock", at3(0, -6))})), false);
    Mobs& m = g.arena->mobs;
    run(g, 2.9f);
    MobP c = find(m, "clock");
    int before = c->fight->phase;
    run(g, 0.2f);
    check(before == 0 && c->fight->phase == 1 && c->hp == 20, fmt("boss: a phase with \"after\": 3 ends on its timer (phase %d at 2.9 s, %d at 3.1 s), health set to its share (%.0f)", before, c->fight->phase, c->hp));
    g.free_all();
  }
  { // patterns: weighted with no repeats, a sequence in order, the old "first ready" rule
    Game g;
    play(g, rng, demo(tmpl, json::object(), json::array()), false);
    Mobs& m = g.arena->mobs;
    Kind kind{"p", Json::parse(R"({"boss": {"attacks": {"a": {"weight": 3}, "b": {"weight": 1}, "c": {"weight": 1}}}})")};
    Mob c;
    c.kind = &kind;
    Fight f;
    std::map<std::string, int> n;
    int repeats = 0;
    Json ph = Json::parse(R"({"pick": "weighted", "attacks": ["a", "b", "c"]})");
    for (int i = 0; i < 3000; i++) {
      std::string p = Boss::choose(m, c, f, kind.k["boss"], ph, 1);
      repeats += p == f.last, n[p]++, f.last = p;
    }
    std::string seq;
    ph["pick"] = "sequence";
    for (int i = 0; i < 4; i++) seq += Boss::choose(m, c, f, kind.k["boss"], ph, 1);
    ph["pick"] = "first";
    std::string first = Boss::choose(m, c, f, kind.k["boss"], ph, 1);
    float a = n["a"] / 3000.0f, bb = n["b"] / 3000.0f, cc = n["c"] / 3000.0f; // no repeats: a 3/7, b and c 2/7 each
    check(repeats == 0 && fabsf(a - 3 / 7.0f) < 0.04f && fabsf(bb - 2 / 7.0f) < 0.04f && fabsf(cc - 2 / 7.0f) < 0.04f && seq == "abca" && first == "a",
          fmt("boss: a weighted 3:1:1 pick never repeats (%d) and shares out %.3f / %.3f / %.3f (3/7, 2/7, 2/7); a sequence goes in order (%s); \"first\" takes the first ready (%s)", repeats, a, bb, cc, seq.c_str(), first.c_str()));
    g.free_all();
  }
  { // the telegraph: a marked ring where the player stood, the blow only after the windup; out of the ring no harm;
    // then the opening: it stands still for its recover and takes 3x there, 0.5x outside it
    Game g;
    json b = {{"kind", "zombie"}, {"health", 200}, {"weak", {{"during", "recover"}, {"mult", 3}}}, {"armour", 0.5}, {"phases", {{{"until", 0}, {"attacks", {"slam"}}}}}, {"attacks", {{"slam", mark(2, 1.0f, 4, 1.5f)}}}};
    play(g, rng, demo(tmpl, {{"slammer", b}}, json::array({put("slammer", at3(0, -5))})), false);
    Mobs& m = g.arena->mobs;
    Survival& life = g.arena->life;
    MobP c;
    for (int f = 0; f < 300; f++) {
      if ((c = find(m, "slammer")) && c->wind > 0) break;
      step(g, 1.0f / 60);
    }
    glm::vec3 marked = c->fight->mark, me = g.player.position;
    int tell = 0;
    bool calm = true;
    for (; tell < 200 && life.hp == 20; tell++) calm &= c->mode == "strike", step(g, 1.0f / 60);
    float push = flen(g.player.velocity);
    int still = 0;
    bool stood = true;
    for (; still < 300 && c->wind <= 0; still++) {
      if (still == 30) {
        double h = c->hp;
        m.hurt(c, 10, g.player.position);
        stood &= c->hp == h - 30;
      }
      stood &= glm::length(c->dir) < 0.001f;
      step(g, 1.0f / 60);
    }
    double h = c->hp;
    m.hurt(c, 10, g.player.position);
    double outside = h - c->hp;
    glm::vec3 out = c->fight->mark + glm::vec3(3.5f, 0, 0);
    g.player.position = out, g.player.velocity = glm::vec3(0);
    int hp = life.hp;
    for (int i = 0; i < 90; i++) step(g, 1.0f / 60), g.player.position.x = out.x, g.player.position.z = out.z;
    check(flen(marked - me) < 0.01f && tell >= 59 && calm && life.hp == hp && hp == 16 && push > 3.0f && still >= 89 && still <= 92 && stood && outside == 5,
          fmt("boss: a slam marks where the player stood, lands only after its 1.0 s tell (%.2f s winding), hits for 4 and shoves (%.1f m/s); it stands open %.2f s (1.5), hurt x3 there, x0.5 after (%.1f); outside the ring no harm (%d)", tell / 60.0f, push, still / 60.0f, outside, life.hp));
    g.free_all();
  }
  { // enrage: after its seconds the windups run faster
    Game g;
    json b = {{"kind", "zombie"}, {"health", 200}, {"phases", {{{"until", 0}, {"attacks", {"slam"}}, {"enrage", {{"after", 3}, {"speed", 2}}}}}}, {"attacks", {{"slam", mark(2, 1.0f, 0, 0.5f)}}}};
    play(g, rng, demo(tmpl, {{"rager", b}}, json::array({put("rager", at3(0, -5))})), false);
    std::vector<std::string> said;
    g.happened = [&](const std::string& e, const std::string&) { said.push_back(e); };
    Mobs& m = g.arena->mobs;
    run(g, 3.2f);
    MobP c = find(m, "rager");
    bool raged = c->fight->enraged;
    for (int i = 0; i < 200 && c->wind > 0; i++) step(g, 1.0f / 60);
    for (int i = 0; i < 200 && c->wind <= 0; i++) step(g, 1.0f / 60);
    int w = 0;
    for (; w < 200 && c->wind > 0; w++) step(g, 1.0f / 60);
    check(raged && std::count(said.begin(), said.end(), "boss_enrage") == 1 && w >= 29 && w <= 31, fmt("boss: enraged after 3 s (told once); a 1.0 s windup now takes %.2f s", w / 60.0f));
    g.free_all();
  }
  { // parts: a body of several creatures riding the boss; a shell part shields it until broken; hits from behind count double
    Game g;
    json b = {{"kind", "zombie"}, {"health", 50}, {"weak", {{"from", "behind"}, {"mult", 2}}}, {"armour", 0.5}, {"phases", {{{"until", 0}, {"attacks", json::array()}}}},
              {"parts", {{{"kind", "slime"}, {"called", "tail"}, {"offset", {0, 0, 1.4}}, {"mult", 2}}, {{"kind", "boar"}, {"called", "shell"}, {"offset", {1.2, 0, 0}}, {"health", 6}, {"opens", true}}}}};
    play(g, rng, demo(tmpl, {{"hydra", b}}, json::array({put("hydra", at3(0, -6))})), false);
    Mobs& m = g.arena->mobs;
    run(g, 0.2f);
    MobP c = find(m, "hydra"), tail = find(m, "hydra#0"), shell = find(m, "hydra#1");
    glm::vec3 me = g.player.position, fwd = c->fight->facing;
    bool ride = tail && shell && flen(tail->p - (c->p - fwd * 1.4f)) < 0.06f;
    m.hurt(c, 10, me);
    double shielded = c->hp;
    m.hurt(shell, 6, me); // broken: its 6 passed on, from the front (x0.5)
    double broke = c->hp;
    m.hurt(c, 10, me);
    double front = c->hp;
    m.hurt(c, 10, c->p - fwd * 3.0f);
    double back = c->hp;
    m.hurt(tail, 4, me); // the tail passes 4 x2, from the front x0.5
    double tl = c->hp;
    run(g, 1.0f);
    check(ride && shielded == 50 && broke == 47 && front == 42 && back == 22 && tl == 18 && live_n(m, "hydra#1") == 0 && live_n(m, "hydra#0") == 1,
          fmt("boss: its parts ride it (%s); shielded by its shell (%.0f), the shell broken (%.0f); front x0.5 (%.0f), behind x2 (%.0f), the tail passes x2 (%.0f)", ride ? "yes" : "no", shielded, broke, front, back, tl));
    g.free_all();
  }
  { // the arena: shuts when you step in (boss_start), holds you, opens when it falls: reward, flag, boss_down; a fall restarts it
    Game g;
    json b = {{"kind", "zombie"}, {"called", "the warden"}, {"health", 30}, {"at", {0, 0.1, -12}}, {"arena", {{"radius", 8}}}, {"phases", {{{"until", 0}, {"attacks", json::array()}}}}, {"reward", {{"gold_coin", 3}}}, {"flag", "warden_down"}};
    json rec = demo(tmpl, {{"warden", b}}, json::array());
    rec["prompt"] = "boss arena check", rec["saves"] = json::object();
    play(g, rng, rec, false);
    std::vector<std::string> said;
    g.happened = [&](const std::string& e, const std::string& w) { said.push_back(e + ":" + w); };
    Mobs& m = g.arena->mobs;
    run(g, 0.2f);
    MobP c = find(m, "warden");
    bool open = c && c->fight && !c->fight->locked;
    g.player.position = glm::vec3(0, 0.1f, -6);
    run(g, 0.05f);
    bool shut = c && c->fight->locked && std::count(said.begin(), said.end(), "boss_start:the warden") == 1;
    g.player.position = glm::vec3(0, 0.1f, 2);
    step(g, 1.0f / 60);
    float held = c ? flen(g.player.position - c->fight->home) : 99;
    m.hurt(c, 12, g.player.position);
    g.arena->life.hurt(99); // knocked out: the fight starts over
    run(g, 0.1f);
    bool over = c->hp == 30 && !c->fight->locked;
    run(g, 4.0f);
    g.player.position = glm::vec3(0, 0.1f, -8);
    run(g, 0.05f);
    m.hurt(c, 99, g.player.position);
    run(g, 0.1f);
    size_t got = g.arena->drops.size();
    g.player.position = glm::vec3(0, 0.1f, 6);
    run(g, 2.0f);
    bool free_ = flen(g.player.position - glm::vec3(0, 0, -12)) > 17 && !find(m, "warden");
    check(open && shut && held < 7.7f && over && got >= 1 && free_ && m._stats()["bosses"]["warden"] == 1 && Progress::flag(g, "warden_down") && std::count(said.begin(), said.end(), "boss_down:the warden") == 1,
          fmt("boss: its arena shuts as you step in (told boss_start), holds you (%.1f m from its middle, radius 8); a knock-out starts it over (%s); felled: %zu drops (its reward), flag set, boss_down told, the way open and it stays down", held, over ? "full health" : "no", got));
    g.free_all();
  }
  {
    json enemy = rot_king();
    enemy["arena"] = {{"radius", 8}};
    auto rec = demo(tmpl, {{"open_warden", enemy}}, json::array({put("open_warden", at3(0, -9))}));
    rec["boss_arena_lock"] = false;
    Game g;
    play(g, rng, rec, false);
    run(g, 0.1f);
    g.player.position = {0, 0.1f, -5};
    run(g, 0.1f);
    auto boss = find(g.arena->mobs, "open_warden");
    g.player.position = {0, 0.1f, 1};
    step(g, 1.0f / 60);
    check(boss && boss->fight && boss->fight->started && !boss->fight->locked && g.player.position.z > 0.9f,
          "boss arena: disabling the boundary leaves the encounter active and the exit open");
    g.free_all();
  }
  { // the old boss data (a kind's "attacks" slam + volley) still fights as before: one phase, the first ready attack
    Game g;
    play(g, rng, demo(tmpl, json::object(), json::array()), false);
    Mobs& m = g.arena->mobs;
    Json k = m.kinds["zombie"]->k;
    k["behaviour"] = "boss";
    k["attacks"] = Json::parse(R"([{"kind": "slam", "range": [0, 3], "damage": 5, "windup": 0.8, "every": 3}, {"kind": "volley", "range": [3, 20], "bolts": 3, "spread": 0.2, "damage": 1, "every": 4}])");
    m.kinds["old_boss"] = std::make_unique<Kind>(Kind{"old_boss", k}), m.order.push_back("old_boss");
    Boss::kinds(m, json::object());
    MobP c = m.spawn("old_boss", glm::vec3(0, 0.1f, -2));
    int f = 0;
    for (; f < 120 && g.arena->life.hp == 20; f++) step(g, 1.0f / 60);
    check(g.arena->life.hp == 15 && f >= 48 && flen(g.player.velocity) > 3.0f && c->fight && c->fight->phase == 0,
          fmt("boss: an old-style boss (slam, volley) still slams after its 0.8 s windup (%.2f s) for 5 with the 6 m/s shove", f / 60.0f));
    g.free_all();
  }
  {
    Game g;
    json rec = demo(tmpl, {{"rot_king", rot_king()}}, json::array({put("rot_king", at3(0, -9))}));
    play(g, rng, rec, false);
    run(g, 0.05f);
    MobP boss = find(g.arena->mobs, "rot_king");
    constexpr int width = 256, height = 192;
    const auto render = [&] (json setting) {
      g.rec["boss_health_bar"] = std::move(setting);
      std::vector<uint8_t> pixels(width * height * 4);
      hud_draw(g, pixels.data(), width, height);
      return pixels;
    };
    const auto hidden = render(false);
    const auto top = render(true);
    const auto bottom = render({{"anchor", "bottom"}});
    const auto midpoint = hidden.size() / 2;
    check(boss && top != hidden && bottom != hidden &&
          std::equal(top.begin(), top.begin() + midpoint, hidden.begin()) &&
          std::equal(bottom.begin() + midpoint, bottom.end(), hidden.begin() + midpoint),
          "boss HUD: disabling the bar removes it and the configured anchor moves it");
    if (boss && boss->fight) {
      boss->fight->started = false;
      const auto waiting = render({{"visibility", "encounter"}});
      boss->fight->started = true;
      const auto fighting = render({{"visibility", "encounter"}});
      check(waiting == hidden && fighting == top, "boss HUD: encounter visibility follows the boss's fight state");
    }
    g.free_all();
  }
  { // the auto-player beats the demo boss by its telegraphs: out of the marks, in at the openings; its plan says so; the
    // bar shows it with its phase mark; a live rebuild keeps the fight
    Game g;
    json rec = demo(tmpl, {{"rot_king", rot_king()}}, json::array({put("rot_king", at3(0, -9))}));
    rec["achievements"] = {{{"id", "regicide"}, {"name", "Regicide"}, {"at", "/ev/boss_down/the rot king"}, {"n", 1}, {"plan", "beat the rot king"}}};
    play(g, rng, rec, true);
    json earned = json::array();
    double now = 0;
    sim_achievements(g, earned, now);
    Mobs& m = g.arena->mobs;
    std::set<std::string> plans;
    bool kept = false, bar = false;
    for (int f = 0; f < 60 * 180 && earned.empty(); f++) {
      step(g, 1.0f / 60), now = f / 60.0;
      if (g.state == "play" && f % 10 == 0) plans.insert(g.plan());
      MobP c = find(m, "rot_king");
      if (!bar && c && c->fight && c->fight->locked) bar = Boss::shown(m, g.player.position) == c && Boss::ticks(*c) == std::vector<float>{0.5f};
      if (!kept && c && c->fight && c->fight->phase == 1) { // a live rebuild in phase 2
        json saved = g.save();
        Game h;
        GodotRng r2(4);
        play(h, r2, rec, true);
        h.load(saved);
        MobP d = find(h.arena->mobs, "rot_king");
        kept = d && d->fight && d->fight->phase == 1 && d->fight->locked == c->fight->locked && d->hp == c->hp;
        h.free_all();
      }
    }
    auto said = [&](const char* w) { return std::any_of(plans.begin(), plans.end(), [&](const std::string& p) { return p.find("Goal: Regicide") == 0 && p.find(w) != std::string::npos; }); };
    check(earned.size() == 1 && said("step out of the marked") && said("hit it in the opening") && said("phase 2 of 2"),
          fmt("boss: the auto-player beats the rot king by its telegraphs and earns \"Regicide\" (/ev/boss_down) at %.0f s, %d knock-outs, %s health lost; its plan says out of the marks and in at the openings (%zu lines)", now, g.arena->life.deaths, g.arena->stats["hurt"].dump().c_str(), plans.size()));
    check(bar && kept, fmt("boss: the bar shows the boss with its phase mark at 0.5 (%s); a live rebuild keeps its phase, health and shut arena (%s)", bar ? "yes" : "no", kept ? "yes" : "no"));
    g.free_all();
  }
  { // the block sandbox: the same boss data waits ahead on the ground, its phases clamp; the dragon is untouched
    std::string was = SandboxWorld::SAVE_DIR;
    SandboxWorld::SAVE_DIR = "";
    json rec = record("minecraft");
    rec["bosses"] = {{"stone_warden", {{"kind", "giant_beetle"}, {"called", "the stone warden"}, {"health", 40}, {"ahead", 8}, {"arena", {{"radius", 10}}},
                                       {"phases", {{{"until", 0.5}, {"attacks", {"slam"}}}, {{"until", 0}, {"attacks", {"slam"}}}}}, {"attacks", {{"slam", mark(2, 1.0f, 3, 1.0f)}}}}}};
    Game g;
    quiet(g, rng);
    g.ready();
    g.load_record(Game::prepare(rec));
    g.box->vox.sync = true;
    g.set_ai(false), g.state = "play", g.load_visible = false;
    MobP c;
    for (int f = 0; f < 600 && !(c = find(g.box->mobs, "stone_warden")); f++) step(g, 1.0f / 60);
    bool ground = c && g.box->vox.solid(floor3(c->p - glm::vec3(0, 0.5f, 0)));
    if (c) g.box->mobs.hurt(c, 35, g.player.position);
    const Json& d = g.box->mobs.kinds["dragon_red"]->k;
    check(c && ground && c->hp == 20 && js(d, "behaviour") == "dragon" && !d.contains("boss"),
          fmt("boss: in the block sandbox the same data puts \"the stone warden\" 8 m ahead on the ground (%s), 35 stops at its half (%.0f); the dragon unchanged", ground ? "yes" : "no", c ? c->hp : -1.0));
    g.free_all();
    SandboxWorld::SAVE_DIR = was;
  }
}

// --sim boss_pic <out.png>: the base on screen (the shut arena, a marked slam winding up, the bar with its phase mark)
int boss_pic(const json& tmpl, const std::string& out) {
  GodotRng rng(5);
  Game g;
  play(g, rng, demo(tmpl, {{"rot_king", rot_king()}}, json::array({put("rot_king", at3(0, -6))})), false);
  g.yaw = 0, g.pitch = -0.3f;
  MobP c;
  for (int f = 0; f < 600; f++) {
    step(g, 1.0f / 60);
    c = find(g.arena->mobs, "rot_king");
    if (f > 30 && c && c->fight && c->wind > 0 && c->wind < 0.6 && c->fight->mark_r > 0) break;
  }
  Target t = target_create(276, 191);
  std::vector<uint8_t> px(276 * 191 * 4);
  tv_frame(g, t, px);
  for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
  stbi_flip_vertically_on_write(1);
  stbi_write_png(out.c_str(), 276, 191, 4, px.data(), 276 * 4);
  printf("%s: locked %d, winding %.2f, mark %.1f\n", out.c_str(), c && c->fight ? (int)c->fight->locked : -1, c ? c->wind : 0.0, c && c->fight ? c->fight->mark_r : 0.0f);
  g.free_all();
  return 0;
}
