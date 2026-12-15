// --sim checks for swimming_deep_water (swim.h): the swimmer's rules on made-up water (time injected, 60 steps a
// second), then a block sandbox with a dug pool (old record unchanged; floating, diving, the view, drowning, the
// breath bubbles, a bank and a ladder out, creatures, wet and fire, saving, the auto-player diving and swimming), the
// endless world's deep lakes and its auto-player, and a fixed level's water box (bodies float or sink, a current,
// drowning with no health puts you back on land). --sim swim_pic <dir>: pictures for judging by eye.
#include "swim.h"
#include "achievements.h"
#include "game.h"
#include "hud.h"
#include "library.h"
#include "physics.h"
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
glm::mat4 camera(const Game& g);
void sim_achievements(Game& g, json& earned, const double& t); // sim.cpp

static const float DT = 1.0f / 60;
static const char* WALK = "endless walking simulator through meadows, forests and ruins";
static uint8_t g_keys[512];

// ---------- the rules alone: a pool of made-up water, a flat floor under it ----------
struct Pool { float surface = 0, floor = -6; glm::vec2 flow{0}; };
struct Swimmer {
  std::shared_ptr<Swim> s = Swim::make({{"swim", json::object()}});
  glm::vec3 p{0}, v{0};
  int hurt = 0;
  void run(float secs, const Pool& w, bool up, bool dive, const std::function<void()>& each = {}) {
    for (int i = 0, n = (int)lroundf(secs * 60); i < n; i++) {
      WaterAt at{p.y < w.surface + 3, w.surface, w.floor, w.flow};
      hurt += s->step(DT, at, p, Sandbox::TALL, v, up, dive, 0);
      if (!s->afloat()) v.y -= 26 * DT;
      p += (v + s->drift) * DT;
      if (p.y < w.floor) p.y = w.floor, v.y = std::max(v.y, 0.0f);
      if (each) each();
    }
  }
};

static void rules() {
  Pool pool;
  { // dropped into 6 m of water: afloat at once, the head out, settled
    Swimmer a;
    a.p.y = 1.0f;
    a.run(2, pool, false, false);
    bool afloat = a.s->st == Swim::SURFACE;
    a.run(1, pool, false, false);
    float head = a.p.y + Sandbox::TALL * 0.9f;
    check(afloat && head > 0.1f && head < 0.5f && fabsf(a.v.y) < 0.2f,
          fmt("swim: dropped into 6 m of water it floats within 2 s; after 3 s the eyes are %.2f m over the surface, rising %.2f m/s", head, a.v.y));
    float deepest = 0, over = -9;
    a.run(3, pool, false, true, [&] { deepest = std::max(deepest, -a.p.y); });
    bool under = a.s->st == Swim::UNDER;
    float back = -1, t = 0, target = pool.surface - a.s->num("float");
    a.run(6, pool, false, false, [&] { t += DT; if (back < 0 && a.s->st == Swim::SURFACE) back = t; if (back >= 0) over = std::max(over, a.p.y - target); });
    check(under && deepest > 3 && back > 0 && back < 5 && over < 0.3f,
          fmt("swim: holding dive 3 s goes %.1f m down; let go it floats back up to the top in %.1f s and never pops out (%.2f m over its float depth at most)", deepest, back, over));
  }
  { // breath: runs out after its seconds under, then 1 a second; at the surface it fills in under 3 s and the hurt stops
    Swimmer a;
    a.p.y = -1.35f;
    a.run(0.5f, pool, false, false);
    float t = -1, empty = -1;
    a.run(19, pool, false, true, [&] { if (t < 0 && a.s->eye_under) t = 0; if (t >= 0) t += DT; if (empty < 0 && a.s->breath <= 0) empty = t; });
    int hurt = a.hurt;
    float out = -1, full = -1;
    int at_out = -1;
    t = 0;
    a.run(6, pool, true, false, [&] { t += DT; if (out < 0 && !a.s->eye_under) out = t, at_out = a.hurt; if (out >= 0 && full < 0 && a.s->breath >= a.s->breath_max) full = t - out; });
    check(empty > 14.9f && empty < 15.2f && hurt >= 3 && hurt <= 4 && full > 0 && full < 3 && a.hurt == at_out,
          fmt("swim: breath runs out %.2f s after the eyes go under (breath %g), then hurts 1 a second (%d in 4 s); back up it is full %.1f s after the head is out, no more hurt", empty, a.s->breath_max, hurt, full));
  }
  { // standing in water 1 m deep: wading, never flickering
    Swimmer a;
    Pool shallow{0, -1.0f};
    a.p.y = -1.0f;
    a.run(DT, shallow, false, false);
    int c0 = a.s->changes;
    a.run(10, shallow, false, false);
    check(a.s->st == Swim::WADE && a.s->changes == c0 && a.s->speed_mul() < 1, fmt("swim: standing in 1 m of water it wades for 10 s with no state change (%d), slower (x%.2f)", a.s->changes - c0, a.s->speed_mul()));
  }
  { // a current carries it; a dive off a height splashes and slows
    Swimmer a;
    Pool river = pool;
    river.flow = {1.5f, 0};
    a.p.y = -1.35f;
    a.run(4, river, false, false);
    Swimmer b;
    b.p.y = 8, b.v = glm::vec3(6, 0, 0);
    bool splash = false;
    b.run(1.5f, pool, false, false, [&] { for (auto& e : b.s->told) splash |= e == "splash"; });
    check(fabsf(a.p.x - 6) < 0.3f && splash && fabsf(b.v.x) < 2, fmt("swim: a current of 1.5 m/s carries a floating swimmer %.1f m in 4 s; diving in from 8 m splashes and slows it (%.1f m/s across)", a.p.x, b.v.x));
  }
}

