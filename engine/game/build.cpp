// Base grid_build_mode (build.h): the kinds, placing, rotating and removing on the cursor's grid, costs, the ghost,
// the drawing and the auto-player's hand.
#include "build.h"
#include "achievements.h"
#include "combat.h"
#include "cursor.h"
#include "economy.h"
#include "game.h"
#include "gdmath.h"
#include "level_edit.h"
#include "pack.h"
#include "progress.h"
#include "sandbox.h"
#include <climits>
#include <glm/gtc/matrix_transform.hpp>
using nlohmann::json;
using namespace gd;

static const json& file() {
  static const json t = read_json(res_path("res://game/build.json")); // thread-safe once
  return t;
}
static float num(const json& j, const char* k, float d) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<float>() : d; }

// a record's kinds: an id from the json, or an object over the json's kind of its id
static std::vector<json> kind_defs(const json& rec) {
  std::vector<json> out;
  const json& lib = file().value("kinds", json::object());
  for (auto& k : rec["build"].value("kinds", json::array())) {
    std::string id = k.is_string() ? k.get<std::string>() : k.value("id", "");
    json d = lib.value(id, json::object());
    if (k.is_object()) d.update(k);
    if (!id.empty() && std::none_of(out.begin(), out.end(), [&](const json& o) { return o["id"] == id; })) d["id"] = id, out.push_back(d); // two mechanics' lists joined: once
  }
  return out;
}

void Build::preload(const json& rec) {
  if (!rec.is_object() || !rec.contains("build") || !rec["build"].is_object()) return;
  for (auto& d : kind_defs(rec))
    if (d.value("model", "") != "") load_glb(d["model"], d.value("c", json::object()));
}

static float ground_y(const Game& g, float x, float z) { // as the cursor's: the endless ground, else the fixed level's floor
  if (g.has_gen) return (float)const_cast<Game&>(g).gen.height(x, z);
  json s = g.rec.value("start", json{0, 0, 0});
  return s.is_array() && s.size() == 3 ? s[1].get<float>() - 0.1f : 0.0f;
}

void Build::setup(Game& g) {
  g.build = nullptr;
  if (!g.cursor || !g.rec.contains("build") || !g.rec["build"].is_object()) return; // the cursor places: none, no build
  auto s = std::make_shared<BuildState>();
  s->spec = file().value("defaults", json::object());
  s->spec.merge_patch(g.rec["build"]);
  const json& c = g.cursor->spec;
  s->cell = num(s->spec, "grid", num(c, "grid", 1));
  if (s->cell <= 0) s->cell = 1;
  json o = s->spec.value("origin", c.value("grid_origin", json::array({0, 0})));
  if (o.is_array() && o.size() == 2) s->origin = {o[0].get<float>(), o[1].get<float>()};
  for (auto& d : kind_defs(g.rec)) {
    BuildKind k;
    k.id = d["id"], k.called = d.value("called", to_upper(k.id)), k.cls = d.value("class", "building"), k.box = d.value("box", ""), k.d = d;
    k.cost = d.value("cost", json::object());
    json sz = d.value("size", json::array({1, 1}));
    if (sz.is_array() && sz.size() == 2) k.size = glm::max(glm::ivec2(sz[0].get<int>(), sz[1].get<int>()), glm::ivec2(1));
    k.h = num(d, "h", 1), k.solid = d.value("solid", true), k.line = d.value("line", false);
    if (d.value("model", "") != "") k.model = load_glb(d["model"], d.value("c", json::object())); // read in prepare already: the cache
    if (k.model) {
      model_box(*k.model);
      for (glm::vec3 tint : {glm::vec3(0.5f, 1.4f, 0.6f), glm::vec3(1.5f, 0.45f, 0.4f)}) { // copies share the GL meshes
        auto m = std::make_shared<Model>(*k.model);
        for (Node& n : m->nodes) n.mat.tint *= tint, n.mat.self_lit = 0.6f, n.mat.outline = 0;
        model_box(*m);
        k.ghost.push_back(m);
      }
    } else if (k.box.empty()) k.box = "#a0a0a0";
    s->kinds.push_back(std::move(k));
  }
  s->solids0 = g.level.solids.size();
  g.build = s;
  for (auto& b : s->spec.value("start", json::array())) // free, no events
    for (int i = 0; i < (int)s->kinds.size(); i++)
      if (s->kinds[i].id == b.value("id", "") && b.contains("cell")) place(g, i, {b["cell"][0].get<int>(), b["cell"][1].get<int>()}, b.value("rot", 0), false);
}

