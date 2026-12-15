#include "worldgen.h"
#include "gd.h"
#include "log.h"
#include <windows.h>
#include <algorithm>
#include <cmath>
#include <functional>
using nlohmann::json;

constexpr double CELL = 2.0, BLEND = 0.14, HILLS = 2.0, BUMPS = 0.15, WATER = -1.7, GRID = 3.2;

static void noise(FastNoiseLite& n, int seed, double across, FastNoiseLite::FractalType fractal, int octaves) {
  n.SetNoiseType(FastNoiseLite::NoiseType_OpenSimplex2S); // Godot's default type, "Simplex Smooth"
  n.SetSeed(seed);
  n.SetFrequency(float(1.0 / across));
  n.SetFractalType(fractal);
  n.SetFractalOctaves(octaves);
}

void WorldGen::setup(const json& s, glm::vec3 around) {
  spec = s;
  size_ = s.value("chunk", 16.0f);
  deep_ = s.value("deep", 0.0), deep_max_ = s.value("deep_max", 8.0); // swimming_deep_water (swim.h): lakes made deep
  int seed = (int)s.value("seed", 1.0); // record numbers are floats, as Godot's JSON reads them
  double scale = s.value("biome_scale", 90.0);
  auto none = FastNoiseLite::FractalType_None, fbm = FastNoiseLite::FractalType_FBm;
  noise(temp_, seed, scale, none, 5);
  noise(moist_, seed + 3, scale * 0.8, none, 5);
  noise(dense_, seed + 4, 36, fbm, 2);
  noise(hills_, seed + 5, 110, none, 5);
  noise(bumps_, seed + 6, 10, none, 5);
  noise(trail_, seed + 1, 1 / 0.012, fbm, 5); // Godot's defaults: fbm, 5 octaves
  noise(grain_, seed + 2, 1 / 0.18, fbm, 5);
  const json& b = s["biomes"];
  for (size_t i = 0; i < b.size(); i++)
    at_.push_back(b[i].contains("at") ? glm::vec2(b[i]["at"][0], b[i]["at"][1])
                                      : glm::vec2(-0.4f + 0.8f * (float)(i / std::max(1.0, b.size() - 1.0)), 0));
  start_ = around;
  update(around, 9999);
}

Chunk WorldGen::chunk_of(glm::vec3 at) const { return {(int)floorf(at.x / size_), (int)floorf(at.z / size_)}; }

static int64_t len2(Chunk a) { return (int64_t)a.first * a.first + (int64_t)a.second * a.second; }

// Every physics frame: queues the chunks now in range, builds at most `budget` of them, frees far ones. In the game
// worker (threads) the one chunk a frame is made on a thread of its own and goes in once made and its GL objects exist.
void WorldGen::update(glm::vec3 around, int budget) {
  Chunk here = chunk_of(around);
  int r = (int)spec.value("radius", 3.0);
  auto in_reach = [&](Chunk c) { return std::max(abs(c.first - here.first), abs(c.second - here.second)) <= r + 1; };
  if (job_ && (budget > 1 || (job_->done && gl_upload(2.0)))) {
    job_->t.join();
    Chunk c = job_->c;
    if (budget == 1 && in_reach(c)) chunks[c] = std::move(job_->w), notables[c] = std::move(job_->notes), corners_[c] = std::move(job_->corners), changed = true;
    else world_free(job_->w), queue_.push_back(c); // shortcut: its GL objects may not exist yet and stay unfreed (a restore only)
    job_.reset();
  }
  for (int dz = -r; dz <= r; dz++)
    for (int dx = -r; dx <= r; dx++) {
      Chunk c{here.first + dx, here.second + dz};
      if (!chunks.count(c) && !(job_ && job_->c == c) && std::find(queue_.begin(), queue_.end(), c) == queue_.end()) queue_.push_back(c);
    }
  for (auto it = chunks.begin(); it != chunks.end();) {
    Chunk c = it->first;
    if (std::max(abs(c.first - here.first), abs(c.second - here.second)) > r + 1) {
      world_free(it->second);
      notables.erase(c), corners_.erase(c);
      it = chunks.erase(it);
      changed = true;
    } else ++it;
  }
  godot_sort(queue_, [&](Chunk a, Chunk b) { return len2({a.first - here.first, a.second - here.second}) < len2({b.first - here.first, b.second - here.second}); });
  bool thread = threads && budget == 1;
  while (budget > 0 && !queue_.empty() && !(thread && job_)) {
    budget--;
    Chunk c = queue_.front();
    queue_.erase(queue_.begin());
    if (!in_reach(c)) continue;
    if (!thread) {
      chunks[c] = build(c.first, c.second, notables[c], corners_[c]);
      changed = true;
      continue;
    }
    job_ = std::make_unique<Job>();
    Job* j = job_.get();
    j->c = c;
    j->t = std::thread([this, j] {
      SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL); // a build must never take time from the frame
      j->w = build(j->c.first, j->c.second, j->notes, j->corners);
      j->done = true;
    });
  }
}

