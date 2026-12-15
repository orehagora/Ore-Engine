// Base maps_radar_fog (map.h): map pictures from what exists (block tops, a fixed level's boxes, the endless world's
// ground and trails) made off the render thread, fog of war (explored / seen now), the minimap or radar, the map screen
// with a waypoint, the compass strip, area names, and the auto-player's exploring.
#include "map.h"
#include "combat.h"
#include "game.h"
#include "gdmath.h"
#include "hud.h"
#include "progress.h"
#include "sandbox.h"
#include "tactical.h"
#include "ui_kit.h"
#include <SDL3/SDL_keyboard.h>
#include <SDL3/SDL_scancode.h>
#include <algorithm>
#include <climits>
#include <cmath>
#include <cstring>
using json = nlohmann::json;
using gd::angle_difference;
using gd::rotated_y;

static const json DEFAULTS = {
    {"cell", 2},
    {"minimap", {{"at", {-4, 24}}, {"size", 56}, {"range", 32}, {"rotate", false}, {"round", false}}},
    {"screen", {{"zoom", 2}, {"zooms", {0.5, 8}}, {"pan", 60}}},
    {"compass", {{"y", 2}, {"w", 120}, {"span", 180}}},
    {"fog", {{"explore", 14}, {"sight", 18}, {"dim", 0.45}, {"hide", true}, {"hide_world", false}}},
    {"blips", {{"creature", {{"c", "#e04838"}}}, {"ally", {{"c", "#48a0ff"}}}, {"pickup", {{"c", "#ffd040"}}}, {"sight", {{"c", "#b8b088"}}},
               {"objective", {{"c", "#ffffff"}, {"edge", true}}}, {"waypoint", {{"c", "#40ff70"}, {"edge", true}}}, {"marker", {{"c", "#ff9a30"}, {"edge", true}}}}},
    {"markers", json::array()},
    {"bot", true}};

static bool none(glm::vec3 v) { return v.x >= INF; }
static int fdiv(int a, int b) { return a >= 0 ? a / b : -((-a + b - 1) / b); }
static uint32_t pack(glm::vec3 c) {
  auto b = [](float v) { return (uint32_t)std::clamp(v * 255.0f + 0.5f, 0.0f, 255.0f); };
  return b(c.r) | b(c.g) << 8 | b(c.b) << 16 | 0xff000000u;
}
static glm::vec3 unpack(uint32_t c) { return glm::vec3(c & 255, c >> 8 & 255, c >> 16 & 255) / 255.0f; }
static json merge(json a, const json& b) { // b over a: objects merge, false switches a part off, anything else replaces
  if (!a.is_object() || !b.is_object()) return b;
  for (auto& [k, v] : b.items()) a[k] = merge(a.contains(k) ? a[k] : json(), v);
  return a;
}
static const json& part(const MapState& s, const char* k) { return s.cfg[k]; } // an object, or false (off)
static bool on(const MapState& s, const char* k) { return s.cfg[k].is_object(); }
static float num(const json& j, const char* k, float d) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<float>() : d; }

static std::vector<std::function<void(const Game&, std::vector<glm::vec3>&)>>& eye_fns() { static std::vector<std::function<void(const Game&, std::vector<glm::vec3>&)>> v; return v; }
static std::vector<std::function<void(const Game&, std::vector<Blip>&)>>& blip_fns() { static std::vector<std::function<void(const Game&, std::vector<Blip>&)>> v; return v; }
void Map::eyes(std::function<void(const Game&, std::vector<glm::vec3>&)> f) { eye_fns().push_back(std::move(f)); }
void Map::blips(std::function<void(const Game&, std::vector<Blip>&)> f) { blip_fns().push_back(std::move(f)); }

// ---------- the grid ----------
static glm::ivec2 cell_of(const MapState& s, float x, float z) { return {(int)floorf(x / s.cell), (int)floorf(z / s.cell)}; }
static Chunk tile_of(glm::ivec2 c, int& i) {
  Chunk t{fdiv(c.x, MapState::T), fdiv(c.y, MapState::T)};
  i = (c.x - t.first * MapState::T) + (c.y - t.second * MapState::T) * MapState::T;
  return t;
}
static std::string key(Chunk t) { return std::to_string(t.first) + "," + std::to_string(t.second); }

bool Map::explored(const Game& g, glm::vec3 p) {
  if (!g.map) return true;
  const MapState& s = *g.map;
  if (!s.fog) return true;
  int i;
  auto it = s.seen.find(tile_of(cell_of(s, p.x, p.z), i));
  return it != s.seen.end() && it->second[i];
}

bool Map::seen(const Game& g, glm::vec3 p) {
  if (!g.map) return true;
  const MapState& s = *g.map;
  if (!s.fog) return true;
  float r = s.sight;
  for (glm::vec3 e : s.eyes)
    if (glm::length(glm::vec2(p.x - e.x, p.z - e.z)) <= r) return true;
  return false;
}

float Map::part_explored(const Game& g, glm::vec3 a, float r) {
  if (!g.map) return 1;
  const MapState& s = *g.map;
  int n = 0, yes = 0;
  for (float x = -r; x <= r; x += s.cell)
    for (float z = -r; z <= r; z += s.cell)
      if (x * x + z * z <= r * r) n++, yes += explored(g, a + glm::vec3(x, 0, z));
  return n ? (float)yes / n : 1;
}

