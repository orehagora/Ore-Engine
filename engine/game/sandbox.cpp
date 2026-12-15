// game/sandbox.gd: everything but its widgets (the screens draw from this state), and game/hand.gd's moving values.
#include "sandbox.h"
#include "pack.h"
#include "guns.h"
#include "charbuild.h"
#include "game.h"
#include "trace.h"
#include "clock.h"
#include "library.h"
#include "log.h"
#include "orbit.h"
#include "stance.h"
#include "swim.h"
#include "units/air_jump.h"
#include "units/ground_move.h"
#include "units/air_control.h"
#include "units/ladder_climb.h"
#include "units/fall_damage.h"
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>
using nlohmann::json;

constexpr double PI = 3.14159265358979323846, TAU = 2 * PI;
static const glm::vec3 NIGHT_SKY = hex_colour("#0c1022"), NIGHT_AMB = hex_colour("#2c3450");
static const glm::ivec3 UP{0, 1, 0}, DOWN{0, -1, 0};
// Godot key codes (stream.gd passes them as the shell sends them) and mouse buttons
constexpr int KS = 1 << 22, KEY_ESCAPE = KS + 1, KEY_ENTER = KS + 5, KEY_KP_ENTER = KS + 6, KEY_UP = KS + 16, KEY_DOWN = KS + 18,
              KEY_SPACE = 32, KEY_1 = 49, KEY_9 = 57, KEY_C = 67, KEY_E = 69, KEY_S = 83, KEY_W = 87;
constexpr int MOUSE_LEFT = 1, MOUSE_RIGHT = 2, WHEEL_UP = 4, WHEEL_DOWN = 5;

static float move_toward(float from, float to, float d) { return fabsf(to - from) <= d ? to : from + (to > from ? d : -d); }
static float num(const json& j, const char* k, float fb) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<float>() : fb; }
static float jnum(const Json& j, const char* k, float fb) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<float>() : fb; }
static std::string str(const json& j, const char* k, const std::string& fb = "") { return j.is_object() && j.contains(k) && j[k].is_string() ? j[k].get<std::string>() : fb; }
static bool truthy(const json& d, const char* k) { return d.contains(k) && (d[k].is_boolean() ? d[k].get<bool>() : d[k].is_number() ? d[k].get<double>() != 0 : !d[k].is_null()); }
static float smoothstep(float a, float b, float s) { s = std::clamp((s - a) / (b - a), 0.0f, 1.0f); return s * s * (3 - 2 * s); }
static bool intersects(glm::vec3 ap, glm::vec3 as, glm::vec3 bp, glm::vec3 bs) { // AABB.intersects: touching is not overlapping
  for (int a = 0; a < 3; a++)
    if (ap[a] >= bp[a] + bs[a] || ap[a] + as[a] <= bp[a]) return false;
  return true;
}
static void bump(Json& d, const std::string& k, int n) { d[k] = (d.contains(k) ? d[k].get<int>() : 0) + n; }

Json slot_json(const Slot& s) {
  if (s.empty()) return Json::object();
  Json j = {{"item", s.item}, {"n", s.n}};
  if (s.wear) j["wear"] = *s.wear;
  return j;
}

// ---------- making it ----------
void Sandbox::prepare(const json& rec, const Json* keep) {
  const json& spec = rec["sandbox"];
  glm::vec3 start = v3(rec.value("start", json{0, 0, 0}));
  saved = keep ? *keep : SandboxWorld::read(rec); // a saved game of this record: its edits go into the first chunks
  if (!saved.is_object()) saved = Json::object();
  vox.edits = SandboxWorld::edits_of(saved);
  if (saved.contains("facing")) // how each placed bed was turned
    for (auto& [k, v] : saved["facing"].items()) vox.facing[SandboxWorld::_vi(k)] = (int)posmod((int64_t)v.get<double>(), 4);
  if (!saved.empty()) {
    realm.return_at = saved.contains("return_at") && saved["return_at"][1].get<double>() > -999.0 ? SandboxWorld::_v(saved["return_at"]) : glm::vec3(INF);
    for (auto& r : json_get(saved, "down", Json::array())) realm.down.insert(r.get<std::string>());
  }
  realm.box = this;
  json cr = spec.value("creatures", json::object());
  bool no_boss = cr.is_object() && cr.value("boss", "") == "none";
  vox.plan = [this, &spec, start, no_boss] { // planned once the noise is set, before the first chunks are made
    if (!spec.contains("village") || truthy(spec, "village"))
      village = Village::plan(vox, start, Lib::read("res://game/sandbox/village.json", Json::object()), (int)num(spec, "seed", 1));
    realm.plan(no_boss);
  };
  if (Trace::hooks) vox.sync = true;
  vox.setup(spec, saved.contains("player") ? SandboxWorld::_v(saved["player"]) : start);
  vox.plan = nullptr;
  // the item table, its pictures, the recipes and the drops' meshes: data only (GL objects promised off the render thread)
  for (size_t id = 1; id < defs.size(); id++)
    if (num(defs[id], "hard", 1) >= 0) {
      Item it;
      it.block = (int)id;
      it.face = _block_icon((int)id); // flat: the dropped block's faces, and the icon of a non-box block
      if (!((vox._small[id] == 1 && vox._parts[id].empty()) || num(defs[id], "glass", 0) != 0)) it.cube = _cube_icon((int)id);
      items[defs[id]["name"].get<std::string>()] = std::move(it);
    }
  Json data = Lib::read("res://game/sandbox/items.json", Json::object());
  bool filled = !called.empty();
  for (auto& it : json_get(data, "items", Json::array())) {
    std::string name = it["name"];
    if (it.contains("called") && !filled) called[name] = it["called"]; // filled once: the render thread may be reading it
    Item& i = items[name];
    i = Item{};
    i.tool = it.value("tool", ""), i.tier = (int)jnum(it, "tier", 0), i.speed = jnum(it, "speed", 1), i.stack = (int)jnum(it, "stack", 64);
    i.uses = (int)jnum(it, "uses", 0), i.dmg = jnum(it, "dmg", 1), i.food = (int)jnum(it, "food", 0), i.armour = (int)jnum(it, "armour", 0);
    i.plants = it.value("plants", ""), i.opens = it.value("opens", ""), i.shape = it.value("icon", ""), i.ic = json_get(it, "ic", Json::object());
    i.face = _shape_icon(data["shapes"][i.shape], i.ic);
  }
  Json rdata = Lib::read("res://game/sandbox/recipes.json", Json::object());
  repair = json_get(rdata, "repair", Json::object());
  bench.init(this, rdata);
  recipes = bench.all();
  trades = json_get(Lib::read("res://game/sandbox/village.json", Json::object()), "trades", Json::array());
  fxbook.load(rec); // status effects (effects.h)
  Guns::add_items(*this, rec); // guns_hitscan_projectile: its kinds and ammo as bag items
  mobs.setup(this, rec); // creature_ai.gd setup's data (it reads the index and every model's sidecar): off the render thread
  std::vector<Vertex> v;
  std::vector<uint32_t> idx;
  auto cube = [&](float s, glm::vec3 c) { // unshaded (vertex alpha 0 glows), its picture once on each face
    v.clear(), idx.clear();
    uint8_t col[4];
    vertex_colour(col, srgb_to_linear(c), 0);
    box_add(v, idx, glm::vec3(0), glm::vec3(s), col);
    for (auto& x : v) x.uv = x.uv / s + 0.5f;
    return mesh_create(v, idx);
  };
  _drop_mesh = cube(0.25f, glm::vec3(1)), _orb_mesh = cube(0.14f, hex_colour("#8aff5a"));
  v.clear(), idx.clear();
  uint8_t white[4] = {255, 255, 255, 0};
  box_add(v, idx, glm::vec3(0), glm::vec3(0.5f, 0.35f, 0.5f), white);
  for (auto& x : v) x.uv = x.uv / 0.5f + 0.5f;
  _pile_mesh = mesh_create(v, idx);
  uint8_t px[4] = {255, 255, 255, 255};
  _white = texture_create(px, 1, 1);
}