// ---------- the block sandbox ----------
struct SwimRun { GodotRng rng{3}; Game g; };
static std::unique_ptr<SwimRun> start(const json& rec, bool human = true) {
  auto r = std::make_unique<SwimRun>();
  Game& g = r->g;
  quiet(g, r->rng);
  g.ready();
  g.keys = g_keys;
  g.load_record(Game::prepare(rec));
  g.box->vox.sync = true;
  if (human) g.set_ai(false), g.state = "play", g.load_visible = false;
  return r;
}
static void ticks(Game& g, float s, const std::function<void()>& each = {}) {
  for (int i = 0, n = (int)lroundf(s * 60); i < n; i++) {
    step(g);
    if (each) each();
  }
}

// Flat dirt round the player, a pool 7 x 7 and 6 deep at +4..+10 in x (its surface level with the ground), a stone
// rim and floor; a ladder up its far wall. Returns the ground cell under the player's feet.
static glm::ivec3 dig_pool(Game& g) {
  Sandbox& b = *g.box;
  for (auto& s : b.inv) s = {};
  glm::ivec3 f = b.feet();
  auto& ids = b.vox.ids;
  b.vox.sync = false;
  for (int dz = -10; dz < 11; dz++)
    for (int dx = -6; dx < 16; dx++) {
      for (int dy = 0; dy < 8; dy++) b.vox.set_block(f + glm::ivec3(dx, dy, dz), 0);
      for (int dy = -8; dy < 0; dy++) b.vox.set_block(f + glm::ivec3(dx, dy, dz), dy == -1 ? ids["dirt"] : ids["stone"]);
    }
  for (int dz = -3; dz <= 3; dz++)
    for (int dx = 4; dx <= 10; dx++)
      for (int dy = -6; dy < 0; dy++) b.vox.set_block(f + glm::ivec3(dx, dy, dz), ids["water"]);
  for (int dy = -6; dy < 0; dy++) b.vox.set_block(f + glm::ivec3(10, dy, 3), ids["ladder"]);
  b.vox.sync = true;
  b.mobs.live.clear(), b.mobs._spawn_t = 1e9;
  ticks(g, 0.3f);
  return f;
}
static glm::vec3 pool_mid(glm::ivec3 f) { return glm::vec3(f) + glm::vec3(7.5f, 0, 0.5f); }

