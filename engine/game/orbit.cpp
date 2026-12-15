// third_person_camera_and_aim (orbit.h): the orbit camera, its push-in, aim mode, lock-on and aim_at.
#include "orbit.h"
#include "combat.h"
#include "vehicle.h"
#include "gdmath.h"
#include "gl.h"
#include "log.h"
#include <SDL3/SDL_scancode.h>
#include <glm/gtc/matrix_transform.hpp>
#include <stb_image_write.h>
using nlohmann::json;
using namespace gd;

static const glm::vec3 UP{0, 1, 0};
static float num(const json& j, const char* k, float fb) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<float>() : fb; }
static float kh(const Mob& c) { return c.k()["h"].get<float>(); } // set for every kind (Mobs::_size)
static std::string called(const Mob& c) { return json_get(c.k(), "called", c.name).get<std::string>(); }
static glm::vec3 chest(const Mob& c) { return c.p + UP * (kh(c) * 0.6f); }
static float flat(glm::vec3 v) { return glm::length(glm::vec2(v.x, v.z)); }

Orbit::Orbit(const json& s) {
  distance = num(s, "distance", distance), height = num(s, "height", height), side = num(s, "side", side), fov = num(s, "fov", fov);
  pad = num(s, "pad", pad), ease = num(s, "ease", ease);
  if (s.contains("pitch") && s["pitch"].is_array() && s["pitch"].size() == 2) pitch_lo = s["pitch"][0].get<float>(), pitch_hi = s["pitch"][1].get<float>();
  json a = s.value("aim", json::object()), l = s.value("lock", json::object());
  aim_distance = num(a, "distance", aim_distance), aim_height = num(a, "height", aim_height), aim_side = num(a, "side", aim_side), aim_fov = num(a, "fov", aim_fov);
  aim_blend = std::max(0.01f, num(a, "blend", aim_blend));
  lock_range = num(l, "range", lock_range), lock_cone = num(l, "cone", lock_cone), switch_cone = num(l, "switch_cone", switch_cone);
  leash = num(l, "leash", leash), settle = num(l, "settle", settle), lock_turn = num(l, "turn", lock_turn);
  reach = distance;
}

bool Orbit::configure_views(const json& spec) {
  views = CameraView::read(spec, "foot", "first", "orbit", {false, distance, height, side, fov});
  if (views.empty()) return false;
  select_view(0);
  return true;
}

void Orbit::select_view(size_t index) {
  view_index = index % views.size();
  const auto& view = views[view_index];
  distance = view.distance, height = view.height, side = view.side, fov = view.fov;
  if (!aims_through_camera()) {
    aiming = want_aim = false;
    blend = 0;
    lock.reset();
    lock_t = 0;
  }
}

glm::vec3 Orbit::head(const Game& g) const { return g.player.position + UP * ((height + (aim_height - height) * blend) * g.stand); }
glm::vec3 Orbit::forward(const Game& g) const { return {-sinf(g.yaw) * cosf(g.pitch), sinf(g.pitch), -cosf(g.yaw) * cosf(g.pitch)}; }
glm::vec3 Orbit::wanted(const Game& g) const {
  float s = side + (aim_side - side) * blend, d = distance + (aim_distance - distance) * blend;
  return head(g) + glm::vec3(cosf(g.yaw), 0, -sinf(g.yaw)) * s - forward(g) * d;
}

