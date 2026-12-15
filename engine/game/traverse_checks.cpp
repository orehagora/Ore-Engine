// --sim checks for the traversal base (traverse.h): scripted keys on small fixed levels, the auto-player's map read
// directly, a fight round a wall, and the auto-player crossing the open-air test stretch
// (library/layouts/levels/open_air_traverse_test.json). Time is stepped, never waited for.
#include "traverse.h"
#include "achievements.h"
#include "combat.h"
#include "extras_h.h"
#include "game.h"
#include "library.h"
#include "pieces.h"
#include <SDL3/SDL_scancode.h>
#include <cstring>
#include <filesystem>
#include <set>
using nlohmann::json;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);

static const float DT = 1.0f / 60;
static json box(glm::vec3 p, glm::vec3 s) { return {{"p", {p.x, p.y, p.z}}, {"s", {s.x, s.y, s.z}}, {"c", "#7a7068"}}; }
static json plateau(float z0, float z1, float top = 0, float w = 8) { return box({0, top - 1, (z0 + z1) * 0.5f}, {w, 2, fabsf(z1 - z0)}); } // z0 > z1

void traverse_checks(const json& tmpl) {
  const json mover = {{"speed", 5}, {"jump", 1}, {"gravity", 22}, {"accel", 30}};
  auto level = [&](json items, json trav, json more = json::object()) {
    json r = {{"prompt", "traverse check"}, {"title", "TRAVERSE CHECK"}, {"genre", "Walking sim"}, {"items", items}, {"start", {0, 0.1, 0}},
              {"goal", {0, 0, -1000}}, {"mover", mover}, {"cam", tmpl["cam"]}, {"fp", false}};
    if (!trav.is_null()) r["traverse"] = trav;
    for (auto& [k, v] : more.items()) r[k] = v;
    return r;
  };
  static uint8_t keys[512];
  GodotRng rng(5);
  std::vector<std::string> said;
  auto open = [&](Game& g, const json& rec, bool ai = false) {
    quiet(g, rng);
    said.clear();
    g.happened = [&](const std::string& e, const std::string& w) { said.push_back(e + "/" + w); };
    g.ready(), g.ai = ai;
    if (ai) Ach::on(g);
    g.load_record(Game::prepare(rec));
    for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, DT);
    if (!ai) g.menu_choose(0), step(g, DT);
    for (int f = 0; f < 900 && ai && g.state != "play"; f++) step(g, DT);
    memset(keys, 0, sizeof keys), g.keys = keys, g.yaw = 0, g.pitch = 0; // W walks to -z, D to +x
  };
  auto n_of = [&](const std::string& e) { int n = 0; for (auto& s : said) n += s.rfind(e, 0) == 0; return n; };
  auto run = [&](Game& g, float secs, const std::function<void()>& each = nullptr) { for (int f = 0; f < (int)(secs * 60); f++) { if (each) each(); step(g, DT); } };
  const SDL_Scancode SPACE = SDL_SCANCODE_SPACE;
  json floor = json::array({box({0, -0.25f, 0}, {80, 0.5f, 80})});
  json moves = {{"jumps", 2}, {"glide", {{"fall", 1.5}, {"speed", 6}}}};

  { // off: no "traverse", no base; the old mover's one jump
    Game g;
    open(g, level(floor, json()));
    run(g, 0.3f);
    float y0 = g.player.position.y, top = y0;
    for (int f = 0; f < 70; f++) keys[SPACE] = f < 5 || (f >= 16 && f < 22), step(g, DT), top = std::max(top, g.player.position.y);
    keys[SPACE] = 0;
    check(!g.trav && fabsf(top - y0 - 1.0f) < 0.1f, fmt("traverse: off without \"traverse\" (a second press in the air does nothing: peak %.2f m)", top - y0));
    g.free_all();
  }
  { // double jump and glide (the human's keys), with the standalone air-jump key
    Game g;
    json legacy = moves;
    legacy["jumps"] = 1;
    open(g, level(floor, legacy, {{"air_jump", {{"count", 1}, {"height", 1}}}}));
    run(g, 0.3f);
    float y0 = g.player.position.y, one = y0, two = y0;
    for (int f = 0; f < 70; f++) keys[SPACE] = f < 5, step(g, DT), one = std::max(one, g.player.position.y);
    run(g, 0.3f);
    bool pressed = false;
    for (int f = 0; f < 90; f++) {
      bool again = !pressed && f > 5 && g.player.velocity.y <= 0.5f;
      if (again) pressed = true;
      keys[SPACE] = f < 5 || again, step(g, DT), two = std::max(two, g.player.position.y);
    }
    keys[SPACE] = 0;
    int doubles = n_of("double_jump");
    run(g, 0.5f);
    // glide: jump, jump again at the top, keep it held: the fall is capped and it goes further
    float worst = 0, air = 0;
    pressed = false;
    glm::vec3 from = g.player.position;
    keys[SDL_SCANCODE_W] = 1;
    for (int f = 0; f < 400; f++) {
      if (!pressed && f > 5 && g.player.velocity.y <= 0.5f) pressed = true, keys[SPACE] = 0, step(g, DT);
      keys[SPACE] = f < 5 || pressed;
      step(g, DT);
      if (f > 3 && g.player.on_floor) break;
      air += DT;
      if (pressed) worst = std::min(worst, g.player.velocity.y);
    }
    keys[SDL_SCANCODE_W] = keys[SPACE] = 0;
    float went = glm::length(glm::vec2(g.player.position.x - from.x, g.player.position.z - from.z));
    check(fabsf(one - y0 - 1.0f) < 0.1f && fabsf(two - y0 - 2.0f) < 0.15f && doubles == 1,
          fmt("traverse: a jump rises %.2f m; jumping again at the top rises to %.2f m (one double_jump event)", one - y0, two - y0));
    check(worst >= -1.55f && air > 1.6f && went > 8 && n_of("glide") >= 1,
          fmt("traverse: held after the double jump it glides: fall never over %.2f m/s, %.1f s in the air, %.1f m across", -worst, air, went));
    g.free_all();
  }
  { // falling off: below kill_y back at the last checkpoint passed, health lost
    json t = moves;
    t["kill_y"] = -5, t["fall_damage"] = 3, t["checkpoints"] = {{0, 0, -3}};
    Game g;
    open(g, level(json::array({plateau(5, -5)}), t, {{"start", {0, 0.1, 3}}, {"combat", {{"health", 20}}}}));
    int hp0 = g.arena ? g.arena->life.hp : -1;
    keys[SDL_SCANCODE_W] = 1;
    run(g, 4, [&] { if (g.trav->falls) keys[SDL_SCANCODE_W] = 0; });
    run(g, 0.2f);
    glm::vec3 p = g.player.position;
    check(g.trav && g.trav->falls == 1 && n_of("fell") == 1 && g.arena && g.arena->life.hp == hp0 - 3 && fabsf(p.z + 3) < 0.6f && p.y > -0.2f,
          fmt("traverse: walking off the edge, below kill_y it is back at the checkpoint it passed (%.1f, %.1f, %.1f), health %d -> %d", p.x, p.y, p.z, hp0, g.arena ? g.arena->life.hp : -1));
    g.free_all();
  }
  { // rails: landing on one slides along it at its speed; a jump with D held switches to the next rail; its end throws you off
    json t = moves;
    t["rails"] = {{{"points", {{0, 1, 0}, {0, 1, -20}}}, {"speed", 9}}, {{"points", {{2.7, 1, 0}, {2.7, 1, -30}}}, {"speed", 9}}};
    Game g;
    open(g, level(floor, t, {{"start", {0, 0.1, 6}}}));
    run(g, 0.3f);
    g.player.position = {0, 2, -1}, g.player.velocity = {0, 0, -2};
    float speed = 0, y = 0;
    run(g, 0.6f, [&] { if (g.trav->rail == 0) speed = glm::length(g.player.velocity), y = g.player.position.y; });
    bool caught = g.trav->rail == 0;
    keys[SDL_SCANCODE_D] = 1, keys[SPACE] = 1;
    run(g, 0.1f);
    keys[SPACE] = 0;
    int on1 = -1;
    run(g, 1.0f, [&] { if (g.trav->rail == 1 && on1 < 0) on1 = 1; });
    keys[SDL_SCANCODE_D] = 0;
    float x1 = g.player.position.x;
    run(g, 4);
    check(caught && fabsf(speed - 9) < 0.1f && fabsf(y - 1) < 0.01f && on1 == 1 && fabsf(x1 - 2.7f) < 0.05f && n_of("grind") == 2 && g.trav->rail < 0 && g.player.position.z < -30,
          fmt("traverse: a rail caught the falling body and slid it at %.1f m/s on its line (y %.2f); A/D + jump switched to the next rail (x %.2f, %d grinds); its end threw it off (z %.1f)",
              speed, y, x1, n_of("grind"), g.player.position.z));
    g.free_all();
  }
  { // a moving platform through points carries you
    json items = floor;
    items.push_back({{"kind", "platform"}, {"id", "p1"}, {"p", {0, 0, -3}}, {"path", {{4, 0, 0}, {4, 0, -4}}}, {"speed", 2}, {"wait", 0.5}, {"mode", "loop"}});
    Game g;
    open(g, level(items, moves, {{"start", {0, 1.6, -3}}}));
    const Pieces::Piece* pc = nullptr;
    for (auto& p : g.pieces->list) if (p.id == "p1") pc = &p;
    run(g, 0.4f); // stood on it
    glm::vec3 rel = g.player.position - pc->at, mid(0), end(0);
    float t = 0.4f; // since it was loaded: it waits 0.5 s, then 2 m/s
    run(g, 6, [&] { t += DT; if (fabsf(t - 2.5f) < DT * 0.5f) mid = pc->at; if (pc->s >= 1 && end == glm::vec3(0)) end = pc->at; });
    glm::vec3 now = g.player.position - pc->at;
    check(pc && glm::distance(mid, glm::vec3(4, 0, -3)) < 0.3f && glm::distance(end, glm::vec3(4, 0, -7)) < 0.05f && glm::length(glm::vec2(now.x - rel.x, now.z - rel.z)) < 0.2f,
          fmt("traverse: the platform moves through its path points (at its corner (%.1f, %.1f) at 2.5 s, its end (%.1f, %.1f)) and carries the player standing on it", mid.x, mid.z, end.x, end.z));
    g.free_all();
  }
  { // the auto-player's map: a 2 m opening is open, a ramp is walked, drops are not, gaps get the move that clears them
    json items = json::array({plateau(6, -6, 0, 20), box({-6, 1.3f, -3}, {10, 2.6f, 1}), box({6, 1.3f, -3}, {10, 2.6f, 1}),             // two walls, 2 m between them
                              plateau(-7.5f, -12), plateau(-15, -21), plateau(-27, -37, -2), plateau(-50, -60, -2), plateau(-62, -64) // gaps of 1.5, 3, 6 (2 down) and 12 m
    });
    Game g;
    open(g, level(items, moves));
    Trav& t = *g.trav;
    g.player.position = {0, 0, 4}, t.build(g);
    auto kinds = [&](const std::vector<Trav::Hop>& r) { std::string s; for (auto& h : r) if (h.how != Trav::WALK) s += std::to_string(h.how); return s; };
    auto through = t.path(g, {0, 0, 4}, {0, 0, -5}, false);
    bool gap_open = through.size() > 1 && through.size() < 13;
    for (auto& h : through) if (fabsf(h.at.y + 3) < 0.6f) gap_open &= fabsf(h.at.x) < 1;
    auto walk_only = t.path(g, {0, 0, 4}, {0, 0, -9}, false), hops = t.path(g, {0, 0, 4}, {0, -2, -30}, true);
    bool stopped = walk_only.empty() || glm::length(walk_only.back().at - glm::vec2(0, -9)) > 3; // walking only, it gets no further than the edge
    std::string k = kinds(hops), k2 = kinds(t.path(g, {0, 0, 4}, {0, 0, -63}, true));
    check(gap_open && stopped && k == "123" && k2 == "123",
          fmt("traverse map: a 2 m opening between walls is open (%zu cells through it); walking alone it stops at the drop; over the 1.5, 3 and 6 m (2 m down) gaps it plans jump, double jump, glide (%s) and no move clears the 12 m gap (%s)",
              through.size(), k.c_str(), k2.c_str()));
    json ramp = json::array({plateau(6, -2, -2), plateau(-6, -14, 0), {{"glb", "res://assets/level/kit_ramp_stone/kit_ramp_stone.glb"}, {"p", {0, -2, -4}}, {"scale", 2}}});
    Game h;
    open(h, level(ramp, moves));
    h.player.position = {0, -2, 4}, h.trav->build(h);
    auto up = h.trav->path(h, {0, -2, 4}, {0, 0, -10}, false), wall = h.trav->path(h, {3, -2, 4}, {3, 0, -10}, false);
    float top = up.empty() ? -9 : up.back().y;
    bool flat_walk = !up.empty() && kinds(up).empty() && fabsf(top) < 0.05f;
    bool climbs = false; // a step up of more than a ramp cell's rise: up the face
    for (size_t i = 1; i < wall.size(); i++) climbs |= wall[i].y - wall[i - 1].y > 1.1f;
    check(flat_walk && !climbs,
          fmt("traverse map: it walks up the kit ramp to the plateau 2 m higher (%zu cells, ends at %.2f m) and never up the plateau's 2 m face beside it", up.size(), top));
    g.free_all(), h.free_all();
  }
  { // a fight: the foe behind a wall is reached round it (without the base the auto-player walks into the wall)
    auto fight = [&](bool on) {
      json items = json::array({plateau(30, -30, 0, 60), box({0, 1.3f, -4}, {12, 2.6f, 1})});
      json c = {{"health", 40}, {"hit", {{"damage", 5}, {"reach", 2.2}, {"every", 0.45}}}, {"place", {{{"kind", "zombie"}, {"at", {0, 0.1, -7}}}}}, {"sense", 14}};
      Game g;
      open(g, level(items, on ? json(moves) : json(), {{"combat", c}, {"start", {0, 0.1, 2}}, {"goal", {0, 0, 20}}}), true);
      float best = 1e9f;
      bool dead = false;
      for (int f = 0; f < 60 * 25 && !dead; f++) {
        step(g, DT);
        for (auto& m : g.arena->mobs.live) {
          dead |= m->mode == "dead";
          if (m->mode != "dead") best = std::min(best, glm::length(glm::vec2(m->p.x - g.player.position.x, m->p.z - g.player.position.z)));
        }
      }
      g.free_all();
      return std::make_pair(best, (int)dead);
    };
    auto [near_on, hits_on] = fight(true);
    auto [near_off, hits_off] = fight(false);
    check(near_on < 2.6f && hits_on > 0, fmt("traverse: the fighting auto-player walks round the wall to the foe behind it (came within %.1f m, killed %d; without the base %.1f m, killed %d)", near_on, hits_on, near_off, hits_off));
  }
  { // the open-air test stretch: plateaus, gaps, a ramp, a rail, the moving platform and the swing anchor, by the auto-player
    json r = {{"prompt", "traverse stretch check"}, {"title", "OPEN AIR"}, {"genre", "Walking sim"}, {"level_file", "res://library/layouts/levels/open_air_traverse_test.json"},
              {"mover", mover}, {"cam", tmpl["cam"]}, {"fp", false}, {"combat", {{"health", 30}}}};
    json lv = read_json(res_path("res://library/layouts/levels/open_air_traverse_test.json")).value("level", json::object());
    json ach = trav_achievements({{"traverse", lv.value("traverse", json())}, {"swing", lv.value("swing", json())}}, json::array());
    size_t base = ach.size();
    ach.push_back({{"id", "trav_ride"}, {"name", "Ferry"}, {"at", "/ev/ride"}, {"plan", "ride the moving platform across"}});
    r["achievements"] = ach;
    std::error_code ec;
    std::filesystem::remove(user_file("achievements.json"), ec);
    Game g;
    open(g, r, true);
    std::set<std::string> lines;
    const char* words[] = {"double jump", "glide", "grind the rail", "ride the", "swing on the rope", "run at the edge to jump"};
    int f = 0;
    for (; f < 60 * 300 && g.wins < 1; f++) {
      step(g, DT);
      if (g.state == "play") for (const char* w : words) if (g.plan().find(w) != std::string::npos) lines.insert(w);    }
    std::string got, missing;
    for (auto& [id, e] : g.ach->earned.items()) got += id + " ";
    for (const char* w : words) if (!lines.count(w)) missing += std::string(" '") + w + "'";
    check(base == 4 && g.wins >= 1 && g.ach->earned.size() == ach.size() && n_of("grind") >= 1 && n_of("swing/grab") >= 1 && n_of("ride") >= 1,
          fmt("traverse: the auto-player crosses the open-air stretch to its goal in %.0f s (%d falls), earning all %zu move achievements (%s)", f * DT, g.trav->falls, ach.size(), got.c_str()));
    check(missing.empty(), "traverse: its plan line names each move as it makes it" + (missing.empty() ? std::string("") : ", missing" + missing));
    g.free_all();
    std::filesystem::remove(user_file("achievements.json"), ec);
  }
}
