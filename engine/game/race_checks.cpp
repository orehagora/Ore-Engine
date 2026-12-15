// race_manager_ai's --sim checks (race.h), time injected: the track's sums (laps only in order, no lap for a reverse
// or a cut, progress that never goes back), then a demo record (a fixed level's flat floor, an oval of 12 checkpoints,
// three rivals): the count-down holds the grid, the rivals all finish by themselves and are rubber-banded, WRONG WAY,
// a live rebuild, a time trial, and the auto-player racing three laps and winning. --sim race_pic <dir>: pictures.
#include "race.h"
#include "achievements.h"
#include "game.h"
#include "gdmath.h"
#include "ps1.h"
#include "pack.h"
#include "ui_kit.h"
#include <SDL3/SDL_scancode.h>
#include <filesystem>
#include <set>
#include <stb_image_write.h>
using nlohmann::json;
using namespace gd;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
void sim_achievements(Game& g, json& earned, const double& t);
void tv_frame(Game& g, const Target& target, std::vector<uint8_t>& px); // sim_box.cpp

static const float DT = 1.0f / 60;

static json demo(const json& tmpl, const json& race = json::object()) {
  json r = {{"title", "RACE CHECK"}, {"prompt", "race check"}, {"genre", "Walking sim"}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]}, {"start", {0, 0.1, 0}},
            {"sky", "#86b4e0"}, {"ambient", "#e0dcd0"}, {"sun", {-55, 30}},
            {"items", {{{"p", {-45, -0.25, 0}}, {"s", {200, 0.5, 200}}, {"c", "#556655"}}}}, {"race", race},
            {"achievements", {{{"id", "three_laps"}, {"name", "Three Laps"}, {"text", "Drive three laps."}, {"at", "/ev/lap"}, {"n", 3}, {"plan", "race round the checkpoints three times"}},
                              {{"id", "first_place"}, {"name", "First Place"}, {"text", "Win a race."}, {"at", "/ev/race_won"}, {"plan", "race and finish first"}}}}};
  return r;
}

struct RaceRun {
  GodotRng rng{31};
  Game g;
  std::vector<std::pair<std::string, std::string>> ev;
  uint8_t keys[512] = {};
};
static std::unique_ptr<RaceRun> open(const json& rec, bool ai) {
  auto r = std::make_unique<RaceRun>();
  Game& g = r->g;
  quiet(g, r->rng);
  RaceRun* p = r.get();
  g.happened = [p](const std::string& e, const std::string& w) { p->ev.push_back({e, w}); };
  g.ready();
  g.ai = ai, g.keys = r->keys;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 300 && g.state != "title"; f++) step(g, DT);
  g.menu_choose(0);
  step(g, DT);
  return r;
}
static int count(const RaceRun& r, const char* e) { int n = 0; for (auto& [k, w] : r.ev) n += k == e; return n; }

