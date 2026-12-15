#include "extras_a.h"
// The vehicle mover base (vehicle.h). Arcade handling in our own words (engine/judging/technique_notes/
// vehicle_physics_and_ball.md section 3): a heading, a world velocity split each step into the part along the heading
// (throttle, brake, gears) and the part across it (dies away by grip: low grip is a slide), a bicycle turn rate whose
// lock narrows with speed, a held drift that loosens the grip and counts stages for a boost on letting go, and the
// floor followed until it falls away faster than the mover can stick to it (a jump). One step costs a few floor and
// wall looks; only the ridden vehicle and ones still rolling are stepped.
#include "vehicle.h"
#include "flight.h"
#include "physics.h"
#include "achievements.h"
#include "game.h"
#include "board.h"
#include "gdmath.h"
#include "swim.h"
#include "roads.h"
#include "extras_b.h"
#include "standin.h"
#include <SDL3/SDL_scancode.h>
#include <glm/gtc/matrix_transform.hpp>
using nlohmann::json;
using namespace gd;

static glm::vec3 right_at(float yaw) { return rotated_y({1, 0, 0}, yaw); }

// ---------- one mover ----------
float Ride::num(const char* k, float fb) const { return spec.contains(k) && spec[k].is_number() ? spec[k].get<float>() : fb; }

void Ride::setup(const json& entry, const json& kinds) {
  kind = entry.value("kind", "car");
  spec = kinds.is_object() && kinds.contains(kind) ? kinds[kind] : json::object();
  for (auto& [k, v] : entry.items())
    if (k != "at") spec[k] = v;
  if (spec.contains("stand_in")) { // standin.h: the model the kind wants, else its stand-in (at its own scale) until that is made
    std::string m = model_res(spec.value("model", ""));
    if (m.empty()) m = model_res(spec["stand_in"]), spec["scale"] = spec.value("stand_in_scale", spec.value("scale", 1.0));
    spec["model"] = m;
  }
  if (spec.value("model", "") != "") model = load_glb(spec["model"], spec.value("c", json::object()));
  json side = sidecar(spec.value("model", ""));
  std::string anim = side.is_object() ? side.value("anim", "static") : "static";
  moves = model && anim != "static" && motion.setup(model, anim, false, spec["model"], spec.value("c", json::object()));
  json at = entry.value("at", json::array({0, 0}));
  home = {at.size() > 0 ? at[0].get<float>() : 0, 0, at.size() > 1 ? at[at.size() - 1].get<float>() : 0};
  home_yaw = glm::radians(spec.value("yaw", 0.0f));
}

float Ride::forward_speed() const { return glm::dot(glm::vec3(vel.x, 0, vel.z), forward_at(yaw)); }

float Ride::top() const {
  float t = num("top", 20);
  if (boost_t > 0 || (stamina > 0 && num("stamina") > 0 && galloping)) t = std::max(t, num("boost_top", t));
  return t * (on_road ? 1.0f : num("offroad", 1)) * top_mul;
}

glm::mat4 Ride::at(glm::vec3 p, float y) const { // the model's frame: forward is the model's own +z once turned by model_yaw
  if (pitch != 0 || roll != 0) // a flight kind's nose and bank (flight.h); shortcut: not eased between steps, a prev_pitch if it shows
    return glm::rotate(glm::rotate(glm::rotate(glm::rotate(glm::translate(glm::mat4(1), p), y, {0, 1, 0}), pitch, {1, 0, 0}), -roll, {0, 0, 1}), glm::radians(num("model_yaw", 180)), {0, 1, 0});
  return glm::rotate(glm::translate(glm::mat4(1), p), y + glm::radians(num("model_yaw", 180)), {0, 1, 0});
}

