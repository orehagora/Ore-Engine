// --sim checks for base maps_radar_fog (map.h), on demo records written to the scratch library ("map check", "map
// world check", "map box check"), and pictures under engine/judging/bases/maps_radar_fog/. Time is injected: every step
// is 1/60 s, nothing waits on the clock.
#include "map.h"
#include "achievements.h"
#include "game.h"
#include "gl.h"
#include "hud.h"
#include "library.h"
#include "log.h"
#include "sandbox.h"
#include "ui_kit.h"
#include <SDL3/SDL_scancode.h>
#include <chrono>
#include <filesystem>
#include <memory>
#include <stb_image_write.h>
using nlohmann::json;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
json record(const std::string& prompt);
void tv_frame(Game& g, const Target& target, std::vector<uint8_t>& px); // sim_box.cpp

static const float DT = 1.0f / 60;
static uint8_t g_keys[512];
struct MapRun { GodotRng rng{17}; Game g; std::vector<std::pair<std::string, std::string>> ev; };

static std::unique_ptr<MapRun> open(const json& rec, bool ai = false, bool ach = false) {
  auto r = std::make_unique<MapRun>();
  Game& g = r->g;
  quiet(g, r->rng);
  MapRun* p = r.get();
  g.happened = [p](const std::string& e, const std::string& w) { p->ev.push_back({e, w}); };
  g.ready();
  g.keys = g_keys, g.ai = ai;
  if (ach) Ach::on(g);
  g.load_record(Game::prepare(rec));
  if (g.box) g.box->vox.sync = true, g.set_ai(ai), g.state = "play", g.load_visible = false;
  else {
    for (int f = 0; f < 300 && g.state != "title"; f++) step(g, DT);
    g.menu_choose(0);
    for (int f = 0; f < 30; f++) step(g, DT);
  }
  return r;
}
static int count(const MapRun& r, const std::string& e, const std::string& w = "") {
  int n = 0;
  for (auto& [a, b] : r.ev) n += a == e && (w.empty() || b == w);
  return n;
}
static void steps(Game& g, int n) { for (int i = 0; i < n; i++) step(g, DT), g.keys = g_keys; } // the worker gives the keys again each frame
static int blips(const Game& g, const std::string& kind) {
  int n = 0;
  for (auto& b : Map::blips(g)) n += b.kind == kind;
  return n;
}

static const std::string DIR = "judging/bases/maps_radar_fog";
static void shot(Game& g, const std::string& name, std::vector<uint8_t>* keep = nullptr) {
  static Target t = target_create(276, 191);
  std::vector<uint8_t> px(276 * 191 * 4);
  tv_frame(g, t, px);
  for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
  std::string dir = ore_path(DIR);
  std::error_code ec;
  std::filesystem::create_directories(dir, ec);
  stbi_flip_vertically_on_write(1);
  stbi_write_png((dir + "/" + name).c_str(), 276, 191, 4, px.data(), 276 * 4);
  if (keep) *keep = px;
}
static double hud_ms(const Game& g) { // what this base draws in a frame (Map::draw alone), the best of 20 (the PC is shared)
  std::vector<uint8_t> px(276 * 191 * 4);
  UiCanvas cv{g, px.data(), 276, 191, glm::vec2(-1)};
  double b = 1e9;
  for (int i = 0; i < 20; i++) {
    auto t0 = std::chrono::steady_clock::now();
    Map::draw(g, cv);
    b = std::min(b, std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count());
  }
  return b;
}
static glm::vec3 at_px(const std::vector<uint8_t>& px, int x, int y) { // top row 0
  const uint8_t* p = &px[((191 - 1 - y) * 276 + x) * 4];
  return glm::vec3(p[0], p[1], p[2]) / 255.0f;
}

// A fixed level: a 120 m floor, a long bright wall north of the start, the goal far east, a boar 40 m south, a mill
static json level(const json& tmpl, const json& map) {
  return {{"prompt", "map check"}, {"title", "MAP CHECK"}, {"genre", "Walking sim"}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]}, {"start", {0, 0.1, 0}}, {"goal", {55, 0, 0}},
          {"items", {{{"p", {0, -0.25, 0}}, {"s", {120, 0.5, 120}}, {"c", "#506048"}}, {{"p", {0, 1.5, -8}}, {"s", {20, 3, 1}}, {"c", "#e0d0a0"}}}},
          {"combat", {{"health", 20}, {"spawn", {{"cap", 0}}}, {"place", {{{"kind", "boar"}, {"at", {0, 0.1, 40}}}}}}},
          {"map", map}};
}