// ---------- the grid ----------
static glm::ivec2 span(const BuildKind& k, int rot) { return rot % 2 ? glm::ivec2(k.size.y, k.size.x) : k.size; }
static glm::vec2 corner(const BuildState& s, glm::ivec2 c) { return s.origin + glm::vec2(c) * s.cell; }
static bool overlap(glm::ivec2 a, glm::ivec2 as, glm::ivec2 b, glm::ivec2 bs) { return a.x < b.x + bs.x && b.x < a.x + as.x && a.y < b.y + bs.y && b.y < a.y + as.y; }
static int at_cell(const BuildState& s, glm::ivec2 c) {
  for (int i = (int)s.list.size() - 1; i >= 0; i--)
    if (overlap(s.list[i].cell, span(s.kinds[s.list[i].kind], s.list[i].rot), c, {1, 1})) return i;
  return -1;
}

static bool econ_res(const Game& g, const std::string& r) { return g.econ && (r == "money" || g.econ->spec.value("resources", json::object()).contains(r)); }
static bool can_pay(const Game& g, const json& cost, std::string& short_of) {
  for (auto& [r, n] : cost.items()) {
    double have = econ_res(g, r) ? Econ::get(g, r) : g.pack ? g.pack->count(r) : 1e300; // neither: free
    if (have < n.get<double>()) return short_of = r, false;
  }
  return true;
}
static void pay(Game& g, const json& cost, double k) { // k -1 pays, + refunds
  for (auto& [r, n] : cost.items()) {
    double v = n.get<double>() * k;
    if (econ_res(g, r)) Econ::add(g, r, v);
    else if (g.pack) v < 0 ? (void)g.pack->take(r, (int)lround(-v)) : (void)g.pack->add(r, (int)floor(v));
  }
}

std::string Build::fits(const Game& g, int kind, glm::ivec2 cell, int rot) {
  const BuildState& s = *g.build;
  if (kind < 0 || kind >= (int)s.kinds.size()) return "no such kind";
  const BuildKind& k = s.kinds[kind];
  glm::ivec2 sz = span(k, rot);
  json a = s.spec.value("area", json());
  if (a.is_array() && a.size() == 2 && (cell.x < a[0][0].get<int>() || cell.y < a[0][1].get<int>() || cell.x + sz.x - 1 > a[1][0].get<int>() || cell.y + sz.y - 1 > a[1][1].get<int>()))
    return "outside the building area";
  for (auto& b : s.list)
    if (overlap(b.cell, span(s.kinds[b.kind], b.rot), cell, sz)) return "taken by a " + to_lower(s.kinds[b.kind].called);
  glm::vec2 lo = corner(s, cell) + 0.05f, hi = corner(s, cell + sz) - 0.05f;
  float floor = ground_y(g, (lo.x + hi.x) * 0.5f, (lo.y + hi.y) * 0.5f);
  auto blocked = [&](const std::vector<Solid>& v, size_t n) {
    for (size_t i = 0; i < n; i++) {
      const Solid& o = v[i];
      float c = fabsf(cosf(o.yaw)), sn = fabsf(sinf(o.yaw));
      glm::vec2 e(c * o.size.x * 0.5f + sn * o.size.z * 0.5f, sn * o.size.x * 0.5f + c * o.size.z * 0.5f);
      if (o.centre.y + o.size.y * 0.5f < floor + 0.15f || o.centre.y - o.size.y * 0.5f > floor + 2) continue; // the floor, or overhead
      if (o.centre.x - e.x < hi.x && o.centre.x + e.x > lo.x && o.centre.z - e.y < hi.y && o.centre.z + e.y > lo.y) return true;
    }
    return false;
  };
  if (blocked(g.level.solids, std::min(s.solids0, g.level.solids.size()))) return "something is in the way";
  for (auto& [c, w] : g.gen.chunks)
    if (blocked(w.solids, w.solids.size())) return "something is in the way";
  std::string r;
  if (!can_pay(g, k.cost, r)) return "needs more " + to_lower(r);
  return "";
}

