// --sim checks for npc_life_sim (life.h), time injected (rule steps and Clock::advance, never real waiting), plus
// --sim life_pic <out.png>: the starter village with the HUD of the resident near.
#include "life.h"
#include "achievements.h"
#include "clock.h"
#include "game.h"
#include "gl.h"
#include "pack.h"
#include "talk.h"
#include "ui_kit.h"
#include <SDL3/SDL_scancode.h>
#include <stb_image_write.h>
#include <chrono>
#include <filesystem>
using nlohmann::json;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
void tv_frame(Game& g, const Target& target, std::vector<uint8_t>& px); // sim_box.cpp

// a walking sim fixed level (a 70 m floor, start at the middle) with "life" (`life` over game/life.json's defaults)
static json demo(const json& tmpl, const json& life, const json& more = json::object()) {
  json r = {{"title", "LIFE CHECK"}, {"prompt", "life check"}, {"genre", "Walking sim"}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]}, {"start", {0, 0.1, 0}}, {"goal", {0, 0, 60}},
            {"items", {{{"p", {0, -0.25, 0}}, {"s", {70, 0.5, 70}}, {"c", "#557755"}}}}, {"life", life}};
  r.merge_patch(more);
  return r;
}

static void play(Game& g, GodotRng& rng, const json& rec, bool ai, std::vector<std::string>* ev = nullptr) {
  quiet(g, rng);
  g.ready();
  g.ai = ai;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, 1.0f / 60);
  if (!ai) g.menu_choose(0);
  step(g, 1.0f / 60);
  if (ev) g.happened = [ev](const std::string& e, const std::string& w) { ev->push_back(e + " " + w); };
}
static void run(Game& g, double s) { for (int f = 0; f < (int)(s * 60); f++) step(g, 1.0f / 60); }
static LifeState::Person& who(Game& g, const std::string& id) {
  for (auto& p : g.life->people) if (p.id == id) return p;
  return g.life->people.at(0);
}
static bool has(const std::vector<std::string>& ev, const std::string& e) { return std::find(ev.begin(), ev.end(), e) != ev.end(); }
static float flat(glm::vec3 a, glm::vec3 b) { return glm::length(glm::vec2(a.x - b.x, a.z - b.z)); }

