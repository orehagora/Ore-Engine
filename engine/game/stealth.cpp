// stealth_detection (stealth.h): sight cones with light, hearing, alert levels and searching, hide spots, takedowns and
// bodies, for the creatures both worlds already have. Each guard's step is Stealth::think (called from Mobs::_think).
#include "stealth.h"
#include "combat.h"
#include "game.h"
#include "gdmath.h"
#include "hud.h"
#include "log.h"
#include "ps1.h"
#include "sandbox.h"
#include <algorithm>
using nlohmann::json;
using namespace gd;

static const glm::vec3 UP{0, 1, 0};
static float num(const json& j, const char* k, float fb) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<float>() : fb; }
static const json& part(const json& spec, const char* k) { static const json none = json::object(); return spec.contains(k) && spec[k].is_object() ? spec[k] : none; }
static Mobs* mobs_of(Game& g) { return g.arena ? &g.arena->mobs : g.box ? &g.box->mobs : nullptr; }
static std::string called(const Mob& c) { return json_get(c.k(), "called", c.name).get<std::string>(); }
static float kh(const Mob& c) { return c.k()["h"].get<float>(); } // set for every kind (Mobs::_size)
static json vec(glm::vec3 v) { return {v.x, v.y, v.z}; }
static glm::vec3 vec(const json& j) { return {j[0].get<float>(), j[1].get<float>(), j[2].get<float>()}; }
static glm::vec3 fwd(float yaw) { return {sinf(yaw), 0, cosf(yaw)}; } // the way a model faces (Motion: atan2(v.x, v.z))
static float flat(glm::vec3 v) { return glm::length(glm::vec2(v.x, v.z)); }
static void tell(Game& g, const std::string& e, const std::string& w) { if (g.happened) g.happened(e, w); }
static const char* NAMES[] = {"calm", "suspicious", "alert", "searching"};

// nothing solid between two points: the arena's level boxes and ground, or the blocks
static bool line(const Mobs& m, glm::vec3 a, glm::vec3 b) {
  if (m.arena) return m.arena->clear(a, b);
  glm::vec3 d = b - a;
  float l = glm::length(d);
  return l < 1e-4f || m.box->vox.ray(a, d / l, l).id < 0;
}

std::shared_ptr<Stealth> Stealth::make(const json& rec) {
  if (!rec.is_object() || !rec.contains("stealth") || !rec["stealth"].is_object()) return nullptr;
  if (rec.value("genre", "") != "Block sandbox" && !(rec.contains("combat") && rec["combat"].is_object())) {
    log_line("stealth: a walking sim needs \"combat\" (creatures to be the guards)");
    return nullptr;
  }
  auto s = std::make_shared<Stealth>();
  s->spec = rec["stealth"];
  return s;
}

static Stealth::Guard make_guard(const Game& g, const json& spec, const std::shared_ptr<Mob>& c);
void Stealth::setup(Game& g) {
  guards.clear(), bodies.clear(), _noises.clear(), _now.clear(), takedowns = 0, doing = "", _sneak = glm::vec3(1e30f);
  disguised = spec.contains("disguise") && part(spec, "disguise").value("start", false);
  if (Mobs* m = mobs_of(g)) // the guards already placed, in the order placed (later ones join on their first step)
    for (auto& c : m->live)
      if (is_guard(*m, *c)) guards.push_back(make_guard(g, spec, c));
}

bool Stealth::is_guard(const Mobs& m, const Mob& c) const {
  if (c.tame) return false;
  if (json_get(c.k(), "patrol_stealth", false) == true) return true;
  const json& k = spec.value("kinds", json("hostile"));
  if (k.is_array()) return std::find(k.begin(), k.end(), json(c.name)) != k.end();
  std::string b = json_get(c.k(), "behaviour", "").get<std::string>();
  return b == "hostile" || b == "ranged";
}

Stealth::Guard* Stealth::of(const Mob& c) {
  for (auto& gd : guards)
    if (gd.c.lock().get() == &c) return &gd;
  return nullptr;
}

