// --sim sandbox_checks (also the end of --sim checks): tests/sandbox_test.gd and tests/mouse_test.gd ported, each
// check under the Godot check's own words, on games of their own driven tick by tick (1/60 s a step) through the
// human's buttons (Sandbox::input) as the Godot tests drive box.input. Saving is off ("" SAVE_DIR) except in the
// checks that save, which write beside the scratch library and remove what they wrote. The creature, realm, bow and
// auto-player groups are at the end (stage 4b-2). Not here: the Godot-only run checks (engine/judging/port_status.md).
#include "achievements.h"
#include "game.h"
#include "hud.h"
#include "library.h"
#include "log.h"
#include "sandbox.h"
#include <SDL3/SDL_scancode.h>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <thread>
using nlohmann::json;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt = 1.0f / 60);
json record(const std::string& prompt);

constexpr float PI = 3.14159265358979f;
constexpr int KS = 1 << 22, KEY_ESCAPE = KS + 1, KEY_E = 69;
static const glm::ivec3 UP{0, 1, 0}, DOWN{0, -1, 0};
static uint8_t g_keys[512];
static bool g_captured; // stream.gd mouse_look as the sandbox hands it over (Game::mouse)

// ---------- helpers (sandbox_test.gd's) ----------
struct SandboxRun { GodotRng rng{3}; Game g; };
static std::unique_ptr<SandboxRun> game(const json& rec, bool human = true) {
  auto r = std::make_unique<SandboxRun>();
  Game& g = r->g;
  quiet(g, r->rng);
  g.mouse = [](bool on) { g_captured = on; };
  g.ready();
  g.keys = g_keys;
  g.load_record(Game::prepare(rec));
  g.box->vox.sync = true;
  if (human) g.set_ai(false), g.state = "play", g.load_visible = false, g_captured = true; // stream.gd captures at the start of play
  return r;
}
static void ticks(Game& g, float seconds) {
  for (int i = 0, n = (int)lroundf(seconds * 60); i < n; i++) step(g);
}
static void aim(Game& g, glm::vec3 at) {
  glm::vec3 d = at - g.box->eye();
  g.yaw = atan2f(-d.x, -d.z), g.pitch = atan2f(d.y, glm::length(glm::vec2(d.x, d.z)));
}
static void click(Game& g, int button, bool down) { g.box->input({0, button, down}, g_captured); }
static void key(Game& g, int code) { g.box->input({code}, g_captured); }
static void hold(Sandbox& b, const std::string& item) {
  b.add(item, 1);
  for (int i = 0; i < Sandbox::SLOTS; i++)
    if (b.inv[i].item == item) {
      if (i >= 9) b.swap(i, b.sel);
      else b.select(i);
      return;
    }
}
// Open ground round the player: air from y-0 up 12, a dirt floor, a strip 16 long to the east.
static glm::ivec3 clear(Game& g) {
  Sandbox& b = *g.box;
  for (auto& s : b.inv) s = {};
  glm::ivec3 f = b.feet();
  b.vox.sync = false;
  for (int dz = -4; dz < 3; dz++)
    for (int dx = -3; dx < 17; dx++) {
      for (int dy = 0; dy < 12; dy++) b.vox.set_block(f + glm::ivec3(dx, dy, dz), 0);
      b.vox.set_block(f + glm::ivec3(dx, -1, dz), b.vox.ids["dirt"]);
    }
  b.vox.sync = true;
  ticks(g, 0.5f);
  return f;
}
static void use_at(Game& g, glm::ivec3 cell, glm::vec3 face = {0.5f, 0.98f, 0.5f}) {
  aim(g, glm::vec3(cell) + face);
  ticks(g, 1.0f / 60);
  click(g, 2, true), click(g, 2, false);
}
static Json recipe(const Sandbox& b, const std::string& make) {
  for (auto& r : b.recipes)
    if (r["make"] == make) return r;
  return Json::object();
}
static void lay(Crafting& c, std::map<int, std::string> cells) {
  for (int i = 0; i < 9; i++) c.grid[i] = cells.count(i) ? Slot{cells[i], 1} : Slot{};
}
static int cells(const Voxel& v, glm::ivec3 a, glm::ivec3 b, std::function<bool(int)> keep) {
  int n = 0;
  for (int y = a.y; y <= b.y; y++)
    for (int z = a.z; z <= b.z; z++)
      for (int x = a.x; x <= b.x; x++) n += keep(v.get_block({x, y, z}));
  return n;
}
static int find(const Sandbox& b, const std::string& item) {
  for (int i = 0; i < Sandbox::SLOTS; i++)
    if (b.inv[i].item == item) return i;
  return -1;
}
static void remove_saves(const json& rec) { std::filesystem::remove(SandboxWorld::path_for(rec)); }
static const std::string SAVES = "user://sandbox_saves"; // beside the scratch library in --sim

// The television's HUD (276 x 191), read back: the marks and bars as survival.gd and sandbox.gd lay them (worked out
// in hud.cpp; the layout itself is checked against Godot's rects by engine/tools/stage4b1_screens.py).
struct Pic {
  std::vector<uint8_t> px = std::vector<uint8_t>(276 * 191 * 4, 0);
  explicit Pic(const Game& g) { hud_draw(g, px.data(), 276, 191); }
  glm::ivec3 at(int x, int y) const { const uint8_t* p = &px[((190 - y) * 276 + x) * 4]; return {p[0], p[1], p[2]}; }
  bool is(int x, int y, const char* hex) const { glm::ivec3 c = glm::ivec3(hex_colour(hex) * 255.0f), a = at(x, y); return glm::all(glm::lessThanEqual(glm::abs(a - c), glm::ivec3(2))); }
  // a mark's fill (8 full, 4 half, 0 empty): hearts and plates fill from the left, pips (mirrored) from the right
  int mark(int x, int y, const char* on, bool mirror) const { bool a = is(x + (mirror ? 4 : 1), y + 2, on), b = is(x + (mirror ? 1 : 5), y + 2, on); return a && b ? 8 : a ? 4 : 0; }
  int heart(int i) const { return mark(44 + i * 9, 142, "#e8403a", false); }
  int pip(int i) const { return mark(142 + (9 - i) * 9, 142, "#d89a40", true); }
  int plate(int i) const { return mark(44 + i * 9, 132, "#c8ccd8", false); }
};

// ---------- health, hunger, food, death, weapons, wear ----------
static void survival(const json& rec) {
  auto run = game(rec);
  Game& g = run->g;
  Sandbox& box = *g.box;
  Survival& life = box.life;
  Voxel& vox = box.vox;
  glm::ivec3 f = clear(g);
  {
    Pic p(g);
    bool shown = true;
    for (int i = 0; i < 10; i++) shown = shown && p.heart(i) == 8 && p.pip(i) == 8;
    check(life.hp == 20 && life.hunger > 19.9f && shown, "a new game starts with 20 health and 20 hunger, shown as 10 hearts and 10 pips on the TV");
  }
  box.armour = Slot{"iron_armour", 1, 240};
  ticks(g, 1.0f / 60);
  {
    Pic p(g); // the hotbar's first slot border at x 44, its last at 231; the hearts and pips on the row above, the plates over the hearts
    bool ok = p.is(44, 144, "#e8403a") && !p.is(43, 144, "#e8403a") && p.is(228, 144, "#d89a40") && p.plate(0) == 8 && p.at(44, 168) != glm::ivec3(0) &&
              p.heart(9) == 8 && p.pip(9) == 8 && p.at(232, 168) == glm::ivec3(0);
    check(ok, "the bars sit on the hotbar: health from its left edge, hunger to its right edge (filling from the right), a gap between, armour above health while worn");
  }
  box.armour = {};
  life.hurt(5);
  ticks(g, 1.0f / 60);
  {
    float flash = life.flash;
    life.flash = 0; // the hearts' own colours, not under the red flash
    Pic p(g);
    life.flash = flash;
    check(life.hp == 15 && p.heart(6) == 8 && p.heart(7) == 4 && p.heart(8) == 0 && life.flash > 0.2f, "a hit takes health: 15 shows as 7 and a half hearts, with a red flash");
  }
  box.vel = glm::vec3(0);
  life.hurt(2, g.player.position + glm::vec3(1, 0, 0));
  check(box.vel.x < -4 && box.vel.y > 3, fmt("a hit from the east knocks the player west and up ((%.1f, %.1f, %.1f))", box.vel.x, box.vel.y, box.vel.z));
  ticks(g, 1.5f);
  life.hp = 20; // falls (at full health, so nothing heals meanwhile)
  int before = life.hp;
  g.player.position = glm::vec3(f) + glm::vec3(0.5f, 2, 0.5f);
  ticks(g, 1.5f);
  int small_fall = before - life.hp;
  before = life.hp;
  g.player.position = glm::vec3(f) + glm::vec3(0.5f, 9, 0.5f);
  box.vel = glm::vec3(0);
  ticks(g, 2);
  check(small_fall == 0 && before - life.hp >= 5 && before - life.hp <= 7 && box.on_floor, fmt("a 2-block fall does nothing, a 9-block fall costs %d health", before - life.hp));
  life.hunger = 10; // eating
  hold(box, "cooked_meat");
  box.add("cooked_meat", 1);
  int placed_before = box.stats["placed"];
  click(g, 2, true);
  ticks(g, 0.6f);
  bool halfway = box.count("cooked_meat") == 2 && life.eat_t > 0.4f && box.name_line().rfind("EATING", 0) == 0;
  ticks(g, 0.8f);
  click(g, 2, false);
  check(halfway && box.count("cooked_meat") == 1 && life.hunger > 17.5f && life.hunger <= 18 && box.stats["placed"].get<int>() == placed_before,
        fmt("holding the use button with food in hand eats one after 1.2 s (not at once): hunger 10 -> %.1f; nothing is placed", life.hunger));
  life.hp = 20, life.hunger = 20; // hunger drain: idle vs walking east along the strip
  g.player.position = glm::vec3(f) + glm::vec3(0.5f, 0, 0.5f);
  ticks(g, 3);
  float idle = 20 - life.hunger;
  life.hunger = 20;
  g.yaw = -PI / 2, g.pitch = 0;
  g_keys[SDL_SCANCODE_W] = 1;
  ticks(g, 3);
  g_keys[SDL_SCANCODE_W] = 0;
  float walked = 20 - life.hunger;
  check(idle > 0.03f && idle < 0.07f && walked > idle * 3 && g.player.position.x > f.x + 8,
        fmt("hunger drains 1 a minute standing (%.3f in 3 s) and faster walking (%.3f over %.1f m)", idle, walked, g.player.position.x - f.x));
  ticks(g, 0.5f);
  life.hp = 10, life.hunger = 20, life._heal_t = 0; // regeneration and starving
  ticks(g, 9.6f);
  int healed = life.hp - 10;
  float cost = 20 - life.hunger;
  life.hp = 10, life.hunger = 12;
  ticks(g, 9.6f);
  check(healed == 3 && cost > 1.4f && life.hp == 10, fmt("a full stomach heals 1 health every 3 s (+%d in 9.6 s, %.1f hunger spent); at hunger 12 nothing heals", healed, cost));
  life.hp = 3, life.hunger = 0;
  ticks(g, 16);
  check(life.hp == 1 && !life.dead, fmt("starving costs 1 health every 5 s but never the last point (3 -> %d)", life.hp));
  life.hunger = 20;
  for (int i = 0; i < 40; i++) { // food from the world: fruit in leaves, meat cooked at a furnace
    glm::ivec3 leaf = f + glm::ivec3(4 + i % 8, 3 + i / 8, -3);
    vox.set_block(leaf, vox.ids["leaves"]);
    box._break(leaf, vox.ids["leaves"]);
  }
  ticks(g, 0.7f);
  int fruit_from = box.count("fruit");
  check(fruit_from >= 2 && fruit_from <= 14, fmt("broken leaves sometimes give fruit (%d from 40)", fruit_from));
  Json cook = recipe(box, "cooked_meat");
  box.add("raw_meat", 1), box.add("stick", 1);
  std::string no_fire = box.lacks(cook);
  vox.set_block(box.feet() + glm::ivec3(2, 0, 1), vox.ids["furnace"]);
  check(no_fire == "needs furnace" && box.craft(cook) && box.count("cooked_meat") == 2 && box.count("raw_meat") == 0, "raw meat and a stick make cooked meat, only at a furnace");
  vox.set_block(box.feet() + glm::ivec3(2, 0, 1), 0);
  for (auto& s : box.inv) s = {}; // wear
  box.select(0);
  hold(box, "wood_pick");
  int full = *box.inv[box.sel].wear;
  for (int i = 0; i < 3; i++) {
    glm::ivec3 cell = f + glm::ivec3(6 + i, 0, 1);
    vox.set_block(cell, vox.ids["dirt"]);
    box._break(cell, vox.ids["dirt"]);
  }
  ticks(g, 1.0f / 60);
  int worn = *box.inv[box.sel].wear;
  Pic p(g); // the hotbar's first slot (44, 168, 20 px): its wear bar 16 px from x 46 on row 183
  bool bar = p.at(46, 183) != glm::ivec3(0) && p.at(60, 183) != glm::ivec3(0) && p.at(61, 183) == glm::ivec3(0);
  box.inv[box.sel].wear = 1;
  vox.set_block(f + glm::ivec3(9, 0, 1), vox.ids["dirt"]);
  box._break(f + glm::ivec3(9, 0, 1), vox.ids["dirt"]);
  check(full == 60 && worn == 57 && bar && box.inv[box.sel].empty() && box.count("wood_pick") == 0,
        "a new wood pick has 60 uses; each block takes one and the slot shows a shorter wear bar; at 0 it breaks and is gone");
  ticks(g, 0.8f); // death and the bundle
  for (auto& s : box.inv) s = {};
  box.add("stone_pick", 1);
  box.inv[0].wear = 77;
  box.add("dirt", 5);
  g.player.position = glm::vec3(f) + glm::vec3(12.5f, 0, 0.5f);
  ticks(g, 0.2f);
  glm::vec3 fell_at = g.player.position;
  life.hurt(40);
  bool down = life.dead && box.count("dirt") == 0 && box.count("stone_pick") == 0 && life.pile && life.pile->slots.size() == 2; // the death screen shows while dead
  ticks(g, 2);
  bool still_down = life.dead;
  ticks(g, 1.2f);
  glm::vec3 home = v3(rec.value("start", json{0, 0, 0}));
  check(down && still_down && !life.dead && life.hp == 20 && life.hunger > 19.9f && life.deaths == 1 &&
            glm::length(glm::vec2(g.player.position.x - floorf(home.x) - 0.5f, g.player.position.z - floorf(home.z) - 0.5f)) < 0.1f && box.count("dirt") == 0,
        "at 0 health: a death screen for 3 s, everything left where it fell, then awake at home with full health and hunger");
  g.player.position = fell_at;
  ticks(g, 0.1f);
  bool kept = std::any_of(box.inv.begin(), box.inv.end(), [](const Slot& s) { return s.wear == 77; });
  check(box.count("dirt") == 5 && box.count("stone_pick") == 1 && kept && !life.pile, "walking back to the spot takes everything back (the worn pick keeps its wear)");
  g.free_all();
}

// ---------- the first-person hand (game/hand.gd): its values; the arm's place comes from them in hand_draw ----------
static Json shape_of(const Sandbox& b, const std::string& it) { // hand.gd shape_of (hand_draw's): by name first, else by icon shape
  static const Json held = json_get(Lib::read("res://game/sandbox/items.json", Json::object()), "held", Json::object());
  const Item* info = b.item(it);
  return !info ? Json::object() : held.contains(it) ? held[it] : held.contains(info->shape) ? held[info->shape] : Json::object();
}
static std::string held_kind(const Sandbox& b) { // what hand_draw puts in the fist
  const Item* info = b.item(b.held());
  if (!info) return "fist";
  if (!shape_of(b, b.held()).empty()) return "tool";
  return info->block > 0 && b.vox._small[info->block] == 0 ? "cube" : "flat";
}
static void hand(const json& rec) {
  auto run = game(rec);
  Game& g = run->g;
  Sandbox& box = *g.box;
  Hand& hand = box.hand;
  clear(g);
  box.day = 0.25f;
  for (auto& s : box.inv) s = {};
  box.select(0);
  ticks(g, 0.5f);
  bool there = hand.visible && held_kind(box) == "fist" && hand.light > 0.9f;
  box._lmb = true;
  ticks(g, 0.1f);
  float mid = -0.18f * sinf(hand.swing * PI); // hand_draw: the jab's forward part (rest: 0)
  bool swinging = hand.swing > 0;
  ticks(g, 0.5f);
  bool again = hand.swing > 0;
  box._lmb = false;
  ticks(g, 0.5f);
  check(there && swinging && again && mid < -0.05f && hand.swing == 0,
        fmt("the hand: a fist on the camera, lit by day (%.2f); held, the mine button jabs it forward (%.2f -> %.2f) again and again", hand.light, -0.56f, -0.56f + mid));
  box.add("dirt", 4), box.add("stick", 2);
  box.select(0);
  ticks(g, 1.0f / 60);
  bool block = box.held() == "dirt" && held_kind(box) == "cube";
  box.select(1);
  ticks(g, 1.0f / 60);
  bool flat = box.held() == "stick" && held_kind(box) == "flat";
  box.select(2);
  ticks(g, 1.0f / 60);
  bool fist = box.held() == "" && held_kind(box) == "fist";
  box.set_open(true);
  ticks(g, 1.0f / 60);
  bool hidden = !hand.visible;
  box.set_open(false);
  box.day = 0.75f;
  ticks(g, 0.5f);
  check(block && flat && fist && hidden && hand.light < 0.3f,
        fmt("the hotbar switches what the hand holds (a dirt cube, a flat stick, the fist); hidden while the bag is open; dark at night (%.2f)", hand.light));
  std::vector<std::string> tools, no_model;
  for (auto& [n, it] : box.items)
    if ((!it.tool.empty() && it.tool != "none") || n == "torch") {
      tools.push_back(n);
      Json s = shape_of(box, n);
      if (json_get(s, "grip", Json::array()).size() != 3 || json_get(s, "boxes", Json::array()).empty()) no_model.push_back(n);
    }
  for (auto& s : box.inv) s = {};
  box.add("stone_pick", 1), box.add("iron_sword", 1), box.add("torch", 1);
  box.select(0);
  ticks(g, 1.0f / 60);
  size_t pick_parts = shape_of(box, box.held())["boxes"].size();
  bool gripped = held_kind(box) == "tool"; // hand_draw: the fist drawn and the tool at the wrist
  float rest_x = -0.55f - 1.1f * sinf(hand.swing * PI);
  box._lmb = true;
  ticks(g, 0.12f);
  float arc = -0.55f - 1.1f * sinf(hand.swing * PI);
  box._lmb = false;
  box.select(1);
  ticks(g, 1.0f / 60);
  size_t sword_parts = shape_of(box, box.held())["boxes"].size();
  box.select(2);
  ticks(g, 1.0f / 60);
  bool torch_ok = box.held() == "torch" && held_kind(box) == "tool";
  check(no_model.empty() && tools.size() >= 15 && pick_parts == 4 && sword_parts == 3 && gripped && arc < rest_x - 0.3f && torch_ok,
        fmt("every one of the %zu tools and the torch has a held model with a grip (none without: %zu); the fist grips it at the wrist, a swing arcs the head (%.2f -> %.2f rad); the model follows the hotbar (pick %zu boxes, sword %zu, torch)",
            tools.size(), no_model.size(), rest_x, arc, pick_parts, sword_parts));
  g.free_all();
}

// ---------- a placed bed's model and turn (the fleeceback's spawn and drops: woolly, below) ----------
static const Placed* model_at(const Voxel& v, glm::ivec3 c) {
  auto m = v.model_nodes.find({c.x >> 4, c.z >> 4});
  if (m == v.model_nodes.end()) return nullptr;
  for (auto& p : m->second)
    if (glm::distance(glm::vec3(p.at[3]), glm::vec3(c) + glm::vec3(0.5f, 0, 0.5f)) < 0.001f) return &p;
  return nullptr;
}
static float turn_of(const Placed* p) { return atan2f(p->at[2][0], p->at[0][0]); }
static float angle_difference(float a, float b) { float d = fmodf(b - a, 2 * PI); return fmodf(2 * d, 2 * PI) - d; }
static void bed(const json& rec) {
  auto run = game(rec);
  Game& g = run->g;
  Sandbox& box = *g.box;
  Voxel& vox = box.vox;
  glm::ivec3 f = clear(g);
  box.day = 0.25f, box.life.hp = 9999;
  box.add("planks", 3);
  Json wool_bed;
  for (auto& r : box.recipes)
    if (r["make"] == "bed" && r["from"].contains("wool")) wool_bed = r;
  vox.set_block(f + glm::ivec3(-2, 0, 1), vox.ids["workbench"]);
  box.mobs._spawn_t = 1e9, box.mobs.live.clear();
  MobP w = box.mobs.spawn("woolly", glm::vec3(f) + glm::vec3(0.5f, 0, -1.5f)); // the fleeceback's wool
  box.mobs.hurt(w, 999, g.player.position);
  ticks(g, 1.5f);
  box.add("wool", std::max(0, 3 - box.count("wool")));
  bool crafted = box.craft(wool_bed);
  std::vector<std::pair<glm::ivec3, int>> beds{{f + glm::ivec3(0, 0, -2), 0}, {f + glm::ivec3(2, 0, 0), 3}};
  bool placed = true;
  for (auto& [at, q] : beds) {
    hold(box, "bed");
    aim(g, glm::vec3(at) + glm::vec3(0.5f, 0.02f, 0.5f));
    ticks(g, 1.0f / 60);
    click(g, 2, true), click(g, 2, false);
    const Placed* m = model_at(vox, at);
    placed = placed && vox.get_block(at) == vox.ids["bed"] && vox.solid(at) && vox.facing.count(at) && vox.facing[at] == q && m && fabsf(angle_difference(turn_of(m), q * PI / 2)) < 0.01f;
  }
  check(crafted && placed && vox._opaque[vox.ids["bed"]] == 0,
        "3 wool + 3 planks make a bed; a placed bed is drawn by its model on the cell floor, its head end away from you (quarter turns [0, 3]), still solid");
  SandboxWorld::SAVE_DIR = SAVES;
  box.world.save();
  g.free_all();
  auto run2 = game(rec);
  Voxel& v2 = run2->g.box->vox;
  glm::ivec3 east = f + glm::ivec3(2, 0, 0);
  const Placed* m2 = model_at(v2, east);
  check(v2.get_block(east) == v2.ids["bed"] && v2.facing.count(east) && v2.facing[east] == 3 && m2 && fabsf(angle_difference(turn_of(m2), 3 * PI / 2)) < 0.01f,
        "a saved bed comes back turned the way it was placed");
  run2->g.free_all();
  remove_saves(rec);
  SandboxWorld::SAVE_DIR = "";
}