static json box_demo() {
  json r = record("minecraft");
  r["prompt"] = "swim check", r["title"] = "SWIM CHECK";
  r["sandbox"]["day"] = 1e9, r["sandbox"]["day_start"] = 0.12; // noon all the time
  r["swim"] = json::object();
  return r;
}

static void sandbox() {
  { // an old record: still water is still a floor
    json base = record("minecraft");
    base.erase("mechanic_overlays");
    auto r = start(base);
    Game& g = *&r->g;
    glm::ivec3 f = dig_pool(g);
    g.player.position = pool_mid(f) + glm::vec3(0, 0.5f, 0), g.box->vel = glm::vec3(0);
    ticks(g, 1);
    check(!g.swim && fabsf(g.player.position.y - f.y) < 0.02f && !g.save().contains("swim"), fmt("swim: a record without \"swim\" stands on still water as before (%.2f over the surface)", g.player.position.y - f.y));
    g.free_all();
  }
  auto r = start(box_demo());
  Game& g = r->g;
  Sandbox& b = *g.box;
  Swim& s = *g.swim;
  glm::ivec3 f = dig_pool(g);
  g.player.position = pool_mid(f) + glm::vec3(0, 1.0f, 0), b.vel = glm::vec3(0);
  WaterAt w = Swim::at(g, pool_mid(f) + glm::vec3(0, -2, 0));
  ticks(g, 2);
  float eye = g.player.position.y + Game::EYE - f.y;
  View dry, wet;
  s.tint(g, dry, b.eye());
  check(w.any && w.surface == f.y && w.floor == f.y - 6 && s.st == Swim::SURFACE && eye > 0.05f && eye < 0.6f && dry.fog.z == 0,
        fmt("swim: in the sandbox still water is a volume: 6 m deep, it falls in and floats with its eyes %.2f m out, the view clear", eye));
  g_keys[SDL_SCANCODE_LSHIFT] = 1;
  float deepest = 0;
  ticks(g, 2, [&] { deepest = std::max(deepest, f.y - g.player.position.y); });
  bool under = s.st == Swim::UNDER;
  s.tint(g, wet, b.eye());
  g_keys[SDL_SCANCODE_LSHIFT] = 0;
  float up = -1, t = 0;
  ticks(g, 6, [&] { t += DT; if (up < 0 && s.st == Swim::SURFACE) up = t; });
  check(under && deepest > 3 && wet.fog.z > 0 && wet.sky == hex_colour(s.cfg["tint"]) && up > 0,
        fmt("swim: Shift dives it %.1f m down, the view goes water-coloured with short fog; let go it floats up in %.1f s", deepest, up));
  // drowning: held at the bottom with the dive key, it loses health once breath is gone; the bubbles show on the HUD
  int hp = b.life.hp;
  g_keys[SDL_SCANCODE_LSHIFT] = 1;
  std::vector<uint8_t> px(276 * 191 * 4, 0);
  bool bubbles = false;
  t = 0;
  ticks(g, 18, [&] {
    if ((t += DT) > 5 && t < 5 + DT * 1.5f) {
      hud_draw(g, px.data(), 276, 191);
      for (size_t i = 0; i < px.size(); i += 4) bubbles |= abs(px[i] - 0x8a) < 4 && abs(px[i + 1] - 0xd0) < 4 && abs(px[i + 2] - 0xff) < 4;
    }
  });
  g_keys[SDL_SCANCODE_LSHIFT] = 0;
  int lost = hp - b.life.hp;
  check(lost >= 2 && lost <= 4 && bubbles && !b.life.dead, fmt("swim: held under 18 s it loses %d health once its %g s of breath are gone; the breath bubbles show on the HUD", lost, s.breath_max));
  g_keys[SDL_SCANCODE_SPACE] = 1;
  ticks(g, 4);
  g_keys[SDL_SCANCODE_SPACE] = 0;
  int after = b.life.hp;
  ticks(g, 3);
  json saved = g.save();
  check(s.breath == s.breath_max && b.life.hp >= after && saved.contains("swim") && saved["swim"]["breath"] == s.breath_max,
        "swim: Space swims it up; at the surface breath fills and the hurt stops; breath is in the saved moment");
  // out at a bank: swim at the near wall (the pool starts 4 m from the start, x+4) with W held
  g.player.position = glm::vec3(f) + glm::vec3(5.0f, -1.35f, 0.5f), b.vel = glm::vec3(0);
  g.yaw = 1.5707963f, g.pitch = 0; // facing -x: the bank
  ticks(g, 0.5f);
  g_keys[SDL_SCANCODE_W] = 1;
  float out = -1;
  t = 0;
  ticks(g, 4, [&] { t += DT; if (out < 0 && b.on_floor && g.player.position.y >= f.y - 0.01f && s.st == Swim::DRY) out = t; });
  g_keys[SDL_SCANCODE_W] = 0;
  check(out > 0 && out < 3, fmt("swim: swimming into a bank level with the water climbs out onto it in %.1f s", out));
  // and up the ladder on the far wall
  g.player.position = glm::vec3(f) + glm::vec3(9.5f, -1.35f, 3.5f), b.vel = glm::vec3(0);
  g.yaw = -1.5707963f; // facing +x: the ladder's wall
  ticks(g, 0.3f);
  g_keys[SDL_SCANCODE_W] = 1;
  out = -1, t = 0;
  ticks(g, 5, [&] { t += DT; if (out < 0 && g.player.position.y >= f.y - 0.01f && b.on_floor && s.st == Swim::DRY) out = t; });
  g_keys[SDL_SCANCODE_W] = 0;
  check(out > 0 && out < 4.5f, fmt("swim: a ladder in the water climbs out of the pool in %.1f s", out));
  // creatures: a boar floats; a fish stays in the water; the record's water creatures come by themselves
  g.player.position = glm::vec3(f) + glm::vec3(-3.5f, 0, 0.5f), b.vel = glm::vec3(0);
  MobP boar = b.mobs.spawn("boar", pool_mid(f) + glm::vec3(0, 0.5f, 1)), fish = b.mobs.spawn("fish", pool_mid(f) + glm::vec3(0, -3, -1));
  bool fish_in = fish != nullptr;
  float fish_moved = 0;
  glm::vec3 fish_at = fish ? fish->p : glm::vec3(0);
  ticks(g, 10, [&] {
    if (!fish) return;
    WaterAt fw = Swim::at(g, fish->p + glm::vec3(0, 0.05f, 0));
    fish_in &= fw.any && fish->p.y < fw.surface;
    fish_moved = std::max(fish_moved, glm::distance(fish->p, fish_at));
  });
  float boar_h = boar ? json_get(boar->k(), "h", 1.0).get<float>() : 0, boar_y = boar ? boar->p.y - (f.y - boar_h * 0.6f) : 99;
  check(boar && fabsf(boar_y) < 0.25f && fish_in && fish_moved > 1, fmt("swim: a boar dropped in the pool floats at the top (%.2f m off); a fish swims %.1f m in 10 s and never leaves the water", boar_y, fish_moved));
  b.mobs.live.clear();
  g.player.position = pool_mid(f) + glm::vec3(0, -1.35f, 0), b.vel = glm::vec3(0);
  s.cfg["creature_ring"] = {0.5, 2.5}, s.cfg["creature_every"] = 0.5;
  ticks(g, 3);
  int made = 0;
  for (auto& c : b.mobs.live) made += json_get(c->k(), "aquatic", false) == true;
  check(made >= 2, fmt("swim: the record's water creatures (fish) come into the water round the swimmer (%d in 3 s)", made));
  b.mobs.live.clear(), s.cfg["creatures"] = json::array();
  // wet and fire: burning, it jumps in: the fire is out and it is wet
  std::vector<std::string> ev;
  g.happened = [&](const std::string& e, const std::string& w) { ev.push_back(e + ":" + w); };
  b.life.fx.apply("burn");
  ticks(g, 0.1f);
  bool wet_on = std::any_of(b.life.fx.live.begin(), b.life.fx.live.end(), [](auto& e) { return e.kind == "wet"; });
  bool burning = std::any_of(b.life.fx.live.begin(), b.life.fx.live.end(), [](auto& e) { return e.kind == "burn"; });
  check(wet_on && !burning && std::find(ev.begin(), ev.end(), "cured:burn") != ev.end(), "swim: in the water the player is wet (an effect) and a burn goes out (the stream hears it cured)");
  quiet(g, r->rng);
  g.free_all();
}

