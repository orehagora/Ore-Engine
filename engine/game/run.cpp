// Base roguelike_run (run.h says what a record turns on). Behaviour here, numbers and names in game/run.json and the record.
#include "run.h"
#include "achievements.h"
#include "combat.h"
#include "game.h"
#include "units/failure_policy.h"
#include "progress.h"
#include "ui_kit.h"
#include <algorithm>
#include <cmath>
using nlohmann::json;

static std::string key_of(const json& r) { return r.value("prompt", r.value("title", "")); }
static uint64_t rnd(uint64_t& s) { // splitmix64: the same numbers on every compiler, so a seed replays
  uint64_t z = (s += 0x9e3779b97f4a7c15ull);
  z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ull, z = (z ^ (z >> 27)) * 0x94d049bb133111ebull;
  return z ^ (z >> 31);
}
static int pick(uint64_t& s, int n) { return n <= 0 ? 0 : (int)(rnd(s) % (uint64_t)n); }
static float unit(uint64_t& s) { return (float)(rnd(s) >> 40) / 16777216.0f; }
static uint64_t mixed(uint64_t a, uint64_t b) { uint64_t s = a * 0x100000001b3ull + b; return rnd(s) & 0xffffffffull; }

static Run::Spawner& spawn_hook() { static Run::Spawner f; return f; }
static Run::Rewarder& reward_hook() { static Run::Rewarder f; return f; }
void Run::spawner(Spawner f) { spawn_hook() = std::move(f); }
void Run::rewarder(Rewarder f) { reward_hook() = std::move(f); }

static const json& file() { static const json j = read_json(res_path("res://game/run.json")); return j; } // thread-safe once
json Run::config(const json& rec) {
  json c = file().value("defaults", json::object());
  json own = rec.value("run", json::object()); // kept: a range-for over a temporary's items() dangles
  for (auto& [k, v] : own.items())
    if (k != "now") c[k] = v;
  return c;
}

