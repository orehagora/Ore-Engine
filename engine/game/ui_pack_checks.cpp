// --sim checks for the bases ui_hud_and_screen_mode (ui_kit.cpp) and inventory_money_shop (pack.cpp), on records made
// here (never the library's). Time is stepped, never waited for. ORE_BASE_PICS=1 also saves pictures under
// engine/judging/bases/<base>/ to look at.
#include "achievements.h"
#include "game.h"
#include "gl.h"
#include "hud.h"
#include "library.h"
#include "economy.h"
#include "towers.h"
#include "match.h"
#include "race.h"
#include "sandbox.h"
#include "versus.h"
#include "pack.h"
#include "ui_kit.h"
#include <SDL3/SDL_scancode.h>
#include <filesystem>
#include <stb_image_write.h>
using nlohmann::json;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
json record(const std::string& prompt);
void tv_frame(Game& g, const Target& target, std::vector<uint8_t>& px); // sim_box.cpp
glm::mat4 camera(const Game& g);

static void steps(Game& g, int n) { for (int i = 0; i < n; i++) step(g, 1.0f / 60); }

static void open(Game& g, GodotRng& rng, const json& rec, bool ai) {
  quiet(g, rng);
  g.ready();
  g.ai = ai;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 600 && g.state != "play"; f++) {
    step(g, 1.0f / 60);
    if (!ai && g.state == "title") g.menu_choose(0);
  }
}

static int lit(const std::vector<uint8_t>& px, int x0, int y0, int x1, int y1) { // pixels not black in a rect (top row 0)
  int n = 0;
  for (int y = y0; y < y1; y++)
    for (int x = x0; x < x1; x++) {
      const uint8_t* p = &px[((190 - y) * 276 + x) * 4];
      n += p[0] + p[1] + p[2] > 200; // over screen mode's dark background
    }
  return n;
}

static void pic(Game& g, const std::string& base, const std::string& name) {
  if (!getenv("ORE_BASE_PICS")) return;
  static Target t = target_create(276, 191);
  std::vector<uint8_t> px(276 * 191 * 4);
  tv_frame(g, t, px);
  for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
  std::string dir = std::string(ORE_ROOT) + "/judging/bases/" + base;
  std::filesystem::create_directories(dir);
  stbi_flip_vertically_on_write(1);
  stbi_write_png((dir + "/" + name + ".png").c_str(), 276, 191, 4, px.data(), 276 * 4);
}

static json screen_rec() {
  json mover = record("endless walking simulator through meadows, forests and ruins")["mover"];
  return {{"title", "UI CHECK"}, {"prompt", "ui check"}, {"genre", "Walking sim"}, {"start", {0, 0.1, 0}}, {"mover", mover}, {"sky", "#202838"},
          {"ui", {{"screen", true}, {"bg", "#1c2430"}, {"vars", {{"cookies", 0}, {"lives", 3}}},
                  {"hud", {{{"kind", "counter"}, {"value", "cookies"}, {"icon", "fruit"}, {"label", "COOKIES"}, {"at", {4, 4}}},
                           {{"kind", "bar"}, {"value", "cookies"}, {"max", 10}, {"label", "OVEN"}, {"w", 60}, {"at", {-4, 6}}},
                           {{"kind", "icons"}, {"value", "lives"}, {"icon", "heart"}, {"at", {4, -4}}},
                           {{"kind", "timer"}, {"label", "TIME"}, {"at", {-4, -6}}},
                           {{"kind", "label"}, {"text", "SCORE {cookies}"}, {"at", {4, 24}}}}},
                  {"menu", {{"w", 110}, {"h", 18}, {"items", {{{"text", "BAKE"}, {"icon", "bread"}, {"do", "add cookies 1"}},
                                                              {{"text", "OVEN"}, {"need", {{"cookies", 5}}}, {"cost", {{"cookies", 5}}}, {"do", "add ovens 1"}},
                                                              {{"text", "HELP"}, {"do", "say Press BAKE to bake. Five cookies buy an oven."}}}}}},
                  {"end", {"cookies", "ovens"}}}}};
}

