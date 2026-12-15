// stealth_detection's --sim checks and picture (stealth.h): every part of the base on fixed 60 Hz steps, no real waiting.
#include "stealth.h"
#include "combat.h"
#include "game.h"
#include "gdmath.h"
#include "ps1.h"
#include "sandbox.h"
#include <SDL3/SDL_scancode.h>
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

// The demo: a fixed 60 m floor, `walls` boxes, guards placed by `place`, the record's "stealth" as given.
static json demo(const json& tmpl, const json& place, const json& stealth, const json& walls = json::array()) {
  json items = {{{"p", {0, -0.25, 0}}, {"s", {60, 0.5, 60}}, {"c", "#3a4a3a"}}};
  for (auto& w : walls) items.push_back(w);
  return {{"title", "STEALTH CHECK"}, {"prompt", "stealth check"}, {"genre", "Walking sim"}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]}, {"start", {0, 0.1, 0}},
          {"goal", {0, 0, 28}}, {"items", items}, {"combat", {{"health", 20}, {"hit", {{"damage", 5}, {"reach", 2.2}, {"every", 0.45}}}, {"place", place}}}, {"stealth", stealth}};
}
static json guard(float x, float z, float yaw, json patrol = json()) {
  json p = {{"kind", "zombie"}, {"at", {x, 0.1, z}}, {"yaw", yaw}};
  if (!patrol.is_null()) p["patrol"] = patrol;
  return p;
}
static json wall(float x, float z, float sx, float sz) { return {{"p", {x, 1, z}}, {"s", {sx, 2, sz}}, {"c", "#777777"}}; }
static void play(Game& g, GodotRng& rng, const json& rec, bool ai) {
  quiet(g, rng);
  g.ready();
  g.ai = ai;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, 1.0f / 60);
  if (!ai) g.menu_choose(0);
}
static void run(Game& g, float s) { for (int f = 0; f < (int)(s * 60); f++) step(g, 1.0f / 60); }
static Stealth::Guard* first(Game& g) { return g.stealth && !g.stealth->guards.empty() ? &g.stealth->guards[0] : nullptr; }
static int lvl(Game& g, size_t i = 0) { return g.stealth && g.stealth->guards.size() > i ? g.stealth->guards[i].level : -1; }

