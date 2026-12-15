#pragma once
// Base versus_fighting_core: a one-on-one bout of two bodies on a fight plane (walking sim: a fixed level or the endless
// world, flat or not: each fighter stands on the floor under it). Switched on by a record's "versus" object (absent:
// nothing changes); every number is in game/versus.json "defaults", the record's object merged over it, its "fighters"
// and "skills" adding or replacing kinds:
//   "versus": {"you": "kestrel", "foe": "dregmar",       the fighter kinds (game/versus.json "fighters"; "from" copies one)
//              "skill": "fair", "bot_skill": "sharp",    the opponent's skill level, the auto-player's (game/versus.json "skills")
//              "stage": {"width": 11, "camera": {distance, rise, spread}},   walls at the start's x +- width/2
//              "rounds": {"win": 2, "time": 60, "intro": 1.5, "between": 2.5},  rounds to win; s a round (0: none)
//              "input": {"motion": 18, "buffer": 8, "charge": 40, "keep": 8, "tech": 8},  steps: a motion's span, how
//                        long a finished motion waits for its button, back held to charge, a charge kept after letting
//                        go, the throw-break window
//              "scaling": {"per_hit": 0.85, "min": 0.4}, "start_gap": 2.6}
// A fighter kind: name, model (empty: the record's player body), health, walk, back, jump_up, jump_fwd, gravity, width
// (push box half width), stand / crouch hurt boxes [w, h], and "moves" {id: move}. A move: button (lp hp lk hk throw),
// stance (stand crouch air), motion ("236": directions as on a number pad, 6 toward the foe) or charge ("46": back held
// "charge" steps, then forward), frame data startup / active / recovery (steps), damage, hitstun, blockstun, hitstop,
// chip (share of damage through a block), push (m the foe slides), lunge (m/s forward in startup and active), box,
// level (mid: any block; low: crouch block; high: standing block), invuln [from, to] steps, launch [vx, vy] (into the air),
// down (steps knocked down), anti_air; a grab (grab true, range m: only on a standing or crouching foe, unblockable, the
// throw button within "tech" steps breaks it) with hold (steps held: a grapple), every / tick (damage while held), mash
// (presses to escape), swap (sides change).
// Keys: A / D (or the arrows) walk, W jumps, S crouches, holding back blocks (down-back blocks low); the key table's
// fight_lp U, fight_hp I, fight_lk J, fight_hk K, fight_throw L (where 16: the bout takes those keys, like the map screen).
// The opponent is always the AI (owner's rule); the player's fighter too while the auto-player plays. Both use one brain
// (Versus::brain) at a skill level, and it presses the same inputs (motions included) a human would.
// Events: round_start, round_won / round_lost, ko, time_up, versus_won / versus_lost (+ win), hit, blocked, combo (n),
// special (move), throw (move), tech, escape; achievements "/ev/versus_won", "/ev/special", "/ev/throw".
#include "actor.h"
#include "world.h"
#include <glm/glm.hpp>
#include <nlohmann/json.hpp>
#include <deque>
#include <memory>
#include <string>
#include <vector>

struct Game;

struct VsMove {
  std::string id, name, button, stance = "stand", motion, charge, level = "mid", clip = "attack";
  int startup = 5, active = 3, recovery = 10, hitstun = 15, blockstun = 10, hitstop = 6, down = 0, hold = 0, every = 20, mash = 0;
  float damage = 5, chip = 0.15f, push = 0.4f, lunge = 0, range = 1, tick = 0;
  glm::vec4 box{0.3f, 1, 0.8f, 0.4f};
  glm::ivec2 invuln{0};
  glm::vec2 launch{0};
  bool grab = false, swap = false, anti_air = false;
  bool special() const { return !motion.empty() || !charge.empty(); }
  int total() const { return startup + active + recovery; }
  float reach() const { return grab ? range : box.x + box.z; }
};
struct VsKind {
  std::string id, name, model;
  float health = 100, walk = 2.4f, back = 1.8f, jump_up = 8, jump_fwd = 2.6f, gravity = 28, width = 0.32f;
  glm::vec2 stand{0.6f, 1.7f}, crouch{0.6f, 1.0f};
  std::vector<VsMove> moves; // longest input first: a special before the normal on its button
};
struct VsSkill { float react = 16, think = 12, block = 0.45f, low = 0.5f, special = 0.25f, throws = 0.15f, tech = 0.25f, mash = 6, punish = 0.4f, aggro = 0.5f, jump = 0.05f, anti_air = 0.3f, walk_back = 0.15f; };

