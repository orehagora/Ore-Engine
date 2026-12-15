#include "voxel.h"
#include "log.h"
#include <chrono>
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>
#include <stb_image.h>
#include <windows.h>
using nlohmann::json;

static const glm::ivec3 DIRS[6] = {{1, 0, 0}, {-1, 0, 0}, {0, 1, 0}, {0, -1, 0}, {0, 0, 1}, {0, 0, -1}};
static const double SHADE[6] = {0.8, 0.8, 1.0, 0.55, 0.68, 0.68}; // sides, top, bottom: blocks read as blocks without shadows
static const double BLEND = 0.14;
static const char* ORES = R"([{"block": "copper_ore", "n": 22, "y": [6, 30]}, {"block": "iron_ore", "n": 12, "y": [3, 22]}, {"block": "crystal_ore", "n": 2, "y": [2, 10]}])";

static double num(const json& d, const char* k, double fallback) { return d.contains(k) && d[k].is_number() ? d[k].get<double>() : fallback; }
static bool truthy(const json& d, const char* k) { return d.contains(k) && (d[k].is_boolean() ? d[k].get<bool>() : d[k].is_number() ? d[k].get<double>() != 0 : !d[k].is_null()); }
static int idx_of(const std::map<std::string, int>& ids, const std::string& name, int fallback) { auto it = ids.find(name); return it == ids.end() ? fallback : it->second; }

static void noise(FastNoiseLite& n, int seed, double across) {
  n.SetNoiseType(FastNoiseLite::NoiseType_OpenSimplex2S); // Godot's default type, "Simplex Smooth"
  n.SetSeed(seed);
  n.SetFrequency(float(1.0 / across));
  n.SetFractalType(FastNoiseLite::FractalType_None);
  n.SetFractalOctaves(5);
}

void Voxel::setup(const json& s, glm::vec3 around) {
  spec = s;
  radius = (int)num(s, "radius", 4);
  water = (int)num(s, "water", 17);
  json blocks = read_json(res_path("res://game/sandbox/blocks.json"));
  for (auto& d : blocks.value("blocks", json::array())) defs.push_back(d);
  for (size_t i = 0; i < defs.size(); i++) ids[defs[i]["name"]] = (int)i;
  for (auto& d : defs) // a shaped block ("of") looks and mines like that block
    if (d.contains("of") && ids.count(d["of"]))
      for (const char* k : {"tex", "c", "hard", "tool", "tier"})
        if (!d.contains(k) && defs[ids[d["of"]]].contains(k)) d[k] = defs[ids[d["of"]]][k];
  int seed_value = (int)num(s, "seed", 1);
  double scale = num(s, "biome_scale", 220);
  noise(_temp, seed_value + 0, scale), noise(_moist, seed_value + 3, scale * 0.8), noise(_hills, seed_value + 5, 140.0);
  noise(_rolls, seed_value + 6, 26.0), noise(_ridge, seed_value + 8, 70.0);
  _hills.SetFractalType(FastNoiseLite::FractalType_FBm);
  _hills.SetFractalOctaves(3);
  realms = read_json(res_path("res://game/sandbox/realms.json")).value("realms", json::object());
  _melt = idx_of(ids, "melt", -2);
  noise(_cave_a, seed_value + 11, 22.0), noise(_cave_b, seed_value + 12, 22.0), noise(_hall, seed_value + 13, 30.0);
  noise(_rn, seed_value + 21, 34.0), noise(_rn2, seed_value + 22, 18.0);
  size_t n = s["biomes"].size();
  for (size_t i = 0; i < n; i++) {
    const json& b = s["biomes"][i];
    double t = i / std::max(1.0, n - 1.0);
    _at.push_back(b.contains("at") ? glm::vec2(b["at"][0].get<float>(), b["at"][1].get<float>()) : glm::vec2((float)(-0.4 + (0.4 - -0.4) * t), 0.0f));
  }
  for (int f = 0; f < 6; f++) {
    glm::vec3 nrm(DIRS[f]);
    int a = f < 2 ? 0 : f < 4 ? 1 : 2;
    glm::vec3 u(0);
    u[(a + 1) % 3] = 1;
    glm::vec3 v = glm::cross(nrm, u);
    glm::vec3 ks[4] = {nrm - u - v, nrm + u - v, nrm + u + v, nrm - u + v}; // the winding ps1_world.gd _box uses
    for (int k = 0; k < 4; k++) {
      glm::vec3 p = glm::vec3(0.5f) + ks[k] * 0.5f;
      _corner[f][k] = p;
      _uv[f][k] = a == 1 ? glm::vec2(p.x, p.z) : glm::vec2(a == 0 ? p.z : p.x, 1.0f - p.y);
    }
  }
  _textures();
  if (plan) plan();
  bool keep = sync;
  sync = true; // the first few chunks at once, so the game starts on solid ground
  Chunk c = chunk_of(around);
  for (int dz = -2; dz <= 2; dz++)
    for (int dx = -2; dx <= 2; dx++) _start_data({c.first + dx, c.second + dz});
  for (int dz = -1; dz <= 1; dz++)
    for (int dx = -1; dx <= 1; dx++) _start_mesh({c.first + dx, c.second + dz});
  sync = keep;
}

static Voxel::Img load_rgb(const std::string& path) {
  Voxel::Img img;
  int c;
  uint8_t* px = stbi_load(path.c_str(), &img.w, &img.h, &c, 3);
  if (!px) { log_line("cannot read picture %s", path.c_str()); img.w = img.h = 64, img.rgb.assign(64 * 64 * 3, 255); return img; }
  img.rgb.assign(px, px + img.w * img.h * 3);
  stbi_image_free(px);
  return img;
}

