#include "doomer_sim.h"
#include <algorithm>
#include <stdexcept>
#include <glm/gtc/constants.hpp>

namespace Doomer {
using glm::vec2;
using glm::vec3;
using glm::vec4;
using glm::mat4;

static vec3 xyz(const json& j, int count = 3) {
  if (!j.is_array() || j.size() != static_cast<size_t>(count))
    throw std::runtime_error("invalid coordinate");
  vec3 p(0);
  for (int i = 0; i < count; ++i) {
    if (!j[i].is_number() || !std::isfinite(p[i] = j[i].get<float>()))
      throw std::runtime_error("invalid coordinate component");
  }
  return count == 2 ? vec3(p.x, 0, p.y) : p;
}

static vec3 unit_horizontal(vec3 v) {
  if (std::abs(v.y) > 1e-5f || glm::dot(v,v) < 1e-8f)
    throw std::runtime_error("invalid horizontal direction");
  return glm::normalize(v);
}

Runtime::~Runtime() {
  world_free(world);
  if (effect_mesh.count) mesh_free(effect_mesh);
}

bool Runtime::configure(const json& rec, bool render) {
  try {
    Stage s;
    const auto& d = rec.at("doomer_shooter");
    const std::string stage_id = d.at("stage");
    if (d.at("version") != 4 || (stage_id != "L1" && stage_id != "L2"))
      throw std::runtime_error("expected stage L1/L2 at version 4");
    s.number = stage_id == "L1" ? 1 : 2;
    s.start = xyz(rec.at("start"));
    s.goal = xyz(rec.at("goal"));
    s.normal = unit_horizontal(xyz(d.at("goal_normal")));
    s.yaw = glm::radians(d.at("start_yaw_deg").get<float>());
    s.width = d.value("goal_width_m", 3.4f);
    s.height = d.value("goal_height_m", 2.9f);
    s.next = rec.value("next", "");
    s.replay = d.value("replay_key", "doomer shooter");
    s.timed = rec.value("speedrun_timer", json()) == true;
    if (d.contains("audio_vent")) s.audio_vent = xyz(d.at("audio_vent"));
    if (!std::isfinite(s.yaw) || !std::isfinite(s.width) || !std::isfinite(s.height) ||
        s.width <= Radius * 2 || s.height < Hull || s.replay != "doomer shooter" ||
        (s.number == 1 ? s.next.empty() : !s.next.empty()))
      throw std::runtime_error("invalid gate, orientation or stage link");
    if (const auto guns = rec.find("guns"); guns != rec.end())
      s.held_glb = guns->value("kinds", json::object()).value("doomer_nailgun", json::object()).value("held_glb", "");
    const std::string sentinel_glb = d.value("sentinel_glb", "");
    std::set<std::string> ids;
    const auto& boxes = d.at("boxes");
    if (!boxes.is_array() || boxes.empty()) throw std::runtime_error("missing fitted geometry");
    for (const auto& j : boxes) {
      Box b;
      b.id = j.at("id");
      b.p = xyz(j.at("p"));
      b.half = xyz(j.at("size")) * .5f;
      b.yaw = glm::radians(j.value("yaw", 0.f));
      b.material = j.at("material");
      const bool solid = j.at("solid").get<bool>();
      b.movement = j.value("movement", solid);
      b.shots = j.value("shots", solid);
      b.visible = j.value("visible", true);
      b.glb = j.value("glb", "");
      if (j.contains("model_offset")) b.model_offset = xyz(j.at("model_offset"));
      if (j.contains("model_scale")) b.model_scale = xyz(j.at("model_scale"));
      if (b.id.empty() || !ids.insert(b.id).second || !std::isfinite(b.yaw) ||
          glm::any(glm::lessThanEqual(b.half, vec3(0))) ||
          glm::any(glm::lessThanEqual(b.model_scale, vec3(0))))
        throw std::runtime_error("invalid or duplicate fitted box " + b.id);
      s.boxes.push_back(std::move(b));
    }
    const auto& placements = d.at("sentinels");
    if (!placements.is_array() || placements.size() != 3)
      throw std::runtime_error("expected three surveyed Sentinel encounters");
    const std::map<std::string, glm::ivec3> profiles{
      {"L1-A2", {54,72,16}}, {"L1-B1", {48,60,20}}, {"L1-C2", {42,54,24}},
      {"L2-A2", {48,60,20}}, {"L2-C2", {42,54,20}}, {"L2-B1", {36,54,24}}
    };
    ids.clear();
    for (const auto& j : placements) {
      Sentinel e;
      e.id = j.at("id");
      const auto profile = profiles.at(e.id);
      if (e.id.compare(0, 2, stage_id) != 0 || !ids.insert(e.id).second)
        throw std::runtime_error("invalid or duplicate Sentinel " + e.id);
      e.p = xyz(j.at("p"));
      e.normal = unit_horizontal(xyz(j.at("normal"), 2));
      e.facing = unit_horizontal(xyz(j.at("facing"), 2));
      e.glb = j.value("glb", sentinel_glb);
      e.windup = profile.x;
      e.recovery = profile.y;
      e.damage = profile.z;
      s.sentinels.push_back(std::move(e));
    }
    stage = std::move(s);
    hud.stage = stage.number;
    hud.timer_enabled = stage.timed;
    if (render) prepare_render();
    return true;
  } catch (const std::exception& e) {
    log_line("doomer shooter: %s", e.what());
    return false;
  }
}

static vec3 rotate_y(vec3 p, float yaw) {
  const float s = std::sin(yaw), c = std::cos(yaw);
  return {c*p.x+s*p.z, p.y, -s*p.x+c*p.z};
}

vec3 Sentinel::at(vec3 tyn) const {
  return p + vec3(-normal.z, 0, normal.x) * tyn.x + vec3(0,tyn.y,0) + normal * tyn.z;
}

// Sweep a sphere against a rounded box. Extending the box along the vertical
// capsule axis reduces the capsule-vs-box sweep to the same distance query.
static Contact rounded_cast(vec3 p, vec3 d, vec3 lo, vec3 hi, float radius, bool slide = false) {
  if (glm::any(glm::lessThan(glm::max(p, p + d), lo - radius)) ||
      glm::any(glm::greaterThan(glm::min(p, p + d), hi + radius))) return {};
  if (radius == 0) {
    float first = 0, last = 1;
    for (int axis = 0; axis < 3; ++axis) {
      if (std::abs(d[axis]) < 1e-9f) {
        if (p[axis] < lo[axis] || p[axis] > hi[axis]) return {};
      } else {
        const float a = (lo[axis] - p[axis]) / d[axis], b = (hi[axis] - p[axis]) / d[axis];
        first = std::max(first, std::min(a,b));
        last = std::min(last, std::max(a,b));
      }
    }
    return first <= last ? Contact{first} : Contact{};
  }
  float t = 0;
  for (int i = 0; i < 32 && t <= 1; ++i) {
    const vec3 at = p+d*t, separation = at-glm::clamp(at, lo, hi);
    const float distance = glm::length(separation);
    const vec3 n = distance > 1e-8f ? separation/distance : vec3(0,1,0);
    const float approach = -glm::dot(d, n);
    const float gap = distance-radius;
    if (gap <= 1e-6f) {
      if (slide && t == 0 && distance > 1e-8f && approach <= 1e-7f) return {};
      return {t,n};
    }
    // The tangent plane to this convex distance field bounds the next step.
    if (approach <= 1e-8f) break;
    t += gap/approach;
  }
  return {};
}

Contact Runtime::world_cast(vec3 p, vec3 d, float radius, bool movement) const {
  Contact first;
  for (const auto& b : stage.boxes) {
    if (!(movement ? b.movement : b.shots)) continue;
    // A horizontal capsule sweep cannot penetrate a panel below the feet.
    // Treating the rounded tangent at a flush deck seam as a side hit
    // projects away the entire horizontal velocity. Vertical casts still
    // resolve support, landings and the edges of the jump well.
    if (movement && d.y == 0.f && b.p.y + b.half.y <= p.y - radius + 1e-6f) continue;
    const vec3 axis(0, movement ? Hull - 2*Radius : 0, 0);
    const auto local = rotate_y(p-b.p, -b.yaw);
    const auto hit = rounded_cast(local, rotate_y(d,-b.yaw),
                                  -b.half-axis, b.half, radius, movement);
    if (hit.t < first.t) first = {hit.t,rotate_y(hit.normal,b.yaw),-1,&b};
  }
  if (movement) {
    for (const auto& e : enemies) {
      const auto hit = rounded_cast(p-e.p, d, vec3(0,.46f-(Hull-2*Radius),0),
          vec3(0,1.32f,0), radius+.46f, true);
      if (hit.t < first.t) first = hit;
    }
  }
  return first;
}
}

