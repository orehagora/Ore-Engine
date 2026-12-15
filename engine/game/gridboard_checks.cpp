// --sim board_checks (and the end of --sim checks) for the grid_board_puzzle base (board.h): the rules on their own, then
// records made here (screen mode): keys, falling pieces, rows clearing, matches with gravity and refill, word checks,
// and the auto-player earning an achievement in each mode. Time is stepped (1/60 s); nothing waits on the real clock.
#include "gridboard.h"
#include "gd.h"
#include "pad.h"
#include "screen_check.h"
#include "achievements.h"
#include "hud.h"
#include "presentation.h"
#include "units/sound_feedback.h"
#include <array>
#include <map>
#include <set>
using nlohmann::json;
void calm(json& rec); // sim.cpp
void tv_frame(Game& g, const Target& target, std::vector<uint8_t>& px, int w, int h); // sim_box.cpp
using namespace screen_check;

namespace {
json rec_of(const json& board) { return screen_check::rec_of("grid_board", board); }

// the Kilnfall rules with a fixed seed; pieces in key order:
// back_hook 0, back_step 1, brick 2, hook 3, plank 4, prong 5, step 6
json kiln(const json& over = json::object()) {
  json k = json::parse(R"({"mode": "fall", "w": 10, "h": 20, "hidden": 2, "keys": "table", "frame_step": true, "seed": 7,
    "supply": "bag", "preview": 3, "hold": true, "ghost": true, "spawn": {"x": 3, "y": -2, "drop": 1},
    "das": 11, "arr": 3, "soft_rate": 3, "carry_repeat": true, "lock_frames": 24, "lock_resets": 8, "entry_frames": 8,
    "clear_frames": 18, "full_firing_frames": 30, "hit_stop": 6, "buffer_frames": 20,
    "kicks": [[0,0],[-1,0],[1,0],[-2,0],[2,0],[0,-1],[-1,-1],[1,-1],[-2,-1],[2,-1]], "per_level": 10,
    "gravity": [60,52,46,40,34,30,26,23,20,17,15,13,11,10,8,7,6,6,5,5,4], "points": [0,100,280,520,840], "soft_points": 1, "hard_points": 3,
    "score_cap": 9999999, "flash": true,
    "pieces": {"plank": {"box": 4, "cells": [[0,1],[1,1],[2,1],[3,1]]}, "brick": {"box": 4, "cells": [[1,0],[2,0],[1,1],[2,1]], "turns": 1},
      "hook": {"box": 3, "cells": [[0,0],[0,1],[1,1],[2,1]]}, "back_hook": {"box": 3, "cells": [[2,0],[0,1],[1,1],[2,1]]},
      "step": {"box": 3, "cells": [[1,0],[2,0],[0,1],[1,1]]}, "back_step": {"box": 3, "cells": [[0,0],[1,0],[1,1],[2,1]]},
      "prong": {"box": 3, "cells": [[1,0],[0,1],[1,1],[2,1]]}}})");
  k.merge_patch(over);
  return k;
}
const int PLANK = 4, PRONG = 5;
const bool NONE[BK_N] = {};
void run(BoardState& b, int n, const bool* k = NONE) { for (int i = 0; i < n; i++) GridBoard::frame(b, k); }
std::set<std::pair<int, int>> cells_of(const BoardPiece& p) { std::set<std::pair<int, int>> s; for (auto& c : p.cells) s.insert({c.x, c.y}); return s; }
bool same(const BoardState& a, const BoardState& b) { // the board and the piece, bit for bit
  return a.cell == b.cell && a.px == b.px && a.py == b.py && a.rot == b.rot && a.cur.cells == b.cur.cells && a.lock_t == b.lock_t && a.resets == b.resets && a.score == b.score;
}
void put(BoardState& b, int kind, int turns, int x, int y) { // the piece of that kind, turned, at x, y (a check's setup)
  b.cur = b.kinds[kind];
  for (int i = 0; i < turns; i++) b.cur = GridBoard::turned(b.cur);
  b.px = x, b.py = y, b.active = true, b.lock_t = 0, b.resets = 0, b.g_t = 0;
}
int full_rows(const BoardState& b) {
  int n = 0;
  for (int y = 0; y < b.h; y++) n += std::all_of(b.cell.begin() + y * b.w, b.cell.begin() + (y + 1) * b.w, [](int c) { return c != 0; });
  return n;
}

void kiln_checks() { // GB01-GB12, GB17, GB26 of the build brief (section 3)
  using namespace GridBoard;
  { // GB01 whole frames: 600 steps at 1/60, 300 at 1/30 and 1200 at 1/120 play the same frames
    BoardState a, b, c;
    json s = kiln({{"gravity", {3}}});
    make(a, s), make(b, s), make(c, s);
    auto drive = [](BoardState& x, double dt, int steps) {
      for (int i = 0; i < steps; i++)
        for (int n = frames_in(x, dt); n > 0; n--) {
          bool k[BK_N] = {};
          k[BK_LEFT] = x.frames % 50 < 20, k[BK_CW] = x.frames % 37 == 0, k[BK_HARD] = x.frames % 90 == 89; // a script by frame number
          frame(x, k);
        }
    };
    drive(a, 1.0 / 60, 600), drive(b, 1.0 / 30, 300), drive(c, 1.0 / 120, 1200);
    check(a.frames == b.frames && a.frames == c.frames && a.frames > 300 && same(a, b) && same(a, c) && a.pieces > 5,
          fmt("board GB01: frame_step runs whole frames: 600 steps at 1/60, 300 at 1/30 and 1200 at 1/120 give the same frames (%d) and the same board (x %d/%d/%d, y %d/%d/%d, pieces %d)", a.frames, a.px, b.px, c.px, a.py, b.py, c.py, a.pieces));
  }
  { // GB02 turning about the box centre
    BoardState b;
    make(b, kiln());
    bool round = true, back = true;
    for (auto& p : b.kinds) {
      BoardPiece q = p;
      for (int i = 0; i < 4; i++) q = turned(q);
      round &= q.cells == p.cells;
      back &= turned(turned(p), -1).cells == p.cells;
    }
    bool prong = cells_of(turned(b.kinds[PRONG])) == std::set<std::pair<int, int>>{{1, 0}, {1, 1}, {1, 2}, {2, 1}};
    bool plank = cells_of(turned(b.kinds[PLANK])) == std::set<std::pair<int, int>>{{2, 0}, {2, 1}, {2, 2}, {2, 3}};
    put(b, 2, 0, 3, 5);
    BoardPiece brick = b.cur;
    bool kept = turn(b) && b.rot == 1 && b.cur.cells == brick.cells && b.px == 3 && b.py == 5;
    BoardPiece bar;
    bar.cells = {{0, 0}, {1, 0}, {2, 0}};
    bool legacy = turned(bar).cells == std::vector<glm::ivec2>{{0, 0}, {0, 1}, {0, 2}} && turned(bar, -1).cells == turned(turned(turned(bar))).cells;
    check(round && back && prong && plank && kept && legacy,
          fmt("board GB02: all 7 pieces come round in 4 turns (%d) and a turn back undoes one (%d), about the box centre (prong %d, plank %d); the brick's turn is taken and its cells stay (%d); without \"box\" the min-corner turn is as before (%d)", round, back, prong, plank, kept, legacy));
  }
  { // GB03 kicks from the record; a refused turn changes nothing
    BoardState b;
    make(b, kiln());
    int ok = 0, tried = 0;
    for (int k = 0; k < 7; k++)
      for (int r = 0; r < 4; r++)
        for (int side = 0; side < 3; side++) { // left wall, right wall, on the floor
          make(b, kiln());
          put(b, k, r, 0, 0);
          int lo = 99, hi = 0, bot = 0;
          for (auto& c : b.cur.cells) lo = std::min(lo, c.x), hi = std::max(hi, c.x), bot = std::max(bot, c.y);
          b.px = side == 0 ? -lo : side == 1 ? b.w - 1 - hi : 3, b.py = side == 2 ? b.h - 1 - bot : 8;
          BoardState was = b;
          bool t = turn(b);
          tried++, ok += t ? fits(b, b.cur, b.px, b.py) : same(b, was);
        }
    make(b, kiln());
    put(b, PRONG, 0, 3, b.h - 2); // flat on the floor: turning needs one row up (the kick [0,-1])
    bool up = turn(b) && b.py == b.h - 3 && b.px == 3;
    make(b, kiln());
    put(b, PRONG, 0, 3, 10);
    for (int y = 0; y < b.h; y++) // walled in: every cell but the piece's taken
      for (int x = 0; x < b.w; x++) b.cell[y * b.w + x] = cells_of(b.cur).count({x - 3, y - 10}) ? 0 : 9;
    BoardState was = b;
    bool refused = !turn(b) && !turn(b, -1) && same(b, was);
    check(ok == tried && up && refused, fmt("board GB03: every piece and turn at the left wall, the right wall and the floor either fits after its kick or changes nothing (%d of %d); a prong on the floor turns one row up (%d); walled in, both turns are refused and the state is bit for bit the same (%d)", ok, tried, up, refused));
  }
  { // GB04 held directions: a press, then after 11 frames every 3; a tap is one column; the hold carries across the entry delay
    BoardState b;
    make(b, kiln({{"gravity", {1000}}, {"lock_frames", 1000}}));
    put(b, PRONG, 0, 7, 10);
    bool k[BK_N] = {};
    k[BK_LEFT] = true;
    std::vector<int> at;
    for (int f = 0; f < 21; f++) { int x = b.px; frame(b, k); if (b.px != x) at.push_back(f); }
    bool timing = at == std::vector<int>{0, 11, 14, 17, 20};
    make(b, kiln({{"gravity", {1000}}, {"lock_frames", 1000}}));
    put(b, PRONG, 0, 3, 10);
    int moves = 0;
    bool once = true;
    for (int i = 0; i < 100; i++) { // 100 taps of 4 frames, left and right in turn
      bool t[BK_N] = {};
      t[i % 2 ? BK_RIGHT : BK_LEFT] = true;
      int x = b.px;
      run(b, 4, t), run(b, 2);
      moves += b.px != x, once &= abs(b.px - x) == 1;
    }
    auto carried = [&](bool carry) { // hold right through a hard drop: the next piece moves on its first free frame
      BoardState c;
      make(c, kiln({{"carry_repeat", carry}, {"gravity", {1000}}}));
      bool h[BK_N] = {};
      h[BK_RIGHT] = true;
      run(c, 30, h);
      h[BK_HARD] = true, run(c, 1, h), h[BK_HARD] = false;
      int f = 0;
      while (!c.active && f < 40) run(c, 1, h), f++;
      return c.px - 3;
    };
    int with = carried(true), without = carried(false);
    check(timing && moves == 100 && once && with == 1 && without == 0,
          fmt("board GB04: held left moves at frames %s (0, 11, 14, 17, 20); 100 taps move 100 times, one column each (%d); held through a lock the next piece moves on its first free frame (%d columns; %d without carry_repeat)",
              [&] { std::string s; for (int f : at) s += std::to_string(f) + " "; return s; }().c_str(), moves, with, without));
  }
  { // GB05 gravity by level from the table; the profile's slower gravity rounds up
    BoardState b;
    make(b, kiln());
    std::vector<int> t = kiln()["gravity"].get<std::vector<int>>();
    bool table = true, gentle = true;
    for (int lv = 1; lv <= 25; lv++) {
      b.lines = (lv - 1) * 10;
      int want = t[std::min<size_t>(lv - 1, t.size() - 1)];
      table &= gravity_frames(b) == want;
      b.gravity_mult = 1.3334, gentle &= gravity_frames(b) == (int)std::ceil(want * 1.3334), b.gravity_mult = 1;
    }
    b.gravity_mult = 1.3334, b.lines = 0;
    int g60 = gravity_frames(b);
    b.lines = 200;
    int g4 = gravity_frames(b);
    make(b, kiln({{"lock_frames", 1000}}));
    put(b, PRONG, 0, 3, 2);
    std::vector<int> fell;
    for (int f = 0; f < 200; f++) { int y = b.py; run(b, 1); if (b.py != y) fell.push_back(f); }
    BoardState l;
    make(l, {{"mode", "fall"}, {"frame_step", true}});
    int legacy = gravity_frames(l);
    check(table && gentle && g60 == 81 && g4 == 6 && fell.size() == 3 && fell[1] - fell[0] == 60 && fell[2] - fell[1] == 60 && legacy == 30,
          fmt("board GB05: frames a row equal the table at levels 1-25 (%d, the last entry repeats), Gentle = ceil(x1.3334) (%d: 60 -> %d, 4 -> %d); a level 1 piece falls every 60 frames; without \"gravity\" tempo 0.5 s = %d frames", table, gentle, g60, g4, legacy));
  }
  { // GB06 soft and hard drop points
    BoardState b;
    make(b, kiln());
    put(b, PRONG, 0, 3, 2);
    bool k[BK_N] = {};
    k[BK_SOFT] = true;
    int s0 = b.score, y0 = b.py;
    run(b, 30, k);
    int soft_rows = b.py - y0, soft_pts = b.score - s0;
    make(b, kiln());
    put(b, PRONG, 0, 3, 2);
    int gy = ghost_y(b), p0 = b.pieces;
    s0 = b.score;
    k[BK_SOFT] = false, k[BK_HARD] = true;
    run(b, 1, k);
    int hard_pts = b.score - s0;
    bool at_once = b.pieces == p0 + 1;
    BoardState l;
    make(l, {{"mode", "fall"}, {"w", 6}, {"h", 8}});
    int ly = ghost_y(l) - l.py;
    drop(l);
    check(soft_rows == 10 && soft_pts == 10 && hard_pts == 3 * (gy - 2) && at_once && l.score == ly,
          fmt("board GB06: soft drop falls a row every 3 frames for 1 point a row (%d rows, %d points in 30 frames); hard drop scores 3 a row (%d for %d rows) and locks at once, no lock delay (%d); without the keys a hard drop is 1 a row as before (%d)", soft_rows, soft_pts, hard_pts, gy - 2, at_once, l.score));
  }
  { // GB07 lock delay, its resets, the buffered press
    BoardState b;
    make(b, kiln());
    put(b, PRONG, 0, 3, ghost_y(b) - 0);
    b.py = ghost_y(b);
    int p0 = b.pieces, f = 0;
    while (b.pieces == p0 && f < 100) run(b, 1), f++;
    int plain = f;
    make(b, kiln());
    put(b, PRONG, 0, 3, 0);
    b.py = ghost_y(b);
    p0 = b.pieces, f = 0;
    int last_reset = -1, locked_at = -1;
    for (; b.pieces == p0 && f < 400; f++) {
      bool k[BK_N] = {};
      if (f % 10 == 5) k[(f / 10) % 2 ? BK_RIGHT : BK_LEFT] = true; // a tap every 10 frames
      int r = b.resets;
      run(b, 1, k);
      if (b.resets != r) last_reset = f;
      if (b.pieces != p0) locked_at = f;
    }
    int resets = b.resets;
    make(b, kiln());
    bool k[BK_N] = {};
    k[BK_HARD] = true, run(b, 1, k), k[BK_HARD] = false, run(b, 2);
    k[BK_CW] = true, run(b, 1, k), k[BK_CW] = false, run(b, 1), k[BK_CW] = true, run(b, 1, k), k[BK_CW] = false; // two presses in the gap
    f = 0;
    while (!b.active && f < 30) run(b, 1), f++;
    bool buffered = b.active && b.rot == 1;
    check(plain == 24 && resets == 8 && locked_at - last_reset + 1 == 24 && buffered,
          fmt("board GB07: a piece on the ground locks after 24 frames (%d); moves on the ground buy the time again 8 times and no more, then it locks on the 24th frame counting the 8th's (%d resets, %d frames); two turns pressed in the entry gap give one turn on the first free frame (%d)", plain, resets, locked_at - last_reset + 1, buffered));
  }
  { // GB08 the bag, the preview, the seed
    BoardState a, b;
    make(a, kiln()), make(b, kiln());
    std::vector<int> seq, again;
    for (int i = 0; i < 200; i++) seq.push_back(a.cur.kind), again.push_back(b.cur.kind), spawn(a), spawn(b);
    bool bags = true, edge = true;
    for (int i = 0; i < 10; i++) {
      std::set<int> s(seq.begin() + i * 7, seq.begin() + i * 7 + 7);
      bags &= s.size() == 7;
      if (i) edge &= seq[i * 7 - 1] != seq[i * 7];
    }
    BoardState r1, r2;
    make(r1, kiln({{"seed", "run"}}));
    make(r2, kiln({{"seed", "run"}}));
    std::vector<int> s1, s2;
    for (int i = 0; i < 50; i++) s1.push_back(r1.cur.kind), s2.push_back(r2.cur.kind), spawn(r1), spawn(r2);
    BoardState o; // the deal tools/kilnfall_orders.py reproduces (order 6.1's seed): back_step, hook, plank
    make(o, kiln({{"seed", 7037}}));
    bool tool = o.cur.kind == 1 && o.queue[0] == 3 && o.queue[1] == 4;
    check(bags && edge && seq == again && s1 != s2 && a.queue.size() == 3 && a.next.cells == a.kinds[a.queue[0]].cells && tool,
          fmt("board GB08: 70 pieces are 10 whole bags of 7 (%d), no piece repeats across a bag's edge (%d); the same seed deals the same 200 (%d); seed \"run\" deals differently each load (%d); NEXT shows 3; seed 7037 deals what tools/kilnfall_orders.py expects (%d)", bags, edge, seq == again, s1 != s2, tool));
  }
  { // GB09 hold
    BoardState b;
    make(b, kiln());
    int first = b.cur.kind, coming = b.queue[0];
    bool swap1 = hold(b) && b.hold_kind == first && b.cur.kind == coming && b.rot == 0;
    bool refused = !hold(b) && b.cur.kind == coming;
    drop(b);
    run(b, 40);
    int now = b.cur.kind;
    bool again = hold(b) && b.cur.kind == first && b.hold_kind == now;
    make(b, kiln());
    for (int y = 0; y < 8; y++) // the spawn rows full round the piece: whatever swaps in has no room
      for (int x = 0; x < b.w; x++) b.cell[y * b.w + x] = cells_of(b.cur).count({x - b.px, y - b.py}) ? 0 : 9;
    bool topped = hold(b) && b.smother_t == 0 && !b.active;
    run(b, 60);
    check(swap1 && refused && again && topped && b.over,
          fmt("board GB09: hold swaps the piece for the next (empty slot) in its spawn turn (%d); a second hold before the lock is refused (%d); after the lock it swaps back (%d); a swapped-in piece with no room is Smothered (%d) and the round ends 60 frames later (%d)", swap1, refused, again, topped, b.over));
  }
  { // GB10 the ghost is the landing row
    BoardState b;
    make(b, kiln());
    int right = 0, tries = 0;
    for (int i = 0; i < 100; i++) {
      make(b, kiln({{"seed", 100 + i}}));
      for (int y = 12; y < b.h; y++)
        for (int x = 0; x < b.w; x++) b.cell[y * b.w + x] = roll(b, 3) == 0 ? 9 : 0;
      put(b, (int)roll(b, 7), (int)roll(b, 4), 2 + (int)roll(b, 4), 2);
      if (!fits(b, b.cur, b.px, b.py)) continue;
      tries++;
      int gy = ghost_y(b);
      BoardState t = b;
      t.frame_mode = false;
      while (down(t)) {}
      right += gy == t.py;
    }
    check(tries >= 90 && right == tries, fmt("board GB10: the ghost row is the row the piece lands on in %d of %d random placements", right, tries));
  }
  { // GB11 rows fire: 1-3 rows 18 frames, four rows 6 + 8 + 30; the board ends as the instant rule leaves it
    std::string got;
    bool ok = true;
    for (int n = 1; n <= 4; n++) {
      BoardState b;
      make(b, kiln());
      for (int y = b.h - n; y < b.h; y++)
        for (int x = 0; x < b.w; x++) b.cell[y * b.w + x] = x == 5 ? 0 : 3;
      b.cell[(b.h - 5) * b.w + 0] = 3; // a marker above
      put(b, PLANK, 1, 3, 4); // upright over column 5
      BoardState legacy = b;
      legacy.frame_mode = false;
      int rows = drop(legacy);
      bool k[BK_N] = {};
      k[BK_HARD] = true, run(b, 1, k);
      int f = 0;
      while (b.fire_t > 0 && f < 100) run(b, 1), f++;
      got += std::to_string(f) + " ";
      ok &= rows == n && f == (n == 4 ? 44 : 18) && b.cell == legacy.cell;
    }
    BoardState b;
    make(b, kiln());
    int stuck = 0;
    for (int i = 0; i < 50; i++) {
      int n = 1 + i % 4;
      std::fill(b.cell.begin(), b.cell.end(), 0);
      for (int y = b.h - n; y < b.h; y++)
        for (int x = 0; x < b.w; x++) b.cell[y * b.w + x] = x == 5 ? 0 : 3;
      put(b, PLANK, 1, 3, 4);
      bool k[BK_N] = {};
      k[BK_HARD] = true, run(b, 1, k), run(b, 60);
      stuck += full_rows(b) > 0 || !b.fire_rows.empty() || !b.active;
    }
    check(ok && stuck == 0, fmt("board GB11: 1, 2, 3 and 4 rows fire for %s frames (18, 18, 18, 44 = 6 + 8 + 30) and leave the board the instant rule leaves; 50 fires leave %d rows stuck", got.c_str(), stuck));
  }
  { // GB12 points by rows x level; the cap
    auto clear = [](json spec, int n, int lines) {
      BoardState b;
      make(b, spec);
      b.lines = lines;
      for (int y = b.h - n; y < b.h; y++)
        for (int x = 0; x < b.w; x++) b.cell[y * b.w + x] = x == 5 ? 0 : 3;
      put(b, PLANK, 1, 3, b.h - 4);
      b.score = 0;
      lock(b);
      return b.score;
    };
    int l1 = clear(kiln(), 1, 0), l1x4 = clear(kiln(), 4, 0), l7 = clear(kiln(), 2, 60);
    BoardState c;
    make(c, kiln());
    c.score = 9999990;
    for (int y = c.h - 1; y < c.h; y++)
      for (int x = 0; x < c.w; x++) c.cell[y * c.w + x] = x == 5 ? 0 : 3;
    put(c, PLANK, 1, 3, c.h - 4);
    lock(c);
    json legacy = {{"mode", "fall"}, {"w", 10}, {"h", 20}, {"pieces", kiln()["pieces"]}}; // no points table: the default
    int d1 = clear(legacy, 1, 0), d4 = clear(legacy, 4, 0);
    check(l1 == 100 && l1x4 == 840 && l7 == 280 * 7 && c.score == 9999999 && d1 == 100 && d4 == 800,
          fmt("board GB12: a row at level 1 scores %d, four rows %d, two rows at level 7 %d (280 x 7); the score stops at 9,999,999 (%d); the default table still pays %d and %d", l1, l1x4, l7, c.score, d1, d4));
  }
  { // GB17 Smothered: a spawn into the stack, a lock wholly in the hidden rows; the result 60 frames later
    BoardState b;
    make(b, kiln({{"entry_frames", 0}}));
    for (int y = 0; y < 4; y++)
      for (int x = 0; x < b.w; x++) b.cell[y * b.w + x] = x == 9 ? 0 : 3; // the spawn rows taken, no full row
    put(b, PRONG, 0, 0, 10);
    b.py = ghost_y(b);
    lock(b);
    bool spawn_out = b.smother_t == 0;
    int f = 0;
    while (!b.over && f < 100) run(b, 1), f++;
    BoardState h;
    make(h, kiln());
    for (int x = 0; x < h.w; x++) h.cell[2 * h.w + x] = x == 9 ? 0 : 3; // row 0 of the well taken
    put(h, PRONG, 0, 3, 0);
    lock(h);
    bool hidden_out = h.smother_t == 0;
    int f2 = 0;
    while (!h.over && f2 < 100) run(h, 1), f2++;
    auto r = open(rec_of(kiln({{"entry_frames", 0}})));
    Game& g = r->g;
    BoardState* gb = static_cast<BoardState*>(g.ui->mods["board"].get());
    for (int y = 0; y < 4; y++)
      for (int x = 0; x < gb->w; x++) gb->cell[y * gb->w + x] = x == 9 ? 0 : 3;
    put(*gb, PRONG, 0, 0, 10);
    gb->py = ghost_y(*gb);
    lock(*gb);
    steps(g, 59);
    bool none_yet = g.ui->panels.empty();
    steps(g, 2);
    bool shown = g.ui->panels.size() == 1 && g.ui->panels[0].title == "GAME OVER";
    g.free_all();
    check(spawn_out && hidden_out && f == 60 && f2 == 60 && none_yet && shown,
          fmt("board GB17: a spawn into the stack (%d) and a lock wholly in the hidden rows (%d) are Smothered; the round ends %d and %d frames later and the GAME OVER screen opens at frame 60, not before (%d, %d)", spawn_out, hidden_out, f, f2, none_yet, shown));
  }
  { // GB26 the eight board rows in the key table, live only on a "keys": "table" board
    auto r = open(rec_of(kiln()));
    Game& g = r->g;
    BoardState* b = static_cast<BoardState*>(g.ui->mods["board"].get());
    std::vector<std::string> lines = g.key_lines(), want = {"A: MOVE LEFT", "D: MOVE RIGHT", "S: SOFT DROP", "W: HARD DROP", "E: TURN RIGHT", "Q: TURN LEFT", "Z: HOLD", "R: FLASH FIRE"};
    int listed = 0, pad = 0;
    for (auto& w : want) listed += std::find(lines.begin(), lines.end(), w) != lines.end();
    std::set<int> binds;
    int live = 0;
    for (auto& a : Game::key_actions())
      if (a.live(g)) live++, binds.insert(g.bind(a.action));
    for (const char* row : {"board_left", "board_right", "board_soft", "board_hard", "board_turn_cw", "board_turn_ccw", "board_hold", "board_flash"}) pad += pad_name(g.key(row)) != nullptr;
    run(*b, 1); // (the open steps already left a piece in)
    int rot = b->rot;
    press(g, SDL_SCANCODE_E);
    bool cw = b->rot == rot + 1;
    press(g, SDL_SCANCODE_Q);
    bool ccw = b->rot == rot;
    int x = b->px;
    press(g, SDL_SCANCODE_A);
    bool left = b->px == x - 1;
    press(g, SDL_SCANCODE_RIGHT);
    bool arrow = b->px == x;
    press(g, SDL_SCANCODE_Z);
    bool held = b->hold_kind >= 0;
    int p0 = b->pieces;
    press(g, SDL_SCANCODE_W);
    bool hard = b->pieces == p0 + 1;
    steps(g, 30);
    p0 = b->pieces;
    press(g, SDL_SCANCODE_UP);
    bool up = b->pieces == p0 + 1;
    g.free_all();
    auto raw = open(rec_of({{"mode", "fall"}, {"tempo", 100}}));
    int raw_live = 0;
    for (auto& a : Game::key_actions()) raw_live += !strncmp(a.action, "board_", 6) && a.live(raw->g);
    raw->g.free_all();
    check(listed == 8 && pad == 8 && (int)binds.size() == live && cw && ccw && left && arrow && held && hard && up && raw_live == 0,
          fmt("board GB26: a \"keys\": \"table\" board lists its 8 rows on the controls page (%d) and each is on the pad (%d); no two live keys share one (%d keys, %d live); E turns (%d), Q turns back (%d), A moves (%d), the Right arrow too (%d), Z holds (%d), W and Up hard drop (%d, %d); a raw-key board has none of the rows live (%d)",
              listed, pad, (int)binds.size(), live, cw, ccw, left, arrow, held, hard, up, raw_live));
  }
}

