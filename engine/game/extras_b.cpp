// extras_b: see extras_b.h. Pure state with an injected dt; one small function per mechanic.
#include "extras_b.h"
#include "game.h"
#include "combat.h"
#include "pack.h"
#include "gl.h"
#include "ps1.h"
#include "sandbox.h"
#include <SDL3/SDL_scancode.h>
#include <algorithm>
#include <cmath>
using nlohmann::json;

static const json& sub(const XbState& s, const char* k) { static const json none = json::object(); return s.spec.contains(k) && s.spec[k].is_object() ? s.spec[k] : none; }
static double num(const json& j, const char* k, double d) { return j.contains(k) && j[k].is_number() ? j[k].get<double>() : d; }
static json objof(const json& j, const char* k) { return j.contains(k) && j[k].is_object() ? j[k] : json::object(); }

namespace Xb {
void init(XbState& s, const json& spec) {
  s = XbState();
  s.spec = spec.is_object() ? spec : json::object();
  const json spots = objof(sub(s, "cleaning"), "spots"); for (auto& [k, v] : spots.items()) s.dirt[k] = v.get<double>();
  s.fuel = num(sub(s, "darkness"), "fuel", 0);
  s.ehp = num(sub(s, "escort"), "hp", 3);
  s.tokens = (int)num(sub(s, "reroll"), "tokens", 0);
  s.flags = objof(sub(s, "access"), "flags");
  auto& tg = sub(s, "tag");
  if (tg.contains("players") && tg["players"].is_array() && !tg["players"].empty()) s.it = tg["players"][0];
}
static bool edge(Game& g, const std::string& flag) { bool on = g.flag(flag); g.set_flag(flag, false); return on; }
static void pay(Game& g, double n) { if (g.pack) g.pack->credit(n); }

// the event a game already says: "use" <name> (a thing or person used). Each mechanic reads the names its record gives.
static void used(Game& g, const std::string& w) {
  XbState& s = *g.xb;
  if (s.dirt.count(w) && s.dirt[w] > 0 && wipe(s, w, 1) > 0) pay(g, num(sub(s, "cleaning"), "pay", 0)), g.set_flag("cleaned:" + w);
  if (w == sub(s, "escort").value("name", "captive")) free_captive(s, g.player.position.x, g.player.position.z);
  if (w == "reroll" && reroll(s)) g.set_flag("rerolled");
  if (pickup(s, w)) g.set_flag("carrying:" + w);
  const json jobs = objof(sub(s, "cargo"), "jobs");
  for (auto& [id, d] : jobs.items())
    if (w == d.value("to", "") && s.carried.count(id)) { pay(g, deliver(s, id, w)); g.set_flag("delivered:" + id), g.set_flag("carrying:" + id, false); }
}

void load(Game& g) {
  g.xb.reset();
  if (!g.rec.contains("extras_b") || !g.rec["extras_b"].is_object()) return;
  g.xb = std::make_shared<XbState>();
  init(*g.xb, g.rec["extras_b"]);
  const json fl = g.xb->flags; // accessibility: the options the game already has
  if (fl.is_object() && (fl.contains("invert_y") || fl.contains("look"))) {
    if (fl.contains("invert_y")) g.options["invert_y"] = fl["invert_y"];
    if (fl.contains("look")) g.options["look"] = fl["look"];
    g.apply_options();
  }
}

void hear(Game& g) { // load_record, after happened.list is cleared
  if (!g.xb) return;
  Game* p = &g;
  g.happened.add("extras_b", [p](const std::string& e, const std::string& w) {
    if (e == "use" && p->xb) used(*p, w);
    if (e == "bought" && p->xb) { // vehicle-tuning: a part bought in a shop (the pack paid) is fitted, up to its max
      const json parts = objof(sub(*p->xb, "tuning"), "parts");
      if (parts.contains(w) && p->xb->level[w] < (int)num(parts[w], "max", 3)) p->xb->level[w]++, p->set_flag("tuned:" + w);
    }
  });
}

std::string note(const Game& g) {
  const XbState& s = *g.xb;
  std::string tag = s.tag_doing.empty() ? "" : " Tag: " + (s.it == "you" ? std::string("I am it") : s.it + " is it") + "; " + s.tag_doing + ".";
  return (!s.taunter.empty() && s.taunt_t > 0 ? " Taunting: foes within " + std::to_string((int)num(sub(s, "taunt"), "radius", 8)) + " m come at me, not my allies." : "") + tag;
}

// tag (wired): where each player stands ("you": the player), and which way a player goes (it: to the nearest, else away from it)
static glm::vec3 tag_at(const Game& g, const XbState& s, const std::string& id) {
  if (id == "you") return g.player.position;
  auto r = s.runners.find(id);
  return r != s.runners.end() && r->second ? r->second->p : glm::vec3(1e30f);
}
static glm::vec3 tag_way(const Game& g, const XbState& s, const std::string& me, float* dist, std::string* who) {
  glm::vec3 p = tag_at(g, s, me), d(0);
  float best = 1e30f;
  if (me == s.it) {
    for (auto& [id, r] : s.runners) if (id != me) if (float l = glm::length(glm::vec2(r->p.x - p.x, r->p.z - p.z)); l < best) best = l, d = r->p - p, *who = id;
    if (me != "you") if (float l = glm::length(glm::vec2(g.player.position.x - p.x, g.player.position.z - p.z)); l < best) best = l, d = g.player.position - p, *who = "you";
  } else if (glm::vec3 it = tag_at(g, s, s.it); it.x < 1e29f) {
    best = glm::length(glm::vec2(p.x - it.x, p.z - it.z)), *who = s.it;
    if (best < num(sub(s, "tag"), "flee", 10)) d = p - it;
  }
  *dist = best;
  d.y = 0;
  return glm::length(d) > 1e-4f ? glm::normalize(d) : glm::vec3(0);
}

bool think(Mobs& m, std::shared_ptr<Mob>& c, double) {
  Game& g = m._g();
  if (!g.xb || g.xb->runners.empty()) return false;
  XbState& s = *g.xb;
  for (auto& [id, r] : s.runners)
    if (r == c) {
      float d;
      std::string who;
      c->mode = "wander", c->dir = tag_way(g, s, id, &d, &who);
      if (glm::length(c->dir) > 0) c->face = c->dir;
      c->goal = c->p + c->dir * 4.0f;
      return true;
    }
  return false;
}

glm::vec3 steer(Game& g, glm::vec3 want) {
  if (!g.xb || g.xb->runners.empty()) return want;
  XbState& s = *g.xb;
  float d;
  std::string who;
  glm::vec3 way = tag_way(g, s, "you", &d, &who);
  s.tag_doing = s.it == "you" ? "chase " + who + " (" + std::to_string((int)d) + " m) and touch them" : glm::length(way) > 0 ? "run from " + who + " (" + std::to_string((int)d) + " m)" : "keep away from " + who + " (" + std::to_string((int)d) + " m)";
  return glm::length(way) > 0 || s.it != "you" ? way : want;
}

double speed_mul(const Game& g) { return g.xb ? speed(*g.xb) * (on(*g.xb, "fast") ? 2.0 : 1.0) : 1.0; }

void tick(Game& g, float dt) {
  XbState& s = *g.xb;
  step(s, dt);
  if (g.keys && !g.typing) for (int i = 0; i < 26; i++) { bool d = g.keys[SDL_SCANCODE_A + i]; if (d && !s.prev[i]) feed(s, (char)('a' + i)); s.prev[i] = d; }
  if (sub(s, "grow").size()) { // "grow"/"shrink" flags set by triggers, items or the record's rules
    auto& j = sub(s, "grow");
    if (edge(g, j.value("flag", "grow"))) grow(s, num(j, "factor", 2), num(j, "secs", 10));
    if (edge(g, j.value("shrink_flag", "shrink"))) grow(s, num(j, "shrink", 0.5), num(j, "secs", 10));
  }
  Arena* a = g.arena.get();
  if (a && on(s, "god")) a->life.hp = a->life.max_hp;
  if (a && sub(s, "darkness").size() && !g.pause_on) {
    s.acc += dark(s, g.flag("dark"), g.flag("lit"), dt);
    if (s.acc >= 1) a->life.hurt((int)s.acc), s.acc -= (int)s.acc;
    g.set_flag("torch_out", s.fuel <= 0);
  }
  if (a && sub(s, "scanner").size() && edge(g, "scan")) {
    std::map<std::string, std::pair<double, double>> things;
    int n = 0;
    for (auto& m : a->mobs.live) things[m->name + "#" + std::to_string(n++)] = {m->p.x, m->p.z};
    pulse(s, g.player.position.x, g.player.position.z, things);
    g.set_flag("scanned", !s.marks.empty());
  }
  if (a && sub(s, "elite").size())
    for (auto& m : a->mobs.live)
      if (s.seen.insert(m.get()).second) {
        unsigned h = ((unsigned)(++s.foes) * 2654435761u) >> 8;
        if (make_elite(s, json::object({{"hp", 1}}), (h % 1000) / 1000.0).contains("elite")) m->hp *= num(sub(s, "elite"), "hp", 1), g.set_flag("elite_seen");
      }
  if (sub(s, "taunt").size() && !g.pause_on) { // taunt-aggro: the key (the auto-player: when a foe is on an ally) pulls foes in radius onto the player
    bool now = !g.ai && g.held("taunt"), want = now && !s.taunt_key;
    s.taunt_key = now, s.taunt_cd -= dt;
    Mobs* ms = a ? &a->mobs : g.box ? &g.box->mobs : nullptr;
    if (g.ai && ms && s.taunt_cd <= 0)
      for (auto& f : ms->live)
        for (auto& t : ms->live)
          if (f->mode != "dead" && t->mode != "dead" && t->tame && ms->hostile(*f) && glm::distance(f->p, t->p) < 2.5f) want = true;
    if (want && s.taunt_cd <= 0) {
      taunt(s, g.player.position.x, g.player.position.z, "player"), s.taunt_cd = num(sub(s, "taunt"), "cooldown", 8);
      g.happened("taunt", ""), g.hud = "TAUNT!", g.hud_t = 1.2f;
    }
  }
  if (a && sub(s, "tag").contains("players") && !g.pause_on) { // tag (wired): the AI runners, the touches
    const json& tg = sub(s, "tag");
    if (!s.tag_made) {
      s.tag_made = true;
      int n = 0;
      for (auto& id : tg["players"])
        if (id != "you")
          if (MobP c = a->mobs.spawn(tg.value("kind", "goat"), g.player.position + glm::vec3(4.0f * std::cos(n * 2.1f), 0, 4.0f + 4.0f * std::sin(n * 2.1f)))) c->tame = true, s.runners[id.get<std::string>()] = c, n++;
    }
    std::vector<std::string> ids;
    for (auto& id : tg["players"]) if (id == "you" || s.runners.count(id)) ids.push_back(id);
    for (auto& b : ids)
      if (b != s.it && glm::length(glm::vec2(tag_at(g, s, b).x - tag_at(g, s, s.it).x, tag_at(g, s, b).z - tag_at(g, s, s.it).z)) < num(tg, "reach", 1.3)) {
        std::string was = s.it;
        touch(s, s.it, b);
        if (s.it != was) { g.happened("tag", s.it), g.hud = s.it == "you" ? "YOU'RE IT!" : "TAGGED " + to_upper(s.it) + "!", g.hud_t = 1.2f; }
        break;
      }
    if (s.tag_doing.empty() || !g.ai) s.tag_doing = s.it == "you" ? "chase and touch a runner" : "keep away from " + s.it;
  }
  if (s.freed) {
    escort(s, dt, g.player.position.x, g.player.position.z);
    if (edge(g, "escort_hit")) escort_hit(s, 1);
    g.set_flag("escort_saved", s.saved), g.set_flag("escort_dead", s.dead);
  }
}

void step(XbState& s, double dt) {
  if (s.gt > 0 && (s.gt -= dt) <= 0) s.gs = 1;
  for (auto it = s.marks.begin(); it != s.marks.end();) it = (it->second -= dt) <= 0 ? s.marks.erase(it) : std::next(it);
  double life = num(sub(s, "blood"), "life", 1);
  for (auto& p : s.parts) p.age += dt;
  s.parts.erase(std::remove_if(s.parts.begin(), s.parts.end(), [&](const XbState::P& p) { return p.age > life; }), s.parts.end());
  if ((s.taunt_t -= dt) <= 0) s.taunter.clear();
  s.cool -= dt;
  if (!s.it.empty()) s.held[s.it] += dt;
  for (auto& [id, t] : s.carried) t -= dt;
}

// cheats: the last keys compared with every code; a match toggles (or only sets, "toggle": false) the effect.
std::string feed(XbState& s, char key) {
  s.buf += key;
  if (s.buf.size() > 32) s.buf.erase(0, s.buf.size() - 32);
  const json codes = objof(sub(s, "cheats"), "codes");
  for (auto& [code, eff] : codes.items())
    if (s.buf.size() >= code.size() && s.buf.compare(s.buf.size() - code.size(), code.size(), code) == 0) {
      std::string e = eff.get<std::string>();
      if (!s.active.erase(e) || !sub(s, "cheats").value("toggle", true)) s.active.insert(e);
      s.buf.clear();
      return e;
    }
  return "";
}
bool on(const XbState& s, const std::string& n) { return s.active.count(n) > 0; }

// grow-shrink: the scale is clamped to min..max; speed follows scale^speed_exp (the hitbox is the scale itself).
void grow(XbState& s, double f, double secs) {
  auto& j = sub(s, "grow");
  s.gs = std::clamp(s.gs * f, num(j, "min", 0.25), num(j, "max", 4));
  s.gt = secs;
}
double speed(const XbState& s) { return std::pow(s.gs, num(sub(s, "grow"), "speed_exp", 0.5)); }

std::pair<double, double> surface(const XbState& s, const std::string& n) {
  auto& j = sub(s, "grip");
  if (!j.contains(n) || !j[n].is_object()) return {1, 1};
  return {num(j[n], "grip", 1), num(j[n], "speed", 1)};
}

double wipe(XbState& s, const std::string& id, double n) {
  auto it = s.dirt.find(id);
  if (it == s.dirt.end() || it->second <= 0) return 0;
  it->second = std::max(0.0, it->second - n);
  if (it->second > 0) return 0;
  double pay = num(sub(s, "cleaning"), "pay", 0);
  s.earned += pay;
  return pay;
}

// darkness: in the dark without light it hurts at dps; a lit torch burns fuel and when it is out the light is gone.
double dark(XbState& s, bool in_dark, bool lit, double dt) {
  auto& j = sub(s, "darkness");
  if (lit && s.fuel > 0) { s.fuel = std::max(0.0, s.fuel - num(j, "burn", 1) * dt); if (s.fuel > 0) return 0; }
  if (!in_dark) return 0;
  double d = num(j, "dps", 1) * dt;
  s.hurt += d;
  return d;
}

void pulse(XbState& s, double x, double z, const std::map<std::string, std::pair<double, double>>& things) {
  auto& j = sub(s, "scanner");
  double r = num(j, "radius", 10), t = num(j, "secs", 4);
  for (auto& [id, p] : things) if (std::hypot(p.first - x, p.second - z) <= r) s.marks[id] = t;
}
bool marked(const XbState& s, const std::string& id) { return s.marks.count(id) > 0; }

void free_captive(XbState& s, double x, double z) { if (!s.dead && !s.freed) s.freed = true, s.ex = x, s.ez = z; }
void escort(XbState& s, double dt, double px, double pz) {
  if (!s.freed || s.saved || s.dead) return;
  auto& j = sub(s, "escort");
  double d = std::hypot(px - s.ex, pz - s.ez), mv = std::min(d - 1.0, num(j, "speed", 2) * dt); // stays one metre behind
  if (mv > 0) s.ex += (px - s.ex) / d * mv, s.ez += (pz - s.ez) / d * mv;
  if (j.contains("zone") && j["zone"].size() == 3 && std::hypot(s.ex - j["zone"][0].get<double>(), s.ez - j["zone"][1].get<double>()) <= j["zone"][2].get<double>()) s.saved = true;
}
void escort_hit(XbState& s, double dmg) { if (s.freed && !s.saved && (s.ehp -= dmg) <= 0) s.dead = true; }

// reroll: a deterministic redraw (seed + spent) of "offer" distinct entries; reroll n costs 1 + cost_step * n tokens.
std::vector<std::string> offers(XbState& s) {
  auto& j = sub(s, "reroll");
  std::vector<std::string> pool;
  if (j.contains("pool") && j["pool"].is_array()) for (auto& e : j["pool"]) pool.push_back(e.get<std::string>());
  unsigned h = 2166136261u ^ (unsigned)(s.seed * 7919 + s.spent * 104729);
  size_t n = std::min<size_t>(pool.size(), (size_t)num(j, "offer", 3));
  s.shown.clear();
  for (size_t i = 0; i < n; i++) { h = h * 1664525u + 1013904223u; size_t k = (h >> 8) % pool.size(); s.shown.push_back(pool[k]); pool.erase(pool.begin() + k); }
  return s.shown;
}
bool reroll(XbState& s) {
  int cost = 1 + (int)num(sub(s, "reroll"), "cost_step", 0) * s.spent;
  if (s.tokens < cost) return false;
  s.tokens -= cost, s.spent++;
  offers(s);
  return true;
}

bool buy(XbState& s, const std::string& part, double& money) {
  json p = objof(sub(s, "tuning"), "parts");
  if (!p.contains(part)) return false;
  int& lv = s.level[part];
  double cost = num(p[part], "cost", 10) * (lv + 1);
  if (lv >= (int)num(p[part], "max", 3) || money < cost) return false;
  money -= cost, lv++;
  return true;
}
double stat(const XbState& s, const std::string& name) {
  double v = num(sub(s, "tuning"), ("base_" + name).c_str(), 0);
  const json parts = objof(sub(s, "tuning"), "parts");
  for (auto& [id, d] : parts.items())
    if (d.value("stat", "") == name) { auto l = s.level.find(id); v += num(d, "per", 1) * (l == s.level.end() ? 0 : l->second); }
  return v;
}

json make_elite(const XbState& s, json st, double roll) {
  auto& j = sub(s, "elite");
  if (roll >= num(j, "chance", 0.1)) return st;
  for (const char* k : {"hp", "speed", "dmg"})
    if (st.contains(k) && st[k].is_number()) st[k] = st[k].get<double>() * num(j, k, 1);
  st["elite"] = true, st["aura"] = j.value("aura", "");
  return st;
}

bool pickup(XbState& s, const std::string& id) {
  json jobs = objof(sub(s, "cargo"), "jobs");
  if (!jobs.contains(id) || s.carried.count(id)) return false;
  s.carried[id] = num(jobs[id], "secs", 60);
  return true;
}
double deliver(XbState& s, const std::string& id, const std::string& place) {
  json jobs = objof(sub(s, "cargo"), "jobs");
  auto it = s.carried.find(id);
  if (it == s.carried.end() || jobs[id].value("to", "") != place) return 0;
  double pay = num(jobs[id], "pay", 0) * (it->second < 0 ? num(jobs[id], "late", 0.5) : 1);
  s.carried.erase(it), s.paid += pay;
  return pay;
}

void hit(XbState& s, double x, double z, bool death, double y) {
  if (!s.spec.contains("blood")) return;
  auto& j = sub(s, "blood");
  int n = (int)num(j, "per_hit", 6) * (death ? 3 : 1);
  for (int i = 0; i < n; i++) s.parts.push_back({x + 0.1 * i, z - 0.1 * i, 0, y, (int)s.parts.size() + s.decals * 7 + i});
  if (death) {
    s.decals = std::min(s.decals + 1, (int)num(j, "decals", 20));
    s.pools.push_back({(float)x, (float)y, (float)z}); // a pool where it fell (the oldest goes past the cap)
    if ((int)s.pools.size() > (int)num(j, "decals", 20)) s.pools.erase(s.pools.begin());
  }
}

// the drops: each flies out on its own angle from where the hit was and falls; the pools lie flat (placeholder cubes)
void draw(const Game& g) {
  if (!g.xb || g.xb->parts.empty() && g.xb->pools.empty()) return;
  GLuint white = g.arena ? g.arena->white : g.box ? g.box->_white : 0;
  if (!white) return;
  Material m;
  m.tex = white, m.tint = hex_colour(sub(*g.xb, "blood").value("colour", "#8a0a0a")), m.unsnapped = true;
  for (auto& p : g.xb->parts) {
    float a = p.k * 2.39996f, out = 0.25f + 1.6f * (float)p.age, up = (float)(p.y + 0.9 + 2.2 * p.age - 6 * p.age * p.age);
    glm::vec3 at((float)p.x + cosf(a) * out * 0.5f, std::max(up, (float)p.y + 0.03f), (float)p.z + sinf(a) * out * 0.5f);
    ps1_draw(godot_mesh(false, 0), m, glm::scale(glm::translate(glm::mat4(1), at), glm::vec3(0.06f)));
  }
  for (auto& c : g.xb->pools) ps1_draw(godot_mesh(false, 0), m, glm::scale(glm::translate(glm::mat4(1), c + glm::vec3(0, 0.02f, 0)), glm::vec3(0.9f, 0.02f, 0.7f)));
}

void taunt(XbState& s, double x, double z, const std::string& who) { s.taunter = who, s.tx = x, s.tz = z, s.taunt_t = num(sub(s, "taunt"), "secs", 5); }
void add_threat(XbState& s, const std::string& foe, const std::string& who, double n) { s.threat[foe][who] += n; }
std::string target(const XbState& s, const std::string& foe, double fx, double fz) {
  if (!s.taunter.empty() && std::hypot(fx - s.tx, fz - s.tz) <= num(sub(s, "taunt"), "radius", 8)) return s.taunter;
  std::string best; double hi = 0;
  auto f = s.threat.find(foe);
  if (f != s.threat.end()) for (auto& [w, t] : f->second) if (t > hi) hi = t, best = w;
  return best;
}

void touch(XbState& s, const std::string& a, const std::string& b) {
  if (s.cool > 0 || (s.it != a && s.it != b)) return;
  s.it = s.it == a ? b : a;
  s.cool = num(sub(s, "tag"), "cooldown", 1.5);
}
}