// A new guard: its post is where it stands now; its route the combat "place" entry put there (or a "patrols" entry near)
static Stealth::Guard make_guard(const Game& g, const json& spec, const std::shared_ptr<Mob>& c) {
  Stealth::Guard gd;
  gd.c = c, gd.kind = c->name, gd.home = gd.last = gd.spot = c->p;
  auto route = [&](const json& pts) {
    for (auto& p : pts)
      if (p.is_array() && p.size() >= 2) gd.patrol.push_back({p[0].get<float>(), c->p.y, p[p.size() - 1].get<float>()});
  };
  const json& place = g.rec.contains("combat") ? g.rec["combat"].value("place", json::array()) : json::array();
  for (auto& p : place)
    if (p.is_object() && p.contains("at") && p["at"].is_array() && flat(v3(p["at"]) - c->p) < 0.6f) {
      route(p.value("patrol", json::array()));
      if (p.contains("yaw")) gd.yaw = gd.post = glm::radians(p["yaw"].get<float>());
      break;
    }
  if (gd.patrol.empty() && c->k().contains("route")) route(json::parse(c->k()["route"].dump()));
  if (gd.patrol.empty())
    for (auto& p : spec.value("patrols", json::array()))
      if (p.is_object() && p.contains("near") && flat(glm::vec3(p["near"][0].get<float>(), 0, p["near"][1].get<float>()) - glm::vec3(c->p.x, 0, c->p.z)) < 2.0f) {
        route(p.value("points", json::array()));
        break;
      }
  return gd;
}

bool Stealth::sees(const Mobs& m, const Guard& gd, glm::vec3 eye, float range) const {
  auto c = gd.c.lock();
  if (!c) return false;
  const json& s = part(spec, "sight");
  glm::vec3 from = c->p + UP * std::min(kh(*c) * 0.9f, num(s, "eye", 1.5f));
  glm::vec3 to = eye - from;
  float d = flat(to), close = num(s, "near", 1.5f);
  if (d > range || (hidden && d > close)) return false;
  float off = d < 1e-3f ? 1 : glm::dot(fwd(gd.yaw), glm::vec3(to.x, 0, to.z) / d); // within near: a wide front arc; further: the cone
  if (off < cosf(glm::radians(num(s, d <= close ? "arc" : "cone", d <= close ? 220 : 110) * 0.5f))) return false;
  return line(m, from, eye); // one ray: only for a player in its cone and range
}

float Stealth::hearing() const { return num(part(spec, "hear"), "scale", 1); }

void Stealth::make_noise(glm::vec3 at, float radius) { _noises.push_back(at), _noises.push_back(glm::vec3(radius)); }

// The player's noise in metres now. join: with the stances base, `if (g.stance) return g.stance->noise;` (stance.h)
float Stealth::player_noise(Game& g) const {
  Mobs* m = mobs_of(g);
  if (!m) return 0;
  const json& h = part(spec, "hear");
  float top = g.box ? 4.3f : num(g.rec.value("mover", json::object()), "speed", 4); // the walk's full speed
  float share = flat(m->_vel()) / std::max(0.1f, top), quiet = num(h, "quiet", 0.5f);
  if (share <= quiet) return 0; // creeping is silent
  return share > 1.15f ? num(h, "run", 12) : num(h, "walk", 6) * std::min(1.0f, (share - quiet) / (1 - quiet));
}

int Stealth::worst() const {
  int w = CALM;
  for (auto& gd : guards) {
    auto c = gd.c.lock();
    if (!c || c->mode == "dead") continue;
    if (gd.level == ALERT) return ALERT;
    w = std::max(w, gd.level);
  }
  return w;
}

