// roguelike_run's --sim checks (run.h): the generator from a seed, a run carried floor to floor, permadeath, the summary,
// unlocks kept between runs, the same seed replaying the same run, the auto-player playing a run; --sim run_pic <out.png>
// puts a floor, the pick-one screen and the summary on screen.
#include "run.h"
#include "achievements.h"
#include "combat.h"
#include "game.h"
#include "library.h"
#include "pack.h"
#include "ps1.h"
#include "ui_kit.h"
#include <filesystem>
#include <stb_image_write.h>
using nlohmann::json;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
void tv_frame(Game& g, const Target& target, std::vector<uint8_t>& px); // sim_box.cpp

constexpr float DT = 1.0f / 60;

static json demo(const json& tmpl, const json& extra = json::object()) {
  json run = {{"floors", 2}, {"rooms", 4}, {"grow", 1}, {"seed", 7}, {"size", {10, 10}}, {"spawn", {{"kinds", {"zombie"}}, {"count", {1, 1}}, {"per_floor", 0}}},
              {"offers", {{{"id", "lucky"}, {"text", "LUCKY COIN"}, {"do", "give lucky_coin"}, {"weight", 3}, {"bot", 5}},
                          {{"id", "mend"}, {"text", "MEND 8 HEALTH"}, {"do", "heal 8"}, {"weight", 2}, {"bot", 2}},
                          {{"id", "vigour"}, {"text", "+4 MOST HEALTH"}, {"do", "max_health 4"}, {"weight", 2}, {"bot", 1}},
                          {{"id", "keen_edge"}, {"text", "KEEN EDGE 60 S"}, {"do", "effect strength 60"}, {"weight", 1}, {"needs", "keen_edge"}}}}};
  json r = {{"title", "RUN CHECK"}, {"prompt", "run check"}, {"genre", "Walking sim"}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]},
            {"combat", {{"health", 20}, {"hit", {{"damage", 6}, {"reach", 2.2}, {"every", 0.45}}}}},
            {"pack", {{"items", {{"lucky_coin", {{"called", "LUCKY COIN"}, {"shape", "coin"}}}}}}},
            {"ui", {{"hud", json::array({{{"kind", "label"}, {"label", "FLOOR"}, {"value", "floor"}, {"at", {4, -14}}}})}}}, {"run", run}};
  for (auto& [k, v] : extra.items()) r[k] = v;
  return r;
}

static void fresh_files() {
  std::error_code ec;
  std::filesystem::remove(user_file("levels.json"), ec), std::filesystem::remove(user_file("achievements.json"), ec);
}

static void open(Game& g, GodotRng& rng, const json& rec, bool ai, std::vector<std::string>* said = nullptr) {
  quiet(g, rng);
  if (said) g.happened = [said](const std::string& e, const std::string& w) { said->push_back(e + " " + w); };
  g.ready(), g.ai = ai;
  if (ai) Ach::on(g);
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, DT);
  if (!ai) g.menu_choose(0), step(g, DT);
}

static int has(const std::vector<std::string>& said, const std::string& e) { return (int)std::count(said.begin(), said.end(), e); }
static int fight_room_misses(const json& f) { // fight rooms with no creature inside them
  int miss = 0;
  for (auto& r : f["rooms"]) {
    if (r["kind"] != "fight") continue;
    float x0 = r["at"][0], z0 = r["at"][1], x1 = x0 + r["size"][0].get<float>(), z1 = z0 + r["size"][1].get<float>();
    bool any = false;
    for (auto& it : f["items"])
      if (it.value("kind", "") == "creature" && it["p"][0] > x0 && it["p"][0] < x1 && it["p"][2] > z0 && it["p"][2] < z1) any = true;
    miss += !any;
  }
  return miss;
}

