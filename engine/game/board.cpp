// board_trick_sports (board.h): ramps, flips and spins, rail grinds with balance, a combo score, on the vehicle mover's board kind.
#include "board.h"
#include "game.h"
#include "gdmath.h"
#include "gl.h"
#include "ps1.h"
#include "sandbox.h"
#include "ui_kit.h"
#include "vehicle.h"
#include <SDL3/SDL_scancode.h>
#include <algorithm>
using nlohmann::json;
using namespace gd;

static const glm::vec3 UPV(0, 1, 0);
static glm::vec3 hzv(glm::vec3 v) { return {v.x, 0, v.z}; }
static float jnum(const json& j, const char* k, float fb) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<float>() : fb; }
static glm::vec2 jv2(const json& j, const char* k, glm::vec2 fb) { return j.is_object() && j.contains(k) && j[k].is_array() && j[k].size() > 1 ? glm::vec2(j[k][0].get<float>(), j[k][1].get<float>()) : fb; }
static void tell(Game& g, const std::string& e, const std::string& w) { if (g.happened) g.happened(e, w); }

std::shared_ptr<Board> Board::make(const json& rec) {
  if (!rec.is_object() || !rec.contains("board") || !rec["board"].is_object() || !rec.contains("vehicles")) return nullptr;
  auto b = std::make_shared<Board>();
  b->spec = rec["board"];
  b->kind = b->spec.value("kind", "board");
  for (const json& r : b->spec.value("ramps", json::array()))
    b->ramps.push_back({jv2(r, "at", {0, -12}), jv2(r, "size", {4, 6}), glm::radians(jnum(r, "yaw", 0)), jnum(r, "height", 1.5f)});
  for (const json& r : b->spec.value("rails", json::array())) {
    glm::vec2 a = jv2(r, "from", {0, -30}), c = jv2(r, "to", {0, -40});
    float h = jnum(r, "height", 0.6f);
    b->rails.push_back({{a.x, h, a.y}, {c.x, h, c.y}, h});
  }
  return b;
}

float Board::num(const char* group, const char* k, float fb) const {
  static const json none = json::object();
  return jnum(group ? (spec.contains(group) ? spec.at(group) : none) : spec, k, fb);
}

void Board::setup(Game& g) {
  base = 0;
  if (g.rides)
    for (const Ride& r : g.rides->list)
      if (r.kind == kind) { base = r.home.y; break; }
  for (Rail& r : rails) r.a.y = r.b.y = base + r.h;
  air = false, grind = -1, flipped = false, chain.clear(), in_air.clear(), score = best = tricks = bails = grinds = 0, window = stun = 0, next = stage = 0, feat_t = 0, said = goal_line = doing = "";
}

static glm::vec3 fwd_of(float yaw) { return {-sinf(yaw), 0, -cosf(yaw)}; }

float Board::floor(float x, float z, float y, float h) const {
  for (const Ramp& r : ramps) {
    glm::vec3 f = fwd_of(r.yaw), d(x - r.at.x, 0, z - r.at.y);
    float u = glm::dot(d, f), s = glm::dot(d, glm::vec3(f.z * -1, 0, f.x)), L = r.size.y;
    if (fabsf(u) > L * 0.5f || fabsf(s) > r.size.x * 0.5f) continue;
    float top = base + r.height * (u + L * 0.5f) / L;
    if (top <= y + 0.5f) h = std::max(h, top); // a side that rises above the rider is a wall, not a floor
  }
  return h;
}

bool Board::clean(float spin, float tol) {
  float m = fabsf(fmodf(spin, (float)PI));
  return std::min(m, (float)PI - m) < tol;
}

float Board::lean(float bal, float t, float phase, float steer, float drift, float unstable, float control) {
  return drift * sinf(t * 3.1f + phase) + unstable * bal + control * steer;
}

void Board::_add(Game& g, const std::string& name, int pts) {
  chain.push_back({name, pts});
  tricks++, window = num(nullptr, "window", 2.0f);
  said = name + " +" + std::to_string(pts), said_t = 1.5;
  tell(g, "trick", name);
}

void Board::_bank(Game& g) {
  int sum = 0;
  for (auto& c : chain) sum += c.second;
  int mult = (int)chain.size(), total = sum * mult;
  score += total, best = std::max(best, total);
  said = (mult >= 2 ? "COMBO x" + std::to_string(mult) + " " : "") + "+" + std::to_string(total), said_t = 2.0;
  chain.clear(), window = 0;
  if (mult >= 2) tell(g, "combo", std::to_string(mult));
}