// ---------- the generator: rooms on a grid from a seeded walk, walls with door gaps, stairs in the farthest room ----------
json Run::floor(const json& cfg, uint64_t seed, int n) {
  uint64_t s = mixed(seed, (uint64_t)n);
  int count = std::max(2, cfg.value("rooms", 5) + cfg.value("grow", 1) * (n - 1));
  float W = cfg["size"][0].get<float>(), D = cfg["size"][1].get<float>(), H = cfg.value("wall", 3.0f), door = cfg.value("door", 2.4f), t = 0.5f;
  const glm::ivec2 dirs[4] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
  std::vector<glm::ivec2> cell{{0, 0}};
  std::vector<int> parent{-1}, depth{0};
  for (int tries = 0; (int)cell.size() < count && tries < 4000; tries++) {
    int from = pick(s, (int)cell.size());
    glm::ivec2 c = cell[from] + dirs[pick(s, 4)];
    if (std::find(cell.begin(), cell.end(), c) == cell.end()) cell.push_back(c), parent.push_back(from), depth.push_back(depth[from] + 1);
  }
  int N = (int)cell.size(), exit = (int)(std::max_element(depth.begin(), depth.end()) - depth.begin());
  std::vector<std::string> kind(N, "fight");
  kind[0] = "start", kind[exit] = "exit";
  for (auto& sp : cfg.value("special", json::array())) { // dead ends first
    std::vector<int> leaf, any;
    for (int i = 1; i < N; i++)
      if (kind[i] == "fight") (std::find(parent.begin(), parent.end(), i) == parent.end() ? leaf : any).push_back(i);
    std::vector<int>& from = leaf.empty() ? any : leaf;
    if (!from.empty()) kind[from[pick(s, (int)from.size())]] = sp.get<std::string>();
  }
  auto linked = [&](int i, glm::ivec2 c) {
    for (int j = 0; j < N; j++)
      if (cell[j] == c && (parent[j] == i || parent[i] == j)) return true;
    return false;
  };
  json col = cfg.value("colours", json::object()), fl = col.value("floor", json("#5b5560")), items = json::array(), rooms = json::array();
  std::string wall = col.value("wall", "#6e6670"), base = fl.is_array() ? fl[(n - 1) % fl.size()].get<std::string>() : fl.get<std::string>();
  json sp = cfg.value("spawn", json::object()), kinds = sp.value("kinds", json::array({"zombie"})), cnt = sp.value("count", json{1, 2});
  if (!kinds.empty() && kinds[0].is_array()) kinds = kinds[std::min<size_t>(n - 1, kinds.size() - 1)];
  for (int i = 0; i < N; i++) {
    float x = cell[i].x * W, z = -cell[i].y * D;
    items.push_back({{"p", {x, -0.25, z}}, {"s", {W, 0.5, D}}, {"c", col.value(kind[i], base)}});
    for (auto d : dirs) {
      glm::vec2 nrm(d.x, -d.y); // the cell's +y is the world's -z
      bool alongx = nrm.x != 0, open = linked(i, cell[i] + d);
      float half = alongx ? W / 2 : D / 2, len = alongx ? D : W, seg = (len - door) / 2;
      glm::vec2 c = glm::vec2(x, z) + nrm * (half - t / 2), tan = alongx ? glm::vec2(0, 1) : glm::vec2(1, 0);
      auto box = [&](glm::vec2 at, float l) { items.push_back({{"p", {at.x, H / 2, at.y}}, {"s", alongx ? json{t, H, l} : json{l, H, t}}, {"c", wall}}); };
      if (!open) box(c, len);
      else box(c + tan * (door / 2 + seg / 2), seg), box(c - tan * (door / 2 + seg / 2), seg);
    }
    json room = {{"i", i}, {"kind", kind[i]}, {"at", {x - W / 2, z - D / 2}}, {"size", {W, D}}, {"c", {x, z}}, {"depth", depth[i]}};
    if (kind[i] == "exit") items.push_back({{"kind", "exit"}, {"p", {x, 0, z}}, {"id", "stairs"}});
    if (kind[i] == "exit" && cfg.contains("boss") && n >= cfg.value("floors", 3)) // the last stairs guarded by the record's boss kind (a "bosses" entry, boss.h)
      items.push_back({{"kind", "creature"}, {"creature", cfg["boss"]}, {"p", {x, 0, z - D * 0.25f}}});
    if (kind[i] == "treasure" && cfg.contains("chest")) items.push_back({{"glb", cfg["chest"]}, {"p", {x, 0, z - D * 0.3f}}});
    if (kind[i] == "fight") {
      json add = json::array();
      if (spawn_hook()) add = spawn_hook()(room, n, s);
      if (add.empty() && !kinds.empty()) // no hook, or it had nothing for this room
        for (int k = cnt[0].get<int>() + pick(s, cnt[1].get<int>() - cnt[0].get<int>() + 1) + sp.value("per_floor", 1) * (n - 1); k > 0; k--)
          add.push_back({{"kind", "creature"}, {"creature", kinds[pick(s, (int)kinds.size())]}, {"p", {x + (unit(s) - 0.5f) * (W - 4), 0, z + (unit(s) - 0.5f) * (D - 4)}}});
      for (auto& a : add) items.push_back(a);
    }
    rooms.push_back(room);
  }
  float ex = cell[exit].x * W, ez = -cell[exit].y * D;
  return {{"rooms", rooms}, {"items", items}, {"start", {0, 0.1, 0}}, {"exit", {ex, 0, ez}}};
}

// ---------- what lasts between runs: levels.json "#runs" -> game ----------
static json meta_of(const std::string& key) {
  json p = read_json(user_file("levels.json"));
  json m = p.is_object() && p.contains("#runs") && p["#runs"].is_object() ? p["#runs"].value(key, json::object()) : json::object();
  return m.is_object() ? m : json::object();
}
static bool unlocked(const json& meta, const std::string& id) {
  json u = meta.value("unlocks", json::array());
  return std::find(u.begin(), u.end(), json(id)) != u.end();
}

json Run::fill(json rec) {
  if (!rec.contains("run") || !rec["run"].is_object() || rec.value("genre", "") == "Block sandbox") return rec;
  json cfg = config(rec), &now = rec["run"]["now"];
  if (!now.is_object()) now = json::object();
  if (!now.contains("meta")) now["meta"] = meta_of(key_of(rec)); // a small file read, here off the render thread
  if (!now.contains("run")) now["run"] = now["meta"].value("runs", 0);
  int n = now.value("floor", 1);
  now["floor"] = n, now["seed"] = mixed(cfg.value("seed", 1), now["run"].get<uint64_t>());
  json f = floor(cfg, now["seed"].get<uint64_t>(), n);
  rec["items"] = f["items"], rec["start"] = f["start"], rec["goal"] = f["exit"], now["rooms"] = f["rooms"];
  rec.erase("world"), rec.erase("level_kit"), rec.erase("next");
  if (rec.contains("combat") && rec["combat"].is_object()) rec["combat"]["place"] = json::array(); // the rooms' creatures only
  if (rec.contains("top_down") && rec["top_down"].is_object()) { // top_down_mode: its rooms are these (the camera keeps to one)
    json tr = json::array();
    for (auto& r : f["rooms"]) tr.push_back({{"name", "room" + std::to_string(r["i"].get<int>())}, {"at", r["at"]}, {"size", r["size"]}});
    rec["top_down"]["rooms"] = tr, rec["top_down"].erase("screen");
  }
  return rec;
}

