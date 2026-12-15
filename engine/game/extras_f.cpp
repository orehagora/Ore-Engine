// extras_f.h: fourteen small mechanics, each on its own record key, all driven from Xf::steer (one call a play step).
#include "extras_f.h"
#include "clock.h"
#include "combat.h"
#include "gdmath.h"
#include "gl.h"
#include "pack.h"
#include "vehicle.h"
#include <SDL3/SDL_scancode.h>
using nlohmann::json;
using namespace gd;

static const char* KEYS[] = {"fast_travel", "screen_warp", "vehicle_ram", "charge_tackle", "time_loop", "wrap_world", "docking",
                             "hyperspace", "torch", "hold_charge", "slipstream", "card_draft", "extra_action", "double_damage"};
static float num(const json& j, const char* k, float fb) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<float>() : fb; }
static glm::vec3 at3(const json& a) { return {a[0].get<float>(), a[1].get<float>(), a[2].get<float>()}; }
static float flat(glm::vec3 a, glm::vec3 b) { return glm::length(glm::vec2(a.x - b.x, a.z - b.z)); }
static Ride* ride_of(Game& g) { return g.rides && g.rides->riding >= 0 ? &g.rides->list[g.rides->riding] : nullptr; }
static float radius(const Mob& c) { return c.k().contains("r") ? c.k()["r"].get<float>() : 0.4f; }
static bool live(const Mob& c) { return c.mode != "dead"; }

std::shared_ptr<Xf> Xf::make(const json& rec) {
  json c = json::object();
  for (const char* k : KEYS)
    if (rec.contains(k) && rec[k].is_object()) c[k] = rec[k];
  if (c.empty()) return nullptr;
  auto x = std::make_shared<Xf>();
  x->cfg = c;
  return x;
}

void Xf::setup(Game& g) {
  if (has("time_loop")) loop_left = num(cfg["time_loop"], "secs", 90);
  if (has("torch")) battery = num(cfg["torch"], "battery", 60);
  if (has("extra_action")) extra = (int)num(cfg["extra_action"], "max", 1);
  if (has("double_damage"))
    for (auto& p : cfg["double_damage"].value("pickups", json::array())) picks.push_back({at3(p["at"]), num(p, "respawn", 20), 0});
  if (g.arena) { // the effect book gets the kinds (a file-less add): cards that change a stat, the damage pickup
    if (has("double_damage")) {
      auto& c = cfg["double_damage"];
      g.arena->fxbook.add("xf_double", Json::parse(json{{"stat", "damage"}, {"mag", num(c, "mult", 2) - 1}, {"secs", num(c, "secs", 10)}}.dump()));
    }
    if (has("card_draft"))
      for (auto& d : cfg["card_draft"].value("pool", json::array()))
        if (d.contains("stat")) g.arena->fxbook.add("card_" + d.value("id", ""), Json::parse(json{{"stat", d["stat"]}, {"mag", num(d, "mag", 0.25f)}, {"secs", num(d, "secs", 30)}}.dump()));
  }
}

bool Xf::edge(Game& g, const char* action) {
  bool now = !g.ai && g.held(action), was = held_.count(action) > 0;
  now ? (void)held_.insert(action) : (void)held_.erase(action);
  return now && !was;
}

void Xf::travel(Game& g, glm::vec3 to, const char* ev, const std::string& what) {
  if (g.has_gen && to.y <= 0.001f) to.y = (float)g.gen.surface(to.x, to.z) + 0.2f;
  if (Ride* r = ride_of(g)) r->pos = to + glm::vec3(0, 0.0f, 0);
  g.player.position = to, g.player.velocity = glm::vec3(0);
  g.happened(ev, what);
}

float Xf::speed() const {
  float m = 1;
  if (ch_t > 0) m *= num(cfg["charge_tackle"], "speed", 2.2f);
  if (hc_held) m *= num(cfg["hold_charge"], "slow", 0.6f);
  return m;
}