void rules_checks() {
  using namespace GridBoard;
  check(word_check("abbey", "bobby") == std::vector<int>{1, 0, 2, 0, 2} && word_check("amber", "ember") == std::vector<int>{0, 2, 2, 2, 2} && word_check("amber", "amber") == std::vector<int>(5, 2),
        "board: a word check marks hit, present and miss, and a repeated letter is present only as often as the answer has it (bobby on abbey = present miss hit miss hit)");
  { // a bar fills a 4 wide row
    BoardState b;
    make(b, {{"mode", "fall"}, {"w", 4}, {"h", 4}, {"pieces", {{"bar", {{"cells", {{0, 0}, {1, 0}, {2, 0}, {3, 0}}}}}}}});
    int n = drop(b);
    check(n == 1 && b.lines == 1 && b.score >= 100 && std::count(b.cell.begin(), b.cell.end(), 0) == 16 && b.cur.cells.size() == 4, fmt("board: a bar dropped on an empty 4 wide board clears its row (rows %d, score %d, board empty, the next piece is in)", n, b.score));
  }
  { // two rows clear at once and what was above falls two rows
    BoardState b;
    make(b, {{"mode", "fall"}, {"w", 3}, {"h", 5}, {"pieces", {{"v", {{"cells", {{0, 0}, {0, 1}}}}}}}});
    for (int y = 3; y < 5; y++) b.cell[y * 3 + 1] = 2, b.cell[y * 3 + 2] = 2;
    b.cell[2 * 3 + 2] = 3; // a marker above the rows
    b.px = 0;
    int n = drop(b);
    check(n == 2 && b.cell[4 * 3 + 2] == 3 && std::count_if(b.cell.begin(), b.cell.end(), [](int c) { return c != 0; }) == 1, fmt("board: a dropped piece clears two rows at once and the stack above falls two rows (rows %d, the marker now on the bottom row)", n));
  }
  { // turning: four turns come round, a wall kicks the piece in
    BoardState b;
    make(b, {{"mode", "fall"}, {"w", 6}, {"h", 8}, {"pieces", {{"bar", {{"cells", {{0, 0}, {1, 0}, {2, 0}}}}}}}});
    BoardPiece p = b.cur, q = p;
    for (int i = 0; i < 4; i++) q = turned(q);
    bool round = q.cells == p.cells;
    BoardPiece once = turned(p);
    b.cur = once, b.px = 5, b.py = 0; // a tall bar at the right wall: turning flat needs a kick
    bool turnedOk = turn(b);
    check(round && once.cells.size() == 3 && once.cells[2].y == 2 && turnedOk && b.px + 2 <= 5, fmt("board: four quarter turns come round to the same piece, a turn at the wall kicks the piece in (x %d, turned %d)", b.px, (int)turnedOk));
  }
  { // match: a swap that makes a run clears it, gravity drops what is above, the board refills and stops still; a swap that makes none is refused
    BoardState b;
    make(b, {{"mode", "match"}, {"w", 5}, {"h", 3}, {"seed", 4}});
    b.cell = {2, 3, 4, 5, 2, 1, 1, 2, 1, 3, 4, 5, 1, 4, 5};
    int g1 = gain(b, 2, 1, 2, 2), g0 = gain(b, 0, 0, 1, 0);
    std::vector<int> before = b.cell;
    bool refused = !swap(b, 0, 0, 1, 0) && b.cell == before;
    bool made = swap(b, 2, 1, 2, 2);
    bool full = std::count(b.cell.begin(), b.cell.end(), 0) == 0;
    check(g1 == 4 && g0 == 0 && refused && made && full && b.matches >= 4 && b.score >= 40 && resolve(b) == 0, fmt("board: a swap that makes a run of 4 clears it (gain %d), a swap that makes none is refused and the board stays, the board refills and is still (cleared %d, score %d)", g1, b.matches, b.score));
  }
  { // the same seed deals the same board; a fresh match board has a move and no run
    BoardState a, b;
    json s = {{"mode", "match"}, {"seed", 9}};
    make(a, s), make(b, s);
    int moves = 0;
    for (int y = 0; y < a.h; y++)
      for (int x = 0; x < a.w; x++) moves += gain(a, x, y, x + 1, y) > 0 || gain(a, x, y, x, y + 1) > 0;
    check(a.cell == b.cell && moves > 0 && resolve(a) == 0, fmt("board: the same seed deals the same match board, with %d cells that can move and no run to start", moves));
  }
}

void play_checks() {
  std::filesystem::remove(user_file("achievements.json"));
  { // keys on a fall board
    auto r = open(rec_of({{"mode", "fall"}, {"tempo", 100}}));
    Game& g = r->g;
    BoardState* b = static_cast<BoardState*>(g.ui->mods["board"].get());
    int x0 = b->px, rot0 = b->rot;
    press(g, SDL_SCANCODE_LEFT);
    int x1 = b->px;
    press(g, SDL_SCANCODE_RIGHT), press(g, SDL_SCANCODE_RIGHT);
    int x2 = b->px;
    press(g, SDL_SCANCODE_UP);
    int p0 = b->pieces;
    press(g, SDL_SCANCODE_SPACE);
    check(x1 == x0 - 1 && x2 == x0 + 1 && (b->rot == rot0 + 1 || b->rot == rot0) && b->pieces == p0 + 1 && Ui::value(g, "pieces") == 1 && g.state == "play" && !g.ui->panels.size(),
          fmt("board: Left, Right, Up and Space move, turn and hard-drop the piece on the ui screen (x %d, %d, %d; pieces %d; var pieces %.0f)", x0, x1, x2, b->pieces, Ui::value(g, "pieces")));
    steps(g, 60 * 3);
    check(b->py == 0 || b->py == 1, "board: with tempo 100 the piece does not fall by itself (rows come from the clock only)");
    g.free_all();
  }
  { // gravity by the clock, and the stack reaching the top ends the round with the results screen
    auto r = open(rec_of({{"mode", "fall"}, {"tempo", 0.1}, {"h", 6}}));
    Game& g = r->g;
    BoardState* b = static_cast<BoardState*>(g.ui->mods["board"].get());
    steps(g, 12);
    int y = b->py;
    for (int i = 0; i < 40 && !b->over; i++) GridBoard::drop(*b);
    steps(g, 2);
    check(y >= 1 && y <= 2 && b->over && g.ui->panels.size() == 1 && g.ui->panels[0].title == "GAME OVER", fmt("board: a piece falls a row every 0.1 s (row %d after 12 steps) and a full stack ends the round with the GAME OVER screen", y));
    g.free_all();
  }
  { // the word mode on the keys
    auto r = open(rec_of({{"mode", "word"}, {"answer", "stone"}}));
    Game& g = r->g;
    BoardState* b = static_cast<BoardState*>(g.ui->mods["board"].get());
    for (int c : {SDL_SCANCODE_A, SDL_SCANCODE_M, SDL_SCANCODE_B, SDL_SCANCODE_E, SDL_SCANCODE_R}) press(g, c);
    press(g, SDL_SCANCODE_BACKSPACE), press(g, SDL_SCANCODE_R), press(g, SDL_SCANCODE_RETURN);
    bool one = b->guesses.size() == 1 && b->guesses[0] == "amber" && !b->over;
    for (int c : {SDL_SCANCODE_Z, SDL_SCANCODE_Z, SDL_SCANCODE_Z, SDL_SCANCODE_Z, SDL_SCANCODE_Z}) press(g, c);
    press(g, SDL_SCANCODE_RETURN);
    bool refused = b->guesses.size() == 1 && b->typed.empty(); // not a listed word
    for (int c : {SDL_SCANCODE_S, SDL_SCANCODE_T, SDL_SCANCODE_O, SDL_SCANCODE_N, SDL_SCANCODE_E}) press(g, c);
    press(g, SDL_SCANCODE_RETURN);
    steps(g, 3);
    check(one && refused && b->solved == 1 && Ui::value(g, "solved") == 1 && g.ui->panels.size() == 1 && g.ui->panels[0].title == "YOU WIN", "board: letters, Backspace and Enter type a guess; a word not on the list is refused; the right word wins the round");
    g.free_all();
  }
}

void bot_checks() {
  struct Case { const char* name; json board; const char* ach; int n; const char* says; double secs; };
  Case cases[] = {{"fall", {{"mode", "fall"}, {"w", 8}, {"h", 12}, {"tempo", 0.3}}, "/vars/lines", 3, "Plan: set the piece down at column", 200},
                  {"match", {{"mode", "match"}, {"seed", 3}}, "/vars/cleared", 40, "Plan: swap the cells at", 60},
                  {"word", {{"mode", "word"}, {"seed", 5}}, "/vars/solved", 1, "Plan: guess \"", 30}};
  for (auto& c : cases) {
    int f = 0;
    bool ok = false;
    std::string said = bot_earns(rec_of(c.board), c.ach, c.n, c.says, c.secs, f, ok, "grid_board_puzzle", std::string(c.name) + "_bot.png");
    check(ok, fmt("board: the auto-player plays the %s board to \"%s\" %d in %d s and says: \"%s\"", c.name, c.ach, c.n, f / 60, said.c_str()));
  }
}

// ---------- tetris (classic rules, tetris.md 4.2 EA01-EA19): the classic record as it was before the modern switch
// (run tetris-match-71207), kept beside this file so the classic keys stay proven for any game that uses them ----------

json classic() {
  json r = json::parse(read_text(res_path("res://engine/game/gridboard_classic.json")), nullptr, false);
  if (r.is_object()) calm(r);
  return r.is_object() ? r : json::object();
}
json tet(const json& over = json::object()) {
  json k = classic().value("grid_board", json::object());
  k["seed"] = 1;
  k.merge_patch(over);
  return k;
}
int kind_of(const BoardState& b, const std::string& n) { return (int)(std::find(b.names.begin(), b.names.end(), n) - b.names.begin()); }
BoardState fresh(const json& over = json::object()) { BoardState b; GridBoard::make(b, tet(over)); b.wait_t = 0; return b; }
void fill_rows(BoardState& b, int from_bottom, int n, std::initializer_list<int> gap) { // n rows full but the gap columns
  for (int y = b.h - from_bottom - n; y < b.h - from_bottom; y++)
    for (int x = 0; x < b.w; x++) b.cell[y * b.w + x] = std::count(gap.begin(), gap.end(), x) ? 0 : 3;
}
std::string list(const std::vector<int>& v) { std::string s; for (int x : v) s += std::to_string(x) + " "; return s; }

