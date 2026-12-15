// Base snap_piece_building (snap.h). A piece is (kind, x, y, z, edge); its solids are boxes in g.level.solids (so the
// walk, the auto-player's map and the path finder already see it), drawn in one mesh made again when a piece changes.
#include "snap.h"
#include "achievements.h"
#include "combat.h"
#include "game.h"
#include "match.h"
#include "pack.h"
#include "paths.h"
#include "progress.h"
#include <SDL3/SDL_scancode.h>
#include <array>
#include <map>
using json = nlohmann::json;

namespace {
using Box = std::pair<glm::vec3, glm::vec3>; // centre, size
using Ek = std::array<int, 4>;               // an edge: axis (0 along x, 1 along z), i, j, height in levels

json defaults() {
  static const json t = read_json(res_path("res://game/snap.json")); // thread-safe once
  return t.is_object() ? t.value("defaults", json::object()) : json::object();
}
float num(const Snap& s, const char* k) { return s.spec.value(k, 1.0f); }
Ek edge(const Snap::Piece& p, int e, int h) { // the e side of the piece's cell at height h
  return e == 0 ? Ek{0, p.x, p.z, h} : e == 2 ? Ek{0, p.x, p.z + 1, h} : e == 3 ? Ek{1, p.x, p.z, h} : Ek{1, p.x + 1, p.z, h};
}
std::vector<Ek> edges(const Snap::Piece& p) {
  if (p.kind == "floor") return {edge(p, 0, p.y), edge(p, 1, p.y), edge(p, 2, p.y), edge(p, 3, p.y)};
  if (p.kind == "wall") return {edge(p, p.e, p.y), edge(p, p.e, p.y + 1)};
  return {edge(p, (p.e + 2) % 4, p.y), edge(p, p.e, p.y + 1)}; // ramp: its low side, its high side
}
std::vector<Box> boxes(const Snap& s, const Snap::Piece& p) {
  float C = num(s, "cell"), H = num(s, "height"), T = num(s, "thick");
  glm::vec3 c((p.x + 0.5f) * C, p.y * H, (p.z + 0.5f) * C);
  if (p.kind == "floor") return {{c + glm::vec3(0, 0.02f - T * 0.5f, 0), {C, T, C}}};
  glm::vec3 d(p.e == 1 ? 1 : p.e == 3 ? -1 : 0, 0, p.e == 2 ? 1 : p.e == 0 ? -1 : 0);
  if (p.kind == "wall") {
    glm::vec3 at = c + d * (C * 0.5f) + glm::vec3(0, H * 0.5f, 0);
    return {{at, p.e % 2 ? glm::vec3(T, H, C) : glm::vec3(C, H, T)}};
  }
  std::vector<Box> out; // a ramp: steps rising toward its edge
  int n = std::max(2, s.spec.value("steps", 8));
  for (int i = 0; i < n; i++) {
    float top = (i + 1) * H / n, along = -C * 0.5f + (i + 0.5f) * C / n;
    glm::vec3 size = p.e % 2 ? glm::vec3(C / n, top, C) : glm::vec3(C, top, C / n);
    out.push_back({c + d * along + glm::vec3(0, top * 0.5f, 0), size});
  }
  return out;
}

// stability: ground pieces 1, the others the best neighbour's minus the kind's decay (shared edges are the joints)
void settle(Snap& s) {
  std::map<Ek, std::vector<int>> at;
  std::vector<std::vector<Ek>> es;
  for (size_t i = 0; i < s.list.size(); i++) {
    es.push_back(edges(s.list[i]));
    for (auto& k : es.back()) at[k].push_back((int)i);
  }
  for (size_t i = 0; i < s.list.size(); i++) {
    bool ground = false;
    for (auto& k : es[i]) ground |= k[3] == 0;
    s.list[i].s = ground ? 1.0f : 0.0f;
  }
  for (bool moved = true; moved;) {
    moved = false;
    for (size_t i = 0; i < s.list.size(); i++) {
      float d = s.spec["decay"].value(s.list[i].kind, 0.2f);
      for (auto& k : es[i])
        for (int j : at[k])
          if (float v = s.list[j].s - d; v > s.list[i].s + 1e-6f) s.list[i].s = v, moved = true;
    }
  }
}
Snap::Piece* find(Snap& s, const std::string& kind, int x, int y, int z, int e) {
  for (auto& p : s.list)
    if (p.kind == kind && p.x == x && p.y == y && p.z == z && (kind == "floor" || p.e == e)) return &p;
  return nullptr;
}
bool tier_cost(Game& g, const Snap& s, int tier, bool take) { // the pack pays when the record has one
  const json& t = s.spec["tiers"][tier];
  if (!g.pack || !t.contains("cost")) return true;
  for (auto& [item, n] : t["cost"].items())
    if (g.pack->count(item) < n.get<int>()) return false;
  if (take)
    for (auto& [item, n] : t["cost"].items()) g.pack->take(item, n.get<int>());
  return true;
}
int add_solid(Game& g, Snap& s, const Box& b) {
  Solid so{b.first, b.second, 0};
  if (!s.spare.empty()) { int i = s.spare.back(); s.spare.pop_back(); g.level.solids[i] = so; return i; }
  g.level.solids.push_back(so);
  return (int)g.level.solids.size() - 1;
}
void tell(Game& g, const std::vector<Box>& bs) { // the path finder: the ground under these boxes changed
  if (!g.arena || !g.arena->mobs.nav.on) return;
  for (auto& b : bs) g.arena->mobs.nav.changed(b.first - b.second * 0.5f - glm::vec3(0.3f), b.first + b.second * 0.5f + glm::vec3(0.3f));
}
void drop(Game& g, Snap& s, Snap::Piece& p) { // its solids go (indices stay, so nothing else moves)
  std::vector<Box> bs = boxes(s, p);
  for (int i : p.solids) g.level.solids[i] = {{0, -1000, 0}, {0, 0, 0}, 0}, s.spare.push_back(i);
  p.solids.clear();
  tell(g, bs);
  s.dirty = true;
}
void remove_id(Game& g, Snap& s, int id, const char* why) { // a piece goes: then what it held falls
  auto it = std::find_if(s.list.begin(), s.list.end(), [&](const Snap::Piece& p) { return p.id == id; });
  if (it == s.list.end()) return;
  std::string kind = it->kind;
  drop(g, s, *it);
  s.list.erase(it);
  g.happened(why, kind);
  settle(s);
  for (bool again = true; again;) {
    again = false;
    for (auto& p : s.list)
      if (p.s < s.spec.value("min", 0.05f)) {
        std::string k = p.kind;
        drop(g, s, p), s.list.erase(s.list.begin() + (&p - s.list.data())), s.collapsed++, g.happened("snap_collapsed", k), again = true;
        settle(s);
        break;
      }
  }
}
void build_mesh(Game& g) {
  Snap& s = *g.snap;
  if (s.mesh.count) mesh_free(s.mesh);
  s.mesh = Mesh{};
  std::vector<Vertex> v;
  std::vector<uint32_t> idx;
  for (auto& p : s.list) {
    uint8_t col[4];
    glm::vec3 c = srgb_to_linear(hex_colour(s.spec["tiers"][std::min<int>(p.tier, (int)s.spec["tiers"].size() - 1)].value("colour", "#9a7040")));
    vertex_colour(col, c * (p.kind == "floor" ? 0.85f : p.kind == "ramp" ? 1.1f : 1.0f), 1.0f);
    for (auto& b : boxes(s, p)) box_add(v, idx, b.first, b.second, col);
  }
  if (!idx.empty()) s.mesh = mesh_create(v, idx);
  s.dirty = false;
}
bool blocked(const Game& g, const std::vector<Box>& bs, const std::string& kind) { // the body stands where a wall would be
  if (kind == "floor") return false;
  for (auto& b : bs) {
    glm::vec3 d = glm::abs(g.player.position - b.first), h = b.second * 0.5f;
    if (d.x < h.x + 0.4f && d.z < h.z + 0.4f && g.player.position.y + 1.7f > b.first.y - h.y && g.player.position.y < b.first.y + h.y - 0.05f) return true;
  }
  return false;
}
bool allowed(const Game& g) { // the auto-player builds with no achievement to chase, or one that is a building
  std::string a = Ach::aim(g);
  return a.empty() || a.rfind("/snap/", 0) == 0 || a.rfind("/ev/snap_", 0) == 0 ||
         (g.snap->spec.value("while_frozen", false) && g.match && g.match->frozen()); // "while_frozen": also in a match's count-in
}
bool building(const Game& g) { return g.snap && g.ai && g.state == "play" && allowed(g) && g.snap->step < (int)g.snap->spec["hut"].size(); }
glm::vec3 stand(const Game& g) { // 3.5 cells south of the hut's cell: every piece within reach, the doorway side
  float C = num(*g.snap, "cell");
  return {(g.snap->ax + 0.5f) * C, g.player.position.y, (g.snap->az + 3.5f) * C};
}
} // namespace

