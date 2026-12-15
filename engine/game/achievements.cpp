#include "achievements.h"
#include "battle.h"
#include "board.h"
#include "shot.h"
#include "sport.h"
#include "snap.h"
#include "factory.h"
#include "platformer.h"
#include "scroll.h"
#include "cams.h"
#include "stealth.h"
#include "adventure.h"
#include "stalker.h"
#include "versus.h"
#include "game.h"
#include "library.h"
#include "sandbox.h"
#include "combat.h"
#include "ui_kit.h"
#include "charbuild.h"
#include "economy.h"
#include "loot.h"
#include "run.h"
#include "seats.h"
#include "squad.h"
#include "life.h"
#include "roads.h"
#include "build.h"
#include "standin.h"
#include "traverse.h"
#include "sections.h"
#include <SDL3/SDL_scancode.h>
#include <array>
#include <filesystem>
#include <set>
using nlohmann::json;

static std::string key_of(const json& r) {
  return r.is_object() ? r.value("achievement_campaign", r.value("prompt", r.value("title", ""))) : "";
}

static json base_list(const json& rec) {
  if (rec.is_object() && rec.contains("achievements")) return Sections::achievements(rec, rec["achievements"]); // sections.h: one per section (none without "sections")
  json g = read_json(Lib::path_of(Lib::_at("res://library/genres.json", false))); // straight from disk: the build thread may hold Lib's cache
  std::string genre = rec.is_object() ? rec.value("genre", "Walking sim") : "";
  if (g.is_object())
    for (auto& b : g.value("bases", json::array()))
      if (b.value("genre", "") == genre) return trav_achievements(rec, Sections::achievements(rec, standin_achievements(rec, Build::achievements(rec, Versus::achievements(rec, Roads::achievements(rec, Life::achievements(rec, cams_achievements(rec, scroll_achievements(rec, squad_achievements(rec, stalker_achievements(rec, adventure_achievements(rec, stealth_achievements(rec, Run::achievements(rec, Loot::achievements(rec, seat_achievements(rec, plat_achievements(rec, Board::achievements(rec, Sport::achievements(rec, Shot::achievements(rec, b.value("achievements", json::array()))))))))))))))))))))); // traverse.h's moves; sections.h; standin.h's per key; board, sport, shot; + the platformer moves' (platformer.h), the seats' (seats.h), loot finds (loot.h), a run's (run.h), the squad's (squad.h), a scrolled stage's (scroll.h), the cameras' (cams.h), stealth, adventure, stalker, life (life.h), roads (roads.h), the bout's (versus.h), the builder's (build.h)
  return json::array();
}

json Ach::list(const json& rec) {
  json list = base_list(rec);
  const auto panel = rec.find("achievement_list");
  if (panel == rec.end() || !panel->is_object()) return list;
  const auto goals = panel->find("goals");
  if (goals == panel->end() || !goals->is_array()) return list;
  if (!list.is_array()) list = json::array();
  json ordered = json::array();
  std::set<std::string> ids;
  const auto add = [&](const json& goal) {
    if (!goal.is_object()) return;
    const auto id = goal.value("id", "");
    if (!id.empty() && ids.insert(id).second) ordered.push_back(goal);
  };
  for (const auto& goal : *goals) add(goal);
  if (panel->value("include_base", true))
    for (const auto& goal : list) add(goal);
  return ordered;
}

bool Ach::achievable(const json& rec) {
  json l = list(rec);
  if (!l.is_array() || l.empty()) return false; // a game with no achievements has nothing to prove
  for (auto& e : l)
    if (!e.contains("proven")) return false;
  return true;
}

std::string Ach::aim(const Game& g) { return g.ach && g.ach->goal.is_object() ? g.ach->goal.value("at", "") : ""; }

static void save(AchState& a) {
  if (a.key.empty() || !a.dirty) return;
  json all = read_json(user_file("achievements.json"));
  if (!all.is_object()) all = json::object();
  all[a.key] = {{"earned", a.earned}, {"tally", a.tally}};
  write_atomic(user_file("achievements.json"), all.dump(1));
  a.dirty = false;
}

// The record changed (or this is the first look): the old prompt's progress saved, the new one's list and progress read.
static void sync(Game& g) {
  AchState& a = *g.ach;
  std::string k = key_of(g.rec);
  if (k == a.key && !a.list.is_null()) return;
  save(a);
  a.key = k, a.list = Ach::list(g.rec), a.earned = json::object(), a.tally = json::object();
  json all = read_json(user_file("achievements.json"));
  if (all.is_object() && all.contains(k) && all[k].is_object()) a.earned = all[k].value("earned", a.earned), a.tally = all[k].value("tally", a.tally);
}