void Board::_bail(Game& g, Ride& r, const std::string& why) {
  bails++, stun = 1.0, grind = -1, air = false;
  chain.clear(), in_air.clear(), window = 0, flip_t = -1, spin = 0;
  r.pitch = 0, r.vel.x *= 0.15f, r.vel.z *= 0.15f, r.yaw = yaw0;
  said = why, said_t = 1.5;
  tell(g, "bail", why);
}

// A rail under the rider: low over it, not rising, going along it, over its length.
bool Board::_rail_under(const Ride& r, int& which, float& s) const {
  glm::vec3 v = hzv(r.vel);
  float sp = glm::length(v);
  if (sp < 2 || r.vel.y > 0.5f) return false;
  for (int i = 0; i < (int)rails.size(); i++) {
    glm::vec3 a = rails[i].a, d = rails[i].b - a, p = r.pos - a;
    float len = glm::length(hzv(d)), t = glm::dot(hzv(p), hzv(d)) / (len * len);
    glm::vec3 near = hzv(a) + hzv(d) * std::clamp(t, 0.0f, 1.0f);
    if (t < 0.02f || t > 0.98f || glm::length(hzv(r.pos) - near) > 0.7f || r.pos.y < a.y - 0.2f || r.pos.y > a.y + 0.35f || fabsf(glm::dot(v / sp, hzv(d) / len)) < 0.6f) continue;
    which = i, s = t;
    return true;
  }
  return false;
}

void Board::_land(Game& g, Ride& r, bool onto_rail) {
  bool trick = !in_air.empty() || spin != 0 || flip_t >= 0;
  bool ok = clean(spin) && flip_t < 0;
  r.pitch = 0;
  if (trick && !ok) return _bail(g, r, flip_t >= 0 ? "FLIP NOT DONE" : "BAD LANDING");
  r.yaw = yaw0;
  for (auto& t : in_air) _add(g, t.first, t.second);
  if (!in_air.empty()) tell(g, "landed_trick", std::to_string(in_air.size()));
  in_air.clear(), air = false, spin = 0, halves = 0;
  int which = 0;
  float s = 0;
  if (onto_rail && _rail_under(r, which, s)) {
    glm::vec3 d = rails[which].b - rails[which].a;
    grind = which, grind_dir = glm::dot(hzv(r.vel), hzv(d)) >= 0 ? 1 : -1, grind_s = s, grind_v = std::max(4.0f, glm::length(hzv(r.vel))), bal = 0, grind_t = 0, grinds++;
    _add(g, "grind", (int)num("points", "grind", 100));
    tell(g, "grind", std::to_string(which));
  }
}

void Board::_grind(Game& g, Ride& r, float dt) {
  const Rail& R = rails[grind];
  glm::vec3 d = R.b - R.a, dir = normalized(d) * (float)grind_dir;
  float len = glm::length(d), steer = 0;
  grind_t += dt, grind_s += grind_dir * grind_v * dt / len;
  if (!g.ai && g.keys) steer = (float)(g.keys[SDL_SCANCODE_D] || g.keys[SDL_SCANCODE_RIGHT]) - (float)(g.keys[SDL_SCANCODE_A] || g.keys[SDL_SCANCODE_LEFT]);
  else steer = -std::clamp(bal * 6.0f, -1.0f, 1.0f);
  bal += lean(bal, (float)grind_t, (float)grind, steer, num("balance", "drift", 0.9f), num("balance", "unstable", 1.2f), num("balance", "control", 3.0f)) * dt;
  if (fabsf(bal) >= 1) {
    r.pos.y = base, r.ground = true;
    return _bail(g, r, "FELL OFF THE RAIL");
  }
  bool end = grind_s <= 0 || grind_s >= 1;
  grind_s = std::clamp(grind_s, 0.0f, 1.0f);
  r.pos = R.a + d * grind_s, r.prev = r.pos, r.vel = dir * grind_v, r.yaw = atan2f(-dir.x, -dir.z), r.cam_yaw = r.yaw;
  r.ground = !end, r.air = 0;
  if (!chain.empty()) chain.back().second += (int)(num("points", "grind_s", 80) * dt + 0.5f);
  if (end) { // off the end with a hop
    r.vel.y = 3, grind = -1, air = false, window = num(nullptr, "window", 2.0f), r.pos.y += 0.05f;
    said = "GRIND " + std::to_string((int)grind_t) + "." + std::to_string((int)(grind_t * 10) % 10) + " S", said_t = 1.5;
  }
  g.player.position = r.pos, g.player.velocity = r.vel, g.player.on_floor = r.ground;
}

