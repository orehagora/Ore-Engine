// squad_companions_and_revive (squad.h): allies on the creatures both worlds share, orders, healing, downed and revive.
#include "squad.h"
#include "combat.h"
#include "extras_b.h"
#include "game.h"
#include "gdmath.h"
#include "hud.h"
#include "library.h"
#include "log.h"
#include "sandbox.h"
using nlohmann::json;
using namespace gd;

static const json& file() {
  static const json t = read_json(res_path("res://game/squad.json")); // thread-safe once
  return t;
}
static float num(const json& j, const char* k, float fb) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<float>() : fb; }
static Mobs* mobs_of(Game& g) { return g.box ? &g.box->mobs : g.arena ? &g.arena->mobs : nullptr; }
static Survival& life_of(Game& g) { return g.box ? g.box->life : g.arena->life; }
static glm::vec3 flat(glm::vec3 v) { return {v.x, 0, v.z}; }
static float fdist(glm::vec3 a, glm::vec3 b) { return glm::length(flat(a - b)); }
static bool up(const Squad::Ally& a) { return a.c && !a.lost && a.c->mode != "dead"; }
static std::string upper(std::string s) { for (char& ch : s) ch = (char)toupper((unsigned char)ch); return s; }
static glm::vec3 facing(const Game& g) { return g.fp ? glm::vec3(-sinf(g.yaw), 0, -cosf(g.yaw)) : glm::vec3(sinf(g.body_yaw), 0, cosf(g.body_yaw)); }

void Squad::setup(Game& g) {
  g.squad = nullptr;
  if (!g.rec.is_object() || !g.rec.contains("squad") || !g.rec["squad"].is_object()) return;
  if (!mobs_of(g)) return log_line("squad: a walking sim needs \"combat\" for allies (its creatures and health)");
  auto s = std::make_shared<Squad>();
  s->spec = file().value("defaults", json::object());
  for (auto& [k, v] : g.rec["squad"].items()) // objects merge, the rest replaces
    if (v.is_object() && s->spec.contains(k) && s->spec[k].is_object()) s->spec[k].update(v);
    else s->spec[k] = v;
  g.squad = s;
}

Squad::Ally* Squad::ally_of(const Mob* c) {
  for (auto& a : allies)
    if (a.c.get() == c) return &a;
  return nullptr;
}

float Squad::revive_s() const { return num(spec["downed"], "revive", 3); }

// Spawned once play starts (the player stands on its floor by then); a live rebuild's tamed creatures of the same kinds
// are taken over in order instead of spawning more.
bool Squad::_one(Game& g, const json& e, glm::vec3 off, std::vector<std::shared_ptr<Mob>>& taken) {
  Mobs& m = *mobs_of(g);
  const json& fight = spec["fight"];
  std::string kind = e.value("kind", "");
  if (!m.kinds.count(kind)) return log_line("squad: no creature kind '%s'", kind.c_str()), false;
  Ally a;
  a.kind = kind, a.name = e.value("name", upper(kind));
  a.damage = num(e, "damage", num(fight, "damage", 3)), a.every = num(e, "every", num(fight, "every", 1)), a.reach = num(e, "reach", num(fight, "reach", 1.8f));
  a.heals = e.value("heals", false);
  for (auto& c : m.live)
    if (c->tame && c->name == kind && std::find(taken.begin(), taken.end(), c) == taken.end()) { a.c = c; break; }
  if (!a.c) {
    glm::vec3 me = g.player.position;
    glm::vec3 at = e.contains("at") ? v3(e["at"]) : me + (e.contains("offset") ? v3(e["offset"]) : off);
    if (!e.contains("at") && g.box) at.y = (float)g.box->vox.surface((int)floorf(at.x), (int)floorf(at.z)) + 1.0f; // on the blocks there
    else if (!e.contains("at") && g.arena) at.y = std::max(g.arena->floor_at(at + glm::vec3(0, 0.5f, 0)), me.y - 2.0f);
    a.c = m.spawn(kind, at);
    if (!a.c) return false;
    a.c->tame = true, a.c->hp = num(e, "health", (float)a.c->hp);
  }
  a.max = num(e, "health", std::max((float)a.c->hp, (float)json_get(a.c->k(), "health", 6.0).get<double>()));
  a.hold = a.c->p;
  taken.push_back(a.c), allies.push_back(a);
  return true;
}