// ---------- slabs and stairs, flowing water and the pail, swimming; saved and loaded (the bow's half is 4b-2) ----------
static void water_shapes(const json& rec) {
  SandboxWorld::SAVE_DIR = SAVES;
  remove_saves(rec);
  auto run = game(rec);
  Game& g = run->g;
  Sandbox& box = *g.box;
  Voxel& vox = box.vox;
  glm::ivec3 f = clear(g);
  box.day = 0.25f;
  for (auto& s : box.inv) s = {};
  hold(box, "cobble_slab");
  box.add("cobble_slab", 2);
  g.player.position = glm::vec3(f) + glm::vec3(0.5f, 0, 1.5f);
  glm::ivec3 s1 = f + glm::ivec3(2, 0, 1);
  use_at(g, s1 + DOWN);
  g.player.position = glm::vec3(s1) + glm::vec3(0.5f, 1.2f, 0.5f);
  ticks(g, 1);
  float on_slab = g.player.position.y - s1.y;
  glm::ivec3 s2 = f + glm::ivec3(2, 0, -2);
  g.player.position = glm::vec3(f) + glm::vec3(0.5f, 0, -1.5f);
  use_at(g, s2 + DOWN);
  bool half = vox.get_block(s2) == vox.ids["cobble_slab"];
  use_at(g, s2);
  check(vox.get_block(s1) == vox.ids["cobble_slab"] && fabsf(on_slab - 0.5f) < 0.01f && box.on_floor && half && vox.get_block(s2) == vox.ids["cobble"] && box.count("cobble_slab") == 0,
        fmt("a slab sits in the lower half of its cell: you stand on it 0.5 m up (%.3f); a slab placed on a slab of its kind makes the whole block", on_slab));
  glm::ivec3 st = f + glm::ivec3(5, 0, 1);
  g.player.position = glm::vec3(f) + glm::vec3(3.5f, 0, 1.5f);
  hold(box, "planks_stair");
  use_at(g, st + DOWN);
  vox.set_block(st + glm::ivec3(1, 0, 0), vox.ids["cobble"]); // a block beyond the stair's top
  float low = box.land_y(glm::vec3(st) + glm::vec3(0.25f, 0.4f, 0.5f), 0.1f) - st.y, high = box.land_y(glm::vec3(st) + glm::vec3(0.75f, 0.9f, 0.5f), 0.1f) - st.y;
  g.player.position = glm::vec3(f) + glm::vec3(3.5f, 0, 1.5f);
  box.vel = glm::vec3(0);
  ticks(g, 0.2f);
  g.want = {1, 0, 0}; // walking east, never a jump
  for (int i = 0; i < 50; i++) box._move(1.0f / 60);
  g.want = glm::vec3(0);
  for (int i = 0; i < 10; i++) box._move(1.0f / 60);
  glm::vec3 top = g.player.position;
  check(vox.get_block(st) == vox.ids["planks_stair_e"] && fabsf(low - 0.5f) < 0.01f && fabsf(high - 1) < 0.01f && top.x > st.x + 1.1f && fabsf(top.y - (st.y + 1)) < 0.02f,
        fmt("a stair placed looking east rises to the east (low step %.2f m, high %.2f m); walking east with no jump climbs it onto the block beyond (x +%.1f, y +%.2f)", low, high, top.x - st.x, top.y - st.y));
  glm::ivec3 st2 = f + glm::ivec3(0, 0, -2);
  g.player.position = glm::vec3(f) + glm::vec3(0.5f, 0, 0.5f);
  hold(box, "planks_stair");
  int had = box.count("planks_stair");
  use_at(g, st2 + DOWN);
  bool north = vox.get_block(st2) == vox.ids["planks_stair"];
  box._break(st2, vox.get_block(st2));
  ticks(g, 0.7f);
  auto alpha = [&](const char* n, int x, int y) { return box.items[n].icon().rgba[(y * 16 + x) * 4 + 3] / 255.0f; };
  check(north && box.count("planks_stair") == had && alpha("cobble", 8, 1) > 0.5f && alpha("cobble_slab", 8, 1) < 0.5f && alpha("cobble_slab", 8, 13) > 0.5f && alpha("planks_stair", 8, 1) > 0.5f,
        "looking north it rises north; mined, a stair drops itself; slot icons are drawn in 3D as a half cube and a step");
  for (auto& s : box.inv) s = {}; // flowing water: a pail poured on the ground feeds 3 steps out, falls into a pit, stops
  glm::ivec3 w = f + glm::ivec3(12, 0, -1);
  vox.set_block(w + glm::ivec3(2, -1, 0), 0);
  vox.set_block(w + glm::ivec3(2, -2, 0), vox.ids["dirt"]);
  g.player.position = glm::vec3(w) + glm::vec3(-2.5f, 0, 0.5f);
  hold(box, "pail_water");
  use_at(g, w + DOWN);
  bool poured = vox.get_block(w) == vox.ids["spring"] && box.held() == "pail";
  ticks(g, 8);
  auto lv = [&](Voxel& v, glm::ivec3 o) { return (int)v._level[std::max(0, v.get_block(w + o))]; };
  std::vector<int> spread{lv(vox, {1, 0, 0}), lv(vox, {-2, 0, 0}), lv(vox, {-3, 0, 0}), lv(vox, {-4, 0, 0}), lv(vox, {0, 0, 2}), lv(vox, {1, 0, 1}), lv(vox, {2, -1, 0}), lv(vox, {3, 0, 0})};
  std::string sp;
  for (int x : spread) sp += (sp.empty() ? "" : ", ") + std::to_string(x);
  check(poured && spread == std::vector<int>{3, 2, 1, 0, 2, 2, 2, 0} && box.world.flow.empty(),
        "a pail of water poured makes a spring; its rills run 3 out (3, 2, 1, then dry: [" + sp + "]), fall into a pit beside it keeping their strength, a falling one does not spread, and it settles");
  bool saved = box.world.save();
  g.free_all();
  auto run2 = game(rec);
  Game& g2 = run2->g;
  Sandbox& b2 = *g2.box;
  Voxel& v2 = b2.vox;
  ticks(g2, 2);
  check(saved && v2.get_block(w) == v2.ids["spring"] && lv(v2, {1, 0, 0}) == 3 && lv(v2, {-3, 0, 0}) == 1 && lv(v2, {2, -1, 0}) == 2 && v2.get_block(s1) == v2.ids["cobble_slab"] &&
            v2.get_block(st) == v2.ids["planks_stair_e"] && fabsf(b2.land_y(glm::vec3(s1) + glm::vec3(0.5f, 0.3f, 0.5f), 0.3f) - s1.y - 0.5f) < 0.01f,
        "saved and loaded: the spring and its rills, the slab (still half high) and the east-facing stair");
  for (auto& s : b2.inv) s = {};
  int had2 = b2.count("planks_stair");
  b2._break(st, v2.get_block(st));
  hold(b2, "pail");
  g2.player.position = glm::vec3(w) + glm::vec3(0.5f, 0, 0.5f);
  use_at(g2, w, {0.5f, 0.5f, 0.5f});
  bool scooped = b2.held() == "pail_water" && v2.get_block(w) == 0;
  ticks(g2, 10);
  int left = cells(v2, w + glm::ivec3(-4, -1, -4), w + glm::ivec3(4, 0, 3), [&](int id) { return id > 0 && v2._level[id] > 0; });
  check(scooped && left == 0 && b2.count("planks_stair") == had2 + 1 && b2.world.flow.empty(),
        fmt("the pail scoops the spring back up and every rill it fed dries away (%d left); the east stair mined drops a plain stair", left));
  for (int y = -4; y < 0; y++) // swimming: a pool three deep breaks a fall, slows you, and the jump swims up
    for (int z = -2; z < 3; z++)
      for (int x = -2; x < 3; x++) v2.set_block(w + glm::ivec3(x, y, z), abs(x) <= 1 && abs(z) <= 1 && y >= -3 ? v2.ids["spring"] : v2.ids["dirt"]);
  b2.life.hp = 20;
  g2.player.position = glm::vec3(w) + glm::vec3(0.5f, 9, 0.5f);
  b2.vel = glm::vec3(0);
  ticks(g2, 4);
  float landed = g2.player.position.y - w.y, from_y = g2.player.position.y;
  g2.want = {0, 1, 0};
  for (int i = 0; i < 30; i++) b2._move(1.0f / 60);
  float rose = g2.player.position.y - from_y;
  g2.want = glm::vec3(0);
  for (int i = 0; i < 120; i++) b2._move(1.0f / 60);
  g2.player.position = glm::vec3(w) + glm::vec3(-0.7f, -3, 0.5f);
  b2.vel = glm::vec3(0);
  g2.want = {1, 0, 0};
  for (int i = 0; i < 20; i++) b2._move(1.0f / 60);
  float swim = glm::length(glm::vec2(b2.vel.x, b2.vel.z)), speed = g2.rec["mover"].value("speed", 4.3f);
  g2.want = glm::vec3(0);
  check(b2.life.hp == 20 && landed < -2.5f && rose > 0.5f && swim < speed * 0.6f,
        fmt("a 12 m fall into deep water costs nothing (health %d, sank to %.1f); the jump swims up %.2f m in half a second; swimming is slow (%.1f of %.1f m/s)", b2.life.hp, landed, rose, swim, speed));
  g2.free_all();
  remove_saves(rec);
  SandboxWorld::SAVE_DIR = "";
}

// ---------- the crafting grid, the furnace and the recipe helper (game/crafting.gd) ----------
static void grid(const json& rec) {
  auto run = game(rec);
  Game& g = run->g;
  Sandbox& box = *g.box;
  Voxel& vox = box.vox;
  Crafting& bench = box.bench;
  glm::ivec3 f = clear(g);
  box.set_open(true, "bench");
  lay(bench, {{5, "planks"}, {8, "planks"}});
  Json offset = bench.result();
  lay(bench, {{1, "planks"}, {2, "planks"}, {4, "stick"}, {5, "planks"}, {7, "stick"}}); // the axe, mirrored, one cell right
  Json mirror = bench.result();
  lay(bench, {{0, "planks"}, {1, "planks"}, {3, "planks"}, {4, "stick"}, {7, "stick"}});
  Json plain = bench.result();
  lay(bench, {{6, "log"}});
  Json loose = bench.result();
  lay(bench, {{0, "planks"}, {1, "planks"}, {4, "stick"}, {5, "planks"}, {7, "stick"}});
  Json wrong = bench.result();
  auto makes = [](const Json& r) { return r.value("make", std::string()); };
  check(makes(offset) == "stick" && offset["n"] == 4 && makes(mirror) == "wood_axe" && makes(plain) == "wood_axe" && makes(loose) == "planks" && loose["n"] == 4 && wrong.empty(),
        "shaped recipes match anywhere in the grid (2 planks in the lower right: 4 sticks) and mirrored (the axe both ways); shapeless in any cell (a log: 4 planks); a broken pattern makes nothing");
  box.set_open(false);
  box.set_open(true);
  lay(bench, {{0, "cobble"}, {1, "cobble"}, {3, "cobble"}, {4, "cobble"}});
  bool small_bricks = makes(bench.result()) == "stone_bricks";
  Json pick = recipe(box, "wood_pick");
  bool no_ghost = !bench.show_ghost(pick);
  bench.size = 3;
  lay(bench, {{0, "planks"}, {1, "planks"}, {2, "planks"}, {4, "stick"}, {7, "stick"}});
  bool big = makes(bench.result()) == "wood_pick";
  bench.size = 2;
  bool hidden = makes(bench.result()) != "wood_pick";
  check(bench.size == 2 && small_bricks && no_ghost && big && hidden && pick["at"] == "workbench",
        "the bag's grid is 2 x 2 (4 cobble: stone bricks); a pick needs 3 x 3: only at a workbench, and the helper says so");
  lay(bench, {});
  box.set_open(false);
  for (auto& s : box.inv) s = {}; // the result: one onto the cursor, shift for all it can; the bag and the hotbar; the cursor stack
  box.add("log", 3);
  box.set_open(true);
  bench.click("bag", box.inv, 0, 1, false);
  bench.click("grid", bench.grid, 3, 1, false);
  bool one = bench.take() && bench.hand.n == 4 && bench.grid[3].n == 2;
  bench.click("bag", box.inv, 5, 1, false);
  bool all = bench.take(true) && box.count("planks") == 12 && bench.grid[3].empty() && bench.result().empty();
  check(one && all, "the result: a click takes one making onto the cursor (4 planks); shift+click makes all the grid allows into the bag (12 planks from 3 logs)");
  box.inv[20] = {"cobble", 10};
  hud_click(g, {97, 105}, 276, 191, nullptr, 2); // a right press on bag slot 20 (the bag screen's slot under the pointer, as gui_input gets it)
  bool halved = bench.hand.n == 5 && box.inv[20].n == 5;
  bench.click("grid", bench.grid, 1, 2, false);
  bool put_one = bench.grid[1].n == 1 && bench.hand.n == 4;
  bench.click("bag", box.inv, 20, 1, false);
  bench.click("bag", box.inv, 20, 1, true);
  bool moved = box.inv[20].empty() && std::any_of(box.inv.begin(), box.inv.begin() + 9, [](const Slot& c) { return c.item == "cobble" && c.n == 9; });
  check(halved && put_one && moved, "right click picks up half (10 -> 5) and puts down one; shift+click moves a stack from the bag to the hotbar");
  bench.grid[2] = {"dirt", 3}; // closing gives the grid back; a full bag drops it
  bench.hand = {"sand", 2};
  box.set_open(false);
  bool back = box.count("dirt") == 3 && box.count("sand") == 2 && box.count("cobble") == 10 && std::all_of(bench.grid.begin(), bench.grid.end(), [](const Slot& c) { return c.empty(); }) && bench.hand.empty();
  for (auto& s : box.inv) s = {"stone", 64};
  box.set_open(true);
  bench.grid[0] = {"log", 2};
  size_t before = box._drops.size();
  box.set_open(false);
  check(back && box._drops.size() > before, "closing the screen puts the grid and the cursor stack back in the bag; with the bag full they drop at the feet");
  for (auto& s : box.inv) s = {}; // the furnace
  box.add("copper_ore", 2), box.add("cobble", 1), box.add("stick", 1);
  glm::ivec3 oven = f + glm::ivec3(2, 0, -2);
  vox.set_block(oven, vox.ids["furnace"]);
  aim(g, glm::vec3(oven) + glm::vec3(0.5f));
  ticks(g, 1.0f / 60);
  box.use_press();
  std::vector<Slot>& slots = bench.furnace(oven);
  bool opened = box.open && bench.furnace_at == oven && slots.size() == 3;
  bench.click("bag", box.inv, find(box, "copper_ore"), 1, true);
  int cob = find(box, "cobble");
  bench.click("bag", box.inv, cob, 1, false);
  bench.click("furnace", slots, 1, 1, false);
  bool no_fuel = slots[1].empty() && bench.hand.item == "cobble";
  bench.click("bag", box.inv, cob, 1, false);
  bench.click("bag", box.inv, find(box, "stick"), 1, true);
  int xp0 = box.life.xp;
  ticks(g, 3.3f);
  bool first = slots[2].item == "copper_ingot" && slots[2].n == 1 && slots[0].n == 1 && slots[1].empty() && box.life.xp == xp0 + 1;
  ticks(g, 3.3f);
  bool stalled = slots[2].n == 1 && slots[0].n == 1;
  box.set_open(false);
  ticks(g, 0.2f);
  box.add("log", 1);
  box.set_open(true, "furnace", oven);
  bench.click("bag", box.inv, find(box, "log"), 1, true);
  ticks(g, 3.3f);
  bench.click("furnace", slots, 2, 1, true);
  check(opened && no_fuel && first && stalled && box.count("copper_ingot") == 2 && slots[0].empty() && bench.burn[oven].left == 3.0f,
        "the use button on a furnace opens it: ore in, cobble refused as fuel, a stick burns for one smelt (3 s, +1 experience), then it waits; a log burns for 4 (3 left after one); shift+click takes the ingots");
  box.set_open(false);
  bench.seen.clear(); // the recipe helper: what the items you have seen make
  for (auto& s : box.inv) s = {};
  box.add("log", 1);
  std::vector<std::string> known;
  for (auto& r : bench.known()) known.push_back(r["make"]);
  box.set_open(true);
  bench.helper = true;
  box._ui_dirty = true;
  ticks(g, 1.0f / 60);
  bool listed = bench.helper && bench.known().size() >= 1 && to_upper(Sandbox::nice(bench.known()[0]["make"])).rfind("PLANKS", 0) == 0; // hud.cpp's first helper row
  bool ghosted = bench.show_ghost(bench.known()[0]) && bench.ghost[0] == "log";
  box.set_open(false);
  check(known == std::vector<std::string>{"planks"} && listed && ghosted,
        fmt("the helper lists only what seen items make (a log: [%s]) and a click shows its pattern faintly in the grid", known.empty() ? "" : ("\"" + known[0] + "\"").c_str()));
  std::vector<std::string> bad; // every recipe still makes its item from its own pattern (and every smelt in the furnace)
  box.set_open(true, "bench");
  for (auto& r : box.recipes) {
    if (r["at"] == "furnace") {
      if (bench.smelt_of(r["in"]) != r) bad.push_back(r["make"]);
      continue;
    }
    bench.show_ghost(r);
    for (int i = 0; i < 9; i++) bench.grid[i] = bench.ghost[i].empty() ? Slot{} : Slot{bench.ghost[i], 1};
    if (makes(bench.result()) != r["make"].get<std::string>()) bad.push_back(r["make"]);
  }
  lay(bench, {});
  box.set_open(false);
  std::set<std::string> made;
  for (auto& r : box.recipes) made.insert(r["make"]);
  bool old = true;
  for (const char* m : {"planks", "stick", "workbench", "torch", "wood_pick", "wood_axe", "wood_shovel", "stone_pick", "stone_axe", "stone_shovel", "furnace", "stone_bricks",
                        "copper_ingot", "iron_ingot", "copper_pick", "iron_pick", "iron_axe", "iron_shovel", "crystal_lamp", "wood_sword", "stone_sword", "copper_sword", "iron_sword",
                        "cooked_meat", "cloth", "bed", "hide_armour", "copper_armour", "iron_armour", "door", "ladder", "chest", "glass", "wood_hoe", "stone_hoe", "bread",
                        "copper_block", "kiln_lamp", "ember_block", "steppe_sigil", "scale_armour"})
    old = old && made.count(m);
  check(bad.empty() && old, fmt("every item is still made: each of the %zu recipes from its own pattern, each smelt in the furnace (wrong: %zu)", box.recipes.size(), bad.size()));
  g.free_all();
}

// ---------- light (creature_ai.gd light_level) and where night creatures may appear ----------
static void darkness(const json& rec) {
  auto run = game(rec);
  Game& g = run->g;
  Sandbox& box = *g.box;
  Voxel& vox = box.vox;
  Mobs& mobs = box.mobs;
  glm::ivec3 f = clear(g);
  mobs._spawn_t = 1e9, mobs.live.clear();
  box.day = 0.25f;
  vox.sync = false;
  for (int dx = 4; dx < 7; dx++)
    for (int dz = -1; dz < 2; dz++) vox.set_block(f + glm::ivec3(dx, 2, dz), vox.ids["stone"]); // a stone roof two up
  for (int dx = 1; dx < 4; dx++)
    for (int dz = 0; dz < 3; dz++) vox.set_block(f + glm::ivec3(dx, 3, dz), vox.ids["leaves"]); // a canopy of leaves
  for (int dx = 10; dx < 15; dx++) // a shut stone room, 3 x 3 x 3 inside
    for (int dz = -3; dz < 2; dz++)
      for (int dy = -1; dy < 4; dy++) {
        bool inside = dx > 10 && dx < 14 && dz > -3 && dz < 1 && dy >= 0 && dy < 3;
        vox.set_block(f + glm::ivec3(dx, dy, dz), inside ? 0 : vox.ids["stone"]);
      }
  vox.sync = true;
  glm::ivec3 room = f + glm::ivec3(12, 0, -1);
  int open = box.mobs.light_level(f + glm::ivec3(8, 0, -3)), roof = box.mobs.light_level(f + glm::ivec3(5, 0, 0)), leaf = box.mobs.light_level(f + glm::ivec3(2, 0, 1)),
      shut = box.mobs.light_level(room);
  int in_room = 0, spots = 0;
  for (int i = 0; i < 200; i++) { // the spawner's own search for a dark floor, round the player standing 12 m from the room
    glm::vec3 at = mobs._cave_spot(g.player.position);
    if (at.x >= INF) continue;
    spots++;
    glm::ivec3 c(glm::floor(at));
    in_room += c.y == room.y && abs(c.x - room.x) <= 1 && abs(c.z - room.z) <= 1 ? 1 : 0;
    in_room -= mobs.light_level(c) > 0 ? 1000 : 0;
  }
  check(open == 15 && roof > 0 && leaf > 0 && shut == 0 && in_room > 0,
        fmt("by day: open ground light %d, under a roof %d, under leaves %d, a shut room %d; the spawner's search finds dark floor only there or under ground (%d of %d in the room)", open, roof, leaf, shut, in_room, spots));
  vox.set_block(room + glm::ivec3(1, 0, 1), vox.ids["torch"]);
  int torch_room = box.mobs.light_level(room);
  vox.set_block(room + glm::ivec3(1, 0, 1), 0);
  box.day = 0.75f;
  vox.set_block(f + glm::ivec3(0, 0, 1), vox.ids["torch"]);
  int near_ = box.mobs.light_level(f + glm::ivec3(3, 0, -2)), night_open = box.mobs.light_level(f + glm::ivec3(15, 0, 2));
  vox.set_block(f + glm::ivec3(0, 0, 1), 0);
  check(torch_room > 0 && near_ > 0 && night_open == 0, fmt("a torch lights the shut room (%d) and ground 4 m off (%d); open ground at night is dark (%d)", torch_room, near_, night_open));
  int bad = 0, surface = 0, under = 0; // five daytime minutes of spawn tries, dawn to dusk, round the player at five places
  for (int i = 0; i < 150; i++) {
    if (i % 30 == 0) {
      g.player.position = glm::vec3(f) + glm::vec3(0.5f + 40.0f * (i / 30), 0, 0.5f);
      g.player.position.y = vox.surface((int)floorf(g.player.position.x), (int)floorf(g.player.position.z)) + 1.0f;
      ticks(g, 0.5f);
    }
    box.day = 0.02 + 0.46 * i / 150.0;
    size_t before = mobs.live.size();
    mobs._try_spawn();
    for (size_t k = before; k < mobs.live.size(); k++) {
      MobP c = mobs.live[k];
      if (json_get(c->k(), "spawn", "day") != "night") continue;
      glm::ivec3 cell(glm::floor(c->p));
      bad += mobs.light_level(cell) > 0;
      (cell.y >= vox.surface(cell.x, cell.z) ? surface : under)++;
    }
    mobs.live.clear();
  }
  check(bad == 0 && surface == 0, fmt("five daytime minutes (150 tries): no night creature on the surface (%d), none in any light (%d); %d in dark caves", surface, bad, under));
  g.player.position = glm::vec3(f) + glm::vec3(0.5f, 0, 0.5f); // dawn: the surface clears, the shut room keeps its own
  ticks(g, 0.5f);
  box.day = 0.75;
  std::vector<MobP> out;
  for (glm::ivec3 at : {glm::ivec3(8, 0, -3), glm::ivec3(5, 0, 0), glm::ivec3(2, 0, 1), glm::ivec3(15, 0, -3)})
    for (const char* name : {"zombie", "skeleton_warrior", "slime"}) out.push_back(mobs.spawn(name, glm::vec3(f + at) + glm::vec3(0.5f, 0, 0.5f)));
  MobP kept = mobs.spawn("zombie", glm::vec3(room) + glm::vec3(0.5f, 0, 0.5f));
  box.day = 0.03;
  for (int s = 0; s < 35; s++) box.life.hp = 20, ticks(g, 1);
  auto alive = [&](const MobP& c) { return std::count(mobs.live.begin(), mobs.live.end(), c) > 0; };
  int left = (int)std::count_if(out.begin(), out.end(), [&](const MobP& c) { return alive(c) && c->mode != "dead"; });
  check(left == 0 && alive(kept), fmt("%d of 12 night creatures left on the surface 35 s after dawn (burnt, walked off or gone in a puff); the one in the shut dark room stays", left));
  g.free_all();
}

