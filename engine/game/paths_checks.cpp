// creature_navigation's --sim checks (paths.h): hand-built block arenas (a U-shaped wall, stairs, ledges, a ring
// wall, a dirt box, a pool) and a walking-sim fixed level, time injected (1/60 s a step), never real waiting.
#include "achievements.h"
#include "combat.h"
#include "game.h"
#include "gdmath.h"
#include "paths.h"
#include "sandbox.h"
#include <algorithm>
#include <chrono>
#include <set>
using nlohmann::json;
using namespace gd;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
json record(const std::string& prompt);
void sim_achievements(Game& g, json& earned, const double& t);

static const glm::ivec3 UC{0, 1, 0};
static uint8_t g_nav_keys[512];

struct NavRun { GodotRng rng{7}; Game g; glm::ivec3 f{0}; };

// A block world with the record's "nav", night (no sun rules), no spawning, and open stone ground 29 x 29 round the player.
static std::unique_ptr<NavRun> block_world(const json& nav) {
  auto r = std::make_unique<NavRun>();
  Game& g = r->g;
  json rec = record("endless block world to mine, craft and build in");
  rec["nav"] = nav;
  quiet(g, r->rng);
  g.ready();
  g.keys = g_nav_keys;
  g.load_record(Game::prepare(rec));
  g.box->vox.sync = true;
  g.set_ai(false), g.state = "play", g.load_visible = false;
  Sandbox& b = *g.box;
  b.mobs._spawn_t = 1e9, b.day = 0.75;
  b.mobs.live.clear();
  r->f = b.feet();
  b.vox.sync = false;
  for (int dz = -14; dz <= 14; dz++)
    for (int dx = -14; dx <= 14; dx++) {
      for (int dy = 0; dy < 11; dy++) b.vox.set_block(r->f + glm::ivec3(dx, dy, dz), 0);
      for (int dy = -3; dy < 0; dy++) b.vox.set_block(r->f + glm::ivec3(dx, dy, dz), b.vox.ids["stone"]);
    }
  b.vox.sync = true;
  g.player.position = glm::vec3(r->f) + glm::vec3(0.5f, 0, 0.5f), g.player.velocity = glm::vec3(0);
  for (int i = 0; i < 20; i++) step(g, 1.0f / 60);
  return r;
}

// A test creature: the dusk walker's body and speed, harmless, with only the given traits added (never in creatures.json).
static void kind(Mobs& m, const std::string& name, const json& extra) {
  Json k = m.kinds["zombie"]->k;
  for (const char* key : {"burns_in_daylight", "leaves_at_dawn", "drops", "xp", "attacks", "teleport", "paths", "moves"}) k.erase(key);
  k["damage"] = 0;
  for (auto& [key, v] : extra.items()) k[key] = Json::parse(v.dump());
  if (!m.kinds.count(name)) m.order.push_back(name);
  m.kinds[name] = std::make_unique<Kind>(Kind{name, k});
}

static float flat(glm::vec3 a, glm::vec3 b) { return glm::length(glm::vec2(a.x - b.x, a.z - b.z)); }