static GdColor get_pixel(const Voxel::Img& img, int x, int y) {
  const uint8_t* p = &img.rgb[(y * img.w + x) * 3];
  return {p[0] / 255.0f, p[1] / 255.0f, p[2] / 255.0f, 1};
}
static void set_pixel(Voxel::Img& img, int x, int y, GdColor c) { // Image::set_pixel: CLAMP(v * 255.0, 0, 255), truncated
  if (x < 0 || y < 0 || x >= img.w || y >= img.h) return;
  uint8_t* p = &img.rgb[(y * img.w + x) * 3];
  float v[3] = {c.r, c.g, c.b};
  for (int i = 0; i < 3; i++) p[i] = (uint8_t)std::clamp(v[i] * 255.0, 0.0, 255.0);
}

// One texture layer per grey texture a block uses, plus an ore picture per ore and five crack pictures; mipmapped.
void Voxel::_textures() {
  json pal = spec.value("palette", json::object());
  std::map<std::string, int> by_tex;
  size_t nids = defs.size();
  _lay.assign(nids * 6, 0), _tint.assign(nids * 6, GdColor{0, 0, 0, 0});
  _solid.assign(nids, 0), _opaque.assign(nids, 0), _small.assign(nids, 0), _cross.assign(nids, 0), _level.assign(nids, 0);
  _scale.assign(nids, glm::vec3(0)), _centre.assign(nids, glm::vec3(0)), _parts.assign(nids, {});
  for (size_t id = 0; id < nids; id++) {
    json& d = defs[id];
    _solid[id] = d.value("solid", true) ? 1 : 0;
    _level[id] = (uint8_t)num(d, "level", 0);
    _parts[id] = form_boxes(d);
    json b = d.contains("box") ? d["box"] : d.value("shape", "") == "small" ? json{0.2, 0.6, 0.2} : json::array();
    _small[id] = !b.empty() || !_parts[id].empty() ? 1 : 0; // a slab or stair: every face drawn, no neighbour's hidden
    if (!b.empty()) { // sits on the cell's floor, centred, moved by "off"
      json off = d.value("off", json{0, 0, 0});
      _scale[id] = {b[0].get<float>(), b[1].get<float>(), b[2].get<float>()};
      _centre[id] = {(float)(0.5 + off[0].get<double>()), (float)(b[1].get<double>() * 0.5 + off[1].get<double>()), (float)(0.5 + off[2].get<double>())};
      _cross[id] = truthy(d, "cross") ? 1 : 0;
    }
    _opaque[id] = id > 0 && d.value("solid", true) && _small[id] == 0 && d["name"] != "water" && !truthy(d, "glass") && !d.contains("model") ? 1 : 0;
    if (d.contains("model")) models[(int)id] = d["model"];
    if (id == 0) continue;
    for (int f = 0; f < 6; f++) {
      std::string face = f == 2 ? "top" : f == 3 ? "bottom" : "side";
      std::string tx = d["tex"].is_string() ? d["tex"].get<std::string>() : d["tex"][face].get<std::string>();
      GdColor col = color_html(d["c"].is_string() ? d["c"].get<std::string>() : d["c"][face].get<std::string>());
      if (pal.contains(d["name"].get<std::string>()) && (d["c"].is_string() || face == "top")) col = color_html(pal[d["name"].get<std::string>()]);
      std::string key = tx + (d.contains("ore") ? "|ore" + d["ore"].get<std::string>() + to_html(col) : "");
      if (!by_tex.count(key)) {
        Img img = load_rgb(res_path("res://assets/textures/" + tx + ".png"));
        if (d.contains("ore")) img = _ore(img, col, color_html(d["ore"]), gd_hash(d["name"]));
        by_tex[key] = (int)images.size();
        images.push_back(std::move(img));
      }
      _lay[id * 6 + f] = by_tex[key];
      if (d.contains("ore")) col = {1, 1, 1, 1}; // the ore picture carries its own colours
      // the shader: 0 glows, 0.5 is glass, 0.8 a box with black texels cut out (ladder, crops)
      col.a = truthy(d, "glow") ? 0.0f : truthy(d, "glass") ? 0.5f : !b.empty() ? 0.8f : 1.0f;
      _tint[id * 6 + f] = col;
    }
  }
  crack_layer = (int)images.size();
  for (int stage = 0; stage < 5; stage++) images.push_back(_cracks(stage));
  std::vector<std::vector<uint8_t>> layers;
  for (auto& img : images) {
    std::vector<uint8_t> rgba(img.w * img.h * 4, 255);
    for (int i = 0; i < img.w * img.h; i++) std::copy_n(&img.rgb[i * 3], 3, &rgba[i * 4]);
    layers.push_back(std::move(rgba));
  }
  tex = texture_array_create(layers, 64, 64);
}

// Stone in its own colour with flecks of the ore's (the block is then drawn untinted).
Voxel::Img Voxel::_ore(const Img& grey, GdColor stone, GdColor fleck, uint32_t seed_value) {
  Img img{grey.w, grey.h, std::vector<uint8_t>(grey.w * grey.h * 3, 0)};
  GdColor s = srgb_to_linear(stone);
  s = {s.r * 2.0f, s.g * 2.0f, s.b * 2.0f, s.a * 2.0f}; // what the shader's gain does to the grey
  for (int y = 0; y < img.h; y++)
    for (int x = 0; x < img.w; x++) {
      GdColor g = srgb_to_linear(get_pixel(grey, x, y));
      set_pixel(img, x, y, linear_to_srgb(GdColor{(float)std::min((double)g.r * s.r, 1.0), (float)std::min((double)g.g * s.g, 1.0), (float)std::min((double)g.b * s.b, 1.0), 1}));
    }
  GodotRng rng(seed_value);
  GdColor f = srgb_to_linear(fleck);
  f = {f.r * 0.5f, f.g * 0.5f, f.b * 0.5f, f.a * 0.5f};
  for (int i = 0; i < 11; i++) { // clusters of a few pixels, a dark edge under each
    int cx = rng.range(4, 59);
    int cy = rng.range(4, 59);
    for (int k = 0; k < 7; k++) {
      int px = rng.range(-2, 2);
      int py = rng.range(-2, 2);
      px += cx, py += cy;
      float m = rng.range(0.8f, 1.15f);
      set_pixel(img, px, py, linear_to_srgb(GdColor{f.r * m, f.g * m, f.b * m, f.a * m}));
      GdColor under = get_pixel(img, px, py + 1);
      set_pixel(img, px, py + 1, {under.r * (1.0f - 0.35f), under.g * (1.0f - 0.35f), under.b * (1.0f - 0.35f), 1});
    }
  }
  return img;
}

