#pragma once
// guns_hitscan_projectile: one weapon system for both worlds (the block sandbox and a walking sim with "combat"),
// first or third person. Kinds are data (game/guns.json "kinds", a record's "guns" "kinds" add or replace some):
//   instant hit (speed 0) or a projectile (speed > 0: gravity, bounce, fuse, blast), damage with falloff (full to
//   "near", "far_mul" of it at "range", or immediately past "near" with "step_falloff"), "pellets", "pierce" (bodies a shot passes through; walls always stop it),
//   fire rate "rpm" and "mode" semi | auto | burst ("burst" shots), magazine "mag" and "reload" s, "ammo" kind,
//   spread "spread" deg + "bloom" a shot (up to "bloom_max", back at "recover" deg/s) + "move_add" at run speed +
//   "air_add", x "first_mul" on the first shot, x "crouch_mul" crouched; "pattern" [[pitch, yaw], ...] a fixed spray (reset after "pattern_reset" s), "zoom" the sights. With "move_deadzone" (m/s), ground movement adds no error below
//   the threshold and airborne error replaces ground movement error. Recoil "kick" (pitch deg a shot) and "kick_yaw", eased back at
//   "kick_back" deg/s; "thrown" (no magazine: one from the ammo a throw); "blast" radius and "blast_dmg" (x (1-d/R)^2,
//   none through a wall, the thrower too unless "self": false); "effect" a status effect a hit gives (effects.h spec);
//   "draw" s to bring it out. Hit zones by the height of the hit on the body: guns.json "zones" [name, from, mul].
// A record switches it on with "guns" (absent: nothing changes):
//   "guns": {"carry": ["sidearm", "frag"], "ammo": {"light": 60}, "kinds": {...}, "player_hit_zones": true,
//            "pickups": [{"ammo": "light", "n": 30, "at": [x, y, z]}, {"gun": "scatter", "at": [x, y, z]}],
//            "armed": {"zombie": {"gun": "sidearm", "every": 1.5, "range": [0, 16]}},  creatures that fire a kind
//            "levels": {"repeater": [{"kills": 8, "dmg": 4, "rpm": 700, "mag": 40}, ...]}}   weapon upgrade levels: entry i is
//            level i + 2, its numbers over the kind's; reached by "kills" with it (absent: only bought, a pack item's
//            "upgrade": "<kind>", pack.h). Event gun_level (the kind), so "/ev/gun_level" counts every level gained.
// A player's shot, blast or thrown charge also breaks a breakable body (physics.h).
// Walking sim: the left button fires, R reloads, 1-9 pick the carried slot. Block sandbox: the kinds and ammo are bag
// items (carry/ammo go in the bag on a new world); a held gun fires with the mine button, R reloads, the hotbar
// switches. Stats for achievements in the world's stats: /shots, /hits, /head (head hits), /blasted (bodies hurt by a
// blast), /killed as before.
#include "sandbox.h"
#include <array>

struct GunKind {
  struct Zone { std::string name; float from = 0, mul = 1; };
  std::string id, name, mode = "semi", ammo, colour = "#303438";
  std::string held_glb, pickup_glb;
  std::string sfx;           // "sfx": this gun's shot sound (its class: pistol, rifle...); "" the record's "shoot"
  std::string sheet;         // "sheet": its picture (the first of the list's files that exists: its own, then its class's), on its sides
  Json effect;
  float dmg = 10, rpm = 300, spread = 1, bloom = 0, bloom_max = 0, recover = 8, move_add = 0, air_add = 0, first_mul = 1;
  float move_deadzone = 0;
  float crouch_mul = 1, zoom = 0, pattern_reset = 0.35f; // spread x when crouched; the sights' zoom (0: the record's "ads"); the spray's reset pause (s)
  std::vector<glm::vec2> pattern;                       // recoil-spray-pattern: [pitch, yaw] deg a shot in order, the second half repeating (empty: random kick)
  glm::vec2 pattern_at(int i) const { const int n = (int)pattern.size(), h = n / 2; return pattern[i < n ? i : h + (i - n) % std::max(1, n - h)]; } // the player's and the bots' one spray
  float range = 80, near = 20, far_mul = 0.5f, reload = 1.5f, draw = 0.3f, kick = 0, kick_yaw = 0, kick_back = 8;
  float speed = 0, gravity = 0, bounce = 0, fuse = 0, blast = 0, blast_dmg = 0, size = 0.12f;
  int pellets = 1, pierce = 1, mag = 0, burst = 3;
  bool thrown = false, self = true, step_falloff = false, hold_kick = false, burst_alt = false;
  int reserve = 0, slot = 0, pattern_fixed = 0;
  float armor_pen = 1, pen_power = 0, kill = -1, speed_mps = 0, pattern_jitter = 0, shell_s = 0, zoom_spread = -1;
  std::vector<float> zooms;
  Json melee;
  float melee_dmg(bool repeat, bool stab, bool back) const;
  std::vector<Zone> zones; // highest first
  float falloff(float t) const {
    if (t <= near || range <= near) return 1.0f;
    return step_falloff ? far_mul : 1.0f + (far_mul - 1.0f) * std::min(1.0f, (t - near) / (range - near));
  }
  const Zone& zone(float share) const;
  float movement_spread(glm::vec3 velocity, bool airborne) const;
};