static void walkers() {
  auto run = block_world(json::object());
  Game& g = run->g;
  Sandbox& b = *g.box;
  Mobs& m = b.mobs;
  Voxel& v = b.vox;
  glm::ivec3 f = run->f;
  int stone = v.ids["stone"];
  auto put = [&](glm::ivec3 c, int h) { for (int y = 0; y < h; y++) v.set_block(f + c + UC * y, stone); };
  check(m.nav.on && m.nav.world && json_get(m.kinds["zombie"]->k, "paths", false).get<bool>() && !json_get(m.kinds["goat"]->k, "paths", false).get<bool>(),
        "navigation: a record's \"nav\" switches paths on for its hostile kinds (the dusk walker), not the passive ones (the goat)");
  // the U: a wall 4 m north of the player, its arms running north, open at the far end; the walker starts inside
  for (int x = -3; x <= 3; x++) put({x, 0, -4}, 3);
  for (int z = -9; z <= -4; z++) put({-3, 0, z}, 3), put({3, 0, z}, 3);
  kind(m, "plain", json::object());
  kind(m, "walker", {{"paths", true}});
  glm::vec3 inside = glm::vec3(f) + glm::vec3(0.5f, 0, -6.5f), me = g.player.position;
  MobP p = m.spawn("plain", inside);
  for (int i = 0; i < 60 * 10; i++) step(g, 1.0f / 60);
  bool stuck = p->p.z < f.z - 4.0f;
  check(stuck, fmt("navigation: a kind without \"paths\" still walks straight at the player and stays in the U-shaped wall (z %.1f, wall at %d): old behaviour kept", p->p.z - f.z, -4));
  m.live.clear();
  MobP w = m.spawn("walker", inside);
  bool solid = false;
  int t = 0;
  for (; t < 60 * 30 && flat(w->p, me) > 1.5f; t++) step(g, 1.0f / 60), solid |= v.solid(floor3(w->p + glm::vec3(0, 0.1f, 0)));
  check(flat(w->p, me) <= 1.5f && !solid && w->route.state == 1,
        fmt("navigation: a walker with \"paths\" goes round the U-shaped wall to the player in %.1f s (%.1f m off), never inside a block", t / 60.0f, flat(w->p, me)));
  // stairs of one-block steps up to a platform 4 high; a two-block step is never taken; a 3-deep ledge is dropped, a 5-deep one is not
  for (int i = 1; i <= 4; i++) put({1 + i, 0, 5}, i), put({1 + i, 0, 6}, i);
  for (int x = 6; x <= 7; x++) put({x, 0, 5}, 4), put({x, 0, 6}, 4);
  put({2, 0, 9}, 2);
  put({-6, 0, 4}, 3), put({-6, 0, 8}, 5);
  NavWorld& nw = *m.nav.world;
  NavBody body = Nav::body_of(*w);
  auto at = [&](glm::ivec3 c) { return glm::vec3(f + c) + glm::vec3(0.5f, 0, 0.5f); };
  glm::vec3 to;
  bool hop = nw.step(at({1, 0, 5}), {1, 0, 0}, body, to) && fabsf(to.y - (f.y + 1)) < 0.01f, two = nw.step(at({1, 0, 9}), {1, 0, 0}, body, to);
  bool drop3 = nw.step(at({-6, 3, 4}), {-1, 0, 0}, body, to) && fabsf(to.y - f.y) < 0.01f, drop5 = nw.step(at({-6, 5, 8}), {-1, 0, 0}, body, to);
  bool up = m.nav.reach(at({0, 0, 5}), at({7, 4, 5}), body), down = m.nav.reach(at({-6, 5, 8}), at({-8, 0, 8}), body);
  check(hop && !two && drop3 && !drop5 && up && !down,
        fmt("navigation: the stand graph hops one block (%d) never two (%d), drops 3 (%d) never 5 (%d); can it get there: up the stairs %d, off the 5-high pillar %d", hop, two, drop3, drop5, up, down));
  m.live.clear();
  g.player.position = at({7, 4, 5}) + glm::vec3(0, 0.05f, 0), g.player.velocity = glm::vec3(0);
  w = m.spawn("walker", at({-1, 0, 5}));
  for (t = 0; t < 60 * 20 && !(w->p.y > f.y + 3.9f && flat(w->p, g.player.position) < 2.0f); t++) step(g, 1.0f / 60);
  check(w->p.y > f.y + 3.9f, fmt("navigation: the walker climbs the one-block stairs onto the platform 4 high in %.1f s (feet %.1f over the ground)", t / 60.0f, w->p.y - f.y));
  // the level changed: a wall across a path in use makes the path again round it
  m.live.clear();
  g.player.position = at({10, 0, 12}), g.player.velocity = glm::vec3(0);
  w = m.spawn("walker", at({-2, 0, 12}));
  for (int i = 0; i < 30; i++) step(g, 1.0f / 60);
  int asked = w->route.seen, seen0 = m.nav.changes;
  for (int z = 10; z <= 14; z++) put({4, 0, z}, 3);
  for (int i = 0; i < 30; i++) step(g, 1.0f / 60);
  bool through = false;
  for (auto& q : w->route.pts) through |= v.solid(floor3(q + glm::vec3(0, 0.1f, 0)));
  for (t = 0; t < 60 * 25 && flat(w->p, g.player.position) > 1.5f; t++) step(g, 1.0f / 60);
  check(m.nav.changes > seen0 && w->route.seen > asked && !through && flat(w->p, g.player.position) <= 1.5f,
        fmt("navigation: blocks placed across its path (Nav::changed from Voxel::edited, %d changes) make the path again round them; it arrives in %.1f s", m.nav.changes - seen0, t / 60.0f));
  // a pack of eight spreads round the player instead of merging
  m.live.clear();
  g.player.position = at({0, 0, 10}), g.player.velocity = glm::vec3(0);
  for (int i = 0; i < 8; i++) m.spawn("walker", at({-8, 0, 10}) + glm::vec3(0.1f * (i % 3), 0, 0.1f * (i / 3)));
  for (int i = 0; i < 60 * 8; i++) step(g, 1.0f / 60);
  float closest = 1e9f;
  std::set<int> sides;
  for (size_t i = 0; i < m.live.size(); i++) {
    glm::vec3 d = m.live[i]->p - g.player.position;
    sides.insert((int)floorf((atan2f(d.z, d.x) + 3.1416f) / (3.1416f / 4)));
    for (size_t j = i + 1; j < m.live.size(); j++) closest = std::min(closest, flat(m.live[i]->p, m.live[j]->p));
  }
  float r = json_get(m.kinds["walker"]->k, "r", 0.3).get<float>();
  check(m.live.size() == 8 && closest >= 0.8f * 2 * r && sides.size() >= 4,
        fmt("navigation: a pack of eight spreads out (the nearest two %.2f m apart, at least %.2f) round the player on %zu of 8 sides", closest, 0.8f * 2 * r, sides.size()));
  // twelve asking in the same step are answered over several steps within the budget
  m.live.clear();
  int most = 0, steps = 0;
  double slowest = 0;
  std::vector<int> ids;
  for (int i = 0; i < 12; i++) ids.push_back(m.nav.ask(at({-12 + i * 2, 0, 3}), at({0, 0, -7}), body)); // all into the U from its closed side
  for (; steps < 200 && std::any_of(ids.begin(), ids.end(), [&](int id) { return !m.nav.done(id); }); steps++) {
    auto t0 = std::chrono::steady_clock::now();
    m.nav.step();
    slowest = std::max(slowest, std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count());
    most = std::max(most, m.nav.spent);
  }
  int whole = 0;
  for (int id : ids) whole += m.nav.take(id).state == 1;
  check(steps > 1 && most <= m.nav.cfg.budget && whole >= 10,
        fmt("navigation: twelve requests in one step are answered over %d steps, at most %d expansions a step (budget %d), slowest step %.2f ms; %d reach", steps, most, m.nav.cfg.budget, slowest, whole));
  // no way at all: a goal shut in a stone box is never reached; the search stops at its node cap
  for (int dx = -1; dx <= 1; dx++)
    for (int dz = -1; dz <= 1; dz++)
      if (dx || dz) put({10 + dx, 0, 10 + dz}, 3);
  put({10, 2, 10}, 1);
  bool shut = !m.nav.reach(at({0, 0, 0}), at({10, 0, 10}), body);
  g.player.position = at({10, 0, 10}), g.player.velocity = glm::vec3(0);
  w = m.spawn("walker", at({8, 0, 13}));
  for (int i = 0; i < 60 * 3; i++) step(g, 1.0f / 60);
  check(shut && w->route.state != 1, fmt("navigation: \"can I get there at all\" says no for a goal shut in stone (route state %d: only as near as it can)", w->route.state));
  g.free_all();
}

