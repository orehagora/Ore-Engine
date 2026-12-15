// extras_j.h: seven small mechanics on their own record keys. timescale() runs at the top of Game::physics, steer() in the
// play step before the body moves, draw() with the level.
#include "extras_j.h"
#include "combat.h"
#include "gdmath.h"
#include "gl.h"
#include "pack.h"
#include "platformer.h"
using nlohmann::json;
using namespace gd;

static const char* KEYS[] = {"real_time_pause", "bullet_time", "treasure_maps", "wall_run", "breakable_blocks", "city_zoning", "document_checking"};
static float num(const json& j, const char* k, float fb) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<float>() : fb; }
static glm::vec3 at3(const json& a) { return {a[0].get<float>(), a.size() > 2 ? a[1].get<float>() : 0.0f, a[a.size() - 1].get<float>()}; }
static float flat(glm::vec3 a, glm::vec3 b) { return glm::length(glm::vec2(a.x - b.x, a.z - b.z)); }
static glm::vec3 toward(glm::vec3 from, glm::vec3 to) { return normalized(glm::vec3(to.x - from.x, 0, to.z - from.z)); }

std::shared_ptr<Xj> Xj::make(const json& rec) {
  json c = json::object();
  for (const char* k : KEYS)
    if (rec.contains(k) && rec[k].is_object()) c[k] = rec[k];
  if (c.empty()) return nullptr;
  auto x = std::make_shared<Xj>();
  x->cfg = c;
  return x;
}

void Xj::setup(Game&) {
  if (has("breakable_blocks"))
    for (auto& b : cfg["breakable_blocks"].value("blocks", json::array())) blocks.push_back({at3(b["at"]), b.value("gives", json::object()), (int)num(b, "hits", 1)});
  if (has("city_zoning"))
    for (auto& p : cfg["city_zoning"].value("plots", json::array())) plots.push_back({at3(p["at"])});
}

bool Xj::edge(Game& g, const char* action) {
  bool now = !g.ai && g.held(action), was = held_.count(action) > 0;
  now ? (void)held_.insert(action) : (void)held_.erase(action);
  return now && !was;
}

static bool foe_near(Game& g, float within) {
  if (g.arena)
    for (auto& c : g.arena->mobs.live)
      if (c->mode != "dead" && g.arena->mobs.hostile(*c) && flat(c->p, g.player.position) < within) return true;
  return false;
}

// real time with pause, bullet time: one multiplier on the step's time (everything the world does scales; the keys do not)
float Xj::timescale(Game& g, float dt) {
  if (g.state != "play") return 1;
  float s = 1;
  if (has("real_time_pause")) {
    auto& c = cfg["real_time_pause"];
    bool press = edge(g, "tpause"), low = g.arena && g.arena->life.hp < num(c, "bot_hp", 0.35f) * g.arena->life.max_hp && !g.arena->life.dead;
    pause_cd -= dt;
    if (paused && ((g.ai && (pause_left -= dt) <= 0) || press)) paused = false, g.happened("rt_pause", "off");
    else if (!paused && (press || (g.ai && low && pause_cd <= 0))) paused = true, pause_left = num(c, "bot_s", 1.5f), pause_cd = num(c, "every", 20), pauses++, g.happened("rt_pause", "on");
    if (paused) s = 0;
  }
  if (has("bullet_time")) {
    auto& c = cfg["bullet_time"];
    bool want = (g.ai ? foe_near(g, num(c, "bot_range", 9)) : g.held("slowmo")) && slow_e > (slowing ? 0.0f : 0.2f);
    slow_e = std::clamp(slow_e + (want ? -1.0f / num(c, "secs", 4) : num(c, "refill", 0.25f)) * dt, 0.0f, 1.0f);
    if (want != slowing) slowing = want, slows += want, g.happened("bullet_time", want ? "on" : "off");
    if (slowing) s = std::min(s, num(c, "scale", 0.3f));
  }
  return dt * s;
}

