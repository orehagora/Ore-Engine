// Base swimming_deep_water (swim.h): the water column, the swimmer's states, breath, buoyancy, water creatures, the
// underwater view and the auto-players' swimming. Hooks are one or two lines in sandbox.cpp, game.cpp, creatures.cpp,
// physics.cpp, vehicle.cpp, worldgen.cpp, hud.cpp and main.cpp.
#include "swim.h"
#include "run.h"
#include "achievements.h"
#include "combat.h"
#include "game.h"
#include "gdmath.h"
#include "library.h"
#include "physics.h"
#include "progress.h"
#include "sandbox.h"
#include "world.h"
#include <SDL3/SDL_scancode.h>
using nlohmann::json;
using namespace gd;

static json defaults() {
  static json d = json::parse(Lib::read("res://game/swim.json", Json::object()).dump()); // read once, at the first load
  return d;
}

std::shared_ptr<Swim> Swim::make(const json& rec) {
  if (!rec.is_object() || !rec.contains("swim") || !rec["swim"].is_object()) return nullptr;
  auto s = std::make_shared<Swim>();
  s->cfg = defaults().value("defaults", json::object());
  for (auto& [k, v] : rec["swim"].items()) s->cfg[k] = v;
  s->breath = s->breath_max = s->num("breath");
  json kinds = json::parse(Lib::read("res://game/physics.json", Json::object()).dump()).value("kinds", json::object());
  for (auto& [k, d] : kinds.items()) {
    float m = d.value("mass", 1.0f), vol = d.value("shape", "ball") == "ball" ? 4.18879f * powf(d.value("r", 0.3f), 3) : 1.0f;
    if (d.contains("size")) vol = d["size"][0].get<float>() * d["size"][1].get<float>() * d["size"][2].get<float>();
    s->density[k] = d.value("density", m / std::max(vol, 1e-3f));
  }
  std::vector<Vertex> v; // fixed levels' boxes: a thin water-coloured slab at each top
  std::vector<uint32_t> idx;
  uint8_t col[4];
  vertex_colour(col, srgb_to_linear(hex_colour(s->cfg.value("colour", "#3a6ea8"))), 1.0f);
  for (auto& b : s->cfg["water"]) {
    glm::vec3 at(b["at"][0], b["at"][1], b["at"][2]), size(b["size"][0], b["size"][1], b["size"][2]);
    box_add(v, idx, at + glm::vec3(0, size.y * 0.5f - 0.02f, 0), glm::vec3(size.x, 0.04f, size.z), col);
  }
  if (!v.empty()) s->sheet = mesh_create(v, idx);
  return s;
}

json Swim::world_spec(const json& rec) {
  json w = rec["world"];
  if (rec.contains("swim") && rec["swim"].is_object()) {
    json d = defaults().value("defaults", json::object());
    w["deep"] = rec["swim"].value("deep", d.value("deep", 6.0)), w["deep_max"] = rec["swim"].value("deep_max", d.value("deep_max", 8.0));
  }
  return w;
}

void Swim::kinds(const json& rec, Json& creatures) {
  if (!rec.is_object() || !rec.contains("swim")) return;
  Json more = json_get(Lib::read("res://game/swim.json", Json::object()), "creatures", Json::object());
  for (auto& [k, d] : more.items())
    if (!creatures.contains(k)) creatures[k] = d;
}

float Swim::num(const char* k) const {
  auto it = cfg.find(k);
  return it != cfg.end() && it->is_number() ? it->get<float>() : 0.0f;
}

float Swim::speed_mul() const { return st == WADE ? num("wade") : st == SURFACE ? num("surface") : st == UNDER ? num("under") : 1.0f; }