void Ride::step(float dt, const RideIn& in, const RideEnv& env) {
  if (flies()) return fly_step(*this, dt, in, env); // flight kinds (flight.h)
  events.clear();
  bumped = false;
  prev = pos, prev_yaw = yaw, prev_cam = cam_yaw, t += dt;
  float g = num("gravity", 22), vy = vel.y;
  glm::vec3 v(vel.x, 0, vel.z);
  bool drifts = spec.value("drift", false);
  if (num("stamina") > 0) { // a mount's gallop: Shift while there is breath, back at half the rate
    galloping = in.boost && stamina > 0 && in.throttle > 0;
    stamina = galloping ? std::max(0.0f, stamina - dt / num("stamina")) : std::min(1.0f, stamina + dt / (2 * num("stamina")));
  }
  boost_t = std::max(0.0f, boost_t - dt);
  if (ground) {
    float vf = glm::dot(v, forward_at(yaw));
    // steering: the lock narrows with speed; the wheel moves at steer_rate; held in a drift it keeps turning in
    float lock = glm::radians(glm::mix(num("steer_lo", 34), num("steer_hi", 9), std::clamp(fabsf(vf) / num("top", 20), 0.0f, 1.0f)));
    float aim = drifting ? std::clamp(drift_dir * 0.55f + in.steer * 0.45f, -1.0f, 1.0f) : in.steer;
    steer = move_toward(steer, aim * lock, num("steer_rate", 3) * dt);
    yaw -= vf / num("wheelbase", 2.7f) * tanf(steer) * (drifting ? num("drift_turn", 1.4f) : 1.0f) * dt;
    glm::vec3 f = forward_at(yaw), r = right_at(yaw);
    vf = glm::dot(v, f);
    float vs = glm::dot(v, r), topv = top(), acc = num("accel", 9) * powf(num("gear_pull", 0.88f), (float)(gear - 1)) * top_mul;
    if (in.throttle > 0.05f) {
      if (vf < -0.5f) vf = move_toward(vf, 0, num("brake", 20) * dt);
      else if (vf < topv) vf = std::min(topv, vf + acc * (boost_t > 0 ? 3.0f : 1.0f) * in.throttle * dt);
      else vf = move_toward(vf, topv, num("drag", 2.5f) * 2 * dt); // over the top once a boost ends: eases back
    } else if (in.throttle < -0.05f) {
      if (vf > 0.5f) vf = move_toward(vf, 0, num("brake", 20) * -in.throttle * dt);
      else vf = std::max(std::min(vf, -num("reverse", 6)), vf - num("accel", 9) * 0.6f * -in.throttle * dt);
    } else vf = move_toward(vf, 0, num("drag", 2.5f) * dt);
    float vs0 = vs;
    vs *= expf(-(drifting ? num("drift_grip", 3) : num("grip", 10)) * grip_mul * dt); // grip: sliding sideways dies away
    if (drifting && vf > 0) vf = sqrtf(vf * vf + vs0 * vs0 - vs * vs) * (1 - num("drift_loss", 0.15f) * dt); // a drift keeps its momentum, bar a little
    v = f * vf + r * vs;
    int was = gear; // automatic gears: the first whose top is over the speed now
    const json& gs = spec.value("gears", json::array({1.0}));
    gear = 1;
    while (gear < (int)gs.size() && fabsf(vf) > gs[gear - 1].get<float>() * num("top", 20)) gear++;
    shifted += gear != was;
    // the drift: Space with a turn above drift_min; a stage each stage_time held; let go at boost_stage for a boost
    if (drifts && !drifting && in.drift && vf >= num("drift_min", 8) && fabsf(in.steer) > 0.3f) {
      drifting = true, drift_t = 0, stage = 0, drift_dir = in.steer > 0 ? 1 : -1;
      if (num("hop") > 0) vy = sqrtf(2 * g * num("hop")), ground = false;
    } else if (drifting) {
      drift_t += dt;
      stage = std::min(3, (int)(drift_t / num("stage_time", 0.6f)));
      if (!in.drift || vf < num("drift_min", 8) * 0.7f) {
        if (stage >= (int)num("boost_stage", 2)) boost_t = num("boost_time", 0.5f) * stage, events.push_back({"drift", kind});
        drifting = false, stage = 0, drift_t = 0;
      }
    }
    if (!drifts && in.jump && num("jump") > 0 && ground) vy = sqrtf(2 * g * num("jump")), ground = false;
  } else v *= 1 - 0.05f * dt;
  // where it goes: the shore is a wall both ways (a boat stays on water, the rest stay out of it), then solid things
  glm::vec3 next = pos + v * dt;
  bool water_kind = spec.value("medium", "ground") == "water", wet = env.water && env.water(next.x, next.z);
  bool hover = spec.value("medium", "ground") == "hover"; // extras_e: floats over ground and water
  if (!hover && wet != water_kind) next.x = pos.x, next.z = pos.z, v *= -0.2f, bumped = true;
  float r = num("radius", 1), up = num("step_up", 0.35f);
  if (env.push) {
    glm::vec2 sh = env.push(glm::vec3(next.x, pos.y + up, next.z), r);
    if (glm::length(sh) > 1e-6f) {
      next.x += sh.x, next.z += sh.y;
      glm::vec3 n = normalized(glm::vec3(sh.x, 0, sh.y));
      float into = glm::dot(v, n), sp = glm::length(v);
      if (into < 0) {
        v -= n * into;                                                              // slides along the wall
        v *= 1 - (1 - num("wall_keep", 0.35f)) * std::min(1.0f, -into / std::max(sp, 1.0f)); // a head-on hit loses the most
      }
      bumped = true;
    }
  }
  on_road = !env.road || env.road(next.x, next.z);
  float h = (env.ground ? env.ground(next.x, next.z, pos.y + up) : 0.0f) + (hover ? num("hover_height", 1.1f) : 0.0f), sp = glm::length(v);
  if (ground) {
    float stick = 0.04f + sp * dt * tanf(glm::radians(num("stick_deg", 14)));
    if (h >= pos.y - stick) vy = std::clamp((h - pos.y) / dt, -sp * 0.6f, sp * 0.6f), next.y = h; // follows the floor; the climb rate is kept for a crest
    else ground = false, air = 0;                                                                  // the floor fell away: in the air
  }
  if (!ground) {
    vy -= g * dt;
    next.y = pos.y + vy * dt;
    air += dt;
    if (next.y <= h) { // landing settles at once: no bounce
      next.y = h, ground = true, vy = 0;
      if (air > 0.25f) v *= num("land_keep", 0.9f), events.push_back({"landed", kind});
      air = 0;
    }
  }
  float d = glm::length(glm::vec2(next.x - pos.x, next.z - pos.z));
  if (floorf((driven + d) / 100) > floorf(driven / 100)) events.push_back({"drove", kind}); // each 100 m
  driven += d;
  spin += glm::dot(v, forward_at(yaw)) * dt / 0.35f;
  cam_yaw = lerp_angle(cam_yaw, yaw, std::min(1.0f, 4.0f * dt)); // the chase camera lags on turns and drifts
  pos = next, vel = glm::vec3(v.x, vy, v.z);
}