// The auto-player in the sandbox: a pool beside it, two achievements that need it (dive, then swim 20 m).
static void box_bot() {
  json rec = box_demo();
  rec["sandbox"]["give"] = json::array({{"stone_sword", 1}, {"iron_armour", 1}, {"cooked_meat", 6}});
  rec["achievements"] = {{{"id", "deep_diver"}, {"name", "Deep Diver"}, {"at", "/ev/dived"}, {"plan", "walk into deep water and dive under"}},
                         {{"id", "lengths"}, {"name", "Two Lengths"}, {"at", "/ev/swam"}, {"n", 2}, {"plan", "swim 20 m"}}};
  std::filesystem::remove(user_file("achievements.json"));
  auto r = start(rec, false);
  Game& g = r->g;
  Sandbox& b = *g.box;
  Ach::on(g);
  ticks(g, 1);
  dig_pool(g);
  g.swim->cfg["creatures"] = json::array();
  std::set<std::string> said;
  int t = 0;
  for (; t < 180 && g.ach->earned.size() < 2; t++)
    ticks(g, 1, [&] {
      std::string p = g.plan();
      for (const char* k : {"into the deep water", "dive under", "swim across", "swim up to the surface"})
        if (p.find(k) != std::string::npos) said.insert(k);
    });
  std::string lines;
  for (auto& k : said) lines += k + "; ";
  check(g.ach->earned.contains("deep_diver") && g.ach->earned.contains("lengths") && g.ach->earned["deep_diver"]["by"] == "bot" && said.count("dive under") && said.count("swim across"),
        fmt("swim: the sandbox auto-player walks into the pool, dives (Deep Diver) and swims 20 m (Two Lengths) by itself in %d s; its plan said: %s(deaths %d)", t, lines.c_str(), b.life.deaths));
  g.free_all();
  std::filesystem::remove(user_file("achievements.json"));
}

