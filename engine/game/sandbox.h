#pragma once
// The block sandbox's play logic (genre "Block sandbox"): game/sandbox.gd (Sandbox), game/sandbox_world.gd
// (SandboxWorld), game/crafting.gd (Crafting), game/survival.gd (Survival) and the state game/hand.gd keeps (Hand).
// Names are the GDScript ones. The widgets (hotbar, bag, grid, chest, furnace, bars, death screen, the hand's model,
// blocky.gd, the sandbox pause menu's drawing) are drawn elsewhere from the state here. The stage 4b-2 systems
// (creatures, the auto-player, the village, the realms, the bow) are the empty Mobs / Bot / Realms / Bow below,
// called exactly where sandbox.gd calls them.
#include "voxel.h"
#include "motion.h"
#include "effects.h"
#include "paths.h"
#include <optional>
#undef near // windows.h makes it nothing; sandbox.gd has a near()

struct Game;
struct Sandbox;
struct Fight; // game/boss.h (boss_phases)
constexpr glm::ivec3 NOWHERE{0, -999, 0};

// An inventory, chest or grid slot: {} (item "") or {"item", "n"} (+ "wear" for a tool).
struct Slot {
  std::string item;
  int n = 0;
  std::optional<int> wear;
  bool empty() const { return item.empty(); }
};
Json slot_json(const Slot& s);

struct Icon { std::vector<uint8_t> rgba; GLuint tex = 0; }; // 16 x 16, top row first

// sandbox.gd `items`: every item (all blocks too).
struct Item {
  int block = -1;
  std::string tool;
  int tier = 0;
  float speed = 1;
  int stack = 64, uses = 0;
  float dmg = 1;
  int food = 0, armour = 0;
  std::string plants, opens, shape; // shape: the items.json icon shape name (screens); ic: its colours
  Json ic;
  Icon face; // a block's flat face (_block_icon), an item's shape icon (_shape_icon): the drop's picture
  Icon cube; // a block's slot icon (_cube_icon) when it is not its face
  const Icon& icon() const { return cube.tex ? cube : face; } // sandbox.gd items[...].icon
};

// ---------- game/creature_ai.gd (box.mobs): one shared AI for every creature, its behaviour chosen by data ----------
struct Kind { std::string name; Json k; }; // creatures.json traits + override + "path", "tints", "drops", "h", "r", "scale3", "off"
struct Mob {                                // one creature (creature_ai.gd's Dictionary)
  std::string name;
  Kind* kind = nullptr;
  const Json& k() const { return kind->k; }
  Motion anim;
  bool moves = false;                       // c.anim (a model with a motion node)
  double hp = 6, t = 0, cool = 0, angry = 0, burn = 0, wind = 0, land_t = 0, dive_t = 0, ang = 0, tp_cd = 0, take_t = 0, day_t = 0, sun_t = 0, look_t = 0, unseen = 0;
  glm::vec3 p{0}, v{0}, dir{0}, face{0}, land_at{0}, dive_to{0}, up{0, 1, 0}, base_scale{1}, scale{1}, at{0}; // at: c.node.position
  glm::quat q{1, 0, 0, 0};                  // c.node.quaternion
  std::string mode = "wander", held;
  bool floor = false, tame = false, seen = false, hit = false, glow = false, glow_made = false; // glow: c.glow.visible
  int fed = 0;
  std::shared_ptr<Mob> target;
  struct Home { glm::ivec3 spot{0}, door{0}, side{0}; glm::vec3 center{0}; bool set = false; } home;
  Json studio_ai; // Optional per-placement behaviour, separate from the shared kind.
  Json pending = Json::object();
  std::map<std::string, double> cd;        // an attack's wait (by its kind, or "#i" for a data attack)
  Effects fx;                              // status effects on it (effects.h; empty unless data gives some)
  std::shared_ptr<Fight> fight;            // a boss's phases, telegraphs and arena (boss.h; null for every other creature)
  glm::vec3 goal{1e30f};                   // where _think wants to go this step (creature_navigation, paths.h)
  Route route;                             // its path there (only kinds that find paths)
  int team = -1, seat = -1, by = -1;       // match.h: a bot seat's team and seat; the seat that hit it last (-1 the player)
  std::shared_ptr<struct Brain> brain;     // a bot's mind (null for every other creature)
  Json look;                               // Mobs::dress: its own {"model", "tint", "scale"} over its kind's (null: the kind's)
};
using MobP = std::shared_ptr<Mob>;
struct Survival;
struct Arena; // game/combat.h: the walking sim's ground, player and drops for these same creatures (walking_sim_combat_core)
struct Mobs {
  static constexpr int CAP = 12, PASSIVE_CAP = 6, HOSTILE_CAP = 8;
  static constexpr float FAR_ = 56, SENSE = 16, LIT = 8, DAWN_CLEAR = 30, GRAVITY = 26, JUMP = 8.1f, ANGRY = 20, BOLT_SPEED = 16;
  static constexpr int SKY = 15, SKY_STEP = 2, DROP = 3;
  struct Foe { MobP c; float t = 0; bool empty() const { return !c; } };
  struct Bolt { glm::vec3 p, v, from; double t = 0; int dmg = 0; bool lethal = false; float fall = 4; double life = 3; }; // fall, life: a scrolled stage's bullet patterns (scroll.h)
  struct Puff { glm::vec3 at; double t = 0; };
  Sandbox* box = nullptr;
  std::map<std::string, std::unique_ptr<Kind>> kinds;
  std::vector<std::string> order; // kinds' names in Godot's insertion order
  std::vector<MobP> live;
  std::vector<Bolt> bolts;
  std::vector<Puff> _puffs;
  GodotRng rng{0};
  std::vector<std::string> _names, _villager_names;
  double _spawn_t = 1.0;
  int _leaves = -9;
  Arena* arena = nullptr; // set (box null): they live in the walking sim; every world query below goes to it
  Nav nav;                // creature_navigation (paths.h): paths, spreading and movers for kinds that ask
  int my_team = -1, hitter = -1; // match.h: the player's team (other teams' seats are hostile); the seat hitting now (-1 the player)
  std::shared_ptr<struct Bots> bots;
  std::shared_ptr<struct Cover> cover; // cover_shooting (cover.h): the record's "cover" (null without)