// ---------- bed, home and armour ----------
static void bed_and_armour(const json& rec) {
  auto run = game(rec);
  Game& g = run->g;
  Sandbox& box = *g.box;
  Voxel& vox = box.vox;
  Survival& life = box.life;
  glm::ivec3 f = clear(g);
  box.mobs._spawn_t = 1e9, box.mobs.live.clear();
  vox.set_block(f + glm::ivec3(-2, 0, 1), vox.ids["workbench"]);
  box.add("fibre", 12), box.add("planks", 3);
  for (int i = 0; i < 3; i++) box.craft(recipe(box, "cloth"));
  bool bed_ok = box.craft(recipe(box, "bed"));
  glm::ivec3 bed_at = f + glm::ivec3(2, 0, -2);
  box.select(0);
  hold(box, "bed");
  aim(g, glm::vec3(bed_at) + glm::vec3(0.5f, 0.02f, 0.5f));
  ticks(g, 1.0f / 60);
  click(g, 2, true), click(g, 2, false);
  check(bed_ok && vox.get_block(bed_at) == vox.ids["bed"] && box.count("fibre") == 0, "fibre (from pine needles) -> cloth -> a bed at the workbench, placed like a block");
  box.day = 0.25f;
  aim(g, glm::vec3(bed_at) + glm::vec3(0.5f, 0.9f, 0.5f));
  ticks(g, 1.0f / 60);
  click(g, 2, true), click(g, 2, false);
  bool by_day = life.bed == bed_at && life.sleep_t == 0 && box._msg.rfind("HOME", 0) == 0;
  box.day = 0.75f;
  box.mobs.spawn("zombie", g.player.position + glm::vec3(3, 0, 3));
  ticks(g, 1.0f / 60);
  click(g, 2, true), click(g, 2, false);
  bool refused = life.sleep_t == 0 && box._msg.find("NEAR") != std::string::npos;
  box.mobs.live.clear();
  ticks(g, 1.0f / 60);
  click(g, 2, true), click(g, 2, false);
  bool asleep = life.sleep_t > 0;
  ticks(g, 2);
  check(by_day && refused && asleep && box.daylight() > 0.5f && life.slept == 1,
        "the use button on a bed by day makes it home; at night it sleeps till morning, but not with a dusk walker near");
  g.player.position = glm::vec3(f) + glm::vec3(10.5f, 0, 0.5f);
  life.hurt(99);
  ticks(g, 3.2f);
  check(!life.dead && glm::distance(glm::vec2(g.player.position.x, g.player.position.z), glm::vec2(bed_at.x + 0.5f, bed_at.z + 0.5f)) < 0.1f, "after a death you wake at the bed");
  life.hp = 20;
  box.add("hide", 6);
  bool suit = box.craft(recipe(box, "hide_armour"));
  box.select(find(box, "hide_armour"));
  g.pitch = 1.3f;
  ticks(g, 1.0f / 60);
  click(g, 2, true), click(g, 2, false);
  ticks(g, 1.0f / 60);
  Pic p(g);
  check(suit && box.armour.item == "hide_armour" && box.count("hide_armour") == 0 && p.plate(0) == 8 && p.plate(1) == 8 && p.plate(2) == 4 && p.plate(3) == 0,
        "6 hide make hide armour; the use button puts it on and 2.5 plates show under the pips");
  g.free_all();
}

// ---------- building and the world's own rules ----------
static void building(const json& rec) {
  auto run = game(rec);
  Game& g = run->g;
  Sandbox& box = *g.box;
  Voxel& vox = box.vox;
  glm::ivec3 f = clear(g);
  box.mobs._spawn_t = 1e9, box.mobs.live.clear();
  auto id = [&](const char* n) { return vox.ids[n]; };
  box.select(0);
  hold(box, "door");
  glm::ivec3 door_at = f + glm::ivec3(0, 0, -2);
  g.yaw = 0;
  use_at(g, door_at + DOWN);
  bool placed = vox.get_block(door_at) == id("door") && vox.get_block(door_at + UP) == id("door") && vox.solid(door_at);
  use_at(g, door_at, {0.5f, 0.5f, 0.6f});
  bool opened = vox.get_block(door_at) == id("door_open") && vox.get_block(door_at + UP) == id("door_open") && !vox.solid(door_at);
  use_at(g, door_at, {0.1f, 0.5f, 0.5f});
  bool shut = vox.get_block(door_at) == id("door") && vox.get_block(door_at + UP) == id("door");
  check(placed && opened && shut, "a door goes in two high and shut (solid); the use button opens it (walk through) and shuts it again");
  for (int x : {-1, 1})
    for (int y = 0; y < 2; y++) vox.set_block(door_at + glm::ivec3(x, y, 0), id("cobble"));
  MobP goat = box.mobs.spawn("goat", glm::vec3(door_at) + glm::vec3(0.5f, 0, -2.5f)); // a goat behind it walking at the door
  goat->t = 99.0, goat->dir = glm::vec3(0, 0, 1);
  ticks(g, 3);
  check(goat->p.z < door_at.z, "a creature walking at a shut door stays behind it");
  box.mobs.live.clear();
  int broke = box.count("door");
  box._break(door_at + UP, vox.get_block(door_at + UP));
  ticks(g, 0.7f);
  check(vox.get_block(door_at) == 0 && box.count("door") == broke + 1, "breaking either half takes the whole door back as one");
  glm::ivec3 wall = f + glm::ivec3(4, 0, -3); // ladders climb
  for (int y = 0; y < 6; y++) vox.set_block(wall + glm::ivec3(0, y, 0), id("cobble")), vox.set_block(wall + glm::ivec3(0, y, 1), id("ladder"));
  g.player.position = glm::vec3(wall) + glm::vec3(0.5f, 0, 1.5f);
  g.yaw = 0, g.pitch = 0;
  g_keys[SDL_SCANCODE_W] = 1;
  ticks(g, 2);
  g_keys[SDL_SCANCODE_W] = 0;
  float high = g.player.position.y - wall.y;
  ticks(g, 0.5f);
  check(high > 3 && g.player.position.y - wall.y > 2, fmt("walking into a ladder climbs it (%.1f m in 2 s) and letting go holds you on it", high));
  g.player.position = glm::vec3(f) + glm::vec3(0.5f, 0, 0.5f);
  glm::ivec3 glass = f + glm::ivec3(8, 0, -3); // glass: solid, see-through to the mesh, the crosshair stops at it
  vox.set_block(glass, id("glass"));
  check(vox.solid(glass) && vox._opaque[id("glass")] == 0 && vox._tint[id("glass") * 6].a == 0.5f && vox.ray(glm::vec3(glass) + glm::vec3(0.5f, 0.5f, 3), {0, 0, -1}, 4).id >= 0,
        "glass is solid and targetable, hides nothing behind it, and is marked for the shader's see-through frame");
  for (auto& s : box.inv) s = {}; // chests: store, fetch, break gives it all back
  glm::ivec3 chest_at = f + glm::ivec3(-2, 0, -1);
  vox.set_block(chest_at, id("chest"));
  box.add("cobble", 40), box.add("stone_pick", 1);
  box.select(8);
  use_at(g, chest_at);
  bool opened_chest = box.open && box.chest_at == chest_at;
  ticks(g, 1.0f / 60);
  bool shown = box.open && box.chest_at == chest_at && !box.trading; // hud.cpp: the chest's rows, no grid (`top` is off)
  box.store(0), box.store(1);
  int held_now = box.count("cobble") + box.count("stone_pick");
  box.fetch(1);
  bool back = box.count("stone_pick") == 1 && box.count("cobble") == 0;
  box.set_open(false);
  box._break(chest_at, id("chest"));
  ticks(g, 0.8f);
  check(opened_chest && shown && held_now == 0 && back && box.count("cobble") == 40 && box.count("chest") == 1,
        "the use button on a chest opens it beside the bag; slots go in and come out; a broken chest gives back what it held");
  glm::ivec3 col = f + glm::ivec3(10, 0, 1); // falling sand and gravel
  vox.set_block(col + glm::ivec3(0, 2, 0), id("dirt")), vox.set_block(col + glm::ivec3(0, 3, 0), id("sand")), vox.set_block(col + glm::ivec3(0, 4, 0), id("gravel"));
  box._break(col + glm::ivec3(0, 2, 0), id("dirt"));
  ticks(g, 1);
  check(vox.get_block(col) == id("sand") && vox.get_block(col + UP) == id("gravel") && vox.get_block(col + glm::ivec3(0, 3, 0)) == 0, "sand and gravel fall when the block under them goes, and stack where they land");
  glm::ivec3 tree = f + glm::ivec3(14, 0, -3); // leaf decay
  for (int y = 0; y < 4; y++) vox.set_block(tree + glm::ivec3(0, y, 0), id("log"));
  int leaves = 0;
  for (int dz = -1; dz < 2; dz++)
    for (int dx = -1; dx < 2; dx++) vox.set_block(tree + glm::ivec3(dx, 4, dz), id("leaves")), leaves++;
  for (int y = 3; y >= 0; y--) box._break(tree + glm::ivec3(0, y, 0), id("log"));
  ticks(g, 4);
  int left = 0;
  for (int dz = -1; dz < 2; dz++)
    for (int dx = -1; dx < 2; dx++) left += vox.get_block(tree + glm::ivec3(dx, 4, dz)) == id("leaves");
  check(left == 0, fmt("leaves with no log within 4 blocks decay after their trunk is cut (%d of %d left)", left, leaves));
  for (auto& s : box.inv) s = {}; // farming
  box.select(0);
  hold(box, "wood_hoe");
  glm::ivec3 plot = f + glm::ivec3(2, -1, 1);
  vox.set_block(plot, id("grass"));
  use_at(g, plot);
  bool tilled = vox.get_block(plot) == id("farmland") && box.inv[0].wear == 59;
  hold(box, "seeds");
  use_at(g, plot);
  bool sown = vox.get_block(plot + UP) == id("wheat_0") && box.world.growing.has(plot + UP);
  box.add("seeds", 1);
  vox.set_block(f + glm::ivec3(3, -1, 1), id("dirt"));
  use_at(g, f + glm::ivec3(3, -1, 1));
  bool not_on_dirt = vox.get_block(f + glm::ivec3(3, 0, 1)) == 0;
  box.world.grow_chance = 0.5f;
  ticks(g, 20);
  bool ripe = vox.get_block(plot + UP) == id("wheat_3");
  box._break(plot + UP, id("wheat_3"));
  ticks(g, 0.7f);
  check(tilled && sown && not_on_dirt && ripe && box.count("wheat") == 1 && box.count("seeds") >= 1, "a hoe makes farmland; seeds grow there only, in stages; ripe wheat gives wheat and seeds back");
  box.add("wheat", 2);
  vox.set_block(f + glm::ivec3(-2, 0, 1), id("workbench"));
  check(box.craft(recipe(box, "bread")) && box.items["bread"].food > 0, fmt("3 wheat make bread (food %d) at the workbench", box.items["bread"].food));
  glm::ivec3 sap = f + glm::ivec3(1, 0, 2); // saplings grow into trees
  vox.set_block(sap + DOWN, id("grass"));
  hold(box, "sapling");
  box.add("sapling", 1);
  use_at(g, sap + DOWN);
  bool sap_ok = vox.get_block(sap) == id("sapling");
  ticks(g, 20);
  check(sap_ok && vox.get_block(sap) == id("log") && vox.get_block(sap + UP * 3) == id("log"), "a sapling planted on grass grows into a tree");
  g.yaw = 0; // compass and the item name
  hold(box, "torch");
  ticks(g, 1.0f / 60);
  glm::ivec3 p = box.feet();
  std::string want = "N  " + std::to_string(p.x) + " " + std::to_string(p.y) + " " + std::to_string(p.z);
  check(box.compass() == want && box.name_line() == "TORCH", fmt("the compass line reads %s; picking a slot shows its item's name (%s)", box.compass().c_str(), box.name_line().c_str()));
  g.free_all();
}

// ---------- caves, experience, repair, the village ----------
static void stage4(const json& rec) {
  auto run = game(rec);
  Game& g = run->g;
  Sandbox& box = *g.box;
  Voxel& vox = box.vox;
  Survival& life = box.life;
  int air = 0;
  auto t0 = std::chrono::steady_clock::now();
  for (int i = 0; i < 9; i++) {
    auto d = vox.generate({i % 3 + 3, i / 3 + 3}, {}).d;
    for (int y = 3; y < 12; y++)
      for (int k = 0; k < 256; k++) air += d[k + y * 256] == 0;
  }
  double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count() / 9;
  json flat = rec;
  flat["sandbox"]["caves"] = false;
  int air2 = 0;
  {
    Voxel v2;
    v2.setup(flat["sandbox"], glm::vec3(500, 0, 500));
    for (int i = 0; i < 9; i++) {
      auto d = v2.generate({i % 3 + 3, i / 3 + 3}, {}).d;
      for (int y = 3; y < 12; y++)
        for (int k = 0; k < 256; k++) air2 += d[k + y * 256] == 0;
    }
    v2.free_all();
  }
  check(air > 200 && air2 == 0 && ms < 40, fmt("caves are carved under ground (%d air cells in 9 chunks, y 3-11; none with \"caves\": false), %.1f ms a chunk", air, ms));
  Mobs& mobs = box.mobs;
  box.day = 0.25;
  mobs._names = {"zombie"};
  for (int i = 0; i < 40; i++) mobs._try_spawn();
  int lit = 0;
  for (auto& c : mobs.live) lit += c->name == "zombie" && mobs.light_level(glm::ivec3(glm::floor(c->p))) > 0;
  check(lit == 0, fmt("by day night creatures appear only in complete darkness (%d of %d in any light)", lit, mobs.count("hostile")));
  mobs.live.clear();
  mobs._spawn_t = 1e9;
  glm::ivec3 f = clear(g);
  box.select(0); // experience
  hold(box, "stone_pick");
  glm::ivec3 ore = f + glm::ivec3(1, 0, -2);
  vox.set_block(ore, vox.ids["copper_ore"]);
  box._break(ore, vox.ids["copper_ore"]);
  ticks(g, 0.7f);
  int from_ore = life.xp;
  MobP goat = mobs.spawn("goat", glm::vec3(f) + glm::vec3(0.5f, 0, -1.5f));
  mobs.hurt(goat, 99, g.player.position);
  ticks(g, 0.7f);
  int from_kill = life.xp - from_ore;
  vox.set_block(f + glm::ivec3(-2, 0, 1), vox.ids["furnace"]);
  box.add("raw_meat", 1), box.add("stick", 1);
  box.craft(recipe(box, "cooked_meat"));
  int from_smelt = life.xp - from_ore - from_kill;
  life.xp = 0;
  life.add_xp(12);
  ticks(g, 1.0f / 60);
  Pic p(g); // the level bar right over the hotbar: x 44..231, its fill on row 162 (25 px: 188 x 2/15)
  bool bar = p.is(68, 162, "#7ae05a") && !p.is(69, 162, "#7ae05a") && p.heart(0) > 0;
  check(from_ore >= 1 && from_kill >= 1 && from_smelt == 1 && life.level() == 1 && fabsf(life.level_part() - 2.0f / 15) < 1e-4f && bar,
        fmt("experience from ore (%d), a kill (%d) and smelting (%d); 12 points = level 1 and 2/15 of the next, the number over a thin bar right above the hotbar, the bars above it", from_ore, from_kill, from_smelt));
  life.hurt(99);
  ticks(g, 3.3f);
  check(life.xp == 6, fmt("half the experience is lost at a death (12 -> %d)", life.xp));
  box.set_open(false); // repair in the grid
  for (auto& s : box.inv) s = {};
  box.inv[0] = {"stone_pick", 1, 50}, box.inv[1] = {"stone_pick", 1, 40};
  life.xp = 0;
  box.set_open(true);
  Crafting& bench = box.bench;
  bench.click("bag", box.inv, 0, 1, false);
  bench.click("grid", bench.grid, 0, 1, false);
  bench.click("bag", box.inv, 1, 1, false);
  bench.click("grid", bench.grid, 4, 1, false);
  Json shown = bench.result();
  bool refused = !bench.take();
  life.xp = 10;
  bool took = bench.take();
  check(shown.value("wear", 0) == 103 && shown.value("levels", 0) == 1 && refused && took && bench.hand.wear == 103 && life.level() == 0 &&
            std::all_of(bench.grid.begin(), bench.grid.end(), [](const Slot& c) { return c.empty(); }),
        "repair in the grid: two worn stone picks (50 + 40 uses left) in any two cells show one with 103 (+10% of 130) and its cost, 1 level; refused without the level, taken with it");
  box.set_open(false);
  check(box.count("stone_pick") == 1 && std::any_of(box.inv.begin(), box.inv.end(), [](const Slot& c) { return c.wear == 103; }), "closing the screen puts the cursor stack back in the bag");
  const Village& v = box.village; // the village
  check(!v.empty() && v.huts.size() >= 3 && v.huts.size() <= 5, fmt("a village of %zu huts is planned near the start", v.huts.size()));
  g.player.position = v.center + glm::vec3(0, 1, 0);
  ticks(g, 1);
  const Village::Hut& h = v.huts[0];
  int door = vox.get_block(h.door);
  bool door_ok = (door == vox.ids["door_open"] || door == vox.ids["door_z_open"]) && vox.get_block(h.spot + UP * 2) == vox.ids["planks"];
  box.select(0);
  g.player.position = glm::vec3(h.spot) + glm::vec3(0.5f, 0, 0.5f);
  ticks(g, 0.3f);
  use_at(g, h.chest, {0.5f, 0.9f, 0.5f});
  int loot = 0;
  if (box.world.chests.count(h.chest))
    for (auto& s : box.world.chests[h.chest]) loot += !s.empty();
  box.set_open(false);
  mobs._spawn_t = 0;
  ticks(g, 2.5f);
  std::vector<MobP> villagers;
  for (auto& c : mobs.live)
    if (json_get(c->k(), "behaviour", "") == "villager") villagers.push_back(c);
  check(door_ok && loot >= 2 && villagers.size() == v.huts.size(), fmt("the huts have open doors and roofs; the chest holds loot the first time (%d stacks); one villager per hut (%zu)", loot, villagers.size()));
  if (villagers.empty()) return g.free_all();
  box.day = 0.75;
  mobs._spawn_t = 1e9;
  MobP mine = villagers[0];
  mine->p = v.center + glm::vec3(0.5f, 1, 0.5f);
  ticks(g, 25);
  glm::vec3 home = glm::vec3(mine->home.spot) + glm::vec3(0.5f, 0, 0.5f);
  float off = glm::length(glm::vec2(mine->p.x - home.x, mine->p.z - home.z));
  check(off < 1.6f, fmt("at night a villager goes into its hut (%.1f m from its middle)", off));
  box.day = 0.25; // trading
  for (auto& s : box.inv) s = {};
  box.add("raw_meat", 3);
  box.select(5);
  g.player.position = v.center + glm::vec3(0, 0.5f, 0); // out in the field, nothing in between
  ticks(g, 0.5f);
  mine->p = g.player.position + glm::vec3(0, 0, -2);
  mine->t = 99.0, mine->dir = glm::vec3(0);
  glm::vec3 at = mine->p;
  for (int i = 0; i < 6; i++) mine->p = at, mine->v = glm::vec3(0), step(g);
  aim(g, mine->p + glm::vec3(0, 1, 0));
  click(g, 2, true), click(g, 2, false);
  bool trading = box.open && box.trading && box.listed() == box.trades;
  Json bread;
  for (auto& r : box.trades)
    if (r["make"] == "bread") bread = r;
  bool swapped = box.craft(bread);
  check(trading && swapped && box.count("bread") == 2 && box.count("raw_meat") == 0, "the use button on a villager opens its trades; 3 raw meat swap for 2 bread");
  g.free_all();
}

// ---------- the cube icons (the creature abilities are 4b-2) ----------
static void icons(const json& rec) {
  auto run = game(rec);
  Sandbox& box = *run->g.box;
  std::vector<std::string> bad;
  for (size_t id = 1; id < box.defs.size(); id++) {
    const json& d = box.defs[id];
    if (d.value("hard", 1.0) < 0 || box.vox._small[id] == 1 || d.value("glass", 0.0) != 0) continue;
    const std::vector<uint8_t>& img = box.items[d["name"].get<std::string>()].icon().rgba;
    auto a = [&](int x, int y) { return img[(y * 16 + x) * 4 + 3]; };
    if (img.size() != 16 * 16 * 4 || a(0, 0) > 0 || a(8, 4) < 255 || a(3, 9) < 255 || a(12, 9) < 255) bad.push_back(d["name"]);
  }
  bool torch_flat = box.items["torch"].cube.tex == 0; // its icon is its face
  check(bad.empty() && torch_flat, fmt("every box block has a 16 x 16 cube icon (top and two sides, clear corners); a torch keeps its flat picture [%zu bad]", bad.size()));
  run->g.free_all();
}