void life_checks(const json& tmpl) {
  GodotRng rng(31);
  uint8_t keys[512] = {};
  { // no "life": nothing changes
    Game g;
    json r = demo(tmpl, json::object());
    r.erase("life");
    play(g, rng, r, false);
    bool gift_key = false;
    for (auto& l : g.key_lines()) gift_key = gift_key || l.find("GIVE A GIFT") != std::string::npos;
    check(!g.life && !g.pack && !gift_key && Ach::list(r).size() == Ach::list(demo(tmpl, json::object())).size() - 2,
          "life: a record without \"life\" has no residents, no pack and no gift key; with it the game's list gains Good Neighbour and Thoughtful");
    g.free_all();
  }
  { // the starter village: three people (one moves in later), five objects with their models, gifts in the pack
    Game g;
    play(g, rng, demo(tmpl, json::object()), false);
    LifeState& s = *g.life;
    size_t models = 0;
    for (auto& it : g.level.items) models += it.glb.find("market_stall") != std::string::npos || it.glb.find("campfire") != std::string::npos;
    check(s.people.size() == 3 && s.objects.size() == 5 && models == 2 && who(g, "ana").state == "away" && g.flag("lives_mia") && !g.flag("lives_ana") &&
              g.pack && g.pack->count("flower") == 3 && g.pack->count("pie") == 1 && who(g, "mia").body,
          fmt("life: \"life\": {} is the starter village: %zu people (ANA not here yet), %zu objects, the stall and fire placed, 3 flowers and a pie in the pack", s.people.size(), s.objects.size()));
    g.free_all();
  }
  { // needs fall per game hour; an urgent need sends the resident to the object that fills it, and it fills
    Game g;
    std::vector<std::string> ev;
    json life = {{"hour_s", 1}, {"objects", {{"stall", {{"at", {0, -10}}, {"gives", {{"hunger", 60}}}, {"hours", 1}, {"verb", "EAT"}}}, {"bench", {{"at", {10, 0}}, {"gives", {{"energy", 40}}}, {"verb", "REST"}}}}},
                 {"people", {{"mia", {{"home", {-6, 0}}, {"needs", {{"hunger", {{"start", 10}}}}}}}}}};
    play(g, rng, demo(tmpl, life), false, &ev);
    double h0 = g.life->hours, fun0 = who(g, "mia").need["fun"];
    run(g, 2);
    LifeState::Person& p = who(g, "mia");
    double dh = g.life->hours - h0;
    bool falls = fabs(p.need["fun"] - (fun0 - 5 * dh)) < 0.05 && fabs(dh - 2) < 0.05;
    bool going = p.act == "object" && p.obj == "stall";
    double low = p.need["hunger"], fun2 = p.need["fun"], fed = 0;
    float closest = 99;
    for (int f = 0; f < 60 * 12; f++) {
      step(g, 1.0f / 60);
      if (p.obj == "stall") closest = std::min(closest, flat(p.p, g.life->objects[1].at)), fed = std::max(fed, p.need["hunger"]);
    }
    check(falls && going && has(ev, "npc_act EAT") && fed > low + 20 && closest < 2.3f && !Life::mood_word(g, p).empty(),
          fmt("life: fun falls 5 a game hour (%.1f -> %.1f in %.1f h); hunger %.0f sends MIA to the stall (%.1f m from it), she eats (hunger %.0f), mood %s", fun0, fun2, dh, low,
              closest, fed, Life::mood_word(g, p).c_str()));
    g.free_all();
  }
  { // the schedule hangs off the clock's hours; the path finder takes her round a wall
    Game g;
    std::vector<std::string> ev;
    json full = {{"hunger", {{"start", 95}}}, {"energy", {{"start", 30}}}, {"fun", {{"start", 95}}}, {"social", {{"start", 95}}}};
    json life = {{"objects", json::object()}, {"leave", {{"hours", 0}}},
                 {"people", {{"mia", {{"home", {0, 6}}, {"needs", full},
                                      {"schedule", {{{"from", 8}, {"to", 12}, {"at", {0, -12}}, {"verb", "WORK"}, {"gives", {{"fun", 1}}}}, {{"from", 20}, {"to", 7}, {"at", "home"}, {"verb", "SLEEP"}, {"gives", {{"energy", 14}}}}}}}}}}};
    json more = {{"clock", {{"day_s", 240}, {"start", 3.0 / 24}, {"weather", false}}}};
    json r = demo(tmpl, life, more);
    r["items"].push_back({{"p", {0, 1, -4}}, {"s", {10, 2, 0.4}}, {"c", "#886644"}}); // a wall between home and work
    play(g, rng, r, false, &ev);
    float through = 99;
    for (int f = 0; f < 60 * 20; f++) {
      step(g, 1.0f / 60);
      glm::vec3 q = who(g, "mia").p;
      if (fabsf(q.z + 4) < 0.35f) through = std::min(through, fabsf(q.x));
    }
    LifeState::Person& p = who(g, "mia");
    bool worked = p.verb == "WORK" && flat(p.p, {0, 0, -12}) < 2.3f && p.route.state == 1 && through > 4.9f && has(ev, "npc_act WORK");
    float hour_then = (float)Life::hour(g);
    Clock::advance(g, 20.5 - Life::hour(g));
    run(g, 25);
    double e0 = p.need["energy"];
    run(g, 5);
    check(worked && p.verb == "SLEEP" && flat(p.p, p.home) < 2.3f && p.need["energy"] > e0,
          fmt("life: at %.1f h MIA works at her post round the wall (closest to its middle %.1f m), at %.1f h she sleeps at home (energy %.0f -> %.0f)", hour_then, through, Life::hour(g), e0,
              p.need["energy"]));
    g.free_all();
  }
  { // friendship: E chats once a day, the gift key gives the best liked item, a hated one costs; hearts and friend_up
    Game g;
    std::vector<std::string> ev;
    play(g, rng, demo(tmpl, json::object()), false, &ev);
    g.keys = keys;
    LifeState::Person& m = who(g, "mia");
    auto beside = [&](LifeState::Person& p) { g.player.position = p.p + glm::vec3(1, 0.1f, 0), g.player.velocity = glm::vec3(0); };
    auto press = [&](int code) { beside(m), keys[code] = 1, step(g, 1.0f / 60), keys[code] = 0, step(g, 1.0f / 60); };
    m.act = "idle", m.next_h = 1e9, m.to = m.p; // stands still for the check
    press(SDL_SCANCODE_E);
    double a = m.friend_pts;
    press(SDL_SCANCODE_E);
    double b = m.friend_pts;
    press((SDL_Scancode)Game::dkey("gift"));
    double c = m.friend_pts;
    int pies = g.pack->count("pie");
    press((SDL_Scancode)Game::dkey("gift"));
    Ui::act(g, "gift bo flower");
    LifeState::Person& bo = who(g, "bo");
    check(a == 2 && b == 2 && c == 14 && pies == 0 && m.friend_pts == 14 && Life::hearts(g, m) == 1 && has(ev, "chat mia") && has(ev, "gift mia") && has(ev, "friend_up mia") &&
              bo.friend_pts == 0 && has(ev, "gift bo") && Ui::value(g, "friend:mia") == 14 && Ui::value(g, "hearts:mia") == 1,
          fmt("life: E chats with MIA (+2, not twice a day), BACKSPACE gives her the loved PIE (+12: one heart, friend_up), a second gift the same day does nothing; BO hates the flower (%.0f)", bo.friend_pts));
    g.free_all();
  }
  { // moving in (on a day, or with hearts) and out (unhappy for hours)
    Game g;
    std::vector<std::string> ev;
    json life = {{"hour_s", 0.5}, {"leave", {{"hours", 0}}}};
    play(g, rng, demo(tmpl, life), false, &ev);
    LifeState::Person& ana = who(g, "ana");
    LifeState::Person& bo = who(g, "bo");
    for (auto& [n, v] : bo.need) v = 0;
    bo.spec["leaves"] = {{"below", 15}, {"hours", 2}}; // only BO moves out (the others keep the record's "never")
    bo.spec["needs"] = {{"hunger", {{"decay", 200}}}, {"energy", {{"decay", 200}}}, {"fun", {{"decay", 200}}}, {"social", {{"decay", 200}}}}; // nothing fills him fast enough
    bool away_day1 = false;
    for (int f = 0; f < 60 * 40 && !(ana.state == "home" && bo.state == "gone"); f++) {
      step(g, 1.0f / 60);
      if (Life::day(g) == 1) away_day1 = away_day1 || ana.state == "away";
    }
    check(away_day1 && ana.state == "home" && has(ev, "moved_in ana") && g.flag("lives_ana") && bo.state == "gone" && has(ev, "moved_out bo") && !g.flag("lives_bo") && g.flag("moved_out_bo") &&
              Ui::value(g, "residents") == 2,
          fmt("life: ANA moves in on day 2 (walks in from the edge, day %d now), BO, miserable for 2 game hours, moves out (states %s / %s; %d%d%d%d%d residents %.0f)", Life::day(g), ana.state.c_str(),
              bo.state.c_str(), away_day1, has(ev, "moved_in ana"), g.flag("lives_ana"), has(ev, "moved_out bo"), g.flag("moved_out_bo"), Ui::value(g, "residents")));
    g.free_all();
  }
  { // a resident who is also a talk person: the conversation is where they stand, and it counts as the chat
    Game g;
    std::vector<std::string> ev;
    json more = {{"talk", {{"people", {{"mia", {{"name", "MIA"}, {"at", {0, 0, 0}}, {"start", "hi"}}}}}, {"lines", {{"hi", {{"who", "mia"}, {"text", "Morning!"}}}}}}}};
    play(g, rng, demo(tmpl, json::object(), more), false, &ev);
    run(g, 3);
    LifeState::Person& m = who(g, "mia");
    bool follows = g.talk->people[0].at == m.p;
    Talk::start(g, "hi", "mia");
    step(g, 1.0f / 60);
    check(follows && m.friend_pts == 2 && has(ev, "chat mia"), "life + talk: MIA's talk spot follows her as she walks, and talking with her counts as the day's chat (+2)");
    g.free_all();
  }
  { // a live rebuild keeps friendships, needs and who lives here
    Game g;
    play(g, rng, demo(tmpl, json::object()), false);
    who(g, "mia").friend_pts = 33, who(g, "mia").need["fun"] = 12, who(g, "bo").state = "gone";
    json saved = g.save();
    g.free_all();
    Game h;
    play(h, rng, demo(tmpl, json::object()), false);
    h.load(saved);
    check(who(h, "mia").friend_pts == 33 && who(h, "mia").need["fun"] == 12 && who(h, "bo").state == "gone" && !h.flag("lives_bo"), "life: a live rebuild keeps MIA's friendship and needs and BO gone");
    h.free_all();
  }
  { // the endless world: residents stand on its ground and walk on it
    Game g;
    json r = tmpl;
    r["life"] = json::object();
    play(g, rng, r, false);
    LifeState::Person& m = who(g, "mia");
    glm::vec3 a = m.p;
    run(g, 6);
    float off = fabsf(m.p.y - (float)g.gen.surface(m.p.x, m.p.z));
    check(g.life && off < 0.6f && glm::distance(a, m.p) > 0.5f, fmt("life: in the endless world MIA stands on the ground (%.2f m off) and walks (%.1f m)", off, glm::distance(a, m.p)));
    g.free_all();
  }
  { // the auto-player: walks to a resident, gives what she loves for its achievement, and says so
    Game g;
    std::filesystem::remove(user_file("achievements.json"));
    json r = demo(tmpl, json::object());
    r["achievements"] = {{{"id", "good_neighbour"}, {"name", "Good Neighbour"}, {"at", "/ev/friend_up"}, {"n", 1}, {"plan", "chat with the neighbours and give them things they like"}}};
    play(g, rng, r, true);
    Ach::on(g);
    std::string walking, giving;
    for (int f = 0; f < 60 * 60 && !g.ach->earned.contains("good_neighbour"); f++) {
      step(g, 1.0f / 60);
      std::string p = g.plan();
      if (walking.empty() && p.find("walk to ") != std::string::npos && p.find("give ") != std::string::npos) walking = p;
    }
    check(g.ach->earned.contains("good_neighbour") && g.ach->earned["good_neighbour"]["by"] == "bot" && walking.find("Goal: Good Neighbour") == 0 && g.pack->count("pie") == 0,
          fmt("life: the auto-player walks to a neighbour, gives the loved PIE and earns Good Neighbour (plan: \"%s\")", walking.c_str()));
    g.free_all();
    std::filesystem::remove(user_file("achievements.json"));
  }
}

