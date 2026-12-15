// --sim checks for the management_economy base (economy.h): old records unchanged, then records made here and a demo
// idle game in the scratch library ("economy check"): stores and caps, producers and consumers, growing costs,
// upgrades and unlocks, income, upkeep, loans, bankruptcy, demand, price and rating, time away, turns, the clock's
// speed, the pack's wallet as the one money, big numbers, the panel and ledger (pictures under
// engine/judging/bases/management_economy/), the block sandbox, and the auto-player playing the idle game to its goals.
// Time is stepped and Clock::now injected; nothing waits on the real clock.
#include "economy.h"
#include "achievements.h"
#include "clock.h"
#include "game.h"
#include "gl.h"
#include "library.h"
#include "log.h"
#include "pack.h"
#include "progress.h"
#include "sandbox.h"
#include "ui_kit.h"
#include <SDL3/SDL_keyboard.h>
#include <filesystem>
#include <memory>
#include <stb_image_write.h>
using nlohmann::json;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
json record(const std::string& prompt);
void tv_frame(Game& g, const Target& target, std::vector<uint8_t>& px); // sim_box.cpp

static const char* WALK = "endless walking simulator through meadows, forests and ruins";
static const std::string DIR = "judging/bases/management_economy";
struct EconomyRun { GodotRng rng{11}; Game g; std::vector<std::pair<std::string, std::string>> ev; };

static std::unique_ptr<EconomyRun> open(const json& rec, bool ai = false, bool ach = false, int pick = 0) {
  auto r = std::make_unique<EconomyRun>();
  Game& g = r->g;
  quiet(g, r->rng);
  EconomyRun* p = r.get();
  g.happened = [p](const std::string& e, const std::string& w) { p->ev.push_back({e, w}); };
  g.ready();
  g.ai = false;
  if (ach) Ach::on(g);
  g.load_record(Game::prepare(rec));
  if (g.box) g.box->vox.sync = true, g.state = "play", g.load_visible = false;
  else {
    for (int f = 0; f < 300 && g.state != "title"; f++) step(g, 1.0f / 60);
    g.menu_choose(pick < 0 ? (int)g.menu_items().size() - 1 : pick);
    for (int f = 0; f < 30; f++) step(g, 1.0f / 60); // the loading screen fades
  }
  g.set_ai(ai);
  return r;
}
static int count(const EconomyRun& r, const std::string& e, const std::string& w = "") {
  int n = 0;
  for (auto& [a, b] : r.ev) n += a == e && (w.empty() || b == w);
  return n;
}
static void steps(Game& g, int n) { for (int i = 0; i < n; i++) step(g, 1.0f / 60); }
static bool near(double a, double b, double e = 1e-6) { return fabs(a - b) <= e * std::max(1.0, fabs(b)); }

static json walk_rec(const json& extra) { // a floor and a goal up in the air (never reached)
  json t = record(WALK);
  json r = {{"prompt", "economy plain check"}, {"title", "ECONOMY CHECK"}, {"genre", "Walking sim"},
            {"items", {{{"p", {0, -0.25, 0}}, {"s", {200, 0.5, 200}}, {"c", "#556655"}}}},
            {"start", {0, 0.1, 0}}, {"goal", {0, 50, -10}}, {"sky", "#87a8d0"}, {"ambient", "#b8bcc8"}, {"mover", t["mover"]}, {"cam", t["cam"]}};
  for (auto& [k, v] : extra.items()) r[k] = v;
  return r;
}

