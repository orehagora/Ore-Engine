#include "gridboard.h"
#include "game.h"
#include "gd.h"
#include "ui_kit.h"
#include "presentation.h"
#include "hud.h"
#include <glm/gtc/matrix_transform.hpp>
#include <stb_image.h>
#include <SDL3/SDL_scancode.h>
#include "log.h"
#include <algorithm>
#include <bit>
#include <cstdarg>
#include <cctype>
#include <chrono>
using nlohmann::json;

// ---------- rules ----------
uint32_t GridBoard::roll(BoardState& b, uint32_t n) {
  b.rng ^= b.rng << 13, b.rng ^= b.rng >> 17, b.rng ^= b.rng << 5; // xorshift32: the same seed gives the same board
  return n ? b.rng % n : 0;
}

static BoardPiece piece_of(const json& j, int colour) {
  BoardPiece p;
  p.colour = j.value("colour", colour), p.box = j.value("box", 0), p.turns = j.value("turns", 4);
  if (j.contains("cols")) p.cols = j["cols"].get<std::vector<int>>(), p.colour = p.cols[0];
  if (j.contains("orient") && j["orient"].is_array() && !j["orient"].empty()) { // origin-relative states, kept as written
    for (auto& st : j["orient"]) {
      p.orient.emplace_back();
      for (auto& c : st) p.orient.back().push_back({c[0].get<int>(), c[1].get<int>()});
    }
    return p.cells = p.orient[0], p.turns = (int)p.orient.size(), p;
  }
  int mx = 99, my = 99;
  for (auto& c : j.value("cells", json::array())) mx = std::min(mx, c[0].get<int>()), my = std::min(my, c[1].get<int>());
  if (p.box) mx = my = 0; // a box piece keeps its place in the box: it turns about the box centre
  for (auto& c : j.value("cells", json::array())) p.cells.push_back({c[0].get<int>() - mx, c[1].get<int>() - my});
  return p;
}

static void add(BoardState& b, int pts) { // fall points, held under "score_cap" when the record sets one
  int cap = b.spec.value("score_cap", 0);
  b.score = cap > 0 ? (int)std::min<long long>((long long)b.score + pts, cap) : b.score + pts;
}

static void refill(BoardState& b) { // the kinds coming: "preview" of them, uniform rolls or bags of every kind
  int n = std::clamp(b.spec.value("preview", 1), 1, 6), k = (int)b.kinds.size();
  bool bag = b.spec.value("supply", "uniform") == "bag", reroll = b.spec.value("supply", "") == "reroll";
  while ((int)b.queue.size() < n) {
    if (reroll) { // roll one more than the kinds; that extra or a repeat of the last rolls again among the kinds, kept whatever it is
      int r = (int)GridBoard::roll(b, (uint32_t)k + 1);
      if (r == k || r == b.last_kind) r = (int)GridBoard::roll(b, (uint32_t)k);
      b.queue.push_back(b.last_kind = r);
      continue;
    }
    if (!bag) { b.queue.push_back((int)GridBoard::roll(b, (uint32_t)k)); continue; }
    if (b.bag.empty()) { // a fresh bag, shuffled; its first never repeats the last of the old one
      for (int i = 0; i < k; i++) b.bag.push_back(i);
      for (int i = k - 1; i > 0; i--) std::swap(b.bag[i], b.bag[GridBoard::roll(b, (uint32_t)(i + 1))]);
      if (k > 1 && b.bag[0] == b.last_kind) std::swap(b.bag[0], b.bag[1]);
    }
    b.queue.push_back(b.last_kind = b.bag.front()), b.bag.erase(b.bag.begin());
  }
}

static const char* KINDS = R"({"dot": {"cells": [[0,0]]}, "domino": {"cells": [[0,0],[1,0]]}, "bar": {"cells": [[0,0],[1,0],[2,0]]},
  "corner": {"cells": [[0,0],[0,1],[1,1]]}, "square": {"cells": [[0,0],[1,0],[0,1],[1,1]]}})"; // our own small set

void GridBoard::make(BoardState& b, const json& spec) {
  b = BoardState();
  b.spec = spec;
  b.mode = spec.value("mode", "fall");
  b.w = std::clamp(spec.value("w", b.mode == "word" ? 5 : b.mode == "match" ? 8 : 10), 3, 30);
  b.h = std::clamp(spec.value("h", b.mode == "match" ? 8 : 14), 3, 30);
  b.run = spec.value("run", 3), b.ncol = std::clamp(spec.value("colours", 5), 2, b.colours_max);
  json sd = spec.contains("seed") ? spec["seed"] : json(1); // "run": the clock once at load, a new deal each run
  b.rng = (sd.is_number() ? (uint32_t)sd.get<int>() : sd == "run" ? (uint32_t)std::chrono::steady_clock::now().time_since_epoch().count() : 1u) * 2654435761u + 1;
  if (!b.rng) b.rng = 1; // xorshift never leaves 0
  b.tempo = spec.value("tempo", 0.5), b.speedup = spec.value("speedup", 0.85), b.per_level = std::max(1, spec.value("per_level", 10));
  b.points = spec.value("points", b.mode == "fall" ? std::vector<int>{0, 100, 300, 500, 800} : std::vector<int>{10});
  b.moves = spec.value("moves", 0), b.target = spec.value("target", 0), b.tries = spec.value("tries", 6);
  if (b.mode == "fall") b.hidden = std::clamp(spec.value("hidden", 0), 0, 8), b.h += b.hidden; // hidden rows are rows 0..hidden-1
  b.cell.assign(b.w * b.h, 0);
  if (b.mode == "fall") {
    b.frame_mode = spec.value("frame_step", false), b.table = spec.value("keys", "raw") == "table";
    json kinds = spec.contains("pieces") ? spec["pieces"] : json::parse(KINDS);
    if (spec.contains("pair")) {
      kinds = json::object();
      for (int a = 1; a <= b.ncol; a++)
        for (int c2 = 1; c2 <= b.ncol; c2++)
          kinds["p" + std::to_string(a) + std::to_string(c2)] = {{"orient", spec["pair"].value("orient", json::parse("[[[0,0],[0,-1]],[[0,0],[1,0]],[[0,0],[0,1]],[[0,0],[-1,0]]]"))}, {"cols", {a, c2}}};
    }
    int c = 0;
    for (auto& [id, k] : kinds.items()) b.kinds.push_back(piece_of(k, 1 + c % b.colours_max)), b.kinds.back().kind = c++, b.names.push_back(id);
    b.count.assign(b.kinds.size(), 0);
    if (spec.contains("levels")) b.base = spec["levels"].value("base", 1), b.first_up = spec["levels"].value("first_up", "") == "nes";
    b.start = std::clamp(spec.value("start_level", 0), 0, 99);
    b.wait_t = b.frame_mode ? spec.value("first_wait_frames", 0) : 0;
    b.top3 = spec.value("table", json::array());
    refill(b);
    b.next = b.kinds[b.queue[0]];
    spawn(b);
  } else if (b.mode == "match") {
    for (int tries = 0; tries < 20; tries++) {
      for (int y = 0; y < b.h; y++)
        for (int x = 0; x < b.w; x++) {
          int c;
          do c = 1 + (int)roll(b, b.ncol);
          while ((x >= 2 && b.cell[y * b.w + x - 1] == c && b.cell[y * b.w + x - 2] == c) || (y >= 2 && b.cell[(y - 1) * b.w + x] == c && b.cell[(y - 2) * b.w + x] == c));
          b.cell[y * b.w + x] = c;
        }
      bool any = false; // a start with at least one move
      for (int y = 0; y < b.h && !any; y++)
        for (int x = 0; x < b.w && !any; x++) any = (x + 1 < b.w && gain(b, x, y, x + 1, y) > 0) || (y + 1 < b.h && gain(b, x, y, x, y + 1) > 0);
      if (any) break;
    }
  } else if (b.mode == "word") {
    for (auto& w : spec.value("words", json::parse(R"(["amber","brick","cloud","drift","ember","frost","glade","haste","ivory","joust","knoll","lunar","marsh","noble","orbit","pearl","quilt","ridge","stone","tidal"])")))
      b.words.push_back(w.get<std::string>());
    b.answer = spec.value("answer", b.words.empty() ? std::string() : b.words[roll(b, (uint32_t)b.words.size())]);
  }
}

bool GridBoard::fits(const BoardState& b, const BoardPiece& p, int x, int y) {
  for (auto& c : p.cells) {
    int cx = x + c.x, cy = y + c.y;
    if (cx < 0 || cx >= b.w || cy >= b.h || (cy >= 0 && b.cell[cy * b.w + cx])) return false;
  }
  return true;
}

BoardPiece GridBoard::turned(const BoardPiece& p, int dir) {
  if (!p.orient.empty()) { // the next state in the table (one state: no turn)
    BoardPiece r = p;
    int n = (int)p.orient.size();
    r.ori = ((p.ori + dir) % n + n) % n, r.cells = p.orient[r.ori];
    return r;
  }
  if (p.turns == 1) return p; // "turns": 1, a square: the turn is taken, the cells stay
  if (!p.box && dir < 0) return turned(turned(turned(p)));
  BoardPiece r = p;
  r.cells.clear();
  if (p.box) { // about the box centre: clockwise (x, y) -> (n-1-y, x), back the inverse
    for (auto& c : p.cells) r.cells.push_back(dir > 0 ? glm::ivec2(p.box - 1 - c.y, c.x) : glm::ivec2(c.y, p.box - 1 - c.x));
    return r;
  }
  int mx = 99, my = 99;
  for (auto& c : p.cells) r.cells.push_back({-c.y, c.x}), mx = std::min(mx, -c.y), my = std::min(my, c.x);
  for (auto& c : r.cells) c.x -= mx, c.y -= my;
  return r;
}

static bool enter(BoardState& b) { // the current piece at the spawn place: "spawn" {x, y from visible row 0, drop rows}, else centred
  b.rot = 0, b.goal_x = NO_PLAN, b.drop_t = 0, b.g_t = 0, b.lock_t = 0, b.resets = 0, b.active = true, b.spun = false;
  bool overlap_ok = b.spec.value("topout", "") == "lock_overlap"; // a spawn is never refused: the lock decides
  if (b.spec.contains("spawn") && b.spec["spawn"].contains("origin")) { // the piece's origin cell goes there
    const json& o = b.spec["spawn"]["origin"];
    b.px = o[0].get<int>(), b.py = b.hidden + o[1].get<int>();
    return overlap_ok || GridBoard::fits(b, b.cur, b.px, b.py);
  }
  if (b.spec.contains("spawn")) {
    const json& s = b.spec["spawn"];
    b.px = s.value("x", 0), b.py = b.hidden + s.value("y", 0);
    if (!GridBoard::fits(b, b.cur, b.px, b.py)) return false;
    for (int i = s.value("drop", 0); i > 0 && GridBoard::fits(b, b.cur, b.px, b.py + 1); i--) b.py++;
    return true;
  }
  int bw = 0;
  for (auto& c : b.cur.cells) bw = std::max(bw, c.x + 1);
  b.px = (b.w - bw) / 2, b.py = b.hidden;
  return GridBoard::fits(b, b.cur, b.px, b.py);
}

bool GridBoard::spawn(BoardState& b) {
  b.cur = b.kinds[b.queue.front()];
  b.queue.erase(b.queue.begin());
  refill(b);
  b.next = b.kinds[b.queue[0]];
  if (b.cur.kind < (int)b.count.size()) b.count[b.cur.kind]++;
  b.fx_next = b.spec.value("next_shift_frames", 6);
  return enter(b);
}

static void moved(BoardState& b) { // a move or turn on the ground buys the lock time again, "lock_resets" times a piece
  if (b.lock_t > 0 && b.resets < b.spec.value("lock_resets", 0)) b.lock_t = 0, b.resets++;
}

bool GridBoard::move(BoardState& b, int dx) {
  if (fits(b, b.cur, b.px + dx, b.py)) return b.px += dx, b.spun = false, moved(b), b.ev.push_back("move"), true;
  return b.ev.push_back("move_blocked"), false;
}
bool GridBoard::down(BoardState& b) { return fits(b, b.cur, b.px, b.py + 1) && (b.py++, true); }

bool GridBoard::turn(BoardState& b, int dir) {
  static const json KICKS = json::parse("[[0,0],[-1,0],[1,0],[-2,0],[2,0]]"), STILL = json::parse("[[0,0]]");
  BoardPiece t = turned(b.cur, dir);
  const json* ks = b.spec.contains("kicks") ? &b.spec["kicks"] : &KICKS;
  if (ks->is_object()) { // a list per piece name ("*" the rest) and turn "from>to" (orient states); none listed: only in place
    std::string nm = b.cur.kind < (int)b.names.size() ? b.names[b.cur.kind] : "", tr = std::to_string(b.cur.ori) + ">" + std::to_string(t.ori);
    const json* by = ks->contains(nm) ? &(*ks)[nm] : ks->contains("*") ? &(*ks)["*"] : nullptr;
    ks = by && by->contains(tr) ? &(*by)[tr] : &STILL;
  }
  for (size_t i = 0; i < ks->size(); i++) // in order; the first that fits wins
    if (int dx = (*ks)[i][0].get<int>(), dy = (*ks)[i][1].get<int>(); fits(b, t, b.px + dx, b.py + dy)) {
      b.cur = t, b.px += dx, b.py += dy, b.rot += dir, moved(b), b.ev.push_back("rotate");
      if (dir < 0) b.ev.push_back("rotate_ccw");
      return b.spun = true, b.far_kick = i > 0 && i + 1 == ks->size(), true; // far_kick: the list's last (a T-spin counts in full)
    }
  if (int q = b.spec.value("quick_turn", 0); q > 0) {
    if (b.qt_t > 0) {
      BoardPiece f = turned(t, dir);
      for (int dy : {0, -1})
        if (fits(b, f, b.px, b.py + dy)) {
          b.cur = f, b.py += dy, b.rot += 2 * dir, b.qt_t = 0, b.fx_flip = b.spec.value("flip_frames", 6), moved(b);
          return b.ev.push_back("rotate"), b.ev.push_back("quick_turn"), true;
        }
    }
    b.qt_t = q;
  }
  return b.ev.push_back("rotate_blocked"), false;
}

bool GridBoard::hold(BoardState& b) {
  if (!b.spec.value("hold", false) || b.hold_used || !b.active || b.over) return false;
  int k = b.cur.kind;
  b.hold_used = true;
  bool ok = b.hold_kind < 0 ? spawn(b) : (b.cur = b.kinds[b.hold_kind], enter(b)); // in its spawn turn
  b.hold_kind = k, b.ev.push_back("hold");
  if (!ok) top_out(b); // the swapped-in piece has no room: Smothered
  return true;
}

int GridBoard::ghost_y(const BoardState& b) {
  int y = b.py;
  while (fits(b, b.cur, b.px, y + 1)) y++;
  return y;
}

int GridBoard::first_up(int s) { return std::min(10 * s + 10, std::max(100, 10 * s - 50)); }

int GridBoard::level(const BoardState& b) { // "levels": from the start level; "first_up": "nes" holds it until first_up(start) lines
  int s = b.base + b.start;
  if (!b.first_up) return s + b.lines / b.per_level;
  int f = first_up(b.start);
  return b.lines < f ? s : s + 1 + (b.lines - f) / b.per_level;
}

int GridBoard::curtain_rows(const BoardState& b) {
  if (b.smother_t < 0 || !b.spec.contains("curtain")) return 0;
  const json& c = b.spec["curtain"];
  int d = c.value("delay_frames", 16), rf = std::max(1, c.value("row_frames", 4));
  return b.smother_t < d ? 0 : std::min(c.value("rows", 20), (b.smother_t - d) / rf + 1);
}

bool GridBoard::curtain_full(const BoardState& b) {
  if (b.smother_t < 0 || !b.spec.contains("curtain")) return false;
  const json& c = b.spec["curtain"];
  return b.smother_t >= c.value("delay_frames", 16) + c.value("rows", 20) * std::max(1, c.value("row_frames", 4));
}

int GridBoard::rank(const json& table, int score) {
  for (int i = 0; i < 3; i++)
    if (i >= (int)table.size() || score >= table[i].value("score", 0)) return i; // a tie goes to the new score
  return -1;
}

int GridBoard::gravity_frames(const BoardState& b) {
  if (b.spec.contains("fall_rows")) {
    const json& f = b.spec["fall_rows"];
    int v = std::max(f[1].get<int>(), f[0].get<int>() - b.frames / std::max(1, b.spec.value("fall_every", 900)));
    return std::max(1, (int)lround(v * (1 + b.spec.value("ease", 0.1) * std::min(b.spec.value("eased", 0), b.spec.value("ease_max", 3)))));
  }
  const json* t = b.spec.contains("gravity") && b.spec["gravity"].is_array() && !b.spec["gravity"].empty() ? &b.spec["gravity"] : nullptr;
  int f = t ? (*t)[std::clamp<int>(level(b) - b.base, 0, (int)t->size() - 1)].get<int>() : (int)lround(b.tempo * pow(b.speedup, b.lines / b.per_level) * 60);
  return std::max(1, (int)ceil(f * b.gravity_mult - 1e-9)); // a slower profile rounds up
}

void GridBoard::top_out(BoardState& b) {
  b.active = false, b.ev.push_back("top_out");
  if (b.frame_mode) b.smother_t = 0; // Smothered plays out; the result opens at frame 60
  else b.over = true;
}

int GridBoard::clear_rows(BoardState& b) {
  int n = 0;
  for (int y = b.h - 1; y >= 0;) {
    bool full = true;
    for (int x = 0; x < b.w; x++) full &= b.cell[y * b.w + x] != 0;
    if (!full) { y--; continue; }
    n++;
    for (int r = y; r > 0; r--) std::copy(b.cell.begin() + (r - 1) * b.w, b.cell.begin() + r * b.w, b.cell.begin() + r * b.w);
    std::fill(b.cell.begin(), b.cell.begin() + b.w, 0); // the row again: what fell into it may be full too
  }
  return n;
}

static void danger(BoardState& b) { // "danger": the stack's height turns it on at on_height and off at off_height
  if (!b.spec.contains("danger") || !b.spec["danger"].contains("on_height")) return;
  int top = 0;
  while (top < b.h && std::all_of(b.cell.begin() + top * b.w, b.cell.begin() + (top + 1) * b.w, [](int c) { return !c; })) top++;
  int ht = b.h - top;
  const json& d = b.spec["danger"];
  bool col = false;
  if (d.contains("column")) {
    int x = d["column"][0].get<int>(), y = 0;
    while (y < b.h && !b.cell[y * b.w + x]) y++;
    col = b.h - y >= d["column"][1].get<int>();
  }
  if (!b.danger && (ht >= d.value("on_height", 16) || col)) b.danger = 1, b.ev.push_back("danger_on");
  else if (b.danger && ht <= d.value("off_height", 14) && !col) b.danger = 0, b.ev.push_back("danger_off");
}

