// Base flight_mover (flight.h). Arcade flight in our own words: the craft keeps a heading (yaw), a nose angle (pitch)
// and a bank (roll); a plane's speed runs along its nose, pushed by thrust x throttle and held back by drag x speed^2
// and by gravity on a climb; lift is (speed / stall)^2 up to 1, and what lift is missing turns into a sink (and a
// nose that drops), so a slow plane mushes down instead of falling out of the sky; banking turns it. A hover craft's
// lift holds it and tilting gives a push along the tilt; a space craft just adds thrust to its velocity. One step costs
// a few floor looks (the bot: five more); nothing here runs on the render thread except the camera and the drawing.
#include "flight.h"
#include "game.h"
#include "gdmath.h"
#include "ps1.h"
#include "sandbox.h"
#include "ui_kit.h"
#include <algorithm>
#include <cmath>
#include <SDL3/SDL_scancode.h>
#include <glm/gtc/matrix_transform.hpp>
using nlohmann::json;
using namespace gd;

static const glm::vec3 UPV(0, 1, 0);
static const float DEG = PI / 180;
static bool no_point(glm::vec3 p) { return p.x >= INF * 0.5f; }

glm::vec3 Ride::nose() const { return forward_at(yaw) * cosf(pitch) + UPV * sinf(pitch); }

static void crash(Ride& v, const char* why) {
  v.crashed = true, v.crash_t = v.num("crash_reset", 3), v.vel = glm::vec3(0), v.sink = 0;
  v.events.push_back({"crashed", v.kind});
  (void)why;
}

