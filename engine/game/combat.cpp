// walking_sim_combat_core (combat.h): the block sandbox's creatures and health on the walking sim's smooth ground and
// fixed levels. Only the ground and the walking sim's own gaps are here; the rules are creatures.cpp and survival.cpp.
#include "combat.h"
#include "traverse.h"
#include "boss.h"
#include "loot.h"
#include "achievements.h"
#include "game.h"
#include "gdmath.h"
#include "grid_level.h"
#include "library.h"
#include "log.h"
#include "melee.h"
#include "platformer.h"
#include "pack.h"
#include "physics.h"
#include "ui_kit.h"
#include "ps1.h"
#include "progress.h"
#include "run.h"
#include "waves.h"
#include "towers.h"
#include "bots.h"
#include <SDL3/SDL_scancode.h>
#include <climits>
#include <stb_image_write.h>
#include "gl.h"
using nlohmann::json;
using namespace gd;

static const glm::vec3 UP{0, 1, 0};
constexpr float STEP = 0.35f; // a box no higher than this over the feet is ridden onto (floor), higher is a wall
static float num(const json& j, const char* k, float fb) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<float>() : fb; }
static float kf(const Mob& c, const char* k) { return c.k()[k].get<float>(); } // "h", "r": set for every kind (Mobs::_size)
static std::string called(const Mob& c) { return json_get(c.k(), "called", c.name).get<std::string>(); }

void Arena::prepare(const json& rec) {
  spec = rec["combat"];
  fxbook.load(rec); // status effects (a file read): off the render thread too
  if (rec.contains("melee")) melee = std::make_shared<Melee>(), melee->prepare(*this, rec); // third_person_melee_combat (melee.h)
  mobs.setup(nullptr, rec, this); // creatures.json, the record's overrides, every model read: off the render thread
  for (auto& [item, glb] : spec.value("drop_models", json::object()).items()) // pickups' models, read now and not in play
    if (const Model* m = glb.is_string() ? load_glb(glb, json::object()) : nullptr; m && !m->nodes.empty()) {
      json side = sidecar(glb);
      glm::vec3 sz = side.is_object() && side.contains("size") ? v3(side["size"]) : glm::vec3(1);
      drop_looks[item] = {m, 0.4f / std::max({sz.x, sz.y, sz.z, 0.01f})};
    }
  auto look = [](const json& p) { if (p.is_object() && p.value("model", "") != "") load_glb(p["model"], json::object()); }; // placed creatures' own looks: cached now
  for (auto& p : spec.value("place", json::array())) look(p);
  for (auto& t : rec.value("triggers", json::array()))
    if (t.is_object())
      for (auto& a : t.value("do", json::array())) look(a);
  uint8_t px[4] = {255, 255, 255, 255};
  white = texture_create(px, 1, 1);
}

void Arena::setup(Game& g) {
  game = &g;
  life.box = nullptr, life.arena = this, life.game = &g;
  life.max_hp = life.hp = (int)num(spec, "health", Survival::MAX);
  life.fx.book = &fxbook, life.fx.immune.clear(); // as Sandbox::setup
  for (auto& n : json_get(json_get(fxbook.cfg, "player", Json::object()), "immune", Json::array()))
    if (n.is_string()) life.fx.immune.push_back(n);
  Fx::resist(life.fx, json_get(fxbook.cfg, "player", Json::object())); // damage types (effects.h)
  home = spec.contains("respawn") ? v3(spec["respawn"]) : g.player.position;
  if (melee) melee->setup(*this);
  for (auto& p : spec.value("place", json::array())) { // {"kind", "at": [x, y, z]}
    std::string kind = p.is_object() ? p.value("kind", "") : "";
    if (!mobs.kinds.count(kind) || !p.contains("at")) {
      log_line("combat place %s: no such creature, or no \"at\"", p.dump().c_str());
      continue;
    }
    std::string b = json_get(mobs.kinds[kind]->k, "behaviour", "").get<std::string>();
    if (b == "dragon" || b == "villager") log_line("combat place: a %s needs the block sandbox (realm, village)", b.c_str());
    else place(p);
  }
  mobs.place_configured(g.rec);
}

MobP Arena::place(const json& p) {
  MobP c = mobs.spawn(p.value("kind", p.value("spawn", "")), v3(p["at"]));
  if(c && p.contains("studio_ai")) c->studio_ai=Json::parse(p["studio_ai"].dump());
  if (c && p.value("model", "") != "") mobs.dress(*c, Json::parse(p.dump()));
  return c;
}

json Arena::table(const std::string& kind) const {
  json d = spec.value("drops", json::object());
  return d.contains(kind) ? d[kind] : d.value("any", json::array());
}

void Arena::spill(const json& list, glm::vec3 at) {
  for (auto& d : list) {
    if (!d.is_array() || d.size() < 3 || !d[0].is_string() || (d.size() > 3 && mobs.rng.randf() >= d[3].get<float>())) continue;
    int n = mobs.rng.range(d[1].get<int>(), d[2].get<int>()), parts = std::min(n, 4);
    for (int k = 0; k < parts; k++) { // up to four pieces, each its share, thrown up and out
      float a = mobs.rng.randf() * TAU, out = mobs.rng.range(1.5f, 3.0f);
      drops.push_back({d[0].get<std::string>(), n / parts + (k < n % parts), at + UP * 0.3f, 0, glm::vec3(cosf(a) * out, 4.5f, sinf(a) * out)});
    }
  }
}

void Arena::free_all() {
  mobs.live.clear(), mobs.bolts.clear();
  if (white) texture_free(white), white = 0;
}

glm::vec3 Arena::facing() const {
  return game->fp ? glm::vec3(-sinf(game->yaw), 0, -cosf(game->yaw)) : glm::vec3(sinf(game->body_yaw), 0, cosf(game->body_yaw));
}