static void next_piece(BoardState& b, int low = -1) { // after the rows: the entry delay, then the next piece (no room: Smothered)
  danger(b); // the stack as it stands once the rows are gone
  if (b.frame_mode && low >= 0 && b.spec.contains("entry_by_row")) { // "entry_by_row": by the height of the piece's lowest cell
    const json& e = b.spec["entry_by_row"];
    if (!e.empty() && (b.entry_t = e[std::clamp(b.h - low - 1, 0, (int)e.size() - 1)].get<int>()) > 0) return;
  } else if (b.frame_mode && (b.entry_t = b.spec.value("entry_frames", 0)) > 0) return;
  if (!GridBoard::spawn(b)) GridBoard::top_out(b);
}

// rows cleared (0 too: a lock): lines, then the points at the level after them; "scoring" (modern): at the level before, with the
// T-spin tables, back-to-back, combo and perfect clear; "callouts" names the big ones over the well
static void credit(BoardState& b, int n) {
  int was = GridBoard::level(b);
  const json* s = b.spec.contains("scoring") ? &b.spec["scoring"] : nullptr;
  b.lines += n;
  double pts = b.points[std::min<size_t>(n, b.points.size() - 1)];
  bool chain = false;
  if (s) {
    auto at = [&](const char* k, int i) { json t = s->value(k, json::array()); return t.empty() ? 0 : t[std::min<int>(i, (int)t.size() - 1)].get<int>(); };
    bool hard = n >= 4 || (b.spin && n);
    if (b.spin) pts = at(b.spin == 2 ? "tspin" : "tspin_mini", n);
    if ((chain = hard && b.b2b)) pts *= s->value("b2b", 1.5), b.b2bs++, b.ev.push_back("back_to_back");
    if (n) b.b2b = hard;
    b.combo = n ? b.combo + 1 : -1, b.best_combo = std::max(b.best_combo, b.combo);
    if (b.combo > 0) pts += s->value("combo", 50) * b.combo, b.ev.push_back("combo");
    if (b.pc && n) pts += chain && n >= 4 && s->contains("perfect_b2b") ? s->value("perfect_b2b", 0) : at("perfect", n), b.perfects++, b.ev.push_back("perfect_clear");
    if (b.spin && n) b.tspins++, b.ev.push_back(b.spin == 2 ? "tspin" : "tspin_mini");
  }
  add(b, (int)lround(pts * ((s ? was : GridBoard::level(b)) - b.base + 1)));
  if (n) b.ev.push_back("clear_" + std::to_string(std::min(n, 4)));
  if (n >= 4) b.ev.push_back("four_rows");
  if (GridBoard::level(b) > was) b.ev.push_back("level_up");
  b.level_ups += GridBoard::level(b) - was, b.tetrises += n >= 4;
  if (const json* c = b.spec.contains("callouts") ? &b.spec["callouts"] : nullptr) {
    std::vector<std::string> say;
    auto line = [&](const char* k, const std::string& more = "") { if (std::string w = c->value(k, ""); !w.empty()) say.push_back(w + more); };
    if (chain) line("b2b");
    if (b.spin && n) line(b.spin == 2 ? "tspin" : "mini");
    else if (n >= 4) line("four");
    if (b.pc && n) line("perfect");
    if (b.combo >= 2) line("combo", " " + std::to_string(b.combo)); // a combo of 1 is not called out (its tick still plays)
    if (!say.empty()) b.call = say, b.call_t = c->value("frames", 90);
  }
}

// T-spin (3-corner rule): the spin piece, its last action a turn, 3 of the 4 corners round its centre filled (walls and floor
// count); full when both corners on its pointing side are filled or the turn took the kick list's last, else mini
static int spin_of(const BoardState& b) {
  const json* s = b.spec.contains("scoring") ? &b.spec["scoring"] : nullptr;
  if (!s || !b.spun || b.cur.orient.empty() || b.cur.kind >= (int)b.names.size() || b.names[b.cur.kind] != s->value("spin_piece", "t")) return 0;
  static const int C[4][2] = {{-1, -1}, {1, -1}, {1, 1}, {-1, 1}}; // clockwise from top-left: state o points at C[o], C[o + 1]
  bool f[4];
  int n = 0;
  for (int i = 0; i < 4; i++) {
    int x = b.px + C[i][0], y = b.py + C[i][1];
    n += f[i] = x < 0 || x >= b.w || y >= b.h || (y >= 0 && b.cell[y * b.w + x]);
  }
  int o = b.cur.ori & 3;
  return n < 3 ? 0 : (f[o] && f[(o + 1) & 3]) || b.far_kick ? 2 : 1;
}

int GridBoard::lock(BoardState& b) {
  if (b.spec.contains("pop")) {
    b.ev.push_back("lock"), b.fx_cells.clear();
    for (size_t i = 0; i < b.cur.cells.size(); i++)
      if (int y = b.py + b.cur.cells[i].y, x = b.px + b.cur.cells[i].x; y >= 0)
        b.cell[y * b.w + x] = b.cur.cols.empty() ? b.cur.colour : b.cur.cols[i], b.fx_cells.push_back({x, y});
    b.pieces++, b.active = false, b.chain = 0, b.dropped = false, b.ph = 1, b.ph_t = b.spec["pop"].value("split_detect", 2), b.fx_land = 10, b.last_lock = b.frames, b.joined.assign(b.cell.size(), 0);
    return 0;
  }
  bool drop_hidden = b.spec.value("hidden_cells", "") == "drop", overlap = b.spec.value("topout", "") == "lock_overlap" && !fits(b, b.cur, b.px, b.py);
  bool hid = b.hidden > 0 && !drop_hidden; // wholly in the hidden rows: Smothered ("hidden_cells": "drop": those cells are dropped instead)
  int low = -1;
  b.spin = spin_of(b), b.ev.push_back("lock"), b.fx_cells.clear();
  for (auto& c : b.cur.cells)
    if (int y = b.py + c.y; y >= 0) {
      low = std::max(low, y), hid &= y < b.hidden, b.fx_cells.push_back({b.px + c.x, y});
      if (!drop_hidden || y >= b.hidden) b.cell[y * b.w + b.px + c.x] = b.cur.colour;
    }
  b.pieces++, b.hold_used = false, b.active = false;
  if (b.spec.contains("soft")) { // soft rows of the last press, credited now: 2 or more, every other one from level 29
    const json& sp = b.spec["soft"];
    if (b.soft_n >= 2) add(b, (level(b) - b.base >= 29 ? b.soft_n / 2 : b.soft_n) * b.spec.value("soft_points", 1));
    b.soft_n = 0, b.soft_wait = sp.value("release_after_lock", false);
  }
  if (hid || overlap) return top_out(b), 0; // "topout": "lock_overlap": a piece locking into the stack ends the game
  std::vector<int> full;
  for (int y = 0; y < b.h; y++)
    if (std::all_of(b.cell.begin() + y * b.w, b.cell.begin() + (y + 1) * b.w, [](int c) { return c != 0; })) full.push_back(y);
  int n = (int)full.size();
  b.pc = n && std::count(b.cell.begin(), b.cell.end(), 0) == (long long)(b.h - n) * b.w; // every filled cell is in a full row
  if (b.frame_mode && b.spec.contains("clear_seq")) { // the rows go in steps from the middle out; lines and points when they drop
    if (!n) return danger(b), next_piece(b, low), 0;
    const json& cs = b.spec["clear_seq"];
    int al = std::max(1, cs.value("align", 4)), t = b.frames + cs.value("align_offset", 2);
    while (t % al) t++;
    return b.fire_rows = full, b.clear_n = n, b.clear_at = t, n;
  }
  credit(b, n);
  // the rows fire first ("clear_frames"; four rows: "hit_stop" + an 8-frame flash + "full_firing_frames"), then go
  int len = !b.frame_mode || !n ? 0 : n >= 4 && b.spec.value("full_firing_frames", 0) > 0 ? b.spec.value("hit_stop", 0) + 8 + b.spec.value("full_firing_frames", 0) : b.spec.value("clear_frames", 0);
  if (len > 0) return b.fire_rows = full, b.fire_t = b.fire_len = len, n;
  clear_rows(b);
  next_piece(b, n ? -1 : low);
  return n;
}

int GridBoard::drop(BoardState& b) {
  b.ev.push_back("hard_drop");
  while (down(b)) add(b, b.spec.value("hard_points", 1));
  return lock(b);
}

int GridBoard::frames_in(BoardState& b, double dt) {
  b.frame_acc += dt * 60;
  int n = (int)(b.frame_acc + 1e-4);
  b.frame_acc -= n;
  return n;
}

bool GridBoard::log_on = true;
bool GridBoard::log_print = false;

static void pp_log(const char* f, ...) {
  if (!GridBoard::log_on) return;
  char t[256];
  va_list a;
  va_start(a, f);
  vsnprintf(t, sizeof t, f, a);
  va_end(a);
  log_line("%s", t);
  if (GridBoard::log_print) printf("      %s\n", t);
}

int GridBoard::pop_marks(const std::vector<int>& c, int w, int h, int run, int top, int garbage, std::vector<char>& mark, std::vector<int>* sizes, int* colours) {
  mark.assign(c.size(), 0);
  int n = 0, mask = 0;
  if (garbage < 0) {
    for (int y = top; y < h; y++)
      for (int x = 0; x < w; x++) {
        int v = c[y * w + x];
        if (!v) continue;
        int r = 1, d = 1;
        while (x + r < w && c[y * w + x + r] == v) r++;
        while (y + d < h && c[(y + d) * w + x] == v) d++;
        if (r >= run) for (int i = 0; i < r; i++) mark[y * w + x + i] = 1;
        if (d >= run) for (int i = 0; i < d; i++) mark[(y + i) * w + x] = 1;
      }
    return (int)std::count(mark.begin(), mark.end(), 1);
  }
  std::vector<char> seen(c.size(), 0);
  std::vector<int> grp;
  for (int i = top * w; i < (int)c.size(); i++) {
    int v = c[i];
    if (!v || v == garbage || seen[i]) continue;
    grp.assign(1, i), seen[i] = 1;
    for (size_t k = 0; k < grp.size(); k++) {
      int j = grp[k], x = j % w, y = j / w;
      int nb[4] = {x > 0 ? j - 1 : -1, x + 1 < w ? j + 1 : -1, y > top ? j - w : -1, y + 1 < h ? j + w : -1};
      for (int q : nb)
        if (q >= 0 && !seen[q] && c[q] == v) seen[q] = 1, grp.push_back(q);
    }
    if ((int)grp.size() < run) continue;
    for (int j : grp) mark[j] = 1;
    n += (int)grp.size(), mask |= 1 << v;
    if (sizes) sizes->push_back((int)grp.size());
  }
  if (n)
    for (int i = top * w; i < (int)c.size(); i++) {
      int x = i % w, y = i / w;
      if (c[i] == garbage && ((x > 0 && mark[i - 1] == 1) || (x + 1 < w && mark[i + 1] == 1) || (y > top && mark[i - w] == 1) || (y + 1 < h && mark[i + w] == 1))) mark[i] = 2;
    }
  if (colours) *colours = std::popcount((unsigned)mask);
  return n;
}

static void pp_drop_all(std::vector<int>& c, int w, int h, BoardState* b) {
  for (int x = 0; x < w; x++) {
    int to = h - 1;
    for (int y = h - 1; y >= 0; y--)
      if (c[y * w + x]) std::swap(c[to * w + x], c[y * w + x]), to--;
    if (b) for (int y = to; y >= 0; y--) c[y * w + x] = 1 + (int)GridBoard::roll(*b, (uint32_t)b->ncol);
  }
}

int GridBoard::pop_points(const json& p, int step, const std::vector<int>& sizes, int colours, int popped) {
  auto at = [&](const char* k, int i) { json t = p.value(k, json::array()); return t.empty() ? 0 : t[std::clamp(i, 0, (int)t.size() - 1)].get<int>(); };
  int bonus = at("chain_power", step - 1) + at("colour_bonus", colours - 1);
  for (int z : sizes) bonus += at("group_bonus", z - p.value("run", 4));
  return 10 * popped * std::clamp(bonus, 1, 999);
}

int GridBoard::garbage_rate(const BoardState& b) {
  const json& p = b.spec["pop"];
  json m = p.value("margin", json::object());
  int r = p.value("rate", 70);
  double t = b.frames / 60.0 - m.value("start_s", 96.0);
  if (t >= 0)
    for (int k = 0, n = 1 + (int)(t / std::max(1.0, m.value("every_s", 16.0))); k < n && r > 1; k++) r = std::max(1, (int)floor(r * m.value("factor", 0.75)));
  return r;
}

int GridBoard::garbage_of(int points, int rate, int& carry) {
  int raw = points + carry;
  carry = raw % std::max(1, rate);
  return raw / std::max(1, rate);
}

std::vector<int> GridBoard::tray_icons(const json& p, int n, bool* plus) {
  std::vector<int> out;
  json icons = p.value("icons", json::array());
  for (int i = (int)icons.size() - 1; i >= 0; i--)
    for (int v = icons[i][0].get<int>(); n >= v && out.size() < 6;) out.push_back(i), n -= v;
  if (plus) *plus = n > 0;
  return out;
}

static std::string pp_name(const json& s, const char* k, int step) {
  json t = s.value(k, json::array());
  return t.empty() ? "" : t[std::clamp(step - 1, 0, (int)t.size() - 1)].get<std::string>();
}

static bool pp_pop(BoardState& b) {
  const json& p = b.spec["pop"];
  std::vector<int> sizes;
  int colours = 0, n = GridBoard::pop_marks(b.cell, b.w, b.h, p.value("run", 4), b.hidden, p.value("garbage", 8), b.popping, &sizes, &colours);
  if (!n) return false;
  b.chain++, b.pops += (int)sizes.size(), b.best_chain = std::max(b.best_chain, b.chain);
  int pts = GridBoard::pop_points(p, b.chain, sizes, colours, n);
  add(b, pts);
  int made = GridBoard::garbage_of(pts + (b.chain == 1 ? b.soft_pend : 0), GridBoard::garbage_rate(b), b.carry);
  if (b.chain == 1) b.soft_pend = 0;
  if (b.allclear) made += p.value("allclear", 30), b.allclear = false, b.ev.push_back("allclear_used");
  int had = b.tray, off = std::min(made, b.tray), send = made - off;
  b.tray -= off;
  if (off) b.ev.push_back("garbage_offset"), b.fx_off = 30, b.off_n = off, pp_log("offset cancelled=%d surplus=%d", off, send);
  if (off && had >= p.value("full_block", 12) && !b.tray) b.full_blocks++;
  if (send && b.foe) b.foe->tray += send;
  if (send) b.sent += send, b.fx_send = off ? 40 : 30, b.send_n = send, b.ev.push_back("garbage_send"), pp_log("garbage sent=%d chain=%d", send, b.chain);
  if (b.chain == 1) b.last_fire = b.frames;
  for (int z : sizes) {
    b.ev.push_back("pop");
    if (z >= 6) b.ev.push_back("pop_big");
    pp_log("pop group=%d chain=%d frame=%d", z, b.chain, b.frames);
  }
  b.ev.push_back("chain");
  pp_log("chain step=%d pitch=%d", b.chain, std::min(2 * (b.chain - 1), 14));
  std::string spell = b.chain < 2 ? "" : b.spec.value("ability", "") != "" ? b.spec.value("ability", "") : pp_name(p, "spells", b.chain);
  b.call = {std::to_string(b.chain) + " CHAIN"};
  if (!spell.empty()) b.call.push_back(spell);
  b.call_t = p.value("call_frames", 60);
  if (b.chain >= 2) b.ev.push_back("voice"), pp_log("voice step=%d clip=voice_line actor=%s", std::min(b.chain, 7), b.spec.value("actor", "arlo").c_str());
  b.ph = 2, b.ph_t = p.value("pop_frames", 20), b.pop_at = b.frames, b.fx_hit = n >= 6 || b.chain >= 4 ? 6 : 4;
  return true;
}

static void pp_garbage(BoardState& b) {
  const json& p = b.spec["pop"];
  int n = std::min(b.tray, p.value("cap", 30)), g = p.value("garbage", 8);
  b.tray -= n;
  std::vector<int> k(b.w, n / b.w), cols(b.w);
  for (int x = 0; x < b.w; x++) cols[x] = x;
  for (int i = 0; i < n % b.w; i++) {
    b.aux_rng = b.aux_rng * 1664525u + 1013904223u;
    std::swap(cols[i], cols[i + (b.aux_rng >> 8) % (uint32_t)(b.w - i)]);
    k[cols[i]]++;
  }
  b.fx_cells.clear();
  for (int x = 0; x < b.w; x++) {
    int y = 0;
    while (y < b.h && !b.cell[y * b.w + x]) y++;
    for (y--; k[x] > 0 && y >= 0; k[x]--, y--) b.cell[y * b.w + x] = g, b.fx_cells.push_back({x, y});
  }
  b.dropped = true, b.land_rows = (n + b.w - 1) / b.w, b.fx_land = 10, b.ev.push_back("garbage_land");
  b.fx_quake = 9, b.quake_amp = b.land_rows >= 3 ? 4 : 2, b.thuds = b.land_rows, b.thud_t = 0;
  pp_log("garbage land rows=%d remaining=%d", b.land_rows, b.tray);
}