// ---------- one guard's step ----------
bool Stealth::think(Mobs& m, std::shared_ptr<Mob>& cp, double dt, glm::vec3 me) {
  Mob& c = *cp;
  Game& g = m._g();
  Guard* gp = of(c);
  if (!gp) guards.push_back(make_guard(g, spec, cp)), gp = &guards.back();
  Guard& gd = *gp;
  const json &sight = part(spec, "sight"), &nt = part(spec, "notice"), &sr = part(spec, "search"), &pt = part(spec, "patrol");
  float range = num(sight, "range", 14) * (num(sight, "dark", 0.3f) + (1 - num(sight, "dark", 0.3f)) * light);
  float suspect = num(nt, "suspect", 0.3f), d = flat(me - c.p);
  gd.t += dt;
  bool hurt = gd.hp >= 0 && c.hp < gd.hp; // hit: it knows where you are
  gd.hp = (float)c.hp;
  // sight: awareness grows while seen (at once inside near), falls unseen
  gd.sees = sees(m, gd, m._eye(), range);
  if (gd.sees && disguised && d > num(part(spec, "disguise"), "near", 3)) gd.sees = false; // a disguise passes until a guard is close
  if (gd.sees) {
    float rate = num(nt, "rise", 1.5f) * (0.35f + 0.65f * (1 - d / std::max(range, 0.1f))) * (0.5f + 0.5f * light);
    gd.aware = d < num(sight, "near", 1.5f) ? 1 : std::min(1.0f, gd.aware + rate * (float)dt);
    gd.unseen = 0, gd.last = me;
  } else {
    gd.unseen += dt;
    if (gd.level != ALERT) gd.aware = std::max(0.0f, gd.aware - num(nt, "fall", 0.25f) * (float)dt);
  }
  // hearing: the player's noise or a made noise within reach gives a place to look (never a line to aim)
  gd.heard = false;
  auto heard = [&](glm::vec3 at) {
    gd.heard = true, gd.last = at, gd.aware = std::max(gd.aware, suspect + 0.05f);
    if (gd.level == SEARCH) gd.spot = at, gd.wait = 0;
  };
  if (noise > 0 && d < noise * hearing()) heard(me);
  for (size_t i = 0; i + 1 < _now.size(); i += 2)
    if (flat(_now[i] - c.p) < _now[i + 1].x * hearing()) heard(_now[i]);
  // bodies: one in sight starts a search there
  glm::vec3 eye = c.p + UP * std::min(kh(c) * 0.9f, num(sight, "eye", 1.5f));
  for (auto& b : bodies)
    if (!b.found && flat(b.at - c.p) < range && (flat(b.at - c.p) < 1.5f || glm::dot(fwd(gd.yaw), normalized(glm::vec3(b.at.x - c.p.x, 0, b.at.z - c.p.z))) > cosf(glm::radians(num(sight, "cone", 110) * 0.5f))) &&
        line(m, eye, b.at + UP * 0.3f)) {
      b.found = true, gd.level = gd.level == ALERT ? ALERT : SEARCH, gd.t = gd.wait = 0, gd.last = gd.spot = b.at, gd.aware = std::max(gd.aware, 0.8f);
      tell(g, "body_found", called(c));
    }
  // the alert ladder
  int was = gd.level;
  if (hurt) gd.aware = 1, gd.unseen = 0, gd.last = me;
  if (gd.aware >= 1 && (gd.sees || hurt)) gd.level = ALERT;
  else if (gd.level == ALERT && gd.unseen > num(nt, "memory", 2)) gd.level = SEARCH, gd.spot = gd.last, gd.aware = 0.8f;
  else if (gd.level == CALM && gd.aware >= suspect) gd.level = SUSPICIOUS;
  else if (gd.level == SUSPICIOUS && gd.aware <= 0 && (gd.wait > num(sr, "look", 3) || gd.t > num(sr, "time", 12))) gd.level = CALM;
  else if (gd.level == SEARCH && gd.t > num(sr, "time", 12) && !gd.heard) gd.level = CALM, gd.aware = 0;
  if (gd.level != was) {
    gd.t = gd.wait = 0;
    tell(g, gd.level == ALERT ? "spotted" : gd.level == SUSPICIOUS ? "suspicious" : gd.level == SEARCH ? "search" : "calm", called(c));
    if (gd.level == ALERT) { // the alarm: guards near come to search where the player is
      g.sfx("enemy_alert");
      for (auto& o : guards) {
        auto oc = o.c.lock();
        if (&o == &gd || !oc || oc->mode == "dead" || o.level == ALERT || flat(oc->p - c.p) > num(nt, "call", 10)) continue;
        o.level = SEARCH, o.t = o.wait = 0, o.last = o.spot = me, o.aware = std::max(o.aware, 0.8f);
      }
    }
  }
  // act
  c.mode = "wander", c.goal = glm::vec3(1e30f), c.dir = glm::vec3(0);
  auto face = [&](glm::vec3 to, float rate) {
    if (flat(to) > 0.05f) gd.yaw = lerp_angle(gd.yaw, atan2f(to.x, to.z), std::min(1.0f, rate * (float)dt));
  };
  auto walk = [&](glm::vec3 at, float share) { // true: there
    glm::vec3 to(at.x - c.p.x, 0, at.z - c.p.z);
    if (glm::length(to) < 0.6f) return true;
    c.dir = normalized(to) * share, c.goal = at;
    face(to, 5);
    return false;
  };
  auto sweep = [&] { // standing: looks left and right of the way it faced on arriving
    if (gd.wait == 0) gd.base = gd.yaw;
    gd.yaw = gd.base + glm::radians(num(pt, "sweep", 50)) * sinf((float)gd.wait * 0.9f);
  };
  float speed = num(pt, "speed", 0.55f);
  if (gd.level == ALERT) {
    face(me - c.p, 8);
    c.face = fwd(gd.yaw);
    return false; // the creature's own chase and attacks
  }
  if (gd.level == SUSPICIOUS) {
    if (gd.t < 1) face(gd.last - c.p, 6); // a beat to turn and look
    else if (walk(gd.last, speed)) sweep(), gd.wait += dt;
  } else if (gd.level == SEARCH) {
    if (walk(gd.spot, std::min(1.0f, speed * 1.5f))) {
      sweep(), gd.wait += dt;
      if (gd.wait > num(sr, "every", 3)) { // the next spot round where the player was
        _rng = _rng * 1664525u + 1013904223u;
        float a = (_rng >> 8) / 16777216.0f * 6.2831853f, r = num(sr, "radius", 5) * (0.3f + 0.7f * ((_rng & 255) / 255.0f));
        glm::vec3 at = gd.last + glm::vec3(sinf(a), 0, cosf(a)) * r;
        gd.spot = m.arena && m.arena->hits(at, 0.3f, 1.5f) ? gd.last : at, gd.wait = 0;
      }
    }
  } else if (!gd.patrol.empty()) { // calm on a route: walk it, wait at each point
    if (walk(gd.patrol[gd.leg % gd.patrol.size()], speed) && (gd.wait += dt) > num(pt, "wait", 1.5f)) gd.leg++, gd.wait = 0;
  } else if (walk(gd.home, speed)) { // calm at its post: looks left and right of the way it was put facing
    if (gd.wait == 0) gd.yaw = gd.post;
    sweep(), gd.wait += dt;
  }
  c.face = fwd(gd.yaw);
  return true;
}

