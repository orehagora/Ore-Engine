// extras_d: see extras_d.h. One struct on Game ("xd"), made only when the record has one of the keys; one hook in the
// fixed step (Game::physics, after the arena's), one in the walk speed, one in the plan line, the body's clip and the key table.
#include "extras_d.h"
#include "combat.h"
#include "map.h"
#include "pack.h"
#include "ui_kit.h"
#include <fstream>
using json = nlohmann::json;

static const char* KEYS[] = {"shrink_zone", "jail", "high_scores", "cages", "routes", "temperature", "jammers", "jammer", "karma", "loadout",
                             "gels", "gel", "boomerang", "infighting", "killstreaks", "emotes", "tutorial"};
static float fl(const json& j, const char* k, float d) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<float>() : d; }
static float flat(glm::vec3 a, glm::vec3 b) { return glm::length(glm::vec2(a.x - b.x, a.z - b.z)); }
static glm::vec3 toward(glm::vec3 from, glm::vec3 to) { glm::vec3 d(to.x - from.x, 0, to.z - from.z); return glm::length(d) > 0.01f ? glm::normalize(d) : glm::vec3(0); }
static void say(Game& g, const std::string& t) { Ui::pop(g, glm::vec3(160, 40, 0), t, glm::vec4(1, 0.9f, 0.3f, 1), false); }
static int kills(Arena& a) { int k = 0; for (auto& [n, v] : a.stats["killed"].items()) k += v.get<int>(); return k; }
static std::string scores_file() { return user_file("high_scores.json"); }

bool ExtrasD::pressed(Game& g, const char* action) {
  bool now = g.held(action), was = down[action];
  down[action] = now;
  return now && !was;
}

void ExtrasD::score(Game& g, bool won) {
  if (!s.contains("high_scores")) return;
  const json& h = s["high_scores"];
  int k = g.arena ? kills(*g.arena) : 0, score = k * 10 + (g.pack ? (int)g.pack->money : 0) + (won ? std::max(0, (int)(fl(h, "par", 60) - t)) : 0);
  json all = json::object();
  try { std::ifstream f(scores_file()); if (f) f >> all; } catch (...) { all = json::object(); }
  if (!all.is_object()) all = json::object();
  std::string title = g.rec.value("title", "");
  json& list = all[title];
  if (!list.is_array()) list = json::array();
  list.push_back({{"score", score}, {"kills", k}, {"secs", (int)t}, {"won", won}});
  std::stable_sort(list.begin(), list.end(), [](const json& a, const json& b) { return a["score"].get<int>() > b["score"].get<int>(); });
  while ((int)list.size() > (int)fl(h, "keep", 5)) list.erase(list.size() - 1);
  write_atomic(scores_file(), all.dump(1));
  bool best = list[0]["score"].get<int>() == score;
  if (best) g.happened("high_score", std::to_string(score));
  say(g, "SCORE " + std::to_string(score) + "  BEST " + std::to_string(list[0]["score"].get<int>()));
}

