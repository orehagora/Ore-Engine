// Base cursor_world_picking (cursor.h): the cursor camera, picking, hover, selection, orders, click-to-move and the
// auto-player's hand on the mouse.
#include "cursor.h"
#include "achievements.h"
#include "build.h"
#include "combat.h"
#include "game.h"
#include "gdmath.h"
#include "level_edit.h"
#include <SDL3/SDL_scancode.h>
#include <climits>
#include <glm/gtc/matrix_transform.hpp>
using nlohmann::json;
using namespace gd;

static bool off(glm::vec3 v) { return v.x >= INF; }
static float num(const json& j, const char* k, float d) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<float>() : d; }

static float ground_y(const Game& g, float x, float z) {
  if (g.has_gen) return (float)const_cast<Game&>(g).gen.height(x, z);
  json s = g.rec.value("start", json{0, 0, 0});
  return s.is_array() && s.size() == 3 ? s[1].get<float>() - 0.1f : 0.0f; // a fixed level's floor: its start stands 0.1 m over it
}

static std::string base_name(const std::string& glb) {
  size_t a = glb.find_last_of('/'), b = glb.rfind(".glb");
  std::string n = glb.substr(a == std::string::npos ? 0 : a + 1, b == std::string::npos ? std::string::npos : b - (a == std::string::npos ? 0 : a + 1));
  for (char& c : n) c = c == '_' ? ' ' : c;
  return n;
}

void Cursor::setup(Game& g) {
  if (!g.rec.contains("cursor") || !g.rec["cursor"].is_object()) return void(g.cursor = nullptr);
  auto s = std::make_shared<CursorState>();
  s->spec = g.rec["cursor"];
  const json& c = s->spec.value("camera", json::object());
  s->yaw = glm::radians(num(c, "yaw", 0)), s->pitch = glm::radians(std::clamp(num(c, "pitch", 55), 10.0f, 89.4f)), s->dist = num(c, "dist", 18);
  json z = c.value("zoom", json::array({6, 60}));
  if (z.is_array() && z.size() == 2) s->zmin = z[0].get<float>(), s->zmax = z[1].get<float>();
  s->dist = std::clamp(s->dist, s->zmin, s->zmax);
  s->move = s->spec.value("move", "");
  s->avatar = s->spec.value("avatar", !s->move.empty());
  s->follow = !s->move.empty() && c.value("follow", true);
  s->focus = g.player.position;
  g.cursor = s;
  s->focus.y = ground_y(g, s->focus.x, s->focus.z);
  g.fp = false; // a free cursor: never mouse look
}

glm::mat4 Cursor::proj(int w, int h) { return glm::perspective(glm::radians(50.0f), (float)w / h, 0.2f, 120.0f); }

glm::mat4 Cursor::camera(const Game& g) {
  const CursorState& s = *g.cursor;
  glm::vec3 f = s.follow ? g.player.position : s.focus;
  glm::vec3 back(sinf(s.yaw) * cosf(s.pitch), sinf(s.pitch), cosf(s.yaw) * cosf(s.pitch)); // yaw 0: from the south, looking north (-z)
  return glm::inverse(glm::lookAt(f + back * s.dist, f, glm::vec3(0, 1, 0)));
}

glm::vec2 Cursor::screen(const Game& g, glm::vec3 p, bool* front) {
  const CursorState& s = *g.cursor;
  glm::vec4 c = proj(s.w, s.h) * glm::inverse(camera(g)) * glm::vec4(p, 1);
  if (front) *front = c.w > 0.01f;
  if (c.w <= 0.01f) return glm::vec2(-1e4f);
  return {(c.x / c.w + 1) * 0.5f * s.w, (1 - c.y / c.w) * 0.5f * s.h};
}

static void ray(const Game& g, glm::vec2 px, glm::vec3& from, glm::vec3& dir) {
  const CursorState& s = *g.cursor;
  glm::mat4 cam = Cursor::camera(g);
  glm::vec4 p = glm::inverse(Cursor::proj(s.w, s.h) * glm::inverse(cam)) * glm::vec4(2 * px.x / s.w - 1, 1 - 2 * px.y / s.h, 1, 1);
  from = glm::vec3(cam[3]), dir = glm::normalize(glm::vec3(p) / p.w - from);
}