void Snap::setup(Game& g) {
  g.snap = nullptr;
  if (g.box || !g.rec.is_object() || !g.rec.contains("snap") || !g.rec["snap"].is_object()) return;
  auto s = std::make_shared<Snap>();
  s->spec = defaults();
  for (auto& [k, v] : g.rec["snap"].items()) s->spec[k] = v;
  g.snap = s;
  for (auto& a : s->spec["pieces"]) put(g, a[0], a[1], a[2], a[3], a.size() > 4 ? a[4].get<int>() : 0, a.size() > 5 ? a[5].get<int>() : 0, true);
}

void Snap::release(Game& g) {
  if (g.snap && g.snap->mesh.count) mesh_free(g.snap->mesh);
  g.snap = nullptr;
}

std::string Snap::put(Game& g, const std::string& kind0, int x, int y, int z, int e, int tier, bool free) {
  if (!g.snap) return "no snap pieces";
  Snap& s = *g.snap;
  std::string kind = kind0;
  if (kind != "floor" && kind != "wall" && kind != "ramp") return "no such piece";
  e = ((e % 4) + 4) % 4;
  if (kind == "wall") { // one edge, two names: east of a cell is west of the next
    if (e == 1) x++, e = 3;
    if (e == 2) z++, e = 0;
  }
  tier = std::clamp(tier, 0, (int)s.spec["tiers"].size() - 1);
  Piece n;
  n.kind = kind, n.x = x, n.y = y, n.z = z, n.e = kind == "floor" ? 0 : e, n.tier = tier;
  std::vector<Box> bs = boxes(s, n);
  if (!free && glm::distance(g.player.position, bs[bs.size() / 2].first) > num(s, "reach")) return "too far";
  if (Piece* o = find(s, kind, x, y, z, n.e)) { // the same place: a better tier replaces it
    if (tier <= o->tier) return "already there";
    if (!free && !tier_cost(g, s, tier, false)) return "not enough materials";
    if (!free) tier_cost(g, s, tier, true);
    o->tier = tier, o->hp = s.spec["tiers"][tier].value("hp", 40.0f), s.dirty = true;
    g.happened("snap_upgraded", kind);
    return "";
  }
  if (y < 0) return "below the ground";
  if (!free && blocked(g, bs, kind)) return "in the way";
  n.hp = s.spec["tiers"][tier].value("hp", 40.0f);
  s.list.push_back(n);
  settle(s);
  if (!free && s.list.back().s < s.spec.value("min", 0.05f)) return s.list.pop_back(), settle(s), "nothing holds it up";
  if (!free && !tier_cost(g, s, tier, false)) return s.list.pop_back(), settle(s), "not enough materials";
  if (!free) tier_cost(g, s, tier, true);
  Piece& p = s.list.back();
  p.id = s.next_id++;
  for (auto& b : bs) p.solids.push_back(add_solid(g, s, b));
  tell(g, bs);
  s.dirty = true, s.placed++, s.high = std::max(s.high, y);
  g.happened("snap_placed", kind);
  return "";
}