// the buildings' solids again (after the level's own), and the path finders told
static void changed(Game& g, glm::ivec2 cell, glm::ivec2 sz) {
  BuildState& s = *g.build;
  g.level.solids.resize(std::min(s.solids0, g.level.solids.size()));
  for (auto& b : s.list) {
    const BuildKind& k = s.kinds[b.kind];
    if (!k.solid) continue;
    glm::vec2 lo = corner(s, b.cell), hi = corner(s, b.cell + span(k, b.rot));
    g.level.solids.push_back({glm::vec3((lo.x + hi.x) * 0.5f, b.y + k.h * 0.5f, (lo.y + hi.y) * 0.5f), glm::vec3(hi.x - lo.x, k.h, hi.y - lo.y), 0});
  }
  glm::vec2 lo = corner(s, cell), hi = corner(s, cell + sz);
  float y = ground_y(g, lo.x, lo.y);
  if (g.arena && g.arena->mobs.nav.on) g.arena->mobs.nav.changed({lo.x, y - 1, lo.y}, {hi.x, y + 8, hi.y});
  Build::remap(g);
}
void Build::remap(Game& g) { g._grid_at = glm::vec3(INF); }

// one building on the list (no cost, no economy, no event: a start building, or one put back from a save)
static bool put(Game& g, int kind, glm::ivec2 cell, int rot, bool pay_it) {
  BuildState& s = *g.build;
  std::string why = Build::fits(g, kind, cell, rot);
  if (!pay_it && why.rfind("needs more", 0) == 0) why = ""; // free
  if (!why.empty()) return false;
  const BuildKind& k = s.kinds[kind];
  glm::vec2 lo = corner(s, cell), hi = corner(s, cell + span(k, rot));
  s.list.push_back({kind, cell, rot, ground_y(g, (lo.x + hi.x) * 0.5f, (lo.y + hi.y) * 0.5f)});
  changed(g, cell, span(k, rot));
  return true;
}

bool Build::place(Game& g, int kind, glm::ivec2 cell, int rot, bool pay_it) {
  BuildState& s = *g.build;
  rot = ((rot % 4) + 4) % 4;
  if (!put(g, kind, cell, rot, pay_it)) return false;
  const BuildKind& k = s.kinds[kind];
  if (k.d.contains("producer")) Econ::own(g, k.d["producer"], 1); // management_economy: a producer more (nothing without its economy)
  if (!pay_it) return true;
  pay(g, k.cost, -1);
  s.placed++;
  g.happened("built", k.id);
  return true;
}

bool Build::remove(Game& g, glm::ivec2 cell) {
  BuildState& s = *g.build;
  int i = at_cell(s, cell);
  if (i < 0) return false;
  BuildState::Built b = s.list[i];
  const BuildKind& k = s.kinds[b.kind];
  s.list.erase(s.list.begin() + i);
  changed(g, b.cell, span(k, b.rot));
  if (k.d.contains("producer")) Econ::own(g, k.d["producer"], -1);
  pay(g, k.cost, num(s.spec, "refund", 0.5f));
  s.removed++;
  g.happened("removed", k.id);
  g.sfx("hit_heavy");
  return true;
}

// the cells a tool would take: one footprint, or a row from `a` to `b` along the longer way (line kinds)
static std::vector<glm::ivec2> cells(const BuildState& s, glm::ivec2 a, glm::ivec2 b, bool row, int& rot) {
  if (!row || a == b) return {a};
  glm::ivec2 d = b - a;
  bool along_x = abs(d.x) >= abs(d.y);
  rot = along_x ? 0 : 1;
  int n = along_x ? abs(d.x) : abs(d.y), st = (along_x ? d.x : d.y) > 0 ? 1 : -1;
  std::vector<glm::ivec2> out;
  for (int i = 0; i <= n && i < 64; i++) out.push_back(a + (along_x ? glm::ivec2(i * st, 0) : glm::ivec2(0, i * st)));
  return out;
}

// ---------- the auto-player ----------
static glm::ivec2 v2i(const json& j) { return {j[0].get<int>(), j[1].get<int>()}; }