// ---------- the walking sim ----------
static glm::vec3 lake(Game& g, float need) { // the nearest point of a lake at least `need` deep (INF none)
  glm::vec3 p = g.player.position;
  for (float r = 4; r <= 400; r += 4)
    for (int k = 0; k < 48; k++) {
      glm::vec3 at = p + glm::vec3(cosf(k * 0.1309f), 0, sinf(k * 0.1309f)) * r;
      if (g.gen.ground(at.x, at.z).second == 2 && WorldGen::WATER_LEVEL - g.gen.height(at.x, at.z) >= need) return glm::vec3(at.x, (float)WorldGen::WATER_LEVEL, at.z);
    }
  return glm::vec3(INF);
}
static void open_walk(Game& g, GodotRng& rng, const json& rec, bool ai) {
  quiet(g, rng);
  g.ready();
  g.keys = g_keys;
  g.ai = ai;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 300 && g.state != "title"; f++) step(g, DT);
  g.menu_choose(0);
}

static void walking() {
  GodotRng rng(5);
  json plain = record(WALK), rec = plain;
  rec["prompt"] = "swim walk check", rec["title"] = "SWIM WALK CHECK";
  rec["swim"] = {{"creatures", json::array()}};
  {
    Game g;
    open_walk(g, rng, plain, false);
    glm::vec3 at = lake(g, 0.0f);
    check(!g.swim && at.x < INF && g.gen.height(at.x, at.z) == WorldGen::WATER_LEVEL, "swim: an old walking sim's lakes stay flat water at -1.7 (nothing changes without \"swim\")");
    g.free_all();
  }
  Game g;
  open_walk(g, rng, rec, false);
  glm::vec3 at = lake(g, 2.5f);
  bool deep = at.x < INF;
  if (deep) {
    g.player.position = at + glm::vec3(0, -1.0f, 0), g.player.velocity = glm::vec3(0);
    g.gen.update(g.player.position, 9999);
  }
  ticks(g, 3);
  float eye = g.player.position.y + Game::EYE - (float)WorldGen::WATER_LEVEL;
  check(deep && g.swim->st == Swim::SURFACE && eye > 0.05f && eye < 0.6f && g.gen.surface(at.x, at.z) < WorldGen::WATER_LEVEL - 2,
        fmt("swim: with \"swim\" the endless world's lakes are deep (%.1f m here); the player floats with its eyes %.2f m out", deep ? WorldGen::WATER_LEVEL - g.gen.surface(at.x, at.z) : 0.0, eye));
  g.free_all();

  // its auto-player: to the nearest deep lake, swim 20 m, dive
  json brec = rec;
  brec["achievements"] = {{{"id", "lengths"}, {"name", "Two Lengths"}, {"at", "/ev/swam"}, {"n", 2}, {"plan", "swim 20 m"}},
                          {{"id", "deep_diver"}, {"name", "Deep Diver"}, {"at", "/ev/dived"}, {"plan", "dive under in deep water"}}};
  Game b;
  open_walk(b, rng, brec, true);
  json earned = json::array();
  double now = 0;

  sim_achievements(b, earned, now);
  std::set<std::string> said;
  int f = 0;
  for (; f < 60 * 400 && earned.size() < 2; f++) {
    step(b, DT), now = f * DT;
    if (f % 30 == 0 && b.state == "play")
      for (const char* k : {"walk to the deep water", "swim across the water", "dive under"})
        if (b.plan().find(k) != std::string::npos) said.insert(k);
  }
  std::string ids, lines;
  for (auto& e : earned) ids += e["id"].get<std::string>() + " " + std::to_string((int)e["t"].get<double>()) + "s, ";
  for (auto& k : said) lines += k + "; ";
  check(earned.size() == 2 && said.size() == 3, fmt("swim: the walking sim's auto-player finds a deep lake, swims and dives for both achievements: %s(plan: %s)", ids.c_str(), lines.c_str()));
  b.free_all();
  std::filesystem::remove(user_file("achievements.json"));
}

