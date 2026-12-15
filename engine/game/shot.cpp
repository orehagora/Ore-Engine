// aim_power_shot (shot.h): a shot aimed with a heading and a loft and struck with a power gauge, the arc shown first.
#include "shot.h"
#include "achievements.h"
#include "game.h"
#include "gdmath.h"
#include "gl.h"
#include "physics.h"
#include "ps1.h"
#include "sandbox.h"
#include "ui_kit.h"
#include <SDL3/SDL_scancode.h>
#include <algorithm>
using nlohmann::json;
using namespace gd;

static const glm::vec3 UPV(0, 1, 0);
static glm::vec3 hzv(glm::vec3 v) { return {v.x, 0, v.z}; }
static float jnum(const json& j, const char* k, float fb) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<float>() : fb; }
static glm::vec3 facing(const Game& g) { return g.fp ? glm::vec3(-sinf(g.yaw), 0, -cosf(g.yaw)) : glm::vec3(sinf(g.body_yaw), 0, cosf(g.body_yaw)); }

std::shared_ptr<Shot> Shot::make(const json& rec) {
  if (!rec.is_object() || !rec.contains("shot") || !rec["shot"].is_object() || !rec.contains("physics")) return nullptr; // the ball is the physics base's
  auto s = std::make_shared<Shot>();
  s->spec = rec["shot"];
  return s;
}
float Shot::num(const char* group, const char* k, float fb) const { return jnum(group ? spec.value(group, json::object()) : spec, k, fb); }
float Shot::speed(float p) const { return num("power", "min", 4) + (num("power", "max", 24) - num("power", "min", 4)) * std::clamp(p, 0.0f, 1.0f); }
std::vector<float> Shot::lofts() const {
  std::vector<float> l;
  if (spec.contains("loft") && spec["loft"].is_array())
    for (auto& v : spec["loft"])
      if (v.is_number()) l.push_back(v.get<float>());
  if (l.empty()) l = {25, 40, 55};
  return l;
}

bool Shot::solve(float len, float dy, float gravity, float deg, float& speed) {
  float c = cosf(glm::radians(deg)), den = 2 * c * c * (len * tanf(glm::radians(deg)) - dy);
  if (den <= 1e-4f || len < 0.05f) return false;
  speed = len * sqrtf(gravity / den);
  return true;
}

int Shot::ball(const Game& g) const {
  if (!g.phys) return -1;
  std::string id = spec.value("body", "");
  int best = -1;
  float bd = num(nullptr, "reach", 2.2f);
  for (int i = 0; i < (int)g.phys->bodies.size(); i++) {
    const PBody& b = g.phys->bodies[i];
    float d = glm::length(hzv(b.p - g.player.position));
    if (b.sphere && !b.broken && (id.empty() || b.id == id) && d <= bd) bd = d, best = i;
  }
  return best;
}

bool Shot::fire(Game& g, int i, glm::vec3 heading, float deg, float v) {
  if (!g.phys || i < 0 || i >= (int)g.phys->bodies.size() || cool > 0) return false;
  Physics& P = *g.phys;
  PBody& b = P.bodies[i];
  glm::vec3 h = normalized(hzv(heading));
  float c = glm::radians(deg), mass = num(nullptr, "mass", 8), f = (1 + b.bounce) / (1 + b.mass / mass); // what share of the club's speed the ball leaves with
  glm::vec3 n = h * cosf(c) + UPV * sinf(c);
  P.wake(b);
  b.v = glm::vec3(0);
  P.strike(b.p - n * (b.r + 0.1f), 0.2f, n * (v / f), mass); // the club: a small heavy sphere just behind the ball, moving along the shot
  b.w = glm::cross(UPV, hzv(b.v)) / b.r;
  aim = h, cool = 0.6, shots++;
  if (g.happened) g.happened("shot", b.id);
  return true;
}

void Shot::tick(Game& g, float dt) {
  cool -= dt;
  if (g.ai || g.typing || !g.keys || g.state != "play" || !g.phys) return;
  bool z = g.held("shot"), pg = g.held("loft");
  if (pg && !p_was) loft_i = (loft_i + 1) % (int)lofts().size();
  p_was = pg;
  int i = ball(g);
  if (z && i >= 0) {
    if (!charging) charging = true, power = 0, dir = 1;
    power += dir * num("power", "rate", 0.9f) * dt;
    if (power >= 1) power = 1, dir = -1;
    if (power <= 0) power = 0, dir = 1;
  } else if (charging) {
    charging = false;
    if (i >= 0) fire(g, i, facing(g), loft(), speed(power));
  }
}