void Ach::on(Game& g) {
  g.ach = std::make_shared<AchState>();
  hear(g);
}

void Ach::hear(Game& g) {
  if (!g.ach) return;
  g.ach->list = nullptr; // refresh the selected goals on record load, including another configuration of the same title
  g.happened.add("achievements", [&g](const std::string& e, const std::string& w) {
    sync(g);
    json& n = g.ach->tally[e][w];
    n = n.is_number() ? n.get<int>() + 1 : 1;
    g.ach->dirty = true;
  });
}

static double have(const json& view, const json& e) {
  std::string at = e.value("at", "");
  json x;
  try {
    if (!at.empty() && view.contains(json::json_pointer(at))) x = view[json::json_pointer(at)];
  } catch (const json::exception&) { // not a JSON pointer: never earned
  }
  if (x.is_number()) return x.get<double>();
  if (!x.is_object()) return 0;
  if (e.value("distinct", false)) return (double)x.size();
  double s = 0;
  for (auto& [k, v] : x.items()) s += v.is_number() ? v.get<double>() : 0;
  return s;
}

static json achievement_view(Game& g) {
  const auto& a = *g.ach;
  json view = g.box ? json::parse(g.box->stats.dump()) : g.arena ? json::parse(g.arena->stats.dump()) : json::object(); // the arena: killed, hurt, deaths, got
  view["ev"] = a.tally, view["discoveries"] = g.discoveries, view["wins"] = g.wins;
  view["level"] = g.box ? g.box->life.level() : g.cb ? g.cb->life(g).level() : 0, view["slept"] = g.box ? g.box->life.slept : 0;
  Ui::ach_view(g, view); // ui_kit.cpp: "/vars/<name>", "/money"
  Snap::ach_view(g, view), Factory::ach_view(g, view); // snap.h, factory.h: "/snap/pieces", "/factory/..."
  Econ::ach_view(g, view); // economy.h: "/econ/<r>", "/rate/<r>", "/own/<p>", ...
  if (!g.box && g.has_gen && !g.gen.spec["biomes"].empty()) { // the walking sim's starting woods count (game.cpp reports only a change of biome)
    std::string here = g.gen.spec["biomes"][g.gen.ground(g.player.position.x, g.player.position.z).first].value("name", "");
    json& b = view["ev"]["biome"];
    if (!here.empty() && !b.contains(here)) b[here] = 1;
  }
  return view;
}

bool Ach::has_list(const Game& g) {
  const auto spec = g.rec.find("achievement_list");
  return g.ach && spec != g.rec.end() && spec->is_object();
}

bool Ach::showing_list(const Game& g) {
  return has_list(g) && g.ui && !g.ui->panels.empty() && g.ui->panels.back().title == "ACHIEVEMENTS";
}

static void achievement_rows(Game& g, UiPanel& panel) {
  const auto& a = *g.ach;
  const json view = achievement_view(g);
  size_t earned = 0;
  panel.items.clear();
  for (const auto& goal : a.list) {
    if (!goal.is_object()) continue;
    const auto id = goal.value("id", "");
    const bool done = a.earned.contains(id);
    earned += done;
    if (goal.value("hidden", false) && !done) {
      panel.items.push_back({"HIDDEN GOAL", "LOCKED"});
      panel.items.back().on = false;
      continue;
    }
    const double target = goal.value("n", 1.0);
    const std::string status = done ? "EARNED" : Ui::num(std::clamp(have(view, goal), 0.0, std::max(0.0, target))) + "/" + Ui::num(target);
    panel.items.push_back({goal.value("name", id), status});
    panel.items.back().on = false;
  }
  panel.text = std::to_string(earned) + " OF " + std::to_string(panel.items.size()) + " EARNED";
  panel.items.push_back({"CLOSE"});
  panel.sel = std::clamp(panel.sel, 0, static_cast<int>(panel.items.size()) - 1);
}

void Ach::list_key(Game& g) {
  if (!has_list(g)) return;
  const bool held = !g.ai && !g.typing && !g.pause_on && g.held("achievement_list");
  const bool was = g.flag("achievement_list_key");
  g.set_flag("achievement_list_key", held);
  if (!held || was) return;
  if (showing_list(g)) return Ui::close(g);
  if ((g.ui && !g.ui->panels.empty()) || (g.box && g.box->open)) return;
  sync(g);
  UiPanel panel;
  panel.title = "ACHIEVEMENTS";
  achievement_rows(g, panel);
  panel.pick = [](Game& g, int i) {
    if (i + 1 == static_cast<int>(g.ui->panels.back().items.size())) Ui::close(g);
  };
  panel.bot = [](Game& g, std::string& why) {
    why = "close the achievements list";
    return static_cast<int>(g.ui->panels.back().items.size()) - 1;
  };
  panel.refresh = [earned = g.ach->earned.size()](Game& g, UiPanel& p) mutable {
    if (g.ach->earned.size() == earned) return;
    earned = g.ach->earned.size();
    achievement_rows(g, p);
  };
  Ui::open(g, std::move(panel));
}