  void setup(Sandbox* b, const nlohmann::json& rec, Arena* a = nullptr); // a: the walking sim's (spec: the record's "combat")
  // the world they live in: the block sandbox's blocks and player, or the arena's (creatures.cpp)
  Game& _g() const;
  Survival& _life() const;
  glm::vec3& _vel() const;
  bool _blocked(glm::vec3 p) const;
  glm::vec3 _eye() const;
  void _drop(const std::string& item, int n, glm::vec3 at);
  Json& _stats() const;
  float _sunlight() const;
  MobP _looked_at() const;
  void apply_override(const Json& o);
  Json _drops(const std::string& name, const Json& list) const;
  void _size(Json& k, const Json& size) const;
  Json _tints(const Json& k, const std::string& path) const;
  MobP spawn(const std::string& name, glm::vec3 at);
  void place_configured(const nlohmann::json& rec);
  bool body_kind(const std::string& name, const std::string& like, const Json& body); // a composed look over kind like
  void dress(Mob& c, const Json& look); // a placed creature's own model and tint, its kind's behaviour kept (models read in Arena::prepare)
  void update(float delta);
  void contact_player();
  bool _cleared(Mob& c, double delta);
  void _remove(size_t i);
  bool hostile(const Mob& c) const;
  void _provoked(Mob& c, double delta, float dist);
  void _think(MobP& c, double delta, glm::vec3 me, bool day);
  bool _reach(const Mob& c) const;
  void _sun(MobP& c, double delta, bool day);
  bool _open_sky(glm::vec3 p) const;
  void _pet(MobP& c, glm::vec3 me, float dist, glm::vec3 to);
  void _move(Mob& c, double delta);
  bool _cliff(glm::vec3 p) const;
  void _villager(Mob& c, bool day);
  void _boss(MobP& c, double delta, glm::vec3 me, float dist, glm::vec3 to);
  void _attacks(MobP& c, double delta, glm::vec3 me, float dist);
  void _strike(MobP& c, const Json& a, glm::vec3 me);
  void _hit_player(const Json& a, glm::vec3 from, const Mob* src = nullptr); // src: whose type the hit takes (effects.h damage types)
  void area(glm::vec3 at, float radius, const Json& a, const Mob* source);
  void _teleport_when(MobP& c, double delta, glm::vec3 me, float dist);
  bool teleport(Mob& c, glm::vec3 around);
  bool valid_stand(glm::ivec3 cell, bool liquids = false) const;
  void _puff(glm::vec3 at);
  void _take_block(Mob& c, double delta);
  void hold(Mob& c, const std::string& item);
  bool _shut_door(glm::vec3 p, int a, float d) const;
  void _dragon(MobP& c, double delta, glm::vec3 me);
  bool _patrol(MobP& c, double dt, glm::vec3 player, float distance);
  void _turret(Mob& c, double dt);
  void _flier(Mob& c, double dt, glm::vec3 player);
  void _shoot(Mob& c, glm::vec3 at, float yaw = 0, int dmg = -1, bool lethal = false);
  void _fly(double delta);
  Foe pick(glm::vec3 from, glm::vec3 dir, float reach) const;
  void hurt(const MobP& c, float dmg, glm::vec3 from, bool knock = true);
  bool feed(const MobP& c, const std::string& item);
  void _try_spawn();
  bool room_for(const Json& k) const;
  glm::vec3 _cave_spot(glm::vec3 p, bool dark = true);
  bool _cave_spot_ok(glm::ivec3 c, bool dark = true) const;
  void _villagers();
  int light_level(glm::ivec3 cell) const; // game/hand.cpp (the hand is lit by it too)
  bool _hides_sky(int id) const;
  int count(const std::string& behaviour = "") const;
  MobP threat(glm::vec3 p, float radius, bool clear = false) const;
  void render() const;                      // the creatures, their flames and held blocks, the bolts and puffs
  void process(float delta, glm::vec3 cam); // every drawn frame: the creatures' motion (ps1_creature.gd _process)
  Json save() const;
  void load(const Json& j);
};