void Sandbox::setup(Game& g) {
  game = &g;
  const json& spec = g.rec["sandbox"];
  glm::vec3 start = v3(g.rec.value("start", json{0, 0, 0}));
  rng = GodotRng((uint64_t)(int64_t)(num(spec, "seed", 1) + 5));
  life.box = this, life.game = &g;
  life.fx.book = &fxbook, life.fx.immune.clear();
  for (auto& n : json_get(json_get(fxbook.cfg, "player", Json::object()), "immune", Json::array()))
    if (n.is_string()) life.fx.immune.push_back(n);
  Fx::resist(life.fx, json_get(fxbook.cfg, "player", Json::object())); // damage types (effects.h)
  life.home = start;
  if (saved.empty())
    for (auto& it : spec.value("give", json::array())) add(it[0], it[1].get<int>()); // a record may start you with something
  day = num(spec, "day_start", 0.08f);
  _sky = hex_colour(g.rec.value("sky", "#1b1526")), _amb = hex_colour(g.rec.value("ambient", "#8a86a8"));
  sky = _sky, ambient = _amb, sun_dir = g.level.env.sun;
  g.apply_options(); // pause.gd made with the sandbox: the options, the view distance among them
  spawn(start);
  world.init(this);
  bow.init(this);
  if (!saved.empty()) world.restore(saved);
  mobs.place_configured(g.rec);
  last_pos = g.player.position;
  hand._hp = life.hp;
  bot.init(this);
  ticked = [this] { bot.resume(); };
  bot.run();
}

void Sandbox::free_all() {
  vox.free_all();
  for (auto& [k, it] : items)
    for (Icon* ic : {&it.face, &it.cube})
      if (ic->tex) texture_free(ic->tex), ic->tex = 0;
  for (Mesh* m : {&_drop_mesh, &_orb_mesh, &_pile_mesh})
    if (m->count) mesh_free(*m);
  if (_white) texture_free(_white), _white = 0;
}

// Puts the player on the ground at a column (also after falling out of the world).
void Sandbox::spawn(glm::vec3 at) {
  int x = (int)floorf(at.x), z = (int)floorf(at.z);
  int y = vox.surface(x, z);
  if (y < 0) y = vox.top(x, z); // that column is not made yet (waking far from home): the ground it will have, not y 0 inside the rock
  game->player.position = glm::vec3(x + 0.5f, y + 1.0f, z + 0.5f);
  vel = glm::vec3(0);
}

// Everything is made before the loading screen goes: the chunks in view have their meshes.
bool Sandbox::ready_to_show() const {
  Chunk c = Voxel::chunk_of(game->player.position);
  for (int dz = -2; dz <= 2; dz++)
    for (int dx = -2; dx <= 2; dx++)
      if (!vox.meshes.count({c.first + dx, c.second + dz})) return false;
  return true;
}

void Sandbox::tick(float delta) {
  Game& g = *game;
  last_dt = delta;
  { FrameTime t(FP_CHUNKS); vox.update(g.player.position); }
  if (g.ai != _was_ai) {
    _was_ai = g.ai;
    mining = using_ = _lmb = _rmb = false;
    set_open(false);
    if (g.ai) bot.epoch++; // handed back: whatever it was doing is stale, it plans again from here
  }
  if (g.state == "title") g._menu(); // the one main menu (game.cpp): New game, Continue
  if (g.ai && g.pause_on) g.set_pause(false); // the auto-player never plays paused
  if (g.state == "play" && g.pause_on) { // paused: the world stands still (the stream around the TV goes on)
    g.want = glm::vec3(0);
  } else if (g.state == "play" && (life.dead || life.sleep_t > 0)) { // dead or asleep: nothing moves for the player
    life.tick(delta);
    FrameTime t(FP_MOBS);
    mobs.update(delta);
  } else if (g.state == "play") {
    clock += delta;
    if (g.ai) {
      if (ticked) { FrameTime t(FP_BOT); ticked(); } // the auto-player sets this tick's controls
      if (g.swim) g.swim->box_bot(*this); // under water: dive for an achievement or swim up for air (swim.h)
    } else {
      g.want = open || g.typing || (g.cb && g.cb->shown(g)) ? glm::vec3(0) : g._human(); // a character screen stops the body too
      mining = _lmb && !open;
      using_ = _rmb && !open;
    }
    if (!life.fx.can_act()) g.want = glm::vec3(0), mining = using_ = false; // stunned (effects.h)
    _move(delta);
    if (g.guns) g.guns->tick(delta); // guns_hitscan_projectile: a held gun takes the mine button
    _dig(delta);
    _carry(delta);
    bow.tick(delta);
    life.tick(delta);
    { FrameTime t(FP_MOBS); mobs.update(delta); }
    world.tick(delta);
    realm.tick(delta);
    bench.tick(delta);
    last_pos = g.player.position;
  }
  if (!g.pause_on) _day(delta);
  _torchlight(delta);
  // the camera at the eyes, yaw then pitch: main.cpp camera()
  hand.tick(*this, delta);
  _mouse_sync();
  _name_t -= delta, _msg_t -= delta; // _show's timers (its widgets are the screens')
}

// The one place the screens hand the mouse over: a screen opened or shut by any route since the last tick frees or
// takes back the mouse; the window coming back into focus takes it back while the human plays with no screen open.
void Sandbox::_mouse_sync(bool refocus) {
  Game& g = *game;
  bool human = g.mouse && !g.ai && g.state == "play" && g.fp && !g.typing;
  bool menu = open || g.pause_on;
  if (human && (menu != _open_was || (refocus && !menu))) g.mouse(!menu);
  _open_was = menu;
}

// ---------- body ----------
// Walk, fall and jump through the blocks: a box 0.6 x 1.8 x 0.6 moved one axis at a time against the grid.
bool Sandbox::_hits(glm::vec3 p) const { return hits_box(p, R, TALL * (game ? game->stand : 1.0f)); }

void Sandbox::_move(float delta) {
  Game& g = *game;
  if (g.stance && g.stance->step(g, delta)) return; // a mantle moved the body (stance.h)
  const json& m = g.rec["mover"];
  const auto run = GroundMove::run(g.rec, num(m, "speed", 4.3f), g.ai || g.held("run"));
  const float speed = run.speed, accel = num(m, "accel", 40), gravity = num(m, "gravity", 26);
  const float jump = GroundMove::jump_height(g.rec, num(m, "jump", 1.25f));
  glm::vec3 dir(g.want.x, 0, g.want.z);
  if (float l = glm::length(dir); l > 1) dir /= l;
  glm::vec3 p = g.player.position;
  bool wet = _wet(p); // in flowing water: slower, sinks slowly, jump swims up, no fall damage
  bool afloat = g.swim && g.swim->box_step(*this, delta); // swimming_deep_water (swim.h): floats, dives, breath; no gravity
  float sp = speed * (wet ? 0.55f : 1.0f) * (float)life.fx.mul("speed") * (g.stance ? g.stance->speed() : 1.0f) * (g.swim ? g.swim->speed_mul() : 1.0f); // exactly 1 with no effect
  const bool in_water = g.swim && g.swim->depth > 0; // deep or shallow (swim.h)
  const bool ladder = _on_ladder(p);
  const bool airborne = !on_floor && !wet && !afloat && !in_water && !ladder;
  const float steering = airborne ? AirControl::rate(g.rec, glm::length(dir) > 0.05f, accel) : accel;
  const bool instant = run.instant && on_floor && !wet && !afloat && !ladder;
  vel.x = instant ? dir.x * sp : move_toward(vel.x, dir.x * sp, steering * delta);
  vel.z = instant ? dir.z * sp : move_toward(vel.z, dir.z * sp, steering * delta);
  if (!afloat) vel.y = std::max(vel.y - gravity * delta, wet ? -2.0f : -40.0f);
  if (wet || in_water) _fall = 0;
  if (ladder) { // walking into it or jumping climbs, otherwise it holds you (slow slide)
    const auto& rule = json_get(g.rec, "ladder_climb", json());
    if (!g.ai && rule.is_object() && rule.value("sneak_hold", false) && g.held("sneak"))
      vel.y = 0;
    else vel.y = g.want.y > 0 || glm::length(dir) > 0.1f ? LadderClimb::speed(rule, 2.6f) : std::max(vel.y, -1.5f);
    _fall = 0;
  } else if (afloat) {
  } else if (wet && g.want.y > 0) {
    vel.y = std::max(vel.y, 2.4f);
  } else if (g.want.y > 0 && on_floor && jump > 0 && gravity > 0) {
    vel.y = sqrtf(2.0f * gravity * jump);
    g.sfx("jump");
    life.tire(0.05);
  }
  if (g.air_jump) g.air_jump->step(g, on_floor, !ladder && !wet && !afloat && !in_water && life.fx.can_act(), gravity, vel.y);
  bool was = on_floor;
  on_floor = false;
  for (int a : {1, 0, 2}) {
    float d = (vel[a] + (g.swim ? g.swim->drift[a] : 0.0f)) * delta; // a current adds to the step (swim.h)
    if (d == 0) continue;
    p[a] += d;
    if (a != 1 && was && g.stance && g.stance->edge() && !hits_box(p + glm::vec3(0, -0.55f, 0), R, 0.5f)) { p[a] -= d, vel[a] = 0; continue; } // sneaking: not off the edge
    if (_hits(p)) {
      if (a == 1 && d < 0) {
        p.y = land_y(p, R);
        on_floor = true;
      } else if (a == 1) {
        p.y = floorf(p.y + TALL) - TALL - 0.001f;
      } else if ((was || wet || in_water) && !_hits(p + glm::vec3(0, 0.55f, 0))) {
        p.y += 0.55f; // half a block (a slab, a stair) is walked up without a jump; gravity sets it down
        continue;
      } else {
        p[a] -= d;
        if (wet || in_water) vel.y = std::max(vel.y, 2.6f); // swimming against a bank climbs out
        if (in_water) g.swim->climb = 0.2f;                 // (the float spring lets it)
      }
      vel[a] = 0;
    }
  }
  if (!on_floor && was && vel.y <= 0 && _hits(p + glm::vec3(0, -0.02f, 0))) on_floor = true;
  if (on_floor && !was && _fall > 1.2f) {
    g.sfx("land");
    if (int damage = FallDamage::points(g.rec, _fall, true)) life.hurt(damage);
  }
  _fall = on_floor ? 0 : _fall + std::max(0.0f, -vel.y * delta);
  if (p.y < -4.0f) { // fell out of the world: back on the ground
    spawn(p);
    return;
  }
  life.tire(glm::length(glm::vec2(p.x - g.player.position.x, p.z - g.player.position.z)) / 50.0);
  g.player.position = p;
  float sp2 = glm::length(glm::vec2(vel.x, vel.z));
  _step -= delta * sp2;
  if (on_floor && sp2 > 0.4f && _step <= 0) {
    _step = 1.5f;
    int under = vox.get_block({(int)floorf(p.x), (int)floorf(p.y) - 1, (int)floorf(p.z)});
    std::string tool = under > 0 ? str(defs[under], "tool") : "";
    g.sfx(tool == "pick" ? "footstep_stone" : tool == "axe" ? "footstep_wood" : "footstep_grass");
  }
}

