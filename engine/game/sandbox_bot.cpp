// game/sandbox_bot.gd (box.bot): the block sandbox's auto-player. No learning and no Claude: a goal loop on the same
// controls as the human (game.want, box.mining / using_, place(), select() / swap(), craft() with the screen open).
// Godot writes it as coroutines that await the sandbox's `ticked` signal, so each step is one game tick; here the same
// code runs on a Windows fiber and every `await` is a plain call that switches back to the game until the next tick
// (Bot::resume). Function names, decisions and the order of every random draw are sandbox_bot.gd's.
#include "achievements.h"
#include "boss.h"
#include "clock.h"
#include "map.h"
#include "game.h"
#include "gdmath.h"
#include "library.h"
#include "log.h"
#include "sandbox.h"
#include "guns.h"
#include "swim.h"
#include "economy.h"
#include "squad.h"
#include <windows.h>
using nlohmann::json;
using namespace gd;

static const glm::ivec3 NONE{0, -999, 0}, UPI{0, 1, 0}, DOWNI{0, -1, 0}, LEFTI{-1, 0, 0}, RIGHTI{1, 0, 0}, FWDI{0, 0, -1}, BACKI{0, 0, 1};
static const glm::ivec3 DIRS[6] = {{1, 0, 0}, {-1, 0, 0}, {0, 1, 0}, {0, -1, 0}, {0, 0, 1}, {0, 0, -1}}; // voxel.gd DIRS
static glm::vec3 mid(glm::ivec3 c) { return glm::vec3(c) + glm::vec3(0.5f, 0, 0.5f); }
static float flat(glm::vec3 a, glm::vec3 b) { return glm::length(glm::vec2(a.x - b.x, a.z - b.z)); }
static bool debug_on() { static bool on = getenv("SANDBOX_DEBUG") && *getenv("SANDBOX_DEBUG"); return on; }
static std::string cs(glm::ivec3 c) { char b[64]; snprintf(b, sizeof b, "(%d, %d, %d)", c.x, c.y, c.z); return b; }

// ---------- the fiber: run() starts it, every wait switches back, the next tick resumes it ----------
struct BotStop {};
static thread_local void* g_main = nullptr; // this thread as a fiber (the game's side)

static void WINAPI fiber_main(void* p) {
  Bot* bot = (Bot*)p;
  try {
    bot->_loop();
  } catch (BotStop&) {
  }
  bot->_done = true;
  for (;;) SwitchToFiber(g_main);
}

void Bot::init(Sandbox* b) {
  box = b, game = b->game, vox = &b->vox;
  const json& spec = game->rec["sandbox"];
  rng = GodotRng((uint64_t)(int64_t)(spec.contains("seed") ? spec["seed"].get<double>() : 1));
}

void Bot::run() {
  kill();
  _restart = false;
  if (!g_main) g_main = IsThreadAFiber() ? GetCurrentFiber() : ConvertThreadToFiber(nullptr);
  _stop = _done = false;
  _fiber = CreateFiber(1 << 20, fiber_main, this);
  resume(); // to its first wait at once, as GDScript runs a coroutine up to its first await
}

void Bot::resume() {
  if (_restart) return run(); // a live rebuild's memory came back: the loop starts again from here, this tick
  if (_fiber && !_done && g_main) SwitchToFiber(_fiber);
}

void Bot::kill() { // the coroutine dropped: its stack unwinds from the wait it is in
  if (!_fiber) return;
  if (!_done && g_main) _stop = true, SwitchToFiber(_fiber);
  DeleteFiber(_fiber);
  _fiber = nullptr;
}

Bot::~Bot() { kill(); }

static void tick_wait(Bot& b) { // `await box.ticked`
  SwitchToFiber(g_main);
  if (b._stop) throw BotStop{};
}

static double ldt(const Sandbox& b) { return fabsf(b.last_dt - 1.0f / 60) < 1e-7f ? 1.0 / 60 : b.last_dt; } // box.last_dt as Godot's double

void Bot::_loop() {
  int fails = 0;
  for (;;) {
    glm::ivec3 at = box->feet();
    bool ok = _plan();
    fails = ok || box->feet() != at ? 0 : fails + 1;
    _release();
    if (fails >= 30) { // safety net (counted like a stuck walk): one job failing on one spot over and over
      fails = 0;
      game->stuck_waits += 1;
      if (debug_on()) _dbg(task + " failed 30 times at " + cs(at) + ": a few steps on");
      _walk_to(game->player.position + glm::vec3(heading) * 3.0f, 1.0f, 4.0);
    }
    tick_wait(*this); // at least one tick between jobs, whatever happened
  }
}

void Bot::_release() {
  game->want = glm::vec3(0);
  box->mining = false;
  box->using_ = false;
  box->set_open(false);
  note.clear();
}

// One tick; false when the job must give up (a hand-back, something hostile within 3 m while it was busy with
// anything but a fight, or dusk fell).
bool Bot::_wait() {
  int e = epoch;
  tick_wait(*this);
  auto is = [&](std::initializer_list<const char*> l) { for (auto* x : l) if (task == x) return true; return false; };
  if (!is({"fight", "flee", "shelter", "night in"}))
    if (MobP t = box->mobs.threat(game->player.position, 3.0f, true); t && !(t == shunned && box->clock < shun_until)) return false;
  if (_evening() && night_box.empty() && !is({"fight", "flee", "shelter", "sleep", "eat", "night in", "hut", "cure", "revive"})) return false;
  if (game->squad && !is({"fight", "flee", "revive"}) && game->squad->downed_near(game->player.position, 40)) return false; // a teammate down: that first (squad.h) // dusk: it waits for the morning
  return e == epoch;
}

bool Bot::_wait_s(double seconds) {
  while (seconds > 0) {
    if (!_wait()) return false;
    seconds -= ldt(*box);
  }
  return true;
}

// Picks the next job from what it carries and what stands around.
bool Bot::_plan() {
  Sandbox& b = *box;
  glm::vec3 me = game->player.position;
  bool inside = _enclosed(b.feet());
  if (b._hits(me)) // shut inside a block (a tree grew round it, it came through a gateway into one): out first
    for (glm::ivec3 c : {b.feet(), b.feet() + UPI})
      if (vox->solid(c) && vox->get_block(c) > 0) {
        task = "dig out";
        keep.erase(c);
        return _mine(c);
      }
  MobP foe = b.mobs.threat(me, 14.0f, true);
  if (foe && foe == shunned && b.clock < shun_until) foe = nullptr; // one it could not get at for 25 s: other things first a while
  if (foe && !inside) { // fight with a weapon or while healthy; otherwise get away
    std::string w = _best("dmg");
    if ((w != "" && b.items[w].dmg >= 4.0f) || b.life.hp > 12) {
      task = "fight";
      return _hunt(foe);
    }
    task = "flee";
    glm::vec3 away = me - foe->p;
    away.y = 0;
    return _walk_to(me + normalized(away) * 14.0f, 1.5f, 6.0);
  }
  if (Squad* s = game->squad.get()) { // squad.h: orders; a downed ally within 40 m revived (hold the revive key there)
    s->bot_orders(*game, foe && !inside ? foe : nullptr);
    if (Squad::Ally* d = s->downed_near(me, 40)) {
      task = "revive", s->doing = "go to revive " + d->name + ", " + std::to_string((int)glm::distance(d->c->p, me)) + " m away";
      if (!_walk_to(d->c->p, 1.2f, 20.0)) return false;
      s->doing = "revive " + d->name, s->bot_hold = true;
      bool ok = _wait_s(s->revive_s() + 0.3);
      s->bot_hold = false;
      return ok;
    }
  }
  if (b.life.pile_near(80.0f) && b.clock > fetch_after && !_evening()) {
    task = "fetch";
    fetch_after = b.clock + 40.0; // one try now and then: a bundle it cannot reach never holds it up
    return _walk_to(b.life.pile->at, 0.8f, 30.0);
  }
  if (std::string cure = Fx::cure_for(b); cure != "") { // poisoned (or worse) with what cures it in the bag (effects.h)
    task = "cure";
    return _eat(cure);
  }
  std::string food = _food();
  if (food == "" && b.life.hunger < 12.0f && !_evening()) { // hungry with nothing to eat: hunt first, else pick fruit
    if (int f = farm != NOWHERE ? _farm() : -1; f >= 0) return f == 1; // its wheat field first, when it has one (sandbox_bot_realm.cpp)
    MobP meal = _prey();
    if (meal) {
      task = "hunt";
      return _hunt(meal);
    }
    std::vector<glm::ivec3> leaves = _in_reach(vox->ids.at("leaves"));
    if (leaves.empty() && b.clock > forage_after) {
      glm::ivec3 tree = _tree();
      forage_after = b.clock + 20.0;
      if (tree.y > -999) {
        task = "forage";
        return _walk_to(glm::vec3(tree) + glm::vec3(1.5f, 0, 0.5f), 1.0f, 20.0);
      }
    }
    if (!leaves.empty()) {
      task = "forage";
      for (size_t i = 0; i < leaves.size() && i < 6; i++) _mine(leaves[i], false);
      _wait_s(0.6);
      return true;
    }
    if (b.life.hunger <= 2.0f) { // starving and nothing here it can catch or pick: food is elsewhere
      task = "wander";
      return _wander();
    }
  }
  if (food != "" && (b.life.hunger <= 14.0f || (b.life.hp <= 12 && b.life.hunger < 18.0f))) {
    task = "eat";
    return _eat(food);
  }
  if (_evening() && b.count("bed") > 0 && _station("bed").y == -999 && night_box.empty()) {
    task = "place bed";
    if (_place_station("bed")) return true; // no floor for it here (a tunnel at dusk): the night walled in instead, below
  }
  if (_evening() && _station("bed").y > -999 && !inside && !(hut && _in_hut(*hut))) { // already in its hut: the night there (no walk out through its walls)
    task = "sleep";
    return _sleep();
  }
  if (_evening() && night_box.empty() && _hut_near()) {
    task = "night in";
    return _night_in();
  }
  if (_evening() || !night_box.empty()) {
    if (night_box.empty() && hut && debug_on()) {
      char t[160];
      snprintf(t, sizeof t, "no hut for the night: roofed %s, %.0f m away", _roofed(*hut) ? "true" : "false", glm::distance(glm::vec3(hut->spot), me));
      _dbg(t);
    }
    task = "shelter";
    return _shelter();
  }
  std::string suit = _best("armour");
  if (suit != "" && (b.armour.empty() || b.items[suit].armour > b.items[b.armour.item].armour)) {
    task = "armour";
    _to_hand(suit);
    game->pitch = 1.2f; // looking up: the button puts it on, nothing else is in front
    _wait();
    return b.use_press();
  }
  if (b.night() && b.count("torch") > 1 && !_lit_near(8.0f)) { // one is kept for a hut
    task = "torch";
    return _torch_here();
  }
  if (_dump()) return true; // a full bag makes nothing: room first (sandbox_bot_realm.cpp)
  Json wanted = _wanted();
  if (!wanted.empty()) {
    task = "craft " + wanted[0]["make"].get<std::string>();
    return _make(wanted[0]);
  }
  for (const char* s : {"workbench", "furnace", "bed"})
    if (b.count(s) > 0 && _station(s) == NONE) {
      task = std::string("place ") + s;
      return _place_station(s);
    }
  if (int done = _for_goal(); done >= 0) return done == 1;
  MobP prey = _prey();
  if (prey) {
    task = "hunt";
    return _hunt(prey);
  }
  MobP pet = _pet();
  if (pet) {
    task = "tame";
    return _tame(pet);
  }
  std::vector<glm::ivec3> needles = _needles();
  if (!needles.empty()) {
    task = "gather";
    for (size_t i = 0; i < needles.size() && i < 8; i++) _mine(needles[i], false);
    _wait_s(0.6);
    return true;
  }
  if (b.count("log") + b.count("planks") / 4.0 < (_tier("pick") < 1 ? 5.0 : 1.0) || (!_hut_near() && _blocks() >= 30 && b.count("planks") + b.count("log") * 4 < 20)) {
    task = "chop"; // wood for a hut's door, bench and chest
    return _chop();
  }
  if (!cycle.count("hut") && !cycle.count("hut_later") && _hut_ready()) {
    task = "hut";
    return _hut();
  }
  if (!cycle.count("dug") || (b.day < 0.33 && !_hut_near() && !_hut_ready())) { // more stone for a hut before dark
    task = "dig";
    return _dig();
  }
  if (!b.village.empty() && cycle.count("hut") && b.day < 0.4 && visited_day != (int)floor(b.clock / 600.0) && glm::distance(b.village.center, me) < 90.0f) {
    visited_day = (int)floor(b.clock / 600.0);
    task = "visit village";
    if (_walk_to(b.village.center, 3.0f, 30.0))
      for (auto c : std::vector<MobP>(b.mobs.live))
        if (json_get(c->k(), "behaviour", "") == "villager" && glm::distance(c->p, game->player.position) < 14.0f) {
          _look(c->p + glm::vec3(0, 1.5f, 0), 1.5);
          _wait_s(1.5);
          break;
        }
    return true;
  }
  task = "wander";
  return _wander();
}