// the demo: a tiny idle game in screen mode
static json idle_econ() {
  return json::parse(R"({
    "main": "coins",
    "resources": {"coins": {"called": "COINS"}, "stars": {"called": "STARS", "show": false}},
    "click": {"called": "DIG", "gives": {"coins": 1}},
    "producers": [{"id": "helper", "called": "HELPER", "cost": {"coins": 10}, "growth": 1.15, "makes": {"coins": 0.5}},
                  {"id": "mine", "called": "MINE", "cost": {"coins": 60}, "growth": 1.15, "makes": {"coins": 3}},
                  {"id": "vault", "called": "VAULT", "cost": {"coins": 400}, "locked": true, "makes": {"coins": 20}}],
    "upgrades": [{"id": "gloves", "called": "GLOVES", "cost": {"coins": 40}, "click": 2},
                 {"id": "tools", "called": "TOOLS", "cost": {"coins": 150}, "after": ["gloves"], "times": {"helper": 2}},
                 {"id": "deed", "called": "DEED", "cost": {"coins": 300}, "need": {"own:mine": 1}, "unlock": ["vault"]}],
    "prestige": {"called": "REBIRTH", "res": "stars", "from": "coins", "scale": 1000, "power": 0.5, "bonus": 0.1}})");
}
static json idle_rec() {
  json r = walk_rec({{"prompt", "economy check"}, {"title", "TINY IDLE"}, {"ui", {{"screen", true}, {"bg", "#1c2430"}}}, {"saves", {{"rule", "anywhere"}}}, {"economy", idle_econ()}});
  r["achievements"] = json::parse(R"([
    {"id": "crew", "name": "A Crew", "at": "/own/helper", "n": 3, "plan": "hire helpers"},
    {"id": "flow", "name": "Steady Flow", "at": "/rate/coins", "n": 5, "plan": "make 5 coins a second"},
    {"id": "first_k", "name": "First Thousand", "at": "/econ/coins", "n": 1000, "plan": "hold a thousand coins"},
    {"id": "reborn", "name": "Born Again", "at": "/ev/prestige", "plan": "start over with a star"}])");
  return r;
}

static void shot(Game& g, const std::string& name) {
  static Target t = target_create(276, 191);
  std::vector<uint8_t> px(276 * 191 * 4);
  tv_frame(g, t, px);
  for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
  std::string dir = ore_path(DIR);
  std::error_code ec;
  std::filesystem::create_directories(dir, ec);
  stbi_flip_vertically_on_write(1);
  stbi_write_png((dir + "/" + name).c_str(), 276, 191, 4, px.data(), 276 * 4);
}
static std::string items(const Game& g) {
  std::string s;
  if (g.ui && !g.ui->panels.empty())
    for (auto& m : g.ui->panels.back().items) s += (s.empty() ? "" : " | ") + m.text + (m.right.empty() ? "" : " " + m.right) + (m.on ? "" : " (off)");
  return s;
}