bool Sandbox::_on_ladder(glm::vec3 p) const {
  if (game && !LadderClimb::enabled(game->rec)) return false;
  for (float y : {0.1f, 1.0f}) {
    int id = vox.get_block({(int)floorf(p.x), (int)floorf(p.y + y), (int)floorf(p.z)});
    if (id > 0 && truthy(defs[id], "climb")) return true;
  }
  return false;
}

// In flowing water (a spring or rill at the feet or the chest)?
bool Sandbox::_wet(glm::vec3 p) const {
  for (float y : {0.1f, 1.0f}) {
    int id = vox.get_block({(int)floorf(p.x), (int)floorf(p.y + y), (int)floorf(p.z)});
    if (id > 0 && vox._level[id] > 0) return true;
  }
  return false;
}

// A solid top the box overlaps (-INF when none): the first whole block's top, else the highest of the slab and stair
// boxes it overlaps. For a box one row high (land_y) that is the highest top there.
float Sandbox::top_hit(glm::vec3 p, float r, float tall) const {
  float best = -INF;
  glm::vec3 me = p - glm::vec3(r, 0, r), size(r * 2, tall, r * 2);
  for (int y = (int)floorf(p.y); y <= (int)floorf(p.y + tall - 0.001f); y++)
    for (int z = (int)floorf(p.z - r); z <= (int)floorf(p.z + r); z++)
      for (int x = (int)floorf(p.x - r); x <= (int)floorf(p.x + r); x++) {
        glm::ivec3 c(x, y, z);
        if (!vox.solid(c)) continue;
        int id = vox.get_block(c);
        if (game && game->swim && id == vox.ids.at("water")) continue; // swimming_deep_water: still water is a volume, not a floor
        if (id < 0 || vox._parts[id].empty()) return y + 1.0f;
        for (const Aabb& b : vox._parts[id])
          if (intersects(glm::vec3(c) + b.position, b.size, me, size)) best = std::max(best, y + b.position.y + b.size.y);
      }
  return best;
}

// Where a box falling onto blocks comes to rest: the top of what is under its feet (a block, a slab's middle).
float Sandbox::land_y(glm::vec3 p, float r) const {
  float top = top_hit(p, r, 0.01f);
  return top > -1e9f ? top : floorf(p.y) + 1.0f;
}

glm::vec3 Sandbox::eye() const { return game->player.position + glm::vec3(0, Game::EYE * game->stand, 0); }
glm::vec3 Sandbox::aim() const {
  if (game->orbit && game->orbit->aims_through_camera() && !game->ai) { // the orbit camera (orbit.h): from the eyes to what the reticle is on (the auto-player aims with its eyes)
    AimHit a = aim_at(*game);
    glm::vec3 d = a.point + a.dir * 0.02f - eye();
    return glm::length(d) > 0.3f ? d / glm::length(d) : a.dir;
  }
  float y = game->yaw, p = game->pitch;
  return {-sinf(y) * cosf(p), sinf(p), -cosf(y) * cosf(p)};
}
glm::ivec3 Sandbox::feet() const {
  glm::vec3 p = game->player.position;
  return {(int)floorf(p.x), (int)floorf(p.y + 0.01f), (int)floorf(p.z)};
}
Voxel::Hit Sandbox::look() const { return vox.ray(eye(), aim(), REACH); } // the block under the crosshair within reach

// ---------- mining and placing ----------
// Seconds to break a block with an item in hand: hardness x 1.5 when it drops something (x 5 when the tool is too weak
// or missing), divided by the tool's speed when it is the right kind of tool. INF = cannot be broken.
double Sandbox::mine_time(int id, const std::string& name) const { // in doubles, as GDScript: the tick a block breaks on is Godot's
  const json& d = defs[id];
  double hard = d.contains("hard") && d["hard"].is_number() ? d["hard"].get<double>() : 1.0;
  if (hard < 0) return INF;
  const Item* it = item(name);
  double fast = it && !it->tool.empty() && it->tool == str(d, "tool") ? it->speed : 1.0;
  return std::max(0.05, hard * (harvests(id, name) ? 1.5 : 5.0) / fast);
}

// Does breaking this block with this in hand give its drop? Blocks with a tier need a pick of that tier.
bool Sandbox::harvests(int id, const std::string& name) const {
  int need = (int)num(defs[id], "tier", 0);
  const Item* it = item(name);
  return need == 0 || (it && it->tool == "pick" && it->tier >= need);
}

void Sandbox::_dig(float delta) {
  Voxel::Hit hit = look();
  Mobs::Foe foe = mining && !open ? mobs.pick(eye(), aim(), std::min(REACH - 1.0f, hit.id >= 0 ? hit.t : REACH)) : Mobs::Foe{};
  _swing_t -= fabsf(delta - 1.0f / 60) < 1e-7f ? 1.0 / 60 : delta;
  if (!foe.empty()) { // a creature in front of the block: the button swings at it instead
    hit = {};
    if (_swing_t <= 0) _swing_t = 0.45, attack(foe.c);
  } else if (!mining) {
    _swing_t = 0; // the first swing of a new press is at once
  }
  glm::ivec3 cell = hit.id >= 0 ? hit.cell : NOWHERE;
  if (!mining || cell != _mine_cell) _mine_t = 0;
  _mine_cell = cell;
  float crack = 0;
  if (mining && hit.id >= 0 && mine_time(hit.id, held()) < INF) {
    _mine_t += fabsf(delta - 1.0f / 60) < 1e-7f ? 1.0 / 60 : delta; // Godot's physics step is the double 1/60: summed as it sums it
    double done = _mine_t / mine_time(hit.id, held());
    crack = (float)done;
    _dig_sfx -= delta;
    if (_dig_sfx <= 0) _dig_sfx = 0.27f, game->sfx("hit_light");
    if (done >= 1) {
      _break(cell, hit.id);
      crack = 0, _mine_t = 0;
    }
  }
  vox.target = cell != NOWHERE && !open ? glm::vec3(cell) : glm::vec3(-9999);
  vox.crack = crack;
}

