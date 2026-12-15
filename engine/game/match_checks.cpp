// match_shell_teams_rounds's --sim checks (match.h): every part of the base with time injected, the auto-player
// winning a capture match; --sim match_pic <out.png> puts a round (and <out>_board.png the scoreboard) on screen.
#include "match.h"
#include "achievements.h"
#include "combat.h"
#include "game.h"
#include "gdmath.h"
#include "ps1.h"
#include "sandbox.h"
#include "ui_kit.h"
#include <SDL3/SDL_scancode.h>
#include <set>
#include <stb_image_write.h>
using nlohmann::json;
using namespace gd;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
json record(const std::string& prompt);
void sim_achievements(Game& g, json& earned, const double& t);
void tv_frame(Game& g, const Target& target, std::vector<uint8_t>& px); // sim_box.cpp

constexpr float DT = 1.0f / 60;
static void run(Game& g, float s) { for (int i = 0, n = (int)lroundf(s * 60); i < n; i++) step(g, DT); }

static json team(const char* name, const char* colour, int size, const char* kind, json spawn) {
  return {{"name", name}, {"colour", colour}, {"size", size}, {"kind", kind}, {"spawns", json::array({spawn})}};
}
// The demo record: combat's fixed level (a 60 m floor) with "match" over a small default (RED v BLUE, 2 a side).
static json demo(const json& tmpl, const json& match) {
  json m = {{"teams", json::array({team("RED", "#d84030", 2, "zombie", {0, 0.1, 12}), team("BLUE", "#3060e0", 2, "zombie", {0, 0.1, -12})})},
            {"rounds", {{"win", 2}, {"time", 60}, {"freeze", 0}, {"between", 1}}}, {"respawn", {{"mode", "wave"}, {"every", 5}}}};
  for (auto& [k, v] : match.items()) m[k] = v;
  return {{"title", "MATCH CHECK"}, {"prompt", "match check"}, {"genre", "Walking sim"}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]}, {"start", {0, 0.1, 12}},
          {"sky", "#86b4e0"}, {"ambient", "#e0dcd0"}, {"sun", {-55, 30}}, // daylight, so the demo pictures read (the default sky is a night's)
          {"items", {{{"p", {0, -0.25, 0}}, {"s", {60, 0.5, 60}}, {"c", "#556655"}}}},
          {"combat", {{"health", 20}, {"hit", {{"damage", 5}, {"reach", 2.2}, {"every", 0.45}}}}}, {"match", m}};
}

static void play(Game& g, GodotRng& rng, const json& rec, bool ai) {
  quiet(g, rng);
  g.ready();
  g.ai = ai;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, DT);
  if (!ai) g.menu_choose(0);
}

static MobP bot(Game& g, int seat) { return g.match->seats[seat].mob.lock(); }
static int first_of(Game& g, int t) { // the first bot seat of team t
  for (int i = 0; i < (int)g.match->seats.size(); i++)
    if (g.match->seats[i].team == t && !g.match->seats[i].player) return i;
  return -1;
}
static float flat(glm::vec3 a, glm::vec3 b) { return glm::length(glm::vec2(a.x - b.x, a.z - b.z)); }