// ---------- the play step ----------
void Stealth::tick(Game& g, float dt) {
  Mobs* m = mobs_of(g);
  _now.swap(_noises), _noises.clear(); // the noises made since the last step are heard in this one
  if (!m) return;
  glm::vec3 me = g.player.position;
  light = g.box ? m->light_level(glm::ivec3(glm::floor(m->_eye()))) / 15.0f : num(spec, "light", 1);
  float best = 1e30f;
  for (auto& z : spec.value("zones", json::array()))
    if (z.is_object() && z.contains("at") && flat(v3(z["at"]) - me) < num(z, "r", 3) && flat(v3(z["at"]) - me) < best) best = flat(v3(z["at"]) - me), light = num(z, "light", 0.2f);
  hidden = false;
  for (auto& h : spec.value("hide", json::array()))
    if (h.is_object() && h.contains("at") && flat(v3(h["at"]) - me) < num(h, "r", 1) && fabsf(v3(h["at"]).y - me.y) < 2) hidden = true;
  noise = player_noise(g);
  for (int i = (int)guards.size() - 1; i >= 0; i--) { // the fallen become bodies; the gone are forgotten
    auto c = guards[i].c.lock();
    if (c && c->mode == "dead" && !guards[i].body) guards[i].body = true, bodies.push_back({c->p, guards[i].yaw, c->name});
    if (!c) guards.erase(guards.begin() + i);
  }
  float keep = num(part(spec, "bodies"), "keep", 120);
  for (int i = (int)bodies.size() - 1; i >= 0; i--)
    if ((bodies[i].t += dt) > keep) bodies.erase(bodies.begin() + i);
  if (bodies.size() > 24) bodies.erase(bodies.begin()); // shortcut: the oldest body goes past 24; keep more when a game needs it
  bool press = !g.ai && g.held("takedown");
  if (press && !_press) takedown(g);
  _press = press;
  if (disguised && worst() == ALERT) disguised = false, tell(g, "unmasked", ""); // spotted: the disguise is blown
}