void Sandbox::_break(glm::ivec3 cell, int id) {
  const json d = defs[id];
  std::string name = d["name"];
  vox.set_block(cell, 0);
  if (str(d, "use") == "door") // a door is two blocks: the other half goes too
    for (glm::ivec3 o : {cell + UP, cell + DOWN})
      if (vox.get_block(o) > 0 && str(defs[vox.get_block(o)], "use") == "door") vox.set_block(o, 0);
  world.changed(cell, id, 0);
  std::string tool = str(d, "tool");
  game->sfx(tool == "pick" ? "footstep_stone" : tool == "axe" ? "footstep_wood" : "footstep_grass");
  bump(stats["mined"], name, 1);
  life.tire(0.025);
  glm::vec3 mid = glm::vec3(cell) + glm::vec3(0.5f);
  std::string drops = str(d, "drop", name);
  if (harvests(id, held()) && !drops.empty() && rng.randf() < num(d, "chance", 1)) drop(drops, 1, mid);
  if (d.contains("xp") && harvests(id, held())) orb(rng.range(d["xp"][0].get<int>(), d["xp"][1].get<int>()), mid);
  for (auto& e : d.value("extra", json::array()))
    if (rng.randf() < e[1].get<float>()) drop(e[0].get<std::string>(), 1, mid);
  wear(1);
  if (name.ends_with("_ore") && _said[name] <= 0) { // found something: once a minute per kind
    _said[name] = 60;
    game->happened("see", replace_all(name, "_", " "));
  }
}

// n of an item pop out at a point and fly into the player's pocket (a broken block, a creature's drops).
void Sandbox::drop(const std::string& it, int n, glm::vec3 at) { _drops.push_back({it, n, 0, 0, at, at}); }

// Experience: a small green orb pops out and flies to the player like a drop (survival.gd counts it).
void Sandbox::orb(int n, glm::vec3 at) {
  if (n > 0) _drops.push_back({"", 0, n, 0, at, at});
}

// A swing at a creature with what is in hand: its "dmg" (bare hand 1); a tool or weapon wears by one.
void Sandbox::attack(const MobP& c) {
  game->sfx("swing");
  const Item* it = item(held());
  mobs.hurt(c, (it ? it->dmg : 1.0f) * (float)life.fx.mul("damage") * (float)Fx::taken(mobs, *c, Fx::item_type(*this, held())), game->player.position); // damage types (effects.h)
  Fx::hit_mob(*this, *c, held()); // a weapon that poisons or burns (effects.h)
  life.tire(0.08);
  wear(1);
}

// The tool in hand wears by n uses; at 0 it breaks and is gone.
void Sandbox::wear(int n) {
  Slot& s = inv[sel];
  if (!s.wear) return;
  *s.wear -= n;
  _ui_dirty = true;
  if (*s.wear <= 0) {
    std::string was = s.item;
    inv[sel] = {};
    game->sfx("hit_heavy");
    game->happened("broke", nice(was));
  }
}

// Broken blocks pop up and fly into the player's pocket.
void Sandbox::_carry(float delta_f) {
  double delta = fabsf(delta_f - 1.0f / 60) < 1e-7f ? 1.0 / 60 : delta_f; // Godot's physics step is the double 1/60
  for (auto& [k, t] : _said) t -= delta;
  for (int i = (int)_drops.size() - 1; i >= 0; i--) {
    Drop& d = _drops[i];
    d.t += delta;
    glm::vec3 to = eye() + glm::vec3(0, -0.7f, 0);
    d.at = d.from + (to - d.from) * smoothstep(0.15f, 0.5f, (float)d.t) + glm::vec3(0, sinf(std::min((float)d.t / 0.15f, 1.0f) * (float)PI) * 0.25f, 0);
    d.yaw += delta_f * 5;
    if (d.t >= 0.5f) {
      if (d.xp > 0) life.add_xp(d.xp), game->sfx("pickup_gem");
      else if (add(d.item, d.n) == 0) game->sfx("pickup_coin");
      _drops.erase(_drops.begin() + i);
    }
  }
}

// Puts the held block against the face under the crosshair; never inside the player, never on a non-block.
bool Sandbox::place() {
  Voxel::Hit hit = look();
  const Item* it = item(held());
  if (hit.id < 0 || ((!it || it->block <= 0) && (!it || it->plants.empty()))) return false;
  glm::ivec3 cell = hit.cell + hit.normal;
  int id = it->block > 0 ? it->block : vox.ids.at(it->plants);
  std::string name = defs[id]["name"];
  glm::vec3 a = aim();
  if ((name == "door" || name == "ladder") && fabsf(a.x) > fabsf(a.z)) id = vox.ids.at(name + "_z"); // looking along x: it faces across that
  if (str(defs[id], "form") == "stair") { // it rises away from you: its high side the way you look
    std::string f = fabsf(a.x) > fabsf(a.z) ? (a.x > 0 ? "e" : "w") : (a.z > 0 ? "s" : "n");
    auto k = vox.ids.find(name + (f == "n" ? "" : "_" + f));
    if (k != vox.ids.end()) id = k->second;
  }
  bool merge = str(defs[id], "form") == "slab" && hit.id == id && hit.normal == UP;
  if (merge) cell = hit.cell, id = vox.ids.at(defs[id]["of"].get<std::string>()); // a slab on the top of a slab of its kind: the whole block
  int under = vox.get_block(cell + DOWN), here = vox.get_block(cell);
  bool ok = (here == 0 || here == vox.ids.at("water") || vox._level[std::max(here, 0)] > 0 || merge) && !(vox._solid[id] == 1 && _inside(cell));
  if (!it->plants.empty()) ok = ok && under == vox.ids.at("farmland"); // seeds go on farmland only
  else if (name == "sapling") ok = ok && (under == vox.ids.at("grass") || under == vox.ids.at("dirt") || under == vox.ids.at("farmland"));
  else if (name == "door") ok = ok && vox.get_block(cell + UP) == 0 && vox.solid(cell + DOWN) && !_inside(cell + UP); // two high, standing on something
  if (!ok) {
    game->sfx("ui_denied");
    return false;
  }
  if (vox.models.count(id)) vox.facing[cell] = (int)posmod(std::lround(atan2(-(double)a.x, -(double)a.z) / (PI / 2)), 4); // a bed: its head end away from you
  vox.set_block(cell, id);
  if (name == "door") vox.set_block(cell + UP, id);
  world.changed(cell, here, id);
  take(held(), 1);
  stats["placed"] = stats["placed"].get<int>() + 1;
  game->sfx("block");
  hand.push = 1;
  return true;
}

// The use button pressed: feed the creature in front its taming food, sleep in the bed looked at, put on the armour in
// hand; food in hand is eaten by holding the button (survival.gd); anything else is placed.
bool Sandbox::use_press() {
  Voxel::Hit hit = look();
  Mobs::Foe foe = mobs.pick(eye(), aim(), std::min(REACH - 1.0f, hit.id >= 0 ? hit.t : REACH));
  if (!foe.empty() && json_get(foe.c->k(), "behaviour", "") == "villager" && !trades.empty()) { // its trades in the bag screen
    set_open(true);
    trading = true;
    game->sfx("ui_select");
    _ui_dirty = true;
    return true;
  }
  if (!foe.empty() && mobs.feed(foe.c, held())) {
    take(held(), 1);
    _rmb = false; // the press fed it: no eating starts
    using_ = false;
    return true;
  }
  std::string use = hit.id >= 0 ? str(defs[hit.id], "use") : "";
  const Item* it = item(held());
  if (use == "bell") return realm.ring(hit.cell);
  if (it && !it->opens.empty() && hit.id >= 0) {
    if (realm.activate(hit.cell, it->opens)) {
      take(held(), 1);
      game->sfx("magic_cast");
      tell("THE GATEWAY WAKES");
      return true;
    }
    tell("THAT IS NOT A WHOLE GATEWAY");
    game->sfx("ui_denied");
    return false;
  }
  if (use == "sleep") return life.sleep(hit.cell);
  if (use == "bench" || use == "furnace") {
    set_open(true, use, hit.cell);
    return true;
  }
  if (use == "door") return toggle_door(hit.cell);
  if (use == "chest" && !world.chests.count(hit.cell) && std::count(village.chests.begin(), village.chests.end(), hit.cell)) {
    std::vector<Slot>& slots = world.chest(hit.cell); // a village chest is filled the first time it is opened
    GodotRng lrng(godot_hash_cell(hit.cell.x, hit.cell.y, hit.cell.z, (int64_t)num(game->rec["sandbox"], "seed", 1)));
    int i = 0;
    for (auto& l : json_get(Lib::read("res://game/sandbox/village.json", Json::object()), "loot", Json::array()))
      if (lrng.randf() < l[3].get<float>() && i < 27) {
        slots[i] = {l[0], lrng.range((int)l[1].get<double>(), (int)l[2].get<double>())};
        if (const Item* it2 = item(l[0]); it2 && it2->uses > 0) slots[i].wear = it2->uses;
        i++;
      }
  }
  if (use == "chest") {
    set_open(true);
    chest_at = hit.cell; // after set_open, which clears it
    world.chest(hit.cell);
    game->sfx("chest_open");
    _ui_dirty = true;
    return true;
  }
  if (it && it->tool == "hoe" && hit.id >= 0 && hit.normal == UP && (hit.id == vox.ids.at("grass") || hit.id == vox.ids.at("dirt")) &&
      vox.get_block(hit.cell + UP) == 0) {
    vox.set_block(hit.cell, vox.ids.at("farmland"));
    world.changed(hit.cell, hit.id, vox.ids.at("farmland"));
    wear(1);
    game->sfx("footstep_grass");
    return true;
  }
  if (it && it->armour > 0) {
    Slot worn = armour;
    armour = inv[sel];
    inv[sel] = worn;
    game->sfx("powerup");
    tell("WEARING " + to_upper(nice(armour.item)));
    _ui_dirty = true;
    return true;
  }
  if (it && it->tool == "bow") return true; // held, the button draws the bow (game/bow.cpp)
  if (held() == "pail" || held() == "pail_water") return world.pail(held() == "pail");
  if (it && it->food > 0) return false;
  return place();
}

