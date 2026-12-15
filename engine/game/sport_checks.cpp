// --sim checks for the ball_sport_team_ai base (sport.h): each thing in its "includes", time injected.
#include "sport.h"
#include "achievements.h"
#include "game.h"
#include "physics.h"
#include "ui_kit.h"
#include <SDL3/SDL_scancode.h>
#include <filesystem>
#include <map>
#include <set>
using nlohmann::json;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
void sim_achievements(Game& g, json& earned, const double& t);

static const float DT = 1.0f / 60;
// a fixed level (a 60 m floor), the pitch 24 x 36 m with its centre 18 m ahead of the start (towards -z), a ball, three a side
static json demo(json rules = json::object(), json more = json::object()) {
  json sport = {{"pitch", {{"size", {24, 36}}, {"centre", {0, -18}}}}, {"teams", {{{"name", "RED"}, {"size", 3}}, {{"name", "BLUE"}, {"size", 3}}}}, {"rules", rules}};
  for (auto& [k, v] : more.items()) sport[k] = v;
  return {{"title", "SPORT CHECK"}, {"prompt", "sport check"}, {"genre", "Walking sim"}, {"fp", false}, {"mover", {{"speed", 4}, {"accel", 30}, {"gravity", 22}, {"jump", 1}}},
          {"cam", {{"offset", {0, 4, 6.5}}}}, {"start", {0, 0.1, 0}}, {"items", {{{"p", {0, -0.25, -18}}, {"s", {60, 0.5, 60}}, {"c", "#556655"}}}},
          {"physics", {{"relative", true}, {"bodies", {{{"id", "ball"}, {"kind", "ball"}, {"at", {0, 0.3, -18}}, {"model", false}}}}}}, {"sport", sport}};
}
static std::map<std::string, int> seen;
static void start(Game& g, GodotRng& rng, const json& rec, bool ai) {
  quiet(g, rng);
  g.ready();
  g.ai = ai;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 600 && g.state == "loading"; f++) step(g, DT);
  if (!ai) g.menu_choose(0);
  else
    for (int f = 0; f < 400 && g.state != "play"; f++) step(g, DT);
  seen.clear();
  g.happened = [](const std::string& e, const std::string&) { seen[e]++; };
}
static int idx(const Sport& s, int team, const char* role) {
  for (int i = 0; i < (int)s.agents.size(); i++)
    if (s.agents[i].team == team && s.agents[i].role == role) return i;
  return -1;
}
// the players stand still (speed 0) at the places the scene wants, the ball at rest where given
static void stage(Game& g, glm::vec3 ball) {
  g.sport->c.speed = 0, g.sport->pause = 0;
  PBody& b = g.phys->bodies[g.sport->ball];
  b.p = ball, b.v = glm::vec3(0);
  g.phys->wake(b);
}