void Squad::_adopt(Game& g) {
  json offs = spec.value("offsets", json::array());
  std::vector<std::shared_ptr<Mob>> taken;
  allies.clear();
  int i = 0;
  for (auto& e : spec.value("allies", json::array()))
    i += _one(g, e, offs.size() ? v3(offs[i % offs.size()]) : glm::vec3(1.5f, 0, 1.5f), taken);
  spawned = true;
}

bool Squad::add(Game& g, const json& e) { // a summoned helper: always a new creature (never a tamed one already here)
  std::vector<std::shared_ptr<Mob>> taken;
  for (auto& c : mobs_of(g)->live)
    if (c->tame) taken.push_back(c);
  return _one(g, e, glm::vec3(1.5f, 0, 1.5f), taken);
}

void Squad::drop(Game& g, const std::string& name) { // a summoned helper's time is up: it goes, not downed or lost
  Mobs& m = *mobs_of(g);
  for (size_t i = 0; i < allies.size(); i++) {
    if (allies[i].name != name) continue;
    for (size_t k = 0; k < m.live.size(); k++)
      if (m.live[k] == allies[i].c) { m._remove(k); break; }
    allies.erase(allies.begin() + i);
    return;
  }
}

void Squad::_walk(Mobs& m, Mob& c, glm::vec3 to, double dt) {
  c.goal = to; // Nav::steer follows it for kinds that find paths; the rest are asked here (one path finder for both)
  glm::vec3 w = Nav::paths_of(c) ? glm::normalize(flat(to - c.p) + glm::vec3(1e-6f, 0, 0)) : m.nav.follow(c.route, c.p, to, Nav::body_of(c), dt);
  c.dir = w * num(spec, "speed", 1.3f);
}

void Squad::give(Game& g, const std::string& o, std::shared_ptr<Mob> foe) {
  Mobs& m = *mobs_of(g);
  if (o == "attack" && !foe) { // the creature in front of the player, else the nearest, within attack_range
    glm::vec3 me = g.player.position, f = facing(g);
    float best = 1e9f, range = num(spec, "attack_range", 25);
    for (int pass = 0; pass < 2 && !foe; pass++)
      for (auto& c : m.live) {
        float d = fdist(c->p, me);
        if (c->mode == "dead" || !m.hostile(*c) || d > range || (pass == 0 && glm::dot(normalized(flat(c->p - me)), f) < 0.7f)) continue;
        if (d < best) best = d, foe = c;
      }
    if (!foe) return void((said = "NOTHING TO ATTACK", said_t = 1.5));
  }
  order = o, target = foe;
  if (o == "hold")
    for (auto& a : allies)
      if (a.c) a.hold = a.c->p;
  said = "SQUAD: " + upper(o), said_t = 2;
  if (g.sfx) g.sfx("ui_click");
  g.happened("squad_order", o);
}