bool Snap::hurt(Game& g, int id, float damage) {
  if (!g.snap) return false;
  for (auto& p : g.snap->list)
    if (p.id == id) {
      if ((p.hp -= damage) <= 0) remove_id(g, *g.snap, id, "snap_broken");
      return true;
    }
  return false;
}

float Snap::stab(const Game& g, int id) {
  if (g.snap)
    for (auto& p : g.snap->list)
      if (p.id == id) return p.s;
  return 0;
}

void Snap::tick(Game& g, float dt) {
  if (!g.snap || g.state != "play") return;
  Snap& s = *g.snap;
  float C = num(s, "cell"), H = num(s, "height");
  if (g.ai) {
    if (building(g) && (s.bot_t -= dt) <= 0) {
      if (!s.anchored) s.anchored = true, s.ax = (int)floorf(g.player.position.x / C), s.az = (int)floorf(g.player.position.z / C) - 4;
      s.bot_t = s.spec.value("bot_every", 0.5f);
      const json& h = s.spec["hut"][s.step];
      std::string why = put(g, h[0], s.ax + h[1].get<int>(), h[2], s.az + h[3].get<int>(), h[4], h.size() > 5 ? h[5].get<int>() : 0);
      s.doing = "build the " + h[0].get<std::string>() + " (" + std::to_string(s.step + 1) + " of " + std::to_string(s.spec["hut"].size()) + ")";
      if (why != "too far") s.step++; // too far: the walk brings it closer, then the same piece again
    }
  } else if (g.keys && !g.typing) { // the human: place at the aim, hit what is aimed at, change kind
    bool b = g.held("build"), k = g.held("break"), p = g.held("piece");
    glm::vec3 f(-sinf(g.yaw), 0, -cosf(g.yaw)), at = g.player.position + f * s.spec.value("dist", 3.0f);
    std::string kind = s.spec["kinds"][s.sel % s.spec["kinds"].size()];
    int y = (int)floorf((g.player.position.y + 0.3f) / H) + (g.pitch > 0.5f ? 1 : 0), x = (int)floorf(at.x / C), z = (int)floorf(at.z / C);
    float fx = at.x / C - x, fz = at.z / C - z;
    float side[4] = {fz, 1 - fx, 1 - fz, fx}; // distance to the north, east, south, west side
    int e = (int)(std::min_element(side, side + 4) - side);
    if (kind == "ramp") e = fabsf(f.x) > fabsf(f.z) ? (f.x > 0 ? 1 : 3) : (f.z > 0 ? 2 : 0);
    if (b && !s.was_build) {
      Piece* o = find(s, kind, x, y, z, kind == "wall" ? (e == 1 ? 3 : e == 2 ? 0 : e) : e);
      put(g, kind, x, y, z, e, o ? o->tier + 1 : 0);
    }
    if (k && !s.was_break)
      for (auto& q : s.list) {
        glm::vec3 c = boxes(s, q)[0].first;
        if (glm::distance(glm::vec2(c.x, c.z), glm::vec2(at.x, at.z)) < C * 0.75f && fabsf(c.y - g.player.position.y) < H * 1.5f) { hurt(g, q.id, s.spec.value("break", 25.0f)); break; }
      }
    if (p && !s.was_piece) s.sel++;
    s.was_build = b, s.was_break = k, s.was_piece = p;
  }
  if (s.dirty) build_mesh(g);
}