void sport_checks() {
  GodotRng rng(23);
  {
    Game g;
    auto rec = demo({{"offside", false}, {"foul", false}, {"win", 0}},
                    {{"goal", {{"mode", "hoop"}, {"width", 0.58}, {"height", 3.05}, {"long_range", 6.75}}}});
    rec["physics"]["bodies"][0]["r"] = 0.12;
    start(g, rng, rec, false);
    Sport& s = *g.sport;
    const glm::vec3 rim(s.cx, s.y0 + s.c.gh, s.goal_of(0).z + 1.25f);
    auto& ball = g.phys->bodies[s.ball];
    stage(g, rim + glm::vec3(0, -0.4f, 0));
    s.tick(g, DT);
    ball.p = rim + glm::vec3(0, 0.4f, 0);
    s.tick(g, DT);
    const bool no_upward_basket = s.score[0] == 0;
    ball.p = rim + glm::vec3(0, -0.4f, 0);
    s.tick(g, DT);
    const bool falling_basket = s.score[0] == 3;
    stage(g, rim + glm::vec3(0, 0.32f - rim.y, 3.8f));
    for (auto& agent : s.agents) agent.cool = 100;
    const bool shot = s.shoot(g, s.ctl);
    for (int frame = 0; frame < 150 && s.score[0] == 3; ++frame) step(g, DT);
    check(no_upward_basket && falling_basket && shot && s.score[0] == 5,
          fmt("sport hoops: upward travel does not score, descending through the rim scores, and an arc shot scores two (score %d)", s.score[0]));
    g.free_all();
  }
  {
    Game g;
    auto rec = demo({{"win", 1}, {"time", 12}, {"shot_clock", 9}});
    rec["sport_periods"] = {{"count", 4}, {"seconds", 2}, {"break_seconds", 1}};
    rec["sport_overtime"] = {{"seconds", 3}};
    rec["sport_points_result"] = true;
    rec["sport_shot_clock"] = {{"seconds", 24}};
    rec["sport_player_switch"] = false;
    rec["sport_roster"] = {{"players_per_team", 2}};
    rec["sport_broadcast"] = {{"mode", "sideline"}, {"label", "BROADCAST"}, {"height", 14}, {"distance", 10},
                             {"follow", 0.9}, {"ball_weight", 1}};
    start(g, rng, rec, false);
    auto& s = *g.sport;
    const bool settings = s.agents.size() == 4 && !s.switching && s.c.shot_clock == 24 && s.c.win == 0;
    stage(g, {s.cx, s.y0 + 0.3f, s.cz});
    auto& ball = g.phys->bodies[s.ball];
    glm::mat4 view1, view2;
    const bool before = CourtCamera::pose(g, view1);
    ball.p.z += 8;
    const bool panned = before && CourtCamera::pose(g, view2) && view2[3].z > view1[3].z + 5 && view2[3].y > s.y0 + 12;

    s.last_team = 0;
    s.poss = 23.5;
    s.pause = 1;
    const auto frozen = s.period_clock;
    s.tick(g, 0.25f);
    const bool stopped = s.poss == 23.5 && s.period_clock == frozen;
    s.pause = 0;
    std::string violation;
    g.happened.add("clock_test", [&](const std::string& event, const std::string& detail) {
      if (event == "shot_clock") violation = detail;
    });
    s.tick(g, 0.5f);
    const bool timeout = s.last_team == 1 && violation == s.names[0];

    s.score[0] = s.score[1] = 7;
    for (int i = 0; i < 4; ++i) {
      s.pause = 0;
      s.period_clock = 1.99;
      s.tick(g, 0.02f);
    }
    const bool extra = !s.over && s.period == 5 && seen["period_start"] == 3 && seen["overtime"] == 1 &&
                       s.score[0] == 7 && s.score[1] == 7;
    s.pause = 0;
    s.period_clock = 2.99;
    s.tick(g, 0.02f);
    const bool repeated = !s.over && s.period == 6 && seen["overtime"] == 2;
    s.pause = 0;
    s.period_clock = 2.99;
    s.score[0] = 9;
    s.tick(g, 0.02f);
    check(settings && panned && stopped && timeout && extra && repeated && s.over && seen["match_won"] == 1,
          "sport rules: independent roster and view, stopped clocks, correct turnover, four quarters, repeated overtime and result by points");

    for (const char* root : {"sport_periods", "sport_overtime", "sport_points_result", "sport_shot_clock",
                             "sport_player_switch", "sport_roster", "sport_broadcast"}) rec[root] = false;
    g.free_all();
    Game off;
    start(off, rng, rec, false);
    auto& plain = *off.sport;
    check(plain.agents.size() == 6 && !plain.switching && plain.c.shot_clock == 0 && plain.c.win == 1 &&
          plain.regulation_periods == 1 && plain.overtime_seconds == 0 && !CourtCamera::pose(off, view1),
          "sport rules: turning the overlays off restores the original roster, removes the cameras and clocks, and makes switching unavailable");
    off.free_all();
  }
  {
    Game g;
    auto rec = demo({{"offside", false}, {"foul", false}, {"win", 0}});
    rec["sport_passing"] = rec["sport_pass_styles"] = rec["sport_pass_icons"] = true;
    start(g, rng, rec, false);
    auto& s = *g.sport;
    auto& ball = g.phys->bodies[s.ball];
    auto arrange = [&] {
      g.player.position = {s.cx, s.y0, s.cz};
      stage(g, g.player.position + glm::vec3(0, ball.r, 0));
      const int controlled = s.ctl;
      for (auto& agent : s.agents) {
        agent.pos = {s.cx + 10, s.y0, s.cz + 14};
        agent.cool = 100;
      }
      s.agents[0].pos = {s.cx - 7, s.y0, s.cz};
      s.agents[1].pos = {s.cx + 7, s.y0, s.cz};
      s.agents[controlled].pos = g.player.position;
      s.agents[controlled].cool = 0;
      s.pend_to = s.pend_from = -1;
      s.last_team = 0;
      s.last_agent = controlled;
    };
    arrange();
    g.want = {1, 0, 0};
    uint8_t keys[512] = {};
    g.keys = keys;
    auto key = [&](const char* action, bool down) {
      keys[g.key(action)] = down;
      if (const int mod = g.key_mod(action)) keys[mod] = down;
    };
    key("pass", true);
    s.tick(g, DT);
    const bool aimed = s.pend_to == 1 && ball.v.x > 0;
    key("pass", false);
    s.tick(g, DT);
    arrange();
    key("pass_target", true);
    s.tick(g, DT);
    const bool icon = s.pass_icon_count() == 2 && s.pend_to == 0 && ball.v.x < 0;
    key("pass_target", false);
    s.tick(g, DT);
    const int catch_count = seen["pass"];
    for (int frame = 0; frame < 120 && s.pend_to >= 0; ++frame) step(g, DT);
    const bool caught = s.last_agent == 0 && seen["pass"] == catch_count + 1 && glm::length(ball.v) < 1;
    check(aimed && icon && caught, "sport pass: movement aims right, the receiver key targets left, and the open player catches the ball");

    auto trajectory = [&](Sport::PassStyle style) {
      arrange();
      s.pass(g, s.ctl, 1, style);
      const float vertical = ball.v.y;
      float apex = ball.p.y - s.y0;
      for (int frame = 0; frame < 135 && s.pend_to >= 0; ++frame) {
        step(g, DT);
        apex = std::max(apex, ball.p.y - s.y0);
      }
      return glm::vec2(vertical, apex);
    };
    const auto chest = trajectory(Sport::PassStyle::chest);
    const auto bounce = trajectory(Sport::PassStyle::bounce);
    const auto lob = trajectory(Sport::PassStyle::lob);
    check(bounce.x < -1 && chest.x > bounce.x && lob.y > chest.y + 0.8f,
          fmt("sport pass: bounce launches downward, chest stays low, lob clears defenders (apex %.2f, %.2f, %.2f)",
              bounce.y, chest.y, lob.y));

    arrange();
    s.agents[3].pos = {s.cx + 3.5f, s.y0, s.cz};
    s.pass(g, s.ctl, 1, Sport::PassStyle::chest);
    for (int frame = 0; frame < 120 && s.pend_to >= 0; ++frame) step(g, DT);
    check(s.last_team == 1 && seen["pass_intercepted"] == 1,
          fmt("sport pass: a defender in a chest pass lane takes possession (team %d, interceptions %d)", s.last_team, seen["pass_intercepted"]));
    g.free_all();
  }
  {
    Game g;
    auto rec = demo({{"offside", false}, {"foul", true}, {"win", 0}, {"time", 60}},
                    {{"goal", {{"mode", "hoop"}, {"width", 0.55}, {"height", 3.05}}}});
    rec["physics"]["bodies"][0]["r"] = 0.12;
    rec["sport_hoop_scoring"] = {{"inside", 2}, {"outside", 3}, {"arc", 7.24}, {"corner", 6.7}, {"free_throw", 1}};
    rec["sport_free_throws"] = {{"release", 0.6}, {"window", 0.1}};
    start(g, rng, rec, false);
    auto& s = *g.sport;
    const auto rim = s.basket_of(0);
    const auto origin = rim + glm::vec3(0, -s.c.gh, 5);
    const bool scoring = s.basket_points(0, origin) == 2 &&
                         s.basket_points(0, rim + glm::vec3(0, 0, 7.4f)) == 3 &&
                         s.basket_points(0, rim + glm::vec3(6.8f, 0, 0.7f)) == 3 &&
                         s.basket_points(0, origin, true) == 1;
    g.player.position = origin;
    stage(g, origin + glm::vec3(0, 0.2f, 0));
    s.agents[s.ctl].pos = origin;
    auto& defender = s.agents[3];
    defender.pos = origin + glm::vec3(-0.5f, 0, 0);
    defender.vel = {2, 0, 0};
    const bool foul = s.shoot(g, s.ctl) && s.free_throws() && seen["free_throws"] == 1;
    uint8_t keys[512] = {};
    g.keys = keys;
    const int key = g.key("sport_shoot"), mod = g.key_mod("sport_shoot");
    const auto hold = [&](bool down) {
      keys[key] = down;
      if (mod) keys[mod] = down;
    };
    const auto time = s.clock;
    hold(true);
    for (int i = 0; i < 36; ++i) step(g, DT);
    hold(false);
    for (int i = 0; i < 160 && !seen["free_throw_made"] && !seen["free_throw_missed"]; ++i) step(g, DT);
    const bool first = s.score[0] == 1 && s.free_throws() && s.clock == time;
    hold(true);
    for (int i = 0; i < 8; ++i) step(g, DT);
    hold(false);
    for (int i = 0; i < 200 && s.free_throws(); ++i) step(g, DT);
    check(scoring && foul && first && !s.free_throws() && seen["free_throw_made"] == 1 && seen["free_throw_missed"] == 1 &&
          s.score[0] == 1 && s.last_team == 1,
          fmt("sport hoops: arc and corner use shooter position, fouled player gets timed free throws, one make and one miss (score %d, attempts %d)",
              s.score[0], seen["free_throw_attempt"]));
    // A shooting foul on a long attempt awards three throws. Let the AI take them at the marker.
    const auto long_origin = rim + glm::vec3(0, -s.c.gh, 8.1f);
    g.set_ai(true);
    g.player.position = long_origin;
    stage(g, long_origin + glm::vec3(0, 0.2f, 0));
    s.agents[s.ctl].pos = long_origin;
    defender.pos = long_origin + glm::vec3(-0.5f, 0, 0);
    defender.vel = {2, 0, 0};
    defender.stun = defender.fcool = 0;
    const bool long_foul = s.shoot(g, s.ctl);
    for (int i = 0; i < 650 && s.free_throws(); ++i) step(g, DT);
    check(long_foul && !s.free_throws() && s.score[0] == 4 && seen["free_throw_made"] == 4,
          fmt("sport hoops: auto-player takes all three throws from a long-range foul (score %d)", s.score[0]));
    g.free_all();
  }
  {
    Game g;
    auto rec = demo({{"offside", false}, {"foul", true}, {"shot_clock", 24}, {"win", 0}},
                    {{"goal", {{"mode", "hoop"}, {"width", 0.55}, {"height", 3.05}}}});
    rec["physics"]["bodies"][0]["r"] = 0.12;
    rec["sport_free_throws"] = {{"release", 0.6}, {"window", 0.1}};
    rec["sport_periods"] = {{"count", 4}, {"seconds", 60}};
    rec["sport_fouls"] = {{"personal_limit", 6}, {"bonus_from", 5}, {"bonus_shots", 2}, {"reserves_per_team", 1}};
    rec["sport_scoreboard"] = true;
    start(g, rng, rec, false);
    Sport& s = *g.sport;
    for (auto& agent : s.agents)
      agent.pos = {s.cx + 10.0f, s.y0, s.cz + (agent.team ? -14.0f : 14.0f)};
    auto& victim = s.agents[0];
    auto& defender = s.agents[3];
    victim.pos = {s.cx, s.y0, s.cz};
    defender.pos = victim.pos - glm::vec3(0.6f, 0, 0);
    defender.fouls = 5;
    s.team_fouls[1] = 4;
    stage(g, victim.pos + glm::vec3(1.25f, 0.15f, 0));
    s.last_team = 0, s.last_agent = 0;
    s.tick(g, DT);
    const bool bench = s.agents[7].available && !s.agents[7].reserve && !defender.available &&
                       defender.fouls == 6 && s.team_fouls[1] == 5 && seen["fouled_out"] == 1 && seen["substitution"] == 1;
    const bool bonus = s.free_throws() && seen["free_throws"] == 1 && s.ctl == 0;

    std::vector<uint8_t> with(320 * 180 * 4, 0), without(with.size(), 0);
    UiCanvas extra{g, with.data(), 320, 180, glm::vec2(-1)}, plain{g, without.data(), 320, 180, glm::vec2(-1)};
    s.hud(g, extra);
    s.scoreboard = false;
    s.hud(g, plain);
    const bool scoreboard = with != without;
    g.set_ai(true);
    for (int i = 0; i < 500 && s.free_throws(); ++i) step(g, DT);
    const bool paid = s.score[0] == 2 && seen["free_throw_made"] == 2;

    s.pause = 0;
    s.period_clock = 59.99;
    s.tick(g, 0.02f);
    const bool reset = s.period == 2 && s.team_fouls[1] == 0 && defender.fouls == 6 && !defender.available;
    check(bench && bonus && scoreboard && paid && reset,
          fmt("sport fouls: sixth foul substitutes a reserve, fifth team foul awards two throws and the quarter resets team fouls (period %d, throws %d)",
              s.period, seen["free_throw_made"]));
    g.free_all();
  }
  {
    Game g;
    auto rec = demo({{"offside", false}, {"foul", true}, {"time", 60}, {"shot_clock", 14}, {"win", 0}},
                    {{"pitch", {{"size", {15, 16}}, {"centre", {0, -8}}}},
                     {"goal", {{"mode", "hoop"}, {"width", 0.55}, {"height", 3.05}}}});
    rec["physics"]["bodies"][0]["r"] = 0.12;
    rec["sport_half_court"] = rec["sport_clear_arc"] = rec["sport_live_edges"] = true;
    rec["sport_target_score"] = {{"target", 21}, {"margin", 2}};
    rec["sport_hoop_scoring"] = {{"inside", 1}, {"outside", 2}, {"arc", 6.5}};
    start(g, rng, rec, false);
    auto& s = *g.sport;
    auto& ball = g.phys->bodies[s.ball];
    const auto rim = s.basket_of(0);
    const bool attached = s.basket_of(1) == rim && s.agents.size() == 6 &&
                          s.c.time == 0 && s.c.shot_clock == 0 && !s.c.foul;

    for (auto& a : s.agents) a.pos = {s.cx + 6.5f, s.y0, s.cz - 5};
    g.player.position = {s.cx - 6, s.y0, s.cz};
    stage(g, {s.cx + s.W * 0.5f + 0.2f, s.y0 + 2, s.cz});
    ball.v.x = 5;
    s.last_team = 0;
    s.tick(g, DT);
    const bool live_boundary = ball.v.x < 0 && s.last_team == 0 && s.pause == 0 && seen["out"] == 0;

    const glm::vec3 inside(rim.x, s.y0, rim.z + 3);
    const auto outside = inside + glm::vec3(0, 0, 4.4f);
    stage(g, inside + glm::vec3(0, 0.2f, 0));
    s.needs_clear = false;
    s.agents[3].pos = inside;
    s.tick(g, DT);
    const bool blocked = s.last_team == 1 && s.needs_clear && !s.shoot(g, 3);
    s.agents[3].pos = outside;
    ball.p = outside + glm::vec3(0, 0.2f, 0);
    s.tick(g, DT);
    const bool cleared = !s.needs_clear && seen["ball_cleared"] == 1 && s.shoot(g, 3);

    auto make = [&](int team, int shooter) {
      stage(g, {rim.x, s.y0 + 0.2f, rim.z + 3});
      s.last_team = team;
      s.needs_clear = false;
      if (shooter == s.ctl) g.player.position = inside;
      s.agents[shooter].pos = inside;
      s.shoot(g, shooter);
      ball.p = rim + glm::vec3(0, 0.3f, 0);
      s.tick(g, DT);
      ball.p = rim + glm::vec3(0, -0.3f, 0);
      s.tick(g, DT);
    };
    s.score[0] = s.score[1] = 20;
    make(0, s.ctl);
    const bool deuce = s.score[0] == 21 && s.score[1] == 20 && !s.over;
    make(0, s.ctl);
    const bool win = s.over && s.score[0] == 22 && seen["match_won"] == 1;
    check(attached && live_boundary && blocked && cleared && deuce && win,
          fmt("street court: shared hoop, live rebound, clear after a steal, and win by two (%d-%d, cleared %d)",
              s.score[0], s.score[1], seen["ball_cleared"]));
    g.free_all();
  }
  { // the offside rule on its own
    check(!Sport::offside(5, 3, {8, 6, 1}) && Sport::offside(7, 3, {8, 6, 1}) && !Sport::offside(7, 7.5f, {8, 6, 1}) && !Sport::offside(-1, -3, {8, 6, 1}) && !Sport::offside(7, 3, {8}),
          "sport: offside = past the centre line, past the ball and past all but one opponent; level with the second-last, behind the ball, in own half or against one opponent is not");
  }
  {
    Game g;
    start(g, rng, demo(), true);
    Sport& s = *g.sport;
    int keeper = idx(s, 0, "keeper");
    glm::vec3 b = g.phys->bodies[s.ball].p;
    check(g.sport && s.agents.size() == 6 && s.agents[s.ctl].avatar && s.ctl == 2 && glm::distance(glm::vec2(b.x, b.z), glm::vec2(s.cx, s.cz)) < 3.5f && keeper < 0,
          fmt("sport: 3 a side, the body is team 0's last player (%s), the ball is in the middle (%.1f, %.1f of %.1f, %.1f) after the kickoff", s.agents[s.ctl].role.c_str(), b.x, b.z, s.cx, s.cz));
    g.free_all();
  }
  { // the auto-player's match: players chase, pass, shoot; goals and the whistle; its plan names the role's job
    Game g;
    json rec = demo({{"win", 6}, {"time", 150}, {"shot_clock", 12}});
    start(g, rng, rec, true);
    json earned = json::array();
    double t = 0;
    sim_achievements(g, earned, t);
    std::set<std::string> plans;
    int f = 0;
    for (; f < 200 * 60 && !g.sport->over; f++, t += DT) {
      step(g, DT);
      if (f % 20 == 0) plans.insert(g.plan());
    }
    for (int k = 0; k < 60; k++) step(g, DT); // the achievement tally runs on the next step
    std::string how;
    for (auto& p : plans)
      if (p.find("chase the ball") != std::string::npos || p.find("pass to") != std::string::npos) how = p;
    int goals = seen["goal"] + seen["goal_against"];
    check(g.sport->over && goals >= 1 && seen["shot_taken"] >= 1 && seen["pass"] >= 1 && seen["match_over"] == 1 && !how.empty(),
          fmt("sport: the match ends after %.0f s: %d goals (%d-%d), %d shots, %d passes, %d offsides, %d fouls, %d out, %d shot clocks; plan \"%s\"", f / 60.0f, goals, g.sport->score[0], g.sport->score[1],
              seen["shot_taken"], seen["pass"], seen["offside"], seen["foul"], seen["out"], seen["shot_clock"], how.c_str()));
    check(g.ach->earned.contains("full_time") && g.ach->earned["full_time"]["by"] == "bot", "sport: the auto-player earns Full Time (by bot)");
    g.free_all();
    std::filesystem::remove(user_file("achievements.json"));
  }
  {
    Game g;
    json rec = demo({{"win", 1}});
    rec["results_screen"] = {{"source", "sport"}, {"fields", {"score", "home_scorers", "home_shots"}}};
    start(g, rng, rec, false);
    Sport& s = *g.sport;
    s.pause = 0;
    const int shooter = s.ctl;
    s.shoot(g, shooter);
    g.phys->bodies[s.ball].p = s.goal_of(0) + glm::vec3(0, 0.2f, -0.35f);
    s.tick(g, DT);
    check(s.over && g.ui && !g.ui->panels.empty() &&
          g.ui->panels.back().text.find("HOME SHOTS 1") != std::string::npos &&
          g.ui->panels.back().text.find("HOME SCORERS " + to_upper(s.agents[shooter].role)) != std::string::npos,
          "sport: full time shows the real scorer and the team's recorded shot");
    if (g.ui && !g.ui->panels.empty()) {
      auto pick = g.ui->panels.back().pick;
      pick(g, 0);
    }
    check(!s.over && s.score[0] == 0 && s.score[1] == 0,
          "sport: choosing play again restarts the fixture and resets its score");
    g.free_all();
  }
  { // roles: the keeper holds his goal, a defender stays behind a forward
    Game g;
    start(g, rng, demo({{"time", 0}, {"win", 0}}, {{"teams", {{{"name", "RED"}, {"size", 4}}, {{"name", "BLUE"}, {"size", 4}}}}}), true);
    Sport& s = *g.sport;
    float kz = 0, kd = 0, fa = 0, da = 0;
    int n = 0, k = idx(s, 1, "keeper"), d = idx(s, 1, "def"), fw = idx(s, 1, "fwd");
    for (int f = 0; f < 60 * 30; f++) {
      step(g, DT);
      if (f > 600) kz += fabsf(s.agents[k].pos.z - (s.cz - s.L * 0.5f)), kd += fabsf(s.agents[k].pos.x - s.cx), fa += s.att(1, s.agents[fw].pos), da += s.att(1, s.agents[d].pos), n++;
    }
    check(kz / n < 3.0f && kd / n < s.c.gw * 0.9f && da / n < fa / n,
          fmt("sport: over 20 s the keeper stays %.1f m from his goal line and %.1f m off the middle of it; the defender (%.1f m past the centre) stays behind the forward (%.1f)", kz / n, kd / n, da / n, fa / n));
    g.free_all();
  }
  { // a pass to a player past the second-last opponent and the ball is offside when he takes it: a free kick, the other team
    Game g;
    start(g, rng, demo(), true);
    Sport& s = *g.sport;
    stage(g, {s.cx, s.y0 + 0.3f, s.cz + 2});
    for (Sport::Agent& a : s.agents) a.pos = {s.cx + 9.0f, s.y0, s.cz + (a.team ? -13.0f : 14.0f)};
    s.agents[0].pos = {s.cx, s.y0, s.cz + 4};
    s.agents[1].pos = {s.cx, s.y0, s.cz - 9};   // team 0 attacks -z: 9 m past the centre line
    for (int i = 3; i < 6; i++) s.agents[i].pos = {s.cx + (i == 4 ? 6.0f : -6.0f - 3 * (i - 3)), s.y0, s.cz - 6.0f + 2 * (i - 3)}; // blue, off the line of the pass: att(0) = 6, 4, 2
    s.agents[5].pos.z = s.cz - 7.5f;
    g.player.position = {s.agents[s.ctl].pos.x, g.player.position.y, s.agents[s.ctl].pos.z};
    bool ok = s.pass(g, 0, 1);
    for (int f = 0; f < 240 && seen["offside"] == 0; f++) step(g, DT);
    const glm::vec3 bp = g.phys->bodies[s.ball].p;
    check(ok && seen["offside"] == 1 && s.last_team == 1 && s.pause > 0, fmt("sport: a pass to a player 9 m past the line with two opponents level with 6 and 7.5 m is whistled offside when he takes it (offside %d, free kick to team %d; pass ok %d, ball %.1f, %.1f, receiver %.1f, %.1f, last agent %d)", seen["offside"], s.last_team, (int)ok, bp.x, bp.z, s.agents[1].pos.x, s.agents[1].pos.z, s.last_agent));
    // the same pass with him level with the second-last is fine
    Game h;
    start(h, rng, demo(), true);
    Sport& t = *h.sport;
    stage(h, {t.cx, t.y0 + 0.3f, t.cz + 2});
    for (Sport::Agent& a : t.agents) a.pos = {t.cx + 9.0f, t.y0, t.cz + (a.team ? -13.0f : 14.0f)};
    t.agents[0].pos = {t.cx, t.y0, t.cz + 4}, t.agents[1].pos = {t.cx, t.y0, t.cz - 5.5f};
    for (int i = 3; i < 6; i++) t.agents[i].pos = {t.cx + (i == 4 ? 6.0f : -6.0f - 3 * (i - 3)), t.y0, t.cz - 6.0f + 2 * (i - 3)};
    t.agents[5].pos.z = t.cz - 7.5f;
    t.pass(h, 0, 1);
    for (int f = 0; f < 240 && seen["pass"] == 0 && seen["offside"] == 0; f++) step(h, DT);
    check(seen["offside"] == 0 && seen["pass"] >= 1, fmt("sport: the same pass to a player level with the second-last opponent is a completed pass (%d), not offside (%d)", seen["pass"], seen["offside"]));
    g.free_all(), h.free_all();
  }
  { // a foul: running into the one with the ball, away from the ball
    Game g;
    start(g, rng, demo(), true);
    Sport& s = *g.sport;
    for (Sport::Agent& a : s.agents) a.pos = {s.cx + 11.0f, s.y0, s.cz + (a.team ? -15.0f : 15.0f)};
    int carrier = 3, foul = 0;
    s.agents[carrier].pos = {s.cx, s.y0, s.cz};
    s.agents[foul].pos = {s.cx - 0.6f, s.y0, s.cz};
    stage(g, {s.cx + 1.3f, s.y0 + 0.3f, s.cz});
    s.last_team = 1, s.last_agent = carrier;
    for (int f = 0; f < 5; f++) step(g, DT);
    check(seen["foul"] == 1 && s.agents[foul].stun > 0 && s.last_team == 1 && s.pause > 0, fmt("sport: a player who runs into the carrier 1.9 m from the ball is whistled for a foul and stands out (stun %.1f s)", s.agents[foul].stun));
    g.free_all();
  }
  { // the shot clock, and the ball over a line
    Game g;
    start(g, rng, demo({{"shot_clock", 2}}), true);
    Sport& s = *g.sport;
    for (Sport::Agent& a : s.agents) a.pos = {s.cx + 11.0f, s.y0, s.cz + (a.team ? -15.0f : 15.0f)};
    stage(g, {s.cx, s.y0 + 0.3f, s.cz});
    s.last_team = 0, s.last_agent = -1, s.poss = 0;
    for (int f = 0; f < 150 && seen["shot_clock"] == 0; f++) step(g, DT);
    check(seen["shot_clock"] == 1 && s.last_team == 1, fmt("sport: a team that holds the ball 2 s without a shot loses it (shot clocks %d, ball to team %d)", seen["shot_clock"], s.last_team));
    stage(g, {s.cx + s.W * 0.5f + 1.0f, s.y0 + 0.3f, s.cz});
    s.last_team = 0;
    step(g, DT);
    check(seen["out"] == 1 && s.last_team == 1 && g.phys->bodies[s.ball].p.x < s.cx + s.W * 0.5f, "sport: the ball over the side line is out: the other team's, back inside");
    stage(g, {s.cx, s.y0 + 0.3f, s.cz - s.L * 0.5f - 0.6f});
    step(g, DT);
    check(seen["goal"] == 1 && s.score[0] == 1, "sport: the ball over the end line inside the posts is a goal for the team attacking it");
    g.free_all();
  }
  { // switching: the human takes the team-mate nearest the ball (key), the body goes there
    Game g;
    start(g, rng, demo(), false);
    uint8_t keys[512] = {};
    g.keys = keys;
    Sport& s = *g.sport;
    stage(g, {s.cx + 3, s.y0 + 0.3f, s.cz});
    for (int i = 0; i < 3; i++) s.agents[i].pos = {s.cx - 10.0f, s.y0, s.cz + 10.0f - 3 * i};
    s.agents[0].pos = {s.cx + 4, s.y0, s.cz};
    int was = s.ctl;
    keys[g.key("switch")] = 1;
    step(g, DT);
    keys[g.key("switch")] = 0;
    check(s.ctl == 0 && was == 2 && glm::distance(glm::vec2(g.player.position.x, g.player.position.z), glm::vec2(s.cx + 4, s.cz)) < 0.5f && seen["switched"] == 1,
          fmt("sport: the switch key puts the body in the team-mate nearest the ball (was %d, now %d, %.1f m from his place)", was, s.ctl, glm::distance(glm::vec2(g.player.position.x, g.player.position.z), glm::vec2(s.cx + 4, s.cz))));
    g.free_all();
  }
  { // the score and clock draw
    Game g;
    start(g, rng, demo(), true);
    int w = 320, h = 180;
    std::vector<uint8_t> px(w * h * 4, 0);
    UiCanvas cv{g, px.data(), w, h, glm::vec2(-1)};
    g.sport->hud(g, cv);
    long lit = 0;
    for (size_t i = 3; i < px.size(); i += 4) lit += px[i] != 0;
    check(lit > 100, fmt("sport: the score line draws %ld pixels", lit));
    g.free_all();
  }
}