static void track_checks() {
  Race t;
  t.spec = {{"oval", {{"rx", 45}, {"rz", 28}, {"points", 12}}}};
  t.width = 12, t.laps = 3;
  t.track({0, 0, 0});
  int n = (int)t.pts.size();
  { // driven point by point round the line three times (1 m steps): a lap each time round, progress never back
    Racer r;
    glm::vec3 at = t.point_at(-8, 0);
    r.last = at;
    float was = t.meters(r, at), drop = 0;
    for (float m = -8; m < t.len * 3 + 4; m += 1) {
      glm::vec3 p = t.point_at(m, 0.3f);
      r.passed += t.cross(r, r.last, p);
      float now = t.meters(r, p);
      drop = std::max(drop, was - now), was = now, r.last = p;
    }
    check(r.passed == 3 * n + 1 && drop < 0.01f, fmt("race track: round the line of %d checkpoints three times (%.0f m a lap) passes %d of %d (3 laps), progress never goes back (%.3f m)", n, t.len, r.passed, 3 * n + 1, drop));
  }
  { // over the line backwards and forwards again: no lap; across the infield to the line: nothing counted
    Racer r;
    r.passed = n; // the last checkpoint behind it: the line is next
    glm::vec3 before = t.point_at(t.len - 3, 0), after = t.point_at(3, 0);
    int a = t.cross(r, before, after);
    r.passed += a;
    int b = t.cross(r, after, before);
    r.passed += b;
    int c = t.cross(r, before, after);
    r.passed += c;
    Racer cut;
    cut.passed = 6; // half way from checkpoint 5 to 6: straight over the infield to the start line
    glm::vec3 from = t.point_at((t.s[5] + t.s[6]) / 2, 0), to = t.point_at(3, 0);
    int k = 0;
    for (int i = 1; i <= 40; i++) { glm::vec3 p = glm::mix(from, to, i / 40.0f); k += t.cross(cut, glm::mix(from, to, (i - 1) / 40.0f), p); }
    check(a == 1 && b == -1 && c == 1 && r.passed == n + 1 && k == 0, fmt("race track: forwards over the line counts (%d), back over it takes it away (%d), forwards again counts once (%d); a cut over the infield counts nothing (%d)", a, b, c, k));
  }
  { // a checkpoint is only as wide as the track: passing beside it does not count
    Racer r;
    r.passed = 1;
    glm::vec3 c = t.pts[1], d = t.dir[1], side = glm::vec3(-d.z, 0, d.x) * (t.width * 0.5f + 2);
    check(t.cross(r, c - d * 2.0f + side, c + d * 2.0f + side) == 0 && t.cross(r, c - d * 2.0f, c + d * 2.0f) == 1, "race track: a checkpoint counts within its width, not 2 m beside it");
  }
}