glm::vec3 Shot::bot(Game& g, glm::vec3 want) {
  goal_line = doing = "";
  Physics& P = *g.phys;
  if (P.goals.empty()) return P.bot(g, want); // nothing to aim at: the physics base's own kick
  const PGoal& gl = P.goals[0];
  int i = gl.body;
  if (i < 0) // any body: the nearest ball
    for (int k = 0, n = (int)P.bodies.size(); k < n; k++)
      if (P.bodies[k].sphere && !P.bodies[k].broken && (i < 0 || glm::length(hzv(P.bodies[k].p - g.player.position)) < glm::length(hzv(P.bodies[i].p - g.player.position)))) i = k;
  if (i < 0 || P.bodies[i].broken) return want;
  PBody& b = P.bodies[i];
  goal_line = "shoot the " + b.id + " into the goal (" + std::to_string(P.scored) + " so far)";
  glm::vec3 to = hzv(b.p - g.player.position), at = hzv(gl.at_now - b.p);
  if (glm::length(to) > num(nullptr, "reach", 2.2f) * 0.65f) return doing = "walk to the " + b.id, normalized(to);
  if (glm::length(b.v) > 0.8f || cool > 0) return doing = "wait for the " + b.id + " to settle", glm::vec3(0);
  float len = glm::length(at), dy = gl.at_now.y - b.p.y, vmax = speed(1), best = 1e9f, deg = 45, v = vmax;
  for (float d : lofts())
    if (float s; solve(len, dy, P.gravity, d, s) && s < best && s <= vmax) best = s, deg = d, v = s;
  if (best > 1e8f) deg = 45, v = vmax; // out of range: as far as it goes, then again from there
  float p = (v - speed(0)) / (speed(1) - speed(0));
  if (!g.fp) g.body_yaw = atan2f(at.x, at.z);
  if (fire(g, i, at, deg, v)) doing = "aim " + std::to_string((int)deg) + " degrees, power " + std::to_string((int)(std::clamp(p, 0.0f, 1.0f) * 100)) + "% at the goal " + std::to_string((int)len) + " m away";
  return glm::vec3(0);
}

void Shot::render(const Game& g) const {
  int n = (int)num(nullptr, "preview", 22);
  if (n <= 0 || g.ai || g.state != "play") return;
  int i = ball(g);
  if (i < 0) return;
  static GLuint white = 0;
  if (!white) {
    uint8_t px[4] = {255, 255, 255, 255};
    white = texture_create(px, 1, 1);
  }
  const PBody& b = g.phys->bodies[i];
  glm::vec3 v = (normalized(hzv(facing(g))) * cosf(glm::radians(loft())) + UPV * sinf(glm::radians(loft()))) * speed(charging ? power : 0.5f);
  Material m;
  m.tex = white, m.unsnapped = true;
  Mesh box = godot_mesh(false, 0);
  for (int k = 1; k <= n; k++) {
    glm::vec3 p = at(b.p, v, g.phys->gravity, k * 0.12f);
    if (p.y < b.p.y - 0.3f) break;
    m.tint = glm::mix(glm::vec3(1), glm::vec3(1, 0.3f, 0.2f), (float)k / n);
    ps1_draw(box, m, glm::scale(glm::translate(glm::mat4(1), p), glm::vec3(0.1f)));
  }
}

void Shot::hud(const Game& g, UiCanvas& cv) const {
  if (g.ai || g.state != "play" || (!charging && ball(g) < 0)) return;
  float x = cv.w * 0.5f - 60, y = cv.h - 34.0f;
  Ui::bar(cv, x, y, 120, 8, power, glm::vec4(0.3f + 0.7f * power, 1 - 0.7f * power, 0.2f, 1), "POWER");
  Ui::text(cv, x, y - 10, std::to_string((int)loft()) + " DEG  " + g.key_name("shot") + ": HOLD, LET GO", glm::vec4(1), 8, 1, 120);
}

json Shot::achievements(const json& rec, json list) {
  if (!rec.is_object() || !rec.contains("shot") || !list.is_array() || !rec.contains("physics")) return list;
  list.push_back({{"id", "first_shot"}, {"name", "Tee Off"}, {"at", "/ev/shot"}, {"plan", "stand at the ball and strike it"}});
  if (rec["physics"].contains("goals")) list.push_back({{"id", "shot_home"}, {"name", "Dead Eye"}, {"at", "/ev/scored"}, {"plan", "aim the arc at the goal and strike"}});
  return list;
}