struct Versus {
  enum Btn { LP = 1, HP = 2, LK = 4, HK = 8, THROW = 16 };
  struct In { int dir = 5; unsigned held = 0; }; // dir: number pad, 6 toward the foe
  struct Fighter {
    VsKind kind;
    VsSkill skill;
    std::string skill_id;
    bool bot = true;
    float x = 0, y = 0, vx = 0, vy = 0, hp = 100, face = 1, floor = 0;
    std::string state = "stand"; // stand, crouch, air, move, hitstun, blockstun, down, held, holding
    int t = 0, stun = 0;         // steps in the state (or the move); steps of stun left
    const VsMove* move = nullptr;
    bool connected = false, blocking = false;
    int combo = 0, rounds = 0, mashed = 0, grabbed_at = -99;
    float scale = 1;
    std::deque<int> dirs;  // the last steps' directions, newest first
    int charge = 0, keep = 0;
    unsigned was = 0;      // buttons held last step
    // the brain
    std::deque<In> queue;  // inputs it has planned (a motion, a charge)
    int think_t = 0, seen_t = -1, hold_dir = 5, down_after = 0;
    bool will_block = false, rolled = false;
    std::string doing;
  };

  nlohmann::json cfg;
  Fighter f[2];       // 0 the player's (the game's body), 1 the opponent
  Actor foe_body;
  std::string state = "intro"; // intro, fight, end (a round's result), over (the match's)
  int round = 1, step_n = 0, freeze = 0, won_by = -1;
  float plane = 0, mid = 0, half = 5.5f, clock = 60, t = 0, acc = 0;
  bool ring_out = false; // "stage": {"ring_out": true}: no walls; walking stops at the edge, a hit that carries a fighter over it ends the round (event ring_out)
  std::string banner, last_move, aim; // aim: the achievement the auto-player goes for (Ach::aim)
  float banner_t = 0;
  GodotRng rng{11};

  static std::shared_ptr<Versus> make(const nlohmann::json& rec); // Game::prepare (off the render thread): files and the foe's model
  void setup(Game& g);                    // load_record, after the player is at the start
  static bool play(Game& g, float delta); // Game::physics in play: true = the bout took the step (the body is its own)
  void process(Game& g, float delta);     // Game::process: both bodies placed and posed
  void render() const;                    // Game::draw: the opponent
  glm::mat4 camera(const Game& g) const;  // main.cpp camera(): both fighters framed from the side
  void hud(const Game& g, uint8_t* px, int w, int h) const; // health bars, round pips, the timer, the banner
  std::string plan(const Game& g) const;
  // the rules, one fixed step (for checks too)
  void frame(Game& g, In mine);
  In human(const Game& g) const;
  In brain(Fighter& me, const Fighter& foe);
  bool motion_ok(const Fighter& me, const std::string& m) const;
  void begin_round(Game& g);
  float num(const char* group, const char* k, float fb) const;
  static nlohmann::json achievements(const nlohmann::json& rec, nlohmann::json list); // Ach::list: the bout's
};

void versus_checks(const nlohmann::json& tmpl);                    // --sim checks (at the end; versus_checks.cpp)
int versus_pic(const nlohmann::json& tmpl, const std::string& dir); // --sim versus_pic <dir>