static void pp_pop_frame(BoardState& b) {
  const json& p = b.spec["pop"];
  if (b.ph == 2 && b.fx_hit > 0) return void(b.fx_hit--);
  if (--b.ph_t > 0) return;
  if (b.ph == 2) {
    for (size_t i = 0; i < b.cell.size() && i < b.popping.size(); i++)
      if (b.popping[i]) b.cell[i] = 0;
    b.popping.clear(), b.ph = 1, b.ph_t = p.value("fall_wait", 2), b.joined.assign(b.cell.size(), 0);
    return;
  }
  if (b.ph == 3) {
    pp_garbage(b), b.ph = 1, b.ph_t = p.value("land_frames", 8);
    return;
  }
  bool moved = false;
  for (int y = b.h - 2; y >= 0; y--)
    for (int x = 0; x < b.w; x++)
      if (b.cell[y * b.w + x] && !b.cell[(y + 1) * b.w + x]) {
        std::swap(b.cell[y * b.w + x], b.cell[(y + 1) * b.w + x]), moved = true;
        if (b.joined.size() == b.cell.size()) b.joined[(y + 1) * b.w + x] = 1, b.joined[y * b.w + x] = 0;
      }
  if (moved) {
    b.fell = true, b.ph_t = p.value("split_frames", 2);
    return;
  }
  if (b.fell) {
    b.fell = false, b.fx_join = 5, b.fx_land = 10, b.ev.push_back("land"), b.fx_cells.clear();
    int n = 0, gar = p.value("garbage", 8), big = 0;
    for (int i = 0; i < (int)b.joined.size(); i++)
      if (b.joined[i]) {
        int x = i % b.w, y = i / b.w, c = b.cell[i];
        bool nb = false;
        for (glm::ivec2 d : {glm::ivec2(1, 0), glm::ivec2(-1, 0), glm::ivec2(0, 1), glm::ivec2(0, -1)})
          nb |= x + d.x >= 0 && x + d.x < b.w && y + d.y >= b.hidden && y + d.y < b.h && b.cell[(y + d.y) * b.w + x + d.x] == c;
        n++, b.fx_cells.push_back({x, y}), b.joined[i] = nb && c != gar;
      }
    std::vector<char> m;
    std::vector<int> sizes;
    GridBoard::pop_marks(b.cell, b.w, b.h, p.value("run", 4), b.hidden, gar, m, &sizes, nullptr);
    for (int z : sizes) big = std::max(big, z);
    pp_log("fall settled=%d next_group=%d", n, big);
  }
  if (int gap = b.pop_at + p.value("step_gap", 24) - b.frames; b.chain && gap > 0) {
    b.ph_t = gap;
    return;
  }
  if (pp_pop(b)) return;
  if (b.chain && std::all_of(b.cell.begin(), b.cell.end(), [](int c) { return !c; })) {
    b.allclear = true, b.perfects++, b.fx_clear = p.value("clear_frames", 90), b.ev.push_back("perfect_clear");
    pp_log("allclear bonus=%d", p.value("allclear", 30));
  }
  if (b.chain) b.ev.push_back("chain_end");
  if (b.chain && !b.rival && b.foe && b.spec.value("boss", false)) pp_log("boss chain=%d at=%d", b.chain, b.frames);
  if (!b.chain && !b.dropped && b.tray > 0) {
    b.ph = 3, b.ph_t = b.fx_warn = p.value("warn_frames", 12), b.ev.push_back("garbage_warn");
    return;
  }
  b.ph = 0, b.dropped = false;
  next_piece(b);
}

static void clear_frame(BoardState& b) { // one frame of "clear_seq": erase steps, then the drop, then the next piece
  const json& cs = b.spec["clear_seq"];
  int f = b.frames - b.clear_at, sf = std::max(1, cs.value("step_frames", 4)), steps = cs.value("steps", 5);
  if (f >= 0 && f % sf == 0 && f / sf < steps) {
    if (const json& col = cs.value("columns", json::array()); f / sf < (int)col.size())
      for (int y : b.fire_rows)
        for (auto& x : col[f / sf]) b.cell[y * b.w + x.get<int>()] = 0;
    b.white = b.clear_n >= cs.value("flash_rows_min", 4), b.ev.push_back("clear_step");
  }
  if (f == cs.value("drop_after_first", 18)) {
    for (int y : b.fire_rows) // top to bottom: each removed row lets the rows above it down one
      for (int r = y; r > 0; r--) std::copy(b.cell.begin() + (r - 1) * b.w, b.cell.begin() + r * b.w, b.cell.begin() + r * b.w);
    for (size_t i = 0; i < b.fire_rows.size(); i++) std::fill(b.cell.begin() + i * b.w, b.cell.begin() + (i + 1) * b.w, 0);
    credit(b, b.clear_n), b.fire_rows.clear(), danger(b), b.ev.push_back("drop");
  }
  if (f >= cs.value("end_after_first", 22)) b.clear_at = -1, b.ev.push_back("spawn"), next_piece(b);
}

void GridBoard::frame(BoardState& b, const bool k[BK_N]) {
  if (b.over) return;
  b.frames++, b.white = false, b.ev.clear(), b.call_t -= b.call_t > 0, b.qt_t -= b.qt_t > 0;
  if (b.ready_t > 0) return void(b.ready_t--);
  bool e[BK_N];
  for (int i = 0; i < BK_N; i++) e[i] = k[i] && !b.prev[i], b.prev[i] = k[i];
  if (e[BK_NEXT] && b.spec.value("next_toggle", false)) b.next_hidden = !b.next_hidden; // the box empties; the deal is unchanged
  if (b.smother_t >= 0) { // Smothered: 60 frames; "curtain": rows down the well, confirm (E or R) only once it is full
    ++b.smother_t;
    if (!b.spec.contains("curtain")) { if (b.smother_t >= b.spec.value("smother_frames", 60)) b.over = true; return; }
    const json& c = b.spec["curtain"];
    int full = c.value("delay_frames", 16) + c.value("rows", 20) * std::max(1, c.value("row_frames", 4));
    if (b.smother_t == full) b.ev.push_back("curtain_full");
    if (b.smother_t >= full + c.value("hold_frames", 133) || (curtain_full(b) && (e[BK_CW] || e[BK_PAUSE]))) b.over = true;
    return;
  }
  if (b.clear_at >= 0) clear_frame(b);
  else if (b.ph) pp_pop_frame(b);
  else if (b.fire_t > 0 && --b.fire_t == 0) clear_rows(b), b.fire_rows.clear(), next_piece(b);
  else if (b.entry_t > 0 && --b.entry_t == 0 && !spawn(b)) top_out(b);
  if (b.smother_t >= 0) return;
  if (b.wait_t > 0) b.wait_t = e[BK_SOFT] ? 0 : b.wait_t - 1; // the first piece hangs; Down ends it
  for (int a : {BK_HARD, BK_CW, BK_CCW, BK_HOLD}) // one press kept for the piece's first free frame ("buffer_frames")
    if (e[a]) b.buf = a, b.buf_t = std::max(1, b.spec.value("buffer_frames", 0));
  // held directions: a press acts at once, then after "das" frames every "arr"; "carry_repeat" keeps the count through the gap
  int das = b.spec.value("das", 13), arr = std::max(1, b.spec.value("arr", 4)), soft_rate = b.spec.value("soft_rate", 0), shift = 0;
  bool carry = b.spec.value("carry_repeat", false), go[3] = {}, nes = b.spec.value("das_mode", "") == "nes", fresh = false;
  const json* sp = b.spec.contains("soft") ? &b.spec["soft"] : nullptr;
  if (nes) { // one charge: counts only on controllable frames, frozen (never reset) between pieces; blocked = full, retried each frame
    int d = e[BK_LEFT] ? -1 : e[BK_RIGHT] ? 1 : k[BK_LEFT] && k[BK_RIGHT] ? b.das_n[1] : k[BK_LEFT] ? -1 : k[BK_RIGHT] ? 1 : 0;
    if (d && e[d < 0 ? BK_LEFT : BK_RIGHT]) b.das_n[0] = 0, shift = b.active ? d : 0, fresh = true;
    else if (d && b.active && !b.wait_t && ++b.das_n[0] >= das) shift = d;
    b.das_n[1] = d;
  } else
    for (int d = 0; d < (soft_rate ? 2 : 3); d++)
      if (!k[d]) continue;
      else if (e[d]) go[d] = true, b.das_n[d] = das;
      else if (!b.active && !carry) b.das_n[d] = das;
      else if (--b.das_n[d] <= 0 && b.active) go[d] = true, b.das_n[d] = arr;
  if (sp) { // "soft": a press counts from its own frame; released, its rows are forgotten (and a held-over press may go again)
    if (e[BK_SOFT]) b.soft_t = -1, b.soft_n = 0;
    if (!k[BK_SOFT]) b.soft_n = 0, b.soft_wait = false;
  }
  if (!b.active) { if (b.buf >= 0 && --b.buf_t <= 0) b.buf = -1; return; }
  int a = b.buf;
  b.buf = -1;
  if (shift) { // "das_mode": "nes" slides before it turns, so a turn that frees a blocked slide lets it go the next frame
    bool ok = move(b, shift);
    if (!ok) b.das_n[0] = das;
    else if (!fresh) b.das_n[0] = das - arr;
  }
  if (a == BK_CW || a == BK_CCW) turn(b, a == BK_CW ? 1 : -1);
  else if (a == BK_HOLD) { hold(b); if (!b.active) return; }
  if (go[0]) move(b, -1);
  if (go[1]) move(b, 1);
  if (a == BK_HARD && b.spec.value("hard_drop", true)) return void(drop(b));
  if (sp) { // Down alone ("only_down"): its first row "start_frames" after the press, then every "soft_rate"; gravity waits meanwhile
    bool on = k[BK_SOFT] && !b.soft_wait && !b.wait_t && !(sp->value("only_down", true) && (k[BK_LEFT] || k[BK_RIGHT]));
    bool quick = gravity_frames(b) < soft_rate, failed = false; // gravity is the quicker: it moves, and its rows count as the press's
    int st = sp->value("start_frames", 3);
    if (on && !quick) {
      if (++b.soft_t >= st && (b.soft_t - st) % std::max(1, soft_rate) == 0) { if (down(b)) b.soft_n++; else failed = true; }
      b.g_t = 0;
    } else if (!b.wait_t && ++b.g_t >= gravity_frames(b)) {
      b.g_t = 0;
      if (down(b)) b.soft_n += on;
      else failed = true;
    }
    if (failed) lock(b);
    return;
  }
  if (go[2] && down(b)) add(b, b.spec.value("soft_points", 1)), b.lock_t = 0, b.spun = false, b.ev.push_back("soft_step");
  bool soft = soft_rate && k[BK_SOFT] && !(b.spec.value("soft_only_down", false) && (k[BK_LEFT] || k[BK_RIGHT])), fell = false, failed = false;
  if (!b.wait_t && ++b.g_t >= (soft ? std::min(gravity_frames(b), soft_rate) : gravity_frames(b))) {
    b.g_t = 0;
    if ((fell = down(b))) b.lock_t = 0, b.spun = false;
    else failed = true;
    if (fell && soft) add(b, b.spec.value("soft_points", 1)), b.soft_pend += b.spec.value("soft_points", 1), b.ev.push_back("soft_step");
  }
  if (!fits(b, b.cur, b.px, b.py + 1)) { // on the ground: "lock_frames" there (0: the next row it cannot fall)
    int lf = b.spec.value("lock_frames", 0);
    if (lf ? ++b.lock_t >= lf || (soft && b.spec.value("soft_lock", false)) : failed) lock(b);
  }
}

// runs of `run` or more in a row or a column; the cells cleared, gravity, then refill (b non-null) until still
static int cascade(std::vector<int>& c, int w, int h, int run, BoardState* b) {
  int total = 0, chain = 0;
  std::vector<char> mark;
  for (int n; (n = GridBoard::pop_marks(c, w, h, run, 0, -1, mark, nullptr, nullptr)) > 0;) {
    chain++, total += n;
    if (b) b->score += n * b->points[0] * chain, b->best_chain = std::max(b->best_chain, chain);
    for (size_t i = 0; i < c.size(); i++)
      if (mark[i]) c[i] = 0;
    pp_drop_all(c, w, h, b);
  }
  return total;
}

int GridBoard::resolve(BoardState& b) {
  int n = cascade(b.cell, b.w, b.h, b.run, &b);
  b.matches += n;
  return n;
}

int GridBoard::gain(const BoardState& b, int x1, int y1, int x2, int y2) {
  if (x1 < 0 || y1 < 0 || x2 < 0 || y2 < 0 || x1 >= b.w || x2 >= b.w || y1 >= b.h || y2 >= b.h || abs(x1 - x2) + abs(y1 - y2) != 1) return 0;
  std::vector<int> c = b.cell;
  std::swap(c[y1 * b.w + x1], c[y2 * b.w + x2]);
  return cascade(c, b.w, b.h, b.run, nullptr);
}

bool GridBoard::swap(BoardState& b, int x1, int y1, int x2, int y2) {
  if (!gain(b, x1, y1, x2, y2)) return false;
  std::swap(b.cell[y1 * b.w + x1], b.cell[y2 * b.w + x2]);
  b.moves--; // counts down only when a limit is set (see step)
  resolve(b);
  return true;
}

std::vector<int> GridBoard::word_check(const std::string& answer, const std::string& guess) {
  std::vector<int> r(guess.size(), 0);
  std::string left = answer;
  for (size_t i = 0; i < guess.size(); i++)
    if (i < answer.size() && guess[i] == answer[i]) r[i] = 2, left[i] = '*';
  for (size_t i = 0; i < guess.size(); i++)
    if (!r[i])
      if (size_t at = left.find(guess[i]); at != std::string::npos) r[i] = 1, left[at] = '*';
  return r;
}

bool GridBoard::guess(BoardState& b, const std::string& word) {
  if (b.over || std::find(b.words.begin(), b.words.end(), word) == b.words.end()) return false;
  b.guesses.push_back(word);
  if (word == b.answer) b.solved++, b.over = true;
  else if ((int)b.guesses.size() >= b.tries) b.over = true;
  return true;
}

std::string GridBoard::pick_word(const BoardState& b) {
  for (auto& c : b.words) {
    bool ok = true;
    for (auto& g : b.guesses) ok &= word_check(c, g) == word_check(b.answer, g); // what the player saw about g
    if (ok) return c;
  }
  return "";
}

void GridBoard::place(const BoardState& b, int& best_x, int& best_rot, int& cleared, int& holes, double* score) {
  double best = -1e9;
  BoardPiece p = b.cur;
  for (int r = 0; r < 4; r++, p = turned(p)) {
    int lo = 99, hi = 0; // a box piece may sit inside its box: x from -lo
    for (auto& c : p.cells) lo = std::min(lo, c.x), hi = std::max(hi, c.x);
    for (int x = -lo; x + hi < b.w; x++) {
      if (!fits(b, p, x, 0)) continue;
      int y = 0;
      while (fits(b, p, x, y + 1)) y++;
      BoardState t;
      t.w = b.w, t.h = b.h, t.cell = b.cell;
      for (auto& c : p.cells)
        if (y + c.y >= 0) t.cell[(y + c.y) * b.w + x + c.x] = 1; // an origin-relative piece may reach above row 0
      int rows = clear_rows(t), agg = 0, hol = 0, bump = 0, last = -1;
      for (int cx = 0; cx < b.w; cx++) {
        int top = 0;
        while (top < b.h && !t.cell[top * b.w + cx]) top++;
        for (int yy = top; yy < b.h; yy++) hol += !t.cell[yy * b.w + cx];
        agg += b.h - top;
        if (last >= 0) bump += abs(last - (b.h - top));
        last = b.h - top;
      }
      double s = rows * 12 - hol * 7 - agg * 0.5 - bump * 0.35 - (b.h - y) * 0.2;
      if (s > best) best = s, best_x = x, best_rot = r, cleared = rows, holes = hol;
    }
  }
  if (score) *score = best;
}

static const int PP_DX[4] = {0, 1, 0, -1}, PP_DY[4] = {-1, 0, 1, 0};

static int pp_top(const std::vector<int>& c, int w, int h, int x) {
  int y = 0;
  while (y < h && !c[y * w + x]) y++;
  return y - 1;
}

static void pp_drop(std::vector<int>& c, int w, int h, int x, int ori, int a, int z) {
  int x2 = x + PP_DX[ori];
  if (x2 == x) {
    int y = pp_top(c, w, h, x);
    if (y >= 0) c[y * w + x] = ori == 0 ? a : z;
    if (y >= 1) c[(y - 1) * w + x] = ori == 0 ? z : a;
    return;
  }
  if (int y = pp_top(c, w, h, x); y >= 0) c[y * w + x] = a;
  if (int y = pp_top(c, w, h, x2); y >= 0) c[y * w + x2] = z;
}

static int pp_chain(std::vector<int>& c, int w, int h, int top, const json& p, int* pts) {
  int chain = 0, colours = 0, run = p.value("run", 4), g = p.value("garbage", 8);
  std::vector<char> mark;
  std::vector<int> sizes;
  for (int n; sizes.clear(), (n = GridBoard::pop_marks(c, w, h, run, top, g, mark, &sizes, &colours)) > 0;) {
    chain++;
    if (pts) *pts += GridBoard::pop_points(p, chain, sizes, colours, n);
    for (size_t i = 0; i < c.size(); i++)
      if (mark[i]) c[i] = 0;
    pp_drop_all(c, w, h, nullptr);
  }
  return chain;
}

static int pp_height(const std::vector<int>& c, int w, int h, int x) { return h - 1 - pp_top(c, w, h, x); }

static double pp_eval(const BoardState& b, const std::vector<int>& c, const json& wt, int* pot_out) {
  const json& p = b.spec["pop"];
  int w = b.w, h = b.h, g = p.value("garbage", 8), conn = 0, sum = 0, bump = 0, pot = 0;
  for (int i = 0; i < (int)c.size(); i++)
    if (c[i] && c[i] != g) {
      int x = i % w;
      conn += (x + 1 < w && c[i + 1] == c[i]) + (i + w < (int)c.size() && c[i + w] == c[i]);
    }
  for (int x = 0; x < w; x++) sum += pp_height(c, w, h, x), bump += x ? abs(pp_height(c, w, h, x) - pp_height(c, w, h, x - 1)) : 0;
  std::vector<int> t;
  for (int x = 0; x < w; x++) {
    int y = pp_top(c, w, h, x);
    if (y < 1) continue;
    int near[3] = {y + 1 < h ? c[(y + 1) * w + x] : 0, x > 0 ? c[y * w + x - 1] : 0, x + 1 < w ? c[y * w + x + 1] : 0};
    for (int col : near) {
      if (!col || col == g) continue;
      for (int k = 1; k <= 2; k++) {
        t = c;
        for (int i = 0; i < k; i++) t[(y - i) * w + x] = col;
        pot = std::max(pot, pp_chain(t, w, h, b.hidden, p, nullptr));
      }
    }
  }
  int mid = pp_height(c, w, h, b.spec.contains("danger") && b.spec["danger"].contains("column") ? b.spec["danger"]["column"][0].get<int>() : w / 2);
  double danger = mid >= h - 2 ? 1000 : mid >= wt.value("danger_from", 8) ? (mid - wt.value("danger_from", 8) + 1) * wt.value("danger", 60.0) : 0;
  if (pot_out) *pot_out = pot;
  return conn * wt.value("conn", 10.0) + pot * pot * wt.value("pot", 25.0) - sum * wt.value("height", 2.0) - bump * wt.value("bump", 3.0) - danger;
}