static void movers() {
  auto run = block_world(json::object());
  Game& g = run->g;
  Mobs& m = g.box->mobs;
  Voxel& v = g.box->vox;
  glm::ivec3 f = run->f;
  auto at = [&](glm::ivec3 c) { return glm::vec3(f + c) + glm::vec3(0.5f, 0, 0.5f); };
  auto ring = [&](int id, bool roof) {
    for (int dx = -2; dx <= 2; dx++)
      for (int dz = -2; dz <= 2; dz++) {
        if (std::max(abs(dx), abs(dz)) == 2)
          for (int y = 0; y < 3; y++) v.set_block(f + glm::ivec3(dx, y, dz), id);
        if (roof) v.set_block(f + glm::ivec3(dx, 3, dz), id);
      }
  };
  kind(m, "walker", {{"paths", true}});
  kind(m, "flyer", {{"paths", true}, {"moves", "fly"}});
  kind(m, "digger", {{"paths", true}, {"moves", "burrow"}});
  kind(m, "fish", {{"paths", true}, {"moves", "swim"}, {"h", 0.8}});
  ring(v.ids["stone"], false);
  glm::vec3 me = g.player.position;
  bool walk_no = !m.nav.reach(at({0, 0, -6}), me, Nav::body_of(*m.spawn("walker", at({0, 0, -6}))));
  m.live.clear();
  MobP c = m.spawn("flyer", at({0, 0, -6}));
  bool solid = false;
  int t = 0;
  float high = 0;
  for (; t < 60 * 20 && flat(c->p, me) > 1.2f; t++) step(g, 1.0f / 60), solid |= v.solid(floor3(c->p + glm::vec3(0, 0.05f, 0))), high = std::max(high, c->p.y - f.y);
  check(walk_no && flat(c->p, me) <= 1.2f && !solid && high >= 2.9f,
        fmt("navigation movers: a flyer goes over a 3-high ring wall no walker can pass (up to %.1f m) to the player in %.1f s, never inside a block", high, t / 60.0f));
  m.live.clear();
  ring(v.ids["dirt"], true);
  bool fly_no = !m.nav.reach(at({0, 0, -6}), me, {0.3f, 1.9f, NAV_FLY});
  c = m.spawn("digger", at({0, 0, -6}));
  bool stone_hit = false;
  for (t = 0; t < 60 * 25 && flat(c->p, me) > 1.2f; t++) {
    step(g, 1.0f / 60);
    int id = v.get_block(floor3(c->p + glm::vec3(0, 0.05f, 0)));
    stone_hit |= id == v.ids["stone"];
  }
  check(fly_no && flat(c->p, me) <= 1.2f && !stone_hit, fmt("navigation movers: a burrower digs through a shut dirt box (no flyer can enter) to the player in %.1f s, never through stone", t / 60.0f));
  m.live.clear();
  for (int x = 6; x <= 10; x++)
    for (int z = -2; z <= 2; z++)
      for (int y = -2; y <= -1; y++) v.set_block(f + glm::ivec3(x, y, z), v.ids["water"]);
  g.player.position = at({0, 0, 6}), g.player.velocity = glm::vec3(0);
  c = m.spawn("fish", at({9, -2, 0}));
  float d0 = flat(c->p, g.player.position);
  bool dry = false;
  for (t = 0; t < 60 * 6; t++) {
    step(g, 1.0f / 60);
    dry |= v.get_block(floor3(c->p + glm::vec3(0, 0.05f, 0))) != v.ids["water"];
  }
  check(!dry && flat(c->p, g.player.position) < d0 - 1.5f && c->route.state == 2,
        fmt("navigation movers: a swimmer chases the player on land as far as its pool goes (%.1f -> %.1f m) and never leaves the water", d0, flat(c->p, g.player.position)));
  g.free_all();
}