int life_pic(const json& tmpl, const std::string& out) {
  GodotRng rng(5);
  Game g;
  play(g, rng, demo(tmpl, json::object()), false);
  double most = 0, sum = 0; // the base's rule step on its own: the starter village walking, choosing and asking for paths
  for (int f = 0; f < 600; f++) {
    auto t0 = std::chrono::steady_clock::now();
    Life::tick(g, 1.0f / 60);
    double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
    most = std::max(most, ms), sum += ms;
  }
  printf("life tick: %.3f ms average, %.3f ms most (600 steps, 3 residents)\n", sum / 600, most);
  run(g, 1);
  LifeState::Person& m = who(g, "mia");
  m.act = "idle", m.next_h = 1e9, m.to = m.p, m.friend_pts = 23, m.yaw = 0; // facing the camera (+z)
  g.player.position = m.p + glm::vec3(0, 0.1f, 2.0f);
  g.yaw = 0, g.pitch = -0.25f;
  run(g, 0.5);
  Target t = target_create(276, 191);
  std::vector<uint8_t> px(276 * 191 * 4);
  tv_frame(g, t, px);
  for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
  stbi_flip_vertically_on_write(1);
  stbi_write_png(out.c_str(), 276, 191, 4, px.data(), 276 * 4);
  printf("%s: %s, %s, %d hearts\n", m.name.c_str(), Life::mood_word(g, m).c_str(), m.verb.c_str(), Life::hearts(g, m));
  g.free_all();
  return 0;
}