glm::vec3 Xf::steer(Game& g, glm::vec3 want, float dt) {
  t += dt;
  Mobs* ms = g.arena ? &g.arena->mobs : nullptr;
  Ride* r = ride_of(g);
  const glm::vec3 me = g.player.position, face(-sinf(g.yaw), 0, -cosf(g.yaw));
  const double dmg_mul = g.arena ? g.arena->life.fx.mul("damage") : 1.0;
  const bool bot = g.ai;
  auto nearest = [&](float within, bool hostile) { // the closest live creature (copy: hurting may remove it)
    MobP best;
    if (ms)
      for (auto& c : ms->live)
        if (live(*c) && (!hostile || ms->hostile(*c)) && flat(c->p, me) < within && (!best || flat(c->p, me) < flat(best->p, me))) best = c;
    return best;
  };
  const bool has_goal = g.rec.contains("goal");
  const glm::vec3 goal = has_goal ? at3(g.rec["goal"]) : me;

  if (has("fast_travel")) { // discovered points; the key jumps to the next found one
    auto& c = cfg["fast_travel"];
    ft_cd -= dt;
    std::vector<std::pair<std::string, glm::vec3>> ok;
    for (auto& p : c.value("points", json::array())) {
      std::string id = p.value("id", ""), nm = p.value("name", id);
      glm::vec3 a = at3(p["at"]);
      if (!found.count(id) && flat(a, me) < num(c, "found", 6)) found.insert(id), g.hud = "FOUND: " + nm, g.hud_t = 2, g.happened("fast_travel", "found:" + id);
      if (found.count(id)) ok.push_back({id, a});
    }
    if (!ok.empty() && edge(g, "travel")) {
      ft_i = (ft_i + 1) % (int)ok.size();
      travel(g, ok[ft_i].second, "fast_travel", ok[ft_i].first), ft_cd = 3;
    } else if (bot && has_goal && ft_cd <= 0) { // the auto-player: to the found point nearest its goal, when that saves a long walk
      float here = flat(me, goal), min_save = num(c, "bot_min", 60);
      int best = -1;
      for (int i = 0; i < (int)ok.size(); i++)
        if (flat(ok[i].second, goal) < here - min_save && (best < 0 || flat(ok[i].second, goal) < flat(ok[best].second, goal))) best = i;
      if (best >= 0) travel(g, ok[best].second, "fast_travel", ok[best].first), ft_cd = 5;
    }
  }

  if (has("screen_warp")) { // the wobble's strength eases towards on or off
    auto& c = cfg["screen_warp"];
    std::string when = c.value("when", "always");
    bool on = when == "always" || (when.rfind("flag:", 0) == 0 && g.flag(when.substr(5))) || (when == "low_hp" && g.arena && g.arena->life.hp < 0.3 * g.arena->life.max_hp);
    if (on != held_.count("warp") > 0) on ? (void)held_.insert("warp") : (void)held_.erase("warp"), g.happened("warp", on ? "on" : "off");
    warp += ((on ? 1.0f : 0.0f) - warp) * std::min(1.0f, dt * 4);
  }

  for (auto it = ram_cd.begin(); it != ram_cd.end();) it = (it->second -= dt) <= 0 ? ram_cd.erase(it) : std::next(it);
  if (has("vehicle_ram") && r && ms) { // a ridden vehicle hurts what it hits, by its speed
    auto& c = cfg["vehicle_ram"];
    float spd = glm::length(glm::vec2(r->vel.x, r->vel.z));
    if (spd >= num(c, "min_speed", 5))
      for (auto& m : std::vector<MobP>(ms->live))
        if (live(*m) && flat(m->p, r->pos) < num(c, "radius", 2.4f) + radius(*m) && !ram_cd.count(m.get())) {
          ms->hurt(m, num(c, "per_speed", 0.6f) * spd * (float)dmg_mul, r->pos, true);
          ram_cd[m.get()] = num(c, "every", 0.5f), rams++, r->vel *= num(c, "slow", 0.85f);
          g.happened("ram", m->name);
        }
  }

  ch_cd -= dt;
  if (has("charge_tackle")) { // a short run that knocks over what it meets
    auto& c = cfg["charge_tackle"];
    if (ch_t <= 0 && ch_cd <= 0) {
      MobP foe = bot ? nearest(6.5f, true) : nullptr;
      if (edge(g, "charge") || (foe && flat(foe->p, me) > 2.2f)) {
        glm::vec3 to = foe ? glm::vec3(foe->p.x - me.x, 0, foe->p.z - me.z) : face;
        ch_dir = normalized(to), ch_t = num(c, "secs", 0.45f), ch_cd = num(c, "cooldown", 1.8f), ch_hit.clear(), tackles++;
        g.happened("charge", "start");
      }
    }
    if (ch_t > 0) {
      ch_t -= dt;
      want = ch_dir;
      if (ms)
        for (auto& m : std::vector<MobP>(ms->live)) {
          glm::vec3 to(m->p.x - me.x, 0, m->p.z - me.z);
          if (live(*m) && !ch_hit.count(m.get()) && glm::length(to) < num(c, "reach", 1.7f) + radius(*m) && glm::dot(normalized(to), ch_dir) > 0.3f) {
            ch_hit.insert(m.get());
            ms->hurt(m, num(c, "damage", 3) * (float)dmg_mul, me, true);
            g.happened("charge", "hit:" + m->name);
          }
        }
    }
  }

  if (has("time_loop")) { // the time runs out: back at the start, flags and bag kept (they are not touched)
    auto& c = cfg["time_loop"];
    int cap = (int)num(c, "loops", 0);
    if ((loop_left -= dt) <= 0 && (cap == 0 || loops < cap)) {
      loops++, loop_left = num(c, "secs", 90);
      glm::vec3 s = g.rec.contains("start") ? at3(g.rec["start"]) : glm::vec3(0);
      g.player.position = s, g.player.velocity = glm::vec3(0);
      if (r) r->pos = s, r->vel = glm::vec3(0);
      if (g.arena) g.arena->life.hp = g.arena->life.max_hp;
      g.set_flag("loop_" + std::to_string(loops));
      g.hud = "LOOP " + std::to_string(loops + 1), g.hud_t = 2;
      g.happened("loop", std::to_string(loops));
    }
  }

  if (has("wrap_world")) { // leaving one edge enters the opposite one
    auto& c = cfg["wrap_world"];
    json h = c.value("half", json(120));
    float hx = h.is_array() ? h[0].get<float>() : h.get<float>(), hz = h.is_array() ? h[1].get<float>() : hx;
    auto fold = [](float v, float half) { return v > half ? v - 2 * half : v < -half ? v + 2 * half : v; };
    glm::vec3 p = me, w(fold(p.x, hx), p.y, fold(p.z, hz));
    if (w != p) {
      g.player.position = w, wraps++;
      if (r) r->pos = w;
      g.happened("wrap", "");
    }
  }

  if (has("docking") && r) { // slow and close: held at the station, refuelled
    std::string now;
    for (auto& s : cfg["docking"].value("stations", json::array())) {
      glm::vec3 a = at3(s["at"]);
      if (flat(a, r->pos) < num(s, "radius", 8) && glm::length(r->vel) < num(s, "speed", 6)) {
        now = s.value("id", "");
        if (docked != now) docked = now, dock_t = 0;
        float was = dock_t;
        dock_t += dt;
        r->pos.x += (a.x - r->pos.x) * std::min(1.0f, 2 * dt), r->pos.z += (a.z - r->pos.z) * std::min(1.0f, 2 * dt);
        r->vel *= 1 - std::min(1.0f, 3 * dt), r->fuel = std::min(1.0f, r->fuel + num(s, "refuel", 0.5f) * dt);
        if (was < num(s, "hold", 1.5f) && dock_t >= num(s, "hold", 1.5f)) docks++, g.set_flag("docked_" + now), g.happened("dock", now);
        break;
      }
    }
    if (now.empty()) docked = "";
  }

  hy_cd -= dt;
  if (has("hyperspace")) { // hold the key to charge, the jump takes the ride too
    auto& c = cfg["hyperspace"];
    auto tg = c.value("targets", json::array());
    int pick = -1;
    if (bot && has_goal && !tg.empty()) {
      float here = flat(me, goal), save = num(c, "bot_min", 80);
      for (int i = 0; i < (int)tg.size(); i++)
        if (flat(at3(tg[i]["at"]), goal) < here - save * 0.5f && here > save && (pick < 0 || flat(at3(tg[i]["at"]), goal) < flat(at3(tg[pick]["at"]), goal))) pick = i;
    }
    bool want_jump = (!bot && g.held("hyperjump")) || pick >= 0;
    float cost = num(c, "fuel", 0);
    if (want_jump && hy_cd <= 0 && !tg.empty() && (!r || r->fuel >= cost)) {
      if ((hy_charge += dt) >= num(c, "charge", 2)) {
        int i = pick >= 0 ? pick : hy_i++ % (int)tg.size();
        if (r) r->fuel -= cost;
        travel(g, at3(tg[i]["at"]), "hyperspace", tg[i].value("id", ""));
        hy_charge = 0, hy_cd = num(c, "cooldown", 4), jumps++;
      }
    } else hy_charge = 0;
  }

  if (has("torch")) { // a lamp on a battery: the view gets its light; the bag's batteries swap in
    auto& c = cfg["torch"];
    double mx = num(c, "battery", 60);
    if (edge(g, "torch") && (torch_on || battery > 0)) torch_on = !torch_on;
    if (bot) torch_on = battery > 0 && (g.clk ? Clock::daylight(g) < 0.4 : true);
    if (torch_on && (battery -= num(c, "drain", 1) * dt) <= 0) battery = 0, torch_on = false, g.happened("torch", "dead");
    std::string item = c.value("item", "battery");
    if (battery <= 0.2 * mx && g.pack && g.pack->count(item) > 0 && g.pack->take(item, 1)) battery = std::min(mx, battery + num(c, "recharge", 30)), g.happened("torch", "swap");
  }

  if (has("hold_charge")) { // hold to charge, let go to hit harder
    auto& c = cfg["hold_charge"];
    float secs = num(c, "secs", 1.2f), reach = num(c, "reach", 2.4f);
    MobP foe = bot ? nearest(reach + 2.5f, true) : nullptr;
    bool down = bot ? (foe && hc < secs) : g.held("hold_charge");
    if (down) hc += dt, hc_held = true;
    else if (hc_held) {
      hc_held = false;
      if (hc >= num(c, "min", 0.25f)) {
        float share = std::clamp((hc - num(c, "min", 0.25f)) / std::max(0.01f, secs - num(c, "min", 0.25f)), 0.0f, 1.0f);
        MobP best;
        if (ms)
          for (auto& m : ms->live) {
            glm::vec3 to(m->p.x - me.x, 0, m->p.z - me.z);
            if (live(*m) && glm::length(to) < reach + radius(*m) && (bot || glm::dot(normalized(to), face) > 0.5f) && (!best || flat(m->p, me) < flat(best->p, me))) best = m;
          }
        if (best) {
          ms->hurt(best, num(c, "damage", 4) * (1 + (num(c, "mult", 3) - 1) * share) * (float)dmg_mul, me, true);
          charged_hits++, g.happened("charged_hit", std::to_string((int)(share * 100)));
        }
      }
      hc = 0;
    }
    if (!down && !hc_held) hc = 0;
  }

  if (has("slipstream") && g.rides) { // close behind a moving ride: faster
    auto& c = cfg["slipstream"];
    for (auto& p : c.value("pacers", json::array())) { // a pacer ride drives straight on its own
      int i = (int)num(p, "ride", 1);
      if (i >= 0 && i < (int)g.rides->list.size() && i != g.rides->riding) {
        Ride& o = g.rides->list[i];
        o.pos += o.nose() * num(p, "speed", 14) * dt, o.vel = o.nose() * num(p, "speed", 14);
      }
    }
    bool now = false;
    if (r)
      for (int i = 0; i < (int)g.rides->list.size() && !now; i++) {
        Ride& o = g.rides->list[i];
        glm::vec3 to(o.pos.x - r->pos.x, 0, o.pos.z - r->pos.z), nr = r->nose();
        float d = glm::length(to);
        if (i != g.rides->riding && glm::length(o.vel) >= num(c, "min", 6) && d > 2 && d < num(c, "range", 14) && glm::dot(to / d, normalized(glm::vec3(nr.x, 0, nr.z))) > 0.85f && glm::length(r->vel) >= num(c, "min", 6) * 0.5f) now = true;
      }
    if (now) {
      r->pos += normalized(glm::vec3(r->nose().x, 0, r->nose().z)) * num(c, "boost", 0.25f) * r->top() * dt, draft_secs += dt;
      if (!draft) g.happened("slipstream", "");
    }
    draft = now;
  }

  if (has("card_draft") && g.arena) cards(g, dt);

  if (has("extra_action") && g.arena) { // the swing just made may be followed at once by another
    auto& c = cfg["extra_action"];
    int mx = (int)num(c, "max", 1);
    if (extra < mx && (extra_t += dt) >= num(c, "every", 6)) extra++, extra_t = 0;
    if (g.arena->_hit_t > last_hit + 1e-6 && extra > 0) extra--, g.arena->_hit_t = 0, extras++, g.happened("extra_action", "");
    last_hit = g.arena->_hit_t;
  }

  if (has("double_damage") && g.arena) { // walk into one: damage x mult for secs
    glm::vec3 to(0);
    float near_d = 1e9f;
    for (auto& p : picks) {
      if (p.left > 0) { p.left -= dt; continue; }
      float d = flat(p.at, me);
      if (d < 1.3f) {
        g.arena->life.fx.apply(Json("xf_double"), "double_damage");
        p.left = p.respawn, doubles++, g.hud = "DOUBLE DAMAGE", g.hud_t = 2, g.happened("double_damage", "");
      } else if (d < near_d) near_d = d, to = p.at - me;
    }
    if (bot && g.arena->life.fx.mul("damage") < 1.5 && near_d < 16 && nearest(25, true)) want = normalized(glm::vec3(to.x, 0, to.z));
  }
  return want;
}

