// stalker_threat_ai (stalker.h): one hunter that stays unseen, closes in by rules, fills the screen with static, drains
// sanity, and ends in a catch, a jumpscare and a restart. It is a creature of the world's own (Mobs), steered from
// Mobs::_think; sight and hearing are stealth.h's.
#include "stalker.h"
#include "combat.h"
#include "game.h"
#include "gdmath.h"
#include "hud.h"
#include "log.h"
#include "sandbox.h"
#include "stealth.h"
#include "triggers.h"
#include <algorithm>
using nlohmann::json;
using namespace gd;

static float num(const json& j, const char* k, float fb) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<float>() : fb; }
static const json& part(const json& spec, const char* k) { static const json none = json::object(); return spec.contains(k) && spec[k].is_object() ? spec[k] : none; }
static Mobs* mobs_of(Game& g) { return g.arena ? &g.arena->mobs : g.box ? &g.box->mobs : nullptr; }
static Survival& life_of(Game& g) { return g.arena ? g.arena->life : g.box->life; }
static float flat(glm::vec3 v) { return glm::length(glm::vec2(v.x, v.z)); }
static void tell(Game& g, const std::string& e, const std::string& w) { if (g.happened) g.happened(e, w); }

std::shared_ptr<Stalker> Stalker::make(const json& rec) {
  if (!rec.is_object() || !rec.contains("stalker") || !rec["stalker"].is_object()) return nullptr;
  if (rec.value("genre", "") != "Block sandbox" && !(rec.contains("combat") && rec["combat"].is_object())) {
    log_line("stalker: a walking sim needs \"combat\" (the creatures the hunter is one of)");
    return nullptr;
  }
  auto s = std::make_shared<Stalker>();
  s->spec = rec["stalker"];
  s->sanity = num(part(s->spec, "sanity"), "max", 100);
  return s;
}

void Stalker::setup(Game&) {
  mob.reset(), t = scare = respawn = stat = clock = 0, caught = survived = told_near = seen = hidden = false, doing = "";
  sanity = num(part(spec, "sanity"), "max", 100);
}

bool Stalker::is(const Mob& c) const { return mob.lock().get() == &c; }

// you look at it: inside your view cone and its range, nothing solid between (one ray)
bool Stalker::viewed(Game& g, Mobs& m, const Mob& c) const {
  const json& f = part(spec, "freeze");
  glm::vec3 eye = g.player.position + glm::vec3(0, Game::EYE, 0), at = c.p + glm::vec3(0, 1.0f, 0), to = at - eye;
  float d = flat(to);
  if (d > num(f, "range", 30) || d < 0.01f) return d < 0.01f;
  glm::vec3 fw(-sinf(g.yaw), 0, -cosf(g.yaw));
  if (glm::dot(fw, glm::normalize(glm::vec3(to.x, 0, to.z))) < cosf(glm::radians(num(f, "cone", 100) * 0.5f))) return false;
  if (m.arena) return m.arena->clear(eye, at);
  float l = glm::length(to);
  return m.box->vox.ray(eye, to / l, l).id < 0;
}

// the hunter's step: stand still while looked at, else walk to where you were last known (path finding is the creature's own)
bool Stalker::think(Mobs& m, std::shared_ptr<Mob>& cp, double, glm::vec3 me) {
  Mob& c = *cp;
  Game& g = m._g();
  c.hp = 1e6, c.burn = 0; // one you cannot kill
  seen = viewed(g, m, c);
  hidden = g.stealth && g.stealth->hidden;
  float d = flat(me - c.p);
  if (!hidden) last = me;
  else if (g.stealth && g.stealth->noise > 0 && d < g.stealth->noise * g.stealth->hearing()) last = me; // hearing is stealth.h's
  c.mode = "wander", c.goal = glm::vec3(1e30f), c.dir = glm::vec3(0);
  glm::vec3 to(last.x - c.p.x, 0, last.z - c.p.z);
  if (seen || life_of(g).dead || flat(to) < 0.6f) return true; // looked at, you are down, or it has arrived: still
  float share = std::min(num(spec, "max", 0.9f), num(spec, "speed", 0.45f) + num(spec, "ramp", 0.004f) * t) * (sanity <= 0 ? 1.3f : 1.0f);
  c.dir = glm::normalize(to) * share, c.goal = last, c.face = glm::normalize(to);
  return true;
}