bool Map::hidden(const Game& g, glm::vec3 p) { return g.map && on(*g.map, "fog") && part(*g.map, "fog").value("hide_world", false) && !seen(g, p); }
glm::vec3 Map::waypoint(const Game& g) { return g.map ? g.map->way : glm::vec3(INF); }
void Map::dark(Game& g, bool v) { if (g.map) g.map->dark = v; }
void Map::set_waypoint(Game& g, glm::vec3 p) {
  if (!g.map) return;
  bool had = !none(g.map->way);
  g.map->way = p;
  if (!none(p) || had) g.happened("waypoint", none(p) ? "clear" : "set");
}

// ---------- map pictures, from what exists (any thread: each maker owns copies of what it reads) ----------
static std::function<MapState::Tile()> maker(Game& g, Chunk t) {
  MapState& s = *g.map;
  float cell = s.cell;
  const int T = MapState::T;
  if (g.box) { // the block world: one tile is one chunk (cell 1), the top block of each column
    auto it = g.box->vox.data.find(t);
    if (it == g.box->vox.data.end() || it->second.empty()) return nullptr;
    auto cols = s.block_c;
    return [d = it->second, cols] {
      MapState::Tile out(T * T, 0);
      for (int i = 0; i < T * T; i++)
        for (int y = Voxel::H - 1; y >= 0; y--)
          if (int id = d[i + y * Voxel::AREA]; id > 0 && id < (int)cols->size() && (*cols)[id]) {
            out[i] = pack(unpack((*cols)[id]) * std::clamp(0.7f + (y - 17) * 0.025f, 0.55f, 1.25f)); // higher is lighter
            break;
          }
      return out;
    };
  }
  if (g.has_gen) { // the endless world: its ground's colours (biomes, trails, water) by the same noise, lit by height
    WorldGen* gen = &g.gen; // shortcut: reads the generator's noise from the job thread while chunks change on the game thread (noise and biomes are set once in setup); a copy of the noise if setup ever runs mid-game
    std::vector<uint32_t> ground;
    for (auto& b : gen->spec["biomes"]) ground.push_back(pack(hex_colour(b.value("ground", "#507040"))));
    uint32_t trail = pack(hex_colour(gen->spec.value("trail", "#b09a68"))), water = pack(hex_colour(gen->spec.value("water", "#3a6ea8")));
    return [gen, ground, trail, water, cell, t] {
      MapState::Tile out(T * T, 0);
      for (int i = 0; i < T * T; i++) {
        double x = ((t.first * T + i % T) + 0.5) * cell, z = ((t.second * T + i / T) + 0.5) * cell;
        auto gr = gen->ground(x, z);
        uint32_t c = gr.second == 2 ? water : gr.second == 1 ? trail : gr.first < (int)ground.size() ? ground[gr.first] : 0;
        out[i] = gr.second == 2 ? c : pack(unpack(c) * std::clamp(0.85f + (float)gen->height(x, z) * 0.02f, 0.6f, 1.2f));
      }
      return out;
    };
  }
  auto rects = s.rects; // a fixed level: the highest box over each cell, lit by its top
  return [rects, cell, t] {
    MapState::Tile out(T * T, 0);
    for (int i = 0; i < T * T; i++) {
      float x = ((t.first * T + i % T) + 0.5f) * cell, z = ((t.second * T + i / T) + 0.5f) * cell, top = -1e9f;
      for (auto& r : *rects) {
        glm::vec3 l = rotated_y(glm::vec3(x - r.c.x, 0, z - r.c.z), -r.yaw);
        float ty = r.c.y + r.s.y * 0.5f;
        if (fabsf(l.x) < (r.s.x + cell) * 0.5f && fabsf(l.z) < (r.s.z + cell) * 0.5f && ty >= top) top = ty, out[i] = pack(unpack(r.col) * std::clamp(0.75f + ty * 0.08f, 0.5f, 1.4f));
      }
    }
    return out;
  };
}

static void want_tiles(Game& g, glm::vec3 at, float r, std::vector<Chunk>& out) {
  MapState& s = *g.map;
  int i;
  Chunk a = tile_of(cell_of(s, at.x - r, at.z - r), i), b = tile_of(cell_of(s, at.x + r, at.z + r), i);
  for (int x = a.first; x <= b.first; x++)
    for (int z = a.second; z <= b.second; z++)
      if (Chunk t{x, z}; !s.tiles.count(t) || (g.box && s.clock - s.made[t] > 3 && glm::length(glm::vec2(at.x, at.z) - glm::vec2((x + 0.5f) * 16, (z + 0.5f) * 16)) < 24))
        if (std::find(out.begin(), out.end(), t) == out.end()) out.push_back(t); // shortcut: the block world's tiles round you are made again every 3 s (mined and placed blocks show); an edit hook if that ever costs
}