void fly_step(Ride& v, float dt, const RideIn& in, const RideEnv& env) {
  v.events.clear();
  v.bumped = false;
  v.prev = v.pos, v.prev_yaw = v.yaw, v.prev_cam = v.cam_yaw, v.t += dt;
  if (v.crashed) { // a wreck a while, then back at the start, upright and fuelled
    v.vel = glm::vec3(0);
    if ((v.crash_t -= dt) <= 0) {
      v.pos = v.prev = v.home, v.yaw = v.prev_yaw = v.cam_yaw = v.prev_cam = v.home_yaw;
      v.pitch = v.roll = v.thr = v.sink = v.air = 0, v.crashed = false, v.ground = true, v.fuel = 1;
    }
    return;
  }
  std::string mode = v.spec.value("fly", "plane");
  float g = v.num("gravity", mode == "space" ? 0.0f : 9.8f), fuel_s = v.num("fuel");
  bool power = fuel_s <= 0 || v.fuel > 0;
  auto burn = [&](float share) { if (fuel_s > 0) v.fuel = std::max(0.0f, v.fuel - fabsf(share) * dt / fuel_s); };
  // a control angle: held, it moves at rate up to max; let go, it eases back at `back` per s (0: it stays)
  auto stick = [&](float& a, float push, float rate, float max, float back) {
    if (fabsf(push) > 1e-3f) a = std::clamp(a + push * rate * dt, -max, max);
    else a = move_toward(a, 0, back * dt);
  };
  float roll_rate = v.num("roll_rate", 120) * DEG, pitch_rate = v.num("pitch_rate", 50) * DEG, yaw_rate = v.num("yaw_rate", 30) * DEG;
  float level = v.num("assist", 1) > 0 ? v.num("level_rate", 60) * DEG : 0.0f;
  glm::vec3 vel = v.vel, f = forward_at(v.yaw), right = rotated_y({1, 0, 0}, v.yaw);
  bool lifting = false; // leaving the floor this step (else the floor is followed)
  if (mode == "plane" || mode == "glide") {
    float stall = v.num("stall", 18), top = v.num("top", 60), thrust = mode == "plane" ? v.num("thrust", 14) : 0.0f;
    float k = v.num("drag", thrust > 0 ? thrust / (top * top) : 0.002f);
    if (mode == "plane") v.thr = std::clamp(v.thr + in.throttle * v.num("thr_rate", 0.6f) * dt, 0.0f, 1.0f);
    float sp = glm::length(vel - UPV * v.sink), push = power ? v.thr * thrust * (in.boost ? v.num("boost", 1.4f) : 1.0f) : 0.0f;
    if (mode == "plane") burn(v.thr * (in.boost ? 2.0f : 1.0f));
    sp += (push - k * sp * sp - g * sinf(v.pitch)) * dt;
    float L = std::min(1.0f, sp * sp / (stall * stall));
    if (v.ground) {
      v.roll = move_toward(v.roll, 0, roll_rate * dt), v.sink = 0;
      if (in.throttle < -0.05f && v.thr <= 0) sp = move_toward(sp, 0, v.num("brake", 6) * dt); // wheel brakes once the throttle is shut
      sp = std::max(0.0f, move_toward(sp, 0, v.num("roll_drag", 0.4f) * dt));
      v.yaw -= in.steer * v.num("taxi_turn", 40) * DEG * std::min(1.0f, sp / 4) * dt;
      // the take-off: back on the stick once over the stall speed lifts the nose to "rotate" degrees; else it rests on its wheels
      v.pitch = sp > stall && in.pitch > 0.05f ? std::min(v.pitch + pitch_rate * 0.5f * dt, v.num("rotate", 12) * DEG) : move_toward(v.pitch, 0, pitch_rate * dt);
      bool launch = mode == "glide" && in.jump && v.num("launch") > 0;
      if (launch) sp = std::max(sp, v.num("launch")), v.pitch = v.num("launch_pitch", 25) * DEG; // a winch or a leap
      lifting = L > 0.98f && v.pitch > 0.01f && (in.pitch > 0.05f || launch); // only on purpose: a landing stays down
    } else {
      stick(v.pitch, in.pitch * (0.3f + 0.7f * L), pitch_rate, v.num("max_pitch", 70) * DEG, level * 0.5f * L); // assist: a let-go nose eases back to level flight
      v.pitch = std::max(-v.num("max_pitch", 70) * DEG, v.pitch - (1 - L) * v.num("stall_drop", 40) * DEG * dt); // a stall: the nose falls
      stick(v.roll, in.roll, roll_rate, v.num("max_roll", 80) * DEG, level);
      v.yaw -= (sinf(v.roll) * v.num("turn", 0.9f) * L + in.steer * yaw_rate) * dt; // bank to turn, and the rudder
      v.sink = (v.sink - g * (1 - L) * dt) * expf(-v.num("sink_damp", 2) * L * dt);
    }
    vel = v.nose() * sp + UPV * v.sink;
  } else if (mode == "hover") {
    float tilt = v.num("tilt", 20) * DEG, top = v.num("top", 20), rate = v.num("tilt_rate", 60) * DEG;
    bool down = v.ground && in.lift <= 0.05f; // resting: no tilting on the floor
    v.yaw -= in.steer * yaw_rate * dt;
    v.pitch = move_toward(v.pitch, down ? 0.0f : -in.throttle * tilt, rate * dt), v.roll = move_toward(v.roll, down ? 0.0f : in.roll * tilt, rate * dt);
    glm::vec3 h(vel.x, 0, vel.z);
    if (power && !down) h += (f * -tanf(v.pitch) + right * tanf(v.roll)) * g * dt; // tilting the lift pushes it along
    h -= h * std::min(1.0f, (down ? 6.0f : g * tanf(tilt) / top) * dt);             // air drag sets the top speed; the floor stops it
    float vy = power ? move_toward(vel.y, in.lift * v.num("climb", 6), v.num("climb_acc", 8) * dt) : vel.y - g * dt;
    if (!down) burn(0.5f + 0.5f * fabsf(in.lift));
    if (down) vy = std::min(vy, 0.0f);
    vel = h + UPV * vy, lifting = vy > 0.01f;
  } else if (mode == "space") {
    stick(v.pitch, in.pitch, pitch_rate, 85 * DEG, 0); // shortcut: yaw and pitch are world angles (no loops past 85 degrees), roll only shows; a quaternion attitude if a game needs loops
    v.yaw -= in.steer * yaw_rate * dt;
    stick(v.roll, in.roll, roll_rate, PI, level);
    bool boost = in.boost && power;
    float thrust = v.num("thrust", 12) * (boost ? v.num("boost", 2.5f) : 1.0f);
    if (power) vel += (v.nose() * in.throttle + UPV * in.lift * 0.5f) * thrust * dt, burn(fabsf(in.throttle) * (boost ? 2.0f : 1.0f) + fabsf(in.lift) * 0.5f);
    vel.y -= g * dt;
    vel *= expf(-v.num("damping", 0) * dt);
    float cap = boost ? v.num("boost_top", 60) : v.num("top", 30), sp = glm::length(vel);
    if (sp > cap) vel *= std::max(cap, std::min(sp, glm::length(v.vel)) - v.num("over_drag", 10) * dt) / sp; // held at the top; over it once a boost ends: eases back
    if (v.ground) vel.x *= expf(-4 * dt), vel.z *= expf(-4 * dt);
    lifting = vel.y > 0.01f;
  } else { // jetpack: the walking body with a thrust
    v.yaw -= in.steer * v.num("turn", 150) * DEG * dt;
    glm::vec3 h(vel.x, 0, vel.z), want = f * in.throttle * (v.ground ? v.num("walk", 5) : v.num("fly_speed", 8));
    h = move_toward(h, want, v.num("accel", 20) * (v.ground ? 1.0f : v.num("air_control", 0.5f)) * dt);
    float vy = vel.y - g * dt;
    if (in.lift > 0.05f && power) vy += v.num("thrust", 16) * in.lift * dt, burn(in.lift);
    vel = h + UPV * vy, lifting = vy > 0.01f, v.pitch = v.roll = 0;
  }
  if (v.ground && fuel_s > 0 && v.num("refuel") > 0) v.fuel = std::min(1.0f, v.fuel + dt / v.num("refuel"));
  glm::vec3 next = v.pos + vel * dt;
  if (!v.ground && v.spec.contains("updrafts")) // rising air carries what is in it
    for (auto& u : v.spec["updrafts"])
      if (u.size() >= 4 && glm::length(glm::vec2(next.x - u[0].get<float>(), next.z - u[1].get<float>())) < u[2].get<float>()) next.y += u[3].get<float>() * dt;
  float r = v.num("radius", 1), up = v.num("step_up", 0.35f);
  if (env.push) {
    glm::vec2 sh = env.push(glm::vec3(next.x, v.pos.y + up, next.z), r);
    if (glm::length(sh) > 1e-6f) {
      glm::vec3 n = normalized(glm::vec3(sh.x, 0, sh.y));
      float into = glm::dot(vel, n);
      if (-into > v.num("crash_speed", 15)) { v.pos += glm::vec3(sh.x, 0, sh.y); return crash(v, "wall"); }
      next.x += sh.x, next.z += sh.y, v.bumped = true;
      if (into < 0) vel -= n * into; // slides along it
      if (mode == "plane" || mode == "glide") v.sink = 0;
    }
  }
  float h = env.ground ? env.ground(next.x, next.z, v.pos.y + up) : 0.0f;
  float hold = 0.04f + glm::length(glm::vec2(vel.x, vel.z)) * dt * tanf(14 * DEG); // the floor is followed down this much a step
  if (next.y <= h || (v.ground && !lifting && next.y - h < hold)) {
    if (!v.ground) { // touching down: soft enough, level enough?
      if (-vel.y > v.num("crash_vy", 6) || (-vel.y > 1.5f && (v.pitch < -v.num("crash_pitch", 15) * DEG || fabsf(v.roll) > v.num("crash_roll", 25) * DEG))) { v.pos.y = h; return crash(v, "floor"); } // nose down or banked counts only in a real drop
      if (v.air > 1) v.events.push_back({"touched_down", v.kind});
      v.ground = true, v.air = 0, v.sink = 0;
    }
    next.y = h, vel.y = 0;
  } else {
    if (v.ground) v.events.push_back({"took_off", v.kind}), v.air = 0;
    v.ground = false, v.air += dt;
  }
  v.agl = h < -1e8f ? next.y : next.y - h;
  float d = glm::length(glm::vec2(next.x - v.pos.x, next.z - v.pos.z));
  if (floorf((v.driven + d) / 100) > floorf(v.driven / 100)) v.events.push_back({"drove", v.kind}); // each 100 m
  v.driven += d;
  v.cam_yaw = lerp_angle(v.cam_yaw, v.yaw, std::min(1.0f, 3.0f * dt));
  v.pos = next, v.vel = vel;
}