// A crack picture: white (no change) with dark lines that grow from the middle, more at each stage.
Voxel::Img Voxel::_cracks(int stage) {
  Img img{64, 64, std::vector<uint8_t>(64 * 64 * 3, 255)};
  GodotRng rng(77);
  for (int line = 0; line < 3 + stage * 3; line++) {
    float px = rng.range(-10.0f, 10.0f);
    float py = rng.range(-10.0f, 10.0f);
    glm::vec2 p = glm::vec2(32, 32) + glm::vec2(px, py);
    float angle = (float)(rng.randf() * 6.283185307179586);
    glm::vec2 dir(cosf(angle), sinf(angle));
    double length = (8 + stage * 7) * (double)rng.range(0.6f, 1.2f);
    for (int step = 0; step < (int)length; step++) {
      float by = rng.range(-0.5f, 0.5f), sine = sinf(by), cosi = cosf(by);
      dir = glm::vec2(dir.x * cosi - dir.y * sine, dir.x * sine + dir.y * cosi);
      p += dir;
      if (p.x >= 0 && p.y >= 0 && p.x < 63 && p.y < 63) set_pixel(img, (int)p.x, (int)p.y, {0.22f, 0.2f, 0.2f, 1});
    }
  }
  return img;
}

// A shaped block's boxes in its cell: "slab" the lower half; "stair" the lower half and the upper half on the side
// it rises to ("face" n -z, s +z, e +x, w -x). [] for any other block.
std::vector<Aabb> Voxel::form_boxes(const json& d) {
  std::string form = d.value("form", "");
  if (form.empty()) return {};
  std::vector<Aabb> out{{glm::vec3(0), glm::vec3(1, 0.5f, 1)}};
  if (form == "stair") {
    std::string f = d.value("face", "n");
    out.push_back({glm::vec3(f == "e" ? 0.5f : 0.0f, 0.5f, f == "s" ? 0.5f : 0.0f),
                   glm::vec3(f == "e" || f == "w" ? 0.5f : 1.0f, 0.5f, f == "n" || f == "s" ? 0.5f : 1.0f)});
  }
  return out;
}

Chunk Voxel::chunk_of(glm::vec3 at) { return {(int)floorf(at.x / W), (int)floorf(at.z / W)}; }

// How much of each biome is at a column (sums to 1), as in the forest.
std::vector<float> Voxel::weights(double x, double z) const {
  glm::vec2 p(_temp.GetNoise((float)x, (float)z), _moist.GetNoise((float)x, (float)z));
  std::vector<float> w;
  double sum = 0;
  for (glm::vec2 a : _at) {
    glm::vec2 d = p - a;
    w.push_back((float)exp(-(d.x * d.x + d.y * d.y) / (2.0 * BLEND * BLEND)));
    sum += w.back();
  }
  for (float& v : w) v = (float)(v / sum);
  return w;
}

int Voxel::top(int x, int z) const {
  std::string r = realm_at(x);
  if (!r.empty()) return _realm_floor(x, z, realms[r]);
  return _top(x, z, weights(x, z));
}

// The realm whose stretch of x this is ("" = the home world).
std::string Voxel::realm_at(double x) const {
  for (auto& [name, r] : realms.items())
    if (fabs(x - r["x"].get<double>()) < 2000.0) return name;
  return "";
}

int Voxel::_realm_floor(int x, int z, const json& r) const {
  if (r["kind"] == "cavern") return std::clamp((int)r["floor"].get<double>() + (int)std::round(_rn.GetNoise((float)x, (float)z) * r["floor_amp"].get<double>() * 1.6), 3, H - 14);
  return std::clamp((int)r["base"].get<double>() + (int)std::round(_rn.GetNoise((float)x, (float)z) * r["amp"].get<double>()), 3, H - 12);
}

