// creature_navigation (paths.h): A* over stand points in the block world and on smooth ground, answered on a
// budget, followed with repath triggers; group spreading; the fly / swim / burrow movers' body.
#include "paths.h"
#include "combat.h"
#include "gdmath.h"
#include "sandbox.h"
#include <algorithm>
#include <bit>
#include <climits>
using nlohmann::json;
using namespace gd;

static const glm::vec3 UPV{0, 1, 0};
static const glm::ivec3 UPC{0, 1, 0};
static const glm::ivec3 DIRS[10] = {{1, 0, 0}, {-1, 0, 0}, {0, 0, 1}, {0, 0, -1}, {1, 0, 1}, {1, 0, -1}, {-1, 0, 1}, {-1, 0, -1}, {0, 1, 0}, {0, -1, 0}};
constexpr float BIG = 1e30f;

// ---------- the block world: stand cells ----------
struct VoxNav : NavWorld {
  Voxel* v;
  mutable std::vector<uint8_t> what; // by block id: 0 open, 1 solid, 2 soft solid (a burrower digs it), 3 water, 4 harms (never entered)
  mutable Chunk _ck{1 << 30, 0};
  mutable const std::vector<uint8_t>* _cd = nullptr;
  explicit VoxNav(Voxel* vox) : v(vox) {}
  int id(glm::ivec3 c) const { // Voxel::get_block with the last chunk remembered (a search stays in a few chunks)
    if (c.y < 0 || c.y >= Voxel::H) return v->get_block(c);
    Chunk k{c.x >> 4, c.z >> 4};
    if (k != _ck) {
      auto it = v->data.find(k);
      _ck = k, _cd = it == v->data.end() || it->second.empty() ? nullptr : &it->second;
    }
    return _cd ? (*_cd)[(c.x & 15) + (c.z & 15) * Voxel::W + c.y * Voxel::AREA] : -1;
  }
  bool solid(glm::ivec3 c) const { int i = id(c); return i < 0 || v->_solid[i] == 1; }
  int of(glm::ivec3 c) const {
    if (what.size() != v->defs.size()) { // made once the blocks are read
      auto& w = what;
      w.assign(v->defs.size(), 0);
      int wet = v->ids.count("water") ? v->ids.at("water") : -2;
      for (size_t i = 1; i < v->defs.size(); i++) {
        const json& d = v->defs[i];
        double hard = d.contains("hard") && d["hard"].is_number() ? d["hard"].get<double>() : 1.0;
        w[i] = d.contains("harms") ? 4 : ((int)i == wet || v->_level[i] > 0) ? 3 : v->_solid[i] == 0 ? 0 : hard >= 0 && hard <= 1.0 ? 2 : 1;
      }
    }
    int i = id(c);
    return i < 0 ? 1 : what[i]; // a chunk not made yet is solid
  }
  bool air(glm::ivec3 c) const { int w = of(c); return w == 0 || (w == 3 && v->_solid[std::max(0, id(c))] == 0); } // a rill is waded, a pond's water is solid
  static int cells(const NavBody& b) { return std::max(1, (int)ceilf(b.h - 0.05f)); }
  bool clear(glm::ivec3 c, int n) const {
    for (int i = 0; i < n; i++)
      if (!air(c + UPC * i)) return false;
    return true;
  }
  bool stand(glm::ivec3 c, int n) const { return clear(c, n) && solid(c - UPC) && of(c - UPC) != 4; }
  bool medium(glm::ivec3 c, int n, int mover) const { // every body cell fits the mover (a burrower must touch soil)
    bool soil = false;
    for (int i = 0; i < n; i++) {
      int w = of(c + UPC * i);
      if (mover == NAV_FLY ? !air(c + UPC * i) : mover == NAV_SWIM ? w != 3 : !(air(c + UPC * i) || w == 2)) return false;
      soil |= w == 2;
    }
    return mover != NAV_BURROW || soil || solid(c - UPC);
  }
  static glm::vec3 mid(glm::ivec3 c) { return glm::vec3(c.x + 0.5f, (float)c.y, c.z + 0.5f); }
  bool snap(glm::vec3 p, const NavBody& b, glm::vec3& at) const override {
    glm::ivec3 c = floor3(p + UPV * 0.05f);
    _ck = {1 << 30, 0}; // chunks may have been dropped since the last call
    int n = cells(b);
    for (glm::ivec3 ring : {glm::ivec3(0), DIRS[0], DIRS[1], DIRS[2], DIRS[3], DIRS[4], DIRS[5], DIRS[6], DIRS[7]})
      for (int dy : {0, -1, 1, -2, -3}) {
        glm::ivec3 q = c + ring + UPC * dy;
        if (b.mover == NAV_WALK ? stand(q, n) : medium(q, n, b.mover)) return at = mid(q), true;
      }
    return false;
  }
  bool step(glm::vec3 from, glm::ivec3 d, const NavBody& b, glm::vec3& to) const override {
    glm::ivec3 c = floor3(from + UPV * 0.05f), n = c + d;
    _ck = {1 << 30, 0}; // chunks may have been dropped since the last call
    int h = cells(b);
    bool diag = d.x != 0 && d.z != 0;
    if (b.mover != NAV_WALK) { // free in its medium: compass, up and down; no corner cutting
      if (!medium(n, h, b.mover) || (diag && !(medium(c + glm::ivec3(d.x, 0, 0), h, b.mover) && medium(c + glm::ivec3(0, 0, d.z), h, b.mover)))) return false;
      return to = mid(n), true;
    }
    if (d.y != 0) return false;
    if (diag && !(clear(c + glm::ivec3(d.x, 0, 0), h) && clear(c + glm::ivec3(0, 0, d.z), h))) return false;
    if (stand(n, h)) return to = mid(n), true;
    if (diag) return false; // hops and drops straight only
    if (stand(n + UPC, h) && clear(c + UPC * h, 1)) return to = mid(n + UPC), true; // a one-block hop, head room over us
    if (!clear(n, h)) return false; // a drop: the column open from our height down to a floor at most `drop` below
    for (int k = 1; k <= drop; k++) {
      if (!air(n - UPC * k)) return false;
      if (stand(n - UPC * k, h)) return to = mid(n - UPC * k), true;
    }
    return false;
  }
  bool free(glm::vec3 p, const NavBody& b) const override {
    _ck = {1 << 30, 0};
    glm::ivec3 lo = floor3(p), hi = floor3(p + UPV * (b.h - 0.01f));
    return medium(lo, hi.y - lo.y + 1, b.mover);
  }
  bool open(glm::vec3 p, const NavBody& b) const override {
    _ck = {1 << 30, 0};
    for (int y = (int)floorf(p.y); y <= (int)floorf(p.y + b.h - 0.01f); y++)
      if (solid({(int)floorf(p.x), y, (int)floorf(p.z)})) return false;
    return true;
  }
};