void WorldGen::free_all() {
  if (job_) job_->t.join(), world_free(job_->w), job_.reset();
  for (auto& [c, w] : chunks) world_free(w);
  chunks.clear();
}

// The nearest thing worth a look that has not been visited yet, in the chunks around the player; null if none.
const Notable* WorldGen::next_notable(glm::vec3 from, float within) const {
  const Notable* best = nullptr;
  for (auto& [c, list] : notables)
    for (auto& n : list)
      if (!seen.count(n.key) && glm::distance(n.at, from) < within) within = glm::distance(n.at, from), best = &n;
  return best;
}

// Something worth a look that lies AHEAD (within about 70 degrees of the heading, 10 to 70 m off).
const Notable* WorldGen::next_notable_ahead(glm::vec3 from, glm::vec3 heading) const {
  const Notable* best = nullptr;
  float best_score = 0.35f;
  for (auto& [c, list] : notables)
    for (auto& n : list) {
      glm::vec3 to = n.at - from;
      to.y = 0;
      float d = glm::length(to);
      if (seen.count(n.key) || d < 10.0f || d > 70.0f) continue;
      float score = glm::dot(heading, to / d) - fabsf(d - 35.0f) / 120.0f;
      if (score > best_score) best_score = score, best = &n;
    }
  return best;
}

// The model standing at a notable's spot (to move one of its parts when it is used).
Placed* WorldGen::node_at(const Notable& n) {
  auto it = chunks.find(chunk_of(n.at));
  if (it == chunks.end()) return nullptr;
  for (Placed& p : it->second.items)
    if (glm::distance(glm::vec3(p.at[3]), n.at) < 0.05f) return &p;
  return nullptr;
}

bool WorldGen::has_gate(Chunk c) const {
  int every = (int)spec.value("gate_every", 0.0);
  return every > 0 && c != Chunk{0, 0} && posmod(godot_hash({(int64_t)spec.value("seed", 1.0), c.first, c.second}, "gate"), every) == 0;
}

glm::vec3 WorldGen::gate_at(Chunk c) {
  float x = (c.first + 0.5f) * size_, z = (c.second + 0.5f) * size_;
  return {x, (float)height(x, z), z};
}

static float dist2(glm::vec3 a, glm::vec3 b) { return a.x >= INF ? INF : glm::dot(a - b, a - b); }

// The nearest gate not yet found: where the auto-player walks next. Works for chunks that are not built yet.
glm::vec3 WorldGen::next_gate(glm::vec3 from) {
  if (!spec.is_object() || (int)spec.value("gate_every", 0.0) <= 0) return glm::vec3(INF); // no world (a fixed level): no gates, and value() on null throws
  Chunk here = chunk_of(from);
  glm::vec3 best(INF);
  for (int ring = 0; ring < 12; ring++) {
    for (int dz = -ring; dz <= ring; dz++)
      for (int dx = -ring; dx <= ring; dx++) {
        Chunk c{here.first + dx, here.second + dz};
        if (std::max(abs(dx), abs(dz)) == ring && has_gate(c) && !found.count(c) && dist2(gate_at(c), from) < dist2(best, from)) best = gate_at(c);
      }
    if (best.x < INF && ring * size_ > glm::distance(best, from)) break;
  }
  return best;
}