static void timer_hud_checks(GodotRng& rng) {
  const auto draw = [](const Game& g, int w = 276, int h = 191) {
    std::vector<uint8_t> px(static_cast<size_t>(w) * h * 4);
    Ui::draw(g, px.data(), w, h, glm::vec2(-1));
    return px;
  };
  json rec = screen_rec();
  rec["ui"]["hud"] = {{{"kind", "timer"}, {"id", "run"}, {"down", 2}, {"then", "lose"}, {"show", false}}};
  rec["timer_hud"] = {{"source", "limit"}, {"timer_id", "run"}, {"format", "bar"}, {"width", 90}};
  Game shown, hidden;
  open(shown, rng, rec, false);
  rec["timer_hud"] = false;
  open(hidden, rng, rec, false);
  const auto full = draw(shown);
  steps(shown, 60);
  steps(hidden, 60);
  const auto mid = draw(shown);
  const auto off = draw(hidden);
  check(full != mid && mid != off && lit(full, 182, 4, 272, 9) > lit(mid, 182, 4, 272, 9) &&
        lit(off, 182, 4, 272, 9) == 0 && draw(shown, 320, 180) != draw(hidden, 320, 180),
        "timer HUD: the independent bar shrinks from the right edge at both tested render sizes");
  shown.set_pause(true);
  double paused_at = shown.ui->clock;
  steps(shown, 50);
  bool paused = shown.ui->clock == paused_at;
  shown.set_pause(false);
  steps(shown, 65);
  steps(hidden, 65);
  check(paused && !shown.ui->panels.empty() && shown.ui->panels.back().title == "GAME OVER" &&
        !hidden.ui->panels.empty() && hidden.ui->panels.back().title == "GAME OVER",
        "timer HUD: pause freezes the countdown and removing its display leaves the timeout action active");
  shown.free_all();
  hidden.free_all();

  Game world;
  quiet(world, rng);
  world.state = "play";
  world.rec = {{"timer_hud", {{"source", "play"}, {"anchor", "top_center"}}}};
  Ui::load(world);
  const auto initial = draw(world);
  Ui::play(world, 1.25f);
  check(draw(world) != initial, "timer HUD: a world record without a UI block draws an elapsed clock");
  auto changes_with = [&](const char* source, auto tick_source) {
    world.rec["timer_hud"]["source"] = source;
    Ui::load(world);
    const auto before = draw(world);
    tick_source();
    return draw(world) != before && !Ui::native_timer(world, source);
  };
  world.versus = std::make_shared<Versus>();
  world.versus->cfg = json::object();
  bool fight = changes_with("round", [&] { world.versus->clock = 17; });
  world.match = std::make_shared<Match>();
  world.match->spec = json::object();
  world.match->state = "round";
  bool match = changes_with("match", [&] { world.match->t = 27; });
  world.race = std::make_shared<Race>();
  world.race->phase = "race";
  world.race->racers.emplace_back();
  bool race = changes_with("race", [&] { world.race->clock = 30; });
  world.box = std::make_shared<Sandbox>();
  world.box->game = &world;
  world.box->day = 0;
  bool daylight = changes_with("world", [&] { world.box->day = 0.25; });
  check(fight && match && race && daylight,
        "timer HUD: the display updates from fight, match, race and sandbox day clocks");
  world.free_all();
}