// ---------- a game's vehicles ----------
std::shared_ptr<Rides> Rides::make(const json& rec) {
  if (!rec.is_object() || !rec.contains("vehicles") || !rec["vehicles"].is_array() || rec["vehicles"].empty()) return nullptr;
  json kinds = read_json(res_path("res://game/vehicles.json"));
  auto r = std::make_shared<Rides>();
  r->configure_views(rec.value("camera_views", json(false)));
  r->ring_spec = rec.value("rings", json()); // flight (flight.h)
  if (r->views.empty()) r->cockpit = rec.contains("cockpit") && rec["cockpit"].is_boolean() && rec["cockpit"]; // cockpit-view: "cockpit": true starts every ride in the seat view
  for (auto& e : rec["vehicles"]) {
    Ride v;
    v.setup(e, kinds);
    if (v.model) r->list.push_back(std::move(v));
  }
  return r->list.empty() ? nullptr : r;
}

// The things solid near p in the game's world: the fixed level's and the 3 x 3 chunks round p.
template <class F> static void each_solid(Game& g, glm::vec3 p, F f) {
  for (const Solid& s : g.level.solids) f(s);
  Chunk c = g.gen.chunk_of(p);
  for (int dz = -1; dz <= 1; dz++)
    for (int dx = -1; dx <= 1; dx++)
      if (auto it = g.gen.chunks.find({c.first + dx, c.second + dz}); it != g.gen.chunks.end())
        for (const Solid& s : it->second.solids) f(s);
}
static glm::vec3 local_of(const Solid& s, glm::vec3 w) { return rotated_y(w - s.centre, -s.yaw); }

// A box with its top under `y` that (x, z) stands on, else the ground below; a box reaching above y is a wall (push).
float solid_floor(const Solid& s, float x, float z, float y, float h) {
  float top = s.centre.y + s.size.y * 0.5f;
  if (top > y || top <= h) return h;
  glm::vec3 l = local_of(s, {x, 0, z});
  return fabsf(l.x) <= s.size.x * 0.5f && fabsf(l.z) <= s.size.z * 0.5f ? top : h;
}
glm::vec2 solid_push(const Solid& s, glm::vec3 p, float r) { // p.y: the height under which things are ridden over
  float bottom = s.centre.y - s.size.y * 0.5f, top = s.centre.y + s.size.y * 0.5f;
  if (top <= p.y || bottom >= p.y + 1.5f) return glm::vec2(0);
  glm::vec3 l = local_of(s, p);
  glm::vec2 half(s.size.x * 0.5f, s.size.z * 0.5f), q(std::clamp(l.x, -half.x, half.x), std::clamp(l.z, -half.y, half.y)), d = glm::vec2(l.x, l.z) - q, push;
  float dist = glm::length(d);
  if (dist >= r) return glm::vec2(0);
  if (dist > 1e-6f) push = d / dist * (r - dist);
  else { // the centre is inside: out the nearest side
    glm::vec2 out(half.x - fabsf(l.x), half.y - fabsf(l.z));
    push = out.x < out.y ? glm::vec2((l.x < 0 ? -1 : 1) * (out.x + r), 0) : glm::vec2(0, (l.z < 0 ? -1 : 1) * (out.y + r));
  }
  glm::vec3 w = rotated_y(glm::vec3(push.x, 0, push.y), s.yaw);
  return {w.x, w.z};
}

