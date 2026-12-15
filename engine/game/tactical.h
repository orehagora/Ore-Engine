#pragma once
// tactical_ability_shooter: a round-based plant/defuse shooter on the match shell (match.h) with the shooter bot brain
// (bots.h) as every bot seat's mind, characters ("agents") with ability kits run through the abilities interpreter
// (abilities.h: each ability's "do" steps are verbs registered here). The match flow: the main menu's QUEUE FOR A
// MATCH, a search timer, the agent select (allies wait for the player's pick, then fill the team's roles; the other
// team's picks hidden), the map loaded (random), then first to 13 rounds with a buy phase behind barrier walls before
// each round, ultimate points, and a saved rank that sets how hard the bots are. Walking sim with "combat", "match"
// (plant), "bots" and "guns"; absent "tactical", nothing changes. Record key (every number and name is data):
//   "tactical": {"map": -1,                       a map index; -1 a random one each load
//     "maps": [{"name", "items", "spawns": [[attack spot, ...], [defence spot, ...]], "sites": [{"name", "at", "radius"}],
//               "chokes": [[x, y, z], ...], "barriers": [{"a": [x, z], "b": [x, z]}, ...] (walls up in the buy phase),
//               "orbs": [[x, y, z], ...] (ultimate orbs, back each round), "sky", "ambient", "fog_range"}],
//               two or three "sites" (A, B, C: bots spread over all of them); "regions" [{"name", "box"}] become the
//               record's "map" area names; "rows" (the drawing, tools/tactical_record.py) the checks walk;
//               "doors": [{"at", "size", "hp", "front", "c"}]  shut at every round's start; shots and hits break one open
//                 for the round's rest (the paths are made again); an attacker bot bashes it from its "front";
//               "ropes": [{"at": [x, z], "low", "high", "top", "foot"}]  hold the use key at its foot (or at its top)
//                 to go up (or down); guns still fire on it; a defender bot climbs to hold the overlook; "zip": true rides
//                 straight from foot to top at "speed" m/s (shots spread with the ride's speed); bots take a rope or line
//                 (and a pad) when its far end is much nearer their errand
//               door "switch": [x, y, z] (the use key there opens or shuts it), "pair" (a rotating door's other leaf),
//                 "turn_s" (it turns that long, loud, then flips), "open" (its state each round's start)
//               "pads": [{"from", "to"}] one-way teleporters (events map_teleport at both ends, heard by bots);
//               "quiet_drops": [{"at", "r"}] (a landing there: silent_drop; a fall elsewhere: landed_loud, heard);
//               "fall_y": a seat below it dies (fell_off); "split_spawn": true (the attackers start in two groups:
//               the spawn list's first spot and the one farthest from it, seats alternating)
//     A map entry may instead be {"name", "level_file"}. The file's "level" supplies items and one tactical map.
//     "half": 12,                                 after this many rounds the teams swap attack and defence
//     "queue": [2, 60], "select_s": 3,            the search's random seconds; the pause after the allies' picks
//     "comp": ["duelist", "duelist", "sentinel", "smoke", "initiator"],  every team's roles (no agent twice in a team)
//     "roles": {"duelist": "FRONT RUNNER", ...},  the words the screens show for a role
//     "bot_pick": "duelist",                      the auto-player's role at the agent select
//     "agents": [{"id", "name", "role", "kind" (a "combat" "kinds" creature), "kit": [three ability ids: Q, E, C], "ult": id,
//                 "passive": {"name", "mechanic", "glide": {"fall", "speed"} (traverse's glide step) | "orb_s", "near"
//                 (kills leave soul orbs for "needs": "soul")}, "preset", "compose" (the look: a base and its words)}],
//     "abilities": {"id": {"name", "cool": s, "price": coins, "max": carried, "free": given each round, "recharge": s (a
//                          charge back), "ult": points (an ultimate), "needs": "soul" | "body", "bot": a rule (wants():
//                          choke entry push hold planted ally_down ally_hurt seen soul body decisive), "do": [steps]}},
//       verbs (one per mechanic, tactical.cpp "the ability mechanics"; launch() reads the keys they share: ahead, reach,
//              far, self, through, spots, spread, row, delay, n, every, stagger, follow, trigger, life, hidden, hp, shape,
//              len, wide, deg, facing, also): smoke, field, snare, impact, dash, mend, reveal, blind, fire, wall, turret,
//              drone, seeker, decoy, strike, daze, hold, pull, weak, mute, jam, back, buff, phase, weapon, duel,
//              intercept, warp, lift, revive, plate. A step's verb is its first key (sorted) that names one.
//       statuses (Tac::st, effects kinds chill daze daze_aim held vulnerable frenzy sprint fortify phased in the record's
//              "effects"): blinded nearsighted stunned detained slowed vulnerable suppressed jammed revealed deafened
//              burning decaying boosted evolved phased. Detained: no move, shot, ability, plant or defuse; suppressed:
//              no ability; jammed: no main gun; phased: unseen, unhurt, no shot; revealed: on the foes' minimap.
//     "buy_s": [30, 20], "barrier_h": 5,          the buy phase (first round, the rest); the walls' height
//     "ult": {"kill": 1, "orb": 1, "plant": 1, "defuse": 1, "death": 0},  ultimate points by source
//     "money": {"start": 800, "win": 3000, "loss": [1900, 2400, 2900], "kill": 200, "plant": 300, "cap": 9000, "overtime": 5000},
//       (overtime: every seat's credits each overtime round; the sides swap every overtime round)
//     "chat": {"secs", "lines", "orders": {cmd: {"say", "reply": [...]}}, "calls": {...}}, "drops": true, "step_noise"
//     "buy": [{"gun", "name", "cost", "tier"}], "shields": [{"id", "name", "hp", "cost"}],
//     "ranks": {"win": 25, "loss": 20, "ladder": [{"name", "at", "skill" (a bots skill row), "cast" (0-1 ability
//               use), "eco" (0-1: saves for a full buy), "squad" (call-out metres)}]}}
// Keys (the key table, where 32): ability_1 Q, ability_2 E, signature C, ult X, buy B. Events: queued, match_found,
// picked (agent), ability (id), ult (id), orb, blinded, revealed, snared, bought (item), ace, rank (name), rank_up,
// cast (any seat's ability), ability_ready, ult_ready, ability_denied, buy_refused, chat_line, voice_line, order, gun_dropped,
// match_point, barrier_countdown (3 2 1), barriers_down, sides_swapped. The kits' (who: a seat name, YOU for the player):
// each status and "<status>_end"; smoke_up smoke_down field_up fire_up wall_up wall_down trap_set trap_tripped snared
// turret_up turret_fire drone_out dart_hit seeker_out seeker_hit seeker_end decoy_out decoy_burst strike blast quake hold
// well pulled jam_up beacon_up healed healed_end revived launched dashed teleported anchor_set mark_set returned earned
// decayed weapon_up weapon_down weapon_refill beam duel_start duel_end interceptor_up intercepted device_destroyed flash
// suppress_pulse soul_orb soul_taken body_read shielded glide.
#include <glm/glm.hpp>
#include <nlohmann/json.hpp>
#include <map>
#include <memory>
#include <string>
#include <vector>
#include "abilities.h"
#include "world.h"