void ExtrasD::setup(Game& g) {
  g.xd = nullptr;
  json have = json::object();
  for (const char* k : KEYS)
    if (g.rec.contains(k)) have[k] = g.rec[k];
  if (have.empty()) return;
  auto x = std::make_shared<ExtrasD>();
  g.xd = x;
  x->s = have;
  json& s = x->s;
  glm::vec3 start = g.rec.contains("start") ? v3(g.rec["start"]) : g.player.position;
  if (s.contains("shrink_zone")) {
    const json& z = s["shrink_zone"];
    glm::vec3 c = z.contains("center") && z["center"].size() >= 2 ? glm::vec3(z["center"][0].get<float>(), 0, z["center"].back().get<float>()) : start;
    x->zc = {c.x, c.z}, x->zr = fl(z, "radius", 40);
  }
  if (s.contains("cages"))
    for (auto& c : s["cages"]) x->cages.push_back({v3(c["at"]), fl(c, "r", 1.4f), fl(c, "secs", 6)});
  if (s.contains("jammers"))
    for (auto& j : s["jammers"]) x->jams.push_back({v3(j["at"]), fl(j, "r", 6), fl(j, "secs", 0) > 0 ? fl(j, "secs", 0) : -1.0f});
  if (s.contains("gels"))
    for (auto& j : s["gels"]) x->gels.push_back({j.value("kind", "bounce"), v3(j["at"]), fl(j, "r", 2.5f), fl(j, "secs", 0) > 0 ? fl(j, "secs", 0) : -1.0});
  if (s.contains("karma")) x->karma = (int)fl(s["karma"], "start", 0);
  if (g.arena) x->kills_seen = kills(*g.arena);
  x->last = start;
  if (s.contains("loadout") && g.pack) { // a set bag and wallet when the bag is empty (a new game or run)
    const json& l = s["loadout"];
    bool empty = std::all_of(g.pack->slots.begin(), g.pack->slots.end(), [](const Slot& sl) { return sl.empty(); }); // a new game or run: nothing carried yet
    if (l.value("each_load", false) || empty) {
      const json items = l.value("items", json::object());
      for (auto& [item, n] : items.items()) g.pack->add(item, n.get<int>());
      if (l.contains("money")) g.pack->set_money(l["money"].get<double>());
      if (l.contains("hp") && g.arena) g.arena->life.hp = g.arena->life.max_hp = l["hp"].get<int>();
      g.happened("loadout", "");
    }
  }
  static bool blips = false;
  if (!blips) blips = true, Map::blips([](const Game& g, std::vector<Blip>& v) { if (g.xd && g.xd->boom) v.push_back({"boomerang", g.xd->bp, "boomerang"}); });
  g.happened.add("extras_d", [&g](const std::string& e, const std::string& w) {
    if (!g.xd) return;
    ExtrasD& x = *g.xd;
    x.heard.insert(e), x.heard.insert(e + ":" + w);
    if (x.s.contains("karma")) {
      const json& ev = x.s["karma"].value("events", json::object());
      std::string key = ev.contains(e + ":" + w) ? e + ":" + w : e;
      if (ev.contains(key) && ev[key].is_number()) {
        const json& K = x.s["karma"];
        x.karma = std::clamp(x.karma + ev[key].get<int>(), (int)fl(K, "min", -10), (int)fl(K, "max", 10));
        bool good = x.karma >= (int)fl(K, "good", 3), bad = x.karma <= (int)fl(K, "bad", -3);
        if (good != g.flag("karma_good")) g.set_flag("karma_good", good), good ? g.happened("karma_good", "") : void();
        if (bad != g.flag("karma_bad")) g.set_flag("karma_bad", bad), bad ? g.happened("karma_bad", "") : void();
        if (g.ui) Ui::set(g, "karma", x.karma);
      }
    }
    if (x.s.contains("jail")) {
      json crimes = x.s["jail"].value("crimes", json::array({"crime"}));
      if (std::find(crimes.begin(), crimes.end(), e) != crimes.end()) g.set_flag("wanted");
    }
    if (e == "win" || e == "died") x.score(g, e == "win");
    if (e == "jam" && x.s.contains("jammer") && x.jam_cool <= 0) {
      const json& J = x.s["jammer"];
      x.jams.push_back({g.player.position, fl(J, "r", 8), fl(J, "secs", 10)});
      x.jam_cool = fl(J, "cooldown", 20);
    }
  });
}

float ExtrasD::speed(const Game& g) const {
  float m = heat.empty() ? 1.0f : 0.7f;
  if (!gels.empty() && g.player.on_floor)
    for (auto& gl : gels)
      if (flat(gl.at, g.player.position) < gl.r) m *= gl.kind == "speed" ? 1.6f : gl.kind == "stick" ? 0.35f : 1.0f;
  return m;
}

std::string ExtrasD::note(const Game&) const { return said.empty() ? "" : " " + said; }