void tetris_checks() {
  using namespace GridBoard;
  { // tetris_EA01 orientation tables cell for cell, turns come round, a turn into the wall is refused, spawn at the origin
    BoardState b = fresh();
    std::map<std::string, std::vector<std::set<std::pair<int, int>>>> want = { // plan section 3, spawn state first, clockwise
        {"t", {{{-1, 0}, {0, 0}, {1, 0}, {0, 1}}, {{0, -1}, {-1, 0}, {0, 0}, {0, 1}}, {{-1, 0}, {0, 0}, {1, 0}, {0, -1}}, {{0, -1}, {0, 0}, {1, 0}, {0, 1}}}},
        {"j", {{{-1, 0}, {0, 0}, {1, 0}, {1, 1}}, {{0, -1}, {0, 0}, {-1, 1}, {0, 1}}, {{-1, -1}, {-1, 0}, {0, 0}, {1, 0}}, {{0, -1}, {1, -1}, {0, 0}, {0, 1}}}},
        {"z", {{{-1, 0}, {0, 0}, {0, 1}, {1, 1}}, {{1, -1}, {0, 0}, {1, 0}, {0, 1}}}},
        {"o", {{{-1, 0}, {0, 0}, {-1, 1}, {0, 1}}}},
        {"s", {{{0, 0}, {1, 0}, {-1, 1}, {0, 1}}, {{0, -1}, {0, 0}, {1, 0}, {1, 1}}}},
        {"l", {{{-1, 0}, {0, 0}, {1, 0}, {-1, 1}}, {{-1, -1}, {0, -1}, {0, 0}, {0, 1}}, {{1, -1}, {-1, 0}, {0, 0}, {1, 0}}, {{0, -1}, {0, 0}, {0, 1}, {1, 1}}}},
        {"i", {{{-2, 0}, {-1, 0}, {0, 0}, {1, 0}}, {{0, -2}, {0, -1}, {0, 0}, {0, 1}}}}};
    int states = 0, right = 0;
    bool round = true;
    for (auto& [n, orbit] : want) {
      BoardPiece p = b.kinds[kind_of(b, n)], q = p;
      for (auto& st : orbit) states++, right += cells_of(q) == st, q = turned(q);
      round &= q.cells == p.cells && turned(turned(p), -1).cells == p.cells || orbit.size() == 1;
    }
    BoardState w = fresh();
    put(w, kind_of(w, "i"), 1, 0, 10); // upright against the left wall: lying down needs columns -2 and -1
    BoardState was = w;
    bool refused = !turn(w) && !turn(w, -1) && same(w, was);
    BoardState s = fresh();
    bool origin = s.px == 5 && s.py == s.hidden && s.cur.ori == 0;
    check(states == 19 && right == 19 && round && refused && origin,
          fmt("board tetris_EA01: %d of 19 orientations equal the plan's table cell for cell; every piece comes round (%d); an upright bar at the left wall refuses both turns, nothing changes (%d); a piece spawns with its origin at column 5, top visible row (%d)", right, round, refused, origin));
  }
  { // tetris_EA02 level model, gravity by level, the four-row clear from level 0 to 1
    std::vector<std::array<int, 3>> table = {{100, 190, 290}, {100, 190, 290}, {100, 190, 290}, {100, 190, 290}, {100, 190, 290}, {100, 190, 290}, {100, 190, 290},
                                            {100, 190, 290}, {100, 190, 290}, {100, 190, 290}, {0, 180, 280}, {0, 170, 270}, {0, 160, 260}, {0, 150, 250},
                                            {0, 140, 240}, {0, 130, 230}, {0, 130, 230}, {0, 130, 230}, {0, 130, 230}, {0, 0, 230}}; // 11.3 (0: start)
    int rows_ok = 0;
    for (int s = 0; s < 20; s++) {
      BoardState b = fresh({{"start_level", s}});
      int got[3], to[3] = {10, 19, 29};
      for (int i = 0; i < 3; i++) {
        b.lines = 0;
        while (level(b) < to[i]) b.lines++;
        got[i] = s >= to[i] ? 0 : b.lines;
      }
      rows_ok += got[0] == table[s][0] && got[1] == table[s][1] && got[2] == table[s][2];
    }
    BoardState n = fresh({{"start_level", 9}});
    int at[4];
    for (int i = 0; int l : {100, 109, 110, 190}) n.lines = l, at[i++] = level(n);
    BoardState g = fresh();
    std::vector<int> grav;
    for (int lv : {0, 18, 19, 29, 40}) { g.start = lv, g.lines = 0; grav.push_back(gravity_frames(g)); }
    BoardState f = fresh();
    f.cur = f.kinds[kind_of(f, "t")], f.px = 1, f.py = 5;
    std::vector<int> fell;
    for (int i = 0; i < 150; i++) { int y = f.py; run(f, 1); if (f.py != y) fell.push_back(i); }
    BoardState t = fresh();
    t.lines = 6;
    fill_rows(t, 0, 4, {9});
    put(t, kind_of(t, "i"), 1, 9, t.h - 2);
    lock(t), run(t, 30);
    check(rows_ok == 20 && at[0] == 10 && at[1] == 10 && at[2] == 11 && at[3] == 19 && grav == std::vector<int>{48, 3, 2, 1, 1} && fell.size() == 3 && fell[1] - fell[0] == 48 &&
              t.score == 2400 && t.lines == 10 && level(t) == 1 && t.level_ups == 1,
          fmt("board tetris_EA02: lines to levels 10, 19, 29 equal table 11.3 for %d of 20 start levels; start 9 reads %d at 100 lines, %d at 109, %d at 110, %d at 190; gravity %s(48 3 2 1 1 at levels 0 18 19 29 40); level 0 falls every %d frames; four rows from level 0 to 1 score %d (2400), level gains %d",
              rows_ok, at[0], at[1], at[2], at[3], list(grav).c_str(), fell.size() > 1 ? fell[1] - fell[0] : 0, t.score, t.level_ups));
  }
  { // tetris_EA03 the reroll deal
    BoardState b = fresh(), c = fresh();
    int repeats = 0, bad = 0, same_seq = 1, prev = b.cur.kind;
    for (int i = 0; i < 100000; i++) {
      spawn(b), spawn(c);
      repeats += b.cur.kind == prev, bad += b.cur.kind < 0 || b.cur.kind >= 7, same_seq &= b.cur.kind == c.cur.kind, prev = b.cur.kind;
    }
    double rate = repeats / 1000.0;
    check(rate >= 3.0 && rate <= 4.2 && !bad && same_seq && b.queue.size() == 1,
          fmt("board tetris_EA03: 100,000 reroll deals repeat the last piece %.2f%% of the time (3-4.2%%, a fair roll 14.3%%), %d out of range, the same seed deals the same (%d), one NEXT", rate, bad, same_seq));
  }
  { // tetris_EA04 entry delay by lock height
    std::vector<int> got;
    for (int ht : {1, 8, 16}) {
      BoardState b = fresh();
      put(b, kind_of(b, "i"), 0, 5, b.h - ht); // lying flat, its row at that height
      lock(b);
      int f = 0;
      while (!b.active && f < 60) run(b, 1), f++;
      got.push_back(f);
    }
    check(got == std::vector<int>{10, 14, 18}, fmt("board tetris_EA04: a flat lock at heights 1, 8, 16 brings the next piece %sframes later (10 14 18)", list(got).c_str()));
  }
  { // tetris_EA05 clear sequence: steps at t..t+16 from the middle out, drop t+18, spawn t+22; white only for four rows
    std::string log;
    bool ok = true;
    for (int n : {1, 4})
      for (int o = 0; o < 4; o++) {
        BoardState b = fresh();
        fill_rows(b, 0, n, n == 1 ? std::initializer_list<int>{3, 4, 5, 6} : std::initializer_list<int>{9});
        if (n == 1) put(b, kind_of(b, "i"), 0, 5, b.h - 1);
        else put(b, kind_of(b, "i"), 1, 9, b.h - 2);
        b.frames = 100 + o;
        int L = b.frames;
        lock(b);
        int t = L + 2;
        while (t % 4) t++;
        std::vector<int> steps, whites;
        int drop = -1, spawn_at = -1, lines_before_drop = b.lines;
        bool middle = false;
        for (int i = 0; i < 40 && spawn_at < 0; i++) {
          run(b, 1);
          for (auto& e : b.ev) {
            if (e == "clear_step") steps.push_back(b.frames - t);
            if (e == "drop") drop = b.frames - t, lines_before_drop = lines_before_drop == b.lines ? -1 : lines_before_drop;
          }
          if (b.white) whites.push_back(b.frames - t);
          if (b.frames == t) middle = !b.cell[(b.h - 1) * b.w + 4] && !b.cell[(b.h - 1) * b.w + 5] && b.cell[(b.h - 1) * b.w + 3] && b.cell[(b.h - 1) * b.w + 0];
          if (b.active) spawn_at = b.frames;
        }
        bool one = steps == std::vector<int>{0, 4, 8, 12, 16} && drop == 18 && spawn_at - t == 22 && spawn_at - L >= 24 && spawn_at - L <= 27 &&
                   whites == (n == 4 ? std::vector<int>{0, 4, 8, 12, 16} : std::vector<int>{}) && middle && b.lines == n && full_rows(b) == 0;
        ok &= one;
        if (o == 0 || !one) log += fmt("[%d rows, lock %d: steps %sdrop +%d spawn +%d (lock to spawn %d) white %d frames] ", n, L, list(steps).c_str(), drop, spawn_at - t, spawn_at - L, (int)whites.size());
      }
    check(ok, "board tetris_EA05: one-row and four-row clears at four lock phases: erase steps at t, t+4 ... t+16 from columns 4-5 out, the rows drop at t+18, the next piece at t+22, lock to spawn 24-27, the surround white on the 5 steps only for four rows " + log);
  }
  { // tetris_EA06 the slide: 0, 16, 22, 28; held across a lock; a blocked slide goes on the frame after the turn that frees it
    BoardState b = fresh();
    put(b, kind_of(b, "t"), 0, 1, 5);
    bool k[BK_N] = {};
    k[BK_RIGHT] = true;
    std::vector<int> at;
    for (int f = 0; f < 30; f++) { int x = b.px; run(b, 1, k); if (b.px != x) at.push_back(f); }
    BoardState c = fresh();
    put(c, kind_of(c, "t"), 0, 8, 5); // at the right wall
    run(c, 3, k);                     // blocked: the charge is full
    lock(c);
    int f = 0;
    while (!c.active && f < 60) run(c, 1, k), f++;
    bool carried = c.px == 6; // moved on its spawn frame, its first controllable frame
    BoardState d = fresh();
    put(d, kind_of(d, "i"), 0, 8, 10); // lying at the right wall
    run(d, 3, k);
    bool t[BK_N] = {};
    t[BK_RIGHT] = t[BK_CW] = true;
    int x0 = d.px;
    run(d, 1, t);
    int x1 = d.px;
    t[BK_CW] = false, run(d, 1, t);
    check(at == std::vector<int>{0, 16, 22, 28} && carried && x1 == x0 && d.px == x0 + 1 && d.rot == 1,
          fmt("board tetris_EA06: Right held from frame 0 moves on frames %s(0 16 22 28); held across a lock the next piece moves on its first controllable frame (x %d); blocked at the wall, a turn frees it and it slides the next frame (%d -> %d -> %d)", list(at).c_str(), c.px, x0, x1, d.px));
  }
  { // tetris_EA07 soft drop
    auto soft = [](const json& over, int rows_to_floor, std::vector<int> script, int* first = nullptr) { // script: frames Down is held (1) or not (0)
      BoardState b = fresh(over);
      put(b, kind_of(b, "o"), 0, 5, b.h - 2 - rows_to_floor);
      int s0 = b.score, p0 = b.pieces;
      std::vector<int> rows;
      for (int i = 0; i < (int)script.size() && b.pieces == p0; i++) {
        bool k[BK_N] = {};
        k[BK_SOFT] = script[i];
        int y = b.py;
        run(b, 1, k);
        if (b.py != y) rows.push_back(i);
      }
      if (first) *first = rows.empty() ? -1 : rows[0];
      return b.pieces > p0 ? b.score - s0 : -1;
    };
    std::vector<int> held(40, 1);
    int first = 0, six = soft(json::object(), 6, held, &first);
    BoardState r = fresh();
    put(r, kind_of(r, "o"), 0, 5, 4);
    std::vector<int> at;
    bool k[BK_N] = {};
    k[BK_SOFT] = true;
    for (int i = 0; i < 8; i++) { int y = r.py; run(r, 1, k); if (r.py != y) at.push_back(i); }
    std::vector<int> gap(40, 1);
    gap[5] = 0; // released for one frame after one row: only the 5 rows of the second press count
    int second = soft(json::object(), 6, gap), one = soft(json::object(), 1, held), two = soft(json::object(), 2, held), l29 = soft({{"start_level", 29}}, 6, held);
    BoardState n = fresh(); // Down held into the next piece keeps dropping it
    put(n, kind_of(n, "o"), 0, 5, n.h - 2 - 2);
    for (int i = 0; i < 80 && n.pieces == 0; i++) run(n, 1, k);
    int f = 0;
    while (!n.active && f < 40) run(n, 1, k), f++;
    int y0 = n.py;
    run(n, 6, k);
    bool kept = n.py > y0;
    BoardState o = fresh({{"soft", {{"release_after_lock", true}}}});
    put(o, kind_of(o, "o"), 0, 5, o.h - 2 - 2);
    for (int i = 0; i < 80 && o.pieces == 0; i++) run(o, 1, k);
    f = 0;
    while (!o.active && f < 40) run(o, 1, k), f++;
    y0 = o.py;
    run(o, 6, k);
    bool waits = o.py == y0;
    check(at == std::vector<int>{3, 5, 7} && six == 6 && second == 5 && one == 0 && two == 2 && l29 == 3 && kept && waits,
          fmt("board tetris_EA07: Down from rest moves on frames %s(3 5 7); 6 soft rows then the lock: +%d (6); let go once mid-fall: +%d (5: the rows of the second press); 1 row: +%d (0), 2 rows: +%d (2); at level 29 six rows credit %d (3); Down held into the next piece drops it (%d); with release_after_lock it waits for a new press (%d)",
              list(at).c_str(), six, second, one, two, l29, kept, waits));
  }
  { // tetris_EA08 first-piece wait
    BoardState b;
    make(b, tet());
    int y0 = b.py, first = -1;
    for (int i = 0; i < 200 && first < 0; i++) { run(b, 1); if (b.py != y0) first = i; }
    BoardState c;
    make(c, tet());
    bool k[BK_N] = {};
    int down = -1;
    for (int i = 0; i < 40 && down < 0; i++) { k[BK_SOFT] = i >= 20; int y = c.py; run(c, 1, k); if (c.py != y) down = i; }
    BoardState s;
    make(s, tet());
    bool r[BK_N] = {};
    r[BK_RIGHT] = true;
    int x = s.px;
    run(s, 1, r);
    check(first >= 96 && down == 23 && s.px == x + 1, fmt("board tetris_EA08: the first piece does not fall before frame 96 (first row at %d); Down at frame 20 starts it at %d (23); a slide is taken during the wait (%d)", first, down, s.px - x));
  }
  { // tetris_EA09 top-out at the lock; hidden cells dropped
    BoardState c = fresh();
    for (int y = c.hidden; y < c.h; y++)
      for (int x = 4; x <= 6; x++) c.cell[y * c.w + x] = 3;
    bool spawned = spawn(c) && !fits(c, c.cur, c.px, c.py) && c.active;
    int f = 0;
    while (c.smother_t < 0 && f < 100) run(c, 1), f++;
    bool ended = c.smother_t >= 0 && f == gravity_frames(c);
    BoardState h = fresh();
    put(h, kind_of(h, "i"), 1, 0, h.hidden); // upright: rows hidden-2 .. hidden+1
    lock(h);
    bool kept = h.smother_t < 0 && !h.cell[0] && !h.cell[h.w] && h.cell[2 * h.w] && h.cell[3 * h.w];
    check(spawned && ended && kept, fmt("board tetris_EA09: a piece spawns overlapping the stack (%d) and the game ends on the first gravity tick that cannot move it (frame %d); a lock with two cells above row 0 keeps the game and writes only the visible cells (%d)", spawned, f, kept));
  }
  { // tetris_EA10 counters; EA11 danger; EA12 next toggle
    BoardState b = fresh();
    for (int i = 0; i < 49; i++) spawn(b);
    int sum = 0;
    for (int c : b.count) sum += c;
    BoardState d = fresh();
    for (int y = d.h - 14; y < d.h; y++) d.cell[y * d.w + 0] = 3; // height 14
    put(d, kind_of(d, "i"), 1, 1, d.h - 16);                      // upright: its top at height 17
    lock(d);
    int on = (int)std::count(d.ev.begin(), d.ev.end(), "danger_on"), v1 = d.danger;
    run(d, 30);
    for (int y = 0; y < d.h; y++) d.cell[y * d.w + 1] = 0; // the tall piece gone: height 14
    put(d, kind_of(d, "o"), 0, 8, d.h - 2);
    lock(d);
    int off = (int)std::count(d.ev.begin(), d.ev.end(), "danger_off"), v0 = d.danger;
    BoardState n = fresh();
    std::vector<int> q = n.queue;
    bool k[BK_N] = {};
    k[BK_NEXT] = true, run(n, 1, k), k[BK_NEXT] = false;
    bool hid = n.next_hidden && n.queue == q;
    run(n, 1), k[BK_NEXT] = true, run(n, 1, k);
    check(sum == 50 && on == 1 && v1 == 1 && off == 1 && v0 == 0 && hid && !n.next_hidden && n.queue == q,
          fmt("board tetris_EA10-12: after 50 spawns the seven counts sum to %d; height 17 turns danger on once (%d, var %d), down to 14 off once (%d, var %d); the next toggle hides NEXT with the deal unchanged (%d) and shows it again (%d)", sum, on, v1, off, v0, hid, !n.next_hidden));
  }
  { // tetris_EA14 curtain
    BoardState b = fresh();
    for (int y = b.hidden; y < b.h; y++)
      for (int x = 4; x <= 6; x++) b.cell[y * b.w + x] = 3;
    spawn(b);
    lock(b);
    int first = -1, full = -1;
    bool early = false, k[BK_N] = {};
    for (int f = 1; f <= 300 && !b.over; f++) {
      k[BK_CW] = f == 50 || f == 120;
      run(b, 1, k);
      if (first < 0 && curtain_rows(b) == 1) first = f;
      if (full < 0 && curtain_full(b)) full = f;
      if (f == 60) early = !b.over && curtain_rows(b) == 12;
    }
    check(first == 16 && full == 96 && early && b.over && b.smother_t == 120,
          fmt("board tetris_EA14: the first curtain row 16 frames after the failing lock (%d), full at %d (96, 80 frames later); confirm at +50 is ignored (%d); confirm once full ends it (at %d)", first, full, early, b.smother_t));
  }
  { // tetris_EA15 the top three: rank, insertion, the saved table and its name
    json t = tet()["table"];
    int r1 = rank(t, 12345), r2 = rank(t, 7500), r3 = rank(t, 4999);
    std::string store = user_file("tetris_scores.json");
    std::filesystem::remove(store);
    auto a = open(classic());
    BoardState* b = static_cast<BoardState*>(a->g.ui->mods["board"].get());
    b->score = 12345, b->over = true;
    steps(a->g, 2);
    Ui::act(a->g, "board name ada");
    a->g.free_all();
    auto c = open(classic());
    BoardState* d = static_cast<BoardState*>(c->g.ui->mods["board"].get());
    bool kept = d->top3.size() == 3 && d->top3[0].value("name", "") == "ADA" && d->top3[0].value("score", 0) == 12345 && d->top3[1].value("name", "") == "WILLOW" &&
                Ui::value(c->g, "top") == 12345;
    c->g.free_all();
    std::filesystem::remove(store);
    check(r1 == 0 && r2 == 1 && r3 == -1 && kept, fmt("board tetris_EA15: 12,345 goes to rank %d, a tie with 7,500 takes rank %d (the new score wins), 4,999 none (%d); a run's 12,345 named ADA is rank 1 after a relaunch and is TOP (%d)", r1 + 1, r2 + 1, r3, kept));
  }
  { // tetris_EA13 the key table: exactly the seven rows, Up and W do nothing; EA19 the +10 start
    auto r = open(classic());
    Game& g = r->g;
    std::set<std::string> live;
    for (auto& a : Game::key_actions())
      if (!strncmp(a.action, "board_", 6) && a.live(g)) live.insert(a.action);
    BoardState* b = static_cast<BoardState*>(g.ui->mods["board"].get());
    int p0 = b->pieces, x0 = b->px, r0 = b->rot, s0 = b->score;
    press(g, SDL_SCANCODE_UP), press(g, SDL_SCANCODE_W);
    bool up = b->pieces == p0 && b->px == x0 && b->rot == r0 && b->score == s0;
    press(g, SDL_SCANCODE_E);
    bool turned_ok = b->rot == r0 + 1;
    keys()[SDL_SCANCODE_LSHIFT] = 1;
    Ui::act(g, "board start 9");
    keys()[SDL_SCANCODE_LSHIFT] = 0;
    BoardState* n = static_cast<BoardState*>(g.ui->mods["board"].get());
    bool plus = level(*n) == 19 && gravity_frames(*n) == 2 && first_up(n->start) == 140 && Ui::value(g, "start_level") == 19;
    Ui::act(g, "board start 9");
    BoardState* m = static_cast<BoardState*>(g.ui->mods["board"].get());
    bool plain = level(*m) == 9;
    g.free_all();
    std::set<std::string> want = {"board_left", "board_right", "board_soft", "board_turn_cw", "board_turn_ccw", "board_next", "board_pause"};
    check(live == want && up && turned_ok && plus && plain,
          fmt("board tetris_EA13/EA19: the tetris record's live board rows are exactly move left/right, soft drop, turn right/left, next, pause (%d of %d); Up and W do nothing (%d), E turns (%d); level 9 with Left Shift starts at level 19, gravity 2, first level-up at 140 (%d); without it level 9 (%d)",
              (int)live.size(), (int)want.size(), up, turned_ok, plus, plain));
  }
  { // tetris_EA18 the auto-player through the frame rules: no hard drop, no refusal, lines cleared; human tops out before 29
    std::string got;
    bool ok = true;
    for (uint32_t seed : {1u, 2u, 3u}) {
      BoardState b;
      make(b, tet({{"seed", (int)seed}}));
      std::string why;
      int hard = 0;
      for (int f = 0; f < 5000 && !b.over; f++) {
        bool in[BK_N];
        bot_keys(b, in, &why);
        hard += in[BK_HARD];
        frame(b, in);
      }
      ok &= b.refused == 0 && b.lines > 0 && !hard && why.find("no hard drop") != std::string::npos;
      got += fmt("seed %u: %d lines, level %d, %d refused; ", seed, b.lines, level(b), b.refused);
    }
    BoardState h;
    make(h, tet({{"seed", 4}}));
    int f = 0;
    for (; f < 400000 && !h.over; f++) { bool in[BK_N]; bot_keys(h, in, nullptr); frame(h, in); }
    BoardState p;
    make(p, tet({{"seed", 4}, {"bot_skill", "perfect"}}));
    int pf = 0;
    for (; pf < 400000 && !p.over && p.score < 30000; pf++) { bool in[BK_N]; bot_keys(p, in, nullptr); frame(p, in); }
    check(ok && h.over && level(h) < 29 && p.score >= 30000,
          fmt("board tetris_EA18: the auto-player plays 5,000 frames on 3 seeds with held keys only (%s); at skill human it tops out at level %d after %d frames, %d lines, score %d; at skill perfect it reaches %d by frame %d (30,000)", got.c_str(), level(h), f, h.lines, h.score, p.score, pf));
  }
  { // the auto-player earns a /vars achievement on the real record through the ui path and says its plan
    int f = 0;
    bool ok = false;
    std::string said = bot_earns(classic(), "/vars/lines", 1, "Plan: set the piece down", 240, f, ok, "grid_board_puzzle", "tetris_classic_bot.png");
    check(ok, fmt("board tetris: the auto-player clears a row on the classic tetris record in %d s and says: \"%s\"", f / 60, said.c_str()));
  }
}

