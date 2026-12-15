#pragma once
// Base ball_sport_team_ai: two teams of AI players round a ball (the physics base's, physics.h), with roles, passing,
// player switching and the sport's rules: offside, fouls, a shot clock, out of play, goals and a clock. Every team-mate
// and opponent is AI (the player's own seat is the walking body: the auto-player plays it through the same brain; a
// human may take any team-mate with the switch key). Not the match shell's seats (match.h are combat creatures): the
// players here are light agents drawn as blocky figures. Switched on by a record's "sport" object on top of "physics"
// (absent: Game::sport stays null and nothing changes):
//   "sport": {"ball": "ball",                                 the physics body played (empty: the first ball)
//     "pitch": {"size": [24, 36], "centre": [0, -18]},        width (x) and length (z), centre as an offset from the start
//     "goal": {"width": 6, "height": 2.5},
//     "teams": [{"name": "RED", "colour": "#d84030", "size": 3, "roles": ["def", "mid", "fwd"]}, {"name": "BLUE", ...}],
//         team 0 is the player's and attacks towards -z, team 1 towards +z; the player's body is team 0's last player
//     "roles": {"keeper": {"depth": 0.04, "follow": 0}, "def": {...}, "mid": {...}, "fwd": {...}},   depth 0 own goal line .. 1 theirs;
//                                                             follow: how far it slides towards the ball (0..1)
//     "speed": 4.2, "kick": {"pass": 13, "shoot": 17, "lift": 1.5, "reach": 0.9}, "shoot_range": 15, "skill": 0.8,
//     "rules": {"offside": true, "foul": true, "shot_clock": 12, "win": 3, "time": 180}}      0 or absent: that rule is off
// The ball is a physics body: players dribble it with Physics::strike and kick it with Physics::kick. A pass to a
// player standing beyond the second-last opponent and past the ball (in the attacking half) is offside if that player
// touches it first (a free kick to the others); a player who runs into a ball carrier away from the ball fouls (a free
// kick, the fouler stands out 1.5 s); a team that holds the ball shot_clock seconds without a shot loses it; the ball
// over a line is the other team's. Keys: switch (Right Shift) takes the team-mate nearest the ball; pass (Right Ctrl)
// passes to the best team-mate. Events: goal (team), goal_against, pass, offside, foul, out, shot_clock, shot_taken,
// switched, kickoff, match_over, match_won, match_lost. Achievement kinds "/ev/goal", "/ev/pass", "/ev/match_over".
// Worlds: a flat pitch at the player's start height (a fixed level or the block sandbox; the endless world's hills
// are not followed). Not saved in the live rebuild.
#include <glm/glm.hpp>
#include <map>
#include <memory>
#include <nlohmann/json.hpp>
#include <string>
#include <vector>

struct Game;
struct UiCanvas;

struct Sport {
  struct Agent {
    int team = 0;
    std::string role;
    glm::vec3 pos{0}, home{0}, vel{0};
    float yaw = 0, lane = 0, cool = 0, stun = 0, fcool = 0;
    bool avatar = false; // the player's body (its position is the game's)
    bool available = true, reserve = false;
    int fouls = 0;
  };
  nlohmann::json spec;
  std::vector<Agent> agents;
  std::vector<std::string> names{"RED", "BLUE"};
  std::vector<std::string> colours{"#d84030", "#3060e0"};
  int ball = -1, ctl = -1, score[2] = {0, 0}, steps = 0, last_team = -1, last_agent = -1, passes = 0; // ctl: the agent the player's body is
  int pend_to = -1, pend_from = -1; bool pend_off = false; double pend_t = 0;                        // a pass in the air: receiver, passer, was the receiver offside
  double clock = 0, pause = 0, poss = 0, said_t = 0, sw_cool = 0;
  float cx = 0, cz = 0, y0 = 0, W = 24, L = 36;
  bool over = false, s_was = false, p_was = false;
  std::string said, goal_line, doing;
  float off_line[2] = {1e9f, 1e9f}; // per team: how far past the centre line a player may stand and not be offside (the second-last opponent)
  glm::vec3 wish{0};   // what the auto-player's body does next (Sport::bot)