// ---------- smooth ground and fixed levels: a 0.5 m grid over Arena::floor_at / hits ----------
struct ArenaNav : NavWorld {
  // Searches in one Nav::step share geometry. Keep exact coordinates and body
  // dimensions in the keys so stacked floors and differently sized movers agree.
  struct QueryHash {
    template <size_t N> size_t operator()(const std::array<uint32_t, N>& key) const {
      uint64_t hash = 0x243f6a8885a308d3ull;
      for (uint32_t value : key) {
        hash ^= value + 0x9e3779b97f4a7c15ull;
        hash = std::rotl(hash, 13) * 0xbf58476d1ce4e5b9ull;
      }
      return hash ^ (hash >> 31);
    }
  };
  static uint32_t bits(float value) { return std::bit_cast<uint32_t>(value); }

  mutable std::unordered_map<std::array<uint32_t, 3>, float, QueryHash> floors;
  mutable std::unordered_map<std::array<uint32_t, 5>, bool, QueryHash> clearance;
  bool caching = false;

  struct Batch {
    ArenaNav* arena;
    explicit Batch(NavWorld* world) : arena(dynamic_cast<ArenaNav*>(world)) {
      if (!arena) return;
      arena->floors.clear();
      arena->clearance.clear();
      arena->caching = true;
    }
    ~Batch() { if (arena) arena->caching = false; }
  };