void stealth_checks(const json& tmpl) {
  GodotRng rng(23);
  std::map<std::string, int> heard;
  auto ears = [&](Game& g) { heard.clear(), g.happened = [&](const std::string& e, const std::string&) { heard[e]++; }; };
  {
    Game g;
    play(g, rng, demo(tmpl, json::array({guard(0, -6, 0)}), json::object()), false);
    json r = demo(tmpl, json::array(), json::object());
    r.erase("stealth");
    Game h;
    play(h, rng, r, false);
    check(g.stealth && !h.stealth && g.key("takedown") == (SDL_Scancode)Game::dkey("takedown"), "stealth: a record's \"stealth\" turns guards on (takedown on ;); without it nothing changes");
    h.free_all(), g.free_all();
  }
  { // sight cone: a guard 6 m off facing away does not see a still player; turned to face it, it notices, then goes alert
    Game g;
    play(g, rng, demo(tmpl, json::array({guard(0, -6, 180)}), json::object()), false); // yaw 180: facing -z, away
    ears(g);
    run(g, 2);
    bool unseen = lvl(g) == Stealth::CALM && !first(g)->sees;
    first(g)->yaw = first(g)->post = first(g)->base = 0; // now facing +z, the player
    int f = 0;
    for (; f < 600 && lvl(g) != Stealth::SUSPICIOUS; f++) step(g, 1.0f / 60);
    float sus = f / 60.0f;
    for (; f < 1200 && lvl(g) != Stealth::ALERT; f++) step(g, 1.0f / 60);
    check(unseen && sus > 0.05f && sus < 1.5f && lvl(g) == Stealth::ALERT && heard["suspicious"] == 1 && heard["spotted"] == 1,
          fmt("stealth: a guard facing away does not see a still player 6 m behind it; facing it, suspicious after %.2f s, alert after %.2f s (events suspicious %d, spotted %d)", sus, f / 60.0f, heard["suspicious"], heard["spotted"]));
    g.free_all();
  }
  { // light: in a dark zone 8 m in front it is not seen (range 14 x 0.37); lit, it is
    Game g;
    play(g, rng, demo(tmpl, json::array({guard(0, -8, 0)}), {{"zones", {{{"at", {0, 0, 0}}, {"r", 3}, {"light", 0.1}}}}}), false);
    run(g, 2);
    bool dark = lvl(g) == Stealth::CALM && g.stealth->light < 0.2f;
    g.player.position.x = 3.2f, run(g, 0.1f); // just out of the shadow, still 8.6 m in front
    int f = 0;
    for (; f < 300 && lvl(g) == Stealth::CALM; f++) step(g, 1.0f / 60);
    check(dark && lvl(g) != Stealth::CALM && g.stealth->light == 1, fmt("stealth: in a dark zone (light 0.1) 8 m in front of a guard it stays calm; out in the light it notices in %.2f s", f / 60.0f));
    g.free_all();
  }
  { // walls: a wall between blocks sight entirely; the same guard sees round its end
    Game g;
    play(g, rng, demo(tmpl, json::array({guard(0, -6, 0)}), json::object(), json::array({wall(0, -3, 4, 0.5f)})), false);
    run(g, 3);
    bool blocked = lvl(g) == Stealth::CALM && !first(g)->sees;
    g.player.position.x = 5, run(g, 1.5f);
    check(blocked && lvl(g) != Stealth::CALM, fmt("stealth: a wall between the guard and the player blocks its sight (calm after 3 s); stepped past the wall's end it notices (%d)", lvl(g)));
    g.free_all();
  }
  { // hearing: walking 4 m behind it makes it turn and look; creeping there does not; a made noise brings it
    Game g;
    play(g, rng, demo(tmpl, json::array({guard(0, -4, 180)}), json::object()), false); // facing away from the player
    uint8_t keys[512] = {};
    g.keys = keys;
    keys[SDL_SCANCODE_A] = 1, run(g, 0.6f), keys[SDL_SCANCODE_A] = 0; // full speed sideways: noise 6 m
    int walked = lvl(g);
    float yaw = first(g)->yaw;
    run(g, 2);
    Game h;
    play(h, rng, demo(tmpl, json::array({guard(0, -4, 180)}), json::object()), false);
    for (int f = 0; f < 60; f++) h.want = glm::vec3(0.4f, 0, 0), h.player.velocity = glm::vec3(1.5f, 0, 0), h.physics(1.0f / 60), h.process(1.0f / 60, glm::vec3(0)); // creeping (1.5 m/s of 4)
    int crept = lvl(h);
    h.stealth->make_noise(glm::vec3(0, 0, -12), 10);
    run(h, 0.05f);
    check(walked == Stealth::SUSPICIOUS && fabsf(angle_difference(first(g)->yaw, 0)) < 1.0f && crept == Stealth::CALM && lvl(h) == Stealth::SUSPICIOUS && glm::distance(first(h)->last, glm::vec3(0, 0, -12)) < 0.1f,
          fmt("stealth: walking 4 m behind a guard is heard (level %d), it turns to look (yaw %.2f -> %.2f); creeping is not (%d); a made noise 8 m off brings it to look there (%d)", walked, yaw, first(g)->yaw, crept, lvl(h)));
    h.free_all(), g.free_all();
  }
  { // alert -> search -> calm: out of sight behind a wall it searches the last place for "time" s, then is calm on its post again
    Game g;
    play(g, rng, demo(tmpl, json::array({guard(0, -6, 0)}), {{"search", {{"time", 6}}}}, json::array({wall(-8, 0, 0.5f, 24)})), false);
    ears(g);
    int f = 0;
    for (; f < 600 && lvl(g) != Stealth::ALERT; f++) step(g, 1.0f / 60);
    g.player.position = glm::vec3(-12, 0.1f, 0); // behind the wall, out of sight
    g.arena->life.hp = 20;
    for (f = 0; f < 600 && lvl(g) != Stealth::SEARCH; f++) step(g, 1.0f / 60);
    float lost = f / 60.0f;
    for (f = 0; f < 1200 && lvl(g) != Stealth::CALM; f++) step(g, 1.0f / 60);
    check(heard["spotted"] == 1 && heard["search"] == 1 && heard["calm"] == 1 && lost > 1.9f && lost < 2.6f && f / 60.0f > 5.9f && f / 60.0f < 6.6f,
          fmt("stealth: alert, then out of sight it searches after its 2 s memory (%.2f s) where it last saw the player, then is calm again after 6 s (%.2f s)", lost, f / 60.0f));
    g.free_all();
  }
  { // hide spot: 4 m in front of a guard but in a hide spot: unseen; inside its near 1.5 m it sees anyway
    Game g;
    play(g, rng, demo(tmpl, json::array({guard(0, -4, 0)}), {{"hide", {{{"at", {0, 0, 0}}, {"r", 1}}}}}), false);
    run(g, 3);
    bool safe = g.stealth->hidden && lvl(g) == Stealth::CALM;
    first(g)->c.lock()->p = glm::vec3(0, 0.1f, -1.2f), run(g, 0.1f);
    check(safe && lvl(g) == Stealth::ALERT, fmt("stealth: in a hide spot 4 m in front of a guard it stays calm for 3 s; a guard 1.2 m away sees it anyway (%d)", lvl(g)));
    g.free_all();
  }
  { // takedown: H behind a calm guard downs it and leaves a body; from in front nothing; a second guard who sees the body searches
    Game g;
    play(g, rng, demo(tmpl, json::array({guard(0, -1.2f, 180), guard(4, 4, 0), guard(-6, 4, 0)}), json::object()), false);
    ears(g);
    uint8_t keys[512] = {};
    g.keys = keys;
    run(g, 0.2f);
    auto c = first(g)->c.lock();
    keys[(SDL_Scancode)Game::dkey("takedown")] = 1, run(g, 0.05f), keys[(SDL_Scancode)Game::dkey("takedown")] = 0, run(g, 0.05f);
    g.player.position = glm::vec3(12, 0.1f, 8); // out of both other guards' sight
    bool down = c->mode == "dead" && heard["takedown"] == 1 && g.stealth->bodies.size() == 1 && g.arena->stats["takedowns"] == 1 && g.arena->stats["killed"]["zombie"] == 1;
    Stealth::Guard* b = &g.stealth->guards[1];
    b->yaw = b->post = b->base = glm::radians(200.0f); // the second turns to face the body (4.5 m off)
    run(g, 0.5f);
    Game h; // in front of a calm guard (before it has a step to notice): no takedown
    play(h, rng, demo(tmpl, json::array({guard(0, 1.2f, 180)}), json::object()), false);
    bool front = first(h) && first(h)->level == Stealth::CALM && !h.stealth->takedown(h);
    check(down && heard["body_found"] == 1 && g.stealth->guards[1].level == Stealth::SEARCH && g.stealth->guards[2].level == Stealth::CALM && front,
          fmt("stealth: H behind a calm guard takes it down (takedown %d, a body, killed 1); a guard facing the body searches (%d), one facing away is calm (%d); from in front no takedown", heard["takedown"], lvl(g, 1), lvl(g, 2)));
    h.free_all(), g.free_all();
  }
  { // patrol: a guard walks its route point to point (waits at each); the alarm: going alert calls a guard 6 m off to search
    Game g;
    json rec = demo(tmpl, json::array({guard(14, -14, 0, json::array({json{14, -14}, json{20, -14}})), guard(-8, -8, 180), guard(-8, -14, 180)}), json::object());
    play(g, rng, rec, false);
    float out_x = 0;
    for (int f = 0; f < 60 * 14; f++) step(g, 1.0f / 60), out_x = std::max(out_x, g.stealth->guards[0].c.lock()->p.x);
    bool walked = out_x > 19.3f && g.stealth->guards[0].leg >= 2;
    g.player.position = glm::vec3(-8, 0.1f, -12); // 4 m in front of the second guard; 2 m straight behind the third
    for (int f = 0; f < 300 && lvl(g, 1) != Stealth::ALERT; f++) step(g, 1.0f / 60);
    check(walked && lvl(g, 1) == Stealth::ALERT && lvl(g, 2) == Stealth::SEARCH,
          fmt("stealth: a patrolling guard walks its route out to x %.1f and back (legs %zu); the second going alert calls the third to search (%d, %d)", out_x, g.stealth->guards[0].leg, lvl(g, 1), lvl(g, 2)));
    json saved = g.save();
    Game h;
    play(h, rng, rec, false);
    h.load(saved);
    check(h.stealth->guards.size() == 3 && lvl(h, 1) == Stealth::ALERT && lvl(h, 2) == Stealth::SEARCH, "stealth: a live rebuild keeps each guard's level");
    h.free_all(), g.free_all();
  }
  { // the auto-player: sneaks behind a calm guard out of its sight and takes it down, earning "Silent Takedown"; its plan says so
    Game g;
    json rec = demo(tmpl, json::array({guard(0, -10, 180, json::array({json{0, -10}, json{0, -16}}))}), json::object());
    rec["guns"] = {{"carry", {"sidearm"}}, {"ammo", {{"light", 40}}}};
    rec["stances"] = json::object();
    json listed = stealth_achievements(rec, json::array());
    rec["achievements"] = listed; // only this one, so it is the auto-player's goal
    play(g, rng, rec, true);
    json earned = json::array();
    double now = 0;
    sim_achievements(g, earned, now);
    std::set<std::string> plans;
    int spotted = 0;
    for (int f = 0; f < 60 * 60 && earned.empty(); f++) {
      step(g, 1.0f / 60), now = f / 60.0;
      if (f % 15 == 0) plans.insert(g.plan());
      spotted = std::max(spotted, lvl(g));
    }
    auto said = [&](const char* w) { return std::any_of(plans.begin(), plans.end(), [&](const std::string& p) { return p.find("Silent Takedown") != std::string::npos && p.find(w) != std::string::npos; }); };
    check(listed.size() == 1 && earned.size() == 1 && earned[0]["id"] == "silent_takedown" && said("sneak up behind") && g.stealth->takedowns == 1 &&
          g.arena->stats.value("shots", 0) == 0,
          fmt("stealth: the auto-player sneaks up behind a patrolling guard and takes it down without firing, earning \"Silent Takedown\" (/ev/takedown) at %.1f s (worst level seen %d); its plan says so (%zu lines)", now, spotted, plans.size()));
    g.free_all();
  }
  { // block sandbox: the blocks block a guard's sight (one voxel ray); the light is the block light level
    std::string was = SandboxWorld::SAVE_DIR;
    SandboxWorld::SAVE_DIR = "";
    json rec = record("minecraft");
    rec["stealth"] = {{"kinds", {"zombie"}}};
    Game g;
    quiet(g, rng);
    g.ready();
    g.load_record(Game::prepare(rec));
    g.box->vox.sync = true;
    g.set_ai(false), g.state = "play", g.load_visible = false;
    run(g, 1);
    glm::vec3 me = g.player.position;
    auto c = g.box->mobs.spawn("zombie", me + glm::vec3(0, 0, -4));
    Stealth& s = *g.stealth;
    s.guards.push_back({}), s.guards.back().c = c, s.guards.back().yaw = 0; // facing +z, the player
    glm::vec3 eye = g.box->eye();
    bool open = s.sees(g.box->mobs, s.guards.back(), eye, 14);
    int stone = g.box->vox.ids.count("stone") ? g.box->vox.ids.at("stone") : 1;
    for (int y = -1; y <= 3; y++)
      for (int x = -1; x <= 1; x++) g.box->vox.set_block(glm::ivec3(glm::floor(me + glm::vec3((float)x, (float)y, -2))), stone);
    bool shut = !s.sees(g.box->mobs, s.guards.back(), eye, 14);
    check(g.stealth && open && shut && s.light >= 0 && s.light <= 1,
          fmt("stealth: in the block sandbox a guard 4 m off sees the player over open ground (%s) and not through a stone wall (%s); light %.2f from the light level", open ? "yes" : "no", shut ? "yes" : "no", s.light));
    g.free_all();
    SandboxWorld::SAVE_DIR = was;
  }
  { // disguises: a takedown puts on the guard's clothes; a guard facing the player 6 m off stays calm; up close it sees through, the alert blows it
    Game g;
    play(g, rng, demo(tmpl, json::array({guard(0, -1.2f, 180)}), {{"disguise", {{"near", 3}}}}), false);
    ears(g);
    uint8_t keys[512] = {};
    g.keys = keys;
    run(g, 0.2f);
    keys[(SDL_Scancode)Game::dkey("takedown")] = 1, run(g, 0.05f), keys[(SDL_Scancode)Game::dkey("takedown")] = 0, run(g, 0.05f);
    bool on = g.stealth->disguised && heard["disguised"] == 1;
    Game h; // already in disguise, a guard facing the player 6 m off
    play(h, rng, demo(tmpl, json::array({guard(0, -6, 0)}), {{"disguise", {{"near", 3}, {"start", true}}}}), false);
    ears(h);
    run(h, 3);
    bool calm = lvl(h) == Stealth::CALM && h.stealth->disguised;
    h.player.position = glm::vec3(0, 0.1f, -4); // 2 m
    for (int f = 0; f < 300 && lvl(h) != Stealth::ALERT; f++) step(h, 1.0f / 60);
    run(h, 0.1f);
    check(on && calm && lvl(h) == Stealth::ALERT && !h.stealth->disguised && heard["unmasked"] == 1,
          fmt("stealth disguises: a takedown disguises the player (%d); a guard facing it 6 m off stays calm for 3 s (%d); 2 m off it goes alert (%d) and the disguise is blown (unmasked %d)", (int)on, (int)calm, lvl(h), heard["unmasked"]));
    h.free_all(), g.free_all();
  }
}