// The ground's collision shape is the chunk's drawn triangles (Godot: a trimesh of the same mesh).
float WorldGen::surface(float x, float z) {
  auto it = corners_.find(chunk_of({x, 0, z}));
  if (it == corners_.end()) return (float)height(x, z);
  int n = int(size_ / CELL);
  float lx = (x - it->first.first * size_) / (float)CELL, lz = (z - it->first.second * size_) / (float)CELL;
  int ix = std::clamp((int)floorf(lx), 0, n - 1), iz = std::clamp((int)floorf(lz), 0, n - 1);
  float u = lx - ix, v = lz - iz;
  auto h = [&](int a, int b) { return it->second[(iz + b) * (n + 1) + ix + a]; };
  // the quad's two triangles share its (0,0)-(1,1) diagonal, as Godot's index list [0, 1, 2, 0, 2, 3] has them
  return u >= v ? h(0, 0) + u * (h(1, 0) - h(0, 0)) + v * (h(1, 1) - h(1, 0)) : h(0, 0) + v * (h(0, 1) - h(0, 0)) + u * (h(1, 1) - h(0, 1));
}

// How much of each biome is at a point (sums to 1), from where its temperature and moisture are.
std::vector<float> WorldGen::weights(double x, double z) {
  glm::vec2 p(temp_.GetNoise((float)x, (float)z), moist_.GetNoise((float)x, (float)z));
  std::vector<float> w;
  double sum = 0;
  for (glm::vec2 a : at_) {
    glm::vec2 d = p - a;
    w.push_back((float)exp(-(d.x * d.x + d.y * d.y) / (2.0 * BLEND * BLEND)));
    sum += w.back();
  }
  for (float& v : w) v = (float)(v / sum);
  return w;
}

double WorldGen::raw_height(double x, double z, const std::vector<float>& w) {
  double h = hills_.GetNoise((float)x, (float)z) * HILLS + bumps_.GetNoise((float)x, (float)z) * BUMPS;
  for (size_t i = 0; i < w.size(); i++) h += w[i] * spec["biomes"][i].value("lift", 0.0f);
  return h;
}

double WorldGen::height(double x, double z) {
  double r = raw_height(x, z, weights(x, z));
  return r >= WATER ? r : deep_ > 0 ? WATER - std::min(deep_max_, (WATER - r) * deep_) : WATER; // deep: the lake bed under the surface
}

// [biome with the most weight, 0 grass | 1 trail | 2 water]
std::pair<int, int> WorldGen::ground(double x, double z) {
  auto w = weights(x, z);
  int b = 0;
  for (int i = 0; i < (int)w.size(); i++) b = w[i] > w[b] ? i : b;
  if (raw_height(x, z, w) < WATER) return {b, 2};
  return {b, fabsf(trail_.GetNoise((float)x, (float)z)) < 0.035f ? 1 : 0};
}

static double smoothstep(double from, double to, double s) {
  s = std::clamp((s - from) / (to - from), 0.0, 1.0);
  return s * s * (3.0 - 2.0 * s);
}

double WorldGen::thicket(double x, double z) {
  return std::clamp(1.0 + 1.5 * dense_.GetNoise((float)x, (float)z), 0.1, 1.6) *
         smoothstep(0.035, 0.08, fabsf(trail_.GetNoise((float)x, (float)z)));
}

glm::vec4 WorldGen::colour(double x, double z) {
  auto g = ground(x, z);
  glm::vec4 col(0, 0, 0, 1);
  if (g.second) {
    col = glm::vec4(srgb_to_linear(hex_colour(spec.value(g.second == 1 ? "trail" : "water", g.second == 1 ? "#b09a68" : "#3a6ea8"))), 1);
  } else {
    auto w = weights(x, z);
    for (size_t i = 0; i < w.size(); i++) col += glm::vec4(srgb_to_linear(hex_colour(spec["biomes"][i]["ground"])), 1) * w[i];
    col *= (float)(1.06 + (0.88 - 1.06) * (thicket(x, z) / 1.6)); // darker under thickets, lighter in clearings
  }
  return col * (float)(0.92 + 0.16 * fabsf(grain_.GetNoise((float)x, (float)z)));
}