// game/village.gd: one cluster of huts planned from the seed (sandbox.gd `village`; empty = none).
struct Village {
  struct Hut { glm::ivec3 spot{0}, door{0}, side{0}, chest{0}; };
  glm::vec3 center{0};
  std::vector<Hut> huts;
  std::vector<glm::ivec3> chests;
  bool empty() const { return huts.empty(); }
  static Village plan(Voxel& vox, glm::vec3 start, const Json& data, int seed);
  static Hut _hut(Voxel& vox, glm::ivec3 spot, glm::ivec3 side, const Json& data, bool with_chest);
  static void _put(Voxel& vox, glm::ivec3 c, int id);
};

// game/realms.gd (box.realm): gateways, travel there and back, each realm's sky and light, lava, the dragon's bells.
struct Realms {
  Sandbox* box = nullptr;
  std::string here;                    // "" = home
  glm::vec3 return_at{INF};
  std::set<std::string> down;          // realms whose dragon has fallen
  std::map<glm::ivec3, double, CellLess> bells;
  double _travel_t = 0, _harm_t = 0;
  const nlohmann::json& realms() const;
  glm::ivec3 middle(const std::string& name) const;
  void plan(bool no_boss);
  void _gate(const nlohmann::json& gate, glm::ivec3 b, bool lit, bool now = false);
  void _put(glm::ivec3 c, int id);
  bool activate(glm::ivec3 cell, const std::string& realm);
  bool _arch(glm::ivec3 b, glm::ivec3 a, int frame) const;
  bool _plate(glm::ivec3 b, int frame) const;
  void tick(float delta);
  void travel(const std::string& realm);
  void _dragon();
  bool ring(glm::ivec3 cell);
  void fallen(const std::string& realm);
};

// game/bow.gd (box.bow): drawing, the arrows in flight and stuck in blocks.
struct Bow {
  static constexpr float GRAVITY = 12, STICK = 20, MIN_DRAW = 0.15f;
  static constexpr int MAX_STUCK = 16;
  struct Arrow { glm::vec3 p, v; double dmg = 0; Json burst = Json::array(); glm::mat4 at{1}; };
  struct Stuck { glm::mat4 at; double t; };
  Sandbox* box = nullptr;
  double draw = 0;
  std::vector<Arrow> flying;
  std::vector<Stuck> stuck;
  std::map<std::string, Json> data; // item name -> its items.json entry
  void init(Sandbox* b);
  std::string arrow() const;
  float pull() const;
  void tick(float delta);
  void shoot(float power);
  void _fly(double delta);
  void _burst(const Arrow& a, glm::vec3 at);
  void render() const;
};