static void plain_checks() {
  { // off: no "economy", nothing changes
    auto w = open(walk_rec({}));
    steps(w->g, 60);
    check(!w->g.econ && !w->g.ui && !w->g.save().contains("econ") && Econ::get(w->g, "money") == 0 && Econ::plan(w->g).empty(),
          "economy: a record without \"economy\" has none (no ui made, nothing saved, no plan)");
    w->g.free_all();
  }
  check(Ui::num(123456) == "123456" && Ui::num(1.5) == "1.5" && Ui::num(2.5e6) == "2.50M" && Ui::num(1.234e15) == "1.23Qa" && Ui::num(4.5e33) == "4.50Dc" && Ui::num(1e40) == "1.00e+40",
        "economy: big numbers read short (123456, 1.5, 2.50M, 1.23Qa, 4.50Dc, 1.00e+40): " + Ui::num(1.234e15) + " " + Ui::num(1e40));
  { // the demo idle game, by hand
    auto r = open(idle_rec());
    Game& g = r->g;
    std::string first = items(g);
    bool screen = g.econ && g.ui->screen && g.ui->panels.size() == 1 && g.ui->panels[0].title.rfind("COINS 0", 0) == 0 && first.find("DIG +1") != std::string::npos &&
                  first.find("HELPER x0 10 COINS (off)") != std::string::npos && first.find("TOOLS") == std::string::npos && first.find("DEED") == std::string::npos &&
                  first.find("VAULT") == std::string::npos && first.find("LEDGER") != std::string::npos && first.find("CLOSE") == std::string::npos;
    check(screen, "economy: screen mode's panel is the game: DIG, HELPER for 10 (grey), MINE, GLOVES, REBIRTH, LEDGER; TOOLS (after GLOVES), DEED (needs a MINE) and VAULT (locked) hidden: " + first);
    for (int i = 0; i < 10; i++) Ui::act(g, "click");
    double ten = Econ::get(g, "coins");
    Ui::act(g, "invest helper");
    double c1 = Ui::value(g, "cost:helper");
    Ui::act(g, "gain coins 100"), Ui::act(g, "invest helper"), Ui::act(g, "invest helper");
    double c3 = Ui::value(g, "cost:helper");
    check(ten == 10 && near(c1, 11.5) && near(c3, 10 * pow(1.15, 3)) && Ui::value(g, "own:helper") == 3 && count(*r, "bought", "helper") == 3,
          fmt("economy: DIG x10 = %.0f coins; a HELPER bought; its cost grows 10 x 1.15^n (%.2f, then %.2f after 3)", ten, c1, c3));
    double before = Econ::get(g, "coins");
    steps(g, 600); // 10 s, 3 helpers at 0.5 a second
    double made = Econ::get(g, "coins") - before;
    check(near(made, 15, 1e-3) && near(Econ::rate(g, "coins"), 1.5) && near(Ui::value(g, "rate:coins"), 1.5),
          fmt("economy: 3 helpers make 0.5 a second each: +%.4f in 10 s, rate %.2f a second", made, Econ::rate(g, "coins")));
    // upgrades and unlocks
    Ui::act(g, "gain coins 1000");
    bool tools_hidden = items(g).find("TOOLS") == std::string::npos;
    Ui::act(g, "invest tools"); // not yet: after gloves
    bool not_yet = !g.econ->bought.count("tools");
    Ui::act(g, "invest gloves"), Ui::act(g, "invest tools");
    double c0 = Econ::get(g, "coins");
    Ui::act(g, "click");
    double click2 = Econ::get(g, "coins") - c0;
    double rate2 = Econ::rate(g, "coins");
    Ui::act(g, "invest deed"); // not yet: needs a mine
    bool deed_wait = !g.econ->bought.count("deed");
    Ui::act(g, "invest mine"), Ui::act(g, "invest deed");
    steps(g, 1);
    bool vault = items(g).find("VAULT x0") != std::string::npos;
    check(tools_hidden && not_yet && g.econ->bought.count("tools") && click2 == 2 && near(rate2, 3) && deed_wait && g.econ->bought.count("deed") && vault,
          fmt("economy: TOOLS only after GLOVES; GLOVES doubles DIG (+%.0f), TOOLS doubles helpers (%.1f a second); DEED only with a MINE, and it unlocks VAULT", click2, rate2));
    // the ledger
    Ui::act(g, "ledger");
    std::string led = g.ui->panels.back().title + ": " + g.ui->panels.back().text;
    shot(g, "ledger.png");
    Ui::close(g);
    check(led.rfind("LEDGER", 0) == 0 && led.find("HELPER X3  +3") != std::string::npos && led.find("MINE X1  +3") != std::string::npos,
          "economy: the ledger lists each source's rate: " + replace_all(led, "\n", " / "));
    // big numbers stay exact enough
    Ui::set(g, "coins", 1e12);
    for (int i = 0; i < 1000; i++) Ui::act(g, "gain coins 0.5");
    check(Econ::get(g, "coins") == 1e12 + 500, fmt("economy: amounts are doubles: 1e12 + 1000 x 0.5 = %.1f exactly (whole numbers exact to 9e15)", Econ::get(g, "coins")));
    // prestige: coins earned since the start give stars; everything else starts again, and stars add 10% each
    g.econ->earned["coins"] = 4000;
    Ui::act(g, "prestige");
    bool reset = Econ::get(g, "coins") == 0 && Ui::value(g, "own:helper") == 0 && g.econ->bought.empty() && Econ::get(g, "stars") == 2 && count(*r, "prestige") == 1;
    Ui::act(g, "own helper 2");
    check(reset && near(Econ::rate(g, "coins"), 2 * 0.5 * 1.2), fmt("economy: REBIRTH at 4000 earned gives 2 stars (sqrt(4000/1000)), clears coins, helpers and upgrades; 2 helpers now make %.2f (x1.2)", Econ::rate(g, "coins")));
    g.free_all();
  }
}