namespace Doomer {
struct ArmourBounds { vec3 lo, hi; };
#include "doomer_armour.inc"

static vec3 blind_local(const Sentinel& e, vec3 delta) {
  return {glm::dot(delta, vec3(-e.normal.z,0,e.normal.x)), delta.y, glm::dot(delta,e.normal)};
}

static int limb_pose(const Sentinel& e, bool assisted) {
  const int release = e.windup+15+(assisted ? 18 : 0);
  const int tick = sentinel_pose_tick(e,release);
  if (tick > release+5) {
    const int returning = tick-(release+5);
    // The rig de-aims, retracts while raised, lowers and then resets its slide.
    if (returning >= 24) return 0;
    if (returning >= 20) return 1;
    if (returning > 10) return 2;
    return returning < 4 ? 4 : 3;
  }
  if (tick >= release) return 5;
  if (tick >= release-12) return 4;
  if (tick <= 15) return 0;
  return tick <= 20 ? 1 : tick <= 31 ? 2 : 3;
}

Contact Runtime::nail_cast(vec3 p, vec3 d, float radius) const {
  Contact first = world_cast(p,d,radius,false);
  for (int i = 0; i < static_cast<int>(enemies.size()); ++i) {
    const auto& e = enemies[i];
    const vec3 a = blind_local(e,p-e.p), v = blind_local(e,d);
    const auto clip = [&](const ArmourBounds& b) {
      return rounded_cast(a,v,b.lo,b.hi,radius).t;
    };
    float armour = NoHit;
    for (const auto& b : StaticArmour) armour = std::min(armour,clip(b));
    for (const auto& b : LimbArmour[limb_pose(e,hud.assisted)]) armour = std::min(armour,clip(b));
    const vec3 lens(-.083648f,1.712788f,.470f);
    const float lens_t = rounded_cast(a,v,lens,lens,radius+.037f).t;
    const float body = rounded_cast(a,v,vec3(0,.46f,0),vec3(0,1.32f,0),radius+.46f).t;
    const float hip = clip(EligibleHip);
    if (e.hp == 0) armour = std::min({armour,body,lens_t,hip});
    if (std::isfinite(armour) && armour < first.t) first = {armour,vec3(0),-1,nullptr,true};
    const float damage = std::min({body,lens_t,hip});
    if (e.hp > 0 && damage < first.t - 1e-6f) first = {damage,vec3(0),i};
  }
  return first;
}

static vec3 toward(vec3 from, vec3 to, float step) {
  const vec3 d = to-from;
  const float len = glm::length(d);
  return len <= step ? to : from+d*(step/len);
}

static const Box* centre_support(const Runtime& r, vec3 p) {
  // Sample the centre even when the rounded hull still overlaps a deck lip.
  return r.world_cast(p+vec3(0,.002f,0),vec3(0,-.006f,0),0,false).surface;
}

static void cue(Game& g, const std::string& id) { if (g.sfx) g.sfx(id); }

static void mixed_cue(Game& g, const std::string& id, float db, float pan) {
  char mix[48];
  snprintf(mix, sizeof mix, "#%.3f,%.3f", db, pan);
  cue(g, id + mix);
}

static vec2 world_mix(const Runtime& r, const Game& g, vec3 source, bool threat) {
  const vec3 ear = g.player.position + vec3(0, Game::EYE, 0);
  const vec3 delta = source - ear;
  const vec2 flat(delta.x, delta.z);
  const float distance = glm::length(delta), horizontal = glm::length(flat);
  if (!threat && distance > 26.f) return {-NoHit,0};
  const vec2 right(std::cos(g.yaw), -std::sin(g.yaw));
  const vec2 forward(-std::sin(g.yaw), -std::cos(g.yaw));
  const bool behind = glm::dot(flat, forward) < 0;
  const bool blocked = r.world_cast(ear, delta, 0, false).t < .999f;
  const float limit = threat ? .70f : 1.f;
  const float pan = horizontal > .001f ? std::clamp(glm::dot(flat / horizontal, right), -limit, limit) : 0.f;
  const float loss = threat ? 6.f * std::min(distance / 18.f, 1.f) + (blocked ? 1.5f : behind ? .5f : 0.f) :
    12.f * distance / 18.f + (blocked ? 8.f : 0.f) + (behind ? 2.f : 0.f);
  return {-loss,pan};
}

vec2 threat_mix(const Runtime& r, const Game& g, vec3 source) {
  return world_mix(r,g,source,true);
}

static void world_cue(const Runtime& r, Game& g, const std::string& id, vec3 source,
                      bool threat = false) {
  const vec2 mix = world_mix(r,g,source,threat);
  if (std::isfinite(mix.x)) mixed_cue(g,id,mix.x,mix.y);
}

void Runtime::move(Game& g, bool jump) {
  auto& p = g.player.position;
  auto& v = g.player.velocity;
  const auto wish = rotate_y(vec3(input.move.x,0,-input.move.y),g.yaw);
  g.want = wish;
  const auto target = wish * 5.5f;
  const vec3 planar(v.x,0,v.z);
  const vec3 next = toward(planar,target,grounded ?
      (wish == vec3(0) ? 5.5f/5 : 5.5f/8) : 8.f*Dt);
  v.x = next.x;
  v.z = next.z;
  if (jump) jump_buffer = 5;
  if (jump_buffer > 0 && (grounded || grace > 0)) {
    v.y = 6;
    grounded = false;
    grace = jump_buffer = 0;
    if (g.sfx) g.sfx("doomer_jump");
  }
  if (jump_buffer > 0) --jump_buffer;
  const bool supported = grounded;
  if (grace > 0) --grace;

  // Slide without pushing down along a rounded edge. Vertical motion is
  // swept separately so a near lip cannot lift a falling player onto it.
  vec3 remaining = vec3(v.x,0,v.z)*Dt;
  for (int i = 0; i < 4 && glm::dot(remaining,remaining) > 1e-12f; ++i) {
    const auto hit = world_cast(p+vec3(0,Radius,0),remaining,Radius,true);
    if (hit.t > 1) { p += remaining; break; }
    const bool gap = stage.number == 2 && p.x >= 22.5f && p.x <= 25.5f && p.z >= 30.8f && p.z <= 33.2f;
    if (supported && !gap && hit.normal.y < .75f) {
      const vec3 up(0,.20f,0);
      const vec3 bottom = p+vec3(0,Radius,0);
      if (world_cast(bottom,up,Radius,true).t > 1 &&
          world_cast(bottom+up,remaining,Radius,true).t > 1) {
        const vec3 raised = p+up+remaining;
        const auto down = world_cast(raised+vec3(0,Radius,0),-up,Radius,true);
        if (down.t <= 1 && down.normal.y >= .766044f && centre_support(*this,raised-up*down.t)) {
          p = raised-up*down.t;
          break;
        }
      }
    }
    p += remaining * std::max(0.f,hit.t-1e-5f);
    remaining *= 1-hit.t;
    const vec2 n(hit.normal.x,hit.normal.z);
    const float n2 = glm::dot(n,n);
    if (n2 < 1e-8f) break;
    remaining -= vec3(n.x,0,n.y) * (std::min(0.f,glm::dot(vec2(remaining.x,remaining.z),n))/n2);
  }
  grounded = supported && centre_support(*this,p);
  if (!grounded) footstep_distance = 0;
  if (supported && !grounded) grace = 4;
  if (grounded) { v.y = 0; return; }

  v.y = std::max(-14.f,v.y - 20.f*Dt);
  const vec3 vertical(0,v.y*Dt,0);
  const auto hit = world_cast(p+vec3(0,Radius,0),vertical,Radius,true);
  if (hit.t <= 1 && (v.y > 0 || hit.normal.y > .99f)) {
    const vec3 contact = p+vertical*hit.t;
    if (v.y > 0 || centre_support(*this,contact)) {
      p = contact;
      if (v.y < 0) {
        grounded = true;
        grace = 0;
        if (v.y < -2 && g.sfx) {
          const auto* deck = centre_support(*this,contact);
          g.sfx(deck && deck->material == "grate" ? "doomer_land_grate" : "doomer_land_masonry");
        }
        footstep_distance = 0;
      }
      v.y = 0;
      return;
    }
  }
  p += vertical;
}

float Runtime::gate_time(vec3 from, vec3 to) const {
  const float a = glm::dot(from-stage.goal,stage.normal);
  const float b = glm::dot(to-stage.goal,stage.normal);
  if (!(a < 0 && b >= 0)) return NoHit;
  const float t = -a/(b-a);
  const vec3 at = glm::mix(from,to,t)-stage.goal;
  const vec3 tangent(-stage.normal.z,0,stage.normal.x);
  return std::abs(glm::dot(at,tangent)) <= stage.width*.5f-Radius+1e-5f &&
         at.y >= -1e-5f && at.y+Hull <= stage.height+1e-5f ? t : NoHit;
}

struct Aim {
  vec3 eye, direction, right, up, socket;
};

static Aim aim_from(const Game& g, vec3 feet) {
  const mat4 camera = glm::rotate(glm::rotate(mat4(1),g.yaw,{0,1,0}),g.pitch,{1,0,0});
  const vec3 eye = feet+vec3(0,Game::EYE,0);
  const vec3 direction = glm::normalize(-vec3(camera[2]) + vec3(camera[0])*(15.f/417.032119f)
                          - vec3(camera[1])*(34.f/417.032119f));
  const vec3 right = glm::normalize(glm::cross(direction,vec3(0,1,0)));
  const vec3 up = glm::cross(right,direction);
  return {eye,direction,right,up,eye+.028f*right-.012f*up+.280f*direction};
}

void Runtime::weapon(Game& g, bool press, bool reload) {
  const auto cue = [&](const char* id) { if (g.sfx) g.sfx(id); };
  if (cooldown) --cooldown;
  if (recoil) --recoil;
  if (hud.reload_tick == 48) hud.reload_tick = 0;
  if (hud.reload_tick) {
    if (press) cue("doomer_dry");
    ++hud.reload_tick;
    switch (hud.reload_tick) {
      case 12: cue("doomer_mag_out"); break;
      case 32: cue("doomer_mag_in"); break;
      case 38: cue("doomer_mag_seat"); break;
      case 48: hud.ammo = 6; fresh_fire = true; break;
    }
    return;
  }
  if (empty_delay) --empty_delay;
  if (reload && hud.ammo == 6) cue("doomer_closed_action");
  if ((reload && hud.ammo < 6) || (!hud.ammo && empty_delay == 0)) {
    hud.reload_tick = 1;
    empty_delay = 0;
    cue("doomer_reload");
    if (press) cue("doomer_dry");
    return;
  }
  if (fresh_fire && press) fresh_fire = false;
  if ((!input.fire && !press) || fresh_fire) return;
  if (!hud.ammo) {
    if (press) cue("doomer_dry");
    return;
  }
  if (cooldown) return;

  const auto aim = aim_from(g,g.player.position);
  if (nail_cast(aim.eye,aim.socket-aim.eye,.010f).t <= 1) {
    if (press) cue("doomer_dry");
    // A blocked press must be released before a later shot can fire.
    fresh_fire = true;
    return;
  }
  const auto visible = nail_cast(aim.eye,aim.direction*ShotRange,0);
  const vec3 target = aim.eye+aim.direction*(ShotRange*std::min(1.f,visible.t));
  const vec3 d = target-aim.socket;
  if (glm::dot(d,aim.direction) <= 0) {
    if (press) cue("doomer_dry");
    fresh_fire = true;
    return;
  }
  rounds.push_back({aim.socket,glm::normalize(d),0,0});
  if (--hud.ammo == 0) empty_delay = 12;
  spawn_grace = 0;
  recoil = cooldown = 6;
  cue("doomer_nail");
}

bool Runtime::muzzle_clear(const Sentinel& e, int side, vec3 aim) const {
  // The fully extended pre-recoil lip is also the projectile and flash origin.
  const int release_tick = e.windup+15;
  const auto exit = sentinel_barrel(e,side,release_tick,release_tick).lip;
  const vec3 d = aim-exit;
  if (glm::dot(d,e.normal) <= 0) return false;
  const vec3 direction = glm::normalize(d);
  const vec3 start = exit-direction*.155f;
  if (world_cast(start,exit-start+direction*.08f,.06f,false).t <= 1) return false;
  // Test the owning blind's exit separately from downstream cover. Testing
  // the full shot here would erase a valid shot whenever its target ducks.
  for (const auto& b : stage.boxes) {
    if (!b.shots || (b.id.rfind(e.id+"-blind-slot-",0) != 0 &&
                     b.id.rfind(e.id+"-blind-panel-",0) != 0)) continue;
    const auto hit = rounded_cast(rotate_y(exit-b.p,-b.yaw),
                                  rotate_y(d,-b.yaw),-b.half,b.half,.060f);
    if (hit.t <= 1) return false;
  }
  return true;
}

void Runtime::sentinels(Game& g) {
  for (auto& e : enemies) {
    if (e.hit_response_ticks) --e.hit_response_ticks;
    e.flash = false;
    if (!e.hp) {
      if (e.shutdown_elapsed < e.windup+80+(hud.assisted ? 18 : 0)) ++e.shutdown_elapsed;
      continue;
    }
    const vec3 centre = g.player.position+vec3(0,Hull/2,0), sight = e.at({0,1.60f,.52f});
    if (!e.attack) {
      vec3 flat = centre-e.p;
      flat.y = 0;
      bool visible = glm::length(centre-sight) <= 18 &&
        glm::dot(flat,e.facing) >= glm::length(flat)*.64278761f;
      if (visible) {
        visible = false;
        for (float y : {.30f,Hull/2,1.45f}) {
          const vec3 point = g.player.position+vec3(0,y,0);
          if (world_cast(sight,point-sight,0,false).t > 1) { visible = true; break; }
        }
      }
      e.visible_ticks = visible ? e.visible_ticks+1 : 0;
      if (e.visible_ticks == 15) {
        e.attack = 1;
        e.target_locked = e.lock_valid = e.released = false;
        world_cue(*this,g,"doomer_warning_"+std::to_string(e.windup+(hud.assisted ? 18 : 0))+":"+e.id,sight,true);
      }
      continue;
    }
    const int windup = e.windup+(hud.assisted ? 18 : 0);
    const int recovery_ticks = e.recovery+(hud.assisted ? 12 : 0);
    const int age = e.attack++;
    if (age == windup-12) {
      e.locked = centre;
      e.target_locked = true;
      e.locked_barrel = e.barrel;
      e.lock_valid = muzzle_clear(e,e.barrel,e.locked);
      if (e.id == "L1-B1" && !e.lock_valid && muzzle_clear(e,-e.barrel,e.locked)) {
        e.locked_barrel = -e.barrel;
        e.lock_valid = true;
      }
      world_cue(*this,g,"doomer_lock:"+e.id,sight,true);
    }
    if (age == windup) {
      e.lock_valid = e.lock_valid && muzzle_clear(e,e.locked_barrel,e.locked);
      if (e.lock_valid) {
        const auto pose = sentinel_barrel(e,e.locked_barrel,windup+15,windup+15);
        rounds.push_back({pose.lip,pose.axis,0,e.damage});
        e.flash_at = pose.lip;
        e.flash = e.released = true;
        e.barrel = -e.locked_barrel;
        world_cue(*this,g,"doomer_sentry_fire",pose.lip,true);
      }
    }
    if (age == windup+5+recovery_ticks) e.attack = e.visible_ticks = 0;
  }
}

float Runtime::projectiles(Game& g, vec3 previous, float terminal) {
  struct PlayerHit { float t; int damage; vec3 from; };
  std::vector<PlayerHit> hostile;
  for (auto& shot : rounds) {
    const float span = std::min(ShotRange-shot.travel,(shot.damage ? 18.f : 90.f)*Dt);
    if (span <= 0) continue;
    const vec3 d = shot.dir*span;
    const auto hit = shot.damage ? world_cast(shot.p,d,.06f,false) : nail_cast(shot.p,d,.01f);
    if (shot.damage && !spawn_grace) {
      const float tick_fraction = span/(18.f*Dt);
      const vec3 displacement = (g.player.position-previous)*tick_fraction;
      const auto body = rounded_cast(shot.p-previous,d-displacement,vec3(0,Radius,0),
                                        vec3(0,Hull-Radius,0),Radius+.06f);
      if (body.t < hit.t && body.t <= 1) {
        hostile.push_back({body.t*tick_fraction,shot.damage,shot.p});
        shot.travel = ShotRange;
        continue;
      }
    }
    if (hit.t <= 1) {
      const vec3 impact = shot.p+d*hit.t;
      if (hit.target >= 0) {
        auto& e = enemies[hit.target];
        const float distance = shot.travel+span*hit.t;
        e.hp = std::max(0,e.hp-(distance <= 7.f+1e-6f ? 24 : 14));
        e.hit_at = impact;
        // sentinels() decrements this on the impact tick, leaving five samples.
        e.hit_response_ticks = e.hp ? 6 : 0;
        if (!e.hp) {
          e.held_attack = e.attack;
          e.shutdown_elapsed = -1; // sentinels() runs later on this same tick
          e.attack = e.visible_ticks = 0;
          e.flash = false;
          cue(g,"doomer_audio_cancel:"+e.id);
        }
        world_cue(*this,g,e.hp ? "doomer_hit" : "doomer_shutdown",impact);
      } else {
        const char* cue = hit.armour ? "doomer_armor" :
                          hit.surface && hit.surface->material == "grate" ? "doomer_impact_grate" : "doomer_impact";
        world_cue(*this,g,cue,impact);
      }
      shot.travel = ShotRange;
    } else {
      shot.p += d;
      shot.travel += span;
    }
  }
  rounds.erase(std::remove_if(rounds.begin(),rounds.end(),
               [](const Round& round) { return round.travel >= ShotRange; }),rounds.end());
  std::stable_sort(hostile.begin(),hostile.end(),
                   [](const PlayerHit& a,const PlayerHit& b) { return a.t < b.t; });
  for (const auto& hit : hostile) {
    if (hit.t > terminal) break;
    hud.health = std::max(0,hud.health-hit.damage);
    hud.damage_ticks = 12;
    const auto aim = aim_from(g,g.player.position);
    const vec3 incoming = hit.from-aim.eye;
    hud.damage_side = glm::length(incoming) > 1e-5f ?
        glm::dot(glm::normalize(incoming),aim.right) : 0;
    if (!hud.health) return hit.t;
    mixed_cue(g,"doomer_player_hit",0,.65f*hud.damage_side);
  }
  return NoHit;
}
}

