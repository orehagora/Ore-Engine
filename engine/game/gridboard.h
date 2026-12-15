#pragma once
// Base grid_board_puzzle: a cell board with piece rules, on the ui screen (a record's "ui" with "screen": true).
// Three modes, one record key "grid_board" (absent: nothing changes); every number is data, defaults in gridboard.cpp:
//   "grid_board": {"mode": "fall" | "match" | "word", "w": 10, "h": 14, "seed": 1, "bot_every": 0.07,
//     fall:  falling pieces, full rows clear and the rows above drop. "tempo": 0.5 (s a row), "per_level": 10 (lines a level),
//            "speedup": 0.85, "pieces": {"bar": {"cells": [[0,0],[1,0],[2,0]], "colour": 2}}, "points": [0, 100, 300, 500, 800] (by rows).
//            Keys: Left/Right (A/D) move, Up (W) turn, Down (S) soft drop, Space hard drop.
//     match: swap two neighbours; runs of "run": 3 or more clear, cells above fall (gravity) and new ones fill from the seeded
//            stream, chains count. "colours": 5, "moves": 0 (a limit; 0 endless), "target": 0 (score to win at the limit),
//            "points": 10 a cell, chains times the chain number. Keys: arrows move the cursor, Space grabs, an arrow swaps.
//     word:  guess a hidden word: each letter hit (right place), present (elsewhere) or miss. "words": [...] (all one length;
//            the answer is one of them by the seed, or "answer"), "tries": 6. Keys: letters, Backspace, Enter.
//     fall, optional keys (absent = the behaviour above):
//            "hidden": rows above row 0 (in collision), "spawn": {"x", "y", "drop"} (box top-left, y from visible row 0),
//            "pieces".*."box": n (turn about the n x n box centre; cells kept as written), "turns": 1 (accepted, unchanged),
//            "kicks": [[dx, dy], ...] (dy -1 one row up), "supply": "uniform" | "bag", "preview": 1-3, "seed": int | "run",
//            "hold", "ghost": bool, "soft_points"/"hard_points" (a row), "score_cap", "keys": "raw" | "table" (the key
//            table's board_* rows; arrows alternates, Up hard drop). "frame_step": true runs the rules in whole 60 Hz frames
//            (GridBoard::frame) and turns on the frame keys: "gravity": [frames a row by level], "das"/"arr" (13/4),
//            "soft_rate", "carry_repeat", "lock_frames", "lock_resets", "entry_frames", "buffer_frames", "clear_frames",
//            "full_firing_frames", "hit_stop", "bot_every" (frames then); a top-out then plays 60 frames before the result.
//     fall, the classic-rules keys (each off unless named; tetris.md 4.2 EA01-EA19):
//            "pieces".*."orient": [[[x,y]...]...] origin-relative states, clockwise order, the first is the spawn state;
//            "spawn": {"origin": [x, y]} (y from visible row 0); "levels": {"base": 0, "first_up": "nes"} (level from 0,
//            first level-up at min(10s+10, max(100, 10s-50)) lines), "start_level"; "supply": "reroll"; "entry_by_row":
//            [frames by lock height]; "first_wait_frames"; "topout": "lock_overlap"; "hidden_cells": "drop"; "clear_seq":
//            {steps, step_frames, align, align_offset, drop_after_first, end_after_first, columns, flash_rows_min};
//            "das_mode": "nes"; "soft": {start_frames, release_after_lock, only_down}; "next_toggle"; "hard_drop": false
//            (no hard drop, Up does nothing); "pause_key"; "danger": {on_height, off_height}; "curtain": {delay_frames,
//            row_frames, rows, hold_frames}; "table": [{name, score, level}] top three (saved in the record's ui "store").
//            "bot_skill": "novice" | "human" | "perfect" and "bot_think" [lo, hi] frames: the auto-player holds keys
//            through the same frame rules (DAS-limited; hard drop and hold when the record allows them) instead of acting at once.
//     fall, the modern-rules keys (each off unless named): "kicks": {"<piece name>" | "*": {"0>1": [[dx, dy], ...], ...}} a kick
//            list per piece and turn (states by "orient" index; dy -1 one row up); "preview" up to 6; "scoring": {"spin_piece": "t",
//            "tspin": [by rows], "tspin_mini": [by rows], "b2b": 1.5, "combo": 50, "perfect": [by rows], "perfect_b2b": n} (all
//            times the level the clear was made at); "callouts": {"four", "tspin", "mini", "b2b", "perfect", "combo", "frames"};
//            "danger" also tints the well's frame. Events (g.happened("board", e)): move, rotate, soft_step, hard_drop, lock, hold,
//            clear_1..clear_4, four_rows, tspin, tspin_mini, back_to_back, combo, perfect_clear, level_up, danger_on, danger_off,
//            top_out (and the classic clear_step, drop, spawn, curtain_full), rotate_blocked (a turn refused), ready (PLAY AGAIN),
//            new_high (the run ends over the best score); "board_combo" with the combo step as its detail.
//     fall, "blocks": {"model": glb, "piece_tex": "...mino_{piece}.png" ({piece}: the kind's name in capitals), "band_tex":
//            "...band_{band}.png", "bands": [first level of each band], "ghost_tex": png} draws every cell, the piece, the ghost,
//            HOLD and NEXT as the block model, front-on in an orthographic camera, fitted into the record's ui "art" hud boxes
//            WELL, HOLD, NEXT (GridBoard::render); each face the piece's sheet x the band's x 2 (mid-grey keeps the colour).
//            Without "art" or "blocks" the board is the flat 2D one.
// Ui vars the widgets and achievements read ("/vars/lines"): score, lines, level, pieces, matches, chain (best), moves, guesses,
// solved. Ui action "board left|right|turn|ccw|soft|drop|hold|swap x y x y|guess word" is the same as the keys (and a button's "do").
// The auto-player plays every mode: it picks the placement, the swap or the word and says so in its plan line.
#include <glm/glm.hpp>
#include <nlohmann/json.hpp>
#include <memory>
#include <string>
#include <vector>