void Ach::tick(Game& g, float delta) {
  if (g.ach && !g.ach->toasts.empty()) {
    auto& a = *g.ach;
    if (!g.rec.value("achievement_toast", false)) {
      a.toasts.clear();
      a.toast_left = 0;
    } else if (!g.pause_on && !g.load_visible && (g.state == "play" || g.state == "win")) {
      a.toast_left -= delta;
      if (a.toast_left <= 0) {
        a.toasts.pop_front();
        a.toast_left = a.toasts.empty() ? 0.f : 3.25f;
      }
    }
  }
  if (!g.ach || g.state != "play" || Battle::has_pending_actions(g) || (g.ach->t += delta) < 1.0) return;
  AchState& a = *g.ach;
  a.t = 0;
  sync(g);
  const json view = achievement_view(g);
  g.ach_goal = g.ach_plan = "", g.ach_have = 0, a.goal = nullptr;
  bool told = false; // one a second, so each is read
  for (auto& e : a.list) {
    std::string id = e.value("id", ""), name = e.value("name", id);
    if (a.earned.contains(id)) continue;
    double n = e.value("n", 1.0), h = have(view, e);
    if (h >= n && !told) {
      told = true, a.earned[id] = {{"by", g.ai ? "bot" : "human"}}, a.dirty = true;
      g.happened("achievement", name);
      if (g.rec.value("achievement_toast", false)) {
        if (a.toasts.empty()) a.toast_left = 3.25f;
        a.toasts.push_back(name);
      } else if (g.box) g.box->tell("ACHIEVEMENT: " + to_upper(name), 4.0f);
      else g.hud = "ACHIEVEMENT: " + to_upper(name), g.hud_t = 4.0f;
    } else if (h < n && g.ach_goal.empty())
      g.ach_goal = "Goal: " + name + " " + std::to_string((int)std::min(h, n)) + "/" + std::to_string((int)n), g.ach_plan = e.value("plan", ""), g.ach_have = h, a.goal = e;
  }
  save(a);
}

// ---------- --sim checks ----------
void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);

void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);

static void achievement_panel_checks() {
  json record = {{"title", "ACHIEVEMENT PANEL CHECK"}, {"prompt", "achievement panel check"}, {"genre", "Walking sim"},
                 {"start", {0, 0.1, 0}}, {"goal", {0, 0.1, -10}}, {"mover", json::object()},
                 {"items", {{{"p", {0, -0.25, 0}}, {"s", {30, 0.5, 30}}, {"c", "#556655"}}}},
                 {"ui", {{"hud", {{{"kind", "timer"}, {"down", 300}}}}}},
                 {"achievement_list", {{"include_base", false}, {"goals", {
                   {{"id", "find_logs"}, {"name", "Find Two Logs"}, {"at", "/ev/use/log"}, {"n", 2}},
                   {{"id", "secret"}, {"name", "A Secret"}, {"at", "/ev/secret"}, {"hidden", true}},
                 }}}}};
  GodotRng rng(16);
  const auto open = [&](Game& g, const json& rec) {
    quiet(g, rng);
    g.ready();
    Ach::on(g);
    g.ai = false;
    g.load_record(Game::prepare(rec));
    for (int f = 0; f < 900 && g.state == "loading"; ++f) step(g, 1.0f / 60);
    if (g.state == "title") g.menu_choose(0);
  };
  Game g;
  open(g, record);
  g.happened("use", "log");
  std::array<uint8_t, SDL_SCANCODE_COUNT> keys{};
  g.keys = keys.data();
  int key = g.key("achievement_list");
  keys[key] = 1;
  step(g, 1.0f / 60);
  keys[key] = 0;
  bool shown = Ach::showing_list(g) && g.ui->panels.back().items.at(0).right == "1/2" &&
               g.ui->panels.back().items.at(1).text == "HIDDEN GOAL";
  const double time = g.ui->clock;
  for (int f = 0; f < 20; ++f) step(g, 1.0f / 60);
  check(shown && g.ui->clock == time && Ui::wants_mouse(g),
        "achievement list: the normal binding opens saved goals, displays partial progress, hides secret names and holds the timer");

  g.happened("use", "log");
  Ach::tick(g, 1);
  step(g, 1.0f / 60);
  const bool earned = Ach::showing_list(g) && g.ui->panels.back().items.at(0).right == "EARNED";
  g.set_ai(true);
  for (int f = 0; f < 45 && Ach::showing_list(g); ++f) step(g, 1.0f / 60);
  check(earned && !Ach::showing_list(g), "achievement list: earning a goal refreshes the list and the auto-player closes it");
  g.free_all();

  record["achievement_list"] = false;
  Game off;
  open(off, record);
  const bool unavailable = !Ach::has_list(off);
  Ach::tick(off, 1.0f);
  check(unavailable && off.ach->earned.contains("find_logs"),
        "achievement list: removing the overlay preserves saved unlock data");
  off.free_all();
}