// One whole run by the auto-player from fresh files: floor 1 (treasure room, a pick, the stairs), floor 2, then a death.
struct Played { json items1, items2, offered, next_items; bool plan_treasure = false, plan_floor = false, carried = false, deeper = false, picked = false; int hp2 = 0; };
static Played play_run(const json& rec, GodotRng& rng, std::vector<std::string>& said) {
  Played p;
  fresh_files();
  Game g;
  open(g, rng, rec, true, &said);
  p.items1 = g.rec["items"];
  for (int f = 0; f < 60 * 240 && !(g.run && g.run->now.value("floor", 1) == 2 && g.state == "play"); f++) {
    step(g, DT);
    std::string l = g.state == "play" ? g.plan() : "";
    p.plan_treasure |= l.find("walk to the treasure room") != std::string::npos, p.plan_floor |= l.find("floor 1 of 2 (run 1)") != std::string::npos;
  }
  if (!g.run || g.run->now.value("floor", 1) != 2) return p;
  p.items2 = g.rec["items"], p.offered = g.run->now.value("offered", json::array());
  p.carried = g.pack && g.pack->count("lucky_coin") == 1;
  for (int f = 0; f < 60 * 3; f++) step(g, DT); // achievements are looked at once a second
  p.deeper = g.ach && g.ach->earned.contains("run_deeper") && g.ach->earned["run_deeper"]["by"] == "bot";
  p.picked = g.ach && g.ach->earned.contains("run_pick");
  g.arena->life.hurt(999); // the run ends here
  for (int f = 0; f < 60 * 8 && g.run && g.run->now.value("run", 0) == 0; f++) step(g, DT);
  for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, DT);
  if (g.run) p.next_items = g.rec["items"], p.hp2 = g.arena ? g.arena->life.max_hp : 0;
  bool summary = g.ui && !g.ui->panels.empty() && g.ui->panels.back().title == "RUN OVER" && g.ui->panels.back().text.find("FLOOR 2 OF 2") != std::string::npos;
  bool fresh = g.run && g.run->now.value("run", 0) == 1 && g.run->now.value("floor", 0) == 1 && g.pack && g.pack->count("lucky_coin") == 0 && !g.run->now.contains("picks");
  json meta = read_json(user_file("levels.json"))["#runs"]["run check"];
  bool kept = meta.value("runs", 0) == 1 && meta.value("best", 0) == 2 && meta["unlocks"] == json{"second_wind", "keen_edge"};
  check(summary && fresh && kept && p.hp2 == 22 && has(said, "run_over died") == 1 && has(said, "run_unlock second_wind") == 1,
        fmt("run: a death ends the run (permadeath): run 2 starts on floor 1 with the RUN OVER summary (floor 2 of 2), nothing of run 1 (lucky coin %d, picks gone %d); runs %d, best %d, "
            "unlocks %s kept in levels.json; second wind's start gives 22 most health (%d)",
            g.pack ? g.pack->count("lucky_coin") : -1, (int)fresh, meta.value("runs", 0), meta.value("best", 0), meta.value("unlocks", json()).dump().c_str(), p.hp2));
  for (int f = 0; f < 60 && g.ui && !g.ui->panels.empty(); f++) step(g, DT);
  json u = g.run->now["meta"].value("unlocks", json::array()); // run 2's treasure rooms may offer keen edge now
  check(std::find(u.begin(), u.end(), json("keen_edge")) != u.end() && g.ui && g.ui->panels.empty(), "run: the auto-player closes the summary (NEW RUN) and plays on; run 2 knows keen edge is unlocked");
  g.free_all();
  return p;
}