static void tiles(Game& g) {
  MapState& s = *g.map;
  if (s.job && s.job->done) {
    for (auto& [t, tile] : s.job->out) s.tiles[t] = std::move(tile), s.made[t] = s.clock;
    s.job.reset();
  }
  if (s.job) return;
  std::vector<Chunk> want;
  float r = std::max(48.0f, on(s, "minimap") ? num(part(s, "minimap"), "range", 32) * 1.5f : 0.0f);
  want_tiles(g, g.player.position, r, want);
  if (on(s, "minimap") && part(s, "minimap").value("fit", false) && s.hi.x > s.lo.x) // the whole level in the box
    want_tiles(g, glm::vec3((s.lo.x + s.hi.x) * 0.5f, 0, (s.lo.y + s.hi.y) * 0.5f), std::max(s.hi.x - s.lo.x, s.hi.y - s.lo.y) * 0.5f + s.cell, want);
  if (s.open) want_tiles(g, s.view, std::max(g.map->w, g.map->h) * 0.5f * s.cell / s.zoom + 8, want);
  auto job = std::make_unique<MapState::Job>();
  for (Chunk t : want)
    if (job->work.size() < 32)
      if (auto f = maker(g, t)) job->work.push_back({t, std::move(f)});
  if (job->work.empty()) return;
  if (!WorldGen::threads) { // tests and --sim: made here and now
    for (auto& [t, f] : job->work) s.tiles[t] = f(), s.made[t] = s.clock;
    return;
  }
  MapState::Job* j = job.get();
  j->t = std::thread([j] {
    for (auto& [t, f] : j->work) j->out.push_back({t, f()});
    j->done = true;
  });
  s.job = std::move(job);
}

// ---------- setup ----------
void Map::setup(Game& g) {
  const json& r = g.rec.is_object() ? g.rec.value("map", json()) : json();
  if (!r.is_object()) return void(g.map = nullptr);
  g.map = std::make_shared<MapState>();
  MapState& s = *g.map;
  s.cfg = merge(DEFAULTS, r);
  s.cell = g.box ? 1.0f : std::max(0.25f, num(s.cfg, "cell", 2));
  s.zoom = num(part(s, "screen"), "zoom", 2);
  s.fog = on(s, "fog"), s.sight = num(part(s, "fog"), "sight", 18), s.dim = num(part(s, "fog"), "dim", 0.45f);
  if (g.box) {
    auto cols = std::make_shared<std::vector<uint32_t>>();
    for (auto& d : g.box->vox.defs) {
      json c = d.value("c", json());
      std::string hex = c.is_string() ? c.get<std::string>() : c.is_object() && c.contains("top") ? c["top"].get<std::string>() : "";
      cols->push_back(hex.empty() || d.value("name", "") == "air" ? 0 : pack(hex_colour(hex)));
    }
    s.block_c = cols;
    if (g.box->saved.is_object() && g.box->saved.contains("map")) load(g, json::parse(g.box->saved["map"].dump())); // the block world's own save
  } else if (!g.has_gen) {
    auto rects = std::make_shared<std::vector<MapState::Rect>>();
    for (const json& it : g.rec.value("items", json::array())) {
      glm::vec3 p = v3(it.value("p", json{0, 0, 0}));
      if (!it.contains("glb")) {
        if (it.contains("s") && !it.value("ghost", 0)) rects->push_back({p, v3(it["s"]), 0, pack(hex_colour(it.value("c", "#808080")))});
      } else if (json side = sidecar(it["glb"]); side.is_object() && side.value("solid", json()).is_array() && !it.value("ghost", 0)) {
        glm::vec3 size = v3(side["solid"]) * it.value("scale", 1.0f); // sidecar: cached by world_build already
        rects->push_back({p + glm::vec3(0, size.y * 0.5f, 0), size, glm::radians(it.value("yaw", 0.0f)), pack(hex_colour("#8a7f6a"))});
      }
    }
    s.rects = rects;
    s.lo = glm::vec2(1e9f), s.hi = glm::vec2(-1e9f);
    for (auto& r : *rects) s.lo = glm::min(s.lo, glm::vec2(r.c.x - r.s.x * 0.5f, r.c.z - r.s.z * 0.5f)), s.hi = glm::max(s.hi, glm::vec2(r.c.x + r.s.x * 0.5f, r.c.z + r.s.z * 0.5f));
    if (rects->empty()) s.lo = s.hi = glm::vec2(0);
  }
}

// ---------- regions ----------
static std::string region_at(const Game& g, glm::vec3 p) {
  const json& list = g.map->cfg.value("regions", json());
  if (list.is_array()) {
    for (auto& r : list) {
      if (r.contains("box")) {
        glm::vec2 a(r["box"][0][0], r["box"][0][1]), b(r["box"][1][0], r["box"][1][1]);
        if (p.x >= std::min(a.x, b.x) && p.x <= std::max(a.x, b.x) && p.z >= std::min(a.y, b.y) && p.z <= std::max(a.y, b.y)) return r.value("name", "");
      } else if (r.contains("at") && glm::length(glm::vec2(p.x - r["at"][0].get<float>(), p.z - r["at"][1].get<float>())) <= r.value("r", 20.0f))
        return r.value("name", "");
    }
    return "";
  }
  if (g.box) {
    const Voxel& v = g.box->vox;
    if (std::string realm = v.realm_at(p.x); !realm.empty()) return v.realms.contains(realm) ? v.realms[realm].value("called", realm) : realm;
    const json& b = v.spec["biomes"];
    int i = Voxel::_biome(v.weights(p.x, p.z));
    return b.is_array() && i < (int)b.size() ? b[i].value("name", "") : "";
  }
  if (g.has_gen) {
    const json& b = g.gen.spec["biomes"];
    int i = const_cast<WorldGen&>(g.gen).ground(p.x, p.z).first;
    return b.is_array() && i < (int)b.size() ? b[i].value("name", "") : "";
  }
  return "";
}
std::string Map::region(const Game& g, glm::vec3 p) { return g.map ? region_at(g, p) : ""; }

