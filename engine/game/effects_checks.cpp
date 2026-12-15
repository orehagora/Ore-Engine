// --sim checks for the status effects base (effects.h): the rules on their own (time injected, 60 steps a second or
// one tick a turn), then on a demo block sandbox record ("effects" switched on), an old record unchanged, the HUD
// row read back (and a picture under engine/judging/bases/status_effects/), and the auto-player curing itself.
#include "achievements.h"
#include "effects.h"
#include "game.h"
#include "hud.h"
#include "library.h"
#include "sandbox.h"
#include <SDL3/SDL_scancode.h>
#include <filesystem>
#include <stb_image_write.h>
using nlohmann::json;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt = 1.0f / 60);
json record(const std::string& prompt);
void tv_frame(Game& g, const Target& target, std::vector<uint8_t>& px); // sim_box.cpp

static uint8_t g_keys[512];
struct FxRun { GodotRng rng{3}; Game g; };
static std::unique_ptr<FxRun> start(const json& rec, bool human = true) {
  auto r = std::make_unique<FxRun>();
  Game& g = r->g;
  quiet(g, r->rng);
  g.ready();
  g.keys = g_keys;
  g.load_record(Game::prepare(rec));
  g.box->vox.sync = true;
  if (human) g.set_ai(false), g.state = "play", g.load_visible = false;
  return r;
}
static void ticks(Game& g, float s) { for (int i = 0, n = (int)lroundf(s * 60); i < n; i++) step(g); }
static void pinned(Game& g, const MobP& c, glm::vec3 at, float s) { for (int i = 0, n = (int)lroundf(s * 60); i < n; i++) c->p = at, c->v = glm::vec3(0), step(g); }
static glm::ivec3 flat_ground(Game& g) { // air round the player, a dirt floor
  Sandbox& b = *g.box;
  for (auto& s : b.inv) s = {};
  glm::ivec3 f = b.feet();
  b.vox.sync = false;
  for (int dz = -8; dz < 9; dz++)
    for (int dx = -8; dx < 9; dx++) {
      for (int dy = 0; dy < 8; dy++) b.vox.set_block(f + glm::ivec3(dx, dy, dz), 0);
      b.vox.set_block(f + glm::ivec3(dx, -1, dz), b.vox.ids["dirt"]);
    }
  b.vox.sync = true;
  ticks(g, 0.5f);
  return f;
}
static bool has(const Effects& fx, const std::string& k) { return std::any_of(fx.live.begin(), fx.live.end(), [&](auto& e) { return e.kind == k; }); }
static double rebuilt(const Effects& fx, const std::string& stat) { // the table as it should be from what is live
  double s = 0;
  for (auto& e : fx.live)
    if (fx.book->kind(e.kind)->stat == stat) s += e.mag * e.stacks;
  return s;
}

// The demo record: the block sandbox with a poison bite, a cure, a healing food, a burning torch, burning lava.
static json demo() {
  json r = record("minecraft");
  r["prompt"] = "status effects check", r["title"] = "STATUS EFFECTS CHECK";
  r["effects"] = {{"creatures", {{"giant_beetle", {{"effect", {{"kind", "poison"}, {"secs", 8}}}}}, {"boar", {{"immune", {"fire"}}}}}},
                  {"items", {{"bread", {{"cures", {"cure"}}}}, {"fruit", {{"on_eat", "regen"}}}, {"torch", {{"on_hit", "burn"}}}}},
                  {"blocks", {{"melt", "burn"}}}};
  r["achievements"] = json::array({{{"id", "clean_blood"}, {"name", "Clean Blood"}, {"at", "/ev/cured"}, {"plan", "get bitten by a poisoner, then eat what cures it"}}});
  return r;
}