// ---------- what to make ----------
int Bot::_tier(const std::string& tool) const {
  int best = 0;
  for (auto& s : box->inv)
    if (!s.empty() && box->items.at(s.item).tool == tool) best = std::max(best, box->items.at(s.item).tier);
  return best;
}

Json Bot::_wanted() {
  Sandbox& b = *box;
  auto c = [&](const char* item) { return b.count(item); };
  int pick = _tier("pick");
  std::string aim = Ach::aim(*game), worn = aim == "/repaired" ? _worn() : "";
  std::vector<std::pair<std::string, bool>> wants; // the achievement's thing first (nothing extra with achievements off); taming keeps the raw meat
  if (aim.rfind("/crafted/", 0) == 0) wants.push_back({aim.substr(9), true});
  if (worn != "") wants.push_back({worn, true}); // a second one to mend the worn one with
  if (aim == "/shot") wants.push_back({"bow", c("bow") == 0}), wants.push_back({"arrow", b.bow.arrow() == ""});
  std::pair<const char*, bool> usual[] = {
      {"planks", c("log") > 0 && c("planks") < 16}, {"stick", c("stick") < 4 && c("planks") >= 2},
      {"workbench", c("workbench") == 0 && _station("workbench") == NONE}, {"wood_pick", pick < 1},
      {"wood_axe", _tier("axe") < 1 && pick >= 1 && c("planks") >= 5}, {"wood_sword", _tier("sword") < 1 && pick >= 1 && c("planks") >= 4},
      {"stone_pick", pick < 2 && c("cobble") >= 3}, {"stone_sword", _tier("sword") < 2 && pick >= 2 && c("cobble") >= 5},
      {"cooked_meat", c("raw_meat") > 0 && c("stick") > 1 && aim != "/tamed"}, {"furnace", pick >= 2 && c("furnace") == 0 && _station("furnace") == NONE},
      {"torch", c("torch") < 4 && c("copper_ore") > 0 && (c("copper_ore") > 1 || c("torch") == 0)},
      {"copper_ingot", pick < 3 && c("copper_ingot") < 3 && c("copper_ore") > 1}, {"copper_pick", pick < 3},
      {"iron_ingot", pick < 4 && c("iron_ingot") < 3}, {"iron_pick", pick < 4}, {"stone_axe", _tier("axe") < 2 && pick >= 2 && c("cobble") >= 28},
      {"crystal_lamp", aim.rfind("/ev/", 0) != 0 && aim != "/mined/ember_ore"}, {"cloth", c("fibre") >= 4 && c("cloth") < 3 && !_has_bed()}, {"bed", !_has_bed()}, // crystal kept for the lamp and sigil
      {"hide_armour", b.armour.empty() && c("hide_armour") == 0}, {"copper_armour", pick >= 3 && _armour() < 8}};
  for (auto& [make, ok] : usual) wants.push_back({make, ok});
  Json want = Json::array();
  for (auto& [make, ok] : wants) {
    if (!ok) continue;
    for (auto& r : b.recipes) {
      if (r["make"] != make) continue;
      bool all = true;
      for (auto& [k, n] : r["from"].items()) all = all && b.count(k) >= n.get<int>();
      std::string at = r.value("at", "");
      if (all && (at != "furnace" || b.bench.has_fuel()) && (at == "" || b.near(at) || (b.clock > make_after && _station(at) != NONE))) want.push_back(r); // no fuel: no smelting (it would try forever)
    }
  }
  return want;
}

// ---------- the achievement it aims at (achievements.cpp Ach::aim; none with achievements off) ----------
// The first achievement not earned yet, once survival, gear and crafting (its own thing is first in _wanted) leave
// room: the job that brings it closer, or -1 to let the usual jobs (chop, hut, dig, wander) run.
int Bot::_for_goal() {
  std::string aim = Ach::aim(*game);
  if (int r = _for_realm(aim); r >= 0) return r; // realm travel (sandbox_bot_realm.cpp; never with achievements off at home)
  if (aim.empty()) return -1;
  if (int r = swim_job(*this, aim); r >= 0) return r; // /ev/swam, /ev/dived: into deep water (swim.cpp)
  Sandbox& b = *box;
  auto hunt = [&]() -> int {
    MobP m = _prey(true);
    if (!m) return -1;
    task = "hunt";
    return _hunt(m) ? 1 : 0;
  };
  auto dig = [&]() -> int {
    if (_tier("pick") < 1) return -1;
    task = "dig";
    return _dig() ? 1 : 0;
  };
  if (aim == "/eaten") {
    std::string food = _food();
    if (food != "" && b.life.hunger < Survival::MAX) {
      task = "eat";
      return _eat(food) ? 1 : 0;
    }
    return hunt();
  }
  if (aim == "/killed") return hunt();
  if (aim == "/level" || aim == "/repaired") { // experience: kills and ore (a repair costs a level)
    if (aim == "/repaired" && _repair()) return 1;
    if (aim == "/repaired" && b.life.level() >= (int)json_get(b.repair, "levels", 0.0).get<double>()) return -1; // a tool still to wear down
    int h = hunt();
    return h >= 0 ? h : dig();
  }
  if (aim == "/placed") {
    if (_material() == "") return -1;
    task = "build";
    return _build() ? 1 : 0;
  }
  if (aim == "/tamed") {
    if (MobP pet = _pet()) {
      task = "tame";
      return _tame(pet) ? 1 : 0;
    }
    MobP best;
    glm::vec3 me = game->player.position;
    for (auto& c : b.mobs.live)
      if (c->mode != "dead" && !c->tame && json_get(c->k(), "tameable", false).get<bool>() && !b.mobs.hostile(*c) && glm::distance(c->p, me) < 60.0f &&
          (!best || glm::distance(c->p, me) < glm::distance(best->p, me)))
        best = c;
    if (!best) { // none round here: on to where there may be some
      task = "wander";
      return _wander() ? 1 : 0;
    }
    if (b.clock < hunt_after) return -1;
    if (b.count(json_get(best->k(), "tame_food", "").get<std::string>()) < (int)json_get(best->k(), "feeds", 1.0).get<double>() + 1) return hunt(); // its food first
    task = "tame";
    return _walk_to(best->p, 10.0f, 20.0) ? 1 : 0;
  }
  if (aim == "/shot") {
    if (b.count("bow") > 0 && b.bow.arrow() != "") {
      task = "shoot";
      return _shoot() ? 1 : 0;
    }
    std::vector<glm::ivec3> needles = b.count("fibre") < 3 ? _in_reach(vox->ids.at("needles")) : std::vector<glm::ivec3>{};
    if (needles.empty()) return -1;
    task = "gather"; // pine needles give the fibre for a bow string and arrows
    for (size_t i = 0; i < needles.size() && i < 8; i++) _mine(needles[i], false);
    _wait_s(0.6);
    return 1;
  }
  if (aim == "/mined/log") {
    task = "chop";
    return _chop() ? 1 : 0;
  }
  if (aim.rfind("/mined/", 0) == 0) return dig();
  if (aim.rfind("/crafted/", 0) == 0) { // what its recipe still lacks: meat from a hunt, ore from digging
    std::string make = aim.substr(9);
    for (auto& r : b.recipes) {
      if (r["make"] != make) continue;
      for (auto& [k, n] : r["from"].items()) {
        if (b.count(k) >= n.get<int>()) continue;
        if (k == "raw_meat") return hunt();
        if ((k.ends_with("_ore") || k.ends_with("_ingot")) && _tier("pick") >= 2) return dig();
      }
    }
  }
  return -1;
}

// A worn tool it carries only one of; one it can make a second of now comes first.
std::string Bot::_worn() const {
  std::string first;
  for (auto& s : box->inv) {
    if (s.empty() || !s.wear || box->items.at(s.item).tool.empty() || *s.wear >= box->items.at(s.item).uses) continue;
    if (std::count_if(box->inv.begin(), box->inv.end(), [&](const Slot& t) { return t.item == s.item; }) > 1) continue;
    for (auto& r : box->recipes)
      if (r["make"] == s.item && box->lacks(r) == "") return s.item;
    if (first == "") first = s.item;
  }
  return first;
}