glm::vec3 Xj::steer(Game& g, glm::vec3 want, float dt) {
  t += dt, doing.clear();
  const glm::vec3 me = g.player.position;
  const bool bot = g.ai;
  const bool hunted = bot && foe_near(g, 8);

  if (has("treasure_maps")) { // a map in the bag (or a map from the start): walk to the mark, dig
    auto& c = cfg["treasure_maps"];
    json best;
    float bd = 1e9f;
    for (auto& m : c.value("maps", json::array())) {
      std::string id = m.value("id", ""), item = m.value("item", "");
      if (dug.count(id) || (!item.empty() && !(g.pack && g.pack->count(item) > 0))) continue;
      float d = flat(at3(m["at"]), me);
      if (d < bd) bd = d, best = m;
    }
    if (!best.is_null()) {
      glm::vec3 spot = at3(best["at"]);
      std::string id = best.value("id", "");
      if (bd < num(best, "radius", 1.8f) && (bot || edge(g, "dig"))) {
        dug.insert(id), digs++, g.set_flag("dug_" + id), g.hud = "DUG UP " + id, g.hud_t = 2;
        json loot = best.value("loot", json::object()); // a named copy: items() of a temporary dangles
        if (g.pack)
          for (auto& [item, n] : loot.items()) g.pack->add(item, n.get<int>());
        g.happened("dig", id);
      } else {
        if (!bot && (g.hud.empty() || g.hud.rfind("MAP", 0) == 0)) g.hud = "MAP " + id + ": " + std::to_string((int)bd) + " M " + (spot.z < me.z ? "NORTH" : "SOUTH"), g.hud_t = 0.3f;
        if (bot && !hunted) want = toward(me, spot), doing = "follow the treasure map to '" + id + "', " + std::to_string((int)bd) + " m, and dig";
      }
    }
  }

  if (has("wall_run") && g.plat) { // in the air against a wall, jump held, moving: gravity is held off for a while
    auto& c = cfg["wall_run"];
    if (g.player.on_floor) wr_t = 0, running = false;
    else {
      bool go = g.plat->wall_t > 0 && glm::length(glm::vec2(g.player.velocity.x, g.player.velocity.z)) >= num(c, "min_speed", 3) && wr_t < num(c, "secs", 1.2f) && (bot || g.held("jump"));
      if (go) {
        g.player.velocity.y = std::max(g.player.velocity.y, num(c, "lift", 0.5f)), wr_t += dt;
        if (!running) wallruns++, g.happened("wall_run", "");
        if (bot) doing = "run along the wall";
      }
      running = go;
    }
  }

  if (has("breakable_blocks")) { // a head that comes up under a block breaks it (the block gives its prize)
    auto& c = cfg["breakable_blocks"];
    const float head = me.y + num(c, "head", 1.7f);
    Blk* near_b = nullptr;
    for (auto& b : blocks) {
      if (b.gone) continue;
      b.cd -= dt;
      float bottom = b.at.y - 0.5f;
      if (flat(b.at, me) < 0.85f && g.player.velocity.y > 0 && b.cd <= 0 && head >= bottom - 0.1f && head < bottom + 0.9f) {
        g.player.velocity.y = -num(c, "bump", 2.5f), b.cd = 0.3f;
        if (--b.hits <= 0) {
          b.gone = true, broken++;
          if (g.pack)
            for (auto& [item, n] : b.gives.items()) g.pack->add(item, n.get<int>());
          g.hud = "BLOCK", g.hud_t = 1;
          g.happened("block_broken", std::to_string(broken));
        }
      } else if (!near_b || flat(b.at, me) < flat(near_b->at, me)) near_b = &b;
    }
    if (bot && near_b && !hunted) {
      want = toward(me, near_b->at), doing = "walk under a block and jump to break it from below";
      if (flat(near_b->at, me) < 0.5f && g.player.on_floor) g.player.velocity.y = num(c, "bot_jump", 9);
    }
  }

  if (has("city_zoning")) { // zone an empty plot; it grows level by level and pays into the wallet
    auto& c = cfg["city_zoning"];
    json kinds = c.contains("kinds") ? c["kinds"] : json{{"res", {{"cost", 20}, {"income", 0.5}}}, {"com", {{"cost", 40}, {"income", 1.2}}}, {"ind", {{"cost", 60}, {"income", 2}}}};
    float grow = num(c, "grow", 8);
    int top = (int)num(c, "levels", 3);
    Plot* free_p = nullptr;
    for (auto& p : plots) {
      if (p.kind.empty()) { if (!free_p || flat(p.at, me) < flat(free_p->at, me)) free_p = &p; continue; }
      p.age += dt;
      if (p.level < top && p.age >= grow * (p.level + 1) / top) p.level++, g.happened("zone_grown", p.kind);
      acc += num(kinds[p.kind], "income", 1) * p.level * dt;
    }
    if (acc >= 1 && g.pack) { int n = (int)acc; g.pack->add("money", n), acc -= n, earned += n; }
    if (free_p) {
      auto pick = [&](bool best) { // the kind to zone: the next in turn, or the dearest the wallet pays
        std::string k;
        int have = g.pack ? g.pack->count("money") : 1 << 30, i = 0, want_i = kind_i % (int)kinds.size();
        for (auto& [id, d] : kinds.items()) {
          int cost = (int)num(d, "cost", 20);
          if (cost <= have && (best ? (k.empty() || cost > num(kinds[k], "cost", 20)) : i == want_i)) k = id;
          i++;
        }
        return k;
      };
      std::string k = pick(bot);
      if (bot && !k.empty() && !hunted) want = toward(me, free_p->at), doing = "zone the plot " + std::to_string((int)flat(free_p->at, me)) + " m away as '" + k + "'";
      if (!k.empty() && flat(free_p->at, me) < num(c, "reach", 2.5f) && (bot || edge(g, "zone"))) {
        g.pack ? (void)g.pack->take("money", (int)num(kinds[k], "cost", 20)) : (void)0;
        free_p->kind = k, free_p->age = 0, free_p->level = 0, zoned++, kind_i++;
        g.hud = "ZONED " + k, g.hud_t = 1, g.happened("zone", k);
      }
    }
  }

  if (has("document_checking")) { // a visitor with papers: allow or deny by the rules; right pays, wrong is a citation
    auto& c = cfg["document_checking"];
    auto vs = c.value("visitors", json::array());
    auto rules = c.value("rules", json::object());
    if (doc_i < (int)vs.size() && cites < (int)num(c, "max_cites", 3)) {
      auto& v = vs[doc_i];
      std::string name = v.value("name", "");
      bool ok = true;
      std::string line = name + ":";
      for (auto& k : rules.value("required", json::array())) {
        std::string kind = k.get<std::string>();
        auto pp = v.value("papers", json::object());
        bool has_p = pp.contains(kind);
        line += " " + kind + (has_p ? "(" + pp[kind].value("name", "") + " " + std::to_string((int)num(pp[kind], "expiry", 0)) + ")" : "(none)");
        if (!has_p || pp[kind].value("name", "") != name || num(pp[kind], "expiry", 0) < num(rules, "today", 0)) ok = false;
      }
      g.hud = "VISITOR " + line + "  KP+ ALLOW  KP- DENY", g.hud_t = 0.3f, doc_t += dt;
      int ans = edge(g, "approve") ? 1 : edge(g, "deny") ? 0 : -1;
      if (bot) doing = "check " + name + "'s papers against the rules and decide", ans = doc_t >= num(c, "bot_s", 1.5f) ? (int)ok : -1;
      if (ans >= 0) {
        doc_t = 0, doc_i++;
        if ((ans == 1) == ok) {
          right++;
          if (g.pack) g.pack->add("money", (int)num(c, "pay", 5));
          g.happened("doc_ok", name);
        } else {
          cites++;
          g.happened("doc_cite", name);
        }
        if (cites >= (int)num(c, "max_cites", 3)) g.set_flag("docs_lost");
        else if (doc_i >= (int)vs.size()) g.set_flag("docs_done");
      }
    }
  }
  return want;
}

void Xj::draw(const Game& g) const {
  if (!g.arena) return;
  auto cube = [&](glm::vec3 at, glm::vec3 size, const char* col) {
    Material m;
    m.tex = g.arena->white, m.tint = hex_colour(col), m.unsnapped = true;
    ps1_draw(godot_mesh(false, 0), m, glm::scale(glm::translate(glm::mat4(1), at), size));
  };
  for (auto& b : blocks)
    if (!b.gone) cube(b.at, glm::vec3(1), "#a0602a");
  for (auto& p : plots) {
    const char* col = p.kind.empty() ? "#5a5a5a" : p.kind == "res" ? "#3a9a3a" : p.kind == "com" ? "#3a6ad0" : "#d0a030";
    cube(p.at + glm::vec3(0, 0.1f + 0.7f * p.level, 0), glm::vec3(1.6f, 0.2f + 1.4f * p.level, 1.6f), col);
  }
}