// The first thing on the segment from `from` to `to`: blocks, level and chunk boxes (one the segment starts inside does
// not count), the endless world's ground. Returns its distance (the segment's length when clear) and what it was.
static float first_hit(const Game& g, glm::vec3 from, glm::vec3 to, std::string* what = nullptr) {
  glm::vec3 d = to - from;
  float len = glm::length(d), best = len;
  if (len < 1e-4f) return 0;
  d /= len;
  auto mark = [&](float t, const char* w) {
    if (t >= best) return;
    best = t;
    if (what) *what = w;
  };
  if (g.box)
    if (Voxel::Hit h = g.box->vox.ray(from, d, len); h.id >= 0) mark(h.t, "block");
  auto boxes = [&](const World& w) {
    for (const Solid& s : w.solids) {
      if (glm::distance(glm::vec2(s.centre.x, s.centre.z), glm::vec2(from.x, from.z)) > len + s.size.x + s.size.z) continue;
      glm::vec3 o = rotated_y(from - s.centre, -s.yaw), dir = rotated_y(d, -s.yaw), half = s.size * 0.5f, hit;
      if (glm::all(glm::lessThan(glm::abs(o), half))) continue;
      if (ray_box(-half, s.size, o, dir, hit)) mark(glm::distance(o, hit), "solid");
    }
  };
  boxes(g.level);
  if (g.has_gen) {
    Chunk here = g.gen.chunk_of(from);
    for (int dz = -1; dz <= 1; dz++)
      for (int dx = -1; dx <= 1; dx++)
        if (auto it = g.gen.chunks.find({here.first + dx, here.second + dz}); it != g.gen.chunks.end()) boxes(it->second);
    WorldGen& gen = const_cast<WorldGen&>(g.gen); // surface() caches; it changes nothing the rules see
    for (float t = 0.25f; t < best; t += 0.25f)
      if (glm::vec3 p = from + d * t; p.y < gen.surface(p.x, p.z) + 0.1f) { mark(t - 0.25f, "ground"); break; }
  }
  return best;
}

float Orbit::clear(const Game& g, glm::vec3 from, glm::vec3 to) const { return first_hit(g, from, to); }

// How far behind the head the camera may be: all the way, or `pad` short of the first thing in the way.
static float room(const Orbit& o, const Game& g, glm::vec3 h, glm::vec3 w) {
  float full = glm::distance(h, w), free = o.clear(g, h, w);
  return free >= full - 1e-4f ? full : std::max(0.2f, free - o.pad);
}

glm::mat4 Orbit::camera(const Game& g) const {
  glm::vec3 h = head(g), w = wanted(g);
  float d = std::min(reach, room(*this, g, h, w));
  glm::mat4 c = glm::translate(glm::mat4(1), h + normalized(w - h) * d);
  const float yaw = g.yaw + (front_facing() ? (float)PI : 0.0f);
  const float pitch = front_facing() ? -g.pitch : g.pitch;
  return last = glm::rotate(glm::rotate(c, yaw, UP), pitch, {1, 0, 0});
}

std::vector<MobP>* Orbit::mobs(const Game& g) const { return g.box ? &g.box->mobs.live : g.arena ? &g.arena->mobs.live : nullptr; }

// The lock's choice: alive, not a pet, in range, inside the cone round where the camera faces, seen from the head.
// Locked already: the wider cone, the current one left out, the more straight ahead the closer it counts (down to 0.6).
static MobP best(const Orbit& o, const Game& g, const MobP& skip) {
  std::vector<MobP>* live = o.mobs(g);
  if (!live) return nullptr;
  glm::vec2 f(-sinf(g.yaw), -cosf(g.yaw));
  glm::vec3 eye = o.head(g);
  float cone = glm::radians(skip ? o.switch_cone : o.lock_cone), score = INF;
  MobP pick;
  for (auto& c : *live) {
    if (c == skip || c->mode == "dead" || c->tame) continue;
    glm::vec3 to = c->p - g.player.position;
    float d = flat(to);
    if (d > o.lock_range || d < 0.01f) continue;
    float ang = acosf(std::clamp(glm::dot(f, glm::vec2(to.x, to.z) / d), -1.0f, 1.0f));
    if (ang > cone) continue;
    glm::vec3 at = chest(*c);
    if (first_hit(g, eye, at) < glm::distance(eye, at) - 0.3f) continue; // behind a wall
    float s = d * d * (skip ? 0.6f + 0.4f * ang / cone : 1.0f);
    if (s < score) score = s, pick = c;
  }
  return pick;
}