std::vector<glm::ivec2> GridBoard::pair_moves(const BoardState& b) {
  std::vector<glm::ivec2> out;
  for (int ori = 0; ori < 4; ori++)
    for (int x = 0; x < b.w; x++) {
      if (x + PP_DX[ori] < 0 || x + PP_DX[ori] >= b.w) continue;
      BoardPiece t = b.cur;
      if (!t.orient.empty()) t.ori = ori, t.cells = t.orient[ori];
      bool ok = true;
      for (int xx = std::min(x, b.px); xx <= std::max(x, b.px) && ok; xx++) ok = fits(b, t, xx, b.py) || fits(b, t, xx, b.py - 1);
      if (ok) out.push_back({x, ori});
    }
  return out;
}

void GridBoard::pair_ai(BoardState& b, std::string* why) {
  b.ai_soft = false;
  if (!b.active || b.smother_t >= 0 || b.over || b.cur.cols.size() < 2) return;
  const json& pr = b.ai;
  auto rnd = [&](int n) { b.bot_rng = b.bot_rng * 1664525u + 1013904223u; return n > 0 ? (int)((b.bot_rng >> 8) % (uint32_t)n) : 0; };
  if (b.goal_x == NO_PLAN) {
    const json& p = b.spec["pop"];
    json wt = b.spec.value("ai", json::object());
    std::vector<glm::ivec2> mv = pair_moves(b);
    json habit = pr.value("habit", json::object());
    bool in_habit = b.pieces < habit.value("pairs", 0);
    if (in_habit) {
      std::vector<glm::ivec2> keep;
      json cols = habit.value("cols", json::array());
      for (auto& m : mv) {
        auto has = [&](int x) { for (auto& c : cols) if (c.get<int>() == x) return true; return cols.empty(); };
        if (has(m.x) && has(m.x + PP_DX[m.y])) keep.push_back(m);
      }
      if (!keep.empty()) mv = keep;
    }
    int tall = 0;
    for (int x = 0; x < b.w; x++) tall = std::max(tall, pp_height(b.cell, b.w, b.h, x));
    if (pr.value("reach_check", false) && tall >= b.h - b.hidden - 4) {
      int gap0 = std::max(1, (int)lround(60.0 / std::max(0.5, pr.value("moves", 4.0)))), lead = pr.value("delay", 20) + pr.value("jitter", 0);
      std::vector<glm::ivec2> safe;
      for (auto& m : mv) {
        int steps = std::abs(m.x - b.px) + std::min((m.y - b.cur.ori + 4) % 4, (b.cur.ori - m.y + 4) % 4), y = b.py + (lead + steps * gap0) / std::max(1, gravity_frames(b)) + 1;
        BoardPiece t = b.cur;
        if (!t.orient.empty()) t.ori = m.y, t.cells = t.orient[m.y];
        while (y > b.py && !fits(b, t, b.px, y)) y--;
        bool ok = true;
        for (int xx = std::min(m.x, b.px); xx <= std::max(m.x, b.px) && ok; xx++) ok = fits(b, t, xx, y);
        if (ok) safe.push_back(m);
      }
      if (!safe.empty()) mv = safe;
    }
    int target = pr.value("target", 3), maxh = 0, counter = pr.value("counter", 0);
    for (int x = 0; x < b.w; x++) maxh = std::max(maxh, pp_height(b.cell, b.w, b.h, x));
    bool forced = maxh >= wt.value("forced_height", 10) || maxh + b.tray / b.w >= wt.value("forced_height", 10);
    bool countering = counter > 0 && b.tray >= counter;
    int every = pr.value("fire_every", 0), fire_min = pr.value("fire_min", target);
    bool timer = every > 0 && b.frames - b.last_fire >= every;
    std::vector<double> val(mv.size());
    std::vector<int> chains(mv.size()), pots(mv.size());
    std::vector<int> t;
    for (size_t i = 0; i < mv.size(); i++) {
      t = b.cell;
      pp_drop(t, b.w, b.h, mv[i].x, mv[i].y, b.cur.cols[0], b.cur.cols[1]);
      int pts = 0, ch = pp_chain(t, b.w, b.h, b.hidden, p, &pts);
      double v = pp_eval(b, t, wt, &pots[i]);
      if (in_habit && habit.value("flat", false)) {
        int hi = 0;
        for (int x = 0; x < b.w; x++) hi = std::max(hi, pp_height(t, b.w, b.h, x));
        v = -hi * 20.0 + v * 0.1;
      }
      if (ch > 0 && std::all_of(t.begin(), t.end(), [](int c) { return !c; })) v += pr.value("allclear", wt.value("allclear", 0.0));
      if (ch > 0) v += ch >= target || forced || countering || (timer && ch >= fire_min) ?wt.value("fire", 10000.0) + ch * wt.value("fire_step", 1000.0) + pts * 0.01 : -wt.value("premature", 150.0) * (target - ch);
      if (pp_height(t, b.w, b.h, b.spec.contains("danger") && b.spec["danger"].contains("column") ? b.spec["danger"]["column"][0].get<int>() : b.w / 2) >= b.h - 1) v -= 1e6;
      val[i] = v, chains[i] = ch;
    }
    size_t best = 0;
    for (size_t i = 1; i < mv.size(); i++)
      if (val[i] > val[best]) best = i;
    bool miss = false;
    if (!mv.empty() && b.ai_gap >= 4 && rnd(1000) < (int)(pr.value("misdrop", 0.0) * 1000)) {
      best = rnd((int)mv.size());
      for (int k = 0; k < 2; k++)
        if (size_t o = rnd((int)mv.size()); val[o] > val[best]) best = o;
      miss = true, b.ai_gap = 0;
    } else b.ai_gap++;
    if (mv.empty()) b.goal_x = b.px, b.goal_rot = b.cur.ori, b.plan_chain = 0;
    else b.goal_x = mv[best].x, b.goal_rot = mv[best].y, b.plan_chain = chains[best];
    b.think_t = pr.value("delay", 20) + (pr.value("jitter", 0) > 0 ? rnd(pr.value("jitter", 0) + 1) : 0), b.act_cd = 0, b.bot_mark = 0;
    b.jitter = pr.value("soft_jitter", false) ? rnd(3) : 0;
    if (why) {
      static const char* ORI[4] = {"upright", "partner right", "flipped", "partner left"};
      char tx[200];
      if (b.plan_chain) snprintf(tx, sizeof tx, "set the pair at column %d %s: it fires a %d chain%s", b.goal_x + 1, ORI[b.goal_rot & 3], b.plan_chain, countering ? " to cancel the tray" : forced ? " before the stack tops out" : "");
      else snprintf(tx, sizeof tx, "set the pair at column %d %s: build toward a %d chain (best trigger now %d)%s", b.goal_x + 1, ORI[b.goal_rot & 3], target, mv.empty() ? 0 : pots[best], miss ? ", a slip" : "");
      *why = tx;
    }
  }
  if (b.think_t > 0) return void(b.think_t--);
  b.ai_soft = b.jitter == 1;
  if (b.act_cd > 0) return void(b.act_cd--);
  int gap = std::max(1, (int)lround(60.0 / std::max(0.5, pr.value("moves", 4.0))));
  if (b.cur.ori != b.goal_rot) {
    int d = (b.goal_rot - b.cur.ori + 4) % 4 == 3 ? -1 : 1;
    if (!GridBoard::turn(b, d) && ++b.bot_mark > 2) b.goal_rot = b.cur.ori, b.refused++;
    b.act_cd = std::min(gap, b.spec.value("quick_turn", 12)) - 1;
    return;
  }
  if (b.px != b.goal_x) {
    if (!GridBoard::move(b, b.goal_x < b.px ? -1 : 1)) b.goal_x = b.px, b.refused++;
    b.act_cd = gap - 1;
    return;
  }
  b.ai_soft = b.jitter != 2;
}

void GridBoard::versus(BoardState& b, const json& spec, int stage, int eased, uint32_t seed) {
  const json& lad = spec["ladder"];
  stage = std::clamp(stage, 1, (int)lad.size());
  const json& st = lad[stage - 1];
  json s = spec;
  s.erase("ladder"), s.erase("auto"), s.erase("new_player");
  s["colours"] = st.value("colours", 4), s["fall_rows"] = st["fall"], s["eased"] = eased, s["seed"] = (int)(seed & 0x7fffffff), s["actor"] = spec.value("player_id", "arlo");
  s["opponent"] = st.value("name", ""), s["tint"] = st.value("tint", "#202838"), s["habit_label"] = st.value("habit", json::object()).value("label", ""), s["boss"] = stage == (int)lad.size();
  s["taunt"] = st.value("taunt", ""), s["stages"] = (int)lad.size();
  json rs = s;
  rs["actor"] = st.value("id", ""), rs["ability"] = st.value("ability", ""), rs["voice_pitch"] = st.value("voice_pitch", 0);
  make(b, s);
  b.rival = std::make_shared<BoardState>();
  make(*b.rival, rs);
  b.foe = b.rival.get(), b.rival->foe = &b;
  b.stage = b.rival->stage = stage;
  b.ready_t = b.rival->ready_t = spec.value("ready_frames", 72);
  b.ai = spec.value("auto", json::object());
  if (b.ai.contains("target") && b.ai["target"].is_array()) b.ai["target"] = b.ai["target"][std::min(stage, (int)b.ai["target"].size()) - 1];
  b.rival->ai = st.value("ai", json::object());
  b.rival->ai["habit"] = st.value("habit", json::object());
  if (eased > 0) b.rival->ai["delay"] = (int)lround(b.rival->ai.value("delay", 20) * (1 + spec.value("ease_delay", 0.0) * eased));
  b.bot_rng = seed * 5 + 1, b.rival->bot_rng = seed * 7 + 3, b.aux_rng = seed * 11 + 5, b.rival->aux_rng = seed * 13 + 7;
}

bool GridBoard::hint_on(const BoardState& b) { return b.stage == 1 && b.ready_t > 0 && !b.reveal_t; }

glm::vec4 GridBoard::pp_box(const Game& g, const char* name, int w, int h) {
  if (glm::vec4 r = Ui::art_rect(g, "hud", name, w, h); r.z > 0) return r;
  static const std::map<std::string, glm::vec4> GRID = {{"WELL", {13, 5, 12, 13}}, {"WELL_2", {71, 5, 12, 13}}, {"NEXT", {29, 6, 8, 5}}, {"NEXT_2", {59, 6, 8, 5}},
    {"CHAIN", {28, 12, 10, 3}}, {"PORTRAIT", {44, 4, 8, 6}}, {"NAME", {38, 10.5f, 20, 1.5f}}, {"STAGE", {38, 12, 20, 1.5f}}, {"PIPS", {41, 13.6f, 14, 0.8f}},
    {"EASED", {38, 14.6f, 20, 1.2f}}, {"TAUNT", {38, 16, 20, 3}}, {"HINT", {0, 23, 96, 1.5f}}};
  auto it = GRID.find(name);
  if (it == GRID.end()) return glm::vec4(0);
  float U = w / 96.0f, V = h / 27.0f;
  return {it->second.x * U, it->second.y * V, it->second.z * U, it->second.w * V};
}

glm::vec4 GridBoard::pp_cell(const BoardState& b, glm::vec4 well, int x, int y) {
  int vis = b.h - b.hidden;
  float cs = floorf(std::min(well.z / b.w, well.w / (vis + 1)));
  float x0 = well.x + floorf((well.z - b.w * cs) / 2), bottom = well.y + well.w;
  return {x0 + x * cs, bottom - (b.h - y) * cs, cs, cs};
}

int GridBoard::pp_voice_pitch(const BoardState& b) { return b.spec.value("voice_pitch", 0) + std::min(b.chain, 7) - 2; }

glm::vec2 GridBoard::pp_scale(const BoardState& s, int x, int y) {
  int i = y * s.w + x;
  if (s.ph == 2 && (int)s.popping.size() > i && s.popping[i]) {
    int age = s.spec["pop"].value("pop_frames", 20) - s.ph_t;
    float k = age < 6 ? 1.1f : std::max(0.05f, 1.1f * (1 - (age - 6) / 14.0f));
    return {k, k};
  }
  if (s.fx_land > 0 && std::count(s.fx_cells.begin(), s.fx_cells.end(), glm::ivec2(x, y))) {
    int f = std::max(0, 9 - s.fx_land);
    float sy = f <= 3 ? 1 - 0.05f * f : f <= 6 ? 0.85f + 0.19f * (f - 3) / 3 : 1.04f - 0.02f * (f - 6);
    return {1 + (1 - sy) * 0.8f, sy};
  }
  return {1, 1};
}

float GridBoard::pp_quake(const BoardState& s) { return s.fx_quake > 0 ? s.quake_amp * (s.fx_quake % 2 ? -1.0f : 1.0f) * std::min(8, s.fx_quake) / 8.0f : 0; }

void GridBoard::bout(BoardState& b, const bool keys[BK_N], bool auto_player, std::string* why) {
  BoardState& r = *b.rival;
  b.ev.clear(), r.ev.clear();
  if (b.result) return void(b.bout_t++);
  if (b.reveal_t > 0) {
    bool any = false;
    for (int i = 0; keys && i < BK_N; i++) any |= keys[i] && !b.prev[i] && i != BK_PAUSE, b.prev[i] = keys[i];
    b.reveal_t--;
    if (any && b.reveal_len - b.reveal_t >= b.spec.value("reveal_skip", 40)) b.reveal_t = 0;
    return;
  }
  bool in[BK_N] = {}, rin[BK_N] = {};
  if (auto_player) in[BK_SOFT] = b.ai_soft;
  else if (keys) std::copy(keys, keys + BK_N, in);
  rin[BK_SOFT] = r.ai_soft;
  frame(b, in), frame(r, rin);
  if (auto_player) pair_ai(b, why);
  pair_ai(r, nullptr);
  feel(b), feel(r);
  for (BoardState* w : {&b, &r})
    for (auto& e : w->ev)
      if (e == "danger_on" || e == "danger_off") pp_log("%s %s", e == "danger_on" ? "danger on" : "danger off", w == &b ? "player" : "opponent");
  if (b.smother_t >= 0 || b.over || r.smother_t >= 0 || r.over) {
    b.result = b.smother_t >= 0 || b.over ? -1 : 1, b.bout_t = 0;
    b.ev.push_back(b.result > 0 ? "bout_win" : "bout_lose");
    pp_log("bout end result=%s opponent=%s frames=%d", b.result > 0 ? "win" : "lose", r.spec.value("actor", "").c_str(), b.frames);
  }
}

int GridBoard::ladder_run(const json& spec, uint32_t seed, const json& player, int last, int continues, int* used, bool print, int* stats) {
  int stage = 1, eased = 0, cont = 0, n = (int)spec["ladder"].size(), score = 0;
  last = std::min(last, n);
  while (stage <= last) {
    BoardState b;
    versus(b, spec, stage, eased, seed + cont * 7919 + stage * 31);
    if (!player.is_null()) {
      b.ai = player;
      if (b.ai.contains("target") && b.ai["target"].is_array()) b.ai["target"] = b.ai["target"][std::min(stage, (int)b.ai["target"].size()) - 1];
    }
    b.score = score;
    if (stage > 1) pp_log("reveal opponent=%s speed=%d colours=%d", b.rival->spec.value("actor", "").c_str(), gravity_frames(b), b.ncol);
    int f = 0, limit = spec.value("bout_limit_frames", 60 * 60 * 15), stall = 0;
    while (!b.result && f < limit) {
      bout(b, nullptr, true, nullptr), f++;
      for (BoardState* w : {&b, b.rival.get()})
        if (w->smother_t < 0 && w->frames - w->last_lock > 1800 && !stall) stall = f, printf("STALL stage %d %s at frame %d: no lock for 30 s\n", stage, w == &b ? "player" : "opponent", f);
    }
    if (print)
      printf("LADDER stage %d %s %s in %d frames (%.0f s): score %d, best chain %d, sent %d, pairs %d, refused %d, opponent best chain %d, sent %d, pairs %d, refused %d\n", stage, spec["ladder"][stage - 1].value("name", "").c_str(),
             b.result > 0 ? "WON" : b.result < 0 ? "LOST" : "UNFINISHED", f, f / 60.0, b.score, b.best_chain, b.sent, b.pieces, b.refused, b.rival->best_chain, b.rival->sent, b.rival->pieces, b.rival->refused);
    if (stats) stats[0] += f, stats[1] += b.refused, stats[8] += b.rival->refused, stats[2] += stall > 0 || !b.result, stats[3] = std::max(stats[3], b.best_chain), stats[4] += b.perfects, stats[5] += b.full_blocks, stats[6] += b.pops, stats[7] += b.result != 0;
    if (b.result > 0) stage++, eased = 0, score = b.score;
    else if (cont < continues) cont++, eased = std::min(eased + 1, spec.value("ease_max", 3)), score = 0;
    else break;
  }
  if (used) *used = cont;
  if (print) printf("LADDER %s: %d of %d stages, continues %d\n", stage > n ? "COMPLETE" : "ENDED", stage - 1, n, cont);
  return stage - 1;
}

