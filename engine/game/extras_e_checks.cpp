// --sim extras_e_checks: each mechanic of extras_e.h loaded alone (its one record key over a flat 60 m floor) and watched in a
// running game: the effect on the body, the world, the flags and the events, then the auto-player earning it. Time is stepped.
#include "extras_e.h"
#include "combat.h"
#include "game.h"
#include "physics.h"
#include "ui_kit.h"
#include "vehicle.h"
#include <SDL3/SDL_scancode.h>
#include <memory>
using nlohmann::json;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
json record(const std::string& prompt);

static const float DT = 1.0f / 60;
static uint8_t g_keys[512];
struct ExtrasERun {
  GodotRng rng{11};
  Game g;
  std::vector<std::pair<std::string, std::string>> ev;
  int n(const std::string& e, const std::string& w = "") const { int c = 0; for (auto& [a, b] : ev) c += a == e && (w.empty() || b == w); return c; }
  void go(float secs) { for (int i = 0, k = (int)lroundf(secs * 60); i < k; i++) step(g, DT); }
};
static json demo(const json& extra) {
  json t = record("endless walking simulator through meadows, forests and ruins");
  json r = {{"title", "EXTRAS E"}, {"prompt", "extras e check"}, {"genre", "Walking sim"}, {"mover", t["mover"]}, {"cam", t["cam"]}, {"start", {0, 0.1, 0}},
            {"sky", "#86b4e0"}, {"items", {{{"p", {0, -0.25, 0}}, {"s", {60, 0.5, 60}}, {"c", "#556655"}}}}};
  for (auto& [k, v] : extra.items()) r[k] = v;
  return r;
}
static std::unique_ptr<ExtrasERun> open(const json& extra, bool ai) {
  auto r = std::make_unique<ExtrasERun>();
  ExtrasERun* p = r.get();
  Game& g = r->g;
  quiet(g, r->rng);
  g.happened = [p](const std::string& e, const std::string& w) { p->ev.push_back({e, w}); };
  g.ready();
  g.ai = false;
  std::fill(g_keys, g_keys + 512, 0);
  g.keys = g_keys;
  g.load_record(Game::prepare(demo(extra)));
  for (int f = 0; f < 300 && g.state != "title"; f++) step(g, DT);
  g.menu_choose(0);
  for (int f = 0; f < 60; f++) step(g, DT);
  g.set_ai(ai);
  return r;
}
static float flat(glm::vec3 a, glm::vec3 b) { return glm::length(glm::vec2(a.x - b.x, a.z - b.z)); }
static void at(Game& g, float x, float z) { g.player.position = glm::vec3(x, 0.1f, z), g.player.velocity = glm::vec3(0); }
static void press(int sc, bool on) { g_keys[sc] = on; }
static void tap(ExtrasERun& r, int sc) { press(sc, true), r.go(0.1f), press(sc, false), r.go(0.1f); }

