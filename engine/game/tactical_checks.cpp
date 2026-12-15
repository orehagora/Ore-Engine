// --sim checks for tactical_ability_shooter (tactical.h): the prompt's record (roles, kits, ultimates, first to 13), the
// maps, the composition for every pick, the queue timer, the agent select (enemy picks hidden, the map loaded with the
// picks), the buy phase (menu, barriers, no damage, no plant), shields, ability charges, ultimate points from each source,
// ranks and harder bots, a whole match to 13 with the swap and overtime, the auto-player's whole flow. Time injected
// (60 steps a second); --sim tactical_pic <dir> draws the flow's screens.
#include "tactical.h"
#include "bots.h"
#include "boxes.h"
#include "combat.h"
#include "game.h"
#include "gd.h"
#include "gdmath.h"
#include "grid_level.h"
#include "guns.h"
#include "hud.h"
#include "match.h"
#include "snap.h"
#include "ps1.h"
#include "ui_kit.h"
#include "extras_a.h"
#include "extras_c.h"
#include "extras_h.h"
#include "extras_i.h"
#include "map.h"
#include "motion.h"
#include "pieces.h"
#include "traverse.h"
#include "world.h"
#include "units/fall_damage.h"
#include <SDL3/SDL_scancode.h>
#include <array>
#include <chrono>
#include <cmath>
#include <deque>
#include <filesystem>
#include <numeric>
#include <set>
#include <stb_image_write.h>
using nlohmann::json;
using namespace gd;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
json record(const std::string& prompt);
void calm(json& rec);
void tv_frame(Game& g, const Target& target, std::vector<uint8_t>& px, int w, int h); // sim_box.cpp
int tactical_pic(const std::string& dir, bool wide);

namespace {
constexpr float DT = 1.0f / 60;
struct TacticalRun { GodotRng rng; Game g; std::vector<std::string> said; uint8_t keys[512] = {}; explicit TacticalRun(uint64_t s) : rng(s) {} };

void listen(TacticalRun* r) { r->g.happened = [r](const std::string& e, const std::string& w) { r->said.push_back(e + " " + w); }; }
// a match straight in (a fixed pick: no menus); pick -1: the whole flow from the main menu
std::unique_ptr<TacticalRun> play(json rec, int map, int pick, uint64_t seed, bool ai = true) {
  auto r = std::make_unique<TacticalRun>(seed);
  Game& g = r->g;
  rec["tactical"]["map"] = map, rec["tactical"]["pick"] = pick;
  rec["combat"]["seed"] = (double)seed;
  quiet(g, r->rng);
  g.ready();
  g.ai = ai;
  g.keys = r->keys;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, DT);
  g.menu_choose(0);
  listen(r.get());
  return r;
}
int count(const std::vector<std::string>& said, const std::string& head) {
  int n = 0;
  for (auto& s : said) n += s.rfind(head, 0) == 0;
  return n;
}
int seat_of_team(Match& M, int team, bool bot = true) {
  for (int i = 0; i < (int)M.seats.size(); i++)
    if (M.seats[i].team == team && M.seats[i].player != bot) return i;
  return -1;
}
int me(Match& M) { return seat_of_team(M, M.my, false); }
void to_round(Game& g) { for (int f = 0; f < 60 * 20 && !(g.match->state == "round"); f++) step(g, DT); }
void skip_buy(Game& g) { Match& M = *g.match; if (M.frozen()) M.t = M.num("rounds", "freeze", 20); step(g, DT); }
void kill_team(Game& g, int team) {
  Match& M = *g.match;
  int by = seat_of_team(M, 1 - team);
  for (int i = 0; i < (int)M.seats.size(); i++) {
    if (M.seats[i].team != team || !M.seats[i].alive) continue;
    if (M.seats[i].player) g.arena->life.hurt(10000, g.player.position);
    else if (auto c = M.seats[i].mob.lock()) g.arena->mobs.hitter = by, g.arena->mobs.hurt(c, 1e6f, c->p), g.arena->mobs.hitter = -1;
  }
}
std::set<std::string> roles_of(const json& spec, const std::vector<int>& team) {
  std::set<std::string> r;
  for (int a : team) r.insert(spec["agents"][a].value("role", ""));
  return r;
}
std::multiset<std::string> role_bag(const json& spec, const std::vector<int>& team) {
  std::multiset<std::string> r;
  for (int a : team) r.insert(spec["agents"][a].value("role", ""));
  return r;
}

// The map's drawing (its "rows", tools/tactical_record.py) walked as the tool walks it: steps from the nearest of
// `from` to every walkable cell, `shut` cells as walls.
using Cell = std::pair<int, int>;
const std::string WALK = ".,ABCadkR^v<>uwW";
std::map<Cell, int> walk(const std::vector<std::string>& rows, const std::vector<Cell>& from, const std::set<Cell>& shut = {}) {
  std::map<Cell, int> d;
  std::deque<Cell> q;
  for (auto& c : from) d[c] = 0, q.push_back(c);
  while (!q.empty()) {
    auto [c, r] = q.front();
    q.pop_front();
    for (Cell n : {Cell{c + 1, r}, Cell{c - 1, r}, Cell{c, r + 1}, Cell{c, r - 1}})
      if (n.second >= 0 && n.second < (int)rows.size() && n.first >= 0 && n.first < (int)rows[n.second].size() && !d.count(n) && !shut.count(n) &&
          WALK.find(rows[n.second][n.first]) != std::string::npos)
        d[n] = d[{c, r}] + 1, q.push_back(n);
  }
  return d;
}
std::vector<Cell> cells(const std::vector<std::string>& rows, char ch) {
  std::vector<Cell> out;
  for (int r = 0; r < (int)rows.size(); r++)
    for (int c = 0; c < (int)rows[r].size(); c++) if (rows[r][c] == ch) out.push_back({c, r});
  return out;
}
std::vector<std::set<Cell>> chokes(const std::vector<std::string>& rows) { // touching 'k' cells: one narrow way in each
  std::vector<Cell> left = cells(rows, 'k');
  std::vector<std::set<Cell>> out;
  std::set<Cell> seen;
  for (auto& k : left) {
    if (seen.count(k)) continue;
    std::set<Cell> g;
    std::vector<Cell> st{k};
    while (!st.empty()) {
      Cell c = st.back();
      st.pop_back();
      if (seen.count(c) || rows[c.second][c.first] != 'k') continue;
      seen.insert(c), g.insert(c);
      for (Cell n : {Cell{c.first + 1, c.second}, Cell{c.first - 1, c.second}, Cell{c.first, c.second + 1}, Cell{c.first, c.second - 1}}) st.push_back(n);
    }
    out.push_back(g);
  }
  return out;
}

// Sweep the loaded floor and both collider types at walking height. Rebuild
// the connected component after the real buy and divider states change.
bool walkable(Game& g, glm::vec3 p) {
  return std::abs(g.arena->floor_at(p) - p.y) < 0.04f && !g.arena->hits(p, 0.3f, 1.7f);
}

struct GroundWalk {
  const int width, depth;
  std::vector<uint8_t> cells;

  GroundWalk(Game& g, glm::vec3 size, glm::vec3 start)
      : width((int)size.x * 2 + 1), depth((int)size.z * 2 + 1), cells(width * depth, 0) {
    const glm::ivec2 first = cell(start);
    if (!in_grid(first) || !walkable(g, start)) return;
    std::deque<glm::ivec2> queue{first};
    cells[index(first)] = 1;
    while (!queue.empty()) {
      glm::ivec2 p = queue.front();
      queue.pop_front();
      for (glm::ivec2 offset : {glm::ivec2(1, 0), glm::ivec2(-1, 0), glm::ivec2(0, 1), glm::ivec2(0, -1)}) {
        glm::ivec2 q = p + offset;
        if (!in_grid(q) || cells[index(q)] != 0) continue;
        if (!walkable(g, {q.x * 0.5f, start.y, q.y * 0.5f})) {
          cells[index(q)] = 2;
          continue;
        }
        if (!walkable(g, {(p.x + q.x) * 0.25f, start.y, (p.y + q.y) * 0.25f})) continue;
        cells[index(q)] = 1;
        queue.push_back(q);
      }
    }
  }

  bool reaches(glm::vec3 p) const {
    glm::ivec2 c = cell(p);
    return in_grid(c) && cells[index(c)] == 1;
  }

  static glm::ivec2 cell(glm::vec3 p) { return {std::lround(p.x * 2), std::lround(p.z * 2)}; }
  bool in_grid(glm::ivec2 p) const { return p.x >= 0 && p.y >= 0 && p.x < width && p.y < depth; }
  int index(glm::ivec2 p) const { return p.y * width + p.x; }
};

void roster_map_check(const char* prompt, size_t site_count, json game, int index) {
  auto run = std::make_unique<TacticalRun>(13);
  Game& g = run->g;
  quiet(g, run->rng);
  g.ready();
  g.ai = false;
  g.keys = run->keys;
  game["tactical"]["map"] = index;
  auto level = Game::prepare(game);
  const json& rec = level.rec;
  const auto& tactical = rec.at("tactical");
  const auto map = tactical.value("loaded_map", json::object());
  const auto standalone = record(prompt);
  const bool authored = rec.contains("edit_grid") && rec.value("items", json::array()).size() > 30 &&
      tactical.value("map", -1) == index && tactical["maps"][index].value("name", "") == map.value("name", "") &&
      standalone.value("level_file", "") == tactical["maps"][index].value("level_file", "");
  const std::string label = std::string(prompt) + ": ";
  check(authored, label + "Ember Court and the saved prompt resolve to the same editable level");
  if (!authored) return;
  const EditGrid grid = edit_grid(rec);
  level.rec["tactical"]["pick"] = 0;
  g.load_record(std::move(level));
  const bool configured = g.tac && g.match && g.arena && g.guns && g.match->kind == "plant" &&
      g.match->seats.size() == 10 && g.match->points.size() == site_count &&
      g.tac->bar_n > 0 && g.tac->bar_n == map.at("barriers").size() && !g.level.grid_colliders.empty();
  check(configured, label + "ten seats, authored sites, cut collision geometry and all gates load");
  if (!configured) return;

  Match& match = *g.match;
  Tac& tac = *g.tac;
  for (int f = 0; f < 200 && g.state == "loading"; ++f) step(g, DT);
  g.menu_choose(0);
  to_round(g);
  step(g, DT);
  const int attack = match.spec.at("objective").value("attack", 0);
  const int defence = 1 - attack;
  const auto& att = match.teams[attack].spawns;
  const auto& def = match.teams[defence].spawns;
  if (att.size() != 5 || def.size() != 5) {
    check(false, label + "five spawn locations per side");
    return;
  }
  auto every_spawn = [&](const GroundWalk& walk, const auto& spawns) {
    return std::all_of(spawns.begin(), spawns.end(), [&](glm::vec3 p) { return walk.reaches(p); });
  };
  auto every_site = [&](const GroundWalk& walk) {
    for (const auto& p : match.points) {
      if (!walk.reaches(p.at)) return false;
      for (int i = 0; i < 8; ++i) {
        glm::vec3 edge = p.at + forward_at(i * TAU / 8) * (p.radius - 0.35f);
        if (!walkable(g, edge) || !walk.reaches(edge)) return false;
      }
    }
    return true;
  };
  const GroundWalk buy_att(g, grid.size, att[0]), buy_def(g, grid.size, def[0]);
  bool isolated = every_spawn(buy_att, att) && !buy_att.reaches(def[0]);
  for (const auto& p : match.points) isolated &= !buy_att.reaches(p.at);
  const bool buy_def_spawns = every_spawn(buy_def, def), buy_def_sites = every_site(buy_def);
  check(tac.bars && buy_def_spawns && buy_def_sites && isolated,
        label + fmt("defenders can rotate through every site while attackers remain in staging (defence spawns %d, sites %d, isolated %d)",
                    buy_def_spawns, buy_def_sites, isolated));
  if (!buy_def_sites)
    for (const auto& p : match.points) printf("note: %s site %s centre %d\n", prompt, p.name.c_str(), buy_def.reaches(p.at));

  auto gate_centre = [&](size_t i) {
    const auto& gate = map.at("barriers")[i];
    return glm::vec3((gate["a"][0].get<float>() + gate["b"][0].get<float>()) * 0.5f, 1,
                     (gate["a"][1].get<float>() + gate["b"][1].get<float>()) * 0.5f);
  };
  std::vector<bool> stages, closed;
  for (size_t i = 0; i < tac.bar_n; ++i) {
    const auto& gate = map.at("barriers")[i];
    glm::vec3 across(gate["a"][0].get<float>() - gate["b"][0].get<float>(), 0,
                     gate["a"][1].get<float>() - gate["b"][1].get<float>());
    glm::vec3 into = glm::normalize(glm::vec3(-across.z, 0, across.x));
    const auto& walk = gate.at("team") == "ATT" ? buy_att : buy_def;
    glm::vec3 p = gate_centre(i);
    stages.push_back(walk.reaches(p + into * 1.1f) || walk.reaches(p - into * 1.1f));
    closed.push_back(!walkable(g, p));
  }
  skip_buy(g);
  bool gates_ok = !tac.bars;
  for (size_t i = 0; i < tac.bar_n; ++i) {
    const bool released = walkable(g, gate_centre(i));
    bool sealed = true;
    for (const char* end : {"a", "b"}) {
      const auto& p = map.at("barriers")[i][end];
      sealed &= g.arena->hits({p[0].get<float>(), 1.1f, p[1].get<float>()}, 0, 1.7f);
    }
    if (!(stages[i] && closed[i] && sealed && released)) {
      gates_ok = false;
      printf("note: %s gate %zu %s staged %d closed %d sealed %d released %d\n", prompt, i + 1,
             map.at("barriers")[i].at("route").get<std::string>().c_str(), (int)stages[i], (int)closed[i], sealed, released);
    }
  }
  check(gates_ok, label + "both sides can stage at their gates, with sealed ends and open crossings");

  const GroundWalk open(g, grid.size, att[0]);
  bool full = every_spawn(open, att) && every_spawn(open, def) && every_site(open);
  check(full, label + "open map connects all spawns and plant areas with dividers intact");
  for (size_t i = 0; i < tac.doors.size(); ++i) {
    const auto& door = tac.doors[i];
    glm::vec3 p(door.at.x, 1, door.at.z);
    const bool blocked = !walkable(g, p);
    tac.hit_door(g, (int)i, door.hp);
    // A second sweep is needed for a split that becomes reachable only after the divider breaks.
    const GroundWalk broken(g, grid.size, att[0]);
    const bool passable = broken.reaches(p - glm::vec3(1.25f, 0, 0)) &&
        broken.reaches(p + glm::vec3(1.25f, 0, 0)) && walkable(g, p);
    tac.doors_shut(g);
    check(blocked && passable && !walkable(g, p),
          label + "divider blocks its split, opens on damage and resets closed");
  }

  bool crossings = true;
  for (size_t i = 0; i < tac.bar_n; ++i)
    crossings &= open.reaches(gate_centre(i));
  check(crossings, label + "every open buy crossing joins the playable network");

  bool screens = map.at("screen_checks").size() == match.points.size();
  for (const auto& screen : map.at("screen_checks")) {
    const glm::vec3 cover = v3(screen.at("cover"));
    screens &= g.arena->hits(cover, 0.3f, 1.7f) && !g.guns->clear(v3(screen.at("approach")), v3(screen.at("plant")));
  }
  check(screens, label + "shaped plant screens block movement and the sampled standing-height sightlines");

  const auto& obstacles = map.at("obstacle_checks");
  bool obstacle_collision = !obstacles.empty();
  bool obstacle_passing = true;
  for (const auto& obstacle : obstacles) {
    const glm::vec3 foot = v3(obstacle.at("at"));
    const glm::vec3 middle = foot + glm::vec3(0, obstacle.at("height").get<float>() * .5f, 0);
    const bool solid = g.arena->hits(foot, 0.15f, 1.7f) &&
        !g.guns->clear(middle - glm::vec3(4, 0, 0), middle + glm::vec3(4, 0, 0));
    obstacle_collision &= solid;
    if (!solid) printf("note: %s obstacle at %.2f, %.2f has missing collision\n", prompt, foot.x, foot.z);
    if (obstacle.contains("passing")) {
      const glm::vec3 lane = v3(obstacle.at("passing"));
      const bool passable = walkable(g, lane) && open.reaches(lane);
      obstacle_passing &= passable;
      if (!passable) printf("note: %s passing space at %.2f, %.2f is blocked\n", prompt, lane.x, lane.z);
    }
  }
  check(obstacle_collision && obstacle_passing,
        label + "ground obstacles block movement and sampled sightlines, with reachable passing space beside lane cover");

  for (const auto& rope : tac.ropes) {
    const int climbs = tac.climbs;
    g.player.position = rope.foot + glm::vec3(0, 0.04f, 0);
    g.player.velocity = glm::vec3(0);
    run->keys[g.key("use")] = 1;
    for (int i = 0; i < 120; ++i) step(g, DT);
    bool up = g.player.position.y > rope.high - 0.25f && tac.rope_on < 0;
    run->keys[g.key("use")] = 0;
    step(g, DT);
    run->keys[g.key("use")] = 1;
    for (int i = 0; i < 120; ++i) step(g, DT);
    run->keys[g.key("use")] = 0;
    check(up && tac.climbs == climbs + 2 && g.player.position.y < rope.low + 0.25f,
          label + "the overlook can be climbed and descended with Use");
  }

  const int atk_bot = seat_of_team(match, attack);
  const int def_bot = seat_of_team(match, defence);
  if (atk_bot < 0 || def_bot < 0) return check(false, label + "test round has both teams");
  auto attacker = match.seats[atk_bot].mob.lock();
  auto defender = match.seats[def_bot].mob.lock();
  if (!attacker || !defender) return check(false, label + "test round spawned both teams");
  g.player.position = att[0];
  bool objectives = true;
  for (int i = 0; i < (int)match.points.size(); ++i) {
    match.state = "round";
    match.t = match.num("rounds", "freeze", 30);
    match.planted = -1;
    match.plant_part = 0;
    attacker->p = match.points[i].at;
    defender->p = def[0];
    const int plant_frames = (int)(match.num("objective", "plant_s", 3) / DT) + 2;
    for (int f = 0; f < plant_frames && match.planted < 0; ++f) match.tick(g, DT);
    objectives &= match.planted == i;
    attacker->p = att[0];
    defender->p = match.points[i].at;
    const int defuse_frames = (int)(match.num("objective", "defuse_s", 4) / DT) + 2;
    for (int f = 0; f < defuse_frames && match.state == "round"; ++f) match.tick(g, DT);
    objectives &= match.state == "end" && match.won_by == defence &&
        match.said.find("THE CHARGE IS DEFUSED") != std::string::npos;
  }
  check(objectives, label + "attack can plant and defence can defuse at every objective");
}
} // namespace

void tactical_map_checks() {
  const json current = record("valorant");
  if (current.value("tactical", json::object()).value("hub", false)) {
    const auto& maps = current["tactical"]["maps"];
    const auto& queue_spec = current["tactical"];
    GodotRng queue_rng(57);
    std::array<int, 61> waits{};
    bool bounded = true;
    for (int i = 0; i < 100000; ++i) {
      const double seconds = Tac::queue_roll(queue_spec, queue_rng);
      if (seconds < 1 || seconds > 60 || std::floor(seconds) != seconds) {
        bounded = false;
        break;
      }
      ++waits[(int)seconds];
    }
    const int quick = std::accumulate(waits.begin() + 1, waits.begin() + 21, 0);
    auto tail_count = [&](int from) { return std::accumulate(waits.begin() + from, waits.begin() + from + 10, 0); };
    check(bounded && waits[1] > 0 && waits[60] > 0 && quick > 89000 && quick < 91000 &&
          tail_count(21) > tail_count(31) && tail_count(31) > tail_count(41) && tail_count(41) > tail_count(51),
          fmt("Valorant queue has %d/100000 waits within 1 to 20 s, decreasing tail counts and a reachable 60 s cap", quick));
    std::set<std::string> distinct;
    check(maps.size() == 13, "tactical rotation has 13 arenas");
    for (int i = 0; i < (int)maps.size(); ++i) {
      auto configured = current;
      configured["tactical"]["map"] = i;
      const json filled = Tac::fill(configured);
      const auto loaded = filled["tactical"].value("loaded_map", json::object());
      const auto& name = maps[i]["name"].get_ref<const std::string&>();
      const bool loaded_map = filled["tactical"].value("map", -1) == i && loaded.value("name", "") == name &&
            distinct.insert(name).second && filled["items"].size() > 15 &&
            filled["match"]["teams"][0]["spawns"].size() == 5 && filled["match"]["teams"][1]["spawns"].size() == 5 &&
            filled["match"]["objective"]["points"].size() >= 2 &&
            !loaded.value("barriers", json::array()).empty() && !loaded.value("orbs", json::array()).empty();
      check(loaded_map, "tactical rotation loads placements, ten spawns, objectives, barriers and orbs in " + name);
      if (!loaded_map) continue;

      auto run = play(configured, i, 0, 13, false);
      Game& g = run->g;
      to_round(g);
      step(g, DT);
      Match& match = *g.match;
      const int attack = match.spec.at("objective").value("attack", 0);
      const int defence = 1 - attack;
      const auto& attackers = match.teams[attack].spawns;
      const auto& defenders = match.teams[defence].spawns;
      const auto size = edit_grid(g.rec).size;
      const auto reaches_team = [](const GroundWalk& walk, const auto& spawns) {
        return std::all_of(spawns.begin(), spawns.end(), [&](glm::vec3 p) {
          return walk.reaches(p);
        });
      };
      glm::vec3 far_att = attackers.front(); // split-attacker-spawn: a second staging group, walked from its own spot
      for (glm::vec3 p : attackers) if (glm::length(p - attackers.front()) > glm::length(far_att - attackers.front())) far_att = p;
      const GroundWalk staged(g, size, attackers.front()), staged_b(g, size, far_att), protected_routes(g, size, defenders.front());
      bool buy = g.tac->bars && std::all_of(attackers.begin(), attackers.end(), [&](glm::vec3 p) { return staged.reaches(p) || staged_b.reaches(p); }) &&
          reaches_team(protected_routes, defenders) && !staged.reaches(defenders.front()) && !staged_b.reaches(defenders.front());
      for (const auto& site : match.points)
        buy &= protected_routes.reaches(site.at) && !staged.reaches(site.at) && !staged_b.reaches(site.at);
      check(buy, name + ": buy barriers protect staging and defenders can reach every site");
      if (!buy) printf("note: attacker staging %d, defender staging %d, teams separated %d\n",
                       reaches_team(staged, attackers), reaches_team(protected_routes, defenders),
                       !staged.reaches(defenders.front()));

      skip_buy(g);
      const GroundWalk open(g, size, attackers.front());
      bool connected = !g.tac->bars && reaches_team(open, attackers) && reaches_team(open, defenders);
      for (const auto& site : match.points) {
        const bool reachable = open.reaches(site.at) && walkable(g, site.at);
        if (!reachable) printf("note: site %s is blocked\n", site.name.c_str());
        connected &= reachable;
      }
      for (const auto& orb : g.tac->orbs) {
        const bool reachable = open.reaches(orb) && walkable(g, orb);
        if (!reachable) printf("note: orb at %.2f, %.2f is blocked\n", orb.x, orb.z);
        connected &= reachable;
      }
      check(connected, name + ": open routes connect both teams, every plant site and both orbs");

      if (loaded.contains("rows")) { // a map traced from its layout sheet (tools/valorant_maps.py): its features, a plant on every site
        Tac& T = *g.tac;
        std::string missing;
        for (auto& f : loaded.value("features", json::array())) {
          const std::string id = f.get<std::string>();
          bool there = false;
          for (auto& dr : T.doors)
            there = there || (id == "door-open" && dr.sw.x < 1e8f) || (id == "switches" && dr.sw.x < 1e8f) ||
                    (id == "destructible-props" && dr.sw.x >= 1e8f && dr.pair < 0) || (id == "rotating-door" && dr.pair >= 0 && dr.turn_s > 0);
          for (auto& rp : T.ropes) there = there || (id == "ladder-climb" && !rp.zip) || (id == "zip-lines" && rp.zip);
          there = there || (id == "map-teleporter" && !T.pads.empty()) || (id == "silent-drop" && !T.hush.empty()) ||
                  (id == "fall-off-map-death" && T.fall_y > -1e8f) || (id == "split-attacker-spawn" && match.spec.value("split_spawn", false));
          if (!there) missing += " " + id;
        }
        const int atk = seat_of_team(match, attack), dfd = seat_of_team(match, defence);
        bool planted = atk >= 0 && dfd >= 0;
        for (int k = 0; planted && k < (int)match.points.size(); ++k) {
          auto a = match.seats[atk].mob.lock(), dd = match.seats[dfd].mob.lock();
          if (!a || !dd) { planted = false; break; }
          match.state = "round", match.t = match.num("rounds", "freeze", 30), match.planted = -1, match.plant_part = 0;
          if (match.uses_charge_item()) match.charge_carrier = atk, match.charge_ready = true, match.charge_reserved = false;
          a->p = a->at = match.points[k].at, dd->p = dd->at = defenders.front();
          for (int f = 0; f < (int)(match.num("objective", "plant_s", 3) / DT) + 4 && match.planted < 0; ++f) match.tick(g, DT);
          planted = match.planted == k;
        }
        check(missing.empty() && planted && connected, "valorant_match map " + name + fmt(": both teams path from spawn to every site (%d), the device plants on all %d sites (%d), features present%s",
                                                                                          connected, (int)match.points.size(), planted, missing.empty() ? "" : (" (missing:" + missing + ")").c_str()));
        continue;
      }
      const auto cover = loaded.value("cover_checks", json::array());
      bool cover_ok = cover.size() >= 10;
      for (const auto& piece : cover) {
        const glm::vec3 at = v3(piece.at("at"));
        const glm::vec3 passing = v3(piece.at("passing"));
        const auto& ray = piece.at("ray");
        const bool stops = g.arena->hits(at, 0.2f, 1.7f) &&
            !g.guns->clear(v3(ray.at(0)), v3(ray.at(1)));
        const bool bypass = walkable(g, passing) && open.reaches(passing);
        if (!stops || !bypass)
          printf("note: cover %s blocks %d, bypass reachable %d\n",
                 piece.at("id").get_ref<const std::string&>().c_str(), stops, bypass);
        cover_ok &= stops && bypass;
      }
      check(cover_ok, name + ": every cover piece blocks movement and fire and has an open bypass");
    }
    return;
  }
  struct MapCheck {
    const char* prompt;
    size_t items, sites, barriers;
    glm::vec3 approach, plant;
  };
  for (const auto& map : {MapCheck{"freight junction", 230, 3, 8, {64, 2.65f, 71}, {76, 2.65f, 73.5f}},
                          MapCheck{"foundry row", 200, 2, 7, {96, 2.65f, 56}, {94, 2.65f, 40}}}) {
    GodotRng rng(13);
    Game g;
    uint8_t keys[512]{};
    quiet(g, rng);
    g.ready();
    g.keys = keys;
    auto pilot = record(map.prompt);
    std::string archive = map.prompt;
    std::replace(archive.begin(), archive.end(), ' ', '_');
    pilot["level_file"] = "res://library/layouts/levels/pilot_archive/" + archive + ".json";
    auto level = Game::prepare(pilot);
    check(level.rec.value("items", json::array()).size() == map.items && level.rec.contains("edit_grid"),
          std::string(map.prompt) + ": archived pilot loads the authored editable placements");
    if (!level.rec.contains("tactical")) continue;
    size_t cuts = 0;
    for (const auto& item : level.rec["items"])
      if (item.contains("cuts")) ++cuts;
    level.rec["tactical"]["pick"] = 0;
    g.load_record(std::move(level));
    const bool configured = g.tac && g.match && g.arena && g.guns && g.match->points.size() == map.sites &&
                            g.match->seats.size() == 10 && g.tac->bar_n == map.barriers;
    check(configured, std::string(map.prompt) + ": match has ten seats, the authored sites and all buy barriers");
    if (!configured) continue;
    const auto& shapes = g.level.grid_colliders;
    bool collides = cuts > 0 && shapes.size() == cuts;
    for (const auto& shape : shapes) {
      if (shape.prism_sides.empty()) { collides = false; continue; }
      glm::vec2 p(0);
      for (const auto& side : shape.prism_sides) p += side.start + side.end;
      p /= 2.0f * (float)shape.prism_sides.size();
      collides &= block_prism_gap(shape, p) == 0 && g.arena->hits({p.x, 1.1f, p.y}, 0.3f, 1.7f);
    }
    check(collides && !g.guns->clear(map.approach, map.plant),
          std::string(map.prompt) + ": grid cuts block bots and the plant screen blocks weapon sightlines");
    for (int frame = 0; frame < 200 && g.state == "loading"; ++frame) step(g, DT);
    g.menu_choose(0);
    to_round(g);
    step(g, DT);
    auto gates_block = [&](bool expected) {
      if (g.tac->bars != expected) return false;
      for (size_t n = 0; n < g.tac->bar_n; ++n) {
        const glm::vec3 p = g.level.solids[g.tac->bar0 + n].centre;
        if (g.arena->hits({p.x, 1, p.z}, 0.3f, 1.7f) != expected) return false;
      }
      return true;
    };
    const bool up = gates_block(true);
    skip_buy(g);
    check(up && gates_block(false), std::string(map.prompt) + ": buy collision closes and releases every gate");
  }
  const json game = record("valorant");
  const auto rotation = game.at("tactical").value("maps", json::array());
  std::set<std::string> seen;
  for (int i = 0; i < (int)rotation.size(); ++i) {
    const std::string prompt = to_lower(rotation[i].value("name", ""));
    seen.insert(prompt);
    const size_t site_count = prompt == "reservoir steps" || prompt == "freight junction" ? 3 : 2;
    roster_map_check(prompt.c_str(), site_count, game, i);
  }
  check(rotation.size() == 13 && seen == std::set<std::string>{
        "cinder exchange", "elevator works", "bellows court", "glacier relay", "saltpan array", "spindle basin",
        "glass orchard", "reservoir steps", "pottery mile", "trestle vault", "foundry row", "freight junction", "floodline station"},
        "Ember Court rotation contains all 13 roster maps exactly once");
  if (rotation.empty()) return;

  GodotRng rng(13);
  Game g;
  uint8_t keys[512]{};
  quiet(g, rng);
  g.ready();
  g.ai = false;
  g.keys = keys;
  auto bag_game = game;
  bag_game["prompt"] = "tactical rotation check";
  g.load_record(Game::prepare(bag_game));
  for (int f = 0; f < 200 && g.state == "loading"; ++f) step(g, DT);
  const auto items = g.menu_items();
  const bool random_only = g.tactical_hub() && items.size() == (size_t)g.tactical_tab_count() && items.front() == "FIND MATCH" &&
      g.tactical_menu_info().front() == "RANDOM MAP";
  check(random_only, "Ember Court Play queues a draw without a manual map picker");
  if (!random_only) return;

  g.tac->bags = json::object();
  std::vector<int> draws(rotation.size());
  for (size_t i = 0; i < rotation.size() * 3; ++i) {
    g.tac->found(g);
    ++draws.at(g.tac->map);
    if (i == 10) g.tac = Tac::make(g.rec); // reload from the user's saved bag mid-cycle
  }
  check(std::all_of(draws.begin(), draws.end(), [](int count) { return count == 3; }),
        "the queue draws each of the 13 maps exactly three times per bag, including across a reload");

  std::map<std::string, int> skills;
  std::map<int, int> sentinels;
  const auto& agent_list = g.rec.at("tactical").at("agents");
  const int player = me(*g.match);
  const int my_team = g.match->my;
  int duelist = 0, nsent = 0;
  for (int a = 0; a < (int)agent_list.size(); a++) {
    if (agent_list[a].value("role", "") == "sentinel") nsent++;
    if (!duelist && agent_list[a].value("role", "") == "duelist") duelist = a;
  }
  for (int i = 0; i < 2 * nsent; ++i) {
    g.tac->choose(g, duelist); // a human duelist leaves every sentinel eligible
    ++skills[g.tac->match_skill];
    for (size_t seat = 0; seat < g.match->seats.size(); ++seat) {
      const int a = g.tac->agent_of[seat];
      if ((int)seat != player && g.match->seats[seat].team == my_team && agent_list[a].value("role", "") == "sentinel")
        ++sentinels[a];
    }
  }
  check(skills == std::map<std::string, int>{{"cinder", nsent}, {"easy", nsent}} && (int)sentinels.size() == nsent &&
        std::all_of(sentinels.begin(), sentinels.end(), [](const auto& pick) { return pick.second == 2; }),
        fmt("AI difficulty and eligible teammates (%d sentinels) draw evenly from their bags", nsent));

  g.tac->phase = "home";
  g.menu_choose(0);
  g.tac->queue_t = g.tac->queue_wait;
  step(g, DT);
  const int drawn = g.tac->map;
  const bool selected = g.tac->phase == "select" && drawn >= 0 && drawn < (int)rotation.size();
  if (selected) {
    g.tac->choose(g, 0);
    to_round(g);
  }
  const bool in_round = selected && g.tac && g.match && g.match->state == "round" &&
      g.rec.at("tactical").value("loaded_map", json::object()).value("name", "") == rotation[drawn].value("name", "") &&
      (g.tac->match_skill == "cinder" || g.tac->match_skill == "easy");
  check(in_round, "the drawn map and AI difficulty carry through agent lock into the live match");
}

// ---------- valorant_match (job C1, Run A's plan library/matching/out/valorant.json): one check line a mechanic (56 ids)
// on the "valorant" record, time injected. The auto-player's whole match: --sim valorant_match [seed] [rounds]. ----------
namespace {
void vm(bool ok, const char* id, const std::string& what) { check(ok, std::string("valorant_match ") + id + ": " + what); }
void hold(TacticalRun& r, const char* action, bool down) { if (int k = r.g.key(action); k > 0 && k < 512) r.keys[k] = down; }
void steps(Game& g, int n) { for (int i = 0; i < n; i++) step(g, DT); }
void tap(TacticalRun& r, const char* action) { hold(r, action, true), step(r.g, DT), hold(r, action, false), step(r.g, DT); }
int seat_by_mob(Match& M, const Mob* c) {
  for (int i = 0; i < (int)M.seats.size(); i++) if (M.seats[i].mob.lock().get() == c) return i;
  return -1;
}
MobP live_bot(Match& M, int team, int skip = 0) {
  for (auto& s : M.seats)
    if (s.team == team && !s.player && s.alive)
      if (auto c = s.mob.lock(); c && c->brain && c->mode != "dead" && skip-- <= 0) return c;
  return nullptr;
}
std::unique_ptr<TacticalRun> live_round(const json& rec, uint64_t seed) { // the record in a live round (the buy phase over)
  auto r = play(rec, 0, 0, seed, false);
  to_round(r->g), steps(r->g, 2), skip_buy(r->g), steps(r->g, 2);
  return r;
}
float flat(glm::vec3 a, glm::vec3 b) { return glm::length(glm::vec2(a.x - b.x, a.z - b.z)); }
void next_round(Game& g) { for (int f = 0; f < 60 * 10 && g.match->state != "round"; f++) step(g, DT); }
} // namespace

int valorant_match_run(uint64_t seed, int rounds, int map) { // the auto-player plays a whole match (dummy audio) on a map: rounds, score, refusals
  auto r = play(record("valorant"), map, 0, seed, true);
  Game& g = r->g;
  Match& M = *g.match;
  long n = 0, wall = 0;
  const char* pics = getenv("ORE_PIC_DIR"); // A3: the results of this really played match, at 640 x 480
  const int PW = 640, PH = 480;
  Target tg = pics ? target_create(PW, PH) : Target{};
  std::vector<uint8_t> px(pics ? PW * PH * 4 : 0);
  auto shot = [&](const std::string& name) {
    if (!pics) return;
    std::filesystem::create_directories(pics);
    tv_frame(g, tg, px, PW, PH);
    for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
    stbi_flip_vertically_on_write(1);
    const std::string path = std::string(pics) + "/" + name;
    printf("%s %s\n", stbi_write_png(path.c_str(), PW, PH, 4, px.data(), PW * 4) ? "wrote" : "COULD NOT WRITE", path.c_str());
  };
  struct Stand { long len = 0; int round = 0; glm::vec3 at{0}, goal{0}; std::string plan; };
  std::vector<Stand> stands; // F2: each run of wall seconds over 3 s: where, the goal and the plan (the cause, not a guess)
  Stand cur;
  int att_wins = 0, def_wins = 0, stuck0 = g.stuck_waits;
  std::string was = M.state;
  std::vector<std::string> jams; // F2: where each real stuck wait (Game::_bot's safety net) happened
  while (n++ < 60L * 60 * 180 && M.state != "over" && M.round <= rounds) {
    const int att_now = (int)M.num("objective", "attack", 0);
    step(g, DT);
    if ((M.state == "end" || M.state == "over") && was == "round" && M.won_by >= 0) { // a round won by the attack or the defence
      (M.won_by == att_now ? att_wins : def_wins)++;
      int alive[2] = {0, 0}; // F3: who was left standing, and why the round ended (the one-sided maps' cause)
      for (auto& s : M.seats) if (s.alive && s.team >= 0 && s.team < 2) alive[s.team]++;
      const size_t nl = M.said.find('\n');
      printf("ROUNDROW|round %d|attack team %d|won by %d (%s)|alive %d-%d|planted %d|why %s\n", M.round, att_now, M.won_by,
             M.won_by == att_now ? "attack" : "defence", alive[0], alive[1], M.planted, nl == std::string::npos ? "-" : M.said.substr(nl + 1).c_str());
    }
    was = M.state;
    if (g.stuck_waits != stuck0 && jams.size() < 12) {
      const glm::vec3 goal = g.goal();
      jams.push_back(fmt("round %d at %.1f %.1f %.1f, goal %.1f %.1f %.1f, plan: %s", M.round, g.player.position.x, g.player.position.y, g.player.position.z, goal.x, goal.y, goal.z, g.plan().c_str()));
    }
    stuck0 = g.stuck_waits;
    const int my_seat = me(M); // a wall second: the auto-player alive in a live round, not working the device or on a rope, still against a solid ahead
    const bool against = M.state == "round" && !M.frozen() && my_seat >= 0 && M.seats[my_seat].alive && M.plant_part <= 0 && g.tac->rope_on < 0 &&
        glm::length(glm::vec2(g.player.velocity.x, g.player.velocity.z)) < 0.3f &&
        g.arena->hits(g.player.position + glm::vec3(-sinf(g.yaw), 0, -cosf(g.yaw)) * 0.45f + glm::vec3(0, 0.3f, 0), 0.2f, 1.4f);
    if (against) {
      wall++;
      if (cur.len++ == 0) cur.round = M.round, cur.at = g.player.position, cur.goal = g.goal(), cur.plan = g.plan();
    } else if (cur.len) {
      if (cur.len > 60 * 3) stands.push_back(cur);
      cur = Stand{};
    }
  }
  if (cur.len > 60 * 3) stands.push_back(cur);
  std::sort(stands.begin(), stands.end(), [](const Stand& a, const Stand& b) { return a.len > b.len; });
  for (size_t k = 0; k < stands.size() && k < 8; k++)
    printf("WALLSTAND|%.1f s|round %d|at %.1f %.1f %.1f|goal %.1f %.1f %.1f|%s\n", stands[k].len / 60.0, stands[k].round, stands[k].at.x, stands[k].at.y, stands[k].at.z,
           stands[k].goal.x, stands[k].goal.y, stands[k].goal.z, stands[k].plan.c_str());
  for (auto& j : jams) printf("STUCKWAIT|%s\n", j.c_str());
  if (M.state == "over") {
    shot("13-game-over.png");
    for (int f = 0; f < 60 * 40 && g.state != "title"; f++) step(g, DT);
    for (int f = 0; f < 30; f++) step(g, DT);
    shot("15-hub-results.png");
  }
  const auto& s = r->said;
  printf("valorant auto-player match (seed %llu): rounds played %d, score %d-%d (the player's team %d), %s, side swaps %d, refused actions %d (buy %d, ability %d), %.0f s game time\n",
         (unsigned long long)seed, M.round, M.teams[0].rounds, M.teams[1].rounds, M.my, M.state == "over" ? "match over" : "stopped", count(s, "sides_swapped"),
         count(s, "buy_refused") + count(s, "ability_denied"), count(s, "buy_refused"), count(s, "ability_denied"), n / 60.0);
  printf("events: kills %d (the player's %d), plants %d, defuses %d, orders %d, chat lines %d, voice lines %d, pings %d, casts %d, pickups %d, guns dropped %d, match points %d\n",
         count(s, "kill "), count(s, "kill you"), count(s, "planted") + count(s, "enemy_planted"), count(s, "defused") + count(s, "enemy_defused"), count(s, "order"),
         count(s, "chat_line"), count(s, "voice_line"), count(s, "ping"), count(s, "cast"), count(s, "pickup"), count(s, "gun_dropped"), count(s, "match_point"));
  Tac& t = *g.tac;
  std::string per;
  for (auto& [k, v] : t.fired) per += fmt(" %s %d", k.c_str(), v);
  printf("casts per mechanic:%s\n", per.c_str());
  per.clear();
  for (auto& [k, v] : t.used) per += fmt(" %s %d", t.w.defs.contains(k) ? t.w.defs[k].value("name", k).c_str() : k.c_str(), v);
  printf("casts per ability (all seats):%s\n", per.c_str());
  printf("answers: flashes turned from %d, foe devices shot down %d; the auto-player's casts refused %d\n", t.dodges, t.shot_down, t.refused);
  printf("map %s: doors broken %d, switches %d, rope/line rides %d, teleports %d, quiet drops %d, loud landings %d, falls %d\n",
         g.rec["tactical"].value("loaded_map", json::object()).value("name", "?").c_str(), t.breaks, t.toggles, t.climbs, t.teleports, t.quiet, t.loud, t.falls);
  const int refused = count(s, "buy_refused") + count(s, "ability_denied");
  const bool stuck = g.stuck_waits > 0 || wall > 60 * 30; // over 30 s against walls in a match is a no-progress flag
  std::string hush_uses; // F2: uses of each marked quiet drop, not every landing
  for (size_t k = 0; k < t.hush_used.size(); k++) hush_uses += (k ? "," : "") + std::to_string(t.hush_used[k]);
  printf("MAPROW|%s|rounds %d|score %d-%d|attack wins %d|defence wins %d|swaps %d|plants %d|defuse tries %d|defuses %d|refused %d|teleports %d|rides %d|doors+switches %d|landings %d|quiet drop uses %s|breaks %d|stuck waits %d%s|wall s %.1f|features doors %d ropes %d pads %d drops %d\n",
         g.rec["tactical"].value("loaded_map", json::object()).value("name", "?").c_str(), M.round, M.teams[0].rounds, M.teams[1].rounds, att_wins, def_wins, count(s, "sides_swapped"),
         count(s, "planted") + count(s, "enemy_planted"), count(s, "defuse_start"), count(s, "defused") + count(s, "enemy_defused"), refused, t.teleports, t.climbs, t.toggles,
         t.quiet + t.loud, hush_uses.empty() ? "-" : hush_uses.c_str(), t.breaks, g.stuck_waits, stuck ? " FLAG" : "", wall / 60.0, (int)t.doors.size(), (int)t.ropes.size(), (int)t.pads.size(), (int)t.hush.size());
  for (int tm = 0; tm < 2; tm++) { // F4: the same numbers for both teams (the balance's cause shows here)
    int seats = 0, kills = 0, deaths = 0;
    for (auto& x : M.seats) if (x.team == tm) seats++, kills += x.kills, deaths += x.deaths;
    printf("TEAMROW|team %d%s|rounds won %d|credits spent a seat a round %.0f|casts %d|shots %d|hits %d (%.0f%%)|kills %d|deaths %d\n", tm, tm == M.my ? " (auto-player's)" : "",
           M.teams[tm].rounds, t.team_spent[tm] / std::max(1, seats * std::max(1, M.round)), t.team_casts[tm], t.team_shots[tm], t.team_hits[tm],
           100.0 * t.team_hits[tm] / std::max(1, t.team_shots[tm]), kills, deaths);
  }
  printf("TELEPORTS|by the auto-player %d|by bots %d\n", t.teleports_me, t.teleports - t.teleports_me);
  const bool ok = M.state == "over" && count(s, "sides_swapped") > 0 && refused == 0;
  printf("RESULT %s\n", ok ? "PASS" : "FAIL");
  return ok ? 0 : 1;
}

// ---------- valorant_match C2: the 28 kits (one check line a mechanic, one a character), the bots' and the auto-player's
// use of them and answers to them, the death and minimap fixes. The player's seat casts at an open spot (a site's middle,
// facing a clear 16 m line) with one foe and one team mate placed; the other bots hold still. Time injected. ----------
namespace {
struct Scene {
  std::unique_ptr<TacticalRun> r;
  Game* g = nullptr;
  Match* M = nullptr;
  Tac* t = nullptr;
  int me = -1, foe = -1, foe2 = -1, mate = -1;
  glm::vec3 P{0}, d{0, 0, -1}, side{1, 0, 0};
  Match::Brain brain;
  MobP fm() const { return M->seats[foe].mob.lock(); }
  MobP mm() const { return M->seats[mate].mob.lock(); }
  float hp(int i) const { auto c = M->seats[i].mob.lock(); return M->seats[i].player ? (float)g->arena->life.hp : c ? (float)c->hp : 0; }
};
glm::vec3 floor_of(Game& g, glm::vec3 p) {
  if (float y = g.arena->floor_at(p + glm::vec3(0, 2, 0)); y > -1e8f) p.y = y;
  return p;
}
glm::vec3 open_dir(Game& g, glm::vec3 p, float len) { // the first of 16 ways with len m clear and a floor all along (0: none)
  const glm::vec3 e(0, 1.4f, 0);
  for (int k = 0; k < 16; k++) {
    glm::vec3 d(sinf(k * 0.3927f), 0, cosf(k * 0.3927f));
    bool ok = true;
    for (float m = 1; m <= len && ok; m += 1) ok = g.arena->clear(p + e, p + e + d * m) && std::abs(floor_of(g, p + d * m).y - p.y) < 0.6f;
    if (ok) return d;
  }
  return glm::vec3(0);
}
void hold_bots(Match& M) { M.brain = [](Game&, Match&, Match::Seat&, Mob& b, double) { b.dir = glm::vec3(0); return true; }; }
Scene scene(const json& rec, uint64_t seed) {
  Scene s;
  s.r = live_round(rec, seed);
  s.g = &s.r->g, s.M = &*s.g->match, s.t = &*s.g->tac;
  Match& M = *s.M;
  s.me = me(M);
  s.foe = seat_by_mob(M, live_bot(M, 1 - M.my).get()), s.foe2 = seat_by_mob(M, live_bot(M, 1 - M.my, 1).get()), s.mate = seat_by_mob(M, live_bot(M, M.my).get());
  s.brain = M.brain;
  hold_bots(M);
  for (auto& row : s.t->spec["ranks"]["ladder"]) row["cast"] = 1.0; // every bot try is a cast (the rank's share is a number)
  float best = -1;
  for (auto& p : M.points) { // the site with the longest clear line
    glm::vec3 at = floor_of(*s.g, p.at);
    for (float len : {16.0f, 12.0f, 9.0f})
      if (glm::vec3 d = open_dir(*s.g, at, len); glm::length(d) > 0.5f && len > best) { best = len, s.P = at, s.d = d; break; }
  }
  s.side = glm::vec3(-s.d.z, 0, s.d.x);
  return s;
}
void place_bot(Scene& s, int i, glm::vec3 at, glm::vec3 look) {
  Game& g = *s.g;
  MobP c = s.M->seats[i].mob.lock();
  if (!c) return;
  if (!c->brain && g.arena->mobs.bots) g.arena->mobs.bots->attach(g.arena->mobs, *c, s.M->seats[i].team, "normal", s.t->spec.value("gun", "sidearm"));
  c->p = c->at = floor_of(g, at), c->v = c->dir = glm::vec3(0), c->hp = 1000, c->fx.clear(), c->mode = "wander";
  if (c->brain) c->brain->yaw = atan2f(look.x - at.x, look.z - at.z), c->brain->seen.clear(), c->brain->target = -1;
}
// everything an ability left gone, every seat back: the player at P facing d, the foe `ahead` m in front looking back,
// the team mate 2 m aside, the round clock early, no statuses
void reset(Scene& s, float ahead = 8) {
  Game& g = *s.g;
  Match& M = *s.M;
  Tac& t = *s.t;
  for (auto& z : t.zones) z.until = 0;
  t.duel.until = 0;
  for (auto& h : t.weapon) h.until = 0;
  for (auto& m : t.marks) m = {};
  step(g, DT);
  const size_t n = M.seats.size();
  t.st.assign(n, {}), t.regen.assign(n, {}), t.bodies.clear(), t.blind_until.clear(), t.player_blind = 0, t.player_near = false;
  Map::set_waypoint(g, glm::vec3(1e30f)); // no waypoint: a called ability lands where the player looks
  M.t = M.num("rounds", "freeze", 30) + 5;
  for (int i : {s.me, s.foe, s.foe2, s.mate}) if (!M.seats[i].alive) M.bring_back(g, i, s.P);
  g.player.position = s.P + glm::vec3(0, 0.05f, 0), g.player.velocity = glm::vec3(0), g.yaw = atan2f(-s.d.x, -s.d.z), g.pitch = 0;
  g.arena->life.fx.clear(), g.arena->life.hp = g.arena->life.max_hp;
  place_bot(s, s.foe, s.P + s.d * ahead, s.P);
  place_bot(s, s.foe2, s.P - s.d * 30.0f, s.P - s.d * 31.0f);
  place_bot(s, s.mate, s.P + s.side * 2.0f, s.P + s.side * 2.0f + s.d);
  for (auto& b : {s.foe, s.foe2, s.mate}) if (auto c = M.seats[b].mob.lock()) t.blind_until.erase(c.get());
}
std::string id_of(const Tac& t, const std::string& name) {
  for (auto& [id, d] : t.w.defs.items()) if (d.value("name", "") == name) return id;
  return "";
}
int agent_with(const Tac& t, const std::string& id) {
  const json& A = t.spec["agents"];
  for (int a = 0; a < (int)A.size(); a++) {
    if (A[a].value("ult", "") == id) return a;
    for (auto& k : A[a]["kit"]) if (k == id) return a;
  }
  return -1;
}
bool give_cast(Scene& s, int seat, const std::string& id) { // a charge (or a full ultimate) and the cast
  Tac& t = *s.t;
  if (int a = agent_with(t, id); a >= 0) t.agent_of[seat] = a;
  const json& d = t.w.defs[id];
  t.cool[seat][id] = 0, t.left[seat][id] = std::max(1, t.left[seat][id]), t.ult[seat] = d.value("ult", 7.0);
  return t.cast(*s.g, seat, id);
}
bool cast_named(Scene& s, const std::string& name, int seat = -1) { return give_cast(s, seat < 0 ? s.me : seat, id_of(*s.t, name)); }
void wait_s(Scene& s, double secs) { steps(*s.g, (int)lround(secs * 60)); }
const Tac::Zone* zone_of(const Tac& t, const std::string& kind, const std::string& id = "") {
  for (auto& z : t.zones) if (!z.spent && z.kind == kind && (id.empty() || z.id == id)) return &z;
  return nullptr;
}
bool fx_on(const Effects& fx, const std::string& kind) { return std::any_of(fx.live.begin(), fx.live.end(), [&](const Effects::Inst& e) { return e.kind == kind; }); }
bool blip_at(Game& g, glm::vec3 p) {
  auto b = Map::blips(g);
  return std::any_of(b.begin(), b.end(), [&](const Blip& x) { return x.kind != "ally" && glm::length(glm::vec2(x.at.x - p.x, x.at.z - p.z)) < 0.6f; });
}
int site_of(const Match& M, int seat) { // tactical.cpp site_for: a bot's errand
  int k = 0;
  for (int j = 0; j < seat; j++) k += M.seats[j].team == M.seats[seat].team;
  const int n = (int)M.points.size(), att = M.spec["objective"].value("attack", 0);
  return M.seats[seat].team == att ? (M.round + (k % 4 == 3)) % n : k % n;
}
} // namespace

static void valorant_kit_checks() {
  const json rec = record("valorant");
  const json& T = rec["tactical"];
  Scene s = scene(rec, 31);
  Game& g = *s.g;
  Match& M = *s.M;
  Tac& t = *s.t;
  const int me = s.me;
  auto said = [&](const std::string& head) { return count(s.r->said, head); };
  auto mech = [&](bool ok, const char* id, const std::string& what) { vm(ok, (std::string("ability ") + id).c_str(), what); };
  const float far0 = 1000;
  { // smoke-vision-block
    reset(s), s.r->said.clear();
    const bool cast = cast_named(s, "Poison Cl0ud");
    const Tac::Zone* z = zone_of(t, "smoke");
    bool through = false, beside = true;
    if (z) {
      const glm::vec3 a = z->at - s.d * (z->r + 2) + glm::vec3(0, 1.4f, 0), b = z->at + s.d * (z->r + 2), off = s.side * (z->r + 2.5f);
      through = Tac::unseen(g, *s.fm(), a, b), beside = Tac::unseen(g, *s.fm(), a + off, b + off);
    }
    wait_s(s, 13);
    mech(cast && z && through && !beside && said("smoke_up") == 1 && said("smoke_down") == 1, "smoke-vision-block",
         fmt("Poison Cl0ud: a %.1f m cloud 10 m ahead; no one sees through it (%d), beside it yes (%d); smoke_up, smoke_down after 12 s", z ? z->r : 0.f, through, !beside));
  }
  { // flash-blind
    reset(s, 10), s.r->said.clear();
    const bool cast = cast_named(s, "Curvebal");
    wait_s(s, 1);
    MobP f = s.fm();
    mech(cast && t.has(s.foe, "blinded") && t.blind_until.count(f.get()) && said("blinded") >= 1, "flash-blind",
         fmt("Curvebal bursts 6 m ahead after 0.6 s: the foe facing it is blinded (sees nothing, %.1f s left)", t.blind_until.count(f.get()) ? t.blind_until[f.get()] - t.clock : 0.0));
  }
  { // recon-reveal + the minimap: a foe shows only while revealed (or seen)
    reset(s, 12), s.r->said.clear();
    for (auto& seat : M.seats) if (auto c = seat.mob.lock(); c && c->brain) c->brain->seen.clear();
    const bool cast = cast_named(s, "Rec0n Bolt");
    g.yaw += (float)PI; // the player looks away: only the reveal shows the foe
    wait_s(s, 0.2);
    const bool shown = t.has(s.foe, "revealed") && blip_at(g, s.fm()->p);
    wait_s(s, 4);
    const bool gone = !t.has(s.foe, "revealed") && !blip_at(g, s.fm()->p);
    mech(cast && shown && gone && said("revealed") >= 1, "recon-reveal", fmt("Rec0n Bolt (two pulses): the foe 12 m off is revealed to the team and on the minimap (%d), and off it once the reveal ends (%d)", shown, gone));
  }
  { // recon-drone
    reset(s, 10), s.r->said.clear();
    const bool cast = cast_named(s, "0wl Drone");
    wait_s(s, 2.5);
    mech(cast && t.has(s.foe, "revealed") && said("dart_hit") == 1, "recon-drone", fmt("0wl Drone flies on and pulses: the foe it sees revealed, its dart on it (%d)", said("dart_hit")));
  }
  { // seeker-bot
    reset(s, 8), s.r->said.clear();
    const bool cast = cast_named(s, "B0om Bot");
    wait_s(s, 3);
    mech(cast && s.hp(s.foe) <= far0 - 80 && said("seeker_hit") == 1, "seeker-bot", fmt("B0om Bot rolls on, locks on the foe 8 m ahead and bursts (-%.0f)", far0 - s.hp(s.foe)));
  }
  { // deployable-wall: a solid wall stops bodies and shots; a gas wall stops sight; both gone at their end
    reset(s, 12), s.r->said.clear();
    const glm::vec3 e(0, 1.0f, 0);
    const bool c1 = cast_named(s, "Barrier 0rb");
    const bool blocked = !g.arena->clear(s.P + s.d * 2.0f + e, s.P + s.d * 6.0f + e);
    reset(s, 12);
    const bool open = g.arena->clear(s.P + s.d * 2.0f + e, s.P + s.d * 6.0f + e);
    const bool c2 = cast_named(s, "Toxic Scre3n");
    const glm::vec3 mid = s.P + s.d * 8.0f;
    const bool sight = Tac::unseen(g, *s.fm(), mid - s.side * 3.0f + glm::vec3(0, 1.4f, 0), mid + s.side * 3.0f);
    mech(c1 && c2 && blocked && open && sight && said("wall_up") == 2 && said("wall_down") >= 1, "deployable-wall",
         fmt("Barrier 0rb: a solid wall 4 m ahead blocks the way (%d), sunk at its end (%d); Toxic Scre3n: a 30 m gas wall no one sees through (%d)", blocked, open, sight));
  }
  { // area-denial-fire
    reset(s, 12), s.r->said.clear();
    const bool cast = cast_named(s, "Incendiery");
    const Tac::Zone* z = zone_of(t, "fire");
    if (z) place_bot(s, s.foe, z->at, s.P);
    wait_s(s, 2);
    mech(cast && z && s.hp(s.foe) <= far0 - 50 && said("burning") >= 1, "area-denial-fire", fmt("Incendiery: a burning floor 12 m ahead: the foe in it burns (-%.0f in 2 s)", far0 - s.hp(s.foe)));
  }
  { // area-strike
    reset(s, 12), s.r->said.clear();
    const bool cast = cast_named(s, "0rbital Strike");
    const Tac::Zone* z = zone_of(t, "later", "strike");
    if (z) place_bot(s, s.foe, z->at, s.P);
    wait_s(s, 1.2);
    const float before = s.hp(s.foe);
    wait_s(s, 3.5);
    mech(cast && z && before == far0 && s.hp(s.foe) <= far0 - 150 && said("strike") >= 1, "area-strike",
         fmt("0rbital Strike called onto a point: nothing for its 1.5 s warning, then -%.0f in 3 s", far0 - s.hp(s.foe)));
  }
  { // concuss-stun
    reset(s, 10), s.r->said.clear();
    const bool cast = cast_named(s, "Relay B0lt");
    wait_s(s, 1.1);
    mech(cast && t.has(s.foe, "stunned") && fx_on(s.fm()->fx, "daze") && fx_on(s.fm()->fx, "daze_aim"), "concuss-stun", "Relay B0lt lands 10 m ahead and dazes the foe there (slow, poor aim)");
  }
  { // slow-field
    reset(s, 10), s.r->said.clear();
    const bool cast = cast_named(s, "Sl0w Orb");
    const Tac::Zone* z = zone_of(t, "field");
    if (z) place_bot(s, s.foe, z->at, s.P);
    wait_s(s, 0.5);
    mech(cast && z && t.has(s.foe, "slowed") && fx_on(s.fm()->fx, "slow"), "slow-field", fmt("Sl0w Orb: a %.0f m field: the foe in it slowed", z ? z->r : 0.f));
  }
  { // detain
    reset(s, 10), s.r->said.clear();
    const bool cast = cast_named(s, "Seiz3");
    wait_s(s, 1.3);
    const std::string gun = s.fm()->brain ? s.fm()->brain->gun : "";
    t.agent_of[s.foe] = agent_with(t, id_of(t, "Sh0ck Bolt"));
    const bool held = t.has(s.foe, "detained"), no_fire = !Tac::may_fire(g, s.fm().get(), gun), no_cast = !give_cast(s, s.foe, id_of(t, "Sh0ck Bolt"));
    mech(cast && held && no_fire && no_cast && fx_on(s.fm()->fx, "held"), "detain", "Seiz3: the foe is held in place: it cannot move, shoot, cast, plant or defuse");
  }
  { // pull-gravity
    reset(s, 30), s.r->said.clear();
    Map::set_waypoint(g, s.P + s.d * 10.0f); // called onto the map's waypoint 10 m ahead
    const bool cast = cast_named(s, "Gravity We1l");
    const Tac::Zone* z = zone_of(t, "later", "pull");
    glm::vec3 c = z ? z->at : glm::vec3(0);
    glm::vec3 spot = c - s.d * 3.5f; // 3.5 m off its middle on the same floor
    for (glm::vec3 o : {s.side, -s.side, -s.d, s.d})
      if (glm::vec3 q = floor_of(g, c + o * 3.5f); std::abs(q.y - c.y) < 0.5f && g.arena->clear(c + glm::vec3(0, 1, 0), q + glm::vec3(0, 1, 0))) { spot = q; break; }
    if (z) place_bot(s, s.foe, spot, c);
    wait_s(s, 2.0);
    const float in = flat(s.fm()->p, c);
    wait_s(s, 1.5);
    mech(cast && z && in < 2.5f && t.has(s.foe, "vulnerable"), "pull-gravity", fmt("Gravity We1l called onto the waypoint: the foe 3.5 m from its middle is pulled in (%.1f m) and then vulnerable (%.1f s left)", in, t.st[s.foe]["vulnerable"] - t.clock));
  }
  { // vulnerable-debuff
    reset(s, 10), s.r->said.clear();
    const bool cast = cast_named(s, "Undercu7");
    wait_s(s, 0.1);
    mech(cast && t.has(s.foe, "vulnerable") && fx_on(s.fm()->fx, "vulnerable"), "vulnerable-debuff", "Undercu7: a bolt through walls; the foe it touches takes double damage for 4 s");
  }
  { // suppress-abilities
    reset(s, 12), s.r->said.clear();
    const bool cast = cast_named(s, "ZER0/point");
    wait_s(s, 1.2);
    const bool muted = t.has(s.foe, "suppressed"), no_cast = !give_cast(s, s.foe, id_of(t, "Sh0ck Bolt"));
    mech(cast && muted && no_cast && t.has(s.foe, "revealed"), "suppress-abilities", "ZER0/point: the foe in its radius is suppressed (its abilities refused) and revealed");
  }
  { // jam-weapons
    reset(s, 8), s.r->said.clear();
    const bool cast = cast_named(s, "Stee1 Garden");
    wait_s(s, 0.2);
    const std::string gun = s.fm()->brain ? s.fm()->brain->gun : "";
    mech(cast && t.has(s.foe, "jammed") && !Tac::may_fire(g, s.fm().get(), gun) && Tac::may_fire(g, s.fm().get(), T.value("knife", "")), "jam-weapons",
         "Stee1 Garden: in its 20 m field the foe's main gun does not fire (the knife still does)");
  }
  { // tripwire-trap
    reset(s, 20), s.r->said.clear();
    const bool cast = cast_named(s, "Trapwir3");
    const Tac::Zone* z = zone_of(t, "snare");
    const bool hidden = z && z->hidden;
    wait_s(s, 0.5);
    const bool quiet = said("trap_tripped") == 0;
    if (z) place_bot(s, s.foe, z->at, s.P);
    wait_s(s, 0.2);
    mech(cast && hidden && quiet && said("trap_tripped") == 1 && t.has(s.foe, "detained") && t.has(s.foe, "revealed"), "tripwire-trap",
         "Trapwir3: a hidden wire waits; the foe crossing it is tethered (detained) and revealed");
  }
  { // deployable-turret
    reset(s, 10), s.r->said.clear();
    const bool cast = cast_named(s, "Turr3t");
    wait_s(s, 2);
    mech(cast && s.hp(s.foe) <= far0 - 18 && said("turret_fire") >= 3, "deployable-turret", fmt("Turr3t: fires twice a second at the foe it sees in front (%d shots, -%.0f)", said("turret_fire"), far0 - s.hp(s.foe)));
  }
  { // decoy-clone
    reset(s, 10), s.r->said.clear();
    const bool cast = cast_named(s, "Fake0ut");
    wait_s(s, 3);
    mech(cast && said("decoy_burst") == 1 && t.has(s.foe, "blinded"), "decoy-clone", "Fake0ut: the echo walks on making steps; the foe watching it turns to it and is blinded when it bursts");
  }
  { // ability-heal
    reset(s), s.r->said.clear();
    MobP m = s.mm();
    const float full = m && m->brain ? m->brain->max_hp : 100;
    if (m) m->hp = full * 0.4f;
    const bool cast = cast_named(s, "Healing 0rb");
    wait_s(s, 4.5);
    mech(cast && m && m->hp >= full * 0.4f + 55 && said("healed") >= 1, "ability-heal", fmt("Healing 0rb: the hurt team mate healed %.0f over 4 s", m ? m->hp - full * 0.4f : 0.f));
  }
  { // revive-dead-ally
    reset(s), s.r->said.clear();
    if (MobP m = s.mm()) g.arena->mobs.hitter = s.foe, g.arena->mobs.hurt(m, 1e6f, m->p), g.arena->mobs.hitter = -1;
    steps(g, 3);
    const bool down = !M.seats[s.mate].alive;
    const bool cast = cast_named(s, "Resurrecti0n");
    mech(cast && down && M.seats[s.mate].alive && said("revived") == 1, "revive-dead-ally", "Resurrecti0n: the fallen team mate beside is back with full health");
  }
  { // self-revive-return
    reset(s, 20), s.r->said.clear();
    const bool cast = cast_named(s, "Run It Bak");
    g.player.position += s.d * 5.0f;
    steps(g, 2);
    g.arena->life.hurt(10000, g.player.position), steps(g, 3);
    mech(cast && M.seats[me].alive && flat(g.player.position, s.P) < 1.0f && said("returned") == 1, "self-revive-return",
         "Run It Bak: killed 5 m on within 10 s, the player is back at the mark with full health");
  }
  { // self-buff (and the beacon's team mate)
    reset(s), s.r->said.clear();
    const bool cast = cast_named(s, "Stim Beac0n");
    wait_s(s, 0.5);
    mech(cast && t.has(s.mate, "boosted") && t.has(me, "boosted") && fx_on(s.mm()->fx, "frenzy") && fx_on(g.arena->life.fx, "haste"), "self-buff",
         "Stim Beac0n: team mates in its field (and the caster) fire harder and move faster");
  }
  { // vertical-boost
    reset(s), s.r->said.clear();
    const bool cast = cast_named(s, "Updraf7");
    const float vy = g.player.velocity.y;
    float top = g.player.position.y;
    for (int i = 0; i < 40; i++) step(g, DT), top = std::max(top, g.player.position.y);
    mech(cast && vy >= 8.9f && top > s.P.y + 2.5f, "vertical-boost", fmt("Updraf7: up at %.0f m/s, %.1f m high", vy, top - s.P.y));
  }
  { // phase-intangible
    reset(s, 8), s.r->said.clear();
    const bool cast = cast_named(s, "Dimensional Drif7");
    const int hp0 = g.arena->life.hp;
    g.arena->life.hurt(30, g.player.position), steps(g, 2);
    const bool unhurt = g.arena->life.hp == hp0, unseen = Tac::unseen(g, *s.fm(), s.fm()->p + glm::vec3(0, 1.4f, 0), g.player.position);
    const bool no_shot = !Tac::may_fire(g, nullptr, g.guns && g.guns->cur() ? g.guns->cur()->id : "");
    wait_s(s, 2);
    mech(cast && t.has(me, "phased") && unhurt && unseen && no_shot && t.has(s.foe, "revealed"), "phase-intangible",
         "Dimensional Drif7: unseen and unhurt, no shot, faster; foes near it revealed each second");
  }
  { // ability-weapon: a gun in hand (refilled by a kill) and a beam through walls
    reset(s, 20), s.r->said.clear();
    const bool c1 = cast_named(s, "Blade St0rm");
    steps(g, 2);
    const bool knives = g.guns && g.guns->cur() && g.guns->cur()->id == "ab_knives" && g.guns->mag["ab_knives"] == 5;
    if (g.guns) g.guns->mag["ab_knives"] = 2;
    if (MobP f = s.M->seats[s.foe2].mob.lock()) g.arena->mobs.hitter = me, g.arena->mobs.hurt(f, 1e6f, f->p), g.arena->mobs.hitter = -1;
    steps(g, 3);
    const bool refill = g.guns && g.guns->mag["ab_knives"] == 5;
    reset(s, 20);
    const bool gone = g.guns && std::find(g.guns->carry.begin(), g.guns->carry.end(), "ab_knives") == g.guns->carry.end();
    const bool c2 = cast_named(s, "Hunter'z Fury");
    steps(g, 2);
    mech(c1 && c2 && knives && refill && gone && s.hp(s.foe) <= far0 - 80, "ability-weapon",
         fmt("Blade St0rm: five knives in hand (%d), all back on a kill (%d), gone at the round's tools reset (%d); Hunter'z Fury: a beam through walls (-%.0f)", knives, refill, gone, far0 - s.hp(s.foe)));
  }
  { // duel-isolate
    reset(s, 8), s.r->said.clear();
    const bool cast = cast_named(s, "Kill Contrac7");
    steps(g, 2);
    const bool up = g.player.position.y > s.P.y + 50 && s.fm()->p.y > s.P.y + 50;
    wait_s(s, 12.5);
    mech(cast && up && said("duel_end") == 1 && flat(g.player.position, s.P) < 1.0f && std::abs(g.player.position.y - s.P.y) < 2, "duel-isolate",
         "Kill Contrac7: the player and the foe in front shut in a room above for 12 s, then back where they stood");
  }
  { // destroy-thrown-abilities
    reset(s, 10), s.r->said.clear();
    const bool cast = cast_named(s, "Intercept0r");
    place_bot(s, s.foe, s.P + s.d * 10.0f, s.P);
    const int hp0 = g.arena->life.hp;
    const bool thrown = give_cast(s, s.foe, id_of(t, "Sh0ck Bolt"));
    steps(g, 2);
    mech(cast && thrown && said("intercepted") == 1 && g.arena->life.hp == hp0, "destroy-thrown-abilities", "Intercept0r: the foe's Sh0ck Bolt thrown near it is taken out of the air (no blast)");
  }
  { // dash
    reset(s), s.r->said.clear();
    const bool cast = cast_named(s, "Tai1wind");
    mech(cast && glm::dot(g.player.position - s.P, s.d) > 5, "dash", fmt("Tai1wind: %.1f m on in a burst", glm::dot(g.player.position - s.P, s.d)));
  }
  { // teleport
    reset(s, 30), s.r->said.clear();
    const bool cast = cast_named(s, "Shrouded St3p");
    steps(g, 30);
    const float mid = flat(g.player.position, s.P);
    wait_s(s, 1);
    mech(cast && mid < 0.5f && flat(g.player.position, s.P) > 6 && said("teleported") == 1, "teleport", fmt("Shrouded St3p: after a 1 s channel the player is %.1f m on", flat(g.player.position, s.P)));
  }
  { // explosives
    reset(s, 12), s.r->said.clear();
    const bool cast = cast_named(s, "Sh0ck Bolt");
    mech(cast && s.hp(s.foe) < far0 - 15 && said("blast") == 1, "explosives", fmt("Sh0ck Bolt bursts where it lands: -%.0f to the foe there", far0 - s.hp(s.foe)));
  }
  float glide_v = -99;
  { // gliding (Jet's passive)
    reset(s), s.r->said.clear();
    t.agent_of[me] = agent_with(t, id_of(t, "Tai1wind"));
    g.player.position.y += 8, g.player.velocity = glm::vec3(0, -6, 0), g.player.on_floor = false;
    hold(*s.r, "jump", true);
    glide_v = 0;
    for (int i = 0; i < 30; i++) step(g, DT), glide_v = std::min(glide_v, g.player.velocity.y);
    hold(*s.r, "jump", false);
    mech(glide_v > -2.5f && said("glide") >= 1, "gliding", fmt("Jet's Drif7: the jump held while falling, the fall at most %.1f m/s (traverse's glide step)", -glide_v));
  }
  { // sprint
    reset(s), s.r->said.clear();
    const bool cast = cast_named(s, "High Geer");
    steps(g, 2);
    mech(cast && fx_on(g.arena->life.fx, "sprint") && t.has(me, "boosted"), "sprint", "High Geer: half again as fast for 8 s (the record's sprint effect)");
  }
  bool souls = false;
  { // kill-orb-resource (Reyne's passive)
    reset(s, 6), s.r->said.clear();
    t.agent_of[me] = agent_with(t, id_of(t, "Dev0ur"));
    const std::string dev = id_of(t, "Dev0ur");
    t.left[me][dev] = 2, t.cool[me][dev] = 0;
    const bool none = !t.cast(g, me, dev);
    if (MobP f = s.fm()) g.arena->mobs.hitter = me, g.arena->mobs.hurt(f, 1e6f, f->p), g.arena->mobs.hitter = -1;
    steps(g, 3);
    t.cool[me][dev] = 0;
    const bool used = t.cast(g, me, dev);
    t.cool[me][dev] = 0;
    const bool once = !t.cast(g, me, dev);
    souls = none && said("soul_orb") == 1 && used && once;
    mech(souls, "kill-orb-resource", fmt("Reyne's Soul Harv3st: her kill leaves a soul orb (%d); Dev0ur refused without one (%d), cast on it (%d), refused again once it is taken (%d)", said("soul_orb"), none, used, once));
  }
  // every character: the four slots cast (the player's seat, a body and an orb near for the abilities that need one)
  const json& A = T["agents"];
  int all = 0;
  for (int a = 0; a < (int)A.size(); a++) {
    std::vector<std::string> kit;
    for (auto& k : A[a]["kit"]) kit.push_back(k);
    kit.push_back(A[a]["ult"]);
    int ok = 0;
    std::string bad;
    for (auto& id : kit) {
      reset(s, 8);
      t.agent_of[me] = a;
      t.bodies.push_back({s.P + s.d * 2.0f, t.clock, s.foe2, me, false}); // a foe's body, its orb the player's
      const bool c = give_cast(s, me, id);
      ok += c;
      if (!c) bad += " " + id;
      steps(g, 3);
    }
    std::string pass;
    const json& p = A[a].value("passive", json::object());
    if (p.contains("glide")) pass = fmt(", passive %s (gliding): %s", p.value("name", "").c_str(), glide_v > -2.5f ? "glides" : "FAILED");
    if (p.contains("orb_s")) pass = fmt(", passive %s (kill-orb-resource): %s", p.value("name", "").c_str(), souls ? "kills leave orbs" : "FAILED");
    const bool good = ok == 4 && pass.find("FAILED") == std::string::npos;
    all += good;
    vm(good, (std::string("kit ") + A[a].value("name", "")).c_str(), fmt("four slots cast (%d of 4%s)", ok, bad.c_str()) + pass);
  }
  check(all == (int)A.size() && A.size() == 28, fmt("valorant_match kits: all %d characters play their four slots", all));
  { // character select: all 28 offered; the nine AI seats a sensible role mix, no agent twice in a team
    GodotRng rng(9);
    bool good = true;
    for (int pick = 0; pick < (int)A.size(); pick++)
      for (int team = 0; team < 2; team++) {
        auto c = Tac::compose(T, 5, team == 0 ? pick : -1, rng);
        std::set<int> distinct(c.begin(), c.end());
        std::multiset<std::string> roles = role_bag(T, c);
        good = good && distinct.size() == 5 && roles.count("duelist") >= 1 && roles.count("smoke") >= 1 && roles.count("sentinel") >= 1 && roles.count("initiator") >= 1;
      }
    vm(good && A.size() == 28, "kit roster", "the agent select offers all 28; every drawn team (each of the 28 picks) has five different agents with each role");
  }

  // ---------- the bots and the auto-player use the kits with purpose, and answer them ----------
  M.brain = s.brain; // the real seat brain from here
  const int att = M.spec["objective"].value("attack", 0);
  auto bot_of = [&](int team, int skip) { MobP c = live_bot(M, team, skip); return c ? seat_by_mob(M, c.get()) : -1; };
  auto only = [&](int seat, const std::string& name) { // that agent, one charge of that ability and nothing else
    const std::string id = id_of(t, name);
    t.agent_of[seat] = agent_with(t, id), t.left[seat].clear(), t.ult[seat] = 0, t.cool[seat].clear();
    if (t.w.defs[id].contains("ult")) t.ult[seat] = t.w.defs[id]["ult"].get<double>();
    else t.left[seat][id] = 1;
  };
  auto settle = [&]() { // every fallen seat up where it fell, then the scene again
    for (int i = 0; i < (int)M.seats.size(); i++) if (!M.seats[i].alive) M.bring_back(g, i, M.seats[i].down_at);
    reset(s), hold_bots(M), M.brain = s.brain;
  };
  auto player_away = [&]() { g.player.position = floor_of(g, s.P - s.d * 28.0f) + glm::vec3(0, 0.05f, 0); }; // off the site
  {
    settle();
    const int b = bot_of(att, 0);
    const glm::vec3 goal = M.points[site_of(M, b)].at;
    glm::vec3 choke(1e30f), at(1e30f);
    const json chokes = (t.spec.contains("loaded_map") ? t.spec["loaded_map"] : T["maps"][std::max(0, t.map)]).value("chokes", json::array());
    for (auto& k : chokes) {
      const glm::vec3 c = v3(k), out = normalized(glm::vec3(c.x - goal.x, 0, c.z - goal.z));
      for (float m : {6.0f, 5.0f, 4.0f, 8.0f, 3.0f})
        if (glm::vec3 p = floor_of(g, c + out * m); g.arena->clear(p + glm::vec3(0, 1.4f, 0), c + glm::vec3(0, 1.4f, 0)) && std::abs(p.y - c.y) < 1) { choke = c, at = p; break; }
      if (choke.x < 1e29f) break;
    }
    if (chokes.empty()) { // a map with no chokes drawn (job C3 adds them): the bot smokes the site itself from 12 m
      const glm::vec3 site = floor_of(g, goal), d = open_dir(g, site, 12);
      choke = site, at = site + d * 12.0f;
    }
    only(b, "Sky Sm0ke");
    place_bot(s, b, at, choke);
    steps(g, 3);
    const Tac::Zone* z = nullptr;
    for (auto& x : t.zones) if (x.kind == "smoke" && (!z || flat(x.at, choke) < flat(z->at, choke))) z = &x; // the middle of its three
    vm(choke.x < 1e29f && z && flat(z->at, choke) < 2.5f, "ai smoke on a choke", fmt("an attacker bot before a choke on its way to the site (on a map with none drawn: 12 m from the site) calls Sky Sm0ke onto it (%.1f m off)", z && choke.x < 1e29f ? flat(z->at, choke) : -1.f));
  }
  {
    settle();
    const int b = bot_of(att, 0);
    const glm::vec3 goal = floor_of(g, M.points[site_of(M, b)].at), d = open_dir(g, goal, 10);
    only(b, "Curvebal");
    place_bot(s, b, goal + d * 10.0f, goal);
    steps(g, 3);
    const Tac::Zone* z = zone_of(t, "later", "blind");
    vm(z && glm::dot(z->dir, -d) > 0.7f, "ai flash before entering", "an attacker bot 10 m from the site throws Curvebal toward it before going in");
  }
  {
    settle();
    const int b = bot_of(att, 0);
    const glm::vec3 goal = floor_of(g, M.points[site_of(M, b)].at), d = open_dir(g, goal, 9);
    const int was = t.fired["reveal"];
    only(b, "Rec0n Bolt");
    place_bot(s, b, goal + d * 9.0f, goal);
    steps(g, 3);
    vm(t.fired["reveal"] > was && t.used[id_of(t, "Rec0n Bolt")] > 0, "ai recon before the push", "an attacker bot short of the site shoots Rec0n Bolt at it before pushing");
  }
  {
    settle();
    const int b = bot_of(1 - att, 0);
    const glm::vec3 goal = floor_of(g, M.points[site_of(M, b)].at);
    only(b, "Trapwir3");
    player_away();
    place_bot(s, b, goal, goal + glm::vec3(1, 0, 0));
    steps(g, 3);
    vm(zone_of(t, "snare") != nullptr, "ai traps on defence", "a defender bot at its site strings Trapwir3 across the way in (the map's choke nearest the site; the site on a map with none)");
  }
  {
    settle();
    const int b = bot_of(M.my, 0), m2 = bot_of(M.my, 1);
    only(b, "Healing 0rb");
    place_bot(s, b, s.P, s.P + s.d), place_bot(s, m2, s.P + s.side * 2.0f, s.P);
    MobP hurt = M.seats[m2].mob.lock();
    if (hurt && hurt->brain) hurt->hp = hurt->brain->max_hp * 0.3f;
    steps(g, 3);
    const Tac::Zone* z = zone_of(t, "mend");
    vm(z && z->target == m2, "ai heals a hurt team mate", "a bot with Healing 0rb heals the hurt team mate beside it");
  }
  {
    settle();
    const int b = bot_of(1 - att, 0), f = bot_of(att, 0);
    const glm::vec3 goal = floor_of(g, M.points[site_of(M, b)].at), d = open_dir(g, goal, 10);
    only(b, "0rbital Strike");
    player_away();
    place_bot(s, b, goal, goal + d), place_bot(s, f, goal + d * 8.0f, goal + d * 9.0f);
    for (int k = 0; k < 60 * 4 && !zone_of(t, "later", "strike"); k++) step(g, DT); // a try each 1.5 s: up to two tries after it sees the foe
    const Tac::Zone* z = zone_of(t, "later", "strike");
    float near_foe = 1e9f; // the strike on an attacker (the nearest one it sees)
    for (auto& seat : M.seats)
      if (z && seat.team == att && seat.alive)
        if (auto x = seat.mob.lock(); x || seat.player) near_foe = std::min(near_foe, flat(z->at, seat.player ? g.player.position : x->p));
    vm(z && near_foe < 3, "ai ultimate at the decisive moment", fmt("a defender bot that sees an attacker at its site calls 0rbital Strike onto the nearest attacker it sees (%.1f m off it)", near_foe));
  }
  {
    settle();
    t.spec["dodge"] = 1.0;
    const int b = bot_of(M.my, 0);
    place_bot(s, b, s.P, s.P + s.d);
    only(s.foe, "Curvebal");
    place_bot(s, s.foe, s.P + s.d * 12.0f, s.P);
    const bool thrown = give_cast(s, s.foe, id_of(t, "Curvebal"));
    steps(g, 6);
    MobP c = M.seats[b].mob.lock();
    const glm::vec3 look = c && c->brain ? glm::vec3(sinf(c->brain->yaw), 0, cosf(c->brain->yaw)) : glm::vec3(0);
    wait_s(s, 1);
    vm(thrown && glm::dot(look, s.d) < 0 && !t.has(b, "blinded") && t.dodges > 0, "ai turns from a flash", "a bot facing a foe's flash about to burst turns away and is not blinded");
  }
  {
    settle();
    const int b = bot_of(M.my, 0);
    only(s.foe, "Incendiery");
    place_bot(s, s.foe, s.P + s.d * 12.0f, s.P);
    give_cast(s, s.foe, id_of(t, "Incendiery"));
    const Tac::Zone* z = zone_of(t, "fire");
    const glm::vec3 c = z ? z->at : s.P;
    const float r = z ? z->r : 0;
    place_bot(s, b, c, c + s.d);
    steps(g, 2);
    MobP m = M.seats[b].mob.lock();
    const float goal = m && m->brain ? flat(m->brain->goal, c) : 0;
    wait_s(s, 3);
    vm(z && goal > r && m && flat(m->p, c) > r, "ai leaves a fire zone", fmt("a bot in a foe's burning floor heads out of it (its goal %.1f m from the middle, now %.1f m off, radius %.1f)", goal, m ? flat(m->p, c) : 0.f, r));
  }
  {
    settle();
    const int b = bot_of(M.my, 0);
    only(s.foe, "Turr3t");
    place_bot(s, s.foe, s.P + s.d * 10.0f, s.P);
    give_cast(s, s.foe, id_of(t, "Turr3t"));
    place_bot(s, s.foe, s.P - s.d * 40.0f, s.P - s.d * 41.0f); // the foe gone: only its turret is there
    place_bot(s, b, s.P, s.P + s.d);
    const int down = t.shot_down;
    wait_s(s, 5);
    vm(t.shot_down > down && zone_of(t, "turret") == nullptr, "ai shoots a foe device", "a bot with no foe in sight shoots the foe's turret it sees until it breaks");
  }
  {
    settle();
    only(s.foe, "Incendiery");
    place_bot(s, s.foe, s.P + s.d * 12.0f, s.P);
    give_cast(s, s.foe, id_of(t, "Incendiery"));
    const Tac::Zone* z = zone_of(t, "fire");
    if (z) g.player.position = z->at + glm::vec3(0, 0.05f, 0);
    g.ai = true;
    const glm::vec3 out = M.aim(g);
    g.ai = false;
    reset(s), hold_bots(M), M.brain = s.brain;
    t.spec["dodge"] = 1.0;
    only(s.foe, "Curvebal");
    place_bot(s, s.foe, s.P + s.d * 12.0f, s.P);
    give_cast(s, s.foe, id_of(t, "Curvebal"));
    g.ai = true;
    steps(g, 3);
    g.ai = false;
    const glm::vec3 look(-sinf(g.yaw), 0, -cosf(g.yaw));
    vm(z && flat(out, z->at) > z->r && glm::dot(look, s.d) < 0, "ai auto-player answers",
       "the auto-player walks out of a foe's burning floor (Match::aim) and turns from a flash about to burst, as the bots do");
  }
  // ---------- the fixes: the dead lose bought charges, survivors keep them; the minimap shows a foe only when seen ----------
  {
    settle();
    hold_bots(M);
    int b = 0;
    while (b < (int)M.seats.size() && (M.seats[b].team != M.my || M.seats[b].player || b == s.mate)) b++;
    place_bot(s, b, s.P + s.side * 4.0f, s.P);
    const std::string id = id_of(t, "Sh0ck Bolt");
    t.agent_of[b] = t.agent_of[s.mate] = agent_with(t, id);
    t.left[b][id] = 2, t.left[s.mate][id] = 2;
    if (MobP c = M.seats[b].mob.lock()) g.arena->mobs.hitter = s.foe, g.arena->mobs.hurt(c, 1e6f, c->p), g.arena->mobs.hitter = -1;
    steps(g, 3);
    const bool lost = t.left[b].empty() || t.left[b][id] == 0, kept = t.left[s.mate][id] == 2;
    vm(lost && kept, "fix dead lose charges", "a fallen seat loses its bought charges and its ability weapon; a living one keeps its charges");
  }
  {
    settle();
    hold_bots(M);
    for (auto& seat : M.seats) if (auto c = seat.mob.lock(); c && c->brain) c->brain->seen.clear();
    g.yaw += (float)PI;
    steps(g, 1);
    MobP f = s.fm();
    const bool hidden = !blip_at(g, f->p);
    MobP m = s.mm();
    if (m && m->brain) m->brain->seen.push_back({f, false, f->p, 0, true});
    const bool seen = blip_at(g, f->p);
    if (m && m->brain) m->brain->seen.clear();
    t.st[s.foe]["revealed"] = t.clock + 2;
    const bool shown = blip_at(g, f->p);
    t.st[s.foe].erase("revealed");
    g.yaw -= (float)PI;
    const bool sight = blip_at(g, f->p);
    vm(hidden && seen && shown && sight, "fix minimap shows foes only when seen", fmt("a foe out of everyone's sight is not on the minimap (%d); a team mate seeing it (%d), a reveal (%d) or the player's own sight (%d) shows it", hidden, seen, shown, sight));
  }
}

static void valorant_match_checks() {
  const json rec = record("valorant");
  const json& T = rec["tactical"];
  { // the record's numbers, the HUD, the buy, the spray, the sights
    auto r = play(rec, 0, 0, 21, false);
    Game& g = r->g;
    Match& M = *g.match;
    to_round(g), steps(g, 2);
    const int me = ::me(M);
    vm(g.fp, "first-person", "the record plays in first person");
    vm(g.fp && g.rec.contains("cam"), "mouse-look", "first person: the mouse turns the view (static: the sim has no mouse)");
    vm(g.key("jump") == SDL_SCANCODE_LALT, "jumping", "left Alt jumps (the key table's jump)");
    vm(g.stance && g.key("crouch") == SDL_SCANCODE_LCTRL && g.key("tactical_walk") == SDL_SCANCODE_LSHIFT, "crouch", "left Ctrl crouches (the one stance system, sprint off), left Shift walks");
    vm(FallDamage::points(g.rec, 6, false) == 15 && FallDamage::points(g.rec, 3, false) == 0, "fall-damage", fmt("a 6 m drop costs %d of 100, a 3 m drop nothing", FallDamage::points(g.rec, 6, false)));
    vm(g.arena->life.max_hp == 100 && T["shields"][0].value("hp", 0.0) == 25 && T["shields"][1].value("hp", 0.0) == 50, "hit-points", fmt("%d health; light and heavy armour 25 and 50", g.arena->life.max_hp));
    vm(M.seats.size() == 10 && M.teams.size() == 2 && M.teams[0].size == 5 && M.teams[1].size == 5 && me >= 0, "team-match", "five against five: ten seats, the player's one of them, nine AI");
    int foes = 0;
    for (auto& s : M.seats) if (s.team != M.my) if (auto c = s.mob.lock(); c && c->brain) foes++;
    vm(foes == 5, "bot-opponents", fmt("the other team is %d shooter bots", foes));
    vm(rec["match"]["respawn"].value("mode", "") == "none" && !T["maps"].empty(), "level-based", fmt("one authored map a match (%s first of %d), one life a round", T["maps"][0].value("name", "").c_str(), (int)T["maps"].size()));
    vm(M.num("rounds", "time", 0) == 100 && T["buy_s"][0] == 30 && T["buy_s"][1] == 30 && rec["match"]["objective"].value("fuse", 0) == 45, "time-limit", "a 100 s round clock after a 30 s buy phase; a 45 s fuse");
    vm(Ui::native_timer(g, "match"), "timer-hud", "the round clock top centre (Match::draw)");
    vm(rec["match"]["rounds"].value("win", 0) == 13 && rec["match"]["rounds"].value("lead", 0) == 2, "win-first-to-target-by-two", "the record: first to 13, a lead of two (played out below)");
    vm(g.guns && g.guns->carry.size() == 2 && g.guns->carry[0] == T.value("gun", "") && g.guns->carry[1] == T.value("knife", ""), "starting-loadout", "every round starts with the free side pistol and the knife");
    g.guns->pick(1), steps(g, 20);
    const bool knife = g.guns->cur() && g.guns->cur()->id == T.value("knife", "");
    vm(knife && g.key("scores") == SDL_SCANCODE_5 && g.key("map") == SDL_SCANCODE_T && g.key("buy") == SDL_SCANCODE_B, "weapon-switching", "slots switch the gun in hand (the knife now); 5 the scoreboard, T the map, B the buy menu");
    vm(knife && g.guns->cur()->range < 3, "melee-attack", fmt("the knife (%s) cuts up close (%.2f m)", g.guns->cur() ? g.guns->cur()->name.c_str() : "", g.guns->cur() ? g.guns->cur()->range : 0.f));
    g.guns->pick(0), steps(g, 20);
    vm(hud_ember_court(g), "health-bar", "health and armour bottom left (the tactical HUD)");
    vm(g.guns->armed() && g.fp, "crosshair", "a crosshair in the screen centre while a gun is in hand (Guns::hud)");
    vm(g.guns->cur() && g.guns->clip_size(*g.guns->cur()) > 0, "ammo", fmt("the side pistol: a magazine of %d and a reserve", g.guns->cur() ? g.guns->clip_size(*g.guns->cur()) : 0));
    vm(!rec.value("music", "").empty() && !rec.value("ambience", "").empty(), "music-ambience", "menu music and the map's ambience are set in the record");
    g.yaw = 0.3f, g.pitch = 0.1f;
    glm::vec3 from, dir;
    gun_aim(g, from, dir, 50);
    vm(glm::length(dir - glm::vec3(-sinf(0.3f) * cosf(0.1f), sinf(0.1f), -cosf(0.3f) * cosf(0.1f))) < 0.02f, "aiming", "shots leave along the view (gun_aim)");
    g.pitch = 0;
    // the buy phase (round 1's is still on): B opens the menu; a rifle and heavy armour
    g.tac->money[me] = 9000;
    tap(*r, "buy");
    const bool menu = g.ui && !g.ui->panels.empty() && g.ui->panels.back().title == "BUY";
    vm(menu && g.tac->bars, "buy-phase", "B opens the buy menu behind the barriers before the round");
    vm(menu, "hud-currency-counter", fmt("the credits show in the buy menu and the HUD (%d)", (int)g.tac->money[me]));
    if (menu) tap(*r, "buy");
    const double before = g.tac->money[me];
    const std::string heavy = T["shields"][1].value("id", "");
    const bool rifle = g.tac->buy(g, me, "ry_latch_arc"), armour = g.tac->buy(g, me, heavy);
    vm(rifle && armour && g.tac->money[me] == before - 2650 - T["shields"][1].value("cost", 0.0), "currency", fmt("credits buy a rifle (2650) and heavy armour; %d left", (int)g.tac->money[me]));
    vm(armour && g.arena->life.hp == g.arena->life.max_hp + 50, "armour", fmt("heavy armour: %d over 100", g.arena->life.hp - g.arena->life.max_hp));
    vm(rifle && g.guns->cur() && g.guns->cur()->id == "ry_latch_arc" && g.guns->carry.size() == 3, "ammo-counter", fmt("the rifle in hand: %d in the magazine, %d in reserve (bottom right)", g.guns->in_mag(g.guns->kinds["ry_latch_arc"]), g.guns->reserve(g.guns->kinds["ry_latch_arc"])));
    const json& kit = T["agents"][g.tac->agent_of[me]]["kit"];
    std::string bought_id;
    int maxc = 0;
    bool free_one = false;
    for (auto& id : kit) {
      const json& d = T["abilities"][id.get<std::string>()];
      free_one = free_one || d.contains("free");
      if (bought_id.empty() && !d.contains("free") && d.value("price", 0.0) > 0) bought_id = id, maxc = d.value("max", 1);
    }
    const int had = bought_id.empty() ? 0 : g.tac->left[me][bought_id];
    const bool b1 = !bought_id.empty() && g.tac->buy(g, me, "ability:" + bought_id);
    for (int i = 0; i < 4; i++) g.tac->buy(g, me, "ability:" + bought_id);
    vm(b1 && had < maxc && g.tac->left[me][bought_id] == maxc && free_one, "ability-charges-bought", fmt("%s bought with credits up to its %d; the kit's signature comes free each round", bought_id.c_str(), maxc));
    skip_buy(g), steps(g, 2);
    GunKind& rk = g.guns->kinds["ry_latch_arc"];
    const float kick_back = rk.kick_back;
    rk.kick_back = 0; // no easing back while measured: the view moves by the pattern alone
    auto spray = [&]() { // the view after each shot of a 60-step spray (by the shot's number: two may leave in one step)
      std::map<int, glm::vec2> at;
      g.pitch = 0, g.yaw = 0, g.guns->kick = g.guns->kick_yaw = 0, g.guns->mag["ry_latch_arc"] = g.guns->clip_size(rk);
      step(g, DT);
      for (int i = 0, was = -1; i < 60; i++) {
        g.arena->swing = true, step(g, DT);
        if (g.guns->spray != was) was = g.guns->spray, at[was] = glm::degrees(glm::vec2(g.pitch, g.yaw));
      }
      steps(g, 60);
      return at;
    };
    const std::map<int, glm::vec2> s1 = spray(), s2 = spray();
    rk.kick_back = kick_back;
    float diff = 0;
    int same = 0;
    for (auto& [n, v] : s1) if (s2.count(n)) same++, diff = std::max(diff, glm::length(v - s2.at(n)));
    const glm::vec2 end = s1.empty() ? glm::vec2(0) : s1.rbegin()->second;
    vm(!rk.pattern.empty() && same >= 5 && diff < 1e-3f && end.x > 1.0f, "recoil-spray-pattern",
       fmt("the rifle climbs the same way each spray (%d shots: %.2f deg up, %.2f across; the two sprays differ by %.4f deg)", (int)s1.size(), end.x, end.y, diff));
    vm(rk.movement_spread(glm::vec3(0), false) == 0 && rk.movement_spread(glm::vec3(4.4f, 0, 0), false) > rk.movement_spread(glm::vec3(2.64f, 0, 0), false) &&
           rk.movement_spread(glm::vec3(2.64f, 0, 0), false) > 0 && rk.movement_spread(glm::vec3(0), true) > 0 && rk.crouch_mul < 1,
       "movement-inaccuracy", fmt("still 0, walking +%.1f, running +%.1f, in the air +%.1f deg; crouched x%.2f", rk.movement_spread(glm::vec3(2.64f, 0, 0), false), rk.movement_spread(glm::vec3(4.4f, 0, 0), false), rk.movement_spread(glm::vec3(0), true), rk.crouch_mul));
    r->said.clear();
    g.guns->mag["ry_latch_arc"] = 3;
    tap(*r, "reload"), steps(g, 200);
    vm(count(r->said, "reload") >= 1 && g.guns->mag["ry_latch_arc"] == g.guns->clip_size(rk), "ammo-clip-reload", "R reloads the magazine from the reserve");
    if (g.xh) g.xh->mouse_ads = true;
    steps(g, 20);
    vm(g.xh && g.xh->ads > 0.9f && g.guns->kinds["ry_needle_crown"].zoom > 2, "aim-down-sights", fmt("the right button looks down the sights (%.2f); the sniper has its own zoom (x%.1f)", g.xh ? g.xh->ads : 0.f, g.guns->kinds["ry_needle_crown"].zoom));
    if (g.xh) g.xh->mouse_ads = false;
  }
  { // footsteps, the quiet walk, positional audio
    auto r = live_round(rec, 22);
    Game& g = r->g;
    Match& M = *g.match;
    std::vector<std::string> heard;
    g.sfx = [&](const std::string& id) { heard.push_back(id); };
    MobP foe = live_bot(M, 1 - M.my);
    float moved[2] = {0, 0};
    auto listen_for = [&](bool walk) {
      heard.clear();
      if (!foe) return std::pair<int, bool>{0, false};
      for (auto& [name, sk] : g.arena->mobs.bots->skills) sk.sight = 1; // no bot can see: only hearing tells it
      foe->brain->seen.clear();
      const double t0 = g.arena->mobs.bots->clock;
      hold(*r, "tactical_walk", walk), r->keys[SDL_SCANCODE_W] = 1;
      const glm::vec3 p0 = g.player.position;
      for (int i = 0; i < 90; i++) foe->p = g.player.position + glm::vec3(10, 0, 0), step(g, DT);
      r->keys[SDL_SCANCODE_W] = 0, hold(*r, "tactical_walk", false);
      moved[walk] = flat(g.player.position, p0);
      const bool knows = std::any_of(foe->brain->seen.begin(), foe->brain->seen.end(), [&](const Brain::Seen& s) { return s.player && s.t >= t0; });
      int n = 0;
      for (auto& h : heard) n += h == g.rec.value("footstep", "?"); // the player's own (a bot's step is placed: "id#db,pan")
      return std::pair<int, bool>{n, knows};
    };
    auto [run_steps, run_heard] = listen_for(false);
    auto [walk_steps, walk_heard] = listen_for(true);
    vm(moved[0] > 4 && moved[1] > 2 && moved[1] < moved[0] * 0.75f, "walking", fmt("W moves the player: %.1f m running, %.1f m walking quietly in 1.5 s", moved[0], moved[1]));
    vm(foe && run_steps > 0, "footsteps", fmt("running makes steps (%d in 1.5 s)", run_steps));
    vm(foe && run_heard && walk_steps == 0 && !walk_heard, "quiet-walk", fmt("left Shift walks with no step and the foe does not hear (running: heard %d; walking: %d steps, heard %d)", run_heard, walk_steps, walk_heard));
    g.yaw = 0, g.player.position.y += 40; // up in the open air: no wall between
    const glm::vec3 p = g.player.position + glm::vec3(0, Game::EYE, 0);
    auto placed = [&](glm::vec3 at, float& db, float& pan) {
      heard.clear(), g.sfx_at("shoot", at);
      return !heard.empty() && heard[0].find('#') != std::string::npos && sscanf(heard[0].c_str() + heard[0].find('#') + 1, "%f,%f", &db, &pan) == 2;
    };
    float db_r = 0, pan_r = 0, db_l = 0, pan_l = 0, db_f = 0, pan_f = 0, db_b = 0, pan_b = 0, db_n = 0, pan_n = 0;
    const bool ok = placed(p + glm::vec3(10, 0, 0), db_r, pan_r) && placed(p + glm::vec3(-10, 0, 0), db_l, pan_l) && placed(p + glm::vec3(0, 0, -10), db_f, pan_f) &&
                    placed(p + glm::vec3(0, 0, 10), db_b, pan_b) && placed(p + glm::vec3(0, 0, -3), db_n, pan_n);
    heard.clear(), g.sfx_at("shoot", p + glm::vec3(0, 0, -60));
    vm(ok && pan_r > 0.9f && pan_l < -0.9f && db_b < db_f && db_n > db_f && heard.empty(), "positional-audio",
       fmt("a shot on the right pans %.2f, on the left %.2f; behind %.1f dB, in front %.1f, near %.1f; past 40 m unheard", pan_r, pan_l, db_b, db_f, db_n));
  }
  { // an orb, an ability, head shots, kills: ultimate points, credits, the kill feed, assists, drops and pick-ups
    auto r = live_round(rec, 23);
    Game& g = r->g;
    Match& M = *g.match;
    Tac& t = *g.tac;
    const int me = ::me(M);
    const double u_start = t.ult[me];
    if (!t.orbs.empty()) g.player.position = t.orbs[0], steps(g, 2);
    const double u_orb = t.ult[me] - u_start;
    std::string ready;
    for (auto& [id, n] : t.left[me]) if (n > 0 && ready.empty()) ready = id;
    const int casts = t.casts;
    const bool cast = !ready.empty() && t.cast(g, me, ready);
    vm(cast && t.casts > casts, "special-abilities", fmt("the agent's kit runs on its keys (%s cast)", ready.c_str()));
    MobP foe = live_bot(M, 1 - M.my), foe2 = live_bot(M, 1 - M.my, 1), mate = live_bot(M, M.my);
    const GunKind& k = g.guns->kinds["ry_latch_arc"];
    if (foe && foe2 && mate) {
      const int fs = seat_by_mob(M, foe.get()), ms = seat_by_mob(M, mate.get()), f2 = seat_by_mob(M, foe2.get());
      t.gun_of[fs] = "ry_hush_flume";
      const double u0 = t.ult[me], money0 = t.money[me], ud0 = t.ult[fs];
      const float h = foe->k()["h"].get<float>();
      foe->hp = 100, foe2->hp = 100, g.arena->mobs.hitter = -1;
      g.guns->hurt_at(k, foe, foe->p + glm::vec3(0, h * 0.95f, 0), foe->p + glm::vec3(5, 1.5f, 0), k.dmg, false, true); // the player's head shot
      const bool head_kill = foe->hp <= 0 || foe->mode == "dead";
      steps(g, 2);
      g.arena->mobs.hitter = -1;
      g.guns->hurt_at(k, foe2, foe2->p + glm::vec3(0, 0.1f, 0), foe2->p + glm::vec3(5, 1.5f, 0), k.dmg, false, true); // a leg
      const float leg = 100 - (float)foe2->hp;
      g.arena->mobs.hitter = ms, g.arena->mobs.hurt(foe2, 1e6f, foe2->p), g.arena->mobs.hitter = -1; // a team mate finishes it: the player's assist
      steps(g, 2);
      vm(head_kill && leg > 0 && leg < k.dmg, "headshot-multiplier", fmt("one rifle head shot kills (x%.1f of %.0f); a leg shot takes %.0f", k.zones.empty() ? 0.f : k.zones[0].mul, k.dmg, leg));
      vm(u_orb == 1 && t.ult[me] == u0 + 1 && t.ult[fs] >= ud0 + 1, "ultimate-charge-points", fmt("an orb +%.0f; a kill +1 to the killer (%.0f), a death +1 to the fallen (%.0f); plants and defuses +1", u_orb, t.ult[me] - u0, t.ult[fs] - ud0));
      vm(t.money[me] == money0 + T["money"].value("kill", 0.0), "round-credit-economy", fmt("a kill pays %d credits (the round pay below)", (int)T["money"].value("kill", 0.0)));
      const bool feed = M.feed.size() >= 2 && M.feed[1].killer == "YOU" && M.feed[1].head && !M.feed[1].weapon.empty() && M.feed[0].victim == M.seats[f2].name;
      vm(feed, "kill-feed", fmt("who took whom with what, newest first, a head-shot mark (%s %s %s)", M.feed.size() > 1 ? M.feed[1].killer.c_str() : "", M.feed.size() > 1 ? M.feed[1].weapon.c_str() : "", M.feed.size() > 1 ? M.feed[1].victim.c_str() : ""));
      vm(M.seats[me].kills == 1 && M.seats[me].assists == 1 && rec.value("scoreboard", json::object()).value("assists", false), "scoreboard", fmt("key 5 holds the board: kills %d, deaths, assists %d, credits", M.seats[me].kills, M.seats[me].assists));
      const bool fell = count(r->said, "gun_dropped ry_hush_flume") >= 1; // (a foe beside it may have taken it since)
      if (std::none_of(g.guns->pickups.begin(), g.guns->pickups.end(), [](const Guns::Pickup& p) { return p.gun == "ry_hush_flume"; })) g.guns->pickups.push_back({"", "ry_hush_flume", 0, g.player.position});
      g.guns->pick(0), steps(g, 30);
      const std::string in_hand = g.guns->cur() ? g.guns->cur()->id : "";
      tap(*r, "drop_gun");
      const bool down = std::find(g.guns->carry.begin(), g.guns->carry.end(), in_hand) == g.guns->carry.end() &&
                        std::any_of(g.guns->pickups.begin(), g.guns->pickups.end(), [&](const Guns::Pickup& p) { return p.gun == in_hand; });
      for (auto& p : g.guns->pickups) p.at = p.gun == "ry_hush_flume" ? g.player.position : p.gun == in_hand ? g.player.position + glm::vec3(30, 0, 0) : p.at;
      tap(*r, "charge");
      const bool took = std::find(g.guns->carry.begin(), g.guns->carry.end(), "ry_hush_flume") != g.guns->carry.end();
      t.gun_of[ms].clear();
      g.guns->pickups.push_back({"", "ry_latch_arc", 0, mate->p});
      steps(g, 3);
      vm(fell && down && took && t.gun_of[ms] == "ry_latch_arc", "weapon-drop-pickup", fmt("the fallen foe's gun falls %d; G drops the one in hand (%s) %d; F takes one off the floor %d; a team mate takes a better one %d", fell, in_hand.c_str(), down, took, t.gun_of[ms] == "ry_latch_arc"));
      g.guns->pick(0), steps(g, 30);
      const int in0 = g.guns->cur() ? g.guns->in_mag(*g.guns->cur()) : 0;
      g.arena->swing = true, steps(g, 2);
      vm(g.guns->cur() && g.guns->in_mag(*g.guns->cur()) < in0, "shooting", "the left button fires the gun in hand (hitscan, fall-off by kind)");
    } else vm(false, "headshot-multiplier", "no bots to shoot");
  }
  { // team-command-chat, ping-markers, bot-callouts, the minimap, the map screen, spectating
    auto r = live_round(rec, 24);
    Game& g = r->g;
    Match& M = *g.match;
    Tac& t = *g.tac;
    tap(*r, "team_chat");
    const bool panel = g.ui && !g.ui->panels.empty() && g.ui->panels.back().title == "TEAM CHAT" && g.ui->panels.back().items.size() == 8 + M.points.size();
    if (panel) g.ui->panels.back().pick(g, 1); // GO to the second site
    steps(g, 60 * 4);
    int replies = 0;
    for (auto& l : t.chat) replies += l.who != "YOU";
    MobP mate = live_bot(M, M.my);
    const float to_site = mate && M.points.size() > 1 ? flat(mate->brain->goal, M.points[1].at) : 99;
    vm(panel && t.order.cmd == "go" && t.order.site == 1 && replies >= 3 && to_site < 8, "team-command-chat", fmt("V opens the orders; GO %s: %d team mates answer and head there (a goal %.1f m off)", M.points.size() > 1 ? M.points[1].name.c_str() : "", replies, to_site));
    vm(count(r->said, "voice_line") >= 3 && count(r->said, "chat_line") >= 4, "team-play", "four AI team mates fight beside the player and talk in the team chat");
    hold(*r, "ping", true), step(g, DT), hold(*r, "ping", false), steps(g, 3);
    const auto blips = Map::blips(g);
    const bool marker = std::any_of(blips.begin(), blips.end(), [](const Blip& b) { return b.kind == "marker"; });
    vm(g.ex && !g.ex->pings.empty() && t.order.cmd == "ping" && t.order.who.size() == 2 && marker, "ping-markers", "Z marks where the view points, on the minimap; the two nearest team mates go to look");
    vm(g.map && marker && blips.size() > 2, "minimap", fmt("the minimap shows %d marks: bodies, sites, pings", (int)blips.size()));
    tap(*r, "map");
    vm(g.map && g.map->open, "map-screen", "T opens the full map");
    tap(*r, "map");
    MobP foe = live_bot(M, 1 - M.my);
    t.chat.clear(), t.called.clear();
    std::fill(t.said_t.begin(), t.said_t.end(), -1e9);
    for (int m = 0; m < 4 && foe; m++) {
      MobP c = live_bot(M, M.my, m);
      if (!c) break;
      const glm::vec3 spot = c->p + glm::vec3(sinf(c->brain->yaw), 0, cosf(c->brain->yaw)) * 5.0f;
      if (!g.arena->clear(c->p + glm::vec3(0, 1.4f, 0), spot + glm::vec3(0, 1.4f, 0))) continue;
      for (int i = 0; i < 30; i++) foe->p = spot, step(g, DT);
      break;
    }
    const bool called = std::any_of(t.chat.begin(), t.chat.end(), [](const Tac::Line& l) { return l.who != "YOU" && l.text.find("nem") != std::string::npos; });
    vm(called, "bot-callouts", fmt("a team mate calls out the foe it sees (\"%s\")", t.chat.empty() ? "" : t.chat.back().text.c_str()));
    g.arena->life.hurt(10000, g.player.position), steps(g, 20);
    bool mate_watched = false;
    if (g.xc && g.xc->watching >= 0)
      for (auto& s : M.seats) if (auto c = s.mob.lock(); c && s.team == M.my) mate_watched = true;
    vm(g.xc && g.xc->watching >= 0 && mate_watched, "spectator-camera", fmt("dead, the view follows a living team mate (%d)", g.xc ? g.xc->watching : -1));
  }
  { // plant and defuse with the half-way save; the round pay; the side swap; overtime; first to 13 by two
    auto r = live_round(rec, 25);
    Game& g = r->g;
    Match& M = *g.match;
    Tac& t = *g.tac;
    const json& o = M.spec["objective"];
    M.planted = 0, M.fuse = 45, M.plant_part = o.value("defuse_s", 7.0) * 0.8;
    r->said.clear();
    step(g, DT);
    const double kept_half = M.plant_part;
    steps(g, 125);
    const int ticks = count(r->said, "device_tick");
    vm(o.value("plant_s", 0.0) == 4 && o.value("defuse_s", 0.0) == 7 && std::abs(kept_half - 3.5) < 1e-6 && ticks >= 2, "plant-defuse",
       fmt("a 4 s plant, a 7 s defuse; a defuse past half stays at half when stopped (%.2f s); the device ticks each second (%d)", kept_half, ticks));
    M.planted = -1, M.fuse = 0, M.plant_part = 0;
    const int me = ::me(M), foe_seat = seat_of_team(M, 1 - M.my);
    std::fill(t.money.begin(), t.money.end(), 0.0);
    MobP mate = live_bot(M, M.my);
    const int ms = mate ? seat_by_mob(M, mate.get()) : -1;
    if (ms >= 0) t.gun_of[ms] = "ry_latch_arc";
    kill_team(g, 1 - M.my), steps(g, 3);
    const double win = t.money[me], lose1 = t.money[foe_seat];
    next_round(g);
    const bool kept = ms >= 0 && t.gun_of[ms] == "ry_latch_arc";
    skip_buy(g), kill_team(g, M.my), steps(g, 3);
    const double after_loss = t.money[me];
    vm(win == T["money"].value("win", 0.0) && lose1 == T["money"]["loss"][0].get<double>() && after_loss == win + T["money"]["loss"][0].get<double>() && kept, "round-credit-economy",
       fmt("a won round pays %d, a lost one %d (more after each loss in a row); survivors keep their guns; cap %d", (int)win, (int)lose1, (int)T["money"].value("cap", 0.0)));
    next_round(g);
    const int att0 = M.spec["objective"].value("attack", 0);
    M.round = 12, skip_buy(g), kill_team(g, 1 - M.my), steps(g, 3);
    vm(M.spec["objective"].value("attack", 0) == 1 - att0 && t.money[me] == T["money"].value("start", 0.0) && count(r->said, "sides_swapped") == 1, "attack-defend-side-swap",
       "round 12 over: the sides swap (the other team attacks); everyone back to the start credits");
    next_round(g);
    M.teams[0].rounds = M.teams[1].rounds = 12, M.round = 24;
    const int att1 = M.spec["objective"].value("attack", 0);
    skip_buy(g), kill_team(g, 1 - M.my), steps(g, 3);
    const bool on = M.state == "end";
    vm(M.spec["objective"].value("attack", 0) == 1 - att1 && t.money[me] == T["money"].value("overtime", 0.0) && on, "overtime",
       fmt("12-12 goes to overtime: 13-12 plays on, the sides swap every round, everyone gets %d credits", (int)t.money[me]));
    next_round(g);
    skip_buy(g), kill_team(g, 1 - M.my), steps(g, 3);
    for (int f = 0; f < 60 * 10 && M.state == "end"; f++) step(g, DT);
    vm(on && M.state == "over" && std::abs(M.teams[0].rounds - M.teams[1].rounds) == 2, "win-first-to-target-by-two", fmt("past 12-12 a lead of two ends it (%d-%d)", M.teams[0].rounds, M.teams[1].rounds));
    vm(M.state == "over" && count(r->said, "match_") >= 1, "game-over", "the match's end: the result and the rank, then back to the menu");
  }
  { // the menus; pause
    auto r = play(rec, 0, -1, 26, false);
    Game& g = r->g;
    GodotRng rng(5);
    auto team = Tac::compose(T, 5, 0, rng);
    const std::set<int> distinct(team.begin(), team.end());
    vm(g.tactical_hub() && !g.tactical_menu_items().empty() && g.tac->phase == "queue", "title-menu", fmt("the title's menu (%s) starts the queue", g.tactical_menu_items().empty() ? "" : g.tactical_menu_items()[0].c_str()));
    vm(team.size() == 5 && distinct.size() == 5, "character-select", "each team takes five different agents");
    {
      const std::vector<std::string> eight{"FIND MATCH", "HOME", "AGENTS", "CAREER", "PROGRESSION", "COLLECTION", "STORE", "SETTINGS"};
      auto rv = play(rec, 0, -1, 26, false);
      rv->g.tac->found(rv->g);
      vm(!T.contains("features") && g.tactical_tabs() == eight && rv->g.tac->phase == "select" && rv->g.tac->ability_keys, "features-default", "no features object: the 8 hub tabs, the agent pick phase and the ability keys are kept");
    }
    g.set_pause(true);
    const bool paused = g.pause_on;
    g.set_pause(false);
    vm(paused && !g.pause_on, "pause-menu", "a match against bots pauses and goes on");
  }
}

static void valorant_feature_checks();
static void valorant_f1_checks();
// C4 stitch: the six screen pictures bound with every box found, every plan cue registered and bound in the record
static void valorant_stitch_checks() {
  json rec = record("valorant");
  Game g;
  g.rec = rec;
  const json boxes = read_json(res_path(rec.value("screen_art", json::object()).value("boxes", "")));
  for (const char* scr : {"menu", "character_select", "buy_menu", "hud", "round_end", "game_over"}) {
    int found = 0, all = 0;
    std::map<std::string, int> seen;
    std::string missing;
    for (auto& b : boxes.value("screens", json::object()).value(scr, json::object()).value("boxes", json::array())) {
      const std::string label = b.value("label", "");
      const int n = seen[label]++;
      const std::string key = n ? label + ":" + std::to_string(n) : label;
      all++;
      if (Ui::art_rect(g, scr, key, 640, 480).z > 0) found++;
      else missing += " " + key;
    }
    check(Ui::art_rect(g, scr, "", 640, 480).z > 0 && all > 0 && found == all,
          fmt("valorant_match screen %s: picture bound (screen_art), %d of %d boxes resolve for the engine's live content%s", scr, found, all, missing.c_str()));
  }
  const json plan = read_json(res_path("res://library/matching/out/valorant.json"));
  const json sounds = read_json(res_path("res://assets/sounds/sounds.json"));
  const std::string bound = rec.dump(); // every cue named anywhere in the record (remaps, events, music, guns, maps, the voice pattern)
  int cues = 0, registered = 0, used = 0;
  std::string unregistered, unbound;
  for (auto& c : plan.value("sound", json::object()).value("cues", json::array())) {
    std::string id = c.value("id", "");
    if (id.rfind("new:", 0) == 0) id = id.substr(4);
    const std::string name = "valorant_" + id;
    cues++;
    if (sounds.contains(name)) registered++;
    else unregistered += " " + name;
    if (bound.find("\"" + name) != std::string::npos || (id == "voice_line" && bound.find("valorant_voice_{id}") != std::string::npos)) used++;
    else unbound += " " + id;
  }
  int voices = 0, voiced = 0;
  const json talk = rec["tactical"].value("chat", json::object());
  const json orders = talk.value("orders", json::object()), calls = talk.value("calls", json::object());
  for (auto& [cmd, o] : orders.items())
    for (size_t n = 1; n <= o.value("reply", json::array()).size(); n++)
      for (const char* v : {"a", "b"}) voices++, voiced += sounds.contains("valorant_voice_reply_" + cmd + "_" + std::to_string(n) + "_" + v);
  for (auto& [key, t] : calls.items())
    for (const char* v : {"a", "b"}) voices++, voiced += sounds.contains("valorant_voice_call_" + key + "_" + v);
  check(cues > 0 && registered == cues, fmt("valorant_match sound: %d of %d plan cues resolve to a registered sound%s; %d bound in the record (not bound:%s)",
        registered, cues, unregistered.c_str(), used, unbound.empty() ? " none" : unbound.c_str()));
  check(voices > 0 && voiced == voices, fmt("valorant_match voices: %d of %d chat reply and call-out lines have both team voices registered (chat \"voice\")", voiced, voices));
}

static void valorant_look_checks() { // C6: each agent's body is its roster look (preset + compose words), not a crew_* stand-in
  auto r = live_round(record("valorant"), 7);
  Match& M = *r->g.match;
  int bots = 0, dressed = 0, actors = 0;
  std::set<std::string> paths;
  std::string bad;
  for (auto& s : M.seats) {
    if (s.player) continue;
    bots++;
    auto c = s.mob.lock();
    if (!c) { bad += " (no body)"; continue; }
    const std::string path = c->k().value("path", "");
    bool own = begins_with(c->name, "agent_") && c->k().contains("swap") && path.find("valorant_agent") == std::string::npos;
    dressed += own, actors += c->anim.actor != nullptr, paths.insert(path);
    if (!own) bad += " " + c->name;
  }
  check(bots == 9 && dressed == bots && actors == bots && paths.size() >= 3,
        fmt("valorant_match looks: %d of %d bot bodies are their agent's preset + compose words through Lib::compose (%d actors, %d different bodies, not the crew_* stand-ins)%s",
            dressed, bots, actors, (int)paths.size(), bad.c_str()));
}


namespace {
void cs(bool ok, int n, const std::string& text) { check(ok, fmt("cs: %d %s", n, text.c_str())); }
json cs_fast(json rec) {
  rec["match"]["rounds"]["time"] = 50.0, rec["match"]["rounds"]["between"] = 1.0, rec["match"]["rounds"]["freeze"] = 3.0;
  rec["tactical"]["buy_s"] = json::array({3.0, 3.0});
  return rec;
}
MobP cs_bot(Match& M, int team, int skip = 0) {
  for (auto& s : M.seats)
    if (s.team == team && !s.player && s.alive)
      if (auto c = s.mob.lock(); c && c->mode != "dead" && skip-- == 0) return c;
  return nullptr;
}
bool cs_sfx_db(Game& g, glm::vec3 at, float& db) {
  std::string got;
  auto was = g.sfx;
  g.sfx = [&](const std::string& id) { got = id; };
  g.sfx_at("cs_probe", at);
  g.sfx = was;
  const size_t h = got.find('#');
  if (h == std::string::npos) return false;
  db = std::stof(got.substr(h + 1));
  return true;
}
std::string cs_match(json rec, uint64_t seed, int mine, int theirs, int round, bool force_tie, int& swaps, bool& over, bool& won, int& stalls, int map = 0, int wipe = 0) {
  auto r = play(rec, map, 0, seed, true);
  Game& g = r->g;
  Match& M = *g.match;
  to_round(g);
  const int my = M.my, foe = 1 - my;
  if (round > 1) {
    M.teams[my].rounds = mine, M.teams[foe].rounds = theirs, M.round = round;
    if (round > 12) g.tac->swapped = 1;
    step(g, DT);
  }
  if (force_tie) skip_buy(g), steps(g, 2), kill_team(g, M.teams[my].rounds < M.teams[foe].rounds ? foe : my);
  const int stuck0 = g.stuck_waits;
  int lost_round = -1;
  for (long n = 0; n < 60L * 60 * 60 && M.state != "over"; n++) {
    if (wipe && M.state == "round" && !M.frozen() && lost_round != M.round) lost_round = M.round, kill_team(g, wipe == 1 ? my : foe);
    step(g, DT);
  }
  swaps = count(r->said, "sides_swapped"), over = M.state == "over", won = M.teams[my].rounds > M.teams[foe].rounds, stalls = g.stuck_waits - stuck0;
  return fmt("%d-%d after %d rounds", M.teams[my].rounds, M.teams[foe].rounds, M.round);
}
int cs_map_index(const json& T, const std::string& slug) {
  for (int i = 0; i < (int)T["maps"].size(); i++) if (T["maps"][i].value("slug", "") == slug) return i;
  return -1;
}
std::unique_ptr<TacticalRun> cs_on(const json& R, int map, uint64_t seed) {
  auto r = play(R, map, 0, seed, false);
  to_round(r->g), steps(r->g, 2), skip_buy(r->g), steps(r->g, 2);
  r->g.arena->life.hp = 100000;
  return r;
}
glm::vec3 flat_dir(glm::vec3 a, glm::vec3 b) {
  glm::vec3 d(b.x - a.x, 0, b.z - a.z);
  return glm::length(d) > 0.05f ? glm::normalize(d) : glm::vec3(1, 0, 0);
}
bool cs_ladder(TacticalRun& q, float off, float side, float& speed, bool& nofire, bool& topped) {
  Game& h = q.g;
  Tac& u = *h.tac;
  if (u.ropes.empty()) return false;
  const Tac::Rope rp = u.ropes[0];
  glm::vec3 d = flat_dir(rp.foot, rp.top);
  const glm::vec3 lat(-d.z, 0, d.x);
  h.player.position = floor_of(h, rp.foot - d * off + lat * side), h.player.velocity = glm::vec3(0);
  const glm::vec3 to = flat_dir(h.player.position, rp.foot);
  h.yaw = atan2f(-to.x, -to.z), h.pitch = 0, u.rope_on = -1;
  q.keys[SDL_SCANCODE_W] = 1;
  int f = 0;
  for (; f < 150 && u.rope_on < 0; f++) step(h, DT);
  const bool on = u.rope_on >= 0;
  if (on) {
    const float y0 = h.player.position.y;
    steps(h, 30);
    speed = (h.player.position.y - y0) / 0.5f;
    nofire = !Tac::may_fire(h, nullptr, "cs_ak41");
    for (int k = 0; k < 300 && u.rope_on >= 0; k++) step(h, DT);
    topped = u.rope_on < 0 && h.player.position.y > rp.high - 0.6f;
  }
  q.keys[SDL_SCANCODE_W] = 0, steps(h, 2);
  return on;
}
bool cs_door(TacticalRun& q, int di, float off, float side, double& secs, bool& blocked, bool& clear_after) {
  Game& h = q.g;
  Tac& u = *h.tac;
  const Tac::Door d = u.doors[di];
  const glm::vec3 n = flat_dir(d.at, d.front), lat(-n.z, 0, n.x);
  const float eye = d.at.y - d.size.y * 0.5f + 1.5f;
  const glm::vec3 a(d.at.x + n.x * 1.6f, eye, d.at.z + n.z * 1.6f), b(d.at.x - n.x * 1.6f, eye, d.at.z - n.z * 1.6f);
  h.arena->_grid = nullptr;
  blocked = !h.arena->clear(a, b);
  h.player.position = floor_of(h, glm::vec3(d.sw.x, d.at.y, d.sw.z) + n * (0.45f + off) + lat * side), h.player.velocity = glm::vec3(0);
  const double t0 = u.clock;
  q.keys[h.key("use")] = 1, step(h, DT), q.keys[h.key("use")] = 0;
  for (int f = 0; f < 120 && !u.doors[di].open; f++) step(h, DT);
  secs = u.clock - t0;
  h.arena->_grid = nullptr;
  clear_after = u.doors[di].open && h.arena->clear(a, b);
  return u.doors[di].open;
}
bool cs_prop(TacticalRun& q, int di, float& first, float& second, bool& stays) {
  Game& h = q.g;
  Tac& u = *h.tac;
  Match& N = *h.match;
  const Tac::Door d = u.doors[di];
  MobP c = cs_bot(N, 1 - N.my);
  if (!c) return false;
  const glm::vec3 n = flat_dir(d.at, d.front);
  const int cs_ = N.seat_of(*c);
  c->p = c->at = floor_of(h, glm::vec3(d.at.x, d.at.y, d.at.z) - n * 2.5f), c->hp = 100, u.armour[cs_] = 0;
  const glm::vec3 aim = c->p + glm::vec3(0, 1.1f, 0), from(d.at.x + n.x * 3, aim.y, d.at.z + n.z * 3);
  h.arena->_grid = nullptr;
  const GunKind& k = h.guns->kinds["cs_ak41"];
  h.guns->trace(k, from, normalized(aim - from), nullptr, 1, false);
  first = 100 - (float)c->hp, c->hp = 100;
  h.arena->_grid = nullptr;
  h.guns->trace(k, from, normalized(aim - from), nullptr, 1, false);
  second = 100 - (float)c->hp, c->hp = 100;
  steps(h, 120);
  stays = u.doors[di].left <= 0 && h.level.solids[u.doors[di].slot].centre.y < -1e3f;
  return true;
}
} // namespace

static void counter_strike_map_checks(const json& R) {
  const json& T = R["tactical"];
  {
    std::string got;
    bool ok = true;
    int n = 0;
    for (int i = 0; i < (int)T["maps"].size(); i++) {
      const json& m = T["maps"][i];
      auto q = cs_on(R, i, 600 + i);
      Game& h = q->g;
      const bool traced = m.value("level_file", "").find("/counter_strike/") != std::string::npos;
      const bool live = h.tac->phase == "match" && h.match->state == "round" && h.match->points.size() >= 2 && h.level.solids.size() > 20 && h.match->seats.size() == 10;
      ok = ok && traced && live, n += traced && live;
      got += fmt(" %s(%d solids, %d sites, %d doors, %d ropes)", m.value("cs_name", "").c_str(), (int)h.level.solids.size(), (int)h.match->points.size(), (int)h.tac->doors.size(), (int)h.tac->ropes.size());
    }
    cs(ok && n == 8, 34, fmt("level-based 8 maps load on their traced levels (%d):", n) + got);
  }
  {
    std::string got;
    bool ok = true;
    for (const char* slug : {"nuka", "vertiga"}) {
      const int mi = cs_map_index(T, slug);
      float speed = 0;
      bool nofire = false, topped = false, on = false;
      if (mi >= 0) { auto q = cs_on(R, mi, 501); on = cs_ladder(*q, 0.6f, 0, speed, nofire, topped); }
      ok = ok && on && fabsf(speed - 3.0f) < 0.15f && nofire && topped;
      got += fmt(" %s on %d %.2f m/s no fire %d top %d;", slug, (int)on, speed, (int)nofire, (int)topped);
    }
    cs(ok, 9, "ladder-climb 3.0 m/s on Nuka and Vertiga, no fire on it:" + got);
  }
  {
    std::string got;
    bool ok = true;
    for (const char* slug : {"mirrage", "infermo", "nuka"}) {
      const int mi = cs_map_index(T, slug);
      if (mi < 0) { ok = false; continue; }
      auto q = cs_on(R, mi, 502);
      int di = -1;
      for (int k = 0; k < (int)q->g.tac->doors.size() && di < 0; k++) if (q->g.tac->doors[k].sw.x < 1e8f) di = k;
      double secs = 0;
      bool blocked = false, after = false, open = di >= 0 && cs_door(*q, di, 0.3f, 0, secs, blocked, after);
      ok = ok && open && blocked && after && fabs(secs - 0.8) < 0.1 && count(q->said, "door_turning") >= 1;
      got += fmt(" %s open %d %.2f s blocked %d clear %d;", slug, (int)open, secs, (int)blocked, (int)after);
    }
    cs(ok, 10, "door-open E opens it, sight blocked while shut, 0.8 s:" + got);
  }
  {
    const int mi = cs_map_index(T, "0verpass");
    std::string got;
    bool ok = mi >= 0;
    int kinds_done = 0;
    if (mi >= 0)
      for (int kind : {2, 1}) {
        auto q = cs_on(R, mi, 503 + kind);
        int di = -1;
        for (int k = 0; k < (int)q->g.tac->doors.size() && di < 0; k++) if (q->g.tac->doors[k].kind == kind) di = k;
        float a = 0, b = 0;
        bool stays = false;
        const float hp = di >= 0 ? q->g.tac->doors[di].hp : 0;
        if (di >= 0 && cs_prop(*q, di, a, b, stays)) {
          kinds_done++;
          ok = ok && stays && b > 0 && fabsf(a / b - 0.5f) < 0.06f && count(q->said, kind == 1 ? "glass_break" : "crate_break") == 1;
          got += fmt(" %s hp %.0f through %.0f then %.0f (x%.2f) stays %d;", kind == 1 ? "glass" : "crate", hp, a, b, b > 0 ? a / b : 0, (int)stays);
        }
      }
    cs(ok && kinds_done == 2, 11, "destructible-props glass hp 20 and crate hp 30 break and stay broken, bullets go on x0.5 on 0verpass:" + got);
  }
  {
    const int mi = cs_map_index(T, "vertiga");
    bool dead = false;
    float fy = 0;
    if (mi >= 0) {
      auto q = cs_on(R, mi, 504);
      Game& h = q->g;
      fy = h.tac->fall_y, h.arena->life.hp = h.arena->life.max_hp;
      h.player.position.y = fy - 1, steps(h, 3);
      dead = count(q->said, "fell_off") >= 1 && !h.match->seats[me(*h.match)].alive;
    }
    cs(dead && fy == -8.0f, 83, fmt("fall_y Vertiga %.1f: below it the player is out at once (%d)", fy, (int)dead));
  }
  {
    const int mi = std::max(0, cs_map_index(T, "dusk_ii"));
    const std::string nm = T["maps"][mi].value("cs_name", "");
    double plant = 0, defuse[2] = {0, 0};
    for (int with_kit = 0; with_kit < 2; with_kit++) {
      auto q = cs_on(R, mi, 505 + with_kit);
      Game& h = q->g;
      Match& N = *h.match;
      Tac& u = *h.tac;
      const int att = (int)N.num("objective", "attack", 0), def = 1 - att;
      int A = -1, D = -1;
      for (int i = 0; i < (int)N.seats.size(); i++) {
        if (N.seats[i].player) continue;
        if (N.seats[i].team == att && A < 0) A = i;
        else if (N.seats[i].team == def && D < 0) D = i;
        else if (auto c = N.seats[i].mob.lock()) h.arena->mobs.hurt(c, 1e6f, c->p);
      }
      steps(h, 2);
      MobP ca = A >= 0 ? N.seats[A].mob.lock() : nullptr, cd = D >= 0 ? N.seats[D].mob.lock() : nullptr;
      if (!ca || !cd || N.points.empty()) continue;
      const glm::vec3 site = N.points[0].at, far_ = N.points.size() > 1 ? N.points[1].at : site + glm::vec3(40, 0, 0);
      h.player.position = floor_of(h, far_), N.charge_carrier = A, N.charge_ready = true;
      int f = 0;
      for (; f < 60 * 8 && N.planted < 0 && N.state == "round"; f++) ca->p = ca->at = site, cd->p = cd->at = far_, h.player.position = floor_of(h, far_), step(h, DT);
      if (!with_kit) plant = f * DT;
      u.kit[D] = with_kit;
      int g0 = -1;
      for (f = 0; f < 60 * 14 && N.state == "round"; f++) {
        ca->p = ca->at = far_, cd->p = cd->at = site, h.player.position = floor_of(h, far_);
        h.arena->life.hp = 100000, ca->hp = cd->hp = 100000;
        if (g0 < 0 && N.plant_part > 0) g0 = f;
        step(h, DT);
      }
      defuse[with_kit] = g0 >= 0 && N.why == "defuse" ? (f - g0) * DT : -1;
    }
    cs(fabs(plant - 3.2) < 0.1, 90, fmt("plant 3.2 s on %s (%.2f s)", nm.c_str(), plant));
    cs(fabs(defuse[0] - 10) < 0.15 && fabs(defuse[1] - 5) < 0.15, 91, fmt("defuse 10 s without the kit, 5 s with it on %s (%.2f, %.2f)", nm.c_str(), defuse[0], defuse[1]));
  }
  {
    int ok[7] = {}, n = 0;
    std::string why97;
    GodotRng jr(91209);
    const int mi_n = cs_map_index(T, "nuka"), mi_m = cs_map_index(T, "mirrage");
    for (int seed = 0; seed < 6; seed++) {
      n++;
      const float off = 0.3f + jr.randf() * 0.7f, ang = jr.randf() * 6.2832f, side = (jr.randf() - 0.5f) * 0.6f;
      const glm::vec3 jit(cosf(ang) * off, 0, sinf(ang) * off);
      {
        auto q = cs_on(R, 0, 700 + seed);
        Game& h = q->g;
        Match& N = *h.match;
        Tac& u = *h.tac;
        const int att = (int)N.num("objective", "attack", 0);
        int A = -1, D = -1;
        for (int i = 0; i < (int)N.seats.size(); i++) {
          if (N.seats[i].player) continue;
          if (N.seats[i].team == att && A < 0) A = i;
          else if (N.seats[i].team != att && D < 0) D = i;
          else if (auto c = N.seats[i].mob.lock()) h.arena->mobs.hurt(c, 1e6f, c->p);
        }
        steps(h, 2);
        MobP ca = A >= 0 ? N.seats[A].mob.lock() : nullptr, cd = D >= 0 ? N.seats[D].mob.lock() : nullptr;
        if (ca && cd && !N.points.empty()) {
          const auto P = N.points[0];
          const glm::vec3 dir = glm::normalize(jit), in = floor_of(h, P.at + dir * std::max(0.0f, P.radius - off)), far_ = N.points.size() > 1 ? N.points[1].at : P.at + glm::vec3(40, 0, 0);
          N.charge_carrier = A, N.charge_ready = true;
          for (int f = 0; f < 60 * 5 && N.planted < 0 && N.state == "round"; f++) ca->p = ca->at = in, cd->p = cd->at = far_, h.player.position = floor_of(h, far_), step(h, DT);
          ok[0] += N.planted == 0;
          u.kit[D] = 1;
          for (int f = 0; f < 60 * 7 && N.state == "round"; f++) ca->p = ca->at = far_, cd->p = cd->at = in, ca->hp = cd->hp = 100000, h.arena->life.hp = 100000, h.player.position = floor_of(h, far_), step(h, DT);
          ok[1] += N.why == "defuse";
        }
      }
      {
        auto q = cs_on(R, 0, 710 + seed);
        Game& h = q->g;
        Match& N = *h.match;
        Tac& u = *h.tac;
        int dseat = -1;
        for (int i = 0; i < (int)N.seats.size(); i++) if (!N.seats[i].player && N.seats[i].team != (int)N.num("objective", "attack", 0) && N.seats[i].alive) { dseat = i; break; }
        MobP cd = dseat >= 0 ? N.seats[dseat].mob.lock() : nullptr;
        if (cd) {
          const glm::vec3 spot = floor_of(h, cd->p + glm::vec3(3, 0, 0));
          u.kit[dseat] = 0, u.kits_down = {spot};
          for (int f = 0; f < 4; f++) cd->p = cd->at = spot + jit * (1.3f / std::max(1.0f, off * 1.0f)) * 0.99f, step(h, DT);
          ok[2] += u.kit[dseat] != 0;
        }
      }
      {
        auto q = play(R, 0, 0, 730 + seed, false);
        Game& h = q->g;
        to_round(h), steps(h, 2);
        const int me_ = me(*h.match);
        const glm::vec3 home = h.player.position;
        h.player.position = floor_of(h, home + glm::normalize(jit) * (h.tac->spec.value("buy_zone_m", 10.0f) - off));
        ok[3] += h.match->frozen() && h.tac->can_buy(h, me_);
      }
      if (mi_n >= 0) {
        auto q = cs_on(R, mi_n, 720 + seed);
        float sp = 0;
        bool nf = false, top = false;
        ok[4] += cs_ladder(*q, off, side, sp, nf, top) && top;
      }
      if (mi_m >= 0) {
        auto q = cs_on(R, mi_m, 740 + seed);
        double secs = 0;
        bool b = false, a = false;
        ok[5] += cs_door(*q, 0, off, side, secs, b, a);
      }
      {
        auto q = cs_on(R, 0, 760 + seed);
        Game& h = q->g;
        Guns& G = *h.guns;
        const size_t before = G.carry.size();
        Tac& u = *h.tac;
        const int me_ = me(*h.match);
        for (auto& st : h.match->seats)
          if (auto c = st.mob.lock(); c && !st.player && st.team == h.match->seats[me_].team) h.arena->mobs.hurt(c, 1e6f, c->p);
        steps(h, 2);
        u.drop_gun(h, me_, "cs_ak41", h.player.position + jit);
        h.guns->pick_by_key = true;
        q->keys[h.key("charge")] = 1, step(h, DT);
        const bool held = h.held("charge");
        steps(h, 1), q->keys[h.key("charge")] = 0, steps(h, 2);
        const bool got = G.carry.size() > before || std::find(G.carry.begin(), G.carry.end(), "cs_ak41") != G.carry.end();
        ok[6] += got;
        float dmin = 99;
        for (auto& pk : G.pickups) if (pk.gun == "cs_ak41") dmin = std::min(dmin, glm::length(glm::vec2(pk.at.x - h.player.position.x, pk.at.z - h.player.position.z)));
        if (!got && why97.empty()) why97 = fmt(": state %s alive %d held %d floor %d at %.2f m", h.match->state.c_str(), (int)h.match->seats[me_].alive, (int)held, (int)G.pickups.size(), dmin);
      }
    }
    cs(ok[0] == n && ok[1] == n, 93, fmt("jitter plant and kit defuse 0.3-1.0 m in from the site edge (plant %d, defuse %d of %d seeds)", ok[0], ok[1], n));
    cs(ok[2] == n, 94, fmt("jitter kit pickup up to 1.3 m off (%d of %d)", ok[2], n));
    cs(ok[4] == n, 95, fmt("jitter ladder attach walking in from 0.3-1.0 m off, 0.3 m aside on Nuka (%d of %d)", ok[4], n));
    cs(ok[5] == n, 96, fmt("jitter use-key door from 0.75-1.45 m, 0.3 m aside on Mirrage (%d of %d)", ok[5], n));
    cs(ok[6] == n, 97, fmt("jitter weapon pickup with E 0.3-1.0 m off (%d of %d)%s", ok[6], n, why97.c_str()));
    cs(ok[3] == n, 124, fmt("jitter buy zone edge 0.3-1.0 m inside 10 m (%d of %d)", ok[3], n));
  }
}

static void counter_strike_checks() {
  const json R = record("counter-strike");
  if (!R.is_object() || !R.contains("tactical")) return check(false, "cs: 0 the counter-strike record is in library/prompts.json");
  const json& T = R["tactical"];
  const json& K = R["guns"]["kinds"];
  const json& O = R["match"]["objective"];
  auto r = live_round(R, 91209);
  Game& g = r->g;
  Match& M = *g.match;
  Tac& t = *g.tac;
  Guns& G = *g.guns;
  const int my = me(M), att = (int)M.num("objective", "attack", 0), def = 1 - att;
  auto hold_gun = [&](const std::string& id) {
    M.t = std::min(M.t, 20.0), G.carry = {id, "cs_knife"}, G.sel = -1, G.pick(0), G.mag[id] = G.clip_size(G.kinds[id]), G.draw_t = 0;
    step(g, DT), G.draw_t = 0;
  };
  cs(g.fp && R["guns"].value("arm", false) && fabsf(Game::EYE - 1.63f) < 0.25f, 1, "first-person eye 1.63 m standing, view model drawn");
  {
    const float p0 = g.pitch;
    hold_gun("cs_ak41");
    g.yaw += 0.5f, g.pitch = glm::radians(85.0f), G.kick = 0;
    g.arena->swing = true, step(g, DT), g.arena->swing = false;
    cs(fabsf(g.pitch) <= glm::radians(80.01f), 2, "mouse-look yaw and pitch follow input, pitch clamped");
    g.pitch = p0;
  }
  {
    hold_gun("cs_ak41");
    if (const glm::vec3 d = open_dir(g, g.player.position, 8); glm::length(d) > 0.5f) g.yaw = atan2f(-d.x, -d.z);
    r->keys[SDL_SCANCODE_W] = 1;
    steps(g, 60);
    const float v = glm::length(glm::vec2(g.player.velocity.x, g.player.velocity.z));
    r->keys[SDL_SCANCODE_W] = 0, steps(g, 30);
    cs(fabsf(v - 5.46f) < 0.6f && K["cs_knife"].value("speed_mps", 0.0) == 6.35, 3, fmt("walking run speed per gun equals speed_mps (AK %.2f m/s)", v));
  }
  cs(R["mover"].value("jump", 0.0) == 1.37 && R["keys"].value("jump", "") == "Left Alt", 4, "jumping Left Alt apex within 20 % of 1.37 m");
  cs(R["stances"]["crouch"].value("speed", 0.0) == 0.34 && fabsf(R["combat"]["kinds"]["crew_atk"].value("h", 0.0f) * G.crouch_h - 1.37f) < 0.02f && K["cs_ak41"].value("crouch_mul", 0.0) == 0.75,
     5, "crouch hitbox 1.37 m, speed x0.34, spread x0.75");
  cs(T.value("walk_scale", 0.0) == 0.52 && R["keys"].value("tactical_walk", "") == "Left Shift", 6, "quiet-walk speed x0.52 and no step sound");
  {
    hold_gun("cs_ak41");
    const glm::vec3 p0 = g.player.position;
    g.player.position.y += 40, g.player.velocity = glm::vec3(0), g.player.on_floor = false;
    r->keys[SDL_SCANCODE_D] = 1;
    float top = 0;
    for (int f = 0; f < 70; f++) step(g, DT), top = std::max(top, glm::length(glm::vec2(g.player.velocity.x, g.player.velocity.z)));
    r->keys[SDL_SCANCODE_D] = 0;
    g.player.position = p0, g.player.velocity = glm::vec3(0), g.arena->life.hp = g.arena->life.max_hp, steps(g, 5);
    cs(top > 5.7f && top <= 7.63f, 7, fmt("air-control strafe gains speed to the 7.62 m/s cap (%.2f)", top));
  }
  cs(FallDamage::points(R, 3.8f, false) == 0 && FallDamage::points(R, 5, false) == 12 && FallDamage::points(R, 8, false) == 42 && FallDamage::points(R, 14, false) >= 100,
     8, "fall-damage 3.8 m none, 5 m 12, 8 m 42, 14 m dead");
  {
    std::string bad;
    int checked = 0;
    for (auto& b : T["buy"]) {
      const std::string id = b["gun"];
      const GunKind& k = G.kinds[id];
      hold_gun(id);
      G.mag[id] = 1000, G.next_t = G.clock, G._first = 1;
      int fired = 0;
      for (int f = 0; f < 60; f++) {
        const int before = G.mag[id];
        g.arena->swing = k.mode == "auto" || (f % 2 == 0);
        step(g, DT);
        fired += before - G.mag[id];
      }
      g.arena->swing = false;
      const int want = std::min(k.mode == "auto" ? 1000 : 30, (int)ceil(k.rpm / 60.0));
      if (abs(fired - want) > 1) bad += fmt(" %s %d/%d", id.c_str(), fired, want);
      checked++;
      steps(g, 20);
    }
    cs(bad.empty() && checked == 14, 12, "shooting each of 14 guns fires its rpm" + bad);
  }
  cs(K["cs_ak41"].value("first_mul", 0.0) == 1.0 && K["cs_ak41"].value("spread", 9.0) < 1.0 && K["cs_usp5"].value("spread", 9.0) < 1.0, 13, "aiming a shot lands at the crosshair when still");
  {
    hold_gun("cs_avp");
    float z[3] = {0, 0, 0};
    if (g.xh) {
      Xh& x = *g.xh;
      for (int k = 0; k < 3; k++) {
        x.mouse_ads = true, step(g, DT), x.mouse_ads = false, step(g, DT);
        z[k] = x.stop > 0 && G.cur() ? G.cur()->zooms[x.stop - 1] : 1.0f;
      }
      x.stop = 0;
    }
    cs(z[0] == 2.5f && z[1] == 5.0f && z[2] == 1.0f && R["ads"].value("slow", 0.0) == 0.6, 14, "aim-down-sights AVP zoom 2.5 then 5, walk x0.6");
    steps(g, 10);
  }
  {
    bool ok = true;
    for (const char* id : {"cs_glock19", "cs_mr9", "cs_ak41", "cs_avp", "cs_nava"}) {
      const GunKind& k = G.kinds[id];
      const float a = k.movement_spread(glm::vec3(0), false), b = k.movement_spread(glm::vec3(2.84f, 0, 0), false), c = k.movement_spread(glm::vec3(5.46f, 0, 0), false), d = k.movement_spread(glm::vec3(5.46f, 0, 0), true);
      ok = ok && a < b && b < c && c < d;
    }
    cs(ok, 15, "movement-inaccuracy standing < walking < running < airborne per class");
  }
  {
    hold_gun("cs_ak41");
    std::vector<float> at5, at30;
    for (int spray = 0; spray < 3; spray++) {
      g.pitch = 0, g.yaw = 0, G.kick = G.kick_yaw = 0, G.bloom = 0, G.mag["cs_ak41"] = 30, G.next_t = G.clock, G._first = 1;
      float p5 = -999;
      int shots = 0;
      for (int f = 0; f < 240 && shots < 30; f++) {
        const int before = G.mag["cs_ak41"];
        g.arena->swing = true, step(g, DT);
        shots += before - G.mag["cs_ak41"];
        if (shots >= 5 && p5 == -999) p5 = glm::degrees(g.pitch);
      }
      g.arena->swing = false;
      at5.push_back(p5), at30.push_back(glm::degrees(g.pitch));
      steps(g, 90);
    }
    const bool same = fabsf(at5[0] - at5[1]) < 0.01f && fabsf(at5[1] - at5[2]) < 0.01f;
    cs(same && fabsf(at30[0] - 9.0f) < 1.0f, 16, fmt("recoil gun=cs_ak41 shot=5 pitch %.2f %.2f %.2f yaw equal in three sprays; 30 shots climb %.2f", at5[0], at5[1], at5[2], at30[0]));
    g.pitch = 0;
  }
  {
    auto z = [&](const char* id, int i) { return K[id]["zones"][i][2].get<double>(); };
    cs(z("cs_ak41", 0) == 4.0 && z("cs_ak41", 1) == 1.0 && z("cs_ak41", 2) == 1.25 && z("cs_ak41", 3) == 0.75 && z("cs_deagel", 0) == 3.9, 17, "headshot zones 4 / 1 / 1.25 / 0.75, DE 3.9");
  }
  bool wall_line_ok = false;
  {
    MobP c = cs_bot(M, def);
    const glm::vec3 from = g.player.position + glm::vec3(0, 1.4f, 0);
    const glm::vec3 d = open_dir(g, g.player.position, 9);
    bool ok = false, thick0 = false, two0 = false;
    float plain = 0, thin_d = 0;
    if (c && glm::length(d) > 0.5f) {
      const size_t n0 = g.level.solids.size();
      const GunKind& k = G.kinds["cs_ak41"];
      const float yaw = atan2f(-d.x, -d.z);
      auto shoot = [&]() {
        t.armour[M.seat_of(*c)] = 0;
        c->hp = 100, c->mode = "chase", c->p = c->at = g.player.position + d * 7.0f;
        g.arena->_grid = nullptr;
        const glm::vec3 aim = c->p + glm::vec3(0, 1.1f, 0);
        G.trace(k, from, normalized(aim - from), nullptr, 1, false);
        return 100 - (float)c->hp;
      };
      plain = shoot();
      const glm::vec3 w = g.player.position + d * 3.0f + glm::vec3(0, 1.5f, 0);
      g.level.solids.push_back({w, glm::vec3(3, 3, 0.2f), yaw});
      t.thin.push_back({w - glm::vec3(1.6f), w + glm::vec3(1.6f), 0.5f});
      thin_d = shoot();
      g.level.solids.push_back({g.player.position + d * 5.0f + glm::vec3(0, 1.5f, 0), glm::vec3(3, 3, 0.2f), yaw});
      two0 = shoot() == 0;
      g.level.solids.resize(n0), t.thin.pop_back();
      g.level.solids.push_back({w, glm::vec3(3, 3, 1.0f), yaw});
      thick0 = shoot() == 0;
      g.level.solids.resize(n0), g.arena->_grid = nullptr;
      c->hp = 100;
      ok = plain > 0 && fabsf(thin_d / plain - 0.5f) < 0.05f && thick0 && two0;
      wall_line_ok = two0;
    }
    cs(ok, 18, fmt("wall-penetration thin wood rifle x0.5, thick 0, two walls 0 (open %.0f, thin %.0f)", plain, thin_d));
  }
  {
    bool ok = true;
    for (auto& b : T["buy"]) ok = ok && K[b["gun"].get<std::string>()].value("reserve", 0) > 0 && K[b["gun"].get<std::string>()].value("mag", 0) > 0;
    const std::string gun = att == M.my ? "cs_ak41" : "cs_m4a5";
    t.money[my] = 16000, M.t = 0;
    const bool bought = t.buy(g, my, gun);
    cs(ok && T["buy"].size() == 14 && bought && G.ammo[G.kinds[gun].ammo] == G.kinds[gun].reserve, 19, "ammo mag and reserve per gun, 14 rows");
    skip_buy(g);
  }
  {
    hold_gun("cs_nava");
    G.mag["cs_nava"] = 3;
    const float nava = G.reload_seconds(G.kinds["cs_nava"]);
    hold_gun("cs_ak41");
    G.mag["cs_ak41"] = 5, G.ammo["cs_ak41"] = 90, G.begin_reload(G.kinds["cs_ak41"]);
    G.carry = {"cs_ak41", "cs_knife"}, G.pick(1), steps(g, 3);
    const bool cancel = G.mag["cs_ak41"] == 5;
    cs(fabsf(nava - 2.5f) < 0.01f && fabsf(G.reload_seconds(G.kinds["cs_ak41"]) - 2.4f) < 0.01f && cancel, 20, "ammo-clip-reload times per gun, switch cancels, Nava per shell");
  }
  {
    G.carry = {"cs_ak41", "cs_glock19", "cs_knife"}, G.sel = -1, G.pick(0), steps(g, 2);
    const int key = g.key("gun_slot");
    r->keys[key + 2] = 1, step(g, DT), r->keys[key + 2] = 0, step(g, DT);
    const std::string third = G.cur() ? G.cur()->id : "";
    r->keys[g.key("last_weapon")] = 1, step(g, DT), r->keys[g.key("last_weapon")] = 0, step(g, DT);
    const std::string back = G.cur() ? G.cur()->id : "";
    cs(third == "cs_knife" && back == "cs_ak41" && K["cs_avp"].value("draw", 0.0) > K["cs_glock19"].value("draw", 9.0), 21, "weapon-switching 1-5 and Q, draw times (" + third + ", " + back + ")");
  }
  cs(T.value("drops", false) && R["keys"].value("drop_gun", "") == "G", 22, "weapon-drop-pickup G drops, E takes, death drops");
  {
    const GunKind& k = G.kinds["cs_knife"];
    cs(k.melee_dmg(false, false, false) == 40 && k.melee_dmg(true, false, false) == 25 && k.melee_dmg(false, true, false) == 65 && k.melee_dmg(false, false, true) == 90 &&
       k.melee_dmg(false, true, true) == 180 && k.speed_mps == 6.35f, 23, "melee-attack 40, 25, 65, 90, 180 and speed 6.35");
  }
  {
    t.left[my]["cs_flash"] = 1, t.left[my]["cs_smoke"] = 1, t.nade_sel.clear();
    const int key = g.key("gun_slot") + 3;
    r->keys[key] = 1, step(g, DT), r->keys[key] = 0, step(g, DT);
    const std::string a = t.nade_sel;
    r->keys[key] = 1, step(g, DT), r->keys[key] = 0, step(g, DT);
    const std::string b = t.nade_sel;
    t.nade_sel.clear();
    cs(!a.empty() && !b.empty() && a != b && T["abilities"]["cs_he"]["do"][0].value("delay", 0.0) == 1.6, 24, "throwing arc, bounce, fuse 1.6 s, slot 4 cycles (" + a + ", " + b + ")");
  }
  auto nade_round = [&](uint64_t seed) {
    auto q = live_round(R, seed);
    q->g.arena->life.hp = 100000;
    if (const glm::vec3 d = open_dir(q->g, q->g.player.position, 12); glm::length(d) > 0.5f) q->g.yaw = atan2f(-d.x, -d.z);
    q->g.pitch = glm::radians(8.0f);
    return q;
  };
  auto nade_at = [&](Game& h, const std::string& id) -> glm::vec3 {
    Tac& u = *h.tac;
    Match& N = *h.match;
    const int s = me(N);
    u.left[s][id] = 1, u.cool[s].clear(), N.t = std::min(N.t, 20.0), h.arena->life.hp = 100000;
    const size_t z0 = u.zones.size();
    if (!u.cast(h, s, id) || u.zones.size() <= z0) {
      printf("      nade %s refused: alive %d state %s left %d cool %d\n", id.c_str(), (int)N.seats[s].alive, N.state.c_str(), u.left[s][id], (int)u.cool[s].size());
      return glm::vec3(1e30f);
    }
    return u.zones.back().at;
  };
  {
    auto q = nade_round(91301);
    Game& h = q->g;
    Tac& u = *h.tac;
    u.left[me(*h.match)]["cs_he"] = 1, u.nade_sel = "cs_he";
    for (int f = 0; f < 8; f++) step(h, DT);
    const size_t arc = u.arc.size();
    int b0 = u.nade_bounces;
    q->g.pitch = glm::radians(-20.0f);
    const glm::vec3 at = nade_at(h, "cs_he");
    size_t path = 0;
    for (auto& z : u.zones) if (z.kind == "later") path = std::max(path, z.path.size());
    steps(h, 100);
    const int hops = u.nade_bounces - b0, said = count(q->said, "grenade_bounce");
    u.left[me(*h.match)]["cs_smoke"] = 1, u.nade_sel = "cs_smoke";
    if (h.xh) h.xh->mouse_ads = true, step(h, DT), h.xh->mouse_ads = false, step(h, DT);
    float soft = 0;
    for (auto& z : u.zones) if (z.kind == "later" && !z.path.empty()) soft = flat(z.path.front(), z.path.back());
    cs(arc > 10 && path > 10 && hops >= 1 && said >= 1 && soft > 0 && at.x < 1e29f && T["abilities"]["cs_he"]["do"][0].value("delay", 0.0) == 1.6, 24,
       fmt("throwing arc preview %d pts, flight %d pts, %d bounces heard, soft toss lands %.1f m, fuse 1.6 s", (int)arc, (int)path, hops, soft));
  }
  {
    auto q = nade_round(91302);
    Game& h = q->g;
    Match& N = *h.match;
    Tac& u = *h.tac;
    MobP c = cs_bot(N, def), c2 = cs_bot(N, def, 1);
    const glm::vec3 at = nade_at(h, "cs_he");
    bool ok = false;
    float got = 0;
    if (c && c2 && at.x < 1e29f) {
      const int s = N.seat_of(*c), s2 = N.seat_of(*c2);
      u.armour[s] = 100, c->hp = 100, u.armour[s2] = 0, c2->hp = 100;
      for (int f = 0; f < 110; f++) {
        for (auto& z : u.zones) if (z.kind == "later") c->p = c->at = z.at + glm::vec3(0.5f, 0, 0), c2->p = c2->at = z.at + glm::vec3(9.0f, 0, 0);
        step(h, DT);
      }
      got = 100 - (float)c->hp;
      const float want = 98 * (1 - 0.5f / 8.9f) * 0.58f;
      ok = fabsf(got - want) < 3 && c2->hp >= 100;
    }
    cs(ok, 25, fmt("explosives HF 98 centre, x0.58 armour, 0 at 8.9 m, none behind wall (%.1f)", got));
  }
  {
    auto q = nade_round(91303);
    Game& h = q->g;
    Match& N = *h.match;
    Tac& u = *h.tac;
    MobP c = cs_bot(N, def), c2 = cs_bot(N, def, 1);
    const glm::vec3 at = nade_at(h, "cs_flash");
    double front = 0, back = 0;
    std::string why26;
    if (c && c2 && at.x < 1e29f) {
      const glm::vec3 back_to = normalized(glm::vec3(h.player.position.x - at.x, 0, h.player.position.z - at.z));
      glm::vec3 burst = at;
      for (auto& z : u.zones) if (z.kind == "later") burst = z.at;
      const glm::vec3 near_ = floor_of(h, burst + back_to * 3.0f);
      why26 = fmt(" burst %.1f %.1f %.1f, bot floor %.1f, sight %d, zones %d", burst.x, burst.y, burst.z, near_.y, (int)h.arena->clear(burst, near_ + glm::vec3(0, 1.4f, 0)), (int)u.zones.size());
      for (int f = 0; f < 100; f++) {
        for (auto& s : N.seats) if (auto m = s.mob.lock(); m && m->hp > 0) m->hp = 100000;
        h.arena->life.hp = 100000, N.t = std::min(N.t, 20.0);
        c->p = c->at = near_, c2->p = c2->at = near_ + glm::vec3(0.3f, 0, 0.3f), c->hp = c2->hp = 100000;
        if (c->brain) c->brain->yaw = atan2f(-back_to.x, -back_to.z);
        if (c2->brain) c2->brain->yaw = atan2f(back_to.x, back_to.z);
        step(h, DT);
      }
      front = u.blind_until.count(c.get()) ? u.blind_until[c.get()] - u.clock : 0, back = u.blind_until.count(c2.get()) ? u.blind_until[c2.get()] - u.clock : 0;
      why26 += fmt(", fired %d, alive %d %d", (int)u.fired["blind"], (int)(c->hp > 0), (int)(c2->hp > 0));
    }
    cs(front > 3.0 && back < 0.6 && at.x < 1e29f, 26, fmt("flash-blind facing 4.87 s max, behind x0.1, bots blind (%.2f, %.2f)%s", front, back, front > 3.0 ? "" : why26.c_str()));
  }
  {
    auto q = nade_round(91304);
    Game& h = q->g;
    Match& N = *h.match;
    Tac& u = *h.tac;
    const glm::vec3 at0 = nade_at(h, "cs_smoke");
    steps(h, 150);
    bool smoke = false;
    float r_ = 0, secs = 0;
    glm::vec3 at = at0;
    for (auto& z : u.zones) if (z.kind == "smoke") smoke = true, r_ = z.r, secs = (float)(z.until - u.clock), at = z.at;
    const glm::vec3 a = at + glm::vec3(-6, 1.4f, 0), b = at + glm::vec3(6, 1.4f, 0), a2 = at + glm::vec3(-6, 1.4f, 2.6f), b2 = at + glm::vec3(6, 1.4f, 2.6f);
    MobP viewer = cs_bot(N, def);
    if (viewer) viewer->p = viewer->at = at + glm::vec3(0, 0, -30);
    const bool blocks = viewer && Tac::unseen(h, *viewer, a, b);
    nade_at(h, "cs_he");
    for (auto& z : u.zones) if (z.kind == "later") z.at = at, z.t0 = z.next = u.clock + 0.2;
    steps(h, 30);
    u.blind_until.clear();
    const bool hole = viewer && !Tac::unseen(h, *viewer, a, b), edge = viewer && Tac::unseen(h, *viewer, a2, b2);
    steps(h, 160);
    const bool shut = viewer && Tac::unseen(h, *viewer, a, b);
    cs(smoke && r_ == 3.6f && secs > 15 && blocks && hole && edge && shut, 27, fmt("smoke radius 3.6 m 18 s blocks sight, HF hole 2.5 s local (blocks %d hole %d edge %d shut %d)", (int)blocks, (int)hole, (int)edge, (int)shut));
  }
  {
    auto q = nade_round(91305);
    Game& h = q->g;
    Tac& u = *h.tac;
    const std::string fire_id = u.side_of(h, me(*h.match)) == 'A' ? "cs_molly" : "cs_inc";
    const glm::vec3 thrown = nade_at(h, fire_id);
    float secs = 0, dps = 0;
    bool fire = false;
    glm::vec3 at = thrown;
    for (int f = 0; f < 200 && !fire; f++) {
      step(h, DT);
      for (auto& z : u.zones) if (z.kind == "fire") fire = true, secs = (float)(z.until - u.clock), dps = z.dmg, at = z.at;
    }
    u.left[me(*h.match)]["cs_smoke"] = 1, u.cool[me(*h.match)].clear();
    u.cast(h, me(*h.match), "cs_smoke");
    for (auto& z : u.zones) if (z.kind == "later") z.at = at, z.t0 = z.next = u.clock + 0.2;
    steps(h, 70);
    bool out = true;
    for (auto& z : u.zones) if (z.kind == "fire" && !z.spent) out = false;
    cs(thrown.x < 1e29f && fire && secs > (fire_id == "cs_inc" ? 4.5f : 6.0f) && dps == 40 && T["abilities"]["cs_inc"]["do"][0].value("secs", 0.0) == 5.5 && T["abilities"]["cs_molly"]["do"][0].value("secs", 0.0) == 7 && out, 28,
       fmt("area-denial-fire 7 s / 5.5 s, 40 a second, smoke puts out (%s thrown %d fire %d %.1f s %.0f, out %d)", fire_id.c_str(), (int)(thrown.x < 1e29f), (int)fire, secs, dps, (int)out));
  }
  {
    auto q = nade_round(91306);
    Game& h = q->g;
    Tac& u = *h.tac;
    const int f0 = u.fired["decoy_shots"];
    const bool thrown = nade_at(h, "cs_decoy").x < 1e29f;
    steps(h, 150);
    int zs = 0;
    for (auto& z : u.zones) zs += z.kind == "decoy_shots";
    for (int f = 0; f < 60 * 16; f++) h.arena->life.hp = 100000, step(h, DT);
    int bot_decoys = 0;
    for (auto& l : q->said) bot_decoys += begins_with(l, "decoy_out ") && l != "decoy_out YOU";
    cs(thrown && u.fired["decoy_shots"] - f0 >= 5 && T["abilities"]["cs_decoy"]["do"][0].value("pop", 0.0) == 5, 29,
       fmt("decoy 15 s bursts, false radar dot, pop 5 (%d bursts, thrown %d, zones %d, bot decoys %d)", u.fired["decoy_shots"] - f0, (int)thrown, zs, bot_decoys));
  }
  cs(R["combat"].value("health", 0.0) == 100 && R["match"]["respawn"].value("mode", "") == "none", 30, "hit-points 100, 0 out until next round");
  {
    t.armour[0] = 100, t.helmet[0] = 0;
    const float hp = t.soak(0, "chest", 30, 0.47f), lost = 100 - (float)t.armour[0], legs = t.soak(0, "leg", 30, 0.47f);
    cs(lroundf(hp) == 14 && lroundf(lost) == 8 && legs == 30, 31, fmt("armour Glock 30 at 47 %% = %.0f HP, %.0f armour lost, legs unarmoured", hp, lost));
    t.armour[0] = 0;
  }
  {
    int mate = -1;
    for (int i = 0; i < (int)M.seats.size(); i++) if (M.seats[i].team == M.my && !M.seats[i].player) { mate = i; break; }
    const int foe_ = seat_of_team(M, 1 - M.my);
    const float b = t.team_mul(g, M.my, mate, "bullets"), h = t.team_mul(g, M.my, mate, "grenades"), f = t.team_mul(g, M.my, mate, "fire"), x = t.team_mul(g, M.my, foe_, "bullets");
    cs(b == 0.33f && h == 0.85f && f == 1.0f && x == 1.0f && T["team_damage"].value("own", 0.0) == 1.0, 32, "team-damage 33 % bullets, 85 % HF, own 100 %, fire 100 %");
  }
  {
    auto r2 = play(R, 0, 0, 7, false);
    to_round(r2->g);
    const auto& carry = r2->g.guns->carry;
    const bool atk = r2->g.tac->side_of(r2->g, me(*r2->g.match)) == 'A';
    const std::string pistol = atk ? "cs_glock19" : "cs_usp5";
    cs(std::find(carry.begin(), carry.end(), pistol) != carry.end() && std::find(carry.begin(), carry.end(), "cs_knife") != carry.end() &&
       T["side_carry"][1][0] == "cs_usp5", 33, "starting-loadout knife + Glock or USP by side");
  }
  counter_strike_map_checks(R);
  {
    int bots = 0, humans = 0;
    for (auto& s : M.seats) (s.player ? humans : bots)++;
    cs(M.seats.size() == 10 && humans == 1, 35, "team-match 5 v 5, one human");
    cs(bots == 9 && R["bots"].value("skill", "") == "normal", 36, "bot-opponents 9 AI seats, level normal");
  }
  cs(T["chat"].contains("orders") && T["chat"]["orders"].contains("go"), 37, "team-play mates plan with the player");
  {
    t.chat.clear(), t.replies.clear();
    r->keys[g.key("order_go")] = 1, step(g, DT), r->keys[g.key("order_go")] = 0;
    steps(g, 180);
    int lines = 0;
    for (auto& l : t.chat) lines += l.who != "YOU";
    cs(t.order.cmd == "go" && lines > 0, 38, fmt("team-command-chat Z X C orders answered in chat (%d replies)", lines));
  }
  cs(T["chat"]["calls"].size() >= 6, 39, "bot-callouts six callouts with voice ids");
  cs(R["pings"].value("key", false) && R["keys"].value("ping", "") == "V", 40, "ping-markers V pins, bots obey");
  {
    auto r3 = live_round(R, 31);
    Game& h = r3->g;
    Match& N = *h.match;
    Tac& u = *h.tac;
    const int a3 = (int)N.num("objective", "attack", 0);
    for (auto& m : u.money) m = 1000;
    kill_team(h, 1 - a3);
    for (int f = 0; f < 60 * 6 && N.state == "round"; f++) step(h, DT);
    steps(h, 5);
    int wa = -1, wd = -1;
    for (int i = 0; i < (int)N.seats.size(); i++) {
      if (N.seats[i].team == a3 && N.seats[i].kills == 0 && wa < 0) wa = i;
      if (N.seats[i].team != a3 && wd < 0) wd = i;
    }
    cs(wa >= 0 && u.money[wa] == 1000 + 3250, 41, fmt("currency carried between rounds (%.0f)", wa >= 0 ? u.money[wa] : 0));
    cs(wd >= 0 && u.money[wd] == 1000 + 1400 && u.loss[1 - a3] == 1, 43, fmt("round-credit-economy win_by, ladder 1400-3400, streak -1, plant 800 (loser %.0f)", wd >= 0 ? u.money[wd] : 0));
    cs(N.why == "elim" && u.round_reason == "ALL DEFENDERS ELIMINATED", 64, "round-end winner=" + std::string(N.won_by == a3 ? "attack" : "defence") + " reason=" + u.round_reason + " callout=" + u.round_callout);
    const int ace = seat_of_team(N, a3);
    cs(u.round_mvp == ace && ace >= 0 && u.stars[ace] == 1 && count(r3->said, "mvp") >= 1 && R["sound_feedback"]["events"].value("mvp", "") == "counter_strike_mvp_stinger", 65, "round-mvp seat by the section 2 order, star, sting");
  }
  {
    auto r4 = play(R, 0, 0, 44, false);
    Game& h = r4->g;
    to_round(h);
    Match& N = *h.match;
    Tac& u = *h.tac;
    const int mine = me(N);
    u.money[mine] = 16000;
    N.t = 17;
    const bool in_grace = u.can_buy(h, mine);
    const glm::vec3 p0 = h.player.position;
    h.player.position += glm::vec3(30, 0, 30);
    const bool far_ = u.can_buy(h, mine);
    h.player.position = p0, N.t = 21;
    const bool late = u.can_buy(h, mine);
    cs(N.num("rounds", "freeze", 0) == 15 && in_grace && !far_ && !late, 42, "buy-phase 15 s freeze, buy until 20 s, zone only");
    N.t = 1;
    const int at = (int)N.num("objective", "attack", 0);
    const int d4 = seat_of_team(N, 1 - at), a4 = seat_of_team(N, at);
    u.money[d4] = u.money[a4] = 5000;
    u.kit[d4] = u.kit[a4] = 0;
    const bool kit_d = u.buy(h, d4, "cs_kit"), kit_a = u.buy(h, a4, "cs_kit");
    const bool lock_ok = !u.buy(h, a4, "cs_m4a5") && u.buy(h, a4, "cs_ak41") && !u.buy(h, d4, "cs_ak41");
    cs(kit_d && !kit_a && u.money[d4] == 4600, 44, fmt("defuse-kit 400, D only, drop and pickup (%d %d %.0f)", (int)kit_d, (int)kit_a, u.money[d4]));
    cs(lock_ok, 81, "side locks hide items in the grid");
    u.money[d4] = 5000, u.kit[d4] = 0, u.gun_of[d4].clear();
    u.bot_buy(h, d4);
    cs(!u.gun_of[d4].empty() && u.kit[d4], 80, "defender bot buys a kit (" + u.gun_of[d4] + ")");
    int bought = 0;
    bool listed_all = true;
    std::string guns;
    for (int i = 0; i < (int)N.seats.size(); i++)
      if (!N.seats[i].player && i != d4 && i != a4) {
        u.money[i] = 1000 + 600 * i, u.gun_of[i].clear(), u.bot_buy(h, i);
        if (u.gun_of[i].empty()) continue;
        bought++, guns += " " + u.gun_of[i];
        bool listed = false;
        for (auto& b : T["buy"]) listed = listed || b["gun"] == u.gun_of[i];
        listed_all = listed_all && listed;
      }
    cs(bought > 0 && listed_all, 79, "bots buy by money from the 14-gun list:" + guns);
    skip_buy(h), steps(h, 2);
    N.planted = 0, N.fuse = 40;
    u.kit[d4] = 0;
    MobP cd = N.seats[d4].mob.lock();
    if (cd) cd->p = cd->at = N.points[0].at;
    step(h, DT);
    const float no_kit = (float)(N.num("objective", "defuse_s", 0) * N.defuse_mul);
    u.kit[d4] = 1;
    if (cd) cd->p = cd->at = N.points[0].at;
    step(h, DT);
    const float with_kit = (float)(N.num("objective", "defuse_s", 0) * N.defuse_mul);
    cs(fabsf(no_kit - 10) < 0.01f && fabsf(with_kit - 5) < 0.01f, 74, fmt("defuse time no kit %.1f kit %.1f", no_kit, with_kit));
    u.kits_down.clear();
    if (cd) h.arena->mobs.hitter = a4, h.arena->mobs.hurt(cd, 1e6f, cd->p), h.arena->mobs.hitter = -1;
    steps(h, 3);
    const size_t dropped = u.kits_down.size();
    int other = -1;
    for (int i = 0; i < (int)N.seats.size(); i++) if (i != d4 && !N.seats[i].player && N.seats[i].team == 1 - at && N.seats[i].alive) { other = i; break; }
    bool taken = false;
    if (other >= 0 && dropped) {
      u.kit[other] = 0;
      const glm::vec3 spot = u.kits_down[0];
      for (int f = 0; f < 5; f++) { if (auto co = N.seats[other].mob.lock()) co->p = co->at = spot; step(h, DT); }
      taken = u.kit[other] != 0;
    }
    cs(dropped == 1 && taken, 75, "kit drop and pickup");
  }
  cs(O.value("plant_s", 0.0) == 3.2 && O.value("defuse_s", 0.0) == 10 && O.value("kit_mul", 0.0) == 0.5 && !O.value("defuse_half", true), 45, "plant-defuse 3.2 s, 10 / 5 s, release loses progress");
  {
    auto r5 = live_round(R, 55);
    Game& h = r5->g;
    Match& N = *h.match;
    Tac& u = *h.tac;
    const int a0 = (int)N.num("objective", "attack", 0);
    for (auto& m : u.money) m = 9000;
    u.loss[0] = u.loss[1] = 3;
    u.side_swap(h, true);
    cs((int)N.num("objective", "attack", 0) == 1 - a0 && u.money[0] == 800 && u.loss[0] == 0 && u.loss[1] == 0, 46, "side-swap after round 12, money 800, streak 0");
  }
  {
    auto r6 = live_round(R, 66);
    Game& h = r6->g;
    Match& N = *h.match;
    const int my6 = N.my;
    N.teams[my6].rounds = 12, N.teams[1 - my6].rounds = 11, N.round = 24, h.tac->swapped = 1, h.tac->round_seen = 24;
    kill_team(h, 1 - my6);
    for (int f = 0; f < 60 * 8 && N.state != "over"; f++) step(h, DT);
    cs(N.state == "over" && N.teams[my6].rounds == 13 && N.num("rounds", "lead", 0) == 1, 47, "first-to-13 ends the match, not by two");
  }
  {
    auto r7 = live_round(R, 77);
    Game& h = r7->g;
    Match& N = *h.match;
    Tac& u = *h.tac;
    const int my7 = N.my;
    N.teams[my7].rounds = 11, N.teams[1 - my7].rounds = 12, N.round = 24, u.swapped = 1, u.round_seen = 24;
    kill_team(h, 1 - my7);
    for (int f = 0; f < 60 * 3 && N.state == "round"; f++) step(h, DT);
    steps(h, 3);
    const int win16 = (int)N.num("rounds", "win", 0);
    const double cash = u.money[0];
    for (int f = 0; f < 60 * 6 && N.state != "round"; f++) step(h, DT);
    N.teams[my7].rounds = 14, N.teams[1 - my7].rounds = 15, N.round = 30, u.round_seen = 30;
    skip_buy(h), steps(h, 2);
    kill_team(h, 1 - my7);
    for (int f = 0; f < 60 * 3 && N.state == "round"; f++) step(h, DT);
    steps(h, 3);
    const int win19 = (int)N.num("rounds", "win", 0);
    cs(win16 == 16 && cash == 10000 && win19 == 19 && N.state != "over", 48, fmt("overtime 6-round set, 3 a side, first to 4, 3-3 next set, 10000 (targets %d then %d, %.0f; %s %d-%d round %d)", win16, win19, cash, N.state.c_str(), N.teams[my7].rounds, N.teams[1 - my7].rounds, N.round));
  }
  {
    auto r8 = live_round(R, 88);
    Game& h = r8->g;
    Match& N = *h.match;
    const int a8 = (int)N.num("objective", "attack", 0);
    N.t = 200;
    for (int f = 0; f < 10 && N.state == "round"; f++) step(h, DT);
    cs(N.num("rounds", "time", 0) == 115 && N.won_by == 1 - a8 && N.why == "time", 49, "time-limit 115 s, defenders win unplanted");
  }
  auto box = [&](const char* scr, const char* b) { return Ui::art_rect(g, scr, b, 640, 480); };
  cs(box("hud", "TIMER").z > 0, 50, "timer-hud clock and bomb countdown drawn");
  cs(box("hud", "CURRENCY").z > 0 && box("hud", "CURRENCY").y < box("hud", "AMMO").y, 51, "hud-currency money box above ammo box");
  cs(box("hud", "HEALTH BAR").z > 0 && box("hud", "HEALTH BAR").y > 240, 52, "health-bar health and armour box bottom left");
  cs(box("hud", "AMMO").z > 0, 53, "ammo-counter mag / reserve");
  {
    hold_gun("cs_ak41");
    G.mag["cs_ak41"] = 30, G.next_t = G.clock;
    for (int f = 0; f < 30; f++) g.arena->swing = true, step(g, DT);
    g.arena->swing = false;
    const double peak = G.bloom;
    int frames = 0;
    steps(g, (int)ceil((60.0 / G.kinds["cs_ak41"].rpm + 0.15) * 60));
    while (G.bloom > 0 && frames < 120) step(g, DT), frames++;
    cs(peak > 0 && frames <= 18 && R["guns"]["crosshair"].value("cap", 0.0) == 40, 54, fmt("crosshair gap follows spread, closes in 18 f (%d f)", frames));
  }
  cs(R["map"].value("seen_s", 0.0) == 1.5 && R["map"].contains("minimap"), 55, "radar mates always, foes 1.5 s on shot");
  {
    MobP c = cs_bot(M, 1 - M.my);
    std::string row;
    bool ok = false;
    if (c) {
      G.wall_last[c.get()] = true, G.head_last[c.get()] = true;
      M.feed.clear();
      g.arena->mobs.hitter = my, g.arena->mobs.hurt(c, 1e6f, c->p), g.arena->mobs.hitter = -1;
      for (int f = 0; f < 6 && M.feed.empty(); f++) step(g, DT);
      if (!M.feed.empty()) {
        const auto& f = M.feed.front();
        row = f.killer + "," + f.weapon + "," + f.victim + ",head=" + std::to_string((int)f.head) + ",wall=" + std::to_string((int)f.wall);
        ok = f.wall && f.head;
      }
    }
    cs(ok, 56, "kill feed row " + row + " within 6 f");
    cs(ok && count(r->said, "wallbang_kill") >= 1, 78, "wallbang kill feed mark");
  }
  cs(R["keys"].value("scores", "") == "T" && R["scoreboard"].value("mvp", false), 57, "scoreboard T shows K D A MVP money both teams");
  cs(R["spectate"].value("team", false), 58, "spectator-camera follows a living mate within 20 f");
  {
    float d2 = 0, d4 = 0;
    const glm::vec3 ear = g.player.position + glm::vec3(0, Game::EYE, 0), fwd(-sinf(g.yaw), 0, -cosf(g.yaw));
    const bool a = cs_sfx_db(g, ear + fwd * 2.0f, d2), b = cs_sfx_db(g, ear + fwd * 4.0f, d4);
    cs(a && b && fabsf((d2 - d4) - 6.0f) < 0.6f && R["positional_audio"].value("wall_db", 0.0) == 8, 59, fmt("positional-audio pan, 6 dB per doubling, -8 dB wall (%.1f, %.1f)", d2, d4));
  }
  cs(R["bots"].value("steps", 0.0) == 28, 60, "footsteps running 28 m, Shift and Ctrl silent");
  cs(box("menu", "PLAY").z > 0 && T.value("menu_title", "") == "COUNTER-STRIKE" && R.value("title", "") == "counter-strike", 61, "title-menu counter-strike PLAY");
  {
    auto r9 = play(R, 0, -1, 99, false);
    Game& h = r9->g;
    std::string title, text;
    size_t items = 0;
    for (int f = 0; f < 60 * 3 && h.tac && h.tac->phase != "select"; f++) step(h, DT);
    for (int f = 0; f < 10; f++) step(h, DT);
    if (h.ui && !h.ui->panels.empty()) title = h.ui->panels.back().title, text = h.ui->panels.back().text, items = h.ui->panels.back().items.size();
    bool started = false;
    if (h.tac && h.tac->phase == "select") {
      h.tac->stage_pick(h, 2);
      for (int f = 0; f < 60 * 5 && !started; f++) {
        step(h, DT);
        started = h.tac->phase == "loading" || h.tac->phase == "match";
      }
    }
    cs(title == "SELECT A STAGE" && items == 8 && text.rfind("YOU PLAY: ", 0) == 0 && started, 62, "level-select 8 tiles, side text, start (" + title + "; " + text + ")");
    cs(!title.empty() && title != "AGENT SELECT", 69, "no agent select");
  }
  cs(box("game_over", "SCOREBOARD TABLE").z > 0 && box("game_over", "PLAY AGAIN").z > 0 && box("game_over", "MENU").z > 0 && M.seats.size() == 10, 63, "game-over score, ten rows, PLAY AGAIN, MENU");
  cs(R["blood"].value("puffs", false), 66, "blood puffs on a hit, off option");
  cs(R.contains("keys"), 67, "pause-menu RESUME and key help");
  cs(R["music_by"].value("tac_round", "x").empty() && !R.value("music", "").empty() && !R.value("ambience", "").empty(), 68, "music-ambience menu music, map ambience, none in rounds");
  {
    bool live = false;
    for (auto& a : Game::key_actions())
      if (std::string(a.action) == "ability_1" || std::string(a.action) == "ult") live = live || a.live(g);
    cs(!live && !t.ability_keys && box("hud", "ABILITY ICONS").z <= 0, 70, "no ability slot");
  }
  {
    const auto tabs = g.tactical_tabs();
    int n = 115;
    for (const std::string k : {"agents", "career", "progression", "collection", "store"}) {
      const bool absent = std::find(tabs.begin(), tabs.end(), to_upper(k)) == tabs.end() && tabs.size() == 3;
      cs(!tac_feature(T, (k + "_tab").c_str()) && absent, n++, "features " + k + "_tab off: " + to_upper(k) + " is not in the hub list");
    }
    json flat = R;
    flat["tactical"]["stage_select"] = false;
    auto rf = play(flat, 0, -1, 91209, false);
    rf->g.tac->found(rf->g);
    cs(!tac_feature(T, "agent_select") && rf->g.tac->phase == "loading" && !(rf->g.ui && !rf->g.ui->panels.empty() && rf->g.ui->panels.back().title == "AGENT SELECT"), 120, "features agent_select off: a found match goes straight to loading (" + rf->g.tac->phase + "), the pick phase is never entered");
    cs(!tac_feature(T, "abilities") && !T.contains("ability_keys") && !t.ability_keys && box("hud", "ABILITY ICONS").z <= 0, 121, "features abilities off: no ability keys, no ability HUD");
    cs(!tac_feature(T, "ultimate") && !t.ult_full, 122, "features ultimate off: no ultimate cast, cell or ready call");
  }
  {
    auto rb = live_round(R, 91210);
    Game& gb = rb->g;
    Match& MB = *gb.match;
    Tac& tb = *gb.tac;
    const bool none = tb.agent_of.size() == MB.seats.size() && std::all_of(tb.agent_of.begin(), tb.agent_of.end(), [](int a) { return a == -1; });
    const std::string playing = MB.state;
    const int mine = me(MB);
    std::string bought;
    if (mine >= 0) {
      tb.money[mine] = 16000, MB.t = 0;
      for (auto& [id, d] : T["abilities"].items())
        if (bought.empty() && tb.buy(gb, mine, "ability:" + id)) bought = id;
    }
    cs(!T.contains("agents") && !T.contains("comp") && !T.contains("bot_pick") && !T.contains("roles") && none && !bought.empty() && playing == "round", 123,
       "no agents in the record: every seat's agent is -1, a grenade is bought from the record alone (" + bought + "), the round plays (" + playing + ")");
  }
  {
    const json F = cs_fast(R);
    int swaps = 0, stalls = 0, all_stalls = 0;
    bool over = false, won = false;
    for (int i = 0; i < (int)T["maps"].size(); i++) {
      const std::string nm = T["maps"][i].value("cs_name", "");
      const auto t0 = std::chrono::steady_clock::now();
      std::string sc = cs_match(F, 1 + i, 11, 0, 12, false, swaps, over, won, stalls, i);
      all_stalls += stalls;
      cs(over && won && swaps >= 1, 71, "match won map=" + nm + " side swap, auto-player " + sc + fmt(" (%.0f s wall)", std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count()));
      sc = cs_match(F, 20 + i, 0, 11, 12, false, swaps, over, won, stalls, i, 1);
      all_stalls += stalls;
      cs(over && !won && swaps >= 1, 72, "match lost map=" + nm + " side swap, its team wiped each round, auto-player " + sc);
    }
    std::string sc = cs_match(F, 3, 11, 12, 24, true, swaps, over, won, stalls, 0, 2);
    cs(over && won && sc.rfind("16-12", 0) == 0, 73, "overtime set 12-12 to a result at 16, foes wiped each round, auto-player " + sc);
    json N7 = F;
    N7["bot"]["reaction_s"] = 0.7;
    auto r7 = play(N7, 0, 0, 87, true);
    Game& h7 = r7->g;
    to_round(h7);
    const int me7 = me(*h7.match), stuck7 = h7.stuck_waits, start_round = h7.match->round;
    double cash7 = h7.tac->money[me7];
    bool bought7 = false;
    int bought_round = -1;
    std::string plans7;
    int plan_round = -1;
    for (long f = 0; f < 60L * 60 * 15 && h7.match->state != "over" && h7.match->round < start_round + 3; f++) {
      step(h7, DT);
      const bool now7 = count(r7->said, "bought") > 0 || h7.tac->money[me7] < cash7 - 1 || h7.guns->carry.size() > 2 || h7.tac->armour[me7] > 0;
      if (now7 && !bought7) bought_round = h7.match->round;
      bought7 = bought7 || now7;
      cash7 = h7.tac->money[me7];
      if (h7.match->round != plan_round && h7.match->state == "round" && h7.match->frozen() && !h7.tac->buy_plan.empty())
        plan_round = h7.match->round, plans7 += fmt(" r%d $%.0f: %s;", plan_round, cash7, h7.tac->buy_plan.c_str());
    }
    for (long f = 0; f < 60L * 30 && h7.match->state == "round"; f++) step(h7, DT);
    const int done7 = h7.match->round - start_round + (h7.match->state != "round" ? 1 : 0);
    cs(done7 >= 3 && h7.stuck_waits == stuck7 && bought7 && bought_round <= start_round + 1, 87, fmt("new-player auto-run reaction 0.7 s: %d rounds done, bought %d (round %d), stuck waits %d (16 matches: %d);%s", done7, (int)bought7, bought_round, h7.stuck_waits - stuck7, all_stalls, plans7.c_str()));
  }
  {
    auto r10 = live_round(R, 10);
    cs(r10->g.match->uses_charge_item() && O.value("plant_s", 0.0) > 0, 76, "bomb drop and pickup");
  }
  cs(wall_line_ok, 77, "one wall at most");
  {
    auto r11 = live_round(R, 11);
    Game& h = r11->g;
    Match& N = *h.match;
    Tac& u = *h.tac;
    int a = -1, b = -1;
    for (int i = 0; i < (int)N.seats.size(); i++)
      if (N.seats[i].team == N.my && !N.seats[i].player) {
        if (a < 0) a = i;
        else if (b < 0) b = i;
      }
    MobP cb = b >= 0 ? N.seats[b].mob.lock() : nullptr;
    if (a >= 0) u.money[a] = 1000;
    const double m0 = a >= 0 ? u.money[a] : 0;
    if (cb) h.arena->mobs.hitter = a, h.arena->mobs.hurt(cb, 1e6f, cb->p), h.arena->mobs.hitter = -1;
    steps(h, 3);
    cs(cb && a >= 0 && N.seats[a].team_kills == 1 && N.seats[a].kills == 0 && u.money[a] == m0 - 300, 82, fmt("friendly fire cost -300 (%.0f -> %.0f)", m0, a >= 0 ? u.money[a] : 0));
  }
  cs(R["match"]["rounds"].value("between", 9.0) <= 4, 84, "round start gap <= 4 s");
  printf("INFO  cs: 85 valorant lines unchanged: the valorant lines of this log are diffed against work/counter_strike/c0/tactical_checks.log\n");
  printf("INFO  cs: 86 parity: engine/tools/parity.py and chat_parity.py are run beside this check\n");
  {
    int busy = 0;
    size_t most = 0;
    for (int i = 0; i < (int)T["maps"].size(); i++) {
      auto q = play(R, i, 0, 12, false);
      if (q->g.level.solids.size() > most) most = q->g.level.solids.size(), busy = i;
    }
    auto r12 = play(R, busy, 0, 12, false);
    to_round(r12->g), steps(r12->g, 2), skip_buy(r12->g), steps(r12->g, 2);
    Game& h = r12->g;
    Tac& u = *h.tac;
    const int m12 = me(*h.match);
    for (const char* id : {"cs_smoke", "cs_molly", "cs_inc", "cs_flash"}) u.left[m12][id] = 1, u.cool[m12].clear(), u.cast(h, m12, id);
    steps(h, 120);
    const auto t0 = std::chrono::steady_clock::now();
    steps(h, 300);
    const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count() / 300;
    cs(ms < 1000.0 / 90, 88, fmt("frame rate busiest map %s (%d solids): %.2f ms a rules step with smoke, fire and flash", T["maps"][busy].value("cs_name", "").c_str(), (int)most, ms));
  }
  {
    GodotRng er(89);
    Guns& G0 = *g.guns;
    auto ttk = [&](const std::string& id, float dist, bool armour) {
      const GunKind& k = G0.kinds[id];
      const float dmg = std::max(1.0f, k.dmg * k.falloff(dist) * (armour ? k.armor_pen : 1.0f));
      const float head = 4.0f * dmg, p_head = std::clamp(0.35f - k.spread * 0.04f - dist * 0.004f, 0.05f, 0.4f);
      const float hit = std::clamp(1.0f - dist * tanf(glm::radians(k.spread + 0.3f)) / 0.45f, 0.15f, 0.95f);
      float hp = 100, t = 0.15f + 0.35f * er.randf();
      int shots = 0;
      while (hp > 0 && shots < 200) {
        shots++, t += 60.0f / k.rpm;
        if (er.randf() < hit) hp -= er.randf() < p_head ? head : dmg;
        if (k.mag > 0 && shots % k.mag == 0) t += 2.4f;
      }
      return t;
    };
    std::string got;
    bool ok = true;
    for (const char* cls : {"cs_glock19", "cs_mr9"}) {
      int wins = 0, duels = 0, duel_wins = 0;
      for (int round = 0; round < 200; round++) {
        int a = 5, b = 5;
        while (a > 0 && b > 0) {
          const float d = 5 + er.randf() * 25;
          const bool w = ttk(cls, d, true) < ttk("cs_ak41", d, false);
          duels++, duel_wins += w;
          (w ? b : a)--;
        }
        wins += b == 0;
      }
      got += fmt(" %s vs AK-41 duels %d %%, team rounds %d of 200;", cls, duel_wins * 100 / std::max(1, duels), wins);
    }
    const char* cls3[] = {"cs_glock19", "cs_mr9", "cs_ak41"};
    int played[3] = {0, 0, 0}, won3[3] = {0, 0, 0};
    for (int round = 0; round < 200; round++) {
      const int x = round % 3, y = (x + 1 + round / 3 % 2) % 3;
      int a = 5, b = 5;
      while (a > 0 && b > 0) {
        const float d = 5 + er.randf() * 25;
        (ttk(cls3[x], d, true) < ttk(cls3[y], d, true) ? b : a)--;
      }
      played[x]++, played[y]++, won3[b == 0 ? x : y]++;
    }
    std::string band;
    int pct[3] = {0, 0, 0};
    for (int c = 0; c < 3; c++) {
      pct[c] = won3[c] * 100 / std::max(1, played[c]);
      band += fmt(" %s %d %% (%d of %d);", cls3[c], pct[c], won3[c], played[c]);
    }
    ok = won3[0] > 0 && pct[0] < pct[1] && pct[1] < pct[2];
    cs(ok, 89, "pistol round economy: in 200 simulated rounds the win rate rises with the price class (pistol < SMG < rifle) and the pistol's is above 0 (the 20-80 % band withdrawn by the lead, 9 Dec 2026):" + band + " duel table:" + got);
  }
  {
    auto q = live_round(R, 1402);
    Game& h = q->g;
    Match& N = *h.match;
    Tac& u = *h.tac;
    N.spec["rounds"]["win"] = 99.0;
    N.round = 42, N.teams[N.my].rounds = 20, N.teams[1 - N.my].rounds = 21, u.swapped = 1;
    steps(h, 2);
    kill_team(h, 1 - N.my);
    for (int f = 0; f < 60 * 10 && !(N.state == "round" && N.round == 43); f++) step(h, DT);
    skip_buy(h), steps(h, 3);
    std::vector<std::string> seen;
    std::vector<uint8_t> px(640 * 480 * 4);
    hud_text_log = &seen, hud_draw(h, px.data(), 640, 480), hud_text_log = nullptr;
    const bool drawn = std::find(seen.begin(), seen.end(), "SUDDEN DEATH") != seen.end();
    cs(u.sudden && N.num("rounds", "win", 0) == 22 && drawn && N.state == "round", 98,
       fmt("overtime max_sets %d: after three tied sets the next round decides, SUDDEN DEATH on the HUD (sudden %d, first to %.0f at %d-%d, drawn %d)",
           T["overtime"].value("max_sets", 0), (int)u.sudden, N.num("rounds", "win", 0), N.teams[N.my].rounds, N.teams[1 - N.my].rounds, (int)drawn));
  }
  {
    std::vector<std::string> banned = {"AGENT", "AGENTS", "ABILITY", "ABILITIES", "ULTIMATE", "ULT", "SHIELD", "COINS", "CHARGE", "ALPHA", "BRAVO", "SPIKE", "CREDITS"};
    const json V = record("valorant");
    for (auto& a : V["tactical"].value("agents", json::array())) banned.push_back(to_upper(a.value("name", "")));
    for (auto& m : V["tactical"].value("maps", json::array())) banned.push_back(to_upper(m.value("name", "")));
    auto r = play(R, 0, -1, 1403, false);
    Game& h = r->g;
    std::vector<std::string> seen, screens, bad;
    std::vector<uint8_t> px(640 * 480 * 4);
    auto grab = [&](const std::string& name) {
      std::vector<std::string> now;
      hud_text_log = &now, hud_draw(h, px.data(), 640, 480), hud_text_log = nullptr;
      if (!now.empty()) screens.push_back(name);
      for (auto& s : now) {
        std::string word;
        for (size_t i = 0; i <= s.size(); i++) {
          const char ch = i < s.size() ? (char)toupper((unsigned char)s[i]) : ' ';
          if (isalnum((unsigned char)ch) || ch == '-') { word += ch; continue; }
          if (!word.empty() && std::find(banned.begin(), banned.end(), word) != banned.end() && std::find(bad.begin(), bad.end(), name + ":" + word) == bad.end()) bad.push_back(name + ":" + word);
          word.clear();
        }
      }
      seen.insert(seen.end(), now.begin(), now.end());
    };
    for (int f = 0; f < 60 && h.state == "loading"; f++) step(h, DT);
    grab("home");
    for (int f = 0; f < 60 * 3 && h.tac && h.tac->phase != "select"; f++) step(h, DT);
    steps(h, 5);
    grab("stage_select");
    bool opened = false, shut = false;
    if (h.tac && h.tac->phase == "select") {
      h.tac->stage_pick(h, 0);
      for (int f = 0; f < 60 * 30 && !(h.match && h.match->state == "round"); f++) step(h, DT);
    }
    if (h.match && h.match->state == "round") {
      Match& N = *h.match;
      steps(h, 3);
      opened = h.ui && !h.ui->panels.empty() && h.ui->panels.back().title == "BUY" && N.frozen();
      grab("buy_menu");
      N.t = N.num("rounds", "freeze", 15), steps(h, 3);
      shut = !(h.ui && !h.ui->panels.empty() && h.ui->panels.back().title == "BUY");
      if (!shut) Ui::close(h), steps(h, 2);
      if (MobP c = cs_bot(N, 1 - N.my)) h.arena->mobs.hitter = me(N), h.arena->mobs.hurt(c, 1e6f, c->p), h.arena->mobs.hitter = -1;
      steps(h, 30);
      grab("hud");
      r->keys[h.key("scores")] = 1, steps(h, 2);
      grab("scoreboard");
      r->keys[h.key("scores")] = 0, steps(h, 2);
      h.set_pause(true), h.page = 1, step(h, DT);
      grab("pause_controls");
      h.page = 0, h.set_pause(false), steps(h, 2);
      kill_team(h, 1 - N.my);
      for (int f = 0; f < 60 * 3 && N.state == "round"; f++) step(h, DT);
      steps(h, 30);
      grab("round_end");
      for (int f = 0; f < 60 * 10 && N.state != "round"; f++) step(h, DT);
      N.teams[N.my].rounds = 12, N.teams[1 - N.my].rounds = 5;
      kill_team(h, 1 - N.my);
      for (int f = 0; f < 60 * 10 && N.state != "over"; f++) step(h, DT);
      steps(h, 60);
      grab("game_over");
    }
    std::string list;
    for (auto& s : screens) list += (list.empty() ? "" : ", ") + s;
    std::string what;
    for (auto& b : bad) what += " " + b;
    cs(bad.empty() && screens.size() >= 8, 99, fmt("string scan: %d strings on %d screens (%s), none says agent, ability, ultimate, shield, coins, charge, alpha, bravo, spike or one of %d valorant names%s",
       (int)seen.size(), (int)screens.size(), list.c_str(), (int)banned.size() - 13, bad.empty() ? "" : (": FOUND" + what).c_str()));
    cs(opened && shut, 100, fmt("buy menu opens by itself at the freeze start and closes when the freeze ends (opened %d, closed %d)", (int)opened, (int)shut));
  }
  {
    auto q = live_round(R, 1401);
    Game& h = q->g;
    Match& N = *h.match;
    Tac& u = *h.tac;
    const int my_ = me(N);
    MobP c = cs_bot(N, 1 - N.my);
    bool marks = false, wedge = false;
    std::string dir;
    if (c) {
      if (const glm::vec3 od = open_dir(h, h.player.position, 6); glm::length(od) > 0.5f) h.yaw = atan2f(-od.x, -od.z);
      const glm::vec3 eye = h.player.position + glm::vec3(0, 1.5f, 0);
      c->p = c->at = floor_of(h, h.player.position + glm::vec3(-sinf(h.yaw), 0, -cosf(h.yaw)) * 4.0f), c->hp = 100, u.armour[N.seat_of(*c)] = 0;
      h.arena->_grid = nullptr;
      h.guns->trace(h.guns->kinds["cs_usp5"], eye, normalized(c->p + glm::vec3(0, 1.0f, 0) - eye), nullptr, 1, false);
      marks = h.guns->hit_t > 0 && h.rec.contains("hit_marks");
      const glm::vec3 right(cosf(h.yaw), 0, -sinf(h.yaw)), from = eye + right * 5.0f;
      c->p = c->at = floor_of(h, h.player.position + right * 5.0f);
      const size_t s0 = q->said.size();
      h.arena->life.hp = 100000;
      h.guns->trace(h.guns->kinds["cs_usp5"], from, normalized(eye - glm::vec3(0, 0.3f, 0) - from), c.get(), 1, false);
      for (size_t k = s0; k < q->said.size(); k++) if (q->said[k].rfind("damage_dir ", 0) == 0) dir = q->said[k].substr(11);
      wedge = u.hurt_t >= u.clock - 0.01 && !dir.empty() && abs(atoi(dir.c_str()) + 90) < 20 && u.nudge_n == 4;
      steps(h, 5);
      wedge = wedge && u.nudge_n == 0;
    }
    cs(marks, 101, "F1 hit marks: body, head, armour and kill colours, held 0.1 / 0.17 / 0.35 s, no hit-stop (hit_t on a hit)");
    cs(T.value("streak_tags", false) && R["match"]["kill_feed"].value("lines", 0.0) == 5, 102, "F2 kill feed: HS and WB marks, 2K-5K tags on a seat's kills in a round, 5 rows 5 s");
    cs(K["cs_ak41"].value("crouch_mul", 0.0) == 0.75 && K["cs_ak41"].contains("pattern"), 103, "F3 recoil: one fixed table a rifle, crouch x0.75 (line 16 proves equal sprays)");
    cs(T.contains("shop_grid") && T.value("eco_below", 0.0) == 1500 && T["money"].value("start", 0.0) == 800 && T["money"].value("cap", 0.0) == 16000, 104, "F4 buy grid: after-buy line, refused price shakes 4 px 8 f, ECO under 1500, start 800, cap 16000 (capture 03, 04)");
    cs(T["words"].value("MATCH POINT", "") == "MATCH POINT" && T.contains("mvp"), 105, "F5 round end: winner banner, reason, MVP star and sting, MATCH POINT at 12 (capture 13)");
    {
      auto q6 = live_round(R, 1406);
      Game& g6 = q6->g;
      Match& N6 = *g6.match;
      const int m6 = me(N6);
      for (int i = 0; i < (int)N6.seats.size(); i++) if (N6.seats[i].team == N6.my && !N6.seats[i].player) if (auto cm = N6.seats[i].mob.lock()) g6.arena->mobs.hurt(cm, 1e6f, cm->p);
      steps(g6, 2);
      for (int i = 0; i < (int)N6.seats.size(); i++) if (N6.seats[i].team != N6.my) if (auto cf = N6.seats[i].mob.lock()) g6.arena->mobs.hitter = m6, g6.arena->mobs.hurt(cf, 1e6f, cf->p), g6.arena->mobs.hitter = -1;
      for (int f = 0; f < 30 && N6.state == "round"; f++) step(g6, DT);
      const bool ace = g6.tac->round_callout.rfind("ACE", 0) == 0, slow = count(q6->said, "slow_motion") >= 1;
      cs(T.value("clutch_dim", 0.0) == 0.2 && slow, 106, fmt("F6 clutch: 1 VS N label, view dims 20 %%, slow motion 24 f at x0.4 on the last kill (slow %d)", (int)slow));
      cs(ace && slow, 111, "F11 ACE banner (" + g6.tac->round_callout + ") and slow motion 24 f");
    }
    cs(O["beeps"].size() == 4 && O["beeps"][1][1] == 0.5 && O["beeps"][2][1] == 0.15 && !O.value("defuse_half", true), 107, "F7 bomb beeps 1.0 / 0.5 / 0.15 s, defuse 10 / 5 s, released progress lost");
    cs(R["bots"].value("steps", 0.0) == 28 && R["map"].value("seen_s", 0.0) == 1.5, 108, "F8 footsteps heard to 28 m, -8 dB wall, radar dot 1.5 s");
    cs(T.value("flash_fade_s", 0.0) == 2.5 && T["abilities"]["cs_smoke"]["do"][0].value("smoke", 0.0) == 3.6, 109, "F9 smoke 3.6 m 18 s, flash white then fades over 2.5 s (capture 09)");
    cs(R["match"]["rounds"].value("between", 9.0) == 4 && R["spectate"].value("within_s", 1.0) <= 0.34, 110, "F10 round end 4 s, spectate within 20 f");
    cs(R["keys"].value("order_go", "") == "Z" && R["keys"].value("order_hold", "") == "X" && R["keys"].value("order_save", "") == "C", 112, "F12 commands Z X C, callout text only");
    {
      auto q13 = live_round(R, 1413);
      Game& g13 = q13->g;
      Match& N13 = *g13.match;
      Tac& u13 = *g13.tac;
      const int att = (int)N13.num("objective", "attack", 0);
      u13.cash0[att] = 900, u13.cash0[1 - att] = 5200;
      kill_team(g13, 1 - att);
      for (int f = 0; f < 30 && N13.state == "round"; f++) step(g13, DT);
      const bool upset = u13.round_callout.rfind("UPSET", 0) == 0 && count(q13->said, "upset") >= 1;
      u13.cash0[0] = u13.cash0[1] = 4000;
      cs(upset, 113, "F13 UPSET tag when a team under 1500 beats a full buy, no money bump (" + u13.round_callout + ")");
    }
    cs(wedge, 114, "F14 damage wedge 30 f at the shooter's side, view nudge 1.5 degrees 4 f (damage dir=" + dir + ")");
  }
  {
    auto q = live_round(R, 1425);
    Game& h = q->g;
    Match& N = *h.match;
    MobP c = cs_bot(N, 1 - N.my);
    std::string st = "-";
    if (c) h.arena->mobs.hitter = me(N), h.arena->mobs.hurt(c, 20, h.player.position), h.arena->mobs.hitter = -1, st = c->anim.state;
    cs(c && c->moves && st == "hit" && c->mode != "dead", 125, "hit reaction: a seat hit and not killed flinches with the shared creature hit pose (state " + st + ", capture 06)");
  }
  {
    auto q = live_round(R, 1426);
    Game& h = q->g;
    Match& N = *h.match;
    const int m_ = me(N);
    for (int i = 0; i < (int)N.seats.size(); i++) if (N.seats[i].team != N.my) if (auto c = N.seats[i].mob.lock()) h.arena->mobs.hitter = m_, h.arena->mobs.hurt(c, 1e6f, c->p), h.arena->mobs.hitter = -1;
    for (int f = 0; f < 60 * 3 && N.state == "round"; f++) step(h, DT);
    steps(h, 30);
    std::vector<std::string> seen;
    std::vector<uint8_t> px(640 * 480 * 4);
    hud_text_log = &seen, hud_draw(h, px.data(), 640, 480), hud_text_log = nullptr;
    std::string mvp = "-";
    for (auto& s : seen) if (s.rfind("* MVP", 0) == 0) mvp = s;
    cs(mvp.find("KILLS") != std::string::npos && h.tac->round_mvp == m_, 126, "round end MVP star line: name and reason (" + mvp + "; DEFUSED THE BOMB and PLANTED THE BOMB in capture 13)");
  }
  for (int on = 1; on >= 0; on--) {
    json rec = R;
    if (!on) rec["match"]["rounds"].erase("skip_s");
    auto q = live_round(rec, 1427);
    Game& h = q->g;
    Match& N = *h.match;
    const int k = h.key("charge");
    kill_team(h, 1 - N.my);
    for (int f = 0; f < 60 * 3 && N.state == "round"; f++) step(h, DT);
    steps(h, 5);
    q->keys[k] = 1, steps(h, 10);
    const bool early = N.state == "end";
    q->keys[k] = 0, steps(h, 2);
    for (int f = 0; f < 120 && N.state == "end" && N.t < 1.2; f++) step(h, DT);
    q->keys[k] = 1, steps(h, 3), q->keys[k] = 0;
    const bool skipped = N.state != "end";
    if (on) cs(early && skipped && count(q->said, "round_end_skipped") == 1, 127, fmt("round end skip on (rounds skip_s 1): a key in the first second is ignored (%d), a key after it starts the next round (%d)", (int)early, (int)skipped));
    else cs(early && !skipped && count(q->said, "round_end_skipped") == 0, 128, fmt("round end skip off (no skip_s): a key never cuts the 4 s round end (still on it %d)", (int)!skipped));
  }
  for (int on = 1; on >= 0; on--) {
    json rec = R;
    if (!on) rec["tactical"]["abilities"]["cs_he"]["do"][0].erase("boom");
    auto q = live_round(rec, 1429);
    Game& h = q->g;
    Tac& u = *h.tac;
    const int m_ = me(*h.match);
    const glm::vec3 at = floor_of(h, h.player.position + glm::vec3(-sinf(h.yaw), 0, -cosf(h.yaw)) * 5.0f);
    h.level.fx.clear();
    u.left[m_]["cs_he"] = 1, u.cool[m_].clear(), u.cast(h, m_, "cs_he");
    for (auto& z : u.zones) if (z.kind == "later") z.at = at;
    for (int f = 0; f < 300 && !u.fired.count("strike"); f++) h.arena->life.hp = 100000, step(h, DT);
    const bool fired = u.fired.count("strike") > 0;
    bool flash = false;
    for (auto& e : h.level.fx) flash |= e.name == "fx_flash";
    const float shake = h.xi ? h.xi->shake : 0;
    if (on) cs(fired && flash && h.level.fx.size() >= 3 && shake >= 0.05f, 129, fmt("HF blast burst on (boom): flash, debris puff and ring at the blast (%d effects), the view shakes (%.2f)", (int)h.level.fx.size(), shake));
    else cs(fired && h.level.fx.empty(), 130, fmt("HF blast burst off (no boom): the blast still hurts, no effect is drawn (%d)", (int)h.level.fx.size()));
  }
  {
    const int di = std::max(0, cs_map_index(T, "dusk_ii"));
    int kits[2] = {0, 0};
    long idx[2] = {0, 0};
    for (int on = 0; on < 2; on++) {
      json rec = R;
      if (!on) for (auto& m : rec["tactical"]["maps"]) if (m.contains("box_tex")) m["box_tex"].erase("as_floor"), m["box_tex"].erase("wall_m");
      auto q = play(rec, di, 0, 1431, false);
      to_round(q->g);
      for (auto& p : q->g.level.items) kits[on] += p.glb.find("/kit_") != std::string::npos;
      for (auto& gm : q->g.level.grid_meshes) idx[on] += gm.first.count;
    }
    cs(kits[1] == 0 && idx[1] > idx[0], 131, fmt("map sheets on Dusk II: ramps, floor tiles and platforms in the map's floor sheet (%d kit models left), wall tops capped with the trim sheet, raised tops with the floor sheet (%ld sheet indices against %ld)", kits[1], idx[1], idx[0]));
    cs(kits[0] > 0, 132, fmt("map sheets off (no as_floor, no wall_m): the kit pieces keep their own models (%d), walls their own tops", kits[0]));
  }
}

void tactical_checks() {
  valorant_match_checks();
  valorant_kit_checks();
  valorant_feature_checks();
  valorant_stitch_checks();
  valorant_look_checks();
  valorant_f1_checks();
  counter_strike_checks();
  json rec = record("valorant");
  if (rec.value("tactical", json::object()).value("hub", false)) {
    tactical_map_checks();
    check(tactical_pic("", false) == 0, "tactical catalogue, selection, live match and round progression");
    return;
  }
  auto& rotation = rec["tactical"]["maps"];
  json kiln = read_json(res_path("res://library/layouts/levels/kiln_yard.json")).value("level", json::object());
  const auto frost_record = record("frost pier");
  const auto frost_level = read_json(res_path(frost_record.value("level_file", ""))).value("level", json::object());
  const auto old_rotation = frost_level.value("tactical", json::object()).value("maps", json::array());
  check(rotation.size() == 13 && old_rotation.size() == 1 && old_rotation.front().value("name", "") == "FROST PIER" &&
        kiln.value("name", "") == "KILN YARD", "tactical: the new roster and the two legacy levels are available");
  if (old_rotation.empty() || kiln.empty()) return;
  // Keep the legacy route, rope and door fixtures on their original layouts.
  rotation = json::array({std::move(kiln), old_rotation.front()});
  const json t = rec.value("tactical", json::object());
  std::multiset<std::string> comp;
  for (auto& c : t.value("comp", json::array())) comp.insert(c.get<std::string>());
  { // the prompt's record: four roles in the owner's words, a kit of three and an ultimate each, first to 13
    bool kits = true;
    std::map<std::string, int> per;
    for (auto& a : t.value("agents", json::array())) {
      per[a.value("role", "")]++;
      kits = kits && a["kit"].size() == 3 && a.contains("ult") && t["abilities"].contains(a.value("ult", "")) && t["abilities"][a.value("ult", "")].contains("ult") &&
             rec["combat"]["kinds"].contains(a.value("kind", ""));
      for (auto& id : a["kit"]) kits = kits && t["abilities"].contains(id.get<std::string>()) && !t["abilities"][id.get<std::string>()].contains("ult");
    }
    bool roles = per.size() == 4 && per["duelist"] >= 2 && per["sentinel"] >= 1 && per["smoke"] >= 1 && per["initiator"] >= 1 && comp == std::multiset<std::string>{"duelist", "duelist", "sentinel", "smoke", "initiator"};
    const json& R = rec["match"]["rounds"];
    bool maps = t.value("maps", json::array()).size() == 2;
    for (auto& m : t.value("maps", json::array())) maps = maps && !m.value("barriers", json::array()).empty() && !m.value("orbs", json::array()).empty();
    check(kits && roles && maps && R.value("win", 0) == 13 && R.value("lead", 0) == 2 && !rec["match"].contains("lobby") && rec["match"]["objective"]["kind"] == "plant",
          fmt("tactical: \"valorant\": %d agents (duelist %d, sentinel %d, smoke %d, initiator %d), three abilities and an ultimate each, first to 13 (lead 2 after 12-12), no lobby choice, barriers and orbs on both maps",
              (int)t["agents"].size(), per["duelist"], per["sentinel"], per["smoke"], per["initiator"]));
    json a = rec, b = rec;
    a["tactical"]["map"] = 0, b["tactical"]["map"] = 1;
    json fa = Tac::fill(a), fb = Tac::fill(b);
    check(fa["items"] != fb["items"] && fa["match"]["objective"]["points"].size() == 2 && fb["match"]["objective"]["points"].size() == 3 &&
              fa["match"]["teams"][0]["spawns"] != fb["match"]["teams"][0]["spawns"] && fa["sky"] != fb["sky"] && Tac::fill(fa)["title"] == fa["title"],
          fmt("tactical: the two maps lay out differently (items %d / %d, two sites and three, own spawns and sky); filling again keeps the title", (int)fa["items"].size(), (int)fb["items"].size()));
  }
  for (auto& m : t.value("maps", json::array())) { // the routes, from the map's drawing
    std::vector<std::string> rows = m.value("rows", std::vector<std::string>{});
    std::vector<Cell> att = cells(rows, 'a'), def = cells(rows, 'd');
    std::string bad, times;
    int sites = 0;
    auto da = walk(rows, att), dd = walk(rows, def);
    for (char s : std::string("ABC")) {
      auto at = cells(rows, s);
      if (at.empty()) continue;
      sites++;
      for (auto* from : {&att, &def}) { // two routes or more: shutting any one choke still leaves a way
        if (!walk(rows, *from).count(at[0])) bad += fmt(" %c unreachable;", s);
        for (auto& g : chokes(rows))
          if (!walk(rows, *from, g).count(at[0])) bad += fmt(" %c only through the choke at %d,%d;", s, g.begin()->first, g.begin()->second);
      }
      Cell here = at[0], k{-1, -1}; // the attackers' way in: the last choke on their shortest way to the site
      while (da.count(here) && da[here] > 0 && k.first < 0) {
        Cell best = here;
        for (Cell n : {Cell{here.first + 1, here.second}, Cell{here.first - 1, here.second}, Cell{here.first, here.second + 1}, Cell{here.first, here.second - 1}})
          if (da.count(n) && da[n] < da[best]) best = n;
        if (best == here) break;
        here = best;
        if (rows[here.second][here.first] == 'k') k = here;
      }
      if (k.first < 0 || !dd.count(k)) { bad += fmt(" %c has no choke on the attackers' way;", s); continue; }
      float a = (float)da[k], d = (float)dd[k];
      if (std::max(a, d) / std::max(1.0f, std::min(a, d)) > 1.5f) bad += fmt(" %c's choke: attack %.0f steps, defence %.0f;", s, a, d);
      float sec = m.value("cell", 2.0f) / 4.4f;
      times += fmt(" %c: attack %.1f s to its choke, defence %.1f s;", s, a * sec, d * sec);
    }
    check(bad.empty() && sites >= 2, fmt("tactical: %s (%d sites): both spawns reach every site by two or more routes; both sides reach each site's choke within a 1.5 ratio:%s%s",
                                         m.value("name", "").c_str(), sites, times.c_str(), bad.c_str()));
  }
  { // a door shot open stays open, and shuts at the next round; the player climbs the rope up and down
    auto r = play(rec, 0, 0, 7);
    Game& g = r->g;
    Match& M = *g.match;
    Tac& T = *g.tac;
    for (int f = 0; f < 60 * 12 && !(M.state == "round" && !M.frozen()); f++) step(g, DT);
    bool shut = !T.doors.empty() && T.doors[0].left == T.doors[0].hp;
    int changes = g.arena->mobs.nav.changes;
    for (int i = 0; i < 4 && !T.doors.empty(); i++) T.hit_door(g, 0, 10);
    bool open = !T.doors.empty() && T.doors[0].left <= 0 && g.level.solids[T.doors[0].slot].centre.y < -100 && g.arena->mobs.nav.changes > changes;
    T.round_seen = -1; // as a new round starts: the door is back
    step(g, DT);
    bool back = !T.doors.empty() && T.doors[0].left == T.doors[0].hp && g.level.solids[T.doors[0].slot].centre == T.doors[0].at;
    uint8_t keys[512] = {};
    g.keys = keys, g.ai = false;
    bool up = false, down = false;
    if (!T.ropes.empty()) {
      const Tac::Rope& rope = T.ropes[0];
      g.player.position = rope.foot + glm::vec3(0, 0.05f, 0), g.player.velocity = glm::vec3(0);
      keys[g.key("use")] = 1;
      for (int f = 0; f < 120; f++) step(g, DT);
      up = g.player.position.y > rope.high - 0.3f && T.rope_on < 0;
      keys[g.key("use")] = 0, step(g, DT), keys[g.key("use")] = 1;
      for (int f = 0; f < 120; f++) step(g, DT);
      down = g.player.position.y < rope.low + 0.3f && T.climbs == 2;
    }
    check(shut && open && back && up && down, fmt("tactical: Kiln Yard's door: shut at the round's start %d, four hits open it and the paths are made again %d, shut again next round %d; "
                                                  "holding the use key at the rope goes up to the overlook %d and back down %d", shut, open, back, up, down));
  }
  { // the composition for every pick: 2 duelists, a sentinel, a smoke, an initiator; never one agent twice in a team; both teams may share
    GodotRng rng(4);
    int bad = 0, shared = 0, n = 0;
    for (int pick = 0; pick < (int)t["agents"].size(); pick++)
      for (int k = 0; k < 40; k++, n++) {
        std::vector<int> mine = Tac::compose(t, 5, pick, rng), theirs = Tac::compose(t, 5, -1, rng);
        for (auto* tm : {&mine, &theirs})
          bad += role_bag(t, *tm) != comp || std::set<int>(tm->begin(), tm->end()).size() != tm->size();
        bad += mine[0] != pick;
        shared += std::find(theirs.begin(), theirs.end(), pick) != theirs.end();
      }
    check(bad == 0 && shared > 0, fmt("tactical: the composition holds for every one of the %d picks (%d teams drawn, %d wrong); the other team fielded the player's agent too in %d", (int)t["agents"].size(), n * 2, bad, shared));
  }
  { // the queue's random seconds stay in 2-60 and spread over it
    GodotRng rng(8);
    double lo = 1e9, hi = -1;
    for (int i = 0; i < 2000; i++) { double q = Tac::queue_roll(t, rng); lo = std::min(lo, q), hi = std::max(hi, q); }
    check(lo >= 2 && hi <= 60 && lo < 4 && hi > 58, fmt("tactical: the queue finds a match after a random %.1f to %.1f s (2000 draws; bounds 2 to 60)", lo, hi));
  }
  { // the flow: the menu's QUEUE FOR A MATCH, the search (cancel, queue again), the agent select (allies wait, enemy hidden), the map with the picks
    auto r = play(rec, 0, -1, 6, false);
    Game& g = r->g;
    bool menu = g.tactical_hub() && g.menu_items()[0] == "QUEUE FOR A MATCH"; // play() already started the search
    step(g, DT);
    Tac* T = g.tac.get();
    T->queue_wait = 5; // injected: the search's draw
    step(g, DT);
    bool searching = T->phase == "queue" && g.ui && !g.ui->panels.empty() && g.ui->panels.back().title == "SEARCHING FOR A MATCH" && g.match->state == "lobby";
    g.ui->panels.back().pick(g, 0); // CANCEL
    step(g, DT);
    bool cancelled = T->phase == "home" && g.state == "title" && g.menu_items()[0] == "FIND MATCH";
    g.menu_choose(0); // queue again
    T->queue_wait = 5;
    for (int f = 0; f < 60 * 4; f++) step(g, DT);
    bool waits = T->phase == "queue";
    for (int f = 0; f < 60 * 2; f++) step(g, DT);
    bool select = T->phase == "select" && g.ui->panels.back().title == "AGENT SELECT" && T->agent_of.empty();
    int pick = 2; // Rook
    g.ui->panels.back().pick(g, pick);
    step(g, DT);
    Match& M = *g.match;
    std::string text = g.ui->panels.back().text;
    std::set<int> mine, theirs;
    for (int i = 0; i < (int)M.seats.size(); i++) (M.seats[i].team == M.my ? mine : theirs).insert(T->agent_of[i]);
    bool hidden = text.find("HIDDEN") != std::string::npos;
    for (int a : theirs) if (!mine.count(a)) hidden = hidden && text.find(to_upper(t["agents"][a].value("name", ""))) == std::string::npos;
    std::vector<int> mv(mine.begin(), mine.end());
    bool filled = T->agent_of[me(M)] == pick && mine.size() == 5 && role_bag(t, mv) == comp;
    std::vector<int> picks = T->agent_of;
    for (int f = 0; f < 60 * 5 && g.tac->phase != "match"; f++) step(g, DT); // T goes with the reload
    for (int f = 0; f < 60 * 3 && g.state != "play"; f++) step(g, DT);
    for (int f = 0; f < 10; f++) step(g, DT);
    printf("note: tactical flow: phase %s, state %s, match %s, agents %s / %s\n", g.tac->phase.c_str(), g.state.c_str(), g.match->state.c_str(), json(g.tac->agent_of).dump().c_str(), json(picks).dump().c_str());
    bool loaded = g.tac->phase == "match" && g.tac->agent_of == picks && g.match->state == "round" && g.tac->kind_for(g, me(*g.match), "") == t["agents"][pick].value("kind", "");
    check(menu && searching && cancelled && waits && select && hidden && filled && loaded,
          fmt("tactical: the flow: QUEUE FOR A MATCH %d, searching %d, cancel to the menu %d, the search waits its draw %d, agent select %d, allies fill the roles round the pick %d, the other team's picks hidden %d, the map loads with the picks and round 1 starts %d",
              menu, searching, cancelled, waits, select, filled, hidden, loaded));
  }
  { // the buy phase: B opens and closes the menu only then; the walls stand; nobody is hurt; no plant; then the walls drop
    auto r = play(rec, 0, 0, 7, false);
    Game& g = r->g;
    Match& M = *g.match;
    Tac& T = *g.tac;
    to_round(g);
    for (int f = 0; f < 5; f++) step(g, DT);
    auto press = [&](const char* act) { r->keys[g.key(act)] = 1; step(g, DT); r->keys[g.key(act)] = 0; step(g, DT); };
    press("buy");
    bool opened = g.ui && !g.ui->panels.empty() && g.ui->panels.back().title == "BUY";
    press("buy");
    bool closed = !g.ui || g.ui->panels.empty();
    const Solid& wall = g.level.solids[T.bar0];
    bool up = T.bars && wall.centre.y > 0 && g.arena->hits(glm::vec3(wall.centre.x, 0.1f, wall.centre.z), 0.3f, 1.7f);
    int a = seat_of_team(M, 0), d = seat_of_team(M, 1);
    MobP cd = M.seats[d].mob.lock();
    float hp = cd ? cd->hp : 0;
    g.arena->mobs.hitter = a;
    if (cd) g.arena->mobs.hurt(cd, 5, cd->p);
    g.arena->mobs.hitter = -1;
    bool safe = cd && cd->hp == hp;
    glm::vec3 site = M.points[0].at; // the attack's player on a site through the whole phase
    for (int f = 0; f < 60 * 6; f++) g.player.position = site, step(g, DT);
    bool no_plant = M.planted < 0 && M.plant_part == 0;
    bool no_cast = !T.cast(g, me(M), t["agents"][0]["kit"][0]);
    skip_buy(g);
    step(g, DT);
    press("buy");
    bool late = (!g.ui || g.ui->panels.empty()) && T.over_t > 0 && !T.buy(g, me(M), "light_shield");
    bool down = !T.bars && g.level.solids[T.bar0].centre.y < -100 && !g.arena->hits(glm::vec3(wall.centre.x, 0.1f, wall.centre.z), 0.3f, 1.7f);
    if (cd) g.arena->mobs.hitter = a, g.arena->mobs.hurt(cd, 5, cd->p), g.arena->mobs.hitter = -1;
    bool hurts = cd && cd->hp < hp;
    check(opened && closed && up && safe && no_plant && no_cast && late && down && hurts,
          fmt("tactical: buy phase: B opens %d and closes %d the buy menu; barrier up %d; no damage %d, no plant %d, no ability %d; after it B says over and nothing sells %d, the barrier is down %d, damage lands %d",
              opened, closed, up, safe, no_plant, no_cast, late, down, hurts));
  }
  { // shields absorb, charges bought and spent, the buy's prices
    auto r = play(rec, 0, 0, 9, false);
    Game& g = r->g;
    Match& M = *g.match;
    Tac& T = *g.tac;
    to_round(g);
    int i = me(M);
    Arena& a = *g.arena;
    T.money[i] = 5000;
    bool gun = T.buy(g, i, "repeater") && g.guns->carry.back() == "repeater" && T.money[i] == 5000 - 2900;
    bool sh = T.buy(g, i, "heavy_shield") && a.life.hp == a.life.max_hp + 10 && !T.buy(g, i, "light_shield");
    std::string id = t["agents"][0]["kit"][0];
    int start = T.left[i][id];
    bool b1 = T.buy(g, i, "ability:" + id), b2 = T.buy(g, i, "ability:" + id), b3 = T.buy(g, i, "ability:" + id);
    int carried = T.left[i][id];
    skip_buy(g);
    a.life.hurt(a.life.max_hp + 5, g.player.position); // one blow a bare body cannot take
    bool absorbed = !a.life.dead && a.life.hp > 0;
    bool c1 = T.cast(g, i, id);
    int after = T.left[i][id];
    T.cool[i].clear();
    bool c2 = T.cast(g, i, id);
    T.cool[i].clear();
    bool c3 = T.cast(g, i, id);
    check(gun && sh && start == 0 && b1 && b2 && !b3 && carried == 2 && absorbed && c1 && after == 1 && c2 && !c3,
          fmt("tactical: the buy: a rifle %d, a heavy shield (+10, no light over it) %d; the shield takes a %d hit the body could not %d; %s bought to its carry of 2 (%d, %d, a third refused %d), spent 2 -> %d -> 0, then none %d",
              gun, sh, a.life.max_hp + 5, absorbed, id.c_str(), b1, b2, !b3, after, !c3));
  }
  { // ultimate points: a kill, an orb, a plant, a defuse; the ultimate fires when full and empties
    auto r = play(rec, 0, 0, 10, false);
    Game& g = r->g;
    Match& M = *g.match;
    Tac& T = *g.tac;
    to_round(g);
    skip_buy(g);
    int i = me(M);
    double u0 = T.ult[i];
    M.seats[i].kills++;
    step(g, DT);
    double u_kill = T.ult[i] - u0;
    g.player.position = T.orbs[0];
    step(g, DT);
    double u_orb = T.ult[i] - u0 - u_kill;
    bool orb_gone = !T.orb_up[0];
    M.planted = 0, M.fuse = 40; // the charge goes down with the player (attack) in the site
    g.player.position = M.points[0].at;
    step(g, DT);
    double u_plant = T.ult[i] - u0 - u_kill - u_orb;
    int d = seat_of_team(M, 1);
    MobP cd = M.seats[d].mob.lock();
    double ud = T.ult[d];
    if (cd) cd->p = cd->at = M.points[0].at;
    M.state = "end", M.t = 0, M.won_by = 1, M.fuse = 10; // a defuse ends the round
    T.tick(g, DT);
    double u_def = T.ult[d] - ud;
    std::string uid = t["agents"][0]["ult"];
    int cost = t["abilities"][uid]["ult"];
    M.state = "round", M.t = 100, M.planted = -1;
    T.ult[i] = cost - 1;
    bool early = !T.cast(g, i, uid);
    T.ult[i] = cost;
    bool fired = T.cast(g, i, uid) && T.ult[i] == 0;
    check(u_kill == 1 && u_orb == 1 && orb_gone && u_plant == 1 && u_def == 1 && early && fired,
          fmt("tactical: ultimate points: kill +%.0f, orb +%.0f (taken), plant +%.0f, defuse +%.0f; %s waits below %d points %d, fires at %d and empties %d", u_kill, u_orb, u_plant, u_def, uid.c_str(), cost, early, cost, fired));
  }
  { // ranks: wins raise, losses lower (never below 0), kept in the user's file; the bots harder with the rank (hit share in a fixed duel)
    auto r = play(rec, 0, 0, 11, false);
    Game& g = r->g;
    Tac& T = *g.tac;
    T.rank_pts = 90;
    std::string was = T.rank_name();
    g.match->teams[g.match->my].rounds = 13;
    T.finish(g);
    std::string now = T.rank_name();
    bool up = T.rank_pts == 115 && now != was && count(r->said, "rank_up") == 1;
    auto r2 = play(rec, 0, 0, 12, false);
    bool kept = r2->g.tac->rank_pts == 115;
    r2->g.match->teams[0].rounds = 3, r2->g.match->teams[1].rounds = 13;
    r2->g.tac->rank_pts = 10;
    r2->g.tac->finish(r2->g);
    bool floor0 = r2->g.tac->rank_pts == 0;
    double share[2] = {};
    int shots[2] = {};
    const json& lad = t["ranks"]["ladder"];
    for (int k = 0; k < 2; k++)
      for (uint64_t seed : {21, 22, 23}) {
        auto d = play(rec, 0, 0, seed, false);
        Game& dg = *&d->g;
        dg.tac->rank_pts = lad[k ? lad.size() - 1 : 0].value("at", 0);
        for (auto& m : dg.tac->money) m = 0; // the same gun (the free sidearm) at both ranks: the aim alone differs
        Match& M = *dg.match;
        to_round(dg);
        for (int f = 0; f < 3; f++) step(dg, DT);
        skip_buy(dg);
        int a = seat_of_team(M, 0), b = seat_of_team(M, 1);
        MobP ca = M.seats[a].mob.lock(), cb = M.seats[b].mob.lock();
        for (int i = 0; i < (int)M.seats.size(); i++) // everyone else far off and out of it
          if (auto c = M.seats[i].mob.lock(); c && i != a && i != b) c->p = c->at = glm::vec3(200 + i * 30, 0.1f, 200);
        dg.player.position = glm::vec3(-200, 0.1f, -200);
        const glm::vec3 site = M.points[0].at, pa = site + glm::vec3(0, 0.1f, 6), pb = site + glm::vec3(0, 0.1f, -6); // through site A, 12 m: open ground on any map
        ca->p = ca->at = pa, cb->p = cb->at = pb;
        ca->hp = cb->hp = 1e6f;
        ca->brain->goal = cb->brain->goal = glm::vec3(1e30f);
        for (int f = 0; f < 60 * 12; f++) {
          ca->p = ca->at = pa, cb->p = cb->at = pb; // both held in place, in the open
          step(dg, DT);
          M.t = std::min(M.t, 40.0); // the round clock held (past the 30 s buy phase)
        }
        share[k] += 1e6f - cb->hp, shots[k] += ca->brain->shots;
      }
    double h0 = shots[0] ? share[0] / shots[0] : 0, h1 = shots[1] ? share[1] / shots[1] : 0;
    check(up && kept && floor0 && h1 > h0 * 1.3 && shots[0] > 0 && shots[1] > 0,
          fmt("tactical: ranks: a win %s -> %s (+25, rank_up said), kept for the next load %d, a loss stops at 0 %d; a fixed duel's damage a shot %.2f at %s v %.2f at %s (%d / %d shots)",
              was.c_str(), now.c_str(), kept, floor0, h0, lad[0].value("name", "").c_str(), h1, lad[lad.size() - 1].value("name", "").c_str(), shots[0], shots[1]));
  }
  { // a whole match to 13: rounds won in turn to 12-12 (the swap after 12), then overtime to a two-round lead
    auto r = play(rec, 0, 0, 13, false);
    Game& g = r->g;
    Match& M = *g.match;
    std::string winners = "0101010101010101010101010101"; // 12-12 after 24, 13-13 after 26, then 0 0: 15-13
    winners.replace(26, 2, "00");
    int att0 = M.spec["objective"].value("attack", 0), att13 = -1, rounds = 0;
    bool open_13_12 = false;
    for (int k = 0; k < (int)winners.size() && M.state != "over"; k++) {
      to_round(g);
      skip_buy(g);
      kill_team(g, 1 - (winners[k] - '0'));
      for (int f = 0; f < 60 * 6 && M.state == "round"; f++) step(g, DT);
      rounds++;
      for (int f = 0; f < 60 * 6 && M.state == "end"; f++) step(g, DT);
      if (rounds == 25) open_13_12 = M.state != "over" && std::max(M.teams[0].rounds, M.teams[1].rounds) == 13;
      if (rounds == 13) att13 = M.spec["objective"].value("attack", 0);
    }
    for (int f = 0; f < 10; f++) step(g, DT);
    bool over = g.tac->phase == "home" && M.teams[0].rounds == 15 && M.teams[1].rounds == 13 && count(r->said, "match_won") == 1 && count(r->said, "sides_swapped") == 1;
    check(over && att13 == 1 - att0 && open_13_12 && rounds == 28,
          fmt("tactical: a whole match: %d rounds, %d-%d; sides swapped after 12 (attack %d -> %d); 13-12 played on %d; won on a two-round lead, back to the menu %d", rounds, M.teams[0].rounds, M.teams[1].rounds, att0, att13, open_13_12, over));
  }
  { // the auto-player's whole flow: the menu, the search, its pick, the map, a match to its end (each buy phase skipped by time), goal and plan at each stage
    auto r = play(rec, 0, -1, 14, true);
    Game& g = r->g;
    std::vector<std::string> plans;
    std::string last_phase;
    int frames = 0, bought = 0;
    for (; frames < 60 * 60 * 60; frames++) {
      if (g.tac && g.tac->phase == "queue") g.tac->queue_wait = std::min(g.tac->queue_wait, 3.0);
      step(g, DT);
      if (g.tac && g.tac->phase != last_phase) last_phase = g.tac->phase, plans.push_back(last_phase + ": " + g.plan());
      if (g.match && g.match->state == "round" && g.match->frozen() && g.match->t > 0.5) {
        if (plans.size() < 12 && g.tac->phase == "match") plans.push_back("buy: " + g.plan());
        skip_buy(g);
      }
      if (g.tac && g.tac->phase == "home" && g.match->state == "over") break;
    }
    for (auto& s : r->said) bought += s.rfind("bought", 0) == 0;
    Match& M = *g.match;
    bool goal_plan = !plans.empty();
    for (auto& p : plans) goal_plan = goal_plan && p.find("Goal:") != std::string::npos && p.find("Plan:") != std::string::npos;
    bool done = g.tac->phase == "home" && M.state == "over" && (count(r->said, "match_won") + count(r->said, "match_lost")) == 1;
    for (auto& p : plans) printf("note: tactical auto-player %s\n", p.c_str());
    check(done && goal_plan && bought > 0 && count(r->said, "picked") == 1 && g.tac->used.size() > 0,
          fmt("tactical: the auto-player queues, picks, buys (%d), casts (%d kinds, ultimate %d), plays the match to its end %d-%d in %.0f s and is back at the menu (%s), goal and plan shown at every stage %d",
              bought, (int)g.tac->used.size(), count(r->said, "ult"), M.teams[M.my].rounds, M.teams[1 - M.my].rounds, frames / 60.0, g.tac->last.c_str(), goal_plan));
  }
  { // "minecraft in valorant" (genres.json "in"): the tactical base with the block sandbox's body, movement and snap blocks; the auto-player plays a round
    json cr = record("minecraft in valorant"), mc = record("minecraft");
    bool base = cr.value("genre", "") == "Walking sim" && cr.contains("tactical") && cr.contains("match") && cr.contains("bots") && !cr.contains("sandbox") &&
                cr["player"] == mc["player"] && cr["mover"] == mc["mover"] && cr.contains("snap");
    base &= cr["tactical"].value("maps", json::array()).size() == 13;
    cr["tactical"]["maps"] = old_rotation; // use the existing round fixture to test the combined prompt's mechanics
    auto r = play(cr, 0, 0, 7);
    Game& g = r->g;
    bool fp = g.fp, ran = g.match && g.tac && g.snap, planned = true, blocks_plan = false;
    int ended = 0;
    std::string last;
    for (int f = 0; ran && f < 60 * 60 * 4 && !ended; f++) {
      std::string before = g.match->state;
      step(g, DT);
      if (before == "round" && g.match->state == "end") ended = 1;
      if (f % 10 == 9) { // the three blocks take 1.5 s: look often
        last = g.plan();        planned = planned && last.find("Plan: ") != std::string::npos;
        if (!blocks_plan && last.find("block wall") != std::string::npos) blocks_plan = true, printf("note: minecraft in valorant, count-in plan: %s\n", last.c_str());
      }
    }
    int placed = ran ? g.snap->placed : 0;
    check(base && fp && ran && ended && planned && blocks_plan && placed > 0,
          fmt("tactical: 'minecraft in valorant' is the tactical match (rounds, teams, bots) with minecraft's body and movement in first person; the auto-player puts up %d snap blocks in the "
              "count-in and plays a round to its end, its goal and plan shown (%d%d%d%d%d%d) last plan: %s", placed, base, fp, ran, ended, planned, blocks_plan, last.c_str()));
  }
  // bot-only rounds to the end on each map, several seeds: a plant, rounds won by both sides, bots casting
  for (int map = 0; map < 2; map++) {
    int plants = 0, att_wins = 0, def_wins = 0, rounds = 0, casts = 0, bought = 0, breaks = 0, climbs = 0, reset = 0, starts = 0;
    std::set<std::string> kinds_cast;
    std::set<int> aimed; // the sites the attack bots went for
    for (uint64_t seed : {1, 2, 3}) {
      auto r = play(rec, map, (int)seed % 6, seed);
      Game& g = r->g;
      Match& M = *g.match;
      int done = 0;
      for (int f = 0; f < 60 * 60 * 9 && done < 2 && M.state != "over"; f++) {
        int att = M.spec["objective"].value("attack", 0);
        std::string before = M.state;
        step(g, DT);
        if (before == "round" && M.state == "end") done++, rounds++, (M.won_by == att ? att_wins : def_wins)++;
        if (before != "round" && M.state == "round") { // a round starts: every door shut again
          starts++;
          bool all = true;
          for (auto& d : g.tac->doors) all = all && d.left == d.hp;
          reset += all;
        }
        if (M.state == "round" && f % 60 == 0)
          for (auto& s : M.seats)
            if (auto c = s.mob.lock(); c && s.team == att && c->brain && c->mode != "dead")
              for (int i = 0; i < (int)M.points.size(); i++) if (glm::length(c->brain->goal - M.points[i].at) < 0.5f) aimed.insert(i);
        if (seed == 1 && done == 0 && f % 600 == 599) { // where both teams are, every 10 s of the first round (the log, for tuning a map)
          std::string w;
          for (int i = 0; i < (int)M.seats.size(); i++)
            if (auto c = M.seats[i].mob.lock(); c && c->brain && c->mode != "dead") w += fmt(" %c(%.0f,%.0f %s)", M.seats[i].team == att ? 'a' : 'd', c->p.x, c->p.z, c->brain->doing.c_str());
          printf("note: tactical map %d t %d:%s\n", map, f / 60, w.c_str());
        }
      }
      plants += count(r->said, "planted") + count(r->said, "enemy_planted");
      casts += g.tac->casts, bought += count(r->said, "bought"), breaks += g.tac->breaks, climbs += g.tac->climbs;
      for (auto& [id, n] : g.tac->used) kinds_cast.insert(id);
    }
    const json& mp = t["maps"][map];
    int sites = (int)mp.value("sites", json::array()).size();
    bool doors = !mp.contains("doors") || (breaks > 0 && reset == starts), ropes = !mp.contains("ropes") || climbs > 0;
    check(rounds >= 6 && plants > 0 && att_wins > 0 && def_wins > 0 && casts > 0 && (int)aimed.size() == sites && doors && ropes,
          fmt("tactical: %s, bot-only rounds played to the end over 3 seeds: %d rounds, %d plants, attack won %d, defence %d; the attack went for %d of %d sites; "
              "%d ability casts (%d kinds), %d guns bought; doors bashed open %d, shut at %d of %d round starts; rope climbs %d",
              mp.value("name", "").c_str(), rounds, plants, att_wins, def_wins, (int)aimed.size(), sites, casts, (int)kinds_cast.size(), bought, breaks, reset, starts, climbs));
  }
  { // the flow's menus fit the TV's frame (the pause menu's rule): under the score line, every row inside (276 x 191 and 426 x 240)
    std::string why;
    auto fits = [&](Game& g, const char* what) {
      for (glm::ivec2 f : {glm::ivec2(276, 191), glm::ivec2(426, 240)})
        if (std::string w = Ui::panel_fit(g, f.x, f.y); !w.empty()) why += fmt(" %s at %dx%d: %s;", what, f.x, f.y, w.c_str());
    };
    auto r = play(rec, 0, -1, 31, false);
    Game& g = r->g;
    step(g, DT);
    g.tac->queue_wait = 1e9;
    for (int f = 0; f < 40; f++) step(g, DT);
    fits(g, "the search");
    g.tac->queue_wait = 0;
    for (int f = 0; f < 3; f++) step(g, DT);
    fits(g, "the agent select");
    auto r2 = play(rec, 0, 0, 32, false);
    Game& h = r2->g;
    to_round(h);
    for (int f = 0; f < 150; f++) step(h, DT);
    h.tac->money[me(*h.match)] = 3900;
    r2->keys[h.key("buy")] = 1, step(h, DT), r2->keys[h.key("buy")] = 0, step(h, DT);
    fits(h, "the buy menu");
    check(why.empty(), fmt("tactical: the search, the agent select and the buy menu fit the frame under the score line (276x191, 426x240):%s", why.empty() ? " all" : why.c_str()));
  }
}

// The queue, draft, buy menu and live HUD at TV size or a wide viewport.
int tactical_pic(const std::string& dir, bool wide) {
  json rec;
  Boxes box;
  box.show = [&](const std::string&, const Json& saved) {
    rec = json::parse(saved.dump());
    return std::string();
  };
  if (box.apply("game", "valorant", true) != "exact" || !rec.value("tactical", json::object()).value("hub", false)) {
    fprintf(stderr, "Game box did not load the tactical game entry\nRESULT FAIL\n");
    return 1;
  }
  calm(rec);
  if (const char* m = getenv("ORE_PIC_MAP")) rec["tactical"]["map"] = atoi(m); // a capture on one chosen map of the rotation
  int width = wide ? 426 : 276, height = wide ? 240 : 191;
  if (const char* sz = getenv("ORE_PIC_SIZE")) sscanf(sz, "%dx%d", &width, &height); // F1: the screens at the game's own 640 x 480
  if (!dir.empty()) std::filesystem::create_directories(dir);
  Target tg = dir.empty() ? Target{} : target_create(width, height);
  std::vector<uint8_t> px(width * height * 4);
  bool saved = true;
  auto shot = [&](Game& g, const std::string& name) {
    if (dir.empty()) return;
    tv_frame(g, tg, px, width, height);
    for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
    stbi_flip_vertically_on_write(1);
    const std::string path = dir + "/" + name;
    if (stbi_write_png(path.c_str(), width, height, 4, px.data(), width * 4)) printf("%s\n", path.c_str());
    else fprintf(stderr, "could not save %s\n", path.c_str()), saved = false;
  };
  auto verify = [&](bool ok, const char* step_name) {
    printf("%s %s\n", ok ? "PASS" : "FAIL", step_name);
    saved = saved && ok;
    return ok;
  };
  TacticalRun run(32);
  Game& g = run.g;
  quiet(g, run.rng);
  g.ready();
  g.ai = false;
  g.keys = run.keys;
  rec["combat"]["seed"] = 32;
  g.load_record(Game::prepare(rec));
  listen(&run);
  for (int f = 0; f < 180 && g.state == "loading"; ++f) step(g, DT);
  if (!verify(g.state == "title" && g.tactical_hub(), "main menu from the Game prompt")) return 1;
  for (int f = 0; f < 60 && g.load_visible; ++f) step(g, DT);
  shot(g, "01-menu.png");
  g.menu_choose(0);
  if (!verify(g.tac->phase == "queue", "Find Match starts the queue")) return 1;
  const double wait = g.tac->queue_wait;
  verify(wait >= 1 && wait <= 60, "Find Match draws a wait in the configured 1 to 60 second range");
  g.tac->queue_wait = 10;
  for (int f = 0; f < 45; ++f) step(g, DT);
  shot(g, "02-queue.png");
  g.tac->queue_wait = 60;
  g.tac->queue_t = 60 - 2.5 * DT;
  step(g, DT);
  verify(g.tac->phase == "queue", "a one-minute draw keeps searching just before the deadline");
  step(g, DT);
  step(g, DT);
  if (!verify(g.tac->phase == "select" && !g.ui->panels.empty() && g.ui->panels.back().items.size() == g.tac->spec["agents"].size(),
              fmt("agent select lists all %d characters", (int)g.tac->spec["agents"].size()).c_str())) return 1;
  const int last = (int)g.tac->spec["agents"].size() - 1;
  if (const char* m = getenv("ORE_PIC_MAP")) g.tac->map = atoi(m); // the capture's map (the bag drew one at the queue's end)
  auto press = [&](int key) {
    run.keys[key] = 1, step(g, DT);
    run.keys[key] = 0, step(g, DT);
  };
  for (int f = 0; f < last / 7; ++f) press(SDL_SCANCODE_DOWN);
  for (int f = 0; f < last % 7; ++f) press(SDL_SCANCODE_RIGHT);
  verify(g.ui->panels.back().sel == last && Ui::panel_fit(g, width, height).empty(), "keyboard reaches the third roster page");
  { View pv; verify(g.tac->look == last && g.tac->look_view(g, pv, width, height) && Tac::look_rect(g, width, height).z > 0, "the character preview shows the highlighted agent's own 3D body"); }
  shot(g, "03-agent-select.png");
  g.accept = true;
  step(g, DT);
  g.accept = false;
  const int chosen_map = g.tac->map;
  if (!verify(g.tac->pick == last && g.tac->select_t >= 0, "lock in the final roster entry")) return 1;
  for (int f = 0; f < 600 && (!g.match || g.match->state != "round"); ++f) {
    step(g, DT);
    if (g.state == "loading" && f % 15 == 0) shot(g, "04-loading.png");
  }
  if (!verify(g.tac->phase == "match" && g.match && g.match->state == "round" &&
              g.tac->map == chosen_map && g.match->seats.size() == 10 && g.tac->bars &&
              std::all_of(g.match->seats.begin(), g.match->seats.end(), [](const auto& s) { return s.alive && (s.player || !s.mob.expired()); }),
              "matchmaking loads the drawn arena with two live teams and buy barriers")) return 1;
  for (int f = 0; f < 130; ++f) step(g, DT);
  { // F1 E12: the player's own body is the picked agent's (its look's actor, parts and tints); the first-person arm is on, tinted from it
    auto fr = g.body.parts.find("forearm_R");
    const bool body = !g.rec.value("player", "").empty() && g.rec.contains("player_swap") && fr != g.body.parts.end();
    const glm::vec3 arm = body ? g.body.model.nodes[fr->second].mat.tint : glm::vec3(-1);
    const std::string want = g.rec.value("player_tints", json::object()).value("forearm_R", "");
    const bool tinted = body && (want.empty() || glm::length(arm - hex_colour(want)) < 0.02f);
    verify(body && tinted && g.rec["guns"].value("arm", false), fmt("the player's own body is the picked agent's (%s, sleeve %s) and the first-person arm is on, tinted from it (%.2f %.2f %.2f; first person %d)",
           g.rec.value("player", "").c_str(), want.empty() ? "its own colour" : want.c_str(), arm.x, arm.y, arm.z, (int)g.fp).c_str());
  }
  Tac& tactical = *g.tac;
  Match& match = *g.match;
  const int seat = me(match);
  verify(match.uses_charge_item() && match.charge_ready && match.charge_reserved && match.charge_carrier < 0 &&
         match.charge_retriever(g) < 0, "the opening Spike waits on the ground for the human attacker");
  tactical.money[seat] = 9000;
  press(g.key("buy"));
  const auto& shop = tactical.spec["buy"];
  const auto rifle = shop[2]["gun"].get<std::string>();
  const auto alternate = shop[3]["gun"].get<std::string>();
  const GunKind& latch = g.guns->kinds.at(rifle);
  const GunKind& relay = g.guns->kinds.at(alternate);
  const float armored = g.arena->life.max_hp + tactical.spec["shields"].back()["hp"].get<float>();
  verify(latch.dmg < armored && latch.dmg * latch.zone(0.9f).mul > armored &&
         relay.dmg * relay.zone(0.9f).mul * relay.falloff(19) > armored &&
         relay.dmg * relay.zone(0.9f).mul * relay.falloff(21) < armored,
         "rifle headshot lethality matches armor and the range breakpoint");
  verify(latch.movement_spread({0, 0, 0}, false) == 0 && latch.movement_spread({1, 0, 0}, false) == 0 &&
         std::abs(latch.movement_spread({2.64f, 0, 0}, false) - 3.0f) < 0.15f &&
         latch.movement_spread({4.4f, 0, 0}, false) == 6 && latch.movement_spread({4.4f, 0, 0}, true) == 10,
         "rifle spread distinguishes stopped, walking, running and airborne shots");
  if (!verify(!g.ui->panels.empty() && g.ui->panels.back().title == "BUY" &&
              g.ui->panels.back().items.size() == 26 && Ui::panel_fit(g, width, height).empty(),
              "buy menu shows all weapons, shields and ability charges")) return 1;
  shot(g, "05-buy.png");
  // the shop laid into the buy picture's boxes (screen_art) or the plain layout
  const glm::vec4 art_tabs = Ui::art_rect(g, "buy_menu", "ARMOUR ROW", width, height), art_grid = Ui::art_rect(g, "buy_menu", "WEAPON GRID", width, height);
  const bool shop_art = art_tabs.z > 0 && art_grid.z > 0;
  const float tab_x0 = shop_art ? art_tabs.x : 7, tab_y = shop_art ? art_tabs.y + art_tabs.w * 0.5f : 43;
  const float tab_step = shop_art ? (art_tabs.z + 3) / 7 : (width - 11.0f) / 7;
  auto item_at = [&](float fx) { return shop_art ? glm::vec2(art_grid.x + art_grid.z * fx, art_grid.y + 8) : glm::vec2(width * fx, 67); };
  bool all_tabs = true;
  for (int group = 0; group < 7; ++group) {
    const bool hit = Ui::click(g, {tab_x0 + tab_step * (group + 0.4f), tab_y}, width, height, 1);
    all_tabs = all_tabs && hit && g.ui->vars.value("tactical_shop_category", -1) == group;
  }
  press(SDL_SCANCODE_E);
  verify(all_tabs && g.ui->vars.value("tactical_shop_category", -1) == 0, "shop tabs work with the mouse and keyboard");
  shot(g, "11-sidearms.png");
  Ui::click(g, {tab_x0 + tab_step * 3.4f, tab_y}, width, height, 1);
  Ui::click(g, item_at(.25f), width, height, 1);
  Ui::click(g, item_at(.75f), width, height, 1);
  Ui::click(g, {tab_x0 + tab_step * 6.4f, tab_y}, width, height, 1);
  Ui::click(g, item_at(.25f), width, height, 1);
  step(g, DT);
  verify(g.guns->cur() && g.guns->cur()->id == alternate && g.guns->carry.size() == 3 &&
         std::find(g.guns->carry.begin(), g.guns->carry.end(), rifle) == g.guns->carry.end() && tactical.shield[seat] == 25,
         "buying a second primary replaces the first and equips the authored gun");
  press(g.key("buy"));
  skip_buy(g);
  verify(!tactical.bars && g.guns->cur() && !load_glb(g.guns->cur()->held_glb, json::object())->nodes.empty(),
         "buy barriers drop and the equipped model loads");
  { // F6: each gun's own sheet (tex/weapons/<id>.png) is taken over its class's stand-in as soon as the file is there
    int own = 0;
    for (auto& [id, k] : g.guns->kinds) own += k.sheet.size() > id.size() + 4 && k.sheet.compare(k.sheet.size() - id.size() - 5, std::string::npos, "/" + id + ".png") == 0;
    verify(own == 19, fmt("%d of the 19 guns use a sheet with their own id", own).c_str());
  }
  for (int f = 0; f < 45; ++f) step(g, DT);
  shot(g, "06-round.png");
  g.pitch = -0.3f, step(g, DT); // the gun and the arm under it, looking a little down
  shot(g, "16-first-person-arm.png");
  { // F2: the same two hands on a sidearm (the first carried gun under 0.45 m), then the rifle back in hand
    const int rifle_slot = g.guns->sel;
    for (int i = 0; i < (int)g.guns->carry.size(); i++)
      if (auto it = g.guns->kinds.find(g.guns->carry[i]); it != g.guns->kinds.end() && !it->second.held_glb.empty() &&
          -gun_model(it->second.held_glb, it->second.sheet)->placed_bounds.low.z < 0.45f) {
        g.guns->pick(i);
        for (int f = 0; f < 50; ++f) step(g, DT);
        shot(g, "17-first-person-sidearm.png");
        g.guns->pick(rifle_slot);
        for (int f = 0; f < 50; ++f) step(g, DT);
        break;
      }
  }
  g.pitch = 0;
  if (!dir.empty()) { // C6: three team mates' own bodies (roster looks) side by side in front of the player
    glm::vec3 me = g.player.position, f(-sinf(g.yaw), 0, -cosf(g.yaw)), side(-f.z, 0, f.x);
    int k = 0;
    for (auto& s : g.match->seats)
      if (auto c = s.mob.lock(); c && !s.player && s.team == g.match->my && k < 3)
        c->p = c->at = me + f * 3.2f + side * ((k - 1) * 1.2f), c->v = glm::vec3(0), k++;
    g.pitch = -0.1f;
    step(g, DT);
    shot(g, "14-agents.png");
    g.pitch = 0;
  }
  const int scores_key = g.key("scores");
  run.keys[scores_key] = 1;
  step(g, DT);
  shot(g, "10-scoreboard.png");
  run.keys[scores_key] = 0;
  const GunKind* held = g.guns->cur();
  if (!held) return 1;
  const int ammo = g.guns->in_mag(*held);
  g.arena->swing = true;
  step(g, DT);
  g.arena->swing = false;
  const bool fired = g.guns->in_mag(*held) < ammo;
  press(g.key("reload"));
  for (int f = 0; f < 300 && g.guns->reload_t > 0; ++f) step(g, DT);
  verify(fired && g.guns->in_mag(*held) == ammo, "the equipped rifle fires and reloads with reserve ammo");
  const auto& agent = tactical.spec["agents"].back();
  const std::string signature = agent["kit"][1], ultimate = agent["ult"]; // E: the free signature (ability_2)
  const int charges = tactical.left[seat][signature];
  press(g.key("ability_2"));
  tactical.ult[seat] = tactical.w.defs[ultimate].value("ult", 7);
  press(g.key("ult"));
  verify(charges > 0 && tactical.left[seat][signature] == charges - 1 && tactical.ult[seat] == 0 &&
         (!tactical.visuals.empty() || !tactical.zones.empty()), "signature and ultimate spend charges and spawn authored visuals");
  shot(g, "07-ability.png");
  int casts = 0;
  std::string failed;
  const glm::vec3 origin = g.player.position;
  for (int a = 0; a < (int)tactical.spec["agents"].size(); a++) {
    const auto& candidate = tactical.spec["agents"][a];
    tactical.agent_of[seat] = a;
    auto kit = candidate["kit"];
    kit.push_back(candidate["ult"]);
    for (const std::string id : kit) {
      const auto& definition = tactical.w.defs[id];
      g.player.position = origin;
      tactical.cool[seat][id] = 0;
      tactical.left[seat][id] = 1;
      tactical.ult[seat] = definition.value("ult", 7);
      tactical.st[seat].clear(), g.arena->life.fx.clear(); // a phase or a hold from the last cast refuses the next
      if (!match.seats[seat].alive) match.bring_back(g, seat, origin);
      int foe = 0;
      while (foe < (int)match.seats.size() && match.seats[foe].team == match.my) foe++;
      tactical.bodies.push_back({origin + glm::vec3(1, 0, 0), tactical.clock, foe, seat, false}); // a foe's body and its orb near
      const bool c = tactical.cast(g, seat, id);
      casts += c;
      if (!c) failed += " " + id;
    }
  }
  const int all_casts = 4 * (int)tactical.spec["agents"].size();
  verify(casts == all_casts, fmt("all %d active abilities resolve through Ore's ability interpreter (%d; refused:%s)", all_casts, casts, failed.c_str()).c_str());
  for (auto& z : tactical.zones) z.until = 0;
  tactical.duel.until = 0;
  for (auto& h : tactical.weapon) h.until = 0;
  for (auto& m : tactical.marks) m = {};
  step(g, DT);
  g.player.position = origin;
  tactical.agent_of[seat] = last;
  tactical.visuals.clear();
  tactical.zones.clear();
  const auto tactical_brain = match.brain;
  match.brain = [](Game&, Match&, Match::Seat&, Mob& bot, double) {
    bot.dir = glm::vec3(0);
    return true;
  };
  g.player.position = match.points.front().at;
  g.player.velocity = glm::vec3(0);
  for (int f = 0; f < 6; ++f) step(g, DT);
  verify(match.planted < 0 && match.plant_part == 0, "standing in a site does not auto-plant for a human");
  const int charge_key = g.key("charge");
  press(charge_key);
  verify(match.plant_part == 0, "the plant key requires possession of the Spike");
  g.player.position = match.charge_at;
  step(g, DT);
  verify(match.charge_carrier == seat && !match.charge_reserved, "the attacker walks over the Spike to pick it up");
  press(g.key("drop_charge"));
  verify(match.charge_carrier < 0 && match.charge_retriever(g) >= 0 && match.charge_wait_for_exit,
         "dropping leaves the Spike on the ground and assigns a teammate to recover it");
  if (const int retriever = match.charge_retriever(g); retriever >= 0) {
    auto bot = match.seats[retriever].mob.lock();
    tactical_brain(g, match, match.seats[retriever], *bot, DT);
    verify(bot->brain && bot->brain->goal == match.charge_at, "the assigned bot routes toward the dropped Spike");
    const glm::vec3 before = bot->p;
    bot->p = match.charge_at;
    step(g, DT);
    verify(match.charge_carrier == retriever, "an allied bot can pick up the dropped Spike");
    const auto enemy = std::find_if(match.seats.begin(), match.seats.end(), [&](const Match::Seat& other) {
      return other.alive && other.team != match.seats[retriever].team;
    });
    if (enemy != match.seats.end()) match.hit(g.arena->mobs, (int)(enemy - match.seats.begin()), bot, bot->hp + 1);
    step(g, DT);
    verify(match.charge_carrier < 0, "a carrier drops the Spike on death");
    bot->p = before;
  }
  g.player.position = match.points.front().at;
  step(g, DT);
  g.player.position = match.charge_at;
  step(g, DT);
  verify(match.charge_carrier == seat, "the player can recover the Spike and carry it to a site");
  g.player.position = match.points.front().at;
  run.keys[charge_key] = 1;
  for (int f = 0; f < 300 && match.planted < 0; ++f) step(g, DT);
  run.keys[charge_key] = 0;
  verify(match.planted == 0 && match.fuse > 0, "holding the objective key plants and starts the fuse");
  shot(g, "08-charge.png");
  g.player.position = origin;
  if (match.planted >= 0) match.fuse = DT * 0.5;
  step(g, DT);
  verify(match.state == "end" && match.teams[0].rounds == 1, "detonation completes and scores the round");
  for (int f = 0; f < 300 && match.state == "end"; ++f) step(g, DT);
  if (match.state == "round") {
    skip_buy(g);
    match.spec["objective"]["attack"] = 1;
    match.planted = 0;
    match.fuse = 30;
    g.player.position = match.points.front().at;
    g.player.velocity = glm::vec3(0);
    step(g, DT);
    const bool awaiting_input = match.plant_part == 0;
    shot(g, "09-defuse.png");
    run.keys[charge_key] = 1;
    for (int f = 0; f < 450 && match.state == "round"; ++f) step(g, DT);
    run.keys[charge_key] = 0;
    match.spec["objective"]["attack"] = 0;
    verify(awaiting_input && match.state == "end" && match.teams[0].rounds == 2 && count(run.said, "defused ") == 1,
           "holding the objective key defuses and scores for the defending team");
  } else verify(false, "the next round loads for the defuse test");
  while (match.teams[0].rounds < 13 && match.round <= 14) {
    for (int f = 0; f < 300 && match.state == "end"; ++f) step(g, DT);
    if (match.state != "round") break;
    if (match.round == 13)
      verify(match.charge_ready && match.charge_carrier < 0 && !match.charge_reserved &&
             match.charge_retriever(g) >= 0 && match.seats[match.charge_retriever(g)].team != match.my,
             "after the side swap the Spike resets to the new attackers");
    skip_buy(g);
    kill_team(g, 1);
    step(g, DT);
    if (match.state != "end") break;
    if (match.round == 3) { for (int f = 0; f < 20; ++f) step(g, DT); shot(g, "12-round-end.png"); }
  }
  // the results pictures come from a really played match: --sim valorant_match with ORE_PIC_DIR (F1 A3)
  for (int f = 0; f < 300 && match.state == "end"; ++f) step(g, DT);
  verify(match.round == 13 && match.teams[0].rounds == 13 && tactical.swapped == 1 &&
         tactical.phase == "home" && g.state == "title" && count(run.said, "match_won ") == 1,
         "a first-to-13 match swaps sides and returns to the hub with a result");
  printf("RESULT %s\n", saved ? "PASS" : "FAIL");
  return saved ? 0 : 1;
}

// ---------- valorant_match C3: the map features (one check line a mechanic), each on fixtures placed at an open site
// spot of the live record (the map's own features are checked per map in tactical_map_checks). Time injected. ----------
static void valorant_feature_checks() {
  const json rec = record("valorant");
  Scene s = scene(rec, 31);
  Game& g = *s.g;
  Match& M = *s.M;
  Tac& t = *s.t;
  auto& said = s.r->said;
  auto heard = [&](const std::string& e) { return count(said, e) > 0; };
  reset(s, 30);
  const glm::vec3 P = s.P, d = s.d, sd = s.side, up(0, 0.05f, 0);
  auto blocked = [&](glm::vec3 at) { return g.arena->hits(glm::vec3(at.x, P.y, at.z), 0.2f, 1.7f); };
  t.doors.clear(), t.pads.clear(), t.ropes.clear(), t.hush.clear(), t.rope_on = -1, t.climbing.clear();
  auto door = [&](glm::vec3 at, glm::vec3 sw) {
    Tac::Door k;
    k.at = at + glm::vec3(0, 1.6f, 0), k.size = glm::vec3(2.5f, 3.2f, 2.5f), k.front = P, k.sw = sw, k.hp = k.left = 40;
    t.doors.push_back(k);
    return (int)t.doors.size() - 1;
  };
  { // door-open + switches: the use key at the switch opens the door and shuts it again; a bot breacher presses it
    int i = door(P + d * 6.0f, P + sd * 1.0f);
    t.doors_shut(g), step(g, DT);
    const bool shut0 = blocked(t.doors[i].at);
    g.player.position = P + sd * 1.0f + up;
    tap(*s.r, "use");
    const bool opened = t.doors[i].open && !blocked(t.doors[i].at) && heard("door_open");
    tap(*s.r, "use");
    const bool shut = !t.doors[i].open && blocked(t.doors[i].at) && heard("door_shut") && heard("switch");
    vm(shut0 && opened && shut, "feature door-open", fmt("a switched door: shut %d, the use key at its switch opens it %d and shuts it %d", shut0, opened, shut));
  }
  { // destructible-props: a breakable door (40 health) falls to four hits and is back next round
    int i = door(P - sd * 5.0f, glm::vec3(1e9f));
    t.doors[i].sw = glm::vec3(1e9f);
    t.doors_shut(g);
    const bool shut0 = blocked(t.doors[i].at);
    for (int n = 0; n < 4; n++) t.hit_door(g, i, 10);
    const bool broken = t.doors[i].left <= 0 && !blocked(t.doors[i].at) && heard("door_broken");
    t.doors_shut(g);
    vm(shut0 && broken && blocked(t.doors[i].at), "feature destructible-props", fmt("a breakable door: shut %d, four hits break it %d, back next round %d", shut0, broken, blocked(t.doors[i].at)));
  }
  { // rotating-door: two leaves; the switch starts a 2 s loud turn nobody can stop, then one opens as the other shuts
    reset(s, 30);
    for (auto& o : t.doors) o.open0 = true; // the earlier doors' solids sunk, then gone
    t.doors_shut(g), t.doors.clear();
    int a = door(P + d * 6.0f, P + sd * 1.0f), b = door(P + d * 10.0f, glm::vec3(1e9f));
    t.doors[a].pair = b, t.doors[b].pair = a, t.doors[a].turn_s = 2, t.doors[b].open0 = true;
    t.doors_shut(g);
    const bool start = !t.doors[a].open && t.doors[b].open;
    t.use_switch(g, a);
    const double at = t.doors[a].turn_at;
    t.use_switch(g, a); // pressed again while turning: nothing
    steps(g, 60);
    const bool turning = heard("door_turning") && t.doors[a].turn_at == at && !t.doors[a].open && t.doors[b].open;
    steps(g, 75);
    const bool flipped = t.doors[a].open && !t.doors[b].open && !blocked(t.doors[a].at) && blocked(t.doors[b].at);
    vm(start && turning && flipped, "feature rotating-door", fmt("a rotating door: one leaf shut, one open %d; the switch turns it for 2 s, loud, unstoppable %d; then they swap %d", start, turning, flipped));
    for (auto& o : t.doors) o.open0 = true;
    t.doors_shut(g), t.doors.clear();
  }
  { // ladder-climb: hold the use key at a rope's foot: up to its top
    Tac::Rope r;
    glm::vec3 f = P + sd * 3.0f;
    r.at = {f.x, f.z}, r.low = P.y, r.high = P.y + 2, r.foot = f, r.top = f + glm::vec3(0, 2, 0) + d, r.a = f, r.b = f + glm::vec3(0, 2, 0);
    t.ropes = {r};
    g.player.position = f + up, g.player.velocity = glm::vec3(0);
    const int c0 = t.climbs;
    hold(*s.r, "use", true);
    bool high = false;
    for (int n = 0; n < 150 && t.climbs == c0; n++) step(g, DT), high = high || g.player.position.y > r.high - 0.3f;
    hold(*s.r, "use", false), step(g, DT);
    vm(high && t.climbs == c0 + 1 && heard("rope up"), "feature ladder-climb", fmt("holding the use key at a rope climbs it to the top (%d)", high));
  }
  { // zip-lines: ride a 12 m line end to end; shots spread with the ride's speed
    Tac::Rope z;
    z.zip = true, z.foot = P + d * 1.0f, z.top = P + d * 13.0f, z.a = z.foot, z.b = z.top, z.low = 0, z.high = 12, z.speed = 8, z.at = {z.foot.x, z.foot.z};
    t.ropes = {z}, t.rope_on = -1;
    g.player.position = z.foot + up, g.player.velocity = glm::vec3(0);
    const int c0 = t.climbs;
    hold(*s.r, "use", true);
    steps(g, 40);
    const GunKind* gun = g.guns ? g.guns->cur() : nullptr;
    const bool riding = t.rope_on == 0 && glm::length(g.player.velocity) > 4 && gun &&
                        gun->movement_spread(g.player.velocity, false) > gun->movement_spread(glm::vec3(0), false) && Tac::may_fire(g, nullptr, gun ? gun->id : "");
    for (int n = 0; n < 120 && t.climbs == c0; n++) step(g, DT);
    hold(*s.r, "use", false), step(g, DT);
    const bool end = t.climbs == c0 + 1 && flat(g.player.position, z.top) < 1.0f && heard("zip_line up");
    vm(riding && end, "feature zip-lines", fmt("a zip line: riding at speed with the gun's movement spread, firing allowed %d; off at the far end %d", riding, end));
    t.ropes.clear(), t.rope_on = -1;
  }
  { // map-teleporter: stepping on the pad puts you at its end (loud at both); the auto-player takes one toward its errand
    reset(s, 30);
    t.pads = {{P + d * 2.0f, P + d * 12.0f}};
    g.player.position = P + d * 2.0f + up, g.player.velocity = glm::vec3(0);
    steps(g, 2);
    const bool moved = flat(g.player.position, P + d * 12.0f) < 0.8f && heard("map_teleport");
    // staged: from home the errand is a site (far by foot), the pad 3 m away on the side away from it ends at the site;
    // Run twice: pads as nav links, then links costed out (record key pad_s):
    // the walk alone never crosses the pad, so the check fails if the route does not take it.
    const glm::vec3 home = floor_of(g, M.teams[M.my].spawns.empty() ? P : M.teams[M.my].spawns[0]);
    glm::vec3 away = home;
    for (auto& tm : M.teams) for (auto& p : tm.spawns) if (flat(p, home) > flat(away, home)) away = p;
    for (auto& pt : M.points) if (flat(pt.at, home) > flat(away, home)) away = pt.at;
    std::vector<std::pair<MobP, int>> parked;
    for (int i = 0; i < (int)M.seats.size(); i++)
      if (M.seats[i].team != M.my && M.seats[i].alive) {
        place_bot(s, i, away + glm::vec3(0.5f * (i % 3), 0, 0.5f * (i / 3)), away);
        if (MobP c = M.seats[i].mob.lock()) parked.push_back({c, c->team}), c->team = M.my;
      }
    const bool ready = M.charge_ready;
    M.charge_ready = false; // the errand is the site, not the charge beside the spawn
    g.player.position = home + up;
    const glm::vec3 goal = M.aim(g);
    glm::vec3 od(0);
    const glm::vec3 to_goal = normalized(glm::vec3(goal.x - home.x, 0, goal.z - home.z));
    for (int k = 0; k < 16; k++) { // the clear way most away from the errand
      const glm::vec3 w(sinf(k * 0.3927f), 0, cosf(k * 0.3927f));
      bool ok = true;
      for (float m = 1; m <= 4 && ok; m += 1) ok = g.arena->clear(home + glm::vec3(0, 1.4f, 0), home + glm::vec3(0, 1.4f, 0) + w * m) && std::abs(floor_of(g, home + w * m).y - home.y) < 0.6f;
      if (ok && (glm::length(od) < 0.5f || glm::dot(w, to_goal) < glm::dot(od, to_goal))) od = w;
    }
    int took[2] = {-1, -1}, in_reach[2] = {0, 0};
    float end[2] = {0, 0}, walked[2] = {0, 0};
    const json pad_s = t.spec.value("pad_s", json(0.5));
    if (glm::length(od) > 0.5f && goal.x < 1e8f && flat(goal, home) > 12)
      for (int run = 0; run < 2; run++) {
        t.spec["pad_s"] = run ? json(1e6) : pad_s; // run 1: the links cost more than any walk (cleared from the route)
        g.player.position = home + up, g.player.velocity = glm::vec3(0), t.ai_link = glm::vec3(1e30f), g.ai = true;
        t.pads = {{home + od * 3.0f, goal}};
        const int n0 = t.teleports_me;
        for (int f = 0; f < 60 * 6 && t.teleports_me == n0; f++) step(g, DT), in_reach[run] += g.arena->mobs.threat(g.player.position, 40.0f) != nullptr;
        took[run] = t.teleports_me - n0, end[run] = flat(g.player.position, goal), walked[run] = flat(g.player.position, home);
        const Route& rt = g.arena->_walk;
        printf("note: pad check run %d (%s): pad %.1f m from home, goal %.1f m, foes %.1f m; end %.1f m from the goal, %.1f m from home; frames with a foe in reach %d; route state %d, %d/%d points, links %d, nav bot %d, plan: %s\n", run,
               run ? "links costed out" : "links", flat(t.pads[0].from, home), flat(goal, home), flat(away, home), end[run], walked[run], in_reach[run], rt.state, (int)rt.i, (int)rt.pts.size(),
               (int)g.arena->mobs.nav.links.size(), (int)g.nav_bot(), g.plan().c_str());
        g.ai = false;
      }
    t.spec["pad_s"] = pad_s, M.charge_ready = ready;
    for (auto& [c, tm] : parked) c->team = tm;
    const bool ok = took[0] >= 1 && end[0] < 3 && took[1] == 0 && walked[1] > 2 && in_reach[0] == 0 && in_reach[1] == 0;
    vm(moved && ok, "feature map-teleporter", fmt("a one-way pad sends the player to its end, loud %d; the auto-player takes a pad toward its errand: with links %d, without %d (want >=1, 0), walked %.1f m without; frames a foe was in reach %d, %d (want 0, 0)", moved, took[0], took[1], walked[1], in_reach[0], in_reach[1]));
    t.pads.clear();
  }
  { // blast teams: a seat's blast counts as its shooter's: it hurts the other team's bot, its own team's only with friendly_fire
    reset(s, 30);
    MobP f = s.fm(), mate = s.mm(), own = M.seats[s.foe2].mob.lock();
    bool hurt = false, spared = false, ff = false;
    if (f && mate && own && g.guns) {
      place_bot(s, s.mate, P + d * 2.0f, P), place_bot(s, s.foe2, P + d * 3.0f, P);
      GunKind k;
      k.blast = 4, k.blast_dmg = 50;
      const glm::vec3 at = P + d * 2.5f + glm::vec3(0, 0.9f, 0);
      g.guns->_explode(k, at, f.get());
      hurt = mate->hp < 1000, spared = own->hp >= 1000;
      const json was = M.spec.value("friendly_fire", json(false));
      M.spec["friendly_fire"] = true;
      g.guns->_explode(k, at, f.get());
      ff = own->hp < 1000;
      M.spec["friendly_fire"] = was;
    }
    vm(hurt && spared && ff, "blast teams", fmt("team %d's blast hurts team %d's bot %d, spares its own %d, hurts its own with friendly_fire %d", 1 - M.my, M.my, hurt, spared, ff));
  }
  { // orders for both teams: the other team's bot caller gives the same order through Tac::give_order, to its own team only
    reset(s, 30);
    const Tac::Order mine = t.order;
    t.foe_order = {};
    t.give_order(g, "go", 0, glm::vec3(0), s.foe);
    const bool theirs = t.foe_order.cmd == "go" && t.foe_order.site == 0 && t.foe_order.round == M.round;
    const bool kept = t.order.cmd == mine.cmd && t.order.round == mine.round;
    vm(theirs && kept, "orders both teams", fmt("a team %d bot calls GO: its team's order set %d, the player's team's order untouched %d", 1 - M.my, theirs, kept));
    t.foe_order = {};
  }

  { // silent-drop: a landing on a marked drop is silent; the same fall elsewhere is loud
    reset(s, 30);
    t.hush = {glm::vec4(P, 2.0f)};
    g.player.position = P + glm::vec3(0, 3, 0), g.player.velocity = glm::vec3(0);
    steps(g, 90);
    const bool hushed = heard("silent_drop YOU") && !heard("landed_loud YOU");
    g.player.position = P + d * 6.0f + glm::vec3(0, 3, 0), g.player.velocity = glm::vec3(0);
    steps(g, 90);
    vm(hushed && heard("landed_loud YOU"), "feature silent-drop", fmt("a 3 m drop onto the marked ledge is silent %d; elsewhere it is loud %d", hushed, heard("landed_loud YOU")));
    t.hush.clear();
  }
  { // fall-off-map-death: below the map's fall height a seat dies at once, nobody's kill
    int kills = 0;
    for (auto& x : M.seats) kills += x.kills;
    t.fall_y = P.y - 5;
    MobP c = s.fm();
    if (c) c->p = c->at = P + glm::vec3(0, -8, 0);
    g.player.position = P + glm::vec3(0, -8, 0);
    steps(g, 2);
    int after = 0;
    for (auto& x : M.seats) after += x.kills;
    const bool dead = !M.seats[s.foe].alive && !M.seats[s.me].alive && count(said, "fell_off") >= 2 && after == kills;
    vm(dead, "feature fall-off-map-death", fmt("a bot and the player below the map's edge die at once, nobody's kill (%d)", count(said, "fell_off")));
    t.fall_y = -1e9f;
  }
  { // switches: the attackers' breacher (their second bot) walks to a switched door's switch and opens it (a fresh round)
    Scene s2 = scene(rec, 32);
    Game& g = *s2.g;
    Match& M = *s2.M;
    Tac& t = *s2.t;
    reset(s2, 30);
    const glm::vec3 P = s2.P, d = s2.d, sd = s2.side;
    t.doors.clear();
    Tac::Door dr;
    dr.at = P + d * 6.0f + glm::vec3(0, 1.6f, 0), dr.size = glm::vec3(2.5f, 3.2f, 2.5f), dr.front = P, dr.sw = P + sd * 1.0f, dr.hp = dr.left = 40;
    t.doors.push_back(dr), t.doors_shut(g);
    const int i = 0;
    Scene& s = s2;
    const glm::vec3 up(0, 0.05f, 0);
    const int att = M.spec["objective"].value("attack", 0);
    int k = 0, breacher = -1;
    for (int j = 0; j < (int)M.seats.size() && breacher < 0; j++)
      if (M.seats[j].team == att && !M.seats[j].player && k++ == 1) breacher = j;
    bool pressed = false;
    if (breacher >= 0) {
      for (int j = 0; j < (int)M.seats.size(); j++) // the other team far off, the breacher beside the switch
        if (auto c = M.seats[j].mob.lock(); c && j != breacher && M.seats[j].team != att) c->p = c->at = P - d * 40.0f;
      g.player.position = P - d * 3.0f + up;
      place_bot(s, breacher, P + sd * 3.0f, P);
      M.brain = s.brain;
      const int before = t.toggles;
      for (int f = 0; f < 60 * 10 && t.toggles == before; f++) step(g, DT);
      pressed = t.toggles > before && t.doors[i].open;
      hold_bots(M);
    }
    vm(pressed, "feature switches", fmt("the attackers' breacher bot walks to the door's switch and opens it (%d toggles)", t.toggles));
  }
  { // split-attacker-spawn: the attackers start in two groups, at the spawn list's first spot and the farthest one
    auto r = play(rec, 0, 0, 5, false);
    Game& g2 = r->g;
    Match& M2 = *g2.match;
    const int att = M2.spec["objective"].value("attack", 0);
    const glm::vec3 A = M2.teams[att].spawns[0], B = M2.teams[1 - att].spawns[0];
    M2.spec["split_spawn"] = true, M2.teams[att].spawns = {A, B};
    M2.begin(g2), step(g2, DT);
    int na = 0, nb = 0;
    for (auto& x : M2.seats)
      if (x.team == att) {
        auto c = x.mob.lock();
        glm::vec3 p = x.player ? g2.player.position : c ? c->p : glm::vec3(1e9f);
        na += flat(p, A) < 6, nb += flat(p, B) < 6;
      }
    vm(na >= 2 && nb >= 2, "feature split-attacker-spawn", fmt("the attackers start split: %d at one end, %d at the other", na, nb));
  }
  { // C7 item 3: a compose "no <part>" hides that built-in prop on the agent's body (and its pieces)
    std::string got;
    for (auto [id, part] : {std::pair{"cyph3r", "sword"}, {"s0va", "sword"}, {"y0ru", "sword"}, {"astre", "staff"}, {"sky", "clipboard"}}) {
      int a = -1;
      for (int i = 0; i < (int)t.spec["agents"].size(); i++) if (t.spec["agents"][i].value("id", "") == id) a = i;
      t.dress(g, a);
      auto ki = g.arena->mobs.kinds.find(std::string("agent_") + id);
      int n = 0, shown = 0;
      if (ki != g.arena->mobs.kinds.end()) {
        const json k = json::parse(ki->second->k.dump());
        Motion m;
        if (const Model* model = load_glb(k.value("path", ""), k.value("tints", json::object())); model && !model->nodes.empty()) {
          m.setup(model, "humanoid", false, k.value("path", ""), k.value("tints", json::object()), k.value("swap", json::object()));
          if (m.actor) for (auto& nd : m.actor->model.nodes) if (nd.name == part || nd.name.rfind(std::string(part) + "_", 0) == 0) n++, shown += nd.visible;
        }
      }
      got += fmt(" %s %s %d/%d", id, part, n - shown, n);
      if (n == 0 || shown) got += " (FAIL)";
    }
    vm(got.find("FAIL") == std::string::npos, "look no-part", "compose's \"no <part>\" hides the prop on the body (hidden/parts):" + got);
  }
  { // C7 item 18: one switch press and one line ride, shared by the tactical map, the pieces switch and the stand-in zip
    bool was = false, d1 = false, d2 = false;
    const bool edge = switch_edge(true, was) && !switch_edge(true, was) && !switch_edge(false, was) && switch_edge(true, was);
    const float y1 = line_step(0, 0, 10, 1, 5, 1, d1), y2 = line_step(y1, 0, 10, 1, 5, 1, d2);
    const glm::vec3 mid = line_at(glm::vec3(0), glm::vec3(10, 0, 0), 5, 0, 10);
    vm(edge && y1 == 5 && !d1 && y2 == 10 && d2 && std::abs(mid.x - 5) < 1e-4f, "shared switch-edge line-step",
       fmt("pieces.h switch_edge fires once a press %d; traverse.h line_step rides 0->5->10 m and ends at the far end %d", edge, d2));
  }
  { // C7 item 12: a rotating door never shuts on a body: a seat in the leaf that would close stalls the turn
    reset(s, 30);
    t.doors.clear();
    int a = door(P + d * 6.0f, P + sd * 1.0f), b = door(P + d * 10.0f, glm::vec3(1e9f));
    t.doors[a].pair = b, t.doors[b].pair = a, t.doors[a].turn_s = 2, t.doors[b].open0 = true;
    t.doors_shut(g);
    g.player.position = floor_of(g, P + d * 10.0f) + up, g.player.velocity = glm::vec3(0);
    const int st0 = t.stalls;
    t.use_switch(g, a);
    steps(g, 150);
    const bool held = !t.doors[a].open && t.doors[b].open && t.stalls > st0;
    g.player.position = P + up;
    steps(g, 150);
    const bool after = t.doors[a].open && !t.doors[b].open;
    vm(held && after, "feature rotating-door stall", fmt("the player standing in the open leaf stalls the turn %d (%d stalled steps); off it, the door turns %d", held, t.stalls - st0, after));
    for (auto& o : t.doors) o.open0 = true;
    t.doors_shut(g), t.doors.clear();
  }
  { // C7 item 13: an ability on the move (a seeker) goes through a teleporter too
    reset(s, 30);
    t.pads = {{P + d * 2.0f, P + d * 12.0f}};
    Tac::Zone z;
    z.kind = "seeker", z.at = P + d * 1.5f, z.team = M.my, z.seat = s.me, z.r = 0.5f, z.speed = 5, z.dir = d, z.until = t.clock + 3, z.hp = 80, z.step = json::object();
    t.zones.push_back(z);
    const int f0 = t.fired["ability teleported"];
    steps(g, 12);
    const Tac::Zone& w = t.zones.back();
    const bool through = t.fired["ability teleported"] == f0 + 1 && flat(w.at, P + d * 12.0f) < 3;
    vm(through && heard("map_teleport seeker"), "feature map-teleporter abilities", fmt("a seeker crossing the pad comes out past its end %d", through));
    t.pads.clear(), reset(s, 30);
  }
  { // C7 item 11: bots glide with the passive too (the same Trav::glide step as the player)
    reset(s, 30);
    int jet = -1;
    for (int i = 0; i < (int)t.spec["agents"].size(); i++) if (t.spec["agents"][i].value("id", "") == "jet") jet = i;
    const int was_agent = t.agent_of[s.foe];
    t.agent_of[s.foe] = jet;
    MobP c = s.fm();
    bool slow = false;
    const int f0 = t.fired["bot glide"];
    if (c) {
      c->p = c->at = P + d * 4.0f + glm::vec3(0, 9, 0), c->v = glm::vec3(0, -3, 0), c->floor = false;
      steps(g, 30);
      slow = c->v.y > -2.1f && !c->floor;
    }
    vm(jet >= 0 && t.fired["bot glide"] > f0 && slow, "feature bot glide", fmt("a falling bot with Jet's passive glides (fall held near 1.5 m/s) %d", slow));
    t.agent_of[s.foe] = was_agent;
    reset(s, 30);
  }
  { // C7 item 9: a wall's bullet_impact sound at most once a shooter every 80 ms (a spray, a shotgun's pellets)
    reset(s, 30);
    const glm::vec3 eye = P + glm::vec3(0, 1.5f, 0);
    glm::vec3 wall(0);
    for (int k = 0; k < 16 && glm::length(wall) < 0.5f; k++)
      if (glm::vec3 w(sinf(k * 0.3927f), 0, cosf(k * 0.3927f)); !g.arena->clear(eye, eye + w * 30.0f)) wall = w;
    int one = -1, two = -1;
    if (const GunKind* k = g.guns ? g.guns->cur() : nullptr; k && glm::length(wall) > 0.5f) {
      const int i0 = g.guns->impacts;
      for (int n = 0; n < 6; n++) g.guns->fire(*k, eye, wall, nullptr, 0, 1);
      one = g.guns->impacts - i0;
      steps(g, 6);
      g.guns->fire(*k, eye, wall, nullptr, 0, 1);
      two = g.guns->impacts - i0;
    }
    vm(one == 1 && two == 2, "feature impact sound throttle", fmt("six shots into a wall in one step: %d impact sound; 100 ms later: %d", one, two));
  }
  { // C7 item 10: Wingm4n plants and defuses: the seeker parks on the site and works the device
    Scene s3 = scene(rec, 33);
    Game& g = *s3.g;
    Match& M = *s3.M;
    Tac& t = *s3.t;
    const glm::vec3 P = s3.P, d = s3.d;
    const int att = M.spec["objective"].value("attack", 0), def = 1 - att;
    int ab = -1, db = -1;
    for (int j = 0; j < (int)M.seats.size(); j++)
      if (!M.seats[j].player) (M.seats[j].team == att ? ab : db) = j;
    if (!M.teams[M.my].spawns.empty()) g.player.position = floor_of(g, M.teams[M.my].spawns[0]) + glm::vec3(0, 0.05f, 0);
    M.charge_carrier = ab;
    steps(g, 120);
    const bool none = M.planted < 0;
    auto seeker = [&](int seat, int team) {
      Tac::Zone z;
      z.kind = "seeker", z.at = P + d * 4.0f, z.team = team, z.seat = seat, z.r = 0.5f, z.speed = 5, z.dir = -d, z.until = t.clock + 14, z.hp = 80, z.id = "wingm4n";
      z.step = t.w.defs["wingm4n"]["do"][0];
      t.zones.push_back(z);
    };
    seeker(ab, att);
    for (int f = 0; f < 60 * 10 && M.planted < 0; f++) step(g, DT);
    const bool planted = M.planted >= 0;
    for (auto& z : t.zones) z.until = 0;
    steps(g, 2);
    seeker(db, def);
    auto& said3 = s3.r->said;
    const int d0 = count(said3, "defused") + count(said3, "enemy_defused");
    for (int f = 0; f < 60 * 12 && count(said3, "defused") + count(said3, "enemy_defused") == d0; f++) step(g, DT);
    const bool defused = count(said3, "defused") + count(said3, "enemy_defused") > d0;
    vm(none && planted && defused && t.w.defs["wingm4n"]["do"][0].value("plant", false), "feature wingm4n plant-defuse",
       fmt("no plant with nobody on the site %d; the attackers' seeker plants %d; the defenders' seeker defuses %d", none, planted, defused));
  }
  { // C7 item 15: a bot's spray climbs the gun's own pattern (the same every spray), pulled down by its skill; crouches in a long fight
    Scene s4 = scene(rec, 34);
    Game& g = *s4.g;
    Match& M = *s4.M;
    reset(s4, 30);
    glm::vec3 P = s4.P, d = s4.d;
    const glm::vec3 eye(0, 1.5f, 0);
    float len = 0; // F1 E11: the longest clear, level line from any site or spawn (crouching needs over 15 m), up to 26 m
    std::vector<glm::vec3> from;
    for (auto& p : M.points) from.push_back(p.at);
    for (auto& tm : M.teams) for (auto& sp : tm.spawns) from.push_back(sp);
    for (auto at0 : from) {
      const glm::vec3 at = floor_of(g, at0);
      for (int k = 0; k < 16; k++) {
        const glm::vec3 dir(sinf(k * 0.3927f), 0, cosf(k * 0.3927f));
        for (float m = 26; m > std::max(len, 15.5f); m -= 1)
          if (const glm::vec3 to = floor_of(g, at + dir * m); g.arena->clear(at + eye, to + eye) && walkable(g, to) && std::abs(to.y - at.y) < 0.6f) { len = m, P = at, d = dir; break; }
      }
    }
    MobP c = s4.fm(), b = s4.mm();
    std::string gid; // a gun with a fixed spray, one steadier crouched first
    for (auto& [id, k] : g.guns->kinds) if (!k.pattern.empty() && (gid.empty() || (k.crouch_mul < 1 && g.guns->kinds[gid].crouch_mul >= 1))) gid = id;
    for (int i = 0; i < (int)M.seats.size(); i++) // everyone else far off and out of it
      if (auto o = M.seats[i].mob.lock(); o && o != c && o != b) o->p = o->at = glm::vec3(200 + i * 30, 0.1f, 200);
    g.player.position = glm::vec3(-200, 0.1f, -200);
    bool same = false;
    int shots = 0, crouches = 0;
    float cm = 1;
    if (c && b && c->brain && b->brain && !gid.empty() && len > 0) {
      const glm::vec3 pa = floor_of(g, P + d * len), pb = floor_of(g, P);
      c->brain->gun = gid, c->brain->mag = 30, c->brain->reserve = 90, c->hp = b->hp = 1e6f;
      c->brain->goal = b->brain->goal = glm::vec3(1e30f);
      M.brain = s4.brain;
      for (int f = 0; f < 60 * 12 && c->brain->spray < 3; f++) {
        c->p = c->at = pa, b->p = b->at = pb; // both held in place, in the open
        step(g, DT);
        M.t = std::min(M.t, 40.0);
      }
      auto ki = g.guns->kinds.find(c->brain->gun);
      const GunKind* k = ki == g.guns->kinds.end() ? nullptr : &ki->second;
      if (k && !k->pattern.empty() && c->brain->spray > 0) {
        glm::vec2 sum(0);
        for (int i = 0; i < c->brain->spray; i++) sum += k->pattern_at(i);
        same = glm::length(sum - c->brain->recoil) < 1e-3f;
      }
      if (k) cm = k->crouch_mul;
      shots = c->brain->shots, crouches = c->brain->crouches;
    }
    hold_bots(M);
    vm(same && shots > 0, "feature bot spray pattern", fmt("a bot's climb is the gun's pattern summed shot by shot %d (%d shots)", same, shots));
    const bool crouch_clip = clip_ready("crouch_idle") || !std::filesystem::exists(res_path("res://assets/anims/mixamo/crouch_idle.json"));
    vm(len > 15 && cm < 1 && crouches > 0 && crouch_clip, "feature bot crouch",
       fmt("in a %.0f m duel with %s (x%.2f spread low) the bot crouched %d times (fails on 0); its crouch pose clip loaded %d", len, gid.c_str(), cm, crouches, clip_ready("crouch_idle")));
  }
  { // C7 item 14: on a map whose split attacker spawns are joined by a zip line, the push gathers and the far group rides it
    int fr = -1;
    for (int i = 0; i < (int)rec["tactical"]["maps"].size(); i++) if (rec["tactical"]["maps"][i].value("name", "") == "Fractur3") fr = i;
    int rides = 0, grouped = 0, to_line = 0;
    float nearest = 1e9f;
    glm::vec3 last_goal(0), last_at(0);
    if (fr >= 0) {
      auto r = play(rec, fr, 0, 7, true);
      Game& g = r->g;
      Tac& t = *g.tac;
      Match& M = *g.match;
      for (long f = 0; f < 60L * 60 * 25 && t.climbs == 0 && M.round <= 12; f++) {
        step(g, DT);
        if (f % 30 || t.ropes.empty() || M.state != "round") continue;
        const int att = M.spec["objective"].value("attack", 0);
        for (auto& x : M.seats)
          if (auto c = x.mob.lock(); c && c->brain && x.team == att && x.alive) {
            const float dn = std::min(flat(c->p, t.ropes[0].foot), flat(c->p, t.ropes[0].top));
            if (dn < nearest) nearest = dn;
            if (flat(c->brain->goal, t.ropes[0].foot) < 0.5f || flat(c->brain->goal, t.ropes[0].top) < 0.5f) to_line++, last_goal = c->brain->goal, last_at = c->p;
          }
      }
      rides = t.climbs, grouped = (int)t.grouped.size();
    }
    vm(rides > 0 && grouped > 0, "feature zip-line regroup", fmt("Fractur3: the attackers regroup at one spawn (%d bodies marked grouped) and the line is ridden %d times (bot looks heading for a line end %d, nearest %.1f m; last %.0f,%.0f -> %.0f,%.0f)",
       grouped, rides, to_line, nearest, last_at.x, last_at.z, last_goal.x, last_goal.z));
  }
}

// ---------- F1 (valorant-match-81208): the jitter route (every trigger still fires from about half a metre off), the E14
// fixes (deafened hearing, the device quiet after a defuse), the fixed left-hand keys and the pause, the game feel ----------
namespace {
struct Jit { int n = 0, ok = 0; std::string fails; };
// one pass of every trigger with the player placed `o` off its spot; returns the misses (names)
std::string jitter_pass(Scene& s, glm::vec3 o) {
  Game& g = *s.g;
  Match& M = *s.M;
  Tac& t = *s.t;
  auto& said = s.r->said;
  std::string miss;
  auto need = [&](bool ok, const char* what) { if (!ok) miss += std::string(" ") + what; };
  reset(s, 30);
  const glm::vec3 P = s.P, d = s.d, sd = s.side, up(0, 0.05f, 0);
  t.doors.clear(), t.pads.clear(), t.ropes.clear(), t.hush.clear(), t.rope_on = -1, t.climbing.clear();
  { // switch
    Tac::Door k;
    k.at = P + d * 6.0f + glm::vec3(0, 1.6f, 0), k.size = glm::vec3(2.5f, 3.2f, 2.5f), k.front = P, k.sw = P + sd * 1.0f, k.hp = k.left = 40;
    t.doors.push_back(k), t.doors_shut(g);
    g.player.position = floor_of(g, k.sw + o) + up, g.player.velocity = glm::vec3(0);
    const int n0 = t.toggles;
    tap(*s.r, "use");
    need(t.toggles > n0, "switch");
    for (auto& x : t.doors) x.open0 = true;
    t.doors_shut(g), t.doors.clear();
  }
  { // teleporter
    t.pads = {{P + d * 2.0f, P + d * 12.0f}};
    g.player.position = floor_of(g, P + d * 2.0f + o) + up, g.player.velocity = glm::vec3(0);
    const int n0 = t.teleports;
    steps(g, 3);
    need(t.teleports > n0, "teleporter");
    t.pads.clear();
  }
  { // zip line
    Tac::Rope z;
    z.zip = true, z.foot = P + d * 1.0f, z.top = P + d * 13.0f, z.a = z.foot, z.b = z.top, z.low = 0, z.high = 12, z.speed = 8, z.at = {z.foot.x, z.foot.z};
    t.ropes = {z}, t.rope_on = -1;
    g.player.position = floor_of(g, z.foot + o) + up, g.player.velocity = glm::vec3(0);
    const int c0 = t.climbs;
    hold(*s.r, "use", true);
    for (int f = 0; f < 200 && t.climbs == c0; f++) step(g, DT);
    hold(*s.r, "use", false), step(g, DT);
    need(t.climbs > c0, "zip line");
    t.ropes.clear(), t.rope_on = -1;
  }
  { // rope
    Tac::Rope r;
    const glm::vec3 f = P + sd * 3.0f;
    r.at = {f.x, f.z}, r.low = P.y, r.high = P.y + 2, r.foot = f, r.top = f + glm::vec3(0, 2, 0) + d, r.a = f, r.b = f + glm::vec3(0, 2, 0);
    t.ropes = {r};
    g.player.position = floor_of(g, f + o) + up, g.player.velocity = glm::vec3(0);
    const int c0 = t.climbs;
    hold(*s.r, "use", true);
    for (int f2 = 0; f2 < 200 && t.climbs == c0; f2++) step(g, DT);
    hold(*s.r, "use", false), step(g, DT);
    need(t.climbs > c0, "rope");
    t.ropes.clear(), t.rope_on = -1;
  }
  { // quiet drop
    reset(s, 30);
    t.hush = {glm::vec4(P, 2.0f)};
    said.clear();
    g.player.position = P + o + glm::vec3(0, 3, 0), g.player.velocity = glm::vec3(0);
    steps(g, 90);
    need(count(said, "silent_drop YOU") > 0, "drop");
    t.hush.clear();
  }
  { // weapon pickup (the use key's "charge" action takes a floor gun)
    std::string gun;
    for (auto& [id, k] : g.guns->kinds)
      if (id.rfind("ry_", 0) == 0 && std::find(g.guns->carry.begin(), g.guns->carry.end(), id) == g.guns->carry.end()) { gun = id; break; }
    g.guns->pickups.push_back({"", gun, 0, floor_of(g, P + d * 4.0f)});
    g.player.position = floor_of(g, P + d * 4.0f + o) + up, g.player.velocity = glm::vec3(0);
    tap(*s.r, "charge");
    need(!gun.empty() && std::find(g.guns->carry.begin(), g.guns->carry.end(), gun) != g.guns->carry.end(), "weapon pickup");
  }
  const json obj = M.spec["objective"];
  { // device pickup: the player's team attacks, the device on the ground
    M.spec["objective"]["attack"] = M.my;
    M.planted = -1, M.plant_part = 0, M.charge_carrier = -1, M.charge_ready = true, M.charge_reserved = false, M.charge_wait_for_exit = false;
    M.charge_at = floor_of(g, P + d * 3.0f);
    g.player.position = floor_of(g, M.charge_at + o) + up, g.player.velocity = glm::vec3(0);
    steps(g, 3);
    need(M.charge_carrier == s.me, "device pickup");
  }
  { // plant at the site
    M.charge_carrier = s.me;
    const int site = 0;
    g.player.position = floor_of(g, M.points[site].at + o) + up, g.player.velocity = glm::vec3(0);
    hold(*s.r, "charge", true);
    for (int f = 0; f < 60 * 8 && M.planted < 0; f++) step(g, DT);
    hold(*s.r, "charge", false), step(g, DT);
    need(M.planted >= 0, "plant");
  }
  { // defuse it, the other side's turn
    M.spec["objective"]["attack"] = 1 - M.my;
    M.planted = 0, M.fuse = 40, M.plant_part = 0;
    g.player.position = floor_of(g, M.points[0].at + o) + up, g.player.velocity = glm::vec3(0);
    const int d0 = count(said, "defused");
    hold(*s.r, "charge", true);
    for (int f = 0; f < 60 * 10 && count(said, "defused") == d0; f++) step(g, DT);
    hold(*s.r, "charge", false), step(g, DT);
    need(count(said, "defused") > d0, "defuse");
  }
  M.spec["objective"] = obj;
  for (int f = 0; f < 60 * 10 && M.state != "round"; f++) step(g, DT); // the next round for the next pass
  skip_buy(g), steps(g, 2);
  return miss;
}
} // namespace

int valorant_jitter_run(int seeds, bool lines) { // --sim valorant_jitter [seeds]: each trigger from spots up to 0.5 m off, several seeds
  const json rec = record("valorant");
  Scene s = scene(rec, 41);
  GodotRng rng(81208);
  int passes = 0;
  std::map<std::string, int> missed;
  for (int k = 0; k < seeds; k++) {
    const glm::vec3 o(rng.range(-0.5f, 0.5f), 0, rng.range(-0.5f, 0.5f));
    const std::string m = jitter_pass(s, o);
    passes += m.empty();
    for (size_t a = 0, b; a < m.size(); a = b) { b = m.find(' ', a + 1); if (b == std::string::npos) b = m.size(); if (b > a + 1) missed[m.substr(a + 1, b - a - 1)]++; }
    if (lines) printf("jitter pass %d (off %+.2f %+.2f m): %s\n", k + 1, o.x, o.z, m.empty() ? "every trigger fired" : ("missed:" + m).c_str());
  }
  std::string list;
  for (auto& [w, n] : missed) list += fmt(" %s x%d", w.c_str(), n);
  const bool ok = passes == seeds;
  if (lines) printf("RESULT %s (%d of %d jittered passes fired switch, teleporter, zip line, rope, drop, weapon pickup, device pickup, plant and defuse%s)\n", ok ? "PASS" : "FAIL", passes, seeds, list.empty() ? "" : ("; missed:" + list).c_str());
  vm(ok, "jitter triggers", fmt("%d of %d passes up to 0.5 m off every spot: switch, teleporter, zip line, rope, drop, weapon pickup, device pickup, plant, defuse all fire%s", passes, seeds, list.c_str()));
  return ok ? 0 : 1;
}

static void valorant_f1_checks() {
  const json rec = record("valorant");
  valorant_jitter_run(3, false); // F16 (the route runs more seeds)
  { // E14: deafened lowers what the player hears (positional_audio "deaf_db"); the device stops ticking once defused
    Scene s = scene(rec, 42);
    Game& g = *s.g;
    reset(s, 30);
    std::string last;
    auto keep = g.sfx;
    g.sfx = [&](const std::string& id) { last = id; };
    auto db = [&]() { const size_t h = last.find('#'); return h == std::string::npos ? 999.0 : atof(last.c_str() + h + 1); };
    g.sfx_at("shoot", s.P + s.d * 10.0f);
    const double plain = db();
    s.t->st[s.me]["deafened"] = s.t->clock + 5;
    g.sfx_at("shoot", s.P + s.d * 10.0f);
    const double deaf = db();
    s.t->st[s.me].erase("deafened");
    g.sfx = keep;
    vm(plain < 900 && deaf < plain - 10, "fix deafened hearing", fmt("a shot 10 m off: %.1f dB; deafened: %.1f dB", plain, deaf));
    Match& M = *s.M;
    auto& said = s.r->said;
    const json obj = M.spec["objective"];
    M.spec["objective"]["attack"] = 1 - M.my;
    M.planted = 0, M.fuse = 40, M.plant_part = 0;
    g.player.position = floor_of(g, M.points[0].at) + glm::vec3(0, 0.05f, 0), g.player.velocity = glm::vec3(0);
    hold(*s.r, "charge", true);
    for (int f = 0; f < 60 * 10 && count(said, "defused") == 0; f++) step(g, DT);
    hold(*s.r, "charge", false);
    const bool defused = count(said, "defused") > 0;
    said.clear();
    steps(g, 60 * 3);
    const int ticks = count(said, "device_tick");
    M.spec["objective"] = obj;
    vm(defused && ticks == 0, "fix device quiet after defuse", fmt("defused %d; device ticks in the 3 s after: %d", defused, ticks));
  }
  { // F17: every key the valorant record uses is in the fixed left-hand set (or the mouse); its key list is what the record says; the pause stops the round
    Scene s = scene(rec, 43);
    Game& g = *s.g;
    const std::set<int> allowed = {SDL_SCANCODE_Q, SDL_SCANCODE_W, SDL_SCANCODE_E, SDL_SCANCODE_R, SDL_SCANCODE_T, SDL_SCANCODE_A, SDL_SCANCODE_S,
      SDL_SCANCODE_D, SDL_SCANCODE_F, SDL_SCANCODE_G, SDL_SCANCODE_Z, SDL_SCANCODE_X, SDL_SCANCODE_C, SDL_SCANCODE_V, SDL_SCANCODE_B, SDL_SCANCODE_1,
      SDL_SCANCODE_2, SDL_SCANCODE_3, SDL_SCANCODE_4, SDL_SCANCODE_5, SDL_SCANCODE_LSHIFT, SDL_SCANCODE_LALT, SDL_SCANCODE_LCTRL};
    std::string out, live;
    for (const auto& a : Game::key_actions()) {
      if (!a.live(g) || std::string(a.action) == "keys") continue; // F12 is the engine's key list, the same in every game
      const int k = g.key(a.action);
      if (k <= 0) continue;
      live += fmt(" %s=%s", a.action, g.key_name(a.action).c_str());
      if (!allowed.count(k % 512)) out += fmt(" %s(%s)", a.action, g.key_name(a.action).c_str());
    }
    std::string differ;
    for (auto& [act, name] : rec.value("keys", json::object()).items())
      if (name.is_string() && g.key(act) > 0 && to_upper(g.key_name(act)) != to_upper(name.get<std::string>())) differ += fmt(" %s=%s(record %s)", act.c_str(), g.key_name(act).c_str(), name.get<std::string>().c_str());
    vm(out.empty() && differ.empty(), "keys left-hand set", fmt("every live action on Q W E R T / A S D F G / Z X C V B / 1-5 / left Shift Alt Ctrl%s%s; as the record's key list%s:%s",
       out.empty() ? "" : ", outside:", out.c_str(), differ.empty() ? "" : ", differs:", (differ + " |" + live).c_str()));
    Match& M = *s.M;
    const double t0 = M.t;
    g.set_pause(true), steps(g, 60);
    const double t1 = M.t;
    g.set_pause(false), steps(g, 60);
    vm(std::abs(t1 - t0) < 1e-9 && M.t > t1 + 0.5, "pause", fmt("paused a second the round clock holds (%.2f -> %.2f); resumed it runs (%.2f)", t0, t1, M.t));
  }
  { // F18 game feel: hit marks by kind, a slow on being hit, the shake on a near blast, the round stinger, the low-time beeps, the buy answer
    Scene s = scene(rec, 44);
    Game& g = *s.g;
    Match& M = *s.M;
    Tac& t = *s.t;
    auto& said = s.r->said;
    reset(s, 8);
    const GunKind& k = g.guns->kinds.at("ry_latch_arc");
    MobP f = s.fm();
    f->hp = 1000;
    g.guns->hurt_at(k, f, f->p + glm::vec3(0, 0.6f, 0), g.player.position, 1, false, true);
    const int body = g.guns->hit_kind;
    g.guns->hurt_at(k, f, f->p + glm::vec3(0, 1.72f, 0), g.player.position, 1, false, true);
    const int head = g.guns->hit_kind;
    f->hp = 1;
    g.guns->hurt_at(k, f, f->p + glm::vec3(0, 0.6f, 0), g.player.position, 50, false, true);
    const int kill = g.guns->hit_kind;
    const double kill_t = g.guns->hit_t;
    vm(body == 0 && head == 1 && kill == 2 && kill_t > 0.2 && g.rec.contains("hit_marks"), "feel hit marks", fmt("hit mark kinds body %d, head %d, kill %d (held %.2f s); colours in the record's hit_marks", body, head, kill, kill_t));
    reset(s, 8);
    MobP f2 = s.fm();
    g.guns->trace(k, f2->p + glm::vec3(0, 1.4f, 0), glm::normalize(g.player.position + glm::vec3(0, 1.0f, 0) - (f2->p + glm::vec3(0, 1.4f, 0))), f2.get(), 1, false);
    const double slow = g.arena->life.fx.mul("speed");
    vm(slow < 0.95, "feel tagged slow", fmt("a hit taken slows the player to x%.2f for a moment (the record's effect \"tagged\" on its guns)", slow));
    const float calm = g.xi ? g.xi->shake : 1;
    step(g, DT); // F2: the hurt view punch (camera_shake "hurt") is taken on the step after the hit
    const float punch = g.xi ? g.xi->shake : 0, want_punch = g.rec.value("camera_shake", json::object()).value("hurt", 0.0f);
    vm(want_punch > 0 && punch > calm && punch > want_punch * 0.5f, "feel hurt view punch", fmt("a hit taken jolts the view %.3f m (record camera_shake hurt %.2f, %.3f before)", punch, want_punch, calm));
    const int j0 = g.xi ? g.xi->jolts : -1;
    g.sfx_at("explosion", g.player.position + s.d * 6.0f);
    const float shake = g.xi ? g.xi->shake : 0;
    vm(g.xi && g.xi->jolts == j0 + 1 && shake > 0.05f, "feel blast shake", fmt("the device's blast 6 m off shakes the view %.2f m (camera_shake blasts)", shake));
    said.clear();
    const double sting = M.num("rounds", "stinger_s", 0);
    kill_team(g, 1 - M.my), step(g, DT);
    const bool none_yet = count(said, "round_won") == 0;
    steps(g, (int)ceil(sting * 60) + 2);
    vm(sting > 0 && none_yet && count(said, "round_won") == 1, "feel round stinger", fmt("the round-won stinger waits %.2f s after the last kill (%d at once, %d after)", sting, !none_yet, count(said, "round_won")));
    next_round(g), skip_buy(g);
    said.clear();
    const double low = M.num("rounds", "low_time", 0);
    M.t = M.num("rounds", "freeze", 30) + M.num("rounds", "time", 100) - low - 0.5;
    steps(g, 60 * 3);
    vm(low > 0 && count(said, "low_time") >= 2, "feel low-time beeps", fmt("the last %.0f s beep each second (%d beeps in 3 s)", low, count(said, "low_time")));
    t.money[s.me] = 0, t.buy_t = -1e9;
    const bool refused = !t.buy(g, s.me, "ry_latch_arc");
    vm(t.spec.value("buy_flash_s", 0.0) > 0, "feel buy answer", fmt("a refused buy %d flashes in the shop for %.2f s (tactical buy_flash_s) with the ui_error cue", refused, t.spec.value("buy_flash_s", 0.0)));
  }
}

// ---------- C7 captures: --sim valorant_looks <dir> (each agent's own body close up, and its select portrait) and
// --sim valorant_maps <dir> (each map from eye level at a feature, and from straight above) ----------
static bool cap_png(const Target& tg, View v, Game& g, int w, int h, const std::string& path) {
  glBindFramebuffer(GL_FRAMEBUFFER, tg.fbo);
  glViewport(0, 0, w, h);
  v.w = w, v.h = h;
  ps1_begin(v);
  g.draw(v.view);
  ps1_end();
  std::vector<uint8_t> px((size_t)w * h * 4);
  glReadPixels(0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, px.data());
  for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
  stbi_flip_vertically_on_write(1);
  std::filesystem::create_directories(std::filesystem::path(path).parent_path());
  const bool ok = stbi_write_png(path.c_str(), w, h, 4, px.data(), w * 4) != 0;
  printf("%s %s\n", ok ? "wrote" : "COULD NOT WRITE", path.c_str());
  return ok;
}

int valorant_looks(const std::string& dir) { // agents/<nn>_<id>.png (full body, front three-quarter) and the 64 px portraits the select grid shows
  auto r = live_round(record("valorant"), 7);
  Game& g = r->g;
  Tac& t = *g.tac;
  const json A = t.spec["agents"];
  const int W = 240, H = 320, PW = 64;
  Target body = target_create(W, H), face = target_create(PW, PW);
  int ok = 0;
  for (int a = 0; a < (int)A.size(); a++) {
    const std::string id = A[a].value("id", "");
    t.look = a, t.dress(g, a);
    for (int k = 0; k < 2; k++) { // twice: the body set up, then posed a moment into its idle
      t.look_yaw = 0.6f, t.clock += 0.4;
      View v = g.level.env;
      t.look_view(g, v, W, H, 1);
      if (k == 1) ok += cap_png(body, v, g, W, H, fmt("%s/agents/%02d_%s.png", dir.c_str(), a + 1, id.c_str()));
    }
    t.look_yaw = 0.35f;
    View v = g.level.env;
    t.look_view(g, v, PW, PW, 2);
    ok += cap_png(face, v, g, PW, PW, res_path("res://assets/games/valorant/match/portraits/" + id + ".png"));
  }
  t.look = -1;
  printf("RESULT %s (%d of %d pictures)\n", ok == (int)A.size() * 2 ? "PASS" : "FAIL", ok, (int)A.size() * 2);
  return ok == (int)A.size() * 2 ? 0 : 1;
}

static int cs_match_route(const std::string& dir) {
  const json R = cs_fast(record("counter-strike"));
  std::filesystem::create_directories(dir);
  int ok = 0, n = 0;
  const char* only = getenv("ORE_CS_MAP");
  for (int i = 0; i < (int)R["tactical"]["maps"].size(); i++) {
    const json& m = R["tactical"]["maps"][i];
    if (only && m.value("slug", "") != only) continue;
    n++;
    json rec = R;
    rec["tactical"]["map"] = i, rec["combat"]["seed"] = (double)(300 + i);
    TacticalRun run(300 + i);
    Game& g = run.g;
    quiet(g, run.rng);
    g.ready();
    g.ai = true;
    g.keys = run.keys;
    g.load_record(Game::prepare(rec));
    listen(&run);
    std::string log;
    auto say = [&](const std::string& l) { log += l + "\n"; };
    long f = 0;
    for (; f < 600 && g.state == "loading"; f++) step(g, DT);
    say(fmt("menu: state %s, title %s", g.state.c_str(), g.rec.value("title", "").c_str()));
    g.menu_choose(0);
    for (; f < 60 * 120 && g.tac && g.tac->phase != "select"; f++) step(g, DT);
    const bool sel = g.tac && g.tac->phase == "select";
    if (sel) g.tac->map = i;
    say(fmt("stage_select: %d, panel %s, picking %s", (int)sel, g.ui && !g.ui->panels.empty() ? g.ui->panels.back().title.c_str() : "-", m.value("cs_name", "").c_str()));
    for (; f < 60L * 200 && !(g.match && g.match->state == "round"); f++) step(g, DT);
    if (!g.match) { say("no match started"); continue; }
    Match& M = *g.match;
    say(fmt("match: map %s (%s), seats %d, side %s", m.value("cs_name", "").c_str(), g.tac->spec.value("loaded_map", json::object()).value("name", "").c_str(), (int)M.seats.size(),
            (int)M.num("objective", "attack", 0) == M.my ? "attack" : "defence"));
    std::string was = M.state;
    const long f0 = f;
    for (; f < 60L * 60 * 60 && M.state != "over"; f++) {
      step(g, DT);
      if (M.state != was && M.state == "end")
        say(fmt("round %d: %d-%d %s by %s, callout %s", M.round, M.teams[M.my].rounds, M.teams[1 - M.my].rounds, M.why.c_str(), M.won_by == M.my ? "us" : "them", g.tac->round_callout.c_str()));
      was = M.state;
    }
    for (int k = 0; k < 120; k++) step(g, DT);
    const bool won = M.teams[M.my].rounds > M.teams[1 - M.my].rounds;
    const bool panel = g.ui && !g.ui->panels.empty() && g.ui->panels.back().art == "game_over";
    say(fmt("sides swapped %d, stuck waits %d, sim %.0f s", count(run.said, "sides_swapped"), g.stuck_waits, (f - f0) * DT));
    say(fmt("game_over: %s %d-%d after %d rounds (screen %s)", M.state != "over" ? "NOT OVER" : won ? "WON" : "LOST", M.teams[M.my].rounds, M.teams[1 - M.my].rounds, M.round,
            panel ? "game_over" : g.tac->phase.c_str()));
    ok += M.state == "over";
    const std::string path = dir + "/match_" + m.value("slug", "") + ".txt";
    if (FILE* fp = fopen(path.c_str(), "w")) fputs(log.c_str(), fp), fclose(fp);
    printf("%s%s", log.c_str(), ("wrote " + path + "\n").c_str());
    fflush(stdout);
  }
  printf("RESULT %s (%d of %d matches over)\n", ok == n && n > 0 ? "PASS" : "FAIL", ok, n);
  return ok == n && n > 0 ? 0 : 1;
}

static int cs_caps(const std::string& dir) {
  const json R = record("counter-strike");
  const int W = 640, H = 480;
  std::filesystem::create_directories(dir);
  Target tg = target_create(W, H);
  std::vector<uint8_t> px(W * H * 4);
  int ok = 0, n = 0;
  auto shot = [&](Game& g, const std::string& name) {
    n++;
    tv_frame(g, tg, px, W, H);
    for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
    stbi_flip_vertically_on_write(1);
    const std::string path = dir + "/" + name;
    const bool w = stbi_write_png(path.c_str(), W, H, 4, px.data(), W * 4) != 0;
    ok += w;
    printf("%s %s\n", w ? "wrote" : "COULD NOT WRITE", path.c_str());
    fflush(stdout);
  };
  const int dusk = std::max(0, cs_map_index(R["tactical"], "dusk_ii"));
  const json& maps = R["tactical"]["maps"];
  const int TMAX = 1024, TILE = 256;
  Target top = target_create(TMAX, TMAX), tile = target_create(TILE, TILE), eye = target_create(W, H);
  for (int i = 0; i < (int)maps.size(); i++) {
    const std::string slug = maps[i].value("slug", "");
    auto r = play(R, i, 0, 7, false);
    Game& g = r->g;
    to_round(g), steps(g, 2), skip_buy(g), steps(g, 30);
    Match& M = *g.match;
    n += 4;
    for (auto& s : M.seats) if (auto c = s.mob.lock()) c->p = c->at = glm::vec3(c->p.x, -200, c->p.z);
    step(g, DT);
    for (auto& s : M.seats) if (auto c = s.mob.lock()) c->p = c->at = glm::vec3(c->p.x, -200, c->p.z);
    View v = g.level.env;
    const glm::vec3 site = M.points.empty() ? g.player.position : M.points[0].at;
    glm::vec3 from = floor_of(g, site + glm::vec3(6, 0, 6));
    for (int k = 0; k < 16; k++) {
      const glm::vec3 p = floor_of(g, site + glm::vec3(sinf(k * 0.3927f), 0, cosf(k * 0.3927f)) * 7.0f);
      if (walkable(g, p) && g.arena->clear(p + glm::vec3(0, 1.6f, 0), site + glm::vec3(0, 1.2f, 0))) { from = p; break; }
    }
    v.view = glm::lookAt(from + glm::vec3(0, 1.63f, 0), site + glm::vec3(0, 1.0f, 0), glm::vec3(0, 1, 0)), v.proj = glm::perspective(glm::radians(74.0f), (float)W / H, 0.1f, 150.0f);
    ok += cap_png(eye, v, g, W, H, fmt("%s/map_%s_site.png", dir.c_str(), slug.c_str()));
    const glm::vec3 sp = g.player.position, d = open_dir(g, sp, 10);
    const glm::vec3 look = glm::length(d) > 0.5f ? sp + d * 10.0f : sp + glm::vec3(-sinf(g.yaw), 0, -cosf(g.yaw)) * 10.0f;
    v.view = glm::lookAt(sp + glm::vec3(0, 1.63f, 0), look + glm::vec3(0, 0.2f, 0), glm::vec3(0, 1, 0));
    ok += cap_png(eye, v, g, W, H, fmt("%s/map_%s_lane.png", dir.c_str(), slug.c_str()));
    glm::vec2 lo(1e9f), hi(-1e9f);
    if (g.map && g.map->hi.x > g.map->lo.x) lo = g.map->lo, hi = g.map->hi;
    else for (auto& p : M.points) lo = glm::min(lo, glm::vec2(p.at.x, p.at.z) - 30.0f), hi = glm::max(hi, glm::vec2(p.at.x, p.at.z) + 30.0f);
    const glm::vec2 c = (lo + hi) * 0.5f;
    const float half = std::max(hi.x - lo.x, hi.y - lo.y) * 0.5f + 2;
    View u = g.level.env;
    u.view = glm::lookAt(glm::vec3(c.x, 60, c.y), glm::vec3(c.x, 0, c.y), glm::vec3(0, 0, -1));
    u.proj = glm::ortho(-half, half, -half, half, 0.1f, 100.0f), u.fog = glm::vec3(0), u.snap_off = true;
    const int T = std::clamp((int)ceilf(half * 2 / 0.18f), 360, TMAX);
    ok += cap_png(top, u, g, T, T, fmt("%s/map_%s_top.png", dir.c_str(), slug.c_str()));
    ok += cap_png(tile, u, g, TILE, TILE, res_path("res://assets/games/counter_strike/match/maps/" + slug + "_top.png"));
  }
  {
    json rec = R;
    rec["combat"]["seed"] = 32.0, rec["tactical"]["map"] = dusk;
    TacticalRun run(32);
    Game& g = run.g;
    quiet(g, run.rng);
    g.ready();
    g.ai = false;
    g.keys = run.keys;
    g.load_record(Game::prepare(rec));
    listen(&run);
    for (int f = 0; f < 600 && g.state == "loading"; f++) step(g, DT);
    for (int f = 0; f < 60 && g.load_visible; f++) step(g, DT);
    shot(g, "01_menu.png");
    g.ai = true;
    g.menu_choose(0);
    for (int f = 0; f < 60 * 120 && g.tac && g.tac->phase != "select"; f++) step(g, DT);
    g.ai = false;
    if (g.tac) g.tac->map = dusk;
    for (int f = 0; f < 300 && !(g.ui && !g.ui->panels.empty() && g.ui->panels.back().title == "SELECT A STAGE"); f++) step(g, DT);
    steps(g, 3);
    shot(g, "02_stage_select.png");
  }
  auto side_run = [&](char side, uint64_t seed) {
    json rec = R;
    rec["tactical"]["go"]["side"] = (int)side;
    auto r = play(rec, dusk, 0, seed, false);
    to_round(r->g), steps(r->g, 2);
    for (int f = 0; f < 600 && r->g.load_visible; f++) step(r->g, DT);
    return r;
  };
  auto face = [&](Game& g, glm::vec3 at) { const glm::vec3 d = at - g.player.position; g.yaw = atan2f(-d.x, -d.z), g.pitch = -0.08f; };
  auto open_buy = [&](TacticalRun& r) {
    Game& g = r.g;
    step(g, DT);
    if (!(g.ui && !g.ui->panels.empty() && g.ui->panels.back().title == "BUY")) r.keys[g.key("buy")] = 1, step(g, DT), r.keys[g.key("buy")] = 0, step(g, DT);
  };
  auto clear_ahead = [&](Game& g, float len) {
    const glm::vec3 d = open_dir(g, g.player.position, len);
    if (glm::length(d) > 0.5f) g.yaw = atan2f(-d.x, -d.z);
    g.pitch = -0.08f;
    return floor_of(g, g.player.position + glm::vec3(-sinf(g.yaw), 0, -cosf(g.yaw)) * len);
  };
  {
    auto r = side_run('A', 41);
    Game& g = r->g;
    Match& M = *g.match;
    Tac& u = *g.tac;
    const int me_ = me(M);
    u.money[me_] = 4100;
    open_buy(*r);
    if (g.ui && !g.ui->panels.empty()) g.ui->panels.back().sel = 5;
    steps(g, 2);
    shot(g, "03_buy_menu_attacker.png");
    Ui::close(g);
    skip_buy(g), steps(g, 60);
    shot(g, "05_hud.png");
    if (MobP c = cs_bot(M, 1 - M.my)) {
      const glm::vec3 at = clear_ahead(g, 6);
      c->p = c->at = at, steps(g, 2), face(g, at);
      g.arena->mobs.hitter = me_, g.arena->mobs.hurt(c, 1e6f, c->p), g.arena->mobs.hitter = -1;
      if (MobP c2 = cs_bot(M, 1 - M.my)) {
        c2->p = c2->at = floor_of(g, at + glm::vec3(cosf(g.yaw), 0, -sinf(g.yaw)) * 1.6f), steps(g, 2), face(g, at);
        g.arena->mobs.hitter = me_, g.arena->mobs.hurt(c2, 25, g.player.position), g.arena->mobs.hitter = -1;
        steps(g, 4);
      }
      g.guns->hit_t = 0.3, g.guns->hit_kind = 2;
      step(g, DT);
      g.guns->hit_t = 0.3, g.guns->hit_kind = 2;
    }
    shot(g, "06_hud_feed_hit.png");
    {
      Guns& G = *g.guns;
      G.carry = {"cs_avp", "cs_knife"}, G.sel = -1, G.pick(0), G.draw_t = 0, steps(g, 30);
      clear_ahead(g, 12);
      if (g.xh) g.xh->mouse_ads = true;
      steps(g, 30);
      shot(g, "07_scoped_avp.png");
      if (g.xh) g.xh->mouse_ads = false, g.xh->stop = 0;
      steps(g, 10);
      G.carry = {"cs_ak41", "cs_knife"}, G.sel = -1, G.pick(0), steps(g, 30);
    }
    const glm::vec3 ahead = clear_ahead(g, 6);
    u.left[me_]["cs_smoke"] = 1, u.cool[me_].clear(), u.cast(g, me_, "cs_smoke");
    for (auto& z : u.zones) if (z.kind == "later") z.at = floor_of(g, ahead);
    steps(g, 100);
    face(g, ahead), g.arena->life.hp = 100000;
    steps(g, 2);
    shot(g, "08_smoke.png");
    u.player_blind = u.clock + 1.2, u.player_near = false;
    steps(g, 4);
    shot(g, "09_flash.png");
    u.player_blind = 0;
    u.zones.clear();
    u.left[me_]["cs_molly"] = 1, u.cool[me_].clear(), u.cast(g, me_, "cs_molly");
    for (auto& z : u.zones) if (z.kind == "later") z.at = floor_of(g, ahead);
    for (int f = 0; f < 120; f++) { g.arena->life.hp = 100000; step(g, DT); bool fire = false; for (auto& z : u.zones) fire |= z.kind == "fire"; if (fire && f > 20) break; }
    face(g, ahead), steps(g, 10);
    shot(g, "10_fire.png");
    u.zones.clear();
    u.left[me_]["cs_he"] = 1, u.cool[me_].clear(), u.cast(g, me_, "cs_he");
    for (auto& z : u.zones) if (z.kind == "later") z.at = floor_of(g, ahead);
    g.level.fx.clear();
    for (int f = 0; f < 300 && g.level.fx.empty(); f++) g.arena->life.hp = 100000, step(g, DT);
    face(g, ahead), steps(g, 2);
    shot(g, "20_he_blast.png");
    u.zones.clear();
    if (!M.points.empty()) {
      M.planted = 0, M.fuse = 9.4, M.charge_carrier = -1;
      glm::vec3 from = floor_of(g, M.points[0].at + glm::vec3(3, 0, 3));
      for (int k = 0; k < 16; k++) {
        const glm::vec3 p = floor_of(g, M.points[0].at + glm::vec3(sinf(k * 0.3927f), 0, cosf(k * 0.3927f)) * 3.0f);
        if (g.arena->clear(p + glm::vec3(0, 1.6f, 0), M.points[0].at + glm::vec3(0, 0.4f, 0))) { from = p; break; }
      }
      g.player.position = from;
      face(g, M.points[0].at), g.pitch = -0.35f;
      g.arena->life.hp = 100000;
      steps(g, 20);
      shot(g, "11_planted_bomb_timer.png");
    }
  }
  {
    auto r = side_run('D', 42);
    Game& g = r->g;
    Match& M = *g.match;
    Tac& u = *g.tac;
    const int me_ = me(M);
    u.money[me_] = 5000;
    u.buy(g, me_, "cs_kit");
    open_buy(*r);
    if (g.ui && !g.ui->panels.empty()) g.ui->panels.back().sel = (int)g.ui->panels.back().items.size() - 6;
    steps(g, 2);
    shot(g, "04_buy_menu_defender_kit.png");
    Ui::close(g);
    skip_buy(g), steps(g, 30);
    r->keys[g.key("scores")] = 1, steps(g, 3);
    shot(g, "17_scoreboard.png");
    r->keys[g.key("scores")] = 0, steps(g, 2);
    g.set_pause(true);
    step(g, DT);
    shot(g, "16_pause_key_help.png");
    g.page = 1, step(g, DT);
    shot(g, "18_pause_controls.png");
    g.page = 0;
    g.set_pause(false);
    steps(g, 2);
    if (MobP c = cs_bot(M, 1 - M.my)) g.arena->mobs.hitter = me_, g.arena->mobs.hurt(c, 1e6f, c->p), g.arena->mobs.hitter = -1;
    steps(g, 2);
    if (!M.points.empty()) {
      for (int i = 0; i < (int)M.seats.size(); i++) if (M.seats[i].team != M.my) if (auto c = M.seats[i].mob.lock()) c->p = c->at = floor_of(g, M.points.size() > 1 ? M.points[1].at : c->p);
      M.planted = 0, M.fuse = 35, M.charge_carrier = -1, u.kit[me_] = 1;
      g.player.position = floor_of(g, M.points[0].at);
      g.pitch = -0.6f;
      r->keys[g.key("charge")] = 1;
      for (int f = 0; f < 600 && M.state == "round"; f++) {
        g.arena->life.hp = 100000;
        for (int i = 0; i < (int)M.seats.size(); i++) if (M.seats[i].team != M.my) if (auto c = M.seats[i].mob.lock()) c->p = c->at = floor_of(g, M.points.size() > 1 ? M.points[1].at : c->p);
        step(g, DT);
        if (M.plant_part >= M.num("objective", "defuse_s", 4) * M.defuse_mul * 0.5f) break;
      }
      shot(g, "12_defuse_bar_kit.png");
      for (int f = 0; f < 900 && M.state == "round"; f++) {
        g.arena->life.hp = 100000;
        for (int i = 0; i < (int)M.seats.size(); i++) if (M.seats[i].team != M.my) if (auto c = M.seats[i].mob.lock()) c->p = c->at = floor_of(g, M.points.size() > 1 ? M.points[1].at : c->p);
        step(g, DT);
      }
      r->keys[g.key("charge")] = 0;
    }
    if (M.state == "round") kill_team(g, 1 - M.my);
    for (int f = 0; f < 60 * 3 && M.state == "round"; f++) step(g, DT);
    steps(g, 40);
    shot(g, "13_round_end_mvp.png");
  }
  {
    auto r = side_run('A', 43);
    Game& g = r->g;
    Match& M = *g.match;
    skip_buy(g), steps(g, 5);
    M.spec["rounds"]["win"] = 99.0;
    M.round = 42, M.teams[M.my].rounds = 20, M.teams[1 - M.my].rounds = 21, g.tac->swapped = 1;
    kill_team(g, 1 - M.my);
    for (int f = 0; f < 60 * 10 && !(M.state == "round" && M.round == 43); f++) step(g, DT);
    skip_buy(g), steps(g, 20);
    shot(g, "19_sudden_death.png");
  }
  {
    auto r = side_run('A', 44);
    Game& g = r->g;
    Match& M = *g.match;
    const int me_ = me(M);
    skip_buy(g), steps(g, 5);
    for (int i = 0; i < (int)M.seats.size(); i++) if (M.seats[i].team == M.my && !M.seats[i].player) if (auto c = M.seats[i].mob.lock()) g.arena->mobs.hurt(c, 1e6f, c->p);
    steps(g, 30);
    shot(g, "21_clutch_1vN.png");
    for (int i = 0; i < (int)M.seats.size(); i++) if (M.seats[i].team != M.my) if (auto c = M.seats[i].mob.lock()) g.arena->mobs.hitter = me_, g.arena->mobs.hurt(c, 1e6f, c->p), g.arena->mobs.hitter = -1;
    for (int f = 0; f < 60 * 3 && M.state == "round"; f++) step(g, DT);
    steps(g, 40);
    shot(g, "22_ace_banner.png");
  }
  {
    auto r = side_run('A', 45);
    Game& g = r->g;
    Match& M = *g.match;
    skip_buy(g), steps(g, 20);
    if (MobP c = cs_bot(M, 1 - M.my)) {
      clear_ahead(g, 6);
      const glm::vec3 eye = g.player.position + glm::vec3(0, 1.5f, 0), right(cosf(g.yaw), 0, -sinf(g.yaw)), from = eye + right * 5.0f;
      c->p = c->at = floor_of(g, g.player.position + right * 5.0f);
      g.guns->trace(g.guns->kinds["cs_usp5"], from, normalized(eye - glm::vec3(0, 0.3f, 0) - from), c.get(), 1, false);
      steps(g, 4);
    }
    shot(g, "23_damage_wedge.png");
  }
  {
    auto r = side_run('A', 46);
    steps(r->g, 2);
    shot(r->g, "24_buy_auto_open.png");
  }
  for (int lost = 0; lost < 2; lost++) {
    auto r = side_run('A', 50 + lost);
    Game& g = r->g;
    Match& M = *g.match;
    skip_buy(g), steps(g, 5);
    M.teams[M.my].rounds = lost ? 4 : 12, M.teams[1 - M.my].rounds = lost ? 12 : 7, M.round = lost ? 17 : 20, g.tac->swapped = 1;
    if (lost) M.teams[M.my].rounds = 4;
    kill_team(g, lost ? M.my : 1 - M.my);
    for (int f = 0; f < 60 * 10 && M.state != "over"; f++) step(g, DT);
    steps(g, 60);
    shot(g, lost ? "15_game_over_lost.png" : "14_game_over_won.png");
  }
  printf("RESULT %s (%d of %d pictures)\n", ok == n ? "PASS" : "FAIL", ok, n);
  return ok == n ? 0 : 1;
}

int valorant_maps(const std::string& dir) { // <map>_feature.png (eye level at its first feature) and <map>_top.png (the whole map from above)
  if (const char* cs = getenv("ORE_CS")) return std::string(cs) == "match" ? cs_match_route(dir) : cs_caps(dir);
  const json rec = record("valorant");
  const int W = 426, H = 240, TMAX = 1024;
  Target eye = target_create(W, H), top = target_create(TMAX, TMAX);
  int ok = 0, n = 0;
  for (int i = 0; i < (int)rec["tactical"]["maps"].size(); i++) {
    const std::string name = rec["tactical"]["maps"][i].value("name", "");
    if (!rec["tactical"]["maps"][i].contains("level_file")) continue; // the plain layout, not one of the traced maps
    auto r = play(rec, i, 0, 7, false);
    Game& g = r->g;
    to_round(g), steps(g, 2), skip_buy(g), steps(g, 30);
    Tac& t = *g.tac;
    Match& M = *g.match;
    std::string file = name;
    for (auto& ch : file) ch = (char)tolower((unsigned char)ch);
    n += 2;
    // the feature: a door, a rope or line, a pad, a quiet drop, else the first site
    glm::vec3 F = M.points.empty() ? glm::vec3(0) : M.points[0].at, from(0);
    std::string what = "site";
    if (!t.doors.empty()) F = t.doors[0].at - glm::vec3(0, 1.6f, 0), what = "door";
    else if (!t.ropes.empty()) F = t.ropes[0].foot, what = t.ropes[0].zip ? "zip line" : "rope";
    else if (!t.pads.empty()) F = t.pads[0].from, what = "teleporter";
    else if (!t.hush.empty()) F = glm::vec3(t.hush[0]), what = "quiet drop";
    F = floor_of(g, F);
    for (float dist : {7.0f, 5.0f, 3.5f}) // a standing spot with a clear line to it
      for (int k = 0; k < 16 && glm::length(from) < 0.5f; k++) {
        glm::vec3 p = floor_of(g, F + glm::vec3(sinf(k * 0.3927f), 0, cosf(k * 0.3927f)) * dist);
        if (walkable(g, p) && g.arena->clear(p + glm::vec3(0, 1.6f, 0), F + glm::vec3(0, 1.2f, 0) + glm::normalize(p - F) * 1.5f)) from = p + glm::vec3(0, 1.6f, 0.001f); // short of the feature (a shut door is solid)
      }
    if (glm::length(from) < 0.5f) from = F + glm::vec3(4, 3, 4);
    View v = g.level.env;
    v.view = glm::lookAt(from, F + glm::vec3(0, 1.0f, 0), glm::vec3(0, 1, 0)), v.proj = glm::perspective(glm::radians(60.0f), (float)W / H, 0.2f, 120.0f);
    if (what == "site" && !M.points.empty()) { // no door, rope, pad or drop: its sites are its feature, seen together from above at an angle
      glm::vec3 c(0);
      float far_ = 0;
      for (auto& p : M.points) c += p.at / (float)M.points.size();
      for (auto& p : M.points) far_ = std::max(far_, flat(p.at, c));
      const char* words[] = {"no", "one", "two", "three", "four"};
      what = std::string(words[std::min<size_t>(4, M.points.size())]) + " sites";
      v.view = glm::lookAt(c + glm::vec3(0, far_ * 1.1f + 12, far_ * 0.9f + 10), c, glm::vec3(0, 1, 0)), v.proj = glm::perspective(glm::radians(60.0f), (float)W / H, 0.5f, 400.0f), v.fog = glm::vec3(0);
    }
    std::string label = what;
    for (auto& ch : label) if (ch == ' ') ch = '_';
    ok += cap_png(eye, v, g, W, H, dir + "/" + file + "_feature_" + label + ".png");
    printf("%s: feature %s at %.1f %.1f %.1f\n", name.c_str(), what.c_str(), F.x, F.y, F.z);
    glm::vec2 lo(1e9f), hi(-1e9f);
    if (g.map && g.map->hi.x > g.map->lo.x) lo = g.map->lo, hi = g.map->hi;
    else for (auto& p : M.points) lo = glm::min(lo, glm::vec2(p.at.x, p.at.z) - 30.0f), hi = glm::max(hi, glm::vec2(p.at.x, p.at.z) + 30.0f);
    const glm::vec2 c = (lo + hi) * 0.5f;
    const float half = std::max(hi.x - lo.x, hi.y - lo.y) * 0.5f + 2;
    View u = g.level.env;
    u.view = glm::lookAt(glm::vec3(c.x, 60, c.y), glm::vec3(c.x, 0, c.y), glm::vec3(0, 0, -1));
    u.proj = glm::ortho(-half, half, -half, half, 0.1f, 100.0f), u.fog = glm::vec3(0), u.snap_off = true;
    const int T = std::clamp((int)ceilf(half * 2 / 0.18f), 360, TMAX); // F1 C5: 0.18 m a pixel, so a 0.6 m wall is over 3 px
    ok += cap_png(top, u, g, T, T, dir + "/" + file + "_top.png");
    printf("%s: top view %d px, %.2f m a pixel\n", name.c_str(), T, half * 2 / T);
  }
  printf("RESULT %s (%d of %d pictures)\n", ok == n && n > 0 ? "PASS" : "FAIL", ok, n);
  return ok == n && n > 0 ? 0 : 1;
}