// The auto-player on a "bot_skill" board: it picks the place, then holds keys through the same frame rules a player's keys go
// through (the slide's charge, no hard drop, soft drop to the lock), pausing "bot_think" frames on each new piece.
void GridBoard::bot_keys(BoardState& b, bool in[BK_N], std::string* why) {
  std::fill(in, in + BK_N, false);
  if (!b.active || b.smother_t >= 0) return; // between pieces every key is let go (a held Down would drop the next piece)
  auto rnd = [&](int n) { b.bot_rng = b.bot_rng * 1664525u + 1013904223u; return n > 0 ? (int)((b.bot_rng >> 8) % (uint32_t)n) : 0; };
  std::string skill = b.spec.value("bot_skill", "human");
  bool hard = b.spec.value("hard_drop", true);
  if (b.goal_x == NO_PLAN) { // a new piece: its plan
    int cl = 0, ho = 0, r = 0;
    double mine = 0, other = -1e9;
    place(b, b.goal_x, r, cl, ho, &mine);
    if (b.spec.value("hold", false) && !b.hold_used && !b.queue.empty()) { // hold it when the held (or next) piece rests better
      BoardPiece keep = b.cur;
      int ox = 0, orr = 0, oc = 0, oh = 0;
      b.cur = b.kinds[b.hold_kind >= 0 ? b.hold_kind : b.queue[0]], place(b, ox, orr, oc, oh, &other), b.cur = keep;
      if (other > mine + 4 && !b.prev[BK_HOLD]) {
        if (why) *why = "hold this piece: the " + (b.hold_kind >= 0 ? std::string("held") : std::string("next")) + " piece rests better now";
        b.goal_x = NO_PLAN, in[BK_HOLD] = true;
        return;
      }
    }
    if (b.goal_x == NO_PLAN) b.goal_x = b.px, r = 0;
    if (skill == "novice" && rnd(4) == 0) { // a novice misjudges a column now and then (never into a wall)
      BoardPiece p = b.cur;
      for (int i = 0; i < r; i++) p = turned(p);
      if (int x = b.goal_x + rnd(3) - 1; fits(b, p, x, b.py)) b.goal_x = x;
    }
    b.goal_rot = b.rot + (r == 3 ? -1 : r);
    json th = b.spec.value("bot_think", json::array({20, 40}));
    int lo = th.size() > 1 ? th[0].get<int>() : 0, hi = th.size() > 1 ? th[1].get<int>() : 0;
    b.think_t = skill == "perfect" ? 0 : (skill == "novice" ? 2 : 1) * (lo + rnd(std::max(1, hi - lo + 1)));
    b.bot_mark = b.rot, b.bot_n = 0;
    if (why) {
      char t[160];
      snprintf(t, sizeof t, "set the piece down at column %d turned %d time%s%s%s (%s)", b.goal_x + 1, abs(b.goal_rot - b.rot),
               abs(b.goal_rot - b.rot) == 1 ? "" : "s", cl ? ", it clears a row" : "", ho ? "" : " with no holes", hard ? "slide, then hard drop" : "slide and soft drop, no hard drop");
      *why = t;
    }
  }
  if (b.think_t > 0) return void(b.think_t--);
  if (b.rot != b.goal_rot) {
    if (b.prev[BK_CW] || b.prev[BK_CCW]) { // pressed last frame: let go (a turn is one press); refused if nothing turned
      if (b.rot == b.bot_mark) b.refused++, b.goal_rot = b.rot;
      return;
    }
    b.bot_mark = b.rot, in[b.goal_rot > b.rot ? BK_CW : BK_CCW] = true;
    return;
  }
  if (b.px != b.goal_x) {
    in[b.goal_x < b.px ? BK_LEFT : BK_RIGHT] = true;
    if (b.px != b.bot_mark) b.bot_mark = b.px, b.bot_n = 0;
    else if (!b.wait_t && ++b.bot_n > b.spec.value("das", 13) + 2 * b.spec.value("arr", 4)) b.refused++, b.goal_x = b.px; // blocked: settle here
    return;
  }
  if (hard) in[BK_HARD] = !b.prev[BK_HARD]; // one press drops and locks
  else in[BK_SOFT] = true; // Down alone, to the lock
}

// ---------- on the ui screen ----------
namespace {
BoardState* st(const Game& g) {
  if (!g.ui) return nullptr;
  auto it = g.ui->mods.find("board");
  return it == g.ui->mods.end() ? nullptr : static_cast<BoardState*>(it->second.get());
}

void sync(Game& g, const BoardState& b) {
  auto put = [&](const char* k, double v) { if (Ui::value(g, k) != v) Ui::set(g, k, v); };
  put("score", b.score), put("lines", b.lines), put("level", b.frame_mode ? GridBoard::level(b) : b.lines / b.per_level), put("pieces", b.pieces), put("cleared", b.matches);
  put("chain", b.best_chain), put("moves", b.moves), put("guesses", (double)b.guesses.size()), put("solved", b.solved);
  if (b.rival) {
    put("pops", b.pops), put("allclears", b.perfects), put("full_blocks", b.full_blocks), put("stage", b.stage), put("tray", b.tray);
    put("danger", b.danger && !b.result), put("ended", b.result != 0);
    for (int i = 1; i <= 9; i++) put(("stage_" + std::to_string(i)).c_str(), i == b.stage && !b.reveal_t), put(("danger_" + std::to_string(i)).c_str(), i == b.stage && b.danger && !b.result && !b.reveal_t);
    put("shown", b.shown), put("revealing", b.reveal_t > 0);
    put("best", std::max(Ui::value(g, "top"), (double)b.score));
    return;
  }
  if (!b.spec.contains("levels")) return; // the classic-rules counters (EA10): pieces by kind, four-row clears, level gains, danger
  for (size_t i = 0; i < b.names.size() && i < b.count.size(); i++) put(("n_" + b.names[i]).c_str(), b.count[i]);
  put("tetrises", b.tetrises), put("level_ups", b.level_ups), put("start_level", b.start);
  bool ended = b.over || b.smother_t >= 0; // topped out: "ended" (music_by: silence) and no danger music under the jingle
  put("danger", b.danger && !ended), put("ended", ended);
  if (b.spec.contains("scoring")) put("tspins", b.tspins), put("back_to_backs", b.b2bs), put("best_combo", std::max(0, b.best_combo)), put("perfects", b.perfects);
  put("best", std::max(Ui::value(g, "top"), (double)b.score)); // HIGH: the saved best, or this run once it passes it
}

} // namespace

void GridBoard::feel(BoardState& b) { // short, so the drop-place-clear loop never waits on them
  b.fx_shake -= b.fx_shake > 0, b.fx_big -= b.fx_big > 0, b.fx_lock -= b.fx_lock > 0, b.fx_level -= b.fx_level > 0, b.danger_t++;
  b.fx_flip -= b.fx_flip > 0, b.fx_next -= b.fx_next > 0, b.fx_warn -= b.fx_warn > 0, b.fx_land -= b.fx_land > 0, b.fx_clear -= b.fx_clear > 0;
  if (b.score != b.count_to) b.count_to = b.score, b.count_step = std::max(1, (b.score - b.shown + 29) / 30);
  b.shown = b.shown < b.score ? std::min(b.score, b.shown + b.count_step) : b.score;
  b.fx_quake -= b.fx_quake > 0, b.fx_off -= b.fx_off > 0, b.fx_send -= b.fx_send > 0, b.fx_join -= b.fx_join > 0;
  if (b.thuds > 0 && --b.thud_t <= 0) b.ev.push_back("thud_" + std::to_string(b.land_rows - b.thuds)), b.thuds--, b.thud_t = 4;
  for (auto& e : b.ev) {
    if (e == "hard_drop" && b.fx_shake <= 0) b.fx_shake = b.fx_shake_len = 6, b.fx_amp = 3, b.fx_down = true; // a short downward thud
    if (e == "four_rows" || e == "tspin" || e == "tspin_mini" || e == "perfect_clear") b.fx_big = 20, b.fx_shake = b.fx_shake_len = 14, b.fx_amp = 4, b.fx_down = false;
    if (e == "lock") b.fx_lock = 8; // on GridBoard::lock's fx_cells
    if (e == "level_up") b.fx_level = 45;
    if (e == "danger_on") b.danger_t = 0;
  }
}

glm::vec2 GridBoard::shake(const BoardState& b) {
  if (b.fx_shake <= 0) return glm::vec2(0);
  float a = b.fx_amp * b.fx_shake / b.fx_shake_len;
  return b.fx_down ? glm::vec2(0, roundf(a)) : glm::vec2(roundf(a * (b.frames % 2 ? 1 : -1)), roundf(a * 0.6f * (b.frames / 2 % 2 ? 1 : -1)));
}

