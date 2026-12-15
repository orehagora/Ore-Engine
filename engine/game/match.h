#pragma once
// Base match_shell_teams_rounds: a team match round the player. Teams of seats (the player's one, every other seat a
// bot), rounds with a clock, respawn waves, score, objectives (zone, capture, plant) on spawn spots, a lobby of
// settings. Bot seats are the walking sim's combat creatures (Mobs, one AI) driven through a small seat brain that a
// shooter bot base can take over (Match::brain). Walking sim with "combat" only; absent "match", nothing changes:
//   "match": {"relative": false,                 spawns and points are offsets from the record's "start" when true
//     "teams": [{"name": "RED", "colour": "#d84030", "size": 3, "kind": "zombie", "health": 0 (0: the kind's),
//                "spawns": [[x, y, z], ...]}, ...],      size counts the player on the player's team
//     "player_team": 0,
//     "rounds": {"win": 2, "time": 90, "freeze": 2, "between": 4, "lead": 1},  rounds a team needs; seconds a round (0: none);
//                                                                    nobody moves at a round's start; the pause after one;
//                                                                    the winner's lead at the end (2: 12-12 plays on to 14-12)
//     "respawn": {"mode": "wave" | "instant" | "none", "every": 8, "delay": 3},  together every few seconds, each after
//                                                                    a delay, or out until the next round (elimination)
//     "score": {"kill": 1, "to": 0},                                 a kill's points; a round's points to win it (0: none)
//     "objective": {"kind": "zone" | "capture" | "plant", "points": [{"name": "A", "at": [x, y, z], "radius": 3}],
//                   "every": 1, "rate": 1,         zone: a team alone in a point scores rate each every s; capture:
//                   "capture_s": 4,                one alone in it takes it over capture_s (more seats faster), its
//                                                  owner scores rate each every s, "all": true wins the round on all
//                   "attack": 0, "plant_s": 3, "fuse": 25, "defuse_s": 4, "blast": {"radius": 6, "damage": 40}},
//                                                  plant: the attack team stands plant_s in a site; the defence stands
//                                                  defuse_s on it; the fuse out: attack wins (blast), defused: defence;
//                                                  the time out with nothing planted: defence; "defuse_half": true
//                                                  keeps a defuse at half once half was done (stopping does not lose it)
//     "kill_feed": {"secs": 5, "lines": 5},        who killed whom (team colours, the weapon, a head-shot mark), top right
//     "friendly_fire": false, "sense": 14,          a bot seat fights the nearest foe within sense m
//     "lobby": {"size": [1, 2, 3, 4], "win": [1, 2, 3], "time": [60, 90, 120]},  a LOBBY panel before the match: START
//                                                  and the settings to cycle (absent: the match starts at once)
//    }                                             the key table's "scores" (N; record "keys" moves it) held: the
//                                                  scoreboard (always shown when a round ends)
// Events: match_start, round_start, round_end (team), round_won / round_lost, match_won / match_lost (+ win), kill, seat_down (victim),
// plant_start / defuse_start (site), device_tick (seconds left), last_alive (team),
// (killer's seat name, "you"), captured (point), planted, defused, exploded. Stats in the arena's: "rounds" (won by the
// player's team), "match_kills" (the player's). Achievement kinds "/ev/round_won", "/ev/match_won", "/ev/captured",
// "/ev/planted", "/rounds".
#include <glm/glm.hpp>
#include <nlohmann/json.hpp>
#include <functional>
#include <memory>
#include <string>
#include <vector>

struct Game;
struct Mob;
struct Mobs;

struct Match {
  struct Team { std::string name; glm::vec4 colour{1}; std::string kind; int size = 1, rounds = 0; double points = 0; float health = 0; std::vector<glm::vec3> spawns; };
  struct Seat {
    int team = 0;
    bool player = false, alive = true;
    std::string name;
    std::weak_ptr<Mob> mob; // a bot seat's creature (empty for the player's seat)
    int kills = 0, deaths = 0, captures = 0, assists = 0, team_kills = 0; // assists: foes it hurt that another seat finished
    float dealt = 0;
    double score = 0;
    double wait = 0;        // seconds until it comes back (respawn "instant")
    glm::vec3 down_at{0};
  };
  struct Point { std::string name; glm::vec3 at{0}; float radius = 3; int owner = -1, by = -1; double part = 0; }; // by: the team taking it
  // The seat brain: what a bot seat's creature does this step (dir, face, goal, mode; hits through Match::hit). False
  // leaves the step to the creature's own AI (it is going for the player). A shooter bot base replaces it.
  using Brain = std::function<bool(Game&, Match&, Seat&, Mob&, double dt)>;
  static Brain creature_brain;

