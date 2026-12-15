// side_view_mode (side.h): the walking sim seen from the side, on one plane.
#include "side.h"
#include "units/ladder_climb.h"
#include "units/climb_parts.h"
#include "game.h"
#include "gdmath.h"
#include "log.h"
#include "pieces.h"
#include "world.h"
#include "combat.h"
#include "scroll.h"
#include "gl.h"
#include "ps1.h"
#include <SDL3/SDL_scancode.h>
#include <glm/gtc/matrix_transform.hpp>
#include <stb_image_write.h>
#include <set>
using nlohmann::json;
using namespace gd;

static float num(const json& j, const char* k, float fb) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<float>() : fb; }
static glm::vec4 box4(const json& a) { return {a[0].get<float>(), a[1].get<float>(), a[2].get<float>(), a[3].get<float>()}; }
static bool none(glm::vec3 v) { return v.x >= INF; }
static bool is4(const json& a) { return a.is_array() && a.size() == 4 && a[0].is_number(); }

// ---------- the record: tiles laid out once, the plane lock ----------
json Side::fill(json rec) {
  if (!rec.contains("side") || !rec["side"].is_object() || rec.value("genre", "") == "Block sandbox") return rec; // shortcut: no voxel slice yet
  rec = ClimbParts::chapter(std::move(rec));
  json& s = rec["side"];
  if (!rec["mover"].is_object()) rec["mover"] = json::object();
  rec["mover"]["lock"] = "z"; // combat keeps creatures on the player's plane by it, _move zeroes the walk across it
  rec["fp"] = false;
  float plane = s.contains("plane") ? num(s, "plane", 0) : rec.contains("start") ? rec["start"][2].get<float>() : 0.0f;
  s["plane"] = plane;
  if (!rec["items"].is_array()) rec["items"] = json::array();
  const json& t = s.value("tiles", json());
  bool laid = std::any_of(rec["items"].begin(), rec["items"].end(), [](const json& it) { return it.is_object() && it.value("from", "") == "side"; });
  if (!t.is_object() || !t.value("rows", json()).is_array() || laid) return rec;
  json key = {{"#", {{"c", "#6b5a45"}}}, {"=", {{"c", "#a07a40"}, {"thin", true}, {"h", 0.25}}}, {"H", {{"c", "#c8a050"}, {"ladder", true}, {"w", 0.6}, {"d", 0.2}, {"merge", "y"}}},
              {"^", {{"kind", "hazard"}}}, {"E", {{"kind", "exit"}}}, {"S", {{"start", true}}}};
  const json own = t.value("key", json::object()); // held: a range-for over a temporary's items() reads freed memory
  for (auto& [k, v] : own.items()) if (v.is_object()) key[k] = v;
  const json& rows = t["rows"];
  float size = num(t, "size", 1), depth = num(t, "depth", 2);
  glm::vec2 at = t.contains("at") && t["at"].is_array() ? glm::vec2(t["at"][0].get<float>(), t["at"][1].get<float>()) : glm::vec2(0);
  int n = (int)rows.size(), wide = 0;
  auto cell = [&](int r, int i) { const std::string& row = rows[r].get_ref<const std::string&>(); return i < (int)row.size() ? row[i] : ' '; };
  for (auto& r : rows) wide = std::max(wide, (int)r.get<std::string>().size());
  std::vector<std::vector<char>> used(n, std::vector<char>(wide, 0));
  for (int r = 0; r < n; r++)
    for (int i = 0; i < wide; i++) {
      char c = cell(r, i);
      std::string k(1, c);
      if (c == ' ' || used[r][i] || !key.contains(k)) continue;
      const json& e = key[k];
      float y0 = at.y + (n - 1 - r) * size, x0 = at.x + i * size;
      if (e.value("start", false)) { rec["start"] = {x0 + size * 0.5f, y0, plane}; continue; }
      json it = e;
      it["from"] = "side";
      if (e.contains("kind") || e.contains("glb")) { // a placed thing stands on the cell's floor
        it["p"] = {x0 + size * 0.5f, y0, plane};
        rec["items"].push_back(it);
        continue;
      }
      int i1 = i, r1 = r; // a run of the same block: along the row, or down the column ("merge": "y", ladders)
      if (e.value("merge", "x") == "y") while (r1 + 1 < n && cell(r1 + 1, i) == c) used[++r1][i] = 1;
      else while (i1 + 1 < wide && cell(r, i1 + 1) == c) used[r][++i1] = 1;
      float h = num(e, "h", size), w = num(e, "w", 1) * size, d = num(e, "d", depth), top = y0 + size, bottom = at.y + (n - 1 - r1) * size;
      float run = (i1 - i + 1) * size, cx = x0 + run * 0.5f;
      if (e.value("merge", "x") == "y") h = top - bottom, run = w;
      else if (w < size) run = w * (i1 - i + 1);
      it["p"] = {cx, top - h * 0.5f, plane}, it["s"] = {run, h, d};
      if (!it.contains("c")) it["c"] = "#888888";
      for (const char* x : {"h", "w", "d", "merge"}) it.erase(x);
      if (e.value("thin", false) || e.value("ladder", false)) it["ghost"] = 1; // drawn, never a wall: Side stands on them itself
      rec["items"].push_back(it);
    }
  if (!s.contains("bounds")) s["bounds"] = {at.x, at.y, at.x + wide * size, at.y + n * size + 3}; // 3 m over the top row: room for tall things (an exit arch)
  rec.erase("world"), rec.erase("goal"); // a laid-out level: no endless world; its exit is the goal (Pieces::fill)
  return rec;
}