// Opens a shut door or shuts an open one (both halves); false when someone stands in the doorway of an open one.
bool Sandbox::toggle_door(glm::ivec3 cell) {
  std::vector<glm::ivec3> cells{cell};
  for (glm::ivec3 o : {cell + UP, cell + DOWN})
    if (vox.get_block(o) > 0 && str(defs[vox.get_block(o)], "use") == "door") cells.push_back(o);
  int to = vox.ids.at(defs[vox.get_block(cell)]["turns"].get<std::string>());
  for (glm::ivec3 c : cells)
    if (vox._solid[to] == 1 && (_inside(c) || std::any_of(mobs.live.begin(), mobs.live.end(), [&](const MobP& m) { return m->mode != "dead" && glm::ivec3(glm::floor(m->p)) == c; }))) {
      game->sfx("ui_denied");
      return false;
    }
  for (glm::ivec3 c : cells) vox.set_block(c, to);
  game->sfx("door_open");
  return true;
}

// The open chest takes a bag slot's whole stack (onto its own kind first, then an empty slot); false when it is full.
bool Sandbox::store(int i) {
  std::vector<Slot>& slots = world.chest(chest_at);
  Slot& s = inv[i];
  if (s.empty()) return false;
  int most = items[s.item].stack;
  for (int j = 0; j < 27; j++) // onto stacks of the same kind (never a worn tool)
    if (!s.wear && slots[j].item == s.item && slots[j].n < most) {
      int put = std::min(s.n, most - slots[j].n);
      slots[j].n += put, s.n -= put;
    }
  if (s.n > 0) {
    auto free = std::find_if(slots.begin(), slots.end(), [](const Slot& x) { return x.empty(); });
    if (free == slots.end()) {
      _ui_dirty = true;
      return false;
    }
    *free = s;
  }
  inv[i] = {};
  _ui_dirty = true;
  game->sfx("ui_move");
  return true;
}

// A chest slot back into the bag (what does not fit stays in the chest).
bool Sandbox::fetch(int j) {
  std::vector<Slot>& slots = world.chest(chest_at);
  if (slots[j].empty() || !put(slots[j])) return false;
  slots[j] = {};
  _ui_dirty = true;
  game->sfx("ui_move");
  return true;
}

// The compass line: the way you face and where you stand.
std::string Sandbox::compass() const {
  static const char* dirs[] = {"N", "NW", "W", "SW", "S", "SE", "E", "NE"};
  glm::ivec3 p = feet();
  char b[96];
  snprintf(b, sizeof b, "%s  %d %d %d", dirs[posmod(std::lround(game->yaw / (TAU / 8.0)), 8)], p.x, p.y, p.z);
  return b;
}

// A short line where the held item's name shows, for a few seconds.
void Sandbox::tell(const std::string& text, float seconds) { _msg = text, _msg_t = seconds; }

MobP Sandbox::looked_at() const { return mobs.pick(eye(), aim(), 30.0f).c; }

bool Sandbox::_inside(glm::ivec3 cell) const {
  glm::vec3 p = game->player.position;
  return intersects(p - glm::vec3(R, 0, R), glm::vec3(R * 2, TALL, R * 2), glm::vec3(cell), glm::vec3(1));
}

// ---------- inventory and crafting ----------
// The slot rules are pack.cpp's bag_* (shared with every game type's pack).
int Sandbox::count(const std::string& it) const { return bag_count(inv, it); }

// Puts n of an item in the bag: onto stacks of it first, then empty slots (hotbar first). Returns what did not fit.
int Sandbox::add(const std::string& it, int n) {
  const Item* info = item(it);
  bench.seen.insert(it);
  n = bag_add(inv, it, n, info ? info->stack : 64, info ? info->uses : 0);
  _ui_dirty = true;
  return n;
}

// Puts a whole slot back in the bag as it was (a worn tool keeps its wear); false when there is no room.
bool Sandbox::put(Slot& s) {
  if (!s.wear) {
    s.n = add(s.item, s.n); // what did not fit stays in s
    return s.n == 0;
  }
  for (int i = 0; i < SLOTS; i++)
    if (inv[i].empty()) {
      inv[i] = s;
      bench.seen.insert(s.item);
      _ui_dirty = true;
      return true;
    }
  return false;
}

bool Sandbox::take(const std::string& it, int n) {
  if (!bag_take(inv, it, n)) return false;
  _ui_dirty = true;
  return true;
}

void Sandbox::select(int i) {
  sel = (int)posmod(i, 9);
  _name_t = 2;
  _ui_dirty = true;
  game->sfx("ui_move");
}

void Sandbox::swap(int a, int b) {
  std::swap(inv[a], inv[b]);
  _ui_dirty = true;
}

// A block of this kind within 4 m (a recipe's "at": the workbench, the furnace).
bool Sandbox::near(const std::string& block) const {
  auto k = vox.ids.find(block);
  int id = k == vox.ids.end() ? -1 : k->second;
  glm::vec3 f = glm::floor(eye());
  glm::ivec3 e(f);
  for (int dy = -3; dy <= 3; dy++)
    for (int dz = -4; dz <= 4; dz++)
      for (int dx = -4; dx <= 4; dx++)
        if (vox.get_block(e + glm::ivec3(dx, dy, dz)) == id) return true;
  return false;
}

// Why a recipe cannot be made now ("" = it can).
std::string Sandbox::lacks(const Json& r) const {
  for (auto& [k, n] : r["from"].items())
    if (count(k) < n.get<int>()) return "missing";
  std::string at = r.value("at", "");
  if (!at.empty() && !near(at)) return "needs " + at;
  return at == "furnace" && !bench.has_fuel() ? "needs fuel" : "";
}

// What you carry all the makings of (the auto-player's and the tests' view of the recipes); a villager's trades while trading.
Json Sandbox::listed() const {
  if (trading) return trades;
  Json out = Json::array();
  for (auto& r : recipes) {
    bool all = true;
    for (auto& [k, n] : r["from"].items()) all = all && count(k) >= n.get<int>();
    if (all) out.push_back(r);
  }
  return out;
}

// Makes a recipe (or a trade) straight from the bag, skipping the grid (the auto-player's way): the same ingredients
// the grid takes, and for a smelt one smelt's worth of fuel.
bool Sandbox::craft(const Json& r) {
  std::string make = r["make"], at = r.value("at", "");
  int n = r["n"].get<int>();
  if (!lacks(r).empty() || !_room(make, n)) {
    game->sfx("ui_denied");
    return false;
  }
  if (at == "furnace") bench.pay_fuel();
  for (auto& [k, c] : r["from"].items()) take(k, c.get<int>());
  add(make, n);
  bump(stats["crafted"], make, n);
  if (at == "furnace") life.add_xp(1); // smelting and cooking teach a little
  game->sfx(!items[make].tool.empty() ? "powerup" : "ui_select");
  game->happened("made", nice(make));
  return true;
}

bool Sandbox::_room(const std::string& it, int n) const { return bag_room(inv, it, n, items.at(it).stack); }

std::string Sandbox::nice(const std::string& it) {
  auto c = called.find(it);
  return c != called.end() ? c->second : replace_all(it, "_", " ");
}

// Opens or shuts the bag screen; station "bench" gives the 3 x 3 grid, "furnace" the furnace at `cell`. Shutting puts
// the grid and the cursor stack back in the bag.
void Sandbox::set_open(bool on, const std::string& station, glm::ivec3 cell) {
  if (on == open) return;
  open = on;
  chest_at = NOWHERE;
  trading = false;
  mining = false;
  _lmb = false;
  cursor = 0;
  if (on) {
    bench.size = station == "bench" ? 3 : 2;
    if (station == "furnace") bench.furnace_at = cell, bench.furnace(cell);
  } else {
    bench.close();
  }
  _ui_dirty = true;
  game->sfx(on ? "ui_select" : "ui_back");
}