  Arena* a;
  explicit ArenaNav(Arena* ar) : a(ar) { cell = 0.5f; }
  glm::vec3 centre(glm::vec3 p) const { return {(floorf(p.x / cell) + 0.5f) * cell, p.y, (floorf(p.z / cell) + 0.5f) * cell}; }
  bool fits(glm::vec3 q, const NavBody& b) const {
    if (!caching) return !a->hits(q, b.r, b.h);
    const std::array key{bits(q.x), bits(q.y), bits(q.z), bits(b.r), bits(b.h)};
    auto [entry, inserted] = clearance.try_emplace(key);
    if (inserted) entry->second = !a->hits(q, b.r, b.h);
    return entry->second;
  }
  bool ground(glm::vec3 from, glm::vec3 n, glm::vec3& q) const { // the floor at n reachable from `from`'s height
    q = n;
    const glm::vec3 sample(n.x, from.y, n.z);
    if (caching) {
      const std::array key{bits(sample.x), bits(sample.y), bits(sample.z)};
      auto [entry, inserted] = floors.try_emplace(key);
      if (inserted) entry->second = a->floor_at(sample);
      q.y = entry->second;
    } else q.y = a->floor_at(sample);
    return q.y >= from.y - drop;
  }
  bool snap(glm::vec3 p, const NavBody& b, glm::vec3& at) const override {
    glm::vec3 c = centre(p);
    for (glm::ivec3 r : {glm::ivec3(0), DIRS[0], DIRS[1], DIRS[2], DIRS[3], DIRS[4], DIRS[5], DIRS[6], DIRS[7]}) {
      glm::vec3 q = c + glm::vec3(r) * cell;
      if (b.mover == NAV_WALK && !ground(p + UPV * 0.1f, q, q)) continue;
      if (b.mover == NAV_WALK ? fits(q, b) : free(q, b)) return at = q, true;
    }
    return false;
  }
  bool step(glm::vec3 from, glm::ivec3 d, const NavBody& b, glm::vec3& to) const override {
    bool diag = d.x != 0 && d.z != 0;
    if (b.mover != NAV_WALK) {
      glm::vec3 q = from + glm::vec3(d) * cell;
      if (!free(q, b) || !free((from + q) * 0.5f, b) || (diag && !(free(from + glm::vec3(d.x, 0, 0) * cell, b) && free(from + glm::vec3(0, 0, d.z) * cell, b)))) return false;
      return to = q, true;
    }
    if (d.y != 0) return false;
    glm::vec3 q, m, s1, s2;
    if (!ground(from, from + glm::vec3(d) * cell, q) || !fits(q, b)) return false;
    if (!ground(from, (from + q) * 0.5f, m) || !fits(m, b)) return false; // a wall thinner than a cell between the two
    if (diag && !(ground(from, from + glm::vec3(d.x, 0, 0) * cell, s1) && fits(s1, b) && ground(from, from + glm::vec3(0, 0, d.z) * cell, s2) && fits(s2, b))) return false;
    return to = q, true;
  }
  bool free(glm::vec3 p, const NavBody& b) const override { // only flying works on smooth ground (no water or soil there)
    return b.mover == NAV_FLY && fits(p, b) && p.y >= a->floor_at(p + UPV * 0.3f) - 0.01f;
  }
  bool open(glm::vec3 p, const NavBody& b) const override { return fits(p, b); }
};