void race_checks(const json& tmpl) {
  track_checks();
  { // no "race": nothing
    json plain = demo(tmpl);
    plain.erase("race");
    auto r = open(plain, true);
    check(!r->g.race && !r->g.rides && !r->g.save().contains("race"), "race: a record without \"race\" has none (nothing changes for old games)");
    r->g.free_all();
  }
  { // the human: the grid, the count-down, the rivals racing by themselves
    auto r = open(demo(tmpl), false);
    Game& g = *&r->g;
    Race& R = *g.race;
    bool grid = R.phase == "grid" && g.rides && g.rides->riding == R.car && R.racers.size() == 4 && R.cars.size() == 3;
    glm::vec3 at = g.player.position;
    float behind = 1e9f; // how far behind the furthest-back rival's place the player's is (the back row: about 0)
    for (int i = 1; i < 4; i++) behind = std::min(behind, R.meters(R.racers[i], R.cars[i - 1].pos) - R.meters(R.racers[0], at));
    bool back = R.racers[0].place == 4;
    r->keys[SDL_SCANCODE_W] = 1;
    for (int f = 0; f < 170; f++) step(g, DT); // 2.8 s of the 3 s count-down with the throttle held
    float held = glm::distance(at, g.player.position);
    for (int f = 0; f < 60; f++) step(g, DT);
    r->keys[SDL_SCANCODE_W] = 0;
    float went = glm::distance(at, g.player.position);
    check(grid && held < 0.05f && R.phase == "race" && went > 1 && count(*r, "race_start") == 1 && back,
          fmt("race: the player's kart and three rivals on the grid behind the line, the player on the back row; the count-down holds it (%.2f m with W held), GO lets it go (%.1f m in 1 s); grid %d, place %d, %.1f m behind the rearmost rival", held, went, (int)grid, R.racers[0].place, behind));
    // the player stands; the rivals drive three laps by themselves
    std::set<int> places;
    float band_lo = 1, band_hi = 1;
    int f = 0;
    for (; f < 60 * 240 && !(R.racers[1].done && R.racers[2].done && R.racers[3].done); f++) {
      step(g, DT);
      for (int i = 1; i < 4; i++) band_lo = std::min(band_lo, R.racers[i].band), band_hi = std::max(band_hi, R.racers[i].band);
    }
    int resets = 0;
    float lo = 1e9f, hi = 0;
    for (int i = 1; i < 4; i++) resets = std::max(resets, R.racers[i].resets), places.insert(R.racers[i].place), lo = std::min(lo, R.racers[i].best), hi = std::max(hi, R.racers[i].best);
    check(R.racers[1].done && R.racers[2].done && R.racers[3].done && resets <= 1 && hi < lo * 1.25f && places == std::set<int>{1, 2, 3} && R.racers[0].place == 4 && R.phase == "race",
          fmt("race: the three rivals drive 3 laps on the line by themselves in %.0f s (best laps %.1f-%.1f s, put back at most %d times), finish 1st-3rd by time; the player standing is 4th and still racing", f * DT, lo, hi, resets));
    check(band_lo < 0.95f && band_hi <= 1.0f, fmt("race: rubber band: rivals far ahead of the player drive at %.2f x (never faster when ahead: %.2f)", band_lo, band_hi));
    g.free_all();
  }
  { // WRONG WAY, a live rebuild, and the rubber band pulling a rival along behind a fast player
    auto r = open(demo(tmpl, {{"rivals", 1}}), false);
    Game& g = r->g;
    Race& R = *g.race;
    for (int f = 0; f < 200; f++) step(g, DT); // past GO
    Ride& v = g.rides->list[R.car];
    v.yaw = v.prev_yaw = v.yaw + (float)PI; // turned round, driving back down the track
    r->keys[SDL_SCANCODE_W] = 1;
    int shown = -1;
    for (int f = 0; f < 120; f++) { step(g, DT); if (shown < 0 && R.racers[0].wrong) shown = f; }
    r->keys[SDL_SCANCODE_W] = 0;
    v.yaw = v.prev_yaw = v.yaw + (float)PI, v.vel = glm::vec3(0);
    int cleared = -1;
    for (int f = 0; f < 30; f++) { step(g, DT); if (cleared < 0 && !R.racers[0].wrong) cleared = f; }
    check(shown > 30 && shown < 90 && cleared >= 0 && cleared < 12, fmt("race: driving back down the track shows WRONG WAY after %.2f s (not at once), facing round again clears it in %.2f s", shown * DT, cleared * DT));
    for (int f = 0; f < 600; f++) step(g, DT);
    json saved = g.save();
    int passed = R.racers[1].passed;
    glm::vec3 rival = R.cars[0].pos;
    for (int f = 0; f < 300; f++) step(g, DT);
    g.load(saved);
    check(R.racers[1].passed == passed && glm::distance(R.cars[0].pos, rival) < 0.01f && R.phase == "race", fmt("race: a live rebuild's saved moment keeps the rivals where they were (passed %d)", passed));
    g.free_all();
  }
  { // a time trial (no rivals): the auto-player finishes alone, first
    auto r = open(demo(tmpl, {{"rivals", 0}, {"laps", 1}}), true);
    Game& g = r->g;
    int f = 0;
    for (; f < 60 * 120 && g.state == "play"; f++) step(g, DT);
    check(g.state == "win" && count(*r, "finish") == 1 && r->ev.size() && g.hud.find("1ST  YOU") != std::string::npos,
          fmt("race: a time trial (rivals 0, 1 lap): the auto-player drives it alone and finishes 1st in %.0f s; the race ends as a win", f * DT));
    g.free_all();
  }
  {
    json rec = demo(tmpl, {{"rivals", 0}, {"laps", 1}, {"course_id", "results_check_oval"},
                           {"medals", {{{"label", "GOLD"}, {"time", 120}}}},
                           {"finish_prizes", {{{"score", 100}, {"money", 20}}}}});
    rec["pack"] = json::object();
    rec["results_screen"] = {{"source", "race"}, {"fields", {"score", "reward", "medal",
                            json{{"key", "best"}, {"format", "time"}}}}};
    auto r = open(rec, true);
    Game& g = r->g;
    for (int f = 0; f < 60 * 120 && g.state == "play"; f++) step(g, DT);
    g.set_ai(false);
    step(g, DT);
    bool panel = Ui::showing_stage_results(g) && g.ui->panels.back().text.find("MEDAL GOLD") != std::string::npos &&
                 g.ui->panels.back().text.find("SCORE 100") != std::string::npos && g.ui->panels.back().text.find("REWARD 20") != std::string::npos;
    check(panel && g.pack->money == 20 && Ui::value(g, "race_best") == g.race->racers.front().time,
          "race: crossing the finish pays the actual reward once and the summary reports points, medal and best time");
    g.free_all();
  }
  { // the auto-player races its achievements: three laps and a win, its plan line saying so
    json rec = demo(tmpl);
    auto r = open(rec, true);
    Game& b = r->g;
    json earned = json::array();
    double now = 0;
    sim_achievements(b, earned, now);
    std::set<std::string> said;
    std::string goal;
    int f = 0, place = 0;
    for (; f < 60 * 300 && earned.size() < rec["achievements"].size(); f++) {
      step(b, DT), now = f * DT;
      if (b.race->phase == "done") place = b.race->racers[0].place;
      if (f % 60 == 0 && b.state == "play") {
        std::string p = b.plan();
        for (const char* k : {"wait on the grid", "race on the line", "ahead", "drive the kart"})
          if (p.find(k) != std::string::npos) said.insert(k);
        if (p.find("win the race") != std::string::npos) goal = "win the race";
      }
    }
    std::string ids;
    for (auto& e : earned) ids += e["id"].get<std::string>() + " " + std::to_string((int)e["t"].get<double>()) + "s, ";
    check(earned.size() == 2 && place == 1, fmt("race: the auto-player races 3 laps against 3 rivals and wins by itself: %s(place %d)", ids.c_str(), place));
    std::string lines;
    for (auto& s : said) lines += s + "; ";
    check(said.size() == 4, fmt("race: its plan line says what it does (%zu of 4: %s) %s", said.size(), lines.c_str(), goal.c_str()));
    b.free_all();
    std::filesystem::remove(user_file("achievements.json"));
  }
}

