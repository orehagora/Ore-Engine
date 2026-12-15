// Base platformer_movement (platformer.h): the walking sim body's move set, numbers from game/platformer.json and the
// record's "platformer". Game::_move hands its step here when the record has one; Game::move_and_slide stays the
// collision core. Cost: a few box tests round the body a step (the same nearby boxes move_and_slide gathers).
#include "platformer.h"
#include "units/air_control.h"
#include "achievements.h"
#include "combat.h"
#include "game.h"
#include "gdmath.h"
#include "physics.h"
#include "pieces.h"
#include "units/air_jump.h"
#include "units/ground_move.h"
#include "units/climb_parts.h"
#include <SDL3/SDL_scancode.h>
using nlohmann::json;
using namespace gd;

static constexpr float R = 0.3f, H = 1.7f; // the body (game.cpp)

static const json& defaults() {
  static const json t = read_json(res_path("res://game/platformer.json")); // thread-safe once
  return t;
}

std::shared_ptr<Plat> Plat::make(const json& rec) {
  if (!rec.is_object() || !rec.contains("platformer") || !rec["platformer"].is_object() || rec.value("genre", "") == "Block sandbox") return nullptr;
  auto pl = std::make_shared<Plat>();
  pl->p = defaults().value("defaults", json::object());
  const json m = rec.value("mover", json::object());
  pl->p["accel"] = m.value("accel", 30.0), pl->p["friction"] = m.value("accel", 30.0), pl->p["height"] = m.value("jump", 1.0);
  for (auto& [k, v] : rec["platformer"].items()) pl->p[k] = v;
  for (const auto& [rule, setting] : {std::pair{"jump_buffer", "buffer"}, std::pair{"wall_slide", "wall_slide"}}) {
    const auto value = rec.find(rule);
    if (value == rec.end()) continue;
    if (*value == false) pl->p[setting] = 0.0f;
    if (value->is_number()) pl->p[setting] = std::max(0.0f, value->get<float>());
  }
  if (rec.contains("air_jump")) {
    const float height = pl->num("height") * pl->num("air_height");
    const auto air = AirJump::config(rec, {std::max(0, static_cast<int>(std::ceil(pl->num("jumps") - 1))), height});
    pl->p["jumps"] = 1 + air.count;
    pl->p["air_jump_height"] = air.height;
  }
  pl->p["ground_height"] = GroundMove::jump_height(rec, pl->num("height"));
  if (!pl->on("dash")) pl->p["refills"] = pl->p["dash_aim"] = pl->p["dream_blocks"] = pl->p["dash_freeze"] = false;
  return pl;
}

float Plat::num(const char* k) const {
  if (!p.contains(k)) return 0;
  const json& v = p[k];
  return v.is_boolean() ? (float)v.get<bool>() : v.is_number() ? v.get<float>() : 0.0f;
}

float Plat::reach() const {
  const float peak = p.contains("air_jump_height")
    ? num("ground_height") + std::max(0.0f, num("jumps") - 1) * num("air_jump_height")
    : num("ground_height") + num("height") * std::max(0.0f, num("jumps") - 1) * num("air_height");
  return peak + (on("ledge") ? num("ledge_max") - 0.15f : 0.0f) + (on("dash") && on("dash_aim") ? num("dash_speed") * num("dash_time") * 0.6f : 0.0f);
}

// ---------- the boxes round the body (the level's, the near chunks', the physics base's) ----------
template <class F> static void solids(const Game& g, glm::vec3 p, float range, F f) {
  auto each = [&](const World& w) {
    for (const Solid& s : w.solids)
      if (fabsf(s.centre.x - p.x) < s.size.x + s.size.z + range && fabsf(s.centre.z - p.z) < s.size.x + s.size.z + range) f(s);
  };
  each(g.level);
  Chunk c = g.gen.chunk_of(p);
  for (int dz = -1; dz <= 1; dz++)
    for (int dx = -1; dx <= 1; dx++)
      if (auto it = g.gen.chunks.find({c.first + dx, c.second + dz}); it != g.gen.chunks.end()) each(it->second);
  if (g.phys) for (const Solid& s : g.phys->solids) f(s);
}