// The block world's column: the water cells over and under the point (still water or flowing), the floor below them.
static WaterAt box_water(const Sandbox& b, glm::vec3 p) {
  const Voxel& vox = b.vox;
  int still = vox.ids.at("water");
  auto wet = [&](int id) { return id == still || (id > 0 && vox._level[id] > 0); };
  int x = (int)floorf(p.x), y = (int)floorf(p.y), z = (int)floorf(p.z);
  WaterAt w;
  if (!wet(vox.get_block({x, y, z}))) return w;
  int top = y, low = y;
  while (top < y + 32 && wet(vox.get_block({x, top + 1, z}))) top++;
  while (low > y - 32 && wet(vox.get_block({x, low - 1, z}))) low--;
  w.any = true;
  w.surface = top + (vox.get_block({x, top, z}) == still ? 1.0f : 0.9f);
  w.floor = (float)low;
  return w;
}

WaterAt Swim::at(const Game& g, glm::vec3 p) {
  WaterAt w;
  if (!g.swim) return w;
  const Swim& s = *g.swim;
  if (g.box) w = box_water(*g.box, p);
  else if (g.has_gen && !g.test_ground) {
    WorldGen& gen = const_cast<WorldGen&>(g.gen);
    if (gen.ground(p.x, p.z).second == 2) w.any = true, w.surface = (float)WorldGen::WATER_LEVEL, w.floor = gen.surface(p.x, p.z);
  }
  auto inside = [&](const json& b, bool any_height) {
    glm::vec3 at(b["at"][0], b["at"][1], b["at"][2]), half = glm::vec3(b["size"][0], b["size"][1], b["size"][2]) * 0.5f;
    return fabsf(p.x - at.x) <= half.x && fabsf(p.z - at.z) <= half.z && (any_height || (p.y >= at.y - half.y - 0.01f && p.y <= at.y + half.y + 3.0f));
  };
  for (auto& b : s.cfg["water"])
    if (inside(b, false)) w.any = true, w.surface = b["at"][1].get<float>() + b["size"][1].get<float>() * 0.5f, w.floor = b["at"][1].get<float>() - b["size"][1].get<float>() * 0.5f;
  if (w.any)
    for (auto& c : s.cfg["currents"])
      if (inside(c, true)) w.flow = {c["flow"][0].get<float>(), c["flow"][1].get<float>()};
  return w;
}

int Swim::step(float dt, const WaterAt& w, glm::vec3 feet, float tall, glm::vec3& vel, bool up, bool dive, float look) {
  told.clear();
  depth = w.any ? w.surface - feet.y : -1.0f;
  float head = feet.y + tall * 0.9f;
  eye_under = w.any && head < w.surface;
  St was = st;
  if (depth <= 0) st = DRY;
  else if (st == DRY || st == WADE) st = depth > num("swim_depth") ? SURFACE : WADE; // hysteresis: in past chest depth, out below the wade depth
  else if (depth < num("wade_depth")) st = WADE;
  else if (st == SURFACE && dive) st = UNDER;
  else if (st == UNDER && !dive && !eye_under) st = SURFACE;
  if (st != was) changes++;
  if (afloat() && (was == DRY || was == WADE) && vel.y < -num("plunge")) vel.x *= 0.25f, vel.z *= 0.25f, vel.y *= 0.5f, told.push_back("splash");
  bool press = up && !jump_was;
  jump_was = up;
  if (st == SURFACE) { // a spring to the float depth, head out; a press near it jumps out (up a bank)
    float target = w.surface - num("float"), vt = std::clamp((target - feet.y) * 4.0f, -3.0f, 3.0f);
    if (climb > 0) climb -= dt; // climbing a bank: the caller lifts it
    else if (press && fabsf(feet.y - target) < 0.25f) vel.y = num("jump_out");
    else if (vel.y > vt) vel.y = std::max(vt, vel.y - num("gravity") * dt);
    else vel.y = std::min(vt, vel.y + num("lift") * dt);
  } else if (st == UNDER) { // up, down, the look's pitch, else it floats back up
    float vt = (up ? num("rise") : dive ? -num("sink") : num("buoy")) + look * num("rise");
    vel.y = move_toward(vel.y, vt, 8.0f * dt);
  }
  drift = depth > 0 ? glm::vec3(w.flow.x, 0, w.flow.y) : glm::vec3(0);
  int hurt = 0;
  if (eye_under) {
    out_t = 0;
    breath = std::max(0.0f, breath - dt);
    if (breath <= 0 && (drown_t += dt) >= num("drown_every")) drown_t -= num("drown_every"), hurt = (int)num("drown_damage");
  } else if ((out_t += dt) >= num("head_out")) { // the head out a moment: breath comes back fast but visibly
    breath = std::min(breath_max, breath + breath_max / std::max(0.1f, num("refill")) * dt);
    drown_t = 0;
  }
  float moved = last.x < 1e29f ? glm::length(glm::vec2(feet.x - last.x, feet.z - last.z)) : 0;
  if (afloat() && moved < 5) swum += moved;
  for (float every = std::max(1.0f, num("swam_every")); swum >= every; swum -= every) told.push_back("swam");
  last = feet;
  if (st == UNDER && w.surface - head >= num("dive_event") && !dive_told) dive_told = true, told.push_back("dived");
  if (st != UNDER) dive_told = false;
  return hurt;
}