RideEnv Rides::env(Game& g) const {
  Game* gp = &g;
  RideEnv e;
  e.ground = [gp](float x, float z, float y) {
    float h = gp->test_ground ? gp->test_ground(x, z) : gp->has_gen ? gp->gen.surface(x, z) : -1e9f;
    if (gp->swim) if (WaterAt w = Swim::at(*gp, {x, h + 0.05f, z}); w.any) h = std::max(h, w.surface); // a deep lake: boats ride its top (swim.h)
    each_solid(*gp, {x, 0, z}, [&](const Solid& s) { h = solid_floor(s, x, z, y, h); });
    if (gp->board) h = gp->board->floor(x, z, y, h); // a board course's ramps (board.h)
    return h;
  };
  e.push = [gp](glm::vec3 p, float r) {
    glm::vec2 sum(0);
    each_solid(*gp, p, [&](const Solid& s) { sum += solid_push(s, p + glm::vec3(sum.x, 0, sum.y), r); });
    return sum;
  };
  if (g.has_gen && !g.test_ground) {
    e.water = [gp](float x, float z) { return gp->gen.ground(x, z).second == 2; };
    e.road = [gp](float x, float z) { return gp->gen.ground(x, z).second == 1; };
  }
  if (g.roads) road_wrap(g, e); // road_network_traffic: roads are ground, never water; its cars are in the way
  if (g.sti) g.sti->road(g, e); // standin.h "race_track": the drawn loop is the road
  return e;
}

void Rides::configure_views(const json& spec) {
  const float absent = std::numeric_limits<float>::quiet_NaN();
  views = CameraView::read(spec, "ride", "cockpit", "chase", {false, absent, absent, 0, 0});
  if (!views.empty()) select_view(0);
}

void Rides::select_view(size_t index) {
  view_index = index % views.size();
  cockpit = views[view_index].interior;
}

void Rides::setup(Game& g) {
  RideEnv e = env(g);
  riding = aimed = -1, stuck = 0, used = false;
  for (Ride& v : list) {
    v.pos = v.home, v.yaw = v.cam_yaw = v.home_yaw, v.vel = glm::vec3(0), v.ground = true, v.drifting = false, v.boost_t = 0, v.left_t = 0;
    if (v.spec.value("place", "") == "water" && e.water && !e.water(v.pos.x, v.pos.z)) // the nearest open water, rings outwards
      for (float rr = 4; rr <= 300 && !e.water(v.pos.x, v.pos.z); rr += 4)
        for (int k = 0; k < 32; k++) {
          glm::vec3 at = v.home + glm::vec3(cosf(k * 0.19635f), 0, sinf(k * 0.19635f)) * rr;
          if (e.water(at.x, at.z) && e.water(at.x + 2, at.z) && e.water(at.x - 2, at.z) && e.water(at.x, at.z + 2) && e.water(at.x, at.z - 2)) { v.pos = at; break; }
        }
    v.pos.y = e.ground(v.pos.x, v.pos.z, 1e9f);
    if (v.pos.y < -1e8f) v.pos.y = 0;
    for (int k = 0; k < 8; k++) { // out of a tree or wall it was put in
      glm::vec2 sh = e.push(v.pos + glm::vec3(0, v.num("step_up", 0.35f), 0), v.num("radius", 1));
      if (glm::length(sh) < 1e-4f) break;
      v.pos += glm::vec3(sh.x, 0, sh.y), v.pos.y = e.ground(v.pos.x, v.pos.z, 1e9f);
    }
    v.home = v.pos, v.prev = v.pos, v.prev_yaw = v.prev_cam = v.yaw;
    v.pitch = v.roll = v.thr = v.sink = v.air = 0, v.fuel = 1, v.crashed = false;
  }
  fly_rings_setup(*this, e);
}

static RideIn human_in(const Game& g) {
  RideIn in;
  if (!g.keys || g.typing) return in;
  auto k = [&](int a, int b) { return (float)(g.keys[a] || g.keys[b]); };
  in.throttle = k(SDL_SCANCODE_W, SDL_SCANCODE_UP) - k(SDL_SCANCODE_S, SDL_SCANCODE_DOWN);
  in.steer = k(SDL_SCANCODE_D, SDL_SCANCODE_RIGHT) - k(SDL_SCANCODE_A, SDL_SCANCODE_LEFT);
  in.drift = in.jump = g.keys[SDL_SCANCODE_SPACE];
  in.boost = k(SDL_SCANCODE_LSHIFT, SDL_SCANCODE_RSHIFT) > 0;
  return in;
}