void Squad::tick(Game& g, float dt) {
  if (g.state != "play") return;
  Mobs& m = *mobs_of(g);
  Survival& life = life_of(g);
  if (!spawned) _adopt(g);
  said_t -= dt, order_t -= dt;
  const json& dn = spec["downed"];
  float reach = num(dn, "reach", 1.8f), revive = num(dn, "revive", 3), share = num(dn, "health", 0.3f);
  glm::vec3 me = g.player.position;
  bool press = !g.ai && !g.typing && g.held("order");
  if (press && !_key_was) give(g, order == "follow" ? "hold" : order == "hold" ? "attack" : "follow");
  _key_was = press;
  if (order == "attack") { // its creature fell: back to following
    auto t = target.lock();
    if (!t || t->mode == "dead") order = "follow";
  }
  for (auto& a : allies) { // a downed ally bled out (Mobs::update took it away)
    a.job = "";
    if (!a.lost && a.c && std::find(m.live.begin(), m.live.end(), a.c) == m.live.end()) {
      a.lost = true;
      said = a.name + " IS LOST", said_t = 2.5;
      g.happened("ally_lost", a.name);
    }
  }
  auto helper = [&](glm::vec3 p, const std::string& job) -> Ally* { // the nearest free ally that is up
    Ally* best = nullptr;
    for (auto& a : allies)
      if (up(a) && a.job.empty() && (!best || fdist(a.c->p, p) < fdist(best->c->p, p))) best = &a;
    if (best) best->job = job;
    return best;
  };
  if (me_down) {
    Ally* h = helper(me, "you");
    if (h && fdist(h->c->p, me) < reach) me_revive += dt;
    int left = (int)ceil(life._dead_t);
    doing = h ? (me_revive > 0 ? h->name + " is reviving me (" + std::to_string((int)(100 * me_revive / revive)) + "%)" : h->name + " comes to revive me, " + std::to_string((int)fdist(h->c->p, me)) + " m away")
              : "no one is up to revive me";
    doing = "downed: " + doing + ", bleed out in " + std::to_string(left) + " s";
    if (me_revive >= revive) {
      me_down = false, me_revive = 0, doing = "";
      life.dead = false, life._dead_t = 0, life.hp = std::max(1, (int)lround(life.max_hp * share));
      said = "BACK ON YOUR FEET", said_t = 2;
      if (g.sfx) g.sfx("powerup");
      g.happened("revived", "you");
    }
  }
  bool hold = (g.ai ? bot_hold : g.held("revive") && !g.typing) && !life.dead;
  for (auto& a : allies) {
    if (a.lost || !a.c || a.c->mode != "dead") continue;
    Ally* h = helper(a.c->p, a.name);
    bool me_on = hold && fdist(me, a.c->p) < reach;
    if (me_on || (h && fdist(h->c->p, a.c->p) < reach)) a.revive_t += dt;
    if (a.revive_t < revive) continue;
    Mob& c = *a.c;
    c.mode = "wander", c.t = 0, c.hp = std::max(1.0, (double)lround(a.max * share)), a.revive_t = 0;
    if (c.moves) c.anim.set_state("idle");
    said = a.name + " IS BACK UP", said_t = 2;
    if (g.sfx) g.sfx("powerup");
    g.happened("revived", a.name);
  }
}

bool Squad::down(Game& g) {
  Squad* s = g.squad.get();
  if (!s || s->me_down || !s->spec["downed"].value("player", true)) return false;
  if (std::none_of(s->allies.begin(), s->allies.end(), up)) return false; // no one could come: knocked out as before
  Survival& life = life_of(g);
  life.hp = 0, life.dead = true, life._dead_t = num(s->spec["downed"], "bleed", 25), life.fx.clear();
  s->me_down = true, s->me_revive = 0;
  if (g.sfx) g.sfx("hurt");
  g.happened("downed", "");
  return true;
}

bool Squad::bled(Game& g) {
  Squad* s = g.squad.get();
  if (!s || !s->me_down) return false;
  s->me_down = false, s->me_revive = 0, s->doing = "";
  return true;
}

bool Squad::fall(Game& g, const std::shared_ptr<Mob>& cp) {
  Ally* a = ally_of(cp.get());
  if (!a || !spec["downed"].value("allies", true)) return false;
  Mob& c = *cp;
  c.hp = 0, c.mode = "dead", c.t = num(spec["downed"], "bleed", 25), c.dir = c.v = glm::vec3(0), a->revive_t = 0;
  if (c.moves) c.anim.velocity = glm::vec3(0), c.anim.set_state("die");
  said = a->name + " IS DOWN", said_t = 2.5;
  g.happened("ally_down", a->name);
  return true;
}

