// cover_shooting (cover.h): cover points, the player's snap, blind fire and pop-out, and bots that pick, use, leave
// and flank round cover. Costs a step: a bot scans the points once every 0.5 s while it looks for cover (points x 1
// dot product), else O(1); Cover::hidden is O(1) per sight ray or shot.
#include "cover.h"
#include "combat.h"
#include "game.h"
#include "gdmath.h"
#include "guns.h"
#include "orbit.h"
#include "ps1.h"
using nlohmann::json;
using namespace gd;

static const glm::vec3 UP{0, 1, 0};
static float flat(glm::vec3 a, glm::vec3 b) { return glm::length(glm::vec2(a.x - b.x, a.z - b.z)); }
static glm::vec3 dir_to(glm::vec3 a, glm::vec3 b) { return normalized(glm::vec3(b.x - a.x, 0, b.z - a.z)); } // flat, a to b
static float num(const json& j, const char* k, float fb) { return j.contains(k) && j[k].is_number() ? j[k].get<float>() : fb; }
static void pair(const json& j, const char* k, float* out) {
  if (j.contains(k) && j[k].is_array() && j[k].size() == 2) out[0] = j[k][0].get<float>(), out[1] = j[k][1].get<float>();
}

std::shared_ptr<Cover> Cover::make(const json& rec) {
  if (!rec.is_object() || !rec.contains("cover") || !rec["cover"].is_object()) return nullptr;
  const json& r = rec["cover"];
  auto c = std::make_shared<Cover>();
  c->spec = r;
  c->snap = num(r, "snap", c->snap), c->blind = num(r, "blind", c->blind), c->pick = num(r, "pick", c->pick), c->use = num(r, "use", c->use);
  c->arc = num(r, "arc", c->arc), c->flank_after = num(r, "flank_after", c->flank_after), c->flank = num(r, "flank", c->flank);
  pair(r, "hide", c->hide), pair(r, "peek", c->peek);
  for (auto& p : r.value("points", json::array())) {
    Point P;
    if (p.contains("at") && p["at"].size() == 3) P.at = {p["at"][0].get<float>(), p["at"][1].get<float>(), p["at"][2].get<float>()};
    if (p.contains("face") && p["face"].size() == 2) P.face = normalized(glm::vec3(p["face"][0].get<float>(), 0, p["face"][1].get<float>()));
    P.w = num(p, "w", P.w), P.h = num(p, "h", P.h);
    c->points.push_back(P);
  }
  return c;
}

Cover* Cover::of(const Game& g) {
  if (g.arena) return g.arena->mobs.cover.get();
  return g.box ? g.box->mobs.cover.get() : nullptr;
}

void Cover::ready(const Game& g) {
  if (placed) return;
  placed = true;
  if (spec.value("relative", false))
    for (auto& p : points) p.at += g.player.position;
}

bool Cover::hidden(const Mobs& m, const Mob* who, glm::vec3 from) {
  if (!m.cover) return false;
  const Cover& C = *m.cover;
  int i = -1;
  if (!who) i = C.out ? -1 : C.at;
  else if (who->brain && who->brain->hid && who->brain->cover >= 0 && flat(who->p, C.points[who->brain->cover].at) < 0.9f) i = who->brain->cover;
  if (i < 0) return false;
  const Point& P = C.points[i];
  return flat(from, P.at) > 0.01f && glm::dot(P.face, dir_to(P.at, from)) > C.arc; // in front: hidden; round the side: open
}

int Cover::free_near(glm::vec3 p, glm::vec3 foe, float range) const {
  int best = -1;
  for (int i = 0; i < (int)points.size(); i++) {
    const Point& P = points[i];
    if (P.mine || !P.by.expired() || flat(P.at, p) > range || flat(P.at, foe) < 4 || glm::dot(P.face, dir_to(P.at, foe)) < 0.5f) continue;
    if (best < 0 || flat(P.at, p) < flat(points[best].at, p)) best = i;
  }
  return best;
}

