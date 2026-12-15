// Base forced_scroll_stage (scroll.h): the stage that runs on its own, its segment generator, bullet patterns, the
// fail and win rules, the auto-player that keeps up (lanes, jumps, flaps, dodges), the counter and the boxes drawn.
// The rules run on the fixed step from Game::physics; draw() and hud() only read.
#include "scroll.h"
#include "combat.h"
#include "game.h"
#include "gdmath.h"
#include "guns.h"
#include "hud.h"
#include "log.h"
#include "ps1.h"
#include "side.h"
#include "waves.h"
#include <algorithm>
using nlohmann::json;
using namespace gd;

static float num(const json& j, const char* k, float fb) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<float>() : fb; }
static float at_(const json& a, int i, float fb) { return a.is_array() && (int)a.size() > i && a[i].is_number() ? a[i].get<float>() : fb; }
static const json& defaults() {
  static const json t = read_json(res_path("res://game/scroll.json")); // thread-safe once
  return t;
}
static const glm::vec3 UP{0, 1, 0};
constexpr float R = 0.32f; // the body's round side (0.3) and a hair: touching counts

std::shared_ptr<Scroll> Scroll::make(Game& g) {
  const json& r = g.rec;
  if (!r.contains("scroll") || !r["scroll"].is_object() || g.box) return nullptr; // shortcut: no block-sandbox stage (its own body and voxel world)
  auto sp = std::make_shared<Scroll>();
  Scroll& c = *sp;
  c.p = defaults().value("defaults", json::object());
  for (auto& [k, v] : r["scroll"].items()) c.p[k] = v;
  const json& p = c.p;
  c.window = p.value("mode", "push") == "window", c.face = p.value("face", false), c.floor_fails = p.value("floor", "") == "fail", c.side = g.side != nullptr;
  c.speed = num(p, "speed", 6), c.ramp = num(p, "ramp", 0), c.top = std::max(c.speed, num(p, "max", 12)), c.catch_ = num(p, "catch", 3), c.pit = num(p, "pit", 4);
  c.flap = num(p, "flap", 0), c.lift = num(p, "lift", 0), c.ceiling = num(p, "ceiling", 0), c.length = num(p, "length", 0);
  c.fail_damage = num(p, "fail_damage", 4), c.grace = num(p, "grace", 1), c.ahead_at = num(p, "spawn_ahead", 14), c.mark_every = std::max(1.0f, num(p, "mark", 50));
  json d = p.value("dir", json());
  glm::vec2 dv = d.is_array() && d.size() == 2 ? glm::vec2(at_(d, 0, 0), at_(d, 1, -1)) : c.side ? glm::vec2(1, 0) : glm::vec2(0, -1);
  if (c.side) dv = {dv.x < 0 ? -1.0f : 1.0f, 0}; // the side view plays along x only
  c.dir = normalized(glm::vec3(dv.x, 0, dv.y)), c.across = {-c.dir.z, 0, c.dir.x};
  json w = p.value("window", json());
  c.win = {at_(w, 0, 4), at_(w, 1, 4), at_(w, 2, 6)};
  for (auto& l : p.value("lanes", json::array()))
    if (l.is_number()) c.lanes.push_back(l.get<float>());
  json sg = p.value("segments", json());
  if (sg.is_string()) {
    std::string name = sg;
    sg = defaults().value("segments", json::object()).value(name, json());
    if (!sg.is_object()) log_line("scroll: no segments called %s in game/scroll.json", name.c_str());
  }
  c.seg = sg.is_object() ? sg : json();
  c.rng = GodotRng((uint64_t)num(c.seg, "seed", 1));
  c.slots.resize(c.seg.is_object() ? (size_t)std::max(1.0f, num(c.seg, "pool", 48)) : 0);
  json pats = json::array(); // each pattern with its shape's and the defaults' numbers filled in once
  for (auto& q : p.value("patterns", json::array())) {
    if (!q.is_object()) continue;
    json m = defaults().value("pattern", json::object());
    std::string shape = q.value("shape", m.value("shape", "aimed"));
    const json fill = defaults().value("shapes", json::object()).value(shape, json::object()); // held: a range-for over a temporary's items() reads freed memory (the scroll-check spin)
    for (auto& [k, v] : fill.items()) m[k] = v;
    for (auto& [k, v] : q.items()) m[k] = v;
    pats.push_back(m);
  }
  c.p["patterns"] = pats;
  if (g.side) g.side->has_bounds = false; // the stage is the bound: the side view's level extent would stop it
  c.origin = g.player.position;          // Game::_reset put the body at the start
  c.restart(g);
  return sp;
}