// its next job: a plan entry not built yet, else the next kind (round robin) on a free cell round its spot; false: none
static bool next_job(Game& g, int& kind, glm::ivec2& a, glm::ivec2& b, int& rot, std::string& why) {
  BuildState& s = *g.build;
  std::string aim = Ach::aim(g);
  for (auto& p : s.spec.value("plan", json::array())) {
    for (int i = 0; i < (int)s.kinds.size(); i++)
      if (s.kinds[i].id == p.value("id", "") && p.contains("cell")) {
        glm::ivec2 c = v2i(p["cell"]);
        int ix = at_cell(s, c);
        if (ix >= 0 && s.list[ix].kind == i) break; // built
        kind = i, a = b = c, rot = p.value("rot", 0);
        if (std::string w = Build::fits(g, i, c, rot); !w.empty()) { why = w; if (w.rfind("needs more", 0) == 0) return true; break; } // wait for the money; a blocked one is skipped
        return true;
      }
  }
  const json& bot = s.spec.value("bot", json::object());
  bool more = s.bot_done < (int)num(bot, "max", 8) || aim.rfind("/ev/built", 0) == 0;
  if (!more || s.kinds.empty()) return false;
  glm::ivec2 home = bot.contains("at") ? v2i(bot["at"]) : glm::ivec2(glm::floor((glm::vec2(g.player.position.x, g.player.position.z) - s.origin) / s.cell));
  for (int t = 0; t < (int)s.kinds.size(); t++) {
    int k = (s.bot_kind + t) % (int)s.kinds.size();
    std::string short_of;
    if (!can_pay(g, s.kinds[k].cost, short_of)) { why = "needs more " + to_lower(short_of) + " for a " + to_lower(s.kinds[k].called); continue; }
    const BuildKind& K = s.kinds[k];
    int len = K.line ? (int)num(bot, "line", 4) : 1;
    rot = s.bot_done % 2; // every other one turned: it uses the rotate key
    for (int ring = 0; ring < 16; ring++) // a free spot round home, one cell clear of the others so they read apart
      for (int dz = -ring; dz <= ring; dz++)
        for (int dx = -ring; dx <= ring; dx++) {
          if (std::max(abs(dx), abs(dz)) != ring) continue;
          glm::ivec2 c = home + glm::ivec2(dx, dz) * 2;
          glm::ivec2 e = c + (K.line ? (rot ? glm::ivec2(0, len - 1) : glm::ivec2(len - 1, 0)) : glm::ivec2(0));
          int r2 = rot;
          bool ok = true;
          for (auto q : cells(s, c, e, K.line, r2)) ok = ok && Build::fits(g, k, q, r2).empty() && at_cell(s, q - 1) < 0 && at_cell(s, q + 1) < 0;
          if (ok) return kind = k, a = c, b = e, rot = r2, true;
        }
  }
  return !why.empty() && (kind = -1, true); // nothing affordable: wait
}

static bool reach(CursorState& c, glm::vec2 to, float dt, float speed) {
  if (c.pointer.x < 0) c.pointer = glm::vec2(c.w * 0.5f, c.h * 0.5f);
  glm::vec2 d = to - c.pointer;
  float l = glm::length(d), st = speed * dt;
  c.pointer = l <= st ? to : c.pointer + d / l * st;
  return l <= st;
}