bool Orbit::press(Game& g) {
  MobP next = best(*this, g, lock);
  if (!next) return release(g), false;
  if (next != lock) lock = next, lock_t = 0, g.happened("lock_on", called(*next));
  return true;
}

void Orbit::release(Game&) { lock = nullptr, lock_t = 0; }

void Orbit::tick(Game& g, float delta) {
  if (!views.empty()) {
    const bool down = g.held("camera_view");
    const bool mounted = g.rides && g.rides->riding >= 0;
    const bool cycle = down && !view_held && !g.ai && !mounted && !g.pause_on && !g.typing && g.front < 0;
    view_held = down;
    if (cycle) {
      select_view(view_index + 1);
      g.happened("camera_view", first_person() ? "first" : front_facing() ? "front" : "orbit");
    }
    if (first_person()) {
      want_aim = false;
      return;
    }
  }
  g.pitch = std::clamp(g.pitch, glm::radians(pitch_lo), glm::radians(pitch_hi));
  std::vector<MobP>* live = mobs(g);
  if (lock) { // dead, gone, or (once settled) past the leash: let go
    lock_t += delta;
    bool gone = lock->mode == "dead" || !live || std::find(live->begin(), live->end(), lock) == live->end();
    if (gone || (lock_t > settle && flat(lock->p - g.player.position) > lock_range * leash)) release(g);
  }
  const bool can_aim = aims_through_camera();
  bool human = can_aim && !g.ai && !g.typing;
  bool pressed = human && (g.held("lock") || (buttons & 2));
  if (pressed && !_press_was) press(g);
  _press_was = pressed;
  if (g.ai && can_aim) { // the auto-player locks on what it fights and lets go after
    bool fight = g.box ? g.box->bot.task == "fight" : g.arena && g.arena->doing.rfind("fight", 0) == 0;
    if (fight && !lock) press(g);
    else if (!fight && lock) release(g);
  }
  if (lock) { // the camera (and so the controls) turn to it
    glm::vec3 to = chest(*lock) - head(g);
    float yaw = atan2f(-to.x, -to.z), pitch = std::clamp(atan2f(to.y, flat(to)) - 0.12f, glm::radians(pitch_lo), glm::radians(pitch_hi));
    g.yaw = wrapf(g.yaw + std::clamp(angle_difference(g.yaw, yaw) * 8.0f * delta, -lock_turn * delta, lock_turn * delta), -PI, PI);
    g.pitch += (pitch - g.pitch) * std::min(1.0f, 4.0f * delta);
  }
  bool was = aiming;
  aiming = can_aim && (want_aim || (human && !g.box && (buttons & 4)) ||
                      (g.box && g.box->bow.draw > 0) || (g.ai && !g.box && lock && flat(lock->p - g.player.position) > 4.0f));
  want_aim = false;
  blend = move_toward(blend, aiming ? 1.0f : 0.0f, delta / aim_blend);
  if (aiming && !was)
    if (AimHit a = aim_at(g); a.mob) g.happened("aim", called(*a.mob));
  glm::vec3 h = head(g), w = wanted(g);
  float want = room(*this, g, h, w);
  reach = want < reach ? want : std::min(want, reach + ease * delta); // in at once, back out gently
}

void Orbit::pose(Game& g, float delta) {
  if (lock || blend > 0.5f) g.body_yaw = wrapf(g.yaw + PI, -PI, PI); // faces where it aims
  else if (g.box)
    if (glm::vec3 v = g.box->vel; flat(v) > 0.5f) g.body_yaw = lerp_angle(g.body_yaw, atan2f(v.x, v.z), std::min(1.0f, 10.0f * delta));
  if (g.box) { // the sandbox moves its own body: its clip from that
    float s = flat(g.box->vel);
    g.body.play(g.state == "play" && !g.box->on_floor ? "jump" : s > 5.5f ? "run" : s > 0.4f ? "walk" : "idle");
  }
  g.body.at = glm::rotate(glm::translate(glm::mat4(1), g.player.position), g.body_yaw, UP);
}