static bool dive_held(const Game& g, const Swim& s) {
  if (g.ai) return s.bot_dive;
  return g.held("crouch") || g.held("sneak"); // the key table (game.h): Left Ctrl or Left Shift by default
}

// The water's touch on someone's effects: "wet" kept on while in it, fire put out.
static void soak(Game& g, Effects& fx, const FxBook& book, const Swim& s) {
  if (!fx.book) return;
  for (auto& k : fx.empty() ? std::vector<std::string>{} : fx.cure("water")) g.happened("cured", k);
  std::string wet = s.cfg.value("wet", "");
  if (!wet.empty() && book.kind(wet)) fx.apply(Json(wet), "water");
}

static void tell(Game& g, const Swim& s) {
  for (auto& e : s.told)
    if (e == "splash") g.sfx("swim_splash");
    else g.happened(e, "");
}

bool Swim::box_step(Sandbox& b, float dt) {
  Game& g = *b.game;
  glm::vec3 p = g.player.position;
  WaterAt w = at(g, p);
  float look = st == UNDER && g.fp ? sinf(g.pitch) * std::min(1.0f, glm::length(glm::vec2(g.want.x, g.want.z))) : 0.0f;
  int hurt = step(dt, w, p, Sandbox::TALL, b.vel, g.want.y > 0, dive_held(g, *this), look);
  tell(g, *this);
  if (depth > 0) soak(g, b.life.fx, b.fxbook, *this);
  if (hurt) {
    b.life.hurt(hurt);
    if (b.life.dead) g.happened("drowned", ""), breath = breath_max;
  }
  creatures(g, &b.mobs, dt);
  return afloat();
}

bool Swim::walk(Game& g, float dt, glm::vec3& v) {
  glm::vec3 p = g.player.position;
  WaterAt w = at(g, p);
  float look = st == UNDER && g.fp ? sinf(g.pitch) * std::min(1.0f, glm::length(glm::vec2(g.want.x, g.want.z))) : 0.0f;
  int hurt = step(dt, w, p, 1.7f, v, g.want.y > 0, dive_held(g, *this), look);
  if (st == DRY && g.player.on_floor) dry_at = p;
  tell(g, *this);
  if (depth > 0 && g.arena) soak(g, g.arena->life.fx, g.arena->fxbook, *this);
  if (hurt && g.arena) {
    g.arena->life.hurt(hurt);
    if (g.arena->life.dead) g.happened("drowned", ""), breath = breath_max;
  } else if (hurt) { // no health in this game: back on dry ground
    g.happened("drowned", "");
    if (Run::died(g)) {} // roguelike_run: drowning ends the run too
    else if (g.prog) Progress::died(g, "drowning");
    else if (dry_at.x < 1e29f) g.player.position = dry_at + glm::vec3(0, 0.2f, 0), v = glm::vec3(0);
    breath = breath_max, drown_t = 0, st = DRY, last = glm::vec3(1e30f);
  }
  creatures(g, g.arena ? &g.arena->mobs : nullptr, dt);
  return afloat();
}

// ---------- the auto-players ----------
void Swim::box_bot(Sandbox& b) {
  Game& g = *b.game;
  bool low = breath < breath_max * 0.4f;
  if (diving && (dive_told || low)) diving = false;
  bot_dive = diving;
  if (st == UNDER && !diving) g.want.y = 1; // up for air (or after a dive)
}