// a ray against a world's things (its models) and solid boxes; a box's hit is the ground there (a wall, a floor slab)
static void hit_world(const Game& g, const World& w, Chunk ch, glm::vec3 from, glm::vec3 dir, Pick& thing, float& ground) {
  auto near_ray = [&](glm::vec3 c, float r) { glm::vec3 d = c - from; float t = glm::dot(d, dir); return t > -r && glm::length(d - dir * t) < r; };
  for (const Solid& s : w.solids) {
    if (!near_ray(s.centre, glm::length(s.size) * 0.5f)) continue;
    glm::vec3 o = rotated_y(from - s.centre, -s.yaw), d = rotated_y(dir, -s.yaw), hit;
    if (ray_box(-s.size * 0.5f, s.size, o, d, hit)) ground = std::min(ground, glm::length(hit - o));
  }
  for (int i = 0; i < (int)w.items.size(); i++) {
    const Placed& p = w.items[i];
    if (!p.model) continue;
    auto [lo, hi] = model_box(*p.model);
    glm::vec3 c(p.at * glm::vec4((lo + hi) * 0.5f, 1));
    float scale = glm::length(glm::vec3(p.at[0]));
    if (!near_ray(c, glm::length(hi - lo) * 0.5f * std::max(scale, glm::length(glm::vec3(p.at[1]))))) continue;
    glm::mat4 inv = glm::inverse(p.at);
    glm::vec3 o(inv * glm::vec4(from, 1)), d(inv * glm::vec4(dir, 0)), hit;
    float len = glm::length(d);
    if (len <= 0 || !ray_box(lo, hi - lo, o, d / len, hit)) continue;
    float t = glm::length(glm::vec3(p.at * glm::vec4(hit, 1)) - from);
    bool critter = t < thing.t && std::any_of(g.creatures.begin(), g.creatures.end(), [&](const Creature& k) { return k.chunk == ch && k.item == i; });
    if (t < thing.t && (p.visible || critter)) // not a taken pickup
      thing ={critter ? "creature" : "thing", from + dir * t, {}, nullptr, ch, i, base_name(p.glb), t};
  }
}

Pick Cursor::pick(const Game& g, glm::vec2 px) {
  const CursorState& s = *g.cursor;
  if (px.x < 0 || px.y < 0 || px.x >= s.w || px.y >= s.h) return {};
  glm::vec3 from, dir;
  ray(g, px, from, dir);
  Pick thing;
  thing.t = 1e30f;
  float ground = 1e30f;
  hit_world(g, g.level, {INT_MIN, 0}, from, dir, thing, ground);
  for (auto& [c, w] : g.gen.chunks) hit_world(g, w, c, from, dir, thing, ground);
  if (g.arena)
    if (Mobs::Foe f = g.arena->mobs.pick(from, dir, 300); !f.empty() && f.t < thing.t) thing = {"creature", from + dir * f.t, {}, f.c, {INT_MIN, 0}, -1, f.c->name, f.t};
  if (g.has_gen) { // the ground sheet: steps as long as the gap under the ray allows (ground no steeper than 1 in 2), then halved to a few cm
    float a = 0, b = -1, k = std::max(1e-3f, -dir.y) + 0.5f * glm::length(glm::vec2(dir.x, dir.z));
    for (float t = 0, n = 0; t <= 240 && b < 0 && n < 160; n++) { // shortcut: a ray skimming the ground for 160 steps finds nothing
      glm::vec3 q = from + dir * t;
      float gap = q.y - ground_y(g, q.x, q.z);
      if (gap <= 0) b = t;
      else a = t, t += std::max(0.05f, gap / k);
    }
    for (int i = 0; i < 10 && b > 0; i++) {
      float m = (a + b) * 0.5f;
      glm::vec3 q = from + dir * m;
      (q.y <= ground_y(g, q.x, q.z) ? b : a) = m;
    }
    if (b > 0) ground = std::min(ground, b);
  } else if (dir.y < -1e-4f) ground = std::min(ground, (ground_y(g, 0, 0) - from.y) / dir.y); // a fixed level: its floor's plane under everything
  Pick p;
  if (thing.t < 1e29f && thing.t <= ground + 0.05f) p = thing;
  else if (ground < 1e29f) p.kind = "ground", p.point = from + dir * ground, p.t = ground;
  else return {};
  float cell = num(s.spec, "grid", 1);
  json o = s.spec.value("grid_origin", json::array({0, 0}));
  glm::vec2 org = o.is_array() && o.size() == 2 ? glm::vec2(o[0].get<float>(), o[1].get<float>()) : glm::vec2(0);
  p.cell = glm::ivec2(glm::floor((glm::vec2(p.point.x, p.point.z) - org) / (cell > 0 ? cell : 1.0f)));
  return p;
}