// --sim stealth_pic <out.png>: two guards, one alert (red mark) and one searching (yellow), a body, the light gem
int stealth_pic(const json& tmpl, const std::string& out) {
  GodotRng rng(5);
  Game g;
  play(g, rng, demo(tmpl, json::array({guard(-2, -6, 0), guard(3, -9, 180), guard(0, -1.2f, 180)}), {{"zones", {{{"at", {0, 0, 0}}, {"r", 2}, {"light", 0.3}}}}}), false);
  g.yaw = 0, g.pitch = -0.25f;
  run(g, 0.2f);
  g.stealth->takedown(g); // the guard just ahead goes down: a body
  for (int f = 0; f < 600 && lvl(g, 0) != Stealth::ALERT; f++) step(g, 1.0f / 60);
  g.stealth->guards[1].level = Stealth::SEARCH; // the far one searching
  run(g, 0.05f);
  Target t = target_create(276, 191);
  std::vector<uint8_t> px(276 * 191 * 4);
  tv_frame(g, t, px);
  for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
  stbi_flip_vertically_on_write(1);
  stbi_write_png(out.c_str(), 276, 191, 4, px.data(), 276 * 4);
  printf("%s: levels %d %d, bodies %zu, light %.2f\n", out.c_str(), lvl(g, 0), lvl(g, 1), g.stealth->bodies.size(), g.stealth->light);
  g.free_all();
  return 0;
}