// The human's keys and mouse (stream.gd passes them while the human plays; captured = mouse look is on). A click on a
// slot of an open screen is the screens' (Crafting::click and friends), not this.
void Sandbox::input(const In& event, bool captured) {
  Game& g = *game;
  if (g.ai || g.state != "play") return;
  if (g.pause_on) { // paused: only Escape (closes it); its buttons are clicked on the panel
    if (event.key == KEY_ESCAPE) g.set_pause(false);
    return;
  }
  if (int k = event.key) {
    if (k == KEY_ESCAPE && !open && !life.dead) g.set_pause(true);
    else if (k == KEY_E) set_open(!open);
    else if (open && k == KEY_ESCAPE) set_open(false);
    else if (open && trading && (k == KEY_UP || k == KEY_W || k == KEY_DOWN || k == KEY_S)) {
      cursor = (int)posmod(cursor + (k == KEY_DOWN || k == KEY_S ? 1 : -1), std::max<int64_t>(1, listed().size()));
      _ui_dirty = true;
    } else if (open && trading && (k == KEY_ENTER || k == KEY_KP_ENTER || k == KEY_SPACE || k == KEY_C) && cursor < (int)listed().size())
      craft(listed()[cursor]);
    else if (!open && k >= KEY_1 && k <= KEY_1 + 4) select(k - KEY_1); // 1-5 (the owner's keys); the wheel reaches the rest
  } else if (event.button) {
    int wheel = event.button == WHEEL_UP ? -1 : event.button == WHEEL_DOWN ? 1 : 0;
    if (open) {
      if (wheel != 0 && event.pressed && trading) {
        cursor = (int)posmod(cursor + wheel, std::max<int64_t>(1, listed().size()));
        _ui_dirty = true;
      }
      return;
    }
    if (!captured) return;
    if (event.button == MOUSE_LEFT) _lmb = event.pressed;
    else if (event.button == MOUSE_RIGHT) {
      _rmb = event.pressed; // held: eats the food in hand
      if (event.pressed) use_press();
    } else if (wheel != 0 && event.pressed) select(sel + wheel);
  }
}

// ---------- day, night and torches ----------
void Sandbox::_day(float delta) {
  const json& rec = game->rec;
  if (game->clk) Clock::step(*game, delta); // a record's "clock" (clock.h) moves `day`, its days, seasons and weather
  else day = (float)fmod(day + delta / num(rec["sandbox"], "day", 600), 1.0);
  if (realm.here != "") { // a realm's own sky and light, no sun
    const json& r = vox.realms[realm.here];
    sun_energy = (float)r.value("light", 0.0);
    sky = hex_colour(r["sky"]), ambient = hex_colour(r["ambient"]);
    fog = {r["fog"][0].get<float>(), r["fog"][1].get<float>()};
    return;
  }
  json fr = rec.value("fog_range", json{30, 58});
  fog = {fr[0].get<float>(), fr[1].get<float>()};
  float light = daylight();
  sun_energy = light;
  // the sun's rotation Vector3(-TAU * day, 30 degrees, 0) (Godot's YXZ); it shines down its -z
  glm::mat4 r = glm::rotate(glm::rotate(glm::mat4(1), glm::radians(30.0f), {0, 1, 0}), (float)(-TAU * day), {1, 0, 0});
  sun_dir = glm::vec3(r * glm::vec4(0, 0, 1, 0));
  sky = NIGHT_SKY + (_sky - NIGHT_SKY) * light;
  ambient = NIGHT_AMB + (_amb - NIGHT_AMB) * light;
  if (light < 0.35f && !_night) {
    _night = true;
    game->happened("night", "");
  } else if (light > 0.6f) {
    _night = false;
  }
}

// The sun's light now, 0 (night) to 1 (day); dusk and dawn are short.
float Sandbox::daylight() const {
  if (realm.here != "") return (float)vox.realms[realm.here].value("light", 0.0);
  return (float)std::clamp(sin(TAU * day) * 3.0 + 0.25, 0.0, 1.0);
}

// The nearest six torches and lamps get a real light (an OmniLight3D: range 8, energy 1.3; env hands them to ps1).
void Sandbox::_torchlight(float delta) {
  _light_t -= delta;
  if (_light_t > 0) return;
  _light_t = 0.4f;
  glm::ivec3 p(glm::floor(game->player.position));
  std::vector<glm::ivec3> near_ones;
  for (auto& [c, id] : vox.lights)
    if (glm::length(glm::vec3(c - p)) < 30.0f) near_ones.push_back(c);
  godot_sort(near_ones, [&](const glm::ivec3& a, const glm::ivec3& b) { glm::vec3 x(a - p), y(b - p); return glm::dot(x, x) < glm::dot(y, y); });
  lights.clear();
  for (size_t i = 0; i < 6 && i < near_ones.size(); i++) {
    const json& d = defs[vox.lights[near_ones[i]]];
    glm::vec3 c = hex_colour(d["c"].is_string() ? d["c"].get<std::string>() : d["c"]["top"].get<std::string>());
    lights.push_back({glm::vec3(near_ones[i]) + glm::vec3(0.5f, 0.7f, 0.5f), c + (glm::vec3(1) - c) * 0.55f}); // warm, but grey stone stays grey
  }
}

std::string Sandbox::name_line() const {
  if (_msg_t > 0 && life.eat_t <= 0) return _msg;
  if (life.eat_t > 0) return "EATING " + to_upper(nice(held())) + std::string((int)(life.eat_t * 4.0f) % 4, '.');
  return _name_t > 0 ? to_upper(nice(held())) : "";
}

// ---------- pictures ----------
static Icon icon_of(std::vector<uint8_t> rgba) {
  Icon ic;
  ic.rgba = std::move(rgba);
  ic.tex = texture_create(ic.rgba.data(), 16, 16);
  return ic;
}
static void put_px(std::vector<uint8_t>& img, int x, int y, GdColor c) { // Image::set_pixel: CLAMP(v * 255.0, 0, 255), truncated
  float v[4] = {c.r, c.g, c.b, c.a};
  for (int i = 0; i < 4; i++) img[(y * 16 + x) * 4 + i] = (uint8_t)std::clamp(v[i] * 255.0, 0.0, 255.0);
}

// A block's flat face, 16 x 16 (its texture nearest-shrunk and tinted): the dropped block's picture.
Icon Sandbox::_block_icon(int id) const {
  const json& d = defs[id];
  std::string name = d["name"];
  int face = d["tex"].is_object() && (name == "log" || name == "workbench" || name == "furnace") ? 0 : 2;
  const Voxel::Img& src = vox.images[vox._lay[id * 6 + face]];
  GdColor tint = srgb_to_linear(vox._tint[id * 6 + face]);
  bool small = str(d, "shape") == "small";
  std::vector<uint8_t> img(16 * 16 * 4, 0);
  for (int y = 0; y < 16; y++)
    for (int x = 0; x < 16; x++) {
      const uint8_t* q = &src.rgb[(((2 * y + 1) * src.h / 32) * src.w + (2 * x + 1) * src.w / 32) * 3]; // Image.resize nearest: each pixel's middle
      GdColor px{q[0] / 255.0f, q[1] / 255.0f, q[2] / 255.0f, 1};
      if (d.contains("box") && px.r < 0.15f) continue; // a cut-out's holes (ladder, crops) stay clear
      GdColor c = srgb_to_linear(px);
      c = {std::min(c.r * tint.r * 2, 1.0f), std::min(c.g * tint.g * 2, 1.0f), std::min(c.b * tint.b * 2, 1.0f), 1};
      put_px(img, x, y, linear_to_srgb(c));
      if (small && (x < 6 || x > 9 || y < 3)) put_px(img, x, y, {0, 0, 0, 0});
      else if (small && y < 7) put_px(img, x, y, color_html("ffd870"));
    }
  return icon_of(img);
}