RideIn fly_human(const Game& g, const Ride& v) {
  RideIn in;
  if (!g.keys || g.typing) return in;
  auto k = [&](int a) { return (float)(g.keys[a] != 0); };
  in.throttle = k(SDL_SCANCODE_W) - k(SDL_SCANCODE_S);
  in.steer = k(SDL_SCANCODE_D) - k(SDL_SCANCODE_A);
  in.pitch = k(SDL_SCANCODE_DOWN) - k(SDL_SCANCODE_UP); // back on the stick: nose up
  in.roll = k(SDL_SCANCODE_RIGHT) - k(SDL_SCANCODE_LEFT);
  in.lift = k(SDL_SCANCODE_SPACE) - std::max(k(SDL_SCANCODE_LCTRL), k(SDL_SCANCODE_RCTRL));
  in.jump = g.keys[SDL_SCANCODE_SPACE];
  in.boost = k(SDL_SCANCODE_LSHIFT) + k(SDL_SCANCODE_RSHIFT) > 0;
  (void)v;
  return in;
}

// The auto-player at the controls: points at `to` (the next ring), keeps clear of what is ahead, and with nothing
// left lands: wings level, a shallow sink, a flare near the floor, then the brakes.
RideIn fly_bot(const Ride& v, glm::vec3 to, const RideEnv& env) {
  RideIn in;
  std::string mode = v.spec.value("fly", "plane");
  bool land = no_point(to);
  auto floor_at = [&](glm::vec3 p) { float h = env.ground ? env.ground(p.x, p.z, 1e9f) : 0.0f; return h < -1e8f ? 0.0f : h; };
  glm::vec3 f = forward_at(v.yaw), right = rotated_y({1, 0, 0}, v.yaw), d = land ? f * 100.0f : to - v.pos;
  float sp = glm::length(v.vel), err = angle_difference(v.yaw, atan2f(-d.x, -d.z)), hd = glm::length(glm::vec2(d.x, d.z)); // err > 0: to the left
  float ahead = 0, clear = v.num("bot_clear", 15);
  for (float s : {0.0f, 1.0f, 2.0f, 3.0f}) ahead = std::max(ahead, floor_at(v.pos + f * std::max(sp, 5.0f) * s));
  float high = v.pos.y - ahead;
  if (mode == "plane" || mode == "glide") {
    float stall = v.num("stall", 18), want_roll = 0, want_pitch = 0, want_thr = 0;
    if (v.ground) {
      if (land) return in.throttle = -1, in; // rolled out: throttle shut, brakes on
      in.throttle = 1, in.jump = true, in.steer = std::clamp(-err * 2.0f, -1.0f, 1.0f) * (sp < 10 ? 1.0f : 0.0f);
      in.pitch = sp > stall * 1.1f ? 1.0f : 0.0f;
      return in;
    }
    if (!land) {
      want_roll = std::clamp(-err * 1.6f, -1.0f, 1.0f) * v.num("bot_bank", 50) * DEG;
      want_pitch = std::clamp(atan2f(d.y, std::max(hd, 1.0f)), -20 * DEG, 25 * DEG);
      if (high < clear) want_pitch = std::max(want_pitch, 12 * DEG); // too low over what is ahead: climb
      want_thr = sp < stall * 1.5f ? 1.0f : 0.75f;
    } else {
      float vy = high > 6 ? -std::min(4.0f, high * 0.15f + 1) : -0.7f;
      want_pitch = asinf(std::clamp((vy - v.sink) / std::max(sp, 1.0f), -0.4f, 0.4f));
      want_thr = high < 1.5f ? 0.0f : sp < stall * 1.3f ? 0.8f : 0.2f;
    }
    in.roll = std::clamp((want_roll - v.roll) * 3, -1.0f, 1.0f);
    in.pitch = std::clamp((want_pitch - v.pitch) * 4, -1.0f, 1.0f);
    in.throttle = std::clamp((want_thr - v.thr) * 4, -1.0f, 1.0f);
  } else if (mode == "hover") {
    float vf = glm::dot(v.vel, f);
    if (land) return in.lift = high > 3 ? -1.0f : -0.4f, in.throttle = std::clamp(-vf * 0.3f, -1.0f, 1.0f), in;
    in.lift = std::clamp((std::max(to.y, ahead + clear * 0.5f) - v.pos.y) * 0.4f, -1.0f, 1.0f);
    in.steer = std::clamp(-err * 2.0f, -1.0f, 1.0f);
    in.throttle = std::clamp(((fabsf(err) < 0.5f ? std::clamp(hd * 0.4f, 4.0f, v.num("top", 20)) : 0.0f) - vf) * 0.3f, -1.0f, 1.0f); // never slower than 4 m/s: on through the ring
    in.roll = std::clamp(-glm::dot(v.vel, right) * 0.3f, -1.0f, 1.0f); // lean against a sideways drift
    if (v.ground) in.throttle = in.roll = 0, in.lift = 1;
  } else if (mode == "space") {
    glm::vec3 want = normalized(d) * std::min(v.num("top", 30), glm::length(d) * 0.5f + 3);
    if (land) { // stop over the floor first, then down on the lift with the nose level
      if (glm::length(glm::vec2(v.vel.x, v.vel.z)) > 1) want = glm::vec3(0, v.vel.y, 0);
      else return in.pitch = std::clamp(-v.pitch * 3, -1.0f, 1.0f), in.lift = std::clamp(((high > 5 ? -3.0f : -0.8f) - v.vel.y) * 0.5f, -1.0f, 1.0f), in;
    }
    if (!land && high < clear * 0.5f) want.y = std::max(want.y, 3.0f);
    glm::vec3 fix = want - v.vel;
    if (glm::length(fix) < 0.5f) return in; // on its way: coast
    glm::vec3 dir = normalized(fix);
    in.steer = std::clamp(-angle_difference(v.yaw, atan2f(-dir.x, -dir.z)) * 3.0f, -1.0f, 1.0f);
    in.pitch = std::clamp((asinf(std::clamp(dir.y, -1.0f, 1.0f)) - v.pitch) * 3, -1.0f, 1.0f);
    in.throttle = glm::dot(v.nose(), dir) > 0.9f ? std::min(1.0f, glm::length(fix) * 0.3f) : 0.0f;
    in.lift = std::clamp(fix.y * 0.3f, -1.0f, 1.0f);
  } else { // jetpack
    in.steer = std::clamp(-err * 2.0f, -1.0f, 1.0f);
    in.throttle = land ? 0.0f : fabsf(err) < 0.6f ? 1.0f : 0.3f;
    bool climb = !land && v.pos.y < std::max(to.y, ahead + 2) && v.fuel > 0.1f;
    in.lift = climb || (v.vel.y < -v.num("bot_fall", 5) && !v.ground) ? 1.0f : 0.0f; // and a burst to slow a fall
  }
  return in;
}

