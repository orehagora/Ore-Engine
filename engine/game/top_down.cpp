// Base top_down_mode (top_down.h): the camera, the ground-plane walk (free, eight ways, grid steps), aim apart from the
// walk, click-to-move and rooms. The rules part runs on the fixed step from Game::physics; camera() only reads.
#include "top_down.h"
#include "combat.h"
#include "game.h"
#include "gdmath.h"
#include "pieces.h"
#include "scroll.h"
#include <SDL3/SDL_scancode.h>
#include <glm/gtc/matrix_transform.hpp>
using json = nlohmann::json;
using namespace gd;

static float f(const json& j, const char* k, float fb) { return j.contains(k) && j[k].is_number() ? j[k].get<float>() : fb; }
static glm::vec2 v2(const json& j, const char* k, glm::vec2 fb) {
  return j.contains(k) && j[k].is_array() && j[k].size() >= 2 ? glm::vec2(j[k][0].get<float>(), j[k][1].get<float>()) : fb;
}
static std::string called(const Mob& c) { return json_get(c.k(), "called", c.name).get<std::string>(); }
static float flat(glm::vec3 v) { return glm::length(glm::vec2(v.x, v.z)); }
static bool none(glm::vec3 v) { return v.x > 1e29f; }

TopDown::TopDown(const json& s) {
  pitch = std::clamp(f(s, "pitch", 60), 5.0f, 90.0f), yaw = f(s, "yaw", 0), dist = f(s, "dist", 14), fov = f(s, "fov", 50), look = f(s, "look", 1);
  grid = std::max(0.1f, f(s, "grid", 1)), slide = f(s, "slide", 0.5f);
  origin = v2(s, "grid_origin", {0, 0}), screen = v2(s, "screen", {0, 0});
  move = s.value("move", "free"), aim_by = s.value("aim", "move"), click = s.value("click", "");
  keep = s.value("keep", false), freeze = s.value("freeze", true);
  if (s.contains("bounds") && s["bounds"].is_array() && s["bounds"].size() == 2) {
    glm::vec2 a(s["bounds"][0][0].get<float>(), s["bounds"][0][1].get<float>()), b(s["bounds"][1][0].get<float>(), s["bounds"][1][1].get<float>());
    has_bounds = true, bounds = {"", glm::min(a, b), glm::max(a, b)};
  }
  for (auto& r : s.value("rooms", json::array())) {
    glm::vec2 at = v2(r, "at", {0, 0});
    rooms.push_back({r.value("name", "room" + std::to_string(rooms.size() + 1)), at, at + v2(r, "size", {10, 10})});
  }
}

void TopDown::setup(Game& g) {
  // off in the block sandbox (it moves its own body and eyes), with the side view, and with the cursor base (their camera and walk win)
  bool on = !g.box && !g.side && !g.rec.contains("cursor") && g.rec.contains("top_down") && g.rec["top_down"].is_object();
  g.top = on ? std::make_shared<TopDown>(g.rec["top_down"]) : nullptr;
  if (g.top) g.fp = false, g.orbit = nullptr; // one camera: the walk is on the ground plane, the mouse stays free
}

TopDown::Room TopDown::room_of(glm::vec3 p) const {
  for (auto& r : rooms)
    if (p.x >= r.lo.x && p.x < r.hi.x && p.z >= r.lo.y && p.z < r.hi.y) return r;
  if (screen.x > 0 && screen.y > 0) {
    glm::ivec2 i(floorf((p.x - origin.x) / screen.x), floorf((p.z - origin.y) / screen.y));
    glm::vec2 lo = origin + glm::vec2(i) * screen;
    return {std::to_string(i.x) + "," + std::to_string(i.y), lo, lo + screen};
  }
  return {};
}