float Scroll::dist(const Game& g) { return g.scroll ? g.scroll->s : 1e30f; }

glm::vec3 Scroll::ahead(const Game& g, float u) {
  const Scroll& c = *g.scroll;
  glm::vec3 q = c.origin + c.dir * (c.s + (c.window ? c.win.y : 0) + c.ahead_at);
  if (!c.side) q += c.across * (u * (c.window ? c.win.z : 4.0f));
  return q;
}

glm::vec3 Scroll::view(const Game& g) {
  if (!g.scroll || !g.scroll->window) return g.player.position;
  const Scroll& c = *g.scroll;
  glm::vec3 q = c.origin + c.dir * c.s;
  q.y = g.player.position.y;
  return q;
}

static void park(Game& g, int i) { g.level.solids[i] = {glm::vec3(1e6f, -1e4f, 1e6f), glm::vec3(0.1f), 0}; }
static Solid solid_of(const Scroll& c, const Scroll::Box& b) { // the box in the world, as the level's boxes are
  glm::vec3 mid = c.origin + c.dir * ((b.a0 + b.a1) * 0.5f) + c.across * ((b.l0 + b.l1) * 0.5f);
  mid.y = (b.y0 + b.y1) * 0.5f;
  glm::vec3 e(b.a1 - b.a0, b.y1 - b.y0, b.l1 - b.l0); // along, up, across
  if (fabsf(c.dir.x) > 0.99f) return {mid, e, 0};
  if (fabsf(c.dir.z) > 0.99f) return {mid, {e.z, e.y, e.x}, 0};
  return {mid, {e.z, e.y, e.x}, atan2f(-c.across.z, c.across.x)}; // local x across
}

void Scroll::place(Game& g, int i, const Box& b) {
  slots[i] = b;
  if (b.solid) g.level.solids[first + i] = solid_of(*this, b);
  else park(g, first + i);
}

static void ensure(Scroll& c, Game& g) { // the boxes' slots at the end of the level's solids (again if the editor built the level again)
  if (c.first >= 0 && (int)g.level.solids.size() >= c.first + (int)c.slots.size()) return;
  c.first = (int)g.level.solids.size();
  g.level.solids.resize(c.first + c.slots.size());
  for (int i = 0; i < (int)c.slots.size(); i++) c.slots[i].seg = -1, park(g, c.first + i);
}