glm::vec3 Cursor::at(const Game& g, const Pick& p) {
  if (p.mob) return p.mob->p;
  const World* w = p.chunk.first == INT_MIN ? &g.level : g.gen.chunks.count(p.chunk) ? &g.gen.chunks.at(p.chunk) : nullptr;
  if (w && p.item >= 0 && p.item < (int)w->items.size()) return glm::vec3(w->items[p.item].at[3]);
  return p.point;
}

static bool alive(const Game& g, const Pick& p) {
  if (p.mob) return p.mob->mode != "dead" && g.arena && std::find(g.arena->mobs.live.begin(), g.arena->mobs.live.end(), p.mob) != g.arena->mobs.live.end();
  return p.chunk.first == INT_MIN || g.gen.chunks.count(p.chunk);
}

const Pick& Cursor::under(const Game& g) { return g.cursor->hover; }
const std::vector<Pick>& Cursor::selected(const Game& g) { return g.cursor->sel; }
std::vector<Order> Cursor::orders(Game& g) {
  std::vector<Order> out(g.cursor->queue.begin(), g.cursor->queue.end());
  g.cursor->queue.clear();
  return out;
}
bool Cursor::boxed(const Game& g, glm::vec3& a, glm::vec3& b) { return a = g.cursor->box_a, b = g.cursor->box_b, g.cursor->boxed; }

// the camera moves: m.x right, m.y forward (in the picture's directions), turn in radians
static void steer(Game& g, float dt, glm::vec2 m, float turn) {
  CursorState& s = *g.cursor;
  const json& c = s.spec.value("camera", json::object());
  s.yaw += turn * dt;
  if (s.follow) return;
  glm::vec3 fwd(-sinf(s.yaw), 0, -cosf(s.yaw)), right(cosf(s.yaw), 0, -sinf(s.yaw));
  s.focus += (right * m.x + fwd * m.y) * num(c, "pan", 12) * (s.dist / 18) * dt;
  json b = c.value("bounds", json());
  if (b.is_array() && b.size() == 2)
    s.focus.x = std::clamp(s.focus.x, b[0][0].get<float>(), b[1][0].get<float>()), s.focus.z = std::clamp(s.focus.z, b[0][1].get<float>(), b[1][1].get<float>());
  s.focus.y = ground_y(g, s.focus.x, s.focus.z);
}

void Cursor::input(Game& g, glm::vec2 pointer, uint32_t buttons, float dt, int w, int h) {
  CursorState& s = *g.cursor;
  s.w = w, s.h = h;
  if (g.ai) return;
  if (g.state != "play" || g.pause_on) { s.buttons = buttons, s.down = s.up = 0; return; } // a menu's click is not the world's
  s.pointer = pointer;
  uint32_t pressed = buttons & ~s.buttons, released = s.buttons & ~buttons;
  if (pressed & 1) s.press_at = pointer;
  if (pressed & 4) s.right_at = pointer; // a right press orders at once, where it was
  if (released & 1) s.up_at = pointer;
  s.down |= pressed, s.up |= released & 1, s.buttons = buttons;
  const uint8_t* k = g.keys;
  if (!k || g.typing) return;
  s.shift = k[SDL_SCANCODE_LSHIFT] || k[SDL_SCANCODE_RSHIFT];
  const json& c = s.spec.value("camera", json::object());
  glm::vec2 m((float)(k[SDL_SCANCODE_D] || k[SDL_SCANCODE_RIGHT]) - (k[SDL_SCANCODE_A] || k[SDL_SCANCODE_LEFT]), (float)(k[SDL_SCANCODE_W] || k[SDL_SCANCODE_UP]) - (k[SDL_SCANCODE_S] || k[SDL_SCANCODE_DOWN]));
  float edge = num(c, "edge", 6);
  if (edge > 0 && pointer.x >= 0 && pointer.y >= 0 && pointer.x < w && pointer.y < h && !s.dragging)
    m += glm::vec2(pointer.x < edge ? -1 : pointer.x >= w - edge ? 1 : 0, pointer.y < edge ? 1 : pointer.y >= h - edge ? -1 : 0);
  float turn = c.value("rotate", true) ? glm::radians(num(c, "turn", 90)) * ((float)g.held("turn_left") - g.held("turn_right")) : 0;
  steer(g, dt, glm::clamp(m, -1.0f, 1.0f), turn);
}