glm::vec3 Swim::bot(Game& g, glm::vec3 want) {
  if (Ach::aim(g) == "/ev/dived" && st == SURFACE && breath >= breath_max * 0.95f) diving = true;
  if (diving && (dive_told || breath < breath_max * 0.4f || !afloat())) diving = false;
  bot_dive = diving;
  if (diving) want.x = want.z = 0;
  if (st == UNDER && !diving) want.y = 1;
  return want;
}

static bool deep_at(const Game& g, glm::vec3 p, float need) {
  WaterAt w = Swim::at(g, p);
  return w.any && w.surface - w.floor >= need;
}

glm::vec3 Swim::aim(Game& g) {
  std::string a = Ach::aim(g);
  if (a != "/ev/swam" && a != "/ev/dived") return glm::vec3(INF);
  glm::vec3 p = g.player.position, probe(0, (float)WorldGen::WATER_LEVEL - 0.5f, 0);
  float need = a == "/ev/dived" ? 4.0f : 2.5f;
  for (auto& b : cfg["water"]) { // a fixed level's own water: its middle
    glm::vec3 at(b["at"][0], b["at"][1], b["at"][2]);
    if (b["size"][1].get<float>() >= need) return at;
  }
  if (!g.has_gen) return glm::vec3(INF);
  glm::vec3 head = normalized(glm::vec3(g.player.velocity.x, 0, g.player.velocity.z));
  if (afloat() && glm::length(head) > 0.5f) // swimming: on across the water
    for (int k = 0; k < 8; k++) {
      glm::vec3 at = p + rotated_y(head, k * 0.785f * (k % 2 ? 1 : -1)) * 20.0f;
      if (deep_at(g, glm::vec3(at.x, probe.y, at.z), need)) return glm::vec3(at.x, (float)WorldGen::WATER_LEVEL, at.z);
    }
  for (float r = 6; r <= 300; r += 6)
    for (int k = 0; k < 32; k++) {
      glm::vec3 at = p + glm::vec3(cosf(k * 0.19635f), 0, sinf(k * 0.19635f)) * r;
      if (deep_at(g, glm::vec3(at.x, probe.y, at.z), need)) return glm::vec3(at.x, (float)WorldGen::WATER_LEVEL, at.z);
    }
  return glm::vec3(INF);
}

static std::string secs(float v) { return std::to_string((int)ceilf(v)); }

std::string Swim::how(const Game& g, const std::string& h) const {
  if (st == UNDER && breath < breath_max * 0.4f) return "come up for air (breath " + secs(breath) + " of " + secs(breath_max) + " s)";
  if (diving || st == UNDER) return "dive under and hold it (breath " + secs(breath) + " of " + secs(breath_max) + " s)";
  std::string a = Ach::aim(g);
  if (a == "/ev/swam" || a == "/ev/dived") {
    glm::vec3 d = g.dest() - g.player.position;
    return afloat() ? "swim across the water" : "walk to the deep water " + std::to_string((int)glm::length(glm::vec2(d.x, d.z))) + " m away";
  }
  return afloat() ? h + ", swimming" : h;
}

std::string Swim::box_plan(const Game&, const std::string& line) const {
  if (st == UNDER && breath < breath_max * 0.4f) return "Goal: air (breath " + secs(breath) + " of " + secs(breath_max) + " s). Plan: swim up to the surface to breathe.";
  return line;
}

// The nearest still water at least `need` deep within `within` m of the player (INF none): rings outwards.
static glm::vec3 sea_near(Sandbox& b, float within, float need) {
  glm::vec3 p = b.game->player.position;
  int still = b.vox.ids.at("water");
  for (int r = 2; r <= within; r += 2)
    for (int k = 0, n = std::max(8, r * 3); k < n; k++) {
      float a = k * (float)TAU / n;
      int x = (int)floorf(p.x + cosf(a) * r), z = (int)floorf(p.z + sinf(a) * r), y = b.vox.surface(x, z);
      if (y < 0 || b.vox.get_block({x, y, z}) != still) continue;
      WaterAt w = box_water(b, glm::vec3(x + 0.5f, y + 0.5f, z + 0.5f));
      if (w.surface - w.floor >= need) return glm::vec3(x + 0.5f, w.surface, z + 0.5f);
    }
  return glm::vec3(INF);
}