// ---------- tetris (modern rules, run tetris-match-71207): the saved record's own board, a fixed seed, one check per plan mechanic ----------
json modern(const json& over = json::object()) {
  json k = record("tetris")["grid_board"];
  k["seed"] = 1;
  k.merge_patch(over);
  return k;
}
BoardState mod(const json& over = json::object()) { BoardState b; GridBoard::make(b, modern(over)); return b; }
bool has(const std::vector<std::string>& ev, const char* e) { return std::count(ev.begin(), ev.end(), e) > 0; }
void collect(BoardState& b, int n, const bool* k, std::vector<std::string>& seen) { // frames, every event they raise kept
  for (int i = 0; i < n; i++) GridBoard::frame(b, k), seen.insert(seen.end(), b.ev.begin(), b.ev.end());
}
void tap(BoardState& b, int key, std::vector<std::string>* seen = nullptr) { // pressed one frame, let go the next
  bool in[BK_N] = {};
  in[key] = true;
  std::vector<std::string> s;
  collect(b, 1, in, s), collect(b, 1, NONE, s);
  if (seen) seen->insert(seen->end(), s.begin(), s.end());
}
void settle(BoardState& b) { GridBoard::clear_rows(b), b.fire_rows.clear(), b.fire_t = 0, b.ev.clear(); } // the firing rows gone at once
int locked(BoardState& b, int kind, int turns, int x, int y) { put(b, kind, turns, x, y); int s0 = b.score; GridBoard::lock(b); return b.score - s0; }
std::string lines_of(const std::vector<std::string>& v) { std::string s; for (auto& x : v) s += (s.empty() ? "" : " / ") + x; return s; }