void Cursor::wheel(Game& g, int steps) {
  CursorState& s = *g.cursor;
  float k = num(s.spec.value("camera", json::object()), "zoom_step", 1.15f);
  s.dist = std::clamp(s.dist * powf(k, (float)-steps), s.zmin, s.zmax);
}

static void walk(Game& g, const Pick& p) {
  CursorState& s = *g.cursor;
  s.walk_to = p.kind == "ground" ? p.point : Cursor::at(g, p), s.path_t = 0;
}

static void choose(Game& g, std::vector<Pick> add) {
  CursorState& s = *g.cursor;
  if (!s.shift) s.sel.clear();
  for (Pick& p : add)
    if (std::none_of(s.sel.begin(), s.sel.end(), [&](const Pick& q) { return q.same(p); })) {
      g.happened("select", p.name);
      s.sel.push_back(p);
    }
}

static void order(Game& g, const Pick& p) {
  CursorState& s = *g.cursor;
  Order o{p.point, p.cell, p.kind == "ground" ? Pick{} : p, s.sel};
  s.queue.push_back(o);
  if (s.queue.size() > 32) s.queue.pop_front(); // nobody reads them (no base acts on orders): the newest are kept
  s.last = o, s.last_t = 0, s.given++;
  g.sfx("ui_select");
  g.happened("order", p.kind == "ground" ? "ground" : p.name);
}

// everything in the box from a to b (pixels) that the record's "select" lets a box take
static std::vector<Pick> in_box(const Game& g, glm::vec2 a, glm::vec2 b) {
  const CursorState& s = *g.cursor;
  json kinds = s.spec.value("select", json::array({"creature"}));
  auto takes = [&](const char* k) { return std::find(kinds.begin(), kinds.end(), json(k)) != kinds.end(); };
  glm::vec2 lo = glm::min(a, b), hi = glm::max(a, b);
  std::vector<Pick> out;
  auto inside = [&](glm::vec3 p) { bool front; glm::vec2 q = Cursor::screen(g, p + glm::vec3(0, 0.5f, 0), &front); return front && q.x >= lo.x && q.y >= lo.y && q.x <= hi.x && q.y <= hi.y; };
  if (takes("creature") && g.arena)
    for (auto& m : g.arena->mobs.live)
      if (m->mode != "dead" && inside(m->p)) out.push_back({"creature", m->p, {}, m, {INT_MIN, 0}, -1, m->name});
  auto world = [&](const World& w, Chunk ch) {
    for (int i = 0; i < (int)w.items.size(); i++) {
      bool critter = std::any_of(g.creatures.begin(), g.creatures.end(), [&](const Creature& k) { return k.chunk == ch && k.item == i; });
      glm::vec3 p(w.items[i].at[3]);
      if ((critter ? takes("creature") : takes("thing") && w.items[i].visible) && inside(p)) out.push_back({critter ? "creature" : "thing", p, {}, nullptr, ch, i, base_name(w.items[i].glb)});
    }
  };
  world(g.level, {INT_MIN, 0});
  for (auto& [c, w] : g.gen.chunks) world(w, c);
  return out;
}