// Two tools of one kind, one worn, alone in the bag's grid: the mended one taken (costs the repair's levels).
bool Bot::_repair() {
  Sandbox& b = *box;
  if (b.life.level() < (int)json_get(b.repair, "levels", 0.0).get<double>()) return false;
  for (int i = 0; i < Sandbox::SLOTS; i++)
    for (int j = i + 1; j < Sandbox::SLOTS; j++) {
      const Slot &x = b.inv[i], &y = b.inv[j];
      if (x.empty() || x.item != y.item || !x.wear || !y.wear || b.items.at(x.item).tool.empty()) continue;
      int uses = b.items.at(x.item).uses;
      if (*x.wear >= uses && *y.wear >= uses) continue;
      task = "repair";
      b.set_open(true);
      b.bench.grid[0] = x, b.bench.grid[1] = y, b.inv[i] = {}, b.inv[j] = {};
      if (!_wait_s(0.6)) return false; // _release shuts the bag: both go back
      bool ok = b.bench.take(true);
      _wait_s(0.3);
      b.set_open(false);
      return ok;
    }
  return false;
}

// Blocks put down round it and broken again (a block placed counts), up to four a time; nowhere: a few steps on.
bool Bot::_build() {
  glm::ivec3 f = box->feet();
  int put = 0;
  for (glm::ivec3 d : {heading, glm::ivec3(heading.z, 0, -heading.x), -heading, glm::ivec3(-heading.z, 0, heading.x)}) {
    glm::ivec3 cell = f + d * 2;
    std::string m = _material();
    if (m != "" && vox->get_block(cell) == 0 && vox->solid(cell + DOWNI) && !keep.count(cell) && _place(cell, m)) put++, _mine(cell, false);
  }
  _wait_s(0.4); // the blocks fly back in
  if (put == 0) heading = glm::ivec3(heading.z, 0, -heading.x), _walk_to(game->player.position + glm::vec3(heading) * 3.0f, 1.0f, 4.0);
  return put > 0;
}

// One arrow: the bow drawn a full second looking a little up, then let go.
bool Bot::_shoot() {
  Sandbox& b = *box;
  if (!_to_hand("bow")) return false;
  game->want = glm::vec3(0);
  game->pitch = 0.3f;
  b.using_ = true;
  bool ok = _wait_s(1.1);
  b.using_ = false;
  return _wait() && ok;
}

// Where a workbench or furnace it placed stands (still there, within 48 m); NONE if none.
glm::ivec3 Bot::_station(const std::string& name) const {
  glm::ivec3 best = NONE;
  auto id = vox->ids.find(name);
  for (auto& [s, n] : stations)
    if (n == name && id != vox->ids.end() && vox->get_block(s) == id->second && glm::distance(glm::vec3(s), game->player.position) < 48.0f) best = s;
  return best;
}

bool Bot::_make(const Json& r_in) {
  Json r = r_in;
  Sandbox& b = *box;
  std::string at = r.value("at", "");
  if (at != "" && !b.near(at)) {
    glm::ivec3 s = _station(at);
    if (!_walk_to(mid(s), 2.0f) || !b.near(at)) {
      make_after = b.clock + 30.0; // the bench cannot be reached from here: other things first
      return false;
    }
  }
  if (at != "") _look(glm::vec3(_station(at).y > -999 ? _station(at) : b.feet()) + glm::vec3(0.5f, 0.6f, 0.5f), 0.8);
  b.set_open(true, at == "workbench" ? "bench" : "");
  if (at != "furnace") b.bench.show_ghost(r); // the pattern shows in the grid, as the recipe helper shows it to a player
  if (!_wait_s(0.6)) return false;
  bool ok = b.craft(r); // the same ingredients the grid would take, straight from the bag
  _wait_s(0.3);
  b.set_open(false);
  return ok;
}

// The item it carries with the most of a value ("dmg", "armour"); "" = none above the bare hand's.
std::string Bot::_best(const std::string& what) const {
  std::string best;
  float most = what == "dmg" ? 1.0f : 0.0f;
  for (auto& s : box->inv) {
    if (s.empty()) continue;
    const Item& it = box->items.at(s.item);
    float v = what == "dmg" ? (it.block > 0 ? 0.0f : it.dmg) : (float)it.armour; // a block's entry has no dmg (0)
    if (v > most) most = v, best = s.item;
  }
  return best;
}

int Bot::_armour() const { return box->armour.empty() ? 0 : box->items.at(box->armour.item).armour; }
bool Bot::_has_bed() const { return box->count("bed") > 0 || _station("bed").y > -999; }

// Pine needles in reach while it has no bed and not the fibre for one.
std::vector<glm::ivec3> Bot::_needles() const {
  if (_has_bed() || box->count("fibre") + box->count("cloth") * 4 >= 12 || _tier("pick") < 2) return {};
  return _in_reach(vox->ids.at("needles"));
}

// Blocks of a kind it can see within reach.
std::vector<glm::ivec3> Bot::_in_reach(int id) const {
  std::vector<glm::ivec3> found;
  glm::ivec3 e = floor3(box->eye());
  for (int dy = -2; dy < 4; dy++)
    for (int dz = -4; dz < 5; dz++)
      for (int dx = -4; dx < 5; dx++) {
        glm::ivec3 cell = e + glm::ivec3(dx, dy, dz);
        if (vox->get_block(cell) == id && _face(cell).x < INF) found.push_back(cell);
      }
  return found;
}

// Evening and night: from a while before dusk (day 0.42: time to walk back to its hut) until the light is back.
bool Bot::_evening() const { return box->realm.here.empty() && (box->day > 0.42 || box->daylight() < 0.5f); } // a realm's light never changes

// Walks to its bed; at night looks at it and presses use; before that it waits beside it.
bool Bot::_sleep() {
  glm::ivec3 bed = _station("bed");
  if (!_walk_to(mid(bed), 2.0f, 30.0)) return false;
  if (!box->night()) return _wait_s(1.0);
  _look(glm::vec3(bed) + glm::vec3(0.5f, 0.9f, 0.5f), 1.0);
  if (!box->use_press()) {
    _wait_s(1.0);
    return false;
  }
  return _wait_s(Survival::SLEEP_TIME + 0.3);
}

bool Bot::_enclosed(glm::ivec3 c) const {
  for (auto& d : DIRS)
    if (d.y == 0 && (!vox->solid(c + d) || !vox->solid(c + d + UPI))) return false;
  return vox->solid(c + UPI * 2);
}

// No bed: it digs straight down three blocks, fills any open side, and puts a block over its head; it waits there
// until morning (out to eat when hungry), then takes the roof off and digs steps up the way it faces.
bool Bot::_shelter() {
  if (!_evening()) return _climb_out();
  glm::ivec3 c = box->feet();
  if (!_enclosed(c)) {
    if (night_box.empty()) {
      _walk_to(mid(c), 0.12f, 2.0);
      for (int k = 0; k < 3; k++) {
        glm::ivec3 below = box->feet() + DOWNI;
        int id = vox->get_block(below);
        if (id == vox->ids.at("water") || id == vox->ids.at("deepstone") || keep.count(below) || !_mine(below, false)) break;
        _wait_s(0.4); // dropping in
      }
      c = box->feet();
      night_box.push_back(c); // the floor: where the steps out start
    }
    glm::ivec3 sideways(heading.z, 0, -heading.x);
    for (glm::ivec3 cell : {c + heading, c - heading, c + sideways, c - sideways})
      for (int y = 0; y < 2; y++)
        if (!vox->solid(cell + UPI * y) && _place(cell + UPI * y, _material())) keep.insert(cell + UPI * y);
    glm::ivec3 roof = c + UPI * 2;
    if (!vox->solid(roof) && _place(roof, _material())) keep.insert(roof);
    if (!_enclosed(box->feet())) {
      night_box.clear();
      return false;
    }
  }
  if (box->count("torch") > 0 && !_lit_near(1.5f)) { // a torch at its feet: the night in the hole is not a black screen
    _to_hand("torch");
    game->pitch = -1.4f;
    _wait_s(0.3);
    box->place();
  }
  while (_evening()) {
    if (!_wait_s(2.0)) return false;
    if (box->life.hunger <= 14.0f && _food() != "") return true; // eat, then back in here
  }
  return _climb_out();
}

std::string Bot::_material() const {
  for (const char* m : {"cobble", "stone_bricks", "dirt", "planks"}) // never sand or gravel: they fall
    if (box->count(m) > (std::string(m) == "planks" ? 10 : 0)) return m;
  return "";
}

// Morning: the roof off, steps dug up along its heading, out.
bool Bot::_climb_out() {
  glm::ivec3 c = box->feet();
  for (auto& d : DIRS)
    for (int y = 0; y < 3; y++) keep.erase(c + d + UPI * y);
  keep.erase(c + UPI * 2);
  night_box.clear();
  _mine(c + UPI * 2);
  for (int k = 1; k < 4; k++) {
    glm::ivec3 step = c + heading * k + UPI * k;
    for (int y : {0, 1}) _mine(step + UPI * y, false);
    _mine(step + UPI * 2 - heading, false);
  }
  return _walk_to(mid(c + heading * 4), 0.6f, 15.0);
}

// A tameable creature worth feeding: none yet tamed, its food carried enough times over, within 14 m.
MobP Bot::_pet() const {
  if (box->mobs.count("tame") > 0 || box->clock < hunt_after) return nullptr;
  for (auto& c : box->mobs.live) {
    const Json& k = c->k();
    if (c->mode != "dead" && !c->tame && json_get(k, "tameable", false).get<bool>() &&
        box->count(json_get(k, "tame_food", "").get<std::string>()) >= (int)json_get(k, "feeds", 1.0).get<double>() + 1 &&
        glm::distance(c->p, game->player.position) < 14.0f && !box->mobs.hostile(*c))
      return c;
  }
  return nullptr;
}

// Walks up to it, its food in hand, and presses use until it is tamed (20 s at most).
bool Bot::_tame(MobP c) {
  double until = box->clock + 20.0;
  int e = epoch;
  while (!c->tame && c->mode != "dead" && box->clock < until && e == epoch) {
    if (flat(c->p, game->player.position) > 2.0f) {
      _walk_to(c->p, 1.6f, 0.5);
      if (!_wait()) break;
      continue;
    }
    game->want = glm::vec3(0);
    _to_hand(json_get(c->k(), "tame_food", Json("")).get<std::string>()); // never a const [] on a missing key (undefined)
    _look(c->p + glm::vec3(0, json_get(c->k(), "h", 1.0).get<float>() * 0.5f, 0), 0.25);
    box->use_press();
    if (!_wait_s(0.4)) break;
  }
  if (!c->tame) hunt_after = box->clock + 30.0;
  return c->tame;
}

// The best food it carries ("" = none): cooked first, raw last.
std::string Bot::_food() const {
  std::string best;
  for (auto& s : box->inv)
    if (!s.empty() && box->items.at(s.item).food > (best.empty() ? 0 : box->items.at(best).food)) best = s.item;
  return best;
}