struct Game;

struct BoardPiece {
  std::vector<glm::ivec2> cells; // normalised: smallest x and y are 0 (a "box" piece: as written in its box; "orient": origin-relative)
  std::vector<std::vector<glm::ivec2>> orient; // "orient": every state, clockwise; cells = orient[ori]
  std::vector<int> cols;
  int colour = 1, box = 0, turns = 4, kind = 0, ori = 0; // kind: its place in kinds
};

enum BoardKey { BK_LEFT, BK_RIGHT, BK_SOFT, BK_HARD, BK_CW, BK_CCW, BK_HOLD, BK_FLASH, BK_NEXT, BK_PAUSE, BK_N }; // frame input: held this frame

constexpr int NO_PLAN = -99; // goal_x before the auto-player plans (an origin-relative piece may rest at x -1)

struct BoardState {
  nlohmann::json spec;
  std::string mode;
  int w = 10, h = 14, run = 3, ncol = 5, colours_max = 8;
  std::vector<int> cell; // row 0 is the top; 0 empty, else a colour 1..
  std::vector<BoardPiece> kinds;
  uint32_t rng = 1;
  // fall
  BoardPiece cur, next;
  int px = 0, py = 0, rot = 0, goal_x = NO_PLAN, goal_rot = 0, per_level = 10;
  double drop_t = 0, tempo = 0.5, speedup = 0.85, act_t = 0, hold_t = 0;
  std::vector<int> points;
  std::vector<int> queue; // kinds coming (NEXT is queue[0]); bag: what is left of the bag after them
  std::vector<int> bag;
  int hidden = 0, hold_kind = -1, last_kind = -1, frames = 0, soft_rows = 0;
  bool hold_used = false, frame_mode = false, table = false; // table: "keys": "table"
  double frame_acc = 0, gravity_mult = 1; // gravity_mult: a profile's slower gravity (Gentle), frames rounded up
  // frame rules (frame_step): the phase of the piece and its counters, all in frames
  int g_t = 0, lock_t = 0, resets = 0, entry_t = 0, fire_t = 0, fire_len = 0, smother_t = -1, buf = -1, buf_t = 0, das_n[3] = {};
  bool active = true, prev[BK_N] = {};
  std::vector<int> fire_rows; // full rows firing (their flash), removed when fire_t ends
  // classic-rules state (tetris.md 4.2): level model, clear sequence, soft drop, waits, counters, curtain, events
  int base = 1, start = 0, clear_at = -1, clear_n = 0, wait_t = 0, soft_t = 0, soft_n = 0, danger = 0, tetrises = 0, level_ups = 0;
  int pend = -1, refused = 0, think_t = 0, bot_mark = 0, bot_n = 0; // pend: the table row waiting for its name; think_t: the auto-player's pause on a new piece
  uint32_t bot_rng = 7; // the auto-player's own stream: its choices never change the deal
  bool first_up = false, white = false, next_hidden = false, soft_wait = false;
  // modern-rules state ("scoring", "callouts"): the last action a turn (T-spin), its kick the table's last, the chains, the callout
  int spin = 0, combo = -1, tspins = 0, b2bs = 0, best_combo = 0, perfects = 0, call_t = 0; // spin: 0 none, 1 mini, 2 full (this lock)
  bool spun = false, far_kick = false, b2b = false, pc = false;
  std::vector<std::string> call;          // the callout lines shown over the well for call_t frames
  // game feel (GridBoard::feel, frames): a shake (down: the hard drop's thud), the big clear's flash, the lock's brighten, LEVEL's pulse
  int fx_shake = 0, fx_shake_len = 1, fx_big = 0, fx_lock = 0, fx_level = 0, danger_t = 0;
  float fx_amp = 0;
  bool fx_down = false;
  std::vector<glm::ivec2> fx_cells;       // the cells that just locked
  std::vector<int> count;                 // pieces spawned by kind
  std::vector<std::string> names, ev;     // kind names; this frame's events (clear_step, drop, danger_on, danger_off, curtain_full, ...)
  nlohmann::json top3 = nlohmann::json::array(); // "table": the top three {name, score, level}
  // match
  int cx = 0, cy = 0, moves = 0, target = 0, best_chain = 0;
  bool grab = false;
  // word
  std::vector<std::string> words;
  std::string answer, typed;
  std::vector<std::string> guesses;
  int tries = 6;
  // all
  int score = 0, lines = 0, pieces = 0, matches = 0, solved = 0;
  bool over = false, done = false, held[40] = {}; // done: the results screen has been opened
  double bot_t = 0;
  std::shared_ptr<BoardState> rival;
  BoardState* foe = nullptr;
  nlohmann::json ai = nlohmann::json::object();
  std::vector<char> popping;
  int ph = 0, ph_t = 0, chain = 0, pop_at = -9999, tray = 0, carry = 0, sent = 0, soft_pend = 0, qt_t = 0, ready_t = 0, reveal_t = 0, reveal_len = 0;
  int stage = 0, result = 0, bout_t = 0, pops = 0, full_blocks = 0, fx_flip = 0, fx_next = 0, fx_hit = 0, fx_warn = 0, fx_land = 0, fx_clear = 0;
  int shown = 0, count_to = 0, count_step = 0, act_cd = 0, ai_gap = 0, plan_chain = 0, last_fire = 0, land_rows = 0;
  int fx_quake = 0, quake_amp = 0, fx_off = 0, off_n = 0, fx_send = 0, send_n = 0, thuds = 0, thud_t = 0, fx_join = 0, jitter = 0, last_lock = 0;
  bool fell = false, dropped = false, allclear = false, ai_soft = false;
  std::vector<char> joined;
  uint32_t aux_rng = 9;
};