// ---------- the auto-player's hand on the mouse ----------
static bool reach(CursorState& s, glm::vec2 to, float dt, float speed) { // the pointer slides there; true when it is there
  glm::vec2 d = to - s.pointer;
  if (s.pointer.x < 0) s.pointer = glm::vec2(s.w * 0.5f, s.h * 0.5f), d = to - s.pointer;
  float l = glm::length(d), step = speed * dt;
  s.pointer = l <= step ? to : s.pointer + d / l * step;
  return l <= step;
}
static glm::vec2 inset(const CursorState& s, glm::vec2 p, float m) { return glm::clamp(p, glm::vec2(m), glm::vec2(s.w - m, s.h - m)); }
static bool on_screen(const CursorState& s, glm::vec2 p, bool front, float m) { return front && p.x >= m && p.y >= m && p.x <= s.w - m && p.y <= s.h - m; }

static void bot(Game& g, float dt) {
  CursorState& s = *g.cursor;
  s.bot_t += dt;
  if (!s.move.empty()) { // click-to-move: click the ground toward the goal, the avatar walks the path there
    glm::vec3 goal = g.goal();
    bool front;
    glm::vec2 sp = Cursor::screen(g, goal, &front);
    float away = glm::length(glm::vec2(goal.x - g.player.position.x, goal.z - g.player.position.z));
    bool stale = off(s.walk_to) || (on_screen(s, sp, front, 8) && glm::length(glm::vec2(s.walk_to.x - goal.x, s.walk_to.z - goal.z)) > 1.0f);
    char t[160];
    snprintf(t, sizeof t, "click the ground toward the goal (%d m away); the avatar walks the path there", (int)away);
    s.doing = t;
    if (!stale || s.bot_t < 0.5f) return;
    if (!front) sp = glm::vec2(s.w * 0.5f, 10); // behind the camera: the far edge
    if (reach(s, inset(s, sp, 8), dt, 900)) {
      uint32_t b = s.move == "right" ? 4 : 1;
      s.down |= b, s.up |= b & 1, s.press_at = s.up_at = s.right_at = s.pointer, s.bot_t = 0;
    }
    return;
  }
  // no avatar: take a creature (else a thing) in turn, drag a box round it, right-click the ground beside it
  bool front;
  glm::vec2 sp = s.aim.kind.empty() ? glm::vec2(0) : Cursor::screen(g, Cursor::at(g, s.aim) + glm::vec3(0, 0.5f, 0), &front);
  if (!s.aim.kind.empty() && !alive(g, s.aim)) s.step = "";
  if (s.step.empty()) {
    std::vector<Pick> all;
    if (g.arena)
      for (auto& m : g.arena->mobs.live)
        if (m->mode != "dead") all.push_back({"creature", m->p, {}, m, {INT_MIN, 0}, -1, m->name});
    if (all.empty()) { // no creatures: the things
      for (int i = 0; i < (int)g.level.items.size(); i++)
        if (g.level.items[i].visible) all.push_back({"thing", glm::vec3(g.level.items[i].at[3]), {}, nullptr, {INT_MIN, 0}, i, base_name(g.level.items[i].glb)});
    }
    float best = 1e30f;
    s.aim = {};
    for (Pick& p : all) { // the nearest not ordered last, so it goes round them all
      float d = glm::distance(Cursor::at(g, p), s.focus) + (p.same(s.last.target) || (!s.last.group.empty() && p.same(s.last.group[0])) ? 1e6f : 0);
      if (d < best) best = d, s.aim = p;
    }
    s.step = s.aim.kind.empty() ? "order" : "pan";
    s.drag_to = glm::vec2(s.w * 0.5f, s.h * 0.6f);
  }
  std::string name = s.aim.name.empty() ? "nothing" : s.aim.name;
  if (s.step == "pan") {
    s.doing = "pan the camera over to the " + name;
    if (on_screen(s, sp, front, 30)) s.step = "point";
    else {
      glm::vec3 d = Cursor::at(g, s.aim) - s.focus;
      d.y = 0;
      float l = glm::length(d), v = num(s.spec.value("camera", json::object()), "pan", 12) * (s.dist / 18) * dt;
      s.focus += l <= v ? d : d / l * v;
      s.focus.y = ground_y(g, s.focus.x, s.focus.z);
    }
  } else if (s.step == "point") {
    s.doing = "drag a box round the " + name + " to select it";
    if (reach(s, inset(s, sp - glm::vec2(16, 14), 2), dt, 500)) s.down |= 1, s.press_at = s.pointer, s.buttons |= 1, s.step = "drag";
  } else if (s.step == "drag") {
    s.doing = "drag a box round the " + name + " to select it";
    if (reach(s, inset(s, sp + glm::vec2(16, 14), 2), dt, 300)) s.buttons &= ~1u, s.up |= 1, s.up_at = s.pointer, s.step = "check";
  } else if (s.step == "check") { // the release was handled last step
    bool got = std::any_of(s.sel.begin(), s.sel.end(), [&](const Pick& p) { return p.same(s.aim); });
    s.step = got ? "order" : "";
    glm::vec3 to = Cursor::at(g, s.aim) + rotated_y(glm::vec3(0, 0, -5), (float)(s.given % 6) * 1.047f); // round it, a sixth turn each time
    s.drag_to = Cursor::screen(g, to, &front);
    if (!on_screen(s, s.drag_to, front, 8)) s.drag_to = inset(s, s.drag_to, 8);
  } else if (s.step == "order") {
    s.doing = s.sel.empty() ? "right-click the ground to give an order there" : "right-click the ground to order the " + name + " there";
    if (reach(s, s.drag_to, dt, 500)) s.down |= 4, s.right_at = s.pointer, s.step = "wait", s.bot_t = 0;
  } else if (s.step == "wait") {
    if (s.bot_t > 0.6f) s.step = "";
  }
}