void modern_checks() {
  using namespace GridBoard;
  const char* T = "board tetris_modern";
  { // well-grid, piece-shapes, piece-spawn-top
    BoardState b = mod();
    bool well = b.w == 10 && b.h == 22 && b.hidden == 2;
    int states = 0, fours = 0;
    std::set<int> colours;
    for (auto& k : b.kinds) {
      states += (int)k.orient.size(), colours.insert(k.colour);
      for (auto& o : k.orient) fours += o.size() == 4;
    }
    std::string names;
    for (auto& n : b.names) names += n;
    check(well, fmt("%s well-grid: the well is %d x %d with %d hidden rows above (10 x 20, 2)", T, b.w, b.h - b.hidden, b.hidden));
    check(names == "ijlostz" && states == 25 && fours == 25 && colours.size() == 7,
          fmt("%s piece-shapes: seven pieces %s, %d states of four cells (25: I J L S T Z four, O one), %d colours (7)", T, names.c_str(), fours, (int)colours.size()));
    int right = 0;
    for (int k = 0; k < (int)b.kinds.size(); k++) {
      BoardState s = mod();
      s.queue.insert(s.queue.begin(), k), spawn(s);
      int lo = 99, hi = -99, bottom = -1;
      for (auto& c : s.cur.cells) lo = std::min(lo, s.px + c.x), hi = std::max(hi, s.px + c.x), bottom = std::max(bottom, s.py + c.y);
      bool cols = b.names[k] == "i" ? lo == 3 && hi == 6 : b.names[k] == "o" ? lo == 4 && hi == 5 : lo == 3 && hi == 5;
      right += cols && bottom == s.hidden && s.cur.ori == 0;
    }
    check(right == 7, fmt("%s piece-spawn-top: %d of 7 pieces enter flat in the middle columns (I 4-7, O 5-6, the rest 4-6) with their lowest row the top visible row", T, right));
  }
  { // falling-blocks, gravity-by-level
    BoardState b = mod();
    std::vector<int> fell;
    for (int f = 0; f < 200; f++) { int y = b.py; frame(b, NONE); if (b.py > y) fell.push_back(f); }
    BoardState c = mod();
    for (int f = 0; f < 3000 && c.pieces < 2; f++) frame(c, NONE);
    check(fell.size() == 3 && fell[1] - fell[0] == 60 && c.pieces == 2,
          fmt("%s falling-blocks: with no keys the piece falls (%d rows in 200 frames), lands, locks and the next one falls (pieces %d)", T, (int)fell.size(), c.pieces));
    std::vector<int> g;
    for (int lines : {0, 10, 40, 90, 120, 190}) { BoardState l = mod(); l.lines = lines, g.push_back(gravity_frames(l)); }
    check(g == std::vector<int>{60, 48, 21, 4, 1, 1} && fell[0] == 59,
          fmt("%s gravity-by-level: frames a row at levels 1 2 5 10 13 20: %s(60 48 21 4 1 1); level 1 falls every %d frames", T, list(g).c_str(), (int)(fell.size() > 1 ? fell[1] - fell[0] : 0)));
  }
  { // piece-slide-repeat
    BoardState b = mod();
    put(b, kind_of(b, "t"), 0, 1, 10);
    bool k[BK_N] = {};
    k[BK_RIGHT] = true;
    std::vector<int> at;
    for (int f = 0; f < 20; f++) { int x = b.px; frame(b, k); if (b.px != x) at.push_back(f); }
    at.resize(std::min<size_t>(at.size(), 5));
    check(at == std::vector<int>{0, 10, 12, 14, 16}, fmt("%s piece-slide-repeat: Right held moves on frames %s(0 10 12 14 16: at once, after 10, then every 2)", T, list(at).c_str()));
  }
  { // piece-rotate
    BoardState b = mod();
    put(b, kind_of(b, "t"), 0, 4, 10);
    std::vector<std::string> seen;
    tap(b, BK_CW, &seen);
    int cw = b.cur.ori;
    tap(b, BK_CCW);
    int ccw = b.cur.ori;
    for (int i = 0; i < 4; i++) tap(b, BK_CW);
    check(cw == 1 && ccw == 0 && b.cur.ori == 0 && has(seen, "rotate"), fmt("%s piece-rotate: E turns right (state %d), Q back (state %d), four turns come round (%d), event rotate", T, cw, ccw, b.cur.ori));
  }
  { // rotate-wall-kick: the record's own lists for J L S T Z and the separate I list
    BoardState t = mod();
    put(t, kind_of(t, "t"), 1, 0, 10);
    bool tk = turn(t) && t.px == 1 && t.cur.ori == 2;
    BoardState i = mod();
    put(i, kind_of(i, "i"), 1, -1, 10);
    bool ik = turn(i) && i.px == 1 && i.cur.ori == 2;
    BoardState w = mod();
    put(w, kind_of(w, "t"), 1, 4, 12);
    std::fill(w.cell.begin(), w.cell.end(), 3);
    for (auto& c : w.cur.cells) w.cell[(w.py + c.y) * w.w + w.px + c.x] = 0;
    BoardState was = w;
    bool refused = !turn(w) && !turn(w, -1) && same(w, was);
    check(tk && ik && refused, fmt("%s rotate-wall-kick: a T upright at the left wall turns and kicks one right (%d); an I upright at the wall kicks two right by its own list (%d); walled in, both turns are refused and nothing changes (%d)", T, tk, ik, refused));
  }
  { // soft-drop, hard-drop
    BoardState b = mod();
    put(b, kind_of(b, "t"), 0, 4, 4);
    bool k[BK_N] = {};
    k[BK_SOFT] = true;
    std::vector<std::string> seen;
    int y0 = b.py;
    collect(b, 30, k, seen);
    int rows = b.py - y0;
    check(rows == 10 && b.score == rows && has(seen, "soft_step"), fmt("%s soft-drop: S held 30 frames drops %d rows (10: one every 3 frames) for %d points (1 a row), event soft_step", T, rows, b.score));
    BoardState h = mod();
    int gy = ghost_y(h), from = h.py;
    bool in[BK_N] = {};
    in[BK_HARD] = true;
    frame(h, in);
    check(h.pieces == 1 && h.py == gy && h.score == 2 * (gy - from) && has(h.ev, "hard_drop") && has(h.ev, "lock"),
          fmt("%s hard-drop: W drops the piece %d rows to its ghost row and locks it at once for %d points (2 a row), events hard_drop and lock", T, gy - from, h.score));
  }
  { // hold-piece-swap
    BoardState b = mod();
    int k0 = b.cur.kind, q0 = b.queue[0];
    std::vector<std::string> seen;
    tap(b, BK_HOLD, &seen);
    bool first = b.hold_kind == k0 && b.cur.kind == q0 && has(seen, "hold");
    tap(b, BK_HOLD);
    bool once = b.hold_kind == k0 && b.cur.kind == q0;
    tap(b, BK_HARD), run(b, 8), tap(b, BK_HOLD);
    bool back = b.cur.kind == k0 && b.hold_kind != k0;
    check(first && once && back, fmt("%s hold-piece-swap: Left Shift stores the piece and the next comes in (%d); a second hold on the same piece is refused (%d); after a lock the held piece comes back (%d)", T, first, once, back));
  }
  { // randomiser-bag-seven, next-piece-preview
    BoardState b = mod();
    std::vector<int> deal{b.cur.kind};
    for (int i = 0; i < 69; i++) spawn(b), deal.push_back(b.cur.kind);
    int bags = 0;
    for (int i = 0; i < 70; i += 7) bags += std::set<int>(deal.begin() + i, deal.begin() + i + 7).size() == 7;
    check(bags == 10, fmt("%s randomiser-bag-seven: the first 70 pieces are %d bags of all seven (10)", T, bags));
    BoardState n = mod();
    int q0 = n.queue[0];
    size_t len = n.queue.size();
    tap(n, BK_HARD), run(n, 8);
    check(len == 5 && n.queue.size() == 5 && n.cur.kind == q0, fmt("%s next-piece-preview: NEXT shows %d pieces (5), the first of them is the next to fall (%d)", T, (int)len, n.cur.kind == q0));
  }
  { // ghost-landing-outline
    int right = 0, tries = 0;
    uint32_t r = 5;
    for (int i = 0; i < 40; i++) {
      BoardState b = mod();
      for (int y = b.h - 6; y < b.h; y++)
        for (int x = 0; x < b.w; x++) b.cell[y * b.w + x] = (r = r * 1664525u + 1013904223u) >> 29 == 0 ? 3 : 0;
      int x = 2 + (int)((r >> 8) % 6);
      put(b, (int)((r >> 12) % 7), (int)((r >> 16) % 4), x, 4);
      if (!fits(b, b.cur, b.px, b.py)) continue;
      int gy = ghost_y(b);
      tries++, drop(b), right += b.py == gy;
    }
    check(tries >= 30 && right == tries && modern().value("ghost", false), fmt("%s ghost-landing-outline: the outline row is where the piece lands in %d of %d random drops; the record draws it", T, right, tries));
  }
  { // score-by-lines, line-clear, line-clear-entry-delay, level-up-by-lines
    int got[5] = {}, entry = 0, cleared = 0;
    bool gone = true;
    for (int n = 1; n <= 4; n++) {
      BoardState b = mod();
      fill_rows(b, 0, n, {0});
      b.cell[(b.h - 6) * b.w + 5] = 3; // a lone cell above: never a perfect clear
      got[n] = locked(b, kind_of(b, "i"), 1, -1, b.h - 3);
      int f = 0;
      while (!b.active && f < 100) frame(b, NONE), f++;
      if (n == 2) cleared = f;
      gone &= full_rows(b) == 0 && b.lines == n;
    }
    BoardState e = mod();
    locked(e, kind_of(e, "o"), 0, 4, e.h - 1);
    while (!e.active && entry < 100) frame(e, NONE), entry++;
    BoardState l = mod();
    l.lines = 9;
    fill_rows(l, 0, 1, {0});
    l.cell[(l.h - 6) * l.w + 5] = 3;
    int lp = locked(l, kind_of(l, "i"), 1, -1, l.h - 3);
    bool up = level(l) == 2 && l.level_ups == 1 && has(l.ev, "level_up") && gravity_frames(l) == 48;
    BoardState m = mod();
    m.lines = 10;
    fill_rows(m, 0, 1, {0});
    m.cell[(m.h - 6) * m.w + 5] = 3;
    int l2 = locked(m, kind_of(m, "i"), 1, -1, m.h - 3);
    check(got[1] == 100 && got[2] == 300 && got[3] == 500 && got[4] == 800 && lp == 100 && l2 == 200,
          fmt("%s score-by-lines: 1-4 rows at level 1 score %d %d %d %d (100 300 500 800); the single that reaches level 2 scores %d (100: the level it was made at); a single at level 2 %d (200)", T, got[1], got[2], got[3], got[4], lp, l2));
    check(gone, fmt("%s line-clear: 1, 2, 3 and 4 full rows flash, then go and the stack drops (no full row left, lines counted: %d)", T, gone));
    check(entry == 6 && cleared == 26, fmt("%s line-clear-entry-delay: the next piece comes %d frames after a lock (6) and %d after a clear (26: 20 flash + 6)", T, entry, cleared));
    check(up, fmt("%s level-up-by-lines: the tenth row raises level 1 to %d, event level_up, level_ups %d, gravity %d frames (48)", T, level(l), l.level_ups, gravity_frames(l)));
  }
  { // lock-delay
    BoardState b = mod();
    put(b, kind_of(b, "t"), 0, 4, b.h - 1);
    int plain = 0;
    while (b.pieces == 0 && plain < 200) frame(b, NONE), plain++;
    BoardState m = mod();
    put(m, kind_of(m, "t"), 0, 4, m.h - 1);
    int ext = 0, most = 0;
    while (m.pieces == 0 && ext < 1000) {
      bool k[BK_N] = {};
      k[(ext / 10) % 2 ? BK_LEFT : BK_RIGHT] = ext % 10 == 0;
      frame(m, k), ext++, most = std::max(most, m.resets);
    }
    check(plain == 30 && most == 15 && ext > 150 && ext <= 30 * 16, fmt("%s lock-delay: a landed piece locks %d frames later (30 = 0.5 s); moving every 10 frames buys it again %d times (15) and it locks at frame %d", T, plain, most, ext));
  }
  { // top-out-game-over: a spawn into the stack (block out) and a lock wholly above the well (lock out)
    BoardState b = mod();
    for (int y = b.hidden; y < b.h; y++)
      for (int x = 3; x <= 6; x++) b.cell[y * b.w + x] = 3;
    std::vector<std::string> seen;
    locked(b, kind_of(b, "o"), 0, 0, b.h - 1);
    int f = 0;
    for (; f < 200 && !b.over; f++) collect(b, 1, NONE, seen);
    BoardState o = mod();
    for (int y = o.hidden; y < o.h; y++) o.cell[y * o.w] = o.cell[y * o.w + 1] = 3;
    locked(o, kind_of(o, "o"), 0, 0, 1);
    check(b.over && has(seen, "top_out") && f > 60 && f < 80 && o.smother_t == 0 && has(o.ev, "top_out"),
          fmt("%s top-out-game-over: a new piece with no room ends the run (event top_out, over after %d frames); a piece locking wholly above the visible well ends it too (%d)", T, f, o.smother_t == 0));
  }
  { // t-spin-scoring: a full T-spin double and a mini T-spin single, both by a turn into the slot
    BoardState b = mod();
    int H = b.h, W = b.w, t = kind_of(b, "t");
    fill_rows(b, 0, 2, {3, 4, 5});
    b.cell[(H - 1) * W + 3] = b.cell[(H - 1) * W + 5] = b.cell[(H - 3) * W + 3] = 3; // the bottom row open at 5 only, an overhang
    put(b, t, 1, 4, H - 2);
    bool turned_in = turn(b);
    int s0 = b.score;
    lock(b);
    int full = b.score - s0;
    bool shown = b.call_t > 0 && !b.call.empty() && b.call[0] == "T-SPIN";
    BoardState m = mod();
    fill_rows(m, 0, 2, {3, 4, 5});
    m.cell[(H - 1) * W + 3] = m.cell[(H - 1) * W + 5] = m.cell[(H - 3) * W + 3] = 3;
    put(m, t, 3, 4, H - 2);
    bool mini_in = turn(m);
    s0 = m.score;
    lock(m);
    int mini = m.score - s0;
    BoardState n = mod(); // the same slot dropped into without a turn: no T-spin
    fill_rows(n, 0, 2, {3, 4, 5});
    n.cell[(H - 1) * W + 3] = n.cell[(H - 1) * W + 5] = n.cell[(H - 6) * W + 8] = 3; // a lone cell: never a perfect clear
    put(n, t, 2, 4, H - 2);
    int plain = locked(n, t, 2, 4, H - 2);
    check(turned_in && full == 1200 && has(b.ev, "tspin") && shown && mini_in && mini == 200 && has(m.ev, "tspin_mini") && plain == 300 && b.tspins == 1,
          fmt("%s t-spin-scoring: a T turned into a slot with 3 corners filled clears 2 rows for %d (1200, callout %s); with its front corners open a mini single scores %d (200); the same rows without a turn %d (300)", T, full, b.call.empty() ? "none" : b.call[0].c_str(), mini, plain));
  }
  { // back-to-back-bonus
    BoardState b = mod();
    int I = kind_of(b, "i"), O = kind_of(b, "o");
    fill_rows(b, 0, 8, {0});
    b.cell[(b.h - 10) * b.w + 5] = 3;
    int d1 = locked(b, I, 1, -1, b.h - 3);
    settle(b);
    locked(b, O, 0, 7, 8);
    int d2 = locked(b, I, 1, -1, b.h - 3);
    bool ev2 = has(b.ev, "back_to_back"), said = b.call_t > 0 && !b.call.empty() && b.call[0] == "BACK-TO-BACK";
    BoardState c = mod();
    fill_rows(c, 0, 9, {0});
    c.cell[(c.h - 12) * c.w + 5] = 3;
    locked(c, I, 1, -1, c.h - 3), settle(c), locked(c, O, 0, 7, 8);
    c.cell[(c.h - 1) * c.w] = 3, locked(c, O, 0, 4, 8), settle(c), locked(c, O, 0, 1, 8); // a plain single between
    int d3 = locked(c, I, 1, -1, c.h - 3);
    check(d1 == 800 && d2 == 1200 && ev2 && said && d3 == 800 && !has(c.ev, "back_to_back") && b.b2bs == 1,
          fmt("%s back-to-back-bonus: four rows %d, four rows again %d (x1.5, event back_to_back, callout %s); with a single between, four rows %d (800)", T, d1, d2, said ? "BACK-TO-BACK" : "none", d3));
  }
  { // combo-chain-bonus
    BoardState b = mod();
    int O = kind_of(b, "o");
    fill_rows(b, 0, 4, {0});
    b.cell[(b.h - 8) * b.w + 5] = 3;
    std::vector<int> d;
    for (int x : {2, 5, 7}) b.cell[(b.h - 1) * b.w] = 3, d.push_back(locked(b, O, 0, x, 6)), settle(b);
    d.push_back(locked(b, O, 0, 2, 3));                      // nothing cleared: the chain ends
    b.cell[(b.h - 1) * b.w] = 3, d.push_back(locked(b, O, 0, 7, 3));
    check(d == std::vector<int>{100, 150, 200, 0, 100} && b.best_combo == 2, fmt("%s combo-chain-bonus: singles on three pieces in a row score %s(100 150 200: +50 a step), a piece that clears nothing ends it, the next single 100; best chain %d", T, list(d).c_str(), b.best_combo));
  }
  { // perfect-clear-bonus
    BoardState b = mod();
    fill_rows(b, 0, 1, {0, 1, 2, 3});
    int d = locked(b, kind_of(b, "i"), 0, 1, b.h - 1);
    bool said = std::count(b.call.begin(), b.call.end(), "PERFECT CLEAR") > 0, ev = has(b.ev, "perfect_clear");
    run(b, 30);
    check(d == 900 && ev && b.perfects == 1 && said && std::count(b.cell.begin(), b.cell.end(), 0) >= (int)b.cell.size() - 4,
          fmt("%s perfect-clear-bonus: a single that empties the well scores %d (900: 100 + 800), callout %d", T, d, said));
  }
  { // danger-warning
    BoardState b = mod();
    int O = kind_of(b, "o");
    for (int y = b.h - 17; y < b.h; y++) b.cell[y * b.w] = 3;
    locked(b, O, 0, 5, b.h - 1);
    bool on = b.danger == 1 && has(b.ev, "danger_on");
    run(b, 10);
    for (int y = 0; y < b.h - 15; y++) b.cell[y * b.w] = 0;
    b.ev.clear(), locked(b, O, 0, 7, b.h - 1);
    bool off = b.danger == 0 && has(b.ev, "danger_off");
    check(on && off, fmt("%s danger-warning: a stack 17 high turns danger on (flag %d, event danger_on: the well's frame turns red, the sound job binds it); down to 15 it goes off (%d)", T, on, off));
  }
  { // the record in play: title-menu, no-avatar, the key table, pause-menu, game-over, high-score-stats
    std::string store = user_file("tetris_modern_scores.json"), kept = read_text(store);
    bool existed = std::filesystem::exists(store);
    std::filesystem::remove(store);
    auto r0 = std::make_unique<screen_check::Run>();
    quiet(r0->g, r0->rng);
    r0->g.ready(), r0->g.ai = false, r0->g.load_record(Game::prepare(record("tetris")));
    int tf = 0;
    for (; tf < 300 && r0->g.state != "title"; tf++) step(r0->g, 1.0f / 60);
    bool title = r0->g.state == "title";
    r0->g.free_all();
    auto r = open(record("tetris"));
    Game& g = r->g;
    std::set<std::string> live;
    for (auto& a : Game::key_actions())
      if (!strncmp(a.action, "board_", 6) && a.live(g)) live.insert(a.action);
    BoardState* b = static_cast<BoardState*>(g.ui->mods["board"].get());
    bool screen = g.rec["ui"].value("screen", false) && b && g.state == "play";
    steps(g, 10);
    int p0 = b->pieces;
    press(g, SDL_SCANCODE_W);
    bool hard = b->pieces == p0 + 1;
    steps(g, 10);
    press(g, SDL_SCANCODE_LSHIFT);
    bool held = b->hold_kind >= 0;
    press(g, SDL_SCANCODE_R);
    bool paused = g.pause_on && g.rec.value("pause_items", json()) == json::array({"RESUME"});
    g.set_pause(false);
    b->score = 54321, b->over = true;
    steps(g, 3);
    bool over = !g.ui->panels.empty() && g.ui->panels.back().title == "GAME OVER";
    g.free_all();
    auto c = open(record("tetris"));
    BoardState* d = static_cast<BoardState*>(c->g.ui->mods["board"].get());
    bool best = d->top3.size() == 3 && d->top3[0].value("score", 0) == 54321 && Ui::value(c->g, "top") == 54321;
    c->g.free_all();
    std::filesystem::remove(store);
    if (existed) write_atomic(store, kept);
    std::set<std::string> want = {"board_left", "board_right", "board_soft", "board_hard", "board_turn_cw", "board_turn_ccw", "board_hold", "board_pause"};
    check(title, fmt("%s title-menu: the record opens at its title before play (%d frames)", T, tf));
    check(screen, fmt("%s no-avatar: screen mode, no body; the board is the whole game (%d)", T, screen));
    check(live == want && hard && held, fmt("%s keys: the live board rows are exactly A/D move, S soft, W hard, E/Q turn, Left Shift hold, R pause (%d of %d); W hard drops (%d), Left Shift holds (%d)", T, (int)live.size(), (int)want.size(), hard, held));
    check(paused, fmt("%s pause-menu: R pauses the run and the record's pause list is RESUME alone (%d)", T, paused));
    check(over, fmt("%s game-over: a finished run opens the GAME OVER results with PLAY AGAIN (%d)", T, over));
    check(best, fmt("%s high-score-stats: a run's 54,321 is kept in tetris_modern_scores.json and is TOP after a relaunch (%d)", T, best));
  }
  { // C2 stitch: the record's ui "art" screens, the 3D "blocks", every sound cue bound, the music by state (keys in gridboard.h, ui_kit.h)
    json rec = record("tetris");
    const json& art = rec["ui"]["art"];
    const int W = game_resolution.w, H = game_resolution.h;
    auto r = open(rec);
    Game& g = r->g;
    BoardState* b = static_cast<BoardState*>(g.ui->mods["board"].get());
    // the pictures: their "crop" (the playfield and panels) fitted to the view, the rest of the picture past the edges (no bars);
    // WELL holds 10 x 20 cells of 18 px or more within 3 percent of square, inside the view
    glm::vec4 pic = Ui::art_rect(g, "hud", "", W, H), well = Ui::art_rect(g, "hud", "WELL", W, H);
    float cw = well.z / b->w, ch = well.w / (b->h - b->hidden);
    bool fit = pic.x <= 0 && pic.y <= 0 && pic.x + pic.z >= W && pic.y + pic.w >= H && well.x > 0 && well.y > 0 && well.x + well.z < W && well.y + well.w < H &&
               cw >= 18 && fabsf(cw / ch - 1) < 0.03f;
    check(fit, fmt("%s screens: the HUD picture covers %dx%d (at %.0f,%.0f %.0fx%.0f, no bars); WELL %.0f,%.0f %.0fx%.0f holds 10 x 20 cells of %.2f x %.2f px", T, W, H, pic.x, pic.y, pic.z, pic.w, well.x, well.y, well.z, well.w, cw, ch));
    { // game feel: the hard drop's downward thud, the big clear's flash and shake, the lock's brighten, LEVEL's pulse; all gone within a second
      BoardState f;
      GridBoard::make(f, rec["grid_board"]);
      f.ev = {"hard_drop"}, GridBoard::feel(f);
      glm::vec2 thud = GridBoard::shake(f);
      f.ev = {"lock", "four_rows", "level_up"}, GridBoard::feel(f);
      bool big = f.fx_big > 0 && f.fx_lock > 0 && f.fx_level > 0 && GridBoard::shake(f) != glm::vec2(0);
      f.ev.clear();
      for (int i = 0; i < 60; i++) GridBoard::feel(f);
      check(thud.x == 0 && thud.y >= 2 && thud.y <= 3 && big && !f.fx_big && !f.fx_lock && !f.fx_level && GridBoard::shake(f) == glm::vec2(0),
            fmt("%s feel: a hard drop thuds %.0f px down; TETRIS flashes, shakes and brightens the lock, LEVEL pulses (%d); all over within 60 frames", T, thud.y, big));
    }
    // the HUD picture on a marked canvas: WELL, HOLD and NEXT stay unpainted (the 3D blocks show there), the frame round them is painted,
    // and SCORE's number area changes with the score
    std::vector<uint8_t> px(W * H * 4);
    auto paint = [&](double score) {
      for (size_t i = 0; i < px.size(); i += 4) px[i] = 255, px[i + 1] = 0, px[i + 2] = 255, px[i + 3] = 255; // magenta: not painted
      Ui::set(g, "score", score);
      UiCanvas cv{g, px.data(), W, H, glm::vec2(-1)};
      return Ui::art(cv, "hud");
    };
    auto at = [&](float x, float y) { const uint8_t* q = &px[((size_t)(H - 1 - (int)y) * W + (int)x) * 4]; return glm::ivec3(q[0], q[1], q[2]); };
    auto marked = [&](glm::vec4 a) { return at(a.x + a.z / 2, a.y + a.w / 2) == glm::ivec3(255, 0, 255); };
    bool drew = paint(0);
    glm::vec4 hold = Ui::art_rect(g, "hud", "HOLD", W, H), next = Ui::art_rect(g, "hud", "NEXT", W, H), num = Ui::art_rect(g, "hud", "#SCORE", W, H);
    bool holes = marked(well) && marked(hold) && marked(next) && !marked({well.x - 6, well.y, 2, 2}) && !marked({0, 0, 2, 2});
    std::vector<glm::ivec3> zero;
    for (int x = 0; x < (int)num.z; x++) zero.push_back(at(num.x + x, num.y + num.w / 2));
    paint(88888);
    int changed = 0;
    for (int x = 0; x < (int)num.z; x++) changed += at(num.x + x, num.y + num.w / 2) != zero[x];
    check(drew && holes && changed > 8, fmt("%s screens: the HUD picture leaves WELL, HOLD and NEXT to the 3D blocks (%d) and writes SCORE into its number area (%d pixels change for 88888)", T, holes, changed));
    // the 3D blocks: a TV frame shows a bottom-row block in the well in its piece's colour, the HUD picture round it, and the queue
    int O = kind_of(*b, "o"), I = kind_of(*b, "i");
    std::fill(b->cell.begin(), b->cell.end(), 0);
    for (int x = 0; x < 4; x++) b->cell[(b->h - 1) * b->w + x] = b->kinds[O].colour;
    b->hold_kind = I;
    static Target target = target_create(W, H);
    std::vector<uint8_t> tv(W * H * 4);
    tv_frame(g, target, tv, W, H);
    auto tv_at = [&](float x, float y) { const uint8_t* q = &tv[((size_t)(H - 1 - (int)y) * W + (int)x) * 4]; return glm::vec3(q[0], q[1], q[2]) / 255.0f; };
    glm::vec3 cell = tv_at(well.x + cw * 0.5f, well.y + well.w - ch * 0.5f), empty = tv_at(well.x + well.z - cw * 0.5f, well.y + well.w - ch * 0.5f);
    glm::vec3 held = tv_at(hold.x + hold.z / 2, hold.y + hold.w / 2), frame_px = tv_at(well.x - 6, well.y + well.w / 2);
    bool yellow = cell.r > 0.5f && cell.g > 0.4f && cell.b < cell.r * 0.7f; // the O sheet is yellow
    bool three_d = yellow && glm::length(empty) < 0.15f && glm::length(held) > 0.3f && glm::length(frame_px) > 0.2f;
    check(three_d, fmt("%s blocks: the stack, piece, ghost, HOLD and NEXT are the block model in 3D inside the art's boxes: an O cell reads (%.2f %.2f %.2f), an empty cell (%.2f %.2f %.2f), the held I (%.2f %.2f %.2f), the frame (%.2f %.2f %.2f)", T,
                         cell.r, cell.g, cell.b, empty.r, empty.g, empty.b, held.r, held.g, held.b, frame_px.r, frame_px.g, frame_px.b));
    std::string bands;
    bool band_ok = true;
    for (auto [lines, want] : std::initializer_list<std::pair<int, int>>{{0, 0}, {29, 0}, {30, 1}, {60, 2}, {90, 3}, {120, 4}, {300, 4}}) {
      b->lines = lines;
      band_ok &= GridBoard::band(*b) == want, bands += fmt("level %d band %d; ", GridBoard::level(*b), GridBoard::band(*b) + 1);
    }
    b->lines = 0;
    check(band_ok, fmt("%s textures: the level band by level 1-3, 4-6, 7-9, 10-12, 13+: %s", T, bands.c_str()));
    { // the level skins show on pure-colour sheets too (hard light reaches a 0 or 255 channel): band 1 against 5, and each against the next
      std::string says;
      bool skins = true;
      for (const char* piece : {"Z", "I"}) {
        std::vector<std::vector<uint8_t>> sk;
        for (int s = 0; s < 5; s++) sk.push_back(GridBoard::skin(rec["grid_board"]["blocks"], piece, s));
        auto mad = [&](int a, int c) { double d = 0; for (size_t p = 0; p < sk[a].size(); p++) d += p % 4 != 3 ? abs(sk[a][p] - sk[c][p]) : 0; return sk[a].empty() ? 0.0 : d / (sk[a].size() * 0.75); };
        says += fmt("%s: 1-5 %.1f, steps %.1f %.1f %.1f %.1f; ", piece, mad(0, 4), mad(0, 1), mad(1, 2), mad(2, 3), mad(3, 4));
        skins &= mad(0, 4) > 12;
        for (int s = 0; s < 4; s++) skins &= mad(s, s + 1) > 4;
      }
      check(skins, fmt("%s textures: each level band changes a pure-colour piece's sheet (mean pixel difference) %s", T, says.c_str()));
    }
    { // a callout ends on its timer; the end of a run stops the danger music before the game-over jingle
      BoardState cb;
      GridBoard::make(cb, rec["grid_board"]);
      int len = rec["grid_board"]["callouts"].value("frames", 90);
      cb.call = {"COMBO 2"}, cb.call_t = len;
      bool none[BK_N] = {};
      for (int f = 0; f < len; f++) GridBoard::frame(cb, none);
      auto e = std::make_unique<screen_check::Run>();
      quiet(e->g, e->rng);
      e->g.ready(), e->g.ai = false, e->g.load_record(Game::prepare(rec));
      for (int f = 0; f < 300 && e->g.state != "title"; f++) step(e->g, 1.0f / 60);
      e->g.menu_choose(0);
      for (int f = 0; f < 600 && (e->g.state != "play" || e->g.load_visible); f++) step(e->g, 1.0f / 60);
      BoardState* eb = e->g.ui && e->g.ui->mods.contains("board") ? static_cast<BoardState*>(e->g.ui->mods["board"].get()) : nullptr;
      std::string before, after;
      if (eb) {
        eb->danger = 1, step(e->g, 1.0f / 60), before = e->g.music_now();
        GridBoard::top_out(*eb), step(e->g, 1.0f / 60), after = e->g.music_now();
      }
      e->g.free_all();
      check(cb.call_t == 0 && eb && before == rec["music_by"].value("danger", "") && after.empty(),
            fmt("%s callouts and music: a callout is gone after its %d frames (%d left); danger music '%s', after the top-out '%s' (silence under the jingle)", T, len, cb.call_t, before.c_str(), after.c_str()));
    }
    BoardState flat;
    GridBoard::make(flat, kiln());
    check(!flat.spec.contains("blocks"), fmt("%s blocks: a board without \"blocks\" keeps the flat 2D drawing (Kilnfall's record)", T));
    // the menu and the results are the art pictures; their buttons are the items (keys, clicks, the auto-player)
    auto m = std::make_unique<screen_check::Run>();
    quiet(m->g, m->rng);
    m->g.ready(), m->g.ai = false, m->g.load_record(Game::prepare(rec));
    for (int f = 0; f < 300 && m->g.state != "title"; f++) step(m->g, 1.0f / 60);
    std::vector<glm::vec4> rows = hud_menu_rows(m->g, W, H);
    glm::vec4 play = Ui::approved_play_rect(m->g, W, H);
    std::string menu_music = m->g.music_now();
    bool clicked = play.z > 0 && rows.size() == 1 && rows[0] == play && !hud_click(m->g, {2, 2}, W, H, nullptr) &&
                   !hud_click(m->g, {play.x + play.z / 2, play.y - 1}, W, H, nullptr) && m->g.state == "title" &&
                   hud_click(m->g, {play.x + play.z / 2, play.y + play.w / 2}, W, H, nullptr);
    m->g.free_all();
    check(clicked, fmt("%s screens: the title is the approved menu picture; its one item is the PLAY hit box (%.0f,%.0f %.0fx%.0f), a click outside it does nothing and a click there starts the run", T, play.x, play.y, play.z, play.w));
    std::vector<std::string> heard;
    g.sfx = [&](const std::string& id) { if (std::string c = SoundFeedback::cue(g.rec, id); !c.empty()) heard.push_back(c); };
    std::string play_music = g.music_now();
    Ui::set(g, "danger", 1);
    std::string danger_music = g.music_now();
    Ui::set(g, "danger", 0);
    g.set_pause(true);
    std::string pause_music = g.music_now();
    g.set_pause(false);
    b->score = 999999, b->over = true;
    steps(g, 3);
    glm::vec4 again = Ui::art_rect(g, "game_over", "PLAY_AGAIN", W, H);
    bool results = !g.ui->panels.empty() && g.ui->panels.back().art == "game_over" && Ui::choice_at(g, {again.x + again.z / 2, again.y + again.w / 2}, W, H) == 0 &&
                   Ui::choice_at(g, {2, 2}, W, H) == -1 && Ui::value(g, "best") == 999999;
    check(results, fmt("%s screens: game over shows the results picture: FINAL and HIGH (%.0f) in their boxes, PLAY AGAIN its one button (%d)", T, Ui::value(g, "best"), results));
    Ui::click(g, {again.x + again.z / 2, again.y + again.w / 2}, W, H, 1);
    g.happened("board", "clear_2"), g.happened("board", "clear_3"), g.happened("board_combo", "3");
    auto heard_has = [&](const char* id) { return std::count(heard.begin(), heard.end(), id) > 0; };
    std::string list;
    for (auto& h : heard) list += h + " ";
    bool bound = heard_has("tetris_pause") && heard_has("tetris_resume") && heard_has("tetris_jingle_game_over") && heard_has("tetris_new_high_score") &&
                 heard_has("tetris_menu_select") && heard_has("tetris_ready_go") && heard_has("tetris_line_clear@2") && heard_has("tetris_line_clear@4") && heard_has("tetris_combo_tick@3");
    check(bound, fmt("%s sound: pause, resume, game over, a new best, PLAY AGAIN, the restart, a double and a triple (pitched up 2 and 4 semitones) and combo step 3 (3 up) play their cues: %s", T, list.c_str()));
    // every cue the record names is a sound with its file; all 26 of the plan's cues are named
    json sounds = read_json(res_path("res://assets/sounds/sounds.json"));
    std::set<std::string> named;
    auto name = [&](const json& v) { if (v.is_string() && !v.get<std::string>().empty()) named.insert(v.get<std::string>().substr(0, v.get<std::string>().find('@'))); };
    for (auto& [k, v] : rec["sound_feedback"]["remap"].items()) name(v);
    for (auto& [k, e] : rec["sound_feedback"]["events"].items()) for (auto& [d, v] : e.items()) name(v);
    name(rec["music"]);
    for (auto& [k, v] : rec["music_by"].items()) name(v);
    std::string missing;
    for (auto& id : named)
      if (!sounds.contains(id) || sounds[id].value("files", json::array()).empty() || !std::filesystem::exists(res_path(sounds[id]["files"][0].get<std::string>()))) missing += id + " ";
    check(named.size() == 26 && missing.empty(), fmt("%s sound: the record names %d cues (26 planned), each in sounds.json with its file (missing: %s)", T, (int)named.size(), missing.c_str()));
    check(menu_music == "tetris_bgm_menu" && play_music == "tetris_bgm_main" && danger_music == "tetris_bgm_danger" && pause_music.empty(),
          fmt("%s music-ambience: the record's \"music\" and \"music_by\": title %s, play %s, danger %s, paused '%s'", T, menu_music.c_str(), play_music.c_str(), danger_music.c_str(), pause_music.c_str()));
    BoardState rb = mod();
    for (int y = rb.hidden; y < rb.h - 1; y++) for (int x = 0; x < rb.w; x++) rb.cell[y * rb.w + x] = 1; // walled in: no turn or kick fits
    put(rb, kind_of(rb, "i"), 0, 1, rb.h - 1);
    rb.ev.clear();
    bool refused = !GridBoard::turn(rb) && has(rb.ev, "rotate_blocked");
    check(refused, fmt("%s sound: a refused turn says rotate_blocked (%d)", T, refused));
    g.free_all();
  }
  { // the auto-player uses every move the player has: slide, turn, hold, hard drop; and earns an achievement on the record
    std::string got;
    bool ok = true;
    for (uint32_t seed : {1u, 2u, 3u}) {
      BoardState b = mod({{"seed", (int)seed}});
      std::string why;
      int hard = 0, holds = 0, turns = 0;
      for (int f = 0; f < 6000 && !b.over; f++) {
        bool in[BK_N];
        bot_keys(b, in, &why);
        frame(b, in);
        hard += has(b.ev, "hard_drop"), holds += has(b.ev, "hold"), turns += has(b.ev, "rotate");
      }
      ok &= b.lines >= 10 && hard > 10 && holds > 0 && turns > 0 && b.refused == 0;
      got += fmt("seed %u: %d lines, %d hard drops, %d holds, %d turns, %d refused; ", seed, b.lines, hard, holds, turns, b.refused);
    }
    check(ok, fmt("%s auto-player: 6,000 frames a seed through the frame rules: %s", T, got.c_str()));
    int f = 0;
    bool earned = false;
    std::string said = bot_earns(record("tetris"), "/vars/lines", 1, "Plan: set the piece down", 240, f, earned, "grid_board_puzzle", "tetris_bot.png");
    check(earned && said.find("hard drop") != std::string::npos, fmt("%s: the auto-player clears a row on the record in %d s and says: \"%s\"", T, f / 60, said.c_str()));
  }
}
json pz_rec(int seed = 5) {
  json r = record("puyo puyo");
  r["grid_board"]["seed"] = seed;
  return r;
}
void pz_vs(BoardState& b, const json& s, int stage = 1, uint32_t seed = 5) {
  GridBoard::versus(b, s, stage, 0, seed);
  b.ready_t = b.rival->ready_t = 0;
}
int pz_kind(const BoardState& b, int a, int c) { return (int)(std::find(b.names.begin(), b.names.end(), "p" + std::to_string(a) + std::to_string(c)) - b.names.begin()); }
int& pz_cell(BoardState& b, int x, int y) { return b.cell[y * b.w + x]; }
void pz_settle(BoardState& b, std::vector<std::string>& seen, int most = 600) {
  for (int i = 0; i < most && !b.active && b.smother_t < 0; i++) GridBoard::frame(b, NONE), seen.insert(seen.end(), b.ev.begin(), b.ev.end());
}
void pz_chain_setup(BoardState& b) {
  std::fill(b.cell.begin(), b.cell.end(), 0);
  int y = b.h - 1;
  pz_cell(b, 0, y) = pz_cell(b, 1, y) = pz_cell(b, 2, y) = 1, pz_cell(b, 3, y) = 2, pz_cell(b, 0, y - 1) = pz_cell(b, 1, y - 1) = 2;
}
void pz_say(const std::string& s) { printf("      %s\n", s.c_str()); }
BoardState* pz_board(Game& g) { return g.ui && g.ui->mods.contains("board") ? static_cast<BoardState*>(g.ui->mods["board"].get()) : nullptr; }