  nlohmann::json spec;
  std::vector<Team> teams;
  std::vector<Seat> seats;
  std::vector<Point> points;
  Brain brain = creature_brain;
  std::string state = "lobby";  // lobby, round, end (a round's result shown), over
  std::string kind;             // the objective: "", zone, capture, plant
  int round = 0, my = 0, won_by = -1, planted = -1; // my: the player's team; won_by: the last round's; planted: the site
  double t = 0, clock = 0, wave_t = 0, score_t = 0, banner = 0, plant_part = 0, fuse = 0;
  std::string sting; double sting_t = 0;           // the round's win or loss stinger, waiting the record's rounds "stinger_s" (a beat after the last shot)
  std::string said;
  bool was_dead = false;
  int charge_carrier = -1, planter = -1, defuser = -1;
  float defuse_mul = 1;
  double beep_t = 0;
  std::string why;
  int player_by = -2;           // the seat whose shot last hit the player (guns.cpp): the kill's credit
  struct Feed { std::string killer, victim, weapon; int killer_team = 0, victim_team = 0; bool head = false; double t = 0; bool wall = false; };
  std::vector<Feed> feed;       // kill-feed ("kill_feed": {"secs": 5, "lines": 5}): who killed whom with what, newest first
  std::vector<std::vector<int>> hurt_by; // per seat: the seats that hurt it this life (assists)
  glm::vec3 charge_at{0};
  bool charge_ready = false, charge_reserved = false, charge_drop_held = false, charge_wait_for_exit = false;

  static std::shared_ptr<Match> make(const nlohmann::json& rec); // null without "match" (or without "combat")
  void setup(Game& g);              // load_record, after the arena: seats made, the lobby opened
  void begin(Game& g);              // the lobby's START: round 1
  bool revive(Game& g, int caster, float range);
  void bring_back(Game& g, int seat, glm::vec3 at); // a fallen seat up again at a point, full health (tactical.h self-revive-return)
  void tick(Game& g, float dt);     // one play step, before the arena's
  bool frozen() const { return state == "round" && t < num("rounds", "freeze", 2); } // the count-in
  bool holds() const { return state == "end" || frozen(); }                         // nobody moves
  int seat_of(const Mob& c) const;  // -1: not a seat's
  int my_seat() const { for (int i = 0; i < (int)seats.size(); i++) if (seats[i].player) return i; return -1; }
  glm::vec3 aim(Game& g) const;     // where the player's seat should go (an objective, a foe); INF none
  std::string goal() const;
  std::string plan(const std::string& how) const;
  double round_remaining() const;
  bool uses_charge_item() const { return kind == "plant" && spec.value("charge_item", false); }
  int charge_retriever(const Game& g) const;
  void reset_charge(Game& g);
  void update_charge(Game& g);
  void draw(const Game& g, uint8_t* px, int w, int h) const; // the score and clock, the objective, the board
  void render(const Game& g) const; // team marks over seats, the points' rings, a planted charge
  nlohmann::json save(const Game& g) const;
  void load(Game& g, const nlohmann::json& j);
  float num(const char* group, const char* k, float fb) const;
  // the creature hooks (creatures.cpp): a seat's creature thinks through the brain; a hit is allowed (friendly fire)
  // and remembered for the kill's credit. hitter: the seat hitting now (-1 the player or anything else)
  static bool think(Mobs& m, std::shared_ptr<Mob>& c, double dt);
  static bool may_hurt(Mobs& m, Mob& c);
  void hit(Mobs& m, int seat, const std::shared_ptr<Mob>& foe, float dmg); // a bot seat's blow on another creature
};

void match_checks(const nlohmann::json& tmpl);                    // --sim checks (at the end; match_checks.cpp)
int match_pic(const nlohmann::json& tmpl, const std::string& out); // --sim match_pic <out.png>
