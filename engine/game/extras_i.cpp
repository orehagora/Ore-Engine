// extras_i.h: fourteen small mechanics, each on its own record key, all driven from Xi::steer (one call a play step).
#include "extras_i.h"
#include "combat.h"
#include "gdmath.h"
#include "pack.h"
#include "progress.h"
#include "vehicle.h"
using nlohmann::json;
using namespace gd;

static const char* KEYS[] = {"decorating", "diplomacy", "energy_shield", "factions", "level_select", "overworld_map", "vehicle_building",
                             "vehicle_combat", "active_time", "zero_gravity", "territory", "camera_shake", "item_synergies", "match_clock"};
static float num(const json& j, const char* k, float fb) { return Xi::num_(j, k, fb); }
static glm::vec3 at3(const json& a) { return {a[0].get<float>(), a[1].get<float>(), a[2].get<float>()}; }
static float flat(glm::vec3 a, glm::vec3 b) { return glm::length(glm::vec2(a.x - b.x, a.z - b.z)); }
static Ride* ride_of(Game& g) { return g.rides && g.rides->riding >= 0 ? &g.rides->list[g.rides->riding] : nullptr; }
static bool live(const Mob& c) { return c.mode != "dead"; }

std::shared_ptr<Xi> Xi::make(const json& rec) {
  json c = json::object();
  for (const char* k : KEYS)
    if (rec.contains(k) && rec[k].is_object()) c[k] = rec[k];
  if (c.empty()) return nullptr;
  auto x = std::make_shared<Xi>();
  x->cfg = c;
  return x;
}

void Xi::setup(Game& g) {
  if (has("energy_shield")) shield = num(cfg["energy_shield"], "max", 20);
  if (has("match_clock")) left = num(cfg["match_clock"], "secs", 60);
  if (has("item_synergies") && g.arena)
    for (auto& s : cfg["item_synergies"].value("sets", json::array()))
      g.arena->fxbook.add("syn_" + s.value("id", ""), Json::parse(json{{"stat", s.value("stat", "damage")}, {"mag", num(s, "mag", 0.3f)}, {"secs", 0.5}}.dump()));
}

bool Xi::edge(Game& g, const char* action) {
  bool now = !g.ai && g.held(action), was = held_.count(action) > 0;
  now ? (void)held_.insert(action) : (void)held_.erase(action);
  return now && !was;
}

int Xi::absorb(int dmg) { // Survival::hurt: the shield takes what it can
  if (!has("energy_shield") || shield <= 0) return dmg;
  auto& c = cfg["energy_shield"];
  sh_wait = num(c, "delay", 2.5f);
  float take = std::min(shield, (float)dmg);
  shield -= take;
  if (shield <= 0) broke++;
  return std::max(0, (int)std::ceil(dmg - take - 1e-4f));
}