static void bot(Game& g, float dt) {
  BuildState& s = *g.build;
  CursorState& c = *g.cursor;
  s.bot_t += dt;
  std::string aim = Ach::aim(g);
  if (s.step.empty()) {
    s.driving = false;
    if (aim == "/ev/removed" && !s.list.empty()) { // the goal asks for a removal: the newest goes
      s.aim_a = s.aim_b = s.list.back().cell, s.step = "pick", s.bot_kind = s.list.back().kind;
      s.doing = "remove the " + to_lower(s.kinds[s.list.back().kind].called) + " at " + std::to_string(s.aim_a.x) + "," + std::to_string(s.aim_a.y) + " (right click)";
    } else {
      int kind = -1, rot = 0;
      std::string why;
      if (!next_job(g, kind, s.aim_a, s.aim_b, rot, why)) return void((s.doing = "", s.tool = -1)); // nothing to build: the tool down, the cursor's own hand plays
      s.driving = true;
      if (kind < 0) return void(s.doing = "wait: " + why);
      s.bot_kind = kind, s.rot_want = rot, s.step = "pick";
      const BuildKind& k = s.kinds[kind];
      s.doing = "place a " + to_lower(k.called) + (k.line && s.aim_a != s.aim_b ? " row" : "") + " at " + std::to_string(s.aim_a.x) + "," + std::to_string(s.aim_a.y) +
                (rot % 2 ? ", turned" : "");
      for (auto& [r, n] : k.cost.items()) s.doing += ", " + std::to_string(n.get<int>()) + " " + r;
    }
  }
  s.driving = true;
  bool removing = s.doing.rfind("remove", 0) == 0;
  if (s.step == "pick") { // the tool in hand and turned: a key a step, as a hand would
    if (s.bot_t < 0.12f) return;
    s.bot_t = 0;
    if (s.tool != s.bot_kind) { s.tool = (s.tool + 2) % ((int)s.kinds.size() + 1) - 1; g.sfx("ui_move"); return; }
    if (!removing && s.rot % 4 != s.rot_want % 4) { s.rot = (s.rot + 1) % 4; g.happened("rotated", s.kinds[s.tool].id), g.sfx("ui_move"); return; }
    s.step = "pan";
  }
  glm::vec2 m = corner(s, s.aim_a) + 0.5f * s.cell; // the footprint's corner cell (the tool's ghost starts at the cell under the pointer)
  glm::vec3 w(m.x, ground_y(g, m.x, m.y), m.y);
  bool front;
  glm::vec2 px = Cursor::screen(g, w, &front);
  if (s.step == "pan") { // the camera over the spot (its focus slides as the cursor's own pan does)
    if (front && px.x > 30 && px.y > 30 && px.x < c.w - 30 && px.y < c.h - 30) return void(s.step = "point");
    glm::vec3 d = w - c.focus;
    d.y = 0;
    float l = glm::length(d), v = num(c.spec.value("camera", json::object()), "pan", 12) * (c.dist / 18) * dt;
    if (c.follow) return void(s.step = "point");
    c.focus += l <= v ? d : d / l * v, c.focus.y = ground_y(g, c.focus.x, c.focus.z);
    return;
  }
  if (s.step == "point") {
    if (!reach(c, px, dt, 500)) return;
    if (removing) c.down |= 4, c.right_at = c.pointer, s.step = "wait";
    else c.down |= 1, c.buttons |= 1, c.press_at = c.pointer, s.step = s.aim_b != s.aim_a ? "drag" : "let";
    s.bot_t = 0;
    return;
  }
  if (s.step == "drag") {
    glm::vec2 e = corner(s, s.aim_b) + 0.5f * s.cell;
    if (reach(c, Cursor::screen(g, glm::vec3(e.x, ground_y(g, e.x, e.y), e.y)), dt, 300)) s.step = "let";
    return;
  }
  if (s.step == "let") return void((c.buttons &= ~1u, c.up |= 1, c.up_at = c.pointer, s.step = "wait", s.bot_t = 0));
  if (s.step == "wait" && s.bot_t > 0.4f) {
    s.step = "";
    if (!removing) s.bot_done++, s.bot_kind = (s.bot_kind + 1) % (int)s.kinds.size();
  }
}

// ---------- every play step ----------
static glm::ivec2 cell_of(const BuildState& s, glm::vec3 p) { return glm::ivec2(glm::floor((glm::vec2(p.x, p.z) - s.origin) / s.cell)); }
// the cell a pick is in: 5 cm on along the ray (a building's front face is on its edge: its own cell, not the one before)
static glm::ivec2 cell_in(const Game& g, const Pick& p) { return cell_of(*g.build, p.point + normalized(p.point - glm::vec3(Cursor::camera(g)[3])) * 0.05f); }

