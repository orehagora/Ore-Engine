// --sim checks for base snap_piece_building (snap.h): every part with time injected (fixed 1/60 s steps), nothing waits
// for real. The solids, the stability, the tiers and costs, the saved state, the auto-player building its hut.
#include "snap.h"
#include "game.h"
#include "pack.h"
using json = nlohmann::json;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);

static json demo(const json& tmpl, const json& extra) {
  json r = {{"title", "SNAP CHECK"}, {"prompt", "snap check"}, {"genre", "Walking sim"}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]}, {"start", {0, 0.1, 0}},
            {"goal", {0, 0.1, -40}}, {"sky", "#86b4e0"}, {"items", {{{"p", {0, -0.25, -10}}, {"s", {60, 0.5, 80}}, {"c", "#556655"}}}}, {"snap", json::object()}};
  for (auto& [k, v] : extra.items()) r[k] = v;
  return r;
}
static void play(Game& g, GodotRng& rng, const json& rec, bool ai) {
  quiet(g, rng);
  g.ready();
  g.ai = ai;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, 1.0f / 60);
  if (!ai) g.menu_choose(0);
  for (int f = 0; f < 200 && g.state != "play"; f++) step(g, 1.0f / 60);
}
static int id_of(Game& g, const std::string& kind, int x, int y, int z) {
  for (auto& p : g.snap->list)
    if (p.kind == kind && p.x == x && p.y == y && p.z == z) return p.id;
  return -1;
}

void snap_checks(const json& tmpl) {
  GodotRng rng(43);
  {
    Game g;
    play(g, rng, demo(tmpl, {{"snap", {{"tiers", {{{"name", "WOOD"}, {"hp", 40}, {"colour", "#9a7040"}}, {{"name", "STONE"}, {"hp", 120}, {"colour", "#8a8a90"}, {"cost", {{"stone", 2}}}}}}}},
                              {"pack", json::object()}}), false);
    check(g.snap != nullptr, "snap: the record's \"snap\" switches it on");
    size_t solids = g.level.solids.size();
    check(Snap::put(g, "floor", 1, 0, -1).empty() && g.level.solids.size() == solids + 1, "snap: a floor on the ground is placed and is a solid");
    check(Snap::put(g, "floor", 1, 0, -1) == "already there", "snap: the same place twice is refused");
    check(Snap::put(g, "floor", 1, 1, -1) == "nothing holds it up", "snap: a floor in the air with nothing under it is refused");
    check(Snap::put(g, "wall", 1, 0, -1, 0).empty() && Snap::put(g, "wall", 1, 0, -1, 0) == "already there", "snap: a wall on a floor's edge");
    check(Snap::put(g, "wall", 1, 0, -2, 2) == "already there", "snap: the south side of one cell is the north side of the next (one edge, one wall)");
    check(Snap::put(g, "floor", 1, 1, -1).empty() && Snap::put(g, "floor", 2, 1, -1).empty() && Snap::put(g, "floor", 3, 1, -1) == "nothing holds it up",
          "snap: a roof on one wall reaches two cells over before stability runs out");
    int wall = id_of(g, "wall", 1, 0, -1), roof = id_of(g, "floor", 1, 1, -1);
    check(Snap::stab(g, wall) == 1.0f && Snap::stab(g, roof) > 0.5f && Snap::stab(g, id_of(g, "floor", 2, 1, -1)) < Snap::stab(g, roof), "snap: stability 1 on the ground, less each piece further out");
    solids = g.level.solids.size();
    g.player.position = glm::vec3(0, 0.1f, 3); // not on the ramp
    std::string rw = Snap::put(g, "ramp", 0, 0, -1, 3); // rising west, away from the roof
    check(rw.empty() && g.level.solids.size() == solids + 8, "snap: a ramp is placed, its eight steps are its solids: " + rw + " " + std::to_string(g.level.solids.size() - solids));
    for (int i = 0; i < 3; i++) step(g, 1.0f / 60);
    check(g.snap->mesh.count > 0, "snap: the pieces are drawn in one mesh");
    check(Snap::put(g, "wall", 1, 0, -1, 0, 1) == "not enough materials", "snap: a tier's cost is taken from the pack (none held: refused)");
    g.pack->add("stone", 2);
    check(Snap::put(g, "wall", 1, 0, -1, 0, 1).empty() && g.pack->count("stone") == 0 && g.snap->list[1].hp == 120, "snap: upgraded: the cost taken, the health of the tier");
    json saved = Snap::dump(g);
    size_t n = g.snap->list.size();
    Snap::hurt(g, wall, 100);
    check(g.snap->list.size() == n, "snap: a stone wall takes more than 100");
    Snap::hurt(g, wall, 100);
    check(id_of(g, "wall", 1, 0, -1) < 0 && id_of(g, "floor", 1, 1, -1) < 0 && id_of(g, "floor", 2, 1, -1) < 0 && g.snap->collapsed == 2, "snap: the wall gone, the roof it held falls with it");
    Snap::undump(g, saved);
    check(g.snap->list.size() == n && id_of(g, "wall", 1, 0, -1) >= 0 && g.snap->list[1].tier == 1, "snap: the saved state puts every piece back, tiers too");
    g.player.position = glm::vec3(5.0f, 0.1f, -2.0f); // where the wall would stand
    check(Snap::put(g, "wall", 2, 0, -1, 0) == "in the way", "snap: a wall will not go up round the body standing there");
    g.player.position = glm::vec3(60, 0.1f, 0);
    check(Snap::put(g, "floor", 9, 0, 9) == "too far", "snap: beyond reach is refused");
  }
  {
    Game g; // a record without "snap": nothing changes
    play(g, rng, demo(tmpl, {{"snap", nullptr}}), true);
    json r = demo(tmpl, {});
    r.erase("snap");
    Game h;
    play(h, rng, r, true);
    check(h.snap == nullptr && Snap::aim(h).x > 1e29f && Snap::plan(h).empty(), "snap: no \"snap\" in the record, no snap");
  }
  { // the auto-player walks to the building spot and builds its hut (instead of walking away to the goal)
    Game g;
    play(g, rng, demo(tmpl, {}), true);
    bool said = false;
    for (int i = 0; i < 60 * 40 && g.state == "play"; i++) {
      step(g, 1.0f / 60);
      said |= Snap::plan(g).find("snap a hut together") != std::string::npos;
    }
    int floors = 0, walls = 0, high = 0;
    for (auto& p : g.snap->list) floors += p.kind == "floor", walls += p.kind == "wall", high += p.y > 0;
    check(said && floors == 2 && walls == 4 && high == 2, fmt("snap: the auto-player says it and builds the hut (a floor, a roof, four walls): %d floors, %d walls, %d high, plan said %d", floors, walls, high, (int)said));
    json v = json::object();
    Snap::ach_view(g, v);
    check(v["snap"]["pieces"] == 6 && v["snap"]["placed"] == 6 && v["snap"]["high"] == 1, "snap: the achievement view counts pieces, placed and levels up");
  }
}