void match_checks(const json& tmpl) {
  GodotRng rng(23);
  {
    Game g;
    json plain = demo(tmpl, json::object()), box = record("minecraft"), bare = plain;
    plain.erase("match"), bare.erase("combat"), box["match"] = json::object();
    play(g, rng, plain, false);
    check(!g.match && !Match::make(box) && !Match::make(bare), "match: a record without \"match\" has none (old records unchanged); a block sandbox or a walking sim without \"combat\" gets none");
    g.free_all();
  }
  { // teams of seats, spawn spots, who is a foe; the count-in holds everyone
    Game g;
    std::vector<std::string> said;
    play(g, rng, demo(tmpl, {{"rounds", {{"win", 2}, {"time", 60}, {"freeze", 1}, {"between", 1}}}}), false);
    g.happened = [&](const std::string& e, const std::string& w) { said.push_back(e + " " + w); };
    step(g, DT);
    Match& M = *g.match;
    Mobs& m = g.arena->mobs;
    bool seats = M.seats.size() == 4 && M.seats[0].player && m.live.size() == 3 && M.state == "round" && M.round == 1;
    bool spots = flat(g.player.position, {0, 0, 12}) < 0.1f;
    for (int i = 1; i < 4; i++) {
      MobP c = bot(g, i);
      spots &= c && c->team == M.seats[i].team && c->seat == i && flat(c->p, M.seats[i].team ? glm::vec3(0, 0, -12) : glm::vec3(0, 0, 12)) < 1.5f;
    }
    bool foes = !m.hostile(*bot(g, 1)) && m.hostile(*bot(g, 2)) && m.hostile(*bot(g, 3));
    glm::vec3 was = bot(g, 2)->p;
    run(g, 0.8f);
    bool held = flat(bot(g, 2)->p, was) < 0.05f && M.frozen();
    run(g, 2);
    check(seats && spots && foes && held && flat(bot(g, 2)->p, was) > 1.0f && std::count(said.begin(), said.end(), "round_start 1") == 1,
          fmt("match: RED and BLUE 2 a side: you + 3 bot seats on their team's spawn spot, the other team's are foes, a team-mate is not; the 1 s count-in holds them, then they move (%.1f m)", flat(bot(g, 2)->p, was)));
    g.free_all();
  }
  { // bot seats fight each other through the seat brain; kills are credited to the seat that made them (not the player's
    // /killed); the dead come back together at the next respawn wave on their spawn spot
    Game g;
    play(g, rng, demo(tmpl, {{"teams", json::array({team("RED", "#d84030", 3, "zombie", {0, 0.1, 12}), team("BLUE", "#3060e0", 3, "boar", {0, 0.1, -12})})}}), false);
    step(g, DT);
    Match& M = *g.match;
    g.player.position = glm::vec3(25, 0.1f, 25); // out of the way: the bots meet each other
    int f = 0, dead = -1;
    for (; f < 60 * 40 && dead < 0; f++) {
      step(g, DT), g.player.position = glm::vec3(25, 0.1f, 25);
      for (int i = 1; i < (int)M.seats.size() && dead < 0; i++) if (!M.seats[i].alive) dead = i;
    }
    int kills = 0;
    for (auto& s : M.seats) kills += s.kills;
    double wave = M.wave_t;
    int back = 0;
    for (; back < 60 * 6 && dead >= 0 && !M.seats[dead].alive; back++) step(g, DT), g.player.position = glm::vec3(25, 0.1f, 25);
    MobP c = dead >= 0 ? bot(g, dead) : nullptr;
    json killed = g.arena->stats["killed"];
    int theirs = 0;
    for (auto& [k, v] : killed.items()) theirs += v.get<int>();
    check(dead >= 0 && kills == 1 && theirs == 0 && c && M.seats[dead].alive && fabsf(back / 60.0f - (float)wave) < 0.1f &&
              flat(c->p, M.seats[dead].team ? glm::vec3(0, 0, -12) : glm::vec3(0, 0, 12)) < 2,
          fmt("match: the bot seats fight: %s down after %.1f s, the kill credited to a seat (%d), not to the player's /killed (%d); back at the respawn wave %.1f s later on its spawn spot",
              dead >= 0 ? M.seats[dead].name.c_str() : "nobody", f / 60.0f, kills, theirs, back / 60.0f));
    g.free_all();
  }
  { // no friendly fire (unless the record asks); the player's kill scores a point; "instant" respawns after its delay
    Game g;
    std::vector<std::string> said;
    play(g, rng, demo(tmpl, {{"score", {{"kill", 1}}}, {"respawn", {{"mode", "instant"}, {"delay", 1.5}}}}), false);
    g.happened = [&](const std::string& e, const std::string& w) { said.push_back(e + " " + w); };
    step(g, DT);
    Match& M = *g.match;
    Mobs& m = g.arena->mobs;
    MobP ally = bot(g, 1), foe = bot(g, first_of(g, 1));
    double hp = ally->hp;
    m.hurt(ally, 5, g.player.position);
    bool spared = ally->hp == hp;
    M.spec["friendly_fire"] = true, m.hurt(ally, 5, g.player.position);
    bool ff = ally->hp == hp - 5;
    m.hurt(foe, 9999, g.player.position), step(g, DT);
    bool scored = M.teams[0].points == 1 && M.seats[0].kills == 1 && M.seats[0].score == 1 && g.arena->stats["match_kills"] == 1 && std::count(said.begin(), said.end(), "kill you") == 1;
    int s = first_of(g, 1), f = 0;
    for (; f < 60 * 3 && !M.seats[s].alive; f++) step(g, DT);
    check(spared && ff && scored && fabsf(f / 60.0f - 1.5f) < 0.1f, fmt("match: your blow on a team-mate does nothing (friendly_fire: true: it does); your kill scores RED 1 (kills 1, event kill you); \"instant\" brings the foe back %.2f s later", f / 60.0f));
    g.free_all();
  }
  {
    Game g;
    play(g, rng, demo(tmpl, json::object()), false);
    step(g, DT);
    Match& m = *g.match;
    uint8_t keys[SDL_SCANCODE_COUNT]{};
    g.keys = keys;
    keys[g.key("scores")] = 1;
    constexpr int w = 276, h = 191;
    const auto render = [&](json rule) {
      g.rec["scoreboard"] = std::move(rule);
      std::vector<uint8_t> rgba(w * h * 4);
      m.draw(g, rgba.data(), w, h);
      return rgba;
    };
    m.seats[0].score = 11;
    auto hidden = render(false), default_board = render(true), points_board = render({{"extra", "score"}});
    m.seats[0].score = 21;
    const auto changed_board = render({{"extra", "score"}});
    const json saved = m.save(g);
    m.load(g, saved);
    check(hidden != default_board && points_board != default_board && changed_board != points_board &&
          m.seats[0].score == 21, "scoreboard: the toggle, score column and saved personal totals work");
    g.free_all();
  }
  { // rounds by elimination ("none"): a team wiped out loses the round; a knocked-out player stays out until the next
    // round; first to 2 rounds wins the match (results panel, match_won, a win)
    Game g;
    std::vector<std::string> said;
    play(g, rng, demo(tmpl, {{"teams", json::array({team("RED", "#d84030", 1, "zombie", {0, 0.1, 12}), team("BLUE", "#3060e0", 1, "zombie", {0, 0.1, -12})})},
                             {"respawn", {{"mode", "none"}}}}), false);
    g.happened = [&](const std::string& e, const std::string& w) { said.push_back(e + " " + w); };
    step(g, DT);
    Match& M = *g.match;
    Mobs& m = g.arena->mobs;
    g.rec["results_screen"] = {{"source", "match"}, {"fields", {"team_kills", "team_deaths", "eliminations_medal"}}};
    m.hurt(bot(g, 1), 9999, g.player.position), run(g, 0.1f);
    bool r1 = M.state == "end" && M.won_by == 0 && M.teams[0].rounds == 1;
    run(g, 1);
    bool r2 = M.round == 2 && M.state == "round" && bot(g, 1) && bot(g, 1)->mode != "dead";
    M.spec["rounds"]["between"] = 4; // longer than the arena's own 3 s wake
    g.arena->life.hurt(999, glm::vec3(INF)), run(g, 0.1f);
    bool lost = M.state == "end" && M.won_by == 1;
    run(g, 3.6f);
    bool out = g.arena->life.dead; // still down through the round's end, past the arena's 3 s
    run(g, 0.5f);
    bool up = M.round == 3 && !g.arena->life.dead && g.arena->life.hp == 20;
    m.hurt(bot(g, 1), 9999, g.player.position), run(g, 0.1f);
    for (auto& seat : M.seats) {
      seat.kills = seat.team == 0 ? 7 : 2;
      seat.deaths = seat.team == 0 ? 3 : 6;
    }
    run(g, 4.1f);
    bool over = M.state == "over" && g.wins == 1 && g.ui && !g.ui->panels.empty() && g.ui->panels.back().title == "RED WINS 2-1" && g.arena->stats["rounds"] == 2;
    const std::string report = over ? g.ui->panels.back().text : "";
    check(report.find("TEAM KILLS RED 7 / BLUE 2") != std::string::npos &&
              report.find("TEAM DEATHS RED 3 / BLUE 6") != std::string::npos &&
              report.find("ELIMINATIONS MEDAL GOLD") != std::string::npos,
          "match results: the report shows each team's recorded kills and deaths and the player's elimination medal");
    bool told = std::count(said.begin(), said.end(), "round_won 1") && std::count(said.begin(), said.end(), "round_lost 2") && std::count(said.begin(), said.end(), "match_won RED") && std::count(said.begin(), said.end(), "win ");
    check(r1 && r2 && lost && out && up && over && told, fmt("[%d%d%d%d%d%d%d %s] ", r1, r2, lost, out, up, over, told, g.ui && !g.ui->panels.empty() ? g.ui->panels.back().title.c_str() : "-") + "match: elimination: BLUE wiped out, RED takes round 1; you knocked out, BLUE round 2 (you stay down until round 3); RED takes round 3: \"RED WINS 2-1\", match_won, a win");
    g.free_all();
  }
  { // the round clock and the score: the time out with even points is a draw; a score target ends the round
    Game g;
    std::vector<std::string> said;
    play(g, rng, demo(tmpl, {{"rounds", {{"win", 1}, {"time", 3}, {"freeze", 0}, {"between", 1}}}, {"score", {{"kill", 1}, {"to", 2}}}}), false);
    g.happened = [&](const std::string& e, const std::string& w) { said.push_back(e + " " + w); };
    g.player.position = glm::vec3(25, 0.1f, 25);
    step(g, DT);
    Match& M = *g.match;
    for (auto& s : M.seats) // the bots stand: nothing scores
      if (auto c = s.mob.lock()) c->team = c->seat = -1;
    for (int f = 0; f < 60 * 4 && M.state == "round"; f++) step(g, DT), g.player.position = glm::vec3(25, 0.1f, 25);
    bool draw = M.state == "end" && M.won_by == -1 && M.t < 0.1 && std::count(said.begin(), said.end(), "round_end draw");
    run(g, 1.1f);
    M.teams[1].points = 2, step(g, DT);
    check(draw && M.round == 2 && M.won_by == 1 && M.teams[1].rounds == 1, fmt("match: a 3 s round with no score ends a draw on the clock; BLUE reaching the score target (2) takes round %d", M.round));
    g.free_all();
  }
  { // objective zone: a team alone in it scores each second; a foe in it too stops the scoring
    Game g;
    play(g, rng, demo(tmpl, {{"teams", json::array({team("RED", "#d84030", 1, "zombie", {0, 0.1, 0}), team("BLUE", "#3060e0", 1, "zombie", {0, 0.1, -28})})},
                             {"objective", {{"kind", "zone"}, {"points", json::array({{{"name", "A"}, {"at", {0, 0.1, 0}}, {"radius", 3}}})}}}}), false);
    step(g, DT);
    Match& M = *g.match;
    run(g, 3.05f);
    double held = M.teams[0].points;
    MobP c = bot(g, 1);
    float hp0 = 1;
    for (int f = 0; f < 120; f++) c->p = c->at = glm::vec3(1, 0.1f, 1), c->v = glm::vec3(0), step(g, DT), hp0 = (float)g.arena->life.hp;
    check(held == 3 && M.teams[0].points == 3 && M.teams[1].points == 0 && M.points[0].owner == -1,
          fmt("match: zone A: RED alone in it scores 1 a second (%.0f after 3 s); BLUE in it too: nobody scores for 2 s (RED %.0f, BLUE %.0f)", held, M.teams[0].points, M.teams[1].points));
    (void)hp0;
    g.free_all();
  }
  { // objective capture: alone in it, taken over capture_s; captured event; "all" taken wins the round
    Game g;
    std::vector<std::string> said;
    play(g, rng, demo(tmpl, {{"teams", json::array({team("RED", "#d84030", 1, "zombie", {0, 0.1, 0}), team("BLUE", "#3060e0", 1, "zombie", {0, 0.1, -28})})},
                             {"objective", {{"kind", "capture"}, {"capture_s", 2}, {"all", true}, {"points", json::array({{{"name", "A"}, {"at", {0, 0.1, 0}}, {"radius", 3}}})}}}}), false);
    g.happened = [&](const std::string& e, const std::string& w) { said.push_back(e + " " + w); };
    step(g, DT);
    Match& M = *g.match;
    run(g, 1);
    double part = M.points[0].part;
    int f = 0;
    for (; f < 60 * 3 && M.state == "round"; f++) step(g, DT);
    check(fabs(part - 0.5) < 0.05 && M.seats[0].captures == 1 && M.seats[0].score == 1 && M.points[0].owner == 0 && M.state == "end" && M.won_by == 0 && std::count(said.begin(), said.end(), "captured A") == 1,
          fmt("match: capture A: half taken after 1 s (%.2f), RED's after 2 s (event captured A), every point taken: RED wins the round", part));
    g.free_all();
  }
  { // objective plant: the attack stands plant_s on a site, the fuse runs out: the attack wins; the defence defuses
    Game g, h;
    std::vector<std::string> said;
    json site = json::array({{{"name", "A"}, {"at", {0, 0.1, 0}}, {"radius", 3}}});
    json obj = {{"kind", "plant"}, {"attack", 0}, {"plant_s", 1}, {"fuse", 2}, {"defuse_s", 2}, {"blast", {{"radius", 4}, {"damage", 40}}}, {"points", site}};
    play(g, rng, demo(tmpl, {{"teams", json::array({team("RED", "#d84030", 1, "zombie", {0, 0.1, 0}), team("BLUE", "#3060e0", 1, "zombie", {0, 0.1, -40})})}, {"objective", obj}}), false);
    g.happened = [&](const std::string& e, const std::string& w) { said.push_back(e + " " + w); };
    step(g, DT);
    Match& M = *g.match;
    run(g, 1.1f);
    bool planted = M.planted == 0 && std::count(said.begin(), said.end(), "planted A");
    g.player.position = glm::vec3(0, 0.1f, 20);
    for (int f = 0; f < 60 * 3 && M.state == "round"; f++) step(g, DT);
    bool boom = M.state == "end" && M.won_by == 0 && std::count(said.begin(), said.end(), "exploded A");
    obj["attack"] = 1, obj["defuse_s"] = 1; // now RED defends: BLUE's bot spawns on the site and plants; you come and defuse
    play(h, rng, demo(tmpl, {{"teams", json::array({team("RED", "#d84030", 1, "zombie", {0, 0.1, 20}), team("BLUE", "#3060e0", 1, "boar", {0, 0.1, 0})})}, {"objective", obj}}), false);
    said.clear();
    h.happened = [&](const std::string& e, const std::string& w) { said.push_back(e + " " + w); };
    step(h, DT);
    Match& N = *h.match;
    for (int f = 0; f < 60 * 2 && N.planted < 0; f++) step(h, DT), h.player.position = glm::vec3(0, 0.1f, 20);
    bool theirs = N.planted == 0 && std::count(said.begin(), said.end(), "enemy_planted A");
    if (MobP c = bot(h, 1)) h.arena->mobs.hurt(c, 9999, h.player.position); // the planter falls: the charge still has to be defused
    for (int f = 0; f < 60 * 2 && N.state == "round"; f++) step(h, DT), h.player.position = glm::vec3(0.5f, 0.1f, 0.5f);
    check(planted && boom && theirs && N.state == "end" && N.won_by == 0 && std::count(said.begin(), said.end(), "defused A"),
          "match: plant: RED stands 1 s on site A (planted A), the 2 s fuse goes off (exploded A): RED wins; defending, BLUE's bot plants (enemy_planted A), you stand 1 s on it: defused A, RED wins");
    g.free_all(), h.free_all();
  }
  { // the lobby: settings to cycle, START begins round 1 with them
    Game g;
    play(g, rng, demo(tmpl, {{"lobby", {{"size", {1, 2, 3}}, {"win", {1, 2, 3}}, {"time", {30, 60, 90}}}}}), false);
    step(g, DT);
    Match& M = *g.match;
    bool open = M.state == "lobby" && g.ui && g.ui->panels.size() == 1 && g.ui->panels[0].title == "LOBBY" && g.ui->panels[0].items.size() == 4 && g.arena->mobs.live.empty();
    UiPanel& p = g.ui->panels[0];
    p.pick(g, 1), p.pick(g, 2), step(g, DT);
    std::string size = g.ui->panels[0].items[1].text, win = g.ui->panels[0].items[2].text;
    g.ui->panels[0].pick(g, 0), step(g, DT);
    check(open && size == "TEAM SIZE: 3" && win == "ROUNDS TO WIN: 3" && M.seats.size() == 6 && M.state == "round" && g.arena->mobs.live.size() == 5 && g.ui->panels.empty(),
          "match: the LOBBY panel (START, team size, rounds, time) before any creature; team size 3 and rounds 3 picked; START: round 1 with 5 bot seats");
    g.free_all();
  }
  { // a live rebuild keeps the match: the round, the score, each seat on its creature
    Game g, h;
    json rec = demo(tmpl, json::object());
    play(g, rng, rec, false);
    run(g, 2);
    g.match->teams[1].points = 3, g.match->seats[2].kills = 2;
    json saved = g.save();
    play(h, rng, rec, false);
    h.load(saved);
    MobP c = bot(h, 3);
    check(h.match->round == 1 && h.match->teams[1].points == 3 && h.match->seats[2].kills == 2 && c && c->seat == 3 && c->team == 1 && h.arena->mobs.hostile(*c),
          "match: a live rebuild keeps the round, BLUE's 3 points, a seat's 2 kills and each seat on its creature");
    g.free_all(), h.free_all();
  }
  { // the auto-player: START in the lobby, takes the points with its team, wins the match, earns "Champion"
    Game g;
    json pts = json::array({{{"name", "A"}, {"at", {-6, 0.1, 0}}, {"radius", 3}}, {{"name", "B"}, {"at", {6, 0.1, 0}}, {"radius", 3}}});
    json rec = demo(tmpl, {{"teams", json::array({team("RED", "#d84030", 3, "zombie", {0, 0.1, 12}), team("BLUE", "#3060e0", 2, "goat", {0, 0.1, -12})})},
                           {"rounds", {{"win", 2}, {"time", 60}, {"freeze", 1}, {"between", 2}}},
                           {"objective", {{"kind", "capture"}, {"capture_s", 3}, {"all", true}, {"points", pts}}}, {"lobby", {{"size", {2, 3}}}}});
    rec["match"]["teams"][1]["size"] = 2;
    rec["achievements"] = {{{"id", "champion"}, {"name", "Champion"}, {"at", "/ev/match_won"}, {"n", 1}, {"plan", "win a team match"}}};
    play(g, rng, rec, true);
    json earned = json::array();
    double now = 0;
    sim_achievements(g, earned, now);
    std::set<std::string> plans;
    bool lobby = false;
    int won = 0, lost = 0;
    for (int f = 0; f < 60 * 240 && earned.empty(); f++) {
      step(g, DT), now = f / 60.0;
      lobby |= g.match->state == "lobby" && g.ui && !g.ui->panels.empty();
      won = std::max(won, g.match->teams[0].rounds), lost = std::max(lost, g.match->teams[1].rounds);
      if (g.state == "play" && f % 30 == 0) plans.insert(g.plan());
    }
    bool says = std::any_of(plans.begin(), plans.end(), [](const std::string& p) { return p.find("Goal: Champion") == 0 && p.find("round 1") != std::string::npos && p.find("take point") != std::string::npos; });
    bool starts = std::any_of(plans.begin(), plans.end(), [](const std::string& p) { return p.find("start the match") != std::string::npos; });
    std::string any;
    for (auto& p : plans) if (p.find("round 1") != std::string::npos) any = p;
    check(earned.size() == 1 && lobby && says && starts && won >= 2,
          fmt("match: the auto-player presses START in the lobby, takes the points with its team, wins %d-%d in %.0f s, earns \"Champion\" (/ev/match_won); its plan says the round and the point (%zu lines%s%s%s: '%s')",
              won, lost, now, plans.size(), lobby ? "" : ", no lobby", says ? "" : ", no point line", starts ? "" : ", no START line", any.substr(0, 160).c_str()));
    g.free_all();
  }
}