// ---------- saving ----------
static void saving(const json& rec) {
  SandboxWorld::SAVE_DIR = SAVES;
  remove_saves(rec);
  auto run = game(rec);
  Game& g = run->g;
  Sandbox& box = *g.box;
  Voxel& vox = box.vox;
  glm::ivec3 f = clear(g);
  glm::ivec3 mark = f + glm::ivec3(3, 0, -3);
  vox.set_block(mark, vox.ids["glass"]);
  box.add("iron_sword", 1);
  box.inv[Sandbox::SLOTS - 1] = {"stone_pick", 1, 17};
  box.world.chest(f + glm::ivec3(-1, 0, -1))[3] = {"bread", 5};
  vox.set_block(f + glm::ivec3(-1, 0, -1), vox.ids["chest"]);
  box.life.hp = 11, box.life.xp = 33, box.day = 0.33f;
  glm::ivec3 fur = f + glm::ivec3(-3, 0, -1); // a furnace part way through a smelt
  vox.set_block(fur, vox.ids["furnace"]);
  std::vector<Slot>& fs = box.bench.furnace(fur);
  fs[0] = {"iron_ore", 3}, fs[1] = {"log", 2};
  g.player.position = glm::vec3(f) + glm::vec3(2.5f, 0, 0.5f);
  ticks(g, 2);
  float smelt_t = box.bench.burn[fur].t;
  glm::vec3 where = g.player.position;
  bool saved = box.world.save();
  size_t size = read_text(SandboxWorld::path_for(rec)).size();
  g.free_all();
  auto run2 = game(rec);
  Game& g2 = run2->g;
  Sandbox& b2 = *g2.box;
  auto chest = b2.world.chests.count(f + glm::ivec3(-1, 0, -1)) ? b2.world.chests[f + glm::ivec3(-1, 0, -1)] : std::vector<Slot>(27);
  check(saved && size < (size_t)SandboxWorld::CAP && b2.vox.get_block(mark) == b2.vox.ids["glass"] && b2.count("iron_sword") == 1 && b2.inv[Sandbox::SLOTS - 1].wear == 17 &&
            chest[3].n == 5 && glm::distance(g2.player.position, where) < 0.05f && b2.life.hp == 11 && b2.life.xp == 33 && fabsf(b2.day - 0.33f) < 0.01f,
        fmt("a saved game (%zu bytes) loads back: the glass placed, the bag with a worn pick, the chest, where you stood, health, the time of day", size));
  Crafting::Burn fb = b2.bench.burn.count(fur) ? b2.bench.burn[fur] : Crafting::Burn{};
  auto fs2 = b2.world.chests.count(fur) ? b2.world.chests[fur] : std::vector<Slot>(3);
  check(smelt_t > 1.5f && fabsf(fb.t - smelt_t) < 0.1f && fb.left > 3 && fs2[0].n == 3 && fs2[1].n == 1,
        fmt("a furnace loads back mid-smelt: its input and fuel slots, %.1f of %.0f s done, %.0f smelts of fuel left burning", fb.t, Crafting::SMELT_TIME, fb.left));
  g2.free_all();
  json other = rec;
  other["prompt"] = "another block game";
  auto run3 = game(other);
  check(run3->g.box->vox.get_block(mark) != run3->g.box->vox.ids["glass"], "each record has its own save");
  run3->g.free_all();
  remove_saves(rec);
  SandboxWorld::SAVE_DIR = "";
}

// ---------- tests/mouse_test.gd: who has the mouse as screens open and shut (numpad + and the window's focus loss are
// main.cpp's, checked by the self-test) ----------
static void mouse(const json& rec) {
  auto run = game(rec);
  Game& g = run->g;
  Sandbox& box = *g.box;
  Voxel& vox = box.vox;
  box.mobs._spawn_t = 1e9;
  box.mobs.live.clear();
  box.day = 0.25f;
  glm::ivec3 f = box.feet();
  for (int dx = -3; dx < 4; dx++)
    for (int dz = -4; dz < 1; dz++) {
      for (int dy = 0; dy < 4; dy++) vox.set_block(f + glm::ivec3(dx, dy, dz), 0);
      vox.set_block(f + glm::ivec3(dx, -1, dz), vox.ids["dirt"]);
    }
  std::map<std::string, glm::ivec3> spots{{"workbench", f + glm::ivec3(-1, 0, -2)}, {"furnace", f + glm::ivec3(0, 0, -2)}, {"chest", f + glm::ivec3(1, 0, -2)}, {"bed", f + glm::ivec3(0, 0, -3)}};
  for (auto& [k, c] : spots) vox.set_block(c, vox.ids[k]);
  auto frames = [&](int n) { for (int i = 0; i < n; i++) step(g); };
  frames(10); // the sandbox sees the hand-over to the human first
  auto use = [&](glm::ivec3 cell) { aim(g, glm::vec3(cell) + glm::vec3(0.5f, 0.9f, 0.5f)), frames(2), click(g, 2, true), click(g, 2, false); };
  auto screen = [&](const char* what, std::function<void()> open, int k) {
    open();
    frames(4);
    bool freed = box.open && !g_captured;
    key(g, k);
    frames(4);
    check(freed && !box.open && g_captured, fmt("%s: open frees the mouse, %s shuts it and takes the mouse back", what, k == KEY_E ? "E" : "Escape"));
  };
  for (int k : {KEY_E, KEY_ESCAPE}) {
    screen("bag (E)", [&] { key(g, KEY_E); }, k);
    screen("recipe helper", [&] { key(g, KEY_E), frames(2), hud_click(g, {154, 40}, 276, 191, nullptr, 1); }, k); // the "?" button (left of it: the bag screen's layout)
    screen("workbench", [&] { use(spots["workbench"]); }, k);
    screen("furnace", [&] { use(spots["furnace"]); }, k);
    screen("chest", [&] { use(spots["chest"]); }, k);
    screen("trade", [&] {
      MobP c = box.mobs.spawn("h_farmer", glm::vec3(f) + glm::vec3(0.5f, 0, -1.5f));
      c->t = 99.0;
      use(f + glm::ivec3(0, 0, -2));
      std::erase(box.mobs.live, c);
    }, k);
  }
  check(box.bench.furnace_at == NOWHERE, "the furnace screen is gone after closing");
  box.day = 0.75f; // sleep: no screen, the mouse stays captured through it
  use(spots["bed"]);
  frames(4);
  bool asleep = box.life.sleep_t > 0 && g_captured;
  while (box.life.sleep_t > 0) frames(1);
  frames(4);
  check(asleep && g_captured, "sleeping in a bed and waking: the mouse stays captured");
  box.day = 0.25f; // a death with the bag open
  key(g, KEY_E);
  frames(4);
  box.life.hurt(999);
  frames(4);
  bool on_death = box.life.dead && !box.open && g_captured;
  while (box.life.dead) frames(1);
  frames(4);
  check(on_death && g_captured, "a death shuts the bag and takes the mouse back; still captured after the respawn");
  g_captured = false; // main.cpp frees the mouse when the window loses focus; coming back, the sandbox takes it again
  box._mouse_sync(true);
  frames(4);
  check(g_captured, "the window losing focus frees the mouse; coming back takes it again [the focus loss itself: main.cpp, the self-test]");
  box.mobs._spawn_t = 1e9;
  MobP goat = box.mobs.spawn("goat", glm::vec3(f) + glm::vec3(2.5f, 0, -1.5f));
  goat->t = 0.0; // it walks off at once unless stopped
  key(g, KEY_ESCAPE); // Escape with no screen open: the pause menu; the world stands still; Escape or RESUME goes back
  frames(4);
  bool paused = g.pause_on && !g_captured && !box.hand.visible;
  double day0 = box.day, clock0 = box.clock;
  double hunger0 = box.life.hunger;
  glm::vec3 goat0 = goat->p;
  frames(90);
  bool still = box.day == day0 && box.clock == clock0 && box.life.hunger == hunger0 && goat->p == goat0;
  key(g, KEY_ESCAPE);
  frames(4);
  bool back = !g.pause_on && g_captured;
  frames(30);
  bool moving = box.clock > clock0;
  check(paused && still && back && moving,
        "Escape with no screen open pauses: panel shown, mouse freed; time, hunger and a creature stand still for 1.5 s; Escape resumes and takes the mouse back");
  key(g, KEY_ESCAPE);
  frames(4);
  hud_click(g, {103, 67}, 276, 191, nullptr, 1); // RESUME
  frames(4);
  bool resumed = !g.pause_on && g_captured;
  key(g, KEY_E);
  frames(4);
  key(g, KEY_ESCAPE);
  frames(4);
  bool bag_first = !box.open && !g.pause_on && g_captured;
  check(resumed && bag_first, "RESUME closes the pause menu and takes the mouse back; Escape with the bag open shuts the bag, not into the pause menu");
  g.free_all();
}

// ---------- play by hand through the buttons (stage 4b-1 part 2's checks: mining time, placing, the drop, a two-step
// craft, the screens' clicks, eating, a fall, death and the bundle, the save beside the scratch library) ----------
static void sandbox_step(Game& g, int frames = 1) {
  for (int f = 0; f < frames; f++) step(g), std::this_thread::sleep_for(std::chrono::microseconds(200)); // the chunk jobs run meanwhile
}
static void by_hand(const json& rec) {
  SandboxWorld::SAVE_DIR = SAVES;
  remove_saves(rec); // a fresh world
  GodotRng rng(5);
  auto start = [&](Game& g) {
    quiet(g, rng);
    g.ready();
    g.ai = false, g.keys = g_keys;
    Game::Level l = Game::prepare(rec);
    gl_upload(1e9);
    // judged on the thread's own CPU time (as the frame checks are), so other programs loading the PC cannot fail it; the wall time is printed too
    auto t0 = std::chrono::steady_clock::now();
    double c0 = thread_cpu_ms();
    g.load_record(std::move(l));
    double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count(), cpu = thread_cpu_ms() - c0, most = 0, most_cpu = 0;
    for (int f = 0; f < 3000 && g.state == "loading"; f++) {
      auto t1 = std::chrono::steady_clock::now();
      double c1 = thread_cpu_ms();
      step(g);
      most_cpu = std::max(most_cpu, thread_cpu_ms() - c1);
      most = std::max(most, std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t1).count());
      std::this_thread::sleep_for(std::chrono::microseconds(200));
    }
    check(cpu < 5 && most_cpu < 8, fmt("block sandbox: load_record's render-thread part %.1f ms cpu (%.1f wall), the longest loading step %.1f ms cpu (%.1f wall)", cpu, ms, most_cpu, most));
    g.accept = true;
    sandbox_step(g);
  };
  Game g;
  start(g);
  Sandbox& b = *g.box;
  check(g.state == "play" && g.fp && b.ready_to_show(), fmt("block sandbox: loaded with its 5 x 5 chunks made, first person, playing (%s)", g.state.c_str()));
  glm::ivec3 f = b.feet(), cell = f + glm::ivec3(0, 1, -2); // a dirt block in front of the eyes (air between, stone behind)
  int dirt = b.vox.ids["dirt"], stone = b.vox.ids["stone"];
  b.vox.set_block(f + glm::ivec3(0, 1, -1), 0), b.vox.set_block(cell, dirt), b.vox.set_block(f + glm::ivec3(0, 1, -3), stone);
  g.yaw = 0, g.pitch = 0, g.player.position = glm::vec3(f) + glm::vec3(0.5f, 0, 0.5f);
  float want = b.mine_time(dirt, b.held());
  b.input({0, 1, true}, true);
  int frames = 0;
  while (b.vox.get_block(cell) == dirt && frames < 600) sandbox_step(g), frames++;
  b.input({0, 1, false}, true);
  check(b.vox.get_block(cell) == 0 && fabsf(want - 0.75f) < 1e-4f && (frames == 45 || frames == 46), fmt("mining dirt by hand takes hardness 0.5 x 1.5 = %.2f s: broken after %d frames", want, frames));
  sandbox_step(g, 40);
  check(b.count("dirt") == 1 && b.held() == "dirt" && b.stats["mined"].value("dirt", 0) == 1, fmt("its drop flew into the hotbar (%d dirt in hand)", b.count("dirt")));
  b.input({0, 2, true}, true), b.input({0, 2, false}, true);
  sandbox_step(g);
  check(b.vox.get_block(cell) == dirt && b.count("dirt") == 0 && b.vox.edits[Voxel::chunk_of(glm::vec3(cell))].count((cell.x & 15) + (cell.z & 15) * 16 + cell.y * 256),
        "the use button put it back where it was (an edit of its chunk)");
  b.add("log", 1); // two steps by hand in the bag's 2 x 2 grid
  b.input({KEY_E}, true);
  b.bench.click("bag", b.inv, find(b, "log"), 1, false), b.bench.click("grid", b.bench.grid, 0, 1, false);
  std::string first = b.bench.result().value("make", "");
  b.bench.take();
  for (int i : {0, 1, 3, 4}) b.bench.click("grid", b.bench.grid, i, 2, false);
  std::string second = b.bench.result().value("make", "");
  b.bench.take();
  b.input({KEY_E}, true);
  check(b.open == false && first == "planks" && second == "workbench" && b.count("workbench") == 1 && b.count("log") == 0 && b.count("planks") == 0 && b.stats["crafted"].value("workbench", 0) == 1,
        fmt("crafted by hand: log -> %s, 4 planks -> %s, in the bag after closing (%d)", first.c_str(), second.c_str(), b.count("workbench")));
  { // the screens' mouse: clicks land where Godot's controls are (engine/tools/godot_sandbox.gd's rects)
    auto at = [&](float x, float y, int button, bool shift = false) { return hud_click(g, {x, y}, 276, 191, [](const std::string&) {}, button, shift); };
    b.input({KEY_E}, true);
    b.inv[9] = Slot{"log", 2};
    bool none = !at(20, 20, 1);
    bool picked = at(63, 88, 1) && b.bench.hand.item == "log" && b.bench.hand.n == 2 && b.inv[9].empty();
    bool one = at(82, 38, 2) && b.bench.grid[0].item == "log" && b.bench.hand.n == 1;
    bool made = at(131, 40, 1, true) && b.count("planks") == 4 && b.bench.grid[0].empty();
    bool helper = at(154, 40, 1) && b.bench.helper;
    auto seen = b.bench.seen;
    for (auto& [k, it] : b.items) b.bench.seen.insert(k);
    int rows = (int)b.bench.known().size();
    bool wheel = at(229, 64, 5) && b.bench.help_first == 1 && at(229, 64, 4) && b.bench.help_first == 0;
    b.bench.seen = seen;
    b.input({KEY_E}, true);
    g.set_pause(true);
    bool resume = at(103, 67, 1) && !g.pause_on;
    check(none && picked && one && made && helper && wheel && resume && !b.open && b.count("log") == 1,
          fmt("bag screen clicks: pick up %d, put one %d, shift-make %d, ? %d, wheel %d (%d rows); RESUME on the pause panel %d", picked, one, made, helper, wheel, rows, resume));
    b.take("planks", 4), b.take("log", 1);
  }
  b.life.hunger = 10; // eating: raw meat (food 3) held, the use button held 1.2 s
  b.add("raw_meat", 1);
  b.select(find(b, "raw_meat"));
  b.input({0, 2, true}, true);
  sandbox_step(g, 80);
  b.input({0, 2, false}, true);
  check(b.life.hunger >= 12.9f && b.life.hunger <= 13.0f && b.count("raw_meat") == 0 && b.stats["eaten"].get<int>() == 1,
        fmt("holding the use button 1.2 s with raw meat ate it: hunger 10 -> %.2f", b.life.hunger));
  glm::ivec3 col = b.feet(); // a fall of 10 blocks onto the ground: 1 point a block past three (7)
  int top = b.vox.surface(col.x, col.z);
  for (int y = top + 1; y < top + 14; y++) b.vox.set_block({col.x, y, col.z}, 0);
  sandbox_step(g);
  int hp0 = b.life.hp;
  g.player.position = glm::vec3(col.x + 0.5f, top + 11.0f, col.z + 0.5f), b.vel = glm::vec3(0);
  for (int k = 0; k < 300 && !(b.on_floor && g.player.position.y < top + 1.5f); k++) sandbox_step(g);
  check(b.life.hp == hp0 - 7 && fabsf(g.player.position.y - (top + 1)) < 0.01f, fmt("a 10-block fall: health %d -> %d, standing on the ground", hp0, b.life.hp));
  b.life.hurt(100); // dying: everything left in a bundle; awake at home 3 s later; walking into the bundle takes it back
  glm::vec3 fell = g.player.position;
  bool dead = b.life.dead && b.count("workbench") == 0 && b.life.pile && b.life.deaths == 1;
  sandbox_step(g, 185);
  glm::vec3 home = b.life.home;
  bool woke = !b.life.dead && b.life.hp == 20 && b.life.hunger > 19.99f && fabsf(g.player.position.x - (floorf(home.x) + 0.5f)) < 0.01f && fabsf(g.player.position.z - (floorf(home.z) + 0.5f)) < 0.01f;
  g.player.position = fell;
  sandbox_step(g, 2);
  check(dead && woke && !b.life.pile && b.count("workbench") == 1, "knocked out: the bag left in a bundle, awake at home after 3 s (health and hunger full), the bundle taken back");
  std::string path = SandboxWorld::path_for(rec); // saving: beside the scratch library, read back by a new game
  bool saved = b.world.save();
  Json file = SandboxWorld::read(rec);
  g.free_all();
  Game h;
  start(h);
  Sandbox& c = *h.box;
  check(saved && Lib::ROOT != Lib::HOME && path.find(Lib::path_of(Lib::ROOT)) == 0 && file.value("v", 0.0) == 1 && c.vox.get_block(cell) == dirt && c.count("workbench") == 1 &&
            c.life.deaths == 0 && c.life.hp == 20 && c.bench.seen.count("raw_meat"),
        fmt("saved to %s (beside the scratch library) and read back by a new game: the placed block, the bag and health are there", path.c_str()));
  h.free_all();
  { // the main menu over the saved world (round 2): CONTINUE comes first; NEW GAME asks once more before the save goes
    Game k;
    quiet(k, rng);
    k.ready();
    k.ai = false, k.keys = g_keys;
    Game::Level l = Game::prepare(rec);
    gl_upload(1e9);
    k.load_record(std::move(l));
    for (int f = 0; f < 3000 && k.state == "loading"; f++) sandbox_step(k);
    bool offered = k.state == "title" && k.menu_items().size() == 2 && k.menu_sel == 1;
    k.menu_choose(0);
    bool asked = k.state == "title" && k.hud.find("> DELETE WORLD? <") != std::string::npos && std::filesystem::exists(path);
    k.menu_choose(0);
    for (int f = 0; f < 3000 && k.state != "play"; f++) sandbox_step(k);
    check(offered && asked && !std::filesystem::exists(path) && k.state == "play" && k.box && k.box->saved.empty() && k.box->vox.get_block(cell) != dirt,
          "block sandbox menu: a saved world offers CONTINUE first; NEW GAME asks DELETE WORLD? and only a second press deletes the save and makes the world new");
    k.free_all();
  }
  remove_saves(rec);
  SandboxWorld::SAVE_DIR = "";
}

// A live rebuild's round trip headless (main.cpp save / load): the sandbox remade from its saved moment holds the same
// moment (its whole save, the player, the look, the pause), after play with edits, a drop in flight and the bag open.
static std::string moment(Game& g) {
  json p = g.save();
  return json::parse(g.box->save().dump()).dump() + p["pos"].dump() + p["yaw"].dump() + p["pitch"].dump() + p["pause"].dump() + p["page"].dump();
}
static void rebuild(const json& rec) {
  auto run = game(rec);
  Game& g = run->g;
  Sandbox& b = *g.box;
  glm::ivec3 f = clear(g);
  b.add("dirt", 5), b.add("stone_pick", 1);
  b.inv[0].wear = 33;
  b._break(f + glm::ivec3(1, -1, -1), b.vox.get_block(f + glm::ivec3(1, -1, -1)));
  b.vox.set_block(f + glm::ivec3(2, 0, -2), b.vox.ids["glass"]);
  g_keys[SDL_SCANCODE_W] = 1;
  ticks(g, 0.2f);
  g_keys[SDL_SCANCODE_W] = 0;
  b.select(1), b.set_open(true), b.bench.grid[0] = {"dirt", 2};
  b.life.hunger = 13.37f, b.life.hp = 17;
  Json keep = Json::parse(json::parse(json::parse(b.save().dump()).dump(2)).dump()); // as main.cpp: into the state file and back
  json play = g.save();
  std::string before = moment(g);
  SandboxRun r2;
  Game& h = r2.g;
  quiet(h, r2.rng);
  h.ready();
  h.keys = g_keys;
  h.load_record(Game::prepare(rec, &keep));
  h.load(play);
  h.box->load(keep);
  std::string after = moment(h);
  size_t at = 0;
  while (at < before.size() && at < after.size() && before[at] == after[at]) at++;
  check(before == after, fmt("a live rebuild's sandbox comes back as it was saved (the edits, bag, cursor grid, look, velocity, hotbar, health, hunger, open bag, time, random states)%s",
                             before == after ? "" : (" - first difference at " + std::to_string(at) + ": saved '" + before.substr(at > 60 ? at - 60 : 0, 120) + "' restored '" + after.substr(at > 60 ? at - 60 : 0, 120) + "'").c_str()));
  h.free_all();
  g.free_all();
}