// A realm's chunk: a cavern (floor, lava below its level, a rock ceiling with glowing blocks, ore) or a plain.
Voxel::Made Voxel::_realm_chunk(Chunk c, const Cells& changed, const json& r) const {
  std::vector<uint8_t> d(AREA * H, 0);
  int ox = c.first * W, oz = c.second * W;
  int stone = ids.at(r["stone"]), ground = ids.at(r["ground"]);
  bool cave = r["kind"] == "cavern";
  int lava = (int)num(r, "lava", 0);
  int liquid = idx_of(ids, r.value("lava_block", "water"), ids.at("water"));
  std::vector<int> ceilings(AREA);
  for (int z = 0; z < W; z++)
    for (int x = 0; x < W; x++) {
      int col = x + z * W;
      int f = _realm_floor(ox + x, oz + z, r);
      int ceil = H - 1;
      if (cave) ceil = std::clamp((int)r["ceiling"].get<double>() - (int)std::round(fabs((double)_rn2.GetNoise((float)(ox + x), (float)(oz + z))) * r["ceiling_amp"].get<double>() * 2.0), f + 3, H - 2);
      ceilings[col] = ceil;
      d[col] = (uint8_t)ids.at("deepstone");
      for (int y = 1; y < f; y++) d[col + y * AREA] = (uint8_t)stone;
      d[col + f * AREA] = (uint8_t)(f > lava ? ground : stone);
      for (int y = f + 1; y < lava + 1; y++) d[col + y * AREA] = (uint8_t)liquid;
      if (cave)
        for (int y = ceil; y < H; y++) d[col + y * AREA] = (uint8_t)stone;
    }
  GodotRng rng(godot_hash({(int64_t)num(spec, "seed", 1), c.first, c.second}, "realm"));
  for (auto& o : r.value("ores", json::array())) {
    int oid = ids.at(o[0]);
    for (int i = 0; i < (int)o[1].get<double>(); i++) {
      int px = rng.range(1, W - 2);
      int py = rng.range((int)o[2][0].get<double>(), (int)o[2][1].get<double>());
      int pz = rng.range(1, W - 2);
      for (int k = 0; k < 27; k++) {
        int qx = px + k % 3 - 1, qy = py + k / 3 % 3 - 1, qz = pz + k / 9 - 1;
        int idx = qx + qz * W + qy * AREA;
        if ((k == 13 || rng.randf() < 0.35) && qy > 0 && qy < H && d[idx] == stone) d[idx] = (uint8_t)oid;
      }
    }
  }
  if (cave && r.contains("glow")) {
    int glow = ids.at(r["glow"]);
    for (int i = 0; i < (int)num(r, "glow_n", 0); i++) {
      int x = rng.range(0, W - 1);
      int z = rng.range(0, W - 1);
      int col = x + z * W;
      d[col + ceilings[col] * AREA] = (uint8_t)glow;
    }
  }
  if (auto it = structures.find(c); it != structures.end())
    for (auto& [i, id] : it->second) d[i] = (uint8_t)id;
  for (auto& [i, id] : changed) d[i] = (uint8_t)id;
  return {d, {}};
}

int Voxel::_top(int x, int z, const std::vector<float>& w) const {
  double h = 21.0 + _hills.GetNoise((float)x, (float)z) * 13.0 * num(spec, "hills", 1.0) + _rolls.GetNoise((float)x, (float)z) * 2.5;
  h += std::max(0.0, _ridge.GetNoise((float)x, (float)z) - 0.3) * 28.0;
  for (size_t i = 0; i < w.size(); i++) h += w[i] * num(spec["biomes"][i], "lift", 0.0);
  return std::clamp((int)floor(h), 4, H - 12);
}

int Voxel::_biome(const std::vector<float>& w) {
  int b = 0;
  for (int i = 0; i < (int)w.size(); i++) b = w[i] > w[b] ? i : b;
  return b;
}

// A chunk's blocks from the seed, then this session's edits on top. Runs on a worker thread: reads only.
Voxel::Made Voxel::generate(Chunk c, const Cells& changed) const {
  std::string realm = realm_at(c.first * W + 8);
  if (!realm.empty()) return _realm_chunk(c, changed, realms[realm]);
  std::vector<uint8_t> d(AREA * H, 0);
  int ox = c.first * W, oz = c.second * W;
  int stone = ids.at("stone"), deep = ids.at("deepstone"), sand = ids.at("sand"), wat = ids.at("water");
  int grass = ids.at("grass"), dirt = ids.at("dirt"), snow = ids.at("snow");
  std::vector<int> tops(AREA), bio(AREA);
  int snow_line = (int)num(spec, "snow", 34);
  for (int z = 0; z < W; z++)
    for (int x = 0; x < W; x++) {
      std::vector<float> w = weights(ox + x, oz + z);
      int b = _biome(w);
      int h = _top(ox + x, oz + z, w);
      int col = x + z * W;
      const json& biome = spec["biomes"][b];
      int top_id = idx_of(ids, biome.value("top", "grass"), grass);
      int under = idx_of(ids, biome.value("under", "dirt"), dirt);
      if (h <= water + 1) top_id = sand, under = sand;
      else if (h >= snow_line) top_id = snow;
      d[col] = (uint8_t)deep;
      for (int y = 1; y < h - 3; y++) d[col + y * AREA] = (uint8_t)stone;
      for (int y = std::max(1, h - 3); y < h; y++) d[col + y * AREA] = (uint8_t)under;
      d[col + h * AREA] = (uint8_t)top_id;
      for (int y = h + 1; y < water + 1; y++) d[col + y * AREA] = (uint8_t)wat;
      tops[col] = h, bio[col] = b;
    }
  int64_t seed = (int64_t)num(spec, "seed", 1);
  GodotRng rng(godot_hash({seed, c.first, c.second}, "ore"));
  static const json ores_default = json::parse(ORES);
  for (auto& ore : spec.contains("ores") ? spec["ores"] : ores_default) {
    int oid = idx_of(ids, ore["block"], 0);
    for (int i = 0; i < (int)ore["n"].get<double>(); i++) {
      int px = rng.range(1, W - 2);
      int py = rng.range((int)ore["y"][0].get<double>(), (int)ore["y"][1].get<double>());
      int pz = rng.range(1, W - 2);
      for (int k = 0; k < 27; k++) {
        int qx = px + k % 3 - 1, qy = py + k / 3 % 3 - 1, qz = pz + k / 9 - 1;
        float roll = rng.randf();
        int idx = qx + qz * W + qy * AREA;
        if ((k == 13 || roll < 0.4) && qy > 0 && qy < H && d[idx] == stone) d[idx] = (uint8_t)oid;
      }
    }
  }
  if (spec.value("caves", true)) _caves(d, tops, ox, oz, rng);
  std::vector<glm::ivec3> found;
  for (int g = 0; g < 9; g++) { // one tree spot per 5 x 5 m, kept 2 blocks inside the chunk so leaves never cross into the next
    int x = 2 + (g % 3) * 5 + rng.range(0, 1);
    int z = 2 + (g / 3) * 5 + rng.range(0, 1);
    float roll = rng.randf();
    int tall = rng.range(4, 6);
    int col = x + z * W;
    const json& biome = spec["biomes"][bio[col]];
    int h = tops[col];
    int on = d[col + h * AREA];
    if (roll > num(biome, "trees", 0.0) || biome.value("tree", "none") == "none" || !(on == grass || on == snow || on == dirt) || h + tall + 3 >= H) continue;
    bool pine = biome["tree"] == "pine";
    int leaf = ids.at(pine ? "needles" : "leaves");
    for (int y = h + 1; y < h + tall + 1; y++) d[col + y * AREA] = (uint8_t)ids.at("log");
    for (int y = h + 2; y < h + tall + 2; y++) {
      int r = y < h + tall ? 2 : 1;
      if (pine) r = std::clamp((h + tall + 1 - y + 1) / 2, 0, 2);
      else if (y < h + tall - 1) continue;
      for (int dz = -r; dz <= r; dz++)
        for (int dx = -r; dx <= r; dx++) {
          int idx = (x + dx) + (z + dz) * W + y * AREA;
          if (abs(dx) + abs(dz) <= r + (!pine ? 1 : 0) && d[idx] == 0) d[idx] = (uint8_t)leaf;
        }
    }
    found.push_back({ox + x, h + 1, oz + z});
  }
  if (spec.value("ponds", true) && ids.count("spring")) _pond(d, tops, c);
  if (auto it = structures.find(c); it != structures.end())
    for (auto& [i, id] : it->second) d[i] = (uint8_t)id;
  for (auto& [i, id] : changed) d[i] = (uint8_t)id;
  return {d, found};
}