// ---------- requests ----------
void Nav::setup(const json& rec, Voxel* vox, Arena* arena) {
  const json n = rec.is_object() && rec.contains("nav") && rec["nav"].is_object() ? rec["nav"] : json::object();
  on = rec.is_object() && rec.contains("nav");
  auto num = [&](const char* k, double fb) { return n.contains(k) && n[k].is_number() ? n[k].get<double>() : fb; };
  // smooth ground: an expansion tests level boxes (about 6 us against 2 in the block world), so its budget is smaller
  cfg.budget = (int)num("budget", vox ? 400 : 150), cfg.nodes = (int)num("nodes", 2000), cfg.drop = (int)num("drop", 3);
  cfg.radius = (float)num("radius", 24), cfg.refresh = (float)num("refresh", 3), cfg.moved = (float)num("moved", 2), cfg.stuck = (float)num("stuck", 1);
  cfg.jitter = (float)num("jitter", 0.3), cfg.spread = (float)num("spread", 1.2), cfg.push = (float)num("push", 1.5), cfg.weight = (float)num("weight", 1.2);
  cfg.bot = !n.contains("bot") || !n["bot"].is_boolean() || n["bot"].get<bool>();
  if (vox) world = std::make_unique<VoxNav>(vox);
  else if (arena) world = std::make_unique<ArenaNav>(arena);
  if (world) world->drop = cfg.drop;
  jobs.clear(), _changes.clear();
}

int64_t Nav::_key(glm::vec3 p) const {
  int64_t x = (int64_t)floorf(p.x / world->cell), y = (int64_t)lroundf(p.y * 4), z = (int64_t)floorf(p.z / world->cell);
  return ((x & 0x1FFFFF) << 42) | ((y & 0x1FFFFF) << 21) | (z & 0x1FFFFF);
}

float Nav::_h(glm::vec3 a, glm::vec3 b) const { // octile over the ground, half the height difference (or through one link, if shorter)
  auto oct = [](glm::vec3 a, glm::vec3 b) { float dx = fabsf(a.x - b.x), dz = fabsf(a.z - b.z); return std::max(dx, dz) + 0.41421356f * std::min(dx, dz) + 0.5f * fabsf(a.y - b.y); };
  float d = oct(a, b);
  for (auto& l : links) d = std::min(d, oct(a, l.from) + l.cost + oct(l.to, b));
  return d * cfg.weight;
}

void Nav::set_links(std::vector<Link> l) {
  bool same = l.size() == links.size();
  for (size_t i = 0; same && i < l.size(); i++) same = l[i].from == links[i].from && l[i].to == links[i].to && l[i].cost == links[i].cost;
  if (same) return;
  for (auto& k : links) changed(k.from - glm::vec3(1), k.from + glm::vec3(1)), changed(k.to - glm::vec3(1), k.to + glm::vec3(1));
  links = std::move(l);
  for (auto& k : links) changed(k.from - glm::vec3(1), k.from + glm::vec3(1)), changed(k.to - glm::vec3(1), k.to + glm::vec3(1));
}

int Nav::ask(glm::vec3 from, glm::vec3 to, const NavBody& b) {
  int id = _next++;
  Job& j = jobs[id];
  j.b = b, j.to = to;
  if (!world || !world->snap(from, b, j.from)) return j.state = 3, id;
  glm::vec3 g;
  if ((j.snapped = world->snap(to, b, g))) j.to = g;
  j.start = j.best = _key(j.from);
  j.best_h = _h(j.from, j.to);
  j.nodes[j.start] = {j.from, 0, j.start, false};
  j.open.push_back({j.best_h, j.start});
  return id;
}

bool Nav::done(int id) const { auto it = jobs.find(id); return it == jobs.end() || it->second.state != 0; }

Nav::Job Nav::take(int id) {
  auto it = jobs.find(id);
  if (it == jobs.end()) { Job none; none.state = 3; return none; }
  Job j = std::move(it->second);
  jobs.erase(it);
  return j;
}

