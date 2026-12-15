#pragma once
#include "presentation.h"
// Base maps_radar_fog: a minimap or radar on the HUD, a full map screen (pan, zoom, markers, a player-set waypoint), a
// compass strip, fog of war (explored / seen now) as a grid other bases can ask, area names on entering a region.
// Either game type (walking sim fixed levels and the endless world; the block sandbox). On only with the record's
// "map" object (absent: nothing changes). Every key is optional (defaults in map.cpp DEFAULTS):
//   "map": {"cell": 2 (m a map cell; the block sandbox is always 1, a block),
//           "minimap": {"at": [-4, 24] (negative: from the right / bottom), "size": 56, "range": 32 (m from the middle
//                       to the edge), "rotate": false (true: a radar, facing up), "round": false} | false,
//           "screen" (the key table's "map", M; zoom "map_zoom_in" E / "map_zoom_out" Q): {"zoom": 2 (px a cell), "zooms": [0.5, 8], "pan": 60 (m/s)} | false,
//           "compass": {"y": 2, "w": 120, "span": 180 (degrees shown)} | false,
//           "fog": {"explore": 14 (m round you that becomes explored), "sight": 18 (m round each eye seen now),
//                   "dim": 0.45, "hide": true (creatures out of sight left off the map), "hide_world": false (and
//                   not drawn in the 3D picture)} | false,
//           "blips": {"<kind>": {"c": "#rrggbb", "edge": false (true: kept on the rim when out of range), "on": true}},
//                    kinds: creature, ally, pickup, sight, objective, waypoint, marker (and any a later base adds),
//           "markers": [{"at": [x, z], "name": "Tower", "kind": "objective"}],
//           "regions": [{"name": "Old Mill", "at": [x, z], "r": 20} | {"name", "box": [[x0, z0], [x1, z1]]}],
//                      without a list an endless world's (or the block world's) biomes are the regions,
//           "bot": true (the auto-player explores toward unexplored ground)}
// THE CALLS A LATER BASE MAKES:
//   Map::explored(g, p) / Map::seen(g, p)   was this cell ever explored / is it in an eye's sight now
//   Map::eyes(fn)                           more eyes (a strategy base's units): fn(g, out) adds points
//   Map::blips(fn)                          more blips (a quest's objectives): fn(g, out) adds {kind, at, name}
//   Map::waypoint(g) / set_waypoint(g, p)   the player-set point (INF x: none)
//   Map::dark(g, on)                        the radar goes dark (a stealth base's alarm or jammer)
// Events: "explored" (a map tile's first cell, "tx,tz"), "region" (its name), "waypoint" ("set" / "clear"), "map"
// ("open" / "close"). Achievement kinds: /ev/explored (tiles), /ev/region (distinct), /ev/waypoint.
// Map pictures are made off the render thread (one job at a time, WorldGen::threads; in place in tests).
#include "worldgen.h"
#include <glm/glm.hpp>
#include <nlohmann/json.hpp>
#include <atomic>
#include <bitset>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <thread>
#include <vector>

struct Game;
struct UiCanvas;

struct Blip { std::string kind; glm::vec3 at; std::string name; };

struct MapState {
  static constexpr int T = 16; // cells a tile side
  using Tile = std::vector<uint32_t>; // T x T colours (0xAABBGGRR, 0: nothing there)
  struct Job { std::vector<std::pair<Chunk, std::function<Tile()>>> work; std::vector<std::pair<Chunk, Tile>> out; std::thread t; std::atomic<bool> done{false}; ~Job() { if (t.joinable()) t.join(); } };
  std::unique_ptr<Job> job; // declared first: it goes (joined) before what it reads
  nlohmann::json cfg;
  float cell = 2;
  std::map<Chunk, Tile> tiles;
  std::map<Chunk, std::bitset<T * T>> seen; // explored cells
  std::map<Chunk, double> made;             // when a tile was made (the block world's are made again now and then)
  std::vector<glm::vec3> eyes;              // where sight comes from this step (the player first)
  glm::ivec2 last{INT_MIN};                 // the player's cell at the last explore
  glm::vec3 way{INF};                       // the waypoint
  std::string region, shown;                // the region you are in, the name being shown
  float shown_t = 0, clock = 0;
  bool open = false, dark = false, held = false;
  bool fog = true;                          // the record's fog part, read once (asked per pixel)
  float sight = 18, dim = 0.45f;
  glm::vec3 view{0};                        // the map screen's middle
  float zoom = 2;
  uint32_t buttons = 0;
  glm::vec2 pointer{-1};
  int w = game_resolution.w, h = game_resolution.h;
  std::string why;                          // the auto-player's words for its map step ("" none)
  std::shared_ptr<const std::vector<uint32_t>> block_c; // the block sandbox: each block id's top colour
  struct Rect { glm::vec3 c, s; float yaw; uint32_t col; };
  std::shared_ptr<const std::vector<Rect>> rects;      // a fixed level's boxes and solids
  glm::vec2 lo{0}, hi{0};                              // their ground bounds (the minimap's "fit")
};

namespace Map {
// the hooks
void setup(Game& g);                       // load_record (end): on or off by the record
bool tick(Game& g, float dt);              // a play step: explore, regions, the screen's keys, tiles; true: the screen is open (the body stands)
void input(Game& g, glm::vec2 pointer, uint32_t buttons, int w, int h); // the human's mouse each drawn frame (the screen's clicks)
bool wheel(Game& g, int steps);            // + zooms in (the screen); true: the open screen took it
void draw(const Game& g, UiCanvas& cv);    // HUD: minimap, compass, area name, the screen
bool hidden(const Game& g, glm::vec3 p);   // fog.hide_world and out of sight: a creature not drawn
glm::vec3 unexplored(Game& g, glm::vec3 heading); // the auto-player's exploring: unexplored ground ahead (INF: none); sets the waypoint
std::string plan(const Game& g);           // "" or the auto-player's map words
nlohmann::json save(const Game& g);
void load(Game& g, const nlohmann::json& j);
// the calls for later bases
bool explored(const Game& g, glm::vec3 p);
bool seen(const Game& g, glm::vec3 p);
float part_explored(const Game& g, glm::vec3 around, float r); // 0..1 of the cells within r
glm::vec3 waypoint(const Game& g);
std::string region(const Game& g, glm::vec3 p); // the region's name at p ("" none, or no map): call-outs say where
void set_waypoint(Game& g, glm::vec3 p);   // INF x clears it
void dark(Game& g, bool on);
std::vector<Blip> blips(const Game& g);    // everything the map shows now (fog applied)
void eyes(std::function<void(const Game&, std::vector<glm::vec3>&)> f);
void blips(std::function<void(const Game&, std::vector<Blip>&)> f);
} // namespace Map

void map_checks(const nlohmann::json& tmpl); // --sim checks (map_checks.cpp)
int map_pic(const nlohmann::json& tmpl, const std::string& dir); // --sim map_pic <dir>