// The auto-player at the wheel: g.want is the way its path goes; it steers there, slows for sharp turns, backs round
// when the way is behind it; a drift, a jump or a gallop when the achievement it aims at asks for one.
RideIn bot_in(Game& g, Ride& v, float& hold, float dt) {
  RideIn in;
  glm::vec3 w(g.want.x, 0, g.want.z);
  float vf = v.forward_speed();
  if (glm::length(w) < 0.1f) return in.throttle = vf > 1 ? -1.0f : 0.0f, in;
  float d = angle_difference(v.yaw, atan2f(-w.x, -w.z)); // > 0: the way is to the left
  in.steer = std::clamp(-d * 2.0f, -1.0f, 1.0f);
  // nosed into something: back off a while, turning (backed into something: forward again); the way far behind: the same
  if ((v.bumped && fabsf(vf) < 2.0f) || (fabsf(d) > 2.3f && v.back_t <= 0)) v.back_t = v.back_t > 0 ? 0.0f : 1.2f;
  if (v.back_t > 0) v.back_t -= dt, in.throttle = -1, in.steer = -in.steer; // reversing: the wheel the other way
  else in.throttle = vf > v.num("top", 20) * 0.5f && fabsf(d) > 0.8f ? -0.4f : 1.0f - 0.5f * std::min(1.0f, fabsf(d) / 1.5f);
  std::string aim = Ach::aim(g);
  in.jump = g.want.y > 0 || (aim.rfind("/ev/landed", 0) == 0 && fmodf(v.t, 1.5f) < dt);
  in.boost = v.num("stamina") > 0 && v.stamina > 0.3f && fabsf(d) < 0.5f;
  if (aim.rfind("/ev/drift", 0) == 0 && v.spec.value("drift", false)) { // hold a drift for boost_stage stages, let go, again a little later
    float need = v.num("stage_time", 0.6f) * (v.num("boost_stage", 2) + 0.5f);
    if (hold > 0 || vf > v.num("drift_min", 8) + 2) hold += dt;
    in.drift = hold > 0 && hold < need;
    if (in.drift) in.steer = v.drifting ? (float)v.drift_dir : d > 0 ? -1.0f : 1.0f, in.throttle = 1;
    if (hold > need + 2) hold = 0;
  }
  return in;
}

bool Rides::enter(Game& g, int i) {
  if (i < 0 || i >= (int)list.size() || riding >= 0) return false;
  Ride& v = list[i];
  riding = i, aimed = -1, stuck = 0, stuck_at = v.pos, drift_hold = 0, used = true;
  g.player.position = v.pos, g.player.velocity = glm::vec3(0);
  if (g.sfx) g.sfx(v.spec.value("sfx_in", "door"));
  g.happened("board", v.kind);
  if (!g.ai) {
    std::string t = g.key_name("use") + ": OUT";
    if (v.spec.value("drift", false)) t += "  SPACE: DRIFT";
    else if (v.num("jump") > 0) t += "  SPACE: JUMP";
    if (v.num("stamina") > 0) t += "  SHIFT: RUN";
    if (v.flies()) t = fly_hint(v);
    g.hud = t, g.hud_t = 2.5f;
  }
  return true;
}

void Rides::leave(Game& g) {
  if (riding < 0) return;
  Ride& v = list[riding];
  riding = -1, drift_hold = 0;
  RideEnv e = env(g);
  glm::vec3 r = right_at(v.yaw), out = v.pos + glm::vec3(0, 0.5f, 0);
  for (float side : {-1.0f, 1.0f, 0.0f}) { // out on the left, else the right, else on top
    glm::vec3 p = v.pos + r * side * (v.num("radius", 1) + 0.7f);
    if (side == 0 || glm::length(e.push(p + glm::vec3(0, 0.1f, 0), 0.4f)) < 1e-4f) {
      out = p, out.y = side == 0 ? v.pos.y + 1.0f : std::max(e.ground(p.x, p.z, v.pos.y + 1.0f), v.pos.y - 1.0f) + 0.05f;
      break;
    }
  }
  g.player.position = out, g.player.velocity = glm::vec3(0);
  g.yaw = v.yaw, g.pitch = 0;
}

