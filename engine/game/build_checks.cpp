// --sim checks for base grid_build_mode (build.h), on demo records made here (never the real library), and the
// --sim build_pic shot. Time is injected: every step is 1/60 s, nothing waits on the clock.
#include "build.h"
#include "achievements.h"
#include "combat.h"
#include "economy.h"
#include "game.h"
#include "gl.h"
#include "pack.h"
#include "progress.h"
#include "ps1.h"
#include <chrono>
#include <set>
#include <stb_image_write.h>
using nlohmann::json;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
void sim_achievements(Game& g, json& earned, const double& t);
void tv_frame(Game& g, const Target& target, std::vector<uint8_t>& px); // sim_box.cpp

static const float DT = 1.0f / 60;

// A fixed level: a 40 m floor (top at y 0), a wall east of the start, a crate, two grazing creatures that find paths;
// a 2 m grid, a wallet of 100, the build kinds: road (a row), house (2 x 2), shed (2 x 1, turns), wall.
static json demo(const json& mover, const json& more = json::object()) {
  json r = {{"title", "BUILD CHECK"}, {"prompt", "build check"}, {"genre", "Walking sim"}, {"mover", mover}, {"start", {0, 0.1, 0}},
            {"items", {{{"p", {0, -0.25, 0}}, {"s", {40, 0.5, 40}}, {"c", "#556655"}}, {{"p", {6, 1, 0}}, {"s", {1, 2, 8}}, {"c", "#888888"}},
                       {{"glb", "res://assets/level/crate/crate.glb"}, {"p", {-9, 0, -9}}}}},
            {"combat", {{"health", 20}, {"place", {{{"kind", "goat"}, {"at", {-12, 0.1, 12}}}, {{"kind", "goat"}, {"at", {12, 0.1, 12}}}}}}},
            {"nav", {{"kinds", "all"}}},
            {"cursor", {{"camera", {{"pitch", 60}, {"dist", 22}}}, {"grid", 2}}},
            {"pack", {{"money", 100}}},
            {"build", {{"kinds", {"road", "house", {{"id", "shed"}, {"called", "SHED"}, {"model", "res://assets/level/house_small/house_small.glb"}, {"size", {2, 1}}, {"h", 2}, {"cost", {{"money", 5}}}}, "wall"}}}}};
  for (auto& [k, v] : more.items()) r[k] = v;
  return r;
}

static void play(Game& g, GodotRng& rng, const json& rec, bool ai) {
  quiet(g, rng);
  g.ready();
  g.ai = ai;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, DT);
  if (!ai) g.menu_choose(0);
  for (int f = 0; f < 600 && g.state != "play"; f++) step(g, DT);
}

static glm::vec2 px_of(Game& g, glm::ivec2 cell, glm::vec2 in = glm::vec2(0.5f)) { // a pixel over a point inside a cell
  BuildState& s = *g.build;
  glm::vec2 p = s.origin + (glm::vec2(cell) + in) * s.cell;
  return Cursor::screen(g, glm::vec3(p.x, 0, p.y));
}
static void mouse(Game& g, glm::vec2 at, uint32_t b) { Cursor::input(g, at, b, 0, g.cursor->w, g.cursor->h), step(g, DT); }
static void click(Game& g, glm::vec2 at, uint32_t bit = 1) { mouse(g, at, bit), mouse(g, at, 0); }
static void tap(Game& g, uint8_t* keys, const char* action) { keys[g.key(action)] = 1, step(g, DT), keys[g.key(action)] = 0, step(g, DT); }
static int tool_to(Game& g, uint8_t* keys, const std::string& id) {
  for (int i = 0; i < 10 && (g.build->tool < 0 || g.build->kinds[g.build->tool].id != id); i++) tap(g, keys, "build_next");
  return g.build->tool;
}