bool Stealth::takedown(Game& g) {
  Mobs* m = mobs_of(g);
  if (!m || (g.arena && g.arena->life.dead)) return false;
  const json& t = part(spec, "takedown");
  glm::vec3 me = g.player.position;
  float reach = num(t, "reach", 1.6f), back = cosf(glm::radians(num(t, "behind", 75)));
  for (auto& gd : guards) {
    auto c = gd.c.lock();
    if (!c || c->mode == "dead" || gd.level == ALERT || flat(me - c->p) > reach || fabsf(me.y - c->p.y) > 1.5f) continue;
    if (glm::dot(-fwd(gd.yaw), normalized(glm::vec3(me.x - c->p.x, 0, me.z - c->p.z))) < back) continue; // not from behind
    std::string name = called(*c);
    m->hurt(c, (float)c->hp + 1000, me, false);
    gd.body = true, bodies.push_back({c->p, gd.yaw, c->name});
    takedowns++;
    Json& st = m->_stats();
    st["takedowns"] = takedowns;
    g.sfx("hit_heavy");
    tell(g, "takedown", name);
    if (spec.contains("disguise") && part(spec, "disguise").value("from_takedown", true) && !disguised) disguised = true, tell(g, "disguised", name); // its clothes
    return true;
  }
  return false;
}

// ---------- the auto-player (walking sim) ----------
bool Stealth::quiet_for(const Game& g) const {
  if (worst() == ALERT) return false;
  const float range = num(part(spec, "bot"), "range", 22);
  return std::any_of(guards.begin(), guards.end(), [&](const Guard& guard) {
    const auto mob = guard.c.lock();
    return mob && mob->mode != "dead" && flat(mob->p - g.player.position) < range;
  });
}

