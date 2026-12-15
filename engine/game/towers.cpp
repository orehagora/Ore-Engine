// tower_defence (towers.h): lanes, towers on spots, targeting, upgrades, leaks and lives.
#include "towers.h"
#include "combat.h"
#include "cursor.h"
#include "game.h"
#include "gdmath.h"
#include "hud.h"
#include "sandbox.h"
#include "ui_kit.h"
#include "waves.h"
#include "world.h"
#include <algorithm>
using nlohmann::json;
using namespace gd;

std::function<double(Game&, double)> Towers::wallet;

static float num(const json& j, const char* k, float fb) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<float>() : fb; }
static float flat(glm::vec3 a, glm::vec3 b) { return glm::length(glm::vec2(a.x - b.x, a.z - b.z)); }
static float ground(Game& g, glm::vec3 p) { // the floor under a point: a fixed level's boxes, the endless world's hills
  float probe = g.has_gen ? g.gen.surface(p.x, p.z) : p.y, y = g.arena->floor_at(glm::vec3(p.x, probe + 1, p.z));
  return y > -1e8f ? y : probe;
}
static void tell(Game& g, const std::string& e, const std::string& w) { if (g.happened) g.happened(e, w); }

std::shared_ptr<Towers> Towers::make(const json& rec) {
  if (!rec.contains("towers") || !rec["towers"].is_object() || !rec.contains("combat")) return nullptr;
  auto t = std::make_shared<Towers>();
  t->spec = rec["towers"];
  json lanes = t->spec.value("lanes", json::array({json::array({{-12, 0, -8}, {-12, 0, 4}, {0, 0, 4}, {0, 0, -4}, {12, 0, -4}, {12, 0, 8}})}));
  for (auto& l : lanes) {
    std::vector<glm::vec3> pts;
    for (auto& p : l) pts.push_back(v3(p));
    if (pts.size() >= 2) t->lanes.push_back(pts);
  }
  for (auto& p : t->spec.value("spots", json::array({{-9, 0, 0}, {-3, 0, 7}, {3, 0, 0}, {6, 0, -7}, {9, 0, 1}, {-6, 0, -3}})))
    t->spots.push_back(v3(p));
  if (!t->spec.contains("kinds"))
    t->spec["kinds"] = {{"arrow", {{"cost", 50}, {"range", 6}, {"damage", 2}, {"every", 0.8}, {"aim", "first"}, {"colour", {0.4, 0.8, 1}},
                                   {"up", {{{"cost", 40}, {"damage", 3}}, {{"cost", 70}, {"damage", 5}, {"range", 7}}}}}},
                        {"cannon", {{"cost", 80}, {"range", 5}, {"damage", 5}, {"every", 2}, {"aim", "strong"}, {"splash", 1.5}, {"colour", {1, 0.6, 0.2}}}}};
  if (t->lanes.empty() || t->spec["kinds"].empty()) return nullptr;
  t->start();
  return t;
}

void Towers::start() {
  built.clear(), walkers.clear();
  lives = (int)num(spec, "lives", 20), money = num(spec, "money", 100), next_lane = leaks = sel = pushes = 0, bot_t = creep_t = 0, lost = false, doing = "";
}

double Towers::balance(const Game& g) const {
  return wallet ? wallet(const_cast<Game&>(g), 0) : money;
}

double Towers::gold(Game& g, double add) {
  if (wallet) return wallet(g, add);
  return money += add;
}

std::vector<std::string> Towers::kinds() const {
  std::vector<std::string> out;
  for (auto& [k, v] : spec["kinds"].items()) out.push_back(k);
  return out;
}

json Towers::stats(const Tower& t) const {
  json s = spec["kinds"][t.kind];
  json up = s.value("up", json::array());
  for (int i = 0; i < t.level && i < (int)up.size(); i++)
    for (auto& [k, v] : up[i].items()) if (k != "cost") s[k] = v;
  return s;
}

int Towers::at(int spot) const {
  for (int i = 0; i < (int)built.size(); i++) if (built[i].spot == spot) return i;
  return -1;
}

float Towers::cover(int spot, float range) const { // lane sampled every half metre
  float n = 0;
  for (auto& l : lanes)
    for (size_t i = 1; i < l.size(); i++) {
      float len = flat(l[i - 1], l[i]);
      for (float s = 0; s < len; s += 0.5f)
        if (flat(glm::mix(l[i - 1], l[i], s / len), spots[spot]) <= range) n += 0.5f;
    }
  return n;
}

