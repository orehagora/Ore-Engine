#pragma once
// game/game.gd: one game from a record: level, player, camera, rules, title menu, pause menu and the auto-player.
// Everything that differs between games is a value in the record or in library/tune.json, not code. The block sandbox
// (stage 4b) plugs in where game.gd has `box`. Function names are game.gd's.
#include "actor.h"
#include "doomer_state.h"
namespace Doomer { struct Runtime; }
#include "motion.h"
#include "gd.h"
#include "worldgen.h"
#include "units/ground_move.h"
#include <functional>
#include <memory>
#include <map>
#include <set>

namespace AirJump { struct State; }
struct Sandbox;
struct Rides;    // vehicle.h: the record's "vehicles"
struct AchState; // achievements.h
struct Waves;    // waves.h: enemy waves and the director (wave_spawner_director)
struct Arena;    // combat.h: the walking sim's health and creatures (walking_sim_combat_core)
struct ProgState; // progress.h
struct Pieces;    // pieces.h: doors, keys, switches, lifts... (placed_levels_keys_switches)
struct Orbit;     // orbit.h: the record's "orbit" (third_person_camera_and_aim)
struct Physics;   // physics.h: the record's "physics" (rigid_body_and_ball_physics)
struct Guns;      // guns.h: the record's "guns" (guns_hitscan_projectile)
struct ClockState; // clock.h: the world clock, calendar and weather (null: the record has no "clock")
struct TrigState; // triggers.h
struct CursorState; // cursor.h: the free cursor, its camera, picking and selection (cursor_world_picking)
struct TopDown;   // top_down.h: the record's "top_down" (top_down_mode)
struct MapState;    // map.h: minimap, map screen, compass, fog of war, area names (maps_radar_fog)
std::string user_file(const std::string& name); // a file Godot keeps under user:// (beside the scratch library in an automated run)

// The CharacterBody3D game.gd moves: a capsule 0.3 m round and 1.7 m tall, against the level's boxes and the ground.
struct Body {
  glm::vec3 position{0}, velocity{0};
  bool on_floor = false, on_wall = false;
};

// A level's or a chunk's moving creature (ps1/ps1_creature.gd motion, game/motion.cpp).
struct Creature {
  Chunk chunk; // {INT_MIN, 0}: a fixed level's item
  int item;
  Motion m;
};

// A used part turning open (game.gd's tween: rotation_degrees + use.rot over 0.6 s, TRANS_BACK).
struct Turn {
  Chunk chunk;
  glm::vec3 at;
  int node;
  glm::vec3 from, to; // rotation in degrees (YXZ)
  float t = 0;
};

// Game events (game.gd's signals): every listener in the order added (the bases that hear the game: achievements,
// triggers), then the sink (whoever runs the game: the worker posts to the shell, a check collects). Assigning a
// function sets the sink; load_record clears the listeners and each base adds its own again (one of each kind).
struct Ears {
  using Fn = std::function<void(const std::string&, const std::string&)>;
  Fn sink;
  std::vector<std::pair<std::string, Fn>> list;
  void operator()(const std::string& e, const std::string& w) const {
    for (auto& [name, f] : list) f(e, w);
    if (sink) sink(e, w);
  }
  Ears& operator=(Fn f) { sink = std::move(f); return *this; }
  explicit operator bool() const { return sink || !list.empty(); }
  void add(const std::string& name, Fn f) { // one per name: a second add replaces the first
    for (auto& l : list)
      if (l.first == name) return void(l.second = std::move(f));
    list.push_back({name, std::move(f)});
  }
  size_t count(const std::string& name) const {
    size_t n = 0;
    for (auto& l : list) n += l.first == name;
    return n;
  }
};

namespace PlatformFight { struct State; }
namespace PM { struct Session; }
namespace Floodworks { struct State; }