glm::vec3 Xi::steer(Game& g, glm::vec3 want, float dt) {
  t += dt;
  Mobs* ms = g.arena ? &g.arena->mobs : nullptr;
  Ride* r = ride_of(g);
  const glm::vec3 me = g.player.position;
  const bool bot = g.ai;
  const double dmg_mul = g.arena ? g.arena->life.fx.mul("damage") : 1.0;
  hop_cd -= dt;
  auto nearest = [&](float within, bool hostile, glm::vec3 from) {
    MobP best;
    if (ms)
      for (auto& c : ms->live)
        if (live(*c) && (!hostile || ms->hostile(*c)) && flat(c->p, from) < within && (!best || flat(c->p, from) < flat(best->p, from))) best = c;
    return best;
  };
  auto travel = [&](glm::vec3 to, const char* ev, const std::string& what) {
    if (g.has_gen && to.y <= 0.001f) to.y = (float)g.gen.surface(to.x, to.z) + 0.2f;
    if (r) r->pos = to;
    g.player.position = to, g.player.velocity = glm::vec3(0), hop_cd = 1;
    g.happened(ev, what);
  };
  const bool calm = !nearest(12, true, me);
  glm::vec3 pull(0);
  float pull_d = 1e9f;
  auto pull_to = [&](glm::vec3 a) { float d = flat(a, me); if (d < pull_d) pull_d = d, pull = a - me; };
  auto pack_money = [&]() { return g.pack ? g.pack->money : 1e9; };

  if (has("decorating")) { // spots, items bought one by one; comfort at a spot heals
    auto& c = cfg["decorating"];
    auto items = c.value("items", json::array());
    bool in_spot = false;
    for (auto& s : c.value("spots", json::array())) {
      std::string sid = s.value("id", ""), prefix = "d:" + sid + ":";
      glm::vec3 a = at3(s["at"]);
      bool here = flat(a, me) < num(s, "radius", 4);
      in_spot |= here;
      const json* next = nullptr;
      for (auto& it : items)
        if (!done.count(prefix + it.value("id", ""))) { next = &it; break; }
      if (!next) continue;
      float cost = num(*next, "cost", 5);
      if (bot && calm && pack_money() >= cost) pull_to(a);
      if (here && (edge(g, "decorate") || (bot && pack_money() >= cost)) && pack_money() >= cost) {
        if (g.pack) g.pack->money -= cost;
        done.insert(prefix + next->value("id", "")), comfort += num(*next, "comfort", 1);
        g.hud = "PLACED " + next->value("name", next->value("id", "")), g.hud_t = 2, g.happened("decorate", sid + ":" + next->value("id", ""));
      }
    }
    if (in_spot && g.arena && comfort > 0 && !g.arena->life.dead) {
      heal_acc += comfort * num(c, "regen", 0.3f) * dt;
      if (heal_acc >= 1) heal_acc -= 1, g.arena->life.hp = std::min(g.arena->life.max_hp, g.arena->life.hp + 1);
    }
  }

  if (has("diplomacy") && ms) { // pay a hostile creature off: it is peaceful from then on
    auto& c = cfg["diplomacy"];
    float offer = num(c, "offer", 5);
    MobP foe;
    for (auto& m : ms->live) {
      bool kind_ok = !c.contains("kinds") || c["kinds"].empty() || std::find(c["kinds"].begin(), c["kinds"].end(), m->name) != c["kinds"].end();
      if (live(*m) && kind_ok && ms->hostile(*m) && flat(m->p, me) < num(c, "range", 6) && (!foe || flat(m->p, me) < flat(foe->p, me))) foe = m;
    }
    bool ask = edge(g, "parley") || (bot && foe);
    if (foe && ask && pack_money() >= offer) {
      if (g.pack) g.pack->money -= offer;
      foe->tame = true, foe->angry = 0, foe->target.reset(), foe->mode = "wander", parleys++;
      g.hud = "THE " + foe->name + " AGREES", g.hud_t = 2, g.happened("parley", foe->name);
    }
  }

  if (has("energy_shield")) { // the damage was taken in absorb(); here it comes back and its breaks are told
    auto& c = cfg["energy_shield"];
    float mx = num(c, "max", 20);
    if (broke != told) { if (broke > told) g.happened("shield", "break"); told = broke; }
    if ((sh_wait -= dt) <= 0 && shield < mx) shield = std::min(mx, shield + num(c, "regen", 4) * dt);
  }

  if (has("factions") && ms && g.arena) { // kills move standing; friends are peaceful, foes angry
    auto& c = cfg["factions"];
    for (auto& f : c.value("list", json::array())) {
      std::string id = f.value("id", "");
      if (!rep.count(id)) rep[id] = num(f, "rep", 0);
      int k = 0;
      for (auto& n : f.value("kinds", json::array())) k += g.arena->stats["killed"].value(n.get<std::string>(), 0);
      int d = k - kills_seen[id];
      kills_seen[id] = k;
      if (d > 0) {
        rep[id] += d * num(c, "kill", -10);
        for (auto& rv : f.value("rivals", json::array())) rep[rv.get<std::string>()] += d * num(c, "rival", 3);
      }
    }
    for (auto& f : c.value("list", json::array())) {
      std::string id = f.value("id", "");
      float v = rep[id];
      for (const char* st : {"friend", "foe"}) {
        bool on = st[0] == 'f' && st[1] == 'r' ? v >= num(c, "friend", 20) : v <= num(c, "foe", -20);
        std::string key = std::string(st) + ":" + id;
        if (on != (done.count(key) > 0)) { on ? (void)done.insert(key) : (void)done.erase(key); if (on) g.set_flag(key), g.hud = id + " " + st, g.hud_t = 2, g.happened("faction", key); }
      }
      for (auto& m : ms->live)
        if (live(*m) && std::find(f["kinds"].begin(), f["kinds"].end(), m->name) != f["kinds"].end()) {
          if (done.count("friend:" + id)) m->tame = true, m->angry = 0;
          else if (done.count("foe:" + id)) m->tame = false, m->angry = std::max(m->angry, 5.0);
        }
    }
  }

  auto nodes = [&](const char* key, const char* list) { // (id, at) of a list, in order
    std::vector<std::pair<std::string, glm::vec3>> v;
    for (auto& n : cfg[key].value(list, json::array())) v.push_back({n.value("id", ""), at3(n["at"])});
    return v;
  };
  if (has("level_select")) { // clearing a level opens the next; the key goes to the next open one
    auto& c = cfg["level_select"];
    auto all = nodes("level_select", "levels");
    auto lv = c.value("levels", json::array());
    std::vector<std::pair<std::string, glm::vec3>> ok;
    for (size_t i = 0; i < lv.size(); i++) {
      if (lv[i].contains("clear") && flat(at3(lv[i]["clear"]), me) < num(c, "reach", 4) && done.insert("clear:" + all[i].first).second) g.set_flag("cleared_" + all[i].first), g.hud = "CLEARED " + lv[i].value("name", all[i].first), g.hud_t = 2, g.happened("level", "clear:" + all[i].first);
      if (i == 0 || done.count("clear:" + all[i - 1].first)) ok.push_back(all[i]);
      if (flat(all[i].second, me) < num(c, "reach", 4)) at_level = all[i].first;
    }
    bool go = edge(g, "level_next") || (bot && hop_cd <= 0 && done.count("clear:" + at_level) && ok.size() > 1);
    if (go && !ok.empty()) {
      size_t i = 0;
      for (; i < ok.size(); i++) if (ok[i].first == at_level) break;
      auto& to = ok[(i + 1) % ok.size()];
      at_level = to.first, travel(to.second, "level", "go:" + to.first);
    }
  }

  if (has("overworld_map")) { // a graph of nodes: the key walks one link on
    auto& c = cfg["overworld_map"];
    auto nd = c.value("nodes", json::array());
    for (auto& n : nd)
      if (flat(at3(n["at"]), me) < num(c, "reach", 3)) at_node = n.value("id", ""), done.insert("node:" + at_node);
    std::vector<std::pair<std::string, glm::vec3>> ok;
    for (auto& n : nd)
      if (n.value("id", "") == at_node)
        for (auto& l : n.value("links", json::array()))
          for (auto& m : nd)
            if (m.value("id", "") == l.get<std::string>()) ok.push_back({m.value("id", ""), at3(m["at"])});
    if (!ok.empty() && (edge(g, "world_next") || (bot && hop_cd <= 0))) {
      int pick = 0; // the auto-player: an unvisited one, else the nearest its goal
      glm::vec3 goal = g.rec.contains("goal") ? at3(g.rec["goal"]) : me;
      for (int i = 1; i < (int)ok.size(); i++) {
        bool vi = done.count("node:" + ok[i].first), vp = done.count("node:" + ok[pick].first);
        if ((vp && !vi) || (vp == vi && flat(ok[i].second, goal) < flat(ok[pick].second, goal))) pick = i;
      }
      if (!bot) pick = hop_n++ % (int)ok.size();
      at_node = ok[pick].first, travel(ok[pick].second, "node", at_node), done.insert("node:" + at_node), g.set_flag("node_" + at_node);
    }
  }

  if (has("vehicle_building") && r) { // parts from the bag onto the ridden vehicle, then it is faster
    auto& c = cfg["vehicle_building"];
    auto& p = parts[r];
    if ((edge(g, "vbuild") || bot) && g.pack && p.first < (int)num(c, "max", 4))
      for (auto& s : c.value("parts", json::array()))
        if (g.pack->take(s.value("item", ""), 1)) {
          p.first++, p.second += num(s, "speed", 0.15f), built++, g.hud = "FITTED " + s.value("item", ""), g.hud_t = 2, g.happened("vbuild", s.value("item", ""));
          break;
        }
    glm::vec3 nose = r->nose();
    if (p.second > 0 && r->forward_speed() > 1) r->pos += normalized(glm::vec3(nose.x, 0, nose.z)) * p.second * r->top() * dt;
  }

  vf_cd -= dt;
  if (has("vehicle_combat") && r && ms) { // shots from a ridden vehicle at what is ahead
    auto& c = cfg["vehicle_combat"];
    glm::vec3 nose = normalized(glm::vec3(r->nose().x, 0, r->nose().z));
    MobP best;
    for (auto& m : ms->live) {
      glm::vec3 to(m->p.x - r->pos.x, 0, m->p.z - r->pos.z);
      float d = glm::length(to);
      if (live(*m) && ms->hostile(*m) && d < num(c, "range", 18) && d > 0.1f && glm::dot(to / d, nose) > num(c, "cone", 0.85f) && (!best || d < flat(best->p, r->pos))) best = m;
    }
    if (best && vf_cd <= 0 && (bot || g.held("vfire"))) {
      ms->hurt(best, num(c, "damage", 3) * (float)dmg_mul, r->pos, true);
      vf_cd = num(c, "every", 0.6f), vshots++, g.happened("vfire", best->name);
    }
  }

  if (has("active_time")) { // a gauge that fills, then one strike
    auto& c = cfg["active_time"];
    atb = std::min(num(c, "fill", 5), atb + dt);
    if (atb >= num(c, "fill", 5) && ms) {
      MobP foe = nearest(num(c, "reach", 3), true, me);
      if (foe && (edge(g, "atb") || bot)) {
        ms->hurt(foe, num(c, "damage", 6) * (float)dmg_mul, me, true);
        atb = 0, strikes++, g.happened("atb", foe->name);
      }
    }
  }

  zero = false;
  if (has("zero_gravity")) { // no gravity (in the zones, or everywhere): a jump held pushes up
    auto& c = cfg["zero_gravity"];
    auto zs = c.value("zones", json::array());
    zero = zs.empty();
    for (auto& z : zs) zero |= flat(at3(z["at"]), me) < num(z, "radius", 10);
    if (zero) {
      if (!bot && g.held("jump")) g.player.velocity.y = g.player.on_floor ? num(c, "thrust", 6) : g.player.velocity.y + num(c, "thrust", 6) * dt; // a push off the floor (a jump's own lift needs gravity)
      g.player.velocity.y *= 1 - std::min(1.0f, 0.5f * dt);
    }
  }

  if (has("territory")) { // hold ground with no foe about: it is yours and pays
    auto& c = cfg["territory"];
    float income = 0;
    for (auto& z : c.value("zones", json::array())) {
      std::string id = z.value("id", ""), own = "own:" + id;
      glm::vec3 a = at3(z["at"]);
      float rad = num(z, "radius", 6);
      if (done.count(own)) { income += num(z, "pay", 1); continue; }
      if (bot && calm) pull_to(a);
      bool foe = nearest(rad, true, a) != nullptr;
      if (flat(a, me) < rad && !foe) {
        if ((cap[id] += dt) >= num(z, "hold", 4)) done.insert(own), g.set_flag("owned_" + id), g.hud = "TOOK " + id, g.hud_t = 2, g.happened("territory", own);
      } else cap[id] = std::max(0.0f, cap[id] - dt);
    }
    if (income > 0 && (pay_t += dt) >= num(c, "every", 5)) pay_t = 0, g.pack ? (void)g.pack->credit(income) : void(), g.happened("territory", "pay");
  }

  if (has("camera_shake") && g.arena) {
    auto& c = cfg["camera_shake"];
    if (last_hp >= 0 && g.arena->life.hp < last_hp) shake = std::max(shake, num(c, "hurt", 0.15f));
    if (g.arena->_hit_t > last_hit + 1e-6) shake = std::max(shake, num(c, "hit", 0.05f));
    last_hp = g.arena->life.hp, last_hit = g.arena->_hit_t;
    shake *= std::max(0.0f, 1 - num(c, "decay", 6) * dt);
  }

  if (has("item_synergies") && g.pack && g.arena)
    for (auto& s : cfg["item_synergies"].value("sets", json::array())) {
      std::string id = s.value("id", "");
      bool all = true;
      for (auto& it : s.value("items", json::array())) all &= g.pack->count(it.get<std::string>()) > 0;
      if (all) g.arena->life.fx.apply(Json("syn_" + id), "synergy");
      if (all != (syn_on.count(id) > 0)) { all ? (void)syn_on.insert(id) : (void)syn_on.erase(id); if (all) g.hud = "SET " + id, g.hud_t = 2, g.happened("synergy", id); }
    }

  if (has("match_clock") && !over) {
    auto& c = cfg["match_clock"];
    if ((left -= dt) <= 0) {
      period++, left = num(c, "secs", 60);
      g.happened("period", std::to_string(period));
      if (period >= (int)num(c, "periods", 2)) over = true, left = 0, g.set_flag(c.value("flag", "time_up")), g.hud = "TIME", g.hud_t = 3, g.happened("match_end", "");
      else g.hud = "PERIOD " + std::to_string(period + 1), g.hud_t = 2;
    }
  }
  if (over && cfg["match_clock"].value("freeze", false)) want = glm::vec3(0);

  if (bot && pull_d < 1e8f && glm::length(glm::vec2(pull.x, pull.z)) > 0.5f && !(g.arena && nearest(8, true, me))) want = normalized(glm::vec3(pull.x, 0, pull.z));
  return want;
}