bool Towers::build(Game& g, int spot, const std::string& kind) {
  if (spot < 0 || spot >= (int)spots.size() || at(spot) >= 0 || !spec["kinds"].contains(kind)) return false;
  double cost = num(spec["kinds"][kind], "cost", 50);
  if (gold(g) < cost) return false;
  gold(g, -cost);
  built.push_back({spot, kind, 0, 0});
  if (g.arena) g.arena->stats["towers"] = (int)built.size();
  tell(g, "tower_built", kind);
  g.sfx("ui_select");
  return true;
}

bool Towers::upgrade(Game& g, int i) {
  if (i < 0 || i >= (int)built.size()) return false;
  json up = spec["kinds"][built[i].kind].value("up", json::array());
  if (built[i].level >= (int)up.size()) return false;
  double cost = num(up[built[i].level], "cost", 50);
  if (gold(g) < cost) return false;
  gold(g, -cost);
  built[i].level++;
  tell(g, "tower_up", built[i].kind);
  g.sfx("ui_select");
  return true;
}

// A hostile creature walks its lane: put at the start as it appears, then leg by leg; at the end it leaks.
bool Towers::think(Mobs& m, std::shared_ptr<Mob>& c, double dt) {
  Game& g = m._g();
  if (!g.towers || !g.arena || c->seat >= 0) return false;
  Towers& T = *g.towers;
  auto it = T.walkers.find(c.get());
  if (it == T.walkers.end()) {
    if (!m.hostile(*c)) return false;
    Walker w{T.next_lane++ % (int)T.lanes.size(), 1};
    glm::vec3 s = T.lanes[w.lane][0];
    c->p = glm::vec3(s.x, ground(g, s), s.z), c->v = glm::vec3(0);
    it = T.walkers.emplace(c.get(), w).first;
  }
  Walker& w = it->second;
  const auto& lane = T.lanes[w.lane];
  int n = (int)lane.size();
  auto pt = [&](int i) { return lane[w.ours ? n - 1 - i : i]; }; // ours walk the lane from its goal back
  if (w.leg < n && flat(c->p, pt(w.leg)) < 0.5f) w.leg++;
  c->cool -= dt, c->t -= dt, c->mode = "wander";
  if (T.spec.contains("creeps")) { // MOBA lanes: the nearest creep of the other side in reach is fought, standing
    const json& cs = T.spec["creeps"];
    MobP foe;
    float best = num(cs, "reach", 1.6f);
    for (auto& o : m.live)
      if (auto ow = T.walkers.find(o.get()); o != c && o->mode != "dead" && ow != T.walkers.end() && ow->second.ours != w.ours)
        if (float d = flat(o->p, c->p); d < best) best = d, foe = o;
    if (foe) {
      c->dir = c->v = glm::vec3(0), c->face = normalized(glm::vec3(foe->p.x - c->p.x, 0, foe->p.z - c->p.z)), c->goal = c->p;
      if (c->cool <= 0) c->cool = num(cs, "hit_every", 1), m.hurt(foe, num(cs, "damage", 2), c->p, false);
      return true;
    }
  }
  if (w.leg >= n) {
    c->mode = "dead", c->t = 0, c->dir = c->v = glm::vec3(0);
    if (w.ours) { // through to their end: a push, gone
      T.pushes++;
      T.walkers.erase(it);
      tell(g, "lane_push", std::to_string(T.pushes));
      return true;
    }
    // the goal: a leak, gone without a kill
    int lose = (int)num(c->k(), "leak", num(T.spec, "leak", 1));
    T.lives = std::max(0, T.lives - lose), T.leaks++;
    T.walkers.erase(it);
    tell(g, "leak", std::to_string(T.lives));
    g.sfx("hurt");
    return true;
  }
  glm::vec3 d(pt(w.leg).x - c->p.x, 0, pt(w.leg).z - c->p.z);
  c->goal = pt(w.leg), c->dir = c->face = normalized(d);
  return true;
}