void achievement_checks() {
  std::filesystem::remove(user_file("achievements.json")); // the sim's scratch library, never the real one
  std::vector<std::string> said;
  json list = json::array({{{"id", "pick"}, {"name", "Hard Metal"}, {"at", "/crafted/iron_pick"}, {"plan", "dig for iron, smelt it, make the pick"}},
                           {{"id", "coins"}, {"name", "Two Coins"}, {"at", "/ev/use/coin"}, {"n", 2}, {"plan", "pick up coins"}},
                           {{"id", "sights"}, {"name", "Three Sights"}, {"at", "/ev/see"}, {"distinct", true}, {"n", 3}, {"plan", "look around"}}});
  json rec = {{"title", "ACH CHECK"}, {"prompt", "achievement check"}, {"genre", "Block sandbox"}, {"achievements", list}};
  auto start = [&](Game& g) {
    g.rec = rec, g.state = "play", g.ai = true;
    g.box = std::make_shared<Sandbox>(); // never prepared: only its stats, life and tell are read
    g.box->game = &g;
    g.happened = [&](const std::string& e, const std::string& w) { if (e == "achievement") said.push_back(w); };
    Ach::on(g);
  };
  {
    Game g;
    start(g);
    Ach::tick(g, 1);
    bool goal = g.ach_goal == "Goal: Hard Metal 0/1" && g.ach_plan == "dig for iron, smelt it, make the pick" && g.ach_have == 0;
    g.box->stats["crafted"]["iron_pick"] = 1;
    for (int i = 0; i < 3; i++) Ach::tick(g, 1);
    check(goal && said.size() == 1 && said[0] == "Hard Metal" && g.ach->earned["pick"]["by"] == "bot" && g.ach_goal == "Goal: Two Coins 0/2",
          fmt("achievements: a set stat earns once (%zu told), by the bot; the goal moves on to \"%s\"", said.size(), g.ach_goal.c_str()));
    g.happened("use", "coin"), Ach::tick(g, 1);
    bool one = !g.ach->earned.contains("coins") && g.ach_have == 1;
    g.happened("use", "coin"), Ach::tick(g, 1);
    check(one && g.ach->earned.contains("coins") && said.size() == 2, fmt("achievements: an event tally counts (/ev/use/coin, %zu told)", said.size()));
    for (const char* s : {"oak", "oak", "oak", "stone"}) g.happened("see", s);
    Ach::tick(g, 1);
    bool two = !g.ach->earned.contains("sights") && g.ach_have == 2;
    g.happened("see", "pond"), Ach::tick(g, 1);
    check(two && g.ach->earned.contains("sights") && said.size() == 3, "achievements: distinct counts different things seen (4 sights of 2 kinds = 2, then 3)");
    g.box = nullptr;
  }
  {
    Game h;
    start(h);
    for (int i = 0; i < 3; i++) Ach::tick(h, 1);
    check(h.ach->earned.size() == 3 && said.size() == 3 && h.ach->tally["use"]["coin"] == 2 && h.ach_goal.empty(),
          fmt("achievements: saved and read back (%zu earned, none told again, coin tally %s)", h.ach->earned.size(), h.ach->tally["use"]["coin"].dump().c_str()));
    h.box = nullptr;
  }
  json base = {{"genre", "Block sandbox"}}, walk = {{"genre", "Walking sim"}};
  json proven = rec;
  for (auto& e : proven["achievements"]) e["proven"] = "check";
  check(Ach::list(rec).size() == 3 && Ach::list(base).size() == 19 && Ach::list(walk).size() == 6 && Ach::list(base)[0]["id"] == "splinters",
        fmt("achievements: a record's own list replaces its base's (3; bases %zu block sandbox, %zu walking sim)", Ach::list(base).size(), Ach::list(walk).size()));
  check(!Ach::achievable(rec) && !Ach::achievable(base) && Ach::achievable(proven), "achievements: not achievable until every entry is proven");
  try {
    achievement_panel_checks();
  } catch (const std::exception& e) {
    check(false, std::string("achievement list fixture: ") + e.what());
  }
  std::filesystem::remove(user_file("achievements.json"));
}