namespace GridBoard {
// rules (no Game needed; the checks drive these)
void make(BoardState& b, const nlohmann::json& spec);         // a fresh board from the record's "board" over the defaults
uint32_t roll(BoardState& b, uint32_t n);                      // the seeded stream
bool fits(const BoardState& b, const BoardPiece& p, int x, int y);
BoardPiece turned(const BoardPiece& p, int dir = 1);           // a quarter turn (1 clockwise, -1 back), normalised or about its box
bool spawn(BoardState& b);                                     // the next piece enters at the top; false: no room
bool move(BoardState& b, int dx);
bool turn(BoardState& b, int dir = 1);                         // tries the kicks in order; refused: nothing changes
bool hold(BoardState& b);                                      // swap with the hold slot once a piece; false: refused (or a top-out)
int ghost_y(const BoardState& b);                              // the row the piece would land on
int level(const BoardState& b);                                // 1 + lines / per_level ("levels": from the start level, first level-up rule)
int first_up(int start);                                       // lines to the first level-up from this start level (min(10s+10, max(100, 10s-50)))
int curtain_rows(const BoardState& b);                         // curtain rows drawn now (0 before "delay_frames" after the failing lock)
bool curtain_full(const BoardState& b);                        // confirm counts from here
int rank(const nlohmann::json& table, int score);              // 0-2: where this score goes in the top three (a tie goes to the new one), -1 none
void bot_keys(BoardState& b, bool in[BK_N], std::string* why); // the auto-player's held keys this frame (bot_skill boards)
int gravity_frames(const BoardState& b);                       // frames a row at this level (frame_step)
void frame(BoardState& b, const bool keys[BK_N]);              // one 60 Hz frame of the fall rules (frame_step)
int frames_in(BoardState& b, double dt);                       // whole frames in dt (the rest carried)
void top_out(BoardState& b);                                   // Smothered: 60 frames, then over (at once without frame_step)
bool down(BoardState& b);                                      // one row; false: it rests
int lock(BoardState& b);                                       // the piece joins the stack; rows cleared (0..)
int clear_rows(BoardState& b);
int drop(BoardState& b);                                       // hard drop and lock; rows cleared
int resolve(BoardState& b);                                    // match: clear runs, fall, refill until still; cells cleared
bool swap(BoardState& b, int x1, int y1, int x2, int y2);      // match: a neighbour swap that makes a run; false (and put back) if none
int gain(const BoardState& b, int x1, int y1, int x2, int y2); // cells a swap would clear (0 none), the board untouched
std::vector<int> word_check(const std::string& answer, const std::string& guess); // 2 hit, 1 present, 0 miss
bool guess(BoardState& b, const std::string& word);            // word: score it; false if not a listed word
std::string pick_word(const BoardState& b);                    // the auto-player's next guess: a word that fits every answer so far
void place(const BoardState& b, int& best_x, int& best_rot, int& cleared, int& holes, double* score = nullptr); // fall: the best resting place now
void checks();                                                 // --sim grid_board_checks (gridboard_checks.cpp)
int pop_marks(const std::vector<int>& c, int w, int h, int run, int top, int garbage, std::vector<char>& mark, std::vector<int>* sizes, int* colours);
int pop_points(const nlohmann::json& pop, int step, const std::vector<int>& sizes, int colours, int popped);
int garbage_rate(const BoardState& b);
int garbage_of(int points, int rate, int& carry);
std::vector<int> tray_icons(const nlohmann::json& pop, int n, bool* plus);
std::vector<glm::ivec2> pair_moves(const BoardState& b);
void pair_ai(BoardState& b, std::string* why);
void versus(BoardState& b, const nlohmann::json& spec, int stage, int eased, uint32_t seed);
void bout(BoardState& b, const bool keys[BK_N], bool auto_player, std::string* why);
int ladder_run(const nlohmann::json& spec, uint32_t seed, const nlohmann::json& player, int last, int continues, int* used, bool print, int* stats = nullptr);
bool hint_on(const BoardState& b);
glm::vec4 pp_box(const Game& g, const char* name, int w, int h);
glm::vec4 pp_cell(const BoardState& b, glm::vec4 well, int x, int y);
int pp_voice_pitch(const BoardState& b);
glm::vec2 pp_scale(const BoardState& b, int x, int y);
float pp_quake(const BoardState& b);
extern bool log_on;
extern bool log_print;
bool render(const Game& g);                                    // "blocks": the board in 3D (Game::draw); true when it drew (nothing else is)
int band(const BoardState& b);                                 // "blocks": the level band now (0..)
std::vector<uint8_t> skin(const nlohmann::json& blocks, const std::string& piece, int band); // "blocks": a piece's sheet in a level band (64 x 64 RGBA)
void feel(BoardState& b);                                      // one frame of the game-feel timers from this frame's events
glm::vec2 shake(const BoardState& b);                          // the screen shake now (pixels)
int bot_run(const nlohmann::json& rec, uint32_t seed, int frames, const std::string& skill); // --sim grid_board_bot <prompt> <seed> <frames> <skill>: a logged auto-player run
int shots(const nlohmann::json& rec, const std::string& dir, int frames); // --sim grid_board_shots <prompt> <dir> [frames]: TV pictures of every screen, then the auto-player for frames
} // namespace GridBoard
