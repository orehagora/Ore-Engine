#pragma once
// Mechanics from library/titles/MECHANICS_TO_CODE.md (entries 61 to 75), walking sim only. Each is switched on by its own
// record key and works alone; every position is [x, z] metres from where the player starts (a key's "at"s). Absent keys:
// Game::xe stays null and nothing changes. Hooks: Game::load_record (setup), Game::physics (tick, steer), Game::plan.
//   "practice":      {"bots": 3, "kind": "zombie", "ring": 8}           passive dummies that come back; match points stay 0
//   "bonus_stage":   {"at": [x,z], "stage": [x,z], "time": 15, "pickups": 4, "reward": {"item": "coin", "n": 1}}
//   "level_tally":   {"time_par": 60, "per_sec": 10, "per_kill": 50, "per_secret": 100}   on the "win" event: score + pops
//   "code_locks":    [{"id", "code": "2580", "at", "note_at", "opens": "flag", "reach": 2}]   digits panel; note found first
//   "hacking":       [{"id", "at", "len": 4, "time": 14, "opens"}]        match the shown arrows in order before the time ends
//   "lockpicking":   [{"id", "at", "pins": 3, "sweet": 0.2, "speed": 1.1, "pick": "lockpick", "opens"}]  stop the marker in the sweet spot
//   "nested_games":  [{"id", "at", "taps": 8, "time": 5, "opens", "reward"}]  a sub-game that returns won / lost
//   "beams":         [{"id", "from": [x,z], "dir": 0..3, "cell": 2, "mirrors": [{"at", "slash": true}], "target", "opens"}]  E turns a mirror
//   "plates":        [{"id", "at", "r": 1.2, "opens", "hold": true}]      held down by you or a physics body
//   "karma":         {"start": 0, "min": -100, "max": 100, "on": {"event": delta}, "gates": {"good": 25, "evil": -25}}
//   "dir_influence": {"window": 0.5, "push": 6, "share": 0.5}              steer the knock back after a hit
//   "tilt":          {"max": 0.35, "rate": 1.5, "goal": [x,z]}            lean Y/U (and H/C) tilts the board under physics bodies
//   "hover_craft":   {"at": [x,z], "height": 1.1}                         a ride that floats over ground (vehicles.json "hover")
//   "pinball":       {"bumpers": [{"at","r","kick"}], "flippers": [{"at","reach","kick","dir":[x,z]}]}  F flips
//   "slingshot":     {"speed": 18, "lift": 2, "pull_time": 1, "target": [x,z]}  hold H to pull back, let go to fire a body
// Events (g.happened): practice_respawn, bonus_start, bonus_pickup, bonus_done, tally, unlocked, wrong_code, hacked,
// hack_failed, picked, pick_broke, nested_won, nested_lost, beam_lit, plate_on, plate_off, karma_good, karma_evil,
// tilt_goal, bumper, flipped, sling_hit, di_used. Flags: a piece's "opens" while open, "karma:good", "karma:evil".
#include "game.h"
#include <glm/glm.hpp>
#include <nlohmann/json.hpp>
#include <set>
#include <string>
#include <vector>

struct Mob;
struct ExtrasE {
  struct Term { // code lock, hacking terminal, lock pick, nested game: one panel each
    std::string kind, id, opens;
    glm::vec3 at{0}, note{1e30f};
    nlohmann::json d;
    bool done = false, known = false, open = false;
    int prog = 0;
    float left = 0, pos = 0;
    std::vector<int> seq; // hacking: the arrows; lockpicking: unused
    std::string typed;
  };
  struct Beam { std::string id, opens; glm::vec3 from{0}, target{0}; int dir = 0; float cell = 2; std::vector<std::pair<glm::vec3, bool>> mirrors; bool lit = false, told = false; };
  struct Plate { std::string id, opens; glm::vec3 at{0}; float r = 1.2f; bool hold = true, on = false, ever = false; };
  nlohmann::json s;
  glm::vec3 start{0};
  float act_t = -1, clk = 0, tilt_x = 0, tilt_z = 0, pull = 0, di_t = 0, flip_t = 0, bump_t = 0;
  bool di_told = false, e_was = false, h_was = false, f_was = false, tilt_told = false, sling_told = false;
  int last_hp = -1, respawns = 0, bonus = 0, got = 0, hover_ride = -1;
  float bonus_t = 0;
  bool bonus_on = false, bonus_won = false;
  glm::vec3 bonus_back{0}, stage_at{0};
  std::vector<glm::vec3> bonus_items;
  std::vector<bool> bonus_taken;
  std::vector<std::weak_ptr<Mob>> bots;
  std::vector<Term> terms;
  std::vector<Beam> beams;
  std::vector<Plate> plates;
  double karma = 0;
  nlohmann::json tally = nlohmann::json::object();
  std::string note_;
  std::set<std::pair<size_t, size_t>> bumper_contacts;

  static std::shared_ptr<ExtrasE> make(const nlohmann::json& rec); // null when the record has none of the keys
  void setup(Game& g);                                             // load_record, last: bodies, bots, listeners
  void tick(Game& g, float dt);                                    // every play step (also while a panel is open)
  glm::vec3 steer(Game& g, glm::vec3 want, float dt);              // the body's step: the auto-player's errands, DI, stands still in a game
  std::string plan(const Game& g) const;
  bool lit(const Beam& b, const std::vector<bool>& slash) const;
  void open_term(Game& g, int i);
};

void extras_e_checks(); // extras_e_checks.cpp