// A fixed level: a bank (top 0) at z > 0, a pool 3 m deep at z < 0 (the record's water box), a current across it,
// a crate and a stone block dropped in.
static json fixed_level() {
  json r = record(WALK);
  r.erase("world");
  r["prompt"] = "swim level check", r["title"] = "SWIM LEVEL CHECK";
  r["start"] = {0, 0.1, 6};
  r["items"] = {{{"p", {0, -3.5, 0}}, {"s", {40, 1, 40}}, {"c", "#6a6a60"}}, {{"p", {0, -1.5, 8}}, {"s", {40, 3, 16}}, {"c", "#5a8a40"}},
                {{"p", {-10, -1.5, -10}}, {"s", {12, 3, 20}}, {"c", "#5a8a40"}}, {{"p", {10, -1.5, -10}}, {"s", {12, 3, 20}}, {"c", "#5a8a40"}}};
  r["goal"] = {0, 0, 18};
  r["swim"] = {{"water", {{{"at", {0, -1.5, -10}}, {"size", {8, 3, 20}}}}}, {"currents", {{{"at", {0, -1.5, -4}}, {"size", {8, 3, 4}}, {"flow", {1.5, 0}}}}}, {"creatures", json::array()}};
  r["physics"] = {{"bodies", {{{"kind", "crate"}, {"at", {-2, 1, -4}}}, {{"kind", "stone_block"}, {"at", {2, 1, -12}}}}}};
  return r;
}