// A pond in one chunk of five: 3 x 3 spring blocks one deep in the grass where the ground round them is level and
// clear (its own random numbers, so the rest of the seed's world is unchanged).
void Voxel::_pond(std::vector<uint8_t>& d, const std::vector<int>& tops, Chunk c) const {
  GodotRng prng(godot_hash({(int64_t)num(spec, "seed", 1), c.first, c.second}, "pond"));
  if (prng.randf() > 0.2) return;
  int x = prng.range(3, W - 4);
  int z = prng.range(3, W - 4);
  int h = tops[x + z * W];
  if (h <= water + 2) return;
  for (int dz = -2; dz <= 2; dz++)
    for (int dx = -2; dx <= 2; dx++) {
      int col = (x + dx) + (z + dz) * W;
      if (tops[col] != h || d[col + h * AREA] != ids.at("grass") || d[col + (h + 1) * AREA] != 0) return;
    }
  for (int dz = -1; dz <= 1; dz++)
    for (int dx = -1; dx <= 1; dx++) d[(x + dx) + (z + dz) * W + h * AREA] = (uint8_t)ids.at("spring");
}

// Caves: the noise read on a 2-block grid from y 3 up to 5 below the top and never above y 12 (spec "cave_top").
// Carved where both tunnel fields are near 0 or the hall field is high; the floor under a carved cell is sometimes ore.
void Voxel::_caves(std::vector<uint8_t>& d, const std::vector<int>& tops, int ox, int oz, GodotRng& rng) const {
  int stone = ids.at("stone"), wat = ids.at("water"), deep = ids.at("deepstone");
  int ores[3] = {ids.at("copper_ore"), ids.at("copper_ore"), ids.at("iron_ore")};
  int cave_top = (int)num(spec, "cave_top", 12);
  for (int z = 0; z < W; z += 2)
    for (int x = 0; x < W; x += 2) {
      int roof = std::min(std::min(tops[x + z * W], tops[x + 1 + z * W]), std::min(tops[x + (z + 1) * W], tops[x + 1 + (z + 1) * W])) - 5;
      roof = std::min(roof, cave_top);
      for (int y = 3; y < roof; y += 2) {
        float a = _cave_a.GetNoise((float)(ox + x), (float)(y * 1.6), (float)(oz + z));
        float b = _cave_b.GetNoise((float)(ox + x), (float)(y * 1.6), (float)(oz + z));
        if (!((fabsf(a) < 0.07 && fabsf(b) < 0.07) || _hall.GetNoise((float)(ox + x), (float)(y * 2.0), (float)(oz + z)) > 0.62)) continue;
        for (int k = 0; k < 8; k++) {
          int cx = x + (k & 1), cy = y + ((k >> 1) & 1), cz = z + (k >> 2);
          if (cy >= roof) continue;
          int idx = cx + cz * W + cy * AREA;
          if (d[idx] != wat && d[idx] != deep) d[idx] = 0;
          int below = idx - AREA;
          if (cy == y && d[below] == stone && rng.randf() < 0.05) d[below] = (uint8_t)ores[rng.next() % 3];
        }
      }
    }
}