glm::vec3 fly_target(const Rides& R, const Ride& v) {
  if (R.ring < (int)R.rings.size()) return glm::vec3(R.rings[R.ring]);
  if (!R.touched && v.ground && !R.rings.empty()) return v.pos + v.nose() * 400.0f + UPV * 40.0f; // never landed: a circuit, then down
  return glm::vec3(INF);
}

void fly_rings_setup(Rides& R, const RideEnv& e) {
  R.rings.clear(), R.ring_n.clear(), R.ring = 0, R.touched = false;
  if (!R.ring_spec.is_array()) return;
  glm::vec3 last(0);
  for (const Ride& v : R.list)
    if (v.flies()) { last = v.pos; break; }
  for (auto& s : R.ring_spec) {
    json at = s.value("at", json::array({0, 0}));
    float x = at.size() > 0 ? at[0].get<float>() : 0, z = at.size() > 1 ? at[at.size() - 1].get<float>() : 0, y = e.ground ? e.ground(x, z, 1e9f) : 0.0f;
    glm::vec3 p(x, (y < -1e8f ? 0.0f : y) + s.value("up", 25.0f), z);
    R.rings.push_back(glm::vec4(p, s.value("r", 8.0f)));
    R.ring_n.push_back(s.contains("yaw") ? forward_at(glm::radians(s["yaw"].get<float>())) : normalized(p - last));
    last = p;
  }
}

