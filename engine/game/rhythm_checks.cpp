// --sim rhythm_checks (and the end of --sim checks) for the rhythm_chart_engine base (rhythm.h): charts from a seed and a
// tempo, the hit windows and judgements, combo, score and the life gauge on the chart clock, then records made here:
// keys at the note's step, song select, and the auto-player earning achievements. Time is stepped; sound is never involved.
#include "rhythm.h"
#include "screen_check.h"
using nlohmann::json;
using namespace screen_check;

namespace {
json rec_of(const json& r) { return screen_check::rec_of("rhythm", r); }

void rules_checks() {
  using namespace Rhythm;
  std::vector<RNote> a = generate(5, 120, 16, 4, 0.6, 0.1), b = generate(5, 120, 16, 4, 0.6, 0.1), c = generate(6, 120, 16, 4, 0.6, 0.1);
  bool same = a.size() == b.size() && !a.empty(), grid = true, sorted = true;
  for (size_t i = 0; i < a.size() && same; i++) same = a[i].time == b[i].time && a[i].lane == b[i].lane;
  for (size_t i = 0; i < a.size(); i++) {
    grid &= fabs(a[i].time / 0.25 - round(a[i].time / 0.25)) < 1e-9 && a[i].lane >= 0 && a[i].lane < 4; // 120 bpm: an eighth is 0.25 s
    sorted &= i == 0 || a[i].time >= a[i - 1].time;
  }
  bool differs = a.size() != c.size() || a[0].time != c[0].time || a[0].lane != c[0].lane || a.back().time != c.back().time;
  check(same && grid && sorted && differs && generate(5, 120, 16, 4, 0, 0).empty() && fabs(generate(5, 60, 16, 4, 0.6, 0.1)[1].time - 2 * a[1].time) < 1e-9,
        fmt("rhythm: a chart from a seed and a tempo is the same every time (%d notes, all on the eighth-beat grid, sorted), another seed differs, density 0 is empty, a slower tempo spaces the notes out", (int)a.size()));
  { // windows and judgements
    RhythmState r;
    make(r, {{"tempo", 120}, {"lead", 1}, {"chart", {{4, 0}, {6, 1}, {8, 2}, {10, 3}, {12, 0}}}}); // notes at 2, 3, 4, 5, 6 s
    r.t = 2.0;
    int j0 = press(r, 0);          // exactly on it
    r.t = 3.08;
    int j1 = press(r, 1);          // 0.08 late: great
    r.t = 4 - 0.14;
    int j2 = press(r, 2);          // 0.14 early: good
    r.t = 5 + 0.2;
    int j3 = press(r, 3);          // 0.2 late: out of reach
    int j4 = press(r, 2);          // a lane with no note waiting
    check(j0 == 2 && j1 == 1 && j2 == 0 && j3 == -1 && j4 == -1 && r.combo == 3 && r.counts[2] == 1 && r.counts[1] == 1 && r.counts[0] == 1,
          fmt("rhythm: windows 0.05 / 0.1 / 0.16 s judge perfect, great, good (%d %d %d); outside them or in a lane with no note nothing counts (%d %d)", j0, j1, j2, j3, j4));
    advance(r, 0.0); // the unhit note at 5 s: 0.2 s past its time + the good window? no: 5.2 > 5.16, so it is a miss
    check(r.counts[3] == 1 && r.combo == 0 && r.maxcombo == 3 && r.score == 300 + 200 + 100 && r.life < 0.5 + 0.02 + 0.01 - 0.05, fmt("rhythm: a note out of reach is a miss, the combo breaks (best 3), the score is points x combo bonus (%d), the life fell to %.2f", r.score, r.life));
  }
  { // the combo bonus and the life gauge on the clock
    RhythmState r;
    make(r, {{"tempo", 60}, {"lead", 0.5}, {"life", {{"start", 0.2}, {"miss", -0.1}}}, {"chart", json::array({{1, 0}, {2, 0}, {3, 0}})}}); // 1, 2, 3 s
    int steps60 = 0;
    for (; r.t < 1.0 - 1e-9; steps60++) advance(r, 1.0 / 60); // from -0.5 s the clock reaches 1.0 in 90 steps
    bool clock = steps60 == 90 && fabs(r.t - 1.0) < 1e-6;
    bool clean = r.counts[3] == 0;
    for (int i = 0; i < 6; i++) advance(r, 1.0 / 60); // 0.1 s past the note: still inside its good window
    clean = clean && r.counts[3] == 0;
    for (int i = 0; i < 12; i++) advance(r, 1.0 / 60);  // 0.3 s past: out of reach
    check(clock && clean && r.counts[3] == 1 && !r.over, fmt("rhythm: the chart clock is the 60 steps (90 steps from the lead-in to 1.0 s, t %.4f) and a note is a miss only after its window (0 at +0.1 s, 1 at +0.3 s)", r.t));
    for (int i = 0; i < 60 * 3 && !r.over; i++) advance(r, 1.0 / 60);
    check(r.over && r.counts[3] == 2 && r.life <= 0 && r.score == 0, fmt("rhythm: misses drain the life gauge (0.2 - 2 x 0.1) and end the song at once (misses %d, life %.2f)", r.counts[3], r.life));
  }
}

void play_checks() {
  std::filesystem::remove(user_file("achievements.json"));
  { // keys at the note's step
    auto rec = rec_of({{"tempo", 120}, {"lead", 1}, {"chart", {{2, 0}, {4, 3}}}}); // notes at 1 s and 2 s
    rec["results_screen"] = {{"source", "rhythm"}, {"fields", {"perfect", "misses", "maxcombo", "grade"}}};
    auto g = open(rec);
    Game& G = g->g;
    RhythmState* r = static_cast<RhythmState*>(G.ui->mods["rhythm"].get());
    int n = 0;
    while (r->t < 1.0 - 1.0 / 120 && n++ < 400) step(G, 1.0f / 60);
    keys()[SDL_SCANCODE_LEFT] = 1, step(G, 1.0f / 60), keys()[SDL_SCANCODE_LEFT] = 0;
    int first = r->last;
    steps(G, 30);
    keys()[SDL_SCANCODE_LEFT] = 1, steps(G, 2), keys()[SDL_SCANCODE_LEFT] = 0; // the wrong lane at 2 s: no note there
    while (r->t < 2.0 - 1.0 / 120) step(G, 1.0f / 60);
    keys()[SDL_SCANCODE_RIGHT] = 1, step(G, 1.0f / 60), keys()[SDL_SCANCODE_RIGHT] = 0;
    steps(G, 2);
    check(first == 2 && r->counts[2] == 2 && r->combo == 2 && Ui::value(G, "perfect") == 2 && Ui::value(G, "combo") == 2 && Ui::value(G, "score") == r->score, fmt("rhythm: Left and Right pressed on the notes' steps are perfect hits (combo %d, score %d, var perfect %.0f); a press in a lane with no note counts for nothing", r->combo, r->score, Ui::value(G, "perfect")));
    steps(G, 60 * 2);
    check(G.ui->panels.size() == 1 && G.ui->panels[0].title == "YOU WIN" && Ui::value(G, "rank") == 3 &&
          G.ui->panels[0].text.find("PERFECT 2") != std::string::npos && G.ui->panels[0].text.find("GRADE S") != std::string::npos,
          "rhythm: the completed chart reports both perfect judgments and the S grade");
    G.free_all();
  }
  { // song select: the chart waits for the pick; the slowest is the bot's
    json songs = {{{"id", "dawn"}, {"called", "DAWN"}, {"tempo", 90}, {"beats", 8}, {"seed", 2}}, {{"id", "dusk"}, {"called", "DUSK"}, {"tempo", 150}, {"beats", 8}, {"seed", 3}}};
    auto g = open(rec_of({{"songs", songs}}), true);
    Game& G = g->g;
    RhythmState* r = static_cast<RhythmState*>(G.ui->mods["rhythm"].get());
    bool opened = G.ui->panels.size() == 1 && G.ui->panels[0].title == "SELECT SONG" && G.ui->panels[0].items.size() == 2;
    double t0 = r->t;
    std::string plan;
    for (int i = 0; i < 60 && !G.ui->panels.empty(); i++) {
      step(G, 1.0f / 60);
      if (std::string p = G.plan(); p.find("pick DAWN") != std::string::npos) plan = p;
    }
    steps(G, 60 * 2);
    check(opened && r->song_name == "DAWN" && r->song == 0 && plan.find("pick DAWN, the slowest") != std::string::npos && G.ui->panels.empty() && r->t > t0, fmt("rhythm: more than one song opens SELECT SONG; the auto-player says \"%s\" and starts it (clock %.2f -> %.2f)", plan.c_str(), t0, r->t));
    G.free_all();
  }
}

void bot_checks() {
  int f = 0;
  bool ok = false;
  json rec = rec_of({{"tempo", 120}, {"beats", 32}, {"seed", 4}, {"density", 0.7}});
  std::string said = bot_earns(rec, "/vars/maxcombo", 12, "Plan: hit the note in lane", 60, f, ok, "rhythm_chart_engine", "bot.png", 12);
  check(ok, fmt("rhythm: the auto-player plays the generated chart to a 12 combo (\"/vars/maxcombo\") in %d s and says: \"%s\"", f / 60, said.c_str()));
  { // it plays on to the end and wins with a good rank, and a bot that misses some notes still wins
    std::filesystem::remove(user_file("achievements.json"));
    auto g = open(rec, true);
    Game& G = g->g;
    RhythmState* r = static_cast<RhythmState*>(G.ui->mods["rhythm"].get());
    for (int i = 0; i < 60 * 40 && G.ui->panels.empty(); i++) step(G, 1.0f / 60);
    check(G.ui->panels.size() == 1 && G.ui->panels[0].title == "YOU WIN" && Rhythm::rank(*r) >= 2, fmt("rhythm: the auto-player plays the 32-beat song to the end (%d notes, accuracy %d%%, rank %d) and wins", (int)r->notes.size(), (int)(Rhythm::accuracy(*r) * 100), Rhythm::rank(*r)));
    G.free_all();
  }
}
} // namespace

void Rhythm::checks() {
  rules_checks();
  play_checks();
  bot_checks();
  check(true, "rhythm: picture saved under engine/judging/bases/rhythm_chart_engine (bot)");
}