// ---------- the smooth world for Mobs ----------
// The level's boxes on a 4 m grid, made again once a rule step (a path search asks thousands of times a step; scanning
// every box each time cost 0.3 ms an expansion on a kit-built map). Boxes added since the grid was made are scanned
// as before; a box moved in the step is found by its old cells' neighbours only next step (its y is always read live).
struct SolidGrid {
  const World* w = nullptr;
  const Solid* data = nullptr;
  double at = -1;
  size_t n = 0;
  std::unordered_map<int64_t, std::vector<int>> cells;
  std::vector<int> mark, big; // big: boxes wider than 16 m (floors), always tested
  int stamp = 0;
};
static constexpr float GRID = 4;
static int64_t grid_key(int x, int z) { return ((int64_t)x << 32) ^ (uint32_t)z; }
template <class F> static void each_solid(const Game& g, glm::vec3 p, float pad, F f) {
  auto near = [&](const World& w) {
    for (const Solid& s : w.solids)
      if (fabsf(s.centre.x - p.x) < s.size.x + s.size.z + pad && fabsf(s.centre.z - p.z) < s.size.x + s.size.z + pad) f(s);
  };
  const auto& L = g.level.solids;
  if (!g.arena) { near(g.level); } else {
  if (!g.arena->_grid) g.arena->_grid = std::make_shared<SolidGrid>();
  SolidGrid& grid = *g.arena->_grid;
  double now = g.arena->clock;
  if (grid.w != &g.level || grid.data != L.data() || grid.at != now || grid.n > L.size()) {
    grid.w = &g.level, grid.data = L.data(), grid.at = now, grid.n = L.size(), grid.cells.clear(), grid.big.clear(), grid.mark.assign(L.size(), 0), grid.stamp = 0;
    for (int i = 0; i < (int)L.size(); i++) {
      float e = L[i].size.x + L[i].size.z;
      if (e > 16) { grid.big.push_back(i); continue; }
      for (int x = (int)floorf((L[i].centre.x - e) / GRID); x <= (int)floorf((L[i].centre.x + e) / GRID); x++)
        for (int z = (int)floorf((L[i].centre.z - e) / GRID); z <= (int)floorf((L[i].centre.z + e) / GRID); z++) grid.cells[grid_key(x, z)].push_back(i);
    }
  }
  if (++grid.stamp == INT_MAX) std::fill(grid.mark.begin(), grid.mark.end(), 0), grid.stamp = 1;
  for (int x = (int)floorf((p.x - pad) / GRID); x <= (int)floorf((p.x + pad) / GRID); x++)
    for (int z = (int)floorf((p.z - pad) / GRID); z <= (int)floorf((p.z + pad) / GRID); z++)
      if (auto it = grid.cells.find(grid_key(x, z)); it != grid.cells.end())
        for (int i : it->second) {
          if (grid.mark[i] == grid.stamp) continue;
          grid.mark[i] = grid.stamp;
          const Solid& s = L[i];
          if (fabsf(s.centre.x - p.x) < s.size.x + s.size.z + pad && fabsf(s.centre.z - p.z) < s.size.x + s.size.z + pad) f(s);
        }
  for (int i : grid.big)
    if (const Solid& s = L[i]; fabsf(s.centre.x - p.x) < s.size.x + s.size.z + pad && fabsf(s.centre.z - p.z) < s.size.x + s.size.z + pad) f(s);
  for (size_t i = grid.n; i < L.size(); i++) // added in this step
    if (const Solid& s = L[i]; fabsf(s.centre.x - p.x) < s.size.x + s.size.z + pad && fabsf(s.centre.z - p.z) < s.size.x + s.size.z + pad) f(s);
  }
  Chunk here = g.gen.chunk_of(p);
  for (int dz = -1; dz <= 1; dz++)
    for (int dx = -1; dx <= 1; dx++)
      if (auto it = g.gen.chunks.find({here.first + dx, here.second + dz}); it != g.gen.chunks.end()) near(it->second);
}
static float flat_gap(const Solid& s, glm::vec3 p) { // how far p is outside the box's footprint (0 inside)
  glm::vec3 l = rotated_y(p - s.centre, -s.yaw);
  glm::vec2 half(s.size.x * 0.5f, s.size.z * 0.5f), q(std::clamp(l.x, -half.x, half.x), std::clamp(l.z, -half.y, half.y));
  return glm::length(glm::vec2(l.x, l.z) - q);
}

float Arena::floor_at(glm::vec3 p) const {
  float f = game->has_gen ? game->gen.surface(p.x, p.z) : -1e9f;
  each_solid(*game, p, 1, [&](const Solid& s) {
    float top = s.centre.y + s.size.y * 0.5f;
    if (top <= p.y + STEP && top > f && flat_gap(s, p) == 0) f = top;
  });
  for (const auto& block : game->level.grid_colliders)
    if (block.high.y <= p.y + STEP && block.high.y > f && p.x >= block.low.x && p.x <= block.high.x &&
        p.z >= block.low.z && p.z <= block.high.z && block_prism_gap(block, {p.x, p.z}) == 0)
      f = block.high.y;
  return f;
}

bool Arena::hits(glm::vec3 p, float r, float h) const {
  if (h == 0 && game->has_gen && p.y < game->gen.surface(p.x, p.z) - 0.02f) return true; // a point (a bolt) in the ground
  bool hit = false;
  each_solid(*game, p, r + 1, [&](const Solid& s) {
    float bottom = s.centre.y - s.size.y * 0.5f, top = s.centre.y + s.size.y * 0.5f;
    hit |= top > p.y + (h > 0 ? STEP : 0) && bottom < p.y + h + (h > 0 ? 0 : 0.001f) && flat_gap(s, p) <= r;
  });
  if (hit) return true;
  for (const auto& block : game->level.grid_colliders)
    if (block.high.y > p.y + (h > 0 ? STEP : 0) && block.low.y < p.y + h + (h > 0 ? 0 : 0.001f) &&
        p.x >= block.low.x - r && p.x <= block.high.x + r && p.z >= block.low.z - r && p.z <= block.high.z + r &&
        block_prism_gap(block, {p.x, p.z}) <= r)
      return true;
  return false;
}

bool Arena::clear(glm::vec3 from, glm::vec3 to) const {
  float len = glm::distance(from, to);
  for (float t = 0.5f; t < len; t += 0.5f)
    if (hits(from + (to - from) * (t / len), 0, 0)) return false;
  return true;
}

void Arena::slide(Mob& c, double delta) {
  float r = kf(c, "r"), h = kf(c, "h");
  glm::vec3 p = c.p;
  bool was = c.floor;
  for (int a : {0, 2}) { // walls stop it; on the ground a wall makes a wanderer choose again
    glm::vec3 q = p;
    q[a] += (float)(c.v[a] * delta);
    if (q[a] == p[a]) continue;
    if (hits(q, r, h)) {
      c.v[a] = 0;
      if (was && c.mode == "wander") c.t = 0;
    } else p = q;
  }
  p.y += (float)(c.v.y * delta);
  float f = floor_at(p);
  c.floor = p.y <= f || (was && c.v.y <= 0 && p.y - f < 0.3f); // snapped down slopes and steps as the player is
  if (c.floor) p.y = f, c.v.y = std::max(c.v.y, 0.0f);
  c.p = p;
}

// ---------- every play step ----------
void Arena::tick(float delta) {
  Game& g = *game;
  clock += delta, _hit_t -= delta;
  if (g.prog && g.prog->at != _at) { // a continue point touched: waking up is there now
    const json& p = g.prog->snap["player"]["p"];
    _at = g.prog->at, home = glm::vec3(p[0].get<float>(), p[1].get<float>(), p[2].get<float>());
  }
  life.tick(delta); // the hurt flash; dead: the countdown, then Survival::_wake -> respawn
  stats["deaths"] = life.deaths;
  bool press = !g.ai && !g.typing && (g.held("hit") || swing);
  if (melee) melee->tick(*this, delta); // third_person_melee_combat replaces the bare hit
  else if (press && !life.dead && life.fx.can_act()) strike(facing());
  const json& sp = spec.value("spawn", json());
  glm::vec3 me = g.player.position;
  std::string lock = g.rec["mover"].value("lock", "");
  if (sp.is_object() && (_spawn_t -= delta) <= 0) { // one at a time on a ring round the player, on the floor there
    _spawn_t = num(sp, "every", 4);
    json kinds = sp.value("kinds", json::array()), ring = sp.value("ring", json{14, 28});
    if (!kinds.empty() && mobs.count() - mobs.count("tame") < num(sp, "cap", 4)) { // a squad's allies (squad.h) are not counted
      std::string name = kinds[mobs.rng.next() % kinds.size()];
      glm::vec3 at = me + forward_at(mobs.rng.randf() * TAU) * mobs.rng.range(ring[0].get<float>(), ring[1].get<float>());
      if (lock == "x") at.x = me.x;
      if (lock == "z") at.z = me.z;
      at.y = floor_at(glm::vec3(at.x, (g.has_gen ? g.gen.surface(at.x, at.z) : me.y) + 0.1f, at.z)); // the ground there (a fixed level: the player's floor height), never a roof
      std::string b = mobs.kinds.count(name) ? json_get(mobs.kinds[name]->k, "behaviour", "").get<std::string>() : "";
      if (at.y > -1e8f && b != "dragon" && b != "villager" && !hits(at, 0.4f, 1.5f)) mobs.spawn(name, at);
    }
  }
  mobs.update(delta);
  for (auto& c : mobs.live) { // a side or top-down view keeps them on the player's plane
    if (lock == "x") c->p.x = c->at.x = me.x;
    if (lock == "z") c->p.z = c->at.z = me.z;
  }
  float magnet = num(spec, "magnet", 0);
  for (int i = (int)drops.size() - 1; i >= 0; i--) { // walked over: counted, gone
    Drop& d = drops[i];
    d.t += delta;
    if (d.v != glm::vec3(0)) { // flying out: walls stop it, it lands on the floor
      glm::vec3 q = d.at + glm::vec3(d.v.x, 0, d.v.z) * delta;
      if (hits(q, 0.1f, 0)) d.v.x = d.v.z = 0;
      else d.at = q;
      d.v.y -= 15 * delta, d.at.y += d.v.y * delta;
      if (float f = floor_at(d.at + UP * 0.3f); d.v.y < 0 && d.at.y < f + 0.2f) d.at.y = f + 0.2f, d.v = glm::vec3(0);
      else if (d.at.y < me.y - 60) { // fell out of the level
        drops.erase(drops.begin() + i);
        continue;
      }
    } else if (float l = glm::length(glm::vec2(d.at.x - me.x, d.at.z - me.z)); l < magnet && l > 0.5f && !life.dead) // pulled in
      d.at += glm::vec3(me.x - d.at.x, 0, me.z - d.at.z) * std::min(1.0f, 8 * delta / l);
    if (life.dead || glm::length(glm::vec2(d.at.x - me.x, d.at.z - me.z)) > 1.6f || fabsf(d.at.y - me.y) > 2.0f) continue;
    bool took = g.loot && g.loot->picked(g, d.item, d.n); // a rolled item or money: into the pack (loot.h)
    if (!took && g.pack && (d.item == "money" || g.pack->items.contains(d.item))) { // money and the pack's items: into the pack
      int left = g.pack->add(d.item, d.n);
      Ui::pop(g, me + UP * 1.4f, left < d.n ? "+" + std::to_string(d.n - left) + " " + g.pack->called(d.item) : (d.item == "money" ? "WALLET FULL" : "BAG FULL"));
      if (left < d.n && d.item != "money") g.happened("got", d.item);
    }
    Json& got = stats["got"];
    got[d.item] = (got.contains(d.item) ? got[d.item].get<int>() : 0) + d.n;
    g.sfx("pickup_coin");
    drops.erase(drops.begin() + i);
  }
  if (drops.size() > 32) drops.erase(drops.begin()); // shortcut: oldest drop lost past 32; keep them all when a game needs it
}