static void ui_checks() {
  GodotRng rng(11);
  const char* B = "ui_hud_and_screen_mode";
  { // an old record: nothing of the base
    Game g;
    open(g, rng, record("endless walking simulator through meadows, forests and ruins"), true);
    check(!g.ui && !g.pack && !Ui::play(g, 1.0f / 60) && !Ui::wants_mouse(g) && Ui::plan(g).empty() && !g.save().contains("ui"),
          "ui base: a record with no \"ui\" or \"pack\" key gets no ui state, plays and saves as before");
    g.free_all();
  }
  Game g;
  open(g, rng, screen_rec(), true);
  check(g.ui && g.ui->screen && !g.fp && g.state == "play", "ui base: screen mode loads (no mouse look, no body) and the auto-player passes the main menu");
  // widgets, drawn on a black picture
  g.ai = false;
  std::vector<uint8_t> px(276 * 191 * 4, 0);
  hud_draw(g, px.data(), 276, 191);
  int counter = lit(px, 4, 4, 80, 20), hearts = lit(px, 4, 171, 60, 187), timer = lit(px, 200, 175, 272, 185), menu = lit(px, 82, 67, 192, 124);
  auto bar_fill = [&] { // the bar's red, right of its label, top right
    int n = 0;
    for (int x = 180; x < 272; x++) {
      const uint8_t* p = &px[((190 - 8) * 276 + x) * 4];
      n += p[0] > 150 && p[1] < 100;
    }
    return n;
  };
  int empty_bar = bar_fill();
  Ui::set(g, "cookies", 10);
  std::fill(px.begin(), px.end(), 0);
  hud_draw(g, px.data(), 276, 191);
  int full_bar = bar_fill();
  check(counter > 20 && hearts > 60 && timer > 10 && menu > 300 && empty_bar == 0 && full_bar >= 50,
        fmt("ui base: counter, bar (empty %d, full %d red px), three hearts, timer and the menu are drawn where the record puts them", empty_bar, full_bar));
  pic(g, B, "screen_mode");
  Ui::set(g, "cookies", 0);
  // keys: Enter bakes; five cookies; down to OVEN, Enter buys it with them
  uint8_t keys[512] = {};
  g.keys = keys;
  for (int i = 0; i < 5; i++) g.accept = true, steps(g, 2);
  keys[SDL_SCANCODE_DOWN] = 1, steps(g, 1), keys[SDL_SCANCODE_DOWN] = 0, steps(g, 1);
  bool on_oven = g.ui->sel == 1;
  g.accept = true, steps(g, 1);
  check(on_oven && Ui::value(g, "cookies") == 0 && Ui::value(g, "ovens") == 1, "ui base: keys move along the menu and Enter presses: five BAKEs, then OVEN costs the five cookies");
  g.accept = true, steps(g, 1);
  bool denied = Ui::value(g, "ovens") == 1;
  bool clicked = hud_click(g, glm::vec2(130, 76), 276, 191, nullptr);
  check(denied && clicked && Ui::value(g, "cookies") == 1, "ui base: a button whose need is not met does nothing; a mouse click on BAKE bakes");
  // the text box
  g.ui->sel = 2, g.accept = true, steps(g, 1);
  bool box = g.ui->panels.size() == 1 && g.ui->panels[0].text.find("Press BAKE") == 0 && Ui::wants_mouse(g);
  pic(g, B, "text_box");
  g.accept = true, steps(g, 1);
  check(box && g.ui->panels.empty(), "ui base: \"say\" opens a text box over the screen; Enter closes it");
  // damage numbers: a world point in front of the camera, drawn near it, gone after a second
  glm::mat4 cam = camera(g);
  Ui::pop(g, glm::vec3(cam[3]) - glm::vec3(cam[2]) * 4.0f, "12");
  std::fill(px.begin(), px.end(), 0);
  g.ui->screen = false; // the plain picture, no menu
  hud_draw(g, px.data(), 276, 191);
  int near_mid = lit(px, 118, 75, 158, 105);
  steps(g, 70);
  bool gone = g.ui->pops.empty();
  g.ui->screen = true;
  check(near_mid > 5 && gone, fmt("ui base: a damage number is drawn over its world point (%d px) and is gone after a second", near_mid));
  // save and restore keep the values
  json s = g.save();
  Game h;
  open(h, rng, screen_rec(), false);
  h.load(s);
  check(Ui::value(h, "cookies") == 1 && Ui::value(h, "ovens") == 1, "ui base: a live rebuild keeps the values");
  h.free_all();
  g.free_all();
  { // the auto-player earns a "/vars" achievement by pressing the button that serves it, and says so
    Game a;
    std::filesystem::remove(user_file("achievements.json"));
    json r = screen_rec();
    r["achievements"] = {{{"id", "baker"}, {"name", "Baker"}, {"at", "/vars/cookies"}, {"n", 8}, {"plan", "bake"}}};
    open(a, rng, r, true);
    Ach::on(a);
    std::string line;
    for (int f = 0; f < 60 * 20 && !a.ach->earned.contains("baker"); f++) {
      step(a, 1.0f / 60);
      if (f == 120) line = a.plan();
    }
    check(a.ach->earned.contains("baker") && a.ach->earned["baker"]["by"] == "bot" && line.find("Goal: Baker") == 0 && line.find("Plan: press BAKE") != std::string::npos,
          fmt("ui base: the auto-player presses BAKE for the /vars achievement and earns it (plan: %s)", line.c_str()));
    a.free_all();
    std::filesystem::remove(user_file("achievements.json"));
  }
  { // a count-down timer ends the game: the results screen, PLAY AGAIN puts the values back
    Game t;
    json r = screen_rec();
    r["ui"]["hud"].push_back({{"kind", "timer"}, {"down", 2}, {"then", "lose"}, {"at", {100, 4}}});
    open(t, rng, r, true);
    Ui::set(t, "cookies", 3);
    t.ai = false;
    steps(t, 125);
    bool over = t.ui->panels.size() == 1 && t.ui->panels[0].title == "GAME OVER" && t.ui->panels[0].text.find("COOKIES: ") == 0;
    pic(t, B, "game_over");
    t.ai = true;
    steps(t, 30);
    check(over && t.ui->panels.empty() && Ui::value(t, "cookies") == 0 && t.ui->clock < 1,
          "ui base: a count-down timer's \"lose\" shows GAME OVER with the record's end values; the auto-player's PLAY AGAIN starts over");
    t.free_all();
  }
  { // the block sandbox's own numbers are values the widgets can show
    Game b;
    b.box = std::make_shared<Sandbox>();
    b.box->game = &b;
    b.box->life.hp = 7;
    check(Ui::value(b, "hp") == 7 && Ui::value(b, "level") == 0, "ui base: in the block sandbox the widgets can show its health and level");
    b.box = nullptr;
  }
}