glm::vec3 Cursor::tick(Game& g, float dt) {
  CursorState& s = *g.cursor;
  s.last_t += dt;
  std::erase_if(s.sel, [&](const Pick& p) { return !alive(g, p); });
  if (s.follow) s.focus = g.player.position;
  if (g.ai && !Build::driving(g)) bot(g, dt); // grid_build_mode's hand has the mouse while it builds
  s.hover = pick(g, s.pointer);
  if (s.up & 1) { // a left click, or the end of a box-drag
    if (s.press_at.x >= 0 && glm::distance(s.up_at, s.press_at) > 4) {
      choose(g, in_box(g, s.press_at, s.up_at));
      Pick a = pick(g, s.press_at), b = pick(g, s.up_at);
      s.boxed = !a.kind.empty() && !b.kind.empty(), s.box_a = a.point, s.box_b = b.point;
    } else if (Pick p = pick(g, s.up_at); !p.kind.empty()) {
      if (s.move == "left") walk(g, p);
      if (p.kind != "ground") choose(g, {p});
      else if (s.move.empty() && !s.shift) s.sel.clear();
    }
    s.press_at = glm::vec2(-1);
  }
  if (s.down & 4)
    if (Pick p = pick(g, s.right_at); !p.kind.empty()) {
      if (s.move == "right") walk(g, p);
      order(g, p);
    }
  s.down = s.up = 0;
  s.dragging = (s.buttons & 1) && s.press_at.x >= 0 && glm::distance(s.pointer, s.press_at) > 4;
  if (s.move.empty() || off(s.walk_to)) return glm::vec3(0);
  glm::vec3 p = g.player.position;
  if (glm::length(glm::vec2(s.walk_to.x - p.x, s.walk_to.z - p.z)) < 0.35f) return s.walk_to = glm::vec3(INF), glm::vec3(0);
  if ((s.path_t -= dt) <= 0) { // the auto-player's own map and A* (game.cpp), round what is in the way
    s.path_t = 0.33f;
    g._map();
    s.path = g._point_path(g._open_cell(p), g._open_cell(s.walk_to));
  }
  glm::vec3 to = s.path.size() > 3 ? glm::vec3(s.path[2].x, 0, s.path[2].y) : s.walk_to;
  to -= p, to.y = 0;
  return normalized(to);
}

void Cursor::plan(const Game& g, std::string& goal, std::string& how) {
  const CursorState& s = *g.cursor;
  if (!g.ai || s.doing.empty()) return;
  if (s.move.empty()) goal = "select creatures and give them orders (" + std::to_string(s.given) + " given)";
  how = s.doing;
}