static void level() {
  GodotRng rng(7);
  Game g;
  open_walk(g, rng, fixed_level(), false);
  g.set_ai(false);
  Physics& P = *g.phys;
  glm::vec3 crate0 = P.bodies[0].p;
  ticks(g, 5);
  PBody &crate = P.bodies[0], &stone = P.bodies[1];
  check(fabsf(crate.p.y) < 0.6f && crate.p.x > crate0.x + 1 && stone.p.y - stone.half.y < -2.9f && g.swim->sheet.vao != 0,
        fmt("swim: in a fixed level's water box a crate floats (%.2f m from the top) and the current takes it %.1f m; a stone block sinks to the bottom (%.2f); the water's top is drawn (%u)", crate.p.y, crate.p.x - crate0.x, stone.p.y - stone.half.y, g.swim->sheet.vao));
  // drowning with no health in the game: back on the dry bank
  glm::vec3 bank = g.player.position;
  g.player.position = glm::vec3(0, -2.9f, -12), g.player.velocity = glm::vec3(0);
  bool drowned = false;
  g.happened = [&](const std::string& e, const std::string&) { drowned |= e == "drowned"; };
  g_keys[SDL_SCANCODE_LSHIFT] = 1;
  ticks(g, 17);
  g_keys[SDL_SCANCODE_LSHIFT] = 0;
  check(drowned && g.player.position.z > 0 && glm::distance(g.player.position, bank) < 3 && g.swim->breath == g.swim->breath_max,
        fmt("swim: with no health in the game, running out of breath puts the player back on the dry bank (%.1f m from where it last stood)", glm::distance(g.player.position, bank)));
  g.free_all();
}

void swim_checks() {
  std::string was = SandboxWorld::SAVE_DIR;
  SandboxWorld::SAVE_DIR = ""; // no saving
  rules();
  sandbox();
  box_bot();
  walking();
  level();
  SandboxWorld::SAVE_DIR = was;
}

// --sim swim_pic <dir>: the sandbox pool from the surface and from under it, a deep lake in the endless world.
int swim_pic(const std::string& dir) {
  std::string was = SandboxWorld::SAVE_DIR;
  SandboxWorld::SAVE_DIR = "";
  std::filesystem::create_directories(dir);
  Target t = target_create(276, 191);
  std::vector<uint8_t> shot(276 * 191 * 4);
  auto save = [&](Game& g, const char* name) {
    tv_frame(g, t, shot);
    for (size_t i = 3; i < shot.size(); i += 4) shot[i] = 255;
    stbi_flip_vertically_on_write(1);
    stbi_write_png((dir + "/" + name).c_str(), 276, 191, 4, shot.data(), 276 * 4);
  };
  {
    auto r = start(box_demo());
    Game& g = r->g;
    glm::ivec3 f = dig_pool(g);
    g.box->mobs.spawn("fish", pool_mid(f) + glm::vec3(1, -3, 0));
    g.player.position = glm::vec3(f) + glm::vec3(5.5f, -1.35f, 0.5f), g.yaw = -1.5707963f, g.pitch = -0.2f;
    ticks(g, 1);
    save(g, "sandbox_surface.png");
    g.player.position = glm::vec3(f) + glm::vec3(5.0f, -4.0f, 0.5f), g.pitch = -0.1f, g.swim->breath = 6;
    g_keys[SDL_SCANCODE_LSHIFT] = 1;
    ticks(g, 0.3f);
    g_keys[SDL_SCANCODE_LSHIFT] = 0;
    save(g, "sandbox_under.png");
    g.free_all();
  }
  {
    GodotRng rng(5);
    json rec = record(WALK);
    rec["swim"] = json::object();
    Game g;
    open_walk(g, rng, rec, false);
    g.set_ai(false);
    glm::vec3 at = lake(g, 2.5f);
    if (at.x < INF) {
      g.player.position = at + glm::vec3(0, -1.35f, 0), g.gen.update(g.player.position, 9999);
      ticks(g, 1);
      save(g, "lake_surface.png");
      g.player.position.y -= 1.5f, g.pitch = -0.4f;
      g_keys[SDL_SCANCODE_LSHIFT] = 1;
      ticks(g, 0.2f);
      g_keys[SDL_SCANCODE_LSHIFT] = 0;
      save(g, "lake_under.png");
    }
    g.free_all();
  }
  SandboxWorld::SAVE_DIR = was;
  printf("swim pictures in %s\n", dir.c_str());
  return 0;
}