bool fly_pass(Rides& R, const Ride& v) { // the step's line crosses the ring's disc
  if (R.ring >= (int)R.rings.size()) return false;
  glm::vec3 c(R.rings[R.ring]), n = R.ring_n[R.ring];
  float a = glm::dot(v.prev - c, n), b = glm::dot(v.pos - c, n);
  if ((a > 0) == (b > 0) || a == b) return false;
  if (glm::distance(glm::mix(v.prev, v.pos, a / (a - b)), c) > R.rings[R.ring].w) return false;
  return ++R.ring, true;
}

bool fly_aim(const std::string& a) {
  for (const char* k : {"/ev/took_off", "/ev/ring", "/ev/touched_down"})
    if (a.rfind(k, 0) == 0) return true;
  return false;
}

std::string fly_hint(const Ride& v) {
  std::string m = v.spec.value("fly", "plane");
  if (m == "jetpack") return "E: OFF  SPACE: THRUST";
  if (m == "hover") return "E: OUT  SPACE/CTRL: UP/DOWN  W/S: TILT  C: VIEW";
  if (m == "glide") return "E: OUT  SPACE: LAUNCH  ARROWS: PITCH, ROLL  C: VIEW";
  return "E: OUT  W/S: THROTTLE  ARROWS: PITCH, ROLL  A/D: YAW  C: VIEW";
}