glm::vec3 Stealth::bot(Game& g, glm::vec3 go) {
  doing = "";
  Mobs* m = mobs_of(g);
  auto fight = [&] { return g.arena ? g.arena->bot(go) : go; }; // the combat auto-player's fight or run
  if (!m || (g.arena && g.arena->life.dead)) return fight();
  glm::vec3 me = g.player.position;
  int w = worst();
  if (w == ALERT) return go = fight(), doing = "spotted" + std::string(g.arena && !g.arena->doing.empty() ? ": " + g.arena->doing : ""), go;
  std::shared_ptr<Mob> near;
  Guard* ng = nullptr;
  float best = num(part(spec, "bot"), "range", 22);
  for (auto& gd : guards) {
    auto c = gd.c.lock();
    if (c && c->mode != "dead" && flat(c->p - me) < best && (w == CALM || gd.level != CALM)) best = flat(c->p - me), near = c, ng = &gd;
  }
  if (!near) return fight(); // no guard near: other creatures as before
  std::string who = called(*near);
  int dist = (int)best;
  if (w != CALM) { // searched for: into the nearest hide spot and keep still, or creep away
    glm::vec3 spot(1e30f);
    for (auto& h : spec.value("hide", json::array()))
      if (h.is_object() && h.contains("at") && flat(v3(h["at"]) - me) < flat(spot - me) && flat(v3(h["at"]) - me) < 25) spot = v3(h["at"]);
    if (hidden) return doing = "hidden in the hide spot while the " + who + " is " + NAMES[ng->level] + " " + std::to_string(dist) + " m away", glm::vec3(0);
    if (spot.x < 1e29f) return doing = "the " + who + " is " + NAMES[ng->level] + ": creep into the hide spot " + std::to_string((int)flat(spot - me)) + " m away", normalized(glm::vec3(spot.x - me.x, 0, spot.z - me.z)) * 0.45f;
    return doing = "the " + who + " is " + NAMES[ng->level] + ": creep away out of its sight", -normalized(glm::vec3(near->p.x - me.x, 0, near->p.z - me.z)) * 0.45f;
  }
  // all calm: behind the nearest guard, out of its cone, creeping once near, then the takedown
  glm::vec3 f = fwd(ng->yaw), to(me.x - near->p.x, 0, me.z - near->p.z);
  float reach = num(part(spec, "takedown"), "reach", 1.6f);
  if (glm::length(to) < reach * 0.9f && glm::dot(-f, normalized(to)) > cosf(glm::radians(num(part(spec, "takedown"), "behind", 75)) * 0.8f)) {
    takedown(g);
    return doing = "take down the " + who + " from behind", glm::vec3(0);
  }
  bool front = glm::dot(f, normalized(to)) > -0.3f;
  glm::vec3 side = glm::cross(UP, f) * (glm::dot(glm::cross(UP, f), to) >= 0 ? 1.0f : -1.0f);
  glm::vec3 at = front ? near->p + side * 3.5f - f * 1.0f : near->p - f * 0.8f;
  _sneak = at;
  float share = glm::length(to) < num(part(spec, "hear"), "walk", 6) + 1 ? 0.45f : 1.0f; // creeping (under "quiet" of full speed) is silent
  doing = front ? "circle round the " + who + "'s sight to get behind it (" + std::to_string(dist) + " m)" : "sneak up behind the " + who + " (" + NAMES[ng->level] + ", " + std::to_string(dist) + " m) for a takedown";
  return normalized(glm::vec3(at.x - me.x, 0, at.z - me.z)) * share;
}

// ---------- on screen ----------
void Stealth::render(const Game& g) const {
  GLuint white = g.arena ? g.arena->white : g.box ? g.box->_white : 0;
  if (!white) return;
  Material mat;
  mat.tex = white, mat.unsnapped = true;
  for (auto& b : bodies) { // a body: a long dark box lying on the floor
    mat.tint = hex_colour("#4a3030");
    glm::mat4 at = glm::rotate(glm::translate(glm::mat4(1), b.at + UP * 0.15f), b.yaw, UP);
    ps1_draw(godot_mesh(false, 0), mat, glm::scale(at, glm::vec3(0.55f, 0.3f, 1.6f)));
  }
  double clock = g.arena ? g.arena->clock : g.box ? g.box->clock : 0;
  for (auto& gd : guards) { // over a guard that is not calm: a yellow mark (suspicious, searching) or a red one (alert)
    auto c = gd.c.lock();
    if (!c || c->mode == "dead" || gd.level == CALM) continue;
    mat.tint = hex_colour(gd.level == ALERT ? "#ff3030" : "#ffd040");
    glm::vec3 p = c->p + UP * (kh(*c) + 0.45f + 0.06f * sinf((float)clock * 6));
    ps1_draw(godot_mesh(false, 0), mat, glm::scale(glm::translate(glm::mat4(1), p), glm::vec3(0.16f, 0.4f, 0.16f)));
    ps1_draw(godot_mesh(false, 0), mat, glm::scale(glm::translate(glm::mat4(1), p - UP * 0.36f), glm::vec3(0.16f)));
  }
}