// The segment generator: segments laid ahead of the stage up to "ahead" m, those "behind" m back taken away.
void Scroll::lay(Game& g) {
  if (!seg.is_object() || !seg["list"].is_array() || seg["list"].empty()) return;
  const json& list = seg["list"];
  float ahead = num(seg, "ahead", 50), behind = num(seg, "behind", 10);
  int calm = (int)num(seg, "calm", 0);
  for (int guard = 0; next < s + ahead && guard < 16; guard++) {
    float total = 0, pick;
    for (auto& t : list) total += num(t, "weight", 1);
    pick = rng.randf() * total;
    const json* t = &list[0];
    for (auto& x : list)
      if ((pick -= num(x, "weight", 1)) <= 0) { t = &x; break; }
    auto range2 = [&](const char* k) { json r = t->value(k, json()); return r.is_array() && r.size() == 2 ? rng.range(at_(r, 0, 0), at_(r, 1, 0)) : 0.0f; };
    float len = std::max(0.5f, num(*t, "len", 10)), rise = range2("rise"), shift = range2("shift");
    int id = ++segs;
    for (auto& bx : t->value("boxes", json::array())) {
      bool fl = bx.value("floor", false);
      if (id <= calm && !fl) continue; // the first few: only the floor
      json at = bx.value("at", json::array()), sz = bx.value("size", json::array());
      float l = at_(at, 2, 0) + (fl ? 0 : shift);
      if (bx.value("lane", false) && !lanes.empty()) l = lanes[rng.next() % lanes.size()];
      glm::vec3 mid = origin + dir * (next + at_(at, 0, 0)) + across * l;
      Box b;
      b.seg = id, b.a0 = next + at_(at, 0, 0) - at_(sz, 0, 1) * 0.5f, b.a1 = b.a0 + at_(sz, 0, 1), b.l0 = l - at_(sz, 2, 1) * 0.5f, b.l1 = b.l0 + at_(sz, 2, 1);
      b.y0 = (g.has_gen ? (float)g.gen.surface(mid.x, mid.z) : origin.y) + at_(at, 1, 0) + (fl ? 0 : rise), b.y1 = b.y0 + at_(sz, 1, 1);
      b.hurt = bx.value("hurt", false), b.solid = bx.value("solid", true), b.colour = hex_colour(bx.value("c", "#888888"));
      int k = -1; // a free slot, else the one furthest behind
      for (int i = 0; i < (int)slots.size() && k < 0; i++) if (slots[i].seg < 0) k = i;
      if (k < 0) k = (int)(std::min_element(slots.begin(), slots.end(), [](const Box& x, const Box& y) { return x.a1 < y.a1; }) - slots.begin());
      place(g, k, b);
    }
    ends.push_back(next + len), next += len;
  }
  for (int i = 0; i < (int)slots.size(); i++)
    if (slots[i].seg >= 0 && slots[i].a1 < s - behind) slots[i].seg = -1, park(g, first + i);
}

void Scroll::restart(Game& g) {
  s = 0, v = speed, next = num(seg, "start", 10), mark = mark_every, hurt_t = 0, passed = 0, segs = 0;
  lane = (int)lanes.size() / 2, lane_in = 0, waiting = flap > 0, up_was = true, pressed = false, dead_was = false;
  ends.clear();
  for (int i = 0; i < (int)slots.size(); i++) {
    slots[i].seg = -1;
    if (first >= 0 && first + i < (int)g.level.solids.size()) park(g, first + i);
  }
  g.player.position = origin + UP * lift + across * (lanes.empty() ? 0.0f : lanes[lane]), g.player.velocity = glm::vec3(0);
  if (g.arena) g.arena->mobs.bolts.clear();
  ensure(*this, g);
  lay(g); // the first floor is there before play starts
}

void Scroll::fail(Game& g, const std::string& why) {
  fails++, hurt_t = grace, best = std::max(best, s), banner = 1.5f;
  said = why == "caught" ? "LEFT BEHIND" : why == "fell" ? "FELL" : "CRASHED";
  g.happened("failed", why);
  if (!g.arena) { // no health: the run starts again from the beginning
    g.sfx("hurt");
    return restart(g);
  }
  g.arena->life.hurt((int)fail_damage);
  if (why != "hit" && !g.arena->life.dead) { // back on the stage, where it is now
    g.player.position = origin + dir * s + across * (lanes.empty() ? 0.0f : lanes[lane]) + UP * (lift + 0.1f);
    g.player.velocity = glm::vec3(0);
  }
}