void map_checks(const json& tmpl) {
  Json lib = Lib::read(Lib::PROMPTS, Json::object()), was = lib;
  json mapc = {{"regions", {{{"name", "OLD MILL"}, {"at", {20, 0}}, {"r", 6}}}}, {"markers", {{{"at", {-30, -30}}, {"name", "TOWER"}, {"kind", "marker"}}}}};
  json demo = level(tmpl, mapc);
  lib["game"]["map check"] = Json::parse(demo.dump());
  Lib::write(Lib::PROMPTS, lib); // a level asked for again (NEW GAME) comes from the library

  { // off: no "map", nothing changes
    json plain = demo;
    plain.erase("map");
    auto r = open(plain);
    steps(r->g, 60);
    check(!r->g.map && count(*r, "explored") + count(*r, "region") == 0 && Map::explored(r->g, glm::vec3(500, 0, 500)) && Map::waypoint(r->g).x >= INF,
          "map: a record without \"map\" has none (no events; every cell counts as explored and seen for other bases)");
    r->g.free_all();
  }

  auto r = open(demo);
  Game& g = r->g;
  MapState& s = *g.map;
  steps(g, 10);
  { // the picture from the level's boxes; fog: explored round you, the rest dark
    int i = 0;
    auto colour = [&](float x, float z) { glm::ivec2 c((int)floorf(x / s.cell), (int)floorf(z / s.cell)); Chunk t{(int)floorf(c.x / 16.0f), (int)floorf(c.y / 16.0f)}; i = (c.x - t.first * 16) + (c.y - t.second * 16) * 16; return s.tiles.count(t) ? s.tiles[t][i] : 0u; };
    uint32_t wall = colour(0, -8), floor = colour(0, 4), off = colour(100, 100);
    check(wall && floor && wall != floor && (wall & 255) > (floor & 255) && off == 0 && s.tiles.size() >= 9,
          fmt("map: the fixed level's picture is made from its boxes (wall %06x lighter than the floor %06x, nothing off the level; %zu tiles)", wall & 0xffffff, floor & 0xffffff, s.tiles.size()));
    check(Map::explored(g, glm::vec3(0, 0, 10)) && !Map::explored(g, glm::vec3(0, 0, 30)) && Map::seen(g, glm::vec3(0, 0, 15)) && !Map::seen(g, glm::vec3(0, 0, 25)) && count(*r, "explored") >= 1,
          fmt("map: fog of war: 10 m away explored, 30 m not; 15 m seen now, 25 m not (%d tiles told \"explored\")", count(*r, "explored")));
  }
  { // walking south: the boar comes into sight, the start drops out of sight but stays explored
    int before = blips(g, "creature");
    g.player.position = glm::vec3(0, 0.1f, 30);
    steps(g, 5);
    int near = blips(g, "creature");
    bool kept = Map::explored(g, glm::vec3(0, 0, 0)) && !Map::seen(g, glm::vec3(0, 0, 0));
    check(before == 0 && near == 1 && kept && blips(g, "objective") == 1 && blips(g, "marker") == 1,
          fmt("map: a creature out of sight is left off the map (%d), in sight it shows (%d); the start stays explored, now out of sight; the goal and a marker always show", before, near));
    float part = Map::part_explored(g, glm::vec3(0, 0, 15), 20);
    check(part > 0.5f && part < 1, fmt("map: part_explored for other bases: %.0f%% of 20 m round (0, 15) after walking there", part * 100));
  }
  { // an area's name on entering it
    g.player.position = glm::vec3(20, 0.1f, 1);
    steps(g, 3);
    check(count(*r, "region", "OLD MILL") == 1 && s.shown == "OLD MILL" && s.shown_t > 2.5f, "map: entering the region OLD MILL shows its name and tells \"region\"");
  }
  { // the HUD: minimap with the player in its middle, the compass strip, the area name
    std::vector<uint8_t> px;
    shot(g, "minimap_level.png", &px);
    double ms = hud_ms(g);
    glm::vec3 mid = at_px(px, 276 - 4 - 28, 24 + 28), dark = at_px(px, 276 - 4 - 2, 24 + 2);
    bool compass = false;
    for (int x = 78; x < 198; x++)
      for (int y = 2; y < 10; y++) compass |= at_px(px, x, y).r > 0.9f && at_px(px, x, y).b < 0.5f; // the red N
    check(mid.r > 0.95f && mid.g > 0.95f && dark.r < 0.1f && compass, fmt("map: the minimap shows the player white in its middle and unexplored ground dark at its corner (%.2f %.2f / %.2f); the compass strip shows its letters (%d); HUD %.2f ms", mid.r, mid.g, dark.r, (int)compass, ms));
  }
  { // the map screen: M opens it (the body stands), keys pan, wheel zooms, a click sets the waypoint, M shuts it
    g_keys[(SDL_Scancode)Game::dkey("map")] = 1, steps(g, 1), g_keys[(SDL_Scancode)Game::dkey("map")] = 0, steps(g, 1);
    bool opened = s.open && count(*r, "map", "open") == 1;
    glm::vec3 p0 = g.player.position, v0 = s.view;
    g_keys[SDL_SCANCODE_W] = 1, steps(g, 30), g_keys[SDL_SCANCODE_W] = 0;
    float walked = glm::length(glm::vec2(g.player.position.x - p0.x, g.player.position.z - p0.z)), panned = v0.z - s.view.z;
    float z0 = s.zoom;
    bool took = Map::wheel(g, 2);
    Map::input(g, {138, 95}, 0, 276, 191);
    Map::input(g, {138 + 20, 95.5f}, 1, 276, 191), Map::input(g, {138 + 20, 95.5f}, 0, 276, 191); // 20 px right of the middle
    glm::vec3 w = Map::waypoint(g), want = s.view + glm::vec3(20 * s.cell / s.zoom, 0, 0);
    check(opened && walked < 0.05f && panned > 10 && took && s.zoom > z0 && glm::distance(glm::vec2(w.x, w.z), glm::vec2(want.x, want.z)) < 0.01f && count(*r, "waypoint", "set") == 1,
          fmt("map screen: M opens it, W pans the map %.0f m and the body stands (%.2f m), the wheel zooms (%.1f -> %.1f px a cell), a click sets the waypoint", panned, walked, z0, s.zoom));
    shot(g, "map_screen.png");
    double ms = hud_ms(g);
    g_keys[(SDL_Scancode)Game::dkey("map")] = 1, steps(g, 1), g_keys[(SDL_Scancode)Game::dkey("map")] = 0;
    check(!s.open && blips(g, "waypoint") == 1 && count(*r, "map", "close") == 1, fmt("map screen: M shuts it; the waypoint stays on the map and compass (HUD with the screen open %.2f ms)", ms));
    Map::set_waypoint(g, glm::vec3(30, 0, -20));
    shot(g, "compass_waypoint.png");
  }
  { // saved: the live rebuild and Progress's part carry explored cells and the waypoint; a new record with "saves" too
    json j = g.save();
    auto h = open(demo);
    h->g.load(j);
    bool same = Map::explored(h->g, glm::vec3(0, 0, 25)) && !Map::explored(h->g, glm::vec3(-50, 0, -50)) && glm::distance(Map::waypoint(h->g), glm::vec3(30, 0, -20)) < 0.01f;
    h->g.free_all();
    check(same && j["map"]["tiles"].size() == s.seen.size(), fmt("map: a live rebuild keeps explored cells (%zu tiles) and the waypoint", s.seen.size()));
  }
  { // radar: rotating, round, the jammer
    json rad = demo;
    rad["map"]["minimap"] = {{"rotate", true}, {"round", true}, {"range", 48}};
    rad["map"]["fog"] = false;
    auto q = open(rad);
    q->g.yaw = 1.5708f; // facing west: the goal (east) is straight down on a radar
    steps(q->g, 3);
    std::vector<uint8_t> px;
    shot(q->g, "radar.png", &px);
    glm::vec3 below = at_px(px, 276 - 4 - 28, 24 + 28 + 26), corner = at_px(px, 276 - 4 - 1, 24 + 1);
    Map::dark(q->g, true);
    shot(q->g, "radar_dark.png");
    check(below.r > 0.9f && below.g > 0.9f && corner.g < 0.5f && Map::explored(q->g, glm::vec3(500, 0, 0)),
          "map: a radar turns with you (the goal behind you is on its rim below the middle), is round, and fog false shows everything; Map::dark blanks it");
    q->g.free_all();
  }
  { // fog.hide_world: a creature out of sight is not drawn in the 3D picture either
    json hw = demo;
    hw["map"]["fog"] = {{"hide_world", true}};
    auto q = open(hw);
    steps(q->g, 2);
    check(Map::hidden(q->g, glm::vec3(0, 0, 40)) && !Map::hidden(q->g, glm::vec3(0, 0, 5)) && !Map::hidden(g, glm::vec3(0, 0, 40)), "map: fog.hide_world hides creatures out of sight in the picture (off by default)");
    q->g.free_all();
  }
  g.free_all();

  { // the endless world: ground and trails, biomes as regions, the auto-player prefers unexplored ground and earns Mapmaker
    std::filesystem::remove(user_file("achievements.json"));
    json w = record("endless walking simulator through meadows, forests and ruins");
    w["prompt"] = "map world check", w["title"] = "MAP WORLD CHECK", w["map"] = json::object();
    w["achievements"] = {{{"id", "mapmaker"}, {"name", "Mapmaker"}, {"at", "/ev/explored"}, {"n", 8}, {"plan", "walk where the map is still dark"}}};
    lib["game"]["map world check"] = Json::parse(w.dump());
    Lib::write(Lib::PROMPTS, lib);
    auto e = open(w, true, true);
    Game& wg = *&e->g;
    std::string plan;
    int f = 0;
    for (; f < 60 * 120 && !wg.ach->earned.contains("mapmaker"); f++) {
      step(wg, DT);
      if (f == 600) plan = wg.plan();
    }
    std::set<uint32_t> colours;
    for (auto& [t, tile] : wg.map->tiles)
      for (uint32_t c : tile) colours.insert(c & 0xf0f0f0);
    check(wg.ach->earned.contains("mapmaker") && plan.find("unexplored ground") != std::string::npos && count(*e, "waypoint", "set") >= 1,
          fmt("map: in the endless world the auto-player heads for unexplored ground and earns Mapmaker (8 tiles) in %.0f s; its line: %s", f / 60.0, plan.substr(0, 300).c_str()));
    check(colours.size() > 8 && count(*e, "region") >= 1, fmt("map: the endless world's picture comes from its ground (%zu shades), its biomes are regions (%d entered)", colours.size(), count(*e, "region")));
    shot(wg, "minimap_world.png");
    wg.free_all();
    std::filesystem::remove(user_file("achievements.json"));
  }

  { // the block sandbox: top blocks, biome names, its own save keeps the explored cells; its auto-player wanders to unexplored ground
    std::string dir = SandboxWorld::SAVE_DIR;
    SandboxWorld::SAVE_DIR = "user://sandbox_saves";
    json mk = record("minecraft");
    mk["prompt"] = "map box check", mk["map"] = json::object();
    lib["game"]["map box check"] = Json::parse(mk.dump());
    Lib::write(Lib::PROMPTS, lib);
    std::error_code ec;
    std::filesystem::remove(SandboxWorld::path_for(mk), ec);
    auto b = open(mk);
    Game& bg = b->g;
    for (int f = 0; f < 600 && bg.map->tiles.size() < 9; f++) step(bg, DT), bg.box->vox.update(bg.player.position);
    glm::vec3 p = bg.player.position;
    Chunk here{(int)floorf(p.x / 16), (int)floorf(p.z / 16)};
    bool grass = false;
    if (bg.map->tiles.count(here))
      for (uint32_t c : bg.map->tiles[here]) grass |= ((c >> 8) & 255) > (c & 255) + 20; // green tops
    std::string region = bg.map->region;
    glm::vec3 u = Map::unexplored(bg, glm::vec3(0, 0, -1));
    bg.box->bot.task = "wander";
    std::string line = bg.box->bot.plan();
    shot(bg, "minimap_sandbox.png");
    bool saved = bg.box->world.save();
    size_t tiles = bg.map->seen.size();
    bg.free_all();
    auto c = open(mk);
    bool kept = c->g.map->seen.size() == tiles && Map::explored(c->g, p);
    c->g.free_all();
    std::filesystem::remove(SandboxWorld::path_for(mk), ec);
    SandboxWorld::SAVE_DIR = dir;
    check(grass && !region.empty() && u.x < INF && line.find("unexplored ground") != std::string::npos && saved && kept,
          fmt("map: the block world's picture is its top blocks (green grass), its biome is the region (%s), the save keeps %zu explored tiles; its auto-player wanders: %s", region.c_str(), tiles, line.substr(0, 200).c_str()));
  }
  Lib::write(Lib::PROMPTS, was);
}