Side::Side(const json& rec) {
  const json& s = rec["side"];
  const json& c = s.value("cam", json::object());
  plane = num(s, "plane", 0);
  climb = LadderClimb::speed(rec.value("ladder_climb", json()), num(s, "climb", climb));
  distance = num(c, "distance", distance), rise = num(c, "rise", rise), ahead = num(c, "ahead", ahead), ahead_speed = num(c, "ahead_speed", ahead_speed);
  ease = num(c, "ease", ease), slide = num(c, "slide", slide), no_back = c.value("no_back", false);
  if (c.contains("dead") && c["dead"].is_array() && c["dead"].size() == 2) dead = {c["dead"][0].get<float>(), c["dead"][1].get<float>()};
  if (c.contains("screens") && c["screens"].is_array() && c["screens"].size() == 2) screens = {c["screens"][0].get<float>(), c["screens"][1].get<float>()};
  if (is4(s.value("bounds", json()))) has_bounds = true, bounds = box4(s["bounds"]);
  for (auto& r : s.value("rooms", json::array())) if (is4(r)) rooms.push_back(box4(r));
  for (auto& it : rec.value("items", json::array())) {
    if (!it.is_object() || !it.contains("p") || !it.contains("s")) continue;
    glm::vec3 p = v3(it["p"]), z = v3(it["s"]) * 0.5f;
    glm::vec4 b(p.x - z.x, p.y - z.y, p.x + z.x, p.y + z.y);
    if (it.value("ladder", false) && LadderClimb::enabled(rec))
      ladders.push_back(b), thins.push_back({b.x, b.w, b.z, b.w}); // a ladder's top is a floor
    else if (it.value("thin", false)) thins.push_back(b);
  }
}

glm::vec2 Side::half_view() const { float hh = distance * tanf(glm::radians(FOV * 0.5f)); return {hh * aspect, hh}; }

int Side::room_of(glm::vec2 p) const {
  for (int i = 0; i < (int)rooms.size(); i++)
    if (p.x >= rooms[i].x && p.x <= rooms[i].z && p.y >= rooms[i].y && p.y <= rooms[i].w) return i;
  if (screens.x > 0 && screens.y > 0) return (int)floorf(p.x / screens.x) * 1000 + (int)floorf(p.y / screens.y);
  return -1;
}

template <class F> static void each_solid(const Game& g, glm::vec3 p, F f) { // the level's and the near chunks' boxes
  for (const Solid& s : g.level.solids) f(s);
  Chunk here = g.gen.chunk_of(p);
  for (int dz = -1; dz <= 1; dz++)
    for (int dx = -1; dx <= 1; dx++)
      if (auto it = g.gen.chunks.find({here.first + dx, here.second + dz}); it != g.gen.chunks.end())
        for (const Solid& s : it->second.solids) f(s);
}

