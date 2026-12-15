// --sim checks for the base quest_mission_engine (quest.h): demo records in the scratch library, time stepped.
#include "achievements.h"
#include "combat.h"
#include "game.h"
#include "gl.h"
#include "library.h"
#include "log.h"
#include "pack.h"
#include "quest.h"
#include "progress.h"
#include "triggers.h"
#include "ui_kit.h"
#include <SDL3/SDL_scancode.h>
#include <algorithm>
#include <filesystem>
#include <functional>
#include <set>
#include <stb_image_write.h>
using nlohmann::json;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
void tv_frame(Game& g, const Target& target, std::vector<uint8_t>& px); // sim_box.cpp

static void shot(Game& g, const std::string& name) { // the TV picture, saved for looking at
  static Target t = target_create(276, 191);
  std::vector<uint8_t> px(276 * 191 * 4);
  tv_frame(g, t, px);
  for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
  std::string dir = ore_path("judging/bases/quest_mission_engine");
  std::error_code ec;
  std::filesystem::create_directories(dir, ec);
  stbi_flip_vertically_on_write(1);
  stbi_write_png((dir + "/" + name).c_str(), 276, 191, 4, px.data(), 276 * 4);
}

static json level(const std::string& key, const json& mover, const json& cam) {
  json floor = {{"p", {0, -0.25, 0}}, {"s", {60, 0.5, 60}}, {"c", "#556655"}};
  json mira = {{"glb", "res://assets/level/street_lamp/street_lamp.glb"}, {"p", {5, 0, -4}}};
  return {{"prompt", key}, {"title", to_upper(key)}, {"genre", "Walking sim"}, {"items", {floor, mira}}, {"start", {0, 0.1, 0}}, {"goal", {0, 0, 25}}, {"mover", mover}, {"cam", cam},
          {"combat", {{"health", 20}, {"hit", {{"damage", 5}, {"reach", 2.2}, {"every", 0.45}}}}}};
}

// The main demo: a main quest started by talking to someone, a place, an optional find, a fight, a choice that branches,
// a survive or a talk, rewards; then a side quest that needs it (a look). Its own achievement counts the quest.
static json demo(const std::string& key, const json& mover, const json& cam) {
  json r = level(key, mover, cam);
  json cellar = {{"id", "cellar"}, {"name", "THE CELLAR"}, {"main", true}, {"start", {{"talk", "mira"}, {"at", {4, 0, -4}}}},
                 {"reward", {{"money", 20}, {"items", {{"tonic", 1}}}, {"xp", 50}}},
                 {"stages", {{{"id", "down"}, {"text", "GO DOWN"}, {"objectives", {{{"text", "REACH THE CELLAR"}, {"enter", {0, 0, -14}}, {"r", 1.5}},
                                                                                    {{"text", "FIND THE COIN"}, {"optional", true}, {"enter", {-6, 0, -10}}, {"r", 1.5}}}},
                              {"do", {{{"spawn", "zombie"}, {"at", {0, 0.1, -20}}}, {{"spawn", "zombie"}, {"at", {3, 0.1, -21}}}}}},
                             {{"id", "clear"}, {"text", "CLEAR IT"}, {"time", 120}, {"objectives", {{{"text", "DEFEAT ZOMBIES"}, {"defeat", "zombie"}, {"n", 2}}}}},
                             {{"id", "key"}, {"choice", {{"text", "THE CELLAR KEY: KEEP IT?"}, {"options", {{{"id", "keep"}, {"text", "KEEP IT"}, {"next", "kept"}, {"bot", true}},
                                                                                                           {{"id", "give"}, {"text", "GIVE IT BACK"}, {"next", "given"}}}}}}},
                             {{"id", "kept"}, {"text", "HOLD ON"}, {"next", "done"}, {"objectives", {{{"text", "SURVIVE"}, {"survive", 2}}}}},
                             {{"id", "given"}, {"text", "BRING IT BACK"}, {"objectives", {{{"text", "TALK TO MIRA"}, {"talk", "mira"}, {"at", {4, 0, -4}}}}}}}}};
  json statue = {{"id", "statue"}, {"name", "THE STATUE"}, {"needs", {"cellar"}},
                 {"stages", {{{"text", "SEE IT"}, {"objectives", {{{"text", "LOOK AT THE STATUE"}, {"look", {-8, 1.6, 0}}, {"within", 15}, {"range", 12}, {"hold", 0.3}}}}}}}};
  r["quests"] = {cellar, statue};
  r["pack"] = {{"items", {{"tonic", {{"called", "TONIC"}, {"shape", "heart"}}}}}};
  r["ui"] = {{"vars", {{"xp", 0}}}};
  r["achievements"] = {{{"id", "cellar"}, {"name", "Cellar Cleared"}, {"at", "/ev/quest/cellar"}, {"plan", "finish the cellar quest"}}};
  return r;
}

