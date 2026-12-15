// Base factory_logistics (factory.h). Machines are solids on a grid (so the walk, the auto-player's map and the path finder
// see them), drawn with the belts in one mesh made again when one is placed; the items on belts are numbers, not drawn.
#include "factory.h"
#include "achievements.h"
#include "combat.h"
#include "economy.h"
#include "game.h"
#include "paths.h"
#include "progress.h"
#include <cmath>
using json = nlohmann::json;

namespace {
json defaults() {
  static const json t = read_json(res_path("res://game/factory.json")); // thread-safe once
  return t.is_object() ? t.value("defaults", json::object()) : json::object();
}
float C(const Factory& f) { return f.spec.value("cell", 2.0f); }
glm::vec3 where(const Factory& f, const Factory::Machine& m) { return {(m.cx + 0.5f) * C(f), 0, (m.cz + 0.5f) * C(f)}; }
Factory::Machine* get(Factory& f, const std::string& id) {
  for (auto& m : f.machines)
    if (m.id == id) return &m;
  return nullptr;
}
const json& kind(const Factory& f, const Factory::Machine& m) { return f.kinds[m.kind]; }
float length(const Factory& f, const Factory::Machine& a, const Factory::Machine& b) { return std::max(0.5f, (fabsf((float)(b.cx - a.cx)) + fabsf((float)(b.cz - a.cz))) * C(f)); }
glm::vec3 along(const Factory& f, const Factory::Machine& a, const Factory::Machine& b, float d) { // d metres from a: x first, then z
  glm::vec3 p = where(f, a), q = where(f, b);
  float dx = fabsf(q.x - p.x);
  if (d <= dx) return {p.x + (q.x > p.x ? d : -d), 0, p.z};
  d -= dx;
  return {q.x, 0, p.z + (q.z > p.z ? d : -d)};
}
void tell(Game& g, glm::vec3 c, glm::vec3 s) {
  if (g.arena && g.arena->mobs.nav.on) g.arena->mobs.nav.changed(c - s * 0.5f - glm::vec3(0.3f), c + s * 0.5f + glm::vec3(0.3f));
}
bool pay(Game& g, const json& cost, bool take) { // the kind's cost, from the economy's resources
  if (!g.econ || !cost.is_object()) return true;
  for (auto& [r, n] : cost.items())
    if (Econ::get(g, r) < n.get<double>()) return false;
  if (take)
    for (auto& [r, n] : cost.items()) Econ::add(g, r, -n.get<double>());
  return true;
}
void build_mesh(Game& g) {
  Factory& f = *g.factory;
  if (f.mesh.count) mesh_free(f.mesh);
  f.mesh = Mesh{};
  std::vector<Vertex> v;
  std::vector<uint32_t> idx;
  uint8_t col[4];
  for (auto& m : f.machines)
    if (m.built) {
      vertex_colour(col, srgb_to_linear(hex_colour(kind(f, m).value("colour", "#808080"))), 1.0f);
      float h = kind(f, m).contains("gives") ? 1.4f : 1.0f;
      glm::vec3 p = where(f, m);
      box_add(v, idx, p + glm::vec3(0, h * 0.5f, 0), {C(f) * 0.8f, h, C(f) * 0.8f}, col);
    }
  vertex_colour(col, srgb_to_linear(hex_colour("#3a3a40")), 1.0f);
  for (auto& b : f.belts) {
    Factory::Machine *a = get(f, b.from), *z = get(f, b.to);
    if (!b.built || !a || !z) continue;
    glm::vec3 p = where(f, *a), q = where(f, *z), corner(q.x, 0, p.z);
    box_add(v, idx, (p + corner) * 0.5f + glm::vec3(0, 0.05f, 0), {fabsf(q.x - p.x) + 0.5f, 0.1f, 0.5f}, col);
    box_add(v, idx, (corner + q) * 0.5f + glm::vec3(0, 0.05f, 0), {0.5f, 0.1f, fabsf(q.z - p.z) + 0.5f}, col);
  }
  if (!idx.empty()) f.mesh = mesh_create(v, idx);
  f.dirty = false;
}
bool allowed(const Game& g) { // the auto-player builds with no achievement to chase, or one about the factory
  std::string a = Ach::aim(g);
  return a.empty() || a.rfind("/factory/", 0) == 0 || a.rfind("/ev/factory_", 0) == 0 || a.rfind("/own/", 0) == 0;
}
// what the auto-player does next: a machine of the record not placed yet, else a belt not laid whose ends are
const Factory::Machine* next_machine(const Game& g) {
  for (auto& m : g.factory->machines)
    if (!m.built) return &m;
  return nullptr;
}
bool undone(const Game& g) {
  if (!g.factory || !g.ai || g.state != "play" || !allowed(g)) return false;
  for (auto& b : g.factory->belts)
    if (!b.built) return true;
  return next_machine(g) != nullptr;
}
} // namespace