float Side::floor_at(const Game& g, float x, float y) const {
  float f = g.has_gen ? const_cast<WorldGen&>(g.gen).surface(x, plane) : -1e9f; // surface() only reads (not marked const)
  if (f > y) f = -1e9f;
  each_solid(g, {x, y, plane}, [&](const Solid& s) {
    float top = s.centre.y + s.size.y * 0.5f;
    if (top <= y && top > f && fabsf(x - s.centre.x) <= s.size.x * 0.5f && fabsf(plane - s.centre.z) <= s.size.z * 0.5f) f = top;
  });
  for (auto& t : thins) if (t.w <= y && t.w > f && x >= t.x && x <= t.z) f = t.w;
  return f;
}

static const glm::vec4* ladder_at(const Side& s, glm::vec3 p) {
  for (auto& l : s.ladders) if (p.x >= l.x - 0.15f && p.x <= l.z + 0.15f && p.y >= l.y - 0.05f && p.y <= l.w + 0.05f) return &l;
  return nullptr;
}

// ---------- play rules (Game::_move, the fixed step) ----------
void Side::input(Game& g) {
  updown = g.want.z, g.want.z = 0; // the walk is along x only; W / S are for ladders and dropping through
  if (fabsf(g.want.x) > 0.1f) facing = sign(g.want.x);
  const glm::vec4* l = ladder_at(*this, g.player.position);
  float y = g.player.position.y;
  if (!climbing && l && ((updown < -0.5f && y < l->w - 0.05f) || (updown > 0.5f && y > l->y + 0.05f))) climbing = true, g.happened("climb", "");
  if (climbing && !l) climbing = false;
  jump_off = climbing && g.want.y > 0;
  if (jump_off) climbing = false, g.player.on_floor = true; // _move's jump takes it off the ladder
  if (climbing) g.want.x *= 0.4f;
  if (!climbing && on_thin && updown > 0.5f) drop_t = 0.25f;
}

void Side::after(Game& g, glm::vec3 was, float dt) {
  Body& b = g.player;
  b.position.z = plane, b.velocity.z = 0;
  drop_t -= dt;
  on_thin = false;
  if (climbing) {
    const glm::vec4* l = ladder_at(*this, was);
    b.position.y = was.y - updown * climb * dt, b.velocity.y = 0, b.on_floor = false;
    if (l) b.position.x = std::clamp(b.position.x, l->x - 0.1f, l->z + 0.1f);
    if (l && b.position.y >= l->w) b.position.y = l->w, climbing = false, b.on_floor = on_thin = true; // off the top, standing on it
    else if (l && b.position.y <= l->y) b.position.y = l->y, climbing = false;
  } else if (drop_t <= 0 && b.velocity.y <= 0)
    for (auto& t : thins) // landed from above (never from below or the side: jumped up through)
      if (b.position.x >= t.x - 0.1f && b.position.x <= t.z + 0.1f && was.y >= t.w - 0.02f && b.position.y <= t.w + 0.001f) {
        b.position.y = t.w, b.velocity.y = 0, b.on_floor = on_thin = true;
        break;
      }
  float lo = -1e9f, hi = 1e9f;
  if (has_bounds) lo = bounds.x + 0.3f, hi = bounds.z - 0.3f;
  if (no_back && snapped) lo = std::max(lo, cam.x - half_view().x + 0.3f); // shortcut: the wall is the drawn view's left edge (rules read the camera); a rule-side camera if a sim must not draw
  if (b.position.x < lo || b.position.x > hi) b.position.x = std::clamp(b.position.x, lo, hi), b.velocity.x = 0;
  if (int r = room_of({b.position.x, b.position.y + 0.5f}); g.state == "play" && r != room && (r != -1 || room == -1)) { // the first room in play counts too
    room = r;
    if (r != -1) g.happened("room", std::to_string(r));
  }
}