int Bot::_food_count() const {
  int n = 0;
  for (auto& s : box->inv) n += !s.empty() && box->items.at(s.item).food > 0 ? s.n : 0;
  return n;
}

// Food in hand, the use button held until one is eaten.
bool Bot::_eat(const std::string& food) {
  _to_hand(food);
  int before = box->count(food);
  box->using_ = true;
  bool ok = _wait_s(Survival::EAT_TIME + 0.2);
  box->using_ = false;
  return ok && box->count(food) < before;
}

// A passive creature worth hunting: only when it carries under 3 food, within 24 m, and not right after a failed hunt.
MobP Bot::_prey(bool any) const {
  if ((_food_count() >= 3 && !any) || box->clock < hunt_after) return nullptr;
  MobP best;
  glm::vec3 p = game->player.position;
  float range = _food_count() == 0 ? 40.0f : 24.0f;
  for (auto& c : box->mobs.live)
    if (c->mode != "dead" && json_get(c->k(), "behaviour", "passive") == "passive" && glm::distance(c->p, p) < range && (!best || glm::distance(c->p, p) < glm::distance(best->p, p))) best = c;
  return best;
}

// Runs it down and swings at it (best weapon in hand) until it falls; gives up after 25 s.
bool Bot::_hunt(MobP c) {
  Sandbox& b = *box;
  if (json_get(c->k(), "behaviour", "") == "dragon" && !Ach::aim(*game).empty()) return _dragon_fight(c); // the bells bring it down (Ashfall)
  if (glm::ivec3 g = b.realm.middle("kiln") + glm::ivec3(0, 0, -3); b.realm.here == "kiln" && b.life.hp <= 12 && flat(mid(g), game->player.position) < 12.0f) { // hurt, by the way home: through it
    task = "flee";
    trail.clear();
    for (int i = 0; i < 60 && b.realm.here == "kiln"; i++) _walk_to(mid(g), 0.15f, 0.15);
    return true;
  }
  if (json_get(c->k(), "behaviour", "") == "dragon" && b.bow.arrow() != "" && _to_hand("bow")) return _shoot_at(c); // a flyer out of reach: the bow
  std::string weapon;
  auto dmg = [&](const std::string& it) { const Item* i = b.item(it); return i ? (i->block > 0 ? 1.0f : i->dmg) : 1.0f; };
  for (auto& s : b.inv)
    if (!s.empty() && dmg(s.item) > dmg(weapon)) weapon = s.item;
  if (std::string gun = game->guns ? game->guns->bot_gun() : ""; gun != "") weapon = gun; // a gun with rounds first (guns.h)
  if (weapon != "") _to_hand(weapon);
  double until = b.clock + 25.0, hp0 = c->hp;
  int e = epoch;
  while (c->mode != "dead" && b.clock < until && e == epoch) {
    if (Boss::Advice adv = Boss::advise(b.mobs, game->player.position, Sandbox::REACH - 1.5f); adv.on && json_get(c->k(), "behaviour", "") == "boss") { // boss_phases: out of the marks, in at the openings
      note = adv.words, note_for = task, until = b.clock + 25.0;
      game->want = glm::vec3(adv.go.x, 0, adv.go.z);
      b.mining = adv.swing && _look(c->p + glm::vec3(0, json_get(c->k(), "h", 1.0).get<float>() * 0.5f, 0), 0.1);
      if (!_wait()) break;
      continue;
    }
    glm::vec3 body = c->p + glm::vec3(0, json_get(c->k(), "h", 1.0).get<float>() * 0.5f, 0);
    float across = flat(c->p, game->player.position);
    if (!(game->guns && game->guns->in_range(*c)) && (across > 2.0f || (fabsf(c->p.y - game->player.position.y) > 1.5f && (across > 1.0f || glm::distance(body, b.eye()) > Sandbox::REACH - 1.2f)))) { // a gun in reach fires from here; right over or under it, in reach: a swing (a walk there goes nowhere)
      b.mining = false;
      _walk_to(c->p, 1.6f, 0.5);
      if (!_wait()) break; // at least a tick each time round, whatever the walk did
      continue;
    }
    game->want = glm::vec3(0);
    _look(c->p + glm::vec3(0, json_get(c->k(), "h", 1.0).get<float>() * 0.5f, 0), 0.25);
    b.mining = true;
    if (!_wait()) break;
  }
  b.mining = false;
  if (c->mode != "dead") {
    hunt_after = b.clock + 30.0;
    if (c->hp >= hp0 && b.clock >= until) shunned = c, shun_until = b.clock + 60.0; // 25 s and not one hit: out of its reach (and it of ours), left alone a while
    return false;
  }
  _wait_s(0.6); // the meat flies in
  return true;
}

// Arrows at a flyer it cannot reach: a full draw (1 s) with the eyes on where it will be, then let go.
bool Bot::_shoot_at(MobP c) {
  Sandbox& b = *box;
  double until = b.clock + 25.0;
  int e = epoch;
  game->want = glm::vec3(0);
  float speed = b.bow.data["bow"]["shot"][1].get<float>();
  while (c->mode != "dead" && b.clock < until && e == epoch && b.bow.arrow() != "" && b.held() == "bow") {
    b.using_ = true;
    double drawn = b.clock + 1.0;
    while (b.clock < drawn && e == epoch) {
      glm::vec3 m = c->p + glm::vec3(0, json_get(c->k(), "h", 1.0).get<float>() * 0.5f, 0);
      float t = glm::distance(m, b.eye()) / speed;
      _look(m + c->v * t + glm::vec3(0, 0.5f * Bow::GRAVITY * t * t, 0), b.last_dt * 0.5);
      if (!_wait()) break;
    }
    b.using_ = false; // let go: the arrow flies
    if (!_wait()) break;
  }
  b.using_ = false;
  if (c->mode != "dead") {
    hunt_after = b.clock + 30.0;
    return false;
  }
  return true;
}

// Enough to start a roofed hut with a door: 30 blocks and 20 planks' worth of wood.
bool Bot::_hut_ready() const { return _blocks() >= 30 && box->count("planks") + box->count("log") * 4 >= 20; }

std::string Bot::_around() const {
  std::string out;
  glm::ivec3 c = box->feet();
  for (int y = -1; y < 3; y++) {
    for (int z = -1; z < 2; z++)
      for (int x = -1; x < 2; x++) {
        glm::ivec3 at = c + glm::ivec3(x, y, z);
        int id = vox->get_block(at);
        out += id == 0 ? "." : keep.count(at) ? "K" : id > 0 ? vox->defs[id]["name"].get<std::string>().substr(0, 1) : "?";
      }
    out += "|";
  }
  return out;
}

void Bot::_dbg(const std::string& text) const {
  if (debug_on()) log_line("bot: %s", text.c_str());
}

int Bot::_blocks() const { return box->count("cobble") + box->count("dirt") + box->count("stone_bricks") + std::max(0, box->count("planks") - 10); }

// ---------- hands and eyes ----------
// Takes an item in hand: selects its hotbar slot, or swaps it from the bag into the slot in hand.
bool Bot::_to_hand(const std::string& item) {
  for (int i = 0; i < Sandbox::SLOTS; i++)
    if (box->inv[i].item == item && !item.empty()) {
      if (i < 9) {
        if (box->sel != i) box->select(i);
      } else box->swap(i, box->sel);
      return true;
    }
  return false;
}

// The quickest thing it carries for breaking this block, in hand.
void Bot::_tool_for(int id) {
  std::string best;
  double t = box->mine_time(id, "");
  for (auto& s : box->inv)
    if (!s.empty() && !box->items.at(s.item).tool.empty() && box->mine_time(id, s.item) < t - 0.01) t = box->mine_time(id, s.item), best = s.item;
  if (best != "") _to_hand(best);
}

// Turns the eyes onto a point (at most 4 rad/s, eased); true when there.
bool Bot::_look(glm::vec3 p, double limit) {
  double spent = 0;
  while (spent < limit) {
    glm::vec3 d = p - box->eye();
    float want_yaw = atan2f(-d.x, -d.z), want_pitch = atan2f(d.y, glm::length(glm::vec2(d.x, d.z)));
    float dy = angle_difference(game->yaw, want_yaw), dp = want_pitch - game->pitch;
    if (fabsf(dy) < 0.02f && fabsf(dp) < 0.02f) return true;
    float most = (task == "hut" ? 7.0f : 4.0f) * box->last_dt; // building is brisk
    game->yaw = wrapf(fabsf(dy) > 0.05f ? game->yaw + std::clamp(dy * 10.0f * box->last_dt, -most, most) : game->yaw + dy, (float)-PI, (float)PI);
    game->pitch = std::clamp(game->pitch + (fabsf(dp) > 0.05f ? std::clamp(dp * 10.0f * box->last_dt, -most, most) : dp), -1.4f, 1.4f);
    if (!_wait()) return false;
    spent += ldt(*box);
  }
  return true;
}

// A point just inside the face of a block that the eyes can see (a face against air, turned towards the eyes,
// within reach); INF when none.
glm::vec3 Bot::_face(glm::ivec3 cell, bool of_block) const {
  glm::vec3 best(INF), e = box->eye();
  for (auto& d : DIRS) {
    glm::ivec3 front = cell + d;
    if (vox->_opaque[std::max(0, vox->get_block(front))] == 1) continue;
    glm::vec3 p = glm::vec3(cell) + glm::vec3(0.5f) + glm::vec3(d) * (of_block ? 0.46f : 0.54f);
    if (glm::dot(glm::vec3(d), e - p) > 0 && glm::distance(p, e) < Sandbox::REACH - 0.2f && glm::distance(p, e) < glm::distance(best, e)) best = p;
  }
  return best;
}

// Breaks one block: the right tool in hand, crosshair on it, the button held until it gives. A block in the way
// is broken first (unless `clear` is false or it is something it built).
bool Bot::_mine(glm::ivec3 cell, bool clear) {
  for (int attempt = 0; attempt < 4; attempt++) {
    int id = vox->get_block(cell);
    if (id == 0 || (id > 0 && vox->_solid[id] == 0 && !vox->defs[id].value("target", true))) return true;
    if (id < 0 || box->mine_time(id, "") >= INF || keep.count(cell)) return false;
    glm::vec3 at = _face(cell);
    if (at.x >= INF) at = glm::vec3(cell) + glm::vec3(0.5f);
    _tool_for(id);
    if (!_look(at)) return false;
    Voxel::Hit hit = box->look();
    if (hit.id < 0) return false;
    glm::ivec3 target = hit.cell;
    if (target != cell && (!clear || keep.count(target))) return false;
    _tool_for(hit.id);
    box->mining = true;
    double spent = 0;
    while (vox->get_block(target) == hit.id && spent < 30.0) {
      if (!_wait()) {
        box->mining = false;
        return false;
      }
      spent += ldt(*box);
      Voxel::Hit now = box->look();
      if (now.id < 0 || now.cell != target) break; // the view slipped: aim again
    }
    box->mining = false;
    if (target == cell && vox->get_block(cell) == 0) return true;
  }
  return vox->get_block(cell) == 0;
}