std::string Orbit::note(const Game& g) const {
  std::string n;
  if (lock) n = "locked on the " + called(*lock) + " " + std::to_string((int)flat(lock->p - g.player.position)) + " m away";
  if (blend > 0.5f) {
    AimHit a = aim_at(g);
    n += (n.empty() ? "" : ", ") + std::string("aiming over the shoulder") + (a.mob ? " at the " + called(*a.mob) : "");
  }
  return n.empty() ? "" : " Camera: " + n + ".";
}

bool Orbit::screen(const Game&, glm::vec3 p, int w, int h, glm::vec2& out) const {
  glm::vec4 c = glm::perspective(glm::radians(fov_now()), (float)w / h, 0.2f, 120.0f) * glm::inverse(last) * glm::vec4(p, 1);
  if (c.w <= 0.01f) return false;
  out = {(c.x / c.w + 1) * 0.5f * w, (1 - c.y / c.w) * 0.5f * h};
  return out.x >= 0 && out.y >= 0 && out.x < w && out.y < h;
}

AimHit aim_at(const Game& g, float reach) {
  AimHit a;
  float t0 = 0;
  if (g.orbit && g.orbit->aims_through_camera()) {
    glm::mat4 c = g.orbit->camera(g);
    a.from = glm::vec3(c[3]), a.dir = g.orbit->forward(g);
    t0 = std::max(0.0f, glm::dot(g.orbit->head(g) - a.from, a.dir)); // level with the head: nothing behind the player
  } else {
    a.from = g.player.position + UP * (Game::EYE * g.stand);
    a.dir = {-sinf(g.yaw) * cosf(g.pitch), sinf(g.pitch), -cosf(g.yaw) * cosf(g.pitch)};
  }
  glm::vec3 start = a.from + a.dir * t0;
  float lim = std::max(0.0f, reach - t0);
  std::string what = "none";
  float t = first_hit(g, start, start + a.dir * lim, &what);
  if (what == "block") { // the cell and face as the sandbox's own ray gives them
    Voxel::Hit h = g.box->vox.ray(start, a.dir, lim);
    a.cell = h.cell, a.normal = h.normal;
  }
  const Mobs* m = g.box ? &g.box->mobs : g.arena ? &g.arena->mobs : nullptr;
  if (m)
    if (Mobs::Foe f = m->pick(start, a.dir, std::min(lim, t)); f.c) what = "creature", t = f.t, a.mob = f.c;
  a.what = what, a.t = t0 + t, a.point = start + a.dir * t;
  return a;
}

// ---------- --sim checks ----------
void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
void sim_achievements(Game& g, json& earned, const double& t);
json record(const std::string& prompt);
glm::mat4 camera(const Game& g); // main.cpp

static json put(const char* kind, json at) { return {{"kind", kind}, {"at", at}}; }
// The demo record: a fixed level (a 40 m floor, a wall behind the start) with the orbit camera on; `extra` merged over it.
static json demo(const json& tmpl, const json& extra) {
  json r = {{"title", "ORBIT CHECK"}, {"prompt", "orbit camera check"}, {"genre", "Walking sim"}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]}, {"start", {0, 0.1, 0}}, {"goal", {0, 0, -30}},
            {"fp", false}, {"orbit", json::object()},
            {"items", {{{"p", {0, -0.25, 0}}, {"s", {40, 0.5, 40}}, {"c", "#556655"}}, {{"p", {0, 1.5, 2.5}}, {"s", {6, 3, 0.5}}, {"c", "#888888"}}}}};
  for (auto& [k, v] : extra.items()) r[k] = v;
  return r;
}
static void play(Game& g, GodotRng& rng, const json& rec, bool ai) {
  quiet(g, rng);
  g.ready();
  g.ai = ai;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, 1.0f / 60);
  if (!ai) g.menu_choose(0);
}
static float cam_dist(const Game& g) { return glm::distance(glm::vec3(camera(g)[3]), g.orbit->head(g)); }