// The walking sim: a fixed level with a thick U-shaped wall between the player and a creature.
static json level(const json& tmpl, const json& nav, bool bot) {
  json rec = {{"title", "NAV CHECK"}, {"prompt", "navigation check"}, {"genre", "Walking sim"}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]}, {"start", {0, 0.1, 0}}, {"goal", {0, 0, 18}},
              {"items", {{{"p", {0, -0.25, 0}}, {"s", {40, 0.5, 40}}, {"c", "#556655"}}, {{"p", {0, 1, -5}}, {"s", {7, 2, 2.5}}, {"c", "#888888"}},
                         {{"p", {-3.25, 1, -8.75}}, {"s", {0.5, 2, 5}}, {"c", "#888888"}}, {{"p", {3.25, 1, -8.75}}, {"s", {0.5, 2, 5}}, {"c", "#888888"}}}},
              {"combat", {{"health", 20}, {"hit", {{"damage", 5}, {"reach", 2.2}, {"every", 0.45}}}, {"place", {{{"kind", "zombie"}, {"at", {0, 0.1, -9}}}}}}}};
  if (!nav.is_null()) rec["nav"] = nav;
  if (bot) rec["achievements"] = {{{"id", "slayer"}, {"name", "Slayer"}, {"at", "/killed"}, {"n", 1}, {"plan", "fight the creature wherever it is"}}};
  return rec;
}