void quest_checks(const json& tmpl) {
  const json &mover = tmpl["mover"], &cam = tmpl["cam"];
  Json lib = Lib::read(Lib::PROMPTS, Json::object()), was = lib;
  json recs = {{"quest check", demo("quest check", mover, cam)}};
  { // failing: a failing objective, a stage's time limit (then a retry), a quest a trigger rule starts
    json r = level("quest fail", mover, cam);
    r["quests"] = {{{"id", "dare"}, {"name", "THE DARE"}, {"stages", {{{"objectives", {{{"text", "REACH THE TOWER"}, {"enter", {10, 0, 10}}}, {{"text", "KEEP OFF THE ROSES"}, {"fail", true}, {"enter", {6, 0, 0}}, {"r", 1.5}}}}}}}},
                   {{"id", "hurry"}, {"name", "HURRY"}, {"retry", true}, {"stages", {{{"time", 1}, {"objectives", {{{"text", "REACH THE FAR WALL"}, {"enter", {-20, 0, -20}}}}}}}}},
                   {{"id", "late"}, {"name", "LATE"}, {"start", {{"flag", "never"}}}, {"stages", {{{"objectives", {{{"text", "WAIT"}, {"survive", 60}}}}}}}}};
    r["triggers"] = {{{"when", {{"timer", 0.1}}}, {"do", {{{"quest", "late"}}}}}};
    recs["quest fail"] = r;
  }
  { // a mission: briefing, an objective, an optional secret, the results screen and its grade, then the level is won
    json r = level("quest mission", mover, cam);
    r["quests"] = {{{"id", "op"}, {"name", "OPERATION LANTERN"}, {"main", true}, {"do", {{{"win", true}}}},
                    {"mission", {{"briefing", "GET TO THE EXTRACTION POINT."}, {"secrets", {"s1"}}, {"grade", {{{"grade", "S"}, {"time", 30}, {"hurt", 0}, {"secrets", 1}}, {{"grade", "A"}, {"time", 60}}}}, {"else", "C"}}},
                    {"stages", {{{"objectives", {{{"text", "REACH THE EXTRACTION"}, {"enter", {0, 0, -8}}}, {{"text", "FIND THE SECRET"}, {"optional", true}, {"flag", "s1"}, {"at", {-4, 0, -4}}}}}}}}}};
    r["triggers"] = {{{"when", {{"enter", {-4, 0, -4}}, {"r", 1}}}, {"do", {{{"set", "s1"}}}}}};
    r["autosave"] = {{"events", {{"mission_return", {"op"}}}}};
    recs["quest mission"] = r;
    r["prompt"] = "quest milestone";
    r["autosave"]["events"] = {{"quest", {"op"}}};
    recs["quest milestone"] = r;
  }
  for (auto& [k, r] : recs.items()) lib["game"][k] = Json::parse(r.dump());
  Lib::write(Lib::PROMPTS, lib);
  std::error_code ec;
  std::filesystem::remove(user_file("levels.json"), ec), std::filesystem::remove(user_file("achievements.json"), ec);
  GodotRng rng(5);
  std::vector<std::pair<std::string, std::string>> said;
  static uint8_t keys[SDL_SCANCODE_COUNT];
  std::fill(std::begin(keys), std::end(keys), 0);
  auto open = [&](Game& g, const std::string& key, bool ai) {
    quiet(g, rng);
    g.happened = [&](const std::string& e, const std::string& w) { said.push_back({e, w}); };
    g.ready();
    g.ai = ai, g.keys = keys;
    if (ai) Ach::on(g);
    g.load_record(Game::prepare(recs[key]));
    for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, 1.0f / 60);
    if (!ai) g.menu_choose(0), step(g, 1.0f / 60);
  };
  auto heard = [&](const std::string& e, const std::string& w) { return std::find(said.begin(), said.end(), std::pair{e, w}) != said.end(); };
  auto at = [&](Game& g, glm::vec3 p) { g.player.position = p, g.player.velocity = glm::vec3(0); for (int f = 0; f < 3; f++) step(g, 1.0f / 60); };
  auto until = [&](Game& g, const std::function<bool()>& done, int most) { for (int f = 0; f < most && !done(); f++) step(g, 1.0f / 60); };
  auto S = [](const Game& g, const char* id) { return g.quest->st[id].value("state", ""); };

  { // off: a record without "quests" runs as before
    Game z;
    json r = recs["quest check"];
    r.erase("quests");
    quiet(z, rng), z.ready(), z.load_record(Game::prepare(r));
    check(!z.quest && !z.trig && Quest::plan(z, "x").empty() && Quest::log(z).empty(), "quests: off without \"quests\" in the record (no state, the trigger table stays off too)");
    z.free_all();
  }
  { // the human: talk to start, a place, the fight (counted from combat's kills), a choice that branches, a talk, rewards, the log
    Game h;
    open(h, "quest check", false);
    bool waiting = S(h, "cellar") == "open" && S(h, "statue") == "locked" && h.trig;
    at(h, {4, 0.1f, -4});
    bool talked = heard("talk", "mira") && heard("quest_start", "cellar") && S(h, "cellar") == "active" && heard("stage", "cellar/down");
    until(h, [&] { return !h.load_visible; }, 300);
    shot(h, "tracker.png");
    check(waiting && talked && h.quest->st["cellar"]["stage"] == 0, "quests: the main quest waits for its giver; walking up to her is the talk (event talk mira) that starts it; the side quest waits for it");
    at(h, {-6, 0.1f, -10}), at(h, {0, 0.1f, -14});
    bool down = heard("objective", "cellar/1") && heard("objective", "cellar/2") && heard("stage", "cellar/clear") && h.arena && h.arena->mobs.live.size() == 2;
    h.arena->stats["killed"]["zombie"] = 2; // the fight itself is the auto-player's check below
    step(h, 1.0f / 60), step(h, 1.0f / 60);
    bool choice = h.ui && !h.ui->panels.empty() && h.ui->panels.back().items.size() == 2 && h.ui->panels.back().text == "THE CELLAR KEY: KEEP IT?";
    shot(h, "choice.png");
    check(down && choice, fmt("quests: reaching the place and the optional find end stage 1 (its actions spawn 2 zombies: %zu); 2 kills end stage 2; the choice shows its 2 options", h.arena ? h.arena->mobs.live.size() : 0));
    auto pick = h.ui->panels.back().pick;
    pick(h, 1), step(h, 1.0f / 60);
    bool branched = heard("choice", "give") && heard("stage", "cellar/given") && h.ui->panels.empty();
    at(h, {0, 0.1f, 0}), at(h, {4, 0.1f, -4});
    step(h, 1.0f / 60);
    check(branched && S(h, "cellar") == "done" && heard("quest", "cellar") && h.pack->money == 20 && h.pack->count("tonic") == 1 && heard("xp", "50") && Ui::value(h, "xp") == 50 &&
              Trig::flag(h, "quest_cellar") && S(h, "statue") == "active",
          fmt("quests: GIVE IT BACK branches to the talk stage; talking again ends the quest: 20 money, a tonic, 50 xp (event, ui var %g), the flag quest_cellar, the side quest opens", Ui::value(h, "xp")));
    keys[(SDL_Scancode)Game::dkey("quest_log")] = 1, step(h, 1.0f / 60), keys[(SDL_Scancode)Game::dkey("quest_log")] = 0;
    step(h, 1.0f / 60);
    bool log = h.ui && !h.ui->panels.empty() && h.ui->panels.back().title == "QUEST LOG";
    std::vector<std::string> order;
    if (log)
      for (auto& m : h.ui->panels.back().items) order.push_back(m.text + "|" + m.right);
    shot(h, "log.png");
    check(log && order.size() == 3 && order[0] == "THE STATUE|SIDE" && order[1] == "THE CELLAR|MAIN DONE" && order[2] == "CLOSE|" && h.ui->panels.back().text.find("[ ] LOOK AT THE STATUE") != std::string::npos,
          "quests: J opens the quest log: the active side quest with its objective, then the done main quest, CLOSE: " + [&] { std::string t; for (auto& o : order) t += o + "; "; return t; }());
    if (log) {
      auto select = h.ui->panels.back().pick;
      select(h, 0);
    }
    check(h.quest->tracked == "statue", "quest log: selecting an active quest makes it tracked");
    keys[(SDL_Scancode)Game::dkey("quest_log")] = 1, step(h, 1.0f / 60), keys[(SDL_Scancode)Game::dkey("quest_log")] = 0;
    json mid = h.save();
    Game r;
    open(r, "quest check", false);
    r.load(mid);
    check(h.ui->panels.empty() && S(r, "cellar") == "done" && S(r, "statue") == "active", "quests: J again shuts the log; a live rebuild keeps every quest's state");
    r.rec["quest_log"] = false;
    keys[(SDL_Scancode)Game::dkey("quest_log")] = 1, step(r, 1.0f / 60), keys[(SDL_Scancode)Game::dkey("quest_log")] = 0;
    check(r.quest->tracked == "statue" && (!r.ui || r.ui->panels.empty()) && S(r, "statue") == "active",
          "quest log: saved tracking survives and disabling the panel leaves quests running");
    r.free_all(), h.free_all();
  }
  { // failing: the roses, the time limit and its retry; a trigger action starts a quest
    Game f;
    open(f, "quest fail", false);
    until(f, [&] { return S(f, "late") == "active"; }, 30);
    bool late = S(f, "late") == "active" && heard("quest_start", "late");
    at(f, {6, 0.1f, 0});
    bool roses = S(f, "dare") == "failed" && heard("quest_failed", "dare");
    until(f, [&] { return heard("quest_failed", "hurry"); }, 120);
    step(f, 1.0f / 60), step(f, 1.0f / 60);
    check(late && roses && heard("quest_failed", "hurry") && S(f, "hurry") == "active" && std::count(said.begin(), said.end(), std::pair<std::string, std::string>{"quest_start", "hurry"}) == 2,
          "quests: a trigger rule's {\"quest\": \"late\"} starts a quest its own start never would; stepping on the roses (a failing objective) fails the dare; a 1 s stage limit fails HURRY, which (retry) starts again" + fmt(" [%d %d %s]", late, roses, S(f, "hurry").c_str()));
    f.free_all();
  }
  {
    said.clear();
    Game no_fail;
    open(no_fail, "quest fail", false);
    no_fail.rec["failure_policy"] = {{"terminal", false}};
    at(no_fail, {6, 0.1f, 0});
    for (int f = 0; f < 120; ++f) step(no_fail, 1.0f / 60);
    const bool kept = S(no_fail, "dare") == "active" && S(no_fail, "hurry") == "active" &&
                      !heard("quest_failed", "dare") && !heard("quest_failed", "hurry");
    at(no_fail, {10, 0.1f, 10});
    const bool can_finish = S(no_fail, "dare") == "done";
    no_fail.rec["failure_policy"]["objective_failure"] = true;
    step(no_fail, 1.0f / 60);
    check(kept && can_finish && heard("quest_failed", "hurry"),
          "no-fail state: objectives stay completable, and an opted-in local failure can still expire");
    no_fail.free_all();
  }
  { // the auto-player reads the quest log: the giver, the place, the fight, the choice, survive; then the side quest's look; then the goal
    Game b;
    open(b, "quest check", true);
    std::set<std::string> plans;
    const char* want[] = {"Goal: start the main quest THE CELLAR (the quest log's next)", "Goal: main quest THE CELLAR, stage 1/5: REACH THE CELLAR", "defeat the zombie",
                          "choose KEEP IT", "Goal: main quest THE CELLAR, stage 4/5: SURVIVE", "Goal: side quest THE STATUE, stage 1/1: LOOK AT THE STATUE"};
    for (int f = 0; f < 60 * 120 && b.wins < 1; f++) {
      step(b, 1.0f / 60);
      if (b.state == "play")
        for (const char* p : want)
          if (b.plan().find(p) != std::string::npos) plans.insert(p);
    }
    std::string miss;
    for (const char* p : want)
      if (!plans.count(p)) miss += std::string(" | missing: ") + p;
    check(b.wins >= 1 && S(b, "cellar") == "done" && S(b, "statue") == "done" && heard("choice", "keep") && b.arena->stats["killed"].value("zombie", 0) >= 2 && miss.empty() &&
              b.ach->earned.contains("cellar") && b.ach->earned["cellar"]["by"] == "bot",
          fmt("quests: the auto-player follows the quest log (giver, place, 2 zombies fought, KEEP IT, survive, the side quest's look, then the goal); its plan said each (%zu of 6); earns /ev/quest/cellar", plans.size()) + miss);
    b.free_all();
  }
  { // the mission: the briefing first, START, the extraction, the results screen with its grade, CONTINUE wins
    Game m;
    open(m, "quest mission", true);
    bool brief = false, results = false, waited = false;
    std::string plan;
    for (int f = 0; f < 60 * 60 && m.wins < 1; f++) {
      step(m, 1.0f / 60);
      if (m.ui && !m.ui->panels.empty() && m.ui->panels.back().title == "OPERATION LANTERN" && !brief) brief = true, plan = m.plan(), shot(m, "briefing.png");
      if (m.ui && !m.ui->panels.empty() && m.ui->panels.back().title == "MISSION COMPLETE" && !results) {
        results = m.ui->panels.back().text.find("GRADE A") != std::string::npos;
        waited = !m.prog->file.contains("auto");
        shot(m, "results.png");
      }
    }
    check(brief && plan.find("read the briefing") != std::string::npos && results && heard("grade", "A") && m.quest->st["op"].value("grade", "") == "A" && m.wins == 1,
          "quests: a mission shows its briefing (the auto-player reads it, START), then the results screen (no secret found: GRADE A, not S), CONTINUE runs its win: " + plan);
    const auto automatic = m.prog->file.value("auto", json::object());
    check(waited && automatic.is_object() && automatic.contains("parts") &&
              automatic["parts"]["quests"]["st"]["op"].value("grade", "") == "A" &&
              automatic["parts"]["quests"]["st"]["op"].value("state", "") == "done",
          "milestone autosave: accepting results saves the completed mission and grade after the auto-player continues");
    m.free_all();
    Game resumed;
    open(resumed, "quest mission", false);
    Progress::resume(resumed, "AUTOSAVE");
    check(S(resumed, "op") == "done", "milestone autosave: opening a saved mission restores its completion");
    resumed.free_all();
  }
  {
    Game m;
    open(m, "quest milestone", true);
    until(m, [&] { return m.state == "play"; }, 600);
    m.happened("quest", "unrelated");
    step(m, 1.0f / 60);
    const bool filtered = !m.prog->file.contains("auto");
    until(m, [&] { return m.ui && !m.ui->panels.empty() && m.ui->panels.back().title == "MISSION COMPLETE"; }, 3600);
    const auto auto_slot = m.prog->file.value("auto", json::object());
    check(filtered && auto_slot.contains("parts") && auto_slot["parts"]["quests"]["st"]["op"].value("state", "") == "done" &&
              auto_slot["parts"]["quests"]["st"]["op"].value("grade", "") == "A",
          "milestone autosave: only the selected mission saves and the completion snapshot includes the results grade");
    m.free_all();
  }
  { // the endless world: an objective that is a game event (a gate found)
    json r = tmpl;
    r["world"]["gate_every"] = 3, r["prompt"] = "quest world";
    r["quests"] = {{{"id", "gate"}, {"name", "FIND A GATE"}, {"stages", {{{"objectives", {{{"text", "FIND A GATE"}, {"event", "win"}}}}}}}}};
    Game g;
    quiet(g, rng), g.ready(), g.ai = true, g.load_record(Game::prepare(r));
    for (int f = 0; f < 60 * 240 && (!g.quest || S(g, "gate") != "done"); f++) step(g, 1.0f / 60);
    check(g.quest && S(g, "gate") == "done", fmt("quests: in the endless world a quest's objective hears the found gate (%d gates)", g.wins));
    g.free_all();
  }
  Lib::write(Lib::PROMPTS, was);
  std::filesystem::remove(user_file("levels.json"), ec), std::filesystem::remove(user_file("achievements.json"), ec);
}