void Stalker::tick(Game& g, float dt) {
  Mobs* m = mobs_of(g);
  if (!m) return;
  Survival& life = life_of(g);
  clock += dt;
  scare = std::max(0.0f, scare - dt);
  if (caught && !life.dead) reset(g); // up again: the night starts over
  if (life.dead) return;
  t += dt;
  glm::vec3 me = g.player.position;
  std::shared_ptr<Mob> c = mob.lock();
  if (!c || c->mode == "dead") {
    if ((respawn -= dt) > 0) return;
    respawn = num(spec, "respawn", 3);
    std::string kind = spec.value("kind", "zombie");
    for (int tries = 0; tries < 8 && !c; tries++) { // a spot the right distance away that is not inside anything
      _rng = _rng * 1664525u + 1013904223u;
      float a = (_rng >> 8) / 16777216.0f * 6.2831853f;
      glm::vec3 at = me + glm::vec3(sinf(a), 0, cosf(a)) * num(spec, "start", 24);
      if (m->arena && m->arena->hits(at, 0.3f, 1.5f)) continue;
      c = m->spawn(kind, at);
    }
    if (c) mob = c, last = me;
    return;
  }
  float d = flat(me - c->p), near = num(part(spec, "sanity"), "near", 12), range = num(spec, "static", 22);
  float want = std::clamp(1 - d / std::max(range, 0.1f), 0.0f, 1.0f) * (seen ? 1.0f : 0.55f);
  stat += (want - stat) * std::min(1.0f, 4 * dt);
  const json& sn = part(spec, "sanity");
  if (d < near || (seen && d < near * 2)) sanity -= num(sn, "drain", 5) * (1 + (d < near ? 1 - d / near : 0.0f)) * dt;
  else sanity = std::min(num(sn, "max", 100), sanity + num(sn, "rest", 1.5f) * dt);
  if (d < near && !told_near) told_near = true, tell(g, "stalker_near", c->name);
  if (d > near * 2) told_near = false;
  bool reached = d < num(part(spec, "catch"), "reach", 1.3f) && !hidden && std::fabs(c->p.y - me.y) < 2.5f;
  if (reached || sanity <= 0) {
    caught = true, scare = num(part(spec, "catch"), "scare", 1.4f), stat = 1;
    tell(g, "caught", reached ? "reached" : "sanity");
    g.sfx("enemy_alert");
    life.hurt(1000000);
    return;
  }
  float live = num(spec, "survive", 0);
  if (live > 0 && !survived && t >= live) {
    survived = true;
    tell(g, "survived", c->name);
    if (spec.value("win", false)) Trig::run_steps(g, json::array({{{"win", true}}}));
  }
}

void Stalker::reset(Game& g) {
  caught = false, t = 0, stat = 0, told_near = false, sanity = num(part(spec, "sanity"), "max", 100), respawn = 0;
  if (auto c = mob.lock()) { // gone from where you wake: it appears again at its start distance
    mob.reset();
    c->hp = 0, c->mode = "dead";
  }
  (void)g;
}