struct Game;
struct Mob;
struct View;
struct Match;

inline bool tac_feature(const nlohmann::json& spec, const char* key) {
  auto f = spec.find("features");
  return f == spec.end() || !f->is_object() ? true : f->value(key, true);
}

struct Tac {
  using Act = void (*)(int src, const nlohmann::json& step, glm::vec3 at, glm::vec3 dir); // a verb acting at a point (tactical.cpp)
  // anything an ability leaves in the world for a while: smoke, field, snare, fire, wall, turret, drone, seeker, decoy,
  // strike, well, drag, jam, beacon, mend, intercept, anchor, and "later" (a step waiting for its delay, its pulses or
  // a foe to spring it). seat: whose; hp > 0: it can be shot down; hidden: the foes do not see it
  struct Zone { std::string kind; glm::vec3 at{0}; float r = 3; double until = 0; int team = 0; float dmg = 0; bool spent = false;
    int seat = -1, n = 0, target = -1, solid = -1; double t0 = 0, next = 0; float hp = 0, speed = 0, trigger = 0, acc = 0;
    bool hidden = false, armed = false, follow = false; uint32_t mask = 0; glm::vec3 b{0}, dir{0, 0, 1}; std::string id;
    nlohmann::json step; Act act = nullptr; std::vector<glm::vec3> path; std::vector<float> hops; double fly0 = 0; size_t hop = 0; };
  struct CastVisual {
    const nlohmann::json* art = nullptr;
    glm::vec3 at{0}, forward{0, 0, -1};
    double start = 0, end = 0;
  };
  std::vector<CastVisual> visuals;
  nlohmann::json spec;
  std::vector<Zone> zones;
  nlohmann::json no_agent = nlohmann::json::object();
  std::vector<int> agent_of;                       // per match seat: its agent index
  std::vector<std::map<std::string, double>> cool; // per seat: ability id -> ready at (clock)
  std::vector<std::map<std::string, int>> left;    // per seat: charges carried (kept between rounds)
  std::vector<double> money, ult, shield;          // per seat: coins, ultimate points, shield health carried
  std::vector<int> kills_seen, deaths_seen, kills_round0; // per seat: the match's counts last step (kills and deaths pay); at the round's start (the ace)
  std::vector<std::string> gun_of;                 // per seat: the bought gun kept by a survivor
  std::map<const Mob*, double> blind_until;
  // C2: the 28 kits' mechanics (tactical.cpp "the ability mechanics")
  std::vector<std::map<std::string, double>> st;    // per seat: status -> until (blinded, stunned, detained, slowed, revealed, ...; "@" keys are data)
  std::vector<std::map<std::string, double>> regen; // per seat: ability id -> when its next charge comes back ("recharge")
  struct Mark { std::string mode; glm::vec3 at{0}; double until = 0; float earn = 0; };
  std::vector<Mark> marks;                         // per seat: self-revive-return (death: back at the mark; time: back after; earn/owe)
  struct Body { glm::vec3 at{0}; double t = 0; int victim = -1, by = -1; bool taken = false; };
  std::vector<Body> bodies;                        // this round's fallen: soul orbs, life force, a body to read
  struct Held { std::string gun, was, id; double until = 0; int refill = 0, mag_was = 0, res_was = 0; float kill_slow = 0; };
  std::vector<Held> weapon;                        // per seat: an ability weapon in hand
  struct Duel { int a = -1, b = -1; glm::vec3 back_a{0}, back_b{0}; double until = 0; std::vector<int> slots; } duel;
  std::vector<int> free_solids;                    // level solids left by walls that came down (used again)
  std::map<std::string, int> fired;                // what each mechanic did (checks, the auto-player's report)
  int dodges = 0, shot_down = 0, refused = 0;      // flashes turned from, devices shot down (bots and the auto-player); the auto-player's casts refused
  int player_hp0 = 0;                              // the player's health when phasing began
  bool player_near = false, gliding = false;
  std::vector<glm::vec3> orbs;                     // this map's ultimate orbs
  std::vector<char> orb_up;
  size_t bar0 = 0, bar_n = 0;                      // the barriers' boxes in the level's solids
  double clock = 0, player_blind = 0, queue_t = 0, queue_wait = 0, select_t = -1, over_t = 0;
  bool results_up = false; // the hub shows the last match's results picture (PLAY AGAIN / MENU) until one is picked
  int planted_seen = -1, pick = -1, round_seen = 0, swapped = 0, map = 0, casts = 0, rank_pts = 0, last_delta = 0, loss[2] = {};
  bool held[5] = {}, bars = false;
  std::string phase = "queue";                     // queue, home (the menu after a cancel or a match), select, match
  std::string doing, buy_plan, last;               // the auto-player's ability words; its buy; the last match's result
  std::map<std::string, int> used;                 // ability id -> times cast (checks, achievements)
  AbWorld w;                                       // one unit a seat; abilities run through it
  GodotRng rng{97};
  // a door: breakable (hp), and with a "switch" opened and shut by the use key; "pair": a rotating door's other leaf (one
  // opens as the other shuts), "turn_s": seconds it turns (loud) before it flips; "open": its state at each round's start
  struct Door { glm::vec3 at{0}, size{0}, front{0}, c{0.4f}, sw{1e9f}; float hp = 40, left = 40, turn_s = 0; int slot = -1, pair = -1;
    double turn_at = 0; bool open = false, open0 = false; int kind = 0; };
  // a rope (vertical: at, low..high) or a zip line ("zip": ridden straight from foot to top); y runs low..high along it
  struct Rope { glm::vec2 at{0}; glm::vec3 top{0}, foot{0}, a{0}, b{0}; float low = 0, high = 2, speed = 2.5f; bool zip = false, ladder = false; };
  struct Pad { glm::vec3 from{0}, to{0}; };        // a one-way teleporter: stepping on from puts you at to (loud at both)
  struct Ride { int rope = 0, dir = 1; float y = 0; };
  std::vector<Door> doors;                         // the map's doors (breakable, switched, rotating)
  std::vector<Rope> ropes;                         // the map's climb ropes and zip lines
  std::vector<Pad> pads;                           // the map's teleporters
  std::vector<glm::vec4> hush;                     // the map's marked quiet drops (xyz, radius): a landing there is silent
  std::vector<int> hush_used;                      // uses of each marked quiet drop (a landing on that spot), for the match table
  std::vector<float> fall_top, last_y, fall_v;     // per seat: the height a fall began, last step's height, its fastest drop
  std::vector<double> pad_t;                       // per seat: a teleporter again from (clock)
  float fall_y = -1e9f;                            // the map's "fall_y": below it a seat dies (open edges over a chasm)
  glm::vec3 ai_link{1e30f};                         // the auto-player's shortcut (a pad's or a rope's near end), Tac::escape
  int rope_on = -1, rope_dir = 0;                  // the player on a rope (-1: none), up 1 / down -1
  float rope_y = 0;
  bool use_was = false, hit_was = false, sw_was = false;
  std::map<const Mob*, int> grouped;               // split spawn: the round a bot reached its push's gathering end
  std::map<const Mob*, Ride> climbing;             // bots on a rope or line
  std::vector<glm::vec3> lines_seen;               // gun tracers already counted against the doors
  int stalls = 0; // steps a turning door stood still because a body was in its way
  int breaks = 0, climbs = 0, toggles = 0, teleports = 0, quiet = 0, loud = 0, falls = 0; // map features used (checks)
  int teleports_me = 0;                                // of them, the player's (auto-player's) own
  double team_spent[2] = {0, 0}; int team_casts[2] = {0, 0}, team_shots[2] = {0, 0}, team_hits[2] = {0, 0}; // per team (0, 1): credits spent, casts, gun shots, gun hits (checks)
  GLuint trim = 0;                                 // the map's trim picture (its box_tex "trim"): doors and their frames
  double buy_t = -1e9; bool buy_ok = false;        // the last buy or refused buy (the shop's flash)
  std::vector<double> armour;
  std::vector<char> helmet, kit;
  std::vector<int> stars, round_kills, round_dealt;
  std::string round_reason, round_callout, nade_sel;
  int round_mvp = -1, round_won = -1, pistol_round = -1;
  double round_t0 = 0, hurt_t = -1e9;
  glm::vec3 hurt_from{0};
  int slow_n = 0, nudge_n = 0;
  bool skip_free = false;
  float cash0[2] = {0, 0};
  float scale(float dt) { return slow_n > 0 ? (slow_n--, dt * spec.value("slow_mul", 0.4f)) : dt; }
  int side_want = 'A';
  std::vector<int> tk_seen;
  std::vector<glm::vec3> kits_down;
  bool order_was[3] = {}, nade_was = false, nade_was_soft = false;
  struct Thin { glm::vec3 lo{0}, hi{0}; float mat = 0.2f; };
  std::vector<Thin> thin;
  bool ability_keys = true, sudden = false;
  int buy_auto_round = -1;
  int side_of(const Game& g, int seat) const;
  bool can_buy(const Game& g, int seat) const;
  float soak(int seat, const std::string& zone, float dmg, float pen);
  float team_mul(const Game& g, int by_team, int seat, const char* what) const;
  float pierce(const Game& g, glm::vec3 from, glm::vec3 dir, float at, float power, float& out) const;
  float shoot_prop(Game& g, glm::vec3 from, glm::vec3 dir, float at, float dmg, float& out);
  std::vector<glm::vec3> arc;
  double ladder_t = 0;
  int props_broken = 0, nade_bounces = 0;
  void round_summary(Game& g);
  void stage_pick(Game& g, int map);
  void use_switch(Game& g, int door);              // a switch pressed: its door flips (or starts turning)