void Scroll::tick(Game& g, float dt) {
  ensure(*this, g);
  hurt_t -= dt, banner -= dt;
  if (g.arena && g.arena->life.dead) return void(dead_was = true); // knocked out: the stage stops
  if (dead_was) restart(g);                                         // woke up: the stage from its start
  if (waiting) return;
  v = std::min(top, v + ramp * dt), s += v * dt;
  lay(g);
  if (g.arena && !p["patterns"].empty()) { // bullet patterns: each creature of a kind fires its pattern while in range
    Mobs& m = g.arena->mobs;
    glm::vec3 me = g.player.position + UP * 0.9f;
    bool fired = false;
    for (size_t i = 0; i < p["patterns"].size(); i++) {
      const json& q = p["patterns"][i];
      std::string kind = q.value("kind", ""), key = "pattern" + std::to_string(i), turn = "spin" + std::to_string(i);
      int count = std::max(1, (int)num(q, "count", 1));
      float arc = num(q, "arc", 0), speed_ = num(q, "speed", 7), range = num(q, "range", 18);
      for (auto& c : m.live) {
        if (c->mode == "dead" || c->name != kind || glm::distance(c->p, g.player.position) > range) continue;
        double& t = c->cd[key];
        if ((t -= dt) > 0) continue;
        t = num(q, "every", 1.6f);
        double& sp = c->cd[turn];
        sp += num(q, "spin", 0);
        glm::vec3 from = c->p + UP * std::min(c->k()["h"].get<float>() * 0.6f, 1.2f), to = me - from;
        if (!side) to.y = 0;
        glm::vec3 base = q.value("aim", true) && glm::length(to) > 0.01f ? normalized(to) : -dir;
        for (int n = 0; n < count; n++) {
          float deg = (arc >= 360 ? 360.0f * n / count : count == 1 ? 0 : -arc * 0.5f + arc * n / (count - 1)) + (float)sp, a = glm::radians(deg);
          glm::vec3 d = side ? glm::vec3(base.x * cosf(a) - base.y * sinf(a), base.x * sinf(a) + base.y * cosf(a), 0) : rotated_y(base, a);
          m.bolts.push_back({from, d * speed_, c->p, 0, (int)num(q, "damage", 1), false, 0.0f, num(q, "life", 4)});
        }
        fired = true;
      }
    }
    if (fired) g.sfx("shoot");
  }
  if (length > 0 && s >= length && g.state == "play") { // the end of the stage
    best = std::max(best, s), g.wins++;
    g.sfx("level_clear");
    g.happened("stage_clear", std::to_string((int)length));
    g.happened("win", "");
    g.state = "win", g._t = 0, g.hud = "STAGE CLEAR\n\nRUNS: " + std::to_string(g.wins);
  }
}

glm::vec3 Scroll::steer(Game& g, glm::vec3 want, float) {
  if (g.ai) return bot(g);
  if (!window) want -= dir * glm::dot(want, dir); // the stage walks it forward (drive): the keys only go across
  if (!lanes.empty()) {                           // a press across steps one lane
    float in = glm::dot(glm::vec3(want.x, 0, want.z), across);
    int sg = in > 0.5f ? 1 : in < -0.5f ? -1 : 0;
    if (sg != 0 && sg != lane_in) lane = std::clamp(lane + sg, 0, (int)lanes.size() - 1);
    lane_in = sg;
    want = across * std::clamp((lanes[lane] - side_of(g.player.position)) * 2.0f, -1.0f, 1.0f) + UP * want.y;
  }
  return want;
}

void Scroll::drive(Game& g, glm::vec3& vel) {
  bool up = g.want.y > 0, press = up && !up_was && g.state == "play"; // the menu's Space is no press
  up_was = up;
  if (waiting) {
    if (!press) return void(vel = glm::vec3(0)); // hovers until the first press (through the loading screen and menu too)
    waiting = false;
  }
  if (g.state != "play") return;
  if (g.arena && g.arena->life.dead) return;
  if (!window) vel += dir * (v - glm::dot(vel, dir)); // runs at the stage's speed
  if (flap > 0 && press) vel.y = flap, g.sfx("jump");
}

void Scroll::after(Game& g, float) {
  if (g.state != "play" || waiting || (g.arena && g.arena->life.dead)) return;
  Body& b = g.player;
  float a = along(b.position) - s;
  if (window) { // inside the stage's window: its back edge pushes, its front and sides hold
    float c = std::clamp(a, -win.x, win.y);
    b.position += dir * (c - a);
    if (!side) b.position += across * (std::clamp(side_of(b.position), -win.z, win.z) - side_of(b.position));
  }
  if (ceiling > 0 && b.position.y > origin.y + ceiling) b.position.y = origin.y + ceiling, b.velocity.y = std::min(b.velocity.y, 0.0f);
  if (face || !window) g.body_yaw = atan2f(dir.x, dir.z); // a runner always faces the way it runs
  for (; s >= mark; mark += mark_every) g.happened("distance", std::to_string((int)mark));
  float me = along(b.position), l = side_of(b.position), y = b.position.y;
  while (!ends.empty() && me > ends.front()) ends.erase(ends.begin()), passed++, g.happened("passed", std::to_string(passed));
  if (hurt_t > 0) return;
  std::string why = !window && a < -catch_ ? "caught" : y < origin.y - pit ? "fell" : floor_fails && b.on_floor ? "landed" : "";
  for (auto& x : slots)
    if (why.empty() && x.seg >= 0 && x.hurt && me > x.a0 - R && me < x.a1 + R && l > x.l0 - R && l < x.l1 + R && y < x.y1 - 0.02f && y + 1.7f > x.y0) why = "hit";
  if (!why.empty()) fail(g, why);
}