glm::vec3 Rides::aim(Game& g) {
  aimed = -1;
  if (riding >= 0 || !g.ai) return glm::vec3(INF);
  std::string a = Ach::aim(g), want; // an achievement naming a kind (/ev/board/boat) picks it; /ev/board: one not boarded yet
  bool fly = fly_aim(a);              // took_off, ring, touched_down: a flying kind (flight.h)
  if (a.rfind("/ev/board/", 0) == 0) want = a.substr(10);
  float best = INF;
  for (int i = 0; i < (int)list.size(); i++) {
    const Ride& v = list[i];
    bool boarded = g.ach && g.ach->tally.contains("board") && g.ach->tally["board"].contains(v.kind);
    if (v.left_t > 0 || (!want.empty() && v.kind != want) || (want.empty() && a == "/ev/board" && boarded) ||
        (want.empty() && a != "/ev/board" && v.spec.value("medium", "ground") == "water") || // a boat only when asked: it cannot follow paths over land
        (fly && !v.flies()) || (a.rfind("/ev/drift", 0) == 0 && !v.spec.value("drift", false)) || (a.rfind("/ev/landed", 0) == 0 && v.num("jump") <= 0 && v.num("hop") <= 0))
      continue; // and one that can do the trick asked for
    float dd = glm::distance(v.pos, g.player.position);
    bool needed = a.rfind("/ev/board", 0) == 0 || a.rfind("/ev/drift", 0) == 0 || a.rfind("/ev/landed", 0) == 0 || a.rfind("/ev/drove", 0) == 0 || fly; // an achievement wants one: back to it from anywhere
    if ((needed || dd < v.num("bot_reach", 80)) && dd < best) best = dd, aimed = i;
  }
  return aimed >= 0 ? list[aimed].pos : glm::vec3(INF);
}

bool Rides::tick(Game& g, float dt) {
  if (g.state == "title") {
    if (used) setup(g); // played again from the menu: every vehicle back where the record puts it
    return false;
  }
  RideEnv e = env(g);
  bool play = g.state == "play";
  bool e_now = !g.ai && g.held("use"), pressed = e_now && !e_held; // the key table's use key (E)
  e_held = e_now;
  const bool c_now = g.held("cockpit");
  if (c_now && !c_held && riding >= 0 && play && !g.ai && !g.pause_on && !g.typing && g.front < 0) {
    if (views.empty()) cockpit = !cockpit;
    else {
      select_view(view_index + 1);
      g.happened("camera_view", cockpit ? "cockpit" : "chase");
    }
  }
  c_held = c_now;
  int nearest = -1;
  for (int i = 0; i < (int)list.size(); i++) {
    Ride& v = list[i];
    v.left_t = std::max(0.0f, v.left_t - dt);
    if (i != riding && (glm::length(v.vel) > 0.05f || !v.ground)) v.step(dt, RideIn{}, e); // left rolling: comes to a stop
    if (riding < 0 && glm::distance(v.pos, g.player.position) < v.num("reach", 2.5f) + v.num("radius", 1) && (nearest < 0 || glm::distance(v.pos, g.player.position) < glm::distance(list[nearest].pos, g.player.position))) nearest = i;
  }
  bool mine = g.use_mine("ride", riding >= 0 ? 0.0f : nearest >= 0 ? glm::distance(list[nearest].pos, g.player.position) : 1e30f); // the nearest thing that answers the use key wins (a person to talk to too)
  if (play && pressed && mine) {
    if (riding >= 0) return leave(g), true;
    if (nearest >= 0) enter(g, nearest);
  }
  if (play && g.ai && riding < 0 && nearest >= 0 && nearest == aimed) enter(g, nearest);
  if (play && g.ai && riding >= 0) { // the achievement asks for another kind: out, and on to that one
    std::string a = Ach::aim(g);
    if (a.rfind("/ev/board/", 0) == 0 && a.substr(10) != list[riding].kind) return leave(g), true;
  }
  if (riding < 0) {
    if (play && !g.ai && nearest >= 0 && g.hud_t <= 0 && g.hud.empty()) g.hud = g.key_name("use") + ": GET IN", g.hud_t = 0.1f;
    return false;
  }
  Ride& v = list[riding];
  if (glm::distance(g.player.position, v.pos) > 0.5f) v.pos = v.prev = g.player.position, v.vel = glm::vec3(0); // the game moved the player (fell out, a hand-back)
  RideIn in = !play ? RideIn{} : v.flies() ? (g.ai ? fly_bot(v, fly_target(*this, v), e) : fly_human(g, v)) : g.ai ? bot_in(g, v, drift_hold, dt) : human_in(g);
  if (g.xb) { // extras_b: grip and top speed by the surface under it ("road", else the biome's name, else "offroad"), x bought power
    std::string s = v.on_road ? "road" : "offroad";
    if (!v.on_road && g.has_gen && !g.test_ground) s = g.gen.spec["biomes"][g.gen.ground(v.pos.x, v.pos.z).first].value("name", s);
    auto [gr, sp] = Xb::surface(*g.xb, s);
    if (s != "road" && s != "offroad" && gr == 1 && sp == 1) std::tie(gr, sp) = Xb::surface(*g.xb, "offroad");
    double base = g.xb->spec.contains("tuning") ? g.xb->spec["tuning"].value("base_power", 0.0) : 0.0;
    v.grip_mul = (float)gr, v.top_mul = (float)(sp * (base > 0 ? Xb::stat(*g.xb, "power") / base : 1.0));
  }
  bool was_ground = v.ground;
  float sp_before = glm::length(v.vel);
  v.step(dt, in, e);
  if (g.ex) Extras::ride(g, v, sp_before); // extras_a vehicle damage: a crash costs hp, a wreck slows
  if (v.flies()) { // flight (flight.h): rings, landings, a crash's start again
    if (fly_pass(*this, v)) {
      g.happened("ring", std::to_string(ring));
      if (g.sfx) g.sfx("ui_select");
      if (!g.ai) g.hud = "RING " + std::to_string(ring) + " / " + std::to_string(rings.size()), g.hud_t = 1.5f;
    }
    for (auto& [ev, w] : v.events) touched |= ev == "touched_down";
    if (v.crashed) stuck = 0, stuck_at = v.pos;
  }
  if (g.phys) g.phys->strike(v.pos + glm::vec3(0, v.num("radius", 1), 0), v.num("radius", 1), v.vel, v.num("mass", 800)); // balls and boxes it drives into (physics.h)
  for (auto& [ev, w] : v.events) g.happened(ev, w);
  if (g.sfx && !was_ground && v.ground && !v.events.empty()) g.sfx("land");
  g.player.position = v.pos, g.player.velocity = v.vel, g.player.on_floor = v.ground, g.player.on_wall = v.bumped;
  glm::vec3 f = forward_at(v.yaw);
  g.body_yaw = atan2f(f.x, f.z);
  if (g.ai && play) { // a vehicle that gets nowhere for bot_give_up s (a boat at the shore, wedged): the auto-player gets out and leaves it 30 s
    if (glm::distance(v.pos, stuck_at) > 2.0f) stuck_at = v.pos, stuck = 0;
    else if ((stuck += dt) > v.num("bot_give_up", 6)) v.left_t = 30, leave(g);
  }
  return true;
}