std::string fly_plan(const Game& g, const Rides& R, const std::string& how) {
  const Ride& v = R.list[R.riding];
  char b[240];
  int kmh = (int)roundf(glm::length(v.vel) * 3.6f), up = (int)roundf(v.agl), n = (int)R.rings.size();
  std::string verb = v.spec.value("verb", "fly"), doing;
  if (v.crashed) doing = "crashed: wait to start again";
  else if (R.ring < n) {
    glm::vec3 c(R.rings[R.ring]);
    snprintf(b, sizeof b, "%sfly through ring %d of %d, %d m ahead", v.ground ? "take off, then " : "", R.ring + 1, n, (int)glm::distance(c, v.pos));
    doing = b;
  } else if (!v.ground) doing = "line up and land: wings level, a shallow sink, flare near the floor";
  else if (!R.touched && n > 0) doing = "take off for a circuit, then land";
  else doing = n > 0 || !g.ai ? "landed: brakes on" : how;
  snprintf(b, sizeof b, "%s the %s (%d km/h, %d m up, throttle %d%%%s), ", verb.c_str(), v.kind.c_str(), kmh, up, (int)roundf(v.thr * 100),
           v.num("fuel") > 0 ? (", fuel " + std::to_string((int)roundf(v.fuel * 100)) + "%").c_str() : "");
  return b + doing;
}

glm::mat4 fly_camera(const Game& g, const Rides& R, float s) {
  const Ride& v = R.list[R.riding];
  glm::vec3 p = g.player.position;
  float yaw = lerp_angle(v.prev_yaw, v.yaw, s);
  if (R.cockpit) { // in the seat, turned and banked with the craft
    glm::mat4 m = glm::rotate(glm::rotate(glm::rotate(glm::translate(glm::mat4(1), p), yaw, UPV), v.pitch, {1, 0, 0}), -v.roll, {0, 0, 1});
    return glm::translate(m, v3(v.spec.value("cockpit", json{0, 1.2, -0.4})));
  }
  float cy = lerp_angle(v.prev_cam, v.cam_yaw, s);
  json c = v.spec.value("cam", json{10, 3});
  glm::vec3 back = -(forward_at(cy) * cosf(v.pitch * 0.6f) + UPV * sinf(v.pitch * 0.6f)); // follows the nose part way up and down
  const CameraView* selected = R.view();
  const float distance = selected && std::isfinite(selected->distance) ? selected->distance : c[0].get<float>();
  const float height = selected && std::isfinite(selected->height) ? selected->height : c[1].get<float>();
  const glm::vec3 right(cosf(cy), 0, -sinf(cy));
  glm::vec3 eye = p + back * distance + UPV * height + right * (selected ? selected->side : 0);
  return glm::inverse(glm::lookAt(eye, p + UPV * 1.0f - back * 4.0f, UPV));
}