static json pack_spec() {
  return {{"slots", 8}, {"stack", 5}, {"money", 12}, {"money_name", "G"},
          {"items", {{"tonic", {{"called", "TONIC"}, {"shape", "heart"}, {"colours", {{"a", "#e8403a"}}}, {"price", 10}, {"sell", 4}}},
                     {"gem", {{"shape", "gem"}, {"colours", {{"a", "#5ad8e8"}, {"h", "#e8ffff"}}}, {"sell", 6}}},
                     {"lantern", {{"shape", "ingot"}, {"sell", 3}}},
                     {"brass_key", {{"called", "BRASS KEY"}, {"shape", "stick"}, {"key", true}}}}},
          {"pickups", {{"coin", {{"money", 3}}}, {"lantern", {{"item", "lantern"}}}}},
          {"shops", {{"stall", {{"name", "MARKET STALL"}, {"at", {0, -6.6}}, {"reach", 2.0}, {"sells", {"tonic"}}, {"buys", {"gem", "lantern", "brass_key"}}}}}}};
}

static json walk_rec() { // a fixed level: floor, the stall, a goal far off
  json mover = record("endless walking simulator through meadows, forests and ruins")["mover"];
  return {{"title", "SHOP CHECK"}, {"prompt", "shop check"}, {"genre", "Walking sim"}, {"mover", mover}, {"cam", {{"offset", {0, 4, 6.5}}}}, {"start", {0, 0.1, 4}}, {"goal", {14, 0, 14}},
          {"items", {{{"p", {0, -0.25, 0}}, {"s", {40, 0.5, 40}}, {"c", "#556655"}}, {{"glb", "res://assets/level/market_stall/market_stall.glb"}, {"p", {0, 0, -8}}}}},
          {"pack", pack_spec()}};
}