// Where the camera looks: over the avatar, held inside its room (else the bounds) so nothing past the edge shows
// (shortcut: the view's ground size is worked out as if the camera were straight above and turned 0 or 180 degrees;
// a turned isometric view may show a little past a room's edge, upgrade to the view's real footprint if that matters)
static glm::vec3 held(const TopDown& t, const Game& g) {
  glm::vec3 p = Scroll::view(g) + glm::vec3(0, t.look, 0); // the body, or a scrolled stage's point (scroll.h)
  const TopDown::Room* r = !t.room.name.empty() ? &t.room : t.has_bounds ? &t.bounds : nullptr;
  if (!r) return p;
  float up = t.dist * tanf(glm::radians(t.fov) * 0.5f);
  glm::vec2 half(up * t.w / t.h, up / std::max(0.2f, sinf(glm::radians(t.pitch)))), c = (r->lo + r->hi) * 0.5f;
  for (int k = 0; k < 2; k++) {
    float& v = k ? p.z : p.x;
    v = r->hi[k] - r->lo[k] <= 2 * half[k] ? c[k] : std::clamp(v, r->lo[k] + half[k], r->hi[k] - half[k]);
  }
  return p;
}
static glm::vec3 focus(const TopDown& t, const Game& g) {
  glm::vec3 p = held(t, g);
  return t.slide_t < t.slide ? glm::mix(t.slide_from, p, glm::smoothstep(0.0f, 1.0f, t.slide_t / t.slide)) : p;
}

glm::mat4 TopDown::camera(const Game& g) const {
  float y = glm::radians(yaw), p = glm::radians(pitch);
  glm::vec3 fwd(-sinf(y) * cosf(p), -sinf(p), -cosf(y) * cosf(p));
  return glm::rotate(glm::rotate(glm::translate(glm::mat4(1), focus(*this, g) - fwd * dist), y, {0, 1, 0}), -p, {1, 0, 0});
}

glm::vec3 TopDown::ground(const Game& g, glm::vec2 px) const {
  glm::mat4 c = camera(g);
  float th = tanf(glm::radians(fov) * 0.5f);
  glm::vec3 d = glm::mat3(c) * glm::vec3((px.x / w * 2 - 1) * th * w / h, (1 - px.y / h * 2) * th, -1), o(c[3]);
  float plane = g.player.position.y + 1.1f; // waist height: where a creature's body is under the pointer
  return d.y < -1e-4f ? o + d * ((plane - o.y) / d.y) : g.player.position;
}

// grid: is the cell next to `from` along d free of anything solid at body height (the edge between and its middle)?
static bool solid_at(const Game& g, glm::vec3 q) {
  auto in = [&](const World& w) {
    for (const Solid& s : w.solids) {
      if (s.centre.y + s.size.y * 0.5f <= q.y + 0.1f || s.centre.y - s.size.y * 0.5f >= q.y + 1.7f) continue;
      glm::vec3 l = rotated_y(q - s.centre, -s.yaw);
      if (fabsf(l.x) < s.size.x * 0.5f + 0.1f && fabsf(l.z) < s.size.z * 0.5f + 0.1f) return true;
    }
    return false;
  };
  if (in(g.level)) return true;
  for (auto& [c, w] : g.gen.chunks)
    if (in(w)) return true;
  return false;
}
static bool open(const TopDown& t, const Game& g, glm::vec3 from, glm::vec3 d) { return !solid_at(g, from + d * t.grid * 0.5f) && !solid_at(g, from + d * t.grid); }
static glm::vec3 axis(glm::vec3 w, bool second = false) { // the stronger (or the weaker) of the walk's two ground axes
  bool x = (fabsf(w.x) >= fabsf(w.z)) != second;
  float v = x ? w.x : w.z;
  return fabsf(v) < 0.2f ? glm::vec3(0) : x ? glm::vec3(v > 0 ? 1 : -1, 0, 0) : glm::vec3(0, 0, v > 0 ? 1 : -1);
}