void Build::tick(Game& g, float dt) {
  BuildState& s = *g.build;
  CursorState& c = *g.cursor;
  if (g.ai) bot(g, dt);
  else {
    s.driving = false;
    const char* acts[3] = {"build_next", "build_prev", "build_rotate"};
    for (int i = 0; i < 3; i++) {
      bool h = g.held(acts[i]);
      if (h && !s.held[i]) {
        int n = (int)s.kinds.size() + 1; // the kinds, then none
        if (i < 2) s.tool = ((s.tool + 1 + (i ? -1 : 1)) % n + n) % n - 1, s.pressing = false, g.sfx("ui_move");
        else if (s.tool >= 0) s.rot = (s.rot + 1) % 4, g.happened("rotated", s.kinds[s.tool].id), g.sfx("ui_move");
      }
      s.held[i] = h;
    }
  }
  s.ghost.clear(), s.fits = false, s.why = "";
  if (s.tool < 0) return void(s.pressing = false); // no tool: the cursor selects and orders as before
  const BuildKind& k = s.kinds[s.tool];
  if (c.down & 1) { // a press: the row starts here (the cursor never sees it: no box selection)
    Pick p = Cursor::pick(g, c.press_at);
    s.pressing = !p.kind.empty(), s.from = cell_in(g, p);
    c.down &= ~1u, c.press_at = glm::vec2(-1);
  }
  bool hover = !c.hover.kind.empty();
  glm::ivec2 here = cell_in(g, c.hover);
  int rot = s.rot;
  if (s.pressing || hover) s.ghost = cells(s, s.pressing ? s.from : here, here, k.line && s.pressing, rot);
  if (c.up & 1) { // let go: the row (or the one) is placed, each paid for, as far as the money goes
    Pick p = Cursor::pick(g, c.up_at);
    if (s.pressing && !p.kind.empty()) {
      int r = s.rot, n = 0;
      for (glm::ivec2 q : cells(s, s.from, cell_in(g, p), k.line, r)) n += place(g, s.tool, q, r);
      g.sfx(n ? "land" : "ui_denied");
    }
    s.pressing = false, s.ghost.clear();
    c.up &= ~1u;
  }
  if (c.down & 4) { // a right click with a tool: removed
    Pick p = Cursor::pick(g, c.right_at);
    if (!p.kind.empty() && !remove(g, cell_in(g, p))) g.sfx("ui_denied");
    c.down &= ~4u;
  }
  s.fits = !s.ghost.empty();
  for (glm::ivec2 q : s.ghost)
    if (std::string w = fits(g, s.tool, q, rot); !w.empty()) { s.fits = false, s.why = w; break; }
  s.ghost_rot = rot;
}

bool Build::driving(const Game& g) { return g.build && g.build->driving; }

void Build::plan(const Game& g, std::string& goal, std::string& how) {
  const BuildState& s = *g.build;
  if (!g.ai || s.doing.empty()) return;
  goal = "build on the grid (" + std::to_string(s.list.size()) + " standing, " + std::to_string(s.placed) + " placed)";
  how = s.doing;
}

// ---------- drawn ----------
static glm::mat4 where(const BuildState& s, const BuildKind& k, glm::ivec2 cell, int rot, float y, const Model* m) {
  glm::vec2 lo = corner(s, cell), hi = corner(s, cell + span(k, rot)), mid = (lo + hi) * 0.5f;
  glm::mat4 at = glm::translate(glm::mat4(1), glm::vec3(mid.x, y, mid.y));
  if (!m) return glm::scale(at, glm::vec3(hi.x - lo.x, k.h, hi.y - lo.y) * glm::vec3(0.98f, 1, 0.98f)) * glm::translate(glm::mat4(1), glm::vec3(0, 0.5f, 0));
  auto [a, b] = model_box(*m);
  glm::vec3 e = b - a;
  float fit = std::min(k.size.x * s.cell / std::max(e.x, 1e-3f), k.size.y * s.cell / std::max(e.z, 1e-3f)); // the model fitted to its cells (unturned)
  at = glm::rotate(at, rot * 1.5707963f, glm::vec3(0, 1, 0));
  return glm::translate(glm::scale(at, glm::vec3(fit)), glm::vec3(-(a.x + b.x) * 0.5f, -a.y, -(a.z + b.z) * 0.5f));
}