static void pack_checks() {
  GodotRng rng(13);
  const char* B = "inventory_money_shop";
  { // the shared slot rules
    std::vector<Slot> s(4);
    int left = bag_add(s, "apple", 7, 5);
    bool split = left == 0 && s[0].n == 5 && s[1].n == 2 && s[2].empty();
    left = bag_add(s, "apple", 20, 5);
    bool full = left == 7 && bag_count(s, "apple") == 20 && !bag_room(s, "apple", 1, 5);
    bool took = bag_take(s, "apple", 3) && s[3].n == 2 && s[0].n == 5 && !bag_take(s, "apple", 99) && bag_count(s, "apple") == 17 && bag_room(s, "apple", 3, 5);
    check(split && full && took, "pack base: the slot rules (shared with the block sandbox's bag): stacks, then empty slots; taking from the last slot back; room");
  }
  Game g;
  open(g, rng, walk_rec(), false);
  Pack& k = *g.pack;
  std::vector<std::string> said;
  g.happened = [&](const std::string& e, const std::string& w) { said.push_back(e + " " + w); };
  k.add("brass_key", 1), k.add("brass_key", 1), k.add("gem", 2);
  json rows = k.rows("stall");
  bool keyed = k.count("brass_key") == 1 && bag_count(k.slots, "brass_key") == 0 && rows.size() == 3; // the key is never on sale
  check(keyed && k.money == 12 && k.count("gem") == 2, "pack base: a key item is held once, takes no slot and is never bought by a shop; money is the wallet");
  // walking into the stall's reach opens the shop; keys buy, LEAVE shuts; it opens again only after walking away
  g.player.position = glm::vec3(0, 0, -6), steps(g, 2);
  bool opened = g.ui && g.ui->panels.size() == 1 && g.ui->panels[0].title == "MARKET STALL   12 G" && Ui::wants_mouse(g);
  uint8_t keys[512] = {};
  g.keys = keys;
  keys[SDL_SCANCODE_W] = 1;
  glm::vec3 at = g.player.position;
  steps(g, 30);
  keys[SDL_SCANCODE_W] = 0, steps(g, 1);
  bool stood = glm::distance(at, g.player.position) < 0.01f;
  pic(g, B, "shop");
  g.accept = true, steps(g, 1);
  bool bought = k.money == 2 && k.count("tonic") == 1 && std::count(said.begin(), said.end(), "bought tonic") == 1 && std::count(said.begin(), said.end(), "got tonic") == 1;
  g.accept = true, steps(g, 1); // a second tonic: 2 G is not enough
  bool short_ = k.count("tonic") == 1;
  check(opened && stood && bought && short_, "pack base: walking into the stall opens its shop (the body stands); Enter buys a TONIC for 10 G; with 2 G a second is refused");
  keys[SDL_SCANCODE_DOWN] = 1, steps(g, 1), keys[SDL_SCANCODE_DOWN] = 0, steps(g, 1);
  g.accept = true, steps(g, 1); // SELL GEM
  bool sold = k.money == 8 && k.count("gem") == 1 && std::count(said.begin(), said.end(), "sold gem") == 1;
  g.ui->panels[0].sel = 3, g.accept = true, steps(g, 2); // LEAVE
  bool left = g.ui->panels.empty();
  steps(g, 10);
  bool stays_shut = g.ui->panels.empty();
  g.player.position = glm::vec3(0, 0, 0), steps(g, 2);
  g.player.position = glm::vec3(0, 0, -6), steps(g, 2);
  check(sold && left && stays_shut && g.ui->panels.size() == 1, "pack base: SELL GEM pays 6 G; LEAVE shuts the shop, which stays shut until the player walks away and back");
  Ui::close(g);
  // the bag: I opens it as a grid of the slots and the key items
  g.player.position = glm::vec3(0, 0, 2), steps(g, 2);
  keys[(SDL_Scancode)Game::dkey("bag")] = 1, steps(g, 1), keys[(SDL_Scancode)Game::dkey("bag")] = 0, steps(g, 1);
  bool bag = g.ui->panels.size() == 1 && g.ui->panels[0].title == "BAG   8 G" && g.ui->panels[0].cols == 4 && g.ui->panels[0].items.size() == 8 + 1 + 1;
  pic(g, B, "bag");
  keys[(SDL_Scancode)Game::dkey("bag")] = 1, steps(g, 1), keys[(SDL_Scancode)Game::dkey("bag")] = 0, steps(g, 1);
  check(bag && g.ui->panels.empty(), "pack base: I shows the bag (8 slots, the key, OK) and I again shuts it");
  // pickups from the record: money and items
  k.picked(g, "coin"), k.picked(g, "lantern"), k.picked(g, "old well");
  check(k.money == 11 && k.count("lantern") == 1 && !g.ui->pops.empty(), "pack base: a taken coin adds 3 G and a lantern goes in the bag, each with a rising +line; other things give nothing");
  json s = g.save();
  Game h;
  open(h, rng, walk_rec(), false);
  h.load(s);
  check(h.pack->money == 11 && h.pack->count("tonic") == 1 && h.pack->count("brass_key") == 1, "pack base: a live rebuild keeps the bag, the wallet and the key items");
  h.free_all();
  g.free_all();
  { // the auto-player walks to the stall for a "/ev/bought" achievement, buys, then sells for "/ev/sold"
    Game a;
    std::filesystem::remove(user_file("achievements.json"));
    json r = walk_rec();
    r["pack"]["items"]["gem"]["price"] = 0;
    r["achievements"] = {{{"id", "shopper"}, {"name", "Shopper"}, {"at", "/ev/bought/tonic"}, {"plan", "buy a tonic"}},
                         {{"id", "trader"}, {"name", "Trader"}, {"at", "/ev/sold/gem"}, {"plan", "sell a gem"}}};
    open(a, rng, r, true);
    Ach::on(a);
    a.pack->add("gem", 1);
    std::string walking, shopping;
    for (int f = 0; f < 60 * 40 && !a.ach->earned.contains("trader"); f++) {
      step(a, 1.0f / 60);
      std::string p = a.plan();
      if (walking.empty() && p.find("walk to the market stall") != std::string::npos) walking = p;
      if (shopping.empty() && p.find("Plan: buy TONIC") != std::string::npos) shopping = p;
    }
    check(a.ach->earned.contains("shopper") && a.ach->earned.contains("trader") && a.ach->earned["shopper"]["by"] == "bot" && !walking.empty() && !shopping.empty(),
          fmt("pack base: the auto-player walks to the stall, buys the tonic, sells the gem and earns both (plans: \"%s\" / \"%s\")", walking.c_str(), shopping.c_str()));
    a.free_all();
    std::filesystem::remove(user_file("achievements.json"));
  }
  { // trading: a shop's "trades" swap goods for goods (no money); the auto-player walks there and barters for "/ev/got/rope"
    Game a;
    std::filesystem::remove(user_file("achievements.json"));
    json r = walk_rec();
    r["pack"]["items"]["pelt"] = {{"shape", "heap"}}, r["pack"]["items"]["rope"] = {{"shape", "stick"}};
    r["pack"]["shops"]["stall"]["trades"] = {{{"from", {{"pelt", 2}}}, {"make", "rope"}}};
    r["achievements"] = {{{"id", "swap"}, {"name", "Fair Swap"}, {"at", "/ev/got/rope"}, {"plan", "trade pelts for a rope"}}};
    open(a, rng, r, true);
    Ach::on(a);
    a.pack->add("pelt", 2);
    json rows = a.pack->rows("stall");
    bool row = rows.size() == 4 && rows[3].value("swap", false) && a.pack->lacks(rows[3]).empty();
    std::string trading;
    double money = a.pack->money;
    for (int f = 0; f < 60 * 30 && !a.ach->earned.contains("swap"); f++) {
      step(a, 1.0f / 60);
      if (trading.empty() && a.plan().find("trade 2 PELT for ROPE") != std::string::npos) trading = a.plan();
    }
    check(row && a.ach->earned.contains("swap") && a.pack->count("rope") == 1 && a.pack->count("pelt") == 0 && a.pack->money == money && !trading.empty(),
          fmt("trading: the stall's trade row swaps 2 PELT for a ROPE, money untouched; the auto-player walks there and barters (plan: \"%s\")", trading.c_str()));
    a.free_all();
    std::filesystem::remove(user_file("achievements.json"));
  }
  { // screen mode: work for money, then the shop button, then buy
    Game a;
    std::filesystem::remove(user_file("achievements.json"));
    json r = screen_rec();
    r["ui"]["menu"]["items"] = {{{"text", "WORK"}, {"do", "earn 2"}}, {{"text", "SHOP"}, {"do", "shop corner"}}, {{"text", "BAG"}, {"do", "bag"}}};
    r["ui"]["hud"] = {{{"kind", "counter"}, {"value", "money"}, {"icon", "gem"}, {"at", {4, 4}}}};
    r["pack"] = {{"money", 0}, {"items", {{"lamp", {{"called", "LAMP"}, {"shape", "ingot"}, {"price", 6}}}}}, {"shops", {{"corner", {{"name", "CORNER SHOP"}, {"sells", {"lamp"}}}}}}};
    r["achievements"] = {{{"id", "lamp"}, {"name", "Lit"}, {"at", "/ev/bought/lamp"}, {"plan", "buy a lamp"}}};
    open(a, rng, r, true);
    Ach::on(a);
    int worked = 0;
    for (int f = 0; f < 60 * 20 && !a.ach->earned.contains("lamp"); f++) {
      step(a, 1.0f / 60);
      if (a.plan().find("press WORK") != std::string::npos) worked++;
    }
    bool earned = a.ach->earned.contains("lamp") && a.pack->count("lamp") >= 1;
    a.ai = false;
    Ui::act(a, "bag");
    bool bag = a.ui->panels.size() == 2 || (a.ui->panels.size() == 1 && a.ui->panels.back().title.rfind("BAG", 0) == 0);
    check(earned && worked > 0 && bag, "pack base: in screen mode the auto-player presses WORK for money, then SHOP, buys the lamp and earns it; BAG shows it");
    a.free_all();
    std::filesystem::remove(user_file("achievements.json"));
  }
}