void Snap::draw(const Game& g) {
  if (g.snap && g.snap->mesh.count) ps1_draw(g.snap->mesh, world_material(), glm::mat4(1));
}

glm::vec3 Snap::aim(Game& g) { return building(g) ? stand(g) : glm::vec3(INF); }

std::string Snap::plan(const Game& g) {
  if (!building(g)) return "";
  return g.snap->spec.value("plan", std::string("walk to the building spot and snap a hut together")) + ": " + (g.snap->doing.empty() ? std::string("floor, three walls, a roof") : g.snap->doing);
}

void Snap::ach_view(const Game& g, json& view) {
  if (!g.snap) return;
  const Snap& s = *g.snap;
  json v = {{"pieces", s.list.size()}, {"floors", 0}, {"walls", 0}, {"ramps", 0}, {"tier", 0}, {"placed", s.placed}, {"collapsed", s.collapsed}, {"high", s.high}};
  for (auto& p : s.list) v[p.kind + "s"] = v[p.kind + "s"].get<int>() + 1, v["tier"] = std::max(v["tier"].get<int>(), p.tier);
  view["snap"] = v;
}

json Snap::dump(const Game& g) {
  if (!g.snap) return nullptr;
  json a = json::array();
  for (auto& p : g.snap->list) a.push_back({p.kind, p.x, p.y, p.z, p.e, p.tier, p.hp});
  return {{"pieces", a}, {"placed", g.snap->placed}, {"step", g.snap->step}, {"anchor", {g.snap->ax, g.snap->az, g.snap->anchored}}};
}

void Snap::undump(Game& g, const json& j) {
  if (!g.snap || !j.is_object()) return;
  Snap& s = *g.snap;
  for (auto& p : s.list) drop(g, s, p);
  s.list.clear();
  for (auto& a : j.value("pieces", json::array())) {
    put(g, a[0], a[1], a[2], a[3], a[4], a[5], true);
    if (!s.list.empty()) s.list.back().hp = a[6];
  }
  s.placed = j.value("placed", 0), s.step = j.value("step", 0);
  if (j.contains("anchor")) s.ax = j["anchor"][0], s.az = j["anchor"][1], s.anchored = j["anchor"][2];
}

static bool part = Progress::part(
    "snap", [](Game& g) { return Snap::dump(g); }, [](Game& g, const json& j, bool) { Snap::undump(g, j); });