std::string Rides::plan(const Game& g, const std::string& how) const {
  char b[200];
  if (riding >= 0 && list[riding].flies()) return fly_plan(g, *this, how);
  if (riding >= 0) {
    const Ride& v = list[riding];
    std::string extra = v.drifting ? ", drifting, stage " + std::to_string(v.stage) : v.boost_t > 0 ? ", boosting" : v.galloping ? ", galloping" : "";
    snprintf(b, sizeof b, "%s the %s (gear %d, %d km/h%s), ", v.spec.value("verb", "drive").c_str(), v.kind.c_str(), v.gear, (int)roundf(fabsf(v.forward_speed()) * 3.6f), extra.c_str());
    std::string a = Ach::aim(g);
    std::string trick = a.rfind("/ev/drift", 0) == 0 ? "hold a drift through a turn and let go for a boost, then " : a.rfind("/ev/landed", 0) == 0 ? "jump now and then, " : "";
    std::string go = how.rfind("walk to", 0) == 0 ? "head for" + how.substr(7) : how;
    return b + trick + go;
  }
  if (aimed >= 0) {
    const Ride& v = list[aimed];
    snprintf(b, sizeof b, "walk to the %s %d m away and get in", v.kind.c_str(), (int)glm::distance(v.pos, g.player.position));
    return b;
  }
  return how;
}

// The drawn moment: the game worker draws between two steps (main.cpp moves the player there); the ridden vehicle
// follows the player's drawn place and turns the same share of its last turn.
static float share(const Game& g, const Ride& v, bool ridden) {
  glm::vec3 d = v.pos - v.prev;
  if (!ridden || glm::dot(d, d) < 1e-8f) return 1;
  return std::clamp(glm::dot(g.player.position - v.prev, d) / glm::dot(d, d), 0.0f, 1.0f);
}

void Rides::process(Game& g, float dt, glm::vec3 cam) {
  for (int i = 0; i < (int)list.size(); i++) {
    Ride& v = list[i];
    if (!v.moves) continue;
    v.motion.velocity = v.vel;
    v.motion.set_state(glm::length(glm::vec2(v.vel.x, v.vel.z)) > 0.3f ? "move" : "idle");
    float s = share(g, v, i == riding);
    v.motion.process(dt, glm::scale(v.at(i == riding ? g.player.position : v.pos, lerp_angle(v.prev_yaw, v.yaw, s)), glm::vec3(v.num("scale", 1))), cam);
  }
  if (riding >= 0 && list[riding].spec.value("rider", false)) {
    const Ride& v = list[riding];
    g.body.at = glm::translate(v.at(g.player.position, lerp_angle(v.prev_yaw, v.yaw, share(g, v, true))), v3(v.spec.value("seat", json{0, 0.5, 0})));
    g.body.play("idle");
  }
}

