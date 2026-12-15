#pragma once
// Base wave_spawner_director: enemy waves as data, event raids, and a director that paces them by how the player is
// doing, on the creatures both worlds already have (the block sandbox's Mobs, the walking sim's combat Arena). It adds
// to their own spawning (combat "spawn", the sandbox's light-level spawns), never replaces it. On only when the record
// has a "waves" object (the walking sim also needs "combat"); absent, nothing changes:
//   "waves": {"list": [{"spawn": [["zombie", 3], ["skeleton_warrior", 1]], "every": 1.2}, ...],  kinds and counts;
//                                                    a boss base's kind (the record's "bosses") is a kind like any other
//             "every": 1.2, "cap": 8,              seconds between two spawns of a wave; most of a wave alive at once
//             "at": "ring" | "points" | "edges",   where they come from: round the player ("ring": [10, 18] m), fixed
//             "points": [[x, y, z], ...],          spots in turn, or the sides of a square "edge" m round the player
//             "edge": 12,                          (a top-down or side view's screen edges)
//             "start": {"after": 3, "night": false, "flag": ""},  the first wave waits for all given; an event raid
//             "repeat": false,                     after the last wave wait for the start again (every night, a flag)
//             "pause": 6, "heal": 0,               seconds between waves; health given back when one is cleared
//             "endless": {"mult": 1.25, "add": 1, "max": 30, "hp": 1.1},  past the list: the last wave again, each
//                                                    count round(n * mult^k + add * k) (at most max), health * hp^k
//             "director": {"hurt": 2, "kill": 0.06, "low": 0.5, "relax": 0.08, "peak": 0.8, "peak_s": 4,
//                          "rest_s": 6, "rest_below": 0.3, "rest_max": 25, "calm": 0.5},
//                                                    intensity 0-1 rises with health lost (hurt x share) and kills,
//                                                    never falls below low x (share of health missing), relaxes by
//                                                    relax a second; build (spawns, faster while calm) -> peak (held
//                                                    peak_s) -> rest (no spawns, at least rest_s, until rest_below)
//             "win": {"waves": 5} | {"survive": 90}}  clear that many waves, or last that long from the first wave
// Events: wave_start, wave_cleared, waves_won, director (peak / rest / build). Stats: "waves" (cleared) in the world's
// stats, so an achievement "at": "/waves" counts cleared waves (or "/ev/wave_cleared").
#include <nlohmann/json.hpp>
#include <glm/glm.hpp>
#include <memory>
#include <string>
#include <vector>

struct Game;
struct Mob;

struct Waves {
  struct Tracked { std::weak_ptr<Mob> c; std::string kind; };
  nlohmann::json spec;
  std::string state = "wait";           // wait (for the start), wave, pause (between waves), done (list ended), won
  int wave = 0, cleared = 0, killed = 0, last_hp = -1;
  double t = 0, clock = 0, gap = 0, banner = 0, mood_t = 0; // t: in this state; clock: since the first wave began
  float intensity = 0, hp_mult = 1;
  std::string mood = "build", said;     // the director's build / peak / rest; the banner's words
  bool armed = true;                    // a repeating raid waits for its start to go false first
  size_t point = 0;
  std::vector<std::string> queue;       // this wave's creatures still to come
  std::vector<Tracked> live;            // this wave's creatures out there

  static std::shared_ptr<Waves> make(const nlohmann::json& rec); // null without "waves" (or a walking sim without "combat")
  void start();                         // Game::_reset: back to before the first wave
  void tick(Game& g, float dt);         // one play step (both worlds)
  bool hunting() const { return state == "wave" && !live.empty(); }
  std::shared_ptr<Mob> nearest(glm::vec3 p) const; // the auto-player's next wave creature (any behaviour)
  std::string goal() const;
  std::string plan(const std::string& how) const;  // the auto-player's plan line, with the wave on
  void draw(const Game& g, uint8_t* px, int w, int h) const; // the wave counter, top right; the banner
  nlohmann::json save(const Game& g) const;
  void load(Game& g, const nlohmann::json& j);
  void won(Game& g, const std::string& words); // the win rule met
};

void waves_checks(const nlohmann::json& tmpl);                    // --sim checks (at the end; waves_checks.cpp)
int waves_pic(const nlohmann::json& tmpl, const std::string& out); // --sim waves_pic <out.png>: the counter on screen