namespace {
void pp_tell(Game& g, const BoardState& w, const std::string& e, const std::string& side) {
  if (e == "chain") g.happened(side + "_chime", std::to_string(std::min(2 * (w.chain - 1), 14)) + (w.chain >= 2 ? "#-6" : ""));
  if (e == "voice") g.happened(side + "_voice_" + std::to_string(std::min(w.chain, 7)), std::to_string(GridBoard::pp_voice_pitch(w)) + (side == "board" ? "#-6" : "#-12"));
  if (e == "lock") g.happened(side + "_lock", std::to_string((int)(w.frames * 2654435761u >> 16) % 3 - 1));
  if (e == "rotate" && side == "board") g.happened(side + "_turn", std::count(w.ev.begin(), w.ev.end(), "rotate_ccw") ? "0" : "7");
  if (e.rfind("thud_", 0) == 0) g.happened(side + "_thud", "-" + e.substr(5));
}

void tell(Game& g, const BoardState& b) { // this frame's events (gridboard.h); a combo also with its step
  if (g.happened)
    for (auto& e : b.ev) {
      g.happened("board", e);
      if (e == "combo") g.happened("board_combo", std::to_string(b.combo));
      if (e == "chain") g.happened("board_chain", std::to_string(b.chain));
      if (b.rival) pp_tell(g, b, e, "board");
    }
  if (g.happened && b.rival)
    for (auto& e : b.rival->ev) g.happened("board_rival", e), pp_tell(g, *b.rival, e, "board_rival");
}

std::string store_path(const Game& g) { // the top-three table's file (the record's ui "store"); "" none
  std::string f = g.rec.contains("ui") && g.rec["ui"].is_object() ? g.rec["ui"].value("store", "") : "";
  return f.empty() ? "" : user_file(f);
}

void load(Game& g);

// one action by name: the keys, a button's "do" and the auto-player all come here
void act(Game& g, BoardState& b, const std::vector<std::string>& w) {
  if (w.empty()) return;
  const std::string& a = w[0];
  if (a == "start" && w.size() > 1 && b.spec.contains("levels")) { // a new run from this start level; the +10 key held adds 10
    int s = atoi(w[1].c_str()) + (b.spec["levels"].contains("plus_ten_key") && g.keys && g.keys[SDL_SCANCODE_LSHIFT] ? 10 : 0);
    Ui::set(g, "start_level", std::clamp(s, 0, 19));
    return load(g); // b is replaced: nothing after this
  }
  if (a == "name" && w.size() > 1 && b.pend >= 0 && b.pend < (int)b.top3.size()) { // the name of the row this run earned
    b.top3[b.pend]["name"] = to_upper(w[1]).substr(0, 6);
    if (std::string f = store_path(g); !f.empty()) write_atomic(f, b.top3.dump());
    return;
  }
  if (b.over) return;
  if (b.mode == "fall") {
    if (!b.active) return; // no piece yet (entry delay, rows firing, Smothered)
    if (a == "left") GridBoard::move(b, -1);
    else if (a == "right") GridBoard::move(b, 1);
    else if (a == "turn" || a == "ccw") GridBoard::turn(b, a == "turn" ? 1 : -1);
    else if (a == "soft") { if (GridBoard::down(b)) add(b, b.spec.value("soft_points", 1)); }
    else if (a == "hold") GridBoard::hold(b);
    else if (a == "drop" && b.spec.value("hard_drop", true)) { int n = GridBoard::drop(b); if (n && g.sfx) g.sfx("level_clear"); }
  } else if (b.mode == "match") {
    int dx = a == "left" ? -1 : a == "right" ? 1 : 0, dy = a == "up" ? -1 : a == "down" ? 1 : 0;
    if (a == "grab") b.grab = !b.grab;
    else if ((dx || dy) && b.grab) b.grab = false, GridBoard::swap(b, b.cx, b.cy, b.cx + dx, b.cy + dy);
    else if (dx || dy) b.cx = std::clamp(b.cx + dx, 0, b.w - 1), b.cy = std::clamp(b.cy + dy, 0, b.h - 1);
    else if (a == "swap" && w.size() > 4) GridBoard::swap(b, atoi(w[1].c_str()), atoi(w[2].c_str()), atoi(w[3].c_str()), atoi(w[4].c_str()));
  } else if (b.mode == "word") {
    if (a == "guess" && w.size() > 1) GridBoard::guess(b, w[1]);
    else if (a == "back" && !b.typed.empty()) b.typed.pop_back();
    else if (a == "enter") { if (!GridBoard::guess(b, b.typed)) if (g.sfx) g.sfx("ui_denied"); b.typed.clear(); }
    else if (a.size() == 1 && (int)b.typed.size() < (b.words.empty() ? 5 : (int)b.words[0].size())) b.typed += a;
  }
  sync(g, b);
}

// the keys held now: "keys": "table" reads the key table's board_* rows (arrows stay: Left, Right, Down, Up hard drop);
// raw (and every match board): Left/A, Right/D, Up/W turn, Down/S soft, Space hard drop
void keys_of(const Game& g, const BoardState& b, bool in[BK_N]) {
  const uint8_t* k = g.keys;
  in[BK_LEFT] = k[SDL_SCANCODE_LEFT], in[BK_RIGHT] = k[SDL_SCANCODE_RIGHT], in[BK_SOFT] = k[SDL_SCANCODE_DOWN];
  if (b.table) {
    static const char* row[BK_N] = {"board_left", "board_right", "board_soft", "board_hard", "board_turn_cw", "board_turn_ccw", "board_hold", "board_flash", "board_next", "board_pause"};
    for (int i = 0; i < BK_N; i++) in[i] = in[i] || g.held(row[i]);
    in[BK_HARD] = b.spec.value("hard_drop", true) && (in[BK_HARD] || k[SDL_SCANCODE_UP]); // "hard_drop": false: W and Up do nothing
    return;
  }
  in[BK_LEFT] |= k[SDL_SCANCODE_A] != 0, in[BK_RIGHT] |= k[SDL_SCANCODE_D] != 0, in[BK_SOFT] |= k[SDL_SCANCODE_S] != 0;
  in[BK_CW] = k[SDL_SCANCODE_UP] || k[SDL_SCANCODE_W], in[BK_HARD] = k[SDL_SCANCODE_SPACE];
}

void human(Game& g, BoardState& b, float dt) {
  const uint8_t* k = g.keys;
  auto edge = [&](int i, int sc) { bool n = k[sc] != 0, e = n && !b.held[i]; b.held[i] = n; return e; };
  if (b.mode == "word") {
    for (int c = 0; c < 26; c++)
      if (edge(c, SDL_SCANCODE_A + c)) act(g, b, {std::string(1, (char)('a' + c))});
    if (edge(26, SDL_SCANCODE_BACKSPACE)) act(g, b, {"back"});
    if (edge(27, SDL_SCANCODE_RETURN)) act(g, b, {"enter"});
    return;
  }
  bool in[BK_N] = {};
  keys_of(g, b, in);
  bool dir[4] = {in[BK_LEFT], in[BK_RIGHT], in[BK_CW], in[BK_SOFT]};
  const char* name[4] = {"left", "right", b.mode == "fall" ? "turn" : "up", b.mode == "fall" ? "soft" : "down"};
  for (int i = 0; i < 4; i++) {
    bool e = dir[i] && !b.held[30 + i];
    b.held[30 + i] = dir[i];
    bool repeat = false;
    if (dir[i] && (i == 0 || i == 1 || (i == 3 && b.mode == "fall"))) { // held keys repeat: slow at first, then quick
      b.hold_t = e ? -0.15 : b.hold_t + dt;
      if (b.hold_t >= 0.06) b.hold_t = 0, repeat = true;
    }
    if (e || repeat) act(g, b, {name[i]});
  }
  auto on = [&](int i, bool n) { bool e = n && !b.held[i]; b.held[i] = n; return e; };
  if (on(36, in[BK_HARD])) act(g, b, {b.mode == "fall" ? "drop" : "grab"});
  if (on(37, in[BK_CCW])) act(g, b, {"ccw"});
  if (on(38, in[BK_HOLD])) act(g, b, {"hold"});
}

void bot(Game& g, BoardState& b, float dt) {
  UiState& u = *g.ui;
  double every = b.spec.value("bot_every", b.mode == "fall" ? 0.07 : b.mode == "match" ? 0.4 : 0.8);
  if (b.frame_mode && b.spec.contains("bot_every")) every /= 60; // frame_step: every delay is in frames
  if ((b.bot_t += dt) < every) return;
  b.bot_t = 0;
  if (b.mode == "fall") {
    if (!b.active) return; // waits for the next piece
    if (b.goal_x == NO_PLAN) {
      int cl = 0, ho = 0;
      GridBoard::place(b, b.goal_x, b.goal_rot, cl, ho);
      if (b.goal_x == NO_PLAN) b.goal_x = b.px, b.goal_rot = b.rot;
      char t[128];
      snprintf(t, sizeof t, "set the piece down at column %d turned %d time%s%s%s", b.goal_x + 1, b.goal_rot - b.rot, b.goal_rot - b.rot == 1 ? "" : "s", cl ? ", it clears a row" : "", ho ? "" : " with no holes");
      u.why = t;
    }
    if (b.rot < b.goal_rot) { if (!GridBoard::turn(b)) b.goal_rot = b.rot; }
    else if (b.px < b.goal_x) { if (!GridBoard::move(b, 1)) b.goal_x = b.px; }
    else if (b.px > b.goal_x) { if (!GridBoard::move(b, -1)) b.goal_x = b.px; }
    else act(g, b, {"drop"});
  } else if (b.mode == "match") {
    int best = 0, bx = 0, by = 0, dx = 0;
    for (int y = 0; y < b.h; y++)
      for (int x = 0; x < b.w; x++)
        for (int d = 0; d < 2; d++)
          if (int n = GridBoard::gain(b, x, y, x + (d == 0), y + (d == 1)); n > best) best = n, bx = x, by = y, dx = d;
    if (best > 0) u.why = "swap the cells at " + std::to_string(bx + 1) + "," + std::to_string(by + 1) + " to clear " + std::to_string(best), act(g, b, {"swap", std::to_string(bx), std::to_string(by), std::to_string(bx + (dx == 0)), std::to_string(by + (dx == 1))});
    else u.why = "no swap makes a run", b.over = true; // dead board: the limit rule below ends it
  } else {
    std::string w = GridBoard::pick_word(b);
    u.why = "guess \"" + w + "\": it fits every clue so far";
    act(g, b, {"guess", w});
  }
}

void pp_save(Game& g, const BoardState& b) {
  Ui::set(g, "top", std::max(Ui::value(g, "top"), (double)b.score)), Ui::set(g, "best_stage", std::max(Ui::value(g, "best_stage"), (double)b.stage));
  if (std::string f = b.spec.value("stats_store", ""); !f.empty()) write_atomic(user_file(f), json{{"best", Ui::value(g, "top")}, {"best_stage", Ui::value(g, "best_stage")}}.dump());
}

void pp_result(Game& g, BoardState& b, bool complete) {
  bool high = b.score > Ui::value(g, "top");
  int cont = (int)Ui::value(g, "continues"), stage = b.stage, top = std::max(b.score, (int)Ui::value(g, "top"));
  pp_save(g, b);
  if (g.happened) {
    if (high) g.happened("board", "new_high");
    g.happened("board", complete ? "ladder_complete" : "game_over");
  }
  UiPanel p;
  p.title = complete ? "LADDER COMPLETE" : "YOU LOSE";
  p.text = "FINAL SCORE " + Ui::num(b.score) + "\nHIGH SCORE " + Ui::num(top) + (complete ? cont ? "\nCONTINUES USED: " + std::to_string(cont) : std::string("\nNO CONTINUES") : "\nSTAGE " + std::to_string(stage));
  p.items = {Ui::MenuItem{"PLAY AGAIN"}, Ui::MenuItem{"MENU"}};
  int ease_max = b.spec.value("ease_max", 3);
  p.pick = [complete, stage, ease_max](Game& g, int i) {
    json keep = {{"top", Ui::value(g, "top")}, {"best_stage", Ui::value(g, "best_stage")}, {"ladder_done", Ui::value(g, "ladder_done")}};
    if (i == 0 && !complete) keep["stage"] = stage, keep["continues"] = Ui::value(g, "continues") + 1, keep["eased"] = std::min(Ui::value(g, "eased") + 1, (double)ease_max), keep["reveal"] = stage > 1;
    Ui::restart(g, keep);
    if (i == 1) g.state = "title", g.hud_visible = true, g.menu_sel = 0;
  };
  p.bot = [complete](Game&, std::string& why) { why = complete ? "the ladder is done: play it again from stage 1" : "continue the ladder at the lost stage"; return 0; };
  Ui::open(g, p);
  if (Ui::art_rect(g, "game_over", "", 320, 240).z > 0) g.ui->panels.back().art = "game_over";
}

void pp_step(Game& g, BoardState& b, float dt) {
  int n = (int)g.rec["grid_board"]["ladder"].size();
  for (int f = GridBoard::frames_in(b, dt); f > 0 && !b.done; f--) {
    bool in[BK_N] = {};
    if (!g.ai && g.keys && !g.typing) keys_of(g, b, in);
    bool pause = in[BK_PAUSE] && !b.held[39] && !b.result && b.spec.value("pause_key", false);
    b.held[39] = in[BK_PAUSE];
    GridBoard::bout(b, in, g.ai, &g.ui->why);
    tell(g, b);
    if (pause) { g.set_pause(true); break; }
    if (b.result > 0 && b.stage >= n && b.bout_t >= b.spec.value("ending_frames", 240)) {
      Ui::set(g, "ladder_done", 1), b.done = true, sync(g, b), pp_result(g, b, true);
      return;
    }
    if (b.result > 0 && b.stage < n && b.bout_t >= b.spec.value("win_frames", 120)) {
      pp_save(g, b);
      Ui::set(g, "score", b.score), Ui::set(g, "stage", b.stage + 1), Ui::set(g, "eased", 0), Ui::set(g, "reveal", 1);
      if (g.happened) g.happened("board", "stage_clear");
      return load(g);
    }
    if (b.result < 0 && b.bout_t >= b.spec.value("lose_frames", 90)) {
      b.done = true, sync(g, b), pp_result(g, b, false);
      return;
    }
  }
  sync(g, b);
}

void step(Game& g, float dt) {
  BoardState* b = st(g);
  if (!b || b->done) return;
  if (b->rival) return pp_step(g, *b, dt);
  if (b->mode == "fall" && b->frame_mode) // whole 60 Hz frames: input, then the rules (GridBoard::frame)
    for (int n = GridBoard::frames_in(*b, dt); n > 0 && !b->over; n--) {
      bool in[BK_N] = {};
      if (g.ai && b->spec.contains("bot_skill")) GridBoard::bot_keys(*b, in, &g.ui->why); // held keys through the frame rules
      else if (g.ai) bot(g, *b, 1.0f / 60);
      else if (g.keys && !g.typing) keys_of(g, *b, in);
      bool pause = in[BK_PAUSE] && !b->prev[BK_PAUSE] && b->smother_t < 0 && b->spec.value("pause_key", false);
      GridBoard::frame(*b, in);
      GridBoard::feel(*b);
      tell(g, *b);
      if (pause) { g.set_pause(true); break; }
    }
  else if (b->over) {}
  else if (g.ai) bot(g, *b, dt);
  else if (g.keys && !g.typing) human(g, *b, dt);
  if (g.ui) g.ui->shake = GridBoard::shake(*b);
  if (!b->frame_mode) { // the instant rules' events, then forgotten
    tell(g, *b);
    b->ev.clear();
  }
  if (b->mode == "fall" && !b->over && !b->frame_mode) { // gravity: a row every tempo seconds, quicker each level
    b->drop_t += dt;
    double t = b->tempo * pow(b->speedup, b->lines / b->per_level);
    if (b->drop_t >= t) {
      b->drop_t -= t;
      if (!GridBoard::down(*b)) GridBoard::lock(*b);
    }
  }
  bool limit = b->mode == "match" && b->spec.contains("moves");
  if (limit && b->moves <= 0) b->over = true;
  bool won = (b->mode == "word" && b->solved) || (limit && b->moves <= 0 && b->score >= b->target);
  if (b->over && !b->done) { // the round ends: the results screen (PLAY AGAIN) comes up
    if (b->spec.contains("levels") && b->score > Ui::value(g, "top") && g.happened) g.happened("board", "new_high");
    if (int r = b->top3.is_array() && b->spec.contains("levels") ? GridBoard::rank(b->top3, b->score) : -1; r >= 0) { // a top-three score
      b->top3.insert(b->top3.begin() + std::min<int>(r, (int)b->top3.size()), json{{"name", ""}, {"score", b->score}, {"level", GridBoard::level(*b)}});
      if (b->top3.size() > 3) b->top3.erase(b->top3.begin() + 3, b->top3.end());
      b->pend = r; // its name comes with "board name <name>" (the name-entry screen)
      if (std::string f = store_path(g); !f.empty()) write_atomic(f, b->top3.dump());
    }
    sync(g, *b);
    b->done = true, Ui::act(g, won ? "win" : "lose");
  }
  sync(g, *b);
}

const glm::vec4 PAL[9] = {{0, 0, 0, 0}, {0.9f, 0.3f, 0.25f, 1}, {0.3f, 0.65f, 0.9f, 1}, {0.4f, 0.8f, 0.35f, 1}, {0.95f, 0.8f, 0.25f, 1},
                          {0.7f, 0.4f, 0.85f, 1}, {0.95f, 0.55f, 0.2f, 1}, {0.35f, 0.85f, 0.8f, 1}, {0.85f, 0.85f, 0.85f, 1}};

std::string pp_pic(const BoardState& b) {
  std::string s = b.spec.value("portraits", ""), id = b.rival ? b.rival->spec.value("actor", "") : b.spec.value("actor", "");
  size_t at = s.find("{id}");
  return at == std::string::npos ? s : s.replace(at, 4, id);
}

void pp_draw(const Game& g, UiCanvas& cv, const BoardState& b) {
  const json& p = b.spec["pop"];
  bool art = Ui::art_rect(g, "hud", "", cv.w, cv.h).z > 0, solid = !b.spec.contains("blocks");
  glm::vec4 ink(0.95f, 0.91f, 0.85f, 1), gold(1, 0.79f, 0.24f, 1), dark(0.106f, 0.106f, 0.184f, 1), lav(0.62f, 0.45f, 1, 1), red(1, 0.25f, 0.2f, 1);
  glm::vec3 tint = hex_colour(b.spec.value("tint", "#202838"));
  if (!art) Ui::fill(cv, 0, 0, (float)cv.w, (float)cv.h, glm::vec4(tint * 0.45f, 1));
  auto frame = [&](glm::vec4 r, float t, glm::vec4 c) { Ui::fill(cv, r.x - t, r.y - t, r.z + 2 * t, t, c), Ui::fill(cv, r.x - t, r.y + r.w, r.z + 2 * t, t, c), Ui::fill(cv, r.x - t, r.y, t, r.w, c), Ui::fill(cv, r.x + r.z, r.y, t, r.w, c); };
  auto label = [&](glm::vec4 r, const std::string& s, glm::vec4 c, int size) {
    while (size > 12 && Ui::text_w(g, s, size) > r.z - 4) size--;
    Ui::text(cv, r.x, r.y + floorf((r.w - hud_text_h(size)) / 2), s, c, size, 1, r.z);
  };
  auto strip = [&](glm::vec4 wl, float cy, const std::string& s, glm::vec4 c, int size) {
    while (size > 12 && Ui::text_w(g, s, size) > wl.z - 4) size--;
    float th = (float)hud_text_h(size);
    Ui::fill(cv, wl.x, cy - th / 2 - 4, wl.z, th + 8, {0.02f, 0.01f, 0.06f, 0.88f * c.a});
    Ui::text(cv, wl.x, floorf(cy - th / 2), s, c, size, 1, wl.z);
  };
  auto cellc = [&](int c) { return c == p.value("garbage", 8) ? glm::vec4(0.7f, 0.7f, 0.74f, 1) : PAL[c % 9]; };
  int ws = b.spec.value("ready_frames", 72);
  auto well = [&](const BoardState& w, bool me) {
    glm::vec4 wl = GridBoard::pp_box(g, me ? "WELL" : "WELL_2", cv.w, cv.h), nx = GridBoard::pp_box(g, me ? "NEXT" : "NEXT_2", cv.w, cv.h);
    glm::vec4 c0 = GridBoard::pp_cell(w, wl, 0, w.hidden);
    float cs = c0.z;
    if (solid) {
      Ui::fill(cv, wl.x, wl.y, wl.z, wl.w, dark);
      for (int y = w.hidden; y < w.h; y++)
        for (int x = 0; x < w.w; x++)
          if (int c = w.cell[y * w.w + x]) {
            glm::vec4 r = GridBoard::pp_cell(w, wl, x, y);
            Ui::fill(cv, r.x + 1, r.y + 1, r.z - 2, r.w - 2, cellc(c));
          }
      if (w.active && !b.result && !b.reveal_t)
        for (size_t i = 0; i < w.cur.cells.size(); i++)
          if (int y = w.py + w.cur.cells[i].y; y >= w.hidden - 1) {
            glm::vec4 r = GridBoard::pp_cell(w, wl, w.px + w.cur.cells[i].x, y);
            Ui::fill(cv, r.x + 1, r.y + 1, r.z - 2, r.w - 2, cellc(w.cur.cols[i]) * glm::vec4(glm::vec3(y < w.hidden ? 0.5f : 1), 1));
          }
      for (size_t q = 0; q < w.queue.size() && q < 2; q++)
        for (size_t i = 0; i < w.kinds[w.queue[q]].cols.size(); i++)
          Ui::fill(cv, nx.x + (q ? 0.55f : 0.15f) * nx.z, nx.y + (q ? 0.35f : 0.1f) * nx.w + (1 - (float)i) * cs, cs - 2, cs - 2, cellc(w.kinds[w.queue[q]].cols[i]) * glm::vec4(glm::vec3(q ? 0.7f : 1), 1));
    }
    if (w.danger && !b.result) frame(wl, 4, {0.95f, 0.15f, 0.12f, 0.45f + 0.55f * (0.5f + 0.5f * cosf(w.danger_t * 6.2832f / 30))});
    if (w.fx_warn > 0) frame(wl, 3, {1, 0.3f, 0.25f, w.fx_warn % 6 < 3 ? 1.0f : 0.5f}), Ui::fill(cv, wl.x, c0.y, wl.z, cs, {1, 0.2f, 0.15f, 0.1f});
    int dx = w.spec.contains("danger") && w.spec["danger"].contains("column") ? w.spec["danger"]["column"][0].get<int>() : 2;
    bool pair_on = false;
    for (size_t i = 0; w.active && i < w.cur.cells.size(); i++) pair_on |= w.px + w.cur.cells[i].x == dx && w.py + w.cur.cells[i].y == w.hidden;
    if (w.danger && !b.result && w.danger_t % 30 < 20 && !w.cell[w.hidden * w.w + dx] && !pair_on) {
      glm::vec4 r = GridBoard::pp_cell(w, wl, dx, w.hidden);
      Ui::text(cv, r.x, r.y + floorf((r.w - hud_text_h(16)) / 2), "X", red, 16, 1, r.z);
    }
    if (w.fx_join > 0 && w.joined.size() == w.cell.size())
      for (int i = w.hidden * w.w; i < (int)w.cell.size(); i++)
        if (w.joined[i] && w.cell[i]) {
          glm::vec4 r = GridBoard::pp_cell(w, wl, i % w.w, i / w.w);
          r.y += GridBoard::pp_quake(w) * cv.h / 480.0f;
          frame({r.x + 1, r.y + 1, r.z - 2, r.w - 2}, 1, glm::vec4(1));
        }
    float ty = wl.y + 3, th = std::max(8.0f, std::min(cs, c0.y - cs - wl.y - 6)), tx = wl.x + 3;
    bool plus = false;
    float big = w.spec.value("boss", false) && !me ? 1.2f : 1.0f;
    if (w.fx_off > 22) Ui::fill(cv, wl.x + 1, ty - 2, wl.z - 2, th + 4, {1, 0.79f, 0.24f, 0.45f});
    for (int i : GridBoard::tray_icons(p, w.tray, &plus)) {
      float z = std::min(th * big, th * (0.5f + 0.12f * i) * big * (w.fx_warn > 0 ? 1.2f : 1.0f)), slot = std::min(th * 1.15f, (wl.z - 24) / 6);
      glm::vec4 c = i >= 3 ? gold : i == 2 ? glm::vec4(0.55f, 0.5f, 0.6f, 1) : glm::vec4(0.78f, 0.78f, 0.84f, 1);
      Ui::fill(cv, tx + (slot - z) / 2, ty + (th - z) / 2, z, z, c);
      Ui::fill(cv, tx + (slot - z) / 2 + 1, ty + (th - z) / 2 + 1, std::max(1.0f, z / 3), std::max(1.0f, z / 3), glm::vec4(1, 1, 1, 0.6f));
      tx += slot;
    }
    if (plus) Ui::text(cv, tx, ty + floorf((th - hud_text_h(12)) / 2), "+", ink, 12);
    if (w.allclear) Ui::text(cv, wl.x + wl.z - 16, ty + floorf((th - hud_text_h(16)) / 2), "*", gold, 16, 1, 14);
    if (w.fx_off > 0) Ui::text(cv, wl.x, ty + th + 2, "-" + std::to_string(w.off_n), glm::vec4(glm::vec3(gold), std::min(1.0f, w.fx_off / 10.0f)), 16, 2, wl.z - 4);
    if (w.ph == 2 && (int)w.popping.size() == w.w * w.h) {
      int age = p.value("pop_frames", 20) - w.ph_t;
      for (int i = 0; age >= 6 && i < (int)w.popping.size(); i++)
        if (w.popping[i] && i / w.w >= w.hidden) {
          glm::vec4 r = GridBoard::pp_cell(w, wl, i % w.w, i / w.w);
          float t = (age - 6) / 14.0f, s = std::max(2.0f, cs * 0.22f * (1 - t));
          for (int k = 0; k < 6; k++) {
            float a = k * 1.0472f + i * 0.3f;
            Ui::fill(cv, r.x + r.z / 2 + cosf(a) * t * cs * 1.4f - s / 2, r.y + r.w / 2 + sinf(a) * t * cs * 1.4f - s / 2, s, s, cellc(w.cell[i]));
          }
        }
    }
    if (w.fx_send > 0 && w.fx_send <= 30) {
      glm::vec4 fl = GridBoard::pp_box(g, me ? "WELL_2" : "WELL", cv.w, cv.h);
      glm::vec2 a(wl.x + wl.z / 2, wl.y + wl.w * 0.45f), z(fl.x + fl.z / 2, fl.y + 3 + th / 2);
      float hgt = 24 * cv.h / 480.0f;
      for (int k = 0; k < std::min(w.send_n, 6); k++) {
        float t = (30 - w.fx_send - 2 * k) / 30.0f;
        if (t <= 0 || t >= 1) continue;
        glm::vec2 q = a + (z - a) * t - glm::vec2(0, hgt * 4 * t * (1 - t) + wl.w * 0.15f * sinf(t * 3.1416f));
        float s = cs * 0.6f;
        Ui::fill(cv, q.x - s / 2, q.y - s / 2, s, s, {0.78f, 0.78f, 0.84f, 1});
      }
    }
    if (w.fx_clear > 0) {
      float cy = wl.y + wl.w * 0.45f;
      strip(wl, cy, "ALL CLEAR", gold, 24);
      for (int k = 0; k < 12; k++) {
        float a = k * 0.5236f + w.fx_clear * 0.08f, rr = wl.z * 0.42f;
        Ui::fill(cv, wl.x + wl.z / 2 + cosf(a) * rr - 2, cy + sinf(a) * rr * 0.6f - 2, 4, 4, (k % 2) ? gold : glm::vec4(1));
      }
    }
    if (w.ready_t > 0 && !b.reveal_t && !b.result) strip(wl, wl.y + wl.w * 0.5f, w.ready_t > ws / 2 ? "READY" : "GO", gold, 24);
    int cf = p.value("call_frames", 60), age = cf - w.call_t;
    float fade = std::min(1.0f, w.call_t / 12.0f);
    if (me) {
      glm::vec4 cb = GridBoard::pp_box(g, "CHAIN", cv.w, cv.h);
      Ui::fill(cv, cb.x, cb.y, cb.z, cb.w, glm::vec4(glm::vec3(dark), 0.9f)), frame(cb, 2, lav);
      if (w.call_t > 0 && !w.call.empty()) {
        int size = (int)(24 * (1 + 0.5f * std::max(0, 8 - age) / 8.0f));
        label({cb.x, cb.y + 2, cb.z, cb.w * 0.55f}, w.call[0], glm::vec4(glm::vec3(gold), fade), size);
        if (w.call.size() > 1) label({cb.x, cb.y + cb.w * 0.55f, cb.z, cb.w * 0.4f}, w.call[1], glm::vec4(glm::vec3(ink), fade), 16);
      } else label(cb, "CHAIN", glm::vec4(glm::vec3(ink), 0.45f), 12);
    } else if (w.call_t > 0 && !w.call.empty()) {
      strip(wl, wl.y + wl.w * 0.6f, w.call[0], glm::vec4(glm::vec3(gold), fade), 16);
      if (w.call.size() > 1) strip(wl, wl.y + wl.w * 0.6f + hud_text_h(16) + 10, w.call[1], glm::vec4(glm::vec3(ink), fade), 12);
    }
  };
  well(b, true);
  well(*b.rival, false);
  if (b.result > 0 && b.bout_t >= 48) strip(GridBoard::pp_box(g, "WELL", cv.w, cv.h), GridBoard::pp_box(g, "WELL", cv.w, cv.h).y + GridBoard::pp_box(g, "WELL", cv.w, cv.h).w * 0.4f, "YOU WIN", gold, 24);
  if (b.result < 0 && b.bout_t >= 10) strip(GridBoard::pp_box(g, "WELL", cv.w, cv.h), GridBoard::pp_box(g, "WELL", cv.w, cv.h).y + GridBoard::pp_box(g, "WELL", cv.w, cv.h).w * 0.4f, "YOU LOSE", red, 24);
  if (!art) {
    Ui::text(cv, 4, 4, "HIGH SCORE " + Ui::num(std::max(Ui::value(g, "top"), (double)b.score)), ink, 12);
    glm::vec4 wl = GridBoard::pp_box(g, "WELL", cv.w, cv.h);
    Ui::text(cv, wl.x, wl.y + wl.w + 4, "SCORE " + Ui::num(b.shown), ink, 12, 1, wl.z);
  }
  std::string opp = b.spec.value("opponent", "");
  glm::vec4 pr = GridBoard::pp_box(g, "PORTRAIT", cv.w, cv.h);
  Ui::fill(cv, pr.x, pr.y, pr.z, pr.w, glm::vec4(tint * 0.6f, 1));
  Ui::picture(cv, pp_pic(b), pr), frame(pr, 2, lav);
  label(GridBoard::pp_box(g, "NAME", cv.w, cv.h), opp, ink, 16);
  label(GridBoard::pp_box(g, "STAGE", cv.w, cv.h), "STAGE " + std::to_string(b.stage) + " OF " + std::to_string((int)b.spec.value("stages", 7)), ink, 16);
  glm::vec4 pp = GridBoard::pp_box(g, "PIPS", cv.w, cv.h);
  int n = b.spec.value("stages", 7);
  for (int i = 1; i <= n; i++) {
    float s = std::min(pp.w, pp.z / (n * 1.6f)), x = pp.x + (pp.z - n * s * 1.6f) / 2 + (i - 1) * s * 1.6f + 0.3f * s;
    Ui::fill(cv, x, pp.y + (pp.w - s) / 2, s, s, i < b.stage ? gold : i == b.stage ? ink : glm::vec4(0.3f, 0.3f, 0.38f, 1));
  }
  if (b.spec.value("eased", 0) > 0) label(GridBoard::pp_box(g, "EASED", cv.w, cv.h), "EASED", gold, 12);
  if (b.stage == 1 && b.ready_t > 0 && !b.reveal_t) {
    glm::vec4 tb = GridBoard::pp_box(g, "TAUNT", cv.w, cv.h);
    Ui::text_box(cv, tb.x, tb.y, tb.z, tb.w, b.spec.value("taunt", ""), 12);
  }
  if (GridBoard::hint_on(b) || g.pause_on) label(GridBoard::pp_box(g, "HINT", cv.w, cv.h), "A D MOVE  S DROP  Q E TURN  1 PAUSE", ink, 12);
  if (b.reveal_t > 0) {
    int len = b.reveal_len, e = len - b.reveal_t, edge = b.spec.value("boss", false) ? 30 : 20;
    float cover = e < edge ? e / (float)edge : e > len - edge ? (len - e) / (float)edge : 1;
    float H = cv.h * cover;
    Ui::fill(cv, 0, 0, (float)cv.w, H, glm::vec4(0.03f, 0.025f, 0.08f, 1));
    if (cover >= 1) {
      float W = (float)cv.w, U = W / 32, V = cv.h / 24.0f, slide = std::max(0.0f, 1 - (e - edge) / 20.0f);
      glm::vec4 pan(3 * U, 2 * V, 26 * U, 16.5f * V);
      glm::vec4 hi(0.78f, 0.6f, 1, 1), lo(0.24f, 0.08f, 0.5f, 1), vio(0.5f, 0.22f, 0.9f, 1);
      Ui::fill(cv, pan.x, pan.y, pan.z, pan.w, {0.07f, 0.055f, 0.16f, 1}), frame(pan, 4, vio);
      Ui::fill(cv, pan.x - 4, pan.y - 4, pan.z + 8, 2, hi), Ui::fill(cv, pan.x - 4, pan.y - 4, 2, pan.w + 8, hi);
      Ui::fill(cv, pan.x - 4, pan.y + pan.w + 2, pan.z + 8, 2, lo), Ui::fill(cv, pan.x + pan.z + 2, pan.y - 4, 2, pan.w + 8, lo);
      Ui::fill(cv, pan.x, pan.y, pan.z, 3, glm::vec4(tint, 1));
      glm::vec4 po(pan.x + pan.z - 10 * U + slide * W, pan.y + 2 * V, 8 * U, 8 * U);
      Ui::fill(cv, po.x, po.y, po.z, po.w, glm::vec4(tint * 0.6f, 1));
      Ui::picture(cv, pp_pic(b), po), frame(po, 2, lav);
      float lx = pan.x + U, lw = pan.z - 12 * U;
      label({lx, pan.y + 1.5f * V, lw, 2 * V}, "STAGE " + std::to_string(b.stage) + (b.spec.value("boss", false) ? "  FINAL BOUT" : ""), gold, 16);
      label({lx, pan.y + 3.5f * V, lw, 3 * V}, opp, ink, 24);
      Ui::text_box(cv, lx, pan.y + 6.5f * V, lw, 4 * V, b.rival->spec.value("taunt", b.spec.value("taunt", "")), 12);
      int bars = std::clamp((44 - GridBoard::gravity_frames(b)) / 5, 1, 6);
      Ui::text(cv, lx, pan.y + 11 * V, "SPEED", ink, 12);
      for (int i = 0; i < 6; i++) Ui::fill(cv, lx + 5 * U + i * 0.9f * U, pan.y + 11 * V + (5 - i) * 1.5f, 0.6f * U, hud_text_h(12) - (5 - i) * 1.5f, i < bars ? gold : glm::vec4(0.3f, 0.3f, 0.38f, 1));
      Ui::text(cv, lx, pan.y + 13 * V, "COLOURS", ink, 12);
      for (int i = 0; i < b.ncol; i++) Ui::fill(cv, lx + 5 * U + i * 1.1f * U, pan.y + 13 * V, 0.8f * U, 0.8f * U, PAL[1 + i]);
      Ui::text(cv, lx, pan.y + 15 * V, "STYLE  " + b.spec.value("habit_label", ""), ink, 12);
    }
  }
}

void draw(const Game& g, UiCanvas& cv) {
  const BoardState* bp = st(g);
  if (!bp) return;
  const BoardState& b = *bp;
  if (b.rival) return pp_draw(g, cv, b);
  if (b.mode == "word") {
    int cols = b.words.empty() ? 5 : (int)b.words[0].size();
    float tile = 16, x0 = floorf((cv.w - cols * (tile + 2)) / 2), y0 = 14;
    for (int r = 0; r < b.tries; r++) {
      std::string word = r < (int)b.guesses.size() ? b.guesses[r] : r == (int)b.guesses.size() ? b.typed : "";
      std::vector<int> res = r < (int)b.guesses.size() ? GridBoard::word_check(b.answer, word) : std::vector<int>();
      for (int i = 0; i < cols; i++) {
        float x = x0 + i * (tile + 2), y = y0 + r * (tile + 2);
        Ui::fill(cv, x, y, tile, tile, res.empty() ? glm::vec4(0.15f, 0.15f, 0.2f, 1) : res[i] == 2 ? glm::vec4(0.3f, 0.65f, 0.3f, 1) : res[i] == 1 ? glm::vec4(0.8f, 0.65f, 0.2f, 1) : glm::vec4(0.3f, 0.3f, 0.34f, 1));
        if (i < (int)word.size()) Ui::text(cv, x, y + 4, std::string(1, (char)toupper(word[i])), glm::vec4(1), 8, 1, tile);
      }
    }
    if (b.over) Ui::text(cv, 0, y0 + b.tries * (tile + 2) + 4, b.solved ? "SOLVED" : "THE WORD WAS " + to_upper(b.answer), glm::vec4(1, 0.9f, 0.4f, 1), 8, 1, (float)cv.w);
    return;
  }
  if (glm::vec4 wl = Ui::art_rect(g, "hud", "WELL", cv.w, cv.h); wl.z > 0 && b.spec.contains("blocks")) { // 3D blocks (render) in the
    auto frame = [&](glm::vec4 r, float t, glm::vec4 c) { Ui::fill(cv, r.x - t, r.y - t, r.z + 2 * t, t, c), Ui::fill(cv, r.x - t, r.y + r.w, r.z + 2 * t, t, c), Ui::fill(cv, r.x - t, r.y, t, r.w, c), Ui::fill(cv, r.x + r.z, r.y, t, r.w, c); };
    if (b.danger) frame(wl, 4, {0.95f, 0.15f, 0.12f, 0.45f + 0.55f * (0.5f + 0.5f * cosf(b.danger_t * 6.2832f / 30))}); // in time with the 0.5 s warning
    if (glm::vec4 lv = Ui::art_rect(g, "hud", "LEVEL", cv.w, cv.h); b.fx_level > 0 && lv.z > 0) // a level gained: LEVEL's box pulses
      frame(lv, 3, {1, 0.9f, 0.4f, (b.fx_level % 15) / 15.0f});
    int len = b.spec.contains("callouts") ? b.spec["callouts"].value("frames", 90) : 90, age = len - b.call_t;
    float pop = 1 + 0.5f * std::max(0, 8 - age) / 8.0f, fade = std::min(1.0f, b.call_t / 20.0f); // pops in, settles, fades
    for (size_t i = 0; b.call_t > 0 && !g.pause_on && i < b.call.size(); i++) {
      int size = (int)(44 * pop), row = hud_text_h(44) + 14;
      while (size > 10 && Ui::text_w(g, b.call[i], size) > wl.z - 8) size--;
      float y = floorf(wl.y + (wl.w - b.call.size() * row) / 2.0f + i * row + (hud_text_h(44) - hud_text_h(size)) / 2.0f); // centred in the well
      Ui::fill(cv, wl.x, y - 7, wl.z, hud_text_h(size) + 14, {0.02f, 0.01f, 0.06f, 0.92f * fade}); // a dark strip under the words
      Ui::text(cv, wl.x, y, b.call[i], glm::vec4(1, 0.9f, 0.4f, fade), size, 1, wl.z);
    }
    return;
  }
  int vh = b.h - b.hidden; // the hidden rows are not drawn
  float cs = floorf(std::min((cv.h - 14.0f) / vh, (cv.w - 90.0f) / b.w)), x0 = 8, y0 = 8;
  auto cell = [&](int x, int y, const glm::vec4& c) { if (y >= b.hidden) Ui::fill(cv, x0 + x * cs + 1, y0 + (y - b.hidden) * cs + 1, cs - 1, cs - 1, c); };
  Ui::fill(cv, x0 - 1, y0 - 1, b.w * cs + 2, vh * cs + 2, b.white ? glm::vec4(1) : b.danger ? glm::vec4(0.9f, 0.2f, 0.2f, 1) : glm::vec4(0.55f, 0.5f, 0.35f, 1)); // "clear_seq": four rows flash it white; "danger": red
  Ui::fill(cv, x0, y0, b.w * cs, vh * cs, {0.05f, 0.05f, 0.08f, 1});
  bool flash = b.fire_t > 0 && b.fire_len - b.fire_t < (b.fire_rows.size() >= 4 ? 8 + b.spec.value("hit_stop", 0) : 6); // firing rows: white first
  for (int y = 0; y < b.h; y++)
    for (int x = 0; x < b.w; x++)
      if (int c = b.cell[y * b.w + x]) cell(x, y, flash && std::count(b.fire_rows.begin(), b.fire_rows.end(), y) ? glm::vec4(1) : PAL[c % 9]);
  float sx = x0 + b.w * cs + 8, sy = 0; // sy: what the extra NEXT pieces and the hold slot push the counters down by
  if (b.mode == "fall") {
    if (b.active || !b.frame_mode) { // no piece in the gaps of the frame rules
      if (b.spec.value("ghost", false)) // the landing place: a dim outline, never over the piece itself
        for (int gy = GridBoard::ghost_y(b); auto& c : b.cur.cells) {
          int x = b.px + c.x, y = gy + c.y;
          bool mine = false;
          for (auto& o : b.cur.cells) mine |= b.px + o.x == x && b.py + o.y == y;
          if (mine || y < b.hidden) continue;
          float fx = x0 + x * cs + 1, fy = y0 + (y - b.hidden) * cs + 1, s = cs - 1;
          glm::vec4 o(0.45f, 0.45f, 0.5f, 1);
          Ui::fill(cv, fx, fy, s, 1, o), Ui::fill(cv, fx, fy + s - 1, s, 1, o), Ui::fill(cv, fx, fy, 1, s, o), Ui::fill(cv, fx + s - 1, fy, 1, s, o);
        }
      for (auto& c : b.cur.cells) cell(b.px + c.x, b.py + c.y, PAL[b.cur.colour % 9]);
    }
    Ui::text(cv, sx, y0, "NEXT");
    float qs = b.queue.size() > 3 ? 18.0f : 30.0f; // a long queue sits closer
    for (size_t i = 0; i < b.queue.size() && !b.next_hidden; i++) // "next_toggle" hides the pieces, not the box
      for (auto& c : b.kinds[b.queue[i]].cells)
        Ui::fill(cv, sx + (c.x + (b.kinds[b.queue[i]].orient.empty() ? 0 : 2)) * 7, y0 + 12 + i * qs + (c.y + (b.kinds[b.queue[i]].orient.empty() ? 0 : 1)) * 7, 6, 6, PAL[b.kinds[b.queue[i]].colour % 9]);
    sy = (b.queue.size() - 1) * qs;
    if (b.spec.value("hold", false)) {
      Ui::text(cv, sx, y0 + 40 + sy, "HOLD");
      if (b.hold_kind >= 0)
        for (auto& c : b.kinds[b.hold_kind].cells) Ui::fill(cv, sx + c.x * 7, y0 + 52 + sy + c.y * 7, 6, 6, PAL[b.kinds[b.hold_kind].colour % 9] * glm::vec4(glm::vec3(b.hold_used ? 0.5f : 1), 1));
      sy += 40;
    }
  } else {
    float cx = x0 + b.cx * cs, cy = y0 + b.cy * cs;
    glm::vec4 e = b.grab ? glm::vec4(1, 0.9f, 0.3f, 1) : glm::vec4(1);
    Ui::fill(cv, cx, cy, cs, 1, e), Ui::fill(cv, cx, cy + cs - 1, cs, 1, e), Ui::fill(cv, cx, cy, 1, cs, e), Ui::fill(cv, cx + cs - 1, cy, 1, cs, e);
  }
  for (int r = 0, n = GridBoard::curtain_rows(b); r < n && r < vh; r++) // "curtain": rows down the well after the top-out
    Ui::fill(cv, x0, y0 + r * cs, b.w * cs, cs - 1, r % 3 == 0 ? glm::vec4(1, 0.76f, 0.27f, 1) : r % 3 == 1 ? glm::vec4(1, 0.52f, 0.44f, 1) : glm::vec4(0.96f, 0.95f, 0.91f, 1));
  for (size_t i = 0; b.call_t > 0 && i < b.call.size(); i++) // "callouts": the big clears named over the well
    Ui::text(cv, x0, y0 + vh * cs * 0.3f + i * 12, b.call[i], glm::vec4(1, 0.9f, 0.4f, 1), 8, 1, b.w * cs);
  if (b.spec.contains("levels")) Ui::text(cv, sx, y0 + 64 + sy, "LEVEL " + Ui::num(GridBoard::level(b)));
  Ui::text(cv, sx, y0 + 40 + sy, "SCORE " + Ui::num(b.score));
  if (b.mode == "fall") Ui::text(cv, sx, y0 + 52 + sy, "LINES " + Ui::num(b.lines));
  else Ui::text(cv, sx, y0 + 52, (b.spec.contains("moves") ? "MOVES " + Ui::num(b.moves) : "CLEARED " + Ui::num(b.matches)));
}

// "blocks": the model, its node matrices and each kind's face per level band, made once at the board's load (a free moment)
struct Blocks {
  std::string key;
  const Model* model = nullptr;
  std::vector<glm::mat4> node;            // each node's matrix in the model
  std::vector<std::vector<GLuint>> tex;   // by kind, by band
  std::vector<glm::vec3> colour;          // by kind: its sheet's mean (the ghost's tint)
  std::map<int, int> kind_of;             // a cell's colour -> its kind
  std::map<int, GLuint> by_colour;
  int nub = -1;
  GLuint ghost = 0;
} g_blocks;

std::vector<uint8_t> rgba(const std::string& res) { // 4 channels; empty when missing or not 64 x 64
  int w = 0, h = 0;
  std::vector<uint8_t> v;
  if (auto* d = stbi_load(res_path(res).c_str(), &w, &h, nullptr, 4)) { if (w == 64 && h == 64) v.assign(d, d + 64 * 64 * 4); stbi_image_free(d); }
  return v;
}

std::string with(std::string s, const std::string& key, const std::string& v) {
  if (size_t at = s.find(key); at != std::string::npos) s.replace(at, key.size(), v);
  return s;
}

} // namespace