struct Guns {
  struct Shot { glm::vec3 p, v, at; std::string kind; double t = 0; int bounces = 0; const Mob* by = nullptr; bool rest = false; float mul = 1; };
  class Projectiles {
    static constexpr size_t capacity = 64;
    std::array<Shot, capacity> slots{};
    // Active slots come first, in firing order. A released slot returns to the free tail.
    std::array<uint8_t, capacity> order{};
    size_t count = 0;

  public:
    Projectiles();
    size_t size() const { return count; }
    bool empty() const { return count == 0; }
    const Shot& operator[](size_t i) const { return slots[order[i]]; }
    Shot& operator[](size_t i) { return slots[order[i]]; }
    Shot* acquire();
    void release(size_t i);
  };
  struct Line { glm::vec3 a, b; double t; };
  struct Pickup { std::string ammo, gun; int n = 0; glm::vec3 at; };
  Game* game = nullptr;
  std::map<std::string, GunKind> kinds;
  Json called = Json::object();
  std::vector<std::string> carry; // the walking sim's slots (the sandbox: the hotbar)
  int sel = 0;
  std::map<std::string, int> mag, ammo; // rounds in each kind's magazine; the walking sim's reserve by ammo kind
  bool magazines = true, manual_reload = true, empty_reload = true;
  std::map<std::string, int> clip_sizes;
  std::map<std::string, float> reload_times;
  bool trigger = false, reload_key = false; // this step's controls (the human's buttons, or the auto-player's)
  bool _was = false, _r_was = false, burst_on = false, alt_was = false;
  const Mob* _ai_t = nullptr; float _ai_on = 0, _ai_off_t = 0; glm::vec2 _ai_off{0}, _ai_want{0}; uint32_t _ai_rng = 12345; // the auto-player's bot-skill hand in a tactical match (_bot)
  std::string _held; // the kind in hand last step (a change: draw time)
  int _left = 0, _first = 1;
  std::map<const Mob*, double> impact_t; int impacts = 0; // a shooter's (null: the player's) last wall-impact sound; how many played (checks)
  double _shot_t = -1e9, clock = 0, next_t = 0, reload_t = 0, draw_t = 0, bloom = 0, kick = 0, kick_yaw = 0, hit_t = 0;
  int hit_kind = 0;                              // the last hit mark: 0 body, 1 head, 2 a kill (the HUD's colours: the record's "hit_marks")
  float assist = 0, assist_range = 40; // auto-aim ("auto_aim": {"cone": deg, "range": m}): a shot within the cone of a foe in sight goes to it
  Projectiles flying;
  std::vector<Line> lines;
  std::vector<Pickup> pickups;
  std::string doing; // the auto-player's words ("" when the gun has nothing to do)
  int spray = 0;                                 // shots into the current spray (the pattern's index)
  bool pick_by_key = false;                      // weapon-drop-pickup (tactical.h "drops"): floor guns wait for the use key, not a touch
  std::map<const Mob*, bool> head_last;          // each body's last gun hit was on the head (the kill feed's mark)
  bool player_head = false;                      // the player's last hit taken was on the head
  std::map<const Mob*, bool> wall_last;
  bool player_wall = false;
  int last_sel = -1, wallbangs = 0;
  float crouch_h = 0.7f;
  double swing_t = -1e9;
  nlohmann::json levels;                       // the record's "levels"
  std::map<std::string, GunKind> base;         // each kind at level 1
  std::map<std::string, int> level, kills;     // a kind's level (absent: 1); kills with it
  bool can_level(const std::string& kind) const; // a next level in "levels"
  bool level_up(const std::string& kind);      // its next level's numbers on (false: none)
  GodotRng rng{7};