void Stealth::draw(const Game& g, uint8_t* px, int w, int h) const {
  bool seen = false;
  for (auto& gd : guards) seen |= gd.sees && !gd.c.expired();
  std::string t = seen ? "SEEN" : hidden ? "HIDDEN" : light < 0.5f ? "IN SHADOW" : "LIT";
  glm::vec4 col = seen ? glm::vec4(1, 0.25f, 0.2f, 1) : hidden ? glm::vec4(0.5f, 1, 0.5f, 1) : glm::vec4(1, 1, 0.6f + 0.4f * light, 1);
  float bw = 40, x = floorf((w - bw) / 2), y = (float)h - (g.box ? 46 : 14); // the light gem: how lit you are
  hud_put_fill(px, w, h, x, y, bw, 4, glm::vec4(0, 0, 0, 0.6f));
  hud_put_fill(px, w, h, x, y, bw * (hidden ? 0.1f : std::clamp(light, 0.05f, 1.0f)), 4, col);
  hud_put_text(px, w, h, 8, floorf((w - hud_text_w(8, t)) / 2), y - 11, col, t, 2);
}

// ---------- a live rebuild keeps the moment ----------
json Stealth::save(const Game& g) const {
  json gs = json::array(), bs = json::array();
  const std::vector<std::shared_ptr<Mob>>& all = mobs_of(const_cast<Game&>(g))->live;
  for (auto& gd : guards) {
    auto it = std::find(all.begin(), all.end(), gd.c.lock());
    if (it == all.end()) continue;
    gs.push_back({(int)(it - all.begin()), gd.level, gd.aware, gd.yaw, gd.t, gd.wait, gd.unseen, (int)gd.leg, gd.body, vec(gd.home), vec(gd.last), vec(gd.spot)});
  }
  for (auto& b : bodies) bs.push_back({vec(b.at), b.yaw, b.kind, b.t, b.found});
  return {{"guards", gs}, {"bodies", bs}, {"takedowns", takedowns}};
}

void Stealth::load(Game& g, const json& j) {
  Mobs* m = mobs_of(g);
  guards.clear(), bodies.clear();
  takedowns = j.value("takedowns", 0);
  for (auto& e : j.value("guards", json::array())) {
    int i = e[0];
    if (!m || i < 0 || i >= (int)m->live.size()) continue;
    Guard gd = make_guard(g, spec, m->live[i]);
    gd.level = e[1], gd.aware = e[2], gd.yaw = e[3], gd.t = e[4], gd.wait = e[5], gd.unseen = e[6], gd.leg = (size_t)e[7].get<int>(), gd.body = e[8];
    gd.home = vec(e[9]), gd.last = vec(e[10]), gd.spot = vec(e[11]);
    guards.push_back(gd);
  }
  for (auto& b : j.value("bodies", json::array())) bodies.push_back({vec(b[0]), b[1].get<float>(), b[2].get<std::string>(), b[3].get<double>(), b[4].get<bool>()});
}

// Ach::list: a game with "stealth" gains a takedown achievement (its auto-player earns it)
json stealth_achievements(const json& rec, json list) {
  if (!rec.is_object() || !rec.contains("stealth") || !rec["stealth"].is_object() || !list.is_array()) return list;
  list.push_back({{"id", "silent_takedown"}, {"name", "Silent Takedown"}, {"text", "Take down a guard from behind without being seen"}, {"at", "/ev/takedown"}, {"n", 1},
                  {"plan", "sneak behind a calm guard and take it down"}});
  return list;
}