// Puts a block of an item at a cell, against a face of a neighbour it can see.
bool Bot::_place(glm::ivec3 cell, const std::string& item) {
  int here = vox->get_block(cell);
  if (!(here == 0 || here == vox->ids.at("water")) || box->count(item) == 0) return false;
  if (box->_inside(cell) && task == "hut") return false; // building a hut it never steps aside (into a wall); that block waits
  if (box->_inside(cell)) {
    glm::vec3 away = game->player.position - mid(cell);
    away.y = 0;
    _walk_to(mid(cell) + normalized(away) * 1.8f, 0.4f, 4.0);
  }
  glm::vec3 best(INF), e = box->eye();
  for (glm::ivec3 d : {DOWNI, LEFTI, RIGHTI, FWDI, BACKI, UPI}) {
    glm::ivec3 support = cell + d;
    if (vox->_opaque[std::max(0, vox->get_block(support))] == 0) continue;
    glm::vec3 p = glm::vec3(cell) + glm::vec3(0.5f) + glm::vec3(d) * 0.54f;
    if (glm::dot(glm::vec3(-d), e - p) <= 0 || glm::distance(p, e) >= Sandbox::REACH - 0.2f) continue;
    Voxel::Hit seen = vox->ray(e, normalized(p - e), Sandbox::REACH); // nothing else in the way of that face
    if (seen.id >= 0 && seen.cell == support && seen.cell + seen.normal == cell && (best.x >= INF || (d == DOWNI && best.y > p.y + 0.4f))) best = p;
  }
  if (best.x >= INF) {
    if (debug_on()) _dbg("place " + cs(cell) + ": no face seen from " + cs(box->feet()));
    return false;
  }
  _to_hand(item);
  if (!_look(best)) return false;
  Voxel::Hit hit = box->look();
  if (hit.id < 0 || hit.cell + hit.normal != cell) {
    if (debug_on()) _dbg("place " + cs(cell) + ": crosshair elsewhere from " + cs(box->feet()));
    return false;
  }
  _wait_s(task == "hut" ? 0.06 : 0.15);
  return box->place();
}

// ---------- walking ----------
// Walks to a point (flat distance under `near`), a column at a time: it climbs a one-block step (breaking head
// room above it when needed), breaks what blocks the way when it cannot climb, and walks off drops. Gives up
// (false) after `limit` seconds or when no way on works.
bool Bot::_walk_to(glm::vec3 target, float near, double limit) {
  double spent = 0, stall = 0, detour_t = 0;
  float best = INF;
  bool told = false;
  glm::ivec3 detour(0), last_c = NONE, last_step(0), detour_c(0);
  while (spent < limit) {
    glm::vec3 p = game->player.position;
    glm::vec2 fl(target.x - p.x, target.z - p.z);
    if (glm::length(fl) < near) return true;
    glm::ivec3 c = box->feet();
    glm::ivec3 step(fabsf(fl.x) >= 0.5f ? signi(roundi(fl.x)) : 0, 0, fabsf(fl.y) >= 0.5f ? signi(roundi(fl.y)) : 0);
    if (step.x != 0 && step.z != 0 && !(_open(c + glm::ivec3(step.x, 0, 0)) && _open(c + glm::ivec3(0, 0, step.z)) && _open(c + step)))
      step = fabsf(fl.x) > fabsf(fl.y) ? glm::ivec3(step.x, 0, 0) : glm::ivec3(0, 0, step.z);
    if (step == glm::ivec3(0)) step = fabsf(fl.x) > fabsf(fl.y) ? glm::ivec3((int)sign(fl.x), 0, 0) : glm::ivec3(0, 0, (int)sign(fl.y));
    if (c == last_c) step = last_step; // keep the step chosen in this column, or two half-wanted steps fight
    last_c = c, last_step = step;
    if (detour_t > 0) { // going round something it may not or cannot break (what it built), along it until the way is free
      detour_t -= ldt(*box);
      if (c != detour_c && !_kept(c + step)) detour_t = 0;
      else step = detour;
    }
    glm::ivec3 next = c + step;
    bool jump = false, blocked = false;
    if (vox->solid(next)) { // a step up: needs room over it and over our own head
      for (glm::ivec3 need : {c + UPI * 2, next + UPI * 2, next + UPI})
        if (vox->solid(need) && !_mine(need) && vox->solid(need)) {
          blocked = true;
          break;
        }
      jump = vox->solid(next) && !vox->solid(next + UPI) && !vox->solid(next + UPI * 2) && !vox->solid(c + UPI * 2);
    } else if (vox->solid(next + UPI)) blocked = !_mine(next + UPI) && vox->solid(next + UPI);
    if (blocked) {
      glm::ivec3 side(-step.z, 0, step.x);
      if (glm::dot(glm::vec2(side.x, side.z), fl) < 0) side = -side; // round on the side the target is
      detour = _passable(c + side) ? side : _passable(c - side) ? -side : -step;
      detour_t = 4.0;
      detour_c = c;
      if (!_wait()) return false;
      spent += ldt(*box);
      continue;
    }
    glm::vec3 go = mid(next) - p;
    go.y = 0;
    glm::vec3 gn = normalized(go);
    game->want = glm::vec3(gn.x, jump ? 1.0f : 0.0f, gn.z);
    _face_walk(go);
    if (!_wait()) return false;
    spent += ldt(*box);
    float d = flat(target, game->player.position);
    if (d < best - 0.2f) best = d, stall = 0;
    else stall += ldt(*box);
    if (stall > game->tune["stuck_timeout"].get<double>() * 2.0) { // safety net: should never fire (counted, the test wants 0)
      game->stuck_waits += 1;
      if (debug_on()) _dbg("stuck in " + task + " at " + cs(box->feet()) + " going to " + cs(floor3(target)) + " step " + cs(step) + " around " + _around());
      if (!told) {
        told = true;
        game->happened("stuck", "");
      }
      stall = 0;
      best = INF;
      for (int y = 0; y < 3; y++) keep.erase(c + step + UPI * y); // shut in by what it built (a hut with no door): through its own wall next time
      heading = glm::ivec3(heading.z, 0, -heading.x);
      if (spent > limit * 0.5) return false;
    }
  }
  return false;
}

// Is the way into this column barred by something it built?
bool Bot::_kept(glm::ivec3 c) const { return keep.count(c) || keep.count(c + UPI) || (vox->solid(c) && keep.count(c + UPI * 2)); }
// A column it can walk or step into without breaking anything.
bool Bot::_passable(glm::ivec3 c) const { return _open(c) || (vox->solid(c) && _open(c + UPI)); }
bool Bot::_open(glm::ivec3 c) const { return !vox->solid(c) && !vox->solid(c + UPI); }

// The eyes follow the way it walks, a little down to see the ground.
void Bot::_face_walk(glm::vec3 go) {
  if (glm::length(go) < 0.05f) return;
  float most = 3.0f * box->last_dt;
  game->yaw = wrapf(game->yaw + std::clamp(angle_difference(game->yaw, atan2f(-go.x, -go.z)) * 6.0f * box->last_dt, -most, most), (float)-PI, (float)PI);
  game->pitch = game->pitch + (-0.2f - game->pitch) * (3.0f * box->last_dt);
}

// ---------- jobs ----------
// The nearest standing tree (its lowest log) within 60 m; NONE if none.
glm::ivec3 Bot::_tree() const {
  glm::ivec3 best = NONE;
  glm::vec3 p = game->player.position;
  int log = vox->ids.at("log");
  for (auto& [c, list] : vox->trees)
    for (auto& t : list)
      if (vox->get_block(t) == log && (best.y == -999 || glm::distance(glm::vec3(t), p) < glm::distance(glm::vec3(best), p))) best = t;
  return best.y > -999 && glm::distance(glm::vec3(best), p) < 60.0f ? best : NONE;
}

bool Bot::_chop() {
  glm::vec3 p = game->player.position;
  glm::ivec3 best = NONE;
  int log = vox->ids.at("log");
  for (auto& [c, list] : vox->trees)
    for (auto& t : list)
      if (vox->get_block(t) == log && (best.y == -999 || glm::distance(glm::vec3(t), p) < glm::distance(glm::vec3(best), p))) best = t;
  if (best.y == -999 || glm::distance(glm::vec3(best), p) > 60.0f) return _walk_to(p + glm::vec3(heading) * 20.0f, 2.0f, 15.0); // no tree near: walk on and look again
  glm::vec3 side(p.x - best.x - 0.5f, 0, p.z - best.z - 0.5f);
  side = fabsf(side.x) > fabsf(side.z) ? glm::vec3(sign(side.x), 0, 0) : glm::vec3(0, 0, sign(side.z));
  if (!_walk_to(mid(best) + side * 1.5f, 0.45f)) return false;
  glm::ivec3 c = best;
  int got = 0;
  while (vox->get_block(c) == log) {
    if (!_mine(c)) break;
    got += 1;
    c.y += 1;
  }
  if (got == 0) { // could not reach it: never pick this tree again
    auto& list = vox->trees[{best.x >> 4, best.z >> 4}];
    list.erase(std::remove(list.begin(), list.end(), best), list.end());
  }
  _wait_s(0.6); // the logs fly in
  return got > 0;
}