float WorldGen::foot(const std::string& glb) {
  if (!feet_.count(glb)) {
    std::string p = res_path(glb);
    json side = read_json(p.substr(0, p.size() - 4) + ".json");
    json box = side.is_object() ? side.value("solid", json()) : json();
    feet_[glb] = box.is_array() ? glm::length(glm::vec2(box[0], box[2])) * 0.5f : 0.0f;
  }
  return feet_[glb];
}

World WorldGen::build(int cx, int cz, std::vector<Notable>& notes, std::vector<float>& corners) {
  GodotRng rng(godot_hash({(int64_t)spec.value("seed", 1.0), cx, cz}));
  glm::vec3 origin(cx * size_, 0, cz * size_);
  json items = json::array();
  std::vector<Notable> found_here;
  bool gate = has_gate({cx, cz});
  glm::vec3 gp = gate ? gate_at({cx, cz}) : glm::vec3(0);
  if (gate) {
    auto model = spec.find("gate");
    if (model != spec.end() && model->is_string() && !model->get_ref<const std::string&>().empty())
      items.push_back({{"glb", *model}, {"p", {gp.x, gp.y, gp.z}}});
  }
  struct Want { const json* p; double x, z; int yaw; double s, r; };
  std::vector<Want> wanted;
  int cells = int(size_ / GRID);
  for (int sz = 0; sz < cells; sz++)
    for (int sx = 0; sx < cells; sx++) {
      double x = origin.x + sx * GRID + GRID * 0.5 + rng.range(-0.9f, 0.9f);
      double z = origin.z + sz * GRID + GRID * 0.5 + rng.range(-0.9f, 0.9f);
      double roll = rng.randf(), pick = rng.randf(), which = rng.randf();
      int yaw = rng.range(0, 359);
      double size_roll = rng.randf();
      auto g = ground(x, z);
      auto w = weights(x, z);
      double density = 0;
      for (size_t i = 0; i < w.size(); i++) density += w[i] * spec["biomes"][i].value("density", 0.3);
      if (roll > density * thicket(x, z) * GRID * GRID / 16.0 || g.second == 1 || (keep_clear && keep_clear(x, z)) ||
          glm::length(glm::vec2(float(x - start_.x), float(z - start_.z))) < 6.0f ||
          (gate && glm::distance(glm::vec2((float)x, (float)z), glm::vec2(gp.x, gp.z)) < 5.0f))
        continue;
      int bi = 0; // the biome this thing comes from, drawn by the blend
      while (bi < (int)w.size() - 1 && which > w[bi]) which -= w[bi], bi++;
      std::vector<const json*> props;
      double total = 0;
      for (const json& p : spec["biomes"][bi]["props"])
        if ((int)p.value("water", 0.0) == (g.second == 2)) props.push_back(&p), total += p.value("w", 1.0);
      for (const json* p : props) {
        pick -= p->value("w", 1.0) / total;
        if (pick > 0) continue;
        json sc = p->value("scale", json{1, 1});
        double s = sc[0].get<double>() + (sc[1].get<double>() - sc[0].get<double>()) * size_roll;
        double r = foot((*p)["glb"]) * s, keep = r > 0 ? r + 0.6 : 0.25;
        double inside = std::min(std::min(x - origin.x, origin.x + size_ - x), std::min(z - origin.z, origin.z + size_ - z));
        if (r == 0 || keep <= inside) wanted.push_back({p, x, z, yaw, s, keep + (p->contains("notable") ? 1.0 : 0.0)});
        break;
      }
    }
  godot_sort(wanted, [](const Want& a, const Want& b) { return a.p->contains("notable") && !b.p->contains("notable"); });
  std::vector<std::pair<glm::vec2, double>> placed;
  for (const Want& it : wanted) {
    glm::vec2 at((float)it.x, (float)it.z);
    if (std::any_of(placed.begin(), placed.end(), [&](auto& q) { return glm::distance(at, q.first) < it.r + q.second; })) continue;
    placed.push_back({at, it.r});
    // The base sits at the lowest ground under its footprint: on a slope it sinks a little, it never floats.
    double f = std::max(foot((*it.p)["glb"]) * it.s, 0.2), y = height(it.x, it.z);
    for (glm::dvec2 d : {glm::dvec2(f, 0), glm::dvec2(-f, 0), glm::dvec2(0, f), glm::dvec2(0, -f)}) y = std::min(y, height(it.x + d.x, it.z + d.y));
    y -= 0.04;
    if (deep_ > 0 && ground(it.x, it.z).second == 2) y = WATER - 0.04; // a water thing stays on the surface over a deep lake
    items.push_back({{"glb", (*it.p)["glb"]}, {"p", {it.x, y, it.z}}, {"yaw", it.yaw}, {"scale", it.s}, {"c", it.p->value("c", json::object())}});
    if (it.p->contains("notable")) {
      char key[48];
      snprintf(key, sizeof key, "%lld,%lld", llround((float)it.x * 10), llround((float)it.z * 10)); // roundi of the float
      found_here.push_back({glm::vec3((float)it.x, (float)y, (float)it.z), (*it.p)["notable"], it.p->value("use", json::object()), key});
    }
  }
  notes = found_here;
  json models = json::array();
  for (const json& it : items)
    if (it.contains("glb")) models.push_back(it);
  World w = world_build({{"items", models}}); // the boxes go into the ground's mesh below
  // Ground: one coloured sheet, corners from the same height and colour functions as the next chunk's (no seam).
  int n = int(size_ / CELL);
  std::vector<double> hv((n + 3) * (n + 3));
  for (int iz = -1; iz <= n + 1; iz++)
    for (int ix = -1; ix <= n + 1; ix++) hv[(iz + 1) * (n + 3) + ix + 1] = height(origin.x + ix * CELL, origin.z + iz * CELL);
  auto hs = [&](int ix, int iz) { return hv[(iz + 1) * (n + 3) + ix + 1]; };
  corners.resize((n + 1) * (n + 1));
  std::vector<glm::vec4> cols((n + 1) * (n + 1));
  for (int iz = 0; iz <= n; iz++)
    for (int ix = 0; ix <= n; ix++) corners[iz * (n + 1) + ix] = (float)hs(ix, iz), cols[iz * (n + 1) + ix] = colour(origin.x + ix * CELL, origin.z + iz * CELL);
  std::vector<Vertex> v;
  std::vector<uint32_t> idx;
  for (int iz = 0; iz < n; iz++)
    for (int ix = 0; ix < n; ix++) {
      int quad[4][2] = {{ix, iz}, {ix + 1, iz}, {ix + 1, iz + 1}, {ix, iz + 1}};
      for (int i : {0, 2, 1, 0, 3, 2}) { // Godot's [0, 1, 2, 0, 2, 3] is clockwise-front
        int qx = quad[i][0], qz = quad[i][1];
        Vertex x{origin + glm::vec3(qx * CELL, hs(qx, qz), qz * CELL)};
        x.nrm = glm::normalize(glm::vec3(hs(qx - 1, qz) - hs(qx + 1, qz), 2 * CELL, hs(qx, qz - 1) - hs(qx, qz + 1)));
        x.uv = {x.pos.x, x.pos.z};
        glm::vec4 c = cols[qz * (n + 1) + qx];
        vertex_colour(x.col, glm::vec3(c), c.a);
        idx.push_back((uint32_t)v.size());
        v.push_back(x);
      }
    }
  if (deep_ > 0) { // the lakes' flat surface over the sunk bed (swim.h), a thin slab so it is seen from under water too
    uint8_t col[4];
    vertex_colour(col, srgb_to_linear(hex_colour(spec.value("water", "#3a6ea8"))), 1.0f);
    for (int iz = 0; iz < n; iz++)
      for (int ix = 0; ix < n; ix++)
        if (std::min({hs(ix, iz), hs(ix + 1, iz), hs(ix, iz + 1), hs(ix + 1, iz + 1)}) < WATER - 0.01)
          box_add(v, idx, origin + glm::vec3((ix + 0.5f) * (float)CELL, (float)WATER - 0.02f, (iz + 0.5f) * (float)CELL), glm::vec3((float)CELL, 0.04f, (float)CELL), col);
  }
  w.boxes = mesh_create(v, idx);
  return w;
}