void Xf::cards(Game& g, float dt) { // after every N kills three cards are shown; 1-3 (or the auto-player after 2 s) takes one
  auto& c = cfg["card_draft"];
  auto pool = c.value("pool", json::array());
  int kills = 0;
  for (auto& [k, n] : g.arena->stats["killed"].items()) kills += n.get<int>();
  int every = std::max(1, (int)num(c, "every_kills", 3));
  if (offer.empty() && !pool.empty() && kills >= kills_at + every) {
    kills_at = kills, offer_t = 0;
    int n = std::min((int)pool.size(), (int)num(c, "shown", 3));
    for (int i = 0; i < n; i++) {
      auto& d = pool[(drafts * 3 + i) % pool.size()];
      offer.push_back({d.value("id", ""), d.value("name", d.value("id", "")), d});
    }
    std::string h = "CARD:";
    for (int i = 0; i < n; i++) h += "  " + std::to_string(i + 1) + " " + offer[i].name;
    g.hud = h, g.hud_t = 30;
  }
  if (offer.empty()) return;
  offer_t += dt;
  int pick = -1;
  for (int i = 0; i < (int)offer.size(); i++) {
    bool down = !g.ai && i < 3 && g.press("card_pick", i); // the key table's card picks (1-3)
    std::string k = "card" + std::to_string(i);
    if (down && !held_.count(k)) pick = i;
    down ? (void)held_.insert(k) : (void)held_.erase(k);
  }
  if (g.ai && offer_t >= num(c, "auto_s", 2)) { // the best by its "score" (the first of equals)
    pick = 0;
    for (int i = 1; i < (int)offer.size(); i++)
      if (num(offer[i].def, "score", 0) > num(offer[pick].def, "score", 0)) pick = i;
  }
  if (pick < 0) return;
  Card d = offer[pick];
  offer.clear(), drafts++, taken.push_back(d.id), g.hud = "TOOK " + d.name, g.hud_t = 2;
  if (d.def.contains("stat")) g.arena->life.fx.apply(Json("card_" + d.id), "card");
  if (d.def.contains("heal")) g.arena->life.hp = std::min(g.arena->life.max_hp, g.arena->life.hp + d.def["heal"].get<int>());
  if (d.def.contains("give") && g.pack)
    for (auto& [item, n] : d.def["give"].items()) g.pack->add(item, n.get<int>());
  g.happened("card", d.id);
}