bool Arena::strike(glm::vec3 facing) {
  if (_hit_t > 0 || life.dead || !life.fx.can_act()) return false;
  const json& h = spec.value("hit", json::object());
  _hit_t = num(h, "every", 0.45f);
  game->sfx("swing");
  glm::vec3 me = game->player.position;
  float reach = num(h, "reach", 2.2f), best = 1e9f;
  MobP foe;
  for (auto& c : mobs.live) {
    glm::vec3 to(c->p.x - me.x, 0, c->p.z - me.z);
    float d = glm::length(to) - kf(*c, "r");
    if (c->mode != "dead" && !c->tame && (c->team < 0 || c->team != mobs.my_team) && d < reach && d < best && fabsf(c->p.y - me.y) < 2.0f && glm::dot(normalized(to), normalized(facing)) > 0.5f) best = d, foe = c;
  }
  if (!foe) return game->phys && game->phys->hurt(*game, game->phys->target(*game, reach + 0.6f, false), num(h, "damage", 2)); // nothing alive in reach: a breakable (physics.h)
  mobs.hurt(foe, num(h, "damage", 2) * (float)life.fx.mul("damage") * (float)Fx::taken(mobs, *foe, h.value("type", "")), me); // damage types (effects.h)
  return true;
}

void Arena::respawn() {
  if (Run::died(*game)) return; // roguelike_run: permadeath, the run is over
  mobs.bolts.clear();
  if (game->prog) return Progress::died(*game, "knocked out"); // back at the last continue point with its parts (health below)
  game->player.position = home;
  game->player.velocity = glm::vec3(0);
}

// checkpoints_and_saves: the health is one of a continue point's parts; a death brings it back full, a loaded slot as saved
static bool health_part = Progress::part(
    "health", [](Game& g) { return g.arena ? json(g.arena->life.hp) : json(); },
    [](Game& g, const json& j, bool died) {
      if (g.arena && j.is_number()) g.arena->life.hp = died ? g.arena->life.max_hp : std::clamp(j.get<int>(), 1, g.arena->life.max_hp);
    });

// The auto-player: a hostile creature near (further while it aims at a kill achievement) is fought while its health
// is above "fight_above" of the most, else it runs; `go` (its own walk) is kept with none near.
glm::vec3 Arena::bot(glm::vec3 go) {
  if (melee) { // the duel: guard or dodge the telegraphed swing, hit in the opening
    glm::vec3 w = melee->bot(*this, go);
    return doing.empty() ? gather(go) : w;
  }
  doing = "";
  if (life.dead) return doing = "knocked out: wait to wake at the start", glm::vec3(0);
  glm::vec3 me = game->player.position;
  if (Boss::Advice b = Boss::advise(mobs, me, num(spec.value("hit", json::object()), "reach", 2.2f)); b.on) // boss_phases: read its telegraphs
    return doing = b.words, b.swing ? (void)strike(b.face) : (void)0, b.go;
  bool hunt = Ach::aim(*game) == "/killed";
  MobP t = mobs.threat(me, hunt ? 40.0f : num(spec, "sense", 12));
  if (!t && game->waves) t = game->waves->nearest(me); // a wave on: its creatures are hunted wherever they are
  if (!t) return gather(go);
  glm::vec3 to(t->p.x - me.x, 0, t->p.z - me.z);
  int d = (int)glm::length(to), hp = life.hp, most = life.max_hp;
  if (hp > most * num(spec, "fight_above", 0.5f)) {
    doing = "fight the " + called(*t) + " " + std::to_string(d) + " m away (" + std::to_string(hp) + "/" + std::to_string(most) + " health)";
    float reach = num(spec.value("hit", json::object()), "reach", 2.2f);
    if (glm::length(to) - kf(*t, "r") < reach * 0.8f) return strike(to), normalized(to) * 0.15f; // turned to it, creeping in
    if (mobs.nav.on && mobs.nav.cfg.bot) { // creature_navigation: round walls to it, or say there is no way
      glm::vec3 w = mobs.nav.follow(_route, me, t->p, {0.3f, 1.7f, NAV_WALK}, 1.0 / 60);
      if (_route.state == 3) return doing = "no way to reach the " + called(*t) + ": carry on", go;
      if (_route.state && _route.pts.size() > 1) doing += ", on a path of " + std::to_string(_route.pts.size()) + " steps round the way";
      return w;
    }
    return game->trav ? game->trav->toward(*game, t->p) : normalized(to); // traverse.h: round what is in the way
  }
  doing = "run from the " + called(*t) + " " + std::to_string(d) + " m away (" + std::to_string(hp) + "/" + std::to_string(most) + " health)";
  if (glm::vec3 h = mobs.bots ? mobs.bots->heal_spot(me) : glm::vec3(INF); h.x < INF * 0.5f) // shooter_bot_brain's health pickups (bots.h)
    return doing += ", to the health " + std::to_string((int)glm::distance(h, me)) + " m away", normalized(glm::vec3(h.x - me.x, 0, h.z - me.z));
  return -normalized(to);
}

glm::vec3 Arena::gather(glm::vec3 go) {
  if (!game->pack || life.dead) return go;
  glm::vec3 me = game->player.position;
  const Drop* near = nullptr;
  float best = 9;
  for (auto& d : drops)
    if (game->loot && (d.item == "money" || game->loot->kept.contains(d.item))) continue; // loot.h's to pick up (Loot::bot)
    else if (float l = glm::length(glm::vec2(d.at.x - me.x, d.at.z - me.z)); (d.item == "money" || game->pack->items.contains(d.item)) && l < best && fabsf(d.at.y - me.y) < 2.5f && clear(me + UP, d.at + UP * 0.5f)) best = l, near = &d;
  if (!near) return go;
  doing = "pick up the " + game->pack->called(near->item) + " " + std::to_string((int)best) + " m away (" + std::to_string(game->pack->count("money")) + " " + game->pack->called("money") + " now)";
  return normalized(glm::vec3(near->at.x - me.x, 0, near->at.z - me.z));
}