void Rides::draw(const Game& g) const {
  for (int i = 0; i < (int)list.size(); i++) {
    const Ride& v = list[i];
    float s = share(g, v, i == riding);
    glm::mat4 at = glm::scale(v.at(i == riding ? g.player.position : v.pos, lerp_angle(v.prev_yaw, v.yaw, s)), glm::vec3(v.num("scale", 1)));
    std::map<int, glm::mat4> local = v.motion.local;
    for (size_t n = 0; n < v.model->nodes.size(); n++) { // wheels (models facing -z, wheel nodes at their hubs) roll with the distance; the front ones steer
      const Node& nd = v.model->nodes[n];
      if (nd.name.rfind("wheel_", 0) != 0) continue;
      glm::mat4 m = glm::translate(glm::mat4(1), nd.pos);
      if (nd.name.size() > 6 && nd.name[6] == 'F') m = glm::rotate(m, -v.steer, {0, 1, 0});
      local[(int)n] = glm::scale(glm::rotate(m, -v.spin, {1, 0, 0}) * glm::mat4_cast(nd.rot), nd.scale);
    }
    if (i == riding && cockpit) continue; // the cockpit camera sits inside it
    if (v.spec.contains("model_at")) at = glm::translate(at, v3(v.spec["model_at"])); // a jetpack on the back
    model_draw(*v.model, at, &local);
  }
  fly_draw(*this);
  if (riding >= 0 ? list[riding].spec.value("rider", false) && !cockpit : !g.fp) g.body.draw();
}

glm::mat4 Rides::camera(const Game& g) const {
  const Ride& v = list[riding];
  if (v.flies()) return fly_camera(g, *this, share(g, v, true));
  if (cockpit) { // the driver's seat: eyes over the seat, looking along the nose
    glm::vec3 f = forward_at(lerp_angle(v.prev_yaw, v.yaw, share(g, v, true))), eye = g.player.position + glm::vec3(0, v.num("eye", 1.2f), 0);
    return glm::inverse(glm::lookAt(eye, eye + f, {0, 1, 0}));
  }
  float cy = lerp_angle(v.prev_cam, v.cam_yaw, share(g, v, true));
  json c = v.spec.value("cam", json{7, 2.8});
  glm::vec3 p = g.player.position, back = -forward_at(cy);
  const CameraView* selected = view();
  const float distance = selected && std::isfinite(selected->distance) ? selected->distance : c[0].get<float>();
  const float height = selected && std::isfinite(selected->height) ? selected->height : c[1].get<float>();
  const glm::vec3 right(back.z, 0, -back.x);
  glm::vec3 eye = p + back * distance + glm::vec3(0, height, 0) + right * (selected ? selected->side : 0);
  return glm::inverse(glm::lookAt(eye, p + glm::vec3(0, 1.0f, 0) - back * 2.0f, {0, 1, 0}));
}

json Rides::save() const {
  json l = json::array();
  for (auto& v : list) l.push_back({v.pos.x, v.pos.y, v.pos.z, v.vel.x, v.vel.y, v.vel.z, v.yaw, v.ground, v.boost_t, v.stamina, v.driven, v.pitch, v.roll, v.thr, v.fuel, v.sink});
  json out = {{"riding", riding}, {"list", l}, {"ring", ring}, {"touched", touched}, {"cockpit", cockpit}};
  if (!views.empty()) out["camera_view"] = view_index;
  return out;
}

void Rides::load(const json& j) {
  if (!j.is_object()) return;
  riding = j.value("riding", -1), used = true;
  if (riding >= (int)list.size()) riding = -1;
  for (size_t i = 0; i < list.size() && i < j["list"].size(); i++) {
    const json& s = j["list"][i];
    Ride& v = list[i];
    v.pos = v.prev = {s[0], s[1], s[2]}, v.vel = {s[3], s[4], s[5]}, v.yaw = v.prev_yaw = v.cam_yaw = v.prev_cam = s[6];
    v.ground = s[7], v.boost_t = s[8], v.stamina = s[9], v.driven = s[10];
    if (s.size() > 15) v.pitch = s[11], v.roll = s[12], v.thr = s[13], v.fuel = s[14], v.sink = s[15];
  }
  ring = std::min(j.value("ring", 0), (int)rings.size()), touched = j.value("touched", false), cockpit = j.value("cockpit", false);
  if (!views.empty()) {
    const auto legacy = std::find_if(views.begin(), views.end(), [&](const auto& v) { return v.interior == cockpit; });
    const size_t fallback = legacy == views.end() ? 0 : (size_t)(legacy - views.begin());
    const size_t index = j.value("camera_view", fallback);
    select_view(index < views.size() ? index : fallback);
  }
}