void Board::tick(Game& g, float dt) {
  said_t -= dt;
  Rides* R = g.rides.get();
  int ri = R ? R->riding : -1;
  if (ri < 0 || R->list[ri].kind != kind || g.state != "play") {
    air = false, grind = -1;
    if (!chain.empty() && (window -= dt) <= 0) _bank(g);
    return;
  }
  Ride& r = R->list[ri];
  bool bot = g.ai;
  stun -= dt;
  if (stun > 0) { // a bail: nobody rides for a second
    r.vel.x *= 0.9f, r.vel.z *= 0.9f;
    return;
  }
  if (bot && (!ramps.empty() || !rails.empty())) { // the course: each ramp, each rail, again
    int n = (int)(ramps.size() + rails.size());
    next %= n, feat_t += dt;
    glm::vec3 from, to, f;
    if (next < (int)ramps.size()) {
      const Ramp& p = ramps[next];
      glm::vec3 c(p.at.x, base, p.at.y);
      f = fwd_of(p.yaw), from = c - f * (p.size.y * 0.5f + 6), to = c + f * (p.size.y * 0.5f + 4), rail_feat = false;
    } else {
      const Rail& l = rails[next - (int)ramps.size()];
      bool fa = glm::length(hzv(r.pos - l.a)) < glm::length(hzv(r.pos - l.b));
      glm::vec3 p0 = fa ? l.a : l.b, p1 = fa ? l.b : l.a;
      f = normalized(hzv(p1 - p0)), from = hzv(p0) - f * 6.0f, to = hzv(p1) + f * 4.0f, ent = p0, rail_feat = true;
    }
    from.y = to.y = base, fdir = f, tgt = stage == 0 ? from : to;
    if (stage == 0 && (glm::length(hzv(r.pos - from)) < 2.5f || feat_t > 14)) stage = 1, feat_t = feat_t > 14 ? 0 : feat_t;
    else if (stage == 1 && (glm::dot(hzv(r.pos - to), f) > -1.5f || feat_t > 14)) next++, stage = 0, feat_t = 0, jumped = false;
    goal_line = "ride the course: tricks off the ramps, grind the rails, " + std::to_string(score) + " points";
  }
  if (grind >= 0) return _grind(g, r, dt);
  if (!r.ground) {
    if (!air) { // took off
      air = true, air_t = 0, spin = spin_to = 0, flip_t = -1, halves = 0, yaw0 = r.yaw, cam0 = r.cam_yaw, in_air.clear(), t_was = true;
      if (bot && !rail_feat) { // the air it has decides: a flip and a half turn, a flip and a full turn, or just the hop
        float gr = r.num("gravity", 22), est = (r.vel.y + sqrtf(std::max(0.0f, r.vel.y * r.vel.y + 2 * gr * (r.pos.y - base)))) / gr;
        spin_to = est >= 0.95f ? 2 * (float)PI : est >= 0.5f ? (float)PI : 0;
        t_was = est < 0.5f ? true : false;
        doing = est >= 0.5f ? "in the air: flip and spin " + std::to_string((int)(spin_to * 57.3f / 10) * 10) + " degrees" : "";
      }
    }
    int w = 0;
    float s = 0;
    if (_rail_under(r, w, s)) return _land(g, r, true);
    air_t += dt;
    bool key = false;
    float dir = 0;
    if (!bot && g.keys && !g.typing) {
      key = g.held("trick");
      dir = (float)(g.keys[SDL_SCANCODE_D] || g.keys[SDL_SCANCODE_RIGHT]) - (float)(g.keys[SDL_SCANCODE_A] || g.keys[SDL_SCANCODE_LEFT]);
    } else if (bot) key = spin_to > 0 && air_t > 0.05 && flips == 0 && flip_t < 0, dir = fabsf(spin) < spin_to ? 1.0f : 0.0f;
    if (key && !t_was && flip_t < 0 && air_t > 0.03) flip_t = 0, flips++;
    t_was = key;
    if (flip_t >= 0) {
      flip_t += dt / num(nullptr, "flip_time", 0.45f);
      r.pitch = 2 * (float)PI * (float)std::min(flip_t, 1.0);
      if (flip_t >= 1) in_air.push_back({"kickflip", (int)num("points", "flip", 150)}), flip_t = -1, r.pitch = 0;
    }
    if (dir != 0) {
      spin += dir * glm::radians(num(nullptr, "spin_rate", 540)) * dt;
      if (bot) spin = std::min(spin, spin_to);
    }
    while (halves < (int)(fabsf(spin) / (float)PI)) { // a half turn done: 180, 360...
      halves++;
      in_air.push_back({std::to_string(halves * 180), (int)num("points", "spin", 100)});
    }
    r.yaw = yaw0 + spin, r.cam_yaw = cam0;
    return;
  }
  if (air) _land(g, r, false);
  else if (r.pitch != 0) r.pitch = 0;
  if (!chain.empty() && !air && (window -= dt) <= 0) _bank(g);
  if (bot && rail_feat && stage == 1 && !jumped && r.ground) { // the ollie, a little before the rail
    float ahead = glm::dot(hzv(ent - r.pos), fdir);
    if (ahead > 0 && ahead < glm::length(hzv(r.vel)) * 0.12f + 0.3f && r.num("jump") > 0) {
      r.vel.y = sqrtf(2 * r.num("gravity", 22) * r.num("jump")), r.ground = false, r.air = 0, jumped = true;
    }
  }
}