// ---------- the camera (drawn frames) ----------
void Side::follow(const Game& g, float dt) {
  glm::vec2 p(g.player.position.x, g.player.position.y + 1.0f);
  lead = move_toward(lead, facing * ahead, ahead_speed * dt);
  glm::vec2 t(p.x + lead, p.y);
  if (!snapped || glm::distance(t, focus) > 20.0f) focus = t; // a respawn or a teleport: no flight across the level
  if (t.x > focus.x + dead.x) focus.x = t.x - dead.x;
  if (t.x < focus.x - dead.x) focus.x = t.x + dead.x;
  if (t.y > focus.y + dead.y) focus.y = t.y - dead.y;
  if (t.y < focus.y - dead.y) focus.y = t.y + dead.y;
  if (g.player.on_floor) focus.y += (t.y - focus.y) * std::min(1.0f, ease * dt); // settles on the floor it stands on
  glm::vec2 hv = half_view(), want = focus;
  int r = room_of(p - glm::vec2(0, 0.5f));
  glm::vec4 lim = r >= 0 && r < (int)rooms.size() ? rooms[r] : bounds;
  if (screens.x > 0 && r != -1 && rooms.empty()) // screen by screen: the screen the player is in
    want = {(floorf(p.x / screens.x) + 0.5f) * screens.x, (floorf((p.y - 0.5f) / screens.y) + 0.5f) * screens.y};
  else if (has_bounds || (r >= 0 && r < (int)rooms.size()))
    for (int a = 0; a < 2; a++) {
      float l = lim[a] + hv[a], h = lim[a + 2] - hv[a];
      want[a] = l > h ? (lim[a] + lim[a + 2]) * 0.5f : std::clamp(want[a], l, h);
    }
  if (!snapped) cam = want, cam_room = r, snapped = true;
  if (r != cam_room && r != -1) sliding = true, cam_room = r;
  if (sliding) {
    glm::vec2 d = want - cam;
    float len = glm::length(d), step = slide * dt;
    if (len <= step) cam = want, sliding = false;
    else cam += d / len * step;
  } else cam = want;
  if (no_back) cam.x = std::max(cam.x, back), back = cam.x; // never scrolls back
  if (g.scroll && g.scroll->window) cam.x = Scroll::view(g).x; // a scrolled stage's window: the view rides the stage (scroll.h)
}

glm::mat4 Side::camera(const Game& g, float a) {
  aspect = a;
  if (!snapped) follow(g, 0); // the first picture, before any drawn frame
  glm::vec3 at(cam.x, cam.y, plane);
  return glm::inverse(glm::lookAt(at + glm::vec3(0, rise, distance), at, {0, 1, 0}));
}

// ---------- the auto-player ----------
// Runs at the goal along the plane; jumps a wall, a gap or spikes just ahead; a goal well above or below sends it to
// the nearest ladder that reaches that way and climbs; standing on a thin floor over the goal it drops through.
glm::vec3 Side::bot(Game& g, float dt) {
  glm::vec3 p = g.player.position, goal = g.goal(), w(0);
  bool roam = none(goal) || (!g.rec.contains("goal") && fabsf(goal.x - p.x) < 3); // an endless world's places: on along x
  float dy = roam ? 0 : goal.y - p.y, tx = roam ? p.x + facing * 10 : goal.x;
  const char* way = "run";
  if (climbing) w.z = dy > 0 ? -1.0f : 1.0f, way = dy > 0 ? "climb the ladder up" : "climb the ladder down";
  else if (fabsf(dy) > 1.5f) {
    const glm::vec4* best = nullptr;
    for (auto& l : ladders)
      if (p.y >= l.y - 0.1f && p.y <= l.w + 0.1f && (dy > 0 ? l.w > p.y + 1 : l.y < p.y - 1) && (!best || fabsf((l.x + l.z) * 0.5f - p.x) < fabsf((best->x + best->z) * 0.5f - p.x))) best = &l;
    if (best && fabsf((best->x + best->z) * 0.5f - p.x) < 0.2f) w.z = dy > 0 ? -1.0f : 1.0f, way = "climb the ladder";
    else if (best) tx = (best->x + best->z) * 0.5f, way = "go to the ladder";
    else if (dy < 0 && on_thin) w.z = 1, way = "drop through the thin floor";
  }
  float dx = tx - p.x, dir = fabsf(dx) > 0.15f && w.z == 0 ? sign(dx) : 0;
  w.x = w.z != 0 ? 0 : dir;
  std::string jump;
  if (g.player.on_floor && dir != 0) {
    each_solid(g, p, [&](const Solid& s) { // a wall just ahead
      float top = s.centre.y + s.size.y * 0.5f, bottom = s.centre.y - s.size.y * 0.5f;
      if (fabsf(p.x + dir * 0.5f - s.centre.x) < s.size.x * 0.5f + 0.3f && fabsf(plane - s.centre.z) < s.size.z * 0.5f + 0.3f && top > p.y + 0.1f && bottom < p.y + 1.5f && dir * (s.centre.x - p.x) > 0) jump = "jump the wall";
    });
    if (floor_at(g, p.x + dir * 0.3f, p.y + 0.3f) < p.y - 1.2f) jump = "jump the gap"; // the floor ends just ahead
    if (g.pieces)
      for (auto& pc : g.pieces->list)
        if (pc.is == "hazard" && dir * (pc.p.x - p.x) > 0.2f && dir * (pc.p.x - p.x) < 0.5f + pc.size.x * 0.5f + 0.3f && fabsf(pc.p.y - p.y) < 1.0f) jump = "jump the " + pc.name;
  }
  if (fabsf(p.x - stuck_x) > 0.3f || climbing || w.z != 0) stuck_t = 0, stuck_x = p.x;
  else if ((stuck_t += dt) > 1.5f && g.player.on_floor) {
    jump = "stuck: jump";
    if (stuck_t > 3.0f && roam) facing = -facing, stuck_t = 0; // too high to jump: an endless world turns round
  }
  if (!jump.empty()) w.y = 1, jumped = jump, jumped_t = 0.6f; // the plan line keeps saying it through the jump
  else if ((jumped_t -= dt) <= 0) jumped.clear();
  int to = (int)fabsf(dx);
  doing = std::string(way) + (dir > 0 ? " right" : dir < 0 ? " left" : "") + (std::string(way) == "run" || std::string(way) == "go to the ladder" ? ", " + std::to_string(to) + " m" : "") + (jumped.empty() ? "" : "; " + jumped);
  return w;
}