void build_checks(const json& tmpl) {
  GodotRng rng(17);
  const json& mover = tmpl["mover"];
  { // no "build", or "build" without a cursor: nothing changes
    Game a, b;
    play(a, rng, demo(mover, {{"build", nullptr}}), false);
    json r = demo(mover);
    r.erase("cursor");
    play(b, rng, r, false);
    check(!a.build && a.cursor && !b.build && b.fp, "build: a record without \"build\" has no build mode; \"build\" without a cursor is off too (old records unchanged)");
    a.free_all(), b.free_all();
  }
  Game g; // the human
  play(g, rng, demo(mover), false);
  uint8_t keys[512] = {};
  g.keys = keys;
  BuildState& s = *g.build;
  std::vector<std::string> heard;
  auto was = g.happened.sink;
  g.happened = [&](const std::string& e, const std::string& w) { if (was) was(e, w); if (e == "built" || e == "removed" || e == "rotated") heard.push_back(e + ":" + w); };
  {
    bool none = s.tool < 0;
    int house = tool_to(g, keys, "house");
    mouse(g, px_of(g, {-2, 2}, {0.3f, 0.3f}), 0), step(g, DT); // hover: the ghost there, green
    bool ghost = s.ghost.size() == 1 && s.ghost[0] == glm::ivec2(-2, 2) && s.fits;
    size_t solids = g.level.solids.size();
    int changes = g.arena->mobs.nav.changes;
    click(g, px_of(g, {-2, 2}, {0.3f, 0.3f}));
    bool built = s.list.size() == 1 && s.list[0].kind == house && s.list[0].cell == glm::ivec2(-2, 2) && g.pack->money == 90 && g.level.solids.size() == solids + 1;
    const Solid& w = g.level.solids.back();
    bool box = glm::distance(w.centre, glm::vec3(-2, 1.5f, 6)) < 0.01f && glm::distance(w.size, glm::vec3(4, 3, 4)) < 0.01f;
    check(none && house >= 0 && ghost && built && box && g.arena->mobs.nav.changes > changes && g.cursor->sel.empty() && !heard.empty() && heard.back() == "built:house",
          fmt("build: \"]\" takes the house tool; its ghost sits on the cell under the pointer (fits); a click places a 2 x 2 house there for 10 (money %.0f), a 4 x 3 x 4 solid (%.1f, %.1f, %.1f), "
              "tells the path finder (%d -> %d) and the stream (built:house); the cursor selects nothing", g.pack->money, w.centre.x, w.centre.y, w.centre.z, changes, g.arena->mobs.nav.changes));
  }
  { // what does not fit: a taken cell, the level's wall, the money (and the ghost turns red with the reason)
    std::string taken = Build::fits(g, s.tool, {-1, 3}, 0), wall = Build::fits(g, s.tool, {2, -1}, 0), open = Build::fits(g, s.tool, {-6, -2}, 0);
    double m = g.pack->money;
    g.pack->money = 3;
    std::string poor = Build::fits(g, s.tool, {-6, -2}, 0);
    mouse(g, px_of(g, {-1, 3}), 0), step(g, DT);
    bool red = !s.fits && s.why.find("taken") == 0;
    click(g, px_of(g, {-1, 3}));
    g.pack->money = m;
    check(taken == "taken by a house" && wall == "something is in the way" && open.empty() && poor == "needs more money" && red && s.list.size() == 1,
          fmt("build: a taken cell (\"%s\"), the level's wall (\"%s\") and too little money (\"%s\") do not fit, an open cell does; the ghost goes red with why and a click there places nothing", taken.c_str(), wall.c_str(), poor.c_str()));
  }
  { // turning: the 2 x 1 shed placed after a quarter turn takes 1 x 2 cells
    tool_to(g, keys, "shed");
    tap(g, keys, "build_rotate");
    click(g, px_of(g, {-6, -2}));
    bool turned = s.rot == 1 && s.list.size() == 2 && s.list[1].rot == 1 && Build::fits(g, s.tool, {-6, -1}, 0) == "taken by a shed" && Build::fits(g, s.tool, {-5, -2}, 0).empty();
    check(turned && std::count(heard.begin(), heard.end(), "rotated:shed") == 1, "build: \"\\\" turns the tool a quarter; the 2 x 1 shed placed turned takes the cells (-6,-2) and (-6,-1), not (-5,-2)");
  }
  { // a road dragged along five cells: a row of five, one paid for each, not solid; across z the wall turns along it
    tool_to(g, keys, "road");
    double m = g.pack->money;
    size_t solids = g.level.solids.size();
    mouse(g, px_of(g, {-3, -5}), 1), mouse(g, px_of(g, {-1, -5}), 1), step(g, DT); // the ghost follows the hover of the step before
    bool row_ghost = s.ghost.size() == 3 && s.pressing && !g.cursor->dragging;
    mouse(g, px_of(g, {1, -5}), 1), mouse(g, px_of(g, {1, -5}), 0);
    int roads = 0;
    for (auto& b : s.list) roads += s.kinds[b.kind].id == "road" && b.cell.y == -5 && b.cell.x >= -3 && b.cell.x <= 1;
    tool_to(g, keys, "wall");
    mouse(g, px_of(g, {-5, 0}), 1), mouse(g, px_of(g, {-5, 3}), 1), mouse(g, px_of(g, {-5, 3}), 0);
    int walls = 0, along = 0;
    for (auto& b : s.list) if (s.kinds[b.kind].id == "wall") walls++, along += b.rot == 1;
    check(row_ghost && roads == 5 && g.pack->money == m - 5 - 4 * 2 && g.level.solids.size() == solids + 4 && walls == 4 && along == 4 && !g.cursor->boxed,
          fmt("build: a drag with the road lays a row (ghost of 3 while dragging, no selection box), five roads for 5 that are not solid; a wall dragged across z: four walls turned along it, each solid (money %.0f; ghost %d, roads %d, walls %d along %d, solids +%d)", g.pack->money, (int)row_ghost, roads, walls, along, (int)(g.level.solids.size() - solids)));
  }
  { // removing: a right click on the house takes it away, half its cost back, the solid gone, the path finder told
    tool_to(g, keys, "house");
    double m = g.pack->money;
    size_t n = s.list.size(), solids = g.level.solids.size();
    int changes = g.arena->mobs.nav.changes;
    click(g, Cursor::screen(g, glm::vec3(-2, 1.5f, 6)), 4); // on its roof box, not the ground beside it
    bool gone = s.list.size() == n - 1 && std::none_of(s.list.begin(), s.list.end(), [&](auto& b) { return s.kinds[b.kind].id == "house"; });
    check(gone && g.pack->money == m + 5 && g.level.solids.size() == solids - 1 && g.arena->mobs.nav.changes > changes && heard.back() == "removed:house" && g.cursor->given == 0,
          fmt("build: a right click on the house removes it (5 back: %.0f), its solid goes, the path finder is told; the cursor gives no order", g.pack->money - m));
  }
  { // kept through Progress::part("build") (a record with "saves") and the live rebuild
    Game p;
    play(p, rng, demo(mover, {{"saves", {{"rule", "checkpoint"}}}}), false);
    Build::place(p, 1, {-2, 2}, 0), Build::place(p, 0, {0, -4}, 0);
    json parts = Progress::parts_now(p, {});
    Build::load(p, json::array());
    bool cleared = p.build->list.empty();
    Progress::parts_put(p, parts);
    bool back = p.build->list.size() == 2 && p.build->list[0].cell == glm::ivec2(-2, 2);
    p.free_all();
    json live = g.save();
    size_t n = s.list.size();
    Build::load(g, json::array()), g.load(live);
    check(parts.contains("build") && cleared && back && s.list.size() == n, fmt("build: what was built is a Progress part (2 put back) and in the live rebuild (%zu); putting it back builds the same", n));
  }
  { // what one step and one HUD draw cost with 100 buildings (the worst case of a frame)
    for (int x = -9; x < 1; x++)
      for (int z = -9; z < 1; z++) Build::place(g, 0, {x, z}, 0, false);
    tool_to(g, keys, "wall");
    double worst = 0;
    for (int i = 0; i < 120; i++) {
      Cursor::input(g, {(float)(i * 37 % 276), (float)(i * 53 % 191)}, 0, 0, 276, 191);
      auto t0 = std::chrono::steady_clock::now();
      Build::tick(g, DT);
      Build::hud(g, [](float, float, float, float, glm::vec4) {}, [](float, float, glm::vec4, const std::string&) {});
      worst = std::max(worst, std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count());
    }
    check(s.list.size() > 90 && worst < 1.0, fmt("build: with %zu buildings one step's builder and its HUD take at most %.3f ms", s.list.size(), worst));
  }
  g.free_all();
  { // the economy: a placed producer is one more owned, a removed one one fewer
    Game e;
    json r = demo(mover, json::parse(R"({"economy": {"resources": {"money": {"start": 100}}, "producers": [{"id": "house", "cost": {"money": 1000}, "makes": {"money": 1}}]}})"));
    play(e, rng, r, false);
    bool on = e.econ != nullptr;
    Build::place(e, 1, {3, 3}, 0);
    double one = e.econ ? e.econ->own["house"] : -1;
    Build::remove(e, {3, 3});
    check(on && one == 1 && e.econ->own["house"] == 0, fmt("build: with the economy a placed house (its producer id) is one owned (%.0f), removed none (%.0f)", one, e.econ ? e.econ->own["house"] : -1.0));
    e.free_all();
  }
  { // the endless world: a building stands on the ground where it is placed
    Game w;
    json r = tmpl;
    r["cursor"] = {{"camera", {{"pitch", 50}, {"dist", 26}}}, {"grid", 2}};
    r["build"] = {{"kinds", {"house", "road"}}};
    play(w, rng, r, false);
    glm::vec3 p = w.player.position;
    glm::ivec2 c(glm::floor(glm::vec2(p.x, p.z) / 2.0f) + glm::vec2(2, 2));
    bool ok = false;
    for (int i = 0; i < 12 && !ok; i++) ok = Build::place(w, 0, c + glm::ivec2(i * 2, 0), 0, false);
    float y = w.build->list.empty() ? -99 : w.build->list[0].y, ground = w.build->list.empty() ? 0 : (float)w.gen.height(w.build->list[0].cell.x * 2 + 2.0f, w.build->list[0].cell.y * 2 + 2.0f);
    check(ok && fabsf(y - ground) < 0.01f, fmt("build: in the endless world a house stands on the ground (y %.2f, ground %.2f)", y, ground));
    w.free_all();
  }
  { // the auto-player builds by the cursor: picks each tool with the keys, turns some, places, drags rows, removes one; earns the goals
    Game a;
    json r = demo(mover);
    r["achievements"] = Build::achievements(r, json::array());
    play(a, rng, r, true);
    json earned = json::array();
    double t = 0;
    sim_achievements(a, earned, t);
    std::set<std::string> plans;
    int f = 0;
    for (; f < 60 * 120 && earned.size() < 3; f++, t = f / 60.0) {
      step(a, DT);
      if (f % 6 == 0) plans.insert(a.plan());
    }
    auto said = [&](const char* w) { return std::any_of(plans.begin(), plans.end(), [&](const std::string& p) { return p.find(w) != std::string::npos; }); };
    std::set<std::string> kinds;
    for (auto& b : a.build->list) kinds.insert(a.build->kinds[b.kind].id);
    bool row = std::count_if(a.build->list.begin(), a.build->list.end(), [&](auto& b) { return a.build->kinds[b.kind].line; }) >= 4;
    check(earned.size() == 3 && a.build->placed >= 5 && a.build->removed >= 1 && kinds.size() >= 3 && row && said("Goal: Groundbreaker") && said("place a house at") && said("remove the") &&
              said("row at") && said("turned"),
          fmt("build: the auto-player builds through the cursor (tool keys, turns, clicks, drags rows, a right-click removal) and earns Groundbreaker, Town Planner and Clean Slate in %.1f s "
              "(%d placed, %d removed, %zu kinds; money %.0f), saying so (%zu lines; earned %zu, row %d)", f / 60.0f, a.build->placed, a.build->removed, kinds.size(), a.pack ? a.pack->money : -1.0, plans.size(), earned.size(), (int)row));    a.free_all();
  }
}