void fly_draw(const Rides& R) {
  if (R.rings.empty()) return;
  static GLuint white = 0;
  if (!white) {
    uint8_t px[4] = {255, 255, 255, 255};
    white = texture_create(px, 1, 1);
  }
  Material m;
  m.tex = white, m.unsnapped = true;
  for (int i = R.ring; i < (int)R.rings.size(); i++) { // passed rings are gone; the next one gold, the rest white
    glm::vec3 c(R.rings[i]), n = R.ring_n[i], side = normalized(glm::cross(fabsf(n.y) < 0.99f ? UPV : glm::vec3(1, 0, 0), n)), up = glm::cross(n, side);
    float r = R.rings[i].w, seg = 2 * PI * r / 16 * 1.1f;
    m.tint = hex_colour(i == R.ring ? "#ffd040" : "#e8eef4");
    for (int k = 0; k < 16; k++) {
      float a = k * 2 * PI / 16;
      glm::vec3 at = c + (side * cosf(a) + up * sinf(a)) * r, along = -side * sinf(a) + up * cosf(a);
      ps1_draw(godot_mesh(false, 0), m, glm::scale(looking_at(at, along, n), {0.35f, 0.35f, seg}));
    }
  }
}

bool fly_gun(const Game& g, glm::vec3& from, glm::vec3& dir) {
  if (!g.rides || g.rides->riding < 0) return false;
  const Ride& v = g.rides->list[g.rides->riding];
  if (!v.flies() || !v.spec.value("guns", false)) return false;
  dir = v.nose(), from = v.pos + UPV * v.num("gun_up", 0.5f) + dir * (v.num("radius", 1) + 0.5f);
  return true;
}

std::optional<RideSpeedReadout> Rides::speedometer(const Game& g) const {
  if (riding < 0 || riding >= (int)list.size()) return std::nullopt;
  const auto spec = g.rec.find("speedometer");
  if (spec == g.rec.end() || !spec->is_object()) return std::nullopt;
  const auto& ride = list[riding];
  const auto source = spec->value("source", "ground");
  if ((source == "air" && !ride.flies()) || (source == "ground" && ride.flies())) return std::nullopt;
  const auto unit = spec->value("unit", "km/h");
  RideSpeedReadout result;
  result.unit = unit == "kt" ? "KT" : unit == "mph" ? "MPH" : unit == "m/s" ? "M/S" : "KM/H";
  const float multiplier = unit == "kt" ? 1.9438445f : unit == "mph" ? 2.2369363f : unit == "m/s" ? 1.0f : 3.6f;
  const float meters_per_second = ride.flies() ? glm::length(ride.vel) : glm::length(glm::vec2(ride.vel.x, ride.vel.z));
  result.speed = (int)std::lround(std::clamp(meters_per_second * multiplier, 0.0f, 9999.0f));
  result.limit = std::clamp(spec->value("limit", -1), -1, 999);
  for (const auto& zone : spec->value("zones", json::array())) {
    if (!zone.is_object()) continue;
    const auto bounds = zone.value("bounds", json::array());
    if (!bounds.is_array() || bounds.size() != 4 ||
        !std::all_of(bounds.begin(), bounds.end(), [](const auto& x) { return x.is_number(); })) continue;
    if (ride.pos.x >= bounds[0].get<float>() && ride.pos.z >= bounds[1].get<float>() &&
        ride.pos.x <= bounds[2].get<float>() && ride.pos.z <= bounds[3].get<float>()) {
      result.limit = std::clamp(zone.value("limit", result.limit), -1, 999);
      break;
    }
  }
  if (spec->value("revs", false) && !ride.flies()) {
    const auto gears = ride.spec.value("gears", json::array({1.0}));
    const int index = std::clamp(ride.gear - 1, 0, std::max(0, (int)gears.size() - 1));
    const float share = gears.is_array() && !gears.empty() && gears[index].is_number() ? gears[index].get<float>() : 1.0f;
    const float ratio = std::clamp(std::abs(ride.forward_speed()) / std::max(1.0f, share * ride.num("top", 20)), 0.0f, 1.0f);
    result.revs = 0.12f + ratio * 0.88f;
  }
  return result;
}