static void rules() {
  FxBook book;
  book.load(json::object());
  book.add("bleed", {{"hp", -1}, {"every", 1}, {"secs", 3}, {"stack", "independent"}, {"max_stacks", 2}});
  book.add("soak", {{"stat", "speed"}, {"mag", -0.1}, {"secs", 5}, {"stack", "extend"}});
  auto run = [](Effects& fx, double& hp, double max, double secs, double dt = 1.0 / 60) {
    int pulses = 0;
    for (int i = 0, n = (int)lround(secs / dt); i < n; i++) fx.tick(dt, hp, max, [&](double d) { hp += d, pulses++; });
    return pulses;
  };
  { // poison 1 hp every 1.25 s for 10 s on 20 hp: 8 pulses, 12 left, then gone; never below 1 on a weak one
    Effects fx{&book};
    double hp = 20, weak = 2;
    fx.apply("poison");
    int n = run(fx, hp, 20, 10.0);
    Effects w{&book};
    w.apply("poison");
    run(w, weak, 20, 10.0);
    check(hp == 12 && n == 8 && fx.empty() && weak == 1, fmt("effects: poison 1 every 1.25 s for 10 s takes 20 hp to %g in %d pulses at 60 steps a second, then ends; it never takes the last point (%g)", hp, n, weak));
  }
  { // slow stacks (add, at most 4), the table always equals what is live, and is exactly 1 again when it ends
    Effects fx{&book};
    double hp = 20;
    for (int i = 0; i < 3; i++) fx.apply("slow", "web");
    double three = fx.get("speed"), m3 = fx.mul("speed");
    for (int i = 0; i < 3; i++) fx.apply("slow", "web");
    double six = fx.get("speed");
    bool same = true;
    int i = 0;
    for (; i < 400 && !fx.empty(); i++) run(fx, hp, 20, 1.0 / 60), same &= fabs(fx.get("speed") - rebuilt(fx, "speed")) < 1e-9;
    check(fabs(three + 0.45) < 1e-9 && fabs(m3 - 0.55) < 1e-9 && fabs(six + 0.6) < 1e-9 && same && i == 360 && fx.mul("speed") == 1.0 && fx.sum.empty(),
          fmt("effects: slow 15%% x3 stacks to %.2f (x%.2f), x6 stops at 4 stacks (%.2f); the table equals what is live every step; gone after %d steps, speed exactly x1", three, m3, six, i));
  }
  { // refresh never lengthens past a fresh one; extend adds; independent keeps its own count
    Effects fx{&book};
    double hp = 20;
    fx.apply("poison");
    run(fx, hp, 20, 5.0);
    fx.apply("poison");
    double left = fx.live[0].left;
    fx.apply("soak"), fx.apply("soak");
    double soak = 0;
    for (auto& e : fx.live) soak = e.kind == "soak" ? e.left : soak;
    for (int k = 0; k < 3; k++) fx.apply("bleed");
    int bleeds = (int)std::count_if(fx.live.begin(), fx.live.end(), [](auto& e) { return e.kind == "bleed"; });
    check(fabs(left - 10) < 1e-6 && soak == 10 && bleeds == 2, fmt("effects: refresh resets to %.1f s (not 15), extend adds to %.0f s, independent keeps %d at most", left, soak, bleeds));
  }
  { // stun: cannot act, then a guard so it cannot be chained; one of a group at a time; immunity by id and by tag
    Effects fx{&book};
    double hp = 20;
    fx.apply("stun");
    bool stunned = !fx.can_act();
    run(fx, hp, 20, 1.6);
    bool again = fx.apply("stun"), free = fx.can_act();
    run(fx, hp, 20, 3.1);
    bool later = fx.apply("stun");
    Effects g{&book};
    g.apply("strength"), g.apply("weakness");
    Effects h{&book};
    h.immune = {"fire"};
    bool burn = h.apply("burn"), poison = h.apply("poison");
    check(stunned && free && !again && later && g.live.size() == 1 && fabs(g.mul("damage") - 0.6) < 1e-9 && !burn && poison,
          fmt("effects: a stun stops acting, then 3 s of immunity (no stun-lock); strength and weakness share a group (newest wins: x%.1f); immune to \"fire\" refuses burn", g.mul("damage")));
  }
  { // cures by tag; healing stops at max health
    Effects fx{&book};
    fx.apply("burn"), fx.apply("poison");
    auto w = fx.cure("water");
    bool burn_gone = w.size() == 1 && w[0] == "burn" && has(fx, "poison");
    fx.cure("all");
    Effects r{&book};
    double hp = 15;
    r.apply("regen");
    run(r, hp, 20, 8.0);
    check(burn_gone && fx.empty() && hp == 20, fmt("effects: water puts out burn but not poison, \"all\" clears the rest; healing over time stops at full health (%g)", hp));
  }
  { // turn mode: one tick a turn; toxin takes 1/16 of 160 more each turn
    Effects fx{&book};
    double hp = 160;
    std::vector<double> lost;
    fx.apply("toxin");
    for (int t = 0; t < 3; t++) fx.tick(1.0, hp, 160, [&](double d) { hp += d, lost.push_back(-d); });
    check(lost == std::vector<double>{10, 20, 30}, fmt("effects: turn mode (tick 1 a turn): toxin on 160 max takes %g, %g, %g", lost.size() > 0 ? lost[0] : 0, lost.size() > 1 ? lost[1] : 0, lost.size() > 2 ? lost[2] : 0));
  }
  { // saved mid-effect and read back: the same health 5 s on, the table rebuilt
    Effects a{&book}, b{&book};
    double ha = 20, hb;
    a.apply("poison"), a.apply("slow"), a.apply("slow");
    run(a, ha, 20, 3.3);
    b.load(Json::parse(a.save().dump()));
    hb = ha;
    run(a, ha, 20, 5.0), run(b, hb, 20, 5.0);
    check(ha == hb && a.sum == b.sum && fabs(b.get("speed") - rebuilt(b, "speed")) < 1e-9, fmt("effects: saved at 3.3 s and loaded, the health 5 s later matches (%g = %g), the table rebuilt from what is live", ha, hb));
  }
}