  // team-command-chat + bot-callouts (record "chat"): the team chat box; the player's orders (the key table's team_chat,
  // V, or a ping) the bot team mates obey and answer; they call out foes, the device, low health, last alive, a drop
  struct Line { std::string who, text; int team = 0; double t = 0; std::string id; }; // id: the voice line (DEFAULT_CHAT reply_<cmd>_<n>, call_<key>)
  struct Order { std::string cmd; int site = -1, round = 0; glm::vec3 at{0}; double t = -1; std::vector<int> who; };
  nlohmann::json talk;                             // the chat's words (DEFAULT_CHAT with the record's "chat" over it)
  std::vector<Line> chat;                          // newest last
  std::vector<std::pair<double, Line>> replies;    // answers waiting their moment (clock)
  Order order, foe_order;                          // the player's last order (cmd "": none); the other team's caller's (a bot)
  std::map<const Mob*, double> called;             // a foe's last call-out (clock)
  std::vector<double> said_t, paid;                // per seat: its last call-out; this round's gun cost (a save order refunds it)
  std::vector<char> low_said;                      // per seat: "low" said this life
  int asker = -1, save_round = -1, device_said = -1, planted_said = -1, last_said = -1;
  int call_round[2][4] = {{-1, -1, -1, -1}, {-1, -1, -1, -1}}; // per caller (0 the auto-player's team, 1 the other's): the round it called go, defuse, rotate, help
  double ping_t = -1;                              // the newest of the player's pings already turned into an order
  bool chat_was = false, drop_was = false, take_was = false, ai_quiet = false, ult_full = false; // ai_quiet: the auto-player's quiet walk
  int count_down = 0, paid_round = -1; // paid_round: the round whose end was paid (the end lasts more than one step)
  void say_team(Game& g, const std::string& who, const std::string& text, int team, const std::string& id = ""); // a chat line (the player's team only); id: its voice ("voice" in the chat words)
  void give_order(Game& g, const std::string& cmd, int site = -1, glm::vec3 at = glm::vec3(0), int by = -1); // go hold rotate save plant defuse push fall_back help ping; by: the calling bot seat (-1 the player)
  // weapon-drop-pickup (record "drops"): a fallen seat's gun falls where it fell (Guns::pickups); the drop_gun key (G) lets
  // the gun in hand fall; the use key (the "charge" key, F) on one swaps it for the one in that slot; bots take a better one
  void drop_gun(Game& g, int seat, const std::string& gun, glm::vec3 at);
  bool take_gun(Game& g, int seat, size_t pickup);
  void side_swap(Game& g, bool half);              // attack-defend-side-swap: at half time (a fresh economy) and every overtime round

