// --sim checks for level sections (sections.h), time injected: the test level library/layouts/levels/sections_test.json
// (a board race, a ship stretch, a helper body) played by the auto-player from start to goal, with a live rebuild
// (save, a new Game, load) two seconds into every section; and the human's hold order on the helpers' plate.
#include "sections.h"
#include "achievements.h"
#include "combat.h"
#include "game.h"
#include "pack.h"
#include "race.h"
#include "sandbox.h"
#include "squad.h"
#include "vehicle.h"
#include <map>
#include <set>
using nlohmann::json;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
void sim_achievements(Game& g, json& earned, const double& t);

static constexpr float DT = 1.0f / 60;
static json rec_of(const json& tmpl) {
  return {{"title", "SECTIONS CHECK"}, {"prompt", "sections check"}, {"genre", "Walking sim"}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]},
          {"level_file", "res://library/layouts/levels/sections_test.json"}, {"orbit", json::object()}, {"combat", {{"health", 30}}},
          {"pack", {{"money", 0}, {"money_name", "BOLTS"}}}, {"achievements", json::array()}};
}
static std::map<std::string, int>* g_ev = nullptr;
static void play(Game& g, GodotRng& rng, const json& rec, bool ai) {
  quiet(g, rng), g.ready(), g.ai = ai, g.load_record(Game::prepare(rec));
  g.happened = [](const std::string& e, const std::string& w) { if (g_ev) (*g_ev)[e]++, (*g_ev)[e + " " + w]++; };
  for (int f = 0; f < 600 && g.state != "play"; f++) {
    step(g, DT);
    if (!ai && g.state == "title") g.menu_choose(0);
  }
}