int race_pic(const json& tmpl, const std::string& dir) {
  std::filesystem::create_directories(dir);
  auto r = open(demo(tmpl), false);
  Game& g = r->g;
  Target t = target_create(276, 191);
  std::vector<uint8_t> px(276 * 191 * 4);
  auto shoot = [&](const std::string& name) {
    tv_frame(g, t, px);
    for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
    stbi_flip_vertically_on_write(1);
    stbi_write_png((dir + "/" + name + ".png").c_str(), 276, 191, 4, px.data(), 276 * 4);
    printf("%s/%s.png\n", dir.c_str(), name.c_str());
  };
  for (int f = 0; f < 70; f++) step(g, DT);
  shoot("grid");
  Race& R = *g.race;
  for (int f = 0; f < 60 * 240 && (R.phase == "grid" || R.phase == "race"); f++) { // the human's keys pressed as the racing driver would, to see the results board
    if (f == 60 * 5) shoot("racing");
    Ride& v = g.rides->list[R.car];
    RideIn in = R.drive(R.racers[0], v, v.num("top", 18));
    r->keys[SDL_SCANCODE_W] = in.throttle > 0, r->keys[SDL_SCANCODE_S] = in.throttle < -0.2f;
    r->keys[SDL_SCANCODE_A] = in.steer < -0.2f, r->keys[SDL_SCANCODE_D] = in.steer > 0.2f;
    step(g, DT);
  }
  memset(r->keys, 0, sizeof r->keys);
  for (int f = 0; f < 30; f++) step(g, DT);
  shoot("results");
  g.free_all();
  return 0;
}