// ---------- one play step ----------
bool Map::tick(Game& g, float dt) {
  MapState& s = *g.map;
  s.clock += dt;
  s.eyes = {g.player.position};
  if (g.box)
    for (auto& c : g.box->mobs.live)
      if (c->tame) s.eyes.push_back(c->p); // a pet sees round itself
  for (auto& f : eye_fns()) f(g, s.eyes);
  if (on(s, "fog")) { // what the eyes are near becomes explored
    float r = num(part(s, "fog"), "explore", 14);
    glm::ivec2 here = cell_of(s, g.player.position.x, g.player.position.z);
    if (here != s.last || s.eyes.size() > 1) {
      s.last = here;
      for (glm::vec3 e : s.eyes) {
        glm::ivec2 a = cell_of(s, e.x - r, e.z - r), b = cell_of(s, e.x + r, e.z + r);
        for (int x = a.x; x <= b.x; x++)
          for (int z = a.y; z <= b.y; z++) {
            float dx = (x + 0.5f) * s.cell - e.x, dz = (z + 0.5f) * s.cell - e.z;
            if (dx * dx + dz * dz > r * r) continue;
            int i;
            Chunk t = tile_of({x, z}, i);
            auto& bits = s.seen[t];
            if (bits.none()) g.happened("explored", key(t));
            bits[i] = true;
          }
      }
    }
  }
  std::string here = region_at(g, g.player.position); // the area you are in: its name shown on entering
  if (!here.empty() && here != s.region) {
    s.region = s.shown = here, s.shown_t = 3;
    g.happened("region", here);
  }
  s.shown_t = std::max(0.0f, s.shown_t - dt);
  if (on(s, "screen") && !g.ai && !g.typing && g.keys) { // the map screen: its key opens and shuts it (the human's)
    bool k = g.held("map"); // the key table (game.h)
    if (k && !s.held) {
      s.open = !s.open, s.view = g.player.position, s.buttons = 0;
      g.happened("map", s.open ? "open" : "close");
      if (g.mouse) g.mouse(!s.open && g.fp);
    }
    s.held = k;
  } else if (s.open && g.ai) s.open = false;
  if (s.open) {
    static const uint8_t blank[512] = {};
    const uint8_t* k = g.keys;
    auto key = [&](int a, int b) { return (float)(k[a] || k[b]); };
    const json& sc = part(s, "screen");
    float pan = num(sc, "pan", 60) * 2 / s.zoom * dt;
    s.view.x += (key(SDL_SCANCODE_D, SDL_SCANCODE_RIGHT) - key(SDL_SCANCODE_A, SDL_SCANCODE_LEFT)) * pan;
    s.view.z += (key(SDL_SCANCODE_S, SDL_SCANCODE_DOWN) - key(SDL_SCANCODE_W, SDL_SCANCODE_UP)) * pan;
    float zmin = sc.contains("zooms") ? sc["zooms"][0].get<float>() : 0.5f, zmax = sc.contains("zooms") ? sc["zooms"][1].get<float>() : 8.0f;
    s.zoom = std::clamp(s.zoom * powf(1.6f, (key(g.key("map_zoom_in"), SDL_SCANCODE_PAGEUP) - key(g.key("map_zoom_out"), SDL_SCANCODE_PAGEDOWN)) * dt), zmin, zmax);
    if (k[SDL_SCANCODE_RETURN] || k[SDL_SCANCODE_SPACE]) set_waypoint(g, glm::vec3(s.view.x, 0, s.view.z)); // the middle of the screen
    if (k[SDL_SCANCODE_BACKSPACE] && !none(s.way)) set_waypoint(g, glm::vec3(INF));
    g.keys = blank; // the body stands while the map is open
  }
  if (!none(s.way) && glm::length(glm::vec2(s.way.x - g.player.position.x, s.way.z - g.player.position.z)) < 3) set_waypoint(g, glm::vec3(INF)); // reached
  tiles(g);
  return s.open;
}

void Map::input(Game& g, glm::vec2 pointer, uint32_t buttons, int w, int h) {
  if (!g.map) return;
  MapState& s = *g.map;
  s.w = w, s.h = h;
  uint32_t down = buttons & ~s.buttons;
  s.pointer = pointer, s.buttons = buttons;
  if (!s.open || g.ai) return;
  glm::vec3 at(s.view.x + (pointer.x - w * 0.5f) * s.cell / s.zoom, 0, s.view.z + (pointer.y - h * 0.5f) * s.cell / s.zoom);
  if (down & 1) set_waypoint(g, at);
  if (down & 4) set_waypoint(g, glm::vec3(INF));
}

bool Map::wheel(Game& g, int steps) {
  if (!g.map || !g.map->open) return false;
  const json& sc = part(*g.map, "screen");
  float zmin = sc.contains("zooms") ? sc["zooms"][0].get<float>() : 0.5f, zmax = sc.contains("zooms") ? sc["zooms"][1].get<float>() : 8.0f;
  g.map->zoom = std::clamp(g.map->zoom * powf(1.25f, (float)steps), zmin, zmax);
  return true;
}