struct Side { bool found = false; glm::vec3 n{0}, at{0}; float top = 0, dist = 1e9f; };
static Side closest(const Solid& s, glm::vec3 p) { // the box's nearest side point to p (flat), its outward normal and top
  Side o;
  glm::vec3 l = rotated_y(p - s.centre, -s.yaw);
  glm::vec2 h(s.size.x * 0.5f, s.size.z * 0.5f), q(std::clamp(l.x, -h.x, h.x), std::clamp(l.z, -h.y, h.y)), d = glm::vec2(l.x, l.z) - q;
  o.dist = glm::length(d);
  if (o.dist < 1e-4f) return o; // inside it
  o.found = true, o.top = s.centre.y + s.size.y * 0.5f;
  o.n = rotated_y(glm::vec3(d.x, 0, d.y) / o.dist, s.yaw);
  o.at = s.centre + rotated_y(glm::vec3(q.x, 0, q.y), s.yaw), o.at.y = o.top;
  return o;
}
// the nearest box side within r of the body's edge whose height overlaps y0..y1
static Side side(const Game& g, glm::vec3 p, float r, float y0, float y1) {
  Side best;
  solids(g, p, 3, [&](const Solid& s) {
    if (s.centre.y + s.size.y * 0.5f <= y0 || s.centre.y - s.size.y * 0.5f >= y1) return;
    Side o = closest(s, p);
    if (o.found && o.dist < R + r && o.dist < best.dist) best = o;
  });
  return best;
}
static bool clear(const Game& g, glm::vec3 p, float y0, float y1) { // room for the body at p between y0 and y1
  bool ok = true;
  solids(g, p, 3, [&](const Solid& s) {
    if (s.centre.y + s.size.y * 0.5f <= y0 || s.centre.y - s.size.y * 0.5f >= y1) return;
    Side o = closest(s, p);
    if (!o.found || o.dist < R) ok = false;
  });
  return ok;
}

// ---------- input ----------
Plat::In Plat::human(Game& g) {
  In in;
  in.dir = glm::vec3(g.want.x, 0, g.want.z), in.held = g.want.y > 0;
  if (g.typing || !g.keys) return in;
  in.run = g.held("run") || g.keys[SDL_SCANCODE_RSHIFT]; // the key table (game.h); either shift runs
  in.crouch = g.held("crouch");
  in.dash = g.held("dash");
  in.grab = g.held("grab");
  in.up = (g.keys[SDL_SCANCODE_W] ? 1.0f : 0.0f) - (g.keys[SDL_SCANCODE_S] ? 1.0f : 0.0f);
  return in;
}