static void currency_checks(GodotRng& rng) {
  json rec = screen_rec();
  rec["ui"].erase("hud");
  rec["pack"] = pack_spec();
  rec["currency"] = {{"name", "COINS"}, {"cap", 17}, {"rewards", {{"quest", {{"paying_job", 10}}}}}};
  rec["economy"] = {{"panel", false}, {"resources", {{"money", {{"start", 12}}}}}};
  rec["currency_hud"] = {{"source", "wallet"}, {"anchor", "bottom_right"}, {"y", 4}};
  Game game;
  open(game, rng, rec, false);
  auto draw = [&] {
    std::vector<uint8_t> px(276 * 191 * 4);
    Ui::draw(game, px.data(), 276, 191, glm::vec2(-1));
    return px;
  };
  const auto before = draw();
  game.happened("quest", "other");
  bool filtered = game.pack->money == 12;
  game.happened("quest", "paying_job");
  bool rewarded = game.pack->money == 17 && Econ::get(game, "money") == 17 && game.pack->called("money") == "COINS";
  const auto paid = draw();
  Ui::act(game, "buy tonic");
  bool spent = game.pack->money == 7 && game.pack->count("tonic") == 1;
  double accepted = Econ::add(game, "money", 100);
  bool shared_cap = accepted == 10 && game.pack->money == 17 && Econ::get(game, "money") == 17;
  game.pack->restore({{"money", 30}});
  check(filtered && rewarded && spent && shared_cap && game.pack->money == 17,
        "currency: filtered quest rewards, shop spending, economy payouts and restored saves share the capped wallet");
  game.rec["currency_hud"] = {{"enabled", false}, {"source", "wallet"}};
  const auto hidden = draw();
  check(before != paid && paid != hidden && lit(paid, 200, 178, 272, 187) > 0 &&
        lit(hidden, 200, 178, 272, 187) == 0 && game.pack->money == 17 && Ui::native_currency(game, "tower"),
        "currency: the bottom-right display follows the balance and hiding it leaves the wallet available");
  game.rec["currency_hud"] = {{"source", "economy"}, {"label", "CASH"}};
  const auto economy = draw();
  game.rec["currency_hud"] = {{"source", "tower"}, {"label", "CASH"}};
  game.towers = std::make_shared<Towers>();
  game.towers->money = 80;
  const auto towers = draw();
  game.towers->money = 65;
  check(economy != hidden && towers != economy && towers != draw(),
        "currency: economy-only values and the tower treasury can drive the same display");
  game.free_all();

  rec["currency"] = false;
  Game off;
  open(off, rng, rec, false);
  off.happened("quest", "paying_job");
  const double no_reward = off.pack->money;
  Ui::act(off, "earn 20");
  check(no_reward == 12 && off.pack->money == 32,
        "currency: the legacy wallet still works with the optional cap and event rewards disabled");
  off.free_all();
}