// A staircase down (each step clears head room, the block ahead and the one below it), then a tunnel, mining
// the ore it can see on the way; then back up the same stairs.
bool Bot::_dig() {
  glm::ivec3 dir = heading;
  std::vector<glm::vec3> back;
  int steps = rng.range(7, 11), tunnel = rng.range(7, 12);
  int floor_y = box->feet().y - steps; // down to here, then a level tunnel
  bool early = false;
  for (int k = 0, n = steps * 2 + tunnel; k < n; k++) {
    glm::ivec3 c = box->feet();
    if (c.y <= floor_y) {
      tunnel -= 1;
      if (tunnel < 0) break;
    }
    back.push_back(game->player.position);
    if (tunnel == 4 && c.y <= floor_y) dir = rng.randf() < 0.5f ? glm::ivec3(dir.z, 0, -dir.x) : glm::ivec3(-dir.z, 0, dir.x); // the tunnel turns once
    bool down = c.y > floor_y && c.y > 6;
    glm::ivec3 next = c + dir;
    bool ok = true;
    for (int y : down ? std::vector<int>{1, 0, -1} : std::vector<int>{1, 0}) {
      glm::ivec3 cell = next + glm::ivec3(0, y, 0);
      if (vox->get_block(cell) == vox->ids.at("water") || !_mine(cell)) {
        ok = vox->get_block(cell) == 0;
        if (!ok) break;
      }
    }
    if (!ok) {
      if (k == 0) { // the first step is something it built (or cannot break): never the same wall again every tick
        heading = glm::ivec3(heading.z, 0, -heading.x);
        return false;
      }
      break;
    }
    glm::ivec3 step_floor = next + (down ? DOWNI * 2 : DOWNI);
    if (!vox->solid(step_floor) && !vox->solid(step_floor + DOWNI)) { // a cave opens under the next step: no jumping in
      if (box->count("torch") > 1 && !_lit_near(6.0f)) {
        task = "cave"; // a torch at the edge to see the cave by
        _torch_here();
        task = "dig";
      }
      _ores();
      break;
    }
    if (!_walk_to(mid(next), 0.2f, 6.0)) break;
    if (box->count("torch") > 1 && c.y < vox->surface(c.x, c.z) - 4 && _cave_beside(c) && !_lit_near(6.0f)) {
      task = "cave"; // broke into a cave: a torch to see it by, then on
      _torch_here();
      task = "dig";
    }
    _ores();
    if (_tier("pick") < 2 && box->count("cobble") >= 3 && _station("workbench").y > -999) {
      early = true; // enough stone for a stone pick: up to the workbench first, then dig again
      break;
    }
    if (box->day > 0.14 && box->day < 0.4 && !_hut_near() && _blocks() >= 30) break; // afternoon with enough for a hut and none near
  }
  if (!early) cycle.insert("dug");
  task = "climb";
  std::reverse(back.begin(), back.end());
  for (auto& p : back)
    if (!_walk_to(p, 0.35f, 10.0)) return false;
  return true;
}

// Ore it can see within reach and can mine with what it carries.
void Bot::_ores() {
  glm::ivec3 e = floor3(box->eye());
  std::vector<glm::ivec3> found;
  for (int dy = -4; dy < 5; dy++)
    for (int dz = -4; dz < 5; dz++)
      for (int dx = -4; dx < 5; dx++) {
        glm::ivec3 cell = e + glm::ivec3(dx, dy, dz);
        int id = vox->get_block(cell);
        if (id > 0 && vox->defs[id]["name"].get<std::string>().ends_with("_ore") && _face(cell).x < INF) found.push_back(cell);
      }
  for (size_t i = 0; i < found.size() && i < 4; i++) {
    int id = vox->get_block(found[i]);
    bool can = false;
    for (auto& s : box->inv) can = can || (!s.empty() && id > 0 && box->harvests(id, s.item));
    if (can) _mine(found[i], false);
  }
}

// Puts a carried workbench down beside it (a furnace goes by the workbench).
bool Bot::_place_station(const std::string& name) {
  if (name == "furnace" && _station("workbench").y > -999) _walk_to(mid(_station("workbench")), 2.2f);
  glm::ivec3 f = box->feet();
  for (glm::ivec3 d : {glm::ivec3(heading.z, 0, -heading.x), glm::ivec3(-heading.z, 0, heading.x), -heading, heading})
    for (int up : {0, 1, -1}) {
      glm::ivec3 cell = f + d * 2 + glm::ivec3(0, up, 0);
      if (vox->get_block(cell) == 0 && vox->solid(cell + DOWNI) && _place(cell, name)) {
        auto it = std::find_if(stations.begin(), stations.end(), [&](auto& s) { return s.first == cell; });
        if (it != stations.end()) it->second = name;
        else stations.push_back({cell, name});
        keep.insert(cell);
        return true;
      }
    }
  _walk_to(game->player.position + glm::vec3(heading) * 3.0f, 1.0f, 4.0); // no floor in sight from here: the next try is from a few steps on
  return false;
}

bool Bot::_lit_near(float radius) const {
  for (auto& [c, id] : vox->lights)
    if (glm::distance(glm::vec3(c), game->player.position) < radius) return true;
  return false;
}

bool Bot::_torch_here() {
  glm::ivec3 f = box->feet();
  for (glm::ivec3 d : {heading, glm::ivec3(heading.z, 0, -heading.x), -heading, glm::ivec3(-heading.z, 0, heading.x)}) {
    glm::ivec3 cell = f + d;
    if (vox->get_block(cell) == 0 && vox->solid(cell + DOWNI) && _place(cell, "torch")) return true;
  }
  return false;
}

// A hut to spend the night in (from what it dug): 5 x 5 on the flattest clear spot near, levelled to its highest
// column, walls two high with a doorway facing it and a window opposite, a roof, a torch, workbench, furnace and
// chest in the corners; the doorway gets a door, the window glass when it can make some.
bool Bot::_hut() {
  Sandbox& b = *box;
  const int n = 5;
  glm::ivec3 f = b.feet(), spot(0);
  int best = 99, floor_y = -1;
  auto& ids = vox->ids;
  for (int k = 0; k < 48; k++) { // a clear spot round about whose wall ring is level within a block (16 directions, three distances)
    float a = (float)(k * TAU / 16.0);
    glm::vec2 off = glm::vec2(cosf(a), sinf(a)) * (float)(n / 2 + 3 + (k / 16) * 3);
    glm::ivec3 o = f + glm::ivec3(roundi(off.x), 0, roundi(off.y));
    std::set<int> ring_h;
    int score = 0;
    bool clear = true;
    for (auto& col : _ring(o, n)) {
      int h = vox->surface(col.x, col.z);
      ring_h.insert(h);
      int top = vox->get_block({col.x, h, col.z});
      // never on sand: the ground round about gives no dirt or stone to finish the walls and roof, and it falls
      clear = clear && h >= 0 && top != ids.at("log") && top != ids.at("leaves") && top != ids.at("needles") && top != ids.at("water") && top != ids.at("sand") &&
              !keep.count(glm::ivec3(col.x, h, col.z));
    }
    if (!clear || *ring_h.rbegin() - *ring_h.begin() > 1) continue;
    int r = *ring_h.rbegin();
    for (auto& col : _square(o, n)) { // inside, a block lower is filled from the middle, higher ground is dug away
      int h = vox->surface(col.x, col.z);
      clear = clear && h >= r - 1 && h <= r + 3 && vox->get_block({col.x, h, col.z}) != ids.at("water");
      for (int dy = -2; dy < 5; dy++) clear = clear && !keep.count(glm::ivec3(col.x, r + dy, col.z)); // never over anything it built before
      score += abs(h - r);
    }
    score += 2 * abs(r + 1 - f.y); // near its own height: no long climb to get there
    if (clear && score < best && abs(r + 1 - f.y) <= 2) best = score, spot = o, floor_y = r;
  }
  if (best == 99) { // no level spot here: try again after walking on
    cycle.insert("hut_later");
    return false;
  }
  int y = floor_y + 1; // feet level inside
  spot.y = y;
  glm::vec3 to_me = glm::vec3(f - spot);
  glm::ivec3 door_side = fabsf(to_me.x) > fabsf(to_me.z) ? glm::ivec3((int)sign(to_me.x), 0, 0) : glm::ivec3(0, 0, (int)sign(to_me.z));
  glm::ivec3 door = spot + door_side * (n / 2), window = spot - door_side * (n / 2) + UPI;
  Hut h{spot, door, door + door_side, window, door_side, n, false};
  for (int i = 0; i < 6; i++) { // short of blocks: dig some out of the ground round about (not on the spot)
    if (_blocks() >= 58) break;
    _restock(6, spot);
    if (_blocks() < 58) _walk_to(game->player.position + glm::vec3(heading) * 3.0f, 1.0f, 4.0);
  }
  if (debug_on()) _dbg("hut at " + cs(spot) + ": " + std::to_string(_blocks()) + " blocks after restocking");
  if (!_walk_to(mid(spot), 0.42f, 25.0)) { // no way onto that spot (its own bench or bed in the way): elsewhere, after walking on
    cycle.insert("hut_later");
    return false;
  }
  while (b.feet().y < y) // the middle is low: up onto the floor level
    if (!_pillar()) return false;
  // everything from the middle: the floor levelled, the rooms cleared, the walls, then the roof from a pillar
  for (auto& col : _square(spot, n)) {
    bool ring_col = abs(col.x - spot.x) == n / 2 || abs(col.z - spot.z) == n / 2;
    for (int fy = vox->surface(col.x, col.z) + 1; fy < y; fy++)
      if (!ring_col && !b._inside({col.x, fy, col.z})) _place({col.x, fy, col.z}, _material()); // where it stands stays a step lower
    for (int cy = y; cy < y + 3; cy++) {
      glm::ivec3 c(col.x, cy, col.z);
      if (vox->solid(c) && !keep.count(c) && !(c.x == spot.x && c.z == spot.z)) _mine(c, false);
    }
  }
  for (auto& col : _ring(spot, n)) // a low wall column gets its missing block from the room cell beside it
    if (vox->surface(col.x, col.z) < floor_y) {
      glm::ivec3 inner(std::clamp(col.x, spot.x - 1, spot.x + 1), y, std::clamp(col.z, spot.z - 1, spot.z + 1));
      _walk_to(mid(inner), 0.42f, 6.0);
      _place({col.x, floor_y, col.z}, _material());
    }
  _walk_to(mid(spot), 0.42f, 6.0);
  while (b.feet().y < y) // (dug ground under the middle may have given way)
    if (!_pillar()) return false;
  for (int layer : {0, 1})
    for (auto& col : _ring_first_corners(spot, n)) { // a corner seen past its neighbour is hidden once that one stands
      glm::ivec3 cell(col.x, y + layer, col.z);
      if ((col.x == door.x && col.z == door.z) || vox->solid(cell)) continue;
      if (_material() != "" && _place(cell, _material())) keep.insert(cell);
    }
  for (int i = 0; i < 5; i++) { // the roof is 25 blocks and none can be fetched from up there: out for more first if short
    if (_blocks() >= 26) break;
    _walk_to(mid(h.out + door_side * 3), 0.6f, 10.0);
    _restock(8, spot);
    _walk_to(mid(spot), 0.42f, 10.0);
  }
  if (debug_on()) _dbg("hut roof at " + cs(spot) + ": " + std::to_string(_blocks()) + " blocks (" + _material() + ")");
  if (_pillar()) {
    std::vector<glm::ivec3> order = _ring_first_corners(spot, n);
    for (auto& c : _square(spot, n))
      if (abs(c.x - spot.x) < n / 2 && abs(c.z - spot.z) < n / 2 && !(c.x == spot.x && c.z == spot.z)) order.push_back(c);
    for (auto& col : order) { // on the wall tops first, then inwards against their sides
      glm::ivec3 cell(col.x, y + 2, col.z);
      if (!vox->solid(cell) && _material() != "" && _place(cell, _material())) keep.insert(cell);
    }
    _mine(spot, false);
    _wait_s(0.5);
  }
  if (b.feet().y > y) { // still up on the pillar: down to the floor
    _mine(b.feet() + DOWNI, false);
    _wait_s(0.4);
  }
  for (auto& col : _square(spot, n)) { // what is still open overhead, from below
    glm::ivec3 top(col.x, y + 2, col.z);
    if (vox->solid(top) || abs(col.x - spot.x) == n / 2 || abs(col.z - spot.z) == n / 2) continue;
    if (_material() == "") { // out of blocks: out of the doorway for a few from the ground, and back
      _walk_to(mid(h.out + door_side * 3), 0.6f, 10.0);
      _restock(8, spot);
    }
    if (_material() == "") break;
    _walk_to(mid(col), 0.42f, 6.0);
    if (_place(top, _material())) keep.insert(top);
  }
  h.roofed = _roofed(h);
  _furnish(h);
  hut = h;
  cycle.insert("hut");
  huts += 1;
  game->happened("made", "hut");
  if (_door_shut(h)) {
    _look(glm::vec3(h.door) + glm::vec3(0.5f, 0.9f, 0.5f), 0.8);
    b.use_press();
  }
  glm::vec3 view = mid(h.out) + glm::vec3(door_side) * 4.0f; // out of the door, then it turns round to look
  _walk_to(view, 0.6f, 15.0);
  _look(glm::vec3(spot) + glm::vec3(0.5f, 1.2f, 0.5f), 1.5);
  task = "admire hut";
  _wait_s(1.2);
  return true;
}