// The auto-player: the walking sim's path gives the way (g.want); this adds the moves. It jumps onto a box in its way
// it can reach (again in the air, catching the ledge), climbs off a ledge, and for the achievement it aims at goes to
// the thing the move needs (a creature, a wall, a ledge, a spring) and makes the move.
Plat::In Plat::bot(Game& g) {
  In in;
  in.dir = glm::vec3(g.want.x, 0, g.want.z);
  bool jump = g.want.y > 0, again = false; // again: jump once more in the air at the top
  doing = "";
  const Body& b = g.player;
  glm::vec3 me = b.position;
  bool floor = b.on_floor;
  float vy = b.velocity.y, hs = glm::length(glm::vec2(b.velocity.x, b.velocity.z)), peak = num("ground_height");
  auto press = [&](bool jump, bool again, bool kick) {
    if (bot_jump == 0 && jump && floor) bot_jump = 1, in.held = true;
    else if (bot_jump == 1) {
      in.held = vy > 0;
      bool more = again && air_jumps < num("jumps") - 1;
      if (!floor && vy < 0.5f && (more || kick)) bot_jump = 2, in.held = false;
      if (floor && vy <= 0) bot_jump = 0;
    } else if (bot_jump == 2) in.held = true, bot_jump = 1;
    return in;
  };
  if (ClimbParts::route(g, *this, in, jump)) return press(jump, false, false);
  std::string aim = Ach::aim(g), ev = aim.rfind("/ev/", 0) == 0 ? aim.substr(4) : "";
  glm::vec3 to(1e30f);
  std::string what;
  if (ev == "stomp" && g.arena) {
    float best = 40;
    for (auto& c : g.arena->mobs.live)
      if (c->mode != "dead" && glm::length(glm::vec2(c->p.x - me.x, c->p.z - me.z)) < best) best = glm::length(glm::vec2(c->p.x - me.x, c->p.z - me.z)), to = c->p, what = c->name;
    if (to.x < 1e29f) doing = "jump onto the " + what + "'s head to stomp it";
  } else if (ev == "wall_jump" || ev == "ledge") { // a wall too tall to jump; a ledge just over a jump
    float best = 30;
    for (const Solid& s : g.level.solids) {
      Side o = closest(s, me);
      float over = o.top - me.y;
      bool fits = ev == "ledge" ? over > peak + 0.2f && over < peak + num("ledge_max") - 0.2f : over > peak + 1.0f;
      if (o.found && fits && o.dist < best && s.size.y > 1.0f && (!floor || fabsf(s.centre.y - s.size.y * 0.5f - me.y) < 0.5f)) best = o.dist, to = o.at - o.n * 0.2f;
    }
    if (to.x < 1e29f) doing = ev == "ledge" ? "jump at the ledge, catch its edge and climb up" : "jump at the wall and kick off it";
  } else if (ClimbParts::bot_target(g, *this, ev, to, doing)) {
  } else if (ev == "spring" && g.pieces) {
    float best = 40;
    for (auto& pc : g.pieces->list)
      if (pc.is == "spring" && glm::distance(pc.at, me) < best) best = glm::distance(pc.at, me), to = pc.at;
    if (to.x < 1e29f) doing = "jump onto the spring pad and bounce";
  }
  if (to.x < 1e29f) {
    glm::vec3 d = to - me;
    d.y = 0;
    in.dir = glm::length(d) > 0.15f ? glm::normalize(d) : glm::vec3(0);
  }
  if (move == "ledge") { // on the edge: climb (a fresh press)
    in.held = !was_held, in.dir = -wall_n;
    doing = "pull up from the ledge";
    return in;
  }
  Side front = side(g, me, 0.45f, me.y + 0.12f, me.y + height);
  float need = front.top - me.y;
  bool facing = front.found && glm::length(in.dir) > 0.1f && glm::dot(glm::normalize(in.dir), -front.n) > 0.5f;
  if (facing && need > 0.12f && need <= reach()) {
    jump |= floor, again |= me.y < front.top - 0.05f;
    char t[96];
    snprintf(t, sizeof t, "jump up onto the %.1f m high box%s", need, on("ledge") ? ", catching its edge if short" : "");
    if (doing.empty()) doing = t;
  }
  bool kick = !floor && wall_t > 0 && on("wall_jump") && vy < 0.5f && (ev == "wall_jump" || (facing && need > reach()));
  bool up_dash = on("dash") && on("dash_aim") && !floor && vy < 0.5f && air_dashes < num("air_dashes") && !was_dash && dash_wait <= 0;
  if (ev == "dash_up") { jump |= floor, in.dash = up_dash, in.up = 1, doing = "jump, then dash up and ahead"; }
  else if (up_dash && facing && need > 0.1f && me.y + num("ground_height") * 0.5f < front.top) in.dash = true, in.up = 1, doing = "jump and dash up onto the ledge";
  if (ClimbParts::bot_moves(g, *this, ev, to, floor, vy, jump, in.dash, in.up, in.grab)) {}
  else if (ev == "dash") { in.dash = floor && hs > 1.5f && !was_dash, doing = "dash ahead"; }
  else if (ev == "slide") { in.run = true, in.crouch = floor && hs >= num("slide_min") && move != "slide" && !was_crouch, doing = "run, then crouch to slide"; }
  else if (ev == "pound") { jump |= floor; in.crouch = !floor && vy < 0.5f && move != "pound" && !was_crouch; doing = "jump and pound the ground"; }
  else if (ev == "double_jump") { jump |= floor, again = true, doing = "jump, then jump again in the air"; }
  else if (ev == "triple_jump") { in.run = true, jump |= floor && (!on("chain") || hs >= num("chain_speed")), again = num("jumps") > 2, doing = on("chain") ? "run and jump again as each jump lands" : "jump three times, twice in the air"; }
  else if (ev == "stomp" && to.x < 1e29f) jump |= floor && glm::length(glm::vec2(to.x - me.x, to.z - me.z)) < 2.4f;
  else if ((ev == "wall_jump" || ev == "ledge") && to.x < 1e29f) jump |= floor && facing;
  press(jump, again, kick);
  if (kick && doing.empty()) doing = "kick off the wall";
  return in;
}