// ---------- in play ----------
static int kills(const Game& g) {
  int k = g.run->now.value("kills", 0);
  if (g.arena)
    for (auto& [kind, n] : g.arena->stats["killed"].items()) k += n.is_number() ? n.get<int>() : 0;
  return k;
}
static int seen(const RunState& s) { return s.now.value("seen", 0) + (int)std::count_if(s.rooms.begin(), s.rooms.end(), [](auto& r) { return r.seen; }); }
static glm::vec2 centre(const RunState::Room& r) { return (r.lo + r.hi) * 0.5f; }

static void summary(Game& g, const json& m) {
  int t = (int)m.value("time", 0.0f);
  char clock[16];
  snprintf(clock, sizeof clock, "%d:%02d", t / 60, t % 60);
  std::string text = "FLOOR " + std::to_string(m.value("floor", 1)) + " OF " + std::to_string(m.value("floors", 1)) + "\nFOES DOWN " + std::to_string(m.value("kills", 0)) +
                     "\nROOMS " + std::to_string(m.value("rooms", 0)) + "\nPICKS " + std::to_string(m.value("picks", 0)) + "\nTIME " + clock + "\nSEED " + std::to_string(m.value("seed", (uint64_t)0));
  for (auto& u : m.value("new", json::array())) text += "\nUNLOCKED: " + u.get<std::string>();
  Ui::open(g, {m.value("won", false) ? "RUN WON" : "RUN OVER", text, std::vector<Ui::MenuItem>{Ui::MenuItem{"NEW RUN"}}, 1, 0, [](Game& g, int) { Ui::close(g); },
               [](Game&, std::string& why) { return why = "the last run is over: start the next one", 0; }});
}

void Run::setup(Game& g) {
  g.run = nullptr;
  if (g.box || !g.rec.contains("run") || !g.rec["run"].is_object() || !g.rec["run"].contains("now")) return;
  auto s = std::make_shared<RunState>();
  g.run = s;
  s->cfg = config(g.rec), s->now = g.rec["run"]["now"];
  for (auto& r : s->now.value("rooms", json::array())) {
    glm::vec2 lo(r["at"][0].get<float>(), r["at"][1].get<float>());
    s->rooms.push_back({r["kind"].get<std::string>(), lo, lo + glm::vec2(r["size"][0].get<float>(), r["size"][1].get<float>())});
  }
  json& now = s->now;
  s->time = now.value("time", 0.0f);
  if (g.arena && now.contains("max_hp")) g.arena->life.max_hp = now["max_hp"];
  if (now.contains("parts")) Progress::parts_put(g, now["parts"]); // the floor before's pack, health, character...
  else
    for (auto& u : s->cfg.value("unlocks", json::array())) // a run's first floor: what earlier runs unlocked
      if (unlocked(now.value("meta", json::object()), u.value("id", "")) && u.contains("start")) Ui::act(g, u["start"]);
  if (g.arena && now.contains("fx")) g.arena->life.fx.load(Json::parse(now["fx"].dump()));
  if (now.contains("vars") && now["vars"].is_object())
    for (auto& [k, v] : now["vars"].items()) Ui::set(g, k, v.get<double>());
  if (now.contains("summary")) summary(g, now["summary"]), now.erase("summary"), g.rec["run"]["now"].erase("summary");
}

