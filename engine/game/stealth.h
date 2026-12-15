#pragma once
// Base stealth_detection: guards that notice the player fairly, on the creatures both worlds already have (the walking
// sim's combat Arena, the block sandbox's Mobs). A guard is a creature of a listed kind; it is calm (patrols or stands
// at its post), suspicious (stops, turns, walks to look), alert (the creature's own hostile chase and attacks) or
// searching (goes to where the player was last known, then looks round it), then calm again. On only with a record's
// "stealth" object (a walking sim also needs "combat"); absent, nothing changes. Every value has a default:
//   "stealth": {"kinds": "hostile" | ["zombie", ...],                which creatures are guards
//     "sight": {"range": 14, "cone": 110, "near": 1.5, "arc": 220, "dark": 0.3, "eye": 1.5},  range in m at full light
//              (x dark..1 by the light on the player), full cone angle in degrees, within near a wider arc (never
//              straight behind: a takedown's way in); one ray a
//              guard a step (walls and level boxes block it), only when the player is inside the cone and range
//     "light": 1, "zones": [{"at": [x, y, z], "r": 3, "light": 0.2}],  the light on the player (block sandbox: its
//              light level / 15); a zone (the nearest one the player is in) sets it there
//     "hide": [{"at": [x, y, z], "r": 1}],                         hide spots: no guard further than near sees in
//     "hear": {"walk": 6, "run": 12, "quiet": 0.5, "scale": 1},    noise in m from the player's speed (moving at under
//              quiet of full speed is silent; Stance::noise replaces this when the stances base is joined)
//     "notice": {"rise": 1.5, "fall": 0.25, "suspect": 0.3, "memory": 2, "call": 10},  awareness 0..1 a second while
//              seen (faster near and lit), lost a second unseen; suspicious at suspect, alert at 1; an alert guard
//              that has not seen the player for memory s searches; going alert calls guards within call m
//     "search": {"time": 12, "radius": 5, "every": 3, "look": 3},  seconds searching, how far round, a new spot every
//     "patrol": {"speed": 0.55, "wait": 1.5, "sweep": 50},         walk share of the kind's speed, wait at a point,
//              degrees a standing guard looks left and right; each guard's route is its combat "place" entry's
//              "patrol": [[x, z], ...] (or a "patrols" list here: [{"near": [x, z], "points": [[x, z], ...]}])
//     "takedown": {"reach": 1.6, "behind": 75},                    the takedown key from within reach and behind
//              degrees of its back, on a guard that is not alert: down at once, a body left
//     "bodies": {"keep": 120},                                     a body lies this long; a guard that sees one searches
//     "bot": {"range": 22}}                                        the auto-player takes down guards this near
// Events: suspicious, spotted, search, calm, takedown, body_found (achievement kinds /ev/takedown, /ev/spotted...).
// Stats: "takedowns" in the world's stats.
#include <glm/glm.hpp>
#include <nlohmann/json.hpp>
#include <memory>
#include <string>
#include <vector>

struct Game;
struct Mob;
struct Mobs;

struct Stealth {
  enum Level { CALM, SUSPICIOUS, ALERT, SEARCH };
  struct Guard {
    std::weak_ptr<Mob> c;
    std::string kind;
    glm::vec3 home{0}, last{0}, spot{0};
    std::vector<glm::vec3> patrol;
    size_t leg = 0;
    float yaw = 0, aware = 0, base = 0, post = 0, hp = -1; // base: the way it looks round; post: the way it faces at its post
    int level = CALM;
    double t = 0, wait = 0, unseen = 0; // t: in this level; wait: at a patrol point / spot; unseen: since last seen
    bool sees = false, heard = false, body = false; // body: its death has been laid as a body
  };
  struct Body { glm::vec3 at; float yaw; std::string kind; double t = 0; bool found = false; };
  nlohmann::json spec;
  std::vector<Guard> guards;
  std::vector<Body> bodies;
  float light = 1, noise = 0; // the light on the player and the noise it makes this step
  bool hidden = false;        // in a hide spot
  bool disguised = false;     // "disguise": {"near": 3, "from_takedown": true, "start": false}: a takedown puts on the guard's clothes;
                              // guards then see the player only within near m; a guard going alert blows it (events disguised, unmasked)
  int takedowns = 0;
  std::string doing;          // the auto-player's words ("" when it does nothing about guards)
  glm::vec3 _sneak{1e30f};
  bool _press = false;

  static std::shared_ptr<Stealth> make(const nlohmann::json& rec); // null without "stealth" (or a walking sim without "combat")
  void setup(Game& g);                         // load_record: the guards already placed, their routes
  bool is_guard(const Mobs& m, const Mob& c) const;
  Guard* of(const Mob& c);
  // creatures.cpp Mobs::_think: a guard's step. true: done (calm, suspicious, searching); false: alert, the creature's
  // own hostile code chases and attacks this step
  bool think(Mobs& m, std::shared_ptr<Mob>& c, double dt, glm::vec3 me);
  void tick(Game& g, float dt);                // one play step: light, noise, hide, the takedown key, new bodies, calls
  bool takedown(Game& g);                      // the key: the nearest guard in reach from behind (true: one went down)
  glm::vec3 bot(Game& g, glm::vec3 go);        // the auto-player: hide when searched for, sneak behind and take down
  bool sees(const Mobs& m, const Guard& gd, glm::vec3 eye_at, float range) const; // in its cone and range, a clear line
  float hearing() const;
  void make_noise(glm::vec3 at, float radius); // other bases (a shot, a blast): guards within radius come and look
  bool quiet_for(const Game& g) const;
  int worst() const;                           // the highest level of any guard (CALM with none)
  void render(const Game& g) const;            // the bodies and the marks over guards
  void draw(const Game& g, uint8_t* px, int w, int h) const; // the light gem bottom middle: HIDDEN / SHADOW / LIT / SEEN
  nlohmann::json save(const Game& g) const;
  void load(Game& g, const nlohmann::json& j);
  std::vector<glm::vec3> _noises, _now; // noises made in pairs: where, then (radius, radius, radius); _now: heard this step
  uint32_t _rng = 7;              // its own draws for search spots (the creatures' random numbers are never touched)
  float player_noise(Game& g) const; // metres the player's steps carry now (Stance::noise when the stances base is joined)
};

nlohmann::json stealth_achievements(const nlohmann::json& rec, nlohmann::json list); // Ach::list: + a takedown one with "stealth"
void stealth_checks(const nlohmann::json& tmpl);                             // --sim checks (stealth_checks.cpp)
int stealth_pic(const nlohmann::json& tmpl, const std::string& out);         // --sim stealth_pic <out.png>