void extras_e_checks() {
  { // practice bots: passive, come back when knocked down
    json cb = {{"health", 20}, {"hit", {{"damage", 5}, {"reach", 2.2}, {"every", 0.45}}}};
    json zom = cb;
    zom["place"] = json::array({{{"kind", "zombie"}, {"at", {1.2, 0.1, 0}}}});
    auto ctl = open({{"combat", zom}}, false);
    ctl->go(4);
    auto r = open({{"combat", cb}, {"practice", {{"bots", 3}, {"kind", "zombie"}, {"ring", 1.2}}}}, false);
    r->go(4);
    int live = 0;
    for (auto& c : r->g.arena->mobs.live) live += c->name == "zombie";
    check(r->g.xe && live >= 3 && r->g.arena->life.hp == 20 && ctl->g.arena->life.hp < 20, fmt("practice: 3 zombies 1.2 m away leave health at %d of 20 in 4 s; the same zombie placed without the key took it to %d", r->g.arena->life.hp, ctl->g.arena->life.hp));
    for (auto& c : r->g.arena->mobs.live) if (c->name == "zombie") { r->g.arena->mobs.hurt(c, 999, glm::vec3(0, 0, 5)); break; }
    r->go(2);
    int live2 = 0;
    for (auto& c : r->g.arena->mobs.live) live2 += c->name == "zombie";
    check(r->n("practice_respawn") >= 1 && live2 >= 3, fmt("practice: a knocked-down bot stands up again (respawn events %d, bots %d)", r->n("practice_respawn"), live2));
  }
  { // bonus stage: the door, the timer, the pickups, back out
    json b = {{"at", {0, -6}}, {"stage", {30, 0}}, {"time", 10}, {"pickups", 4}, {"reward", {{"item", "coin"}, {"n", 2}}}};
    auto r = open({{"bonus_stage", b}}, true);
    float reach_x = 0;
    for (int i = 0; i < 60 * 40 && !r->n("bonus_done"); i++) step(r->g, DT), reach_x = std::max(reach_x, r->g.player.position.x);
    check(r->n("bonus_start") == 1 && reach_x > 25 && r->n("bonus_pickup") == 4 && r->n("bonus_done", "4") == 1 && r->g.player.position.x < 8 && Ui::value(r->g, "coin") == 8 && r->g.flag("bonus_done"),
          fmt("bonus stage: the auto-player went through the door (reached x %.0f), took %d of 4 pickups, was put back at x %.1f with coin %.0f", reach_x, r->n("bonus_pickup"), r->g.player.position.x, Ui::value(r->g, "coin")));
    auto h = open({{"bonus_stage", b}}, false);
    at(h->g, 0, -6);
    h->go(11);
    check(h->n("bonus_start") == 1 && h->n("bonus_done", "0") == 1 && flat(h->g.player.position, glm::vec3(0, 0, -3)) < 1, "bonus stage: a human who takes nothing is put back out when the 10 s are up, with 0");
  }
  { // end-of-level tally on the win event
    auto r = open({{"goal", {0, 0.1, -10}}, {"level_tally", {{"time_par", 60}, {"per_sec", 10}}}}, false);
    at(r->g, 0, -10);
    r->go(1);
    double sc = Ui::value(r->g, "score");
    check(r->g.state == "win" && r->n("tally") == 1 && sc > 450 && sc <= 600, fmt("level tally: the win adds a time bonus to the score (%.0f of 600 for the seconds under par), tally event %d", sc, r->n("tally")));
  }
  { // code lock: the note first, the panel, a wrong code, the right one
    json lock = {{"id", "vault"}, {"code", "2580"}, {"at", {0, -4}}, {"note_at", {8, 0}}, {"opens", "vault_open"}};
    auto h = open({{"code_locks", json::array({lock})}}, false);
    at(h->g, 0, -4);
    tap(*h, SDL_SCANCODE_E);
    bool panel = h->g.ui && h->g.ui->panels.size() == 1;
    for (int d : {1, 1, 1, 1}) h->g.ui->panels.back().pick(h->g, d);
    bool wrong = h->n("wrong_code") == 1 && !h->g.flag("vault_open");
    for (int d : {2, 5, 8, 0}) h->g.ui->panels.back().pick(h->g, d);
    check(panel && wrong && h->g.flag("vault_open") && h->n("unlocked") == 1 && h->g.ui->panels.empty(), "code lock: E opens the digits panel, 1111 is wrong, 2580 sets its flag and closes the panel");
    auto r = open({{"code_locks", json::array({lock})}}, true);
    r->go(40);
    check(r->n("code_found") == 1 && r->g.flag("vault_open") && r->n("unlocked") == 1, "code lock: the auto-player finds the note, then walks to the lock and enters the code from it");
    std::string plan;
    auto p = open({{"code_locks", json::array({lock})}}, true);
    p->go(1);
    plan = p->g.plan();
    check(plan.find("note") != std::string::npos, "code lock: its plan names the note first: " + plan);
  }
  { // hacking terminal
    json t = {{"id", "term"}, {"at", {0, -4}}, {"len", 4}, {"time", 6}, {"opens", "term_open"}};
    auto r = open({{"hacking", json::array({t})}}, true);
    r->go(25);
    check(r->n("hacked") == 1 && r->g.flag("term_open"), "hacking: the auto-player matches the four arrows in order and the terminal opens");
    auto h = open({{"hacking", json::array({t})}}, false);
    at(h->g, 0, -4);
    tap(*h, SDL_SCANCODE_E);
    h->go(7);
    check(h->n("hack_failed") == 1 && h->g.ui->panels.empty() && !h->g.flag("term_open"), "hacking: out of time (6 s) the panel closes, hack_failed, the terminal stays shut");
  }
  { // lockpicking
    json t = {{"id", "chest"}, {"at", {0, -4}}, {"pins", 3}, {"sweet", 0.2}, {"opens", "chest_open"}};
    auto r = open({{"lockpicking", json::array({t})}}, true);
    r->go(40);
    check(r->n("picked") == 1 && r->g.flag("chest_open") && r->n("pick_broke") == 0, "lockpicking: the auto-player turns the pick only inside the sweet spot, 3 pins, nothing broken, the chest opens");
    auto h = open({{"lockpicking", json::array({t})}}, false);
    at(h->g, 0, -4);
    tap(*h, SDL_SCANCODE_E);
    h->g.xe->terms[0].pos = 0.0f;
    h->g.ui->panels.back().pick(h->g, 0);
    check(h->n("pick_broke") == 1 && h->g.ui->panels.empty() && !h->g.flag("chest_open"), "lockpicking: turning off the sweet spot breaks the pick and closes the lock");
  }
  { // nested mini game
    json t = {{"id", "arcade"}, {"at", {0, -4}}, {"taps", 8}, {"time", 5}, {"opens", "arcade_won"}, {"reward", {{"item", "token"}, {"n", 3}}}};
    auto r = open({{"nested_games", json::array({t})}}, true);
    r->go(20);
    check(r->n("nested_won") == 1 && r->g.flag("arcade_won") && Ui::value(r->g, "token") == 3, "nested game: the auto-player taps 8 times inside 5 s, the result flag is set and the reward given");
    auto h = open({{"nested_games", json::array({t})}}, false);
    at(h->g, 0, -4);
    tap(*h, SDL_SCANCODE_E);
    h->go(6);
    check(h->n("nested_lost") == 1 && !h->g.flag("arcade_won") && h->g.ui->panels.empty(), "nested game: no taps in 5 s is a loss, back to the level");
  }
  { // light beams and a turnable mirror: cells of 2 m; a "\" mirror sends the beam +z (misses), "/" sends it -z into the target
    json b = {{"id", "ray"}, {"from", {0, -4}}, {"dir", 0}, {"mirrors", json::array({{{"at", {6, -4}}, {"slash", false}}})}, {"target", {6, -12}}, {"opens", "ray_open"}};
    auto h = open({{"beams", json::array({b})}}, false);
    h->go(0.2f);
    bool before = h->g.flag("ray_open");
    at(h->g, 5, -4);
    tap(*h, SDL_SCANCODE_E);
    h->go(0.2f);
    check(!before && h->g.flag("ray_open") && h->n("beam_lit") == 1, "light beams: the target is dark; E at the mirror turns it and the beam reaches the target (flag on)");
    auto r = open({{"beams", json::array({b})}}, true);
    r->go(15);
    check(r->g.flag("ray_open"), "light beams: the auto-player works out which mirror to turn and turns it");
  }
  { // pressure plates: you, a ball, and held or stay-on
    json p = {{"at", {0, -3}}, {"r", 1.2}, {"id", "p1"}, {"opens", "door_a"}}, q = {{"at", {5, -3}}, {"r", 1.2}, {"id", "p2"}, {"opens", "door_b"}, {"hold", false}};
    auto h = open({{"plates", json::array({p, q})}}, false);
    h->go(0.2f);
    bool off = !h->g.flag("door_a");
    at(h->g, 0, -3), h->go(0.2f);
    bool on = h->g.flag("door_a");
    at(h->g, 5, -3), h->go(0.2f), at(h->g, 0, 0), h->go(0.2f);
    check(off && on && !h->g.flag("door_a") && h->g.flag("door_b") && h->n("plate_on") == 2 && h->n("plate_off") == 1, "plates: held plate is on only while you stand on it; a stay-on plate keeps its flag after you leave");
    auto b = open({{"plates", json::array({p})}, {"physics", {{"relative", true}, {"bodies", json::array({{{"id", "ball"}, {"kind", "ball"}, {"at", {0, 0.4, -3}}}})}}}}, false);
    b->go(0.5f);
    check(b->g.flag("door_a"), "plates: a physics ball resting on a plate holds it down (you stand elsewhere)");
    auto r = open({{"plates", json::array({p})}}, true);
    r->go(8);
    check(r->n("plate_on", "p1") >= 1, "plates: the auto-player walks onto the plate");
  }
  { // directional influence: the knock bends towards the held key
    json cb = {{"health", 20}};
    auto drift = [&](bool on, bool hold) {
      json extra = {{"combat", cb}};
      if (on) extra["dir_influence"] = {{"window", 0.6}, {"push", 6}, {"share", 0.5}};
      auto r = open(extra, false);
      r->go(0.5f);
      at(r->g, 0, 0);
      press(SDL_SCANCODE_W, hold);
      r->g.arena->life.hurt(3, glm::vec3(-5, 0.1f, 0)); // from the west: knocked east
      r->go(0.6f);
      press(SDL_SCANCODE_W, false);
      return r->g.player.position;
    };
    bool r_di = true;
    glm::vec3 a = drift(true, true), b = drift(true, false), c = drift(false, true), d = drift(false, false);
    check(c.z - a.z > 0.2f && fabsf(b.z - d.z) < 0.05f && r_di, fmt("dir influence: knocked east, holding forward with it on carries the body %.2f m further forward than plain walking (z %.2f v %.2f); no key, no change (%.2f v %.2f)", c.z - a.z, a.z, c.z, b.z, d.z));
  }
  { // tilt board
    auto r = open({{"tilt", {{"max", 0.35}, {"goal", {4, -3}}}}}, false);
    r->go(1);
    float rest = r->g.phys->bodies[0].p.x;
    press((SDL_Scancode)Game::dkey("lean_right"), true);
    r->go(1.5f);
    press((SDL_Scancode)Game::dkey("lean_right"), false);
    float moved = r->g.phys->bodies[0].p.x - rest;
    check(fabsf(rest) < 0.1f && moved > 0.8f, fmt("tilt: a level board holds the ball still (x %.2f); leaning right 1.5 s rolls it %.2f m", rest, moved));
    auto b = open({{"tilt", {{"max", 0.35}, {"goal", {4, -3}}}}}, true);
    b->go(25);
    check(b->n("tilt_goal") == 1 && b->g.flag("tilt_goal"), "tilt: the auto-player leans the board to roll the ball into the hole");
  }
  { // hover craft
    auto r = open({{"hover_craft", {{"at", {3, 0}}, {"height", 1.1}}}}, false);
    bool made = r->g.rides && r->g.rides->list.size() == 1 && r->g.rides->list[0].kind == "hover";
    if (made) {
      r->g.rides->enter(r->g, 0);
      press(SDL_SCANCODE_W, true);
      r->go(1.5f);
      press(SDL_SCANCODE_W, false);
      const Ride& v = r->g.rides->list[0];
      check(made && flat(v.pos, glm::vec3(3, 0, 0)) > 6 && fabsf(v.pos.y - 1.1f) < 0.15f, fmt("hover craft: driven 1.5 s it went %.1f m at %.2f m over the floor", flat(v.pos, glm::vec3(3, 0, 0)), v.pos.y));
    } else check(false, "hover craft: the ride was not made");
  }
  { // pinball: a bumper kicks the ball away, a flipper on F, the auto-player flips
    json B = {{"bumpers", json::array({{{"at", {0, -3}}, {"r", 0.8}, {"kick", 6}}})}, {"flippers", json::array({{{"at", {6, -3}}, {"reach", 1.2}, {"kick", 9}, {"dir", {0, -1}}}})}};
    auto r = open({{"pinball", B}}, false);
    r->go(0.5f);
    check(r->n("bumper") >= 1 && Ui::value(r->g, "score") >= 100 && glm::length(r->g.phys->bodies[0].v) > 2, fmt("pinball: the ball dropped on the bumper is kicked (speed %.1f m/s, score %.0f)", glm::length(r->g.phys->bodies[0].v), Ui::value(r->g, "score")));
    PBody& ball = r->g.phys->bodies[0];
    for (int i = 0; i < 45; ++i) {
      ball.p = glm::vec3(0, 0.4f, -3);
      ball.v = glm::vec3(0);
      r->g.xe->tick(r->g, 1.0f / 60);
    }
    check(r->n("bumper") <= 2, "pinball: held bumper contact does not repeat the score or sound event");
    ball.p = glm::vec3(6, 0.4f, -3.3f), ball.v = glm::vec3(0);
    r->g.phys->wake(ball);
    press(SDL_SCANCODE_F, true);
    r->go(0.1f);
    press(SDL_SCANCODE_F, false);
    check(r->n("flipped") >= 1 && ball.v.z < -3, fmt("pinball: F with the ball on the flipper kicks it up the table (v.z %.1f)", ball.v.z));
    auto b = open({{"pinball", B}}, true);
    PBody& bb = b->g.phys->bodies[0];
    bb.p = glm::vec3(6, 0.4f, -3.3f), bb.v = glm::vec3(0);
    b->g.phys->wake(bb);
    b->go(0.3f);
    check(b->n("flipped") >= 1, "pinball: the auto-player flips by itself when the ball is on the flipper");
  }
  { // slingshot: pull length sets the speed; the auto-player aims at a target
    auto shot = [&](float hold) {
      auto r = open({{"slingshot", {{"speed", 18}, {"lift", 1}, {"ball_at", {0, -1.5}}}}}, false);
      r->g.yaw = 0;
      press((SDL_Scancode)Game::dkey("heavy"), true);
      r->go(hold);
      press((SDL_Scancode)Game::dkey("heavy"), false);
      r->go(1.0f);
      return -r->g.phys->bodies[0].p.z;
    };
    float lo = shot(0.3f), hi = shot(1.0f);
    check(hi > lo + 2 && hi > 6, fmt("slingshot: a short pull sends the ball %.1f m, a full pull %.1f m", lo, hi));
    auto b = open({{"slingshot", {{"speed", 18}, {"lift", 1}, {"ball_at", {0, -1.5}}, {"target", {0, -9}}}}}, true);
    b->go(6);
    check(b->n("sling_fired") >= 1 && b->n("sling_hit") == 1, "slingshot: the auto-player pulls back and lets go at the target, and hits it");
  }
}