// ---------- the auto-player ----------
static bool floor_near(Game& g, glm::vec3 p, float y) { // something to stand on under p, no more than 1 m down
  if (g.has_gen && g.gen.surface(p.x, p.z) > y - 1.0f) return true;
  auto in = [&](const World& w) {
    for (const Solid& s : w.solids) {
      float top = s.centre.y + s.size.y * 0.5f;
      if (top < y - 1.0f || top > y + 0.2f) continue;
      glm::vec3 l = rotated_y(p - s.centre, -s.yaw);
      if (fabsf(l.x) <= s.size.x * 0.5f && fabsf(l.z) <= s.size.z * 0.5f) return true;
    }
    return false;
  };
  if (in(g.level)) return true;
  for (auto& [c, w] : g.gen.chunks)
    if (in(w)) return true;
  return false;
}

static std::string lane_word(const std::vector<float>& lanes, int i) {
  if (lanes.size() == 3) return i == 0 ? "left" : i == 1 ? "middle" : "right";
  return "lane " + std::to_string(i + 1);
}

glm::vec3 Scroll::bot(Game& g) {
  Body& b = g.player;
  glm::vec3 me = b.position;
  float a = along(me), l = side_of(me), y = me.y;
  const json& mv = g.rec["mover"];
  float jump_h = num(mv, "jump", 1), grav = num(mv, "gravity", 22), walk = std::max(0.1f, num(mv, "speed", 4));
  float look = std::max(3.0f, v * 0.9f + 1.5f);
  std::vector<std::string> said_;
  if (waiting) return doing = "press jump to start", pressed = !pressed, pressed ? UP : glm::vec3(0); // a press is a change
  // across: the lane or line ahead with nothing it cannot get over and the fewest bullets coming through it
  float target = l;
  if (!side) {
    std::vector<float> cand = lanes;
    if (cand.empty())
      for (int k = -3; k <= 3; k++) cand.push_back(window ? std::clamp(l + k * 0.8f, -win.z + 0.4f, win.z - 0.4f) : l + k * 0.8f);
    auto blocked = [&](float c) {
      for (auto& x : slots) {
        if (x.seg < 0 || x.a1 + R < a || x.a0 - R > a + look || c < x.l0 - R || c > x.l1 + R || !(y + 0.1f < x.y1 && y + 1.7f > x.y0)) continue;
        if (!(x.y1 <= y + jump_h - 0.05f && x.a0 - a > 0.4f)) return true; // too tall to jump, or already beside it
      }
      return false;
    };
    auto danger = [&](float c) {
      int n = 0;
      if (!g.arena) return 0;
      for (auto& bo : g.arena->mobs.bolts) {
        if (glm::distance(bo.p, me) > 14) continue;
        for (float t = 0; t < 0.9f; t += 0.15f) {
          glm::vec3 bp = bo.p + bo.v * t - UP * (0.5f * bo.fall * t * t), q = me + across * (c - l) + dir * (v * t);
          if (fabsf(bp.x - q.x) < 0.7f && fabsf(bp.z - q.z) < 0.7f && bp.y > q.y - 0.2f && bp.y < q.y + 2.0f) { n++; break; }
        }
      }
      return n;
    };
    float best_cost = 1e30f;
    int best_i = 0, here_danger = danger(l);
    for (int i = 0; i < (int)cand.size(); i++) {
      float cost = 0.2f * fabsf(cand[i] - l) + 10.0f * blocked(cand[i]) + 3.0f * danger(cand[i]) + (window ? 0.05f * fabsf(cand[i]) : 0.0f);
      if (cost < best_cost) best_cost = cost, best_i = i;
    }
    target = cand[best_i];
    if (!lanes.empty()) {
      if (best_i != lane) said_.push_back("move to the " + lane_word(lanes, best_i) + " lane" + (blocked(lanes[lane]) ? ": something too tall ahead" : ""));
      else said_.push_back("keep to the " + lane_word(lanes, lane) + " lane");
      lane = best_i;
    } else if (here_danger > 0) said_.push_back("dodge " + std::to_string(here_danger) + " bullet" + (here_danger > 1 ? "s" : "") + (target > l ? " to the right" : " to the left"));
    else if (fabsf(target - l) > 0.3f) said_.push_back(std::string("step ") + (target > l ? "right" : "left") + " round what is ahead");
  }
  // up: a flap to the next gap's middle, or a jump over a low thing or a gap just ahead
  bool need = false;
  if (flap > 0) {
    float near_a = 1e30f, ty = origin.y + lift;
    int sid = -1;
    for (auto& x : slots)
      if (x.seg >= 0 && x.a1 + R > a && x.a0 < a + 25 && l > x.l0 - R && l < x.l1 + R && x.a0 < near_a) near_a = x.a0, sid = x.seg;
    if (sid >= 0) { // the free spans up the column at that obstacle; the one nearest the body's middle
      std::vector<std::pair<float, float>> taken;
      for (auto& x : slots)
        if (x.seg == sid && l > x.l0 - R && l < x.l1 + R) taken.push_back({x.y0, x.y1});
      std::sort(taken.begin(), taken.end());
      float lo = origin.y - pit, hi = ceiling > 0 ? origin.y + ceiling : y + 30, pick = 1e30f;
      for (size_t i = 0; i <= taken.size(); i++) {
        float g0 = i == 0 ? lo : taken[i - 1].second, g1 = i == taken.size() ? hi : taken[i].first;
        if (i > 0 && i < taken.size()) g0 = std::max(g0, taken[i - 1].second);
        if (g1 - g0 < 1.9f) continue;
        float mid = std::max(g0 + 0.2f, (g0 + g1 - 1.7f) * 0.5f - flap * flap / (4 * grav)); // a flap's climb centred in the gap
        if (fabsf(mid - y) < pick) pick = fabsf(mid - y), ty = mid;
      }
      said_.push_back(std::string(ty > y ? "flap up" : "glide down") + " to the gap " + std::to_string((int)std::max(0.0f, near_a - a)) + " m ahead");
    } else said_.push_back("hold the height");
    float vy = b.velocity.y; // flap on the way down under the aim (far under it: on the way up too)
    need = !pressed && ((y < ty && vy <= 0) || (y < ty - 1.0f && vy < flap * 0.5f));
  } else if (b.on_floor) {
    for (auto& x : slots) {
      float d = x.a0 - R - a;
      if (x.seg >= 0 && d > 0 && d < std::max(0.5f, v * 0.25f) && l > x.l0 - R && l < x.l1 + R && x.y1 > y + 0.1f && x.y1 <= y + jump_h - 0.02f && x.y0 < y + 1.7f)
        need = true, said_.push_back("jump the low thing ahead");
    }
    if (!need && !floor_near(g, me + dir * (v * 0.22f + 0.5f), y)) need = true, said_.push_back("jump the gap");
  }
  pressed = need;
  float fwd = 0;
  if (window) { // keep a little behind the window's middle, away from what comes
    fwd = std::clamp((v + (s - win.x * 0.3f - a) * 2.0f) / walk, -1.0f, 1.0f);
    if (said_.empty()) said_.push_back("keep inside the stage as it scrolls");
  } else if (said_.empty()) said_.push_back("run on");
  doing = "";
  for (auto& w : said_) doing += (doing.empty() ? "" : ", ") + w;
  glm::vec3 go = side ? glm::vec3(0) : across * std::clamp((target - l) * 2.0f, -1.0f, 1.0f);
  return go + dir * fwd + UP * (need ? 1.0f : 0.0f);
}