void Factory::setup(Game& g) {
  g.factory = nullptr;
  if (g.box || !g.rec.is_object() || !g.rec.contains("factory") || !g.rec["factory"].is_object()) return;
  auto f = std::make_shared<Factory>();
  f->spec = defaults();
  for (auto& [k, v] : g.rec["factory"].items()) f->spec[k] = v;
  f->kinds = f->spec["kinds"];
  for (auto& d : f->spec["machines"]) {
    Machine m;
    m.id = d.value("id", d.value("kind", "m") + std::to_string(f->machines.size())), m.kind = d.value("kind", "chest");
    if (!f->kinds.contains(m.kind)) continue;
    m.cx = d["at"][0], m.cz = d["at"][1], m.built = false;
    f->machines.push_back(m);
  }
  for (auto& d : f->spec["belts"]) f->belts.push_back({d.value("from", ""), d.value("to", ""), false});
  g.factory = f;
  for (size_t i = 0; i < f->machines.size(); i++)
    if (f->spec["machines"][i].value("built", true)) {
      Machine& m = f->machines[i];
      // the first placing is free (the level's own machines); put() charges the ones the player or the auto-player places
      m.built = true;
      glm::vec3 p = where(*f, m);
      m.solid = (int)g.level.solids.size();
      g.level.solids.push_back({p + glm::vec3(0, 0.5f, 0), {C(*f) * 0.8f, 1.0f, C(*f) * 0.8f}, 0});
      Econ::own(g, m.kind, 1);
    }
  for (size_t i = 0; i < f->belts.size(); i++)
    if (f->spec["belts"][i].value("built", true)) lay(g, f->belts[i].from, f->belts[i].to);
}

std::string Factory::put(Game& g, const std::string& id) {
  if (!g.factory) return "no factory";
  Factory& f = *g.factory;
  Machine* m = get(f, id);
  if (!m) return "no such machine";
  if (m->built) return "already there";
  if (!pay(g, kind(f, *m).value("cost", json::object()), true)) return "not enough resources";
  m->built = true, f.dirty = true;
  glm::vec3 p = where(f, *m);
  m->solid = (int)g.level.solids.size();
  g.level.solids.push_back({p + glm::vec3(0, 0.5f, 0), {C(f) * 0.8f, 1.0f, C(f) * 0.8f}, 0});
  tell(g, p, {C(f), 1, C(f)});
  Econ::own(g, m->kind, 1);
  g.happened("factory_placed", m->kind);
  return "";
}

std::string Factory::lay(Game& g, const std::string& from, const std::string& to) {
  if (!g.factory) return "no factory";
  Factory& f = *g.factory;
  Machine *a = get(f, from), *z = get(f, to);
  if (!a || !z || !a->built || !z->built) return "both ends must be placed";
  for (auto& b : f.belts)
    if (b.from == from && b.to == to) {
      if (b.built) return "already there";
      b.built = true, b.len = length(f, *a, *z), f.dirty = true;
      g.happened("factory_belt", from + ">" + to);
      return "";
    }
  Belt b{from, to, true, length(f, *a, *z), {}};
  f.belts.push_back(b), f.dirty = true;
  g.happened("factory_belt", from + ">" + to);
  return "";
}

void Factory::tick(Game& g, float dt) {
  if (!g.factory || g.state != "play") return;
  Factory& f = *g.factory;
  float spacing = f.spec.value("spacing", 0.5f), speed = f.spec.value("speed", 1.5f);
  int room = f.spec.value("buffer", 4);
  double supply = 0, draw = 0;
  for (auto& m : f.machines)
    if (m.built) supply += kind(f, m).value("gives", 0.0), draw += kind(f, m).value("power", 0.0);
  f.power = draw <= 0 ? 1.0f : (float)std::min(1.0, supply / draw);
  for (auto& m : f.machines) { // machines: take a cycle's inputs, work, put the outputs on a belt
    if (!m.built) continue;
    const json& k = kind(f, m);
    if (!k.contains("time")) continue;
    int held = 0;
    for (auto& [r, n] : m.out) held += n;
    bool have = true;
    if (k.contains("in"))
      for (auto& [r, n] : k["in"].items()) have &= m.in[r] >= n.get<int>();
    if (m.prog > 0 || (have && held < room)) {
      if ((m.prog += dt * f.power) >= k.value("time", 1.0f)) {
        m.prog = 0;
        if (k.contains("in"))
          for (auto& [r, n] : k["in"].items()) m.in[r] -= n.get<int>();
        for (auto& [r, n] : k["out"].items()) m.out[r] += n.get<int>(), f.made[r] += n.get<int>(), g.happened("factory_made", r);
      }
    }
    for (auto& [r, n] : m.out) {
      if (n <= 0) continue;
      for (auto& b : f.belts)
        if (b.built && b.from == m.id && (b.items.empty() || b.items.back().first >= spacing)) { b.items.push_back({0.0f, r}), n--; break; }
    }
  }
  for (auto& b : f.belts) { // belts: items move up to the one in front; the head is handed over at the end
    if (!b.built) continue;
    for (size_t i = 0; i < b.items.size(); i++) b.items[i].first = std::min(b.items[i].first + speed * dt, i == 0 ? b.len : b.items[i - 1].first - spacing);
    if (b.items.empty() || b.items.front().first < b.len) continue;
    Machine* to = get(f, b.to);
    const std::string r = b.items.front().second;
    if (!to) continue;
    bool takes = kind(f, *to).value("sink", false) || (kind(f, *to).contains("in") && kind(f, *to)["in"].contains(r) && to->in[r] < room);
    if (!takes) continue;
    if (kind(f, *to).value("sink", false)) f.delivered[r]++, Econ::add(g, r, 1), g.happened("factory_delivered", r);
    else to->in[r]++;
    b.items.erase(b.items.begin());
  }
  if (g.ai && undone(g) && (f.bot_t -= dt) <= 0) { // the auto-player places what is missing
    f.bot_t = f.spec.value("bot_every", 1.0f);
    if (const Machine* m = next_machine(g)) {
      f.doing = "place the " + kind(f, *m).value("called", m->kind) + " at cell " + std::to_string(m->cx) + "," + std::to_string(m->cz);
      if (glm::distance(glm::vec2(g.player.position.x, g.player.position.z), glm::vec2(where(f, *m).x, where(f, *m).z)) < 2.5f * C(f)) put(g, m->id);
    } else
      for (auto& b : f.belts)
        if (!b.built) { f.doing = "lay the belt " + b.from + " to " + b.to, lay(g, b.from, b.to); break; }
  }
  if (f.dirty) build_mesh(g);
}