int swim_job(Bot& bot, const std::string& aim) {
  Game& g = *bot.game;
  Sandbox& b = *bot.box;
  if (!g.swim || (aim != "/ev/swam" && aim != "/ev/dived")) return -1;
  Swim& s = *g.swim;
  bool dive = aim == "/ev/dived";
  glm::vec3 to = s.afloat() ? g.player.position : sea_near(b, 48, dive ? 4.0f : 2.5f);
  if (to.x >= INF) {
    bot._say("wander", "look for deep water");
    return bot._wander() ? 1 : 0;
  }
  bot._say("swim", "walk " + std::to_string((int)glm::length(glm::vec2(to.x - g.player.position.x, to.z - g.player.position.z))) + " m into the deep water");
  for (double t = 0; !s.afloat(); t += b.last_dt) {
    if (t > 40) return 0;
    glm::vec3 go = to - g.player.position;
    go.y = 0;
    glm::vec3 n = normalized(go);
    bool stuck = t > 0.5 && glm::length(glm::vec2(b.vel.x, b.vel.z)) < 0.3f; // a bank or a step: hop
    g.want = glm::vec3(n.x, stuck ? 1.0f : 0.0f, n.z);
    bot._face_walk(go);
    if (!bot._wait()) return 0;
  }
  if (dive) {
    bot._say("swim", "dive under and hold it till its head is 2 m down, then come up for air");
    s.diving = true;
    for (double t = 0; t < 20 && s.diving; t += b.last_dt) {
      g.want = glm::vec3(0);
      if (!bot._wait()) return s.diving = false, 0;
    }
    s.diving = false;
    for (double t = 0; t < 10 && s.st == Swim::UNDER; t += b.last_dt) // Swim::box_bot swims it up
      if (!bot._wait()) return 0;
    return s.dive_told || s.st != Swim::UNDER ? 1 : 0;
  }
  bot._say("swim", "swim across the water");
  glm::vec3 head = normalized(glm::vec3(to.x - g.player.position.x, 0, to.z - g.player.position.z));
  if (glm::length(head) < 0.5f) head = glm::vec3(bot.heading);
  for (double t = 0; t < 25 && s.afloat(); t += b.last_dt) {
    glm::vec3 p = g.player.position;
    for (int k = 0; k < 4 && !deep_at(g, glm::vec3(p.x + head.x * 3, p.y + 0.5f, p.z + head.z * 3), 1.5f); k++) head = glm::vec3(-head.z, 0, head.x); // the shore ahead: turn
    g.want = head;
    bot._face_walk(head);
    if (!bot._wait()) return 0;
  }
  return 1;
}

// ---------- creatures and bodies ----------
void Swim::creatures(Game& g, Mobs* m, float dt) {
  if (!m || !cfg["creatures"].is_array() || cfg["creatures"].empty() || (fish_t -= dt) > 0) return;
  fish_t = std::max(0.5f, num("creature_every"));
  int n = 0;
  for (auto& c : m->live) n += c->mode != "dead" && json_get(c->k(), "aquatic", false) == true;
  if (n >= (int)num("creature_cap")) return;
  json ring = cfg.value("creature_ring", json{8, 24});
  float a = rng.randf() * (float)TAU, r = rng.range(ring[0].get<float>(), ring[1].get<float>());
  glm::vec3 at = g.player.position + glm::vec3(cosf(a), 0, sinf(a)) * r;
  if (g.box) {
    int y = g.box->vox.surface((int)floorf(at.x), (int)floorf(at.z));
    if (y < 0) return;
    at.y = y + 0.5f;
  } else at.y = std::min(g.player.position.y, (float)WorldGen::WATER_LEVEL - 0.5f);
  WaterAt w = Swim::at(g, at);
  if (!w.any || w.surface - w.floor < 1.5f) return;
  std::string name = cfg["creatures"][rng.range(0, (int)cfg["creatures"].size() - 1)];
  m->spawn(name, glm::vec3(at.x, (w.surface + w.floor) * 0.5f - 0.3f, at.z));
}