void Nav::_finish(Job& j, int state) {
  if (state == 2 && j.best == j.start) state = 3;
  j.state = state;
  if (state != 3)
    for (int64_t k = j.best; k != j.start; k = j.nodes[k].parent) j.pts.push_back(j.nodes[k].p);
  std::reverse(j.pts.begin(), j.pts.end());
  j.open.clear(), j.open.shrink_to_fit(), j.nodes.clear();
}

int Nav::_expand(Job& j, int n) {
  auto worse = [](const std::pair<float, int64_t>& a, const std::pair<float, int64_t>& b) { return a.first > b.first || (a.first == b.first && a.second > b.second); };
  int used = 0, dirs = j.b.mover == NAV_WALK ? 8 : 10;
  while (used < n && j.state == 0) {
    if (j.open.empty()) return _finish(j, 2), used;
    std::pop_heap(j.open.begin(), j.open.end(), worse);
    int64_t k = j.open.back().second;
    j.open.pop_back();
    Node nd = j.nodes[k];
    if (nd.closed) continue;
    j.nodes[k].closed = true;
    used++, j.expanded++;
    bool walk = j.b.mover == NAV_WALK;
    glm::vec3 off = nd.p - j.to;
    if ((walk ? glm::length(glm::vec2(off.x, off.z)) < world->cell * 0.75f && fabsf(off.y) < 1.0f : glm::length(off) < world->cell * 0.9f) && j.snapped) {
      j.best = k;
      return _finish(j, 1), used;
    }
    float h = _h(nd.p, j.to);
    if (h < j.best_h && (!walk || nd.p.y >= j.from.y - cfg.drop - 0.01f)) j.best_h = h, j.best = k; // never a partial that ends in a pit
    if (j.expanded >= cfg.nodes) return _finish(j, 2), used;
    auto far_ = [&](glm::vec3 q) { // outside the search radius (with links: round the start or round the goal, a pad's far side)
      return glm::length(glm::vec2(q.x - j.from.x, q.z - j.from.z)) > cfg.radius && (links.empty() || glm::length(glm::vec2(q.x - j.to.x, q.z - j.to.z)) > cfg.radius);
    };
    for (int i = 0; i < dirs + (int)links.size(); i++) {
      glm::vec3 q;
      float g;
      if (i >= dirs) { // a link: from a stand point at its near end to its far end, at its cost
        const Link& l = links[i - dirs];
        if (glm::length(glm::vec2(nd.p.x - l.from.x, nd.p.z - l.from.z)) > world->cell * 0.75f || fabsf(nd.p.y - l.from.y) > 1.5f || !world->snap(l.to, j.b, q)) continue;
        g = nd.g + l.cost;
      } else {
        if (!world->step(nd.p, DIRS[i], j.b, q) || far_(q)) continue;
        float rise = q.y - nd.p.y, flat = glm::length(glm::vec2(q.x - nd.p.x, q.z - nd.p.z));
        g = nd.g + (walk ? flat + (rise > 0 ? 0.6f * rise : -0.3f * rise) : glm::length(q - nd.p));
      }
      int64_t qk = _key(q);
      auto it = j.nodes.find(qk);
      if (it != j.nodes.end() && (it->second.closed || it->second.g <= g)) continue;
      j.nodes[qk] = {q, g, k, false};
      j.open.push_back({g + _h(q, j.to), qk});
      std::push_heap(j.open.begin(), j.open.end(), worse);
    }
  }
  return used;
}