// An ally: revive -> heal -> fight -> follow (or hold). A plain melee hostile with an ally nearer than the player (or
// the player downed) goes for the ally instead.
bool Squad::think(Mobs& m, std::shared_ptr<Mob>& cp, double dt) {
  Mob& c = *cp;
  Game& g = m._g();
  Survival& life = m._life();
  glm::vec3 me = g.player.position;
  if (!c.tame) {
    if (!m.hostile(c) || json_get(c.k(), "behaviour", "").get<std::string>() != "hostile" || c.k().contains("attacks")) return false;
    if (g.xb && Xb::target(*g.xb, c.name, c.p.x, c.p.z) == "player") return false; // extras_b taunt-aggro: taunted, it goes for the player
    Ally* best = nullptr;
    for (auto& a : allies)
      if (up(a) && fdist(a.c->p, c.p) < Mobs::SENSE && (!best || fdist(a.c->p, c.p) < fdist(best->c->p, c.p))) best = &a;
    if (!best || (!life.dead && fdist(me, c.p) <= fdist(best->c->p, c.p) + 0.5f)) return false;
    glm::vec3 to = flat(best->c->p - c.p);
    float d = glm::length(to);
    c.face = normalized(to), c.goal = best->c->p;
    c.dir = d > 1.1f ? normalized(to) : glm::vec3(0);
    c.mode = d < 2.0f ? "strike" : "wander";
    if (d < 1.7f && fabsf(best->c->p.y - c.p.y) < 1.6f && c.cool <= 0) {
      c.cool = 1.0;
      m.hurt(best->c, (float)(json_get(c.k(), "damage", 1.0).get<double>() * c.fx.mul("damage")), c.p);
    }
    return true;
  }
  Ally* a = ally_of(&c);
  if (!a) return false; // a pet, not a squad member: Mobs::_pet as before
  a->hit_t -= dt, a->heal_t -= dt;
  c.mode = "wander", c.face = glm::vec3(0), c.goal = glm::vec3(1e30f), c.dir = glm::vec3(0);
  float reach = num(spec["downed"], "reach", 1.8f);
  if (!a->job.empty()) { // going to revive someone
    glm::vec3 to = a->job == "you" ? me : glm::vec3(1e30f);
    for (auto& o : allies)
      if (o.name == a->job && o.c) to = o.c->p;
    if (to.x > 1e29f) return true;
    if (fdist(to, c.p) > reach * 0.7f) _walk(m, c, to, dt);
    else c.face = normalized(flat(to - c.p));
    return true;
  }
  if (a->heals) { // the most hurt teammate under `below` of its health
    const json& h = spec["heal"];
    float below = num(h, "below", 0.6f), hr = num(h, "reach", 4), worst = below;
    glm::vec3 at(1e30f);
    Ally* who = nullptr;
    bool you = false;
    if (!life.dead && life.hp < life.max_hp * worst) worst = (float)life.hp / life.max_hp, at = me, you = true;
    for (auto& o : allies)
      if (&o != a && up(o) && o.c->hp < o.max * worst) worst = (float)(o.c->hp / o.max), at = o.c->p, who = &o, you = false;
    if (at.x < 1e29f) {
      if (fdist(at, c.p) > hr) return _walk(m, c, at, dt), true;
      if (a->heal_t <= 0) {
        a->heal_t = num(h, "every", 6);
        int n = (int)num(h, "amount", 4);
        if (you) life.hp = std::min(life.max_hp, life.hp + n);
        else who->c->hp = std::min((double)who->max, who->c->hp + n);
        m._puff(at + glm::vec3(0, 1, 0));
        if (g.sfx) g.sfx("pickup_heart");
        g.happened("healed", you ? "you" : who->name);
      }
    }
  }
  glm::vec3 anchor = order == "hold" ? a->hold : me;
  std::shared_ptr<Mob> foe = order == "attack" ? target.lock() : nullptr;
  if (!foe || foe->mode == "dead") {
    foe = nullptr;
    float best = num(spec, "guard", 10);
    for (auto& o : m.live)
      if (o->mode != "dead" && m.hostile(*o) && fdist(o->p, anchor) < best) best = fdist(o->p, anchor), foe = o;
  }
  if (foe && (order == "attack" || fdist(c.p, anchor) < num(spec, "leash", 16))) {
    glm::vec3 to = flat(foe->p - c.p);
    float d = glm::length(to);
    c.face = normalized(to);
    if (d > 1.2f) _walk(m, c, foe->p, dt);
    c.mode = d < 2.0f ? "strike" : "wander";
    if (d < a->reach && a->hit_t <= 0 && a->damage > 0) a->hit_t = a->every, m.hurt(foe, a->damage, c.p);
    return true;
  }
  if (order == "hold") {
    if (fdist(c.p, a->hold) > 1.0f) _walk(m, c, a->hold, dt);
  } else if (fdist(c.p, me) > num(spec, "follow", 3.5f)) _walk(m, c, me, dt);
  return true;
}