// game/sandbox_bot.gd (box.bot): the auto-player, a goal loop on the same controls as the human. Godot writes it as
// coroutines on the sandbox's `ticked` signal; here it runs on a fiber that yields at every tick (sandbox_bot.cpp).
struct Bot {
  struct Hut { glm::ivec3 spot{0}, door{0}, out{0}, window{0}, side{0}; int n = 5; bool roofed = false; };
  Sandbox* box = nullptr;
  Game* game = nullptr;
  Voxel* vox = nullptr;
  int epoch = 0; // raised on a hand-back: every job in progress gives up
  std::string task;
  int huts = 0, visited_day = -1;
  std::set<std::string> cycle; // this round's jobs done: "dug", "hut", "hut_later"
  std::vector<std::pair<glm::ivec3, std::string>> stations; // workbenches, furnaces and beds it placed (Godot dictionary order)
  std::set<glm::ivec3, CellLess> keep; // blocks it built and will not dig through
  glm::ivec3 heading{0, 0, -1};
  double hunt_after = 0, fetch_after = 0, forage_after = 0, make_after = 0;
  MobP shunned; // a threat it fought 25 s without one hit (out of reach): passed over until shun_until
  double shun_until = 0;
  std::optional<Hut> hut;
  std::vector<glm::ivec3> night_box;
  GodotRng rng{0};
  void* _fiber = nullptr;
  bool _stop = false, _done = false, _restart = false;
  ~Bot();
  void init(Sandbox* b);
  void run();    // starts the loop (it runs to its first wait at once, as Godot's run() does)
  void resume(); // one tick: the sandbox's `ticked`
  void kill();
  Json save() const;
  void load(const Json& j);
  // sandbox_bot.gd, every function by its name
  void _loop();
  void _release();
  bool _wait();
  bool _wait_s(double seconds);
  bool _plan();
  int _for_goal();            // the achievement it aims at (Ach::aim): 1/0 a job done or failed, -1 none for it now
  std::string _worn() const;  // a worn tool it carries only one of ("" none)
  bool _repair();
  bool _build();
  bool _shoot();
  int _tier(const std::string& tool) const;
  Json _wanted();
  glm::ivec3 _station(const std::string& name) const;
  bool _make(const Json& r);
  std::string _best(const std::string& what) const;
  int _armour() const;
  bool _has_bed() const;
  std::vector<glm::ivec3> _needles() const;
  std::vector<glm::ivec3> _in_reach(int id) const;
  bool _evening() const;
  bool _sleep();
  bool _enclosed(glm::ivec3 c) const;
  bool _shelter();
  std::string _material() const;
  bool _climb_out();
  MobP _pet() const;
  bool _tame(MobP c);
  std::string _food() const;
  int _food_count() const;
  bool _eat(const std::string& food);
  MobP _prey(bool any = false) const; // any: whatever food it carries (an achievement wants the kill or the meat)
  bool _hunt(MobP c);
  bool _shoot_at(MobP c);
  bool _hut_ready() const;
  std::string _around() const;
  void _dbg(const std::string& text) const;
  std::string plan() const; // "Goal: ... Plan: ..." from what it does and carries now (the screen's line; reads only)
  int _blocks() const;
  bool _to_hand(const std::string& item);
  void _tool_for(int id);
  bool _look(glm::vec3 p, double limit = 1.5);
  glm::vec3 _face(glm::ivec3 cell, bool of_block = true) const;
  bool _mine(glm::ivec3 cell, bool clear = true);
  bool _place(glm::ivec3 cell, const std::string& item);
  bool _walk_to(glm::vec3 target, float near, double limit = 45.0);
  bool _kept(glm::ivec3 c) const;
  bool _passable(glm::ivec3 c) const;
  bool _open(glm::ivec3 c) const;
  void _face_walk(glm::vec3 go);
  glm::ivec3 _tree() const;
  bool _chop();
  bool _dig();
  void _ores();
  bool _place_station(const std::string& name);
  bool _lit_near(float radius) const;
  bool _torch_here();
  bool _hut();
  void _restock(int n, glm::ivec3 off = {0, -999, 0});
  bool _pillar();
  bool _roofed(const Hut& h) const;
  void _furnish(const Hut& h);
  bool _in_hut(const Hut& h) const;
  bool _door_shut(const Hut& h) const;
  bool _night_in();
  bool _sort(const Hut& h);
  std::optional<Hut> _hut_near() const;
  static std::vector<glm::ivec3> _ring_first_corners(glm::ivec3 o, int n);
  static std::vector<glm::ivec3> _square(glm::ivec3 o, int n);
  static std::vector<glm::ivec3> _ring(glm::ivec3 o, int n);
  bool _cave_beside(glm::ivec3 c) const;
  bool _wander();
  // the realm achievements (sandbox_bot_realm.cpp; not in sandbox_bot.gd): gateways built, travel, the dragon
  std::map<std::string, std::pair<glm::ivec3, glm::ivec3>> gates; // realm -> its gateway at home: the opening's floor (arch) or over the plate's middle, and the arch's axis
  std::vector<glm::ivec3> trail;                                   // feet cells of its ore tunnels since it was last up top (the way back)
  std::string trail_in;                                            // the realm the trail is in ("" home)
  std::set<glm::ivec3, CellLess> no_go;                            // ore it gave up reaching (lava or water on the way)
  std::string note, note_for, why;                                 // the plan's words for a realm job (shown while task == note_for); why leads them
  int _for_realm(const std::string& aim); // 1/0 a job done or failed, -1 nothing for a realm now (at home, no realm aim)
  void _say(const std::string& t, const std::string& how);
  std::string _kit_lacks(int food) const; // what it still needs to survive a realm ("" none)
  int _gain(const std::string& item, int n, int depth = 0);
  bool _seek(const std::string& block);
  bool _back_up();
  int _gateway(const std::string& realm);
  bool _go_home();
  bool _dragon_fight(MobP c);
  bool _dump(); // the bag full: a stack of loose ground blocks put down
  glm::ivec3 farm{0, -999, 0}; // the middle ground cell of its wheat field (NOWHERE: none yet)
  double farm_after = 0;       // a field job that did nothing: the field left alone until then
  int _farm();  // the wheat field: sow, cut, bake; 1/0 a job done or failed, -1 nothing to do there now
};