void puyo_checks() {
  using namespace GridBoard;
  log_on = false;
  const json R = pz_rec(), S = R["grid_board"];
  std::string stats = user_file("puyo_puyo_stats.json"), stats_kept = read_text(stats);
  bool stats_had = std::filesystem::exists(stats);
  const json& P = S["pop"];
  {
    BoardState b;
    pz_vs(b, S);
    std::vector<int> rows;
    for (int f = 0; f < 1000 && b.pieces == 0; f++) {
      int y = b.py;
      frame(b, NONE);
      if (b.active && b.py != y) rows.push_back(b.frames);
    }
    bool even = rows.size() >= 3;
    for (size_t i = 1; i < rows.size(); i++) even &= rows[i] - rows[i - 1] == 36;
    check(gravity_frames(b) == 36 && even && b.pieces == 1, "puyo: pair falls and locks at its stage speed");
    pz_say(fmt("%d rows a row every 36 frames: %d, locked pieces %d", (int)rows.size(), even, b.pieces));
  }
  {
    BoardState b;
    pz_vs(b, S);
    std::vector<char> m;
    std::vector<int> c(b.w * b.h, 0), d = c, e = c;
    for (int x = 0; x < 4; x++) c[x] = 1;
    for (int y = 0; y < 4; y++) d[y * b.w] = 1, e[(y + 1) * b.w] = 1;
    int n0 = pop_marks(c, b.w, b.h, 4, b.hidden, 8, m, nullptr, nullptr), n1 = pop_marks(d, b.w, b.h, 4, b.hidden, 8, m, nullptr, nullptr), n2 = pop_marks(e, b.w, b.h, 4, b.hidden, 8, m, nullptr, nullptr);
    check(b.w == 6 && b.h - b.hidden == 12 && b.hidden == 1 && n0 == 0 && n1 == 0 && n2 == 4, "puyo: 6x12 well plus a hidden row that never pops");
    pz_say(fmt("well %d x %d + %d hidden; four in the hidden row pop %d, three below plus one hidden pop %d, four below pop %d", b.w, b.h - b.hidden, b.hidden, n0, n1, n2));
  }
  {
    auto r = open(R);
    Game& g = r->g;
    BoardState* b = pz_board(g);
    bool both = b && b->rival;
    const int W = game_resolution.w, H = game_resolution.h;
    if (both) std::fill(b->cell.begin(), b->cell.end(), 0), std::fill(b->rival->cell.begin(), b->rival->cell.end(), 0), pz_cell(*b, 0, b->h - 1) = 1, pz_cell(*b->rival, 0, b->rival->h - 1) = 3;
    static Target target = target_create(W, H);
    std::vector<uint8_t> px(W * H * 4, 0);
    if (both) b->active = b->rival->active = false;
    tv_frame(g, target, px, W, H);
    auto rgb = [&](glm::vec4 r) {
      glm::ivec3 sum(0);
      int n = 0;
      for (int y = (int)r.y + 2; y < (int)(r.y + r.w) - 2; y++)
        for (int x = (int)r.x + 2; x < (int)(r.x + r.z) - 2; x++, n++) { const uint8_t* q = &px[((size_t)(H - 1 - y) * W + x) * 4]; sum += glm::ivec3(q[0], q[1], q[2]); }
      return n ? sum / n : sum;
    };
    glm::ivec3 l(0), rr(0);
    if (both) l = rgb(pp_cell(*b, pp_box(g, "WELL", W, H), 0, b->h - 1)), rr = rgb(pp_cell(*b->rival, pp_box(g, "WELL_2", W, H), 0, b->rival->h - 1));
    bool shown = both && l.r > l.g + 30 && l.r > l.b + 30 && rr.g > rr.r + 20 && rr.g > rr.b + 20;
    check(shown && g.rec["ui"].value("screen", false), "puyo: both wells on one fixed screen");
    pz_say(fmt("left well bottom-left blob (%d %d %d) red, right well bottom-left blob (%d %d %d) green, on one %dx%d screen through the 3D blob model", l.r, l.g, l.b, rr.r, rr.g, rr.b, W, H));
    if (both) b->active = b->rival->active = true;
    steps(g, 80);
    int x0 = b ? b->px : -1;
    press(g, SDL_SCANCODE_D);
    bool moved = b && b->px == x0 + 1;
    check(g.state == "play" && g.rec["ui"].value("screen", false) && moved, "puyo: no body, only the pair is steered");
    pz_say(fmt("screen mode, D slides the pair from column %d to %d", x0 + 1, b ? b->px + 1 : 0));
    g.free_all();
  }
  {
    BoardState a, c;
    pz_vs(a, S, 1), pz_vs(c, S, 5);
    bool ok = a.kinds.size() == 16 && c.kinds.size() == 25;
    for (auto& k : a.kinds) ok &= k.cols.size() == 2 && k.cols[0] >= 1 && k.cols[0] <= 4 && k.cols[1] >= 1 && k.cols[1] <= 4 && k.cells.size() == 2;
    check(ok && a.ncol == 4 && c.ncol == 5, "puyo: pairs use 4 colours then 5");
    pz_say(fmt("stage 1: %d pair kinds of %d colours; stage 5: %d of %d", (int)a.kinds.size(), a.ncol, (int)c.kinds.size(), c.ncol));
    bool top = a.px == 2 && a.py == a.hidden && a.cur.ori == 0 && a.cur.cells[1] == glm::ivec2(0, -1);
    check(top, "puyo: spawn at column 3 pivot row 12, partner row 13");
  }
  {
    BoardState b;
    pz_vs(b, S);
    bool in[BK_N] = {};
    in[BK_RIGHT] = true;
    std::vector<int> at_f;
    int f0 = b.frames + 1;
    for (int i = 0; i < 20; i++) {
      int x = b.px;
      frame(b, in);
      if (b.px != x) at_f.push_back(b.frames - f0);
    }
    BoardState c;
    pz_vs(c, S);
    tap(c, BK_LEFT);
    check(at_f == std::vector<int>{0, 12, 15} && c.px == 1, "puyo: A/D slide, hold repeats after 12f then every 3f");
    pz_say(fmt("D held moves on frames %s(0 12 15, then the wall); A moves at once to column %d", list(at_f).c_str(), c.px + 1));
  }
  {
    BoardState b;
    pz_vs(b, S);
    std::vector<std::string> seen;
    int x = b.px, y = b.py;
    tap(b, BK_CW, &seen);
    bool cw = b.cur.ori == 1 && b.cur.cells[1] == glm::ivec2(1, 0);
    tap(b, BK_CCW, &seen), tap(b, BK_CCW, &seen);
    bool ccw = b.cur.ori == 3 && b.cur.cells[1] == glm::ivec2(-1, 0);
    for (int i = 0; i < 5; i++) tap(b, BK_CW, &seen);
    check(cw && ccw && b.cur.ori == 0 && b.px == x && b.py == y && has(seen, "rotate") && has(seen, "rotate_ccw"), "puyo: Q and E turn around the pivot");
  }
  {
    BoardState b;
    pz_vs(b, S);
    std::vector<std::string> seen;
    bool in[BK_N] = {};
    in[BK_SOFT] = true;
    int y0 = b.py;
    collect(b, 20, in, seen);
    int rows = b.py - y0, pts = b.score;
    BoardState h;
    pz_vs(h, S);
    int hy = h.py, p0 = h.pieces;
    tap(h, BK_HARD);
    check(rows == 10 && pts == 10 && has(seen, "soft_step") && h.py == hy && h.pieces == p0 && !S.value("hard_drop", true), "puyo: S adds 1 point a row, no hard drop");
    pz_say(fmt("S held 20 frames: %d rows (2f a row), %d points; the hard-drop key leaves the pair at row %d", rows, pts, h.py));
  }
  {
    std::vector<int> g;
    for (int s = 1; s <= 7; s++) { BoardState b; pz_vs(b, S, s); g.push_back(gravity_frames(b)); }
    BoardState b;
    pz_vs(b, S, 1);
    b.frames = 900;
    int later = gravity_frames(b);
    b.frames = 900 * 40;
    int floor1 = gravity_frames(b);
    check(g == std::vector<int>{36, 32, 28, 34, 24, 30, 20} && later == 35 && floor1 == 30, "puyo: fall frames per stage fall 36 to 20 and rise within a bout");
    pz_say(fmt("stages 1-7: %s; stage 1 after 15 s %d, floor %d", list(g).c_str(), later, floor1));
  }
  {
    BoardState b;
    pz_vs(b, S);
    int q0 = b.queue[0];
    size_t n = b.queue.size();
    bool in[BK_N] = {};
    in[BK_SOFT] = true;
    for (int i = 0; i < 400 && b.pieces == 0; i++) frame(b, in);
    std::vector<std::string> seen;
    pz_settle(b, seen);
    int fx = b.fx_next;
    for (int i = 0; i < 6; i++) feel(b);
    check(n == 2 && b.cur.kind == q0 && fx == 6 && b.fx_next == 0, "puyo: next two pairs shown, shift 6f");
  }
  {
    BoardState b;
    pz_vs(b, S);
    put(b, pz_kind(b, 1, 2), 0, 2, b.h - 1);
    int plain = 0;
    for (; plain < 100 && b.pieces == 0; plain++) frame(b, NONE);
    BoardState c;
    pz_vs(c, S);
    put(c, pz_kind(c, 1, 2), 0, 2, c.h - 1);
    int ext = 0;
    bool in[BK_N] = {};
    for (; ext < 200 && c.pieces == 0; ext++) {
      std::fill(in, in + BK_N, false);
      if (ext % 8 == 7) in[ext % 16 == 7 ? BK_LEFT : BK_RIGHT] = true;
      frame(c, in);
    }
    check(plain == 12 && c.resets == 3 && ext > 30 && ext <= 48, "puyo: 12f lock delay, 3 resets");
    pz_say(fmt("a landed pair locks after %d frames; sliding every 8 frames resets it %d times and it locks at frame %d", plain, c.resets, ext));
  }
  {
    BoardState b;
    pz_vs(b, S);
    put(b, pz_kind(b, 1, 2), 0, 5, b.hidden + 3);
    bool wall = turn(b, 1) && b.px == 4 && b.cur.ori == 1;
    BoardState c;
    pz_vs(c, S);
    put(c, pz_kind(c, 1, 2), 1, 2, c.h - 1);
    bool floor1 = turn(c, 1) && c.cur.ori == 2 && c.py == c.h - 2;
    check(wall && floor1, "puyo: wall and floor kick on blocked turn");
  }
  {
    auto boxed = [&](BoardState& b) {
      pz_vs(b, S);
      for (int y = 4; y < b.h; y++) pz_cell(b, 1, y) = pz_cell(b, 3, y) = 8;
      put(b, pz_kind(b, 1, 2), 0, 2, 6);
    };
    BoardState b, c;
    boxed(b), boxed(c);
    bool first = !turn(b, 1);
    bool flip = turn(b, 1) && b.cur.ori == 2 && b.px == 2 && has(b.ev, "quick_turn");
    bool late1 = !turn(c, 1);
    for (int i = 0; i < 13; i++) frame(c, NONE);
    bool late2 = !turn(c, 1) && c.cur.ori == 0;
    check(first && flip && late1 && late2, "puyo: double tap within 12f flips a boxed pair");
  }
  {
    BoardState b;
    pz_vs(b, S);
    std::fill(b.cell.begin(), b.cell.end(), 0);
    for (int y = b.h - 3; y < b.h; y++) pz_cell(b, 0, y) = 8;
    put(b, pz_kind(b, 1, 2), 1, 0, b.h - 4);
    lock(b);
    std::vector<std::string> seen;
    pz_settle(b, seen);
    check(pz_cell(b, 0, b.h - 4) == 1 && pz_cell(b, 1, b.h - 1) == 2 && pz_cell(b, 1, b.h - 4) == 0 && has(seen, "land"), "puyo: loose blob falls on its own");
  }
  {
    std::vector<char> m;
    std::vector<int> c(6 * 13, 0), d = c, e = c, f = c;
    for (auto [x, y] : std::initializer_list<std::pair<int, int>>{{0, 12}, {1, 12}, {2, 12}, {2, 11}}) c[y * 6 + x] = 1;
    for (int x = 0; x < 3; x++) d[12 * 6 + x] = 1;
    for (int i = 0; i < 4; i++) e[(12 - i) * 6 + i] = 1;
    f = c, f[12 * 6 + 3] = 8, f[11 * 6 + 3] = 8, f[10 * 6 + 3] = 8;
    int n4 = pop_marks(c, 6, 13, 4, 1, 8, m, nullptr, nullptr), n3 = pop_marks(d, 6, 13, 4, 1, 8, m, nullptr, nullptr), nd = pop_marks(e, 6, 13, 4, 1, 8, m, nullptr, nullptr);
    pop_marks(f, 6, 13, 4, 1, 8, m, nullptr, nullptr);
    int grey = (int)std::count(m.begin(), m.end(), 2);
    check(n4 == 4 && n3 == 0 && nd == 0 && grey == 2, "puyo: 4 touching pop, 3 do not, row 13 never pops");
    pz_say(fmt("four joined pop %d, three %d, four on a diagonal %d; garbage next to the group cleared with it: %d of 3", n4, n3, nd, grey));
  }
  {
    BoardState b;
    pz_vs(b, S);
    pz_chain_setup(b);
    b.cur = b.kinds[pz_kind(b, 1, 2)], b.px = 2, b.py = b.hidden, b.cur.ori = 0, b.cur.cells = b.cur.orient[0];
    bool in[BK_N] = {};
    in[BK_SOFT] = true;
    for (int i = 0; i < 100 && b.pieces == 0; i++) frame(b, in);
    int soft = b.score;
    std::vector<std::string> seen;
    std::vector<int> pops;
    std::vector<std::string> call1, call2;
    int voices = 0;
    for (int i = 0; i < 600 && !b.active; i++) {
      frame(b, NONE);
      for (auto& e : b.ev) {
        if (e == "chain") pops.push_back(b.frames), (b.chain == 1 ? call1 : call2) = b.call;
        voices += e == "voice";
      }
      seen.insert(seen.end(), b.ev.begin(), b.ev.end());
    }
    bool cascade = b.best_chain == 2 && pops.size() == 2 && pops[1] - pops[0] >= 24;
    check(cascade, "puyo: gravity then next group pops with 24f step gap");
    pz_say(fmt("chain steps at frames %s(gap %d)", list(pops).c_str(), pops.size() == 2 ? pops[1] - pops[0] : 0));
    int ex = pop_points(P, 1, {4}, 1, 4) + pop_points(P, 2, {4}, 1, 4) + pop_points(P, 3, {5}, 1, 5);
    check(ex == 1260 && b.score - soft == 360, "puyo: 3-chain example scores 1260");
    pz_say(fmt("worked example %d (40 + 320 + 900); the live 2-chain scored %d", ex, b.score - soft));
    check(soft == 10 && b.score == 370, "puyo: score adds pop and soft-drop points");
    pz_say(fmt("10 soft-drop rows %d points, then the 2-chain: score %d (10 + 40 + 320)", soft, b.score));
    int carry = 0, g1 = garbage_of(40, 70, carry), g2 = garbage_of(320, 70, carry), g3 = garbage_of(900, 70, carry);
    BoardState t;
    pz_vs(t, S);
    int r0 = garbage_rate(t);
    t.frames = 96 * 60;
    int r1 = garbage_rate(t);
    t.frames = 112 * 60;
    int r2 = garbage_rate(t);
    check(g1 == 0 && g2 == 5 && g3 == 13 && carry == 0 && b.rival->tray == 5 && r0 == 70 && r1 == 52 && r2 == 39, "puyo: chain sends floor(points/70) with carry");
    pz_say(fmt("example: %d %d %d = %d, carry %d; the live chain with its soft-drop points sent %d; margin time rate 70, %d at 96 s, %d at 112 s", g1, g2, g3, g1 + g2 + g3, carry, b.rival->tray, r1, r2));
    bool callout = call1 == std::vector<std::string>{"1 CHAIN"} && call2 == std::vector<std::string>{"2 CHAIN", "Fyre"} && voices == 1;
    BoardState o;
    pz_vs(o, S);
    pz_chain_setup(*o.rival);
    BoardState& rv = *o.rival;
    rv.cur = rv.kinds[pz_kind(rv, 1, 2)], rv.px = 2, rv.py = rv.h - 2, rv.cur.ori = 0, rv.cur.cells = rv.cur.orient[0];
    lock(rv);
    std::vector<std::string> rs;
    pz_settle(rv, rs);
    check(callout && rv.call.size() == 2 && rv.call[1] == "Fan Dance", "puyo: spell text and voice for steps 2-7");
    pz_say(fmt("player: '%s' then '%s'; voice lines %d (step 1 silent); opponent step 2: '%s'", lines_of(call1).c_str(), lines_of(call2).c_str(), voices, lines_of(rv.call).c_str()));
    bool wiped = b.allclear && b.perfects == 1 && has(seen, "perfect_clear");
    pz_cell(b, 0, b.h - 1) = pz_cell(b, 1, b.h - 1) = 3, pz_cell(b, 5, b.h - 1) = 8;
    put(b, pz_kind(b, 3, 3), 0, 2, b.h - 1);
    int before = b.rival->tray;
    lock(b);
    pz_settle(b, seen);
    check(wiped && b.rival->tray - before == 30 && !b.allclear, "puyo: all clear adds 30 garbage to next chain");
    pz_say(fmt("all clear %d, the next 1-chain sends %d", wiped, b.rival->tray - before));
  }
  {
    BoardState b;
    pz_vs(b, S);
    b.score = 360;
    int f = 0, mid = 0;
    for (; f < 60 && b.shown != 360; f++) {
      feel(b);
      if (f == 0) mid = b.shown;
    }
    check(f <= 30 && mid > 0 && mid < 360, "puyo: counter counts up and shows under the well");
    pz_say(fmt("360 points count up in %d frames (first frame shows %d)", f, mid));
  }
  {
    std::string store = user_file("puyo_puyo_stats.json");
    std::filesystem::remove(store);
    auto r = open(R);
    Game& g = r->g;
    BoardState* b = pz_board(g);
    b->score = 4321;
    GridBoard::top_out(*b);
    steps(g, 100);
    bool panel = !g.ui->panels.empty() && g.ui->panels.back().title == "YOU LOSE" && g.ui->panels.back().items.size() == 2 && g.ui->panels.back().items[0].text == "PLAY AGAIN" &&
                 g.ui->panels.back().items[1].text == "MENU" && g.ui->panels.back().text.find("FINAL SCORE 4321") != std::string::npos && g.ui->panels.back().text.find("HIGH SCORE 4321") != std::string::npos;
    std::string ended_music = g.music_now();
    g.free_all();
    auto c = open(R);
    bool kept_best = Ui::value(c->g, "top") == 4321;
    c->g.free_all();
    check(kept_best, "puyo: best score kept across runs");
    check(panel, "puyo: result screen shows final, best, PLAY AGAIN, MENU");
    pz_say(fmt("music after the bout ended: '%s'", ended_music.c_str()));
    auto m = std::make_unique<screen_check::Run>();
    quiet(m->g, m->rng);
    m->g.ready(), m->g.ai = false, m->g.load_record(Game::prepare(R));
    for (int f = 0; f < 300 && m->g.state != "title"; f++) step(m->g, 1.0f / 60);
    bool title = m->g.state == "title" && m->g.menu_items() == std::vector<std::string>{"PLAY"} && m->g.hud.find("puyo puyo") != std::string::npos;
    std::string menu_music = m->g.music_now();
    m->g.menu_choose(0);
    for (int f = 0; f < 10; f++) step(m->g, 1.0f / 60);
    std::string play_music = m->g.music_now();
    m->g.free_all();
    check(title, "puyo: title shows puyo puyo and PLAY");
    pz_say(fmt("title text '%s'", m->g.hud.c_str()));
    check(menu_music == R["music_by"].value("title", "") && play_music == R["music_by"].value("stage_1", "") && play_music.find('@') != std::string::npos && ended_music.empty(), "puyo: menu tune, one tune per opponent, stops at bout end");
    pz_say(fmt("title '%s', stage 1 '%s', after the bout '%s'", menu_music.c_str(), play_music.c_str(), ended_music.c_str()));
  }
  {
    BoardState b;
    pz_vs(b, S);
    std::fill(b.cell.begin(), b.cell.end(), 0);
    b.tray = 8;
    pz_chain_setup(b);
    put(b, pz_kind(b, 1, 2), 0, 2, b.h - 2);
    lock(b);
    std::vector<std::string> seen;
    pz_settle(b, seen);
    BoardState c;
    pz_vs(c, S);
    c.tray = 2;
    pz_chain_setup(c);
    put(c, pz_kind(c, 1, 2), 0, 2, c.h - 2);
    lock(c);
    pz_settle(c, seen);
    BoardState f;
    pz_vs(f, S);
    f.tray = 12, f.carry = 70 * 12;
    pz_chain_setup(f);
    put(f, pz_kind(f, 1, 2), 0, 2, f.h - 2);
    lock(f);
    pz_settle(f, seen);
    check(b.tray == 3 && b.rival->tray == 0 && c.tray == 0 && c.rival->tray == 3 && has(seen, "garbage_offset") && f.full_blocks == 1, "puyo: own chain cancels tray before sending");
    pz_say(fmt("tray 8 and a chain of 5: tray %d, sent %d; tray 2: tray %d, sent %d; a tray of 12 cancelled to 0 counts FULL BLOCK %d", b.tray, b.rival->tray, c.tray, c.rival->tray, f.full_blocks));
  }
  {
    bool p1 = false, p2 = false;
    std::vector<int> a = tray_icons(P, 37, &p1), z = tray_icons(P, 4000, &p2);
    BoardState b;
    pz_vs(b, S);
    std::fill(b.cell.begin(), b.cell.end(), 0);
    b.tray = 40;
    put(b, pz_kind(b, 1, 2), 0, 0, b.h - 1);
    lock(b);
    std::vector<std::string> seen;
    pz_settle(b, seen);
    int grey = (int)std::count(b.cell.begin(), b.cell.end(), 8);
    BoardState c;
    pz_vs(c, S);
    std::fill(c.cell.begin(), c.cell.end(), 0);
    c.tray = 3;
    put(c, pz_kind(c, 1, 2), 0, 0, c.h - 1);
    lock(c);
    pz_settle(c, seen);
    std::set<int> cols;
    for (int i = 0; i < (int)c.cell.size(); i++)
      if (c.cell[i] == 8) cols.insert(i % c.w);
    check(a == std::vector<int>{2, 1, 0} && !p1 && z.size() == 6 && z[0] == 5 && p2 && grey == 30 && b.tray == 10 && cols.size() == 3 && has(seen, "garbage_warn") && has(seen, "garbage_land"),
          "puyo: tray icons 1/6/30/180/360/720, max 6, largest first");
    pz_say(fmt("37 shows %s(rock large small), 4000 shows %d icons with +%d; a tray of 40 drops %d (cap 30) and keeps %d; 3 land in %d columns", list(a).c_str(), (int)z.size(), p2, grey, b.tray, (int)cols.size()));
  }
  {
    auto r = open(R);
    Game& g = r->g;
    BoardState* b = pz_board(g);
    keys()[SDL_SCANCODE_A] = 1;
    steps(g, 900);
    keys()[SDL_SCANCODE_A] = 0;
    int rp = b->rival->pieces;
    bool ok = rp >= 3 && b->px == 0 && !b->rival->ai.empty();
    g.free_all();
    check(ok, "puyo: second well AI-driven, no key input");
    pz_say(fmt("while A was held, the opponent placed %d pairs by its own logic", rp));
  }
  {
    BoardState b;
    pz_vs(b, S);
    std::fill(b.cell.begin(), b.cell.end(), 0);
    int moves = (int)pair_moves(b).size();
    pz_chain_setup(b);
    b.cur = b.kinds[pz_kind(b, 1, 2)], b.cur.ori = 0, b.cur.cells = b.cur.orient[0], b.px = 2, b.py = b.hidden, b.goal_x = NO_PLAN;
    b.ai = {{"delay", 0}, {"moves", 60}, {"target", 2}};
    pair_ai(b, nullptr);
    int fire = b.plan_chain;
    b.goal_x = NO_PLAN, b.ai["target"] = 3;
    pair_ai(b, nullptr);
    int hold = b.plan_chain;
    check(moves == 22 && fire == 2 && hold == 0, "puyo: AI searches 22 placements and fires at its target chain");
    pz_say(fmt("%d placements on an empty well; target 2 picks the 2-chain (%d), target 3 keeps building (%d)", moves, fire, hold));
  }
  {
    const json& lad = S["ladder"];
    std::string names;
    bool boss_last = lad.size() == 7 && lad[6].value("boss", false);
    for (size_t i = 0; i < lad.size(); i++) names += lad[i].value("name", "") + " ", boss_last &= i == 6 || !lad[i].value("boss", false);
    int used = 0, cleared = ladder_run(S, 3, json{{"delay", 100000}}, 7, 0, &used, false);
    check(boss_last && names == "Suketoudaro Harpie Rulua Drako Schezu Witsh Satam " && cleared == 0, "puyo: 7 stages in order, boss last, loss ends run");
    pz_say(fmt("%s; a player that never moves clears %d stages and the run ends", names.c_str(), cleared));
  }
  {
    BoardState b;
    pz_vs(b, S);
    std::fill(b.cell.begin(), b.cell.end(), 0);
    for (int y = b.hidden; y < b.h; y++) pz_cell(b, 2, y) = 3 + y % 2;
    put(b, pz_kind(b, 1, 2), 0, 0, b.h - 1);
    lock(b);
    int f = 0;
    for (; f < 300 && !b.result; f++) bout(b, nullptr, false, nullptr);
    check(b.result == -1 && b.smother_t >= 0, "puyo: column 3 row 12 filled after settle loses");
  }
  {
    BoardState b;
    pz_vs(b, S);
    std::fill(b.cell.begin(), b.cell.end(), 0);
    for (int y = b.h - 10; y < b.h; y++) pz_cell(b, 0, y) = 1 + y % 2;
    std::vector<std::string> seen;
    put(b, pz_kind(b, 1, 2), 0, 4, b.h - 1), lock(b), pz_settle(b, seen);
    bool on = b.danger == 1 && has(seen, "danger_on");
    for (int y = 0; y < b.h; y++) pz_cell(b, 0, y) = 0;
    put(b, pz_kind(b, 1, 2), 0, 4, b.h - 3), lock(b), pz_settle(b, seen);
    bool off = b.danger == 0 && has(seen, "danger_off");
    for (int y = b.h - 11; y < b.h; y++) pz_cell(b, 2, y) = 3 + y % 2;
    put(b, pz_kind(b, 1, 2), 0, 5, b.h - 1), lock(b), pz_settle(b, seen);
    bool col = b.danger == 1;
    check(on && off && col, "puyo: danger at row 10 or column 3 row 11");
  }
  {
    auto r = open(R);
    Game& g = r->g;
    steps(g, 80);
    press(g, SDL_SCANCODE_1);
    bool paused = g.pause_on && g.rec.value("pause_items", json()) == json::array({"RESUME"}) && g.music_now().empty();
    press(g, SDL_SCANCODE_1);
    bool resumed = !g.pause_on;
    press(g, SDL_SCANCODE_1);
    bool again = g.pause_on;
    press(g, SDL_SCANCODE_1);
    check(paused, "puyo: key 1 pauses, RESUME only, music silent");
    check(paused && resumed && again && !g.pause_on, "puyo: key 1 toggles pause from the record's key table");
    pz_say(fmt("1 pauses %d, 1 resumes %d, 1 pauses again %d, 1 resumes %d", paused, resumed, again, !g.pause_on));
    BoardState* b = pz_board(g);
    GridBoard::top_out(*b->rival);
    int f = 0;
    for (; f < 400 && Ui::value(g, "stage") < 2; f++) step(g, 1.0f / 60);
    BoardState* n = pz_board(g);
    bool reveal = n && n->stage == 2 && n->reveal_t > 0;
    for (int k = 0; k < 400 && n && (n->reveal_t > 0 || n->ready_t > 0); k++) step(g, 1.0f / 60);
    std::string music2 = g.music_now();
    bool won = reveal && n->active && music2 == R["music_by"].value("stage_2", "?");
    check(won, "puyo: bout won advances to next stage after reveal");
    pz_say(fmt("stage 2 after %d frames, reveal %d, then play with '%s'", f, reveal, music2.c_str()));
    std::vector<int> grav;
    bool cont_ok = true;
    for (int i = 0; i < 4; i++) {
      BoardState* c = pz_board(g);
      c->score = 500;
      GridBoard::top_out(*c);
      for (int k = 0; k < 600 && g.ui->panels.empty(); k++) step(g, 1.0f / 60);
      if (g.ui->panels.empty()) { cont_ok = false; break; }
      g.ui->panels.back().pick(g, 0);
      BoardState* d = pz_board(g);
      cont_ok &= d->stage == 2 && d->score == 0 && Ui::value(g, "score") == 0;
      grav.push_back(gravity_frames(*d));
    }
    BoardState* e = pz_board(g);
    GridBoard::top_out(*e->rival);
    for (int k = 0; k < 600 && Ui::value(g, "stage") < 3; k++) step(g, 1.0f / 60);
    int g3 = pz_board(g) ? gravity_frames(*pz_board(g)) : 0;
    double eased = Ui::value(g, "eased");
    g.free_all();
    check(cont_ok && grav == std::vector<int>{35, 38, 42, 42} && g3 == 28 && eased == 0,
          "puyo: bout lost opens result, PLAY AGAIN continues at that stage with score 0, EASED slows its fall 10 % per continue to 3, clears on a win");
    pz_say(fmt("stage 2 fall after continues 1-4: %s(35 38 42 42); stage 3 after a win %d, eased %.0f", list(grav).c_str(), g3, eased));
  }
  {
    int used = 0, n = ladder_run(S, 11, S["new_player"], 3, 0, &used, true);
    check(n == 3, "puyo: weak auto-player (delay 30f, 3 moves a second, chain 1-2, misdrop 10 %) clears stages 1-3");
  }
  {
    BoardState a, c;
    GridBoard::versus(a, S, 1, 0, 5), GridBoard::versus(c, S, 2, 0, 5);
    bool on = hint_on(a) && !hint_on(c);
    a.ready_t = 0;
    check(on && !hint_on(a) && R["key_lines"][0] == "A D MOVE  S DROP  Q E TURN  1 PAUSE", "puyo: control hint shows in READY/GO of stage 1 and in the pause panel");
  }
  {
    std::filesystem::remove(user_file("puyo_puyo_stats.json"));
    auto r = open(R);
    Game& g = r->g;
    g.set_ai(true);
    int f = 0, stage = 1;
    std::string plan;
    for (; f < 60 * 60 * 120 && (g.ui->panels.empty() || g.ui->panels.back().title != "LADDER COMPLETE"); f++) {
      step(g, 1.0f / 60);
      if ((int)Ui::value(g, "stage") != stage) stage = (int)Ui::value(g, "stage"), printf("      stage %d at %.0f s, score %.0f, continues %.0f\n", stage, f / 60.0, Ui::value(g, "score"), Ui::value(g, "continues"));
      if (plan.empty() && g.plan().find("chain") != std::string::npos) plan = g.plan();
    }
    bool done = !g.ui->panels.empty() && g.ui->panels.back().title == "LADDER COMPLETE";
    double cont = Ui::value(g, "continues"), ladder = Ui::value(g, "ladder_done");
    std::string text = done ? g.ui->panels.back().text : "";
    g.free_all();
    std::filesystem::remove(user_file("puyo_puyo_stats.json"));
    check(done && ladder == 1, "puyo: auto-player clears all 7 stages and opens LADDER COMPLETE");
    pz_say(fmt("%.0f s of play, continues %.0f; result '%s'; plan seen: \"%s\"", f / 60.0, cont, lines_of({text}).c_str(), plan.c_str()));
    auto a = open(R);
    BoardState* b = pz_board(a->g);
    b->pops = 1, b->best_chain = 5, b->perfects = 1, b->full_blocks = 1;
    steps(a->g, 1);
    bool vars = Ui::value(a->g, "pops") == 1 && Ui::value(a->g, "chain") == 5 && Ui::value(a->g, "allclears") == 1 && Ui::value(a->g, "full_blocks") == 1;
    a->g.free_all();
    std::set<std::string> ats;
    for (auto& e : R["achievements"]) ats.insert(e.value("at", "") + ":" + std::to_string(e.value("n", 0)));
    bool list_ok = R["achievements"].size() == 6 && ats == std::set<std::string>{"/vars/pops:1", "/vars/chain:3", "/vars/chain:5", "/vars/allclears:1", "/vars/full_blocks:1", "/vars/ladder_done:1"};
    int fe = 0;
    bool earned = false;
    std::string said = bot_earns(R, "/vars/chain", 3, "Plan: set the pair", 240, fe, earned);
    check(list_ok && vars && done && ladder == 1 && earned, "puyo: six achievements fire on their stats");
    pz_say(fmt("six entries %d; the stats reach their vars %d; LADDER DONE %d; the auto-player earns TRIPLE in %d s: \"%s\"", list_ok, vars, ladder == 1, fe / 60, said.c_str()));
  }
  {
    json snd = json::parse(read_text(res_path("res://assets/sounds/sounds.json")), nullptr, false);
    std::set<std::string> ids;
    auto add = [&](const json& v) { if (v.is_string() && !v.get<std::string>().empty()) ids.insert(v.get<std::string>().substr(0, v.get<std::string>().find_first_of("@#"))); };
    for (auto& [k, v] : R["sound_feedback"]["events"].items())
      for (auto& [e, c] : v.items()) add(c);
    for (auto& [k, v] : R["sound_feedback"]["remap"].items()) add(v);
    for (auto& [k, v] : R["music_by"].items()) add(v);
    add(R["music"]);
    std::string missing;
    for (auto& id : ids) {
      bool ok = snd.is_object() && snd.contains(id) && !snd[id]["files"].empty();
      for (auto& f : ok ? snd[id]["files"] : json::array()) ok &= std::filesystem::exists(res_path(f.get<std::string>()));
      if (!ok) missing += id + " ";
    }
    check(missing.empty() && ids.size() >= 22, "puyo: every sound cue the record names resolves to a file");
    pz_say(fmt("%d cues checked; missing: '%s'", (int)ids.size(), missing.c_str()));
  }
  {
    json bx = json::parse(read_text(res_path(R["ui"]["art"].value("boxes", ""))), nullptr, false);
    int IW = bx.value("image", json::array({0, 0}))[0], IH = bx.value("image", json::array({0, 0}))[1], boxes = 0;
    std::string out;
    auto in_img = [&](const std::string& n, const json& r) { boxes++; if (r[0].get<int>() < 0 || r[1].get<int>() < 0 || r[0].get<int>() + r[2].get<int>() > IW || r[1].get<int>() + r[3].get<int>() > IH) out += n + " "; };
    for (auto& [scr, v] : bx.items())
      if (scr != "image" && v.is_object())
        for (auto& [n, r] : v.items())
          if (r.is_array()) in_img(scr + "." + n, r);
          else if (r.is_object()) for (auto& [m, q] : r.items()) in_img(scr + "." + n + "." + m, q);
    auto r = open(R);
    Game& g = r->g;
    BoardState* b = pz_board(g);
    const int W = game_resolution.w, H = game_resolution.h;
    bool fit = b != nullptr;
    float cs = 0;
    for (const char* wn : {"WELL", "WELL_2"}) {
      glm::vec4 wl = pp_box(g, wn, W, H), lo = b ? pp_cell(*b, wl, 0, b->hidden) : glm::vec4(0), hi = b ? pp_cell(*b, wl, b->w - 1, b->h - 1) : glm::vec4(0);
      cs = lo.z;
      fit &= wl.z > 0 && lo.x >= wl.x - 0.5f && lo.y >= wl.y - 0.5f && hi.x + hi.z <= wl.x + wl.z + 0.5f && hi.y + hi.w <= wl.y + wl.w + 0.5f && lo.y - lo.w >= wl.y - 0.5f && cs >= 12;
    }
    g.free_all();
    check(out.empty() && boxes >= 20 && fit, "puyo: every art box lies inside its picture and both wells hold 6x12 with the tray row above");
    pz_say(fmt("%d boxes inside the %dx%d pictures (outside: '%s'); a cell is %.0f px at %dx%d", boxes, IW, IH, out.c_str(), cs, W, H));
  }
  {
    auto m = std::make_unique<screen_check::Run>();
    Game& g = m->g;
    quiet(g, m->rng);
    g.ready(), g.ai = false, g.load_record(Game::prepare(R));
    std::fill(keys(), keys() + 512, 0);
    g.keys = keys();
    std::string trail;
    auto at = [&](const std::string& s) { trail += s + " "; };
    for (int f = 0; f < 300 && g.state != "title"; f++) step(g, 1.0f / 60);
    if (g.state == "title") at("title");
    press(g, SDL_SCANCODE_E);
    for (int f = 0; f < 60 && g.state != "play"; f++) step(g, 1.0f / 60);
    BoardState* b = pz_board(g);
    if (g.state == "play" && b) at("play");
    for (int f = 0; f < 300 && b && (!b->active || b->ready_t > 0 || b->entry_t > 0); f++) step(g, 1.0f / 60);
    if (b && b->active) {
      int x = b->px;
      press(g, SDL_SCANCODE_D);
      if (b->px == x + 1) at("D");
      press(g, SDL_SCANCODE_A);
      if (b->px == x) at("A");
      int o = b->cur.ori;
      press(g, SDL_SCANCODE_E);
      if (b->cur.ori != o) at("E");
      press(g, SDL_SCANCODE_Q);
      if (b->cur.ori == o) at("Q");
      int y = b->py, sc = b->score, pc = b->pieces;
      keys()[SDL_SCANCODE_S] = 1, steps(g, 8), keys()[SDL_SCANCODE_S] = 0;
      if (b->py > y || b->score > sc || b->pieces > pc) at("S");
    }
    press(g, SDL_SCANCODE_1);
    if (g.pause_on) at("pause");
    press(g, SDL_SCANCODE_E);
    if (!g.pause_on) at("resume");
    if (b) top_out(*b);
    for (int f = 0; f < 300 && g.ui->panels.empty(); f++) step(g, 1.0f / 60);
    if (!g.ui->panels.empty()) at("result");
    press(g, SDL_SCANCODE_E);
    for (int f = 0; f < 60 && !g.ui->panels.empty(); f++) step(g, 1.0f / 60);
    BoardState* c = pz_board(g);
    if (g.state == "play" && g.ui->panels.empty() && c && c != b) at("again");
    if (c) top_out(*c);
    for (int f = 0; f < 300 && g.ui->panels.empty(); f++) step(g, 1.0f / 60);
    press(g, SDL_SCANCODE_D);
    press(g, SDL_SCANCODE_E);
    for (int f = 0; f < 120 && g.state != "title"; f++) step(g, 1.0f / 60);
    if (g.state == "title") at("menu");
    g.free_all();
    check(trail == "title play D A E Q S pause resume result again menu ", "puyo: the real keys drive title, play, pause, resume, result, play again and menu");
    pz_say("reached: " + trail);
  }
  {
    json lad = S;
    BoardState b;
    pz_vs(b, lad, 7);
    BoardState& r = *b.rival;
    const json& boss = S["ladder"][6]["ai"];
    bool rec_ok = boss.value("target", 0) == 6 && boss.value("fire_every", 0) == 720 && boss.value("fire_min", 0) == 5 && b.spec.value("boss", false);
    pz_chain_setup(r);
    r.cur = r.kinds[pz_kind(r, 1, 2)], r.cur.ori = 0, r.cur.cells = r.cur.orient[0], r.px = 2, r.py = r.hidden, r.goal_x = NO_PLAN;
    r.ai = boss, r.ai["delay"] = 0, r.ai["moves"] = 60, r.ai["fire_min"] = 2;
    r.last_fire = r.frames - 700;
    pair_ai(r, nullptr);
    int early = r.plan_chain;
    r.goal_x = NO_PLAN, r.last_fire = r.frames - 720;
    pair_ai(r, nullptr);
    int late = r.plan_chain;
    check(rec_ok && early == 0 && late == 2, "puyo: the boss fires whatever chain it holds once 12 s pass without a chain");
    pz_say(fmt("record target 6, every 720 f, at least 5: %d; a held 2-chain (fire_min 2 here) waits at 700 f (%d) and fires at 720 f (%d)", rec_ok, early, late));
  }
  {
    std::string says;
    bool ok = true;
    int won = 0;
    for (uint32_t seed : {21u, 22u, 23u}) {
      int used = 0, st[9] = {};
      int n = ladder_run(S, seed, S["jitter_player"], 7, 3, &used, false, st);
      ok &= st[2] == 0 && st[7] >= 1, won += n;
      says += fmt("seed %u: %d stages, %d bouts ended, continues %d, %.1f min, stalls %d, refused %d; ", seed, n, st[7], used, st[0] / 3600.0, st[2], st[1]);
    }
    check(ok && won > 0, "puyo: a weak player with 0-20 f late decisions and random soft drops always reaches bout end, the reveal or result, and goes on");
    pz_say(says);
  }
  {
    auto tick = [&](BoardState& b) { frame(b, NONE), feel(b); };
    BoardState b;
    pz_vs(b, S);
    std::fill(b.cell.begin(), b.cell.end(), 0);
    pz_cell(b, 0, b.h - 1) = 3;
    put(b, pz_kind(b, 1, 2), 0, 2, b.h - 1);
    lock(b), feel(b);
    std::vector<glm::vec2> sc{pp_scale(b, 2, b.h - 1)};
    for (int f = 1; f <= 8; f++) tick(b), sc.push_back(pp_scale(b, 2, b.h - 1));
    float top = 0;
    for (int f = 4; f < 8; f++) top = std::max(top, sc[f].y);
    glm::vec2 still = pp_scale(b, 0, b.h - 1);
    auto near = [](float a, float z) { return fabsf(a - z) < 0.005f; };
    check(near(sc[0].x, 1) && near(sc[0].y, 1) && near(sc[3].y, 0.85f) && near(sc[3].x, 1.12f) && near(top, 1.04f) && near(sc[8].y, 1) && near(sc[8].x, 1) && still == glm::vec2(1),
          "puyo: landing squash drawn 85 % high and 112 % wide at frame 3, overshoot 104 %, back at frame 8, neighbours unsquashed");
    pz_say(fmt("drawn scale w x h: frame 0 %.2f x %.2f, frame 3 %.2f x %.2f, peak %.2f, frame 8 %.2f x %.2f; the blob beside it %.2f x %.2f", sc[0].x, sc[0].y, sc[3].x, sc[3].y, top, sc[8].x, sc[8].y, still.x, still.y));
  }
  {
    auto tick = [&](BoardState& b) { frame(b, NONE), feel(b); };
    BoardState b;
    pz_vs(b, S);
    pz_chain_setup(b);
    put(b, pz_kind(b, 1, 2), 0, 2, b.h - 2), lock(b), feel(b);
    for (int i = 0; i < 60 && b.ph != 2; i++) tick(b);
    int at = -1;
    for (int i = 0; i < (int)b.popping.size(); i++)
      if (b.popping[i] && at < 0) at = i;
    std::vector<float> k;
    int pf = P.value("pop_frames", 20), white = 0;
    for (int f = 0; f < 14 && at >= 0 && b.ph == 2; f++) k.push_back(pp_scale(b, at % b.w, at / b.w).x), white += pf - b.ph_t < 6, tick(b);
    bool grow = !k.empty() && fabsf(k[0] - 1.1f) < 0.005f && white >= 6 && k.back() < 1.1f;
    check(at >= 0 && grow, "puyo: popping blobs drawn at 110 % through the 6 f white flash, then shrink into shards");
    std::string t;
    for (float v : k) t += fmt("%.2f ", v);
    pz_say(fmt("pop scale frame by frame %s(white for %d frames with the hit stop)", t.c_str(), white));
  }
  {
    auto quake = [&](int tray, std::vector<float>& q, float& other) {
      BoardState b;
      pz_vs(b, S);
      std::fill(b.cell.begin(), b.cell.end(), 0);
      b.tray = tray;
      put(b, pz_kind(b, 1, 2), 0, 0, b.h - 1), lock(b), feel(b);
      for (int i = 0; i < 200 && !has(b.ev, "garbage_land"); i++) frame(b, NONE), feel(b), frame(*b.rival, NONE), feel(*b.rival);
      for (int f = 0; f < 9; f++) q.push_back(pp_quake(b)), other = std::max(other, fabsf(pp_quake(*b.rival))), frame(b, NONE), feel(b), frame(*b.rival, NONE), feel(*b.rival);
    };
    std::vector<float> one, three;
    float other = 0;
    quake(6, one, other), quake(18, three, other);
    bool ok = one.size() == 9 && fabsf(one[0]) == 2 && fabsf(three[0]) == 4 && one[8] == 0 && three[8] == 0 && fabsf(one[7]) < fabsf(one[0]) && other == 0;
    std::string a, z;
    for (float v : one) a += fmt("%.2f ", v);
    for (float v : three) z += fmt("%.2f ", v);
    check(ok, "puyo: garbage landing shakes the receiving well only, 2 px for one row, 4 px for 3 rows, gone after 8 f");
    pz_say(fmt("one row: %s; three rows: %s; the other well's largest offset %.2f", a.c_str(), z.c_str(), other));
  }
  {
    BoardState b;
    pz_vs(b, S);
    std::fill(b.cell.begin(), b.cell.end(), 0);
    for (int y = b.h - 3; y < b.h; y++) pz_cell(b, 0, y) = 8;
    pz_cell(b, 2, b.h - 1) = 2;
    put(b, pz_kind(b, 1, 2), 1, 0, b.h - 4);
    lock(b), feel(b);
    int f = 0;
    for (; f < 60 && !has(b.ev, "land"); f++) frame(b, NONE), feel(b);
    bool lit = b.fx_join > 0 && b.joined[(b.h - 1) * b.w + 1] && !b.joined[(b.h - 4) * b.w + 0];
    int shown = 0;
    for (; b.fx_join > 0 && shown < 10; shown++) frame(b, NONE), feel(b);
    check(lit && shown == 4, "puyo: a blob that falls into a same-colour neighbour gets the white outline for 4 f; one that rests alone does not");
    pz_say(fmt("joiner outlined %d, outline frames %d", (int)lit, shown));
  }
  std::filesystem::remove(stats);
  if (stats_had) write_atomic(stats, stats_kept);
  log_on = true;
}
} // namespace