static void offer(Game& g, int room) {
  RunState& s = *g.run;
  uint64_t r = mixed(s.now.value("seed", (uint64_t)1), (uint64_t)(1000 + s.now.value("floor", 1) * 100 + room));
  json rj = s.now["rooms"][room], offers = json::array();
  if (reward_hook()) offers = reward_hook()(g, rj, r);
  if (offers.empty()) { // no hook, or it had nothing (a record without "loot_offers")
    json pool = json::array();
    for (auto& o : s.cfg.value("offers", json::array()))
      if (!o.contains("needs") || unlocked(s.now.value("meta", json::object()), o["needs"])) pool.push_back(o);
    for (int k = s.cfg.value("choose", 3); k > 0 && !pool.empty(); k--) { // by weight, each once
      double sum = 0;
      for (auto& o : pool) sum += o.value("weight", 1.0);
      double at = unit(r) * sum;
      size_t i = 0;
      while (i + 1 < pool.size() && (at -= pool[i].value("weight", 1.0)) >= 0) i++;
      offers.push_back(pool[i]), pool.erase(pool.begin() + i);
    }
  }
  if (offers.empty()) return;
  std::vector<Ui::MenuItem> items;
  for (auto& o : offers) items.push_back(Ui::MenuItem{o.value("text", o.value("id", "?"))});
  s.now["offered"].push_back(offers);
  Ui::open(g, {"PICK ONE", "", items, 1, 0,
               [offers](Game& g, int i) {
                 const json& o = offers[i];
                 Ui::close(g), Ui::act(g, o.value("do", json()));
                 if (g.run) g.run->now["picks"].push_back(o.value("id", ""));
                 g.happened("run_pick", o.value("id", ""));
               },
               [offers](Game& g, std::string& why) {
                 std::string aim = Ach::aim(g);
                 int best = 0;
                 for (int i = 0; i < (int)offers.size(); i++)
                   if (aim == "/ev/run_pick/" + offers[i].value("id", "")) { best = i; break; }
                   else if (offers[i].value("bot", 0) > offers[best].value("bot", 0)) best = i;
                 return why = "pick " + offers[best].value("text", "") + " (1 of " + std::to_string(offers.size()) + ")", best;
               }});
}

void Run::tick(Game& g, float dt) {
  if (!g.run || g.state != "play") return;
  RunState& s = *g.run;
  s.time += dt;
  int fl = s.now.value("floor", 1), floors = s.cfg.value("floors", 3);
  if (!s.told) {
    s.told = true, g.happened("floor", std::to_string(fl));
    if (g.hud_t <= 0) g.hud = "FLOOR " + std::to_string(fl) + " OF " + std::to_string(floors), g.hud_t = 2.0f;
  }
  glm::vec2 me(g.player.position.x, g.player.position.z);
  for (int i = 0; i < (int)s.rooms.size(); i++) {
    RunState::Room& r = s.rooms[i];
    if (!(glm::all(glm::greaterThan(me, r.lo + 0.6f)) && glm::all(glm::lessThan(me, r.hi - 0.6f)))) continue;
    if (!r.seen) r.seen = true, g.happened("run_room", r.kind);
    s.in = i;
    if (r.kind == "treasure" && !r.given && (!g.ui || g.ui->panels.empty())) r.given = true, offer(g, i);
  }
  int best = -1; // the auto-player's errand: the nearest treasure room not opened (one it cannot reach in 30 s is left)
  for (int i = 0; i < (int)s.rooms.size(); i++)
    if (s.rooms[i].kind == "treasure" && !s.rooms[i].given && !s.skip.count(i) && (best < 0 || glm::distance(centre(s.rooms[i]), me) < glm::distance(centre(s.rooms[best]), me))) best = i;
  if (best != s.target) s.target = best, s.aim_t = 0;
  else if (best >= 0 && g.ai && (s.aim_t += dt) > 30.0f) s.skip.insert(best), s.target = -1;
}

glm::vec3 Run::aim(Game& g, glm::vec3 goal) {
  if (!g.run || g.run->target < 0) return goal;
  glm::vec2 c = centre(g.run->rooms[g.run->target]);
  return {c.x, goal.y, c.y};
}

void Run::plan(const Game& g, std::string& goal, std::string& how) {
  if (!g.run) return;
  const RunState& s = *g.run;
  std::string at = "floor " + std::to_string(s.now.value("floor", 1)) + " of " + std::to_string(s.cfg.value("floors", 3)) + " (run " + std::to_string(s.now.value("run", 0) + 1) + ")";
  goal = "clear " + at;
  if (s.target >= 0) {
    glm::vec2 d = centre(s.rooms[s.target]) - glm::vec2(g.player.position.x, g.player.position.z);
    how = "walk to the treasure room " + std::to_string((int)glm::length(d)) + " m away to pick 1 of " + std::to_string(s.cfg.value("choose", 3)) + " rewards, then take the stairs";
  }
  how = at + ": " + how; // said even when an achievement leads the line
}