struct Game {
  std::shared_ptr<Doomer::Runtime> doomer;
  const Doomer::HudState* doomer_hud() const;
  bool doomer_action(Doomer::HudAction action);
  void doomer_input(glm::vec2 movement, bool jump, bool fire, bool reload);
  void doomer_pause(bool on);
  void doomer_tick();
  static constexpr float EYE = 1.6f, TURN = 2.0f, LOAD_MIN = 1.6f;
  static constexpr int MAP = 96;
  struct Level { nlohmann::json rec; World level; WorldGen gen; bool has_gen = false; Actor body; std::shared_ptr<Sandbox> box; std::shared_ptr<Arena> arena; std::shared_ptr<Rides> rides; std::shared_ptr<Physics> phys; std::shared_ptr<struct Swim> swim; std::shared_ptr<struct Roads> roads; std::shared_ptr<struct Race> race; std::shared_ptr<struct Versus> versus; std::shared_ptr<struct Sections> sect; };

  nlohmann::json rec, tune, memory;
  bool ai = true;
  float look_speed = 0.003f;
  bool invert_y = false;
  std::string state = "title";
  int wins = 0, stuck_waits = 0, discoveries = 0, intensity = 0, falls = 0; // falls: put back after falling out of the world
  nlohmann::json boss_tries = nlohmann::json::object();
  Body player;
  glm::vec3 want{0};
  World level;
  WorldGen gen;
  bool has_gen = false;
  std::shared_ptr<Sandbox> box; // the block sandbox (game/sandbox.gd), when the record's genre is "Block sandbox"
  std::shared_ptr<Arena> arena; // a walking sim record with "combat": health, creatures, drops (combat.h)
  std::shared_ptr<Waves> waves; // a record with "waves" (waves.h), in either world
  std::shared_ptr<struct Rts> rts; // rts.h: sides, units, structures, research (null: the record has no "rts")
  std::shared_ptr<struct Towers> towers; // towers.h: lanes, towers, lives (null: the record has no "towers")
  std::shared_ptr<struct XcWorld> xc; // extras_c.h: the small mechanics a record's keys switch on (null: none)
  std::shared_ptr<struct Match> match; // match.h: teams, rounds, objectives (null: the record has no "match")
  std::shared_ptr<struct Tac> tac; // tactical.h: agents, kits, the buy phase, the half-time swap (null: the record has no "tactical")
  std::shared_ptr<Rides> rides; // the vehicle mover (vehicle.h), when the record has "vehicles"
  std::shared_ptr<Physics> phys; // balls and boxes (physics.h) when the record has "physics", in either world
  std::shared_ptr<struct Board> board; // board.h: ramps, tricks, rail grinds and a combo score for a board ride kind (null: the record has no "board")
  std::shared_ptr<struct Sport> sport; // sport.h: two teams of AI players round the physics ball (null: the record has no "sport")
  std::shared_ptr<struct Shot> shot; // shot.h: an aimed, powered strike on a physics body (null: the record has no "shot")
  std::shared_ptr<struct Swim> swim; // swim.h: deep water, swimming, diving, breath (null: the record has no "swim")
  Actor body;
  float body_yaw = 0;
  bool fp = false;
  float yaw = 0, pitch = 0;
  std::string hud;   // _hud.text
  bool hud_visible = true;
  float hud_t = 0;
  bool speedrun_timer_enabled() const { return _speedrun_timer; }
  double speedrun_seconds() const { return _speedrun_seconds; }
  std::string speedrun_time_text() const;
  bool load_visible = false;
  float load_alpha = 0, load_t = 0;
  std::string transfer_screen; // active campaign loading presentation; "passage" stays in the room view
  // the pause menu (game/pause.gd): the game's own, or in the block sandbox box.pause (one panel at a time, so one set of values)
  bool pause_on = false, pause_key_was = false;
  unsigned confirm_was = 0;
  int page = 0; // 0 none, 1 controls, 2 options
  int pause_scroll = 0; // the controls page first row shown (hud.cpp: W/S, the wheel)
  std::string said;
  nlohmann::json options = {{"look", 1.0}, {"invert_y", false}, {"view", 4}, {"volume", 1.0}};
  std::vector<Creature> creatures;
  std::vector<Turn> turns;
  std::function<float(float, float)> test_ground; // a feel measurement's own ground (no world, no fixed level)