glm::vec3 ExtrasD::step_(Game& g, glm::vec3 want, float dt) {
  ExtrasD& x = *g.xd;
  json& s = x.s;
  Arena* A = g.arena.get();
  glm::vec3 me = g.player.position, hold = want;
  bool dead = A && A->life.dead, use = x.pressed(g, "use"), freeze = false;
  x.t += dt, x.hint_t += dt;
  x.said.clear();
  auto alive = [&](const MobP& c) { return c->mode != "dead"; };

  if (A) { // killstreaks and the run's end by dying
    int k = kills(*A);
    if (dead && !x.was_dead) x.streak = 0, x.score(g, false);
    else if (k > x.kills_seen && s.contains("killstreaks"))
      for (int i = x.kills_seen; i < k; i++) {
        x.streak++;
        const json& at = s["killstreaks"].value("at", json::object());
        std::string n = std::to_string(x.streak);
        if (!at.contains(n)) continue;
        const json& r = at[n];
        if (r.contains("heal")) A->life.hp = std::min(A->life.max_hp, A->life.hp + r["heal"].get<int>());
        if (r.contains("money") && g.pack) g.pack->credit(r["money"].get<double>());
        say(g, r.value("say", "STREAK " + n)), g.happened("killstreak", n);
      }
    x.kills_seen = k, x.was_dead = dead;
  }

  if (s.contains("shrink_zone")) { // a ring closing in on the centre
    const json& z = s["shrink_zone"];
    float r0 = fl(z, "radius", 40), rm = fl(z, "min", 4);
    x.zr = r0 + (rm - r0) * std::min(1.0f, (float)(x.t / fl(z, "secs", 60)));
    if (x.zr <= rm + 0.01f && !x.zshut) x.zshut = true, g.set_flag("zone_shut"), g.happened("zone_shut", "");
    glm::vec2 m(me.x, me.z);
    bool out = glm::length(m - x.zc) > x.zr;
    if (out && x.zin) g.happened("zone_out", "");
    x.zin = !out;
    if ((x.zt += dt) >= 1) {
      x.zt -= 1;
      float d = fl(z, "damage", 2);
      if (out && A && !dead) A->life.hurt((int)std::ceil(d));
      if (A)
        for (auto& c : A->mobs.live)
          if (alive(c) && glm::length(glm::vec2(c->p.x, c->p.z) - x.zc) > x.zr) A->mobs.hurt(c, d, c->p, false);
    }
    if (g.ai && glm::length(m - x.zc) > x.zr - 3) want = toward(me, glm::vec3(x.zc.x, 0, x.zc.y)), x.said = "Plan: back inside the ring (" + std::to_string((int)x.zr) + " m wide).";
  }

  if (s.contains("jail")) { // wanted + a cop's touch = a cell until the time is served or the bail is paid
    const json& j = s["jail"];
    bool bail = x.pressed(g, "bail");
    double price = fl(j, "bail", 20);
    if (!x.jailed && g.flag("wanted") && A && !dead) {
      json cops = j.value("cops", json::array());
      for (auto& c : A->mobs.live)
        if (alive(c) && flat(c->p, me) < fl(j, "touch", 1.8f) && (cops.empty() ? A->mobs.hostile(*c) : std::find(cops.begin(), cops.end(), c->name) != cops.end())) {
          x.jailed = true, x.jail_t = fl(j, "secs", 15), x.bail_wait = 0;
          g.player.position = v3(j["cell"]), g.player.velocity = glm::vec3(0);
          g.set_flag("jailed"), g.set_flag("wanted", false);
          g.happened("arrested", c->name), say(g, "ARRESTED");
          break;
        }
    } else if (x.jailed) {
      freeze = true;
      x.jail_t -= dt, x.bail_wait += dt;
      bool can = g.pack && g.pack->money >= price;
      x.said = can ? "Plan: pay the bail." : "Plan: serve the time.";
      if ((bail || (g.ai && x.bail_wait > 1)) && can) g.pack->money -= price, x.jailed = false, g.set_flag("jailed", false), g.happened("bailed", ""), say(g, "BAIL PAID");
      else if (x.jail_t <= 0) x.jailed = false, g.set_flag("jailed", false), g.happened("released", ""), say(g, "RELEASED");
    }
  }

  for (size_t i = 0; i < x.cages.size(); i++) { // a trap that holds the player or a creature
    Cage& c = x.cages[i];
    bool rearm = s["cages"][i].value("rearm", false);
    if (c.used && rearm && flat(me, c.at) > c.r * 1.5f) c.used = false;
    if (!c.held && !c.used) {
      if (!dead && flat(me, c.at) < c.r && fabsf(me.y - c.at.y) < 2) c.held = true, c.left = c.secs, c.mob = nullptr, g.happened("caged", "player");
      else if (A)
        for (auto& m : A->mobs.live)
          if (alive(m) && flat(m->p, c.at) < c.r) { c.held = true, c.left = c.secs, c.mob = m, g.happened("caged", m->name); break; }
    } else if (c.held) {
      c.left -= dt + (c.mob ? 0.0 : (use ? 0.5 : g.ai ? dt : 0.0)); // the player (or the auto-player) struggles
      if (c.mob) c.mob->p = c.at, c.mob->v = c.mob->dir = glm::vec3(0), c.mob->cool = std::max(c.mob->cool, 0.5);
      else freeze = true, g.player.position = glm::vec3(c.at.x, me.y, c.at.z), x.said = "Plan: struggle free.";
      if (c.left <= 0 || (c.mob && !alive(c.mob))) c.held = false, c.used = true, g.happened("freed", c.mob ? c.mob->name : "player"), c.mob = nullptr;
    }
  }

  if (s.contains("routes") && g.pack) { // buy at one end, sell at the other
    Pack& P = *g.pack;
    for (auto& r : s["routes"]) {
      float rr = fl(r, "r", 2);
      std::string good = r.value("good", "goods");
      double buy = fl(r, "buy", 3), sell = fl(r, "sell", 9);
      if (P.count(good) == 0 && flat(me, v3(r["from"])) < rr) {
        int n = std::min((int)fl(r, "n", 5), buy > 0 ? (int)(P.money / buy) : 99);
        if (n > 0) n -= P.add(good, n), P.money -= buy * n, x.cargo_of = good;
      } else if (P.count(good) > 0 && flat(me, v3(r["to"])) < rr) {
        int n = P.count(good);
        P.take(good, n), x.profit += P.credit(sell * n) - buy * n, x.cargo++;
        g.happened("route_sold", good), say(g, "SOLD " + std::to_string(n) + " " + good);
      }
      if (g.ai && x.cargo < (int)fl(r, "trips", 3)) {
        glm::vec3 to = P.count(good) > 0 ? v3(r["to"]) : v3(r["from"]);
        want = toward(me, to), x.said = "Plan: haul " + good + " to " + (P.count(good) > 0 ? "market" : "the depot") + ".";
        break;
      }
    }
  }

  if (s.contains("temperature")) { // cold and heat from the weather and the gear, and what they do
    const json& T = s["temperature"];
    float amb = fl(T, "ambient", 15), comfort = fl(T, "comfort", 20);
    glm::vec3 spot(INF);
    for (auto& z : T.value("zones", json::array()))
      if (flat(me, v3(z["at"])) < fl(z, "r", 3)) amb = fl(z, "temp", 20);
    const json gear = T.value("gear", json::object());
    if (g.pack)
      for (auto& [item, d] : gear.items())
        if (g.pack->count(item) > 0) amb += d.get<float>();
    double target = std::clamp(37 + (amb - comfort) * 0.25, 20.0, 45.0);
    x.body += (target - x.body) * std::min(1.0f, fl(T, "rate", 0.1f) * dt);
    std::string now = x.body < fl(T, "cold", 33) ? "cold" : x.body > fl(T, "hot", 41) ? "hot" : "";
    if (now != x.heat) { if (!now.empty()) g.happened(now, ""), say(g, now == "cold" ? "FREEZING" : "OVERHEATED"); x.heat = now; }
    if (!x.heat.empty() && (x.cold_t += dt) >= 3) { x.cold_t = 0; if (A && !dead) A->life.hurt(1); }
    if (g.ai && !x.heat.empty()) {
      float best = 1e9f;
      for (auto& z : T.value("zones", json::array())) {
        bool helps = x.heat == "cold" ? fl(z, "temp", 20) > comfort : fl(z, "temp", 20) < comfort;
        if (helps && flat(me, v3(z["at"])) < best) best = flat(me, v3(z["at"])), spot = v3(z["at"]);
      }
      if (spot.x < INF) want = toward(me, spot), x.said = std::string("Plan: get ") + (x.heat == "cold" ? "warm." : "cool.");
    }
  }

  if (!x.jams.empty() || s.contains("jammer")) { // creatures inside a jammer lose their target and cannot attack
    x.jam_cool -= dt;
    if (g.ai && s.contains("jammer") && x.jam_cool <= 0 && A)
      for (auto& c : A->mobs.live)
        if (alive(c) && A->mobs.hostile(*c) && flat(c->p, me) < 6) { g.happened("jam", ""); break; }
    for (auto& j : x.jams) if (j.left > 0) j.left -= dt;
    std::erase_if(x.jams, [](const Jam& j) { return j.left != -1.0f && j.left <= 0; });
    if (A)
      for (auto& c : A->mobs.live)
        for (auto& j : x.jams)
          if (alive(c) && flat(c->p, j.at) < j.r + 3) { // a little wider: they are held off before they reach
            c->target = nullptr, c->angry = 0, c->seen = false, c->unseen = 9;
            c->cool = std::max(c->cool, 0.4), c->wind = 0, c->scale = c->base_scale;
            for (size_t i = 0, n = c->k().contains("attacks") ? c->k()["attacks"].size() : 0; i < n; i++) { double& w = c->cd["#" + std::to_string(i)]; w = std::max(w, 0.4); }
          }
  }

  if (s.contains("gels") || s.contains("gel")) { // paintable surfaces: bounce, speed, stick
    x.gel_cool -= dt;
    bool throw_ = x.pressed(g, "gel");
    const json G = s.value("gel", json::object());
    if (g.ai && s.contains("gel") && x.gel_cool <= 0) throw_ = true;
    if (throw_ && x.gel_cool <= 0 && s.contains("gel")) {
      glm::vec3 f = A ? A->facing() : glm::vec3(0, 0, -1);
      x.gels.push_back({G.value("kind", "bounce"), me + glm::normalize(glm::vec3(f.x, 0, f.z)) * 4.0f, fl(G, "r", 2.5f), fl(G, "secs", 20)});
      x.gel_cool = fl(G, "every", 3) * (g.ai ? 2 : 1);
      g.happened("gel_thrown", G.value("kind", "bounce"));
    }
    for (auto& gl : x.gels) if (gl.left > 0) gl.left -= dt;
    std::erase_if(x.gels, [](const Gel& gl) { return gl.left != -1.0 && gl.left <= 0; });
    for (auto& gl : x.gels)
      if (gl.kind == "bounce" && !dead && g.player.on_floor && flat(gl.at, me) < gl.r) g.player.velocity.y = fl(s.value("gel", json::object()), "bounce", 9), g.happened("gel_bounce", "");
  }

  if (s.contains("boomerang")) { // thrown out, comes back
    const json& B = s["boomerang"];
    x.boom_cool -= dt;
    bool go = x.pressed(g, "boomerang");
    glm::vec3 dir = A ? A->facing() : glm::vec3(0, 0, -1);
    if (g.ai && A && !x.boom && x.boom_cool <= 0)
      for (auto& c : A->mobs.live)
        if (alive(c) && A->mobs.hostile(*c) && flat(c->p, me) < fl(B, "range", 10) * 0.8f) { go = true, dir = toward(me, c->p); break; }
    if (go && !x.boom && x.boom_cool <= 0 && A && !dead) x.boom = x.out = true, x.bp = me + glm::vec3(0, 1, 0), x.bd = glm::normalize(glm::vec3(dir.x, 0, dir.z)), x.bdist = 0, x.hit.clear();
    if (x.boom) {
      float sp = fl(B, "speed", 14) * dt, range = fl(B, "range", 10);
      if (x.out) { x.bp += x.bd * sp, x.bdist += sp; if (x.bdist >= range) x.out = false, x.hit.clear(); }
      else {
        glm::vec3 to = me + glm::vec3(0, 1, 0) - x.bp;
        if (glm::length(to) < 0.9f) x.boom = false, x.boom_cool = fl(B, "cooldown", 1.2f), g.happened("boomerang_caught", "");
        else x.bp += glm::normalize(to) * sp * 1.2f;
      }
      if (A)
        for (auto& c : A->mobs.live)
          if (alive(c) && !x.hit.count(c.get()) && glm::distance(c->p + glm::vec3(0, 0.8f, 0), x.bp) < 1.2f) {
            x.hit.insert(c.get());
            A->mobs.hurt(c, fl(B, "damage", 3), x.bp);
            g.happened("boomerang_hit", c->name);
          }
    }
  }

  if (s.contains("infighting") && A) { // different factions fight each other
    const json& F = s["infighting"];
    const json fac = F.value("factions", json::object());
    float range = fl(F, "range", 6);
    bool bite = (x.fight_t += dt) >= fl(F, "every", 1);
    if (bite) x.fight_t = 0;
    for (auto& a : A->mobs.live) {
      if (!alive(a) || !fac.contains(a->name)) continue;
      MobP foe;
      for (auto& b : A->mobs.live)
        if (alive(b) && b != a && fac.contains(b->name) && fac[b->name] != fac[a->name] && flat(a->p, b->p) < range && (!foe || flat(a->p, b->p) < flat(a->p, foe->p))) foe = b;
      if (!foe) continue;
      a->target = foe, a->goal = foe->p, a->dir = toward(a->p, foe->p) * 1.3f, a->face = toward(a->p, foe->p);
      if (bite && flat(a->p, foe->p) < 2.2f) A->mobs.hurt(foe, fl(F, "damage", 2), a->p), g.happened("infighting", a->name + "/" + foe->name);
    }
  }

  if (s.contains("emotes")) { // a gesture on a key, standing still
    const json& E = s["emotes"];
    bool go = x.pressed(g, "emote") || (g.ai && x.emote_t <= 0 && x.t >= (x.bot_next < 0 ? fl(E, "bot_after", 6) : x.bot_next));
    if (go && x.emote_t <= 0 && !E.empty()) {
      auto it = E.begin();
      std::advance(it, x.emote_i++ % E.size());
      x.bot_next = x.t + fl(E, "bot_every", 12), x.emote_t = fl(*it, "secs", 1.2f), x.emote_clip = it->value("clip", it.key());
      g.set_flag("emoting"), g.happened("emote", it.key()), say(g, "*" + it.key() + "*");
    }
    if (x.emote_t > 0) { freeze = true; if ((x.emote_t -= dt) <= 0) x.emote_clip.clear(), g.set_flag("emoting", false); }
  }

  if (s.contains("tutorial")) { // one hint at a time, ticked off when done
    const json& T = s["tutorial"];
    x.walked += flat(me, x.last), x.last = me;
    if (x.step < T.size()) {
      const json& h = T[x.step];
      if ((x.done_t -= dt) <= 0 && fmodf((float)x.hint_t, 0.9f) < dt) say(g, h.value("say", "") + " [" + std::to_string(x.step + 1) + "/" + std::to_string(T.size()) + "]");
      bool done = (h.contains("moved") && x.walked >= fl(h, "moved", 4)) || (h.contains("event") && x.heard.count(h["event"].get<std::string>())) ||
                  (h.contains("flag") && g.flag(h["flag"].get<std::string>())) || (h.contains("secs") && x.hint_t >= fl(h, "secs", 5)) ||
                  (g.ai && x.hint_t >= fl(h, "bot_after", 15));
      if (done) {
        g.happened("tutorial_done", std::to_string(x.step)), say(g, "DONE: " + h.value("say", ""));
        x.step++, x.hint_t = 0, x.walked = 0, x.done_t = 0.6;
        if (x.step >= T.size()) g.set_flag("tutorial_complete"), g.happened("tutorial_complete", "");
      }
    }
  }

  if (freeze) return glm::vec3(0);
  (void)hold;
  return want;
}