// The arrays of one chunk's mesh: only faces against air or see-through blocks; a face whose front has something
// solid above it is drawn darker. nb = the neighbour chunks' blocks [+x, -x, +z, -z]. Any thread: reads only.
Voxel::Arrays Voxel::mesh_arrays(const std::vector<uint8_t>& d, const std::array<std::vector<uint8_t>, 4>& nb) const {
  auto t0 = std::chrono::steady_clock::now();
  Arrays out;
  int ymax = 0;
  for (int y = H - 1; y >= 0; y--)
    if (std::any_of(d.begin() + y * AREA, d.begin() + (y + 1) * AREA, [](uint8_t v) { return v != 0; })) { ymax = y; break; }
  std::vector<int> sky((W + 2) * (W + 2)); // the highest block that hides the sky, per column, with a 1-column border
  for (int z = -1; z < W + 1; z++)
    for (int x = -1; x < W + 1; x++) {
      int y = H - 1;
      while (y > 0 && _opaque[_cell(d, nb, x, y, z)] == 0) y--;
      sky[(x + 1) + (z + 1) * (W + 2)] = y;
    }
  int wat = ids.at("water");
  // Classify the palette once per mesh, before visiting the individual cells.
  enum : uint8_t { ModelBlock = 1, CutPanel = 2, Door = 4 };
  std::array<uint8_t, 256> flags{};
  for (const auto& [id, model] : models)
    if (static_cast<unsigned>(id) < flags.size()) flags[id] |= ModelBlock;
  for (size_t id = 1; id < std::min(defs.size(), flags.size()); ++id) {
    if (flags[id] & ModelBlock) continue;
    const auto& def = defs[id];
    if (_cross[id] == 1 || truthy(def, "climb")) flags[id] |= CutPanel;
    const auto use = def.find("use");
    if (_small[id] == 1 && use != def.end() && *use == "door") flags[id] |= Door;
  }
  for (int y = 0; y <= ymax; y++)
    for (int z = 0; z < W; z++)
      for (int x = 0; x < W; x++) {
        int id = d[x + z * W + y * AREA];
        const uint8_t shape = flags[id];
        if (id == 0 || (shape & ModelBlock)) continue; // a model block is drawn by _models
        bool small = _small[id] == 1;
        bool is_water = id == wat || id == _melt; // still liquids: their top face only
        int lv = _level[id];
        double top_h = 1.0;
        if (lv > 0) {
          int above = _cell(d, nb, x, y + 1, z);
          top_h = _level[above] > 0 || above == wat ? 1.0 : lv / 4.0;
        }
        const std::vector<Aabb>& boxes = _parts[id];
        bool cut = (shape & CutPanel) != 0, door = (shape & Door) != 0;
        for (int f = 0; f < 6; f++) {
          if (small && f > 1 && f < 4 && cut) continue; // a plant's or ladder's thin top and bottom would smear its picture
          glm::ivec3 n = DIRS[f];
          int nx = x + n.x, ny = y + n.y, nz = z + n.z;
          int other = 0;
          if (ny < 0) other = 1;
          else if (ny >= H) other = 0;
          else if (nx >= 0 && nx < W && nz >= 0 && nz < W) other = d[nx + nz * W + ny * AREA];
          else other = _cell(d, nb, nx, ny, nz);
          if (is_water) {
            if (f != 2 || other != 0) continue;
          } else if (lv > 0) {
            if (f == 3 || _opaque[other] == 1 || _level[other] >= lv || (f == 2 && _level[other] > 0)) continue;
          } else if (!small && (_opaque[other] == 1 || (other == id && _solid[id] == 1 && _opaque[id] == 0))) continue;
          GdColor col = _tint[id * 6 + f];
          bool torch = small && col.a < 0.25;
          if (col.a > 0.25) {
            double shade = SHADE[f];
            if ((!small || !boxes.empty()) && ny <= sky[(nx + 1) + (nz + 1) * (W + 2)]) shade *= 0.5;
            col = {(float)(col.r * shade), (float)(col.g * shade), (float)(col.b * shade), col.a};
          }
          glm::vec2 layer((float)_lay[id * 6 + f], 0);
          glm::vec2 vs(1, 0); // a door's one picture spans its two halves: v scale, v offset
          if (door && f != 2 && f != 3) vs = glm::vec2(0.5f, y > 0 && d[x + z * W + (y - 1) * AREA] == id ? 0.0f : 0.5f);
          glm::vec2 us(1, 0); // u scale, u offset
          if (id == _melt && f == 2) us = glm::vec2(0.5f, (x & 1) * 0.5f), vs = glm::vec2(0.5f, (z & 1) * 0.5f); // still lava: one picture over 2 x 2 blocks
          int parts = !boxes.empty() ? (int)boxes.size() : _cross[id] == 1 ? 2 : 1; // a plant: the box once thin across x, once across z
          for (int part = 0; part < parts; part++) {
            glm::vec3 sc = part == 0 ? _scale[id] : glm::vec3(_scale[id].z, _scale[id].y, _scale[id].x);
            if (_cross[id] == 1 && n.y == 0 && (n.x != 0 ? sc.z : sc.x) < 0.15f) continue; // a plant panel's thin ends
            uint32_t base = (uint32_t)out.v.size();
            for (int k = 0; k < 4; k++) {
              glm::vec3 p = _corner[f][k];
              if (!boxes.empty()) p = boxes[part].position + p * boxes[part].size;
              else if (lv > 0) p.y = (float)(p.y * top_h);
              else if (small) p = _centre[id] + (p - glm::vec3(0.5f)) * sc;
              Vertex v{glm::vec3(x, y, z) + p, glm::vec3(n)};
              GdColor c = torch && p.y < 0.1 ? GdColor{0.42f, 0.26f, 0.12f, 0.0f} : col; // a torch: a stick fading into the flame
              vertex_colour(v.col, {c.r, c.g, c.b}, c.a);
              v.uv = _uv[f][k] * glm::vec2(us.x, vs.x) + glm::vec2(us.y, vs.y);
              v.uv2 = layer;
              out.v.push_back(v);
            }
            for (int i : {0, 1, 2, 0, 2, 3}) out.idx.push_back(base + i); // Godot's [0, 2, 1, 0, 3, 2] is clockwise-front
          }
        }
      }
  out.ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
  return out;
}

// A block in this chunk or one of its four neighbours (local coordinates may be one outside the chunk).
int Voxel::_cell(const std::vector<uint8_t>& d, const std::array<std::vector<uint8_t>, 4>& nb, int x, int y, int z) const {
  if (y < 0) return 1;
  if (y >= H) return 0;
  const std::vector<uint8_t>* src = &d;
  if (x >= W) src = &nb[0], x -= W;
  else if (x < 0) src = &nb[1], x += W;
  if (z >= W) src = &nb[2], z -= W;
  else if (z < 0) src = &nb[3], z += W;
  if (src->empty()) return 0;
  return (*src)[x + z * W + y * AREA];
}