std::vector<uint8_t> GridBoard::skin(const json& k, const std::string& piece, int band) {
  std::vector<uint8_t> f = rgba(with(k.value("piece_tex", ""), "{piece}", piece)), o = rgba(with(k.value("band_tex", ""), "{band}", std::to_string(band + 1)));
  for (size_t p = 0; p < f.size() && o.size() == f.size(); p++) // hard light: mid-grey leaves the colour, darker darkens, lighter lightens (also a 0 or 255 channel)
    if (p % 4 != 3) f[p] = (uint8_t)(o[p] < 128 ? f[p] * o[p] * 2 / 255 : 255 - (255 - f[p]) * (255 - o[p]) * 2 / 255);
  return f;
}

namespace {
void blocks_load(const BoardState& b) {
  const json& k = b.spec["blocks"];
  if (g_blocks.key == k.dump()) return;
  Blocks n;
  n.key = k.dump();
  n.model = &model_cached(res_path(k.value("model", "")));
  for (auto& nd : n.model->nodes) n.node.push_back((nd.parent >= 0 ? n.node[nd.parent] : glm::mat4(1)) * node_local(nd));
  for (size_t i = 0; i < n.model->nodes.size(); i++)
    if (n.model->nodes[i].name == k.value("nub", "")) n.nub = (int)i;
  if (const json& cl = k.value("colours", json::object()); cl.is_object())
    for (auto& [c, f] : cl.items())
      if (std::vector<uint8_t> px = f.is_string() ? rgba(f.get<std::string>()) : std::vector<uint8_t>(); !px.empty()) n.by_colour[atoi(c.c_str())] = texture_create(px.data(), 64, 64);
  int bands = std::max<int>(1, (int)k.value("bands", json::array({1})).size());
  for (size_t i = 0; i < b.kinds.size(); i++) {
    std::vector<uint8_t> c = rgba(with(k.value("piece_tex", ""), "{piece}", to_upper(b.names[i])));
    glm::dvec3 sum(0);
    for (size_t p = 0; p < c.size(); p += 4) sum += glm::dvec3(c[p], c[p + 1], c[p + 2]);
    n.colour.push_back(c.empty() ? glm::vec3(PAL[b.kinds[i].colour % 9]) : glm::vec3(sum / (64.0 * 64 * 255)));
    n.kind_of[b.kinds[i].colour] = (int)i;
    n.tex.emplace_back();
    for (int s = 0; s < bands; s++) {
      std::vector<uint8_t> f = GridBoard::skin(k, to_upper(b.names[i]), s);
      n.tex.back().push_back(f.empty() ? 0 : texture_create(f.data(), 64, 64));
    }
  }
  if (std::vector<uint8_t> gh = rgba(k.value("ghost_tex", "")); !gh.empty()) { // laid on black, opaque: the renderer has no blending and a
    for (size_t p = 0; p < gh.size(); p += 4) // cut-out edge thins away in the small mipmaps
      for (int c = 0; c < 4; c++) gh[p + c] = c == 3 ? 255 : (uint8_t)std::min(255, gh[p + c] * gh[p + 3] * 2 / 255);
    n.ghost = texture_create(gh.data(), 64, 64);
  }
  g_blocks = std::move(n); // shortcut: the old board's textures stay (a few kB a game kind), freed with the process
}

bool pp_render(const Game& g, const BoardState& b, int w, int h) {
  const json& p = b.spec["pop"];
  int garbage = p.value("garbage", 8), pf = p.value("pop_frames", 20);
  View v;
  v.w = w, v.h = h, v.snap_off = true;
  v.sky = hex_colour(b.spec.value("tint", "#202838")) * 0.3f;
  v.ambient = glm::vec3(0.1f), v.sun = glm::normalize(glm::vec3(-0.45f, 0.55f, 0.7f));
  v.proj = glm::ortho(0.0f, (float)w, 0.0f, (float)h, -400.0f, 400.0f);
  ps1_begin(v);
  auto blob = [&](float x, float y, float s, int colour, glm::vec3 tint, float lit, float sx, float sy, int nubs) {
    auto it = g_blocks.by_colour.find(colour);
    GLuint t = it == g_blocks.by_colour.end() ? 0 : it->second;
    glm::mat4 at = glm::scale(glm::translate(glm::mat4(1), {x + s / 2, h - y - s / 2 - (1 - sy) * s / 2, 0}), {s * sx, s * sy, s});
    for (size_t i = 0; i < g_blocks.model->nodes.size(); i++)
      if (const Node& nd = g_blocks.model->nodes[i]; nd.mesh.count) {
        Material m = nd.mat;
        m.tex = t ? t : m.tex, m.tint = t ? tint : tint * glm::vec3(PAL[colour % 9]), m.self_lit = lit, m.gain = 1.25f;
        if ((int)i != g_blocks.nub) ps1_draw(nd.mesh, m, at * g_blocks.node[i]);
        else
          for (int d = 0; d < 4; d++)
            if (nubs >> d & 1) ps1_draw(nd.mesh, m, at * glm::rotate(glm::mat4(1), d * 1.5707963f, glm::vec3(0, 0, 1)) * g_blocks.node[i]);
      }
  };
  auto side = [&](const BoardState& s, bool me) {
    glm::vec4 wl = GridBoard::pp_box(g, me ? "WELL" : "WELL_2", w, h), nx = GridBoard::pp_box(g, me ? "NEXT" : "NEXT_2", w, h);
    float cs = GridBoard::pp_cell(s, wl, 0, 0).z;
    bool lost = (me && b.result < 0) || (!me && b.result > 0);
    int t = b.bout_t, red_f = me ? 10 : 0, out_f = me ? 20 : 40;
    float drop = 0;
    if (lost && t >= red_f) {
      float k = std::min(1.0f, (t - red_f) / (float)out_f);
      drop = k * k * wl.w * 1.1f;
      if (k >= 1) return;
    }
    float quake = GridBoard::pp_quake(s) * h / 480.0f;
    auto at = [&](int x, int y) { glm::vec4 r = GridBoard::pp_cell(s, wl, x, y); return glm::vec2(r.x, r.y + quake + drop); };
    for (int y = s.hidden; y < s.h; y++)
      for (int x = 0; x < s.w; x++) {
        int i = y * s.w + x, c = s.cell[i];
        if (!c) continue;
        glm::vec3 tint(1);
        float lit = 0.06f;
        glm::vec2 sc = GridBoard::pp_scale(s, x, y);
        float sx = sc.x, sy = sc.y;
        if (s.ph == 2 && (int)s.popping.size() > i && s.popping[i] && pf - s.ph_t < 6) tint = glm::vec3(2.4f), lit = 1, c = garbage;
        if (s.fx_join > 0 && (int)s.joined.size() > i && s.joined[i]) tint *= 1.6f;
        int col = c;
        if (lost && t < red_f) tint *= glm::vec3(1.8f, 0.45f, 0.45f);
        else if (lost) col = garbage;
        int nubs = 0;
        if (c != garbage && !lost)
          for (int d = 0; d < 4; d++) {
            int nx2 = x + (d == 0 ? 1 : d == 2 ? -1 : 0), ny = y + (d == 1 ? -1 : d == 3 ? 1 : 0);
            if (nx2 >= 0 && nx2 < s.w && ny >= s.hidden && ny < s.h && s.cell[ny * s.w + nx2] == c) nubs |= 1 << d;
          }
        glm::vec2 q = at(x, y);
        blob(q.x, q.y, cs, col, tint, lit, sx, sy, nubs);
      }
    if (s.active && !b.result && !b.reveal_t && s.cur.cols.size() == s.cur.cells.size()) {
      bool join = s.cur.cols.size() == 2 && s.cur.cols[0] == s.cur.cols[1];
      for (size_t i = 0; i < s.cur.cells.size(); i++) {
        int x = s.px + s.cur.cells[i].x, y = s.py + s.cur.cells[i].y, nubs = 0;
        if (y < s.hidden - 1) continue;
        if (join) {
          glm::ivec2 d = s.cur.cells[1 - i] - s.cur.cells[i];
          nubs = 1 << (d.x > 0 ? 0 : d.x < 0 ? 2 : d.y < 0 ? 1 : 3);
        }
        glm::vec2 q = at(x, y);
        blob(q.x, q.y, cs, s.cur.cols[i], glm::vec3(y < s.hidden ? 0.5f : 1), 0.06f, 1, 1, y < s.hidden ? 0 : nubs);
      }
    }
    float ns = std::floor(std::min(nx.z / 2.6f, nx.w / 3.2f));
    glm::vec2 s0(nx.x + nx.z * 0.3f - ns / 2, nx.y + nx.w * 0.06f), s1(nx.x + nx.z * 0.72f - ns / 2, nx.y + nx.w * 0.06f + ns * 1.1f);
    float k = s.fx_next / 6.0f;
    for (size_t q = 0; q < s.queue.size() && q < 2; q++) {
      const BoardPiece& kd = s.kinds[s.queue[q]];
      glm::vec2 o = q == 0 ? s0 + (s1 - s0) * k : s1 + glm::vec2(0, ns * 2.2f * k);
      bool join = kd.cols.size() == 2 && kd.cols[0] == kd.cols[1];
      for (size_t i = 0; i < kd.cols.size() && i < 2; i++)
        if (o.y + (1 - (float)i) * ns + ns <= nx.y + nx.w + 0.5f)
          blob(o.x, o.y + (1 - (float)i) * ns, ns, kd.cols[i], glm::vec3(q ? 0.7f : 1), 0.06f, 1, 1, join ? (i ? 8 : 2) : 0);
    }
  };
  side(b, true);
  side(*b.rival, false);
  return true;
}

void load(Game& g) {
  if (!g.rec.contains("grid_board") || !g.rec["grid_board"].is_object() || !g.ui) return;
  auto b = std::make_shared<BoardState>();
  json spec = g.rec["grid_board"];
  if (spec.contains("levels")) spec["start_level"] = (int)Ui::value(g, "start_level"); // the level select's choice (var start_level)
  if (spec.contains("ladder")) {
    json sd = spec.value("seed", json(1));
    uint32_t seed = sd.is_number() ? (uint32_t)sd.get<int>() : (uint32_t)std::chrono::steady_clock::now().time_since_epoch().count();
    int stage = std::max(1, (int)Ui::value(g, "stage")), n = (int)spec["ladder"].size();
    GridBoard::versus(*b, spec, stage, (int)Ui::value(g, "eased"), seed + (uint32_t)Ui::value(g, "continues") * 7919u + stage * 31u);
    b->score = b->shown = b->count_to = (int)Ui::value(g, "score");
    if (Ui::value(g, "reveal") > 0) {
      b->reveal_t = b->reveal_len = spec.value(stage == n ? "boss_reveal_frames" : "reveal_frames", 150), Ui::set(g, "reveal", 0);
      pp_log("reveal opponent=%s speed=%d colours=%d", b->rival->spec.value("actor", "").c_str(), GridBoard::gravity_frames(*b), b->ncol);
    }
    if (std::string f = spec.value("stats_store", ""); !f.empty())
      if (json t = json::parse(read_text(user_file(f)).empty() ? "null" : read_text(user_file(f)), nullptr, false); t.is_object())
        Ui::set(g, "top", t.value("best", 0)), Ui::set(g, "best_stage", t.value("best_stage", 0));
  } else GridBoard::make(*b, spec);
  if (std::string f = store_path(g); !f.empty() && b->spec.contains("levels")) // the saved top three, else the record's own
    if (json t = json::parse(read_text(f).empty() ? "null" : read_text(f), nullptr, false); t.is_array() && !t.empty()) b->top3 = t;
  if (b->top3.is_array() && !b->top3.empty()) Ui::set(g, "top", b->top3[0].value("score", 0)); // TOP: set here, never during a run
  g.ui->goal = b->mode == "fall" ? "Goal: clear lines" : b->mode == "match" ? "Goal: match cells" : "Goal: find the hidden word";
  if (b->rival) g.ui->goal = "Goal: win all " + std::to_string(spec["ladder"].size()) + " bouts of the ladder, stage " + std::to_string(b->stage);
  g.ui->mods["board"] = b;
  sync(g, *b);
  if (b->spec.contains("blocks") && b->mode == "fall") blocks_load(*b);
  if (g.rec["ui"].contains("art")) { // the ui art's pictures decoded and sized now, not on the first frame that shows them
    static std::vector<uint8_t> scratch(game_resolution.w * game_resolution.h * 4);
    UiCanvas cv{g, scratch.data(), game_resolution.w, game_resolution.h, glm::vec2(-1)};
    for (const char* s : {"menu", "hud", "game_over"}) Ui::art(cv, s);
    if (b->rival) {
      std::string pic = pp_pic(*b);
      float U = game_resolution.w / 32.0f;
      Ui::picture(cv, pic, GridBoard::pp_box(g, "PORTRAIT", cv.w, cv.h)), Ui::picture(cv, pic, {0, 0, 8 * U, 8 * U});
    }
  }
  if (g.state == "play" && g.happened) g.happened("board", "ready"); // PLAY AGAIN: the run starts again
}

} // namespace