int build_pic(const json& tmpl, const std::string& out) {
  GodotRng rng(5);
  Game g;
  play(g, rng, demo(tmpl["mover"], {{"build", {{"kinds", {"road", "house", "wall", "mill", "tower", "rail"}},
                                               {"start", {{{"id", "road"}, {"cell", {-3, 0}}}, {{"id", "road"}, {"cell", {-2, 0}}}, {{"id", "road"}, {"cell", {-1, 0}}}, {{"id", "road"}, {"cell", {0, 0}}},
                                                          {{"id", "house"}, {"cell", {-3, -2}}}, {{"id", "mill"}, {"cell", {-1, -2}}}, {{"id", "tower"}, {"cell", {1, -1}}},
                                                          {{"id", "wall"}, {"cell", {-4, 1}}}, {{"id", "wall"}, {"cell", {-4, 2}}, {"rot", 1}}, {{"id", "rail"}, {"cell", {-3, 3}}}, {{"id", "rail"}, {"cell", {-2, 3}}}}}}}}),
       false);
  uint8_t keys[512] = {};
  g.keys = keys;
  g.cursor->focus = glm::vec3(-2, 0, 1);
  Cursor::input(g, {-1, -1}, 0, 0, 276, 191); // match this legacy proof image before projecting its mouse target
  tool_to(g, keys, "house");
  for (int f = 0; f < 10; f++) step(g, DT);
  mouse(g, px_of(g, {0, 1}), 0), step(g, DT); // a green ghost on open ground beside the road
  Target t = target_create(276, 191);
  std::vector<uint8_t> px(276 * 191 * 4);
  tv_frame(g, t, px);
  for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
  stbi_flip_vertically_on_write(1);
  stbi_write_png(out.c_str(), 276, 191, 4, px.data(), 276 * 4);
  bool green = g.build->fits;
  mouse(g, px_of(g, {-3, -2}), 0), step(g, DT); // over the house: red
  tv_frame(g, t, px);
  for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
  std::string red = out.substr(0, out.size() - 4) + "_red.png";
  stbi_write_png(red.c_str(), 276, 191, 4, px.data(), 276 * 4);
  printf("%s: %zu built, ghost %zu cell(s) fits %d; %s: fits %d (%s)\n", out.c_str(), g.build->list.size(), g.build->ghost.size(), (int)green, red.c_str(), (int)g.build->fits, g.build->why.c_str());
  g.free_all();
  return 0;
}