void run_checks(const json& tmpl) {
  GodotRng rng(11);
  Json lib = Lib::read(Lib::PROMPTS, Json::object());
  { // any death ends the run, not only a combat one: a fall out of the world
    fresh_files();
    std::vector<std::string> said;
    Game g;
    open(g, rng, demo(tmpl), false, &said);
    g.player.position.y = -60, g.player.velocity = glm::vec3(0);
    for (int f = 0; f < 60 * 3 && has(said, "run_over died") == 0; f++) step(g, DT);
    check(has(said, "run_over died") == 1, fmt("run: a fall out of the world ends the run too (run_over died %d)", has(said, "run_over died")));
    g.free_all();
    fresh_files();
  }
  { // a boss by the last floor's stairs (Run::floor with "boss"); none before it
    json rec = demo(tmpl);
    rec["run"]["boss"] = "slime_king";
    json c = Run::config(rec);
    auto bosses = [&](int n) { int k = 0; json f = Run::floor(c, 7, n); for (auto& it : f["items"]) k += it.value("creature", "") == "slime_king"; return k; }; // kept: a range-for over a temporary's part dangles
    check(bosses(2) == 1 && bosses(1) == 0, fmt("run: \"boss\" puts one of that kind by the last floor's stairs (%d), none on floor 1 (%d)", bosses(2), bosses(1)));
  }
  { // off: no "run" changes nothing
    int same = 0, all = 0;
    Json games = lib.value("game", Json::object()); // kept: a range-for over a temporary's items() dangles
    for (auto& [k, r] : games.items()) {
      json j = json::parse(r.dump());
      all++, same += Run::fill(j) == j;
    }
    json plain = demo(tmpl);
    plain.erase("run");
    Game g;
    open(g, rng, plain, false);
    check(same == all && !g.run, fmt("run: off without \"run\" (fill leaves all %d library games as they are, nothing on)", all));
    g.free_all();
  }
  { // the generator: rooms from a seed, joined by door gaps, stairs in the farthest room, a treasure room, creatures in fight rooms
    json cfg = Run::config(demo(tmpl));
    json a = Run::floor(cfg, 1234, 1), b = Run::floor(cfg, 1234, 1), c = Run::floor(cfg, 1235, 1), d = Run::floor(cfg, 1234, 2);
    int deepest = 0, treasure = 0, exit_depth = -1;
    for (auto& r : a["rooms"]) {
      deepest = std::max(deepest, r["depth"].get<int>()), treasure += r["kind"] == "treasure";
      if (r["kind"] == "exit") exit_depth = r["depth"];
    }
    check(a == b && a != c && a["rooms"].size() == 4 && d["rooms"].size() == 5 && exit_depth == deepest && treasure == 1 && fight_room_misses(a) == 0 && a["items"].size() > 20,
          fmt("run: a floor from a seed: the same seed gives the same floor, the next seed another; 4 rooms (5 on floor 2), stairs in the farthest (depth %d), 1 treasure room, every fight room has its creature (%zu items)",
              exit_depth, a["items"].size()));
    json td = Run::fill(demo(tmpl, {{"top_down", json::object()}}));
    check(td["top_down"]["rooms"].size() == 4 && td["top_down"]["rooms"][1]["size"] == json{10, 10}, "run: with \"top_down\" the floor's rooms are its camera rooms");
  }
  { // the human: walking into the treasure room opens PICK ONE with three offers; Enter takes one
    fresh_files();
    Game g;
    std::vector<std::string> said;
    open(g, rng, demo(tmpl), false, &said);
    int t = -1;
    for (int i = 0; i < (int)g.run->rooms.size(); i++)
      if (g.run->rooms[i].kind == "treasure") t = i;
    glm::vec2 c = (g.run->rooms[t].lo + g.run->rooms[t].hi) * 0.5f;
    g.player.position = glm::vec3(c.x, 0.1f, c.y);
    for (int f = 0; f < 5; f++) step(g, DT);
    bool opened = g.ui && !g.ui->panels.empty() && g.ui->panels.back().title == "PICK ONE" && g.ui->panels.back().items.size() == 3;
    std::string first = opened ? g.ui->panels.back().items[0].text : "";
    g.accept = true, step(g, DT);
    check(opened && g.ui->panels.empty() && g.run->now["picks"].size() == 1 && has(said, "run_room treasure") == 1 && std::count_if(said.begin(), said.end(), [](auto& s) { return s.rfind("run_pick", 0) == 0; }) == 1,
          "run: walking into the treasure room offers 3 (\"" + first + "\" first; keen edge not yet unlocked), Enter takes one");
    g.free_all();
  }
  { // the last floor's stairs win the run: RUN WON over the next run's first floor, a win kept
    fresh_files();
    Game g;
    std::vector<std::string> said;
    json one = demo(tmpl);
    one["run"]["floors"] = 1;
    open(g, rng, one, false, &said);
    g.player.position = v3(g.rec["goal"]) + glm::vec3(0, 0.1f, 0);
    for (int f = 0; f < 60 * 6 && g.run && g.run->now.value("run", 0) == 0; f++) step(g, DT);
    for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, DT);
    bool won = g.run && g.ui && !g.ui->panels.empty() && g.ui->panels.back().title == "RUN WON" && has(said, "run_over won") == 1;
    check(won && read_json(user_file("levels.json"))["#runs"]["run check"].value("wins", 0) == 1 && g.state == "play",
          "run: the last floor's stairs win the run: the next run starts at once with RUN WON over it, the win kept between runs");
    g.free_all();
  }
  { // the auto-player plays a run; the same seed replays it exactly; the next run is another
    std::vector<std::string> said1, said2;
    Played a = play_run(demo(tmpl), rng, said1), b = play_run(demo(tmpl), rng, said2);
    check(!a.items2.is_null() && a.plan_treasure && a.plan_floor && a.carried && a.deeper && a.picked && has(said1, "floor 2") == 1,
          fmt("run: the auto-player goes to the treasure room and picks (its plan says so: %d %d), takes the stairs to floor 2 carrying the lucky coin (%d), earns Deeper and One of Three (%d %d)",
              a.plan_treasure, a.plan_floor, a.carried, a.deeper, a.picked));
    check(!a.items2.is_null() && a.items1 == b.items1 && a.items2 == b.items2 && a.offered == b.offered && a.next_items == b.next_items && a.next_items != a.items1,
          fmt("run: the same seed replays the same run (floor 1, floor 2, the offers %s, run 2's floor: all equal), run 2 is another floor", a.offered.dump().substr(0, 60).c_str()));
  }
}