static void sandbox() {
  // an old record: the same bite does what it did, no effect starts
  {
    auto r = start(record("minecraft"));
    Game& g = *&r->g;
    Sandbox& b = *g.box;
    glm::ivec3 f = flat_ground(g);
    b.mobs._spawn_t = 1e9, b.mobs.live.clear(), b.day = 0.75;
    b.life.hp = 20;
    MobP c = b.mobs.spawn("giant_beetle", glm::vec3(f) + glm::vec3(0.5f, 0, -0.6f));
    pinned(g, c, c->p, 1.2f);
    int lost = 20 - b.life.hp;
    check(lost > 0 && b.life.fx.empty() && b.fxbook.cfg.empty() && !b.world.state().contains("effects"),
          fmt("effects: a record without \"effects\" plays as before (the dusk beetle bites for %d, nothing lingers, the save has no effects)", lost));
    g.free_all();
  }
  json rec = demo();
  auto r = start(rec);
  Game& g = r->g;
  Sandbox& b = *g.box;
  Mobs& mobs = b.mobs;
  Survival& life = b.life;
  glm::ivec3 f = flat_ground(g);
  glm::vec3 me = glm::vec3(f) + glm::vec3(0.5f, 0, 0.5f), front = me + glm::vec3(0, 0, -1.1f);
  mobs._spawn_t = 1e9, mobs.live.clear(), b.day = 0.75;
  std::vector<std::string> ev;
  g.happened = [&](const std::string& e, const std::string& w) { if (e == "effect" || e == "cured") ev.push_back(e + ":" + w); };
  // a poison bite from data
  life.hp = 20, life.hunger = 17; // under 18: no natural healing between the pulses
  MobP bug = mobs.spawn("giant_beetle", front);
  pinned(g, bug, front, 1.05f);
  mobs.live.clear();
  bool bitten = has(life.fx, "poison") && life.fx.live[0].from == "giant_beetle";
  int after_bite = life.hp;
  ticks(g, 2.6f);
  int pulsed = after_bite - life.hp;
  check(bitten && pulsed == 2 && !ev.empty() && ev[0] == "effect:poison",
        fmt("effects: the record gives the dusk beetle a poison bite: poisoned by it, %d pulses in 2.6 s, the stream hears \"effect\"", pulsed));
  // the HUD: its colour and seconds top left, the edge tinted; a picture to look at
  std::vector<uint8_t> px(276 * 191 * 4, 0);
  hud_draw(g, px.data(), 276, 191);
  auto pix = [&](int x, int y) { const uint8_t* p = &px[((190 - y) * 276 + x) * 4]; return glm::ivec3(p[0], p[1], p[2]); };
  glm::ivec3 sq = pix(6, 7), edge = pix(0, 95), mid = pix(138, 60), want = glm::ivec3(hex_colour("#5ac85a") * 255.0f);
  check(glm::all(glm::lessThanEqual(glm::abs(sq - want), glm::ivec3(3))) && edge.g > edge.r && edge.g > 20 && mid == glm::ivec3(0),
        fmt("effects: the HUD shows the poison's colour top left (%d,%d,%d) with its seconds, and tints the screen edge green (%d,%d,%d)", sq.r, sq.g, sq.b, edge.r, edge.g, edge.b));
  // burning: a torch hit sets a goat alight (flames, 1 a second); flowing water puts it out; a boar immune to fire
  MobP goat = mobs.spawn("goat", front), boar = mobs.spawn("boar", front + glm::vec3(1.5f, 0, 0));
  goat->t = boar->t = 99.0;
  b.add("torch", 1);
  for (int i = 0; i < Sandbox::SLOTS; i++)
    if (b.inv[i].item == "torch") b.swap(i, b.sel);
  b.attack(goat), b.attack(boar);
  bool alight = goat->fx.flames() && boar->fx.empty();
  double hit = goat->hp;
  pinned(g, goat, front, 2.05f);
  double burnt = hit - goat->hp;
  { // the picture: poisoned, a goat on fire in front
    Target t = target_create(276, 191);
    g.yaw = 0, g.pitch = -0.25f;
    std::vector<uint8_t> shot(276 * 191 * 4);
    tv_frame(g, t, shot);
    for (size_t i = 3; i < shot.size(); i += 4) shot[i] = 255;
    std::string dir = std::string(ORE_ROOT) + "/judging/bases/status_effects";
    std::filesystem::create_directories(dir);
    stbi_flip_vertically_on_write(1);
    stbi_write_png((dir + "/poisoned_and_burning.png").c_str(), 276, 191, 4, shot.data(), 276 * 4);
  }
  glm::ivec3 wet = glm::ivec3(glm::floor(goat->p));
  b.vox.set_block(wet, b.vox.ids["spring"]);
  pinned(g, goat, goat->p, 2.0f / 60);
  bool out = goat->fx.empty();
  b.vox.set_block(wet, 0);
  check(alight && burnt == 2 && out, fmt("effects: a torch (record: on_hit burn) sets a goat alight with flames, %g lost in 2 s; flowing water puts it out; the boar (immune to fire) never burns", burnt));
  mobs.live.clear();
  // lava (record: blocks melt -> burn) on the player, water puts it out, the stream hears both
  life.fx.clear(), ev.clear();
  g.player.position = me;
  b.vox.set_block(f, b.vox.ids["melt"]);
  ticks(g, 0.2f);
  bool lit = has(life.fx, "burn");
  b.vox.set_block(f, b.vox.ids["spring"]);
  ticks(g, 2.0f / 60);
  b.vox.set_block(f, 0);
  bool doused = !has(life.fx, "burn");
  check(lit && doused && ev == std::vector<std::string>{"effect:burn", "cured:burn"}, fmt("effects: standing in melt sets the player burning (said once, not every step), flowing water puts it out (%zu events)", ev.size()));
  ticks(g, 0.5f);
  // healing food: fruit eaten at full hunger starts healing over time
  life.fx.clear();
  life.hp = 10, life.hunger = Survival::MAX;
  b.add("fruit", 1);
  for (int i = 0; i < Sandbox::SLOTS; i++)
    if (b.inv[i].item == "fruit") b.swap(i, b.sel);
  g.pitch = 1.2f;
  b.input({0, 2, true}, true);
  ticks(g, 1.3f);
  b.input({0, 2, false}, true);
  bool healing = has(life.fx, "regen") && b.count("fruit") == 0;
  int hp0 = life.hp;
  ticks(g, 8.0f);
  check(healing && life.hp - hp0 >= 7, fmt("effects: fruit (record: on_eat regen) is eaten at full hunger and heals over time (%d to %d in 8 s)", hp0, life.hp));
  // slow and stun on the player: the walk is slower, then stops
  auto walk = [&](float s) {
    g.player.position = me, b.vel = glm::vec3(0), g.yaw = 0;
    glm::vec3 from = me;
    g_keys[SDL_SCANCODE_W] = 1;
    ticks(g, s);
    g_keys[SDL_SCANCODE_W] = 0;
    ticks(g, 0.2f);
    return glm::length(glm::vec2(g.player.position.x - from.x, g.player.position.z - from.z));
  };
  life.fx.clear();
  float plain = walk(1.0f);
  for (int i = 0; i < 3; i++) life.fx.apply("slow");
  float slowed = walk(1.0f);
  life.fx.clear(), life.fx.apply("stun");
  float stunned = walk(1.0f);
  life.fx.clear();
  check(fabs(slowed / plain - 0.55f) < 0.04f && stunned < 0.05f, fmt("effects: slowed x3 the player walks %.2f of the plain distance (%.2f m), stunned %.2f m", slowed / plain, plain, stunned));
  // stun and strength on creatures and the player's blows
  MobP walker = mobs.spawn("giant_beetle", me + glm::vec3(0, 0, -6));
  ticks(g, 0.1f);
  Fx::own(b.mobs, *walker);
  walker->fx.apply("stun");
  ticks(g, 0.3f); // its speed eases off
  glm::vec3 w0 = walker->p;
  ticks(g, 1.0f);
  float held = glm::distance(w0, walker->p);
  ticks(g, 1.3f);
  float moved = glm::distance(w0, walker->p);
  mobs.live.clear();
  MobP target = mobs.spawn("goat", front);
  target->t = 99.0;
  for (auto& s : b.inv) s = {};
  life.fx.apply("strength");
  b.attack(target);
  check(held < 0.1f && moved > 1.0f && target->hp == 8 - 1.5, fmt("effects: a stunned beetle stands (%.2f m), then comes on (%.2f m); strength makes a bare hand hit for 1.5 (goat %g)", held, moved, target->hp));
  // saving: the player's effects in the save while one is on, back on reading; a creature's in the live rebuild
  life.fx.clear(), life.fx.apply("poison");
  Fx::own(b.mobs, *target), target->fx.apply("burn");
  Json st = b.world.state(), ms = mobs.save();
  double left = life.fx.live[0].left;
  life.fx.clear();
  b.world.restore(st);
  mobs.load(ms);
  check(st.contains("effects") && has(life.fx, "poison") && life.fx.live[0].left == left && !mobs.live.empty() && mobs.live[0]->fx.flames(),
        "effects: the player's poison is saved with the world and read back with its time left; a burning creature stays alight through the live rebuild");
  g.free_all();
}