// game/hand.gd's moving values and light (its model is drawn by hand_draw, game/hand.cpp).
struct Hand {
  static constexpr float SWING = 0.28f;
  float swing = 0, push = 0, kick = 0, _bob = 0, light = 1, _light_t = 0;
  int _hp = 0;
  bool visible = false;
  void tick(Sandbox& box, float delta);
};

// A Godot Dictionary used as a set of cells: keys in insertion order (water and growth go through them in order).
struct CellSet {
  std::map<glm::ivec3, uint64_t, CellLess> at;
  std::map<uint64_t, glm::ivec3> order;
  uint64_t next = 0;
  void insert(glm::ivec3 c) { if (!at.count(c)) at[c] = next, order[next++] = c; }
  void erase(glm::ivec3 c) { if (auto it = at.find(c); it != at.end()) order.erase(it->second), at.erase(it); }
  bool has(glm::ivec3 c) const { return at.count(c) > 0; }
  size_t size() const { return at.size(); }
  bool empty() const { return at.empty(); }
  std::vector<glm::ivec3> keys() const { std::vector<glm::ivec3> k; for (auto& [i, c] : order) k.push_back(c); return k; }
};

// game/crafting.gd (box.bench): the grid, the cursor stack, the furnace, the recipe helper's data.
struct Crafting {
  static constexpr float SMELT_TIME = 3.0f;
  struct Burn { double t = 0, left = 0; };
  Sandbox* box = nullptr;
  std::vector<Slot> grid = std::vector<Slot>(9); // row by row (a 2 x 2 grid uses the top-left four)
  int size = 2;
  glm::ivec3 furnace_at = NOWHERE;
  Slot hand;                                      // the stack on the cursor
  std::vector<std::string> ghost = std::vector<std::string>(9);
  bool helper = false;
  int help_first = 0;
  std::set<std::string> seen;                     // every item that has been in the bag
  Json recipes = Json::array(), smelts = Json::array(), fuel = Json::object();
  float fuel_left = 0;
  std::map<glm::ivec3, Burn, CellLess> burn;

