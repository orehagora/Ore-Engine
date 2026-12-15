#include "climb_parts.h"
#include "../achievements.h"
#include "../game.h"
#include "library.h"
#include "../pieces.h"
#include "../platformer.h"
#include "../side.h"
#include <SDL3/SDL_scancode.h>
#include <algorithm>
#include <cstring>
#include <filesystem>
#include <functional>

using nlohmann::json;
void check(bool ok, const std::string& what);
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
json record(const std::string& prompt);

void climb_parts_checks(const json& tmpl) {
  const float DT = 1.0f / 60;
  static uint8_t keys[512];
  GodotRng rng(23);
  std::vector<std::string> said;
  auto level = [&](json items, json plat, bool side) {
    json it = json::array({{{"p", {0, -0.25, 0}}, {"s", {60, 0.5, 60}}, {"c", "#7a7068"}}});
    for (auto& i : items) it.push_back(i);
    json mover = tmpl["mover"];
    if (side) mover["lock"] = "z";
    json p = {{"dash", true}};
    for (auto& [k, v] : plat.items()) p[k] = v;
    return json{{"prompt", "climb parts check"}, {"title", "CLIMB PARTS CHECK"}, {"genre", "Walking sim"}, {"items", it}, {"start", {0, 0.1, 0}},
                {"goal", {0, 0, -1000}}, {"mover", mover}, {"cam", tmpl["cam"]}, {"platformer", p}};
  };
  auto open = [&](Game& g, const json& rec, bool ai = false) {
    quiet(g, rng);
    said.clear();
    g.happened = [&](const std::string& e, const std::string&) { said.push_back(e); };
    g.ready(), g.ai = ai;
    if (ai) Ach::on(g);
    g.load_record(Game::prepare(rec));
    for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, DT);
    if (!ai) g.menu_choose(0), step(g, DT);
    memset(keys, 0, sizeof keys), g.keys = keys, g.yaw = 0, g.pitch = 0;
  };
  auto n_of = [&](const char* e) { return (int)std::count(said.begin(), said.end(), std::string(e)); };
  auto heard = [&]() { std::string t; for (auto& e : said) if (e != "dash" && e != "wind") t += e + " "; return t; };
  auto run = [&](Game& g, int frames, const std::function<void(int)>& each = nullptr) { for (int f = 0; f < frames; f++) { if (each) each(f); step(g, DT); } };
  const auto dash = (SDL_Scancode)Game::dkey("dash");
  auto piece = [&](Game& g, const char* is) -> Pieces::Piece* {
    if (g.pieces) for (auto& pc : g.pieces->list) if (pc.is == is) return &pc;
    return nullptr;
  };
  auto visible = [&](Game& g, Pieces::Piece* pc) { return pc && pc->item >= 0 && g.level.items[pc->item].visible; };

  for (bool on : {true, false}) {
    Game g;
    open(g, level(json::array(), {{"dash_aim", on}}, true));
    run(g, 5);
    keys[SDL_SCANCODE_W] = 1, keys[dash] = 1, run(g, 1), keys[dash] = 0;
    float vy = g.player.velocity.y, y0 = g.player.position.y;
    run(g, 8);
    float rose = g.player.position.y - y0;
    keys[SDL_SCANCODE_W] = 0;
    run(g, 26);
    bool aloft = !g.player.on_floor;
    keys[dash] = 1, run(g, 1), keys[dash] = 0;
    int in_air = n_of("dash");
    run(g, 90);
    bool landed = g.player.on_floor;
    keys[dash] = 1, run(g, 1), keys[dash] = 0, run(g, 3);
    int dashes = n_of("dash");
    if (on) check(vy > 10 && rose > 1.2f && n_of("dash_up") == 1 && aloft && in_air == 1 && landed && dashes == 2,
                  fmt("climb: dash_aim on, W + dash in side view dashes straight up (%.1f m/s, %.2f m); landing refills it; a second dash in one air time does nothing (%d dashes)", vy, rose, dashes));
    else check(vy < 1 && rose < 0.2f && n_of("dash_up") == 0,
               fmt("climb: dash_aim off, W + dash stays the old flat dash (%.1f m/s up, %.2f m, no dash_up event)", vy, rose));
    g.free_all();
  }
  for (bool on : {true, false}) {
    Game g;
    json crystal = {{"kind", "refill_crystal"}, {"p", {0, 2.5, -3}}, {"id", "gem"}, {"wait", 1.0}};
    open(g, level(json::array({crystal}), {{"refills", on}}, false));
    run(g, 5);
    Pieces::Piece* pc = piece(g, "refill_crystal");
    bool shown = visible(g, pc);
    g.player.position = {0, 1.5f, -3}, g.player.on_floor = false, g.plat->air_dashes = 1;
    run(g, 1);
    int left = g.plat->air_dashes;
    bool hidden = !visible(g, pc);
    run(g, 70);
    bool back = visible(g, pc);
    if (on) check(pc && shown && left == 0 && hidden && n_of("refill") == 1 && back,
                  fmt("climb: refills on, touching a crystal in the air gives the spent dash back (%d spent after), it hides, and is back after its 1 s wait", left));
    else check(pc && !shown && left == 1 && n_of("refill") == 0,
               fmt("climb: refills off, the crystal does not show and touching it restores nothing (%d spent)", left));
    g.free_all();
  }
  {
    Game g;
    json crystal = {{"kind", "refill_crystal"}, {"p", {0, 2.5, -3}}};
    json rec = level(json::array({crystal}), {{"refills", true}}, false);
    rec["platformer"]["dash"] = false;
    open(g, rec);
    run(g, 5);
    Pieces::Piece* pc = piece(g, "refill_crystal");
    g.player.position = {0, 1.5f, -3}, g.player.on_floor = false, g.plat->air_dashes = 1;
    run(g, 2);
    check(pc && !visible(g, pc) && n_of("refill") == 0, "climb: refills switched on but dash off: the crystal switches off with it (hidden, no refill)");
    bool listed = false;
    for (auto& e : Ach::list(rec)) if (e.value("id", "") == "plat_refill") listed = true;
    check(!listed, "climb: refills on but dash off: the refill achievement is not listed");
    g.free_all();
  }
  for (bool on : {true, false}) {
    Game g;
    json bump = {{"kind", "bumper"}, {"p", {0, 1.0, -3}}, {"id", "bop"}};
    open(g, level(json::array({bump}), {{"bumpers", on}}, false));
    run(g, 5);
    g.player.position = {0, 0.0f, -2.4f}, g.plat->air_dashes = 1;
    run(g, 1);
    float speed = glm::length(g.player.velocity);
    bool away = g.player.velocity.z > 2;
    if (on) check(speed > 8 && away && n_of("bumper") == 1 && g.plat->air_dashes == 0,
                  fmt("climb: bumpers on, touching one throws the body away from it at %.1f m/s and restores the dash", speed));
    else check(speed < 3 && n_of("bumper") == 0 && !visible(g, piece(g, "bumper")),
               fmt("climb: bumpers off, touching it does nothing (%.1f m/s) and it does not show", speed));
    g.free_all();
  }
  for (bool on : {true, false}) {
    Game g;
    json zone = {{"kind", "wind_zone"}, {"p", {0, 2, -3}}, {"size", {30, 4, 4}}, {"push", {4, 0, 0}}};
    open(g, level(json::array({zone}), {{"wind", on}}, false));
    g.player.position = {0, 0.05f, -3};
    run(g, 5);
    float x0 = g.player.position.x;
    run(g, 60);
    float moved = g.player.position.x - x0;
    if (on) check(moved > 3.5f && moved < 4.5f && n_of("wind") == 1, fmt("climb: wind on, standing in a zone pushing 4 m/s carries the body %.2f m in 1 s", moved));
    else check(fabsf(moved) < 0.05f && n_of("wind") == 0, fmt("climb: wind off, the zone does nothing (%.2f m)", moved));
    g.free_all();
  }
  for (bool on : {true, false}) {
    Game g;
    json block = {{"kind", "crush_block"}, {"p", {0, 0, -3}}, {"to", {0, 0, -6}}, {"id", "slab"}};
    open(g, level(json::array({block}), {{"crush", on}}, false));
    g.player.position = {0, 0.05f, -12.5f};
    run(g, 5);
    Pieces::Piece* pc = nullptr;
    if (g.pieces) for (auto& q : g.pieces->list) if (q.kind == "crush_block") pc = &q;
    run(g, 40);
    float out = pc ? pc->s : -1;
    g.player.position = {0, 0.05f, 6};
    run(g, 360);
    float back = pc ? pc->s : -1;
    if (on) check(pc && out >= 1 && n_of("crush") == 1 && back == 0, fmt("climb: crush on, standing in a crush block's line makes it slam its 6 m in under 0.7 s (%.2f of the way) and return after (%.2f)", out, back));
    else check(pc && out == 0 && n_of("crush") == 0, fmt("climb: crush off, the block stays a still block (%.2f of the way)", out));
    g.free_all();
  }
  for (bool on : {true, false}) {
    Game g;
    json feather = {{"kind", "feather"}, {"p", {0, 2.5, -3}}, {"id", "plume"}};
    open(g, level(json::array({feather}), {{"feather", on}}, true));
    run(g, 5);
    g.player.position = {0, 1.5f, -3}, g.player.on_floor = false;
    run(g, 1);
    bool flying = g.plat->move == "feather";
    float y0 = g.player.position.y;
    keys[SDL_SCANCODE_W] = 1, run(g, 30), keys[SDL_SCANCODE_W] = 0;
    float rose = g.player.position.y - y0;
    run(g, 150);
    bool ended = g.plat->move != "feather";
    if (on) check(flying && rose > 2.0f && ended && n_of("feather") == 1, fmt("climb: feather on, touching it gives a steered flight (W rose %.2f m in 0.5 s, no gravity) that ends after its 2 s", rose));
    else check(!flying && rose < 0 && n_of("feather") == 0 && !visible(g, piece(g, "feather")), fmt("climb: feather off, touching it does nothing (%.2f m, falls) and it does not show", rose));
    g.free_all();
  }
  for (bool on : {true, false}) {
    Game g;
    json items = json::array({{{"kind", "state_switch"}, {"p", {0, 0, -6}}, {"id", "flip"}},
                              {{"kind", "state_block"}, {"p", {5, 0, 0}}, {"id", "hot"}},
                              {{"kind", "state_block"}, {"p", {-5, 0, 0}}, {"when", false}, {"id", "cold"}}});
    open(g, level(items, {{"room_state", on}}, false));
    run(g, 5);
    Pieces::Piece *hot = nullptr, *cold = nullptr;
    if (g.pieces) for (auto& q : g.pieces->list) { if (q.id == "hot") hot = &q; if (q.id == "cold") cold = &q; }
    auto solid = [&](Pieces::Piece* q) { return q && q->solid >= 0 && g.level.solids[q->solid].centre.y > -100; };
    bool before = !solid(hot) && solid(cold) && !visible(g, hot) && visible(g, cold);
    g.player.position = {0, 0.05f, -5.2f};
    run(g, 10);
    bool after = solid(hot) && !solid(cold) && visible(g, hot) && !visible(g, cold);
    if (on) check(before && after && n_of("room_state") == 1, "climb: room_state on, walking into the room switch flips the room: the hot block appears and is solid, the cold one goes");
    else check(solid(hot) && solid(cold) && visible(g, hot) && visible(g, cold) && n_of("room_state") == 0, "climb: room_state off, both blocks just stay put and nothing flips");
    g.free_all();
  }
  {
    json items = json::array({{{"kind", "refill_crystal"}, {"p", {0, 2.2, -6}}, {"wait", 1.0}},
                              {{"kind", "bumper"}, {"p", {6, 0.6, 0}}},
                              {{"kind", "wind_zone"}, {"p", {-8, 2, 0}}, {"size", {4, 4, 4}}, {"push", {0, 0, 3}}},
                              {{"kind", "crush_block"}, {"p", {14, 0, 0}}, {"to", {0, 0, 6}}},
                              {{"kind", "feather"}, {"p", {-6, 0.8, -8}}},
                              {{"kind", "state_switch"}, {"p", {0, 0, 10}}},
                              {{"kind", "state_block"}, {"p", {20, 0, 20}}}});
    json ach = json::array();
    for (const char* ev : {"dash_up", "refill", "bumper", "wind", "crush", "feather", "room_state"}) ach.push_back({{"id", std::string("c_") + ev}, {"name", ev}, {"at", std::string("/ev/") + ev}, {"plan", ev}});
    json rec = level(items, {{"dash_aim", true}, {"refills", true}, {"bumpers", true}, {"wind", true}, {"crush", true}, {"feather", true}, {"room_state", true}}, false);
    rec["achievements"] = ach, rec["prompt"] = "climb parts bot check";
    std::error_code ec;
    std::filesystem::remove(user_file("achievements.json"), ec);
    Game g;
    open(g, rec, true);
    std::string plans;
    int f = 0;
    auto all_in = [&]() { if (!g.ach) return false; for (auto& a : ach) if (!g.ach->earned.contains(a["id"].get<std::string>())) return false; return true; };
    for (; f < 60 * 120 && !all_in(); f++) {
      step(g, DT);
      if (f % 30 == 0 && g.plat && !g.plat->doing.empty() && plans.find(g.plat->doing) == std::string::npos) plans += g.plat->doing + "; ";
    }
    std::string got;
    if (g.ach) for (auto& [id, e] : g.ach->earned.items()) got += id + " ";
    check(all_in(), fmt("climb: the auto-player earns up-dash, refill, bumper, wind, crush, feather and room flip by itself in %.0f s (%s), saying: %s", f * DT, got.c_str(), plans.c_str()));
    g.free_all();
    std::filesystem::remove(user_file("achievements.json"), ec);
  }
  const auto key = [](const char* a) { return (SDL_Scancode)Game::dkey(a); };
  const auto jump = key("jump"), grab = key("grab");
  for (bool on : {true, false}) {
    Game g;
    json block = {{"kind", "dream_block"}, {"p", {4, 1.5, 0}}, {"solid", {3, 3, 2}}, {"id", "dream"}};
    open(g, level(json::array({block}), {{"dream_blocks", on}, {"dash_aim", true}}, true));
    run(g, 5);
    Pieces::Piece* pc = piece(g, "dream_block");
    bool solid = pc && pc->solid >= 0 && g.level.solids[pc->solid].centre.y > -100;
    g.player.position = {1.8f, 2.0f, 0}, g.player.velocity = glm::vec3(0), g.player.on_floor = false, g.plat->air_dashes = 0;
    keys[SDL_SCANCODE_D] = 1, keys[dash] = 1, run(g, 1), keys[dash] = 0;
    int back = -1;
    bool aloft = false;
    std::string was = g.plat->move;
    run(g, 40, [&](int) { if (was == "dream" && g.plat->move.empty()) back = g.plat->air_dashes, aloft = !g.player.on_floor; was = g.plat->move; });
    float x = g.player.position.x;
    keys[SDL_SCANCODE_D] = 0;
    if (on) {
      g.player.position = {0, 0.05f, 0}, g.player.velocity = glm::vec3(0);
      run(g, 30);
      keys[SDL_SCANCODE_D] = 1, run(g, 60), keys[SDL_SCANCODE_D] = 0;
      float walked = g.player.position.x;
      g.plat->move = "", g.player.position = {4, 2, 0}, g.player.velocity = glm::vec3(0);
      run(g, 2);
      check(solid && x > 5.8f && n_of("dream") == 1 && back == 0 && aloft && walked < 2.3f && n_of("died") == 1,
            fmt("climb: dream_blocks on, a dash carries the body straight through the block (x %.1f, out of its far side at 5.5) and gives the dash back in the air on exit; walking into it is blocked at x %.2f; inside it without a dash kills", x, walked));
    } else check(!solid && n_of("dream") == 0 && pc,
                 fmt("climb: dream_blocks off, the block has no solid, is not drawn and a dash just flies on (x %.1f, no dream event)", x));
    g.free_all();
  }
  for (bool on : {true, false}) {
    Game g;
    json wall = {{"p", {3, 2, 0}}, {"s", {1, 4, 2}}, {"c", "#776655"}};
    open(g, level(json::array({wall}), {{"grip", on}, {"wall_jump", true}, {"wall_slide", 2}}, true));
    run(g, 5);
    g.player.position = {2.1f, 0.05f, 0};
    run(g, 5);
    bool listed = false;
    for (auto& l : g.key_lines()) if (l.find("GRAB A WALL") != std::string::npos) listed = true;
    float y0 = g.player.position.y;
    keys[SDL_SCANCODE_D] = 1, keys[grab] = 1, keys[SDL_SCANCODE_W] = 1, run(g, 20);
    float rose = g.player.position.y - y0, used = g.plat->num("grip_max") - g.plat->grip;
    bool holding = g.plat->move == "grip";
    keys[SDL_SCANCODE_W] = 0, run(g, 2);
    float y1 = g.player.position.y;
    run(g, 30);
    bool still = fabsf(g.player.position.y - y1) < 0.05f;
    keys[jump] = 1, run(g, 1), keys[jump] = 0;
    run(g, 10);
    int climb_jumps = n_of("climb_jump");
    run(g, 40);
    g.plat->grip = 5;
    float y2 = g.player.position.y;
    run(g, 60);
    bool tired = g.plat->tired && n_of("grip_low") >= 1, slid = g.player.position.y < y2 - 0.3f;
    keys[grab] = 0, run(g, 90);
    bool full = g.player.on_floor && g.plat->grip == g.plat->num("grip_max");
    float top = 0;
    keys[grab] = 1, keys[SDL_SCANCODE_W] = 1, run(g, 120, [&](int) { top = std::max(top, g.player.position.y); });
    keys[grab] = 0, keys[SDL_SCANCODE_W] = 0, keys[SDL_SCANCODE_D] = 0;
    g.player.position = {2.1f, 2.0f, 0}, g.player.velocity = glm::vec3(0), g.player.on_floor = false;
    keys[SDL_SCANCODE_D] = 1, run(g, 6), keys[SDL_SCANCODE_D] = 0, keys[SDL_SCANCODE_A] = 1, keys[jump] = 1, run(g, 1), keys[jump] = 0, run(g, 5), keys[SDL_SCANCODE_A] = 0;
    int kicks = n_of("wall_jump");
    if (on) check(listed && holding && rose > 0.8f && used > 0 && still && climb_jumps == 1 && tired && slid && full && top > 3.9f && n_of("grip_hop") == 1 && kicks == 1,
                  fmt("climb: grip on, Z on a wall holds it, W climbs (%.2f m in 0.33 s, %.0f grip used), still holds, a neutral jump is a climb jump, low grip flags tired and slides off, the ground refills it, climbing on hops over the top (y %.2f), a jump away kicks off [%d%d%d%d%d%d%d %s]", rose, used, top, listed, holding, still, climb_jumps, tired, slid, full, heard().c_str()));
    else check(!listed && !holding && rose < 0.2f && n_of("grip") == 0 && n_of("grip_hop") == 0 && kicks == 1,
               fmt("climb: grip off, Z is not a key and holding it at the wall does nothing (%.2f m); the wall jump still works", rose));
    g.free_all();
  }
  auto chapter = [&](bool respawn, bool camera) {
    json rows = json::array();
    for (int r = 0; r < 7; r++) rows.push_back("            ");
    rows.push_back("############");
    json a = {{"id", "a"}, {"at", {0, 0}}, {"rows", rows}, {"entry", {{"edge", "start"}, {"at", {1, 6}}}}, {"exit", {{"edge", "right"}, {"span", {3, 6}}}}};
    json b = {{"id", "b"}, {"at", {12, 0}}, {"rows", rows}, {"entry", {{"edge", "left"}, {"at", {1, 6}}}}, {"flag", {10, 6}}, {"exit", {{"edge", "flag"}}},
              {"pieces", {{{"kind", "refill_crystal"}, {"at", {5, 4}}, {"id", "gem"}}, {{"kind", "hazard"}, {"at", {7, 6}}, {"id", "spikes"}}}}};
    json rec = level(json::array(), {{"room_respawn", respawn}, {"room_camera", camera}, {"refills", true}}, true);
    rec["items"] = json::array(), rec["side"] = {{"cam", {{"distance", 8}}}}, rec["chapter"] = {{"room_size", {12, 8}}, {"rooms", {a, b}}};
    rec.erase("goal");
    return rec;
  };
  for (bool on : {true, false}) {
    Game g;
    open(g, chapter(on, true));
    run(g, 5);
    keys[SDL_SCANCODE_D] = 1;
    run(g, 240, [&](int) { if (g.player.position.x > 14.5f) keys[SDL_SCANCODE_D] = 0; });
    keys[SDL_SCANCODE_D] = 0;
    Pieces::Piece* gem = piece(g, "refill_crystal");
    if (gem) gem->on = true, gem->t = 99, g.level.items[gem->item].visible = false;
    int entered = n_of("room_enter");
    g.player.position = {19.5f, 1.05f, 0}, g.player.velocity = glm::vec3(0);
    int frames = 0;
    run(g, 60, [&](int f) { if (!frames && n_of("room_respawn") == 1) frames = f; });
    glm::vec3 at = g.player.position;
    if (on) check(entered == 2 && n_of("died") == 1 && frames > 0 && frames <= 30 && fabsf(at.x - 13.5f) < 0.3f && gem && !gem->on && visible(g, gem),
                  fmt("climb: room_respawn on, walking into room b sets its entry as the respawn; spikes there kill and put the body back at b's entry (x %.1f) in %d frames with b's crystal back [%d %d %s]", at.x, frames, entered, gem ? (int)gem->on : -1, heard().c_str()));
    else check(entered == 0 && n_of("room_respawn") == 0 && at.x < 3,
               fmt("climb: room_respawn off, no rooms are tracked and the spikes send the body to the chapter start as before (x %.1f)", at.x));
    g.free_all();
  }
  for (bool on : {true, false}) {
    Game g;
    open(g, chapter(true, on));
    run(g, 5);
    keys[SDL_SCANCODE_D] = 1;
    float seen = -1;
    run(g, 240, [&](int) {
      if (g.player.position.x > 14.5f) keys[SDL_SCANCODE_D] = 0;
      if (seen < 0 && g.side && g.player.position.x > 12.3f) seen = 0;
      if (seen >= 0 && seen < 1 && g.side && g.side->cam.x - g.side->half_view().x >= 11.99f) seen = 1 + g.side->cam.x;
    });
    keys[SDL_SCANCODE_D] = 0;
    size_t rooms = g.side ? g.side->rooms.size() : 99;
    if (on) check(rooms == 2 && seen > 1, fmt("climb: room_camera on, the chapter's two rooms frame the camera and crossing into room b cuts the view into it (left edge at x %.2f) [%.2f %.2f %.2f %s]", seen > 1 ? seen - 1 - g.side->half_view().x : -1.0f, g.side ? g.side->cam.x : -1.0f, g.side ? g.side->half_view().x : -1.0f, g.player.position.x, heard().c_str()));
    else check(rooms == 0, "climb: room_camera off, the chapter's rooms are not camera rooms; the side camera follows as before");
    g.free_all();
  }
  for (bool on : {true, false}) {
    Game g;
    json zone = {{"kind", "wind_zone"}, {"p", {0, 2, 0}}, {"size", {8, 4, 2}}, {"push", {6, 0, 0}}};
    open(g, level(json::array({zone}), {{"wind", on}}, true));
    run(g, 5);
    int n = ClimbParts::streaks(g);
    if (on) check(n >= 3, fmt("climb: wind on, the zone draws %d streaks drifting its way", n));
    else check(n == 0, "climb: wind off, no streaks are drawn");
    g.free_all();
  }
  for (bool on : {true, false}) {
    Game g;
    json items = json::array({{{"p", {-2.5, 2, 0}}, {"s", {1, 4, 2}}, {"c", "#776655"}},
                              {{"kind", "crush_block"}, {"p", {3, 0, 0}}, {"to", {-4.5, 0, 0}}, {"id", "slab"}}});
    open(g, level(items, {{"crush", on}}, true));
    g.player.position = {-1.6f, 0.05f, 0};
    run(g, 120);
    if (on) check(n_of("crush") == 1 && n_of("died") == 1, fmt("climb: crush on, a crush block slamming the body against a wall kills it [%.2f %s]", g.player.position.x, heard().c_str()));
    else check(n_of("crush") == 0 && n_of("died") == 0, "climb: crush off, the block stays still and nothing dies");
    g.free_all();
  }
  {
    Game g;
    json items = json::array({{{"kind", "refill_crystal"}, {"p", {0, 1, -3}}}, {{"kind", "bumper"}, {"p", {3, 1, 0}}}, {{"kind", "feather"}, {"p", {-3, 1, 0}}},
                              {{"kind", "dream_block"}, {"p", {0, 0, 4}}}, {{"kind", "crush_block"}, {"p", {6, 0, 0}}}, {{"kind", "wind_zone"}, {"p", {-6, 2, 0}}}});
    json rec = level(items, json::object(), false);
    rec.erase("platformer");
    open(g, rec);
    run(g, 5);
    int shown = 0, kept = 0;
    for (auto& it : g.level.items) shown += it.visible && it.glb.find("crystal") != std::string::npos;
    if (g.pieces) for (auto& pc : g.pieces->list) kept += ClimbParts::needs_plat(pc.kind);
    check(shown == 0 && kept == 0 && ClimbParts::streaks(g) == 0,
          fmt("climb: a record with crystals, bumpers, feathers, dream, crush blocks and wind but no platformer hides them and makes no solids (%d shown, %d kept)", shown, kept));
    g.free_all();
  }
  for (bool on : {true, false}) {
    Game g;
    open(g, level(json::array(), {{"dash_freeze", on ? 0.05 : 0.0}}, true));
    run(g, 5);
    g.player.position = {0, 3, 0}, g.player.on_floor = false;
    keys[SDL_SCANCODE_D] = 1, keys[dash] = 1, run(g, 1), keys[dash] = 0;
    float x0 = g.player.position.x;
    run(g, 2);
    float early = g.player.position.x - x0;
    run(g, 8);
    float later = g.player.position.x - x0;
    keys[SDL_SCANCODE_D] = 0;
    if (on) check(early < 0.01f && later > 1.0f, fmt("climb: dash_freeze on, the dash holds still for its 0.05 s (%.2f m) then goes (%.2f m)", early, later));
    else check(early > 0.3f, fmt("climb: dash_freeze off, the dash goes at once (%.2f m in 2 steps)", early));
    g.free_all();
  }
  {
    json items = json::array({{{"kind", "dream_block"}, {"p", {0, 0, -6}}, {"solid", {3, 3, 2}}},
                              {{"p", {6, 2, 0}}, {"s", {1, 4, 30}}, {"c", "#776655"}}});
    json ach = json::array();
    for (const char* ev : {"dream", "grip_hop"}) ach.push_back({{"id", std::string("c_") + ev}, {"name", ev}, {"at", std::string("/ev/") + ev}, {"plan", ev}});
    json rec = level(items, {{"dream_blocks", true}, {"grip", true}}, false);
    rec["achievements"] = ach, rec["prompt"] = "climb parts dream bot check";
    std::error_code ec;
    std::filesystem::remove(user_file("achievements.json"), ec);
    Game g;
    open(g, rec, true);
    std::string plans;
    int f = 0;
    auto all_in = [&]() { if (!g.ach) return false; for (auto& a : ach) if (!g.ach->earned.contains(a["id"].get<std::string>())) return false; return true; };
    for (; f < 60 * 60 && !all_in(); f++) {
      step(g, DT);
      if (f % 30 == 0 && g.plat && !g.plat->doing.empty() && plans.find(g.plat->doing) == std::string::npos) plans += g.plat->doing + "; ";
    }
    std::string got;
    if (g.ach) for (auto& [id, e] : g.ach->earned.items()) got += id + " ";
    check(all_in(), fmt("climb: the auto-player dashes through a dream block and climbs a wall with its grip by itself in %.0f s, saying: %s [%s| %.1f %.1f %.1f %s %.0f]", f * DT, plans.c_str(), got.c_str(), g.player.position.x, g.player.position.y, g.player.position.z, g.plat ? g.plat->move.c_str() : "", g.plat ? g.plat->grip : -1.0f));
    g.free_all();
    std::filesystem::remove(user_file("achievements.json"), ec);
  }
}