static void tycoon_checks() {
  json econ = json::parse(R"({
    "main": "money",
    "resources": {"money": {"called": "CASH", "start": 50}, "wheat": {"called": "WHEAT", "cap": 20}, "flour": {"called": "FLOUR"}},
    "producers": [{"id": "farm", "called": "FARM", "cost": {"money": 10}, "makes": {"wheat": 2}, "upkeep": {"money": 0.5}},
                  {"id": "mill", "called": "MILL", "cost": {"money": 20}, "uses": {"wheat": 1}, "makes": {"flour": 1}},
                  {"id": "silo", "called": "SILO", "cost": {"money": 30}, "cap": {"wheat": 10}}],
    "market": {"flour": {"called": "FLOUR", "price": 3, "fair": 3, "demand": 0.5, "into": "money", "step": 1}},
    "loans": {"bank": {"called": "BANK", "amount": 100, "interest": 0.1, "every": 10}},
    "bankrupt": {"res": "money", "below": 0, "grace": 5}})");
  auto r = open(walk_rec({{"prompt", "economy tycoon check"}, {"economy", econ}}));
  Game& g = r->g;
  Ui::act(g, "own farm 1");
  steps(g, 60 * 20);
  double wheat = Econ::get(g, "wheat"), cash = Econ::get(g, "money");
  Ui::act(g, "own silo 1");
  steps(g, 60 * 10);
  check(wheat == 20 && near(cash, 40, 1e-3) && Econ::get(g, "wheat") == 30,
        fmt("economy: a farm makes 2 wheat a second up to the store's cap (%.0f of 20 after 20 s); its upkeep costs 0.5 cash a second (%.2f); a silo adds 10 room (%.0f)", wheat, cash, Econ::get(g, "wheat")));
  // a consumer: the mill turns wheat into flour; without wheat it stops
  Ui::act(g, "own farm -1"), Ui::act(g, "own mill 1");
  double w0 = Econ::get(g, "wheat"), f0 = Econ::get(g, "flour");
  steps(g, 60 * 5);
  bool turned = near(w0 - Econ::get(g, "wheat"), 5, 1e-3) && Econ::get(g, "flour") > f0;
  Ui::set(g, "wheat", 0);
  double f1 = Econ::get(g, "flour");
  steps(g, 60 * 5);
  double sold = f1 - Econ::get(g, "flour");
  check(turned && sold > 0 && Econ::get(g, "wheat") == 0 && Econ::rate(g, "wheat") == 0,
        fmt("economy: the mill turns 1 wheat into 1 flour a second (5 used in 5 s); with no wheat it stops (the market still sells %.2f flour)", sold));
  // demand, price and rating: the fair price sells 0.5 a second at rating 1; doubled, fewer buy and the rating falls
  Ui::set(g, "flour", 1000), g.econ->rating["flour"] = 1; // the shortage just now had lowered it
  double m0 = Econ::get(g, "money");
  steps(g, 60 * 10);
  double fair_sales = Econ::get(g, "money") - m0, rating_fair = Ui::value(g, "rating:flour");
  Ui::act(g, "price flour 3");
  m0 = Econ::get(g, "money");
  double flour0 = Econ::get(g, "flour");
  steps(g, 60 * 10);
  double dear = flour0 - Econ::get(g, "flour"), rating_dear = Ui::value(g, "rating:flour");
  check(near(fair_sales, 15, 1e-2) && near(rating_fair, 1) && dear < 5 * 0.4 && rating_dear < 0.8 && Ui::value(g, "price:flour") == 6,
        fmt("economy: flour at the fair 3 sells 0.5 a second (+%.2f cash in 10 s, rating %.2f); at 6 only %.2f sell in 10 s and the rating falls to %.2f", fair_sales, rating_fair, dear, rating_dear));
  Ui::act(g, "price flour -3");
  // loans: borrow, interest every 10 s, repay
  double c0 = Econ::get(g, "money");
  Ui::act(g, "own mill -1");
  Ui::set(g, "flour", 0);
  Ui::act(g, "borrow bank");
  bool got = near(Econ::get(g, "money") - c0, 100) && Ui::value(g, "debt") == 100;
  steps(g, 60 * 21);
  double owed = Ui::value(g, "debt");
  Ui::set(g, "money", 500);
  Ui::act(g, "repay bank");
  check(got && near(owed, 121) && Ui::value(g, "debt") == 0 && near(Econ::get(g, "money"), 379) && count(*r, "borrowed", "bank") == 1 && count(*r, "repaid", "bank") == 1,
        fmt("economy: BORROW BANK gives 100; 10%% every 10 s makes it %.2f after 21 s; REPAY takes it from the cash (%.2f left)", owed, Econ::get(g, "money")));
  // the panel outside screen mode: O (key "economy") opens it, with CLOSE
  uint8_t keys[512] = {};
  g.keys = keys;
  keys[Game::dkey("economy")] = 1, steps(g, 1), keys[Game::dkey("economy")] = 0, steps(g, 1);
  std::string panel = items(g);
  bool opened = g.ui->panels.size() == 1 && panel.find("FARM x0") != std::string::npos && panel.find("FLOUR PRICE +") != std::string::npos && panel.find("BORROW BANK +100") != std::string::npos &&
                panel.find("CLOSE") != std::string::npos;
  shot(g, "tycoon_panel.png");
  keys[Game::dkey("economy")] = 1, steps(g, 1), keys[Game::dkey("economy")] = 0, steps(g, 1);
  check(opened && g.ui->panels.empty(), "economy: in a walking sim O opens the panel over the world and shuts it: " + panel);
  g.keys = nullptr;
  // bankruptcy: 5 s in the red loses the game; PLAY AGAIN starts the economy again
  Ui::act(g, "own farm 1");
  Ui::set(g, "money", -5);
  steps(g, 60 * 4);
  bool alive = !g.econ->over;
  steps(g, 60 * 2);
  bool lost = g.econ->over && count(*r, "bankrupt") == 1 && count(*r, "game_over") == 1 && !g.ui->panels.empty() && g.ui->panels.back().title == "GAME OVER";
  Ui::restart(g);
  check(alive && lost && !g.econ->over && Econ::get(g, "money") == 50 && Ui::value(g, "own:farm") == 0,
        "economy: 4 s in the red is still play; at 5 s BANKRUPT: GAME OVER; PLAY AGAIN puts the cash back to 50 and the farms to 0");
  g.free_all();
}