// the auto-player: hide when it can (stealth.h's hide spots), else run from it near; it glances at it now and then (which stops it)
glm::vec3 Stalker::bot(Game& g, glm::vec3 want) {
  doing = "";
  std::shared_ptr<Mob> c = mob.lock();
  Mobs* m = mobs_of(g);
  if (!c || !m || life_of(g).dead) return want;
  const json& b = part(spec, "bot");
  glm::vec3 me = g.player.position, away = me - c->p;
  float d = flat(away);
  if (d < num(b, "watch", 20) && fmodf(clock, 3.0f) < 0.6f) g.yaw = atan2f(-(c->p.x - me.x), -(c->p.z - me.z)); // a glance over the shoulder
  if (d >= num(b, "flee", 16)) return want;
  if (g.stealth) { // a hide spot near, then keep still in it
    glm::vec3 spot(1e30f);
    for (auto& h : g.stealth->spec.value("hide", json::array()))
      if (h.is_object() && h.contains("at") && flat(glm::vec3(h["at"][0], 0, h["at"][2]) - me) < flat(spot - me)) spot = glm::vec3(h["at"][0].get<float>(), me.y, h["at"][2].get<float>());
    if (spot.x < 1e29f && flat(spot - me) < 25) {
      if (g.stealth->hidden) return doing = "hidden from the " + c->name + " " + std::to_string((int)d) + " m away: keep still", glm::vec3(0);
      return doing = "the " + c->name + " is " + std::to_string((int)d) + " m away: into the hide spot", glm::normalize(glm::vec3(spot.x - me.x, 0, spot.z - me.z));
    }
  }
  glm::vec3 run = glm::normalize(glm::vec3(away.x, 0, away.z)), side(-run.z, 0, run.x); // away, bending round it toward where it started (a floor has edges)
  if (glm::dot(side, glm::vec3(-me.x, 0, -me.z)) < 0) side = -side;
  return doing = "the " + c->name + " is " + std::to_string((int)d) + " m away: run from it", glm::normalize(run + side * 0.7f);
}

void Stalker::draw(const Game& g, uint8_t* px, int w, int h) const {
  (void)g;
  uint32_t r = (uint32_t)(clock * 60) * 2654435761u + 7;
  for (int i = 0, n = (int)(stat * 90); i < n; i++) { // static: grey specks, more the nearer it is
    r = r * 1664525u + 1013904223u;
    float x = (float)((r >> 8) % (uint32_t)w), y = (float)((r >> 4) % (uint32_t)h), s = 1.0f + (float)((r >> 20) & 3), a = 0.25f + 0.4f * stat, v = 0.5f + 0.5f * ((r >> 24) & 1);
    hud_put_fill(px, w, h, x, y, s * 2, s, glm::vec4(v, v, v, a));
  }
  float max = num(part(spec, "sanity"), "max", 100), part_ = std::clamp(sanity / std::max(max, 1.0f), 0.0f, 1.0f);
  hud_put_fill(px, w, h, 4, 4, 40, 4, glm::vec4(0, 0, 0, 0.6f));
  hud_put_fill(px, w, h, 4, 4, 40 * part_, 4, glm::vec4(0.5f + 0.5f * (1 - part_), 0.6f * part_, 0.9f * part_, 1));
  hud_put_text(px, w, h, 8, 4, 9, glm::vec4(0.8f, 0.8f, 1, 1), "SANITY", 2);
  if (scare > 0) { // the jumpscare: a white flash, then red with the hunter's name big across it
    float k = std::clamp(scare / std::max(num(part(spec, "catch"), "scare", 1.4f), 0.1f), 0.0f, 1.0f);
    bool flash = k > 0.85f;
    hud_put_fill(px, w, h, 0, 0, (float)w, (float)h, flash ? glm::vec4(1, 1, 1, 1) : glm::vec4(0.55f, 0, 0, 0.7f + 0.3f * k));
    if (!flash) hud_put_text(px, w, h, 8, floorf((w - hud_text_w(8, "IT FOUND YOU")) / 2), (float)h / 2 - 8, glm::vec4(1, 0.9f, 0.9f, 1), "IT FOUND YOU", 2);
  }
}

json Stalker::save(const Game&) const { return {{"t", t}, {"sanity", sanity}, {"survived", survived}}; }
void Stalker::load(Game&, const json& j) { t = j.value("t", 0.0f), sanity = j.value("sanity", sanity), survived = j.value("survived", false); }

json stalker_achievements(const json& rec, json list) {
  if (!rec.is_object() || !rec.contains("stalker") || !rec["stalker"].is_object() || !list.is_array() || !rec["stalker"].contains("survive")) return list;
  list.push_back({{"id", "outlast_it"}, {"name", "Outlast It"}, {"text", "Survive the night with the stalker"}, {"at", "/ev/survived"}, {"n", 1},
                  {"plan", "stay out of its reach until the night is over"}});
  return list;
}