void Build::draw(const Game& g) {
  const BuildState& s = *g.build;
  Material mat = world_material();
  auto box = [&](const glm::mat4& at, glm::vec3 tint) { mat.tint = tint, ps1_draw(godot_mesh(false, 255), mat, at); };
  for (auto& b : s.list) {
    const BuildKind& k = s.kinds[b.kind];
    if (k.model) model_draw(*k.model, where(s, k, b.cell, b.rot, b.y, k.model));
    else box(where(s, k, b.cell, b.rot, b.y, nullptr), hex_colour(k.box));
  }
  if (s.tool < 0) return;
  const BuildKind& k = s.kinds[s.tool];
  for (glm::ivec2 q : s.ghost) { // the ghost: green where it fits, red where not
    glm::vec2 m = corner(s, q) + 0.5f * s.cell * glm::vec2(span(k, s.ghost_rot));
    float y = ground_y(g, m.x, m.y) + 0.02f;
    if (k.model) model_draw(*k.ghost[s.fits ? 0 : 1], where(s, k, q, s.ghost_rot, y, k.ghost[0].get()));
    else box(where(s, k, q, s.ghost_rot, y, nullptr), s.fits ? glm::vec3(0.4f, 1, 0.5f) : glm::vec3(1, 0.35f, 0.3f));
  }
}

void Build::hud(const Game& g, const Cursor::Fill& fill, const Cursor::Text& text) {
  const BuildState& s = *g.build;
  const CursorState& c = *g.cursor;
  const glm::vec4 ok(0.4f, 1, 0.5f, 1), no(1, 0.35f, 0.3f, 1);
  if (s.tool >= 0) // each ghost cell's footprint outlined on the ground
    for (glm::ivec2 q : s.ghost) {
      glm::vec2 a = corner(s, q), b = corner(s, q + span(s.kinds[s.tool], s.ghost_rot));
      glm::vec2 k[4] = {a, {b.x, a.y}, b, {a.x, b.y}};
      float y = ground_y(g, (a.x + b.x) * 0.5f, (a.y + b.y) * 0.5f) + 0.03f;
      for (int e = 0; e < 4; e++)
        for (int i = 0; i < 10; i++) {
          glm::vec2 p2 = glm::mix(k[e], k[(e + 1) % 4], i / 10.0f);
          bool front;
          glm::vec2 p = Cursor::screen(g, glm::vec3(p2.x, y, p2.y), &front);
          if (front) fill(p.x, p.y, 1, 1, s.fits ? ok : no);
        }
    }
  std::string line;
  if (s.tool < 0) line = "BUILD " + g.key_name("build_next") + ": PICK A BUILDING";
  else {
    const BuildKind& k = s.kinds[s.tool];
    line = k.called;
    for (auto& [r, n] : k.cost.items()) line += " " + std::to_string(n.get<int>()) + " " + to_upper(r);
    line += "  " + g.key_name("build_rotate") + " TURN  RIGHT CLICK REMOVES";
  }
  fill(0, c.h - 11.0f, (float)c.w, 11, glm::vec4(0, 0, 0, 0.55f));
  text(3, c.h - 10.0f, glm::vec4(1), line);
  if (s.tool >= 0 && !s.why.empty() && !s.ghost.empty()) text(3, c.h - 21.0f, no, to_upper(s.why));
}

// ---------- kept ----------
json Build::save(const Game& g) {
  json out = json::array();
  if (g.build)
    for (auto& b : g.build->list) out.push_back({g.build->kinds[b.kind].id, b.cell.x, b.cell.y, b.rot});
  return out;
}

void Build::load(Game& g, const json& j) {
  if (!g.build || !j.is_array()) return;
  BuildState& s = *g.build;
  s.list.clear(); // the economy keeps its own counts (its own part, from the same moment)
  changed(g, {0, 0}, {0, 0});
  for (auto& b : j)
    for (int i = 0; i < (int)s.kinds.size(); i++)
      if (b.is_array() && b.size() == 4 && b[0].is_string() && s.kinds[i].id == b[0].get<std::string>()) put(g, i, {b[1].get<int>(), b[2].get<int>()}, b[3].get<int>() & 3, false);
}

static bool part = Progress::part("build", [](Game& g) { return g.build ? Build::save(g) : json(); }, [](Game& g, const json& j, bool) { Build::load(g, j); });

json Build::achievements(const json& rec, json list) {
  if (!rec.is_object() || !rec.contains("build") || !rec["build"].is_object() || !list.is_array()) return list;
  for (auto& e : file().value("achievements", json::array())) list.push_back(e);
  return list;
}