void Factory::draw(const Game& g) {
  if (g.factory && g.factory->mesh.count) ps1_draw(g.factory->mesh, world_material(), glm::mat4(1));
}

glm::vec3 Factory::aim(Game& g) {
  if (!undone(g)) return glm::vec3(INF);
  const Machine* m = next_machine(g);
  if (!m) return glm::vec3(INF);
  glm::vec3 p = where(*g.factory, *m);
  return {p.x, g.player.position.y, p.z + 1.5f * C(*g.factory)}; // the doorstep, not the machine itself
}

std::string Factory::plan(const Game& g) {
  if (!undone(g)) return "";
  return "build the factory: " + (g.factory->doing.empty() ? std::string("machines, then belts between them") : g.factory->doing);
}

void Factory::ach_view(const Game& g, json& view) {
  if (!g.factory) return;
  const Factory& f = *g.factory;
  int ms = 0, bs = 0, d = 0;
  for (auto& m : f.machines) ms += m.built;
  for (auto& b : f.belts) bs += b.built;
  for (auto& [r, n] : f.delivered) d += n;
  view["factory"] = {{"machines", ms}, {"belts", bs}, {"delivered", d}, {"made", f.made}, {"power", f.power}};
}

json Factory::dump(const Game& g) {
  if (!g.factory) return nullptr;
  json ms = json::array(), bs = json::array();
  for (auto& m : g.factory->machines) ms.push_back({{"id", m.id}, {"built", m.built}, {"in", m.in}, {"out", m.out}, {"prog", m.prog}});
  for (auto& b : g.factory->belts) bs.push_back({{"from", b.from}, {"to", b.to}, {"built", b.built}, {"items", b.items}});
  return {{"machines", ms}, {"belts", bs}, {"made", g.factory->made}, {"delivered", g.factory->delivered}};
}

void Factory::undump(Game& g, const json& j) {
  if (!g.factory || !j.is_object()) return;
  Factory& f = *g.factory;
  for (auto& d : j.value("machines", json::array())) {
    Machine* m = get(f, d.value("id", ""));
    if (!m) continue;
    if (d.value("built", false) && !m->built) m->built = true, m->solid = (int)g.level.solids.size(), g.level.solids.push_back({where(f, *m) + glm::vec3(0, 0.5f, 0), {C(f) * 0.8f, 1.0f, C(f) * 0.8f}, 0});
    m->in = d.value("in", std::map<std::string, int>{}), m->out = d.value("out", std::map<std::string, int>{}), m->prog = d.value("prog", 0.0f);
  }
  for (auto& d : j.value("belts", json::array()))
    for (auto& b : f.belts)
      if (b.from == d.value("from", "") && b.to == d.value("to", "")) {
        Machine *a = get(f, b.from), *z = get(f, b.to);
        if (d.value("built", false) && a && z) b.built = true, b.len = length(f, *a, *z);
        b.items = d.value("items", std::vector<std::pair<float, std::string>>{});
      }
  f.made = j.value("made", std::map<std::string, int>{}), f.delivered = j.value("delivered", std::map<std::string, int>{});
  f.dirty = true;
}

static bool part = Progress::part(
    "factory", [](Game& g) { return Factory::dump(g); }, [](Game& g, const json& j, bool) { Factory::undump(g, j); });