  // what the game says to the stream (game.gd's signals) and the human's input
  GodotRng* rng = nullptr;
  std::function<void(const std::string&)> sfx, status;
  Ears happened;
  // positional_audio: a world sound placed by direction and distance from the listener ("positional_audio": {"range": 40,
  // "fall_db": 24, "wall_db": 8, "behind_db": 2}); quieter with distance, duller through a wall, panned left / right.
  // Absent: a plain sfx(id). Shortcut: stereo pan only (above / below are not told apart).
  void sfx_at(const std::string& id, glm::vec3 at);
  // the one named-flag store (walking sim, block sandbox, triggers, level pieces, dialogue, bosses, waves); new each record,
  // saved through Progress when the record has "saves" (its part "flags")
  std::set<std::string> flags;
  bool flag(const std::string& f) const { return flags.count(f) > 0; }
  void set_flag(const std::string& f, bool on = true) { on ? (void)flags.insert(f) : (void)flags.erase(f); }
  // the one key table: action -> SDL scancode, from key_actions() and the record's "keys": {action: key name}
  struct KeyAction { const char* action; const char* key; int where; const char* says; bool (*live)(const Game&); int span = 1; bool fixed = false; }; // where: 1 walking sim, 2 block sandbox, 4 in a vehicle (on foot keys do not act there),
  // 8 on the open map screen (it takes the keys), 16 a versus bout, 32 a card offer, 64 a conversation's replies, 128 the MORE
  // ACTIONS panel; span: that many keys from `key` (1-5); fixed: on the page's fixed lines (claimed, not listed).
  // engine/judging/KEYS.md lists them.
  static const std::vector<KeyAction>& key_actions();
  static const KeyAction* key_row(const std::string& action);
  static int dkey(const std::string& action); // its default scancode (checks of a human press use it, never the auto-player)
  static bool normal_key(int scancode); // the owner's play keys: Q W E R T A S D F G Z X C V B 1-5, Left Shift, Left Alt, Left Ctrl
  static bool right_play_key(int scancode); // extra action keys for games with menu-only mouse use
  bool keyboard_only_play() const;
  static bool kept_key(int scancode);   // kept as they were: Space, Tab, F12 (the key list)
  void settle_keys(); // the end of load_record: two live actions on one key where both act -> the later one moves (game.cpp)
  bool keys_shown = false, keys_was = false; // the key list on screen (key "keys")
  std::vector<std::string> overflow;         // live actions that fit on no key or chord: on the MORE ACTIONS panel
  std::set<int> chords;                      // the chords bound in this game (a plain key does not fire under them)
  bool panel_open = false, panel_was = false, panel_digit[5] = {};
  int panel_page = 0, fire_t = 0;
  std::string fire; // the action picked on the panel: held for the step it was picked and the next
  void panel_pick(int i);
  int modal() const; // the contexts open now (8 the map screen, 16 a bout, 32 a card offer, 64 a reply list, 128 the panel): they take their keys
  std::map<std::string, int> keymap; // action -> scancode (+512 x modifier for a chord; 0: on the panel)
  int bind(const std::string& action) const;
  int key(const std::string& action) const;     // its scancode (the default before a record is loaded; 0: no such action or on the panel)
  int key_mod(const std::string& action) const; // the chord's modifier scancode, else 0
  bool press(const std::string& action, int i) const; // the i-th key of its span is down (and its chord's modifier)
  bool held(const std::string& action) const { return press(action, 0); }
  std::string key_name(const std::string& action) const; // "E", "LEFT SHIFT+Q", "B 2" (on the panel; for hints)
  std::vector<std::string> key_lines() const; // the keys of this record's live actions ("E: TALK / GET IN", "1-9: GUN SLOTS"), for the controls page and the key list
  nlohmann::json relay_key_overrides = nlohmann::json::object();
  std::string relay_rebind, relay_key_message;
  bool capture_relay_key(int scancode);
  void reset_relay_keys();
  // several things answer the use key: each says how near its thing is every step (INF: none), the nearest one wins
  std::map<std::string, float> use_near;
  bool use_mine(const std::string& who, float d) {
    use_near[who] = d;
    for (auto& [w, e] : use_near) if (w != who && e < d) return false;
    return d < 1e29f;
  }
  // achievements.cpp: live play only (Ach::on in the game worker; null in sims and checks). The first achievement not
  // earned yet, for the auto-player: "Goal: Hard Metal 0/1", its plan, its counter now ("" and 0 when all are earned)
  std::shared_ptr<AchState> ach;
  std::shared_ptr<ProgState> prog; // progress.h: continue points and saves (null: the record has no "saves")
  std::shared_ptr<Pieces> pieces;  // pieces.h: a level's items with "kind" (null: none)
  std::shared_ptr<Orbit> orbit;    // orbit.h: the third-person orbit camera (null: the record has no "orbit")
  std::shared_ptr<struct Stance> stance; // stance.h: sprint, crouch, prone, stamina (null: the record has no "stances")
  GroundMove::StaminaPool jump_stamina; // used only when jump_stamina_cost is positive and there is no stance pool
  double jump_stamina_cost = 0;
  float stand = 1;                 // the body's height now as a part of standing (stance.h; 1 without one)
  std::shared_ptr<Guns> guns;      // guns.h: weapons (null: the record has no "guns")
  std::shared_ptr<ClockState> clk; // clock.h
  std::shared_ptr<TrigState> trig; // triggers.h: triggers, scenes, timed prompts (null: the record has no "triggers")
  std::shared_ptr<CursorState> cursor; // cursor.h (null: the record has no "cursor")
  std::shared_ptr<struct Plat> plat; // platformer.h: the record's "platformer" move set (null: none)
  std::shared_ptr<struct Pace> pace; // pace.h: the record's "bot": {"pace": "human"} or "built_until" (null: the fast pace)
  double human_s = 0, bot_s = 0; // this unit's play time by who held control (the human time log at its goal)
  std::shared_ptr<AirJump::State> air_jump; // standard and block movers
  std::shared_ptr<struct Trav> trav; // traverse.h: the record's "traverse" (double jump, glide, falls, rails; null: none)
  std::shared_ptr<struct Side> side; // side.h: the 2D side view on one plane (null: the record has no "side")
  std::shared_ptr<PlatformFight::State> platform_fight;
  std::shared_ptr<PM::Session> moba;
  std::shared_ptr<Floodworks::State> floodworks;
  std::shared_ptr<struct Versus> versus; // versus.h: the record's "versus" (a one-on-one bout); null without one
  std::shared_ptr<TopDown> top;    // top_down.h: the top-down camera and ground-plane walk (null: no "top_down")
  std::shared_ptr<struct QuestState> quest; // quest.h: quests and missions (null: the record has no "quests")
  std::shared_ptr<MapState> map;       // map.h (null: the record has no "map"); after gen: its picture job reads gen and goes first
  std::shared_ptr<struct Scroll> scroll; // scroll.h: the stage runs forward on its own (null: the record has no "scroll")
  std::shared_ptr<struct Cams> cams; // cams.h: fixed camera zones and a bank of security cameras (null: no "cams")
  std::string ach_goal, ach_plan;
  double ach_have = 0;
  std::shared_ptr<struct UiState> ui; // ui_kit.cpp: the record's "ui" (HUD widgets, panels, screen mode); null without one
  std::shared_ptr<struct Pack> pack;  // pack.cpp: the record's "pack" (bag, wallet, shops); null without one
  std::shared_ptr<struct TalkState> talk; // talk.h: the record's "talk" (conversations); null until a record has one
  std::shared_ptr<struct CharBuild> cb; // charbuild.cpp: the record's "character" (levels, skills, abilities); null without one
  std::shared_ptr<struct EconState> econ; // economy.h: the record's "economy" (management_economy); null without one
  std::shared_ptr<struct Snap> snap;       // snap.h: floors, walls and ramps snapped to a grid (null: the record has no "snap")
  std::shared_ptr<struct Factory> factory; // factory.h: machines, belts, power (null: the record has no "factory")
  std::shared_ptr<struct XbState> xb; // extras_b.h: the record's "extras_b" (small mechanics); null without one
  std::shared_ptr<struct AbilState> abil; // abilities.h: effects as data (null: the record has no "abilities")
  std::shared_ptr<struct Loot> loot; // loot.h: the record's "loot" (drop tables, rarity, affixes); null without one
  std::shared_ptr<struct RunState> run; // run.h: the record's "run" (generated floors, the run, unlocks); null without one
  std::shared_ptr<struct Race> race; // race.h: the record's "race" (checkpoints, laps, rivals); null without one
  std::shared_ptr<struct ExState> ex; // extras_a.h: the record's select, carry, replay, ... keys (null without one)
  std::shared_ptr<struct Xi> xi;     // extras_i.h: fourteen more small mechanics on their own record keys; null without any
  std::shared_ptr<struct Xj> xj;     // extras_j.h: seven small mechanics (real-time pause, bullet time, treasure maps, ...); null without any
  std::shared_ptr<struct Xk> xk;     // extras_k.h: fourteen more small mechanics on their own record keys; null without any
  std::shared_ptr<struct Xg> xg;     // extras_g.h: mechanics with no code before (difficulty, magic, chase...); null without any
  std::shared_ptr<struct Xf> xf;     // extras_f.h: fourteen small mechanics on their own record keys; null without any
  std::shared_ptr<struct ExtrasE> xe; // extras_e.h: the mechanics of MECHANICS_TO_CODE 61-75 (null: the record has none of their keys)
  std::shared_ptr<struct Xh> xh;     // extras_h.h: twelve small mechanics on their own record keys; null without any
  std::shared_ptr<struct Seats> seats; // seats.h: the record's "seats" (local multiplayer, split screen, hot seat); null without one
  std::shared_ptr<struct Squad> squad; // squad.h: the record's "squad" (allies, orders, downed and revive); null without one
  std::shared_ptr<struct Stalker> stalker; // stalker.h: the record's "stalker" (one hunter, static, sanity, the catch); null without one
  std::shared_ptr<struct Adv> adv; // adventure.h: the record's "adventure" (hotspots, use-with, combine, evidence); null without one
  std::shared_ptr<struct Stealth> stealth; // stealth.h: guards' sight, hearing, alert levels, takedowns (null: the record has no "stealth")
  std::shared_ptr<struct LifeState> life; // life.h: the record's "life" (residents' needs, schedules, friendship); null without one
  std::shared_ptr<struct Roads> roads; // roads.h: the record's "roads" (road graph, traffic, people, wanted level); null without one
  std::shared_ptr<struct BuildState> build; // build.h: the record's "build" on the cursor's grid (grid_build_mode); null without one
  std::shared_ptr<struct BattleState> battle; // battle.h: the record's "battle" (turns on the effect units); null without one
  std::shared_ptr<struct CardState> cards; // cards.h: the record's "cards" (a deck on a battle unit); null without one
  std::shared_ptr<struct TacState> tactics; // tactics.h: the record's "tactics" (the battle on a grid); null without one
  std::shared_ptr<struct PartyState> party; // party.h: the record's "party" (creatures caught and kept); null without one
  std::shared_ptr<struct ExtrasD> xd; // extras_d.h: fifteen small mechanics by record key (null without any)
  std::shared_ptr<struct Sections> sect; // sections.h: the record's "sections" (stretches on a ride, a ship or a helper body); null without one
  std::shared_ptr<struct Relay> relay;
  std::shared_ptr<struct StandIn> sti; // standin.h: mechanics drawn with stand-in models until theirs exist (null without their keys)
  std::function<void(bool)> mouse; // stream.gd _mouse: capture or free the mouse
  const uint8_t* keys = nullptr;   // SDL scancodes held
  bool typing = false, accept = false; // _typing(); ui_accept just pressed
  bool pad = false, input_noted = false; // the shell has a controller (core/pad.h); this load's input notice shown
  float input_note_t = 0;                // the input notice's seconds left on screen
  static std::string input_notice(const nlohmann::json& rec, bool pad); // the record's "input" (controller / keyboard) as the first-play notice