void Arena::render() const {
  mobs.render();
  if (melee) melee->render(*this); // the weapon in hand
  for (auto& d : drops) { // a small spinning gold box, bobbing (or its "drop_models" model)
    if (auto it = drop_looks.find(d.item); it != drop_looks.end()) {
      glm::mat4 at = glm::translate(glm::mat4(1), d.at + UP * (0.1f * sinf((float)d.t * 3.0f) - 0.2f));
      model_draw(*it->second.m, glm::scale(glm::rotate(at, (float)d.t * 2.0f, UP), glm::vec3(it->second.s)));
      continue;
    }
    Material m;
    m.tex = white, m.tint = game->loot ? glm::vec3(game->loot->tint(*game, d.item)) : hex_colour("#ffd040"), m.unsnapped = true; // loot: its rarity's colour
    glm::mat4 at = glm::translate(glm::mat4(1), d.at + UP * (0.1f * sinf((float)d.t * 3.0f)));
    ps1_draw(godot_mesh(false, 0), m, glm::scale(glm::rotate(at, (float)d.t * 2.0f, UP), glm::vec3(0.25f)));
  }
}

// ---------- a live rebuild keeps the moment ----------
json Arena::save() const {
  json d = json::array();
  for (auto& x : drops) d.push_back(x.v == glm::vec3(0) ? json{x.item, x.n, x.at.x, x.at.y, x.at.z, x.t} : json{x.item, x.n, x.at.x, x.at.y, x.at.z, x.t, x.v.x, x.v.y, x.v.z});
  json out = {{"mobs", json::parse(mobs.save().dump())}, {"life", {life.hp, life.dead, life._dead_t, life.deaths, life.flash}}, {"drops", d},
              {"stats", json::parse(stats.dump())}, {"t", {clock, _hit_t, _spawn_t}}, {"max_hp", life.max_hp}}; // max_hp: health upgrades bought (pack.h)
  if (!life.fx.empty()) out["fx"] = json::parse(life.fx.save().dump()); // only while one is on
  return out;
}

void Arena::load(const json& j) {
  mobs.load(Json::parse(j["mobs"].dump()));
  life.hp = j["life"][0], life.dead = j["life"][1], life._dead_t = j["life"][2], life.deaths = j["life"][3], life.flash = j["life"][4];
  drops.clear();
  for (auto& x : j["drops"]) drops.push_back({x[0].get<std::string>(), x[1].get<int>(), {x[2].get<float>(), x[3].get<float>(), x[4].get<float>()}, x[5].get<double>(), x.size() > 8 ? glm::vec3(x[6].get<float>(), x[7].get<float>(), x[8].get<float>()) : glm::vec3(0)});
  life.max_hp = j.value("max_hp", life.max_hp);
  stats = Json::parse(j["stats"].dump());
  clock = j["t"][0], _hit_t = j["t"][1], _spawn_t = j["t"][2];
  if (j.contains("fx")) life.fx.load(Json::parse(j["fx"].dump()));
}

// ---------- --sim checks ----------
void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
void sim_achievements(Game& g, json& earned, const double& t);
json record(const std::string& prompt);

// The demo record: a fixed level (a 40 m floor, a wall) with creatures placed in it; `combat` merged over the base.
static json demo(const json& mover, const json& cam, const json& combat) {
  json c = {{"health", 20}, {"hit", {{"damage", 5}, {"reach", 2.2}, {"every", 0.45}}}};
  for (auto& [k, v] : combat.items()) c[k] = v;
  return {{"title", "COMBAT CHECK"}, {"prompt", "combat check"}, {"genre", "Walking sim"}, {"mover", mover}, {"cam", cam}, {"start", {0, 0.1, 0}}, {"goal", {0, 0, 18}},
          {"items", {{{"p", {0, -0.25, 0}}, {"s", {40, 0.5, 40}}, {"c", "#556655"}}, {{"p", {6, 1, 0}}, {"s", {1, 2, 8}}, {"c", "#888888"}}}}, {"combat", c}};
}

static json put(const char* kind, json at) { return {{"kind", kind}, {"at", at}}; }

static void play(Game& g, GodotRng& rng, const json& rec, bool ai) {
  quiet(g, rng);
  g.ready();
  g.ai = ai;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, 1.0f / 60);
  if (!ai) g.menu_choose(0);
}