// A block's slot icon: a small cube seen from above at an angle (top and two sides, each with its own texture and
// tint, shaded top 1, left 0.8, right 0.6), 16 x 16 with clear corners; a slab or a stair box by box, the far box first.
Icon Sandbox::_cube_icon(int id) const {
  std::vector<Aabb> boxes = vox._parts[id].empty() ? std::vector<Aabb>{{glm::vec3(0), glm::vec3(1)}} : vox._parts[id];
  glm::vec3 k(-1, 1, 1);
  godot_sort(boxes, [&](const Aabb& a, const Aabb& b) { return glm::dot(a.position + a.size * 0.5f, k) < glm::dot(b.position + b.size * 0.5f, k); });
  glm::vec2 A(7.5f, -4.0f), B(7.5f, 4.0f), D(0, 11.0f); // one cell along x, along z and down, on the icon
  auto at = [&](float x, float z, float h) { return glm::vec2(0.5f, 4.5f) + A * x + B * z + D * (1.0f - h); };
  struct Face { glm::vec2 o, e1, e2; int face; float shade; glm::vec2 to, tu, tv; };
  std::vector<Face> faces;
  for (auto& bx : boxes) {
    glm::vec3 o = bx.position, s = bx.size, end = o + s;
    faces.push_back({at(o.x, o.z, end.y), A * s.x, B * s.z, 2, 1.0f, {o.x, o.z}, {s.x, 0}, {0, s.z}});                 // top
    faces.push_back({at(o.x, o.z, end.y), B * s.z, D * s.y, 1, 0.8f, {o.z, 1.0f - end.y}, {s.z, 0}, {0, s.y}});        // left side
    faces.push_back({at(o.x, end.z, end.y), A * s.x, D * s.y, 4, 0.6f, {o.x, 1.0f - end.y}, {s.x, 0}, {0, s.y}});      // right side
  }
  std::vector<uint8_t> img(16 * 16 * 4, 0);
  for (int y = 0; y < 16; y++)
    for (int x = 0; x < 16; x++) {
      glm::vec2 q(x + 0.5f, y + 0.5f);
      for (int i = (int)faces.size() - 1; i >= 0; i--) { // the nearest box's faces first
        const Face& f = faces[i];
        float det = f.e1.x * f.e2.y - f.e1.y * f.e2.x;
        glm::vec2 r = q - f.o;
        float u = (r.x * f.e2.y - r.y * f.e2.x) / det, v = (f.e1.x * r.y - f.e1.y * r.x) / det;
        if (u < 0 || u > 1 || v < 0 || v > 1) continue;
        const Voxel::Img& pic = vox.images[vox._lay[id * 6 + f.face]];
        glm::vec2 t = f.to + f.tu * u + f.tv * v;
        const uint8_t* p = &pic.rgb[(std::min((int)(t.y * pic.h), pic.h - 1) * pic.w + std::min((int)(t.x * pic.w), pic.w - 1)) * 3];
        GdColor tint = vox._tint[id * 6 + f.face], a = srgb_to_linear(GdColor{p[0] / 255.0f, p[1] / 255.0f, p[2] / 255.0f, 1}),
                b = srgb_to_linear(GdColor{tint.r, tint.g, tint.b, 1});
        float m = 2.0f * f.shade;
        put_px(img, x, y, linear_to_srgb(GdColor{std::min(a.r * b.r * m, 1.0f), std::min(a.g * b.g * m, 1.0f), std::min(a.b * b.b * m, 1.0f), 1}));
        break;
      }
    }
  return icon_of(img);
}

// An item's icon from its 8 x 8 shape (items.json "shapes") and colours, each cell 2 x 2.
Icon Sandbox::_shape_icon(const Json& rows, const Json& colours) {
  std::vector<uint8_t> img(16 * 16 * 4, 0);
  for (int y = 0; y < 8 && y < (int)rows.size(); y++) {
    std::string row = rows[y];
    for (int x = 0; x < 8 && x < (int)row.size(); x++) {
      std::string ch(1, row[x]);
      if (!colours.contains(ch)) continue;
      GdColor c = color_html(colours[ch].get<std::string>());
      for (int k = 0; k < 4; k++) put_px(img, x * 2 + k % 2, y * 2 + k / 2, c);
    }
  }
  return icon_of(img);
}

void Sandbox::env(View& v) const {
  v.sky = sky;
  v.ambient = srgb_to_linear(ambient) * 0.7f; // as world_build lights a record (ambient energy 0.7)
  v.sun = sun_dir * sun_energy;               // the sun's energy is the length of its direction
  v.fog.x = fog.x, v.fog.y = fog.y;
  v.lights.clear(); // the torches' OmniLight3Ds (range 8, energy 1.3) and a burning creature's (2.5, 2)
  for (auto& l : lights) v.lights.push_back({l.at, srgb_to_linear(l.colour) * 1.3f, 8.0f});
  for (auto& c : mobs.live)
    if (c->glow_made && c->glow) {
      glm::vec3 at = c->at + glm::vec3(0, json_get(c->k(), "h", 1.0).get<float>() * 0.6f * c->scale.y, 0);
      v.lights.push_back({at, srgb_to_linear(hex_colour("#ff8a3a")) * 2.0f, 2.5f});
    }
}

void Sandbox::draw() const {
  vox.draw();
  mobs.render();
  bow.render();
  Material m;
  for (auto& d : _drops) {
    auto it = items.find(d.item);
    m.tex = d.xp > 0 ? _white : it != items.end() ? it->second.face.tex : _white;
    ps1_draw(d.xp > 0 ? _orb_mesh : _drop_mesh, m, glm::rotate(glm::translate(glm::mat4(1), d.at), d.yaw, {0, 1, 0}));
  }
  if (life.pile && !life.pile->slots.empty()) { // the bundle where you fell, its first thing's picture
    auto it = items.find(life.pile->slots[0].item);
    m.tex = it != items.end() ? it->second.icon().tex : _white;
    ps1_draw(_pile_mesh, m, glm::rotate(glm::translate(glm::mat4(1), life.pile->at + glm::vec3(0, 0.2f, 0)), life.pile->yaw, {0, 1, 0}));
  }
}

// ---------- game/hand.gd: the values it moves by ----------
void Hand::tick(Sandbox& box, float delta) {
  Game& g = *box.game;
  visible = g.state == "play" && !box.open && !g.pause_on && !box.life.dead && box.life.sleep_t <= 0;
  if (box.life.hp < _hp) kick = 1;
  _hp = box.life.hp;
  swing = std::max(0.0f, swing - delta / SWING);
  if (box.mining && swing <= 0) swing = 1; // a steady rhythm while the button is held
  push = std::max(0.0f, push - delta * 6);
  kick = std::max(0.0f, kick - delta * 4);
  float walk = glm::length(glm::vec2(box.vel.x, box.vel.z));
  if (walk > 0.5f && box.on_floor) _bob += delta * walk * 1.6f;
  _light_t -= delta;
  if (_light_t <= 0 && visible) { // the light where the player stands, a few times a second
    _light_t = 0.25f;
    int lv = box.mobs.light_level(glm::ivec3(glm::floor(box.eye())));
    // no sky or torch light = the world's light with no sun: the night ambient (0.22), or a realm's own ambient
    float dark = 0.22f;
    if (box.realm.here != "") {
      glm::vec3 a = hex_colour(box.vox.realms[box.realm.here].value("ambient", std::string("#383838")));
      dark = 0.2126f * a.r + 0.7152f * a.g + 0.0722f * a.b;
    }
    light = dark + (1.0f - dark) * lv / 15.0f;
  }
  // where the arm sits and the held model: hand_draw (game/hand.cpp)
}

// ---------- a live rebuild keeps the moment ----------
static Json v3j(glm::vec3 v) { return {v.x, v.y, v.z}; }
static Json c3j(glm::ivec3 c) { return {c.x, c.y, c.z}; }
static glm::vec3 jv3(const Json& j) { return {j[0].get<float>(), j[1].get<float>(), j[2].get<float>()}; }
static glm::ivec3 jc3(const Json& j) { return {j[0].get<int>(), j[1].get<int>(), j[2].get<int>()}; }
static Json slots_json(const std::vector<Slot>& v) { Json a = Json::array(); for (auto& s : v) a.push_back(slot_json(s)); return a; }
static Slot slot_of(const Json& j) {
  Slot s;
  if (!j.is_object() || !j.contains("item")) return s;
  s.item = j["item"], s.n = j["n"].get<int>();
  if (j.contains("wear")) s.wear = j["wear"].get<int>();
  return s;
}
static std::vector<Slot> slots_of(const Json& a) { std::vector<Slot> v; for (auto& j : a) v.push_back(slot_of(j)); return v; }
static Json cells_json(const std::vector<glm::ivec3>& v) { Json a = Json::array(); for (auto& c : v) a.push_back(c3j(c)); return a; }
static Json rng_json(const GodotRng& r) { return {std::to_string(r.state), std::to_string(r.inc)}; }
static void rng_of(GodotRng& r, const Json& j) { r.state = std::stoull(j[0].get<std::string>()), r.inc = std::stoull(j[1].get<std::string>()); }