void GridBoard::checks() {
  rules_checks();
  play_checks();
  kiln_checks();
  tetris_checks();
  modern_checks();
  puyo_checks();
  bot_checks();
  check(true, "board: pictures saved under engine/judging/bases/grid_board_puzzle (fall_bot, match_bot)");
}

namespace {
int pz_shots(const json& rec, const std::string& dir) {
  using namespace GridBoard;
  const int W = game_resolution.w, H = game_resolution.h;
  static Target target = target_create(W, H);
  std::vector<uint8_t> px(W * H * 4);
  std::filesystem::create_directories(dir);
  std::filesystem::remove(user_file("puyo_puyo_stats.json"));
  std::filesystem::remove(user_file("achievements.json"));
  auto r = std::make_unique<screen_check::Run>();
  Game& g = r->g;
  quiet(g, r->rng);
  g.ready(), g.ai = false;
  Ach::on(g);
  g.load_record(Game::prepare(rec));
  auto run = [&](int most, auto done) { for (int f = 0; f < most && !done(); f++) step(g, 1.0f / 60); };
  auto shot = [&](const char* name) {
    run(600, [&] { return !g.load_visible; });
    tv_frame(g, target, px, W, H);
    for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
    stbi_flip_vertically_on_write(1);
    stbi_write_png((dir + "/" + name).c_str(), W, H, 4, px.data(), W * 4);
    BoardState* b = pz_board(g);
    printf("shot %s  state %s  music %s  stage %d  reveal %d  panels %d\n", name, g.state.c_str(), g.music_now().c_str(), b ? b->stage : 0, b ? b->reveal_t : 0, g.ui ? (int)g.ui->panels.size() : 0);
  };
  auto B = [&] { return pz_board(g); };
  auto clear = [&](BoardState& b) { std::fill(b.cell.begin(), b.cell.end(), 0); };
  auto next_stage = [&](int want) {
    while (B() && B()->stage < want) {
      int s = B()->stage;
      clear(*B()), top_out(*B()->rival);
      run(1200, [&] { return B() && B()->stage > s; });
    }
    run(900, [&] { return B() && B()->reveal_t == 0 && B()->ready_t == 0 && B()->active; });
  };
  run(600, [&] { return g.state == "title" && !g.load_visible; });
  shot("01_title.png");
  g.menu_choose(0);
  run(600, [&] { return g.state == "play" && B() && !g.load_visible; });
  run(20, [] { return false; });
  shot("02_ready_stage1.png");
  g.set_ai(true);
  run(3000, [&] { return B()->pieces >= 8 && B()->active && B()->py > B()->hidden + 2; });
  shot("03_play_early.png");
  g.set_ai(false);
  run(600, [&] { return B()->active; });
  {
    BoardState& b = *B();
    clear(b), clear(*b.rival), b.tray = 0;
    pz_chain_setup(b);
    put(b, pz_kind(b, 1, 2), 0, 2, b.h - 2), lock(b);
  }
  run(600, [&] { return B()->call_t > 0 && !B()->call.empty() && B()->call[0] == "2 CHAIN"; });
  run(8, [] { return false; });
  shot("04_chain_callout.png");
  run(600, [&] { return B()->active; });
  B()->tray = 40, B()->rival->fx_send = 18, B()->rival->send_n = 6;
  step(g, 1.0f / 60);
  shot("05_garbage_tray.png");
  g.set_ai(true);
  run(3000, [&] { return B()->fx_quake > 4; });
  shot("06_garbage_landed.png");
  g.set_ai(false);
  run(600, [&] { return B()->active; });
  B()->tray = 7, B()->fx_off = 30, B()->off_n = 5, B()->fx_clear = 0;
  run(3, [] { return false; });
  shot("16_offset.png");
  {
    BoardState& b = *B();
    clear(b), b.tray = 0, b.fx_off = 0, b.fx_clear = 0, b.allclear = false;
    pz_chain_setup(b);
    put(b, pz_kind(b, 1, 2), 0, 2, b.h - 2), lock(b);
  }
  run(600, [&] { return B()->ph == 2; });
  run(2, [] { return false; });
  shot("17_pop_flash.png");
  run(600, [&] { return B()->active && B()->ph == 0; });
  {
    BoardState& b = *B();
    clear(b);
    pz_cell(b, 0, b.h - 1) = 3, pz_cell(b, 4, b.h - 1) = 4, b.fx_clear = 0, b.allclear = false;
    put(b, pz_kind(b, 1, 2), 0, 2, b.h - 1), lock(b);
  }
  run(4, [] { return false; });
  printf("squash at (2,%d) %.2f x %.2f, beside it %.2f x %.2f\n", B()->h - 1, pp_scale(*B(), 2, B()->h - 1).x, pp_scale(*B(), 2, B()->h - 1).y, pp_scale(*B(), 0, B()->h - 1).x, pp_scale(*B(), 0, B()->h - 1).y);
  shot("18_squash.png");
  run(600, [&] { return B()->active && B()->ph == 0; });
  {
    BoardState& b = *B();
    clear(b);
    for (int x : {0, 1, 3, 4, 5})
      for (int y = b.h - 10; y < b.h; y++) pz_cell(b, x, y) = 1 + (x + 2 * y) % 4;
    b.danger = 1, b.danger_t = 0, b.fx_clear = 0, b.allclear = false;
  }
  run(300, [&] { return B()->active && B()->py >= B()->hidden + 2 && B()->danger_t % 30 >= 4 && B()->danger_t % 30 < 16; });
  shot("07_danger.png");
  g.set_pause(true);
  step(g, 1.0f / 60);
  shot("08_pause.png");
  g.set_pause(false);
  B()->danger = 0, clear(*B()), top_out(*B()->rival);
  run(600, [&] { return B()->result > 0 && B()->bout_t >= 70; });
  shot("09_you_win.png");
  run(1200, [&] { return B() && B()->stage == 2 && B()->reveal_t > 0 && B()->reveal_len - B()->reveal_t >= 50; });
  shot("10_reveal.png");
  next_stage(5);
  g.set_ai(true);
  run(3000, [&] { return B()->pieces >= 10 && B()->active && B()->py > B()->hidden + 2; });
  g.set_ai(false);
  shot("11_stage5_five_colours.png");
  next_stage(7);
  g.set_ai(true);
  run(1500, [&] { return B()->pieces >= 4 && B()->active && B()->py > B()->hidden + 2; });
  g.set_ai(false);
  shot("12_boss.png");
  B()->score = 4321, top_out(*B());
  run(600, [&] { return !g.ui->panels.empty(); });
  run(10, [] { return false; });
  shot("13_result_lose.png");
  g.ui->panels.back().pick(g, 0);
  run(600, [&] { return B() && B()->active && g.ui->panels.empty(); });
  clear(*B()), top_out(*B()->rival);
  run(900, [&] { return !g.ui->panels.empty(); });
  run(10, [] { return false; });
  shot("14_ladder_complete.png");
  bool toast = g.ach && !g.ach->toasts.empty();
  if (!toast) {
    g.ui->panels.back().pick(g, 0);
    run(900, [&] { return B() && B()->active; });
    g.set_ai(true);
    run(60 * 60 * 3, [&] { return g.ach && !g.ach->toasts.empty(); });
  }
  run(20, [] { return false; });
  shot("15_achievement_toast.png");
  printf("toast %s\n", g.ach && !g.ach->toasts.empty() ? g.ach->toasts.front().c_str() : "(none)");
  g.free_all();
  std::filesystem::remove(user_file("puyo_puyo_stats.json"));
  std::filesystem::remove(user_file("achievements.json"));
  return 0;
}
} // namespace

