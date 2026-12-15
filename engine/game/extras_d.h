#pragma once
// extras_d: fifteen small mechanics from library/titles/MECHANICS_TO_CODE.md (46 to 60), each switched on by its own
// record key and driven through the systems that exist (the arena's health and creatures, the pack's wallet, the key
// table, events). Walking sim with "combat" for the ones that hurt or hold; none of them touch a record without its key.
//   "shrink_zone": {"radius": 40, "min": 4, "secs": 60, "damage": 2, "center": [x, z]}      a safe ring closing; outside it hurts a second at a time
//   "jail": {"cell": [x,y,z], "secs": 15, "bail": 20, "cops": ["zombie"], "touch": 1.8, "crimes": ["crime"]}  flag "wanted" + a cop touching = arrested (key "bail", 7, pays)
//   "high_scores": {"keep": 5, "par": 60}                                                    a score table across runs (user file high_scores.json)
//   "cages": [{"at": [x,y,z], "r": 1.4, "secs": 6, "rearm": false}]                          holds the player (key "use" struggles) or a creature
//   "routes": [{"from": [x,y,z], "to": [x,y,z], "good": "grain", "buy": 3, "sell": 9, "n": 5, "r": 2}]  buy at one end, sell at the other (needs "pack")
//   "temperature": {"ambient": 15, "comfort": 20, "cold": 33, "hot": 41, "rate": 0.1, "gear": {"coat": 12}, "zones": [{"at": [x,y,z], "r": 3, "temp": 40}]}
//   "jammers": [{"at": [x,y,z], "r": 6, "secs": 0}], "jammer": {"r": 8, "secs": 10, "cooldown": 20}   creatures there cannot attack or follow; event "jam" starts the carried one
//   "karma": {"start": 0, "min": -10, "max": 10, "good": 3, "bad": -3, "events": {"killed": -1, "helped": 2, "killed:villager": -3}}  flags karma_good / karma_bad
//   "loadout": {"items": {"sword": 1}, "money": 50, "hp": 20, "each_load": false}  a set bag and wallet when the bag is empty (a new game or run; needs "pack")
//   "gels": [{"kind": "bounce|speed|stick", "at": [x,y,z], "r": 2.5, "secs": 0}], "gel": {"kind": "bounce", "every": 3, "r": 2.5, "secs": 20}  key "gel" (0) throws one ahead
//   "boomerang": {"damage": 3, "range": 10, "speed": 14, "cooldown": 1.2}                   key "boomerang" (9): out and back, hurting what it passes
//   "infighting": {"factions": {"zombie": "red", "skeleton": "blue"}, "range": 6, "damage": 2, "every": 1}
//   "killstreaks": {"at": {"3": {"say": "TRIPLE", "heal": 4, "money": 10}}}                  kills without dying
//   "emotes": {"wave": {"clip": "wave", "secs": 1.2}, "dance": {"clip": "cheer"}}            key "emote" (8) plays the next one, standing still
//   "tutorial": [{"say": "Walk with W", "moved": 4}, {"say": "Hit with F", "event": "hit"}]  hints one at a time, ticked off when done
// Events for achievements ("/ev/<event>"): zone_out zone_shut arrested bailed released high_score caged freed route_sold cold hot
// jam boomerang_hit boomerang_caught infighting killstreak/<n> emote tutorial_done tutorial_complete gel_thrown
#include "game.h"
#include "sandbox.h"

struct ExtrasD {
  nlohmann::json s;               // the record
  double t = 0, hint_t = 0;
  // shrinking zone
  float zr = 0; glm::vec2 zc{0}; double zt = 0; bool zin = true, zshut = false;
  // jail
  bool jailed = false; double jail_t = 0, bail_wait = 0;
  // cages
  struct Cage { glm::vec3 at; float r = 1.4f, secs = 6; bool used = false, held = false; double left = 0; MobP mob; };
  std::vector<Cage> cages; double mash = 0;
  // routes
  int cargo = 0; std::string cargo_of; double profit = 0;
  // temperature
  double body = 37, cold_t = 0; std::string heat;  // heat: "", "cold", "hot"
  // jammers
  struct Jam { glm::vec3 at; float r = 6, left = 0; };
  std::vector<Jam> jams; double jam_cool = 0;
  // karma
  int karma = 0;
  // gels
  struct Gel { std::string kind; glm::vec3 at; float r = 2.5f; double left = 0; };
  std::vector<Gel> gels; double gel_cool = 0;
  // boomerang
  bool boom = false, out = false; glm::vec3 bp{0}, bd{0}; float bdist = 0; std::set<const Mob*> hit; double boom_cool = 0;
  // infighting
  double fight_t = 0;
  // killstreaks
  int streak = 0, kills_seen = 0; bool was_dead = false;
  // emotes
  int emote_i = 0; double emote_t = 0, bot_next = -1; std::string emote_clip;
  // tutorial
  size_t step = 0; float walked = 0; glm::vec3 last{INF}; std::set<std::string> heard; double done_t = 0;
  // keys (edge)
  std::map<std::string, bool> down;
  std::string said;               // the auto-player's plan words

  static void setup(Game& g);                                          // load_record: on only with one of the keys
  static glm::vec3 step_(Game& g, glm::vec3 want, float dt);           // the fixed step in play, after the arena's; returns the walk
  float speed(const Game& g) const;                                    // gels and the cold change the walk
  std::string note(const Game& g) const;                               // the plan line's part
  bool pressed(Game& g, const char* action);                           // a key's press edge
  void score(Game& g, bool won);
};

void extras_d_checks(const nlohmann::json& tmpl); // --sim extras_d_checks (and at the end of --sim checks)