// ---------- the picture ----------
void Cursor::draw(const Game& g, const Fill& fill, const Text& text) {
  const CursorState& s = *g.cursor;
  const glm::vec4 white(1), black(0, 0, 0, 1), green(0.35f, 1, 0.45f, 1), gold(1, 0.85f, 0.2f, 1);
  auto frame = [&](glm::vec2 a, glm::vec2 b, glm::vec4 c) {
    glm::vec2 lo = glm::min(a, b), hi = glm::max(a, b);
    fill(lo.x, lo.y, hi.x - lo.x, 1, c), fill(lo.x, hi.y, hi.x - lo.x + 1, 1, c), fill(lo.x, lo.y, 1, hi.y - lo.y, c), fill(hi.x, lo.y, 1, hi.y - lo.y, c);
  };
  float cell = num(s.spec, "grid", 1);
  if (s.hover.kind == "ground" && cell > 0) { // the cell under the pointer, dotted
    json o = s.spec.value("grid_origin", json::array({0, 0}));
    glm::vec2 org = o.is_array() && o.size() == 2 ? glm::vec2(o[0].get<float>(), o[1].get<float>()) : glm::vec2(0), c0 = org + glm::vec2(s.hover.cell) * cell;
    glm::vec2 k[4] = {c0, c0 + glm::vec2(cell, 0), c0 + glm::vec2(cell), c0 + glm::vec2(0, cell)};
    for (int e = 0; e < 4; e++)
      for (int i = 0; i < 12; i++) {
        glm::vec2 q = glm::mix(k[e], k[(e + 1) % 4], i / 12.0f);
        bool front;
        glm::vec2 p = screen(g, glm::vec3(q.x, s.hover.point.y + 0.02f, q.y), &front);
        if (front) fill(p.x, p.y, 1, 1, gold);
      }
  }
  for (const Pick& p : s.sel) { // corner marks round each selected one
    bool front;
    glm::vec2 c = screen(g, at(g, p) + glm::vec3(0, 0.5f, 0), &front);
    if (!front) continue;
    for (int sx : {-1, 1})
      for (int sy : {-1, 1}) fill(c.x + sx * 8 - (sx < 0 ? 0 : 3), c.y + sy * 8 - (sy < 0 ? 0 : 0), 4, 1, green), fill(c.x + sx * 8 - (sx < 0 ? 0 : 0), c.y + sy * 8 - (sy < 0 ? 0 : 3), 1, 4, green);
  }
  if (s.last_t < 1.2f) { // where the last order went: a shrinking diamond
    bool front;
    glm::vec2 c = screen(g, s.last.point, &front);
    float r = 3 + (1.2f - s.last_t) * 6;
    for (int i = 0; i < 16 && front; i++) {
      float a = i * 0.3927f;
      fill(c.x + cosf(a) * r, c.y + sinf(a) * r * 0.6f, 1, 1, glm::vec4(1, 0.4f, 0.2f, 1 - s.last_t / 1.2f));
    }
  }
  if (s.dragging) fill(std::min(s.press_at.x, s.pointer.x), std::min(s.press_at.y, s.pointer.y), fabsf(s.pointer.x - s.press_at.x), fabsf(s.pointer.y - s.press_at.y), glm::vec4(0.35f, 1, 0.45f, 0.15f)), frame(s.press_at, s.pointer, green);
  if (s.pointer.x < 0 || s.pointer.y < 0 || s.pointer.x >= s.w || s.pointer.y >= s.h) return;
  std::string label = s.hover.kind == "ground" || s.hover.kind.empty() ? (cell > 0 && !s.hover.kind.empty() ? std::to_string(s.hover.cell.x) + "," + std::to_string(s.hover.cell.y) : "") : s.hover.name;
  if (!label.empty()) text(std::min(s.pointer.x + 9, s.w - 6.0f * label.size()), std::max(2.0f, s.pointer.y - 12), s.hover.kind == "ground" ? gold : white, label);
  for (int i = 0; i < 9; i++) { // the pointer: a small arrow, black edged
    float wd = i < 6 ? i + 1.0f : 9.0f - i;
    fill(s.pointer.x - 1, s.pointer.y + i - 1, wd + 2, 3, black);
  }
  for (int i = 0; i < 8; i++) fill(s.pointer.x, s.pointer.y + i, i < 6 ? i + 1.0f : 8.0f - i, 1, white);
}