int GridBoard::band(const BoardState& b) {
  const json& bands = b.spec["blocks"].value("bands", json::array({1}));
  int n = 0, lv = level(b);
  for (size_t i = 1; i < bands.size(); i++) n += lv >= bands[i].get<int>();
  return n;
}

bool GridBoard::render(const Game& g) {
  const BoardState* bp = st(g);
  if (!bp || bp->mode != "fall" || !bp->spec.contains("blocks") || !g_blocks.model || g_blocks.key != bp->spec["blocks"].dump() || g.state != "play") return false;
  const BoardState& b = *bp;
  GLint vp[4];
  glGetIntegerv(GL_VIEWPORT, vp); // the picture being drawn (a state query, no read-back)
  int w = vp[2], h = vp[3];
  glm::vec4 well = Ui::art_rect(g, "hud", "WELL", w, h);
  if (well.z <= 0) return false;
  if (b.rival) return pp_render(g, b, w, h);
  View v;
  v.w = w, v.h = h, v.snap_off = true; // a pixel-exact grid: no 320 x 240 vertex snap
  v.sky = hex_colour(g.rec.value("sky", "#000000"));
  v.ambient = glm::vec3(0.1f), v.sun = glm::normalize(glm::vec3(-0.45f, 0.55f, 0.7f)); // upper left, in front: lit top and left bevels, dark bottom and right
  v.proj = glm::ortho(0.0f, (float)w, 0.0f, (float)h, -400.0f, 400.0f); // the picture's pixels, y up
  ps1_begin(v);
  int band = GridBoard::band(b);
  auto tex = [&](int kind) { return kind >= 0 && kind < (int)g_blocks.tex.size() && band < (int)g_blocks.tex[kind].size() ? g_blocks.tex[kind][band] : 0; };
  auto cube = [&](float x, float y, float cw, float ch, GLuint t, glm::vec3 tint, float lit) { // a cell's box, picture pixels from the top
    glm::mat4 at = glm::scale(glm::translate(glm::mat4(1), {x + cw / 2, h - y - ch / 2, 0}), {cw, ch, std::min(cw, ch)});
    for (size_t i = 0; i < g_blocks.model->nodes.size(); i++)
      if (const Node& nd = g_blocks.model->nodes[i]; nd.mesh.count) {
        Material m = nd.mat;
        m.tex = t ? t : m.tex, m.tint = tint, m.self_lit = lit, m.gain = 1.25f; // the front face at its sheet's colour under the lower light
        ps1_draw(nd.mesh, m, at * g_blocks.node[i]);
      }
  };
  auto kind_of = [&](int colour) { auto it = g_blocks.kind_of.find(colour); return it == g_blocks.kind_of.end() ? 0 : it->second; };
  float cw = well.z / b.w, ch = well.w / (b.h - b.hidden); // fitted exactly into WELL
  auto at = [&](int x, int y) { return glm::vec2(well.x + x * cw, well.y + (y - b.hidden) * ch); };
  bool flash = b.fire_t > 0 && b.fire_len - b.fire_t < (b.fx_big > 0 ? 14 : b.fire_rows.size() >= 4 ? 8 + b.spec.value("hit_stop", 0) : 6); // firing rows: white first
  glm::vec3 stack(1 + 0.5f * b.fx_big / 20.0f); // a TETRIS or T-spin: the whole stack brightens and fades back (colour only)
  for (int y = b.hidden; y < b.h; y++)
    for (int x = 0; x < b.w; x++)
      if (int c = b.cell[y * b.w + x]) {
        bool lit = flash && std::count(b.fire_rows.begin(), b.fire_rows.end(), y);
        bool fresh = b.fx_lock > 0 && std::count(b.fx_cells.begin(), b.fx_cells.end(), glm::ivec2(x, y)); // just locked: a brief brighten
        glm::vec2 p = at(x, y);
        cube(p.x, p.y, cw, ch, tex(kind_of(c)), lit ? glm::vec3(3) : stack * (fresh ? 1 + 0.6f * b.fx_lock / 8.0f : 1.0f), lit ? 1.0f : 0.06f);
      }
  if (b.active || !b.frame_mode) {
    if (b.spec.value("ghost", false) && g_blocks.ghost) // the landing place, never over the piece itself
      for (int gy = GridBoard::ghost_y(b); auto& c : b.cur.cells) {
        int x = b.px + c.x, y = gy + c.y;
        bool mine = std::any_of(b.cur.cells.begin(), b.cur.cells.end(), [&](const glm::ivec2& o) { return b.px + o.x == x && b.py + o.y == y; });
        if (!mine && y >= b.hidden) cube(at(x, y).x, at(x, y).y, cw, ch, g_blocks.ghost, g_blocks.colour[b.cur.kind] * 1.6f, 1.0f);
      }
    for (auto& c : b.cur.cells)
      if (b.py + c.y >= b.hidden) cube(at(b.px + c.x, b.py + c.y).x, at(b.px + c.x, b.py + c.y).y, cw, ch, tex(b.cur.kind), glm::vec3(1), 0.06f);
  }
  auto piece = [&](glm::vec4 r, int kind, float cs, float dim) { // a kind in its spawn turn, centred in a box
    glm::ivec2 lo(99), hi(-99);
    for (auto& c : b.kinds[kind].cells) lo = glm::min(lo, c), hi = glm::max(hi, c);
    float ox = r.x + (r.z - (hi.x - lo.x + 1) * cs) / 2, oy = r.y + (r.w - (hi.y - lo.y + 1) * cs) / 2;
    for (auto& c : b.kinds[kind].cells) cube(ox + (c.x - lo.x) * cs, oy + (c.y - lo.y) * cs, cs, cs, tex(kind), glm::vec3(dim), 0.06f);
  };
  if (glm::vec4 r = Ui::art_rect(g, "hud", "HOLD", w, h); r.z > 0 && b.hold_kind >= 0) piece(r, b.hold_kind, std::min(r.z, r.w) / 5, b.hold_used ? 0.45f : 1);
  if (glm::vec4 r = Ui::art_rect(g, "hud", "NEXT", w, h); r.z > 0 && !b.next_hidden && !b.queue.empty()) {
    float slot = r.w / b.queue.size(), cs = std::min(r.z / 5, slot / 3);
    for (size_t i = 0; i < b.queue.size(); i++) piece({r.x, r.y + i * slot, r.z, slot}, b.queue[i], cs, 1);
  }
  return true;
}

namespace {
struct Reg {
  Reg() {
    Ui::mod({load, step, draw});
    Ui::verb("board", [](Game& g, const std::vector<std::string>& w) {
      if (BoardState* b = st(g)) act(g, *b, std::vector<std::string>(w.begin() + 1, w.end()));
    });
  }
} reg;
} // namespace