void Scroll::plan(const Game& g, std::string& goal, std::string& how) const {
  int at = (int)s, far_ = (int)std::max(best, s);
  if (!(g.waves && !g.waves->goal().empty()))
    goal = length > 0 ? "reach the end of the stage (" + std::to_string(at) + "/" + std::to_string((int)length) + " m)"
                      : "go as far as it can (" + std::to_string(at) + " m, best " + std::to_string(far_) + ")";
  if (!g.ai) return;
  how = doing;
  if (g.guns && !g.guns->doing.empty()) how += "; " + g.guns->doing;
  if (g.waves) if (std::string w = g.waves->plan(""); !w.empty()) how += "; " + w;
}

// ---------- drawn ----------
void Scroll::draw(const Game&) const {
  static GLuint white = 0; // one 1 x 1 texture for the whole run (made on the render thread the first time)
  if (!white) {
    uint8_t px[4] = {255, 255, 255, 255};
    white = texture_create(px, 1, 1);
  }
  Material m;
  m.tex = white, m.unsnapped = true;
  for (auto& b : slots) {
    if (b.seg < 0) continue;
    Solid s = solid_of(*this, b);
    m.tint = b.colour;
    ps1_draw(godot_mesh(false, 0), m, glm::scale(glm::rotate(glm::translate(glm::mat4(1), s.centre), s.yaw, UP), s.size));
  }
}