  void init(Sandbox* b, const Json& data);
  Json all() const;
  Json result() const; // {} or {"make", "n"} (+ "wear" and "levels" for a repair)
  Json _repair(const std::vector<Slot>& have) const;
  bool take(bool all = false);
  void click(const std::string& where, std::vector<Slot>& slots, int i, int button, bool shift); // button 1 left, 2 right
  void _moved();
  void _shift(const std::string& where, std::vector<Slot>& slots, int i);
  void close();
  std::vector<Slot>& furnace(glm::ivec3 cell);
  Json smelt_of(const std::string& item) const;
  void tick(float delta);
  bool pay_fuel();
  bool has_fuel() const;
  Json known() const;
  bool show_ghost(const Json& r);
  void _wear(); // the armour slot clicked (left): crafting.gd _wear past its event check
};

// game/survival.gd (box.life): health, hunger, eating, damage, death, the bundle, sleep, experience.
struct Survival {
  static constexpr int MAX = 20;
  static constexpr double EAT_TIME = 1.2, WAKE_TIME = 3.0, SLEEP_TIME = 1.5;
  struct Pile { glm::vec3 at; std::vector<Slot> slots; float yaw = 0; };
  Sandbox* box = nullptr;
  Game* game = nullptr;
  Arena* arena = nullptr; // set (box null): the walking sim's health (combat.cpp): no hunger, armour, bundle or bed
  int max_hp = MAX;       // what waking up gives back (the arena's record "combat" "health")
  int hp = MAX;
  double hunger = MAX; // GDScript floats are doubles: its thresholds pass on the same tick as Godot's
  bool dead = false;
  int deaths = 0;
  glm::vec3 home{0};
  glm::ivec3 bed = NOWHERE;
  double sleep_t = 0;
  int slept = 0;
  std::optional<Pile> pile; // what was left at the last fall
  double eat_t = 0;
  int xp = 0;
  int xp_base = 10, xp_per = 5;  // rpg_character_build: level L takes xp_base + xp_per L more (a record's "character" "curve")
  std::vector<int> xp_table;     // or these per level (past its end: the last one plus xp_per a level)
  double _dead_t = 0, _heal_t = 0, _starve_t = 0, _chew = 0;
  float flash = 0, dark = 0; // _flash.color.a (the red hurt flash) and _dark.color.a (sleeping): the screens draw them
  Effects fx;                // status effects on the player (effects.h)

  void tick(float delta);
  void tire(double points);
  void hurt(int dmg, glm::vec3 from = glm::vec3(INF), const std::string& type = ""); // type: effects.h damage types
  void _die();
  void _wake();
  void _take_pile();
  bool sleep(glm::ivec3 cell);
  bool pile_near(float radius) const;
  void add_xp(int n);
  int level() const;
  int need(int l) const; // the points level l takes to reach l + 1
  float level_part() const;
  void spend_levels(int n);
};

// game/sandbox_world.gd (box.world): falling blocks, leaf decay, growth, water, the pail, chests, saving.
struct SandboxWorld {
  static constexpr int CAP = 4000000, FLOW_CELLS = 12, FLOW_CAP = 4096;
  static constexpr double FLOW_EVERY = 0.15, FALL_EVERY = 0.05;
  static inline std::string SAVE_DIR = "user://sandbox_saves"; // "" = no saving or loading; user:// as Game::user_file maps it
  float grow_chance = 1.0f / 30.0f;
  Sandbox* box = nullptr;
  Voxel* vox = nullptr;
  std::map<glm::ivec3, std::vector<Slot>, CellLess> chests; // 27 slots a chest, 3 a furnace
  CellSet growing, flow;
  GodotRng rng{0};
  std::vector<glm::ivec3> _falls, _decay;
  double _fall_t = 0, _decay_t = 0, _grow_t = 0, _save_t = 0, _flow_t = 0; // doubles as GDScript sums them: the same tick as Godot
  int _rill[4] = {0, 0, 0, 0};