bool Swim::mob(Mobs& m, Mob& c, double dt) {
  Game& g = m._g();
  if (!g.swim) return false;
  const Json& k = c.k();
  float h = json_get(k, "h", 1.0).get<float>(), r = json_get(k, "r", 0.3).get<float>();
  bool aquatic = json_get(k, "aquatic", false) == true, swims = json_get(k, "swims", true) == true;
  WaterAt w = at(g, c.p + glm::vec3(0, 0.05f, 0));
  if (!w.any || w.surface - c.p.y < h * 0.4f) {
    if (aquatic && c.floor) c.v.x = c.v.z = 0; // a water creature on land flaps where it lies
    return false;
  }
  if (aquatic) { // mid-water, never out of it: water too shallow ahead turns it round
    float mid = std::max(w.floor + 0.2f, std::min(w.surface - h - 0.3f, (w.surface + w.floor) * 0.5f - h * 0.5f));
    c.v.y = std::clamp((mid - c.p.y) * 2.0f, -1.5f, 1.5f);
    glm::vec3 d(c.dir.x, 0, c.dir.z);
    if (glm::length(d) > 0.05f) {
      WaterAt a = at(g, c.p + normalized(d) * (r + 0.6f) + glm::vec3(0, 0.05f, 0));
      if (!a.any || a.surface - a.floor < h + 0.3f) c.dir = -c.dir, c.v.x = c.v.z = 0;
    }
  } else if (swims) { // floats at the top, the head out
    float vt = std::clamp((w.surface - h * 0.6f - c.p.y) * 3.0f, -3.0f, 3.0f);
    c.v.y = c.v.y < vt ? std::min(vt, c.v.y + (float)(60.0 * dt)) : vt;
  } else c.v.y = std::max(c.v.y, -2.0f); // sinks slowly to the bottom
  return true;
}

void Swim::buoy(const Game& g, PBody& b, float h, float gravity) {
  glm::vec3 e = b.ext();
  WaterAt w = at(g, b.p - glm::vec3(0, e.y * 0.9f, 0));
  if (!w.any) return;
  float sub = std::clamp((w.surface - (b.p.y - e.y)) / (2 * e.y), 0.0f, 1.0f);
  if (sub <= 0) return;
  auto it = density.find(b.kind);
  float vol = b.sphere ? 4.18879f * e.x * e.x * e.x : 8 * e.x * e.y * e.z, rho = it != density.end() ? it->second : b.mass / std::max(vol, 1e-3f);
  b.v.y += gravity * std::min(2.5f, 1000.0f / std::max(rho, 1.0f)) * sub * h; // lighter than water floats, heavier sinks slowly
  float drag = std::max(0.0f, 1.0f - 2.0f * sub * h);
  b.v *= drag, b.w *= drag;
  b.v.x += (w.flow.x - b.v.x) * std::min(1.0f, sub * h), b.v.z += (w.flow.y - b.v.z) * std::min(1.0f, sub * h);
}

// ---------- the view, saving ----------
void Swim::tint(const Game& g, View& v, glm::vec3 eye) const {
  WaterAt w = at(g, eye);
  if (!w.any || eye.y >= w.surface) return;
  glm::vec3 c = hex_colour(cfg.value("tint", "#1e4a78"));
  json fog = cfg.value("fog", json{0, 14});
  v.sky = c;
  v.fog = glm::vec3(fog[0].get<float>(), fog[1].get<float>(), 1.0f);
  v.ambient = glm::mix(v.ambient, srgb_to_linear(c), 0.5f);
}

void Swim::draw() const {
  if (sheet.vao) ps1_draw(sheet, world_material(), glm::mat4(1));
}

json Swim::save() const { return {{"breath", breath}, {"st", (int)st}}; }
void Swim::load(const json& j) { breath = j.value("breath", breath_max), st = (St)j.value("st", 0); }