const char* Cover::bot(Mobs& m, const MobP& self, Brain& b, const Brain::Seen* t, bool busy, double dt, glm::vec3& to) {
  ready(m._g());
  Mob& c = *self;
  to = glm::vec3(INFF);
  auto release = [&] {
    if (b.cover >= 0) points[b.cover].by.reset();
    b.cover = -1, b.hid = false;
  };
  if (busy) return release(), b.flank = glm::vec3(INFF), nullptr;
  if (b.flank.x < INFF * 0.5f) { // flanking: till it sees the foe again or gets there (the foe may be forgotten on the way)
    if ((t && t->now) || flat(b.flank, c.p) < 1.0f) b.flank = glm::vec3(INFF), b.yaw = atan2f(b.flank_at.x - c.p.x, b.flank_at.z - c.p.z); // there: face where the foe hides
    else return to = b.flank, "flank round its cover";
  }
  if (!t) return release(), nullptr;
  if (b.cover >= 0) {
    Point& P = points[b.cover];
    if (glm::dot(P.face, dir_to(P.at, t->at)) < arc) return release(), nullptr; // the foe got round the side: this cover is no good
    if (flat(P.at, c.p) > 0.9f) return b.hid = false, to = P.at, "run to cover";
    c.p.x = P.at.x, c.p.z = P.at.z, c.dir = glm::vec3(0);
    b.unseen_t = t->now ? 0 : b.unseen_t + dt;
    if ((b.phase_t -= dt) <= 0) b.hid = !b.hid, b.phase_t = b.hid ? rng.range(hide[0], hide[1]) : rng.range(peek[0], peek[1]);
    bool mate = false; // one flanker a team
    for (auto& o : m.live) mate |= o != self && o->brain && o->team == c.team && o->brain->flank.x < INFF * 0.5f;
    if (b.unseen_t > flank_after && !mate) {
      glm::vec3 v = c.p - t->at, best{INFF};
      v.y = 0;
      float len = std::max(6.0f, glm::length(v)), score = 2;
      const Point* fc = nullptr; // the foe's own cover: flank to the side it leaves open
      if (MobP w = t->who.lock(); w && w->brain && w->brain->cover >= 0) fc = &points[w->brain->cover];
      if (t->player && at >= 0) fc = &points[at];
      for (float s : {1.0f, -1.0f}) {
        glm::vec3 spot = t->at + rotated_y(normalized(v), glm::radians(flank) * s) * len;
        float d = fc ? glm::dot(fc->face, dir_to(fc->at, spot)) : s;
        if (d < score) score = d, best = glm::vec3(spot.x, c.p.y, spot.z);
      }
      release();
      b.flank = best, b.flank_at = t->at, b.unseen_t = 0, flanks++;
      m._g().happened("cover", "flank");
      return to = b.flank, "flank round its cover";
    }
    return b.hid ? "in cover: hide" : "in cover: pop out and fire";
  }
  if (!t->now || (b.cover_t -= dt) > 0) return nullptr;
  b.cover_t = 0.5;
  int i = free_near(c.p, t->at, pick);
  if (i < 0) return nullptr;
  points[i].by = self, b.cover = i, b.hid = false, b.phase_t = 0, b.unseen_t = 0;
  return to = points[i].at, "run to cover";
}

void Cover::take(Game& g, int i) {
  leave();
  at = i, points[i].mine = true, takes++, phase_t = hide[0], out = false; // hidden first
  g.happened("cover", "take");
}

void Cover::leave() {
  if (at >= 0) points[at].mine = false;
  at = -1, out = _out_was = false;
}

glm::vec3 Cover::steer(Game& g, glm::vec3 want, bool ai, float dt) {
  ready(g);
  Mobs& m = g.arena->mobs;
  glm::vec3 me = g.player.position;
  bool key = g.held("cover"), press = key && !_key_was;
  _key_was = key;
  doing = "";
  if (m._life().dead) return leave(), want;
  if (ai) { // the nearest bot of another team in sight range: take the cover that faces it
    MobP foe;
    for (auto& o : m.live)
      if (o->brain && o->mode != "dead" && o->team != m.my_team && flat(o->p, me) < 30 && (!foe || flat(o->p, me) < flat(foe->p, me))) foe = o;
    if (at >= 0 && (!foe || glm::dot(points[at].face, dir_to(points[at].at, foe->p)) < arc)) leave(); // flanked or nobody left
    if (at < 0) {
      int i = foe ? free_near(me, foe->p, use) : -1;
      if (i < 0) return want;
      if (flat(points[i].at, me) > snap) return doing = "run to the cover " + std::to_string((int)flat(points[i].at, me)) + " m away", dir_to(me, points[i].at);
      take(g, i);
    }
    if ((phase_t -= dt) <= 0) out = !out, phase_t = out ? rng.range(peek[0], peek[1]) : rng.range(hide[0], hide[1]);
  } else {
    if (press && at >= 0) leave();
    else if (press) {
      int best = -1;
      for (int i = 0; i < (int)points.size(); i++)
        if (!points[i].mine && points[i].by.expired() && flat(points[i].at, me) < snap && (best < 0 || flat(points[i].at, me) < flat(points[best].at, me))) best = i;
      if (best >= 0) take(g, best);
    }
    if (at >= 0 && glm::length(glm::vec2(want.x, want.z)) > 0.1f && glm::dot(normalized(glm::vec3(want.x, 0, want.z)), points[at].face) < -0.5f) leave(); // walked away from the wall
    out = at >= 0 && g.orbit && g.orbit->aiming;
  }
  if (at < 0) return want;
  const Point& P = points[at];
  float k = std::min(1.0f, dt * 12);
  g.player.position.x += (P.at.x - me.x) * k, g.player.position.z += (P.at.z - me.z) * k; // snapped: pulled onto the point
  if (ai && out && g.orbit) g.orbit->want_aim = true; // the human aims with the button (want_aim from here would hold itself on)
  if (out && !_out_was) pops++, g.happened("cover", "pop_out");
  _out_was = out;
  doing = out ? "pop out of cover and aim" : g.guns && g.guns->trigger ? "blind fire from cover" : "in cover: hide";
  return glm::vec3(0);
}

float Cover::blind_shot(Game& g) {
  if (at < 0 || out) return 0;
  blind_shots++;
  g.happened("cover", "blind_fire");
  return blind;
}

void Cover::render(unsigned white) const {
  if (!white) return;
  Material mat;
  mat.tex = white, mat.unsnapped = true, mat.tint = hex_colour("#7a6a50");
  for (auto& P : points) { // a low wall on the danger side of the point
    glm::vec3 c = P.at + P.face * 0.45f + UP * (P.h * 0.5f);
    ps1_draw(godot_mesh(false, 0), mat, glm::scale(looking_at(c, P.face, UP), glm::vec3(P.w, P.h, 0.3f)));
  }
}