// ---------- what the map shows ----------
std::vector<Blip> Map::blips(const Game& g) {
  std::vector<Blip> out;
  if (!g.map) return out;
  const MapState& s = *g.map;
  auto mobs = [&](const Mobs& m) {
    for (auto& c : m.live)
      if (c->hp > 0) {
        std::string kind = c->tame ? "ally" : "creature";
        if (Tac::blip(g, *c, kind)) out.push_back({kind, c->p, c->name}); // tactical.h: a foe only when seen or revealed
      }
  };
  if (g.box) mobs(g.box->mobs);
  if (g.arena) mobs(g.arena->mobs);
  for (auto& c : g.creatures) { // a walking sim's wandering critters
    const World* w = c.chunk.first == INT_MIN ? &g.level : g.gen.chunks.count(c.chunk) ? &g.gen.chunks.at(c.chunk) : nullptr;
    if (w && c.item < (int)w->items.size()) out.push_back({"creature", glm::vec3(w->items[c.item].at[3]), w->items[c.item].glb});
  }
  for (auto& [ch, list] : g.gen.notables)
    for (auto& n : list)
      if (!g.gen.seen.count(n.key)) out.push_back({n.use.value("take", 0.0) != 0 ? "pickup" : "sight", n.at, n.name});
  if (g.prog)
    for (auto& t : g.prog->takes)
      if (!g.flag(t.id)) out.push_back({"pickup", t.at, t.name});
  if (g.rec.contains("goal")) out.push_back({"objective", v3(g.rec["goal"]), "goal"});
  else if (g.has_gen)
    if (glm::vec3 gate = const_cast<WorldGen&>(g.gen).next_gate(g.player.position); !none(gate)) out.push_back({"objective", gate, "gate"});
  for (auto& m : s.cfg["markers"])
    if (m.contains("at")) out.push_back({m.value("kind", "marker"), glm::vec3(m["at"][0].get<float>(), 0, m["at"][1].get<float>()), m.value("name", "")});
  if (!none(s.way)) out.push_back({"waypoint", s.way, "waypoint"});
  for (auto& f : blip_fns()) f(g, out);
  if (on(s, "fog")) { // creatures out of sight are left off; things never explored are not known yet
    bool hide = part(s, "fog").value("hide", true);
    std::erase_if(out, [&](const Blip& b) { return ((b.kind == "creature") && hide && !seen(g, b.at)) || ((b.kind == "pickup" || b.kind == "sight") && !explored(g, b.at)); });
  }
  return out;
}

// One cell's colour as the map shows it: the picture, darker out of sight, black where never explored.
struct Look { Chunk t{INT_MIN, 0}; const MapState::Tile* tile = nullptr; const std::bitset<MapState::T * MapState::T>* bits = nullptr; }; // the last tile met (a row stays in one)
static glm::vec4 shade(const Game& g, float x, float z, Look& l) {
  const MapState& s = *g.map;
  int i;
  Chunk t = tile_of(cell_of(s, x, z), i);
  if (t != l.t) {
    auto a = s.tiles.find(t);
    auto b = s.seen.find(t);
    l.t = t, l.tile = a == s.tiles.end() ? nullptr : &a->second, l.bits = b == s.seen.end() ? nullptr : &b->second;
  }
  bool fog = s.fog;
  if (fog && (!l.bits || !(*l.bits)[i])) return glm::vec4(0.04f, 0.05f, 0.06f, 1);
  glm::vec3 c = l.tile && (*l.tile)[i] ? unpack((*l.tile)[i]) : glm::vec3(0.1f, 0.12f, 0.13f);
  if (fog && !Map::seen(g, glm::vec3(x, 0, z))) c *= s.dim;
  return glm::vec4(c, 1);
}

static glm::vec4 colour_of(const MapState& s, const std::string& kind) {
  const json& b = s.cfg["blips"];
  return b.contains(kind) && b[kind].contains("c") ? glm::vec4(hex_colour(b[kind]["c"]), 1) : glm::vec4(1, 0.4f, 0.9f, 1);
}
static bool shown(const MapState& s, const std::string& kind) { const json& b = s.cfg["blips"]; return !b.contains(kind) || b[kind].value("on", true); }
static bool edge(const MapState& s, const std::string& kind) { const json& b = s.cfg["blips"]; return b.contains(kind) && b[kind].value("edge", false); }

static void dot(UiCanvas& cv, float x, float y, glm::vec4 c) { // one opaque-ish pixel, written straight (the maps' many pixels; Ui::fill per pixel cost ms)
  int ix = (int)x, iy = (int)y;
  if (ix < 0 || iy < 0 || ix >= cv.w || iy >= cv.h) return;
  uint8_t* p = cv.px + ((size_t)(cv.h - 1 - iy) * cv.w + ix) * 4;
  for (int k = 0; k < 3; k++) p[k] = (uint8_t)std::clamp(p[k] + (c[k] * 255 - p[k]) * c.a + 0.5f, 0.0f, 255.0f);
  p[3] = 255;
}
// Words drawn once into a small mask (text / outline) and stamped after: drawing or measuring a word through hud_put_text
// costs about 0.3 ms a call, and the compass alone draws several a frame.
struct Stamp { int w = 0; std::vector<uint8_t> m; }; // m: 0 clear, 1 outline, 2 text; rows of SW, top row first
static constexpr int SW = 200, SH = 16, SX = 3, SY = 3;
static const Stamp& stamp(const std::string& t, int o) {
  static std::map<std::pair<std::string, int>, Stamp> cache;
  auto k = std::make_pair(t, o);
  if (auto it = cache.find(k); it != cache.end()) return it->second;
  if (cache.size() > 256) cache.clear();
  Stamp& s = cache[k];
  std::vector<uint8_t> black(SW * SH * 4, 0), white(SW * SH * 4, 255);
  hud_put_text(black.data(), SW, SH, 8, SX, SY, glm::vec4(1), t, o), hud_put_text(white.data(), SW, SH, 8, SX, SY, glm::vec4(1), t, o);
  s.w = (int)hud_text_w(8, t), s.m.assign(SW * SH, 0);
  for (int y = 0; y < SH; y++)
    for (int x = 0; x < SW; x++) {
      size_t i = ((size_t)(SH - 1 - y) * SW + x) * 4; // the buffers are bottom row first
      s.m[y * SW + x] = black[i] > 127 ? 2 : white[i] < 128 ? 1 : 0;
    }
  return s;
}
static float text_w(const std::string& t) { return (float)stamp(t, 0).w; }
static void outlined(UiCanvas& cv, float x, float y, const std::string& t, glm::vec4 c, int o = 1) {
  const Stamp& s = stamp(t, o);
  int x0 = (int)roundf(x) - SX, y0 = (int)roundf(y) - SY;
  for (int yy = 0; yy < SH; yy++)
    for (int xx = 0; xx < SW; xx++)
      if (uint8_t m = s.m[yy * SW + xx]) dot(cv, (float)(x0 + xx), (float)(y0 + yy), m == 2 ? c : glm::vec4(0, 0, 0, c.a));
}