Json Sandbox::save() const {
  Json d = world.state(false); // the save file's dictionary, every edit kept
  Json drops = Json::array();
  for (auto& x : _drops) drops.push_back({x.item, x.n, x.xp, x.t, v3j(x.from), v3j(x.at), x.yaw});
  Json said = Json::object();
  for (auto& [k, t] : _said) said[k] = t;
  Json chests = Json::object(); // the exact slots (the file's copy is checked against items on reading)
  for (auto& [c, s] : world.chests) chests[SandboxWorld::_key(c)] = slots_json(s);
  Json pile = life.pile ? Json{{"at", v3j(life.pile->at)}, {"slots", slots_json(life.pile->slots)}, {"yaw", life.pile->yaw}} : Json();
  d["live"] = {
      {"vel", v3j(vel)}, {"on_floor", on_floor}, {"sel", sel}, {"open", open}, {"cursor", cursor}, {"chest_at", c3j(chest_at)}, {"trading", trading},
      {"mining", mining}, {"using", using_}, {"clock", clock}, {"stats", stats}, {"rng", rng_json(rng)}, {"day", day}, {"last_pos", v3j(last_pos)},
      {"mine", {c3j(_mine_cell), _mine_t, _dig_sfx, _swing_t}}, {"was_ai", _was_ai}, {"lmb", _lmb}, {"rmb", _rmb}, {"step", _step}, {"fall", _fall},
      {"said", said}, {"name_t", _name_t}, {"msg", _msg}, {"msg_t", _msg_t}, {"open_was", _open_was}, {"light_t", _light_t}, {"night", _night},
      {"drops", drops}, {"inv", slots_json(inv)}, {"armour", slot_json(armour)}, {"chests", chests},
      {"bench", {{"grid", slots_json(bench.grid)}, {"size", bench.size}, {"furnace_at", c3j(bench.furnace_at)}, {"hand", slot_json(bench.hand)},
                 {"ghost", bench.ghost}, {"helper", bench.helper}, {"help_first", bench.help_first}, {"fuel_left", bench.fuel_left}}},
      {"life", {{"hp", life.hp}, {"hunger", life.hunger}, {"dead", life.dead}, {"deaths", life.deaths}, {"home", v3j(life.home)}, {"sleep_t", life.sleep_t},
                {"slept", life.slept}, {"pile", pile}, {"eat_t", life.eat_t}, {"xp", life.xp},
                {"t", {life._dead_t, life._heal_t, life._starve_t, life._chew, life.flash, life.dark}}}},
      {"world", {{"rng", rng_json(world.rng)}, {"falls", cells_json(world._falls)}, {"decay", cells_json(world._decay)}, {"flow", cells_json(world.flow.keys())},
                 {"grow", cells_json(world.growing.keys())}, {"t", {world._fall_t, world._decay_t, world._grow_t, world._save_t, world._flow_t}}}},
      {"hand", {hand.swing, hand.push, hand.kick, hand._bob, hand._hp}}};
  Json bells = Json::array(), fly = Json::array(), stuck = Json::array();
  for (auto& [c, t] : realm.bells) bells.push_back({c3j(c), t});
  auto m4 = [](const glm::mat4& m) { Json a = Json::array(); for (int i = 0; i < 16; i++) a.push_back(m[i / 4][i % 4]); return a; };
  for (auto& a : bow.flying) fly.push_back({v3j(a.p), v3j(a.v), a.dmg, a.burst, m4(a.at)});
  for (auto& a : bow.stuck) stuck.push_back({m4(a.at), a.t});
  d["live"]["mobs"] = mobs.save();
  d["live"]["realm"] = {{"here", realm.here}, {"bells", bells}, {"t", {realm._travel_t, realm._harm_t}}};
  d["live"]["bow"] = {{"draw", bow.draw}, {"flying", fly}, {"stuck", stuck}};
  d["live"]["bot"] = bot.save();
  return d;
}

void Sandbox::load(const Json& j) {
  if (!j.contains("live")) return;
  const Json& l = j["live"];
  vel = jv3(l["vel"]), on_floor = l["on_floor"], sel = l["sel"], open = l["open"], cursor = l["cursor"], chest_at = jc3(l["chest_at"]);
  trading = l["trading"], mining = l["mining"], using_ = l["using"], clock = l["clock"], stats = l["stats"], day = l["day"], last_pos = jv3(l["last_pos"]);
  rng_of(rng, l["rng"]);
  _mine_cell = jc3(l["mine"][0]), _mine_t = l["mine"][1], _dig_sfx = l["mine"][2], _swing_t = l["mine"][3];
  _was_ai = l["was_ai"], _lmb = l["lmb"], _rmb = l["rmb"], _step = l["step"], _fall = l["fall"];
  _said.clear();
  for (auto& [k, t] : l["said"].items()) _said[k] = t;
  _name_t = l["name_t"], _msg = l["msg"], _msg_t = l["msg_t"], _open_was = l["open_was"], _light_t = l["light_t"], _night = l["night"];
  _drops.clear();
  for (auto& x : l["drops"]) _drops.push_back({x[0].get<std::string>(), x[1].get<int>(), x[2].get<int>(), x[3].get<double>(), jv3(x[4]), jv3(x[5]), x[6].get<float>()});
  inv = slots_of(l["inv"]), armour = slot_of(l["armour"]);
  world.chests.clear();
  for (auto& [k, s] : l["chests"].items()) world.chests[SandboxWorld::_vi(k)] = slots_of(s);
  const Json& b = l["bench"];
  bench.grid = slots_of(b["grid"]), bench.size = b["size"], bench.furnace_at = jc3(b["furnace_at"]), bench.hand = slot_of(b["hand"]);
  bench.ghost = b["ghost"].get<std::vector<std::string>>(), bench.helper = b["helper"], bench.help_first = b["help_first"], bench.fuel_left = b["fuel_left"];
  const Json& f = l["life"];
  life.hp = f["hp"], life.hunger = f["hunger"], life.dead = f["dead"], life.deaths = f["deaths"], life.home = jv3(f["home"]), life.sleep_t = f["sleep_t"];
  life.slept = f["slept"], life.eat_t = f["eat_t"], life.xp = f["xp"];
  life.pile.reset();
  if (f["pile"].is_object()) life.pile = Survival::Pile{jv3(f["pile"]["at"]), slots_of(f["pile"]["slots"]), f["pile"]["yaw"].get<float>()};
  double* lt[] = {&life._dead_t, &life._heal_t, &life._starve_t, &life._chew};
  for (int i = 0; i < 4; i++) *lt[i] = f["t"][i];
  life.flash = f["t"][4], life.dark = f["t"][5];
  const Json& w = l["world"];
  rng_of(world.rng, w["rng"]);
  world._falls.clear(), world._decay.clear(), world.flow = {}, world.growing = {};
  for (auto& c : w["falls"]) world._falls.push_back(jc3(c));
  for (auto& c : w["decay"]) world._decay.push_back(jc3(c));
  for (auto& c : w["flow"]) world.flow.insert(jc3(c));
  for (auto& c : w["grow"]) world.growing.insert(jc3(c));
  double* wt[] = {&world._fall_t, &world._decay_t, &world._grow_t, &world._save_t, &world._flow_t};
  for (int i = 0; i < 5; i++) *wt[i] = w["t"][i];
  hand.swing = l["hand"][0], hand.push = l["hand"][1], hand.kick = l["hand"][2], hand._bob = l["hand"][3], hand._hp = l["hand"][4];
  auto m4 = [](const Json& a) { glm::mat4 m; for (int i = 0; i < 16; i++) m[i / 4][i % 4] = a[i]; return m; };
  if (l.contains("mobs")) mobs.load(l["mobs"]);
  if (l.contains("realm")) {
    realm.here = l["realm"]["here"], realm._travel_t = l["realm"]["t"][0], realm._harm_t = l["realm"]["t"][1];
    realm.bells.clear();
    for (auto& b : l["realm"]["bells"]) realm.bells[jc3(b[0])] = b[1];
  }
  if (l.contains("bow")) {
    bow.draw = l["bow"]["draw"], bow.flying.clear(), bow.stuck.clear();
    for (auto& a : l["bow"]["flying"]) bow.flying.push_back({jv3(a[0]), jv3(a[1]), a[2].get<double>(), a[3], m4(a[4])});
    for (auto& a : l["bow"]["stuck"]) bow.stuck.push_back({m4(a[0]), a[1].get<double>()});
  }
  if (l.contains("bot")) bot.load(l["bot"]);
  _ui_dirty = true;
}
