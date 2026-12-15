#pragma once
// shooter_bot_brain: bots that play a shooter like a person, in both worlds (the block sandbox's and the walking sim's
// creatures, Mobs). A bot is any creature with a Brain: it sees (round robin, a front arc, walls block sight), takes a
// moment to react, remembers where a foe was, hears gunfire, tells its squad, picks a target, walks there by Nav,
// aims with an error that settles, fires bursts from its own magazine, reloads, backs off when hurt and picks up
// health, guns and ammo. Teams decide who a shot can hurt (Bots::may_hit, used by guns.cpp). The skill table is
// game/bots.json "skills" (a record's "skills" add or replace a row). Switched on by a record's "bots" (absent:
// nothing changes); shooting needs the record's "guns" (the kinds):
//   "bots": {"teams": [{"name": "RED", "colour": "#d84030", "kind": "zombie", "n": 3, "at": [x, y, z], "spread": 1.5,
//                       "skill": "normal", "gun": "repeater", "health": 0 (0: the kind's), "goal": [x, y, z]}, ...],
//            "player_team": -1,          the player's team (-1: none; bots then leave the player alone)
//            "mates": 0,                 more bots on the player's team; "relative": true: starts, goals, health round the player's start
//            "friendly_fire": false, "skill", "gun", "mags", "retreat", "squad", "hear", "scan", "near", "keep" (bots.json),
//            "steps": 0 (metres a running step carries: foe bots hear it and turn to look; the player's quiet walk is silent),
//            "skills": {"easy": {...}},
//            "health": [{"at": [x, y, z], "hp": 8, "every": 15}]}   health pickups (bots and the player; back after every s)
// Last team with bots standing (the player's team counts while the player is on one) wins: event team_won (name), so an
// achievement "at": "/ev/team_won/BLUE". The match shell (match.h) calls Bots::attach on its seats and Bots::think as
// its seat brain instead.
#include "sandbox.h"

struct Brain { // one bot's mind (Mob::brain)
  struct Seen { std::weak_ptr<Mob> who; bool player = false; glm::vec3 at{0}; double t = -1e9; bool now = false; };
  std::string skill, gun, doing;
  int mag = 0, reserve = 0, left = 0, scan = 0, target = -1; // target: an index in seen (-1 none)
  float max_hp = 1, yaw = 0, side = 1, shot_err = 0;          // shot_err: degrees the last shot left the exact aim
  double on = 0, next_t = 0, reload_t = 0, pause_t = 0, quiet = 0, side_t = 0, off_t = 0;
  glm::vec2 off{0}, want_off{0};                              // aim error (yaw, pitch degrees), wandering to want_off
  glm::vec3 goal{1e30f};
  std::vector<Seen> seen;
  Route route;
  int shots = 0, bursts = 0;                                  // counts for checks and the plan
  int spray = 0; double spray_t = -1e9; glm::vec2 recoil{0};  // the gun's fixed spray: shots into it, its last shot, the climb so far (pitch, yaw deg)
  bool crouch = false; int crouches = 0;                      // crouched in a long fight (steady, smaller); times it crouched
  double step_t = 0;                                          // seconds to its next running step (Bots::steps)
  int cover = -1; bool hid = false; double cover_t = 0, phase_t = 0, unseen_t = 0; glm::vec3 flank{1e30f}, flank_at{0}; // cover_shooting (cover.h): its point, hidden now, a flank spot and the foe it goes round
};

struct Bots {
  struct Skill { float react = 0.5f, aim = 6, steady = 1.5f, settle = 2.5f, turn = 210, sight = 34, arc = 200, memory = 4, pause = 0.6f, cone = 9, comp = 0.7f; int burst[2] = {3, 4}; }; // comp: the share of a spray's climb pulled down
  struct Team { std::string name, kind, skill, gun, colour; int n = 0; float spread = 1.5f, health = 0; glm::vec3 at{0}, goal{1e30f}; };
  struct Heal { glm::vec3 at{0}; int hp = 8; float every = 15; double t = 0; };
  nlohmann::json spec;
  std::map<std::string, Skill> skills;
  std::vector<Team> teams;
  std::vector<Heal> heals;
  std::string skill = "normal", gun = "repeater";
  int player_team = -1, mags = 3, scan_n = 2, won = -1;
  float retreat = 0.35f, squad = 20, hear = 25, near = 5, keep = 14, steps = 0; // steps: metres a running step is heard (0: steps are silent)
  bool ff = false, spawned = false;
  double clock = 0, spent = 0, worst = 0, _was = 0; // spent: microseconds in the brains so far (thinks of them); worst: in one step
  int thinks = 0;
  GodotRng rng{11}; // its own draws: the creatures' and the guns' are never touched by the brain's aim

  static std::shared_ptr<Bots> make(const nlohmann::json& rec);   // Mobs::setup: null without "bots"
  void tick(Mobs& m, double dt);                                  // Mobs::update, first: the teams put out, pickups, the winner
  static bool think(Mobs& m, MobP& c, double dt);                 // Mobs::update: a bot's step (false: not a bot, its own AI)
  static bool may_hit(const Mobs& m, const Mob* by, const Mob* c); // can a shot from `by` (null: the player) hurt c (null: the player)
  void attach(Mobs& m, Mob& c, int team, const std::string& skill, const std::string& gun); // a creature becomes a bot
  void noise(Mobs& m, glm::vec3 at, const MobP& who, float range); // a sound (a shot, a running step): foes of who (null: the player) within range learn where
  int alive(const Mobs& m, int team) const;
  glm::vec3 heal_spot(glm::vec3 p) const;                         // the nearest health pickup that is up (INF none)
  std::string plan(const Mobs& m) const;                          // the auto-player's line: the teams' standing
  void render(const Mobs& m, unsigned white) const;               // health pickups, team marks, the gun in hand
  void _think(Mobs& m, const MobP& c, Brain& b, double dt);
};

void bots_checks(const nlohmann::json& tmpl);                     // --sim checks (at the end; bots_checks.cpp)
int bots_pic(const nlohmann::json& tmpl, const std::string& dir); // --sim bots_pic <dir>