glm::vec3 Board::aim(Game& g) {
  if (!g.ai || !g.rides || g.rides->riding < 0 || g.rides->list[g.rides->riding].kind != kind || (ramps.empty() && rails.empty())) return glm::vec3(INF);
  return tgt;
}

// ---------- drawing ----------
static GLuint white_tex() {
  static GLuint t = 0;
  if (!t) {
    uint8_t px[4] = {255, 255, 255, 255};
    t = texture_create(px, 1, 1);
  }
  return t;
}

void Board::render(const Game& g) const {
  (void)g;
  if (ramps.empty() && rails.empty()) return;
  Material m;
  m.tex = white_tex(), m.unsnapped = true;
  Mesh box = godot_mesh(false, 0);
  for (const Ramp& r : ramps) { // a slab leaning up along its heading, and the block under its high end
    float L = r.size.y, a = atanf(r.height / L), hyp = sqrtf(L * L + r.height * r.height);
    glm::mat4 at = glm::rotate(glm::translate(glm::mat4(1), {r.at.x, base + r.height * 0.5f, r.at.y}), r.yaw, UPV);
    m.tint = glm::vec3(0.55f, 0.5f, 0.42f);
    ps1_draw(box, m, glm::scale(glm::rotate(at, a, glm::vec3(1, 0, 0)), {r.size.x, 0.12f, hyp}));
    m.tint = glm::vec3(0.4f, 0.37f, 0.32f);
    ps1_draw(box, m, glm::scale(glm::translate(at, {0, -r.height * 0.25f, -L * 0.5f + 0.1f}), {r.size.x, r.height * 0.5f, 0.2f}));
  }
  for (const Rail& r : rails) {
    glm::vec3 d = r.b - r.a, c = (r.a + r.b) * 0.5f;
    m.tint = glm::vec3(0.75f, 0.78f, 0.82f);
    ps1_draw(box, m, glm::scale(looking_at(c, d, UPV), {0.1f, 0.1f, glm::length(d)}));
    m.tint = glm::vec3(0.3f);
    for (float t : {0.0f, 1.0f}) {
      glm::vec3 p = r.a + d * t;
      ps1_draw(box, m, glm::scale(glm::translate(glm::mat4(1), {p.x, (p.y + base) * 0.5f, p.z}), {0.12f, p.y - base, 0.12f}));
    }
  }
}

void Board::hud(const Game& g, UiCanvas& cv) const {
  if (!g.rides || g.rides->riding < 0 || g.rides->list[g.rides->riding].kind != kind || g.state != "play") return;
  int sum = 0;
  for (auto& c : chain) sum += c.second;
  Ui::text(cv, 4, 12, "SCORE " + std::to_string(score) + (chain.empty() ? "" : "   COMBO x" + std::to_string(chain.size()) + " " + std::to_string(sum * (int)chain.size())), glm::vec4(1, 0.9f, 0.3f, 1), 8, 0, 0);
  if (said_t > 0 && !said.empty()) Ui::text(cv, 0, cv.h * 0.28f, said, glm::vec4(1), 8, 1, (float)cv.w);
  if (grind >= 0) Ui::bar(cv, cv.w * 0.5f - 50, cv.h * 0.7f, 100, 8, (bal + 1) * 0.5f, glm::vec4(0.3f + 0.7f * fabsf(bal), 1 - 0.7f * fabsf(bal), 0.2f, 1), "BALANCE");
}

json Board::achievements(const json& rec, json list) {
  if (!rec.is_object() || !rec.contains("board") || !rec.contains("vehicles") || !list.is_array()) return list;
  list.push_back({{"id", "first_trick"}, {"name", "First Trick"}, {"at", "/ev/trick"}, {"plan", "ride off a ramp and land a flip or a spin"}});
  list.push_back({{"id", "first_grind"}, {"name", "Grinder"}, {"at", "/ev/grind"}, {"plan", "land on a rail and hold the balance"}});
  list.push_back({{"id", "combo_two"}, {"name", "Combo"}, {"at", "/ev/combo"}, {"plan", "two tricks in a row without a bail"}});
  return list;
}