void combat_checks(const json& tmpl) {
  GodotRng rng(11);
  const json &mover = tmpl["mover"], &cam = tmpl["cam"];
  {
    Game g;
    play(g, rng, {{"title", "PLAIN"}, {"genre", "Walking sim"}, {"items", json::array()}, {"start", {0, 0, 0}}, {"mover", mover}, {"cam", cam}}, false);
    check(!g.arena, "combat: a walking sim without \"combat\" has no health or creatures (old records unchanged)");
    g.free_all();
  }
  {
    json rec = demo(mover, cam, json::object());
    rec["enemy_splits"] = {
        {"kinds", {{"parent_blob", {{"model", "slime"}, {"behaviour", "hostile"}, {"health", 5}, {"at", {0, 0.1, -5}}}},
                   {"medium_blob", {{"model", "slime"}, {"behaviour", "hostile"}, {"health", 3}, {"scale", 0.65}, {"split_child", true}}},
                   {"small_blob", {{"model", "slime"}, {"behaviour", "hostile"}, {"health", 1}, {"scale", 0.3}, {"split_child", true}}}}},
        {"on_death", {{"parent_blob", {{"kind", "medium_blob"}, {"count", 2}}},
                      {"medium_blob", {{"kind", "small_blob"}, {"count", 2}}}}}};
    Game g;
    play(g, rng, rec, false);
    auto& m = g.arena->mobs;
    g.rec["enemy_death_effects"] = {{"mode", "burst"}, {"duration", 0.26}, {"cue", "projectile_hit"},
                                     {"kinds", {{"medium_blob", false}, {"small_blob", {{"mode", "vanish"}, {"duration", 0.3}}}}}};
    std::vector<std::string> cues;
    int death_effects = 0;
    g.sfx = [&](const std::string& cue) { cues.push_back(cue); };
    g.happened.add("death_feedback_check", [&](const std::string& kind, const std::string&) {
      death_effects += kind == "enemy_death_fx";
    });
    g.waves = std::make_shared<Waves>();
    g.waves->state = "wave";
    g.waves->wave = 2;
    const json wave = {{"spawn", json::array({json::array({"parent_blob", 1})})}};
    g.waves->spec = {{"list", json::array({wave})}, {"endless", {{"hp", 2}}}, {"win", {{"waves", 2}}}};
    g.towers = std::make_shared<Towers>();
    g.towers->lanes = {{{0, 0, -8}, {0, 0, -7}, {0, 0, 12}}};
    g.towers->spec = json::object();
    const MobP parent = m.live.front();
    g.waves->live.push_back({parent, "parent_blob"});
    g.towers->walkers[parent.get()] = {0, 2, false};
    int split_events = 0;
    g.happened = [&](const std::string& event, const std::string&) { split_events += event == "enemy_split"; };
    m.hurt(parent, 100, g.player.position);
    m.hurt(parent, 100, g.player.position);
    const bool death_once = death_effects == 1 && std::abs(parent->t - 0.26) < 1e-6 &&
                            std::count(cues.begin(), cues.end(), "projectile_hit") == 1;
    g.waves->tick(g, 1.0f / 60);
    g.towers->tick(g, 1.0f / 60);
    const bool deferred = m.live.size() == 1 && g.waves->state == "wave" && g.towers->walkers.count(parent.get());
    const Json saved_mobs = m.save();
    const json saved_wave = g.waves->save(g);
    const json saved_lanes = g.towers->save(g);
    m.load(saved_mobs);
    g.waves->load(g, saved_wave);
    g.towers->load(g, saved_lanes);
    m.update(1.0f / 60);
    const auto actors = [&m](const std::string& kind) {
      std::vector<MobP> out;
      for (const auto& actor : m.live)
        if (actor->name == kind && actor->mode != "dead") out.push_back(actor);
      return out;
    };
    const auto medium = actors("medium_blob");
    const bool kept_fx = m.live.front()->pending.contains("death_fx");
    for (int frame = 0; frame < 22; ++frame) m.update(1.0f / 60);
    const bool expired = std::none_of(m.live.begin(), m.live.end(), [](const auto& actor) { return actor->name == "parent_blob"; });
    check(death_once && kept_fx && expired, "enemy defeat: cue plays once, the split preserves the saved effect, and the corpse expires");
    check(deferred && medium.size() == 2 && split_events == 1 && g.waves->live.size() == 3 &&
          std::all_of(medium.begin(), medium.end(), [&](const auto& child) {
            const auto lane = g.towers->walkers.find(child.get());
            return child->hp == 6 && m.hostile(*child) && lane != g.towers->walkers.end() && lane->second.leg == 2;
          }), "enemy split: pending death survives a save, children join the wave with scaled health and retain the parent's lane");
    for (const auto& child : medium) m.hurt(child, 100, g.player.position);
    check(death_effects == 1, "enemy defeat: an excluded creature uses its ordinary death");
    m.update(1.0f / 60);
    const auto small = actors("small_blob");
    for (const auto& child : small) m.hurt(child, 100, g.player.position);
    m.update(1.0f / 60);
    check(small.size() == 4 && split_events == 3 && actors("small_blob").empty(),
          "enemy split: a second stage creates four children and terminal enemies stop splitting");

    const auto profile = g.rec["enemy_splits"];
    g.rec["enemy_splits"] = false;
    const MobP disabled = m.spawn("parent_blob", {0, 0.1, -5});
    m.hurt(disabled, 100, g.player.position);
    m.update(1.0f / 60);
    check(actors("medium_blob").empty() && split_events == 3, "enemy split: disabling the overlay suppresses child spawns");
    g.rec["enemy_splits"] = profile;
    g.free_all();
  }
  {
    json rec = demo(mover, cam, {{"place", json::array({put("skeleton_warrior", {0, 0.1, -4})})}});
    rec["contact_damage"] = {{"amount", 2}, {"cooldown", 0.5}, {"per_wave", 1},
                             {"contact_only", true}, {"kinds", {{"zombie", {{"amount", 4}, {"per_wave", 0}}}}}};
    Game g;
    play(g, rng, rec, false);
    Arena& arena = *g.arena;
    g.waves = std::make_shared<Waves>();
    g.waves->state = "won";
    g.waves->wave = 2;
    int contacts = 0;
    g.happened = [&](const std::string& event, const std::string&) { contacts += event == "contact_damage"; };
    MobP ranged = arena.mobs.live.front();
    for (int frame = 0; frame < 240 && contacts == 0; ++frame) step(g, 1.0f / 60);
    const bool chased = contacts == 1 && arena.life.hp == 17 && arena.mobs.bolts.empty() &&
                        glm::distance(glm::vec2(ranged->p.x, ranged->p.z),
                                      glm::vec2(g.player.position.x, g.player.position.z)) < 1.0f;
    ranged->p = g.player.position;
    arena.mobs.contact_player();
    const bool limited = contacts == 1 && arena.life.hp == 17;

    for (int frame = 0; frame < 32; ++frame) Fx::life_tick(arena.life, 1.0 / 60);
    const glm::vec3 feet = g.player.position;
    MobP stronger = arena.mobs.spawn("zombie", feet);
    arena.mobs.contact_player();
    check(chased && limited && contacts == 2 && arena.life.hp == 13,
          "contact damage: a contact-only ranged kind closes to touch, damage scales with waves, and the shared cooldown expires without other effects");

    for (int frame = 0; frame < 32; ++frame) Fx::life_tick(arena.life, 1.0 / 60);
    const float head = std::max(ranged->k()["h"].get<float>(), stronger->k()["h"].get<float>());
    g.player.position = feet + glm::vec3(0, head, 0);
    arena.mobs.spawn("sheep", g.player.position);
    arena.mobs.contact_player();
    const bool vertical_and_friendly = contacts == 2 && arena.life.hp == 13;
    g.player.position = feet;
    g.rec["contact_damage"] = false;
    arena.mobs.contact_player();
    check(vertical_and_friendly && contacts == 2 && arena.life.hp == 13,
          "contact damage: feet on top and passive bodies are safe, and the off rule ignores hostile overlap");
    g.free_all();
  }
  {
    json rec = demo(mover, cam, json::object());
    rec["enemy_turrets"] = {{"test_turret", {{"model", "missing_turret_test_model"}, {"health", 30},
                            {"at", {0, 0.8, 0}}, {"yaw", 0}, {"arc", 100}, {"turn_rate", 180},
                            {"fire_range", 12}, {"burst", 3}, {"burst_gap", 0.09}, {"reload", 1},
                            {"bolt_speed", 13}, {"front_mult", 0.25}, {"off_flag", "turret_off"}}}};
    Game g;
    play(g, rng, rec, false);
    Mobs& mobs = g.arena->mobs;
    if (mobs.live.empty()) {
      check(false, "turret: named fixed enemy is registered and spawns with its model placeholder");
    } else {
      MobP gun = mobs.live.front();
      const auto anchor = gun->p;
      int shots = 0;
      g.happened = [&](const std::string& name, const std::string& what) {
        shots += name == "turret_shot" && what == "test_turret";
      };
      auto hold = [&](glm::vec3 at, int frames) {
        for (int f = 0; f < frames; ++f) {
          g.player.position = at;
          g.player.velocity = glm::vec3(0);
          step(g, 1.0f / 60);
        }
      };
      hold({0, 0.1f, 5}, 30);
      hold({0, 0.1f, -15}, 30);
      const bool excluded = shots == 0 && mobs.bolts.empty() && gun->p == anchor;
      hold({0, 0.1f, -6}, 44);
      const bool burst = shots == 3 && gun->p == anchor && g.arena->life.hp < g.arena->life.max_hp;
      mobs.hurt(gun, 4, {0, 1, -6}, true);
      const bool front = gun->hp == 29;
      mobs.hurt(gun, 4, {0, 1, 6}, true);
      check(excluded && burst && front && gun->hp == 25,
            fmt("turret: a mounted placeholder stays put, checks arc and range, sends a three-shot burst and protects the front (%d shots, %d damage)", shots, g.arena->life.max_hp - g.arena->life.hp));
      gun->p = {4, 0.8f, 0};
      hold({8, 0.1f, -5}, 85);
      const bool occluded = shots == 3;
      gun->p = anchor;
      g.set_flag("turret_off");
      hold({0, 0.1f, -6}, 120);
      check(occluded && shots == 3 && !mobs.hostile(*gun),
            "turret: cover stops shots, and disabling the turret flag removes the threat");
    }
    g.free_all();
  }
  {
    json rec = demo(mover, cam, json::object());
    rec["start"] = {0, 0.1, 10};
    rec["enemy_patrols"] = {{"loop", {{"model", "missing_patrol_test_model"}, {"at", {0, 0.1, 0}},
                            {"route", {{0, 0}, {3, 0}, {3, -3}}}, {"ping_pong", true},
                            {"patrol_wait", 0.2}, {"health", 1}, {"dash_vulnerable", true}, {"speed", 2}}}};
    rec["platformer"] = {{"dash", 1}};
    Game g;
    play(g, rng, rec, false);
    Mobs& mobs = g.arena->mobs;
    if (mobs.live.empty()) {
      check(false, "patrol: the named route actor spawns with a placeholder");
    } else {
      MobP walker = mobs.live.front();
      bool corner = false, at_end = false, reversing = false, back = false;
      for (int f = 0; f < 650; ++f) {
        step(g, 1.0f / 60);
        corner |= walker->p.x > 2.65f && fabsf(walker->p.z) < 0.5f;
        at_end |= walker->p.z < -2.6f;
        reversing |= at_end && walker->p.z > -1.3f;
        back |= reversing && walker->p.x < 0.6f;
      }
      check(corner && at_end && reversing && back, "patrol: visits the middle waypoint again on the return leg");
      const int hp = g.arena->life.hp;
      g.player.position = walker->p;
      g.plat->move = "dash";
      mobs.contact_player();
      check(walker->mode == "dead" && g.arena->life.hp == hp,
            "patrol: a dash-vulnerable walker takes the dash hit without hurting the player");
    }
    g.free_all();
  }
  {
    json rec = record("minecraft");
    rec["enemy_patrols"] = {{"placed_patrol", {{"model", "blocky_human"}, {"at", {2, 1, 0}},
                                               {"route", {{2, 0}, {5, 0}}}}}};
    rec["enemy_turrets"] = {{"placed_turret", {{"model", "blocky_human"}, {"at", {3, 2, -4}}}}};
    Game g;
    play(g, rng, rec, false);
    const auto placed = [&](const std::string& name, const std::string& behavior) {
      return g.box && std::any_of(g.box->mobs.live.begin(), g.box->mobs.live.end(), [&](const MobP& c) {
        return c->name == name && c->k().value("behaviour", "") == behavior;
      });
    };
    check(placed("placed_patrol", "walker") && placed("placed_turret", "turret"),
          "patrol: the same explicit actor placement works in a block world");
    g.free_all();
  }
  {
    json rec = demo(mover, cam, json::object());
    rec["start"] = {8, 0.1, 0};
    rec["enemy_patrols"] = {{"lured_test", {{"model", "blocky_human"}, {"at", {0, 0.1, 0}},
                            {"route", {{0, 0}, {2, 0}}}, {"patrol_chase", true}, {"health", 2}, {"speed", 2}}}};
    rec["items"].push_back({{"kind", "hazard"}, {"p", {4, 0, 0}}, {"size", {1, 1, 1}}, {"enemy_damage", 3},
                            {"affects_enemies", {"lured_test"}}, {"ghost", 1}});
    Game g;
    play(g, rng, rec, false);
    int traps = 0;
    g.happened = [&](const std::string& event, const std::string& detail) {
      traps += event == "hazard_enemy" && detail == "lured_test";
    };
    for (int f = 0; f < 240 && traps == 0; ++f) step(g, 1.0f / 60);
    check(traps == 1, "patrol: a pursuing walker leaves its route and can be lured into a type-specific hazard");
    g.free_all();
  }
  {
    json rec = demo(mover, cam, json::object());
    rec["enemy_fliers"] = {{"diver", {{"model", "missing_flier_test_model"}, {"at", {0, 2.8, -4}},
                          {"orbit_radius", 0}, {"delay", 0}, {"windup", 0.3}, {"dive_speed", 9},
                          {"effect", "poison"}, {"damage", 2}, {"reload", 9}}}};
    for (const bool dodge : {true, false}) {
      Game g;
      play(g, rng, rec, false);
      Arena& arena = *g.arena;
      if (arena.mobs.live.empty()) {
        check(false, "flier: the named actor spawns with a placeholder");
        g.free_all();
        continue;
      }
      MobP flier = arena.mobs.live.front();
      int dives = 0, hits = 0, effects = 0;
      g.happened = [&](const std::string& event, const std::string& detail) {
        dives += event == "flier_dive";
        hits += event == "flier_hit";
        effects += event == "effect" && detail == "poison";
      };
      bool warned = false;
      float closest = 9999;
      for (int f = 0; f < 300; ++f) {
        if (flier->mode == "air_windup") warned = true;
        g.player.position = {dodge && warned ? 4.0f : 0.0f, 0.1f, 0.0f};
        g.player.velocity = glm::vec3(0);
        step(g, 1.0f / 60);
        if (flier->mode == "air_dive")
          closest = std::min(closest, glm::distance(flier->p + glm::vec3(0, flier->k()["h"].get<float>() * 0.5f, 0),
                                                    g.player.position + glm::vec3(0, 0.9f, 0)));
      }
      const bool returned = glm::distance(flier->p, flier->land_at) < 0.65f;
      check(warned && dives == 1 && returned && hits == !dodge && effects == !dodge,
            fmt("flier: %s, then recovers to the perch (%d dives, %d hits, %d poison applications, closest %.2f m, ends at %.2f %.2f %.2f in %s)",
                dodge ? "the player can dodge during the windup" : "a connecting dive applies the configured sting",
                dives, hits, effects, closest, flier->p.x, flier->p.y, flier->p.z, flier->mode.c_str()));
      g.free_all();
    }
  }
  {
    json rec = demo(mover, cam, json::object());
    rec["enemy_fliers"] = {
      {"burst_test", {{"model", "blocky_human"}, {"at", {0, 1.6, -7}}, {"pattern", "burst"},
                      {"delay", 0}, {"burst", 2}, {"burst_gap", 0.15}, {"reload", 3}}},
      {"follow_test", {{"model", "blocky_human"}, {"at", {3, 3, -4}}, {"pattern", "follow"},
                       {"delay", 0}, {"follow_seconds", 0.8}, {"reload", 3}}},
    };
    Game g;
    play(g, rng, rec, false);
    Arena& arena = *g.arena;
    auto flier = std::find_if(arena.mobs.live.begin(), arena.mobs.live.end(), [](const MobP& c) { return c->name == "follow_test"; });
    bool followed = false, returned = false;
    int shots = 0;
    g.happened = [&](const std::string& event, const std::string& detail) {
      shots += event == "flier_shot" && detail == "burst_test";
    };
    for (int f = 0; f < 120 && flier != arena.mobs.live.end(); ++f) {
      step(g, 1.0f / 60);
      followed |= (*flier)->mode == "air_follow" && !arena.mobs.hostile(**flier);
      returned |= followed && (*flier)->mode == "air_cruise";
    }
    check(followed && returned && shots == 2, "flier: a harmless follower returns after its timer while the attacker fires two bolts");
    g.free_all();
  }
  {
    json rec = demo(mover, cam, json::object());
    rec["saves"] = {{"rule", "point"}};
    rec["failure_policy"] = {{"damage", false}, {"terminal", false}};
    rec["items"].push_back({{"kind", "hazard"}, {"p", {4, 0, 0}}, {"size", {1, 1, 1}}, {"damage", 9999},
                            {"ghost", 1}});
    Game g;
    play(g, rng, rec, false);
    step(g, 1.0f / 60); // establish the starting checkpoint before moving to the hazard
    int game_overs = 0, respawns = 0, deaths = 0;
    g.happened = [&](const std::string& name, const std::string&) {
      game_overs += name == "game_over";
      respawns += name == "respawn";
      deaths += name == "died";
    };
    const int full = g.arena->life.hp;
    g.arena->life.hurt(full + 10);
    Ui::act(g, "lose");
    g.player.position = {4, 0.1f, 0};
    step(g, 1.0f / 60);
    const bool ordinary = g.arena->life.hp == full && game_overs == 0 && respawns == 0 && deaths == 0 &&
                          (!g.ui || g.ui->panels.empty()) && fabsf(g.player.position.x - 4.0f) < 0.1f;
    g.player.position = {4, -20, 0};
    step(g, 1.0f / 60);
    const bool safe_return = g.player.position.y > -2 && respawns == 0 && deaths == 0;

    g.rec["failure_policy"]["checkpoint"] = true;
    g.player.position = {0, 0.1f, 0};
    for (int f = 0; f < 45; ++f) step(g, 1.0f / 60);
    g.player.position = {4, 0.1f, 0};
    g.player.velocity = glm::vec3(0);
    step(g, 1.0f / 60);
    const bool checkpoint = respawns == 1 && deaths == 0 && game_overs == 0 && fabsf(g.player.position.x) < 0.1f;
    Ui::act(g, "win");
    check(ordinary && safe_return && checkpoint && g.wins == 1 && g.ui && !g.ui->panels.empty() &&
              g.ui->panels.back().title == "YOU WIN",
          fmt("no-fail state: damage and game over are disabled, hazards can optionally respawn at a checkpoint, and wins still work (%d protected, %d safe fall, %d checkpoint, %d respawns, %d wins)",
              ordinary, safe_return, checkpoint, respawns, g.wins));
    g.free_all();

    rec["failure_policy"] = false;
    Game off;
    play(off, rng, rec, false);
    off.arena->life.hurt(2);
    Ui::act(off, "lose");
    check(off.arena->life.hp == full - 2 && off.ui && !off.ui->panels.empty() &&
              off.ui->panels.back().title == "GAME OVER",
          "no-fail state: switching the rule off restores damage and terminal loss");
    off.free_all();
  }
  {
    auto guard=put("skeleton_warrior",{0,.1,-5});
    guard["studio_ai"]={{"id","guard"},{"enemy",true},{"melee",true},{"home",guard["at"]}};
    auto ally=put("skeleton_warrior",{-1,.1,0});
    ally["studio_ai"]={{"id","friend"},{"enemy",false},{"home",ally["at"]}};
    auto rec=demo(mover,cam,{{"place",{guard,ally}}});
    rec["triggers"]=json::array({{{"id","wake"},{"when",{{"enter",{0,0,0}},{"r",2}}},{"do",json::array({{{"set","guard/chase"}}})}}});
    Game g;
    GodotRng trial(17);
    play(g,trial,rec,false);
    for(int f=0;f<360 && g.arena && g.arena->life.hp==20;++f) step(g,1.f/60);
    check(g.arena && g.flag("guard/chase") && g.arena->life.hp<20 && g.arena->mobs.live.size()==2 &&
          !g.arena->mobs.hostile(*g.arena->mobs.live[1]) && glm::distance(g.arena->mobs.live[0]->p,g.player.position)<2.5f,
          "Studio: enter trigger wakes a melee guard while a second skeleton stays friendly");
    g.free_all();
  }
  { // a dusk walker placed 6 m off walks over and hits; the hit knocks back; at 0 the player is knocked out and wakes at the start
    Game g;
    std::vector<std::string> said;
    play(g, rng, demo(mover, cam, {{"place", json::array({put("zombie", {0, 0.1, -6})})}}), false);
    g.happened = [&](const std::string& e, const std::string&) { said.push_back(e); };
    Arena& a = *g.arena;
    bool on = g.state == "play" && a.mobs.live.size() == 1 && a.life.hp == 20;
    float push = 0;
    int f = 0;
    for (; f < 60 * 20 && a.life.hp == 20; f++) step(g, 1.0f / 60);
    push = glm::length(glm::vec2(g.player.velocity.x, g.player.velocity.z));
    MobP z = a.mobs.live.empty() ? nullptr : a.mobs.live[0];
    check(on && a.life.hp == 16 && push > 3.0f && z && glm::distance(z->p, g.player.position) < 2.5f && fabsf(z->p.y) < 0.05f && a.life.flash > 0.3f,
          fmt("combat: a placed dusk walker walks over the floor (y %.2f) and hits for its 4 (health %d after %.1f s), the knock back %.1f m/s, the red flash", z ? z->p.y : -99.0f, a.life.hp, f / 60.0f, push));
    for (f = 0; f < 60 * 30 && !a.life.dead; f++) step(g, 1.0f / 60);
    bool died = a.life.dead && std::count(said.begin(), said.end(), "died") == 1 && a.stats["hurt"].get<int>() >= 20;
    g.player.position = glm::vec3(3, 0.1f, 3); // wakes at home wherever it fell
    for (f = 0; f < 60 * 4 && a.life.dead; f++) step(g, 1.0f / 60);
    check(died && !a.life.dead && f >= 170 && a.life.hp == 20 && glm::distance(g.player.position, a.home) < 0.5f && a.stats["deaths"] == 1,
          fmt("combat: at 0 health knocked out (the stream told \"died\"), %.1f s later awake at the start with 20 health, deaths %s", f / 60.0f, a.stats["deaths"].dump().c_str()));
    g.free_all();
  }
  { // the human's hit (F): the creature in front is knocked back, killed, its drops left on the floor and picked up by walking over
    Game g;
    play(g, rng, demo(mover, cam, {{"place", json::array({put("boar", {0, 0.1, -1.6})})}}), false);
    uint8_t keys[512] = {};
    g.keys = keys;
    Arena& a = *g.arena;
    g.yaw = 0; // looking north (-z), at it
    for (int f = 0; f < 5; f++) step(g, 1.0f / 60);
    MobP b = a.mobs.live[0];
    keys[SDL_SCANCODE_F] = 1, step(g, 1.0f / 60), keys[SDL_SCANCODE_F] = 0;
    bool hit = b->hp == 5 && glm::length(b->v) > 3.0f && b->mode == "flee";
    for (int f = 0; f < 60 && b->mode != "dead"; f++) { // it runs: the player follows it, hitting
      glm::vec3 to = b->p - g.player.position;
      g.yaw = atan2f(-to.x, -to.z), keys[SDL_SCANCODE_F] = 1;
      g.player.position = b->p - normalized(glm::vec3(to.x, 0, to.z)) * 2.0f, g.player.position.y = 0.0f; // in reach, too far to pick up what falls
      step(g, 1.0f / 60);
    }
    keys[SDL_SCANCODE_F] = 0;
    size_t dropped = a.drops.size();
    for (int f = 0; f < 120 && !a.drops.empty(); f++) g.player.position = a.drops[0].at - glm::vec3(0, 0.5f, 0), step(g, 1.0f / 60);
    check(hit && b->mode == "dead" && a.stats["killed"]["boar"] == 1 && dropped >= 1 && a.drops.empty() && a.stats["got"]["raw_meat"].get<int>() >= 1,
          fmt("combat: the F hit knocks the boar back (5 of 10 left) and it runs; killed (killed %s), %zu drops left, walked over and counted (got %s)", a.stats["killed"].dump().c_str(), dropped, a.stats["got"].dump().c_str()));
    g.free_all();
  }
  { // a bone archer's bolts hurt on smooth ground; one stops in the wall between
    Game g;
    play(g, rng, demo(mover, cam, {{"place", json::array({put("skeleton_warrior", {0, 0.1, -9})})}}), false);
    Arena& a = *g.arena;
    int f = 0, shots = 0;
    for (; f < 60 * 12 && a.life.hp == 20; f++) step(g, 1.0f / 60), shots = std::max(shots, (int)a.mobs.bolts.size());
    bool shot = a.life.hp == 17 && shots > 0;
    g.player.position = glm::vec3(9, 0, 0), a.mobs.live[0]->p = glm::vec3(3, 0, 0), a.life.hp = 20; // the wall (x 5.5-6.5) between
    for (f = 0; f < 60 * 8; f++) step(g, 1.0f / 60), a.mobs.live[0]->p = glm::vec3(3, 0, 0);
    check(shot && a.life.hp == 20, fmt("combat: a bone archer's bolts hit for its 3 across the floor; behind a wall none get through (health %d)", a.life.hp));
    g.free_all();
  }
  { // an endless world: creatures appear round the player on the ground; a side view keeps them on its plane
    Game g;
    json rec = tmpl;
    rec["combat"] = {{"spawn", {{"kinds", {"boar", "goat"}}, {"every", 4}, {"cap", 3}, {"ring", {14, 28}}}}};
    play(g, rng, rec, false);
    Arena& a = *g.arena;
    float first = 0;
    for (int f = 0; f < 60 * 13; f++) {
      step(g, 1.0f / 60);
      if (first == 0 && !a.mobs.live.empty()) first = glm::length(glm::vec2(a.mobs.live[0]->p.x - g.player.position.x, a.mobs.live[0]->p.z - g.player.position.z));
    }
    float worst = 0;
    for (auto& c : a.mobs.live) worst = std::max(worst, fabsf(c->p.y - a.floor_at(c->p + UP * 0.2f)));
    check(a.mobs.live.size() == 3 && first >= 14 && first <= 28 && worst < 0.05f,
          fmt("combat: an endless world puts its kinds on a ring round the player (the first %.1f m off; %zu, cap 3), each standing on the floor (worst %.3f m off)", first, a.mobs.live.size(), worst));
    g.free_all();
    Game s;
    rec["mover"]["lock"] = "z";
    play(s, rng, rec, false);
    for (int f = 0; f < 60 * 13; f++) step(s, 1.0f / 60);
    bool plane = !s.arena->mobs.live.empty();
    for (auto& c : s.arena->mobs.live) plane &= fabsf(c->p.z - s.player.position.z) < 0.001f;
    check(plane, fmt("combat: a side view (mover lock z) keeps every creature on the player's plane (%zu)", s.arena->mobs.live.size()));
    s.free_all();
  }
  { // the auto-player: fights and kills for a kill achievement, says so in its plan, runs when low; a live rebuild keeps it all
    Game g;
    json rec = demo(mover, cam, {{"place", json::array({put("zombie", {0, 0.1, -10}), put("zombie", {-4, 0.1, -12})})}});
    rec["achievements"] = {{{"id", "slayer"}, {"name", "Slayer"}, {"at", "/killed"}, {"n", 2}, {"plan", "fight the creatures"}}};
    play(g, rng, rec, true);
    json earned = json::array();
    double now = 0;
    sim_achievements(g, earned, now);
    std::set<std::string> plans;
    for (int f = 0; f < 60 * 90 && earned.empty(); f++) {
      step(g, 1.0f / 60), now = f / 60.0;
      if (g.state == "play" && f % 30 == 0) plans.insert(g.plan());
    }
    bool fought = std::any_of(plans.begin(), plans.end(), [](const std::string& p) { return p.find("Goal: Slayer") == 0 && p.find("fight the dusk walker") != std::string::npos; });
    check(earned.size() == 1 && earned[0]["id"] == "slayer" && fought,
          fmt("combat: the auto-player fights two dusk walkers and earns \"Slayer\" (/killed 2) at %.0f s; its plan says so (%zu lines)", now, plans.size()));
    Arena& a = *g.arena;
    a.life.hp = 6;
    a.mobs.spawn("zombie", g.player.position + glm::vec3(3, 0, 0));
    glm::vec3 was = g.player.position;
    for (int f = 0; f < 60; f++) step(g, 1.0f / 60);
    check(a.doing.rfind("run from the dusk walker", 0) == 0 && g.player.position.x < was.x - 1.0f && g.plan().find("run from") != std::string::npos,
          fmt("combat: low on health (6/20) the auto-player runs from it (%s)", a.doing.c_str()));
    json saved = g.save();
    Game h;
    play(h, rng, rec, true);
    h.load(saved);
    check(h.arena->life.hp == a.life.hp && h.arena->mobs.live.size() == a.mobs.live.size() && json::parse(h.arena->stats.dump()) == json::parse(a.stats.dump()),
          fmt("combat: a live rebuild keeps health, creatures and stats (%d health, %zu creatures)", h.arena->life.hp, h.arena->mobs.live.size()));
    h.free_all(), g.free_all();
  }
  { // with status_effects: a record's "effects" makes the dusk walker's bite poison; it pulses with no creature near, death ends it
    Game g;
    json rec = demo(mover, cam, {{"place", json::array({put("zombie", {0, 0.1, -6})})}});
    rec["effects"] = {{"creatures", {{"zombie", {{"effect", "poison"}}}}}};
    play(g, rng, rec, false);
    Arena& a = *g.arena;
    for (int f = 0; f < 60 * 20 && a.life.hp == 20; f++) step(g, 1.0f / 60);
    bool bit = a.life.hp == 16 && a.life.fx.live.size() == 1 && a.life.fx.live[0].kind == "poison";
    a.mobs.live.clear();
    int was = a.life.hp;
    for (int f = 0; f < 60 * 3; f++) step(g, 1.0f / 60);
    int pulsed = was - a.life.hp;
    a.life.hurt(99);
    check(bit && pulsed == 2 && a.life.dead && a.life.fx.empty(),
          fmt("combat + effects: a poison bite in the walking sim (health %d after the bite), %d poison pulses in 3 s with no creature near, knocked out clears it (%zu left)", was, pulsed, a.life.fx.live.size()));
    g.free_all();
  }
  { // with checkpoints_and_saves: knocked out after touching a continue point wakes there (not the start) with full health
    Game g;
    json rec = demo(mover, cam, json::object());
    rec["prompt"] = "combat checkpoint check", rec["saves"] = json::object();
    rec["items"].push_back({{"p", {0, 0, -8}}, {"s", {0.4, 1, 0.4}}, {"c", "#d0c040"}, {"checkpoint", "post"}, {"yaw", 0}});
    play(g, rng, rec, false);
    Arena& a = *g.arena;
    bool on = g.prog && a.life.hp == 20;
    g.player.position = glm::vec3(0, 0.1f, -7.5f), g.player.velocity = glm::vec3(0);
    for (int f = 0; f < 3; f++) step(g, 1.0f / 60);
    glm::vec3 spawn(0, 0.1f, -9.5f); // 1.5 m in front of the post facing yaw 0 (-z)
    bool touched = g.prog && g.prog->at == "post" && glm::distance(a.home, spawn) < 0.01f;
    a.life.hurt(99);
    for (int f = 0; f < 60 * 4 && a.life.dead; f++) step(g, 1.0f / 60);
    check(on && touched && !a.life.dead && a.life.hp == 20 && glm::distance(g.player.position, spawn) < 0.3f && g.prog->deaths == 1 && g.plan().find("continue point 'post'") != std::string::npos,
          fmt("combat + checkpoints: knocked out after touching 'post' wakes at it (%.2f m off, not the start) with %d health; home moved there; the plan says so", glm::distance(g.player.position, spawn), a.life.hp));
    g.free_all();
  }
}