  struct ReloadWindow {
    float start = 0, end = 0;
    bool contains(float progress) const { return start < end && progress >= start && progress <= end; }
  };
  ReloadWindow reload_good, reload_perfect;
  float reload_quick_seconds = 0, reload_jam_seconds = 0, reload_bonus_damage = 1;
  bool reload_attempted = false, reload_jammed = false;
  double reload_feedback_until = 0;
  std::string reload_feedback;
  std::map<std::string, int> boosted_rounds;

  static void load(Game& g);                      // load_record (after the sandbox / arena set up): g.guns from rec["guns"]
  static void add_items(Sandbox& b, const nlohmann::json& rec); // Sandbox::prepare: the kinds and ammo as bag items
  Mobs* mobs() const;
  const GunKind* cur() const;                     // the weapon in hand (nullptr: none)
  bool armed() const { return cur() != nullptr; }
  int reserve(const GunKind& k) const;            // ammo not in the magazine (no ammo kind: endless)
  bool unlimited_reserve(const GunKind& k) const;
  bool spend(const GunKind& k, int n);
  int clip_size(const GunKind& k) const;
  float reload_seconds(const GunKind& k) const;
  int in_mag(const GunKind& k);
  void begin_reload(const GunKind& k);
  void finish_reload(const GunKind& k, bool perfect = false);
  void attempt_reload(const GunKind& k);
  float reload_progress(const GunKind& k) const;
  void pick(int slot);                            // walking sim: a carried slot to hand (a reload in progress stops)
  glm::vec3 step(glm::vec3 want, float delta);    // walking sim play step: the auto-player's aim, then tick
  void tick(float delta);                         // one play step: controls, firing, reloads, shots in flight, pickups
  void fire(const GunKind& k, glm::vec3 from, glm::vec3 dir, const Mob* by, float cone, float mul, float projectile_mul = 1);
  void trace(const GunKind& k, glm::vec3 from, glm::vec3 dir, const Mob* by, float mul, bool knock);
  float wall(glm::vec3 from, glm::vec3 dir, float len) const; // metres to the first solid (len: none)
  bool clear(glm::vec3 a, glm::vec3 b) const;
  void hurt_at(const GunKind& k, const MobP& c, glm::vec3 at, glm::vec3 from, float dmg, bool knock, bool mine = true); // mine: counted in the player's stats
  void _fly(double dt);
  template <class F> static bool bounce(F solid, glm::vec3& p, glm::vec3& v, glm::vec3 step, float k) {
    for (int a = 0; a < 3; a++) {
      glm::vec3 q = p;
      q[a] += step[a];
      if (solid(q)) v[a] = -v[a] * k;
      else p[a] = q[a];
    }
    v *= 0.8f;
    return glm::length(v) < 1.3f;
  }
  void _explode(const GunKind& k, glm::vec3 at, const Mob* by, float mul = 1);
  glm::vec3 _bot(glm::vec3 want);
  bool in_range(const Mob& c) const;
  std::string bot_gun() const;                    // the sandbox auto-player: the bag's best gun with rounds ("" none; never a blast)              // the sandbox auto-player: a gun in hand with rounds, the creature in its reach and in sight
  std::string plan() const;                       // the plan line's weapon part
  void render() const;
  void hud(uint8_t* px, int w, int h) const;
  nlohmann::json save() const;
  void restore(const nlohmann::json& j);
};

// A blast at a point (a projectile's or thrown charge's, and the bow's burst arrow): every creature within the radius
// takes dmg, x (1 - d/R)^2 unless flat; the player too when `player`; nobody behind a wall when `walls`. Returns how
// many bodies it hurt.
int gun_blast(Mobs& m, glm::vec3 at, float radius, float dmg, bool flat, bool player, bool walls, const Json& effect = Json());
bool gun_creature_fire(Mobs& m, Mob& c, const Json& attack); // a creature's attack {"gun": kind}: fired at the player (false: no guns)
void gun_checks(const nlohmann::json& tmpl);                 // --sim checks (sim.cpp, at the end)
int gun_pic(const nlohmann::json& tmpl, const std::string& dir); // --sim gun_pic <dir>

void gun_aim(const Game& g, glm::vec3& from, glm::vec3& dir, float range); // the shot's start and direction (an orbit camera: its reticle, orbit.h aim_at)

// D7: a gun model with its sheet projected on each part's two widest sides (the sheets are not painted to the models' UVs),
// made once and kept; "" sheet: the plain model. Guns::load makes them at loading, never in play.
const Model* gun_model(const std::string& glb, const std::string& sheet);
bool gun_held_draw(const GunKind& k, const glm::mat4& grip); // the held model with its sheet at a grip (the player in third person, every bot): false when it has none