// the run is over (won or died): what lasts is counted and kept, and the next run's first floor shows the summary
static json over(Game& g, bool won) {
  RunState& s = *g.run;
  std::string key = key_of(g.rec);
  json meta = meta_of(key), fresh = json::array();
  int fl = s.now.value("floor", 1), k = kills(g);
  meta["runs"] = meta.value("runs", 0) + 1, meta["wins"] = meta.value("wins", 0) + (won ? 1 : 0), meta["best"] = std::max(meta.value("best", 0), fl);
  meta["kills"] = meta.value("kills", 0) + k;
  if (!meta["unlocks"].is_array()) meta["unlocks"] = json::array();
  for (auto& u : s.cfg.value("unlocks", json::array())) {
    std::string id = u.value("id", "");
    bool met = !id.empty() && !unlocked(meta, id);
    json after = u.value("after", json::object());
    for (auto& [stat, n] : after.items()) met = met && meta.value(stat, 0) >= n.get<int>();
    if (met) meta["unlocks"].push_back(id), fresh.push_back(u.value("text", id)), g.happened("run_unlock", id);
  }
  json p = read_json(user_file("levels.json")); // once a run, a small file (as checkpoints_and_saves writes it)
  if (!p.is_object()) p = json::object();
  if (!p["#runs"].is_object()) p["#runs"] = json::object();
  p["#runs"][key] = meta;
  write_atomic(user_file("levels.json"), p.dump(1));
  g.happened("run_over", won ? "won" : "died");
  json r = g.rec;
  r["run"]["now"] = {{"run", meta["runs"]},
                     {"summary", {{"won", won}, {"floor", fl}, {"floors", s.cfg.value("floors", 3)}, {"kills", k}, {"time", s.time}, {"rooms", seen(s)},
                                  {"picks", s.now.value("picks", json::array()).size()}, {"seed", s.now.value("seed", (uint64_t)0)}, {"new", fresh}}}};
  return r;
}

json Run::next(Game& g) {
  RunState& s = *g.run;
  if (s.now.value("floor", 1) >= s.cfg.value("floors", 3)) return over(g, true);
  json r = g.rec, &now = r["run"]["now"];
  now = s.now, now["kills"] = kills(g), now["time"] = s.time, now["seen"] = seen(s), now["floor"] = now.value("floor", 1) + 1;
  now["parts"] = Progress::parts_now(g, s.cfg.value("not_carried", json::array()).get<std::set<std::string>>());
  now.erase("rooms");
  if (g.arena) now["max_hp"] = g.arena->life.max_hp, now["fx"] = json::parse(g.arena->life.fx.save().dump());
  if (g.ui) now["vars"] = g.ui->vars;
  return r;
}

bool Run::died(Game& g) {
  if (!g.run || !Failure::terminal(g.rec)) return false;
  if (g._want.is_null()) g._want = over(g, false); // permadeath: loaded at the next step behind the loading screen
  return true;
}

json Run::achievements(const json& rec, json list) {
  if (!rec.is_object() || !rec.contains("run") || !rec["run"].is_object() || !list.is_array()) return list;
  for (auto& a : file().value("achievements", json::array())) list.push_back(a);
  return list;
}

// ui actions a run's offers and unlocks use, and the values a record's widgets can show
static bool registered = [] {
  Ui::verb("heal", [](Game& g, const std::vector<std::string>& w) {
    if (g.arena) g.arena->life.hp = std::min(g.arena->life.max_hp, g.arena->life.hp + (w.size() > 1 ? atoi(w[1].c_str()) : 1));
  });
  Ui::verb("max_health", [](Game& g, const std::vector<std::string>& w) {
    int n = w.size() > 1 ? atoi(w[1].c_str()) : 1;
    if (g.arena) g.arena->life.max_hp += n, g.arena->life.hp += n;
  });
  Ui::verb("effect", [](Game& g, const std::vector<std::string>& w) {
    if (g.arena && w.size() > 1) g.arena->life.fx.apply(w.size() > 2 ? Json{{"kind", w[1]}, {"secs", atof(w[2].c_str())}} : Json(w[1]), "run");
  });
  Ui::source([](const Game& g, const std::string& name, double& v) {
    if (!g.run) return false;
    if (name == "floor") return v = g.run->now.value("floor", 1), true;
    if (name == "floors") return v = g.run->cfg.value("floors", 3), true;
    if (name == "run") return v = g.run->now.value("run", 0) + 1, true;
    return false;
  });
  return true;
}();