static void play(Game& g, GodotRng& rng, const json& rec, bool ai) {
  quiet(g, rng);
  g.ready();
  g.ai = ai;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, 1.0f / 60);
  if (!ai) g.menu_choose(0);
}

static void walking_sim(const json& tmpl) {
  GodotRng rng(13);
  {
    Game g;
    play(g, rng, level(tmpl, {{"kinds", {"zombie"}}}, false), false);
    Arena& a = *g.arena;
    MobP z = a.mobs.live.empty() ? nullptr : a.mobs.live[0];
    int t = 0;
    bool inside = false;
    for (; z && t < 60 * 25 && glm::distance(z->p, g.player.position) > 2.5f; t++) step(g, 1.0f / 60), inside |= a.hits(z->p, 0.05f, 0.5f);
    check(z && glm::distance(z->p, g.player.position) <= 2.5f && !inside,
          fmt("navigation (walking sim): a dusk walker with paths goes round a thick U-shaped wall on the fixed level to the player in %.1f s, never inside a wall", t / 60.0f));
    Nav& n = a.mobs.nav;
    std::vector<int> ids;
    for (int i = 0; i < 12; i++) ids.push_back(n.ask(glm::vec3(-6 + i, 0, 2), glm::vec3(0, 0, -9), {0.3f, 1.7f, NAV_WALK}));
    int steps = 0, most = 0, whole = 0;
    double slowest = 0;
    for (; steps < 200 && std::any_of(ids.begin(), ids.end(), [&](int id) { return !n.done(id); }); steps++) {
      auto t0 = std::chrono::steady_clock::now();
      n.step();
      slowest = std::max(slowest, std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count()), most = std::max(most, n.spent);
    }
    for (int id : ids) whole += n.take(id).state == 1;
    check(steps > 1 && most <= n.cfg.budget && whole == 12,
          fmt("navigation (walking sim): twelve requests into the U answered over %d steps, at most %d expansions a step, slowest step %.2f ms; %d reach", steps, most, slowest, whole));
    g.free_all();
  }
  bool earned_with = false, earned_without = false;
  std::string said;
  for (bool with : {true, false}) { // the auto-player hunts a dusk walker stuck behind the wall: with "nav" it walks round
    Game g;
    play(g, rng, level(tmpl, with ? json{{"kinds", json::array()}} : json(), true), true);
    json earned = json::array();
    double now = 0;
    sim_achievements(g, earned, now);
    for (int f = 0; f < 60 * 45 && earned.empty(); f++) {
      step(g, 1.0f / 60), now = f / 60.0;
      if (with && g.state == "play" && f % 30 == 0 && g.plan().find("on a path") != std::string::npos) said = g.plan();
    }
    (with ? earned_with : earned_without) = earned.size() == 1;
    g.free_all();
  }
  check(earned_with && !earned_without && said.find("Goal: Slayer") == 0,
        fmt("navigation (walking sim): the auto-player walks round the wall on a path to the dusk walker and earns \"Slayer\" (/killed); without \"nav\" it does not (plan: %s)", said.c_str()));
}

void nav_checks(const json& tmpl) {
  walkers();
  movers();
  walking_sim(tmpl);
}