// ---------- one step ----------
glm::vec3 Plat::step(Game& g, float dt) {
  const json& m = g.rec["mover"];
  std::string lock = m.is_object() ? m.value("lock", "") : "";
  auto plane = [&](glm::vec3 v) { if (lock == "x") v.x = 0; if (lock == "z") v.z = 0; return v; }; // the side view's plane
  const float gravity = m.is_object() ? m.value("gravity", 22.0f) : 22.0f;
  const float base_speed = m.is_object() ? m.value("speed", 4.0f) : 4.0f;
  In in = g.ai ? bot(g) : human(g);
  const auto run = GroundMove::run(g.rec, base_speed, g.ai || in.run);
  const auto run_rule = g.rec.find("ground_run");
  const bool native_run = run_rule == g.rec.end() || !run_rule->is_object();
  const float speed = run.speed * (g.arena ? (float)g.arena->life.fx.mul("speed") : 1.0f);
  in.dir = plane(in.dir);
  if (glm::length(in.dir) > 1) in.dir = glm::normalize(in.dir);
  bool pressed = in.held && !was_held, crouch_pressed = in.crouch && !was_crouch, dash_pressed = in.dash && !was_dash;
  was_held = in.held, was_crouch = in.crouch, was_dash = in.dash;
  Body& b = g.player;
  bool floor = b.on_floor;
  glm::vec3 v = b.velocity, face = plane(glm::vec3(sinf(g.body_yaw), 0, cosf(g.body_yaw)));
  if (glm::length(face) < 0.1f) face = plane(glm::vec3(1, 0, 1));
  face = glm::normalize(face);
  carry = glm::vec3(0); // what moved the body since our last step while it stood (a moving platform)
  if (floor && last_end.x < 1e29f) {
    glm::vec3 d = (b.position - last_end) / dt;
    if (glm::length(glm::vec2(d.x, d.z)) < 15) carry = glm::vec3(d.x, 0, d.z);
  }
  coyote = floor ? num("coyote") : coyote - dt;
  const bool aim = on("dash") && on("dash_aim");
  if (floor) air_jumps = 0;
  if (floor && !(aim && move == "dash")) air_dashes = 0;
  buffer = pressed ? num("buffer") : buffer - dt;
  chain_t -= dt, wall_t -= dt, move_t -= dt, dash_wait -= dt, ledge_cd -= dt;
  auto jump_v = [&](float h) { return sqrtf(2 * gravity * h) - gravity * dt * 0.5f; }; // the step's first move goes at the full launch speed: half a step less peaks at h
  auto finish = [&]() { last_end = b.position, height = move == "crouch" || move == "slide" ? num("crouch_height") : H; return in.dir; };
  if (dead_t > 0) {
    b.velocity = glm::vec3(0);
    if ((dead_t -= dt) <= 0) ClimbParts::respawn(g, *this);
    return finish();
  }

  if (move == "ledge") { // hanging on an edge
    hang_t += dt;
    float into = glm::dot(in.dir, -wall_n);
    if (pressed || (into > 0.5f && hang_t > num("ledge_wait"))) { // climb on top
      glm::vec3 on_top = edge - wall_n * (R + 0.1f);
      b.position = on_top, b.velocity = glm::vec3(0), b.on_floor = true, move = "", buffer = 0;
      g.sfx("climb");
    } else if (crouch_pressed || into < -0.5f) move = "", ledge_cd = 0.4f, b.velocity = glm::vec3(0); // let go
    else b.velocity = glm::vec3(0);
    if (move == "ledge") return finish();
    if (!b.on_floor) { b.velocity.y = -1; g.move_and_slide(dt); }
    return finish();
  }

  if (move == "feather") {
    glm::vec3 d = in.dir;
    d.y = !lock.empty() || g.ai ? in.up : (in.held ? 1.0f : 0.0f);
    if (move_t <= 0) move = "";
    else v = ClimbParts::fly(v, plane(d), num("feather_speed"), dt);
  }
  if (on("dash") && dash_pressed && dash_wait <= 0 && move != "dash" && move != "dream" && ((floor && !aim) || air_dashes < num("air_dashes"))) {
    if (!floor || aim) air_dashes++;
    glm::vec3 d = in.dir;
    if (aim) d.y = !lock.empty() || g.ai ? in.up : (in.held ? 1.0f : 0.0f);
    dash_dir = glm::length(d) > 0.1f ? glm::normalize(d) : face;
    if (dash_dir.y > 0.3f) g.happened("dash_up", "");
    move = "dash", move_t = num("dash_time"), dash_wait = num("dash_wait"), freeze = num("dash_freeze");
    g.sfx("dash"), g.happened("dash", "");
  }
  if (freeze > 0) {
    freeze -= dt, move_t += dt, b.velocity = glm::vec3(0);
    return finish();
  }
  bool held_wall = false;
  if (on("grip")) {
    if (grip < 0 || floor) grip = num("grip_max");
    const bool low = grip < num("grip_low");
    if (low && !tired) g.happened("grip_low", "");
    tired = low;
    Side w = side(g, b.position, 0.08f, b.position.y + 0.1f, b.position.y + height);
    for (int i = 0; w.found && i < 64; i++) {
      Side u = side(g, b.position, 0.08f, w.top + 0.01f, w.top + 0.02f);
      if (!u.found || u.top <= w.top) break;
      w.top = u.top;
    }
    bool can = in.grab && w.found && grip > 0 && (move.empty() || move == "grip");
    if (move != "grip" && can && (floor ? in.up > 0.1f : v.y <= 0.5f)) move = "grip", g.happened("grip", "");
    if (move == "grip" && !can) move = "";
    if (move == "grip") {
      wall_n = w.n, wall_t = num("wall_grace");
      if (pressed && glm::dot(in.dir, w.n) > 0.3f) move = "";
      else if (pressed) {
        v = glm::vec3(0, jump_v(num("ground_height")), 0), grip = std::max(0.0f, grip - num("grip_jump")), move = "", buffer = 0, cut = true, held_wall = true;
        g.sfx("jump"), g.happened("climb_jump", "");
      } else if (in.up > 0.1f && w.top < b.position.y + height * 0.6f) {
        v = -w.n * num("grip_hop_push"), v.y = jump_v(w.top - b.position.y + num("grip_hop")), move = "", held_wall = true;
        g.sfx("climb"), g.happened("grip_hop", "");
      } else {
        grip = std::max(0.0f, grip - (in.up > 0.1f ? num("grip_up_cost") : num("grip_cost")) * dt);
        b.position -= w.n * (w.dist - R - 0.02f);
        v = glm::vec3(0), v.y = in.up > 0.1f ? num("climb_up") : in.up < -0.1f ? -num("climb_down") : 0.0f, held_wall = true;
      }
    }
  }
  if (move == "dream") v = dash_dir * num("dash_speed");
  if (move == "dash") {
    if (move_t > 0) v = dash_dir * num("dash_speed");
    else move = "", v.x *= num("dash_keep"), v.z *= num("dash_keep"), v.y *= aim ? num("dash_keep") : 1.0f;
  }
  glm::vec3 hv(v.x, 0, v.z);
  float hs = glm::length(hv);
  if (floor && move != "dash" && move != "dream" && move != "grip") { // crouch and slide
    bool room = clear(g, b.position, b.position.y + num("crouch_height"), b.position.y + H);
    if (on("slide") && crouch_pressed && hs >= num("slide_min") && move != "slide") {
      move = "slide", move_t = num("slide_time");
      v = (hs > 0.1f ? hv / hs : face) * std::max(hs, num("slide_speed"));
      g.sfx("dash"), g.happened("slide", "");
    } else if (move == "slide" && (move_t > 0 && hs > 1 && in.crouch)) {
    } else move = (in.crouch && on("crouch")) || ((move == "crouch" || move == "slide") && !room) ? "crouch" : "";
  } else if (move == "crouch" || move == "slide") move = "";
  if (on("pound") && !floor && crouch_pressed && move != "pound" && move != "dash") move = "pound", move_t = num("pound_hang"), g.sfx("swing");
  if (move == "pound") v = glm::vec3(0, move_t > 0 ? 0 : -num("pound_speed"), 0);

  if (move != "dash" && move != "pound" && move != "feather" && move != "dream" && !held_wall) {
    hv = glm::vec3(v.x, 0, v.z);
    if (move == "slide") hv = move_toward(hv, glm::vec3(0), num("slide_friction") * dt);
    else {
      float top = speed * (in.run && native_run && on("run") ? num("run") : 1.0f) * (move == "crouch" ? num("crouch_speed") : 1.0f);
      glm::vec3 target = in.dir * top;
      bool push = glm::length(in.dir) > 0.05f;
      float rate = floor ? (push && glm::dot(hv, target) >= 0 ? num("accel") * (1 - num("accel_fade") * std::min(1.0f, glm::length(hv) / std::max(top, 0.1f))) : num("friction"))
                         : AirControl::rate(g.rec, push, push ? num("air_accel") : num("air_friction"));
      hv = floor && run.instant ? target : move_toward(hv, target, rate * dt);
    }
    v.x = hv.x, v.z = hv.z;
    v.y -= gravity * (v.y < 0 ? num("fall") : 1.0f) * dt;
    if (!floor && wall_t > 0 && on("wall_slide") && v.y < 0 && glm::dot(in.dir, -wall_n) > 0.3f) v.y = std::max(v.y, -num("wall_slide"));
    v.y = std::max(v.y, -num("max_fall"));
  }

  if ((pressed || buffer > 0) && move != "pound" && move != "dream" && !held_wall) { // immediate input also works when buffering is disabled
    bool done = true;
    if ((floor || coyote > 0) && num("ground_height") <= 0) done = false;
    else if (floor || coyote > 0) {
      chain = on("chain") && chain_t > 0 && glm::length(glm::vec2(v.x, v.z)) >= num("chain_speed") ? std::min(chain + 1, 2) : 0;
      const json& ch = p.value("chain_heights", json::array());
      v.y = jump_v(num("ground_height") * (chain < (int)ch.size() && ch[chain].is_number() ? ch[chain].get<float>() : 1.0f));
      v += carry; // off a moving platform with its speed
      if (chain == 2) g.happened("triple_jump", "");
    } else if (on("wall_jump") && wall_t > 0) {
      glm::vec3 along = hv - wall_n * glm::dot(hv, wall_n);
      v = along * 0.5f + wall_n * num("wall_push"), v.y = jump_v(num("wall_height")), wall_t = 0;
      g.happened("wall_jump", "");
    } else if (AirJump::spend(air_jumps, num("jumps") - 1)) {
      v.y = jump_v(p.contains("air_jump_height") ? num("air_jump_height") : num("height") * num("air_height"));
      if (glm::length(in.dir) > 0.1f) v = glm::vec3(0, v.y, 0) + in.dir * std::max(glm::length(hv), speed * 0.8f); // turns to the stick
      g.happened(air_jumps == 1 ? "double_jump" : "triple_jump", "");
    } else done = false;
    if (done) {
      buffer = coyote = 0, cut = true;
      if (move == "crouch" || move == "slide") move = "";
      g.sfx("jump");
    }
  }
  if (cut && !in.held && v.y > 0) v.y *= num("cut"), cut = false; // let go early: a lower jump
  if (v.y <= 0) cut = false;
  const glm::vec3 wind = plane(ClimbParts::wind(g, *this, b.position));
  b.velocity = plane(v) + wind;
  float fell = v.y;
  ClimbParts::before_move(g, *this);
  g.move_and_slide(dt);
  ClimbParts::unwind(b.velocity, wind);
  ClimbParts::touch(g, *this, dt);
  ClimbParts::rooms(g, *this);
  if (dead_t > 0) return finish();

  glm::vec3 at = b.position;
  if (!b.on_floor) { // a box side touched in the air: a wall to kick off, maybe an edge to catch
    Side s = side(g, at, 0.06f, at.y + 0.1f, at.y + height);
    if (s.found) {
      wall_n = s.n, wall_t = num("wall_grace");
      float over = s.top - at.y;
      if (on("ledge") && fell <= 0 && ledge_cd <= 0 && move != "pound" && move != "dash" && glm::dot(in.dir, -s.n) > 0.4f && over >= num("ledge_min") && over <= num("ledge_max") &&
          clear(g, s.at - s.n * (R + 0.1f), s.top + 0.05f, s.top + H)) {
        move = "ledge", hang_t = 0, edge = s.at;
        b.position.y = s.top - num("hang"), b.velocity = glm::vec3(0);
        g.sfx("climb"), g.happened("ledge", "");
      }
    }
  }
  if (on("stomp") && g.arena && fell < 0 && move != "ledge") // on a creature's head
    for (auto& c : g.arena->mobs.live) {
      if (c->mode == "dead") continue;
      float r = c->k()["r"].get<float>(), h = c->k()["h"].get<float>();
      if (glm::length(glm::vec2(c->p.x - at.x, c->p.z - at.z)) < r + R * 0.8f && at.y >= c->p.y + h * 0.4f && at.y <= c->p.y + h + 0.3f) {
        g.arena->mobs.hurt(c, num("stomp_damage"), at, false);
        b.position.y = std::max(at.y, (float)c->p.y + h), b.velocity.y = jump_v(in.held ? num("stomp_high") : num("stomp_bounce")), b.on_floor = false;
        if (move == "pound") move = "";
        air_jumps = air_dashes = 0;
        g.sfx("hit_heavy"), g.happened("stomp", c->name);
        break;
      }
    }
  if (b.on_floor && !floor) { // landed
    chain_t = num("chain_window");
    if (move == "pound") {
      move = "";
      if (g.arena)
        for (auto& c : g.arena->mobs.live)
          if (c->mode != "dead" && glm::distance(c->p, at) < num("pound_radius")) g.arena->mobs.hurt(c, num("pound_damage"), at);
      g.sfx("hit_heavy"), g.happened("pound", "");
    }
  }
  if (b.on_floor && g.pieces) // a spring pad under the feet
    for (auto& pc : g.pieces->list) {
      if (pc.is != "spring" || pc.solid < 0) continue;
      const Solid& s = g.level.solids[pc.solid];
      glm::vec3 l = rotated_y(at - s.centre, -s.yaw);
      if (fabsf(at.y - (s.centre.y + s.size.y * 0.5f)) < 0.08f && fabsf(l.x) < s.size.x * 0.5f + R * 0.5f && fabsf(l.z) < s.size.z * 0.5f + R * 0.5f) {
        b.velocity.y = jump_v(pc.d.value("bounce", num("spring"))), b.on_floor = false, cut = false, air_jumps = 0;
        g.sfx("jump"), g.happened("spring", pc.id);
        break;
      }
    }
  return finish();
}

json plat_achievements(const json& rec, json list) {
  if (!rec.is_object() || !rec.contains("platformer") || !rec["platformer"].is_object() || !list.is_array()) return list;
  std::shared_ptr<Plat> p = Plat::make(rec);
  if (!p) return list;
  for (const json& e : defaults().value("achievements", json::array()))
    if (p->num(e.value("needs", "").c_str()) > e.value("over", 0.0f)) {
      json a = e;
      a.erase("needs"), a.erase("over");
      list.push_back(a);
    }
  return list;
}