// ---------- --sim checks ----------
void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
void sim_achievements(Game& g, json& earned, const double& t);
json record(const std::string& prompt);
glm::mat4 camera(const Game& g); // main.cpp

// The demo level: a floor with two 2 m gaps and spikes, a thin platform, a ladder up to a ledge with the exit; two rooms.
static const json ROWS = {"                                     E      ",
                          "                    ===          H######   ",
                          "                                 H         ",
                          "                                 H         ",
                          " S    ^                  ^       H         ",
                          "############  #######  ################    "};
static json demo(const json& tmpl, const json& side) {
  json s = {{"tiles", {{"rows", ROWS}, {"at", {0, -1}}}}, {"rooms", {{0, -1, 26, 8}, {26, -1, 44, 8}}}};
  for (auto& [k, v] : side.items()) s[k] = v;
  return {{"title", "SIDE CHECK"}, {"prompt", "side view check"}, {"genre", "Walking sim"}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]}, {"start", {0, 0.1, 0}}, {"side", s}, {"sky", "#6a8cc8"}};
}
static void play(Game& g, GodotRng& rng, const json& rec, bool ai) {
  quiet(g, rng);
  g.ready();
  g.ai = ai;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, 1.0f / 60);
  if (!ai) g.menu_choose(0);
}
static glm::vec3 cam_at(const Game& g) { return glm::vec3(camera(g)[3]); }