void orbit_checks(const json& tmpl) {
  GodotRng rng(21);
  {
    Game g;
    play(g, rng, tmpl, false);
    check(!g.orbit && g.fp == tmpl.value("fp", true), "orbit: a record without \"orbit\" has no orbit camera (old records unchanged)");
    g.free_all();
  }
  { // the orbit: behind the head at its distance; the wall behind pushes it in; turned away it eases back out
    Game g;
    play(g, rng, demo(tmpl, json::object()), false);
    uint8_t keys[512] = {};
    g.keys = keys;
    g.yaw = PI, g.pitch = 0; // looking south (+z): the camera to the north, open floor
    for (int f = 0; f < 60; f++) step(g, 1.0f / 60);
    glm::vec3 c(camera(g)[3]);
    bool open = g.fp && fabsf(cam_dist(g) - 4.0f) < 0.02f && c.z < -3.9f && glm::length(glm::vec3(camera(g)[2]) - glm::vec3(0, 0, -1)) < 0.01f; // the camera's back faces north
    g.yaw = 0; // looking north: the wall (z 2.25 to 2.75) is behind
    step(g, 1.0f / 60);
    c = glm::vec3(camera(g)[3]);
    float in = cam_dist(g);
    bool pushed = c.z < 2.25f && c.z > 1.6f && g.orbit->clear(g, g.orbit->head(g), c) >= in - 0.001f;
    g.yaw = PI, step(g, 1.0f / 60);
    float back1 = cam_dist(g);
    for (int f = 0; f < 60; f++) step(g, 1.0f / 60);
    check(open && pushed && back1 < in + 0.15f && fabsf(cam_dist(g) - 4.0f) < 0.02f,
          fmt("orbit: 4.0 m behind the head on open floor; turned so the wall is behind, pushed in to %.2f m (z %.2f, nothing between); turned away it eases out (%.2f m a step later, %.2f m after 1 s)", in, c.z, back1, cam_dist(g)));
    g.yaw = PI / 2, keys[SDL_SCANCODE_W] = 1; // facing west (-x): W walks where the camera looks
    glm::vec3 from = g.player.position;
    for (int f = 0; f < 40; f++) step(g, 1.0f / 60);
    keys[SDL_SCANCODE_W] = 0;
    glm::vec3 moved = g.player.position - from;
    check(moved.x < -1.0f && fabsf(moved.z) < 0.05f && g.fp, fmt("orbit: movement follows the camera (W with the camera to the west walked %.2f m west, %.2f m off)", -moved.x, moved.z));
    g.pitch = 2.0f, step(g, 1.0f / 60);
    check(fabsf(g.pitch - glm::radians(50.0f)) < 1e-4f && glm::vec3(camera(g)[3]).y > 0.05f,
          fmt("orbit: looking up stops at the record's 50 degrees; the camera stays over the floor (y %.2f)", glm::vec3(camera(g)[3]).y));
    g.free_all();
  }
  { // the endless world: the auto-player walks 60 s; the camera never has a trunk, a box or the ground between it and the head
    Game g;
    json rec = tmpl;
    rec["orbit"] = json::object(), rec["fp"] = false;
    play(g, rng, rec, true);
    int bad = 0, in = 0, frames = 0;
    for (int f = 0; f < 60 * 60; f++) {
      step(g, 1.0f / 60);
      if (g.state != "play") continue;
      glm::vec3 c(camera(g)[3]), h = g.orbit->head(g);
      frames++, in += cam_dist(g) < 3.9f;
      bad += g.orbit->clear(g, h, c) < glm::distance(h, c) - 0.01f || c.y < g.gen.surface(c.x, c.z);
    }
    check(frames > 3000 && bad == 0 && in > 0, fmt("orbit: 60 s of the auto-player in the endless world, %d frames: nothing between camera and head, never under the ground (%d bad); pushed in on %d", frames, bad, in));
    g.free_all();
  }
  { // aim mode: the right button closes in over the shoulder, narrows the view; aim_at names the creature under the reticle
    Game g;
    json rec = demo(tmpl, {{"combat", {{"health", 20}, {"place", json::array({put("boar", {0, 0.1, -6})})}}}});
    play(g, rng, rec, false);
    std::vector<std::string> said;
    g.happened = [&](const std::string& e, const std::string& w) { if (e == "aim") said.push_back(w); };
    g.yaw = 0, g.pitch = -0.15f;
    g.arena->mobs.live[0]->p = glm::vec3(0, 0.1f, -6);
    g.orbit->buttons = 4;
    for (int f = 0; f < 18; f++) step(g, 1.0f / 60), g.arena->mobs.live[0]->p = glm::vec3(0.4f, 0.1f, -6);
    glm::vec3 c(camera(g)[3]), h = g.orbit->head(g);
    AimHit a = aim_at(g);
    bool in = g.orbit->blend == 1 && g.orbit->fov_now() == 45 && fabsf(glm::distance(c, h) - sqrtf(1.6f * 1.6f + 0.6f * 0.6f)) < 0.02f && c.x > h.x + 0.5f;
    check(in && a.what == "creature" && a.mob && a.mob->name == "boar" && said.size() == 1 && g.orbit->note(g).find("aiming over the shoulder at the") != std::string::npos,
          fmt("orbit aim: the right button held 0.3 s: over the right shoulder (%.2f m, fov %.0f); aim_at: %s %.1f m away; told \"aim\" once; the plan note says so", glm::distance(c, h), g.orbit->fov_now(), a.what.c_str(), a.t));
    g.orbit->buttons = 0;
    for (int f = 0; f < 18; f++) step(g, 1.0f / 60);
    check(g.orbit->blend == 0 && fabsf(g.orbit->fov_now() - 60) < 1e-4f, "orbit aim: let go, back to the orbit (fov 60)");
    g.free_all();
  }
  { // lock-on: 30 deg / 5 m and 70 deg / 3 m in front, one 10 deg / 9 m behind a wall; Tab picks, Tab again switches
    Game g;
    json rec = demo(tmpl, {{"combat", {{"health", 999}}}});
    rec["items"].push_back({{"p", {-1.2, 1, -6.5}}, {"s", {2, 2, 0.4}}, {"c", "#888888"}});
    play(g, rng, rec, false);
    uint8_t keys[512] = {};
    g.keys = keys;
    Arena& ar = *g.arena;
    MobP a = ar.mobs.spawn("zombie", {5 * sinf(0.5236f), 0.1f, -5 * cosf(0.5236f)}), b = ar.mobs.spawn("zombie", {-3 * sinf(1.2217f), 0.1f, -3 * cosf(1.2217f)}),
         c = ar.mobs.spawn("zombie", {-9 * sinf(0.1745f), 0.1f, -9 * cosf(0.1745f)});
    glm::vec3 pa = a->p, pb = b->p, pc = c->p;
    auto hold = [&] { a->p = pa, b->p = pb, c->p = pc; };
    auto tab = [&] { keys[SDL_SCANCODE_TAB] = 1, hold(), step(g, 1.0f / 60), keys[SDL_SCANCODE_TAB] = 0, hold(), step(g, 1.0f / 60); };
    g.yaw = 0, g.pitch = 0;
    std::vector<std::string> said;
    g.happened = [&](const std::string& e, const std::string& w) { if (e == "lock_on") said.push_back(w); };
    tab();
    bool first = g.orbit->lock == a;
    tab();
    bool second = g.orbit->lock == b;
    tab();
    bool third = g.orbit->lock == a; // never the walled one
    for (int f = 0; f < 60; f++) hold(), step(g, 1.0f / 60);
    glm::vec3 to = pa - g.player.position;
    float off = fabsf(angle_difference(g.yaw, atan2f(-to.x, -to.z)));
    check(first && second && third && said.size() == 3 && off < 0.05f,
          fmt("orbit lock-on: Tab locks the 30 deg one, again the 70 deg one, again the 30 deg one (never the one behind the wall); told \"lock_on\" %zu times; the camera turned to it (%.3f rad off)", said.size(), off));
    pa = glm::vec3(0, 0.1f, -24); // past the leash (15 x 1.5): kept while it settles, dropped after
    g.orbit->lock_t = 0;
    for (int f = 0; f < 20; f++) hold(), step(g, 1.0f / 60);
    bool kept = g.orbit->lock == a;
    for (int f = 0; f < 20; f++) hold(), step(g, 1.0f / 60);
    bool dropped = !g.orbit->lock;
    pa = {5 * sinf(0.5236f), 0.1f, -5 * cosf(0.5236f)};
    g.yaw = 0, tab();
    bool again = g.orbit->lock == a;
    a->mode = "dead";
    hold(), step(g, 1.0f / 60);
    check(kept && dropped && again && !g.orbit->lock, "orbit lock-on: 24 m away it holds for the 0.5 s settle, then lets go; a creature that dies lets go at once");
    g.free_all();
  }
  { // the auto-player: locks on the creature it fights, aims at it on the way in, earns "Locked On"; its plan line says so
    Game g;
    json rec = demo(tmpl, {{"combat", {{"health", 20}, {"hit", {{"damage", 5}, {"reach", 2.2}, {"every", 0.45}}}, {"place", json::array({put("zombie", {0, 0.1, -10})})}}}});
    rec["achievements"] = {{{"id", "locked"}, {"name", "Locked On"}, {"at", "/ev/lock_on"}, {"n", 1}, {"plan", "lock the camera on a creature"}}};
    play(g, rng, rec, true);
    json earned = json::array();
    double now = 0;
    sim_achievements(g, earned, now);
    Watch w;
    bool said = false, aimed = false;
    for (int f = 0; f < 60 * 30 && (earned.empty() || !said); f++) {
      step(g, 1.0f / 60), now = f / 60.0;
      w.frame(g, 1.0 / 60, false, false);
      said |= w.line.find("Camera: locked on the dusk walker") != std::string::npos;
      aimed |= g.orbit->blend == 1;
    }
    check(earned.size() == 1 && earned[0]["id"] == "locked" && said && aimed,
          fmt("orbit: the auto-player locks on the dusk walker it fights, aims over the shoulder on the way in, earns \"Locked On\" (/ev/lock_on) at %.0f s; the line over the TV says so", now));
    g.free_all();
  }
  { // the block sandbox: the same camera; blocks push it in; mining and the bow go where the reticle is
    GodotRng r2(7);
    std::string saves = SandboxWorld::SAVE_DIR;
    Game g;
    json rec = record("minecraft");
    rec["orbit"] = json::object();
    quiet(g, r2);
    g.ready();
    g.ai = false;
    SandboxWorld::SAVE_DIR = "";
    g.load_record(Game::prepare(rec));
    g.box->vox.sync = true;
    for (int f = 0; f < 3000 && g.state == "loading"; f++) step(g, 1.0f / 60);
    g.accept = true, step(g, 1.0f / 60);
    if (g.orbit->views.size() > 1) g.orbit->select_view(1); // Minecraft starts in first person.
    Sandbox& b = *g.box;
    glm::ivec3 f = b.feet();
    int stone = b.vox.ids["stone"], dirt = b.vox.ids["dirt"];
    for (int dx = -5; dx <= 5; dx++) // a clearing: stone floor, air to 4 m up
      for (int dz = -7; dz <= 7; dz++) {
        b.vox.set_block(f + glm::ivec3(dx, -1, dz), stone);
        for (int dy = 0; dy < 5; dy++) b.vox.set_block(f + glm::ivec3(dx, dy, dz), 0);
      }
    g.player.position = glm::vec3(f) + glm::vec3(0.5f, 0, 0.5f), g.yaw = 0, g.pitch = 0;
    for (int i = 0; i < 30; i++) step(g, 1.0f / 60);
    float open = cam_dist(g);
    for (int dx = -3; dx <= 3; dx++)
      for (int dy = 0; dy < 4; dy++) b.vox.set_block(f + glm::ivec3(dx, dy, 2), stone); // a wall 1.5 m behind the back
    step(g, 1.0f / 60);
    glm::vec3 c(camera(g)[3]);
    bool pushed = c.z < f.z + 2 && cam_dist(g) < 1.6f;
    glm::ivec3 cell = f + glm::ivec3(0, 1, -3);
    b.vox.set_block(cell, dirt);
    g.pitch = -0.05f, step(g, 1.0f / 60);
    AimHit a = aim_at(g);
    Voxel::Hit look = b.look();
    check(g.state == "play" && g.fp && fabsf(open - 4.0f) < 0.05f && pushed && a.what == "block" && a.cell == cell && look.id == dirt && look.cell == cell,
          fmt("orbit in the block sandbox: 4 m behind (%.2f); a stone wall behind pushes it in (%.2f m); the reticle's block (%s %d,%d,%d) is the one mining takes", open, cam_dist(g), a.what.c_str(), a.cell.x, a.cell.y, a.cell.z));
    for (int i = 0; i < 18; i++) b.bow.draw = 0.5, step(g, 1.0f / 60);
    check(g.orbit->blend == 1 && g.orbit->fov_now() == 45, "orbit in the block sandbox: drawing the bow aims over the shoulder");
    g.free_all();
    SandboxWorld::SAVE_DIR = saves;
  }
}