// Digs up to n blocks of the ground it can see from where it stands (never what it built, never under its feet).
void Bot::_restock(int n, glm::ivec3 off) {
  int got = 0;
  for (int id : {vox->ids.at("dirt"), vox->ids.at("grass"), vox->ids.at("stone")})
    for (auto& c : _in_reach(id)) {
      bool on_spot = off.y > -999 && abs(c.x - off.x) <= 3 && abs(c.z - off.z) <= 3; // never the hut's own ground
      glm::ivec3 ft = box->feet();
      if (got < n && c.y <= ft.y + 1 && !keep.count(c) && !(c.x == ft.x && c.z == ft.z) && !on_spot)
        if (_mine(c, false)) got += 1;
    }
  if (debug_on()) _dbg("restock: " + std::to_string(got) + " of " + std::to_string(n) + " from " + cs(box->feet()));
  _wait_s(0.6); // the blocks fly in
}

// Jumps and puts a block under its own feet: it stands one block higher.
bool Bot::_pillar() {
  std::string mat = _material();
  if (mat == "") return false;
  glm::ivec3 c = box->feet();
  _to_hand(mat);
  // looking down as far as the view goes, towards the middle of its own column: the crosshair then lands on the
  // block it stood on, not the next one
  glm::vec2 off(c.x + 0.5f - game->player.position.x, c.z + 0.5f - game->player.position.z);
  if (glm::length(off) > 0.05f) game->yaw = atan2f(-off.x, -off.y);
  game->pitch = -1.4f;
  _wait();
  game->want = glm::vec3(0, 1, 0);
  for (int i = 0; i < 40; i++) {
    if (!_wait()) return false;
    game->want = glm::vec3(0);
    if (game->player.position.y > c.y + 1.05f) {
      box->place();
      break;
    }
  }
  _wait_s(0.4);
  bool ok = vox->get_block(c) > 0 && box->feet().y == c.y + 1;
  if (!ok && debug_on()) _dbg("pillar at " + cs(c) + " failed: feet " + cs(box->feet()));
  return ok;
}

// Roofed enough to spend the night in: at most 3 of the 25 roof blocks missing.
bool Bot::_roofed(const Hut& h) const {
  int open = 0;
  for (auto& col : _square(h.spot, h.n)) open += vox->solid({col.x, h.spot.y + 2, col.z}) ? 0 : 1;
  return open <= 3;
}

// The inside of a hut: a torch, a workbench, a furnace and a chest in the corners, glass in the window, the door.
void Bot::_furnish(const Hut& h) {
  Sandbox& b = *box;
  glm::ivec3 spot = h.spot, side = h.side, across(side.z, 0, side.x);
  glm::ivec3 corners[4] = {spot + side + across, spot + side - across, spot - side + across, spot - side - across};
  _walk_to(mid(spot), 0.42f, 10.0);
  Json planks;
  for (auto& r : b.recipes)
    if (r["make"] == "planks") { planks = r; break; }
  while (b.count("log") > 0 && b.count("planks") < 28) // logs into planks: the door, the bench and the chest are wood
    if (!_make(planks)) break;
  const char* what_order[] = {"workbench", "door", "torch", "furnace", "chest"}; // the door first (from inside, at the workbench), then the rest
  const char* corner_of[] = {"torch", "workbench", "furnace", "chest"};
  for (const char* what : what_order) {
    if (b.count(what) == 0)
      for (auto& r : Json(b.recipes))
        if (r["make"] == what && b.lacks(r) == "") {
          _make(r);
          break;
        }
    if (std::string(what) == "door") {
      if (b.count("door") > 0 && vox->get_block(h.door) == 0 && _place(h.door, "door")) keep.insert(h.door), keep.insert(h.door + UPI);
      continue;
    }
    int ci = 0;
    while (std::string(corner_of[ci]) != what) ci++;
    glm::ivec3 at = corners[ci];
    if (b.count(what) > 0 && !vox->solid(at) && vox->get_block(at) == 0 && _place(at, what)) {
      keep.insert(at);
      if (std::string(what) == "workbench" || std::string(what) == "furnace") {
        auto it = std::find_if(stations.begin(), stations.end(), [&](auto& s) { return s.first == at; });
        if (it != stations.end()) it->second = what;
        else stations.push_back({at, what});
      }
    }
  }
  for (auto& r : Json(b.recipes))
    if (r["make"] == "glass" && b.count("glass") == 0 && b.lacks(r) == "") _make(r);
  if (b.count("glass") > 0) { // the window: the wall block there becomes glass
    keep.erase(h.window);
    if (_mine(h.window, false) && _place(h.window, "glass")) keep.insert(h.window);
  }
}

// Is it standing inside this hut?
bool Bot::_in_hut(const Hut& h) const {
  glm::ivec3 c = box->feet();
  int r = h.n / 2 - 1;
  return c.y == h.spot.y && abs(c.x - h.spot.x) <= r && abs(c.z - h.spot.z) <= r;
}

bool Bot::_door_shut(const Hut& h) const { return vox->get_block(h.door) > 0 && vox->solid(h.door); }

// Evening and night in the hut: in through the door (opened and shut again behind it), then until morning it does
// things in the torchlight; out to eat; it fights only what gets in.
bool Bot::_night_in() {
  Hut h = *hut;
  Sandbox& b = *box;
  if (!_in_hut(h)) {
    if (!_walk_to(mid(h.out), 0.4f, 40.0)) return false;
    for (int i = 0; i < 3; i++) { // the door open (looking straight at it from in front)
      if (!_door_shut(h)) break;
      _look(glm::vec3(h.door) + glm::vec3(0.5f, 0.9f, 0.5f), 0.8);
      b.use_press();
      _wait();
    }
    if (_door_shut(h)) return false;
    _walk_to(mid(h.door), 0.4f, 6.0); // through the doorway, not round the wall
    if (!_walk_to(mid(h.spot), 0.42f, 8.0)) return false;
    if (vox->get_block(h.door) > 0 && !_door_shut(h)) {
      _look(glm::vec3(h.door) + glm::vec3(0.5f, 0.9f, 0.5f), 0.8);
      b.use_press();
    }
  }
  int round_ = 0;
  while (_evening()) {
    if (b.life.hunger <= 14.0f && _food() != "") return true; // eat (the plan), then back to this
    round_ += 1;
    bool did = false;
    if (round_ % 4 == 1) {
      for (auto& r : _wanted()) {
        std::string at = r.value("at", "");
        if (at == "" || b.near(at)) {
          did = _make(r);
          break;
        }
      }
    } else if (round_ % 4 == 2) did = _sort(h);
    else if (round_ % 4 == 3) {
      glm::vec3 out_there = glm::vec3(h.window) + glm::vec3(0.5f) - glm::vec3(h.side) * 6.0f;
      did = _look(out_there, 1.5);
      _wait_s(3.0);
    }
    if (!did) {
      glm::ivec3 corner = h.spot + h.side * (round_ % 2 == 0 ? 1 : -1) + glm::ivec3(h.side.z, 0, h.side.x);
      _look(glm::vec3(corner) + glm::vec3(0.5f, 0.4f, 0.5f), 1.0);
      _wait_s(1.5);
    }
    if (!_wait()) return false;
  }
  if (_door_shut(h)) {
    _look(glm::vec3(h.door) + glm::vec3(0.5f, 0.9f, 0.5f), 0.8);
    b.use_press();
  }
  return _walk_to(mid(h.out + h.side * 2), 0.6f, 10.0);
}

// Spare blocks into the hut's chest: opens it, puts in every stack of dirt, gravel or sand past the first, shuts it.
bool Bot::_sort(const Hut& h) {
  Sandbox& b = *box;
  glm::ivec3 chest = NONE;
  for (auto& c : _square(h.spot, h.n))
    if (vox->get_block({c.x, h.spot.y, c.z}) == vox->ids.at("chest")) chest = {c.x, h.spot.y, c.z};
  std::vector<int> spare;
  std::set<std::string> seen;
  for (int i = 0; i < Sandbox::SLOTS; i++) {
    const std::string& it = b.inv[i].item;
    if (it == "dirt" || it == "gravel" || it == "sand") {
      if (seen.count(it)) spare.push_back(i);
      seen.insert(it);
    }
  }
  if (chest.y == -999 || spare.empty()) return false;
  _look(glm::vec3(chest) + glm::vec3(0.5f, 0.9f, 0.5f), 0.8);
  if (!b.use_press() || b.chest_at != chest) return false;
  for (int i : spare) {
    _wait_s(0.4);
    b.store(i);
  }
  _wait_s(0.6);
  b.set_open(false);
  return true;
}

// The nearest roofed hut it built, within 100 m (none otherwise).
std::optional<Bot::Hut> Bot::_hut_near() const {
  if (!hut || glm::distance(glm::vec3(hut->spot), game->player.position) > 100.0f || !_roofed(*hut)) return std::nullopt;
  return hut;
}