Squad::Ally* Squad::downed_near(glm::vec3 p, float radius) {
  Ally* best = nullptr;
  for (auto& a : allies)
    if (!a.lost && a.c && a.c->mode == "dead" && fdist(a.c->p, p) < radius && (!best || fdist(a.c->p, p) < fdist(best->c->p, p))) best = &a;
  return best;
}

void Squad::bot_orders(Game& g, std::shared_ptr<Mob> foe) {
  if (me_down || order_t > 0) return;
  std::string want = foe ? "attack" : downed_near(g.player.position, 40) ? "hold" : "follow";
  if (want == order && (want != "attack" || target.lock() == foe)) return;
  order_t = 3; // no more than one order every 3 s
  give(g, want, foe);
}

glm::vec3 Squad::bot(Game& g, glm::vec3 want) {
  if (me_down) return glm::vec3(0); // tick says who comes
  doing = "", bot_hold = false;
  Mobs& m = *mobs_of(g);
  glm::vec3 me = g.player.position;
  std::shared_ptr<Mob> foe = m.threat(me, g.arena ? num(g.arena->spec, "sense", 12) : 14.0f);
  bot_orders(g, foe);
  Ally* d = downed_near(me, 40);
  if (!d || m.threat(me, 3.0f)) return want; // something at its throat: that first
  float dist = fdist(d->c->p, me), reach = num(spec["downed"], "reach", 1.8f);
  int left = (int)ceil(d->c->t);
  if (dist < reach * 0.8f) {
    bot_hold = true;
    doing = "revive " + d->name + " (" + std::to_string((int)(100 * d->revive_t / revive_s())) + "%, " + std::to_string(left) + " s before it bleeds out)";
    return glm::vec3(0);
  }
  doing = "go to revive " + d->name + ", " + std::to_string((int)dist) + " m away (" + std::to_string(left) + " s before it bleeds out)";
  return m.nav.follow(route, me, d->c->p, {0.3f, 1.7f, NAV_WALK}, 1.0 / 60);
}