static void stage_results_checks(GodotRng& rng) {
  json rec = screen_rec();
  rec.erase("ui");
  rec["goal"] = {0, 0.1, -5};
  rec["items"] = {{{"p", {0, -0.25, -5}}, {"s", {20, 0.5, 20}}, {"c", "#556655"}}};
  rec["results_screen"] = {{"source", "stage"}, {"fields", {"score", json{{"key", "time"}, {"format", "time"}}}}};
  Game shown;
  open(shown, rng, rec, false);
  shown.human_s = 65.25;
  Ui::set(shown, "score", 47);
  shown.player.position = {0, 0.1f, -5};
  steps(shown, 5);
  const bool statistic = Ui::showing_stage_results(shown) && shown.ui->panels.back().text.find("SCORE 47") != std::string::npos &&
                         shown.ui->panels.back().text.find("TIME 1:05.") != std::string::npos;
  steps(shown, 240);
  const bool waited = Ui::showing_stage_results(shown) && Ui::wants_mouse(shown);
  shown.set_ai(true);
  for (int i = 0; i < 60 && shown.state == "win"; ++i) step(shown, 1.0f / 60);
  check(statistic && waited && !Ui::showing_stage_results(shown) && shown.state != "win",
        "results: a stage reports the finished score and time, waits for input and lets the auto-player continue");
  shown.free_all();

  rec["results_screen"] = false;
  Game hidden;
  open(hidden, rng, rec, false);
  hidden.player.position = {0, 0.1f, -5};
  steps(hidden, 5);
  bool plain_end = hidden.state == "win" && !Ui::showing_stage_results(hidden);
  steps(hidden, 240);
  check(plain_end && hidden.state != "win", "results: turning off the panel keeps the original level-clear progression");
  hidden.free_all();
}

void ui_pack_checks() {
  GodotRng timer_rng(9);
  timer_hud_checks(timer_rng);
  currency_checks(timer_rng);
  stage_results_checks(timer_rng);
  ui_checks();
  pack_checks();
}