// The auto-player: bitten by the beetle in a fight, it eats the bread that cures poison; the plan says so; Clean Blood.
static void auto_cure() {
  json rec = demo();
  rec["sandbox"]["day"] = 1e9, rec["sandbox"]["day_start"] = 0.12;
  rec["sandbox"]["give"] = json::array({{"stone_sword", 1}, {"iron_armour", 1}, {"bread", 3}, {"cooked_meat", 4}});
  rec["sandbox"]["creatures"]["giant_beetle"] = {{"health", 40}, {"leaves_at_dawn", false}}; // a tough one that stays by day
  std::filesystem::remove(user_file("achievements.json"));
  auto r = start(rec, false);
  Game& g = r->g;
  Sandbox& b = *g.box;
  Ach::on(g);
  ticks(g, 3);
  b.mobs._spawn_t = 1e9;
  glm::vec3 me = g.player.position;
  int x = (int)floorf(me.x) + 3, z = (int)floorf(me.z);
  MobP bug = b.mobs.spawn("giant_beetle", glm::vec3(x + 0.5f, b.vox.surface(x, z) + 1.0f, z + 0.5f)); // on the ground beside it
  bool poisoned = false, cured_task = false;
  std::string said;
  int t = 0;
  for (; t < 120 && !g.ach->earned.contains("clean_blood"); t++)
    for (int i = 0; i < 60; i++) {
      step(g);
      poisoned |= has(b.life.fx, "poison");
      if (b.bot.task == "cure" && !cured_task) cured_task = true, said = b.bot.plan();
    }
  printf("auto-player cure: %d s, task %s, plan \"%s\", deaths %d, stuck %d, beetle %s (%s, %.0f m), hurt %d, killed %s\n", t, b.bot.task.c_str(), said.c_str(), b.life.deaths, g.stuck_waits,
         bug ? "spawned" : "none", bug ? bug->mode.c_str() : "", bug ? glm::distance(bug->p, g.player.position) : -1.0f, b.stats["hurt"].get<int>(), b.stats["killed"].dump().c_str());
  check(poisoned && cured_task && g.ach->earned.contains("clean_blood") && g.ach->earned["clean_blood"]["by"] == "bot" && said.find("eat bread to cure the poison") != std::string::npos &&
            said.rfind("Goal: Clean Blood", 0) == 0 && !has(b.life.fx, "poison") && g.stuck_waits == 0,
        fmt("effects: the auto-player, bitten and poisoned, eats the bread that cures it and earns Clean Blood (%d s; plan: %s)", t, said.c_str()));
  g.free_all();
  std::filesystem::remove(user_file("achievements.json"));
}