void Squad::draw(const Game& g, uint8_t* px, int w, int h) const {
  glm::vec4 white(1), grey(0.7f, 0.7f, 0.7f, 1), red(1, 0.35f, 0.3f, 1), gold(1, 0.85f, 0.35f, 1);
  const Survival& life = g.box ? g.box->life : g.arena->life;
  float y = h - (g.box ? 60.0f : 26.0f);
  for (int i = (int)allies.size() - 1; i >= 0; i--, y -= 10) {
    const Ally& a = allies[i];
    std::string t = a.lost ? a.name + " LOST" : !a.c ? a.name : a.c->mode == "dead" ? a.name + " DOWN " + std::to_string((int)ceil(a.c->t)) : a.name + " " + std::to_string((int)ceil(a.c->hp)) + "/" + std::to_string((int)a.max);
    hud_put_text(px, w, h, 8, 4, y, a.lost ? grey : a.c && a.c->mode == "dead" ? red : white, t, 2);
  }
  hud_put_text(px, w, h, 8, 4, y, gold, "SQUAD: " + upper(order) + " (" + g.key_name("order") + ")", 2);
  if (me_down) {
    hud_put_fill(px, w, h, 0, 0, (float)w, (float)h, {0.35f, 0.02f, 0.02f, 0.55f});
    std::string sub = "BLEED OUT IN " + std::to_string((int)ceil(life._dead_t));
    hud_put_text(px, w, h, 16, floorf((w - hud_text_w(16, "DOWNED")) / 2), floorf(h * 0.4f), white, "DOWNED", 3);
    hud_put_text(px, w, h, 8, floorf((w - hud_text_w(8, sub)) / 2), floorf(h * 0.4f) + 20, white, sub, 3);
    if (me_revive > 0) {
      std::string r = "REVIVING " + std::to_string((int)(100 * me_revive / revive_s())) + "%";
      hud_put_text(px, w, h, 8, floorf((w - hud_text_w(8, r)) / 2), floorf(h * 0.4f) + 32, gold, r, 3);
    }
  } else if (const Ally* d = const_cast<Squad*>(this)->downed_near(g.player.position, num(spec["downed"], "reach", 1.8f))) {
    std::string r = (g.ai ? std::string("REVIVING ") : "HOLD " + g.key_name("revive") + ": REVIVE ") + d->name + (d->revive_t > 0 ? " " + std::to_string((int)(100 * d->revive_t / revive_s())) + "%" : "");
    hud_put_text(px, w, h, 8, floorf((w - hud_text_w(8, r)) / 2), floorf(h * 0.62f), gold, r, 2);
  }
  if (said_t > 0 && !said.empty()) hud_put_text(px, w, h, 8, floorf((w - hud_text_w(8, said)) / 2), floorf(h * 0.25f), gold, said, 2);
}

// ---------- a live rebuild keeps the moment ----------
json Squad::save() const {
  json a = json::array();
  for (auto& x : allies) a.push_back({x.lost, x.hit_t, x.heal_t, x.revive_t, x.hold.x, x.hold.y, x.hold.z});
  return {{"order", order}, {"spawned", spawned}, {"down", {me_down, me_revive}}, {"allies", a}};
}

void Squad::load(Game& g, const json& j) {
  order = j.value("order", order);
  if (order == "attack") order = "follow"; // its creature is not kept by index
  me_down = j["down"][0], me_revive = j["down"][1];
  if (!j.value("spawned", false)) return;
  _adopt(g); // the restored creatures
  for (size_t i = 0; i < allies.size() && i < j["allies"].size(); i++) {
    const json& x = j["allies"][i];
    allies[i].lost = x[0], allies[i].hit_t = x[1], allies[i].heal_t = x[2], allies[i].revive_t = x[3], allies[i].hold = {x[4], x[5], x[6]};
  }
}

json squad_achievements(const json& rec, json list) {
  if (!rec.is_object() || !rec.contains("squad") || !rec["squad"].is_object() || !list.is_array()) return list;
  json allies = rec["squad"].value("allies", file()["defaults"].value("allies", json::array()));
  bool heals = std::any_of(allies.begin(), allies.end(), [](const json& a) { return a.is_object() && a.value("heals", false); });
  for (json e : file().value("achievements", json::array()))
    if (e.value("needs", "") != "heals" || heals) e.erase("needs"), list.push_back(e);
  return list;
}