  void init(Sandbox* b);
  void changed(glm::ivec3 cell, int was, int now);
  void tick(float delta);
  void _fall_step();
  int _lv(glm::ivec3 c) const;
  void wake(glm::ivec3 cell);
  int _fed(glm::ivec3 c) const;
  void _flow_step();
  bool pail(bool empty);
  void _decay_one();
  bool _log_near(glm::ivec3 c) const;
  void _fall_leaf(glm::ivec3 c, int id);
  void _grow();
  bool _tree(glm::ivec3 c);
  std::vector<Slot>& chest(glm::ivec3 cell);
  static std::string path_for(const nlohmann::json& rec);
  static Json read(const nlohmann::json& rec);
  static glm::vec3 _v(const Json& a);
  static glm::ivec3 _vi(const Json& a);
  static glm::ivec3 _vi(const std::string& key); // "x,y,z"
  static std::string _key(glm::ivec3 c);         // "x,y,z"
  static std::map<Chunk, Cells> edits_of(const Json& d);
  void restore(const Json& d);
  Slot _slot(const Json& s) const;
  Json state(bool capped = true) const; // the save's dictionary (save() writes it; a live rebuild keeps it uncapped)
  bool save() const;
};

struct Sandbox {
  static constexpr float REACH = 4.5f, R = 0.3f, TALL = 1.8f;
  static constexpr int SLOTS = 36; // 9 on the hotbar, 27 in the bag
  struct Drop { std::string item; int n = 0, xp = 0; double t = 0; glm::vec3 from{0}, at{0}; float yaw = 0; }; // xp > 0: an orb
  struct In { int key = 0, button = 0; bool pressed = true; }; // an InputEvent: a key (Godot key code) or a mouse button
  struct Light { glm::vec3 at, colour; };                      // a torch's OmniLight3D (range 8, energy 1.3)

  Game* game = nullptr;
  Voxel vox;
  std::vector<nlohmann::json>& defs = vox.defs;
  Json saved; // the save of this record, read before the world was made (SandboxWorld::read)
  std::map<std::string, Item> items;
  Json recipes = Json::array();
  std::vector<Slot> inv = std::vector<Slot>(SLOTS);
  int sel = 0;
  bool open = false; // the bag and crafting screen
  int cursor = 0;    // the picked trade row
  Crafting bench;
  Hand hand;
  Mobs mobs;
  Bot bot;
  Realms realm;
  Bow bow;
  Survival life;
  SandboxWorld world;
  std::function<void()> ticked; // once a play tick before the body moves (Bot::resume: the auto-player's controls)
  bool mining = false, using_ = false; // the mine / use button is held (sandbox.gd `using`)
  glm::vec3 vel{0};
  bool on_floor = false;
  double day = 0.08; // 0 sunrise, 0.25 noon, 0.5 sunset, 0.75 midnight
  Json stats = {{"mined", Json::object()}, {"crafted", Json::object()}, {"placed", 0}, {"killed", Json::object()}, {"eaten", 0}, {"hurt", 0}, {"tamed", 0}};
  float last_dt = 1.0f / 60;
  double clock = 0; // seconds played (a double, as GDScript sums it)
  glm::ivec3 chest_at = NOWHERE;
  Village village; // the planned village (game/village.gd); empty = none
  Json repair = Json::object(), trades = Json::array();
  bool trading = false;
  bool hold_save = false; // the level editor changed blocks that are not saved yet: no autosave, no save on closing (stage 5c)
  glm::vec3 last_pos{0};
  GodotRng rng{0};
  Slot armour;
  FxBook fxbook; // status effect kinds and what gives them (effects.h): game/effects.json + the record's "effects"
  // what the renderer draws: the sky, ambient (sRGB), the sun (towards it) and its energy, fog; the torch lights
  glm::vec3 sky{0}, ambient{0}, sun_dir{0, 1, 0};
  float sun_energy = 1;
  glm::vec2 fog{30, 58};
  std::vector<Light> lights;