  static std::shared_ptr<Sport> make(const nlohmann::json& rec); // null without "sport" (or "physics")
  struct Cfg { float speed = 4.2f, pass = 13, shoot = 17, lift = 1.5f, reach = 0.9f, range = 15, skill = 0.8f, gw = 6, gh = 2.5f, shot_clock = 0, win = 3, time = 0; bool offside = true, foul = true; std::map<std::string, glm::vec2> role; } c; // the record's numbers, read once in setup (role: depth, follow)
  int dirz(int team) const { return team == 0 ? -1 : 1; }                          // the way a team attacks along z
  glm::vec3 basket_of(int team) const;
  int basket_points(int team, glm::vec3 origin, bool free_throw = false) const;
  int basket_direction(int team) const { return half_court ? -1 : dirz(team); }
  float att(int team, glm::vec3 p) const { return basket_direction(team) * (p.z - cz); }         // distance past the centre line, towards their goal
  glm::vec3 goal_of(int team) const { return {cx, y0, cz + basket_direction(team) * L * 0.5f}; } // the goal that team attacks
  void setup(Game& g);                    // after the ball: players on their kickoff spots, the ball in the middle
  void tick(Game& g, float dt);           // one play step
  glm::vec3 bot(Game& g, glm::vec3 want); // the auto-player's body
  void render(const Game& g) const;       // the lines, the goals, the players
  void hud(const Game& g, UiCanvas& cv) const;
  // rules, as pure functions (checked on their own)
  static bool offside(float receiver, float ball, std::vector<float> opponents); // all measured towards the goal they attack; opponents' field players and keeper
  // play
  int pick_pass(const Game& g, int from) const;         // the best team-mate to pass to (-1 none)
  enum class PassStyle { legacy, chest, bounce, lob };
  bool pass(Game& g, int from, int to, PassStyle style = PassStyle::legacy);                 // kick it to them; bookkeeping for offside
  bool shoot(Game& g, int from);
  bool switch_to(Game& g, int to);                      // the player's body takes that team-mate's place
  void restart(Game& g, int team, glm::vec3 at, const std::string& why, double secs = 1.2); // a free kick, a throw-in, a kickoff
  void say(const std::string& t) { said = t, said_t = 2.0; }
  static nlohmann::json achievements(const nlohmann::json& rec, nlohmann::json list);

private:
  void _think(Game& g, int i, float dt);
  bool _rules(Game& g, float dt); // true: play stopped (a goal, a whistle)
  void _kickoff(Game& g, int team);
  void _kick(Game& g, int i, glm::vec3 to, float speed, float lift);
  void _event(Game& g, const std::string& e, const std::string& w);

public:
  bool hoops = false;
  bool switching = true, points_at_buzzer = false;
  int period = 1, regulation_periods = 1;
  double period_clock = 0, overtime_seconds = 0, period_break = 0;
private:
  glm::vec3 previous_ball{0}, shot_origin{0};
  void finish(Game& g, int winner);
public:
  bool directed_pass = false, pass_styles = false, pass_icons = false;
  int pass_icon_count() const;
private:
  PassStyle pass_style = PassStyle::chest;
  bool style_was = false;
  unsigned icon_was = 0;
  int aimed_pass(const Game& g, int from) const;
  int pass_slot(int slot) const;
  bool can_pass(const Game& g) const;
  PassStyle choose_pass_style(int from, int to) const;
public:
  bool free_throws() const { return throw_count > 0; }
  bool hoop_scoring = false;
  double throw_release_target = 0;
  int team_fouls[2] = {0, 0};
  int foul_out = 0, bonus_from = 0;
  bool scoreboard = false;
  bool half_court = false, live_edges = false, clear_arc = false, needs_clear = false;
  int win_margin = 1;
  void constrain_avatar(Game& g) const;
private:
  bool outside_arc(int team, glm::vec3 at) const;
  bool target_won(int team) const;
  int bonus_shots = 2;
  void record_foul(Game& g, int offender);
  void award_throws(Game& g, int shooter, int count);
  float arc_radius = 0, corner_width = 0;
  int inside_points = 2, outside_points = 2, foul_points = 1, shot_team = -1;
  int throw_count = 0, throw_shooter = -1;
  double throw_time = 0, throw_window = 0;
  bool throw_flying = false, throw_pressed = false;
  void launch_hoop(Game& g, int from, glm::vec3 target);
  void place_free_throw(Game& g);
  void tick_free_throw(Game& g, float delta);
  bool start_shooting_foul(Game& g, int from);
};

namespace CourtCamera {
const nlohmann::json* profiles(const nlohmann::json& rec);
const nlohmann::json* selected(const Game& g);
std::string label(const Game& g);
void cycle(Game& g);
bool pose(const Game& g, glm::mat4& camera);
float fov(const Game& g);
}

void sport_checks(); // --sim checks (at the end; sport_checks.cpp)