void Scroll::hud(const Game& g, uint8_t* px, int w, int h) const {
  glm::vec4 white(1), gold(1, 0.85f, 0.35f, 1);
  std::string a = std::to_string((int)s) + " M";
  if (best > 0) a += "  BEST " + std::to_string((int)std::max(best, s));
  if (seg.is_object()) a += "  PASSED " + std::to_string(passed);
  hud_put_text(px, w, h, 8, 4, (float)h - 12, white, a, 2);
  std::string mid = waiting ? "PRESS " + g.key_name("jump") : banner > 0 ? said : "";
  if (!mid.empty()) hud_put_text(px, w, h, 16, floorf((w - hud_text_w(16, mid)) / 2), floorf(h * 0.3f), gold, mid, 3);
}

// ---------- a live rebuild keeps the moment ----------
json Scroll::save() const {
  json bx = json::array();
  for (auto& b : slots)
    if (b.seg >= 0) bx.push_back({b.seg, b.a0, b.a1, b.l0, b.l1, b.y0, b.y1, b.hurt, b.solid, b.colour.r, b.colour.g, b.colour.b});
  return {{"n", {s, v, best, next, mark, hurt_t}}, {"i", {lane, fails, passed, segs}}, {"waiting", waiting}, {"ends", ends}, {"boxes", bx}};
}

void Scroll::load(Game& g, const json& j) {
  s = j["n"][0], v = j["n"][1], best = j["n"][2], next = j["n"][3], mark = j["n"][4], hurt_t = j["n"][5];
  lane = j["i"][0], fails = j["i"][1], passed = j["i"][2], segs = j["i"][3], waiting = j["waiting"];
  ends = j["ends"].get<std::vector<float>>();
  ensure(*this, g);
  for (auto& b : slots) b.seg = -1;
  int i = 0;
  for (auto& x : j["boxes"]) {
    if (i >= (int)slots.size()) break;
    Box b;
    b.seg = x[0], b.a0 = x[1], b.a1 = x[2], b.l0 = x[3], b.l1 = x[4], b.y0 = x[5], b.y1 = x[6], b.hurt = x[7], b.solid = x[8], b.colour = {x[9].get<float>(), x[10].get<float>(), x[11].get<float>()};
    place(g, i++, b);
  }
}

json scroll_achievements(const json& rec, json list) {
  if (!rec.is_object() || !rec.contains("scroll") || !rec["scroll"].is_object() || !list.is_array()) return list;
  const json& sc = rec["scroll"];
  for (const json& e : defaults().value("achievements", json::array())) {
    std::string need = e.value("needs", "");
    if (need == "segments" ? !sc.contains("segments") : need == "length" ? num(sc, "length", 0) <= 0 : false) continue;
    json a = e;
    a.erase("needs");
    list.push_back(a);
  }
  return list;
}