  glm::ivec3 _mine_cell = NOWHERE;
  double _mine_t = 0; // as GDScript sums it (sandbox.cpp _dig)
  float _dig_sfx = 0;
  std::vector<Drop> _drops;
  bool _lmb = false, _rmb = false;
  double _swing_t = 0;
  bool _was_ai = true;
  glm::vec3 _sky{0}, _amb{0}; // the record's day sky and ambient (sRGB)
  float _light_t = 0;
  bool _night = false;
  float _step = 0, _fall = 0;
  std::map<std::string, double> _said;
  bool _ui_dirty = true;
  float _name_t = 0, _msg_t = 0;
  std::string _msg;
  bool _open_was = false;
  Mesh _drop_mesh, _orb_mesh, _pile_mesh;
  GLuint _white = 0;
  static inline std::map<std::string, std::string> called; // item -> the name shown (items.json "called")

  // load_record's building: the save is read and the world made (any thread; GL objects promised)
  void prepare(const nlohmann::json& rec, const Json* keep = nullptr);
  void setup(Game& g); // the rest of sandbox.gd setup (render thread)
  void free_all();
  void spawn(glm::vec3 at);
  bool ready_to_show() const;
  void tick(float delta);
  void _mouse_sync(bool refocus = false);
  void _move(float delta);
  bool _on_ladder(glm::vec3 p) const;
  bool _hits(glm::vec3 p) const; // the body's box (lower while crouched: stance.h)
  bool _wet(glm::vec3 p) const;
  bool hits_box(glm::vec3 p, float r, float tall) const { return top_hit(p, r, tall) > -1e9f; }
  float top_hit(glm::vec3 p, float r, float tall) const;
  float land_y(glm::vec3 p, float r) const;
  glm::vec3 eye() const;
  glm::vec3 aim() const;
  glm::ivec3 feet() const;
  Voxel::Hit look() const;
  std::string held() const { return inv[sel].item; }
  const Item* item(const std::string& name) const { auto it = items.find(name); return it == items.end() ? nullptr : &it->second; }
  double mine_time(int id, const std::string& item) const;
  bool harvests(int id, const std::string& item) const;
  void _dig(float delta);
  void _break(glm::ivec3 cell, int id);
  void drop(const std::string& item, int n, glm::vec3 at);
  void orb(int n, glm::vec3 at);
  void attack(const MobP& c);
  void wear(int n);
  void _carry(float delta);
  bool place();
  bool use_press();
  bool toggle_door(glm::ivec3 cell);
  bool store(int i);
  bool fetch(int j);
  std::string compass() const;
  void tell(const std::string& text, float seconds = 2.5f);
  bool _inside(glm::ivec3 cell) const;
  MobP looked_at() const; // the creature under the crosshair within 30 m (a teleporter can tell it is being looked at)
  int count(const std::string& item) const;
  int add(const std::string& item, int n);
  bool put(Slot& s);
  bool take(const std::string& item, int n);
  void select(int i);
  void swap(int a, int b);
  bool near(const std::string& block) const;
  std::string lacks(const Json& r) const;
  Json listed() const;
  bool craft(const Json& r);
  bool _room(const std::string& item, int n) const;
  static std::string nice(const std::string& item);
  void set_open(bool on, const std::string& station = "", glm::ivec3 cell = NOWHERE);
  void input(const In& event, bool captured);
  void _day(float delta);
  bool night() const { return _night; }
  float daylight() const;
  void _torchlight(float delta);
  std::string name_line() const; // what _show writes in the held item's name spot
  Icon _block_icon(int id) const;
  Icon _cube_icon(int id) const;
  static Icon _shape_icon(const Json& rows, const Json& colours);
  void env(View& v) const; // the day's sky, ambient, sun and fog into a picture's environment
  void draw() const; // the world and the drops, between ps1_begin and ps1_end
  Json save() const;          // a live rebuild: everything the save file holds and the moment's state
  void load(const Json& j);   // after setup from the same dictionary
};

Mesh godot_mesh(bool quad, uint8_t alpha); // hand.cpp: Godot's BoxMesh / QuadMesh, size 1 (alpha 0: unshaded)

// game/hand.gd: the first-person arm over the world (after ps1_end: no depth test), cam = the camera's transform.
void hand_draw(const Game& g, const glm::mat4& cam);
void hand_arm(const Game& g, const glm::mat4& arm, float light, GLuint white, bool fist = true, bool grip = false);// hand.cpp: the one first-person arm (the sandbox hand, a held gun's "arm")