int Voxel::get_block(glm::ivec3 c) const {
  if (c.y < 0) return ids.at("deepstone");
  if (c.y >= H) return 0;
  auto it = data.find({c.x >> 4, c.z >> 4});
  return it == data.end() || it->second.empty() ? -1 : it->second[(c.x & 15) + (c.z & 15) * W + c.y * AREA];
}

bool Voxel::solid(glm::ivec3 c) const {
  int id = get_block(c);
  return id < 0 || _solid[id] == 1;
}

void Voxel::set_block(glm::ivec3 c, int id) {
  Chunk k{c.x >> 4, c.z >> 4};
  if (!data.count(k) || c.y < 0 || c.y >= H) return;
  int idx = (c.x & 15) + (c.z & 15) * W + c.y * AREA;
  data[k][idx] = (uint8_t)id;
  if (!models.count(id)) facing.erase(c);
  edits[k][idx] = id;
  if (truthy(defs[id], "light")) lights[c] = id;
  else lights.erase(c);
  _dirty.insert(k);
  if ((c.x & 15) == 0) _dirty.insert({k.first - 1, k.second});
  if ((c.x & 15) == 15) _dirty.insert({k.first + 1, k.second});
  if ((c.z & 15) == 0) _dirty.insert({k.first, k.second - 1});
  if ((c.z & 15) == 15) _dirty.insert({k.first, k.second + 1});
  if (sync) _remesh();
  if (edited) edited(c);
}

// The highest block you can stand on at a column (-1 if not made yet).
int Voxel::surface(int x, int z) const {
  for (int y = H - 1; y >= 0; y--) {
    int id = get_block({x, y, z});
    if (id < 0) return -1;
    if (_solid[id] == 1) return y;
  }
  return 0;
}

// The first block a ray meets within reach that the crosshair can target; id -1 if none.
Voxel::Hit Voxel::ray(glm::vec3 from, glm::vec3 dir, float reach, bool fluids) const {
  glm::ivec3 cell((int)floorf(from.x), (int)floorf(from.y), (int)floorf(from.z));
  glm::ivec3 step((dir.x > 0) - (dir.x < 0), (dir.y > 0) - (dir.y < 0), (dir.z > 0) - (dir.z < 0));
  glm::vec3 t_max(INFINITY), t_delta(INFINITY);
  for (int a = 0; a < 3; a++)
    if (dir[a] != 0.0f) {
      t_delta[a] = (float)fabs(1.0 / dir[a]);
      t_max[a] = (float)(((cell[a] + (step[a] > 0 ? 1 : 0)) - (double)from[a]) / dir[a]);
    }
  glm::ivec3 normal(0);
  double t = 0;
  while (t <= reach) {
    int id = get_block(cell);
    if (id < 0) return {};
    if (id > 0 && (defs[id].value("target", true) || (fluids && (_level[id] > 0 || id == ids.at("water"))))) return {cell, normal, id, (float)t};
    int a = t_max.x <= t_max.y && t_max.x <= t_max.z ? 0 : t_max.y <= t_max.z ? 1 : 2;
    cell[a] += step[a];
    t = t_max[a];
    t_max[a] += t_delta[a];
    normal = glm::ivec3(0);
    normal[a] = -step[a];
  }
  return {};
}

static int cheb(Chunk a, Chunk b) { return std::max(abs(a.first - b.first), abs(a.second - b.second)); }

// Every frame: starts data and meshes for chunks in range (nearest first, edited chunks before all), takes in what the
// worker threads finished, drops far chunks (their edits stay in `edits`), and gives made meshes to GL in slices.
void Voxel::update(glm::vec3 around) {
  Chunk here = chunk_of(around);
  std::vector<Chunk> over;
  for (auto& [c, job] : _jobs)
    if (sync || job->done) over.push_back(c);
  for (Chunk c : over) {
    std::unique_ptr<Job> job = std::move(_jobs[c]);
    _jobs.erase(c);
    if (job->t.joinable()) job->t.join();
    _finish(c, *job);
  }
  if (here != _here) {
    _here = here;
    for (auto it = data.begin(); it != data.end();) {
      Chunk c = it->first;
      if (cheb(c, here) > radius + 2 && !_jobs.count(c)) {
        trees.erase(c);
        for (auto l = lights.begin(); l != lights.end();) l = Chunk{l->first.x >> 4, l->first.z >> 4} == c ? lights.erase(l) : std::next(l);
        it = data.erase(it);
      } else ++it;
    }
    for (auto it = meshes.begin(); it != meshes.end();) {
      if (cheb(it->first, here) > radius + 1) {
        if (it->second.count) mesh_free(it->second);
        model_nodes.erase(it->first), faces.erase(it->first), _ready.erase(it->first);
        it = meshes.erase(it);
      } else ++it;
    }
  }
  // made meshes to GL: the nearest first, at least one a frame, then while 3 ms last (no frame waits on a burst)
  auto t0 = std::chrono::steady_clock::now();
  while (!_ready.empty()) {
    auto best = _ready.begin();
    for (auto it = _ready.begin(); it != _ready.end(); ++it)
      if (cheb(it->first, here) < cheb(best->first, here)) best = it;
    Chunk c = best->first;
    Arrays a = std::move(best->second);
    _ready.erase(best);
    if (cheb(c, here) <= radius + 1 || sync) _place(c, a);
    if (!sync && std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count() > 3.0) break;
  }
  if (!_remesh()) return;
  std::vector<Chunk> want;
  for (int dz = -radius - 1; dz <= radius + 1; dz++)
    for (int dx = -radius - 1; dx <= radius + 1; dx++) {
      Chunk c{here.first + dx, here.second + dz};
      if (!_jobs.count(c) && (!data.count(c) || (!meshes.count(c) && !_ready.count(c) && cheb(c, here) <= radius && _ready_around(c)))) want.push_back(c);
    }
  auto len2 = [&](Chunk c) { int64_t x = c.first - here.first, z = c.second - here.second; return x * x + z * z; };
  godot_sort(want, [&](Chunk a, Chunk b) { return len2(a) < len2(b); });
  for (Chunk c : want) {
    if ((int)_jobs.size() >= MAX_JOBS && !sync) return;
    if (!data.count(c)) _start_data(c);
    else if (_ready_around(c)) _start_mesh(c);
  }
}