int match_pic(const json& tmpl, const std::string& out) {
  GodotRng rng(5);
  Game g;
  json pts = json::array({{{"name", "A"}, {"at", {-4, 0.1, 4}}, {"radius", 2.5}}, {{"name", "B"}, {"at", {4, 0.1, 2}}, {"radius", 2.5}}});
  json rec = demo(tmpl, {{"teams", json::array({team("RED", "#d84030", 3, "zombie", {0, 0.1, 12}), team("BLUE", "#3060e0", 3, "skeleton_warrior", {0, 0.1, -6})})},
                         {"objective", {{"kind", "capture"}, {"capture_s", 3}, {"points", pts}}}});
  play(g, rng, rec, false);
  uint8_t keys[512] = {};
  g.keys = keys;
  g.yaw = 0, g.pitch = -0.15f;
  run(g, 4.0f);
  Target t = target_create(276, 191);
  std::vector<uint8_t> px(276 * 191 * 4);
  auto shot = [&](const std::string& name) {
    tv_frame(g, t, px);
    for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
    stbi_flip_vertically_on_write(1);
    stbi_write_png(name.c_str(), 276, 191, 4, px.data(), 276 * 4);
  };
  shot(out);
  keys[g.key("scores")] = 1;
  std::string board = out.substr(0, out.size() - 4) + "_board.png";
  shot(board);
  printf("%s, %s: round %d, RED %.0f BLUE %.0f, A owner %d part %.2f\n", out.c_str(), board.c_str(), g.match->round, g.match->teams[0].points, g.match->teams[1].points, g.match->points[0].owner, g.match->points[0].part);
  g.free_all();
  return 0;
}