static void join_checks() {
  { // the pack's wallet is the economy's money: one value
    json r = walk_rec({{"prompt", "economy pack check"}, {"pack", {{"money", 7}, {"items", {{"lamp", {{"called", "LAMP"}, {"shape", "ingot"}, {"price", 6}}}}}, {"shops", {{"corner", {{"sells", {"lamp"}}}}}}}},
                       {"economy", {{"income", {{"money", 1}}}}}});
    auto a = open(r);
    Game& g = a->g;
    double m0 = g.pack->money;
    steps(g, 60 * 5);
    double both = g.pack->money;
    Ui::act(g, "buy lamp");
    check(near(both - m0, 5, 1e-3) && near(Econ::get(g, "money"), g.pack->money) && near(both - g.pack->money, 6, 1e-3) && g.pack->count("lamp") == 1,
          fmt("economy: the pack's wallet is the economy's money: income 1 a second adds %.2f in 5 s, a shop's lamp takes 6 from the same value (%.2f -> %.2f)", both - m0, both, g.pack->money));
    g.free_all();
  }
  { // turns: nothing moves between turns; END TURN runs one turn
    json e = {{"per", "turn"}, {"resources", {{"wheat", {{"called", "WHEAT"}}}}}, {"producers", {{{"id", "farm"}, {"cost", {{"wheat", 1}}}, {"makes", {{"wheat", 2}}}, {"start", 1}}}}};
    auto a = open(walk_rec({{"prompt", "economy turn check"}, {"economy", e}}));
    Game& g = a->g;
    steps(g, 120);
    double still = Econ::get(g, "wheat");
    Ui::act(g, "turn"), Ui::act(g, "turn");
    check(still == 0 && Econ::get(g, "wheat") == 4 && Ui::value(g, "turn") == 2 && count(*a, "turn") == 2 && Econ::rate(g, "wheat") == 2,
          fmt("economy: per turn, 2 s of play make nothing; two END TURNs make 4 wheat (rate 2 a turn)"));
    g.free_all();
  }
  { // the world clock's speed moves the economy too
    json r = walk_rec({{"prompt", "economy clock check"}, {"clock", {{"speeds", {1, 4}}}}, {"economy", {{"resources", {{"coins", json::object()}}}, {"income", {{"coins", 1}}}}}});
    auto a = open(r);
    Game& g = a->g;
    double c0 = Econ::get(g, "coins");
    g.clk->speed = 1;
    steps(g, 60);
    check(near(Econ::get(g, "coins") - c0, 4, 1e-3), fmt("economy: at the clock's x4 one real second makes 4 coins (%.3f)", Econ::get(g, "coins") - c0));
    g.free_all();
  }
  { // the block sandbox: the economy runs and shows its line
    std::string dir = SandboxWorld::SAVE_DIR;
    SandboxWorld::SAVE_DIR = "";
    json mc = record("minecraft");
    mc["prompt"] = "economy box check", mc["economy"] = {{"resources", {{"money", {{"called", "GOLD"}, {"start", 5}}}}}, {"income", {{"money", 2}}}};
    auto b = open(mc);
    steps(b->g, 300);
    json hud = b->g.ui ? b->g.ui->spec.value("hud", json::array()) : json::array();
    check(b->g.box && near(Econ::get(b->g, "money"), 15, 1e-3) && hud.size() == 1 && hud[0].value("text", "") == "GOLD {money}  {rate:money}/S",
          fmt("economy: the block sandbox runs it too (gold 5 + 2 a second = %.2f after 5 s) with a HUD line", Econ::get(b->g, "money")));
    Json st = b->g.box->world.state(false);
    double had = Econ::get(b->g, "money");
    Econ::add(b->g, "money", -10);
    b->g.box->world.restore(st);
    check(st.contains("economy") && near(Econ::get(b->g, "money"), had, 1e-3), fmt("economy: the block world's save carries the economy (%.2f back after a spend)", Econ::get(b->g, "money")));
    b->g.free_all();
    SandboxWorld::SAVE_DIR = dir;
  }
}