// The level editor's block changes (stage 5c follow-up A, main.cpp): undo then redo, a new change ends the redo list,
// and the unsaved changes kept through a crash in the scratch file, never in the world's save until Save.
int ed_test(Sandbox& b, const std::string& step, const std::vector<glm::ivec3>& cells = {}, int id = 0); // main.cpp
extern std::string g_ed_scratch;
static void editor_blocks(const json& rec) {
  SandboxWorld::SAVE_DIR = SAVES;
  remove_saves(rec);
  auto run = game(rec);
  Sandbox& b = *run->g.box;
  glm::ivec3 f = clear(run->g);
  b.world.save();
  std::string save = SandboxWorld::path_for(rec), saved = read_text(save), was_scratch = g_ed_scratch;
  g_ed_scratch = save + ".editor.json"; // beside the scratch library's save
  auto blocks = [&](Voxel& v) {
    std::vector<int> out;
    for (int y = 0; y < 4; y++)
      for (int z = 0; z < 3; z++)
        for (int x = 2; x < 6; x++) out.push_back(v.get_block(f + glm::ivec3(x, y, z)));
    return out;
  };
  std::vector<glm::ivec3> box;
  for (int y = 0; y < 3; y++)
    for (int z = 0; z < 3; z++)
      for (int x = 2; x < 6; x++) box.push_back(f + glm::ivec3(x, y, z));
  int stone = b.vox.ids["stone"], dirt = b.vox.ids["dirt"];
  std::vector<int> before = blocks(b.vox);
  ed_test(b, "restart");
  ed_test(b, "set", {f + glm::ivec3(2, 0, 0)}, stone);
  ed_test(b, "set", box, dirt);
  ed_test(b, "set", {f + glm::ivec3(3, 1, 1)}, 0); // a hole in the filled box
  std::vector<int> edited = blocks(b.vox);
  bool undone = ed_test(b, "undo") && ed_test(b, "undo") && ed_test(b, "undo") && blocks(b.vox) == before && !ed_test(b, "undo");
  bool redone = ed_test(b, "redo") && ed_test(b, "redo") && ed_test(b, "redo") && blocks(b.vox) == edited && !ed_test(b, "redo");
  check(edited != before && undone && redone, "level editor, block world: three changes undone give the blocks as they were; redone, the same blocks as edited");
  ed_test(b, "undo");
  int could = ed_test(b, "redo_n");
  ed_test(b, "set", {f + glm::ivec3(5, 2, 2)}, stone);
  check(could == 1 && ed_test(b, "redo_n") == 0 && !ed_test(b, "redo"), "a new change after an undo clears the redo list");
  for (int i = 0; i < 105; i++) ed_test(b, "set", {f + glm::ivec3(2 + i % 4, 3, i / 4 % 3)}, (i / 12) % 2 ? stone : dirt);
  check(ed_test(b, "undo_n") == 100, fmt("the undo list keeps the last 100 changes (%d)", ed_test(b, "undo_n")));
  std::vector<int> unsaved = blocks(b.vox);
  glm::vec3 home = b.life.home + glm::vec3(3, 0, 0);
  b.life.home = home; // the spawn point moved too
  ed_test(b, "write");
  bool held = b.hold_save && !b.world.save() && read_text(save) == saved; // the autosave and the save on closing are refused
  run->g.free_all(); // the crash: the process ends with nothing saved
  run.reset();
  json scratch = read_json(g_ed_scratch); // and one change far off, in a chunk not made when it comes back
  glm::ivec3 away = f + glm::ivec3(16 * 12, 2, 0);
  for (int v : {away.x, away.y, away.z, stone}) scratch["cells"].push_back(v);
  write_atomic(g_ed_scratch, scratch.dump());
  auto run2 = game(rec); // the restarted worker: the world as its save made it, then sent into edit mode
  Sandbox& b2 = *run2->g.box;
  ed_test(b2, "restart");
  bool fresh = blocks(b2.vox) == before && !b2.hold_save && b2.vox.get_block(away) < 0;
  int back = ed_test(b2, "restore");
  bool same = blocks(b2.vox) == unsaved; // before the camera flies off (the chunks here are dropped then)
  bool pending = ed_test(b2, "pending") == 1;
  b2.vox.update(glm::vec3(away) + 0.5f); // the editor's camera flies there (the chunks are made at once in the sim)
  bool away_ok = b2.vox.get_block(away) == stone && ed_test(b2, "pending") == 0;
  check(held && fresh && back > 0 && same && pending && away_ok && b2.hold_save && ed_test(b2, "unsaved") > 0 && glm::distance(b2.life.home, home) < 0.01f &&
            read_text(save) == saved,
        fmt("after a crash the restarted worker brings back the %d unsaved block changes and the spawn point from %s (one far off once its chunk is made), still not "
            "saved; the world's save was never written meanwhile",
            back, std::filesystem::path(g_ed_scratch).filename().string().c_str()));
  b2.hold_save = false; // the editor's Save (ed_wsave)
  bool wrote = b2.world.save();
  ed_test(b2, "drop");
  run2->g.free_all();
  auto run3 = game(rec);
  check(wrote && read_text(save) != saved && blocks(run3->g.box->vox) == unsaved && !std::filesystem::exists(g_ed_scratch),
        "Save after the restart writes the brought-back blocks into the world's save, and the scratch file is gone");
  run3->g.free_all();
  remove_saves(rec);
  g_ed_scratch = was_scratch;
  SandboxWorld::SAVE_DIR = "";
}

// tests/test_stream.gd _sandbox_checks: the loading screen's name, the block world, the human mining, placing and
// crafting through the buttons (box.input), and the auto-player's first five minutes on a fresh world.
static void stream_sandbox(const json& rec) {
  std::string long_name;
  for (int i = 0; i < 4; i++) long_name += "a very long prompt about a castle by the sea ";
  long_name = long_name.substr(0, 150);
  int lines = 0, size = hud_fit("pixelify", long_name, 252.0f, 28, &lines);
  check(size < 28 && lines <= 3, fmt("a 150-character name shrinks to fit three lines (font size %d)", size));
  check(Game::game_name({{"title", "WANDERLANDS"}}) == "WANDERLANDS" && Game::game_name({{"prompt", std::string("old ") + "ki" + "ke" + " castle"}, {"title", "X"}}) == "Old **** Castle",
        "a record with no prompt shows its title; a listed word in the prompt shows censored");
  auto run = game(rec, false);
  Game& g = run->g;
  Sandbox& box = *g.box;
  Voxel& vox = box.vox;
  Chunk c{0, 0};
  Voxel other;
  json spec2 = rec["sandbox"];
  spec2["seed"] = 999;
  other.setup(spec2, glm::vec3(500, 0, 500));
  std::vector<uint8_t> first = vox.generate(c, {}).d;
  check(first == vox.generate(c, {}).d && first != other.generate(c, {}).d && first == vox.data[c], "a chunk is made the same from the same seed (and differently from another)");
  other.free_all();
  int blocks = 0;
  for (uint8_t id : vox.data[c]) blocks += id != 0;
  check(vox.faces[c] > 0 && vox.faces[c] < blocks * 0.5, fmt("hidden faces are left out: %d faces for %d blocks (%.2f a block; a lone block has 6)", vox.faces[c], blocks, (double)vox.faces[c] / blocks));
  g.set_ai(false), g.state = "play", g_captured = true; // the human: mine, pick up, place, hotbar, craft
  for (auto& s : box.inv) s = {};
  glm::ivec3 f = box.feet();
  for (int dz = -4; dz < 2; dz++)
    for (int dy = 0; dy < 4; dy++)
      for (int dx = -2; dx < 3; dx++) vox.set_block(f + glm::ivec3(dx, dy, dz), 0), vox.set_block(f + glm::ivec3(dx, -1, dz), vox.ids["dirt"]);
  ticks(g, 0.1f);
  glm::ivec3 log_at = f + glm::ivec3(0, 1, -2);
  vox.set_block(log_at, vox.ids["log"]);
  aim(g, glm::vec3(log_at) + glm::vec3(0.5f));
  ticks(g, 1.0f / 60);
  check(box.look().cell == log_at && vox.target == glm::vec3(log_at), "the ray finds the block under the crosshair, and it is outlined");
  click(g, 1, true);
  int t = 0;
  float cracked = 0;
  for (; vox.get_block(log_at) != 0 && t < 1200; t++) ticks(g, 1.0f / 60), cracked = std::max(cracked, vox.crack);
  int by_hand = t;
  ticks(g, 0.7f);
  int logs = box.count("log");
  box.add("wood_axe", 1);
  vox.set_block(log_at, vox.ids["log"]);
  key(g, '2');
  bool axe_held = box.sel == 1 && box.held() == "wood_axe";
  for (t = 0; vox.get_block(log_at) != 0 && t < 1200; t++) ticks(g, 1.0f / 60);
  click(g, 1, false);
  ticks(g, 0.7f);
  check(logs == 1 && box.count("log") == 2 && axe_held && t < by_hand * 0.7 && cracked > 0.5f,
        fmt("holding the button breaks the block over time (cracks to %.2f): %.1f s by hand, %.1f s with the axe (key 2 took it); each log is picked up", cracked, by_hand / 60.0, t / 60.0));
  int stone = vox.ids["stone"], iron = vox.ids["iron_ore"];
  check(!box.harvests(stone, "") && box.harvests(stone, "wood_pick") && !box.harvests(iron, "stone_pick") && box.harvests(iron, "copper_pick") &&
            box.mine_time(stone, "") > box.mine_time(stone, "wood_pick") * 5.0,
        "stone gives nothing without a pick, iron ore needs a copper pick, and both are far slower by hand");
  box.add("dirt", 3);
  int slot = 0;
  while (slot < 9 && box.inv[slot].item != "dirt") slot++;
  key(g, '1' + slot);
  glm::ivec3 put_at = f + glm::ivec3(-1, 0, -2);
  aim(g, glm::vec3(put_at) + glm::vec3(0.5f, 0.02f, 0.5f));
  ticks(g, 1.0f / 60);
  click(g, 2, true);
  bool placed = vox.get_block(put_at) == vox.ids["dirt"] && box.count("dirt") == 2;
  g.pitch = glm::radians(-80.0f);
  ticks(g, 1.0f / 60);
  click(g, 2, true);
  check(placed && vox.get_block(f) == 0 && box.count("dirt") == 2 && box.sel == slot, "placing puts the held block against the face looked at and uses one; placing into the player is refused");
  click(g, 2, false);
  auto recipe = [&](const std::string& name) {
    for (auto& r : box.recipes)
      if (r.value("make", "") == name) return r;
    return Json();
  };
  box.add("log", 1);
  for (int i = 0; i < 3; i++) box.craft(recipe("planks"));
  bool planks_ok = box.count("planks") == 12 && box.count("log") == 0;
  box.craft(recipe("stick"));
  bool no_bench = !box.craft(recipe("wood_pick")) && box.lacks(recipe("wood_pick")) == "needs workbench";
  box.craft(recipe("workbench"));
  glm::ivec3 bench_at = f + glm::ivec3(1, 0, -2);
  for (int i = 0; i < 9; i++)
    if (box.inv[i].item == "workbench") key(g, '1' + i);
  aim(g, glm::vec3(bench_at) + glm::vec3(0.5f, 0.02f, 0.5f));
  ticks(g, 1.0f / 60);
  click(g, 2, true), click(g, 2, false);
  check(planks_ok && no_bench && box.count("stick") == 4 && box.craft(recipe("wood_pick")) && box.count("wood_pick") == 1 && box.count("planks") == 3 && box.count("stick") == 2,
        "crafting: logs -> planks -> sticks -> a workbench; the pick is refused until a workbench stands near, then uses its planks and sticks");
  key(g, KEY_E);
  std::string listed;
  for (auto& r : box.listed()) listed += r.value("make", "") + " ";
  ticks(g, 1.0f / 60);
  check(box.open && contains(listed, "stick ") && !contains(listed, "iron_pick"), "E opens the bag and the recipe list (what you carry the makings of: " + listed + ")");
  key(g, KEY_E);
  ticks(g, 1.0f / 60);
  Chunk k = Voxel::chunk_of(glm::vec3(put_at));
  vox.data.erase(k);
  vox._start_data(k);
  check(!box.open && vox.get_block(put_at) == vox.ids["dirt"] && vox.get_block(bench_at) == vox.ids["workbench"], "what was placed survives its chunk being dropped and made again");
  g.free_all();
  // the auto-player, on a fresh world
  auto run2 = game(rec, false);
  Game& g2 = run2->g;
  std::map<std::string, std::string> seen;
  g2.happened = [&](const std::string& e, const std::string& w) { seen[e] = w; };
  ticks(g2, 63.0f); // 3 s of loading screen and title, then a minute of play
  Json minute = g2.box->stats;
  ticks(g2, 240.0f);
  Json& s2 = g2.box->stats;
  check(json_get(minute["mined"], "log", 0).get<int>() > 0 && json_get(minute["crafted"], "planks", 0).get<int>() > 0,
        fmt("in its first minute the auto-player chopped %d logs and made %d planks", json_get(minute["mined"], "log", 0).get<int>(), json_get(minute["crafted"], "planks", 0).get<int>()));
  check(g2.box->bot._tier("pick") >= 2 && s2["placed"].get<int>() > 10 && json_get(s2["mined"], "stone", 0).get<int>() > 2 && g2.stuck_waits == 0 && seen.count("made"),
        fmt("after five minutes it has a pick (tier %d), dug %d stone, placed %d blocks, with %d stuck waits; it said what it made (%s)", g2.box->bot._tier("pick"),
            json_get(s2["mined"], "stone", 0).get<int>(), s2["placed"].get<int>(), g2.stuck_waits, seen.count("made") ? seen["made"].c_str() : "nothing"));
  g2.free_all();
}

void creature_checks(const json& rec);
// ---------- the owner's five-minute rules (game.cpp Watch): idle takeover, goal and plan, no-progress flag ----------
// Time is fed to the watch directly (a minute of play counts as six for the no-progress runs): no real minutes waited.
static void takeover(const json& rec) {
  const double dt = 1.0 / 60;
  auto run = game(rec, true);
  Game& g = run->g;
  Watch w;
  auto idle_for = [&](double s, bool hold = false) {
    std::string act;
    for (int i = 0, n = (int)lround(s * 60); i < n && act.empty(); i++) act = w.frame(g, dt, false, hold);
    return act;
  };
  bool quiet = idle_for(239.0).empty() && w.line.empty();
  idle_for(1.05);
  bool warned = w.line.rfind("No input for 4:00", 0) == 0 && w.line.find("1 minute") != std::string::npos;
  std::string warn_text = w.line;
  idle_for(40.0);
  bool counting = w.line.rfind("No input: the auto-player takes over in 20 s", 0) == 0;
  std::string count_text = w.line;
  idle_for(10.0);
  bool counted = w.line.rfind("No input: the auto-player takes over in 10 s", 0) == 0;
  bool cancelled = w.frame(g, dt, true, false).empty() && w.line.empty() && w.idle == 0 && !g.ai;
  check(Watch::limit(g) == 300 && quiet && warned && counting && counted && cancelled,
        "idle takeover: nothing shown for 4 minutes; at 4:00 the warning (" + warn_text + "); the last 20 s count down (" + count_text + "); any input clears it and starts again");
  bool not_yet = idle_for(299.0).empty() && !g.ai;
  std::string act = idle_for(2.0);
  if (act == "take") g.set_ai(true); // what the game worker does with it (set_ai, the mouse freed)
  w.frame(g, dt, false, false);
  bool shown = w.line.rfind("(Took over after no input", 0) == 0 && w.line.find("Goal: ") != std::string::npos && w.line.find("Plan: ") != std::string::npos;
  std::string took_line = w.line;
  bool stays = idle_for(30.0).empty() && g.ai; // the auto-player keeps playing until there is input
  act = w.frame(g, dt, true, false);
  if (act == "give") g.set_ai(false);
  check(not_yet && w.took == false && act == "give" && !g.ai && shown && stays,
        "after 5 minutes with no input the auto-player takes over and shows its goal and plan (" + took_line + "); the next input gives control back");
  // a hand-over by + is not a takeover: input does not take it back
  g.set_ai(true);
  bool kept = w.frame(g, dt, true, false).empty() && g.ai;
  g.set_ai(false);
  std::string held;
  g.pause_on = true;
  held += idle_for(400.0) + w.line;
  g.pause_on = false, g.box->open = true; // the bag (a menu)
  held += idle_for(400.0) + w.line;
  g.box->open = false, g.state = "title";
  held += idle_for(400.0) + w.line;
  g.state = "play";
  held += idle_for(400.0, true) + w.line; // the shell's hold: the editor (F2) or a prompt loading
  bool fresh = idle_for(239.0).empty() && w.line.empty(); // each of those started the count again
  check(kept && held.empty() && fresh, "no takeover, warning or count while paused, in the bag, on the title screen, in the editor or while a prompt loads; + hand-overs are not taken back by input");
  g.rec["idle_takeover_s"] = 90; // the record's own limit
  w.frame(g, dt, true, false);
  bool early = idle_for(29.9).empty() && w.line.empty();
  idle_for(0.2);
  bool warn90 = w.line.rfind("No input for 0:30", 0) == 0;
  act = idle_for(61.0);
  check(Watch::limit(g) == 90 && early && warn90 && act == "take", "a game's record sets its own limit (\"idle_takeover_s\": 90 warns at 0:30 and takes over at 1:30)");
  g.free_all();

  // a working auto-player on a fresh world: its goal and plan follow what it does; it is never flagged
  auto run2 = game(rec, false);
  Game& g2 = run2->g;
  ticks(g2, 3);
  Watch w2;
  std::set<std::string> lines;
  bool all_ok = true, flagged = false, chop = false;
  for (int i = 0; i < 60 * 60; i++) {
    step(g2);
    flagged |= w2.frame(g2, dt * 6, false, false) == "stalled";
    if (i % 30 == 0) {
      all_ok &= w2.line.rfind("Goal: ", 0) == 0 && w2.line.find(". Plan: ") != std::string::npos && w2.line.size() > 20;
      lines.insert(w2.line), chop |= g2.box->bot.task == "chop" && w2.line.find("chop a tree") != std::string::npos;
    }
  }
  check(all_ok && lines.size() >= 5 && chop, fmt("the block sandbox's goal and plan are always shown and change with its jobs (%zu different lines in a minute, e.g. %s)", lines.size(), lines.begin()->c_str()));
  check(!flagged && g2.stuck_waits == 0, "a working auto-player is never flagged for no progress (a minute of play counted as six)");
  g2.free_all();

  // walled in deepstone with nothing in its bag: flagged once, with a note naming the goal, the plan, where and what
  json r3 = rec;
  r3["sandbox"]["day"] = 1e9, r3["sandbox"]["day_start"] = 0.25; // daytime stands still
  auto run3 = game(r3, false);
  Game& g3 = run3->g;
  Sandbox& b3 = *g3.box;
  ticks(g3, 3);
  b3.mobs._spawn_t = 1e9, b3.mobs.live.clear();
  for (auto& sl : b3.inv) sl = {};
  glm::ivec3 f = b3.feet();
  for (int dx = -1; dx <= 1; dx++)
    for (int dz = -1; dz <= 1; dz++)
      for (int dy = -1; dy <= 2; dy++) b3.vox.set_block(f + glm::ivec3(dx, dy, dz), dx || dz || dy < 0 || dy > 1 ? b3.vox.ids["deepstone"] : 0);
  g3.player.position = glm::vec3(f) + glm::vec3(0.5f, 0, 0.5f);
  Watch w3;
  int flags = 0;
  double at = -1;
  for (int i = 0; i < 60 * 60; i++) {
    step(g3);
    if (w3.frame(g3, dt * 6, false, false) == "stalled") flags++, at = at < 0 ? (i + 1) * dt * 6 : at;
  }
  std::string note = Watch::note(g3, "test prompt");
  json j = read_json(note);
  std::string text = j.is_object() ? j.value("text", "") : "";
  bool named = text.find("Goal: ") != std::string::npos && text.find("Plan: ") != std::string::npos && text.find(" At ") != std::string::npos && text.find("Doing: ") != std::string::npos;
  check(flags == 1 && at >= 300 && at < 310 && note.find("notes") != std::string::npos && note.find(std::string(ORE_ROOT) + "/notes") == std::string::npos && j.value("area", "") == "game" && named,
        fmt("a walled-in auto-player is flagged once after 5 minutes without progress (%d flag at %.0f s); its note in the scratch notes/open names the goal, plan, place and job: %s", flags, at, text.c_str()));
  std::error_code ec;
  std::filesystem::remove(note, ec);
  g3.free_all();
}

void sandbox_checks() {
  json rec = record("minecraft"); // sandbox_test.gd: Lib.read(PROMPTS).game.minecraft
  json climb = rec;
  climb["mechanic_overlays"] = json::array();
  for (const auto& o : rec.value("mechanic_overlays", json::array()))
    if (o.value("id", "") == "ladder-climb") climb["mechanic_overlays"].push_back(o);
  rec.erase("mechanic_overlays");
  std::string was = SandboxWorld::SAVE_DIR;
  std::map<std::string, std::string> real; // the real library files, read only (this run works on a scratch copy)
  for (const char* f : {"prompts.json", "requests.json"}) real[f] = read_text(res_path("res://library/" + std::string(f)));
  SandboxWorld::SAVE_DIR = ""; // no saving (the save checks turn it on beside the scratch library)
  check(getenv("SDL_AUDIO_DRIVER") && !strcmp(getenv("SDL_AUDIO_DRIVER"), "dummy"), "the Master bus is muted for the whole run (automated runs make no sound) [Ore: SDL's dummy driver]");
  stream_sandbox(rec);
  by_hand(record("endless block world to mine, craft and build in"));
  survival(rec);
  bed_and_armour(rec);
  building(climb);
  saving(rec);
  stage4(rec);
  darkness(rec);
  grid(rec);
  hand(rec);
  water_shapes(rec);
  bed(rec);
  icons(rec);
  mouse(rec);
  rebuild(rec);
  editor_blocks(rec);
  takeover(rec);
  creature_checks(rec); // below: creatures, night, overrides, the owner's, abilities, realms, the bow, the auto-player
  for (auto& [f, text] : real) check(!text.empty() && read_text(res_path("res://library/" + std::string(f))) == text, "the real res://library/" + f + " is unchanged");
  SandboxWorld::SAVE_DIR = was;
}

// ---------- --sim box_play <script.json> <out.json>: engine/tools/stage4b1_play.py's scripted play (the same inputs
// per physics tick as engine/tools/godot_sandbox_play.gd gives Godot) and the feel numbers, measured the same way ----------
static const std::map<std::string, int> HELD{{"W", SDL_SCANCODE_W}, {"A", SDL_SCANCODE_A}, {"S", SDL_SCANCODE_S}, {"D", SDL_SCANCODE_D}, {"SPACE", SDL_SCANCODE_SPACE}};
static std::string slot_text(const Slot& s) { return s.empty() ? "" : s.item + ":" + std::to_string(s.n) + (s.wear ? ":" + std::to_string(*s.wear) : ""); }
static json state_of(Game& g, const std::string& name, int frame) {
  Sandbox& b = *g.box;
  json inv = json::array(), grid = json::array();
  for (int i = 0; i < Sandbox::SLOTS; i++)
    if (!b.inv[i].empty()) inv.push_back(std::to_string(i) + "=" + slot_text(b.inv[i]));
  for (auto& s : b.bench.grid) grid.push_back(slot_text(s));
  std::vector<std::string> e;
  for (auto& [c, cs] : b.vox.edits)
    for (auto& [idx, id] : cs)
      e.push_back(std::to_string(c.first * 16 + idx % 16) + "," + std::to_string(idx / 256) + "," + std::to_string(c.second * 16 + idx / 16 % 16) + "=" + b.defs[id]["name"].get<std::string>());
  std::sort(e.begin(), e.end());
  glm::vec3 p = g.player.position;
  return {{"step", name}, {"frame", frame}, {"inv", inv}, {"hand", slot_text(b.bench.hand)}, {"grid", grid}, {"sel", b.sel}, {"open", b.open}, {"hp", b.life.hp},
          {"hunger", b.life.hunger}, {"pos", {p.x, p.y, p.z}}, {"vel", {b.vel.x, b.vel.y, b.vel.z}}, {"floor", b.on_floor}, {"dead", b.life.dead}, {"deaths", b.life.deaths},
          {"pile", b.life.pile ? (int)b.life.pile->slots.size() : 0}, {"xp", b.life.xp}, {"edits", e}};
}
static int slot_index(const std::vector<Slot>& v, const json& w) {
  if (w.is_number()) return w.get<int>();
  for (int i = 0; i < (int)v.size(); i++)
    if (w.get<std::string>().empty() ? v[i].empty() : v[i].item == w.get<std::string>()) return i;
  return -1;
}
static int key_code(const std::string& k) { return k == "ESCAPE" ? KEY_ESCAPE : (int)k[0]; } // "E", "1".."9": Godot's key codes are their characters