  void hit_door(Game& g, int i, float dmg);        // a shot or hit: at no health left it opens
  void doors_shut(Game& g);                        // a round's start: every door back
  void draw(const Game& g) const;                  // the shut doors

  static nlohmann::json fill(nlohmann::json rec);  // Game::prepare: the chosen map copied over the record
  static std::shared_ptr<Tac> make(const nlohmann::json& rec);
  std::string hub_tab = "PLAY";
  int hub_browse = 0;
  nlohmann::json bags;
  std::string match_skill;  // a rank-eligible difficulty chosen once at agent lock

  static std::vector<int> compose(const nlohmann::json& spec, int size, int fixed, GodotRng& rng,
                                  nlohmann::json* bags = nullptr, int team = 0); // a team's agents (fixed first, -1 none)
  static double queue_roll(const nlohmann::json& spec, GodotRng& rng); // the search's seconds
  void setup(Game& g);                             // load_record, after the match: the phase, the barriers, the rank
  void tick(Game& g, float dt);                    // a play step, after the match's
  std::string kind_for(const Game& g, int seat, const std::string& fb) const;
  bool cast(Game& g, int seat, const std::string& id); // the seat's ability now (false: not ready, no charge)
  bool buy(Game& g, int seat, const std::string& what); // a gun id, a shield id or "ability:<id>" (false: not now / too dear)
  void bot_buy(Game& g, int seat);                 // the budget rule (bots and the auto-player)
  std::string plan(const Game& g, const std::string& how) const;
  std::string goal(const Game& g) const;
  std::string rank_name(int pts = -1) const;
  const nlohmann::json& rank_row() const;
  void assign(Game& g);                            // agents to seats (the player's pick first)
  void found(Game& g);                             // the queue found a match: the agent select
  void choose(Game& g, int agent);                 // the player's pick: allies fill, then the map loads
  void queue(Game& g);                             // QUEUE FOR A MATCH
  void go(Game& g);                                // after the picks: the record again (a map drawn), the picks in it
  void finish(Game& g);                            // the match is over: rank points, the menu
  bool buy_phase(const Game& g) const;
  void draw(const Game& g, uint8_t* px, int w, int h) const; // ultimate, shield, charges, coins, the buy phase
  bool screens(const Game& g, uint8_t* px, int w, int h) const; // the record's "screen_art" hud / round_end / game_over pictures with the live numbers in their boxes (false: none)
  void render(const Game& g) const;                // barriers, orbs
  // C7: one agent's own body (preset + compose words) drawn alone, far under the map, slowly turning: the agent select's
  // CHARACTER PREVIEW, and the portraits and close captures (--sim valorant_looks)
  int look = -1;                                   // the agent shown (-1: none); the select sets it to the highlighted one
  float look_yaw = -1e9f;                          // a fixed turn (captures); -1e9: turning with the clock
  void dress(Game& g, int agent);                  // its body kind built (a menu moment: compose + model load)
  bool look_view(const Game& g, View& v, int w, int h, int mode = 0) const; // 0: into the preview box (false: no preview); 1 full body, 2 head and shoulders over the whole frame
  static glm::vec4 look_rect(const Game& g, int w, int h); // the preview's model area in the select picture (z 0: none)
  nlohmann::json save() const;
  void load(Game& g, const nlohmann::json& j);
  static bool unseen(const Game& g, const Mob& viewer, glm::vec3 eye, glm::vec3 at); // smoke between, or blinded (bots.cpp)
  static bool may_fire(const Game& g, const Mob* who, const std::string& gun); // detained, phased, jammed (a main gun): no (guns.cpp, bots.cpp; who null: the player)
  static bool blip(const Game& g, const Mob& c, std::string& kind); // the minimap (map.cpp): team mates as allies; a foe only when seen or revealed
  glm::vec3 escape(const Game& g) const;           // the auto-player inside a foe's fire, strike or wind-up: the way out (Match::aim)
  bool has(int seat, const std::string& status) const;
  int helper_site(const Game& g, const Zone& z) const;  // Wingm4n: the site a planting seeker heads for (-1: none)
  bool helper_on(const Game& g, int point, int team) const; // one stands in that point working the device for that team
};

void tactical_checks();                            // --sim checks (tactical_checks.cpp)
int tactical_pic(const std::string& dir, bool wide = false); // --sim tactical_pic <dir> [wide]