static void minimap(const Game& g, UiCanvas& cv) {
  const MapState& s = *g.map;
  const json& m = part(s, "minimap");
  int S = (int)num(m, "size", 56);
  float ax = m.contains("at") ? m["at"][0].get<float>() : -4, ay = m.contains("at") ? m["at"][1].get<float>() : 24;
  float x0 = ax < 0 ? cv.w + ax - S : ax, y0 = ay < 0 ? cv.h + ay - S : ay;
  if (glm::vec4 box = Ui::art_rect(g, "hud", m.value("art_box", "MINIMAP"), cv.w, cv.h); box.z > 8 && g.state == "play") // screen_art: the HUD picture's minimap box
    S = (int)std::min(box.z, box.w), x0 = box.x + (box.z - S) * 0.5f, y0 = box.y + (box.w - S) * 0.5f;
  float R = num(m, "range", 32), per = R / (S * 0.5f);
  bool rot = m.value("rotate", false), round = m.value("round", false);
  glm::vec3 p = g.player.position;
  const bool fit = m.value("fit", false) && !rot && s.hi.x > s.lo.x; // "fit": the level's bounds fill the box, the player a dot where it stands
  if (fit) p = glm::vec3((s.lo.x + s.hi.x) * 0.5f, 0, (s.lo.y + s.hi.y) * 0.5f), R = std::max(s.hi.x - s.lo.x, s.hi.y - s.lo.y) * 0.5f + s.cell, per = R / (S * 0.5f);
  float yaw = rot ? g.yaw : 0, cy = cosf(yaw), sy = sinf(yaw);
  auto world = [&](float sx, float sz) { return glm::vec2(p.x + (cy * sx + sy * sz) * per, p.z + (-sy * sx + cy * sz) * per); }; // screen right / down to world
  float half = S * 0.5f;
  if (!round) Ui::fill(cv, x0 - 1, y0 - 1, (float)S + 2, (float)S + 2, glm::vec4(1, 0.91f, 0.63f, 0.9f));
  if (s.dark) {
    Ui::fill(cv, x0, y0, (float)S, (float)S, glm::vec4(0, 0, 0, 1));
    outlined(cv, x0 + 4, y0 + half - 4, "NO SIGNAL", glm::vec4(0.9f, 0.3f, 0.3f, 1));
    return;
  }
  Look look;
  for (int py = 0; py < S; py++)
    for (int px = 0; px < S; px++) {
      float sx = px - half + 0.5f, sz = py - half + 0.5f;
      if (round && sx * sx + sz * sz > half * half) continue;
      if (round && sx * sx + sz * sz > (half - 1) * (half - 1)) { dot(cv, x0 + px, y0 + py, glm::vec4(1, 0.91f, 0.63f, 0.9f)); continue; } // the rim
      glm::vec2 w = world(sx, sz);
      dot(cv, x0 + px, y0 + py, shade(g, w.x, w.y, look));
    }
  for (const Blip& b : Map::blips(g)) {
    if (!shown(s, b.kind)) continue;
    glm::vec2 d(b.at.x - p.x, b.at.z - p.z);
    glm::vec2 q(cy * d.x - sy * d.y, sy * d.x + cy * d.y); // world to screen (the inverse turn)
    q /= per;
    float lim = half - 2;
    bool out = round ? glm::length(q) > lim : std::max(fabsf(q.x), fabsf(q.y)) > lim;
    if (out && !edge(s, b.kind)) continue;
    if (out) q *= lim / (round ? glm::length(q) : std::max(fabsf(q.x), fabsf(q.y)));
    Ui::fill(cv, x0 + half + q.x - 1, y0 + half + q.y - 1, 3, 3, colour_of(s, b.kind));
  }
  glm::vec2 f = rot ? glm::vec2(0, -1) : glm::vec2(-sinf(g.yaw), -cosf(g.yaw)); // the player: white, a dot ahead
  const glm::vec2 me = fit ? glm::vec2(g.player.position.x - p.x, g.player.position.z - p.z) / per : glm::vec2(0);
  Ui::fill(cv, x0 + half + me.x - 1, y0 + half + me.y - 1, 3, 3, glm::vec4(1));
  Ui::fill(cv, x0 + half + me.x + roundf(f.x * 2.5f), y0 + half + me.y + roundf(f.y * 2.5f), 1, 1, glm::vec4(1));
}