void tv_frame(Game& g, const Target& target, std::vector<uint8_t>& px); // sim_box.cpp

// --sim orbit_pic <dir>: orbit.png (the orbit behind the player in the fixed level), aim.png (over the shoulder, the
// reticle on a creature), lock.png (locked on, the marker over it), sandbox.png (the block sandbox in third person).
int orbit_pic(const json& tmpl, const std::string& dir) {
  GodotRng rng(5);
  Target t = target_create(276, 191);
  std::vector<uint8_t> px(276 * 191 * 4);
  auto shoot = [&](Game& g, const std::string& name) {
    tv_frame(g, t, px);
    for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
    stbi_flip_vertically_on_write(1);
    stbi_write_png((dir + "/" + name).c_str(), 276, 191, 4, px.data(), 276 * 4);
    printf("%s/%s: blend %.2f lock %d\n", dir.c_str(), name.c_str(), g.orbit->blend, (int)(bool)g.orbit->lock);
  };
  {
    Game g;
    play(g, rng, demo(tmpl, {{"combat", {{"health", 999}, {"place", json::array({put("zombie", {1.5, 0.1, -7}), put("boar", {-3, 0.1, -9})})}}}}), false);
    g.yaw = 0.3f, g.pitch = -0.2f;
    for (int f = 0; f < 30; f++) step(g, 1.0f / 60);
    shoot(g, "orbit.png");
    g.yaw = 0, g.pitch = -0.15f, g.orbit->buttons = 4;
    for (int f = 0; f < 20; f++) step(g, 1.0f / 60), g.arena->mobs.live[0]->p = glm::vec3(1.0f, 0.1f, -7);
    shoot(g, "aim.png");
    g.orbit->buttons = 0, g.yaw = 0.2f;
    g.orbit->press(g);
    for (int f = 0; f < 40; f++) step(g, 1.0f / 60);
    shoot(g, "lock.png");
    g.free_all();
  }
  {
    Game g;
    json rec = record("minecraft");
    rec["orbit"] = json::object();
    quiet(g, rng);
    g.ready();
    g.ai = false;
    SandboxWorld::SAVE_DIR = "";
    g.load_record(Game::prepare(rec));
    g.box->vox.sync = true;
    for (int f = 0; f < 3000 && g.state == "loading"; f++) step(g, 1.0f / 60);
    g.accept = true;
    for (int f = 0; f < 60; f++) step(g, 1.0f / 60);
    g.pitch = -0.25f;
    step(g, 1.0f / 60);
    shoot(g, "sandbox.png");
    g.free_all();
  }
  return 0;
}