void side_checks(const json& tmpl) {
  GodotRng rng(31);
  uint8_t keys[512] = {};
  {
    Game g;
    play(g, rng, tmpl, false);
    json once = Side::fill(demo(tmpl, json::object()));
    check(!g.side && Side::fill(tmpl) == tmpl && Side::fill(once) == once, "side: a record without \"side\" has no side view and is not changed; laying tiles out twice is laying them out once");
    g.free_all();
  }
  { // the tiles: merged runs, thin and ladder ghosts, the start, the exit as goal, bounds from the extent, no endless world
    json r = Side::fill(demo(tmpl, json::object()));
    int ground = 0, thin = 0, ladder = 0, hazard = 0;
    for (auto& it : r["items"]) ground += it.value("c", json("")) == "#6b5a45", thin += it.value("thin", false) && it.value("ghost", 0), ladder += it.value("ladder", false) && it.value("ghost", 0),
                                hazard += it.value("kind", "") == "hazard";
    json p = Pieces::fill(r);
    check(ground == 4 && thin == 1 && ladder == 1 && hazard == 2 && r["start"] == json({1.5, 0, 0}) && p["goal"] == json({37.5, 4, 0}) && r["side"]["bounds"] == json({0, -1, 44, 8}) &&
              !r.contains("world") && r["mover"]["lock"] == "z" && glm::distance(v3(r["items"][2]["s"]), glm::vec3(0.6f, 4, 0.2f)) < 1e-5f,
          fmt("side tiles: 6 rows laid out as %d ground runs, %d thin platform, %d ladder (4 m, one box), %d spikes; start (1.5, 0), the exit the goal, bounds the extent, mover lock z%s", ground, thin, ladder, hazard,
              ("; start " + r["start"].dump() + " goal " + p.value("goal", json()).dump() + " bounds " + r["side"]["bounds"].dump() + " ladder " + r["items"][2].value("s", json()).dump()).c_str()));
  }
  {
    json r = Side::fill(demo(tmpl, json::object()));
    r["ladder_climb"] = {{"speed", 1.7}};
    const Side configured(r);
    r["ladder_climb"] = false;
    const Side disabled(r);
    check(!configured.ladders.empty() && std::abs(configured.climb - 1.7f) < 0.001f && disabled.ladders.empty(),
          "side ladder: the shared setting changes speed or removes latch areas");
  }
  { // movement and collision on the plane; facing; thin floors from below and S to drop; the ladder
    Game g;
    play(g, rng, demo(tmpl, json::object()), false);
    g.keys = keys;
    check(g.side && !g.fp && g.state == "play", "side: the demo record plays in the side view (third person)");
    keys[SDL_SCANCODE_D] = keys[SDL_SCANCODE_W] = 1;
    for (int f = 0; f < 60; f++) step(g, 1.0f / 60);
    keys[SDL_SCANCODE_D] = keys[SDL_SCANCODE_W] = 0;
    glm::vec3 a = g.player.position;
    check(a.x > 4.0f && a.z == 0 && fabsf(g.body_yaw - PI / 2) < 0.05f && g.player.on_floor, fmt("side: D with W held runs right %.1f m along x, never off the plane (z %.3f); the body faces right", a.x - 1.5f, a.z));
    g.player.position = {20.5f, 0, 0}; // under the thin platform (x 20-23, top 4 m), over the floor (x 14-21)
    for (int f = 0; f < 10; f++) step(g, 1.0f / 60);
    g.player.velocity.y = 14.5f; // a jump that clears it (the jump's feel is platformer_movement's)
    float top = 0;
    for (int f = 0; f < 90; f++) step(g, 1.0f / 60), top = std::max(top, g.player.position.y);
    bool landed = fabsf(g.player.position.y - 4) < 0.01f && g.player.on_floor && g.side->on_thin;
    keys[SDL_SCANCODE_S] = 1;
    for (int f = 0; f < 60; f++) step(g, 1.0f / 60);
    keys[SDL_SCANCODE_S] = 0;
    check(landed && top > 4 && g.player.position.y < 0.01f && g.player.on_floor, fmt("side: a jump goes up through the thin platform (to %.1f m) and lands on it (4 m: %d); S drops through to the floor (y %.2f)", top, (int)landed, g.player.position.y));
    int climbs = 0;
    g.happened = [&](const std::string& e, const std::string&) { climbs += e == "climb"; };
    g.player.position = {33.5f, 0, 0};
    keys[SDL_SCANCODE_W] = 1;
    float mid = 0;
    for (int f = 0; f < 120; f++) { step(g, 1.0f / 60); if (f == 30) mid = g.player.position.y; }
    keys[SDL_SCANCODE_W] = 0;
    for (int f = 0; f < 30; f++) step(g, 1.0f / 60);
    check(mid > 1 && mid < 3 && fabsf(g.player.position.y - 4) < 0.01f && g.player.on_floor && !g.side->climbing && climbs == 1,
          fmt("side: W on the ladder climbs at 3 m/s (%.1f m after 0.5 s) and stands on its top (%.2f m); told \"climb\" once", mid, g.player.position.y));
    keys[SDL_SCANCODE_D] = 1;
    for (int f = 0; f < 50; f++) step(g, 1.0f / 60);
    keys[SDL_SCANCODE_D] = 0;
    check(g.player.position.x > 35 && fabsf(g.player.position.y - 4) < 0.01f, "side: from the ladder's top it walks onto the ledge");
    g.free_all();
  }
  { // the camera: dead zone, look-ahead, the level's bounds, a room change slides
    Game g;
    play(g, rng, demo(tmpl, json::object()), false);
    g.keys = keys;
    for (int f = 0; f < 120; f++) step(g, 1.0f / 60);
    glm::vec3 c0 = cam_at(g);
    glm::vec2 hv = g.side->half_view();
    bool bounded = c0.x - hv.x >= -0.001f && fabsf(c0.z - 11) < 0.01f && fabsf(c0.y - (g.side->cam.y + 1)) < 0.01f; // the left edge of the view at the level's start
    g.player.position.x = 8, step(g, 1.0f / 60);
    for (int f = 0; f < 120; f++) step(g, 1.0f / 60);
    float before = cam_at(g).x;
    g.player.position.x -= 0.6f; // back inside the dead zone: the camera stays
    step(g, 1.0f / 60);
    bool still = fabsf(cam_at(g).x - before) < 0.001f;
    keys[SDL_SCANCODE_D] = 1;
    for (int f = 0; f < 60; f++) step(g, 1.0f / 60);
    keys[SDL_SCANCODE_D] = 0;
    float lead = cam_at(g).x - g.player.position.x;
    check(bounded && still && lead > 0.5f, fmt("side camera: 11 m to the side; at the start the view stops at the level's left edge; 0.6 m inside the dead zone it stays; running right it looks ahead (%.1f m in front)", lead));
    g.player.position = {24, 0, 0};
    for (int f = 0; f < 120; f++) step(g, 1.0f / 60);
    float x0 = cam_at(g).x;
    g.player.position = {27, 0, 0}; // into the second room
    step(g, 1.0f / 60);
    float x1 = cam_at(g).x;
    for (int f = 0; f < 120; f++) step(g, 1.0f / 60);
    float x2 = cam_at(g).x;
    bool in_room2 = x2 - hv.x >= 26 - 0.01f;
    check(x0 + hv.x <= 26.01f && x1 > x0 && x1 < x2 - 1 && in_room2 && !g.side->sliding,
          fmt("side camera: crossing from room 1 to room 2 the view slides (%.1f -> %.1f -> %.1f) and then keeps inside room 2", x0, x1, x2));
    g.free_all();
  }
  { // no going back: the view's left edge is a wall; screens flip one at a time
    Game g;
    json r = demo(tmpl, {{"cam", {{"no_back", true}}}});
    r["side"].erase("rooms");
    play(g, rng, r, false);
    g.keys = keys;
    g.player.position = {36, 0, 0}; // on the long floor (x 23 to 39)
    for (int f = 0; f < 60; f++) step(g, 1.0f / 60);
    float c = cam_at(g).x;
    keys[SDL_SCANCODE_A] = 1;
    for (int f = 0; f < 240; f++) step(g, 1.0f / 60);
    keys[SDL_SCANCODE_A] = 0;
    float edge = cam_at(g).x - g.side->half_view().x;
    check(cam_at(g).x >= c - 0.001f && g.player.position.x > edge && g.player.position.x < edge + 0.5f, fmt("side camera no_back: walking left 4 s the camera never goes back (%.1f, was %.1f) and the player stops at the view's edge (x %.1f)", cam_at(g).x, c, g.player.position.x));
    g.free_all();
    r = demo(tmpl, {{"cam", {{"screens", {12, 8}}}}});
    r["side"].erase("rooms"), r["side"].erase("bounds");
    play(g, rng, r, false);
    g.player.position = {5, 0, 0};
    for (int f = 0; f < 60; f++) step(g, 1.0f / 60);
    float s1 = cam_at(g).x;
    g.player.position = {17, 0, 0};
    for (int f = 0; f < 120; f++) step(g, 1.0f / 60);
    check(fabsf(s1 - 6) < 0.01f && fabsf(cam_at(g).x - 18) < 0.01f, fmt("side camera screens: 12 m screens, the view on the first screen's middle (%.1f), then on the second's (%.1f)", s1, cam_at(g).x));
    g.free_all();
  }
  { // creatures on the plane (combat): one placed off it walks on it
    Game g;
    json r = demo(tmpl, json::object());
    r["combat"] = {{"health", 999}, {"place", json::array({{{"kind", "zombie"}, {"at", {8, 0.1, 3}}}})}};
    play(g, rng, r, false);
    for (int f = 0; f < 60; f++) step(g, 1.0f / 60);
    check(g.arena && !g.arena->mobs.live.empty() && fabsf(g.arena->mobs.live[0]->p.z) < 0.001f, "side: a creature placed 3 m off the plane is on it (combat's mover lock z)");
    g.free_all();
  }
  { // the auto-player: runs, jumps both gaps and both spikes, goes to the ladder, climbs, reaches the exit; earns both achievements
    Game g;
    json r = demo(tmpl, json::object());
    r["achievements"] = {{{"id", "rooms"}, {"name", "Two Rooms"}, {"at", "/ev/room"}, {"distinct", true}, {"n", 2}, {"plan", "go on into the next room"}},
                         {{"id", "climber"}, {"name", "Climber"}, {"at", "/ev/climb"}, {"n", 1}, {"plan", "climb a ladder"}}};
    play(g, rng, r, true);
    json earned = json::array();
    double now = 0;
    sim_achievements(g, earned, now);
    Watch w;
    std::set<std::string> said;
    int falls = 0;
    for (int f = 0; f < 60 * 40 && g.wins < 1; f++) {
      step(g, 1.0f / 60), now = f / 60.0;
      w.frame(g, 1.0 / 60, false, false);
      if (g.player.position.y < -1.5f) falls++;
      for (const char* k : {"jump the gap", "jump the spikes", "go to the ladder", "climb the ladder"}) if (w.line.find(k) != std::string::npos) said.insert(k);
    }
    check(g.wins == 1 && earned.size() == 2 && said.size() == 4 && falls == 0 && g.player.position.z == 0,
          fmt("side: the auto-player jumps the gaps and spikes, climbs the ladder and reaches the exit in %.0f s, never falling; earns %zu of 2 (Two Rooms /ev/room, Climber /ev/climb); its plan line says %zu of 4 moves", now, earned.size(), said.size()));
    g.free_all();
  }
  { // the endless world from the side: hills along x, 30 s of the auto-player
    Game g;
    json r = tmpl;
    r["side"] = json::object();
    play(g, rng, Side::fill(r), true);
    float x0 = g.player.position.x;
    bool plane = true;
    for (int f = 0; f < 60 * 30; f++) step(g, 1.0f / 60), plane &= g.player.position.z == 0;
    check(g.side && g.has_gen && plane && fabsf(g.player.position.x - x0) > 20, fmt("side: the endless world seen from the side: the auto-player walks %.0f m along x over the hills, always on the plane", fabsf(g.player.position.x - x0)));
    g.free_all();
  }
}