void Nav::step() {
  spent = 0;
  std::vector<Job*> run;
  for (auto it = jobs.begin(); it != jobs.end();) {
    if (it->second.state && ++it->second.age > 300) it = jobs.erase(it); // answered and never taken (its creature went)
    else {
      if (!it->second.state) run.push_back(&it->second);
      ++it;
    }
  }
  if (run.empty()) return;
  const ArenaNav::Batch batch(world.get());
  int left = cfg.budget, slice = std::max(8, cfg.budget / (int)run.size());
  for (bool any = true; left > 0 && any;) {
    any = false;
    for (Job* j : run) {
      if (left <= 0) break;
      if (j->state) continue;
      int used = _expand(*j, std::min(slice, left));
      left -= used, spent += used, any = true;
    }
  }
  most = std::max(most, spent);
}

bool Nav::reach(glm::vec3 from, glm::vec3 to, const NavBody& b) {
  int id = ask(from, to, b);
  Job& j = jobs[id];
  while (j.state == 0) _expand(j, INT_MAX);
  return take(id).state == 1;
}

void Nav::changed(glm::vec3 lo, glm::vec3 hi) {
  _changes.push_back({glm::min(lo, hi), glm::max(lo, hi)});
  if (_changes.size() > 64) _changes.pop_front();
  changes++;
}

// ---------- following ----------
glm::vec3 Nav::follow(Route& r, glm::vec3 me, glm::vec3 goal, const NavBody& b, double dt) {
  bool walk = b.mover == NAV_WALK;
  glm::vec3 straight = normalized(walk ? glm::vec3(goal.x - me.x, 0, goal.z - me.z) : goal - me);
  if (!world) return straight;
  r.repath_t -= dt;
  bool dirty = false; // a change since the path was asked for, in the path's box
  for (int i = std::max(r.seen, changes - (int)_changes.size()); i < changes && r.state; i++) {
    auto& [lo, hi] = _changes[i - (changes - (int)_changes.size())];
    dirty |= glm::all(glm::lessThanEqual(lo, r.hi + 1.5f)) && glm::all(glm::greaterThanEqual(hi, r.lo - 1.5f));
  }
  if (r.job < 0 && (r.state == 0 || glm::distance(goal, r.goal) > cfg.moved || r.repath_t <= 0 || r.stuck_t > cfg.stuck || dirty)) {
    _jit = _jit * 1664525u + 1013904223u;
    r.job = ask(me, goal, b), r.goal = goal, r.seen = changes, r.stuck_t = 0, r.best = BIG;
    r.repath_t = cfg.refresh + cfg.jitter * ((_jit >> 8) / 16777216.0f);
  }
  if (r.job >= 0 && done(r.job)) {
    Job j = take(r.job);
    r.job = -1, r.pts = std::move(j.pts), r.i = 0, r.state = j.state, r.best = BIG;
    r.lo = r.hi = me;
    for (auto& p : r.pts) r.lo = glm::min(r.lo, p), r.hi = glm::max(r.hi, p + UPV * b.h);
  }
  if (r.state == 0) return straight; // the first answer is on its way: as before
  if (r.state == 3) return glm::vec3(0); // no way there at all: it stands
  auto off = [&](glm::vec3 p) { glm::vec3 d = p - me; return walk ? glm::vec3(d.x, 0, d.z) : d; };
  auto at = [&](size_t k) { return k < r.pts.size() && glm::length(off(r.pts[k])) < 0.3f && (!walk || fabsf(r.pts[k].y - me.y) < 1.2f); };
  if (!links.empty()) // a link taken (a pad sent it to the far end): on from the far end's point
    for (size_t k = r.i + 1; k < std::min(r.pts.size(), r.i + 3); k++)
      if (glm::length(off(r.pts[k])) < 0.8f && glm::length(r.pts[k] - r.pts[k - 1]) > 3.0f) { r.i = k, r.best = BIG; break; }
  while (at(r.i)) r.i++, r.best = BIG;
  if (r.i >= r.pts.size()) return r.state == 1 ? straight : glm::vec3(0); // the last step straight at it; a partial path waits
  float d = glm::length(off(r.pts[r.i]));
  if (d < r.best - 0.05) r.best = d, r.stuck_t = 0;
  else r.stuck_t += dt;
  return normalized(off(r.pts[r.i]));
}