static void compass(const Game& g, UiCanvas& cv) {
  const MapState& s = *g.map;
  const json& c = part(s, "compass");
  float W = num(c, "w", 120), span = glm::radians(num(c, "span", 180)), x0 = floorf((cv.w - W) / 2), y = num(c, "y", 2), mid = x0 + W / 2;
  Ui::fill(cv, x0, y, W, 9, glm::vec4(0, 0, 0, 0.45f));
  auto at = [&](float bearing) { return mid - angle_difference(g.yaw, bearing) / span * W; }; // bearing: a yaw (0 north, +90 west)
  static const char* names[] = {"N", "NW", "W", "SW", "S", "SE", "E", "NE"};
  for (int i = 0; i < 8; i++) {
    float x = at(i * 3.14159265f / 4);
    if (x < x0 + 2 || x > x0 + W - 2) continue;
    if (i % 2) Ui::fill(cv, x, y + 6, 1, 3, glm::vec4(1, 1, 1, 0.6f));
    else outlined(cv, x - text_w(names[i]) / 2, y, names[i], i == 0 ? glm::vec4(1, 0.5f, 0.4f, 1) : glm::vec4(1), 0); // on the strip: no outline
  }
  for (const Blip& b : Map::blips(g)) // where the objectives, markers and the waypoint lie
    if (edge(s, b.kind) && shown(s, b.kind)) {
      glm::vec3 d = b.at - g.player.position;
      float x = std::clamp(at(atan2f(-d.x, -d.z)), x0 + 1, x0 + W - 2);
      Ui::fill(cv, x - 1, y + 8, 3, 2, colour_of(s, b.kind));
    }
  Ui::fill(cv, mid, y + 8, 1, 2, glm::vec4(1, 0.9f, 0.3f, 1));
}

static void screen(const Game& g, UiCanvas& cv) {
  const MapState& s = *g.map;
  float x0 = 4, y0 = 4, W = cv.w - 8.0f, H = cv.h - 8.0f, per = s.cell / s.zoom;
  Ui::panel(cv, x0 - 2, y0 - 2, W + 4, H + 4);
  Look look;
  int last_row = INT_MIN;
  for (int py = 0; py < (int)H; py++) { // one sample a cell: a pixel in the cell before copies it, a row of the row before (zoomed in, most pixels)
    float z = s.view.z + (y0 + py + 0.5f - cv.h * 0.5f) * per;
    int row = (int)floorf(z / s.cell), iy = (int)y0 + py;
    if (row == last_row && iy > 0 && iy < cv.h) {
      memcpy(cv.px + ((size_t)(cv.h - 1 - iy) * cv.w + (int)x0) * 4, cv.px + ((size_t)(cv.h - iy) * cv.w + (int)x0) * 4, (size_t)W * 4);
      continue;
    }
    last_row = row;
    int last_col = INT_MIN;
    glm::vec4 c(0);
    for (int px = 0; px < (int)W; px++) {
      float x = s.view.x + (x0 + px + 0.5f - cv.w * 0.5f) * per;
      if (int col = (int)floorf(x / s.cell); col != last_col) last_col = col, c = shade(g, x, z, look);
      dot(cv, x0 + px, (float)iy, c);
    }
  }
  auto scr = [&](glm::vec3 p) { return glm::vec2(cv.w * 0.5f + (p.x - s.view.x) / per, cv.h * 0.5f + (p.z - s.view.z) / per); };
  auto inside = [&](glm::vec2 q) { return q.x >= x0 + 1 && q.y >= y0 + 1 && q.x < x0 + W - 1 && q.y < y0 + H - 1; };
  if (const json& list = s.cfg.value("regions", json()); list.is_array()) // the areas' names where they lie (explored ones)
    for (auto& r : list) {
      glm::vec3 c = r.contains("box") ? glm::vec3((r["box"][0][0].get<float>() + r["box"][1][0].get<float>()) / 2, 0, (r["box"][0][1].get<float>() + r["box"][1][1].get<float>()) / 2)
                                      : r.contains("at") ? glm::vec3(r["at"][0].get<float>(), 0, r["at"][1].get<float>()) : glm::vec3(INF);
      std::string n = r.value("name", "");
      if (glm::vec2 q = scr(c); !none(c) && inside(q) && Map::explored(g, c)) outlined(cv, q.x - text_w(n) / 2, q.y - 4, n, glm::vec4(0.85f, 0.9f, 1, 0.85f));
    }
  for (const Blip& b : Map::blips(g)) {
    glm::vec2 q = scr(b.at);
    if (!shown(s, b.kind) || !inside(q)) continue;
    Ui::fill(cv, q.x - 1, q.y - 1, 3, 3, colour_of(s, b.kind));
    if (b.kind == "marker" || b.kind == "objective") outlined(cv, q.x + 3, q.y - 4, b.name, colour_of(s, b.kind));
  }
  glm::vec2 me = scr(g.player.position), f(-sinf(g.yaw), -cosf(g.yaw));
  if (inside(me)) Ui::fill(cv, me.x - 1, me.y - 1, 3, 3, glm::vec4(1)), Ui::fill(cv, me.x + roundf(f.x * 3), me.y + roundf(f.y * 3), 1, 1, glm::vec4(1));
  Ui::fill(cv, cv.w * 0.5f - 3, cv.h * 0.5f, 7, 1, glm::vec4(1, 1, 1, 0.5f)), Ui::fill(cv, cv.w * 0.5f, cv.h * 0.5f - 3, 1, 7, glm::vec4(1, 1, 1, 0.5f));
  outlined(cv, x0 + 3, y0 + 2, "MAP" + (s.region.empty() ? "" : ": " + s.region), glm::vec4(1, 0.91f, 0.63f, 1), 0);
  int pct = (int)roundf(Map::part_explored(g, g.player.position, 48) * 100);
  std::string hint = "WASD PAN  Q/E ZOOM  CLICK WAYPOINT  " + std::to_string(pct) + "% NEAR";
  outlined(cv, x0 + 3, y0 + H - 11, hint, glm::vec4(1, 1, 1, 0.8f), 0);
}