// Edited chunks get their mesh again first. False when the job slots are full.
bool Voxel::_remesh() {
  for (auto it = _dirty.begin(); it != _dirty.end();) {
    if ((int)_jobs.size() >= MAX_JOBS && !sync) return false;
    Chunk c = *it;
    if (!_jobs.count(c)) {
      it = _dirty.erase(it);
      if (meshes.count(c)) _start_mesh(c);
    } else ++it;
  }
  return true;
}

bool Voxel::_ready_around(Chunk c) const {
  auto [x, z] = c;
  return data.count({x + 1, z}) && data.count({x - 1, z}) && data.count({x, z + 1}) && data.count({x, z - 1});
}

void Voxel::_start_data(Chunk c) {
  if (data.count(c) || _jobs.count(c)) return;
  auto job = std::make_unique<Job>();
  if (auto it = edits.find(c); it != edits.end()) job->edits = it->second;
  Job* j = job.get();
  _run(c, std::move(job), [this, j, c] { j->made = generate(c, j->edits); });
}

void Voxel::_start_mesh(Chunk c) {
  if (!data.count(c) || !_ready_around(c) || _jobs.count(c)) return;
  auto [x, z] = c;
  std::array<std::vector<uint8_t>, 4> nb{data[{x + 1, z}], data[{x - 1, z}], data[{x, z + 1}], data[{x, z - 1}]};
  std::vector<uint8_t> d = data[c]; // snapshots: an edit while the thread works never tears its view
  auto job = std::make_unique<Job>();
  job->mesh = true;
  Job* j = job.get();
  _run(c, std::move(job), [this, j, d = std::move(d), nb = std::move(nb)] { j->arrays = mesh_arrays(d, nb); });
}

void Voxel::_run(Chunk c, std::unique_ptr<Job> job, std::function<void()> work) {
  if (sync) {
    work();
    _finish(c, *job);
    return;
  }
  Job* j = job.get();
  j->t = std::thread([work = std::move(work), j] {
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL); // a build must never take time from the frame
    work();
    j->done = true;
  });
  _jobs[c] = std::move(job);
}

void Voxel::_finish(Chunk c, Job& job) {
  if (!job.mesh) {
    if (data.count(c)) return;
    data[c] = std::move(job.made.d);
    trees[c] = std::move(job.made.trees);
    const Cells none;
    auto st = structures.find(c);
    for (const Cells* from : std::array<const Cells*, 2>{st == structures.end() ? &none : &st->second, &job.edits}) // planned torches and placed ones light up
      for (auto& [idx, id] : *from)
        if (id > 0 && truthy(defs[id], "light") && data[c][idx] == id) lights[{c.first * W + idx % W, idx / AREA, c.second * W + idx / W % W}] = id;
    return;
  }
  if (cheb(c, _here) > radius + 1 && !sync) return;
  if (sync) _place(c, job.arrays);
  else _ready[c] = std::move(job.arrays); // to GL in update's slices; the old mesh draws until then
}

void Voxel::_place(Chunk c, Arrays& arrays) {
  if (auto it = meshes.find(c); it != meshes.end() && it->second.count) mesh_free(it->second);
  meshes[c] = arrays.idx.empty() ? Mesh{} : mesh_create(arrays.v, arrays.idx);
  faces[c] = (int)arrays.idx.size() / 6;
  mesh_stats[c] = {arrays.ms, (int)arrays.idx.size() / 3};
  _models(c);
}

// The model blocks of a chunk (a bed) as models on its mesh: on the cell floor, turned by `facing`.
void Voxel::_models(Chunk c) {
  std::vector<Placed>& out = model_nodes[c];
  out.clear();
  const std::vector<uint8_t>& d = data[c];
  for (auto& [id, glb] : models)
    for (int i = 0; i < (int)d.size(); i++) {
      if (d[i] != id) continue;
      glm::ivec3 at(i % W, i / AREA, i / W % W);
      const Model* m = load_glb(glb, json());
      if (!m || m->nodes.empty()) continue;
      auto f = facing.find(glm::ivec3(c.first * W, 0, c.second * W) + at);
      glm::mat4 x = glm::translate(glm::mat4(1), glm::vec3(c.first * W, 0, c.second * W) + glm::vec3(at) + glm::vec3(0.5f, 0, 0.5f));
      out.push_back({m, glm::rotate(x, (f == facing.end() ? 0 : f->second) * 1.5707963f, {0, 1, 0}), glb});
    }
}

void Voxel::draw() const {
  for (auto& [c, m] : meshes)
    if (m.count) ps1_voxel(m, tex, glm::translate(glm::mat4(1), glm::vec3(c.first * W, 0, c.second * W)), target, crack, (float)crack_layer);
  for (auto& [c, list] : model_nodes)
    for (auto& p : list) placed_draw(p);
}

void Voxel::free_all() {
  _jobs.clear();
  for (auto& [c, m] : meshes)
    if (m.count) mesh_free(m);
  meshes.clear(), model_nodes.clear(), faces.clear(), _ready.clear();
  if (tex) texture_free(tex), tex = 0;
}