glm::vec3 TopDown::steer(Game& g, glm::vec3 want, float dt) {
  glm::vec3 me = g.player.position;
  // rooms: the camera slides to the one walked into; its creatures all down sets "clear:<room>"
  if (Room r = room_of(me); r.name != room.name) {
    if (!room.name.empty() && !r.name.empty()) slide_from = focus(*this, g), slide_t = 0;
    room = r;
    if (!r.name.empty()) seen.insert(r.name), g.happened("room", r.name);
  }
  slide_t += dt;
  if (!room.name.empty() && !cleared.count(room.name)) { // no combat: every room is clear
    bool left = g.arena && std::any_of(g.arena->mobs.live.begin(), g.arena->mobs.live.end(), [&](const MobP& c) {
      return c->mode != "dead" && c->p.x >= room.lo.x && c->p.x < room.hi.x && c->p.z >= room.lo.y && c->p.z < room.hi.y; });
    if (!left) cleared.insert(room.name), Pieces::set_flag(g, "clear:" + room.name), g.happened("room_clear", room.name);
  }
  if (freeze && slide_t < slide) return g.player.velocity.x = g.player.velocity.z = 0, glm::vec3(0); // the picture moves on, the avatar waits
  float turn = glm::radians(yaw);
  bool keys_aim = aim_by == "keys";
  if (!g.ai) { // the human: W walks up the picture; with "aim": "keys" the arrows aim (and attack while held) instead
    want = glm::vec3(0);
    if (!g.typing && g.keys) {
      auto k = [&](int a, int b) { return (float)(g.keys[a] || (!keys_aim && g.keys[b])); };
      want = rotated_y({k(SDL_SCANCODE_D, SDL_SCANCODE_RIGHT) - k(SDL_SCANCODE_A, SDL_SCANCODE_LEFT), (float)g.keys[SDL_SCANCODE_SPACE],
                        k(SDL_SCANCODE_S, SDL_SCANCODE_DOWN) - k(SDL_SCANCODE_W, SDL_SCANCODE_UP)}, turn);
      if (keys_aim) {
        glm::vec3 a = rotated_y({(float)g.keys[SDL_SCANCODE_RIGHT] - g.keys[SDL_SCANCODE_LEFT], 0, (float)g.keys[SDL_SCANCODE_DOWN] - g.keys[SDL_SCANCODE_UP]}, turn);
        if (flat(a) > 0.1f) aim = normalized(a);
        if (g.arena && flat(a) > 0.1f) g.arena->strike(aim); // the bare hit's own wait paces it
      }
    }
    if (aim_by == "mouse" && pointer.x >= 0)
      if (glm::vec3 d = ground(g, pointer) - me; flat(d) > 0.2f) aim = normalized(glm::vec3(d.x, 0, d.z));
    uint32_t bit = click == "left" ? 1 : click == "right" ? 4 : 0;
    if (bit && (buttons & bit) && !(_was & bit) && pointer.x >= 0) walk_to = ground(g, pointer), stuck_t = 0;
    _was = buttons;
  } else if (aim_by != "move") { // the auto-player aims at the nearest creature it can fight, else where it walks
    aim = glm::vec3(0);
    float best = 12;
    if (g.arena)
      for (auto& c : g.arena->mobs.live)
        if (c->mode != "dead" && flat(c->p - me) < best) best = flat(c->p - me), aim = normalized(glm::vec3(c->p.x - me.x, 0, c->p.z - me.z));
  }
  if (!click.empty()) { // click-to-move: keys win; the auto-player clicks a spot 3 m along its way twice a second
    if (g.ai && (click_t -= dt) <= 0 && flat(want) > 0.1f) click_t = 0.5f, walk_to = me + normalized(glm::vec3(want.x, 0, want.z)) * 3.0f, stuck_t = 0;
    if (!g.ai && flat(want) > 0.1f) walk_to = glm::vec3(1e30f);
    if (!none(walk_to)) {
      glm::vec3 d = walk_to - me;
      stuck_t = g.player.on_wall && flat(g.player.velocity) < 0.3f ? stuck_t + dt : 0;
      if (flat(d) < 0.3f || stuck_t > 0.5f) walk_to = glm::vec3(1e30f); // there, or walked into a wall
      else {
        Nav* nav = g.arena && g.arena->mobs.nav.on && g.arena->mobs.nav.world ? &g.arena->mobs.nav : nullptr;
        glm::vec3 way = nav ? nav->follow(route, me, walk_to, NavBody{0.3f, 1.7f}, dt) * std::min(1.0f, flat(d)) : glm::vec3(d.x, 0, d.z) / std::max(1.0f, flat(d)); // with "nav": a path round what is in the way
        want = glm::vec3(way.x, 0, way.z) * (g.ai ? std::min(1.0f, flat(want)) : 1.0f) + glm::vec3(0, want.y, 0); // slows in the last metre; the auto-player keeps its own pace
      }
    }
  }
  if (move == "eight" && flat(want) > 0.01f) { // the nearest of the eight ways, as fast as asked
    float q = (float)PI / 4, a = roundf(atan2f(want.z, want.x) / q) * q, n = std::min(1.0f, flat(want));
    want = glm::vec3(cosf(a) * n, want.y, sinf(a) * n);
  }
  if (move != "grid") return want;
  // grid steps: from cell centre to cell centre; a turn or a stop waits for the centre, turning back does not
  float speed = g.rec["mover"].value("speed", 4.0f);
  auto centre = [&](glm::vec3 p) { return glm::vec3((floorf((p.x - origin.x) / grid) + 0.5f) * grid + origin.x, p.y, (floorf((p.z - origin.y) / grid) + 0.5f) * grid + origin.y); };
  auto pick = [&](glm::vec3 from) {
    for (glm::vec3 d : {axis(want), axis(want, true)})
      if (flat(d) > 0 && open(*this, g, from, d)) return d;
    return keep && flat(step_dir) > 0 && open(*this, g, from, step_dir) ? step_dir : glm::vec3(0);
  };
  auto go = [&](glm::vec3 d) { g.player.velocity.x = d.x * speed, g.player.velocity.z = d.z * speed; };
  if (stepping) {
    stuck_t = flat(g.player.velocity) < 0.1f ? stuck_t + dt : 0; // something unseen in the way: back to the last centre
    if (glm::dot(axis(want), step_dir) < -0.5f || stuck_t > 0.5f) step_to -= step_dir * grid, step_dir = -step_dir, stuck_t = 0, go(step_dir); // turned back
    glm::vec3 left = step_to - me;
    float over = -glm::dot(glm::vec3(left.x, 0, left.z), step_dir); // past the centre by this much
    if (over >= 0) {
      glm::vec3 d = pick(step_to);
      if (d != step_dir) {
        g.player.position.x = step_to.x + d.x * std::min(over, grid), g.player.position.z = step_to.z + d.z * std::min(over, grid);
        step_dir = flat(d) > 0 ? d : step_dir, stepping = flat(d) > 0, go(d);
      }
      if (stepping) step_to += step_dir * grid;
    }
  } else if (glm::vec3 c = centre(me), d = pick(c); flat(d) > 0) {
    g.player.position.x = c.x, g.player.position.z = c.z, step_dir = d, step_to = c + d * grid, stepping = true, stuck_t = 0, go(d);
  }
  return stepping ? glm::vec3(step_dir.x, want.y, step_dir.z) : glm::vec3(0, want.y, 0);
}

void TopDown::after(Game& g) {
  if (flat(aim) > 0.1f) g.body_yaw = atan2f(aim.x, aim.z); // faces the aim, walking any way
}

std::string TopDown::note(const Game& g) const {
  std::vector<std::string> n;
  if (!room.name.empty())
    n.push_back("in room " + room.name + (cleared.count(room.name) ? " (cleared)" : " (creatures left)") + ", " + std::to_string(seen.size()) + " seen");
  if (move == "grid") n.push_back("steps the grid");
  if (!none(walk_to)) n.push_back("clicked a spot " + std::to_string((int)flat(walk_to - g.player.position)) + " m away");
  if (g.ai && flat(aim) > 0.1f && g.arena)
    for (auto& c : g.arena->mobs.live)
      if (c->mode != "dead" && flat(c->p - g.player.position) < 12 && glm::dot(normalized(glm::vec3(c->p.x - g.player.position.x, 0, c->p.z - g.player.position.z)), aim) > 0.9f) {
        n.push_back("aims at the " + called(*c));
        break;
      }
  std::string s;
  for (auto& x : n) s += (s.empty() ? "" : ", ") + x;
  return s.empty() ? "" : " Top-down: " + s + ".";
}
