#pragma once
// Base rhythm_chart_engine: a note chart played against the chart's own clock, on the ui screen (a record's "ui" with
// "screen": true). The clock is the fixed 60 steps a second (never the sound: silent runs play the same), so the chart,
// the hit windows and the auto-player are exact and the same every run. On only with the record's "rhythm" (absent: nothing changes):
//   "rhythm": {"lanes": 4, "tempo": 120 (beats a minute), "beats": 32, "seed": 1, "density": 0.6 (a note on this share of the
//              eighth-beat slots), "chords": 0.1 (a second lane at the same time), "lead": 1.5 (seconds a note is on screen),
//              "windows": {"perfect": 0.05, "great": 0.1, "good": 0.16} (seconds either side of the note),
//              "points": {"perfect": 300, "great": 200, "good": 100} (times 1 + combo / 10, up to 4),
//              "life": {"start": 0.5, "perfect": 0.02, "great": 0.01, "good": 0.0, "miss": -0.06}, "fail": true,
//              "chart": [[beat, lane], ...] (a written chart instead of the generated one),
//              "songs": [{"id": "dawn", "called": "DAWN", "tempo": 100, "beats": 24, "seed": 3, "density": 0.5, ...}] (more than one:
//              a SELECT SONG panel opens first; each song's keys replace the record's), "bot": {"jitter": 0.03, "miss": 0.04}}
// Keys: lanes 1..4 are Left, Down, Up, Right (or A, S, W, D), lanes 5 and 6 Space and Z. A press judges the nearest waiting note in
// its lane inside the good window; a note not hit by its time + the good window is a miss. Ui vars (widgets, achievements "/vars/..."):
// score, combo, maxcombo, hits, perfect, great, good, misses, life (percent), accuracy (percent), rank (0 C, 1 B, 2 A, 3 S), notes.
// The song ends a second after its last note: life above 0 is a win. The auto-player presses each lane at the note's time plus
// a seeded jitter, skips some notes ("bot".miss), and says which lane and how soon.
#include <nlohmann/json.hpp>
#include <string>
#include <vector>

struct Game;

struct RNote {
  double time = 0;   // seconds on the chart clock
  int lane = 0, state = 0; // 0 waiting, 1 hit, 2 missed
};

struct RhythmState {
  nlohmann::json spec;
  int lanes = 4, combo = 0, maxcombo = 0, score = 0, counts[4] = {}; // counts: good, great, perfect, miss
  double t = 0, lead = 1.5, end = 0, life = 0.5, win[3] = {0.05, 0.1, 0.16}, flash[8] = {}, said_t = 0, bot_t = 0, lamp[8] = {};
  std::vector<RNote> notes;
  std::vector<int> pts = {100, 200, 300};
  double dlife[4] = {0, 0.01, 0.02, -0.06};
  bool over = false, fail = true, held[16] = {};
  int from = 0;      // the first note not yet resolved in a row (notes are sorted by time)
  int song = 0, last = -1; // last judgement shown: 0 good, 1 great, 2 perfect, 3 miss
  uint32_t rng = 1;
  std::string song_name;
};

namespace Rhythm {
std::vector<RNote> generate(uint32_t seed, double bpm, int beats, int lanes, double density, double chords); // sorted by time
void make(RhythmState& r, const nlohmann::json& spec, const nlohmann::json& song = nlohmann::json::object()); // the record (and one song's keys over it)
int press(RhythmState& r, int lane);   // the judgement (0 good, 1 great, 2 perfect), or -1: nothing in reach
void advance(RhythmState& r, double dt); // the chart clock: dt seconds on; notes out of reach become misses
int judged(const RhythmState& r);      // notes hit or missed so far
double accuracy(const RhythmState& r); // 0..1: perfect 1, great 0.8, good 0.5 over every note
int rank(const RhythmState& r);        // 0 C, 1 B (70%), 2 A (85%), 3 S (95%)
void checks();                         // --sim rhythm_checks (rhythm_checks.cpp)
} // namespace Rhythm