static json feel(const json& rec) {
  json res;
  auto run = game(rec);
  Game& g = run->g;
  Sandbox& b = *g.box;
  b.mobs._spawn_t = 1e9, b.mobs.live.clear(); // godot_sandbox_play.gd: no creatures
  glm::ivec3 f = clear(g);
  auto put = [&](glm::vec3 at) { g.player.position = at, b.vel = glm::vec3(0); ticks(g, 0.5f); };
  put(glm::vec3(f) + glm::vec3(-2.5f, 0, 0.5f)); // walk: W held 1.5 s east along the strip
  g.yaw = -PI / 2, g.pitch = 0;
  g_keys[SDL_SCANCODE_W] = 1;
  float top = 0;
  int full = -1;
  for (int i = 0; i < 90; i++) {
    step(g);
    float sp = glm::length(glm::vec2(b.vel.x, b.vel.z));
    if (full < 0 && sp >= 4.3f * 0.999f) full = i + 1;
    top = std::max(top, sp);
  }
  g_keys[SDL_SCANCODE_W] = 0;
  res["walk_speed"] = top, res["walk_full_speed_s"] = full / 60.0;
  put(glm::vec3(f) + glm::vec3(0.5f, 0, 0.5f)); // jump from standing: SPACE one tick
  float y0 = g.player.position.y, high = 0;
  int air = 0;
  g_keys[SDL_SCANCODE_SPACE] = 1;
  step(g);
  g_keys[SDL_SCANCODE_SPACE] = 0;
  for (int i = 0; i < 90 && !b.on_floor; i++) step(g), high = std::max(high, g.player.position.y - y0), air = i + 2;
  res["jump_height"] = high, res["jump_air_s"] = air / 60.0;
  for (int y = 0; y < 4; y++) // reach: a stone wall at x f.x + 8, looked at level from further and further off
    for (int z = -1; z < 2; z++) b.vox.set_block(f + glm::ivec3(8, y, z), b.vox.ids["stone"]);
  float reach = 0;
  for (int k = 0; k <= 300; k++) {
    float d = 3.0f + k * 0.01f;
    g.player.position = glm::vec3(f.x + 8 - d, (float)f.y, f.z + 0.5f), g.yaw = -PI / 2, g.pitch = 0;
    if (b.look().id >= 0) reach = d;
  }
  res["reach_m"] = reach;
  for (int y = 0; y < 4; y++)
    for (int z = -1; z < 2; z++) b.vox.set_block(f + glm::ivec3(8, y, z), 0);
  json breaks = json::object(); // break times: the block 2 m ahead at eye height, the mine button held
  for (auto [block, tool] : std::vector<std::pair<std::string, std::string>>{{"dirt", ""}, {"stone", "wood_pick"}, {"log", "wood_axe"}, {"stone", ""}, {"grass", ""}}) {
    for (auto& s : b.inv) s = {};
    b.select(0);
    if (!tool.empty()) hold(b, tool);
    put(glm::vec3(f) + glm::vec3(0.5f, 0, 0.5f));
    glm::ivec3 cell = f + glm::ivec3(0, 1, -2);
    b.vox.set_block(cell, b.vox.ids[block]);
    g.yaw = 0, g.pitch = 0;
    click(g, 1, true);
    int n = 0;
    while (b.vox.get_block(cell) == b.vox.ids[block] && n < 900) step(g), n++;
    click(g, 1, false);
    ticks(g, 0.7f);
    std::string drop = block == "stone" ? "cobble" : block == "grass" ? "dirt" : block;
    breaks[block + (tool.empty() ? " by hand" : " with " + tool)] = {{"s", n / 60.0}, {"mine_time", b.mine_time(b.vox.ids[block], tool)}, {"drop", b.count(drop)}};
    b.vox.set_block(cell, 0);
  }
  res["break"] = breaks;
  json falls = json::array(); // fall damage: dropped from h blocks over the floor at full health
  for (int h = 1; h <= 14; h++) {
    put(glm::vec3(f) + glm::vec3(0.5f, 0, 0.5f));
    b.life.hp = 20, b.life._heal_t = 0, b.life.hunger = 20;
    g.player.position = glm::vec3(f) + glm::vec3(0.5f, (float)h, 0.5f), b.vel = glm::vec3(0);
    for (int i = 0; i < 240; i++) {
      step(g);
      if (b.on_floor) break;
    }
    falls.push_back({{"h", h}, {"damage", 20 - b.life.hp}});
    ticks(g, 3.5f); // a fatal one wakes up again
  }
  res["fall"] = falls;
  g.free_all();
  return res;
}

// --sim box_save write|read <dir> <out.json>: save compatibility with Godot (godot_sandbox_play.gd save): write puts
// the same edits, bag, chest, armour, place, health, hunger, experience and time into a fresh game and saves it into
// <dir>; read opens a game from <dir>. Both dump what the game then holds.
int box_save(const std::string& mode, const std::string& dir, const std::string& out) {
  json rec = record("minecraft");
  SandboxWorld::SAVE_DIR = dir;
  if (mode == "write") remove_saves(rec);
  auto run = game(rec);
  Game& g = run->g;
  Sandbox& b = *g.box;
  b.mobs._spawn_t = 1e9, b.mobs.live.clear(); // godot_sandbox_play.gd: no creatures
  glm::ivec3 f(0, b.vox.surface(0, 0) + 1, 0); // over the record's start column (0, 0), wherever the save put the player
  if (mode == "write") {
    b.vox.set_block(f + glm::ivec3(2, 0, -2), b.vox.ids["glass"]);
    b.vox.set_block(f + glm::ivec3(2, -1, -3), 0);
    b.vox.set_block(f + glm::ivec3(-1, 0, 1), b.vox.ids["chest"]);
    b.world.chest(f + glm::ivec3(-1, 0, 1))[4] = {"bread", 3};
    b.add("iron_sword", 1), b.add("dirt", 30);
    b.inv[20] = {"stone_pick", 1, 17};
    b.armour = {"iron_armour", 1, 200};
    g.player.position = glm::vec3(f) + glm::vec3(3.5f, 0, -1.5f), b.last_pos = g.player.position;
    g.yaw = 1.0f, g.pitch = -0.3f;
    b.life.hp = 13, b.life.hunger = 15.5f, b.life.xp = 21, b.day = 0.4f;
    if (!b.world.save()) fprintf(stderr, "not saved\n");
  }
  json s = state_of(g, mode, 0);
  auto c = b.world.chests.find(f + glm::ivec3(-1, 0, 1));
  s["chest"] = c == b.world.chests.end() ? "" : slot_text(c->second[4]);
  s["armour"] = slot_text(b.armour), s["look"] = {g.yaw, g.pitch}, s["day"] = b.day;
  std::ofstream(out) << s.dump(1);
  g.free_all();
  return 0;
}

int box_play(const std::string& script, const std::string& out) {
  json sc = json::parse(read_text(script));
  json rec = record("minecraft");
  SandboxWorld::SAVE_DIR = "";
  auto run = game(rec);
  Game& g = run->g;
  Sandbox& b = *g.box;
  b.mobs._spawn_t = 1e9, b.mobs.live.clear(); // godot_sandbox_play.gd: no creatures
  for (auto& it : sc["give"]) b.add(it[0], it[1].get<int>());
  json steps = json::array();
  bool lmb = false, rmb = false;
  int frame = 0;
  for (auto& s : sc["steps"]) {
    if (s.contains("look")) g.yaw = s["look"][0], g.pitch = s["look"][1];
    if (s.contains("lift")) g.player.position.y += s["lift"].get<float>(), b.vel = glm::vec3(0);
    if (s.contains("key")) key(g, key_code(s["key"]));
    if (s.contains("select"))
      if (int i = find(b, s["select"]); i >= 0 && i < 9) key(g, '1' + i);
    for (auto& c : s.value("clicks", json::array())) {
      std::vector<Slot>& slots = c[0] == "bag" ? b.inv : b.bench.grid;
      if (int i = slot_index(slots, c[1]); i >= 0) b.bench.click(c[0], slots, i, c[2], c[3]);
    }
    if (s.contains("take")) b.bench.take(s["take"].get<bool>());
    std::set<std::string> held;
    for (auto& h : s.value("hold", json::array())) held.insert(h.get<std::string>());
    for (auto& [k, code] : HELD) g_keys[code] = (uint8_t)held.count(k);
    if (held.count("LMB") != (size_t)lmb) lmb = !lmb, click(g, 1, lmb);
    if (held.count("RMB") != (size_t)rmb) rmb = !rmb, click(g, 2, rmb);
    for (int i = 0; i < s.value("frames", 1); i++) step(g), frame++;
    steps.push_back(state_of(g, s["name"], frame));
  }
  for (auto& k : g_keys) k = 0;
  g.free_all();
  json res = {{"steps", steps}, {"feel", feel(rec)}};
  std::ofstream(out) << res.dump(1);
  printf("%zu steps, feel %s\n", steps.size(), res["feel"].dump().c_str());
  return 0;
}

// ======================================================================================================================
// Stage 4b-2: tests/sandbox_test.gd's creature, night, override, owner, ability, realm, bow and auto-player groups and
// tests/sandbox_bot_test.gd, each check under the Godot check's own words.
// ======================================================================================================================
static std::vector<std::unique_ptr<Kind>> g_kept_kinds; // per-creature kind copies (Godot: c.k = c.k.duplicate())
static Json& own_kind(const MobP& c) {
  g_kept_kinds.push_back(std::make_unique<Kind>(*c->kind));
  c->kind = g_kept_kinds.back().get();
  return c->kind->k;
}
// Ticks with a creature held in place (and still) in front of the player.
static void pinned(Game& g, const MobP& c, glm::vec3 at, float seconds) {
  for (int i = 0, n = (int)lroundf(seconds * 60); i < n; i++) c->p = at, c->v = glm::vec3(0), step(g);
}
// A throwaway test creature: the dusk walker's traits with only the given ones (never in creatures.json).
static void test_kind(Mobs& mobs, const std::string& name, const Json& extra) {
  Json k = mobs.kinds["zombie"]->k;
  for (const char* key : {"burns_in_daylight", "drops", "xp"}) k.erase(key);
  for (auto& [key, v] : extra.items()) k[key] = v;
  if (!mobs.kinds.count(name)) mobs.order.push_back(name);
  mobs.kinds[name] = std::make_unique<Kind>(Kind{name, k});
}
static std::string kb(const Mobs& m, const char* n) { return json_get(m.kinds.at(n)->k, "behaviour", "").get<std::string>(); }
static bool kflag(const Mobs& m, const char* n, const char* t) { const Json& k = m.kinds.at(n)->k; return k.contains(t) && k[t].is_boolean() && k[t].get<bool>(); }
static float kfl(const MobP& c, const char* t) { return json_get(c->k(), t, 0.0).get<float>(); }
static bool has_mob(const Mobs& m, const MobP& c) { return std::count(m.live.begin(), m.live.end(), c) > 0; }
static int node_named(const Model* m, const std::string& name) {
  for (size_t i = 0; m && i < m->nodes.size(); i++)
    if (m->nodes[i].name == name) return (int)i;
  return -1;
}
static float rot_x(const Motion& a, int n) { // a part's rotation.x (only turned about x by the motion)
  auto it = a.local.find(n);
  return it == a.local.end() ? 0.0f : atan2f(it->second[1][2], it->second[1][1]);
}

// ---------- creatures: spawning, moving, fighting, drops ----------
static void creatures(const json& rec) {
  auto run = game(rec);
  Game& g = run->g;
  Sandbox& box = *g.box;
  Mobs& mobs = box.mobs;
  Voxel& vox = box.vox;
  glm::ivec3 f = clear(g);
  check(mobs.kinds.count("goat") && mobs.kinds.count("boar") && json_get(mobs.kinds["goat"]->k, "path", "").get<std::string>().ends_with("goat.glb"),
        "the creature traits come from game/sandbox/creatures.json, the models from the index");
  box.day = 0.25;
  mobs._names = {"goat", "boar"}; // the day animals only: this checks where they appear
  ticks(g, 30);
  int passive = mobs.count("passive");
  bool grounded = true;
  for (auto& c : mobs.live)
    if (json_get(c->k(), "behaviour", "") == "passive")
      grounded = grounded && !box.hits_box(c->p, kfl(c, "r"), kfl(c, "h")) && (vox.solid({(int)floorf(c->p.x), (int)floorf(c->p.y) - 1, (int)floorf(c->p.z)}) || c->v.y != 0);
  check(passive > 0 && passive <= Mobs::PASSIVE_CAP && grounded, fmt("in daylight passive animals appear round the player (%d), each standing on the ground, never in it", passive));
  mobs.live.clear();
  box.day = 0.75;
  ticks(g, 20);
  check(mobs.count("passive") == 0, "at night no passive animals appear");
  box.day = 0.25;
  MobP goat = mobs.spawn("goat", glm::vec3(f) + glm::vec3(0.5f, 0, 1.5f)); // moving: a one-block step is climbed, a deep drop is refused
  for (int x = 3; x < 8; x++) vox.set_block(f + glm::ivec3(x, 0, 1), vox.ids["dirt"]);
  goat->dir = glm::vec3(1, 0, 0), goat->t = 99.0;
  ticks(g, 3);
  bool climbed = goat->p.y > f.y + 0.95f && goat->p.x > f.x + 3.0f;
  glm::ivec3 pit = f + glm::ivec3(8, -1, -3);
  for (int dy = 0; dy < 6; dy++) vox.set_block(pit + glm::ivec3(0, -dy, 0), 0);
  check(climbed && mobs._cliff(glm::vec3(pit) + glm::vec3(0.5f, 1, 0.5f)) && !mobs._cliff(glm::vec3(f) + glm::vec3(0.5f, 0, 0.5f)),
        fmt("a creature hops up a one-block step (now at %.1f) and sees a 6-block drop as a cliff it will not walk into", goat->p.y));
  std::erase(mobs.live, goat);
  mobs._spawn_t = 1e9; // fighting: bare hand, then a sword; it runs when hit; meat when it falls
  mobs.live.clear();
  for (auto& s : box.inv) s = {};
  g.player.position = glm::vec3(f) + glm::vec3(0.5f, 0, 0.5f);
  ticks(g, 0.2f);
  glm::vec3 front = glm::vec3(f) + glm::vec3(0.5f, 0, -1.5f);
  goat = mobs.spawn("goat", front);
  goat->t = 99.0, goat->dir = glm::vec3(0);
  pinned(g, goat, front, 0.2f);
  aim(g, front + glm::vec3(0, kfl(goat, "h") * 0.5f, 0));
  double hp0 = goat->hp;
  click(g, 1, true);
  pinned(g, goat, front, 1.0f / 60);
  double hand = hp0 - goat->hp;
  bool fled = goat->mode == "flee";
  pinned(g, goat, front, 0.5f);
  click(g, 1, false);
  double swings = (hp0 - goat->hp) / std::max(hand, 0.001);
  ticks(g, 1);
  check(hand == 1.0 && swings == 2.0 && fled && glm::distance(goat->p, g.player.position) > 3.0f,
        fmt("the mine button hits a creature under the crosshair (bare hand 1, a swing every 0.45 s: %.0f in 0.5 s held) and a passive one runs off", swings));
  goat->mode = "wander", goat->dir = glm::vec3(0), goat->t = 99.0, goat->hp = 8.0;
  hold(box, "wood_sword");
  pinned(g, goat, front, 0.1f);
  click(g, 1, true);
  pinned(g, goat, front, 1.0f / 60);
  double sword = 8.0 - goat->hp;
  pinned(g, goat, front, 0.5f);
  click(g, 1, false);
  ticks(g, 1);
  int killed = json_get(box.stats["killed"], "goat", 0).get<int>();
  check(sword == 4.0 && goat->mode == "dead" && box.count("raw_meat") >= 1 && killed == 1 && box.inv[box.sel].wear.value_or(0) == 58,
        fmt("a wood sword hits for 4: two hits fell a goat, it drops %d raw meat, and the sword wore by 2", box.count("raw_meat")));
  ticks(g, 1);
  check(!has_mob(mobs, goat), "a fallen creature is gone a moment later");
  g.free_all();
}

// ---------- night: hostile, neutral and ranged creatures, light, the sun, taming ----------
static void night(const json& rec) {
  auto run = game(rec);
  Game& g = run->g;
  Sandbox& box = *g.box;
  Mobs& mobs = box.mobs;
  std::erase_if(mobs._names, [](const std::string& n) { return n == "boomer" || n == "tallerman"; }); // the owner's own creatures: owner_bits
  Voxel& vox = box.vox;
  Survival& life = box.life;
  glm::ivec3 f = clear(g);
  check(kb(mobs, "zombie") == "hostile" && kflag(mobs, "zombie", "burns_in_daylight") && kb(mobs, "skeleton_warrior") == "ranged" && kb(mobs, "slime") == "neutral" &&
            kflag(mobs, "wolf", "tameable") && json_get(mobs.kinds["wolf"]->k, "tame_food", "") == "raw_meat" && !kflag(mobs, "goat", "tameable") && kb(mobs, "giant_beetle") == "hostile",
        "each creature's traits default from creatures.json (dusk walker hostile and burns, bone archer ranged, bog slime neutral, wolf tameable with meat, goat not)");
  life.hp = 9999; // the spawn checks are about where creatures appear, not about surviving them
  box.day = 0.75;
  ticks(g, 30);
  int night_n = mobs.count("night");
  bool kinds_ok = std::all_of(mobs.live.begin(), mobs.live.end(), [](const MobP& c) { return json_get(c->k(), "spawn", "") == "night" || json_get(c->k(), "behaviour", "") != "hostile"; });
  check(night_n > 0 && kinds_ok, fmt("at night hostile creatures appear in the dark (%d)", night_n));
  mobs.live.clear();
  std::vector<glm::ivec3> fake;
  for (int x = -40; x < 41; x += 7)
    for (int z = -40; z < 41; z += 7) {
      glm::ivec3 at(f.x + x, vox.surface(f.x + x, f.z + z) + 1, f.z + z); // a torch on the ground every 7 m
      if (!vox.lights.count(at)) vox.lights[at] = vox.ids["torch"], fake.push_back(at);
    }
  ticks(g, 30);
  int lit_n = mobs.count("night");
  for (auto& at : fake) vox.lights.erase(at);
  box.day = 0.25;
  ticks(g, 20);
  int in_light = 0;
  for (auto& c : mobs.live) in_light += json_get(c->k(), "spawn", "day") == "night" && mobs.light_level(glm::ivec3(glm::floor(c->p))) > 0;
  check(lit_n == 0 && in_light == 0, fmt("torches everywhere keep night creatures away (%d appeared); by day none appear in any light (%d; dark caves may have some)", lit_n, in_light));
  mobs.live.clear();
  mobs._spawn_t = 1e9;
  MobP open = mobs.spawn("zombie", glm::vec3(f) + glm::vec3(12.5f, 0, -2.5f)); // the sun
  pinned(g, open, open->p, 3);
  double burned = 16.0 - open->hp;
  MobP roofed = mobs.spawn("zombie", glm::vec3(f) + glm::vec3(14.5f, 0, 1.5f));
  vox.set_block(f + glm::ivec3(14, 2, 1), vox.ids["cobble"]);
  pinned(g, roofed, roofed->p, 3);
  check(burned >= 4.0 && open->glow_made && roofed->hp == 16.0, fmt("a dusk walker smoulders under the open sky by day (-%.0f in 3 s, glowing); under a roof it does not", burned));
  mobs.live.clear();
  box.day = 0.75; // a hostile comes and hits; armour takes some of it
  life.hp = 20;
  g.player.position = glm::vec3(f) + glm::vec3(0.5f, 0, 0.5f);
  MobP walker = mobs.spawn("zombie", glm::vec3(f) + glm::vec3(7.5f, 0, 0.5f));
  for (int t = 0; life.hp == 20 && t < 600; t++) step(g);
  int bare = 20 - life.hp;
  box.armour = {"iron_armour", 1, 240};
  life.hp = 20;
  for (int t = 0; life.hp == 20 && t < 600; t++) step(g);
  check(bare == 4 && 20 - life.hp == 2 && box.armour.wear == 239, fmt("a dusk walker walks up and hits for %d; in iron armour (12 points) the same hit takes %d and the suit wears", bare, 20 - life.hp));
  box.armour = {};
  mobs.hurt(walker, 99, g.player.position);
  ticks(g, 1.5f);
  life.hp = 20; // neutral: leaves you alone until hit
  MobP wolf = mobs.spawn("wolf", g.player.position + glm::vec3(2, 0, 0));
  ticks(g, 3);
  bool calm = life.hp == 20;
  mobs.hurt(wolf, 1, g.player.position);
  ticks(g, 3);
  check(calm && life.hp < 20 && mobs.hostile(*wolf), "a wolf (neutral) leaves the player alone, and turns on them when hit");
  mobs.live.clear();
  mobs._spawn_t = 1e9; // ranged: keeps its distance and shoots visible bolts
  life.hp = 20;
  g.player.position = glm::vec3(f) + glm::vec3(0.5f, 0, 0.5f);
  MobP archer = mobs.spawn("skeleton_warrior", glm::vec3(f) + glm::vec3(12.5f, 0, 0.5f));
  float closest = 99;
  size_t bolts_seen = 0;
  for (int i = 0; i < 480; i++) {
    step(g);
    closest = std::min(closest, glm::distance(archer->p, g.player.position));
    bolts_seen = std::max(bolts_seen, mobs.bolts.size());
    g.player.position = glm::vec3(f) + glm::vec3(0.5f, 0, 0.5f); // the player stands still
  }
  check(bolts_seen > 0 && life.hp < 20 && closest > 4.5f, fmt("a bone archer keeps %.1f m or more away and shoots bolts you can see (%zu in the air at once); they hurt", closest, bolts_seen));
  box.vel = glm::vec3(0), box._fall = 0;
  life.hp = 20;
  int sticks = box.count("stick");
  mobs.hurt(archer, 99, g.player.position);
  ticks(g, 1);
  check(box.count("stick") - sticks >= 1, "it drops sticks when it falls");
  mobs.live.clear();
  life.hp = 20; // taming: feed a wolf its meat three times; it follows and fights for you
  box.day = 0.25;
  for (auto& s : box.inv) s = {};
  glm::vec3 front = glm::vec3(f) + glm::vec3(0.5f, 0, -1.5f);
  wolf = mobs.spawn("wolf", front);
  MobP goat = mobs.spawn("goat", glm::vec3(f) + glm::vec3(3.5f, 0, 0.5f));
  box.select(0);
  hold(box, "raw_meat");
  box.add("raw_meat", 2);
  pinned(g, wolf, front, 0.1f);
  aim(g, front + glm::vec3(0, kfl(wolf, "h") * 0.5f, 0));
  for (int i = 0; i < 3; i++) click(g, 2, true), pinned(g, wolf, front, 0.1f), click(g, 2, false);
  bool tamed = wolf->tame && box.count("raw_meat") == 0 && box.stats["tamed"].get<int>() == 1;
  hold(box, "fruit");
  pinned(g, goat, goat->p, 0.1f);
  aim(g, goat->p + glm::vec3(0, 0.5f, 0));
  click(g, 2, true);
  ticks(g, 0.05f);
  click(g, 2, false);
  check(tamed && !goat->tame && box.count("fruit") == 1, "three pieces of meat tame the wolf; a goat will not take fruit (not tameable by default)");
  g.player.position = glm::vec3(f) + glm::vec3(12.5f, 0, 0.5f);
  ticks(g, 4);
  float follows = glm::distance(wolf->p, g.player.position);
  MobP foe = mobs.spawn("zombie", g.player.position + glm::vec3(0, 0, -4));
  box.day = 0.75;
  ticks(g, 5);
  check(follows < 4.5f && foe->hp < 16.0, fmt("the tamed wolf follows (%.1f m behind) and fights a dusk walker that comes for the player (its health %.0f)", follows, foe->hp));
  g.free_all();
}