  static Level prepare(const nlohmann::json& rec, const Json* keep = nullptr); // load_record's building (off the render thread); keep: a sandbox's live state
  void ready();                                    // _ready: bot memory, pause options
  void load_record(Level&& l);
  void physics(float delta);                       // _physics_process
  void process(float delta, glm::vec3 cam);        // creature motion and tweens, every drawn frame
  void look(glm::vec2 rel);
  void set_ai(bool on);
  void set_pause(bool v);                          // pause.gd set_on
  std::string music_now() const; // the record's "music" in play; "music_by": {"title": id, "paused": id, "<ui var>": id while it is not 0} (first match)
  void apply_options();
  void save_options() const; // pause.gd: user://sandbox_options.json
  bool boss_may_fall(const std::string& boss, int player_level = 0, int boss_level = 0);
  glm::vec3 goal();
  bool nav_bot() const; // the record's "nav": {"bot": true} written out: the auto-player walks and closes on foes by creature_navigation
  void draw(const glm::mat4& view) const;          // the level, the chunks, the body in third person
  void free_all();
  nlohmann::json save() const;
  void load(const nlohmann::json& j);
  static std::string game_name(const nlohmann::json& r);
  static std::string named_title(const std::string& prompt); // the known game a prompt names (a genres.json alias), "" none
  void edit_level(World&& w);    // stage 5c, the level editor: its fixed level built again from the edited record
  void edit_chunks(glm::vec3 at); // the endless world's chunks (and their creatures) around the edit camera
  glm::vec3 glance() const { return _glance; }
  const std::string& dest_kind() const { return _dest_kind; }
  glm::vec3 dest() const { return _dest; }
  std::string plan(); // "Goal: ... Plan: ..." from the auto-player's state now (reads only: never changes the game)
  // The one main menu (owner decision 10), shown where PRESS START was: NEW GAME, and CONTINUE when this game has saved
  // progress. A record's "next" (a prompts.json game key) is the level after its goal; the game is known by the record
  // it started from (`chain`), and user_file("levels.json") keeps {chain: the level reached}.
  std::string chain;
  int menu_sel = 0;
  bool approved_play_armed = false;
  bool approved_pointer_mode = false;
  // A record's "front": [{"title", "items": [{"text", "set": {record keys}, "level": prompt, "locked"}], "bot": i}]:
  // pages after NEW GAME (an episode, a skill); the last pick loads the level with every pick's keys, behind the loading screen.
  int front = -1;
  nlohmann::json front_set;
  std::vector<std::string> menu_items() const;
  void menu_choose(int i); // keys, the mouse (hud_click) or the auto-player picked item i
  bool tactical_hub() const;
  bool tactical_back();
  void show_tactical_hub();
  std::vector<std::string> tactical_menu_items() const;
  std::vector<std::string> tactical_menu_info() const;
  std::vector<std::string> tactical_tabs() const;
  int tactical_tab_count() const { return (int)tactical_tabs().size(); }

private:
  void open_chamber_select();
  bool relay_result(float delta);
  void tactical_menu_choose(const std::string& item);
  bool _cont = false, _confirm = false, _up = false, _down = false;
  int _go = 0; // 1: a level asked for is being made; 2: it is on screen, play starts when the loading screen ends
  bool _speedrun_timer = false;
  bool _carry_speedrun_timer = false;
  double _speedrun_seconds = 0;
  nlohmann::json _want; // the level asked for, loaded at the next step (never inside the sandbox's own tick)
  bool _has_progress() const;
  void _menu();
  void _menu_hud();
  void _start();
  friend struct Sandbox; // sandbox.gd reads game._t, _human() as game.gd lets it
  friend struct Progress; // progress.cpp: a respawn starts the auto-player's map and path again; the menu
  friend struct Pieces;   // pieces.cpp: hazards and doors on the auto-player's map
  friend struct Trig;     // triggers.cpp: a moved door remakes the map; the auto-player's look; a level asked for
  friend struct Cursor;   // cursor.cpp: click-to-move walks the auto-player's map and A*
  friend struct Waves;    // waves.cpp: winning the waves is a win (_t)
  friend struct Plat;     // platformer.cpp: its step moves the body with move_and_slide
  friend struct Trav;     // traverse.cpp: its route is the stuck net's _path
  friend struct Quest;    // quest.cpp: the auto-player stands to look at a look objective
  friend struct Run;      // run.cpp: a death or the last stairs ask for the next run
  friend struct Tac;      // tactical.cpp: the agent select asks for the map (a reload with the picks)
  friend struct ExtrasE;  // extras_e.cpp: the stick, for directional influence
  friend struct Seats;    // seats.cpp: each seat's walk and auto-player state traded in and out
  friend struct Scroll;   // scroll.cpp: the end of the stage is a win (_t)
  friend struct Cams;     // cams.cpp: sitting at the monitor is standing still on purpose (_linger)
  friend struct Pace;     // pace.cpp: its pauses, side paths and crates are on purpose (_linger), not being stuck
  friend struct Race;     // race.cpp: the race's end is a win (_t)
  friend struct Versus;   // versus.cpp: winning the bout is a win (_t)
  friend struct Build;    // build.cpp: a placed or removed building remakes the auto-player's map
  friend struct Guns;     // guns.cpp: the auto-player closes on a hidden target by the record's nav (nav_bot)
  float _t = 0, _tune_t = 0, _path_t = 0, _stuck_t = 0, _fix_t = 0, _step_left = 0, _linger = 0, _biome_t = 0, _dest_t = 0;
  glm::vec3 _grid_at{INF}, _last_pos{0}, _safe{0}, _roam{0.6f, 0, -0.8f}, _dest{INF}, _glance{INF};
  std::vector<glm::vec2> _path;
  std::vector<uint8_t> _solid; // the path-finder's MAP x MAP cells
  glm::ivec2 _region{0};
  std::string _fix, _fix_key, _biome, _dest_kind;
  int _tries = 0;
  bool _air = false;
  std::set<std::string> _noticed;
  void _reset();
  void _loading_screen();
  void _notice(float delta);
  void _aim(float delta);
  void _move(float delta);
  glm::vec3 _human();
  void _map();
  glm::ivec2 _open_cell(glm::vec3 at);
  std::vector<glm::vec2> _point_path(glm::ivec2 from, glm::ivec2 to);
  glm::vec3 _bot(float delta);
  void move_and_slide(float delta);
  float floor_y(float x, float z);
  void _creatures(World& w, Chunk c);
  void _use(Placed& node, const Notable& n);
};

// The owner's five-minute rules in live play (the game worker calls frame() once a drawn frame; it only reads the
// game): no human input for the record's "idle_takeover_s" (300 s if missing) during play warns at 60 s before,
// counts down the last 20 s, then the auto-player takes over; any input after that hands back. While the auto-player
// plays, `line` is its goal and plan; 300 s with no work done (mined, placed, made, killed; found, gates) and not
// 3 m from where it was flags it once.
struct Watch {
  static constexpr double STALL = 300, WARN = 60, COUNT = 20;
  double idle = 0, stalled = 0, line_t = 0;
  bool took = false, flagged = false;
  int work = -1;
  glm::vec3 anchor{0};
  std::string line; // what the screen shows over the television: the warning or countdown, or the goal and plan
  // hold: the shell's editor or a prompt loading, the frame-rate watchdog's stop. Returns "take", "give", "stalled" or "".
  std::string frame(Game& g, double dt, bool input, bool hold);
  static double limit(const Game& g);
  // "stalled": one game log line and a bug note in notes/open/ (beside the scratch library in an automated run)
  // naming the goal, the plan, the position and the job; returns the note's path ("" if it could not be written)
  static std::string note(Game& g, const std::string& prompt);
};