void tv_frame(Game& g, const Target& target, std::vector<uint8_t>& px); // sim_box.cpp

// --sim side_pic <dir>: side.png (the demo level, the auto-player running), ladder.png (on the ladder by the ledge).
int side_pic(const json& tmpl, const std::string& dir) {
  GodotRng rng(5);
  Target t = target_create(276, 191);
  std::vector<uint8_t> px(276 * 191 * 4);
  auto shoot = [&](Game& g, const std::string& name) {
    tv_frame(g, t, px);
    for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
    stbi_flip_vertically_on_write(1);
    stbi_write_png((dir + "/" + name).c_str(), 276, 191, 4, px.data(), 276 * 4);
    printf("%s/%s: player %.1f %.1f, %s\n", dir.c_str(), name.c_str(), g.player.position.x, g.player.position.y, g.side->doing.c_str());
  };
  Game g;
  play(g, rng, demo(tmpl, json::object()), true);
  for (int f = 0; f < 60 * 3; f++) step(g, 1.0f / 60);
  shoot(g, "side.png");
  for (int f = 0; f < 60 * 40 && !g.side->climbing; f++) step(g, 1.0f / 60);
  for (int f = 0; f < 40; f++) step(g, 1.0f / 60);
  shoot(g, "ladder.png");
  g.free_all();
  return 0;
}