void sections_checks(const json& tmpl) {
  GodotRng rng(31);
  std::map<std::string, int> ev;
  g_ev = &ev;
  json rec = rec_of(tmpl);
  { // off: a record without "sections" has none; the record's achievements gain one per section
    Game g;
    json plain = rec;
    plain.erase("level_file");
    play(g, rng, plain, true);
    json l = Ach::list(Game::prepare(rec).rec);
    check(!g.sect && l.size() == 3 && l[2].value("at", "") == "/ev/section_done/helper_run",
          fmt("sections: off without \"sections\"; the test level's record lists one achievement per section (%zu, last %s)", l.size(), l.size() ? l.back().value("at", "").c_str() : ""));
    g.free_all();
  }
  { // the auto-player plays every section and reaches the goal; each section survives a live rebuild
    auto g = std::make_unique<Game>();
    play(*g, rng, rec, true);
    json earned = json::array();
    double t = 0;
    sim_achievements(*g, earned, t);
    std::map<std::string, std::string> plans;
    std::string rebuilt;
    int was = -1;
    float in_t = 0;
    float health0 = g->arena ? (float)g->arena->life.hp : 0;
    for (int f = 0; f < 60 * 400 && g->wins < 1; f++, t += DT) {
      step(*g, DT);
      if (!g->sect) break;
      int a = g->sect->active;
      in_t = a == was ? in_t + DT : 0, was = a;
      if (a >= 0 && in_t > 3.0f && !plans.count(g->sect->list[a].value("id", ""))) plans[g->sect->list[a].value("id", "")] = g->plan();
      if (a >= 0 && in_t > 2.0f && in_t < 2.0f + DT * 1.5f) { // a live rebuild: the state in the save only
        json j = g->save();
        auto h = std::make_unique<Game>();
        play(*h, rng, rec, true);
        h->load(j);
        std::string k = h->sect ? h->sect->list[a].value("kind", "") : "";
        bool same = h->sect && h->sect->active == a && (k != "race" || (h->race && h->rides->riding >= 0)) && (k != "ship" || h->rides->riding >= 0) &&
                    (k != "helper" || (h->stand < 0.6f && h->squad && h->squad->allies.size() == 2));
        rebuilt += fmt("%s %s; ", k.c_str(), same ? "kept" : "LOST");
        g->free_all(), g = std::move(h);
        Ach::on(*g); // progress so far comes back from its file (no second earning)
        json list = Ach::list(g->rec);
        auto inner = g->happened.sink;
        g->happened = [&earned, &t, list, inner](const std::string& e, const std::string& w) {
          if (inner) inner(e, w);
          if (e == "achievement")
            for (auto& x : list)
              if (x.value("name", "") == w) earned.push_back({{"id", x["id"]}, {"t", t}});
        };
      }
    }
    std::set<std::string> ids;
    for (auto& e : earned) ids.insert(e.value("id", ""));
    int places = ev["section_place 1"] + ev["section_place 2"] + ev["section_place 3"];
    check(ev["section_done board_race"] == 1 && places == 1 && ev["race_start"] >= 1 && plans["board_race"].find("BOARD RACE") != std::string::npos,
          fmt("sections: the board race hands the player to the board with 2 AI riders and back (finished %s); plan \"%s\"", ev["section_place 1"] ? "1st" : ev["section_place 2"] ? "2nd" : ev["section_place 3"] ? "3rd" : "-", plans["board_race"].c_str()));
    check(ev["section_done sky_run"] == 1 && ev["section_target"] == 3 && plans["sky_run"].find("SKY RUN") != std::string::npos,
          fmt("sections: the ship stretch flies the copter through its rings and its nose cannon shoots the 3 targets (%d); plan \"%s\"", ev["section_target"], plans["sky_run"].c_str()));
    check(ev["section_done helper_run"] == 1 && ev["plate_on helper_gate"] == 1 && ev["switch c_gate"] >= 1 && plans["helper_run"].find("helper") != std::string::npos,
          fmt("sections: the helper body crawls under the 1 m gap, its 2 squad helpers hold the plate, it pulls the lever, the hero comes back at the exit; plan \"%s\"", plans["helper_run"].c_str()));
    check(g->wins >= 1 && g->sect && g->sect->done.size() == 3 && g->stand == 1 && g->pack && g->pack->money >= 25 && ids.size() == 3 && rebuilt.find("LOST") == std::string::npos && rebuilt.size() > 10,
          fmt("sections: then the goal (%d wins, %.0f s); money %.0f (rewards), health %d of %.0f kept, %zu of 3 achievements earned; live rebuilds: %s", g->wins, t, g->pack ? g->pack->money : -1.0,
              g->arena ? g->arena->life.hp : -1, health0, ids.size(), rebuilt.c_str()));
    g->free_all();
  }
  { // the human: the hold order on the plate sends the helpers onto it, the door opens
    Game g;
    play(g, rng, rec, false);
    uint8_t keys[512] = {};
    keys[26] = 1; // SDL_SCANCODE_W: the hero walks at the low gap and is stopped by it
    g.keys = keys, g.player.position = glm::vec3(50, 0.1f, -7.5f), g.yaw = 0;
    for (int f = 0; f < 60 * 3; f++) step(g, DT);
    float stopped = g.player.position.z;
    keys[26] = 0, g.keys = nullptr;
    check(stopped > -10 && stopped < -9, fmt("sections: the hero (1.7 m to the mover) is stopped at the 1 m high gap (z %.2f)", stopped));
    g.player.position = glm::vec3(50, 0.1f, -4);
    step(g, DT);
    bool in = g.sect && g.sect->active == 2 && g.stand < 0.6f;
    g.player.position = glm::vec3(53, 0.1f, -15);
    g.squad->give(g, "hold");
    int f = 0;
    for (; f < 60 * 10 && !g.flag("helper_gate"); f++) step(g, DT);
    check(in && g.flag("helper_gate"), fmt("sections: as a human, the hold order on the plate sends the helpers onto it and opens the door (%.1f s)", f / 60.0f));
    g.free_all();
  }
  g_ev = nullptr;
}