// ---------- the record's one-setting override of every creature's traits ----------
static void override_(const json& rec) {
  json r = rec;
  r["sandbox"]["creatures"] = {{"tameable", "all"}, {"zombie", {{"health", 40.0}, {"behaviour", "flying"}, {"speed", "fast"}}}};
  {
    auto run = game(r);
    Mobs& m = run->g.box->mobs;
    bool all = true;
    for (auto& [n, k] : m.kinds) all = all && kflag(m, n.c_str(), "tameable");
    const Json& z = m.kinds["zombie"]->k;
    check(all && z["health"].get<double>() == 40.0 && z["behaviour"] == "hostile" && z["speed"].get<double>() == 1.5,
          "\"tameable\": \"all\" makes every creature tameable; a per-creature value is taken only when it is a known trait of the right kind");
    run->g.free_all();
  }
  r = rec;
  r["sandbox"]["creatures"] = {{"hostile", "none"}};
  auto run = game(r);
  Game& g = run->g;
  Mobs& mobs = g.box->mobs;
  g.box->life.hp = 9999;
  g.box->day = 0.75;
  ticks(g, 40);
  bool none = std::all_of(mobs.live.begin(), mobs.live.end(), [&](const MobP& c) { return !mobs.hostile(*c); });
  auto named = [&](const char* n) { return std::count(mobs._names.begin(), mobs._names.end(), n) > 0; };
  check(!named("zombie") && !named("skeleton_warrior") && kb(mobs, "wolf") == "passive" && none && g.box->life.hp == 9999,
        fmt("\"hostile\": \"none\" is a peaceful world: a night with nothing hostile (%zu creatures, none hurt the player)", mobs.live.size()));
  g.free_all();
}

// ---------- the owner's creatures (boomer, tallerman), drops with a chance, rotten meat ----------
static void owner_bits(const json& rec) {
  auto run = game(rec);
  Game& g = run->g;
  Sandbox& box = *g.box;
  Mobs& mobs = box.mobs;
  glm::ivec3 f = clear(g);
  mobs._spawn_t = 1e9, mobs.live.clear();
  box.day = 0.75;
  box.life.hp = 9999;
  bool items_ok = box.items.count("gun_powder") && box.items.count("rotten_meat") && Sandbox::nice("gun_powder") == "gunpowder" && box.items["rotten_meat"].food == 2;
  const Json& k = mobs.kinds["boomer"]->k;
  MobP c = mobs.spawn("boomer", glm::vec3(f) + glm::vec3(6.5f, 0, -1.5f));
  int head = c ? node_named(c->anim.model, "head") : -1, torso_box = -1, leg = c ? node_named(c->anim.model, "leg_l") : -1;
  for (size_t i = 0; c && i < c->anim.model->nodes.size(); i++)
    if (c->anim.model->nodes[i].name == "box" && c->anim.model->nodes[i].parent == node_named(c->anim.model, "torso")) torso_box = (int)i;
  bool model_ok = k["path"] == "builtin:blocky_human" && c && head >= 0;
  bool tint_ok = model_ok && torso_box >= 0 && glm::all(glm::lessThan(glm::abs(c->anim.model->nodes[torso_box].mat.tint - hex_colour("#3fae3f")), glm::vec3(1e-3f)));
  float leg0 = model_ok ? rot_x(c->anim, leg) : 0, swing = 0;
  glm::vec3 start = c->p;
  own_kind(c)["attacks"] = Json::array(); // walking is checked, not its blast
  for (int i = 0; i < 60; i++) {
    c->p.y = std::max(c->p.y, (float)f.y);
    step(g);
    if (model_ok) swing = std::max(swing, fabsf(rot_x(c->anim, leg) - leg0));
  }
  float walked = glm::length(glm::vec2(c->p.x - start.x, c->p.z - start.z));
  check(items_ok && model_ok && tint_ok && walked > 0.5f && swing > 0.1f && fabsf(k["h"].get<float>() - 1.8f) < 0.01f,
        fmt("the owner's boomer: built-in blocky_human (six boxes, 1.8 m), tinted #3fae3f, walks %.1f m with its legs swinging (%.2f rad); gunpowder and rotten meat (food 2) are items", walked, swing));
  mobs.live.clear();
  std::map<std::string, int> got{{"gun_powder", 0}, {"rotten_meat", 0}};
  for (const char* name : {"boomer", "zombie"}) {
    std::string it = std::string(name) == "boomer" ? "gun_powder" : "rotten_meat";
    for (int i = 0; i < 12 && box.count(it) == 0; i++) {
      MobP foe = mobs.spawn(name, glm::vec3(f) + glm::vec3(0.5f, 0, -1.5f));
      own_kind(foe)["attacks"] = Json::array();
      mobs.hurt(foe, 999, g.player.position);
      ticks(g, 1.5f);
    }
    got[it] = box.count(it);
  }
  Json tall = {{"scale", {1, 1.5, 1}}}, plain = Json::object();
  mobs._size(tall, Json{0.94, 1.8, 0.45}), mobs._size(plain, Json{0.94, 1.8, 0.45});
  check(fabs(tall["h"].get<double>() - plain["h"].get<double>() * 1.5) < 0.001 && fabs(tall["r"].get<double>() - plain["r"].get<double>()) < 0.001 && tall["scale3"][1].get<float>() == 1.5f &&
            tall["scale3"][0].get<float>() == 1.0f,
        fmt("scale [1, 1.5, 1]: 1.5 times as tall (%.2f m), the same width (r %.2f)", tall["h"].get<double>(), tall["r"].get<double>()));
  auto names = mobs._names; // the owner's tallerman: spawns at night in the dark
  mobs._names = {"tallerman"};
  box.day = 0.75;
  std::vector<MobP> made;
  for (int i = 0; i < 40; i++) {
    size_t before = mobs.live.size();
    mobs._try_spawn();
    made.insert(made.end(), mobs.live.begin() + before, mobs.live.end());
  }
  mobs._names = names;
  bool dark_ok = !made.empty() && std::all_of(made.begin(), made.end(), [&](const MobP& m) { return mobs.light_level(glm::ivec3(glm::floor(m->p))) == 0 && node_named(m->anim.model, "head") >= 0; });
  check(mobs.kinds.count("tallerman") && dark_ok, fmt("the owner's tallerman loads (blocky_human, its own tint and scale) and spawns at night in the dark (%zu in 40 tries)", made.size()));
  mobs.live.clear();
  Json parsed = mobs._drops("t", Json::array({Json::array({"stick", 1, 1, 0.0}), Json::array({"dirt", 2, 2, 1.0}), Json::array({"sand", 1, 3})}));
  mobs.rng = GodotRng(5);
  test_kind(mobs, "t_drops", {{"drops", parsed}});
  for (auto& s : box.inv) s = {};
  for (int i = 0; i < 6; i++) {
    MobP t = mobs.spawn("t_drops", glm::vec3(f) + glm::vec3(0.5f, 0, -1.5f));
    mobs.hurt(t, 999, g.player.position);
    ticks(g, 1.3f);
  }
  check(parsed[2][3].get<double>() == 1.0 && box.count("stick") == 0 && box.count("dirt") == 12 && box.count("sand") >= 6,
        fmt("a drop's optional chance: 0 never (sticks %d), 1 always (dirt %d of 12), no fourth value as before (sand %d, 1-3 each)", box.count("stick"), box.count("dirt"), box.count("sand")));
  for (auto& s : box.inv) s = {};
  hold(box, "rotten_meat");
  box.life.hunger = 10;
  box._rmb = true;
  ticks(g, 1.4f);
  box._rmb = false;
  check(got["gun_powder"] > 0 && got["rotten_meat"] > 0 && fabs(box.life.hunger - 12.0) < 0.2,
        fmt("a fallen boomer drops gunpowder (%d), a zombie rotten meat (%d); eating rotten meat gives 2 hunger (10 -> %.1f)", got["gun_powder"], got["rotten_meat"], box.life.hunger));
  g.free_all();
}

// ---------- the fleeceback (woolly): spawns by day on grass, four legs, wool and meat ----------
static void woolly(const json& rec) {
  auto run = game(rec);
  Game& g = run->g;
  Sandbox& box = *g.box;
  Mobs& mobs = box.mobs;
  Voxel& vox = box.vox;
  glm::ivec3 f = clear(g);
  mobs._spawn_t = 1e9, mobs.live.clear();
  box.day = 0.25;
  box.life.hp = 9999;
  const Json& k = mobs.kinds["woolly"]->k;
  auto names = mobs._names;
  mobs._names = {"woolly"};
  std::vector<MobP> made;
  for (int i = 0; i < 40; i++) {
    size_t before = mobs.live.size();
    mobs._try_spawn();
    made.insert(made.end(), mobs.live.begin() + before, mobs.live.end());
  }
  mobs._names = names;
  bool on_grass = !made.empty() && std::all_of(made.begin(), made.end(), [&](const MobP& m) { return vox.get_block({(int)floorf(m->p.x), (int)std::lround(m->p.y) - 1, (int)floorf(m->p.z)}) == vox.ids["grass"]; });
  mobs.live.clear();
  MobP w = mobs.spawn("woolly", glm::vec3(f) + glm::vec3(0.5f, 0, -1.5f));
  bool legs = w && node_named(w->anim.model, "leg_FL") >= 0 && w->moves;
  mobs.hurt(w, 999, g.player.position);
  ticks(g, 1.5f);
  check(k["path"].get<std::string>().ends_with("woolly.glb") && k["behaviour"] == "passive" && on_grass && legs && box.count("wool") >= 1 && box.count("raw_meat") >= 1,
        fmt("the fleeceback (woolly model, four legs that walk) spawns by day on grass (%zu in 40 tries) and drops wool (%d) and meat (%d)", made.size(), box.count("wool"), box.count("raw_meat")));
  g.free_all();
}

// ---------- the bow and the burst arrow; the auto-player with a bow ----------
static void bow(const json& rec) {
  auto run = game(rec);
  Game& g = run->g;
  Sandbox& box = *g.box;
  Voxel& vox = box.vox;
  Mobs& mobs = box.mobs;
  glm::ivec3 f = clear(g);
  mobs._spawn_t = 1e9, mobs.live.clear();
  box.day = 0.25;
  test_kind(mobs, "t_target", {{"health", 100}, {"behaviour", "passive"}, {"speed", 0.0}});
  for (auto& s : box.inv) s = {};
  hold(box, "bow");
  box.add("arrow", 3);
  g.player.position = glm::vec3(f) + glm::vec3(0.5f, 0, 0.5f);
  MobP t = mobs.spawn("t_target", glm::vec3(f) + glm::vec3(12.5f, 0, 0.5f));
  glm::vec3 at = t->p;
  aim(g, at + glm::vec3(0, 0.9f, 0));
  box._rmb = true;
  pinned(g, t, at, 1.1f);
  double drawn = box.bow.draw;
  bool pose = box.bow.draw > 0 && box.bow.pull() > 0; // hand_draw: drawn, the arm comes to x 0.1 (the middle)
  box._rmb = false;
  pinned(g, t, at, 1);
  check(drawn >= 0.99 && pose && t->hp <= 92.5 && box.count("arrow") == 2 && box.inv[box.sel].wear.value_or(0) == 119 && box.bow.flying.empty(),
        fmt("the bow: held 1 s it is fully drawn (the hand brings it to the middle), let go the arrow flies 12 m on its arc and hurts the creature (100 -> %.0f); one arrow (3 -> %d) and one use of the bow (%d left) are spent",
            t->hp, box.count("arrow"), box.inv[box.sel].wear.value_or(0)));
  box._rmb = true;
  pinned(g, t, at, 0.05f);
  box._rmb = false;
  pinned(g, t, at, 0.5f);
  bool tapped = box.count("arrow") == 2;
  glm::ivec3 ground = f + glm::ivec3(3, -1, 0);
  aim(g, glm::vec3(ground) + glm::vec3(0.5f, 0.98f, 0.5f));
  box._rmb = true;
  ticks(g, 0.5f);
  box._rmb = false;
  ticks(g, 1);
  check(tapped && box.bow.stuck.size() == 1 && vox.get_block(ground) == vox.ids["dirt"] && box.count("arrow") == 1, "a tap shoots nothing; an arrow into the ground sticks in it and the block stays");
  mobs.live.clear(); // a burst arrow: hurts every creature round where it lands, breaks nothing, never the player
  for (auto& s : box.inv) s = {};
  hold(box, "bow");
  box.add("burst_arrow", 1);
  box.life.hp = 20;
  std::vector<MobP> foes;
  for (glm::vec3 o : {glm::vec3(2.5f, 0, -1.5f), glm::vec3(3.5f, 0, 1.5f), glm::vec3(4.5f, 0, 0.5f)}) foes.push_back(mobs.spawn("t_target", glm::vec3(f) + o));
  ticks(g, 0.3f);
  auto solid = [](int id) { return id != 0; };
  int blocks_before = cells(vox, f + glm::ivec3(-1, -2, -4), f + glm::ivec3(7, 3, 2), solid);
  aim(g, glm::vec3(f) + glm::vec3(2.5f, 0, 0.5f));
  box._rmb = true;
  ticks(g, 1.05f);
  box._rmb = false;
  ticks(g, 0.5f);
  Json burst = recipe(box, "burst_arrow");
  bool hurt_all = std::all_of(foes.begin(), foes.end(), [](const MobP& o) { return o->hp <= 94.0; });
  std::string hps;
  for (auto& o : foes) hps += (hps.empty() ? "" : ", ") + std::to_string((int)o->hp);
  check(hurt_all && box.count("burst_arrow") == 0 && box.life.hp == 20 && cells(vox, f + glm::ivec3(-1, -2, -4), f + glm::ivec3(7, 3, 2), solid) == blocks_before && !burst.empty() &&
            burst["from"].contains("gun_powder"),
        fmt("a burst arrow (an arrow and gunpowder) landing 2 m off hurts all three creatures round it ([%s]), breaks no block, and not the player (health %d)", hps.c_str(), box.life.hp));
  g.free_all();
  auto run3 = game(rec, false); // the auto-player with a bow: arrows at the flyer it cannot reach, then on with its day
  Game& g3 = run3->g;
  Sandbox& b3 = *g3.box;
  b3.mobs._spawn_t = 1e9;
  ticks(g3, 3);
  b3.mobs.live.clear();
  for (auto& s : b3.inv) s = {};
  b3.add("bow", 1), b3.add("arrow", 8);
  b3.life.hp = 20;
  MobP dk = b3.mobs.spawn("dragon_red", g3.player.position + glm::vec3(7, 7, 0));
  Json& dkk = own_kind(dk);
  dkk["attacks"] = Json::array(), dkk["speed"] = 0.0;
  glm::vec3 dat = dk->p;
  double hp0 = dk->hp;
  b3.bot.epoch += 1; // as on a hand-back: it plans again from here
  bool fought = false;
  for (int i = 0; i < 12 * 60; i++) dk->p = dat, step(g3), fought = fought || b3.bot.task == "fight";
  int shots = json_get(b3.stats, "shot", 0).get<int>();
  b3.mobs.live.clear();
  ticks(g3, 30);
  check(fought && shots >= 4 && dk->hp < hp0 && g3.stuck_waits == 0 && b3.bot.task != "fight",
        fmt("the auto-player shoots arrows at a dragon on the wing (%d shots, health %.0f -> %.0f) and goes on with its day once it is gone (%s, 0 stuck: %d)", shots, hp0, dk->hp,
            b3.bot.task.c_str(), g3.stuck_waits));
  g3.free_all();
}

// ---------- the realms and the dragon ----------
static void realms(const json& rec) {
  auto run = game(rec);
  Game& g = run->g;
  Sandbox& box = *g.box;
  Voxel& vox = box.vox;
  Mobs& mobs = box.mobs;
  Survival& life = box.life;
  glm::ivec3 f = clear(g);
  mobs._spawn_t = 1e9, mobs.live.clear();
  glm::ivec3 b = f + glm::ivec3(0, 0, -3); // the kiln gateway: an arch of copper blocks round a 1 x 3 opening
  int copper = vox.ids["copper_block"];
  for (int y = 0; y < 3; y++) vox.set_block(b + glm::ivec3(-1, y, 0), copper), vox.set_block(b + glm::ivec3(1, y, 0), copper);
  vox.set_block(b + glm::ivec3(-1, 3, 0), copper), vox.set_block(b + glm::ivec3(0, 3, 0), copper);
  box.select(0);
  hold(box, "kiln_lamp");
  use_at(g, b + glm::ivec3(1, 1, 0), {0.5f, 0.5f, 0.98f});
  bool half = vox.get_block(b) == 0 && box.count("kiln_lamp") == 1; // no lintel's corner: not a whole gateway
  vox.set_block(b + glm::ivec3(1, 3, 0), copper);
  use_at(g, b + glm::ivec3(1, 1, 0), {0.5f, 0.5f, 0.98f});
  bool lit = vox.get_block(b) == vox.ids["kiln_veil"] && vox.get_block(b + UP * 2) == vox.ids["kiln_veil"] && box.count("kiln_lamp") == 0;
  check(half && lit, "an arch of copper blocks round a 1 x 3 opening wakes with a kiln lamp (not while a block is missing); the lamp is used up");
  box.add("iron_sword", 1);
  g.player.position = glm::vec3(b) + glm::vec3(0.5f, 0, 0.5f);
  ticks(g, 0.2f);
  glm::ivec3 m = box.realm.middle("kiln");
  bool inside = box.realm.here == "kiln" && glm::length(glm::vec2(g.player.position.x - m.x, g.player.position.z - m.z)) < 4 && box.count("iron_sword") == 1;
  ticks(g, 1);
  glm::ivec3 feet = box.feet();
  bool roofed = vox.solid({feet.x, 37, feet.z}) || vox.solid({feet.x, 34, feet.z});
  Chunk kc{m.x >> 4, (m.z + 40) >> 4};
  std::vector<uint8_t> d = vox.data.count(kc) ? vox.data[kc] : vox.generate(kc, {}).d;
  int lava = 0, ember = 0, home_ember = 0;
  for (uint8_t id : d) lava += id == vox.ids["melt"], ember += id == vox.ids["ember_ore"];
  for (uint8_t id : vox.generate({2, 2}, {}).d) home_ember += id == vox.ids["ember_ore"];
  check(inside && roofed && lava > 0 && ember > 0 && home_ember == 0 && box.daylight() < 0.5f,
        fmt("through the veil: the Kilnlands, a cavern under a rock ceiling with still lava (%d) and ember ore (%d, none at home), its own dim light; the bag comes along", lava, ember));
  box.day = 0.25;
  mobs._spawn_t = 0;
  ticks(g, 12);
  std::vector<std::string> kiln_ones;
  bool only = true;
  for (auto& c : mobs.live) {
    bool k = json_get(c->k(), "spawn", "") == "kiln";
    only = only && k;
    if (k) kiln_ones.push_back(c->name);
  }
  check(!kiln_ones.empty() && only, "only the Kilnlands' own creatures appear there, even by day ([" + join(kiln_ones, ", ") + "])");
  mobs._spawn_t = 1e9, mobs.live.clear();
  life.hp = 20;
  glm::ivec3 pool = box.feet() + glm::ivec3(1, 0, 0);
  vox.set_block(pool, vox.ids["melt"]);
  g.player.position = glm::vec3(pool) + glm::vec3(0.5f, 0, 0.5f);
  ticks(g, 1.3f);
  int burnt = 20 - life.hp;
  life.hp = 20;
  vox.set_block(pool, 0);
  glm::ivec3 gate = m + glm::ivec3(0, 0, -3);
  g.player.position = glm::vec3(gate) + glm::vec3(0.5f, 0, 0.5f);
  ticks(g, 2.5f);
  g.player.position = glm::vec3(gate) + glm::vec3(0.5f, 0, 0.5f);
  ticks(g, 0.2f);
  check(burnt >= 3 && box.realm.here == "" && glm::length(glm::vec2(g.player.position.x - b.x, g.player.position.z - b.z)) < 3,
        fmt("standing in lava burns (-%d in 1.3 s); the way home at the middle brings you back beside the gateway you came through", burnt));
  check(recipe(box, "steppe_sigil")["from"].contains("ember_shard"), "the steppe sigil is made with ember shards (only from the Kilnlands' ore)");
  glm::ivec3 pc = f + glm::ivec3(3, 0, -1); // the steppe gateway: a 3 x 3 plate of ember blocks, the sigil on it
  for (int z : {-1, 0, 1})
    for (int x : {-1, 0, 1}) vox.set_block(pc + glm::ivec3(x, -1, z), vox.ids["ember_block"]);
  g.player.position = glm::vec3(f) + glm::vec3(0.5f, 0, 0.5f);
  hold(box, "steppe_sigil");
  use_at(g, pc + glm::ivec3(0, -1, 1));
  check(vox.get_block(pc) == vox.ids["steppe_veil"] && vox.get_block(pc + UP) == vox.ids["steppe_veil"], "a 3 x 3 plate of ember blocks wakes with the sigil: a veil stands on its middle");
  box.add("iron_sword", 1);
  ticks(g, 2); // a gateway can be used again 2 s after the last trip
  g.player.position = glm::vec3(pc) + glm::vec3(0.5f, 0, 0.5f);
  ticks(g, 0.5f);
  std::vector<MobP> drake;
  for (auto& c : mobs.live)
    if (json_get(c->k(), "behaviour", "") == "dragon") drake.push_back(c);
  ticks(g, 0.1f);
  bool bar = !drake.empty() && drake[0]->mode != "dead" && glm::distance(drake[0]->p, g.player.position) < 40 && g.state == "play"; // hud.cpp draws the boss bar exactly then
  check(box.realm.here == "steppe" && drake.size() == 1 && drake[0]->p.y > box.feet().y + 6.0f && bar, "the Hollow Steppe: the ashwing circles high over the middle, its bar across the top");
  if (drake.empty()) return g.free_all();
  MobP ash = drake[0];
  double hp0 = ash->hp;
  mobs.hurt(ash, 10, g.player.position);
  double in_air = hp0 - ash->hp;
  glm::ivec3 bell(0), sm = box.realm.middle("steppe");
  for (int dz = -14; dz < 15; dz++)
    for (int dx = -14; dx < 15; dx++)
      for (int dy = -4; dy < 5; dy++)
        if (vox.get_block(sm + glm::ivec3(dx, dy, dz)) == vox.ids["bell_stone"]) bell = sm + glm::ivec3(dx, dy, dz);
  g.player.position = glm::vec3(bell) + glm::vec3(-1.5f, 0, 0.5f);
  ticks(g, 0.2f);
  use_at(g, bell, {0.5f, 0.5f, 0.5f});
  ticks(g, 6);
  bool landed = glm::distance(ash->p, glm::vec3(bell) + glm::vec3(0.5f + kfl(ash, "land_offset"), 0, 0.5f)) < 1.5f && ash->land_t > 0 && ash->name == "dragon_red";
  hp0 = ash->hp;
  mobs.hurt(ash, 10, g.player.position);
  double on_ground = hp0 - ash->hp;
  check(fabs(in_air - 3.0) < 1e-9 && landed && on_ground == 10.0, "in the air a hit does 3 of 10; ringing a bell brings it down beside the bell, where a hit does all 10");
  mobs.hurt(ash, 999, g.player.position);
  ticks(g, 1);
  bool home_gate = vox.get_block(sm + glm::ivec3(0, 0, -3)) == vox.ids["steppe_veil"];
  check(box.realm.down.count("steppe") && box.count("wingscale") >= 3 && home_gate && mobs.count("dragon") == 0,
        fmt("when it falls it drops %d wingscales and a way home opens by the middle; it does not come back", box.count("wingscale")));
  g.free_all();
  json r = rec; // overrides: realms off; boss off
  r["sandbox"]["realms"] = false;
  r["sandbox"]["creatures"] = {{"boss", "none"}};
  auto run2 = game(r);
  Game& g2 = run2->g;
  Sandbox& b2 = *g2.box;
  Voxel& v2 = b2.vox;
  f = clear(g2);
  for (int z : {-1, 0, 1})
    for (int x : {-1, 0, 1}) v2.set_block(f + glm::ivec3(x + 4, -1, z - 2), v2.ids["ember_block"]);
  b2.select(0);
  hold(b2, "steppe_sigil");
  use_at(g2, f + glm::ivec3(4, -1, -1));
  bool off = v2.get_block(f + glm::ivec3(4, 0, -2)) == 0 && b2.count("steppe_sigil") == 1;
  g2.player.position = glm::vec3(b2.realm.middle("steppe")) + glm::vec3(0.5f, 0, 2.5f);
  ticks(g2, 2);
  check(off && b2.mobs.count("dragon") == 0 && v2.get_block(b2.realm.middle("steppe") + glm::ivec3(0, 0, -3)) == v2.ids["steppe_veil"],
        "\"realms\": false keeps every gateway shut; \"boss\": \"none\" leaves the steppe without its dragon and with its way home open");
  g2.free_all();
}