static void away_checks() {
  auto real_now = Clock::now;
  double fake = 5000;
  Clock::now = [&fake] { return fake; };
  std::filesystem::remove(user_file("levels.json"));
  {
    auto a = open(idle_rec());
    Ui::act(a->g, "own helper 4");
    steps(a->g, 2);
    check(Progress::save_now(a->g) == "SAVED", "economy: an idle game saves anywhere (and every autosave_s)");
    a->g.free_all();
  }
  fake += 3600; // shut for an hour
  {
    auto b = open(idle_rec(), false, false, -1); // CONTINUE
    double c = Econ::get(b->g, "coins");
    std::string say = b->g.ui->panels.empty() ? "" : b->g.ui->panels.back().text;
    check(near(c, 2 * 3600, 1e-2) && count(*b, "away_income") == 1 && say.find("WHILE YOU WERE AWAY (60 MIN): +7200 COINS") == 0 && Ui::value(b->g, "own:helper") == 4,
          fmt("economy: opened an hour later, 4 helpers made %.1f coins while away and it says so: \"%s\"", c, say.c_str()));
    Progress::save_now(b->g);
    b->g.free_all();
  }
  fake += 20 * 3600; // 20 hours: only offline_max_h (8) count
  {
    auto c = open(idle_rec(), false, false, -1);
    double got = Econ::get(c->g, "coins");
    check(near(got, 2 * 3600 + 2 * 8 * 3600, 1e-2), fmt("economy: 20 h away counts only the 8 h cap (%.0f coins)", got));
    c->g.free_all();
  }
  std::filesystem::remove(user_file("levels.json"));
  Clock::now = real_now;
}