void Towers::tick(Game& g, float dt) {
  if (lost || !g.arena) return;
  Mobs& m = g.arena->mobs;
  for (auto it = walkers.begin(); it != walkers.end();) { // the fallen and the gone are forgotten
    bool alive = false;
    for (auto& c : m.live)
      if (c.get() == it->first && (c->mode != "dead" || (c->pending.contains("split_due") && c->pending["split_due"] == true))) alive = true;
    it = alive ? std::next(it) : walkers.erase(it);
  }
  if (spec.contains("creeps") && (creep_t -= dt) <= 0) { // MOBA lanes: our creeps start at each lane's goal
    const json& cs = spec["creeps"];
    creep_t = num(cs, "every", 12);
    for (int l = 0; l < (int)lanes.size(); l++)
      for (int i = 0; i < (int)num(cs, "count", 2); i++) {
        glm::vec3 s = lanes[l].back() + glm::vec3(0.8f * i, 0, 0.8f * i);
        if (MobP c = m.spawn(cs.value("kind", "wolf"), glm::vec3(s.x, ground(g, s), s.z))) c->tame = true, walkers[c.get()] = {l, 1, true};
      }
  }
  // the towers fire
  for (auto& t : built) {
    t.cool -= dt;
    if (t.cool > 0) continue;
    json s = stats(t);
    glm::vec3 p = spots[t.spot];
    float range = num(s, "range", 6), best = -1e30f;
    std::string aim = s.value("aim", "first");
    MobP foe;
    for (auto& c : m.live) {
      auto w = walkers.find(c.get());
      if (c->mode == "dead" || w == walkers.end() || w->second.ours || flat(c->p, p) > range) continue;
      float along = w->second.leg * 1000.0f - flat(c->p, lanes[w->second.lane][std::min(w->second.leg, (int)lanes[w->second.lane].size() - 1)]);
      float score = aim == "last" ? -along : aim == "strong" ? (float)c->hp : aim == "near" ? -flat(c->p, p) : along;
      if (score > best) best = score, foe = c;
    }
    if (!foe) continue;
    t.cool = num(s, "every", 0.8f);
    float dmg = num(s, "damage", 2), splash = num(s, "splash", 0);
    std::vector<MobP> hit{foe};
    if (splash > 0)
      for (auto& c : m.live) if (c != foe && c->mode != "dead" && walkers.count(c.get()) && !walkers[c.get()].ours && flat(c->p, foe->p) <= splash) hit.push_back(c);
    for (auto& c : hit) {
      m.hurt(c, dmg, p, false);
      if (c->mode == "dead") gold(g, num(spec, "bounty", 5));
    }
  }
  // the player: G picks the kind, a right-click builds or upgrades (the auto-player's own clicks are not the player's)
  bool key = g.held("tower_kind");
  if (key && !key_was) sel = (sel + 1) % (int)kinds().size();
  key_was = key;
  if (g.cursor)
    for (auto& o : Cursor::orders(g)) {
      if (g.ai) continue;
      int best = -1;
      float near = num(spec, "reach", 1.5f);
      for (int i = 0; i < (int)spots.size(); i++) if (float d = flat(spots[i], o.point); d < near) near = d, best = i;
      if (best >= 0 && !upgrade(g, at(best))) build(g, best, kinds()[sel]);
    }
  if (g.ai && (bot_t += dt) >= 0.5f) { // the auto-player: the free spot covering most lane, the best kind it can pay
    bot_t = 0;
    double have = gold(g);
    int spot = -1;
    std::string kind;
    float most = 0;
    for (auto& k : kinds()) {
      const json& s = spec["kinds"][k];
      if (num(s, "cost", 50) > have) continue;
      for (int i = 0; i < (int)spots.size(); i++) {
        if (at(i) >= 0) continue;
        float v = cover(i, num(s, "range", 6)) * num(s, "damage", 2) / num(s, "every", 0.8f);
        if (v > most) most = v, spot = i, kind = k;
      }
    }
    if (spot >= 0) {
      build(g, spot, kind);
      doing = "build a " + kind + " tower on spot " + std::to_string(spot + 1) + " (" + std::to_string((int)cover(spot, num(spec["kinds"][kind], "range", 6))) + " m of lane in range)";
    } else {
      int best = -1;
      float cov = 0;
      for (int i = 0; i < (int)built.size(); i++) {
        json up = spec["kinds"][built[i].kind].value("up", json::array());
        if (built[i].level < (int)up.size() && num(up[built[i].level], "cost", 50) <= have)
          if (float v = cover(built[i].spot, num(stats(built[i]), "range", 6)); v > cov) cov = v, best = i;
      }
      if (best >= 0) upgrade(g, best), doing = "upgrade the " + built[best].kind + " tower on spot " + std::to_string(built[best].spot + 1) + " to level " + std::to_string(built[best].level + 1);
      else doing = "save gold (" + std::to_string((int)have) + ") for the next tower while the towers hold the lane";
    }
  }
  if (lives <= 0) {
    lost = true;
    tell(g, "td_lost", "");
    Ui::act(g, "lose");
  }
}