// The edge columns of an n x n square, its four corners first.
std::vector<glm::ivec3> Bot::_ring_first_corners(glm::ivec3 o, int n) {
  std::vector<glm::ivec3> ring = _ring(o, n), out;
  auto corner = [&](glm::ivec3 c) { return abs(c.x - o.x) == n / 2 && abs(c.z - o.z) == n / 2; };
  for (auto& c : ring) if (corner(c)) out.push_back(c);
  for (auto& c : ring) if (!corner(c)) out.push_back(c);
  return out;
}

// The columns of an n x n square around o.
std::vector<glm::ivec3> Bot::_square(glm::ivec3 o, int n) {
  std::vector<glm::ivec3> out;
  for (int z = o.z - n / 2; z < o.z - n / 2 + n; z++)
    for (int x = o.x - n / 2; x < o.x - n / 2 + n; x++) out.push_back({x, 0, z});
  return out;
}

// The columns of an n x n square's edge around o.
std::vector<glm::ivec3> Bot::_ring(glm::ivec3 o, int n) {
  std::vector<glm::ivec3> out;
  int x0 = o.x - n / 2, z0 = o.z - n / 2;
  for (int z = z0; z < z0 + n; z++)
    for (int x = x0; x < x0 + n; x++)
      if (x == x0 || x == x0 + n - 1 || z == z0 || z == z0 + n - 1) out.push_back({x, 0, z});
  return out;
}

// Open cave beside an underground cell (air in two of the four sides, the dug stairs aside).
bool Bot::_cave_beside(glm::ivec3 c) const {
  int open = 0;
  for (glm::ivec3 d : {glm::ivec3(1, 0, 0), glm::ivec3(-1, 0, 0), glm::ivec3(0, 0, 1), glm::ivec3(0, 0, -1), DOWNI})
    open += vox->get_block(c + d) == 0 && vox->get_block(c + d + UPI) == 0 ? 1 : 0;
  return open >= 3;
}

bool Bot::_wander() {
  int turn = rng.range(-1, 1);
  if (turn != 0) heading = glm::ivec3(heading.z * turn, 0, -heading.x * turn);
  glm::vec3 p = game->player.position;
  float a = rng.range(30.0f, 50.0f);
  float b = rng.range(-8.0f, 8.0f);
  glm::vec3 target = p + glm::vec3(heading) * a + glm::vec3(heading.z, 0, heading.x) * b;
  if (game->map) if (glm::vec3 u = Map::unexplored(*game, glm::vec3(heading)); u.x < INF) target = u; // maps_radar_fog: ground never explored
  _walk_to(target, 2.0f, 30.0);
  cycle.clear();
  return true;
}

// ---------- a live rebuild keeps its plan and memory (the job in hand starts again, as after a hand-back) ----------
static Json c3j(glm::ivec3 c) { return {c.x, c.y, c.z}; }
static glm::ivec3 jc3(const Json& j) { return {j[0].get<int>(), j[1].get<int>(), j[2].get<int>()}; }

Json Bot::save() const {
  Json st = Json::array(), kp = Json::array(), nb = Json::array(), cy = Json::array();
  for (auto& [c, n] : stations) st.push_back({c3j(c), n});
  for (auto& c : keep) kp.push_back(c3j(c));
  for (auto& c : night_box) nb.push_back(c3j(c));
  for (auto& c : cycle) cy.push_back(c);
  Json h = hut ? Json{c3j(hut->spot), c3j(hut->door), c3j(hut->out), c3j(hut->window), c3j(hut->side), hut->n, hut->roofed} : Json();
  Json gs = Json::object();
  for (auto& [r, g] : gates) gs[r] = {c3j(g.first), c3j(g.second)};
  return {{"epoch", epoch}, {"task", task}, {"huts", huts}, {"visited_day", visited_day}, {"cycle", cy}, {"stations", st}, {"keep", kp}, {"heading", c3j(heading)}, {"gates", gs},
          {"after", {hunt_after, fetch_after, forage_after, make_after}}, {"hut", h}, {"night_box", nb}, {"rng", {std::to_string(rng.state), std::to_string(rng.inc)}}};
}

void Bot::load(const Json& j) {
  if (!j.is_object()) return;
  epoch = j["epoch"], task = j["task"], huts = j["huts"], visited_day = j["visited_day"];
  cycle.clear(), stations.clear(), keep.clear(), night_box.clear();
  for (auto& c : j["cycle"]) cycle.insert(c.get<std::string>());
  for (auto& s : j["stations"]) stations.push_back({jc3(s[0]), s[1].get<std::string>()});
  for (auto& c : j["keep"]) keep.insert(jc3(c));
  for (auto& c : j["night_box"]) night_box.push_back(jc3(c));
  heading = jc3(j["heading"]);
  gates.clear();
  Json gs = j.value("gates", Json::object()); // held: a range-for over a temporary's items() reads freed memory
  for (auto& [r, g] : gs.items()) gates[r] = {jc3(g[0]), jc3(g[1])};
  hunt_after = j["after"][0], fetch_after = j["after"][1], forage_after = j["after"][2], make_after = j["after"][3];
  hut.reset();
  if (j["hut"].is_array()) {
    const Json& h = j["hut"];
    hut = Hut{jc3(h[0]), jc3(h[1]), jc3(h[2]), jc3(h[3]), jc3(h[4]), h[5].get<int>(), h[6].get<bool>()};
  }
  rng.state = std::stoull(j["rng"][0].get<std::string>()), rng.inc = std::stoull(j["rng"][1].get<std::string>());
  kill();
  _restart = true; // the job in hand starts again at the next tick (Sandbox::load has the moment back first)
}

// The screen's goal and plan (the owner: always shown while it plays): the next pickaxe up the ladder, a hut, or
// what the moment needs (a fight, food, the night), and how its job now gets there. Reads only.
std::string Bot::plan() const {
  const Sandbox& b = *box;
  glm::vec3 me = game->player.position;
  auto n = [&](const char* item) { return std::to_string(b.count(item)); };
  auto dist = [&](glm::vec3 p) { return std::to_string((int)glm::distance(p, me)) + " m away"; };
  static const char* PICKS[] = {"a wooden pickaxe", "a stone pickaxe", "a copper pickaxe", "an iron pickaxe"};
  static const char* NEED[] = {"logs into planks and sticks, then the pickaxe at a workbench", "3 cobble from digging, then the pickaxe at a workbench",
                               "copper ore from digging, smelted into ingots at a furnace", "iron ore from digging deeper, smelted into ingots at a furnace"};
  int pick = std::clamp(_tier("pick"), 0, 4);
  std::string ill, cure = Fx::cure_for(b, &ill); // a harmful effect it can cure (effects.h)
  bool night = task == "place bed" || task == "sleep" || task == "night in" || task == "shelter";
  std::string goal = task == "fight" || task == "flee" ? "stay alive (health " + std::to_string(b.life.hp) + " of 20)"
                     : task == "eat" || task == "forage" || (task == "hunt" && b.life.hunger < 12.0f) ? "stay fed (hunger " + std::to_string((int)b.life.hunger) + " of 20)"
                     : task == "cure" ? "shake off the " + (ill.empty() ? std::string("effect") : ill)
                     : night ? "get through the night safely"
                     : pick < 4 ? PICKS[pick]
                     : huts == 0 ? "a hut to sleep in"
                                 : "explore and stock up";
  MobP foe = b.mobs.threat(me, 14.0f, true), prey = _prey(), pet = _pet();
  std::string how;
  if (!note.empty() && task == note_for) how = note; // a realm job says its own step (sandbox_bot_realm.cpp)
  else if (task == "fight") how = (foe ? "fight the " + foe->name + " " + dist(foe->p) : "fight what came close") + (game->guns && game->guns->armed() ? " with the " + game->guns->plan() : "");
  else if (task == "flee") how = foe ? "run from the " + foe->name + " " + dist(foe->p) : "get away from danger";
  else if (task == "fetch") how = b.life.pile ? "pick up the things it dropped, " + dist(b.life.pile->at) : "pick up the things it dropped";
  else if (task == "hunt") how = prey ? "hunt the " + prey->name + " " + dist(prey->p) + " for meat" : "hunt for meat";
  else if (task == "forage") how = "pick fruit from the leaves of a tree";
  else if (task == "eat") how = "eat " + _food();
  else if (task == "cure") how = cure.empty() ? "eat what cures it" : "eat " + cure + " to cure the " + ill;
  else if (task == "place bed") how = "put the bed down";
  else if (task == "sleep") how = "sleep in its bed till morning";
  else if (task == "night in") how = "wait in its hut with the door shut till morning";
  else if (task == "shelter") how = "wall itself in where it stands till morning";
  else if (task == "armour") how = "put on " + _best("armour");
  else if (task == "torch") how = "put a torch down to light the dark";
  else if (task.rfind("craft ", 0) == 0) how = "make " + task.substr(6);
  else if (task.rfind("place ", 0) == 0) how = "put the " + task.substr(6) + " down";
  else if (task == "tame") how = pet ? "tame the " + pet->name + " " + dist(pet->p) : "tame an animal";
  else if (task == "gather") how = "pick up the blocks lying round it";
  else if (task == "chop") how = "chop a tree for wood (" + n("log") + " logs, " + n("planks") + " planks)";
  else if (task == "hut") how = "build a hut with its " + std::to_string(_blocks()) + " blocks";
  else if (task == "dig") how = "dig down for stone and ore (" + n("cobble") + " cobble, " + n("copper_ore") + " copper ore, " + n("iron_ore") + " iron ore)";
  else if (task == "visit village") how = "walk to the village " + dist(b.village.center);
  else if (task == "wander") how = "walk on to find trees, stone and animals" + (game->map && !Map::plan(*game).empty() ? "; " + Map::plan(*game) : std::string());
  else if (task == "build") how = "put blocks down round it (" + std::to_string(b.stats["placed"].get<int>()) + " placed)";
  else if (task == "repair") how = "mend a worn tool with a second one in the grid";
  else if (task == "shoot") how = "shoot an arrow (" + std::to_string(b.stats.value("shot", 0)) + " shot)";
  else how = "work out what to do next";
  if (game->squad && (task == "revive" || game->squad->me_down) && !game->squad->doing.empty()) how = game->squad->doing; // squad.h
  if (std::string c = Clock::plan(*game); !c.empty()) how += "; " + c; // a clock goal: time hurried (clock.h)
  if (std::string e = Econ::plan(*game); !e.empty()) how += "; " + e; // an economy goal (economy.h)
  if (!game->ach_goal.empty()) return game->ach_goal + ". Plan: " + game->ach_plan + "; now: " + how + "."; // an achievement leads
  if (goal == PICKS[std::min(pick, 3)] && pick < 4) how += "; it needs " + std::string(NEED[pick]);
  return "Goal: " + goal + ". Plan: " + how + ".";
}