void Map::draw(const Game& g, UiCanvas& cv) {
  if (!g.map || g.state != "play" || g.pause_on) return;
  const MapState& s = *g.map;
  if (s.open) return screen(g, cv);
  if (on(s, "minimap")) minimap(g, cv);
  if (on(s, "compass")) compass(g, cv);
  if (s.shown_t > 0 && !s.shown.empty()) { // an area's name on entering it
    glm::vec4 c(1, 0.95f, 0.8f, std::min(1.0f, s.shown_t / 0.5f));
    outlined(cv, floorf((cv.w - text_w(s.shown)) / 2), floorf(cv.h * 0.22f), s.shown, c);
  }
}

// ---------- the auto-player ----------
glm::vec3 Map::unexplored(Game& g, glm::vec3 heading) {
  if (!g.map || !g.map->cfg.value("bot", true) || !on(*g.map, "fog")) return glm::vec3(INF);
  MapState& s = *g.map;
  glm::vec3 p = g.player.position;
  float r0 = num(part(s, "fog"), "explore", 14) * 2, base = atan2f(heading.x, heading.z);
  for (float cone : {1.05f, 2.1f, 3.15f}) // ahead first, then wider
    for (float r = r0; r <= 240; r += s.cell * 4)
      for (int k = 0; k <= 12; k++) {
        float a = base + (k % 2 ? 1 : -1) * ((k + 1) / 2) * cone / 6;
        glm::vec3 at = p + glm::vec3(sinf(a), 0, cosf(a)) * r;
        if (explored(g, at)) continue;
        if (g.has_gen && const_cast<WorldGen&>(g.gen).ground(at.x, at.z).second == 2) continue; // not into water
        static const char* dirs[] = {"north", "north-west", "west", "south-west", "south", "south-east", "east", "north-east"};
        int d = ((int)lroundf(atan2f(-(at.x - p.x), -(at.z - p.z)) / (3.14159265f / 4)) % 8 + 8) % 8;
        s.why = "map: heading for unexplored ground " + std::to_string((int)r) + " m " + dirs[d] + ", waypoint set (" +
                std::to_string((int)roundf(part_explored(g, p, 48) * 100)) + "% explored round here)";
        if (none(s.way) || glm::distance(s.way, at) > 1) set_waypoint(g, at);
        return at;
      }
  s.why = "map: everything near is explored";
  return glm::vec3(INF);
}

std::string Map::plan(const Game& g) { return g.map ? g.map->why : ""; }

// ---------- saving: explored cells and the waypoint (Progress::part, the block world's save, the live rebuild) ----------
json Map::save(const Game& g) {
  const MapState& s = *g.map;
  json t = json::object();
  static const char* hex = "0123456789abcdef";
  for (auto& [c, bits] : s.seen) {
    std::string h(MapState::T * MapState::T / 4, '0');
    for (int i = 0; i < MapState::T * MapState::T; i++)
      if (bits[i]) h[i / 4] = hex[(h[i / 4] <= '9' ? h[i / 4] - '0' : h[i / 4] - 'a' + 10) | 1 << (i % 4)];
    t[key(c)] = h;
  }
  return {{"cell", s.cell}, {"tiles", t}, {"way", none(s.way) ? json() : json{s.way.x, s.way.y, s.way.z}}};
}

void Map::load(Game& g, const json& j) {
  if (!g.map || !j.is_object() || j.value("cell", 0.0f) != g.map->cell) return; // another cell size: started again
  MapState& s = *g.map;
  s.seen.clear();
  json tiles = j.value("tiles", json::object());
  for (auto& [k, h] : tiles.items()) {
    Chunk c;
    if (sscanf(k.c_str(), "%d,%d", &c.first, &c.second) != 2 || !h.is_string()) continue;
    std::string v = h.get<std::string>();
    auto& bits = s.seen[c];
    for (int i = 0; i < MapState::T * MapState::T && i / 4 < (int)v.size(); i++) {
      char ch = v[i / 4];
      int n = ch <= '9' ? ch - '0' : ch - 'a' + 10;
      bits[i] = (n >> (i % 4)) & 1;
    }
  }
  s.way = j.contains("way") && j["way"].is_array() ? v3(j["way"]) : glm::vec3(INF);
  s.last = glm::ivec2(INT_MIN);
}

static bool map_part = Progress::part(
    "map", [](Game& g) { return g.map ? Map::save(g) : json(); },
    [](Game& g, const json& j, bool died) {
      if (!died) Map::load(g, j); // what you have seen stays seen through a death
    });