// ---------- creature abilities (off unless data switches them on) ----------
static void abilities(const json& rec) {
  auto run = game(rec);
  Game& g = run->g;
  Sandbox& box = *g.box;
  Voxel& vox = box.vox;
  Mobs& mobs = box.mobs;
  Survival& life = box.life;
  glm::ivec3 f = clear(g);
  mobs._spawn_t = 1e9, mobs.live.clear();
  box.day = 0.75;
  bool ours_ok = true;
  for (auto& [n, kp] : mobs.kinds) {
    if (n == "boomer" || n == "zombie" || n == "tallerman") continue; // the owner's own creatures may use anything
    const Json& k = kp->k;
    ours_ok = ours_ok && !k.contains("teleport") && !kflag(mobs, n.c_str(), "carry") && (!kflag(mobs, n.c_str(), "climb") || n == "giant_beetle") &&
              !(k.contains("attacks") && k["behaviour"] == "hostile");
  }
  check(ours_ok, "no creature of ours has teleport, carry or data attacks switched on; only the dusk beetle climbs (owner)");
  glm::vec3 front = glm::vec3(f) + glm::vec3(0.5f, 0, -1);
  test_kind(mobs, "t_normal", {{"attacks", Json::array({{{"range", {0, 1.7}}, {"every", 1.0}, {"damage", 3}}})}});
  test_kind(mobs, "t_lethal", {{"attacks", Json::array({{{"range", {0, 1.7}}, {"every", 1.0}, {"damage", 1}, {"lethal", true}}})}});
  life.hp = 20;
  MobP c = mobs.spawn("t_normal", front);
  pinned(g, c, front, 1.2f);
  int normal = 20 - life.hp;
  mobs.live.clear();
  life.hp = 20;
  g.player.position = glm::vec3(f) + glm::vec3(0.5f, 0, 0.5f);
  box.vel = glm::vec3(0);
  box.armour = {"iron_armour", 1, 240};
  c = mobs.spawn("t_lethal", front);
  pinned(g, c, front, 1.2f);
  bool killed = life.dead;
  box.armour = {};
  mobs.live.clear();
  ticks(g, 3.5f);
  check(normal == 3 && killed, "a data attack hits for its damage (3); \"lethal\": true ends it in one hit even in iron armour");
  test_kind(mobs, "t_area", {{"attacks", Json::array({{{"range", {0, 2.5}}, {"every", 5.0}, {"damage", 4}, {"shape", "area"}, {"radius", 3.0}, {"windup", 0.6}, {"breaks_blocks", true}, {"self_destruct", true}}})}});
  g.player.position = glm::vec3(f) + glm::vec3(0.5f, 0, 0.5f);
  life.hp = 20;
  for (auto& s : box.inv) s = {};
  MobP goat = mobs.spawn("goat", glm::vec3(f) + glm::vec3(2.5f, 0, -1));
  goat->t = 99.0;
  glm::ivec3 block = f + glm::ivec3(-1, 0, -2), chest = f + glm::ivec3(1, 0, -2);
  vox.set_block(block, vox.ids["dirt"]);
  vox.set_block(chest, vox.ids["chest"]);
  box.world.chest(chest)[0] = {"bread", 4};
  c = mobs.spawn("t_area", front);
  bool pulsed = false;
  for (int i = 0; i < 30; i++) pinned(g, c, front, 1.0f / 60), pulsed = pulsed || c->scale.x > 1.05f;
  bool early = life.hp == 20;
  pinned(g, c, front, 0.4f);
  ticks(g, 0.8f);
  check(pulsed && early && life.hp < 20 && goat->hp < 8.0 && vox.get_block(block) == 0 && box.count("bread") == 4 && c->mode == "dead",
        "an area attack winds up with a pulsing tell, then hurts the player and a goat beside it, breaks the blocks in reach (the chest's bread drops), and the creature is gone");
  mobs.live.clear();
  test_kind(mobs, "t_blink", {{"teleport", {{"range", 6}, {"cooldown", 3}, {"when", Json::array({"hit"})}}}});
  c = mobs.spawn("t_blink", glm::vec3(f) + glm::vec3(8.5f, 0, 0.5f));
  ticks(g, 0.1f);
  glm::vec3 was = c->p;
  mobs._puffs.clear();
  mobs.hurt(c, 1, g.player.position);
  check(glm::distance(c->p, was) > 1.5f && mobs.valid_stand(glm::ivec3(glm::floor(c->p))) && mobs._puffs.size() == 2 && c->hp == 15.0,
        fmt("\"teleport\" when hit: it reappears %.1f m off on a valid standing cell, a puff at each end", glm::distance(c->p, was)));
  mobs.live.clear();
  test_kind(mobs, "t_carry", {{"behaviour", "passive"}, {"carry", true}, {"takes_blocks", true}, {"takes", Json::array({"dirt"})}});
  glm::vec3 spot = glm::vec3(f) + glm::vec3(10.5f, 0, -2.5f);
  for (int i = 0; i < 3; i++) vox.set_block(glm::ivec3(glm::floor(spot)) + glm::ivec3(i - 1, 0, -1), vox.ids["dirt"]);
  c = mobs.spawn("t_carry", spot);
  c->t = 99.0, c->dir = glm::vec3(0);
  pinned(g, c, spot, 3.5f);
  int left = 0;
  for (int i = 0; i < 3; i++) left += vox.get_block(glm::ivec3(glm::floor(spot)) + glm::ivec3(i - 1, 0, -1)) == vox.ids["dirt"];
  std::string held = c->held;
  int dirt = box.count("dirt");
  mobs.hurt(c, 999, g.player.position);
  ticks(g, 0.8f);
  check(held == "dirt" && left == 2 && box.count("dirt") == dirt + 1, "\"carry\" with takes_blocks: it lifts exactly one dirt block, shows it held, and drops it when it falls");
  mobs.live.clear();
  int wall_x = f.x + 4; // climb: a 4-high wall between it and the player
  for (int z = -4; z < 3; z++)
    for (int y = 0; y < 4; y++) vox.set_block({wall_x, f.y + y, f.z + z}, vox.ids["cobble"]);
  g.player.position = glm::vec3(f) + glm::vec3(0.5f, 0, 0.5f);
  life.hp = 9999;
  test_kind(mobs, "t_climb", {{"climb", true}});
  test_kind(mobs, "t_flat", Json::object());
  MobP climber = mobs.spawn("t_climb", glm::vec3(wall_x + 3.5f, (float)f.y, f.z - 1.5f));
  MobP walker = mobs.spawn("t_flat", glm::vec3(wall_x + 3.5f, (float)f.y, f.z + 1.5f));
  float on_wall = -1;
  for (int i = 0; i < 480; i++) {
    step(g);
    if (climber->p.x > wall_x + 1 && climber->p.y > f.y + 1.0f) on_wall = std::max(on_wall, glm::dot(glm::normalize(climber->q * glm::vec3(0, 1, 0)), glm::vec3(1, 0, 0)));
  }
  float upright = glm::dot(glm::normalize(climber->q * glm::vec3(0, 1, 0)), glm::vec3(0, 1, 0));
  check(climber->p.x < wall_x && walker->p.x > wall_x + 1, "\"climb\": it goes up a 4-high wall and over to the player; without it the same creature stays behind the wall");
  check(on_wall > 0.9f && upright > 0.95f, fmt("a climber turns its feet to the wall it climbs (up . wall normal %.2f) and stands upright again on the ground (%.2f)", on_wall, upright));
  life.hp = 20;
  g.free_all();
  auto run2 = game(rec); // angered_by looked_at
  Game& g2 = run2->g;
  Sandbox& b2 = *g2.box;
  Mobs& m2 = b2.mobs;
  f = clear(g2);
  m2._spawn_t = 1e9, m2.live.clear();
  b2.day = 0.25;
  test_kind(m2, "t_watch", {{"behaviour", "neutral"}, {"angered_by", Json::array({"looked_at"})}, {"speed", 0.0}});
  MobP watched = m2.spawn("t_watch", glm::vec3(f) + glm::vec3(6.5f, 0, 0.5f)), ignored = m2.spawn("t_watch", glm::vec3(f) + glm::vec3(0.5f, 0, -6.5f)),
       hidden = m2.spawn("t_watch", glm::vec3(f) + glm::vec3(0.5f, 0, 5.5f));
  for (int dx = -1; dx < 2; dx++)
    for (int dy = 0; dy < 3; dy++) b2.vox.set_block(f + glm::ivec3(dx, dy, 3), b2.vox.ids["stone"]); // a wall between the player and `hidden`
  for (auto& w : {watched, ignored, hidden}) w->t = 99.0;
  for (int i = 0; i < 40; i++) watched->p = glm::vec3(f) + glm::vec3(6.5f, 0, 0.5f), aim(g2, watched->p + glm::vec3(0, 0.9f, 0)), step(g2);
  bool angered = m2.hostile(*watched) && !m2.hostile(*ignored);
  for (int i = 0; i < 60; i++) hidden->p = glm::vec3(f) + glm::vec3(0.5f, 0, 5.5f), aim(g2, hidden->p + glm::vec3(0, 0.9f, 0)), step(g2);
  bool none = true;
  for (auto& [n, kp] : m2.kinds)
    if (kp->k.contains("angered_by") && n != "t_watch" && n != "tallerman" && n != "boomer" && n != "zombie") none = false;
  check(angered && !m2.hostile(*hidden) && none,
        "\"angered_by\": [\"looked_at\"]: the crosshair on it 0.3 s turns it on the player; one not looked at stays calm, and so does one behind a wall; no creature of ours has it");
  g2.free_all();
}

// ---------- tests/sandbox_bot_test.gd and the shaft: the auto-player copes ----------
static void auto_player(const json& rec) {
  auto run = game(rec, false);
  Game& g = run->g;
  Sandbox& box = *g.box;
  double lowest = 20;
  ticks(g, 3);
  int hostiles = 0, dark_s = 0, lit_s = 0;
  for (int i = 0; i < 600; i++) { // ten minutes of play: a day, its dusk and a whole night
    ticks(g, 1);
    lowest = std::min(lowest, box.life.hunger);
    hostiles = std::max(hostiles, box.mobs.count("night"));
    if (box.daylight() < 0.35f) { // night: is a torch or lamp lighting what it looks at?
      dark_s++;
      lit_s += std::any_of(box.vox.lights.begin(), box.vox.lights.end(), [&](auto& l) { return glm::distance(glm::vec3(l.first), box.eye()) < 6.0f; });
    }
  }
  Json& s = box.stats;
  printf("auto-player after 10 min: hunger %.1f (lowest %.1f), health %d, eaten %d, killed %s, hurt %d, deaths %d, slept %d, tamed %d, most night creatures %d, stuck %d, task %s, crafted %s\n",
         box.life.hunger, lowest, box.life.hp, s["eaten"].get<int>(), s["killed"].dump().c_str(), s["hurt"].get<int>(), box.life.deaths, box.life.slept, s["tamed"].get<int>(), hostiles,
         g.stuck_waits, box.bot.task.c_str(), s["crafted"].dump().c_str());
  check(g.stuck_waits == 0 && box.life.deaths <= 1 && lowest > 4.0 && hostiles > 0,
        fmt("ten minutes of auto-play through a night with up to %d night creatures: 0 stuck waits, %d deaths (1 allowed), hunger never below %.1f", hostiles, box.life.deaths, lowest));
  check(s["eaten"].get<int>() > 0 || lowest > 14.0, fmt("it eats when hungry (%d eaten)", s["eaten"].get<int>()));
  check(dark_s > 200 && lit_s > dark_s * 0.8 && box.bot.huts > 0, fmt("the night is spent in its torch-lit hut: a light within 6 m of its eyes %d of %d night seconds", lit_s, dark_s));
  g.free_all();
}

static void auto_bed(const json& rec) {
  json r = rec;
  r["sandbox"]["give"] = json::array({{"bed", 1}, {"cobble", 30}, {"cooked_meat", 4}, {"stone_sword", 1}, {"planks", 12}});
  r["sandbox"]["day_start"] = 0.40;
  auto run = game(r, false);
  Game& g = run->g;
  Sandbox& box = *g.box;
  ticks(g, 3);
  for (int i = 0; i < 150; i++) ticks(g, 1);
  printf("auto-player with a bed: slept %d, day %.2f, deaths %d, stuck %d, task %s\n", box.life.slept, box.day, box.life.deaths, g.stuck_waits, box.bot.task.c_str());
  check(box.life.slept >= 1 && box.life.deaths == 0 && g.stuck_waits == 0 && box.life.bed.y > -999, "with a bed the auto-player puts it down at dusk and sleeps through the night");
  g.free_all();
}

static void auto_shaft(const json& rec) {
  json r = rec;
  r["sandbox"]["give"] = json::array({{"workbench", 1}, {"wood_pick", 1}, {"cooked_meat", 4}});
  r["sandbox"]["day_start"] = 0.12;
  auto run = game(r, false);
  Game& g = run->g;
  Sandbox& box = *g.box;
  ticks(g, 3);
  glm::ivec3 f = box.feet();
  for (int dx = -2; dx < 3; dx++)
    for (int dz = -2; dz < 3; dz++)
      for (int dy = 0; dy < 3; dy++)
        if (dx != 0 || dz != 0 || dy == 2) box.vox.set_block(f + glm::ivec3(dx, dy, dz), box.vox.ids["stone"]);
  g.player.position = glm::vec3(f) + glm::vec3(0.5f, 0, 0.5f);
  int t = 0;
  for (; box.bot.stations.empty() && t < 40; t++) ticks(g, 1);
  check(!box.bot.stations.empty() && g.stuck_waits == 0, fmt("shut in a shaft, the auto-player walks on and puts its workbench down (%d s, %d stuck waits)", t, g.stuck_waits));
  g.free_all();
}

// The auto-player aims at the first achievement not earned: its goal moves on as each falls, the screen's plan leads
// with the goal.
static void auto_achievements(const json& rec) {
  json r = rec;
  json all = Ach::list({{"genre", "Block sandbox"}}), list = json::array();
  for (auto& e : all)
    if (e["id"] == "splinters" || e["id"] == "bench_warmer" || e["id"] == "grey_matter") list.push_back(e);
  r["achievements"] = list, r["prompt"] = "achievement goal check";
  std::filesystem::remove(user_file("achievements.json"));
  auto run = game(r, false);
  Game& g = run->g;
  Sandbox& box = *g.box;
  Ach::on(g);
  std::vector<std::string> goals; // each different goal name in turn
  bool led = true;
  int t = 0;
  for (; t < 900 && g.ach->earned.size() < 3; t++) {
    ticks(g, 1);
    if (g.ach_goal.empty()) continue;
    std::string name = g.ach_goal.substr(6, g.ach_goal.rfind(' ') - 6), p = box.bot.plan();
    if (goals.empty() || goals.back() != name) goals.push_back(name);
    led &= p.rfind(g.ach_goal + ". Plan: ", 0) == 0;
  }
  std::string seen;
  for (auto& s : goals) seen += (seen.empty() ? "" : " > ") + s;
  bool order = goals == std::vector<std::string>{"Splinters", "Bench Warmer", "Grey Matter"};
  check(order && g.ach->earned.size() == 3 && g.ach->earned["grey_matter"]["by"] == "bot" && led && g.stuck_waits == 0,
        fmt("achievements: the auto-player's goal moves on as each falls (%s, %zu earned in %d s), the plan leads with the goal, %d stuck waits",
            seen.c_str(), g.ach->earned.size(), t, g.stuck_waits));
  g.free_all();
  std::filesystem::remove(user_file("achievements.json"));
}

// The realm chain on a prepared world (the gear and the gateways' makings given, the clock stopped in the morning):
// the arch built and lit, the Kilnlands, ember ore mined, home, the plate built and lit, the Hollow Steppe, the
// ashwing brought down at its bells, home again; the plan names each step.
static void auto_realms(const json& rec) {
  json r = rec, list = json::array();
  for (auto& e : Ach::list({{"genre", "Block sandbox"}}))
    if (e["id"] == "copper_arch" || e["id"] == "cinder_picker" || e["id"] == "dim_plains" || e["id"] == "ashfall") list.push_back(e);
  r["achievements"] = list, r["prompt"] = "realm chain check";
  r["sandbox"]["day"] = 1e9, r["sandbox"]["day_start"] = 0.1;
  r["sandbox"]["give"] = json::array({{"iron_pick", 1}, {"iron_sword", 1}, {"iron_armour", 1}, {"cooked_meat", 16}, {"copper_block", 9}, {"kiln_lamp", 1}, {"ember_block", 9}, {"steppe_sigil", 1}, {"cobble", 64}});
  std::filesystem::remove(user_file("achievements.json"));
  auto run = game(r, false);
  Game& g = run->g;
  Sandbox& box = *g.box;
  Ach::on(g);
  std::string order, steps;
  std::set<std::string> said;
  int t = 0;
  for (; t < 900 && (g.ach->earned.size() < 4 || box.realm.here != ""); t++) {
    ticks(g, 1);
    for (auto& e : list)
      if (g.ach->earned.contains(e["id"]) && order.find(e["id"].get<std::string>()) == std::string::npos) order += (order.empty() ? "" : " > ") + e["id"].get<std::string>() + " " + std::to_string(t + 1) + " s";
    std::string p = box.bot.plan(), now =p.find("; now: ") == std::string::npos ? p : p.substr(p.find("; now: ") + 7);
    if (box.bot.task == box.bot.note_for && !box.bot.note.empty() && said.insert(box.bot.task).second) steps += (steps.empty() ? "" : " | ") + now;
  }
  printf("realm chain: %s; home %d; deaths %d, stuck %d; steps: %s\n", order.c_str(), box.realm.here.empty(), box.life.deaths, g.stuck_waits, steps.c_str());
  check(g.ach->earned.size() == 4 && box.realm.here.empty() && box.life.deaths == 0 && said.count("build gateway") && said.count("light gateway") && said.count("travel"),
        fmt("realms: the auto-player builds and lights both gateways, mines ember ore, brings the ashwing down and comes home (%s; %d s, %d deaths, %d stuck waits)", order.c_str(), t,
            box.life.deaths, g.stuck_waits));
  g.free_all();
  std::filesystem::remove(user_file("achievements.json"));
}

void creature_checks(const json& rec) {
  creatures(rec);
  night(rec);
  override_(rec);
  owner_bits(rec);
  woolly(rec);
  bow(rec);
  realms(rec);
  abilities(rec);
  auto_shaft(rec);
  auto_player(rec); // tests/sandbox_bot_test.gd
  auto_bed(rec);
  auto_achievements(rec);
  auto_realms(rec);
}