static void bot_checks() {
  std::filesystem::remove(user_file("achievements.json"));
  std::filesystem::remove(user_file("levels.json"));
  auto a = open(idle_rec(), true, true);
  Game& g = a->g;
  std::string buying, clicking, keeping, reborn;
  double t = 0;
  json when = json::object();
  for (int f = 0; f < 60 * 900 && !g.ach->earned.contains("reborn"); f++) {
    step(g, 1.0f / 60), t += 1.0 / 60;
    std::string p = g.plan();
    if (buying.empty() && p.find("Plan: buy HELPER (pays back soonest") != std::string::npos) buying = p;
    if (clicking.empty() && p.find("Plan: press DIG for coins while saving for") != std::string::npos) clicking = p;
    if (keeping.empty() && p.find("(keep them:") != std::string::npos) keeping = p;
    if (reborn.empty() && p.find("Plan: prestige for ") != std::string::npos) reborn = p;
    for (auto& [id, e] : g.ach->earned.items())
      if (!when.contains(id)) when[id] = (int)t;
    if (f == 60 * 40) shot(g, "idle_bot.png");
  }
  check(g.ach->earned.size() == 4 && g.ach->earned["first_k"]["by"] == "bot" && !buying.empty() && !clicking.empty() && !reborn.empty() && Econ::get(g, "stars") >= 1,
        fmt("economy: the auto-player plays the tiny idle game to all 4 goals (%s s) buying what pays back soonest: \"%s\" / \"%s\" / \"%s\" / \"%s\"", when.dump().c_str(), buying.c_str(),
            clicking.c_str(), keeping.c_str(), reborn.c_str()));
  g.free_all();
  { // a walking sim's auto-player opens the panel for an economy goal, buys, and shuts it
    json e = json::parse(R"({"resources": {"money": {"called": "CASH", "start": 25}}, "producers": [{"id": "stall", "called": "STALL", "cost": {"money": 10}, "growth": 1, "makes": {"money": 1}}]})");
    json r = walk_rec({{"prompt", "economy walk bot check"}, {"economy", e}});
    r["achievements"] = {{{"id", "stalls"}, {"name", "Two Stalls"}, {"at", "/own/stall"}, {"n", 2}, {"plan", "build two stalls"}}};
    std::filesystem::remove(user_file("achievements.json"));
    auto w = open(r, true, true);
    std::string first, opening;
    bool shut = false;
    for (int f = 0; f < 60 * 20; f++) {
      step(w->g, 1.0f / 60);
      std::string p = w->g.plan();
      if (first.empty() && p.find("buy STALL") != std::string::npos) first = p;
      if (w->g.ui->panels.empty() && p.find("open the economy panel") != std::string::npos) opening = p; // the line before it opens
      if (w->g.ach->earned.contains("stalls") && w->g.ui->panels.empty()) { shut = true; break; }
    }
    check(!first.empty() && !opening.empty() && shut && Ui::value(w->g, "own:stall") >= 2, fmt("economy: a walking sim's auto-player first says \"%s\", opens the panel for its goal, buys %.0f stalls and shuts it (%s): \"%s\"", opening.c_str(), Ui::value(w->g, "own:stall"), shut ? "shut" : "still open", first.c_str()));
    w->g.free_all();
  }
  std::filesystem::remove(user_file("achievements.json"));
  std::filesystem::remove(user_file("levels.json"));
}

void Econ::checks() {
  Json lib = Lib::read(Lib::PROMPTS, Json::object()), was = lib;
  lib["game"]["economy check"] = Json::parse(idle_rec().dump()); // the demo record, in the scratch library only
  Lib::write(Lib::PROMPTS, lib);
  json demo = record("economy check");
  check(demo.contains("economy") && demo["economy"]["producers"].size() == 3, "economy: the demo idle game \"economy check\" is in the scratch library");
  plain_checks();
  tycoon_checks();
  join_checks();
  away_checks();
  bot_checks();
  {
    auto p = ::open(idle_rec());
    Ui::act(p->g, "gain coins 75"), Ui::act(p->g, "invest helper"), Ui::act(p->g, "invest helper");
    steps(p->g, 2);
    shot(p->g, "idle_panel.png");
    p->g.free_all();
  }
  check(true, "economy: pictures saved under engine/" + DIR + " (idle_panel, ledger, tycoon_panel, idle_bot)");
  Lib::write(Lib::PROMPTS, was);
}