int run_pic(const json& tmpl, const std::string& out) {
  GodotRng rng(5);
  fresh_files();
  Game g;
  open(g, rng, demo(tmpl, {{"top_down", {{"dist", 16}}}}), false);
  Target t = target_create(276, 191);
  std::vector<uint8_t> px(276 * 191 * 4);
  auto shot = [&](const std::string& name) {
    tv_frame(g, t, px);
    for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
    stbi_flip_vertically_on_write(1);
    stbi_write_png(name.c_str(), 276, 191, 4, px.data(), 276 * 4);
  };
  for (int f = 0; f < 60; f++) step(g, DT);
  shot(out);
  int tr = 0;
  for (int i = 0; i < (int)g.run->rooms.size(); i++)
    if (g.run->rooms[i].kind == "treasure") tr = i;
  glm::vec2 c = (g.run->rooms[tr].lo + g.run->rooms[tr].hi) * 0.5f;
  g.player.position = glm::vec3(c.x, 0.1f, c.y + 2);
  for (int f = 0; f < 60; f++) step(g, DT);
  std::string stem = out.substr(0, out.size() - 4);
  shot(stem + "_pick.png");
  g.accept = true, step(g, DT);
  g.arena->life.hurt(999);
  for (int f = 0; f < 60 * 8 && g.run->now.value("run", 0) == 0; f++) step(g, DT);
  for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, DT);
  for (int f = 0; f < 40; f++) step(g, DT); // the loading screen's fade gone
  shot(stem + "_summary.png");
  printf("%s: %zu rooms, run %d floor %d, panels %zu\n", out.c_str(), g.run->rooms.size(), g.run->now.value("run", 0), g.run->now.value("floor", 0), g.ui ? g.ui->panels.size() : 0);
  g.free_all();
  return 0;
}