namespace Doomer {
void Runtime::flush() {
  input = held = {};
  jump_edge = fire_edge = reload_edge = false;
  inhibit_jump = inhibit_fire = inhibit_reload = true;
}

void Runtime::sample(const Input& in) {
  if (!in.jump) inhibit_jump = false;
  if (!in.fire) inhibit_fire = false;
  if (!in.reload) inhibit_reload = false;
  input.move = glm::length(in.move) > 1.f ? glm::normalize(in.move) : in.move;
  input.look += in.look;
  input.jump = in.jump && !inhibit_jump;
  input.fire = in.fire && !inhibit_fire;
  input.reload = in.reload && !inhibit_reload;
  jump_edge |= input.jump && !held.jump;
  fire_edge |= input.fire && !held.fire;
  reload_edge |= input.reload && !held.reload;
  held = input;
}

void Runtime::spawn(Game& g) {
  enemies = stage.sentinels;
  rounds.clear();
  g.player.position = stage.start;
  g.player.velocity = vec3(0);
  g.want = vec3(0);
  g.yaw = stage.yaw;
  g.pitch = 0;
  grounded = true;
  grace = jump_buffer = recovery = cooldown = empty_delay = recoil = 0;
  fresh_fire = false;
  spawn_grace = 30;
  footstep_distance = 0;
  hud.screen = Screen::Gameplay;
  hud.activity = Activity::Playing;
  hud.health = 100;
  hud.ammo = 6;
  hud.reload_tick = hud.damage_ticks = hud.recovery_ticks = 0;
  hud.damage_side = 0;
  hud.assisted = deaths >= 2;
  g.accept = false;
  g.state = "play";
  flush();
}

void Runtime::step(Game& g) {
  if (g.pause_on) return;
  if (hud.activity == Activity::Recovering) {
    ++hud.elapsed_ticks;
    if (hud.damage_ticks) --hud.damage_ticks;
    hud.recovery_ticks = --recovery;
    if (recovery == 0) spawn(g);
    return;
  }
  if (hud.activity != Activity::Playing) return;
  if (std::exchange(entry_pending,false)) cue(g,"doomer_entry");
  const vec3 previous = g.player.position;
  const bool jump = std::exchange(jump_edge,false);
  const bool fire = std::exchange(fire_edge,false);
  const bool reload = std::exchange(reload_edge,false);
  g.yaw = std::remainder(g.yaw-input.look.x*g.look_speed,glm::two_pi<float>());
  const float sign = g.invert_y ? -1.f : 1.f;
  g.pitch = std::clamp(g.pitch-sign*input.look.y*g.look_speed,glm::radians(-85.f),glm::radians(85.f));
  input.look = vec2(0);
  ++hud.elapsed_ticks;
  if (hud.damage_ticks) --hud.damage_ticks;
  move(g,jump);
  if (grounded) {
    footstep_distance += glm::length(vec2(g.player.position.x-previous.x,g.player.position.z-previous.z));
    if (footstep_distance >= 1.8f) {
      footstep_distance -= 1.8f;
      const auto* deck = centre_support(*this,g.player.position);
      cue(g,deck && deck->material == "grate" ? "doomer_step_grate" : "doomer_step_masonry");
    }
  }
  if (spawn_grace > 0) {
    const vec2 offset(g.player.position.x-stage.start.x,g.player.position.z-stage.start.z);
    if (glm::dot(offset,offset) > 2.25f) spawn_grace = 0;
  }
  const float crossing = gate_time(previous,g.player.position);
  const auto downward_crossing = [&](float y) {
    return previous.y >= y && g.player.position.y < y ?
      (previous.y-y)/(previous.y-g.player.position.y) : NoHit;
  };
  float fall = downward_crossing(-4.f);
  if (stage.number == 2) {
    const float well = downward_crossing(-1.50f);
    if (std::isfinite(well)) {
      const vec3 at = glm::mix(previous,g.player.position,well);
      if (at.x >= 22.5f && at.x <= 25.5f && at.z >= 30.f && at.z <= 34.f) fall = well;
    }
  }
  if (!std::isfinite(crossing) && !std::isfinite(fall)) weapon(g,fire,reload);
  const float death = projectiles(g,previous,std::min(crossing,fall));
  if (spawn_grace) --spawn_grace;

  if (std::isfinite(std::min(death,fall)) && std::min(death,fall) <= crossing) {
    const bool combat = death <= fall;
    cue(g,"doomer_audio_cut");
    if (combat) {
      ++deaths;
      const float pan = .65f*hud.damage_side;
      mixed_cue(g,"doomer_player_hit",0,pan);
      mixed_cue(g,"doomer_death",-3,pan);
    } else cue(g,"doomer_fall");
    g.player.position = glm::mix(previous,g.player.position,std::min(death,fall));
    recovery = hud.recovery_ticks = 48;
    hud.activity = Activity::Recovering;
    flush();
    return;
  }
  if (std::isfinite(crossing)) {
    crossing_adjustment += double(crossing) - 1.0;
    g.player.position = glm::mix(previous,g.player.position,crossing);
    flush();
    cue(g,"doomer_audio_cut");
    cue(g,"doomer_gate");
    cue(g,"doomer_gate_accent");
    if (stage.number == 1) {
      hud.activity = Activity::Loading;
      transfer_ticks = 3;
      g.state = "loading";
    } else {
      hud.screen = Screen::Results;
      hud.activity = Activity::Ready;
      g.state = "win";
      cue(g,"doomer_finish");
      if (g.mouse) g.mouse(false);
    }
    return;
  }
  sentinels(g);
}
}

#include "doomer_render.inc"