void Rides::hud(const Game& g, UiCanvas& cv) const {
  if (riding < 0 || riding >= (int)list.size() || g.state != "play") return;
  const Ride& v = list[riding];
  const auto readout = speedometer(g);
  if (!v.flies()) {
    if (!readout || cv.w < 105 || cv.h < 35) return;
    const float width = 98;
    const float height = 17 + (readout->revs >= 0 ? 14 : 0) + (readout->limit >= 0 ? 12 : 0);
    const float x = cv.w - width - 4, y = std::max(4.0f, cv.h - height - 6);
    Ui::panel(cv, x, y, width, height);
    const bool over = readout->limit >= 0 && readout->speed > readout->limit;
    const glm::vec4 colour = over ? glm::vec4(1, 0.49f, 0.38f, 1) : glm::vec4(0.88f, 0.96f, 1, 1);
    const auto line = std::to_string(readout->speed) + " " + readout->unit;
    Ui::text(cv, x + 6, y + 5, line, colour);
    if (readout->limit >= 0) Ui::text(cv, x + 6, y + 16, "LIMIT " + std::to_string(readout->limit), colour);
    if (readout->revs >= 0) {
      const float line_y = y + (readout->limit >= 0 ? 28 : 16);
      const float label = Ui::text(cv, x + 6, line_y, "REV");
      Ui::bar(cv, x + 9 + label, line_y, width - 15 - label, 7, readout->revs, {0.86f, 0.59f, 0.24f, 1});
    }
    return;
  }
  const bool instrument_profile = g.rec.contains("speedometer");
  float y = cv.h - (instrument_profile ? 31.0f : 18.0f), w = (float)cv.w;
  Ui::panel(cv, 4, y, w - 8, 14);
  char b[40];
  int hdg = ((int)roundf(-glm::degrees(v.yaw)) % 360 + 360) % 360;
  float col = (w - 8) / 5;
  if (readout) {
    Ui::text(cv, 8, y + 3, "AIR " + std::to_string(readout->speed) + " " + readout->unit,
             glm::vec4(1), col >= 76 ? 8 : 6);
  } else if (!g.rec.contains("speedometer")) {
    snprintf(b, sizeof b, "SPD %d", (int)roundf(glm::length(v.vel) * 3.6f));
    Ui::text(cv, 8, y + 3, b);
  }
  snprintf(b, sizeof b, "ALT %d", (int)roundf(v.agl));
  Ui::text(cv, 8 + col, y + 3, b);
  snprintf(b, sizeof b, "HDG %03d", hdg);
  Ui::text(cv, 8 + col * 2, y + 3, b);
  const auto instrument_bar = [&](int column, const char* name, float value, glm::vec4 colour) {
    const float x = 8 + col * column;
    const float label = Ui::text(cv, x, y + 3, name);
    const float span = col - 11 - label;
    if (span > 2) Ui::bar(cv, x + label + 3, y + 3, span, 8, value, colour);
  };
  if (v.spec.value("fly", "plane") == "plane") instrument_bar(3, "THR", v.thr, {0.3f, 0.8f, 1, 1});
  if (v.num("fuel") > 0) instrument_bar(4, "FUEL", v.fuel,
                                      v.fuel < 0.2f ? glm::vec4(1, 0.3f, 0.2f, 1) : glm::vec4(1, 0.8f, 0.2f, 1));
  if (v.crashed) Ui::text(cv, 0, cv.h * 0.4f, "CRASHED", glm::vec4(1, 0.3f, 0.2f, 1), 8, 1, w);
  else if (v.agl > 1 && v.flies() && v.spec.value("fly", "plane") == "plane" && glm::length(v.vel) < v.num("stall", 18)) Ui::text(cv, 0, y - 12, "STALL", glm::vec4(1, 0.3f, 0.2f, 1), 8, 1, w);
}