// ---------- creatures ----------
static std::string kstr(const Mob& c, const char* k) { const Json& j = c.k(); return j.contains(k) && j[k].is_string() ? j[k].get<std::string>() : ""; }

int Nav::mover_of(const Mob& c) {
  std::string m = kstr(c, "moves");
  return m == "fly" ? NAV_FLY : m == "swim" ? NAV_SWIM : m == "burrow" ? NAV_BURROW : NAV_WALK;
}
bool Nav::paths_of(const Mob& c) { const Json& k = c.k(); return k.contains("paths") && k["paths"].is_boolean() && k["paths"].get<bool>(); }
NavBody Nav::body_of(const Mob& c) { return {c.k()["r"].get<float>(), c.k()["h"].get<float>(), mover_of(c)}; }

void Nav::apply(const json& rec, Mobs& m) {
  if (!on || !rec["nav"].is_object()) return;
  const json& n = rec["nav"];
  json kinds = n.value("kinds", json("hostile"));
  for (auto& name : m.order) {
    Json& k = m.kinds[name]->k;
    std::string b = k.contains("behaviour") && k["behaviour"].is_string() ? k["behaviour"].get<std::string>() : "";
    bool want = kinds.is_array() ? std::find(kinds.begin(), kinds.end(), json(name)) != kinds.end()
              : kinds == "all" ? b != "dragon" && b != "villager"
              : kinds == "hostile" && (b == "hostile" || b == "ranged" || b == "neutral");
    if (want) k["paths"] = true;
    if (n.contains("movers") && n["movers"].contains(name) && n["movers"][name].is_string()) k["moves"] = n["movers"][name].get<std::string>();
  }
}

void Nav::steer(Mobs& m, Mob& c, double dt) {
  if (!paths_of(c)) return;
  NavBody b = body_of(c);
  float s = glm::length(c.dir);
  if (c.goal.x < BIG * 0.5f && s > 0) {
    glm::vec3 to = c.goal - c.p;
    if (c.dir.x * to.x + c.dir.z * to.z > 0 || b.mover != NAV_WALK) c.dir = follow(c.route, c.p, c.goal, b, dt) * s; // only a walk towards it: a retreat is kept
  }
  glm::vec3 push(0); // spreading: away from every other creature nearer than spread x (r + its r)
  for (auto& o : m.live) {
    if (o.get() == &c || o->mode == "dead") continue;
    float range = cfg.spread * (b.r + o->k()["r"].get<float>());
    glm::vec3 d = c.p - o->p;
    if (b.mover == NAV_WALK) d.y = 0;
    float l = glm::length(d);
    if (l >= range) continue;
    push += l > 1e-4f ? d / l * (1 - l / range) : glm::vec3(o.get() < &c ? 1 : -1, 0, 0); // on the same spot: by who came first
  }
  if (push == glm::vec3(0)) return;
  push *= cfg.push;
  if (glm::length(push) > 1) push = normalized(push);
  c.dir += push;
  if (s > 0) c.dir = normalized(c.dir) * s;
}

void Nav::glide(Mob& c, glm::vec3 want, double dt) {
  NavBody b = body_of(c);
  c.v = move_toward(c.v, want, (float)(10.0 * dt));
  bool in = world && world->free(c.p, b);
  if (!in && b.mover != NAV_FLY) c.v.y = (float)std::max(c.v.y - Mobs::GRAVITY * dt, -30.0); // out of its medium: it falls back
  glm::vec3 p = c.p;
  c.floor = false;
  for (int a : {1, 0, 2}) {
    glm::vec3 q = p;
    q[a] = (float)(q[a] + c.v[a] * dt);
    if (q[a] == p[a] || !world) continue;
    if (in ? world->free(q, b) : world->open(q, b)) p = q;
    else c.floor |= a == 1 && c.v.y < 0, c.v[a] = 0;
  }
  c.p = p;
}