int climb_route(const json& tmpl, const std::string& chapter) {
  const float DT = 1.0f / 60;
  static uint8_t keys[512];
  GodotRng rng(29);
  json f = read_json(chapter), rec = {{"genre", "Walking sim"}, {"items", json::array()}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]}};
  if (f.is_object()) {
    for (const char* part : {"record", "level"})
      if (f.contains(part) && f[part].is_object())
        for (auto& [k, v] : f[part].items())
          if (rec.contains(k) && rec[k].is_object() && v.is_object()) rec[k].merge_patch(v);
          else rec[k] = v;
    if (f.contains("chapter")) rec["chapter"] = f["chapter"];
    rec["prompt"] = "climb route " + chapter, rec["title"] = "CLIMB ROUTE";
    rec.erase("goal"), rec.erase("achievements");
  } else rec = record(chapter);
  if (!rec.value("platformer", json::object()).value("room_respawn", false)) return printf("RESULT FAIL %s has no platformer.room_respawn (no rooms to play)\n", chapter.c_str()), 1;
  auto open = [&](Game& g, const json& r, bool ai) {
    quiet(g, rng);
    g.ready(), g.ai = ai;
    g.load_record(Game::prepare(r));
    for (int n = 0; n < 200 && g.state == "loading"; n++) step(g, DT);
    if (!ai) g.menu_choose(0), step(g, DT);
    memset(keys, 0, sizeof keys), g.keys = keys, g.yaw = 0, g.pitch = 0;
  };
  {
    json t = rec;
    t.erase("chapter"), t.erase("keys"), t["side"].erase("tiles"), t["side"].erase("rooms"), t["side"].erase("bounds");
    t["platformer"]["room_respawn"] = false, t["platformer"].erase("rooms");
    t["items"] = json::array({{{"p", {50, -0.5, 0}}, {"s", {200, 1, 2}}, {"c", "#7a7068"}}, {{"p", {-2.5, 10, 0}}, {"s", {1, 20, 2}}, {"c", "#7a7068"}}});
    t["start"] = {0, 0.05, 0};
    const auto k = [](const char* a) { return (SDL_Scancode)Game::dkey(a); };
    const auto jump = k("jump"), dash = k("dash"), grab = k("grab");
    Game g;
    auto run = [&](int n, const std::function<bool()>& stop = nullptr) { for (int i = 0; i < n; i++) { step(g, DT); if (stop && stop()) return i; } return n; };
    auto reset = [&](float x) { memset(keys, 0, sizeof keys), g.player.position = {x, 0.05f, 0}, g.player.velocity = glm::vec3(0); run(20); };
    open(g, t, false);
    reset(5);
    float top = 0;
    keys[jump] = 1, run(90, [&] { top = std::max(top, g.player.position.y); return false; }), keys[jump] = 0;
    float high = top;
    reset(5);
    keys[SDL_SCANCODE_D] = 1, run(40);
    float x0 = g.player.position.x;
    keys[jump] = 1, run(2), run(200, [&] { return g.player.on_floor; }), keys[jump] = 0;
    float across = g.player.position.x - x0;
    reset(5);
    keys[SDL_SCANCODE_D] = 1, run(40);
    x0 = g.player.position.x;
    keys[jump] = 1, run(2), run(100, [&] { return g.player.velocity.y < 1.0f; }), keys[dash] = 1, run(1), keys[dash] = 0, run(300, [&] { return g.player.on_floor; }), keys[jump] = 0;
    float across_dash = g.player.position.x - x0;
    reset(5);
    top = 0;
    keys[jump] = 1, run(2), run(100, [&] { return g.player.velocity.y < 1.0f; }), keys[SDL_SCANCODE_W] = 1, keys[dash] = 1, run(1), keys[dash] = 0;
    run(120, [&] { top = std::max(top, g.player.position.y); return false; }), keys[jump] = 0, keys[SDL_SCANCODE_W] = 0;
    float high_dash = top;
    reset(-1.65f);
    keys[SDL_SCANCODE_A] = 1, keys[jump] = 1, run(2), run(100, [&] { return g.player.velocity.y < 0; }), keys[jump] = 0, run(1);
    float kick_y = g.player.position.y, kick_x = g.player.position.x;
    keys[SDL_SCANCODE_A] = 0, keys[SDL_SCANCODE_D] = 1, keys[jump] = 1, run(1);
    top = kick_y;
    float away = 0;
    run(120, [&] { top = std::max(top, g.player.position.y); if (g.player.position.y >= kick_y) away = g.player.position.x - kick_x; return g.player.on_floor; });
    keys[jump] = 0, keys[SDL_SCANCODE_D] = 0;
    float wall_rise = top - kick_y;
    reset(-1.65f);
    keys[SDL_SCANCODE_A] = 1, keys[grab] = 1, keys[SDL_SCANCODE_W] = 1;
    top = 0;
    run(600, [&] { top = std::max(top, g.player.position.y); return g.plat && g.plat->grip <= 0; });
    float climbed = top;
    printf("REACH flat jump: %.2f m high, %.2f m across at full run; jump then dash ahead: %.2f m across; jump then dash up: %.2f m high; one wall jump: %.2f m up and %.2f m out; climb on a full grip from the floor: %.2f m\n",
           high, across, across_dash, high_dash, wall_rise, away, climbed);
    g.free_all();
  }
  Game g;
  std::string room = "", plan;
  int deaths = 0, all_deaths = 0;
  float t = 0, since = 0;
  bool won = false;
  std::vector<std::string> said;
  quiet(g, rng);
  g.happened = [&](const std::string& e, const std::string& w) {
    if (e == "died") deaths++, all_deaths++, printf("  died (%s)\n", w.c_str());
    if (e == "win") won = true;
    if (e == "room_enter") {
      if (!room.empty()) printf("ROOM %s %.1f s %d deaths\n", room.c_str(), since, deaths);
      room = w, since = 0, deaths = 0;
    }
  };
  g.ready(), g.ai = true;
  g.load_record(Game::prepare(rec));
  for (int n = 0; n < 200 && g.state == "loading"; n++) step(g, DT);
  const float limit = rec.value("chapter", json::object()).value("route_limit", 120.0f);
  for (; !won && since < limit; t += DT, since += DT) {
    step(g, DT);
    if (g.plat && !g.plat->doing.empty() && g.plat->doing != plan) plan = g.plat->doing, printf("  plan: %s\n", plan.c_str());
    if (fmodf(since + DT * 0.5f, 2.0f) < DT && g.plat)
      printf("  %.0f s: at (%.1f, %.1f) moving (%.1f, %.1f) move '%s' step %d stage %d grip %.0f\n", t, g.player.position.x, g.player.position.y, g.player.velocity.x, g.player.velocity.y,
             g.plat->move.c_str(), g.plat->leg + 1, g.plat->stage, g.plat->grip);
  }
  if (won) printf("ROOM %s %.1f s %d deaths\nRESULT PASS reached the flag in %.1f s with %d deaths\n", room.c_str(), since, deaths, t, all_deaths);
  else printf("RESULT FAIL stuck in room %s for %.0f s (%d deaths), last plan: %s\n", room.c_str(), since, deaths, plan.c_str());
  g.free_all();
  return won ? 0 : 1;
}