void Xi::jolt(const std::string& sound, float dist) {
  if (!has("camera_shake")) return;
  const json b = cfg["camera_shake"].value("blasts", json::object()).value(sound, json());
  if (!b.is_object()) return;
  const float range = num(b, "range", 30), k = 1 - dist / std::max(1.0f, range);
  if (k > 0) shake = std::max(shake, num(b, "max", 0.3f) * k), jolts++;
}

void Xi::view(const Game&, View& v) const {
  if (shake > 0.0005f) v.view = glm::translate(glm::mat4(1), glm::vec3(shake * sinf((float)t * 53), shake * sinf((float)t * 71), 0)) * v.view;
}

void Xi::draw(const Game& g) const {
  if (!g.arena) return;
  auto box = [&](glm::vec3 p, glm::vec3 s, const char* col) {
    Material m;
    m.tex = g.arena->white, m.tint = hex_colour(col), m.unsnapped = true;
    ps1_draw(godot_mesh(false, 0), m, glm::scale(glm::translate(glm::mat4(1), p), s));
  };
  if (has("decorating")) {
    int n = 0;
    for (auto& s : cfg["decorating"].value("spots", json::array())) {
      glm::vec3 a = at3(s["at"]);
      for (auto& it : cfg["decorating"].value("items", json::array()))
        if (done.count("d:" + s.value("id", "") + ":" + it.value("id", ""))) box(a + glm::vec3(1.2f * (n++ % 4) - 1.8f, 0.3f, 1.4f), glm::vec3(0.6f), "#c08040");
    }
  }
  if (has("territory"))
    for (auto& z : cfg["territory"].value("zones", json::array())) box(at3(z["at"]) + glm::vec3(0, 1.5f, 0), glm::vec3(0.3f, 3, 0.3f), done.count("own:" + z.value("id", "")) ? "#30c030" : "#909090");
}

std::string Xi::note(const Game&) const {
  std::string s;
  if (has("energy_shield")) s += " Shield " + std::to_string((int)shield) + ".";
  if (has("active_time") && atb >= num(cfg["active_time"], "fill", 5)) s += " Strike ready.";
  if (has("territory")) { int n = 0; for (auto& d : done) n += d.rfind("own:", 0) == 0; s += " Holds " + std::to_string(n) + " territories."; }
  if (has("match_clock")) s += over ? " Time is up." : " Period " + std::to_string(period + 1) + ": " + std::to_string((int)left) + " s.";
  if (zero) s += " Floating (no gravity).";
  if (!syn_on.empty()) s += " Item set active.";
  return s;
}

json Xi::save() const { return {{"rep", rep}, {"done", done}, {"comfort", comfort}}; }
void Xi::restore(const json& j) {
  if (!j.is_object()) return;
  rep = j.value("rep", std::map<std::string, float>()), done = j.value("done", std::set<std::string>()), comfort = j.value("comfort", 0.0f);
}

static bool part = Progress::part("extras_i", [](Game& g) { return g.xi ? g.xi->save() : json(); }, [](Game& g, const json& j, bool) { if (g.xi) g.xi->restore(j); });