void tv_frame(Game& g, const Target& target, std::vector<uint8_t>& px); // sim_box.cpp

int combat_pic(const json& tmpl, const std::string& out) {
  GodotRng rng(5);
  Game g;
  play(g, rng, demo(tmpl["mover"], tmpl["cam"], {{"place", json::array({put("zombie", {0.6, 0.1, -3.5}), put("skeleton_warrior", {-3, 0.1, -9})})}}), false);
  Arena& a = *g.arena;
  g.yaw = 0, g.pitch = -0.12f;
  a.drops.push_back({"raw_meat", 1, {-0.8f, 0.3f, -2.2f}});
  for (int f = 0; f < 40; f++) step(g, 1.0f / 60);
  a.life.hp = 11, a.life.flash = 0.2f;
  Target t = target_create(276, 191);
  std::vector<uint8_t> px(276 * 191 * 4);
  auto shoot = [&](const std::string& path) {
    tv_frame(g, t, px);
    for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
    stbi_flip_vertically_on_write(1);
    stbi_write_png(path.c_str(), 276, 191, 4, px.data(), 276 * 4);
  };
  shoot(out);
  a.life.hurt(99);
  for (int f = 0; f < 30; f++) step(g, 1.0f / 60);
  shoot(out.substr(0, out.size() - 4) + "_down.png");
  printf("%s: %zu creatures, health %d, dead %d\n", out.c_str(), a.mobs.live.size(), a.life.hp, (int)a.life.dead);
  g.free_all();
  return 0;
}