int GridBoard::shots(const json& rec, const std::string& dir, int frames) { // the game as the TV shows it, at the game's own size
  if (rec.value("grid_board", json::object()).contains("ladder")) return pz_shots(rec, dir);
  const int W = game_resolution.w, H = game_resolution.h;
  static Target target = target_create(W, H);
  std::vector<uint8_t> px(W * H * 4);
  std::filesystem::create_directories(dir);
  auto r = std::make_unique<screen_check::Run>();
  Game& g = r->g;
  quiet(g, r->rng);
  g.ready(), g.ai = false;
  g.load_record(Game::prepare(rec));
  auto shot = [&](const char* name) {
    for (int f = 0; f < 600 && g.load_visible; f++) step(g, 1.0f / 60); // never a loading screen
    tv_frame(g, target, px, W, H);
    for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
    stbi_flip_vertically_on_write(1);
    stbi_write_png((dir + "/" + name).c_str(), W, H, 4, px.data(), W * 4);
    printf("shot %s  state %s  music %s\n", name, g.state.c_str(), g.music_now().c_str());
  };
  for (int f = 0; f < 600 && (g.state != "title" || g.load_visible); f++) step(g, 1.0f / 60);
  shot("menu.png");
  g.menu_choose(0);
  for (int f = 0; f < 600 && (g.state != "play" || g.load_visible); f++) step(g, 1.0f / 60);
  BoardState* b = static_cast<BoardState*>(g.ui->mods["board"].get());
  g.set_ai(true);
  for (int f = 0; f < 1500 && (b->pieces < 12 || b->hold_kind < 0); f++) step(g, 1.0f / 60);
  for (int f = 0; f < 600 && !b->active; f++) step(g, 1.0f / 60); // a piece falling
  shot("play_early.png");
  g.set_ai(false); // the same 10-row stack of all seven colours at levels 1, 7 and 13
  for (int f = 0; f < 600 && !b->active; f++) step(g, 1.0f / 60);
  std::fill(b->cell.begin(), b->cell.end(), 0);
  for (int y = b->h - 10; y < b->h; y++)
    for (int x = 0; x < b->w; x++) b->cell[y * b->w + x] = x == (y * 3) % b->w ? 0 : b->kinds[(x + y) % b->kinds.size()].colour;
  b->call_t = 0;
  for (auto [lines, name] : std::initializer_list<std::pair<int, const char*>>{{0, "level_band_1.png"}, {60, "level_band_3.png"}, {120, "level_band_5.png"}}) {
    b->lines = lines;
    step(g, 1.0f / 60);
    shot(name);
  }
  g.set_ai(true);
  for (int y = b->h - 16; y < b->h; y++) // a tall stack with a gap a row: the next lock turns danger on
    for (int x = 0; x < b->w; x++) b->cell[y * b->w + x] = x == (y * 3) % b->w ? 0 : b->kinds[(x + y) % b->kinds.size()].colour;
  for (int f = 0; f < 900 && !b->danger && !b->over; f++) step(g, 1.0f / 60);
  for (int f = 0; f < 600 && !b->active && !b->over; f++) step(g, 1.0f / 60);
  for (int f = 0; f < 120 && b->call_t > 0 && !b->over; f++) step(g, 1.0f / 60); // the clear's callout ends on its timer
  shot("danger.png");
  const json& co = rec["grid_board"]["callouts"];
  int len = co.value("frames", 90);
  g.set_ai(false); // nothing moves while the callouts are taken
  b->call = {co.value("four", "FOUR")}, b->call_t = len - 10, b->fx_big = 12; // as a four-row clear names it, past its pop
  step(g, 1.0f / 60);
  shot("callout_tetris.png");
  b->call = {co.value("tspin", "T-SPIN")}, b->call_t = len - 10, b->fx_big = 12;
  step(g, 1.0f / 60);
  shot("callout_tspin.png");
  b->call_t = 0;
  g.set_pause(true); // the player's pause (the auto-player, off here, would resume at once)
  step(g, 1.0f / 60);
  shot("pause.png");
  g.set_pause(false);
  b->over = true;
  for (int f = 0; f < 10; f++) step(g, 1.0f / 60);
  shot("game_over.png");
  g.free_all();
  // the stitched game in the auto-player's hands: the whole record, PLAY AGAIN after each top-out
  auto a = std::make_unique<screen_check::Run>();
  Game& q = a->g;
  quiet(q, a->rng);
  q.ready(), q.ai = true;
  q.load_record(Game::prepare(rec));
  int runs = 0, best_lines = 0, best_level = 0, refused = 0, done_refused = 0, lines = 0, level = 0, score = 0;
  BoardState* last = nullptr;
  for (int f = 0; f < frames + 1200; f++) {
    step(q, 1.0f / 60);
    BoardState* c = q.ui && q.ui->mods.contains("board") ? static_cast<BoardState*>(q.ui->mods["board"].get()) : nullptr;
    if (!c) continue;
    if (c != last) runs++, last = c, done_refused += refused;
    lines = c->lines, level = GridBoard::level(*c), score = c->score, refused = c->refused;
    best_lines = std::max(best_lines, lines), best_level = std::max(best_level, level);
  }
  printf("BOT stitched %d frames (+1200 for the title and loads): runs %d, lines %d (best %d), level %d (best %d), score %d, refused moves %d, plan \"%s\"\n",
         frames, runs, lines, best_lines, level, best_level, score, done_refused + refused, q.plan().c_str());
  q.free_all();
  return 0;
}

int GridBoard::bot_run(const json& rec, uint32_t seed, int frames, const std::string& skill) { // a logged auto-player run on the rules alone
  json s = rec.value("grid_board", json::object());
  if (s.contains("ladder")) {
    int used = 0, st[9] = {};
    GridBoard::log_on = GridBoard::log_print = frames > 0;
    s["seed"] = (int)seed;
    json who = skill == "new" ? s["new_player"] : skill == "human" ? s["human_pace"] : skill == "jitter" ? s["jitter_player"] : json();
    int n = ladder_run(s, seed, who, (int)s["ladder"].size(), skill == "new" ? 0 : 3, &used, true, st);
    printf("LADDER TOTAL %s seed %u: %d frames (%.1f min of play), bouts ended %d, stalls %d, player refused %d, opponent refused %d, best chain %d, all clears %d, full blocks %d, pops %d, continues %d\n", skill.c_str(), seed, st[0], st[0] / 3600.0, st[7], st[2], st[1], st[8], st[3], st[4], st[5], st[6], used);
    GridBoard::log_on = true, GridBoard::log_print = false;
    return n == (int)s["ladder"].size() && st[2] == 0 ? 0 : 1;
  }
  s["seed"] = (int)seed, s["bot_skill"] = skill;
  BoardState b;
  make(b, s);
  std::string why, said;
  int f = 0, lines = -1, hard = 0;
  for (; f < frames && !b.over; f++) {
    bool in[BK_N];
    bot_keys(b, in, &why);
    hard += in[BK_HARD];
    int gx = b.goal_x, gr = b.goal_rot;
    frame(b, in);
    if (std::count(b.ev.begin(), b.ev.end(), "lock") && (b.px != gx || b.rot != gr)) printf("frame %6d  missed the plan: column %d turn %d, meant %d turn %d\n", f, b.px + 1, b.rot, gx + 1, gr);
    if (b.lines != lines || why != said) {
      if (b.lines != lines) printf("frame %6d  lines %3d  level %2d  score %6d  pieces %4d  refused %d  danger %d\n", f, b.lines, level(b), b.score, b.pieces, b.refused, b.danger);
      if (why != said) printf("frame %6d  plan: %s\n", f, why.c_str());
      lines = b.lines, said = why;
    }
  }
  for (int y = 0; y < b.h; y++) { // the well as it ended
    for (int x = 0; x < b.w; x++) putchar(b.cell[y * b.w + x] ? '#' : '.');
    putchar('\n');
  }
  printf("BOT seed %u skill %s frames %d pieces %d lines %d level %d score %d tetrises %d refused %d hard_drops %d topped_out %s\n", seed, skill.c_str(), f, b.pieces, b.lines,
         level(b), b.score, b.tetrises, b.refused, hard, b.smother_t >= 0 || b.over ? "yes" : "no");
  return 0;
}