// Damage types: a torch's fire hit on a zombie weak to fire does twice a goat's, a bare hand is untyped; the beetle's
// poison bite does half to a player who takes poison at 0.5, nothing under a ward effect; the same record untyped: as before.
static void types() {
  auto run = [](bool typed, bool ward) {
    json rec = demo();
    if (typed) {
      rec["effects"]["items"]["torch"]["type"] = "fire";
      rec["effects"]["creatures"]["zombie"] = {{"taken", {{"fire", 2}}}};
      rec["effects"]["creatures"]["giant_beetle"]["type"] = "poison";
      rec["effects"]["player"] = {{"taken", {{"poison", 0.5}}}};
      rec["effects"]["kinds"] = {{"ward", {{"stat", "taken_poison"}, {"mag", -1}, {"secs", 30}}}};
    }
    auto r = start(rec);
    Game& g = r->g;
    Sandbox& b = *g.box;
    glm::ivec3 f = flat_ground(g);
    glm::vec3 me = glm::vec3(f) + glm::vec3(0.5f, 0, 0.5f), front = me + glm::vec3(0, 0, -1.1f);
    b.mobs._spawn_t = 1e9, b.mobs.live.clear(), b.day = 0.75;
    b.life.hp = 20, b.life.hunger = 17;
    if (ward) b.life.fx.apply("ward");
    MobP bug = b.mobs.spawn("giant_beetle", front);
    pinned(g, bug, front, 1.05f);
    int bite = 20 - b.life.hp;
    b.mobs.live.clear();
    MobP z = b.mobs.spawn("zombie", front), goat = b.mobs.spawn("goat", front + glm::vec3(1.5f, 0, 0));
    z->t = goat->t = 99.0;
    double z0 = z->hp;
    b.attack(z); // bare hand: untyped
    double bare = z0 - z->hp, z1 = z->hp, g0 = goat->hp;
    b.add("torch", 1);
    for (int i = 0; i < Sandbox::SLOTS; i++)
      if (b.inv[i].item == "torch") b.swap(i, b.sel);
    b.attack(z), b.attack(goat);
    double fire_z = z1 - z->hp, fire_goat = g0 - goat->hp;
    g.free_all();
    return std::vector<double>{(double)bite, bare, fire_z, fire_goat};
  };
  auto off = run(false, false), on = run(true, false), warded = run(true, true);
  check(off[0] > 0 && on[0] * 2 == off[0] && warded[0] == 0 && on[1] == off[1] && on[2] == 2 * on[3] && off[2] == off[3] && on[3] > 0,
        fmt("damage types: the beetle's poison bite takes %g (untyped %g, under a ward effect %g); a fire torch hits a fire-weak zombie for %g, a goat %g (untyped %g/%g); a bare hand %g either way",
            on[0], off[0], warded[0], on[2], on[3], off[2], off[3], on[1]));
}

void Fx::checks() {
  std::string was = SandboxWorld::SAVE_DIR;
  SandboxWorld::SAVE_DIR = ""; // no saving
  rules();
  sandbox();
  auto_cure();
  types();
  SandboxWorld::SAVE_DIR = was;
}