std::string Towers::goal() const {
  if (spec.contains("creeps")) return "push the lanes: our creeps through to their end (" + std::to_string(pushes) + " pushed), lose no more than " + std::to_string(lives - 1) + " more lives";
  return "hold the lanes: lose no more than " + std::to_string(lives - 1) + " more lives (" + std::to_string(leaks) + " leaked)";
}

std::string Towers::plan(const std::string& how) const {
  std::string s = std::to_string(built.size()) + " towers, " + std::to_string(lives) + " lives";
  return doing.empty() ? (how.empty() ? s : s + ": " + how) : s + ": " + doing;
}

void Towers::draw(const Game& g, uint8_t* px, int w, int h) const {
  glm::vec4 white(1), grey(0.6f, 0.6f, 0.6f, 1), red(1, 0.35f, 0.3f, 1);
  if (g.cursor) {
    auto mark = [&](glm::vec3 p, float r, glm::vec4 c) {
      bool front;
      glm::vec2 s = Cursor::screen(g, p, &front);
      if (front) hud_put_fill(px, w, h, floorf(s.x - r), floorf(s.y - r), 2 * r, 2 * r, c);
    };
    for (auto& l : lanes) // the lane: a dot every 2 m
      for (size_t i = 1; i < l.size(); i++)
        for (float s = 0, len = flat(l[i - 1], l[i]); s < len; s += 2) mark(glm::mix(l[i - 1], l[i], s / len), 1, glm::vec4(0.9f, 0.8f, 0.5f, 0.6f));
    for (int i = 0; i < (int)spots.size(); i++) {
      int t = at(i);
      if (t < 0) { mark(spots[i], 3, grey); continue; }
      json c = spec["kinds"][built[t].kind].value("colour", json{1, 1, 1});
      mark(spots[i], 4, glm::vec4(c[0].get<float>(), c[1].get<float>(), c[2].get<float>(), 1));
      bool front;
      glm::vec2 s = Cursor::screen(g, spots[i], &front);
      if (front) hud_put_text(px, w, h, 8, s.x - 2, s.y - 14, white, std::to_string(built[t].level + 1), 1);
    }
  }
  std::vector<std::string> k = kinds();
  std::string line = "LIVES " + std::to_string(lives) + "  ";
  if (Ui::native_currency(g, "tower")) line += "GOLD " + std::to_string((int)balance(g)) + "  ";
  line += to_upper(k[sel]) + " " + std::to_string((int)num(spec["kinds"][k[sel]], "cost", 50));
  hud_put_text(px, w, h, 8, 4, h - 12, lives <= 3 ? red : white, line, 2);
}

json Towers::save(const Game& g) const {
  json t = json::array(), wk = json::array();
  for (auto& b : built) t.push_back({b.spot, b.kind, b.level, b.cool});
  for (int i = 0; g.arena && i < (int)g.arena->mobs.live.size(); i++)
    if (auto it = walkers.find(g.arena->mobs.live[i].get()); it != walkers.end()) wk.push_back({i, it->second.lane, it->second.leg, it->second.ours});
  json j = {{"built", t}, {"walk", wk}, {"n", {lives, next_lane, leaks, sel}}, {"money", money}, {"lost", lost}};
  if (spec.contains("creeps")) j["creeps"] = {creep_t, pushes};
  return j;
}

void Towers::load(Game& g, const json& j) {
  built.clear(), walkers.clear();
  for (auto& b : j["built"]) built.push_back({b[0], b[1], b[2], b[3]});
  for (auto& w : j["walk"])
    if (g.arena && w[0].get<int>() < (int)g.arena->mobs.live.size()) walkers[g.arena->mobs.live[w[0].get<int>()].get()] = {w[1], w[2], w.size() > 3 && w[3].get<bool>()};
  lives = j["n"][0], next_lane = j["n"][1], leaks = j["n"][2], sel = j["n"][3], money = j["money"], lost = j["lost"];
  if (j.contains("creeps")) creep_t = j["creeps"][0], pushes = j["creeps"][1];
}