void Xf::view(const Game& g, View& v) const {
  if (warp > 0.001f) { // the wobble: the lens breathes in and out, the horizon rocks
    auto& c = cfg["screen_warp"];
    float s = sinf(t * num(c, "speed", 2) * 6.2831853f * 0.5f);
    v.proj[0][0] *= 1 + num(c, "stretch", 0.06f) * warp * s;
    v.proj[1][1] *= 1 - num(c, "stretch", 0.06f) * warp * s;
    v.view = glm::rotate(glm::mat4(1), num(c, "roll", 0.03f) * warp * sinf(t * num(c, "speed", 2) * 4.3f), glm::vec3(0, 0, 1)) * v.view;
  }
  if (torch_on && v.lights.size() < 8) v.lights.push_back({g.player.position + glm::vec3(0, 1.4f, 0), glm::vec3(1.6f, 1.2f, 0.7f), num(cfg["torch"], "range", 14)});
}

void Xf::draw(const Game& g) const {
  if (!g.arena) return;
  for (auto& p : picks) {
    if (p.left > 0) continue;
    Material m;
    m.tex = g.arena->white, m.tint = hex_colour("#ff3030"), m.unsnapped = true;
    glm::mat4 at = glm::translate(glm::mat4(1), p.at + glm::vec3(0, 0.6f + 0.1f * sinf((float)t * 3), 0));
    ps1_draw(godot_mesh(false, 0), m, glm::scale(glm::rotate(at, (float)t * 2, glm::vec3(0, 1, 0)), glm::vec3(0.35f)));
  }
}

std::string Xf::note(const Game& g) const {
  std::string s;
  if (!found.empty()) s += " Fast travel: " + std::to_string(found.size()) + " points found.";
  if (loop_left > 0) s += " Loop " + std::to_string(loops + 1) + ": " + std::to_string((int)loop_left) + " s left.";
  if (torch_on) s += " Torch on, battery " + std::to_string((int)battery) + ".";
  if (!offer.empty()) s += " Choosing a card.";
  if (draft) s += " In a slipstream.";
  if (hy_charge > 0) s += " Charging a hyperspace jump.";
  if (hc_held) s += " Charging a heavy hit.";
  return s;
}
