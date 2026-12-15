# tetris: Ore build brief (Planning phase, run tetris-71207, brief B1)

Title (the prompt, exact, lower case everywhere it is named): **tetris**. Record key `tetris` in `library/prompts.json` (replaces the old record; the old "Kilnfall" record is not reused).
Written 2026-12-07. Pre plan: `tetris_preplan.md` (main mode: endless run, `skill-based, not planned`). Source evidence: `library/refs/tetris/run_71207/` (SOURCE_PACK.md primary, RULES_SOURCE_STUDY.md, PRESENTATION_SOURCE_STUDY.md, captures/CAPTURES.md). Appeal list: `tetris_fun_mechanics.md`.

**Total elapsed estimate, prompt to playable: 58 minutes** (table in section 15; basis: one board base extended, no models, no levels, 2D art only).

Legend. `[S]` = from the source pack (cite the pack/capture id). `[G]` = GENERATED here because the pack has an accepted gap or because Ore needs a replacement (reason given; all `[G]` rows are collected in section 19). `[A]` = ADDED feel that changes no rule, timing or scoring. "NES px" = the original's 256x224 frame; the 640x480 boxes below are the 960x720 capture pixels x 2/3 (the capture is the NES frame at 3.75 x 3.214 on 4:3), so each box is traceable to its capture.

## 1. Concept, frame rate, target player, risk and reward

- **Concept (N12.1):** stack seven falling four-block shapes in a ten-by-twenty well, clear full rows, and survive a speed that only ever rises.
- **Frame rate (C01.1, D10.1, N11.4):** 60 Hz fixed step (`frame_step`). The original runs 60.0988 Hz [S1 #12]; Ore steps at exactly 60, so every wall-clock time is 0.16% longer than the cartridge's. All timings below are frames. [G, reason: engine steps in whole 60 Hz frames]
- **Target player (B17.1, N01.2, N09.1):** skill-based; a port, so the original's settings are matched. The beginner knob is the start level (0 is slowest), nothing else.
- **Risk and reward in one sentence (N07.1, B01.1, B11.1):** the only way to earn the 1200-point four-row clear is to leave one column open and the stack tall, and every extra row stacked brings the top-out closer while the speed rises.
- **Main source of fun (B04.1):** game essence (risk next to reward, B20.1: competition against the TOP score plus chance from the deal).

## 2. Defining characteristics, each with a playable acceptance check

Every check is a frame-stepped run in Ore with a fixed seed unless said (see section 14 for how they are automated). IDs are stable.

| ID | Characteristic | Playable acceptance check |
|---|---|---|
| DC01 | Ten-by-twenty well, seven pieces, a piece only moves, turns and falls: no hold, no ghost, no hard drop, no kicks, no lock delay [S SOURCE_PACK 4, RULES 10] | Up arrow and W do nothing during play. A piece beside a wall that needs a column outside cannot turn and nothing shifts it. No ghost outline and no HOLD box on screen. A resting piece locks on the first gravity tick that cannot move it (at level 0 it can sit up to 48 frames). |
| DC02 | Sideways slide with a charge: move on the press frame, again at frame 16, then every 6 (0, 16, 22, 28...); charge frozen, not reset, through entry delay and line clear; a blocked move re-tries every frame [S RULES 4 #23b-26] | Hold Right from frame 0: the piece moves on frames 0, 16, 22, 28. Hold Right across a lock: the next piece moves on its first controllable frame without a 16-frame pause. Push into a wall, turn the piece away, the slide continues on the next frame. |
| DC03 | Gravity staircase 48 down to 1 frame a row by level; soft drop starts 3 frames after the press and then steps every 2 frames [S #13, #14] | Level 0: a piece falls one row every 48 frames. Level 18: 3. Level 19: 2. Level 29: 1. Down held from spawn: first soft row 3 frames after the press, then every 2 frames. |
| DC04 | Entry delay by lock height (10 to 18 frames), 96-frame wait before the first piece can fall [S #18, #19] | Lock on the floor rows: the next piece appears 10 frames later; lock in the 15th row from the bottom or higher: 18 frames. The first piece of a run does not fall for 96 frames unless Down is pressed. |
| DC05 | The reroll deal and one NEXT piece with a hide/show key [S #29, #54, #51] | Over 10,000 seeded spawns a piece equal to the previous one occurs, but at about 3.6% (1/28) against 14.3% for a fair roll; no piece is ever the dummy. The NEXT box always shows the piece that spawns next. The next-toggle key hides and restores it. |
| DC06 | Line clear in 5 steps 4 frames apart from the middle columns outward; four rows flash the surround white [S V07b, V08, V08c, C46-C48] | Lock a one-row clear: cells vanish in columns 4-5, 3-6, 2-7, 1-8, 0-9 on five frames 4 apart, the rows drop, the next piece appears 22 frames after the first step. A four-row clear shows the same steps plus five one-frame white surrounds; one to three rows show none. |
| DC07 | Scoring 40/100/300/1200 x (level after the clear + 1); soft-drop points; cap 999,999; first level-up rule by start level; start level 0-9 and +10 [S #33-#41] | A four-row clear at level 0 that lifts the level to 1 scores 2400. From start level 9 LEVEL reads 10 at 100 lines, still 10 at 109, 11 at 110 (a late level-up fails), and 19 at 190 (the measured capture reading of 11 at 116 lines is an observation after the level-up, not the threshold). Soft drop 6 rows then lock: +6; release Down in mid-fall: only the rows of the last continuous press count. |
| DC08 | STATISTICS panel: seven icons T J Z O S L I with a red three-digit count of pieces spawned [S V05, V06] | After N spawns the seven counts sum to N (the piece in play is counted). |
| DC09 | Game over is a top-out; the curtain fills 20 rows; score 30,000 or more shows an ending scene; a top-three score opens name entry; play returns to the level select, never to the title [S R1, V09, V10, V15, V16] | Stack to the top: curtain row 1 appears 16 frames after the failing lock, a row every 4 frames; at 29,999 no ending, at 30,000 one; a rank-3-or-better score opens name entry; the level cursor then stands on the level last played. |
| DC10 | HUD arrangement of the original: A-mode box top-left, LINES above the well, TOP and SCORE top-right, NEXT, LEVEL, STATISTICS left, well in the middle [S SOURCE_PACK 3] | Compare the play screen with V05 side by side: every panel in the same relative place, every label present, all text at least 16 px on the 640x480 canvas. |
| DC11 | One endless mode; no loading screens; hard cuts between screens [S C74] | From the title to the first piece no screen shows a progress indicator; there is no win condition: the run ends only by top-out. |

## 3. World structure (W)

Single playfield, no rooms, no maps. [S SOURCE_PACK 1: "one playfield plus the menu/ending screens"]

| ID | Item | Value |
|---|---|---|
| W01 | Grid | 10 columns x 20 visible rows, cell 20 x 18 px on the 640x480 canvas (well interior 200 x 360 px; the original cell is 20.0 x 17.1 px at this scale, so 20 x 18 is the nearest whole pixel pair) [G] |
| W02 | Hidden rows | 2 rows above visible row 0, inside collision (rotation at the top may place cells there); cells that lock there are dropped, they do not stay and do not end the game [S RULES #2, #11, #48] |
| W03 | Spawn | origin column 5 (0-indexed), row 0 (top visible row), every piece; spawn orientations Td, Jd, Zh, O, Sh, Ld, Ih [S #3, #4] |
| W04 | Boundaries | left/right walls (columns -1 and 10) and floor (row 20) block; nothing blocks above row -2 except the stack |
| W05 | Placement of the well | interior x 232-432, y 60-420; frame x 224-440, y 52-428 (see SC06) [G, arrangement from V05 at 2/3 scale] |
| W06 | Obstacles | none except the player's own stack; no garbage rows |
| W07 | Seeds | `"seed": "run"` for play (a new deal each run, D13.4: the clock, which the player cannot steer); fixed integers in checks |

Piece table [S SOURCE_PACK 5] (x right, y down from the origin; clockwise = next entry; counter-clockwise = previous; two-state pieces toggle; O fixed):

| Piece | Clockwise orbit |
|---|---|
| T | Tu (-1,0)(0,0)(1,0)(0,-1) > Tr (0,-1)(0,0)(1,0)(0,1) > Td* (-1,0)(0,0)(1,0)(0,1) > Tl (0,-1)(-1,0)(0,0)(0,1) |
| J | Jl (0,-1)(0,0)(-1,1)(0,1) > Ju (-1,-1)(-1,0)(0,0)(1,0) > Jr (0,-1)(1,-1)(0,0)(0,1) > Jd* (-1,0)(0,0)(1,0)(1,1) |
| Z | Zh* (-1,0)(0,0)(0,1)(1,1) <> Zv (1,-1)(0,0)(1,0)(0,1) |
| O | O* (-1,0)(0,0)(-1,1)(0,1) |
| S | Sh* (0,0)(1,0)(-1,1)(0,1) <> Sv (0,-1)(0,0)(1,0)(1,1) |
| L | Lr (0,-1)(0,0)(0,1)(1,1) > Ld* (-1,0)(0,0)(1,0)(-1,1) > Ll (-1,-1)(0,-1)(0,0)(0,1) > Lu (1,-1)(-1,0)(0,0)(1,0) |
| I | Iv (0,-2)(0,-1)(0,0)(0,1) <> Ih* (-2,0)(-1,0)(0,0)(1,0) |

(* = spawn orientation.) Piece index order T, J, Z, O, S, L, I [S #30]. The rotation order is derived from the shapes, not read from the ROM table (RULES #10).

## 4. Rules spec

### 4.1 Record keys for `"grid_board"` that already exist in gridboard.h

Engine vocabulary read from `engine/game/gridboard.h` and `gridboard.cpp`. Existing keys only; additions are in 4.2.

| Key | Value | Why / source |
|---|---|---|
| `mode` | `"fall"` | falling pieces |
| `w`, `h` | 10, 20 | W01 [S] |
| `hidden` | 2 | W02 [S] |
| `frame_step` | true | whole 60 Hz frames, gives the frame keys below |
| `keys` | `"table"` | the key table's `board_*` rows (4.3) |
| `gravity` | [48,43,38,33,28,23,18,13,8,6,5,5,5,4,4,4,3,3,3,2,2,2,2,2,2,2,2,2,2,1] | frames a row, indexed by level 0-29 [S #13]; indexing from 0 is EA02 |
| `das`, `arr` | 16, 6 | [S #23b, #24]; with the existing logic the slide moves on frames 0, 16, 22, 28 (checked in EA06) |
| `carry_repeat` | true | nearest existing switch to "charge survives the entry delay"; superseded by EA06 |
| `soft_rate` | 2 | a soft step every 2nd frame [S #14]; the 3-frame start-up is EA07 |
| `soft_points` | 1 | 1 point a row; the last-press-at-lock rule is EA07 |
| `lock_frames` | 0 | no lock delay: lock on the first gravity tick that cannot fall [S #16] |
| `lock_resets` | 0 | none |
| `buffer_frames` | 0 | no input buffering for turns (the engine keeps a press for 1 frame at most, so a turn pressed during the entry delay is lost) [S: the sources do not say the original buffers a turn (fun doc section 4)] |
| `entry_frames` | 0 | replaced by `entry_by_row` (EA04) |
| `clear_frames`, `full_firing_frames`, `hit_stop` | 0, 0, 0 | replaced by `clear_seq` (EA05); the Kilnfall firing/hit-stop flash is not used |
| `kicks` | [[0,0]] | no kicks. The engine default (absent) is five kicks, so this must be written out |
| `hold` | absent | no hold [S] |
| `ghost` | absent | no ghost [S, measured about 20 min of play] |
| `preview` | 1 | one NEXT [S #54] |
| `points` | [0,40,100,300,1200] | by rows cleared, times (level + 1) [S #33] |
| `score_cap` | 999999 | [S #38] |
| `per_level` | 10 | lines a level after the first level-up (first rule: EA02) |
| `bot_every`, `bot_skill`, `bot_think` | 4, "human", [20,40] | auto-player pacing in frames (the bot is EA18) [G] |
| `seed` | `"run"` | W07 |
| `pieces` | seven entries T, J, Z, O, S, L, I with `cells` of the spawn orientation, `colour` 1-7, `style` | orientation tables are EA01 |

Record top level (the engine's vocabulary; values final unless a check fails):

```json
"tetris": {
  "title": "tetris", "prompt": "tetris", "win_return_title": "tetris",
  "genre": "Puzzle",
  "input": "controller",
  "grid_board": { "mode": "fall", "w": 10, "h": 20, "hidden": 2, "frame_step": true, "keys": "table",
    "gravity": [48,43,38,33,28,23,18,13,8,6,5,5,5,4,4,4,3,3,3,2,2,2,2,2,2,2,2,2,2,1],
    "das": 16, "arr": 6, "soft_rate": 2, "soft_points": 1, "lock_frames": 0, "lock_resets": 0, "buffer_frames": 0,
    "kicks": [[0,0]], "preview": 1, "points": [0,40,100,300,1200], "score_cap": 999999, "per_level": 10,
    "seed": "run", "bot_every": 4, "bot_skill": "human", "bot_think": [20,40],
    "levels": {"base": 0, "first_up": "nes", "start_options": [0,1,2,3,4,5,6,7,8,9], "plus_ten_key": "Left Shift"},
    "supply": "reroll", "entry_by_row": [10,10,12,12,12,12,14,14,14,14,16,16,16,16,18,18,18,18,18,18],
    "first_wait_frames": 96, "topout": "lock_overlap", "hidden_cells": "drop",
    "clear_seq": {"steps": 5, "step_frames": 4, "align": 4, "align_offset": 2, "end_after_first": 22, "drop_after_first": 18,
                  "columns": [[4,5],[3,6],[2,7],[1,8],[0,9]], "flash_rows_min": 4},
    "das_mode": "nes", "soft": {"start_frames": 3, "release_after_lock": false, "only_down": true, "points": "last_press_at_lock"},
    "next_toggle": true, "hard_drop": false, "stats": true,
    "danger": {"on_height": 16, "off_height": 14},
    "curtain": {"delay_frames": 16, "row_frames": 4, "rows": 20, "hold_frames": 133},
    "ending_min_score": [30000, 50000, 70000, 100000, 120000] },
  "keys": {"board_left":"A","board_right":"D","board_soft":"S","board_turn_cw":"E","board_turn_ccw":"Q","board_next":"F","board_pause":"R"},
  "key_lines": ["A / D  MOVE", "S  SOFT DROP", "E  TURN RIGHT", "Q  TURN LEFT", "F  HIDE / SHOW NEXT", "R  PAUSE",
                "E R ENTER SPACE  CONFIRM", "Q ESC  BACK", "LEFT SHIFT + CONFIRM  LEVEL +10",
                "PAD: D-PAD MOVE  X TURN RIGHT  Y TURN LEFT  RB PAUSE  RS CLICK NEXT"],
  "pause_items": ["RESUME", "KEYS", "SOUND", "QUIT TO TITLE"],
  "music": "mus_tetris_1", "achievement_list": true, "achievement_toast": true, "toast_scale": 0.78,
  "ui": {"screen": true, "bg": "#07080c", "confirm_keys": ["E","R","Space","Enter"], "back_keys": ["Q","Esc"],
    "store": "tetris_scores.json", "end": ["score","lines","level"],
    "vars": {"score":0,"lines":0,"level":0,"start_level":0,"pieces":0,"tetrises":0,"level_ups":0,"danger":0,
             "n_t":0,"n_j":0,"n_z":0,"n_o":0,"n_s":0,"n_l":0,"n_i":0,"top":10000},
    "images": {"quilt":"res://assets/games/tetris/quilt.png","frames":"res://assets/games/tetris/frames.png",
               "ending_bg":"res://assets/games/tetris/ending_bg.png","crafts":"res://assets/games/tetris/crafts.png",
               "icons":"res://assets/games/tetris/achievement_icons.png"} },
  "achievements": [ ...section 10... ]
}
```

`"genre": "Puzzle"` is an assumption: the coder keeps whatever genre label the catalogue accepts (the old record used "Walking sim" only because it ran in screen mode). No `mover`, `items`, `cam` keys: screen mode has no body (`ui.h`: "no body, no walking, no mouse look").

### 4.2 Engine additions needed (the board gains these; no second board is written)

All extend `GridBoard` in `engine/game/gridboard.*` and are off unless the record names them, so the existing Kilnfall-style and sandbox boards keep working. "Check" = a case in `board_checks` (`--sim board_checks`, fixed seeds).

| ID | Behaviour (exact) | Data key | Check that proves it |
|---|---|---|---|
| EA01 | Explicit orientation tables. A piece lists its orientations as origin-relative cells (section 3); clockwise = index+1, counter-clockwise = index-1, wrapping; one entry = no turn. Placement is by origin: spawn puts the origin at (5,0). A turn whose destination overlaps or leaves the well is refused and nothing changes (no kick, no sound from the rules). Needed because the existing `box` turn reproduces T, J, L but not I, S, Z (the I turn would sit one row off, S and Z one column off). | `pieces.<k>.orient`: [[[x,y]x4]...], `spawn.origin`: [5,0] | All 19 orientations equal the table in section 3 cell for cell; every piece turned four times (two-state: twice) returns to its start; a piece at the left wall in Iv-needing position refuses the turn and px, py, rot are unchanged. |
| EA02 | Level model: level counts from 0; start level 0-19; first level-up at `min(10*s+10, max(100, 10*s-50))` lines, then +1 level every 10 lines (level = s while lines < F, else s + 1 + floor((lines - F)/10)); gravity indexed by level, clamped at index 29; score multiplier = level after the clear + 1; the ui var `level` shows it; level_ups counts level gains. Replaces `level() = 1 + lines/per_level`. | `levels.base: 0`, `levels.first_up: "nes"`, ui var `start_level` | Table in section 11.3 for all 20 start levels; start 9: level 10 at 100 lines, still 10 at 109, 11 at 110, 19 at 190 (a late level-up cannot pass); a four-row clear taking level 0 to 1 scores 1200 x 2. |
| EA03 | The reroll deal: roll r in 0-7 (uniform); if r is 7 or equals the previous piece, roll again in 0-6 and deal that regardless; no history before the first piece (only 7 is rejected). The queue holds 1. | `supply: "reroll"` | 100,000 seeded deals: repeat rate between 3% and 4.2% (expected 1/28); never an out-of-range piece; same seed gives the same sequence. The original's slight T/S bias (14.73%) comes from its PRNG and spawn count and is not reproduced [G]. |
| EA04 | Entry delay by lock height: after a lock with no cleared row the next piece spawns `entry_by_row[h-1]` frames later, h = row of the locked piece's lowest cell counted from the bottom (floor row = 1). Rows 1-2: 10, 3-6: 12, 7-10: 14, 11-14: 16, 15-20: 18 (rows 19-20 are not stated by the source and take 18 [G]). A lock that clears rows uses `clear_seq` instead (no extra delay). | `entry_by_row` (20 numbers) | Lock a flat piece on the floor: spawn on frame +10; at height 8: +14; at height 16: +18. |
| EA05 | Line-clear sequence. On a lock that completes n rows: frame L+1 the rows are detected (S07/S08 start); the first erase step is the first frame t >= L+2 with t mod 4 == 0 of the global frame counter; steps at t, t+4, t+8, t+12, t+16 erase 2 cells per full row from the middle outward (columns 4-5, 3-6, 2-7, 1-8, 0-9); at t+18 the rows are removed, the stack drops and lines, score and level are applied (so the HUD changes then [G]); the next piece spawns at t+22 (first step to spawn 22 frames [S, 83 of 97 clears]). With n >= 4 the surround draws white on the 5 step frames only. | `clear_seq` (section 4.1) | Frame log of a one-row and a four-row clear shows steps at t..t+16, drop at t+18, spawn at t+22; surround white exactly 5 frames and only for n = 4; lock-to-spawn lies between 24 and 27 frames. |
| EA06 | DAS rules: a fresh press of Left/Right moves at once and starts the charge; the charge counts only on frames the piece is controllable (frozen during entry delay, clear sequence and the first-piece wait; it is not reset by the spawn); at 16 it moves and drops to 10 (so every 6); a blocked move (including the first) sets the charge to full so the move is retried every frame until it succeeds, then the charge is 10; pressing the other direction restarts it. Replaces the `carry_repeat` approximation. | `das_mode: "nes"` | Frame log: Right held from frame 0 gives moves on 0, 16, 22, 28; held through a lock the new piece moves on its first controllable frame; blocked tap at the wall then a turn: the slide continues on the next frame. |
| EA07 | Soft drop: counts only when Down is held alone (not with Left or Right); first soft step 3 frames after the press frame, then every 2 frames (never slower than gravity); switch `release_after_lock` (default false = OFF): when true, a held Down after a lock would not soft-drop the next piece until re-pressed; that behaviour is UNVERIFIED (not in the pack), so it is a labelled switch and nothing is built on it; points: 1 per row moved by soft steps of the last continuous press, credited at the lock, reset when Down is released; credited only when the soft-drop count of that press is at least 2 (a count of 0 or 1 scores nothing) [S RULES #35, #58]; at level 29 and up only every other soft row earns credit [S RULES #15] (the original's BCD inflation for runs of 10 or more rows is not reproduced [G]). | `soft.start_frames`, `soft.release_after_lock`, `soft.only_down`, `soft.points: "last_press_at_lock"` | Level 0, Down from spawn: soft rows at press+3, +5, +7; drop 6 rows and lock: +6; release for one frame mid-fall and press again: only the rows since the second press count; a press of 1 soft row then lock scores 0, of 2 rows scores 2; at level 29 a 6-row soft drop credits 3; Down held into the next piece keeps dropping it (switch off); with `release_after_lock` true it would not drop until re-pressed (not tested by default). |
| EA08 | First-piece wait: the first piece of a run spawns at once (NEXT shows the second) but gravity and soft drop are off for 96 frames; shift and turn are accepted during it [G, the pack gives only "hangs"]; a Down press ends the wait and soft drop starts. | `first_wait_frames: 96` | Level 0 start: no row of fall before frame 96; Down at frame 20 starts falling 3 frames later. |
| EA09 | Top-out at lock, hidden cells dropped. A spawn is never refused: the piece appears overlapping if the stack is there; a move or turn into an overlapping place is refused; when a piece locks in a position that overlaps the stack the game is over (curtain). Locked cells in rows above visible row 0 are discarded and do not end the game. Replaces "spawn refused = Smothered 60 frames" and "wholly in hidden rows = Smothered". | `topout: "lock_overlap"`, `hidden_cells: "drop"` | Fill columns 4-6 to the top: the next piece shows overlapping, the next gravity tick that cannot move it ends the game; a piece locking with two cells above row 0 keeps the game going and writes only the visible cells. |
| EA10 | Counters as ui vars: `n_t, n_j, n_z, n_o, n_s, n_l, n_i` (incremented when that piece spawns), `tetrises` (four-row clears), `level_ups`, `start_level`, `danger` (0/1), `top` (rank-1 score, set when the level select opens, not during a run [S R19]). Display clamps: lines 3 digits (999), counters 3 digits, level 2 digits; no kill screen or glitch palettes (level 100+ keeps the palette cycle) [G]. | ui `vars` | After 50 spawns the seven vars sum to 50; four-row clear raises `tetrises` by 1. |
| EA11 | Fast-music/danger trigger by stack height: `danger` becomes 1 when the highest stack cell is at height >= 16 (the top 5 visible rows) and 0 again when it is <= 14 (hysteresis of 2 rows) [G, the source gives no height: U04]; each change restarts the music track in its other tempo [S RULES C63]. | `danger.on_height`, `danger.off_height` | Fill to height 16: var `danger` = 1 and the sound event `danger_on` fires once; clear to height 14: `danger_off` fires once. |
| EA12 | Next toggle: key `board_next` hides the NEXT piece (the box stays, empty) and shows it again on the second press; the queue and the deal are unchanged. | `next_toggle: true`, key row `board_next` (F) | Toggle during play: the box empties, the next spawn is unchanged, toggling back shows the same piece. |
| EA13 | Key table rows: `board_hold`, `board_hard`, `board_flash` become live only when the record turns that feature on (else they would appear on the Keys page, and the Up arrow would hard drop); `hard_drop: false` also removes the arrow-Up alternate; add rows `board_next` (F, "HIDE / SHOW NEXT") and `board_pause` (R, "PAUSE") live when the record says so. | `hard_drop`, `next_toggle`, `pause_key` | `--sim checks` "one key table": the tetris game lists exactly left, right, soft, turn right, turn left, next, pause; Up does nothing. |
| EA14 | Curtain and top-out flow, replacing the 60-frame Smothered and the results panel: after the failing lock wait `curtain.delay_frames` (16), draw one curtain row every 4 frames over 20 rows (80 frames), then the sequence of section 6 (hold 133 frames, ending if score >= 30,000, name entry if ranked, level select). The confirm key is ignored until the curtain is full. | `curtain` | Frame log: first curtain row 16 frames after the lock, full 80 frames later; confirm pressed at frame +50 is ignored. |
| EA15 | Score and top-three table: three rows {name 6 chars, score, level reached at game over}; default rows of ours (section 6, SC05); insertion at rank; persisted across launches in `ui.store` [G, the original forgets at power-off; saving is a planner choice]; name entry state (SC11) with cursor and charset. | ui `store`, vars | Enter a 12,345 score, name "ADA": the table shows it at rank 1; relaunch keeps it. |
| EA16 | Screens flow as a `Ui::mod` state machine on the board: credit, title, music select, level select, play, pause, curtain, ending, name entry, back to level select; the timings of section 6.2; Ore's NEW GAME enters at the credit screen. | `ui.screens` entries per SC id | Route test of section 14 passes. |
| EA17 | Board skin: the existing `draw()` (flat fills, fixed palette, "NEXT" text beside the well) is replaced by a skinned draw: the tile recipes of section 7.2 per style and level palette, quilt background, 9-slice frames, the panels of SC06, statistics icons, NEXT box, danger tint. | `skin` object (colours, recipes, layout boxes of SC06) | Capture of the play screen at levels 0, 7, 11, 19 compared with section 6 boxes. |
| EA18 | Auto-player for this board: `place()` picks the spot, then the bot moves with held-key logic limited by DAS (not teleport), never uses `drop` (no hard drop), soft-drops to lock, waits out the first-piece wait and entry delays, reads `bot_skill`. The existing frame bot calls `act("drop")`, which would be a hard drop. | `bot_skill`, `bot_think`, `bot_every` | The bot plays 5,000 frames from 3 seeds with no refused action and clears lines; at skill "human" it tops out before level 29; at "perfect" it reaches 30,000. |
| EA19 | Level-select +10: confirm pressed while Left Shift is held adds 10 to the chosen start level (levels 10-19); the grid shows 0-9 only [S C16]. | `levels.plus_ten_key` | Level 9 + Shift + confirm starts at level 19 with gravity 2 and F = 140. |

### 4.3 Input map (fixed left-hand set only, KEYS.md; arrows stay the engine's alternates)

Mouse: menus only (clicks accepted on level cells, table and Pause items); no gameplay mouse use. `"input": "controller"`: the cartridge shipped on a pad and the game is eight buttons; the engine pad map already lands on the right keys (D-pad = WASD, X = E, Y = Q, RB = R, right-stick click = F, Menu = Esc), so no pad code is needed. Notice on first play: "Best played with a controller (keyboard also works)". [S input list #50, #51; G mapping]

| Original (pad) | Ore key | Pad | In menus |
|---|---|---|---|
| Left / Right | A / D (arrows too) | D-pad | move cursor left / right |
| Down | S (arrow too) | D-pad down | cursor down (level grid: one row = 5) |
| Up | unbound in play | | cursor up |
| A (turn clockwise) | E | X | confirm |
| B (turn counter-clockwise) | Q | Y | back |
| Start (pause, confirm) | R (Esc too) | RB (Menu) | confirm |
| Select (hide NEXT) | F | right-stick click | none |
| A held + Start (level +10) | Left Shift held + confirm | stick click L | level select only |
| Extra confirm keys (C12.2) | Space, Enter | A button | confirm |
| Extra back keys | Esc | B button | back |

Pause > Keys lists these rows (SC09). Remapping uses the engine's Keys page where it supports board rows (J11.1; if it does not support them the coder lists that as a known limit, not as a new page).

## 5. Menu flow (original order, one capture per step)

| Step | Screen ID | Original capture | Ore screen | Leaves by |
|---|---|---|---|---|
| 0 | Ore Game box | none | NEW GAME (saved main-menu art: a capture of SC02) | NEW GAME |
| 1 | SC01 Credit | V01 | credit text of ours | 255 frames locked, then confirm or another 255 frames |
| 2 | SC02 Title | V02, Q01 | block-letter "tetris" | confirm (no demo, section 18) |
| 3 | SC03 Music select | V03, V18, V18b | MODE and MUSIC | confirm; back = title |
| 4 | SC04 Level select | V04, V16 | levels 0-9, top three | confirm = play; back = music |
| 5 | SC06 Play | V05, V06, V07 | the HUD | top-out |
| - | SC09/SC10 Pause | V17 | black PAUSE + menu, keys page | R / resume |
| 6 | SC07 Curtain | V09, V09b | striped rows | auto |
| 7 | SC08 Ending (score >= 30,000) | V10-V14, Q05 | five scenes | auto or confirm after 128 frames |
| 8 | SC11 Name entry (top three) | V15 | name entry | confirm |
| 9 | SC04 again | V16 | cursor on last level | as step 4 |

Route for the final verification (owner decision 7): NEW GAME > SC01 > SC02 > SC03 > SC04 > SC06 play > SC07 curtain > (SC08 if >= 30,000) > (SC11 if ranked) > SC04 > back, back to SC02 title.

### 5.1 Transition and loading inventory (J04.1, D17.1, D06.1, C30.2)

The original has no loading screens: every change is a hard cut inside one program (CHR bank swap, nametable copy; no fade or wipe in any source [S C74]). **No loading screen, plate or progress indicator is planned.** The shell's "Building game" wrench belongs to the generation process, not the game. Times are frames at 60 Hz; "control" = when the player may act.

| ID | From > to | Trigger | What the player sees | Time | Control | Source |
|---|---|---|---|---|---|---|
| TR01 | Ore menu > SC01 | NEW GAME | black, credit text at once | 0 | confirm ignored 255 frames | [G entry; S V01] |
| TR02 | SC01 > SC02 | 255 + (255 or confirm) frames | 2 black frames then title | 2 black frames | at once | [S V01 measured] |
| TR03 | SC02 > SC03 | confirm | hard cut | 0 | at once | [S C8] |
| TR04 | SC03 > SC04 | confirm | hard cut; back returns | 0 | at once | [S C11] |
| TR05 | SC04 > SC06 | confirm | hard cut to the well, first piece at the top, 96-frame hang | 0 + 96 hang | at once (shift, turn) | [S C20; G no blank, U15] |
| TR06 | SC06 > SC09 | R / Esc | whole screen black, PAUSE | 0 | at once | [S V17] |
| TR06b | SC08 > SC09 | R | ending scene freezes under the black pause screen, its track paused; resume continues from the same frame; QUIT TO TITLE leaves the scene | 0 | at once | [G, J10.2] |
| TR07 | SC06 > SC07 | failing lock | 16 frames still, then curtain | 16 | confirm after full | [S R01] |
| TR08 | SC07 > SC08 | score >= 30,000 | curtain held 133 frames, hard cut to the scene | 133 | confirm after 128 frames of the scene | [S C57] |
| TR09 | SC07 or SC08 > SC11 | rank 1-3 | hard cut | 0 | at once | [S V15] |
| TR10 | SC07/SC08/SC11 > SC04 | confirm | hard cut, cursor on last level | 0 | at once | [S V16] |
| TR11 | SC04 > SC03 / SC03 > SC02 | back | hard cut | 0 | at once | [S C16, C11] |

Longest non-control stretches (C30.2, D06.1): credit up to 510 frames (8.5 s) but the second half is skippable; first-piece hang 96 frames (skippable by Down); top-out to confirm 96 frames; ending scene about 660 frames, skippable after 128. Everything else is under 5 frames. Overrides: **J10.1 and C28.1** (skip all; open on a playable moment) yield to the original's credit lock (first 255 frames cannot be skipped there); `credit.lock_frames` can be set to 0 to follow J10.1 (Choice CH07).

## 6. Layout guide per screen (640x480, text px = font height on this canvas; all text 16 px or larger)

General: one bitmap-style font (J02.4, chunky 8-bit shapes scaled, no antialias blur), upper case; body 16 px, headings 20 px, never smaller than 16; boxes are 9-slice frames (AR02-AR05) with the same bounds for drawing and input (PLAN_FAST_GAMES "Use the same row bounds"). No decorative pseudo-text, no baked labels in art. Colours: ink `#F4F1E8`, panel black `#07080C`, accent amber `#FFC145`, coral `#FF8570`, blue `#7DB4FF`, red `#E5483B`. J01.1: stylish-chunky like the original, kept clear by high contrast. J07.1: colour per branch as the original does: music select amber, level select coral, name entry blue.

### SC01 Credit (matches V01)
- Layout: black field, 9 text lines centred, 16 px, line pitch 34 px, first line y 92 (original lines 16 NES px apart = 34 px).
- Text [G, replaces the original legal text; no brand names]:
  1. `MADE WITH THE ORE ENGINE` (amber)
  2. `RULES STUDIED FROM THE` (ink)
  3. `CLASSIC 1989 CONSOLE GAME` (ink)
  4. (blank)
  5. `ART, MUSIC AND SOUND` (ink)
  6. `ARE ORIGINAL TO THIS BUILD` (ink)
  7. (blank)
  8. `(C) 2026 ORE ENGINE` (amber)
  9. `ALL RIGHTS RESERVED` (ink)
- Focus: none. Inputs: confirm skips only after frame 255. Transition TR02. Sound: none (no evidence of music here).
- Timing [S C3, V01]: 255 frames locked, then up to 255 more or confirm.

### SC02 Title (matches V02)
- Layout: quilt background full screen; logo `tetris` built from tile blocks, 28 x 7 cells of 14 x 12 px (462 x 84 px), top-left x 89, y 76 [G; original logo x 26-216 NES, y 40-103]; four row-bands of colour top to bottom amber, coral, magenta, teal (the original's four bands, our colours); letter masks in 7.3. A small `TM` is not drawn (not ours).
- Block skyline (code, from tile styles) at x 400-520, y 250-340: a stack of 9 blocks in a stair shape [G; replaces the cathedral].
- Text: `PRESS E OR ENTER` 16 px ink, centred x 320, y 300, blinking 30 frames on / 30 off [G, U17]; `(C) 2026 ORE ENGINE` 16 px ink at x 180, y 420 [G].
- Focus feedback: the blinking line. Inputs: any confirm key > SC03. Back: none. Sound: none (the original title is silent [S C7]). No demo (section 18).

### SC03 Music select (matches V03, V18, V18b)
- Layout from V03 at 2/3: bar `MODE` x 63-337, y 37-83 (amber double frame, AR05); box with `ENDLESS` x 143-337, y 103-153, coral frame with studs, arrows `>` `<` always shown (only one mode exists; no second box); bar `MUSIC` x 63-337, y 190-237; track box x 243-477, y 257-440 (dotted frame) with four lines centred at y 299, 332, 367, 401: `TRACK 1`, `TRACK 2`, `TRACK 3`, `OFF`; arrows `>` at x 267 and `<` at x 453 beside the focused line, shown 3 frames on, 1 off [S V03, measured].
- ADDED [G, J13.1] one help line per item, 16 px ink, centred x 320, y 452, under the track box: `TRACK n` shows `PLAYS THIS TRACK IN THE GAME`, `OFF` shows `PLAYS NO MUSIC`; the MODE item shows `ONE MODE: ENDLESS`.
- Quilt background. Inputs: W/S or Up/Down move the track focus; A/D do nothing (single mode); confirm > SC04; back > SC02.
- Sound: S01 on each focus move; preview of the focused track plays [inferred from the original's selection table, C12; G], OFF stops it; S02 on confirm; S03 on back.
- Text labels [G]: `MODE`, `ENDLESS`, `MUSIC`, `TRACK n`, `OFF`: "A-TYPE", "GAME TYPE", "MUSIC TYPE" and "MUSIC - n" are the original's wording and are replaced.

### SC04 Level select with the top-three table (matches V04, V16)
- Layout from V04 at 2/3: coral double frame x 65-575, y 37-460 with studs; mode box `ENDLESS` x 223-417, y 19-67 breaking the frame line; label box `LEVEL` x 167-293, y 107-150; level grid x 127-333, y 159-233, two rows of five cells 40 px wide x 37 px tall, digits `0`-`9` 20 px coral, green dotted frame (AR05); focused cell: filled amber `#FFC145`, digit black [S V04: orange fill, digit red; colours G]; table frame x 107-537, y 279-423 (cream dotted); header y 298: `NAME` x 179, `SCORE` x 320, `LV` x 461; rows at y 332, 367, 402: rank x 150, name x 179, score (6 digits) x 320, level (2 digits) x 461; digits 16 px.
- Default rows [G, replaces the original names; scores and levels as in the original]: `1 WILLOW 010000 09`, `2 PEBBLE 007500 05`, `3 COBALT 005000 00`.
- ADDED [A, A03] last-run box x 360-570, y 120-250 (cream dotted frame), only after a run, 16 px: `LAST RUN`, `SCORE 123456`, `TOP 010000` and either `SHORT BY 000123` or `NEW TOP`; plus one help line under the grid (J13.1, B05.2): `LOWER LEVEL = SLOWER BLOCKS` at x 127, y 245, 16 px [G]; and a second line under it (N04.6): `NO HOLD  NO GHOST  NO HARD DROP` at x 127, y 262, 16 px ink (31 characters, about 500 px, fits inside the frame x 65-575, clear of the table at y 279) [G].
- Focus: filled cell, no blink (U06 unknown; blink 30/30 frames not added). Start cursor: level 0 on first visit, then the last level played [S V16].
- Inputs: A/D (arrows) move 1, W/S move one row (5) [G, U06], confirm starts, Left Shift + confirm adds 10 [S C16], back > SC03.
- Sound: S01 per move, S02 on confirm, S03 on back. Music: the chosen track continues [G]. Transition TR05.

### SC05 (not a separate screen) high-score table rules
Table of 3 for the one mode; insertion by score, a tie goes to the new score [S C25]; level column = level reached at game over [S V06/V07/V16]; names 6 characters.

### SC06 Play HUD (matches V05, V06, V07)
Arrangement of V05 at 2/3, adapted to the 20 x 18 cell. Boxes (x1-x2, y1-y2 on 640x480) and text:

| Panel | Box | Text and value | Notes |
|---|---|---|---|
| Mode | 40-190, 36-80 | `ENDLESS` 16 px centred | [G label; S A-TYPE box position] |
| Lines | 224-440, 12-48 | `LINES-000` (hyphen, 3 digits) 16 px centred | [S] |
| Top | 456-616, 52-180 (upper part) | `TOP` y 60, `010000` y 80 | 6 digits; value = rank-1 score, not updated in a run [S R19] |
| Score | same box (lower) | `SCORE` y 116, 6 digits y 136 | cap 999999 |
| Next | 456-616, 196-316 | `NEXT` y 204; piece centred, cells 20 x 18 | empty at game over and when hidden |
| Level | 456-616, 332-396 | `LEVEL` y 340, 2 digits y 364 | |
| Statistics | 24-206, 120-430 | `STATISTICS` y 130; seven icons T J Z O S L I at x 36-92, rows y 166 + 36 i (centre), icon cells 14 x 12; red `#E5483B` 3-digit counts at x 130-190 | [S icon order and red counts] |
| Well | frame 224-440 x 52-428; interior 232-432 x 60-420 | no grid, no ghost, no hold | bevel frame AR03 |

Background: quilt (AR01) behind everything; panels AR02. Same at all levels; only the tiles (and the surround on a four-row flash) change [S C45]. The well interior is `#07080C`.
- States: normal; first-piece hang (piece at the top, no fall); line clear (EA05); four-row flash (surround white 5 frames); danger (EA11, frame tinted red `#E5483B` while the fast music plays [A, A04]); NEXT hidden; level-up (palette changes on the frame the level changes; look unknown in the source, U-gap: this is [G]).
- Inputs: section 4.3. Sounds: section 9. HUD text never overlaps the well; the HUD does not cover the screen centre.

### SC07 Curtain (matches V09, V09b)
Over the well interior (232-432 x 60-420), 20 rows of 18 px; row i appears at frame 16 + 4 i after the failing lock, drawn top to bottom, hiding the stack under it; colours repeat amber `#FFC145`, coral `#FF8570`, ink `#F4F1E8`, each with a 2 px black separator [S V09: orange, red, white stripes; G colours]. HUD unchanged except NEXT empty. No "GAME OVER" text [S]. Full at frame 96; confirm accepted only from there [B14.1: control returns about 1.6 s after the failure for a score under 30,000]. Sound S10 (noise sweep over the 80 frames).

### SC08 Ending scenes (matches V10-V14, Q05; five tiers)
Layout from V10 at 2/3: quilt-pattern frame 40 px each side and 16 px top/bottom (AR01), sky x 40-600, y 16-426, grass y 428-462, gantry at x 40-300, y 345-420, `SCORE nnnnnn` 20 px ink at x 140-399, y 48-67. Native text only. Scenes [G, replacing the original's cathedral, Buran and rocket art; thresholds and durations are the original's]:

| ID | Score at game over | Craft (AR09-AR13) | Motion |
|---|---|---|---|
| ES1 | 30,000-49,999 | a 3-block stack with a spark, no fins ("firecracker") | rises 80 px, hovers, fades |
| ES2 | 50,000-69,999 | a 4-block rocket | rises 180 px |
| ES3 | 70,000-99,999 | a red-and-white striped rocket with a flame | rises off the top, overlapping the score line |
| ES4 | 100,000-119,999 | a winged white space plane with a flame ring | lifts to mid-screen |
| ES5 | 120,000 and up | a block-built lighthouse tower lifting on a flame ring, a tiny saucer (AR14) beside the gantry | tower rises 150 px |

The exact compare points (30k, 50k, 70k, 100k, 120k) rest on code comments [S C53, U11]. Common track: M5 (section 9). Duration 660 frames (11.0 s: the measured 10.8-11.6 s [S C57]); frames 0-127 the scene holds, 128-509 the craft moves (confirm skips from frame 128 [S: ENDING_SLEEP_TIME_1 = 128, loop exits on Start; G for ours]), 510-659 settle. Sound S11 under M5. ADDED [G, J10.2]: R pauses on the ending scenes too (TR06b): the scene and its track freeze, the pause menu of SC09 opens, resume continues; the 128-frame skip lock keeps counting only unpaused frames.

### SC09 Pause (matches V17)
Whole screen black (well, stack and HUD hidden, as the original, so the board cannot be studied), the word `PAUSE` blue `#7DB4FF` 20 px at x 280, y 246 (original x 112, y 115 NES px); under it a plain menu 16 px centred at x 320: `RESUME` y 290, `KEYS` y 322, `SOUND` y 354, `QUIT TO TITLE` y 386 [G addition: Ore requires key help in Pause > Keys; the original shows only the word]. Focus: the picked line framed amber. R again or confirm on RESUME resumes. Pause freezes frames; music paused (U16 unknown) [G]. Sounds S12 on open, S13 on resume. Press limit: pause every other frame at most is not needed.
- ADDED [G, J13.1] one help line for the focused item, 16 px ink, centred x 320, y 430: RESUME `BACK TO THE GAME`, KEYS `SHOW THE BUTTONS`, SOUND `MUSIC AND EFFECTS VOLUME`, QUIT TO TITLE `LEAVE THIS RUN`.
- ADDED [G, J03.9, J03.1] SOUND opens a page (same black field, heading `SOUND` 20 px y 60) with two rows 16 px: `MUSIC` y 140 and `EFFECTS` y 180, each a bar of 10 steps (0-10) at x 330-490; W/S pick the row, A/D change a step, Back returns to SC09. Coder: reuse the engine's existing settings (`Game::options` in `engine/game/game.h` already holds `volume`, and `settings_menu` in `extras_g` shows it); add `music_volume` and `effects_volume` keys beside it and persist them through the same options file, do not write a second settings system or screen. Music volume scales the track bus, effects volume the effect bus; the master `volume` is kept as is. Check: set MUSIC 0 and the track is silent while effects still sound; reload keeps both values.

### SC10 Pause > Keys
Same black field, heading `KEYS` 20 px y 60, a two-column list 16 px, rows pitch 30 from y 110: `MOVE LEFT  A`, `MOVE RIGHT  D`, `SOFT DROP  S`, `TURN RIGHT  E`, `TURN LEFT  Q`, `HIDE / SHOW NEXT  F`, `PAUSE  R`, `CONFIRM  E R ENTER SPACE`, `BACK  Q ESC`, `LEVEL +10  LEFT SHIFT + CONFIRM`; then a note line at y 420 (N04.6, one line of text, no tutorial): `NO HOLD  NO GHOST  NO HARD DROP`; with a pad connected the pad button follows each key (KEYS.md). Back returns to SC09.

### SC11 Name entry (matches V15)
Layout from V15 at 2/3: blue double frame x 65-575, y 37-460, mode box `ENDLESS` x 223-417, y 19-67; texts centred x 320, 16 px: `NEW HIGH SCORE` red y 110, `YOU MADE THE` y 162, `TOP THREE.` y 197, `ENTER YOUR NAME` y 247 [G wording; original: CONGRATULATIONS / YOU ARE A / TETRIS MASTER. / PLEASE ENTER YOUR NAME]; the cream-framed table of SC04 at the same place with the new row in place and the name field of 6 positions; untouched positions show `-`, the cursor position blinks 30/30 frames [G, U09]. Controls [G, U09]: W/S (arrows) cycle `-` A-Z 0-9; A/D move the cursor; E advances, Q goes back; R, Enter or Space confirms (an untouched name stays `------`, as in V16). No timeout. Music M4. Sounds S14 per letter, S02 on confirm. Then TR10.

## 7. Art

### 7.1 Is a modeller needed? No.
The board, HUD, menus and endings are a 2D screen on the ui (`"screen": true`); the engine says there is no body, camera or walking. Blocks are drawn from recipes in code, which is the one place a block game's cells are flat primitives; this is the block-game exception to the no-primitives modelling rule and no mesh is built. No actor, prop, weapon, character or 3D asset exists (roster NA, section 10.2). Images are made by Picture Maker (2D only, section 7.3); the logo, stats icons, tile styles, curtain, skyline and arrows are code-drawn; everything with words is native text.

### 7.2 Tile recipe and palettes (original colours of ours, ten sets, cycling by level mod 10)
Cell 20 x 18 px. Colours per level: black `#07080C`, white `#FFFFFF`, c1 (light), c2 (dark). Three styles, assigned to pieces as the original does (T, O, I / Z, L / J, S [S C37]):
- Style A (T, O, I) "pearl": fill c2; 3 px inset rectangle white.
- Style B (Z, L) "bevel": fill c1; white highlight 4 x 3 px at (2,2); 1 px c2 edge on the right and bottom.
- Style C (J, S) "deep bevel": fill c2; white highlight 4 x 3 px at (2,2); 1 px c1 edge on the right and bottom.
Piece identity is carried by the style and the position, never by colour alone (C25.1). Black-and-white check (C25.2): every c2 has relative luminance of at least 0.11 against the black well, every c1 at least 0.4, so no tile reads as black.

| Level mod 10 | c1 | c2 | Name (ours) |
|---|---|---|---|
| 0 | `#2EC4B6` | `#12868F` | teal |
| 1 | `#FFC145` | `#D9822B` | amber |
| 2 | `#F06CB0` | `#A8337A` | magenta |
| 3 | `#A4E86A` | `#3F9E4F` | lime |
| 4 | `#FF8570` | `#C8453F` | coral |
| 5 | `#A98BFF` | `#6446D2` | violet |
| 6 | `#E8D08A` | `#A8842F` | sand |
| 7 | `#9AD8FF` | `#3F82DC` | ice |
| 8 | `#FFA45C` | `#C25A22` | tangerine |
| 9 | `#86F2C8` | `#2F9A82` | mint |

Statistics icons use the same recipes at 14 x 12 px. The original's per-level palette values are not copied [S C40 gives them; the colours here are ours]. Palettes for levels 2-5 and 8 were never captured in the source [U12]; ours need no capture.

### 7.3 Logo lettering "tetris" (code-drawn from blocks, lower case, 5 x 7 cells, 1 cell gap)
`#` = a tile cell, `.` = empty. x-height letters use rows 2-6.
```
t       e       t       r       i     s
..#..   .....   ..#..   .....   .#.   .....
..#..   .....   ..#..   .....   ...   .....
#####   .###.   #####   #.##.   ##.   .####
..#..   #...#   ..#..   ##..#   .#.   #....
..#..   #####   ..#..   #....   .#.   .###.
..#.#   #....   ..#.#   #....   .#.   ....#
...##   .####   ...##   #....   ###   ####.
```
Width 5+1+5+1+5+1+5+1+3+1+5 = 33 cells at 14 x 12 px = 462 x 84 px. Bands by row: rows 0-1 amber, 2-3 coral, 4-5 magenta, 6 teal (c1 fill, style B). The inspector checks the rendered word reads `tetris` (PLAN_FAST_GAMES "inspect the rendered logo"). This is the only title lettering; no generated image contains the word.

### 7.4 HUD art request list for the image worker (ore-picture; images only, no text in any image, transparent where noted, PS1-flat-colour pixel look, our palette: slate `#2B2F3A`, steel `#3C4252`, amber `#FFC145`, ink `#F4F1E8`, black `#07080C`)

| ID | Purpose | Size | States | Padding / 9-slice insets | Destination |
|---|---|---|---|---|---|
| AR01 | Quilt background: seamless diamond-lattice patchwork tile in two slate tones with thin lighter seams (replaces the original's grey tetromino maze); also the ending frame | 64 x 64, tiles both ways | one | none | `assets/games/tetris/quilt.png` |
| AR02 | Panel frame for HUD boxes: black fill, double amber-and-ink outline, 4 square corner studs | 48 x 48 | normal | 9-slice insets 12 | `assets/games/tetris/frames.png` (sheet cell 0) |
| AR03 | Well frame: bevelled slate/steel frame around a black interior | 64 x 64 | normal (danger is a red multiply tint in code) | insets 8 | frames.png cell 1 |
| AR04 | Screen double frame with corner studs for level select / name entry / the `ENDLESS` box | 32 x 32 | white-grey master (tinted coral, blue in code) | insets 8 | frames.png cell 2 |
| AR05 | Dotted frame for the table, level grid and music box | 16 x 16 | master (tinted cream, green, amber in code) | insets 4 | frames.png cell 3 |
| AR08 | Ending background: sky gradient, grass strip, steel launch gantry with pipes at left, two clouds; empty sky, no craft, no text; the 40 px frame is AR01 drawn in code | 560 x 410 (x 40-600, y 16-426) | one | none | `ending_bg.png` |
| AR09-AR13 | Crafts ES1-ES5 (section 6 SC08): sprite sheet, each with flame frames A and B | ES1 16 x 40, ES2 24 x 72, ES3 32 x 112, ES4 64 x 80, ES5 120 x 130, flames included | 2 flame frames each | transparent, 2 px margin | `crafts.png` |
| AR14 | Tiny saucer next to the gantry | 48 x 24 | one | transparent | crafts.png |
| AR16 | Achievement toast icons (7, one per achievement of section 10), block-built, readable at 32 px | 32 x 32 each, sheet 4 x 2 | one each | transparent | `achievement_icons.png` |

Not requested (code-drawn, no image needed): tile styles, stats icons, logo, skyline, curtain, arrows, level grid cells, danger tint.

### 7.5 Asset inventory (IDs; used by the production JSON)
AS01 block tile set (code, 3 styles x 10 palettes); AS02 quilt background (AR01); AS03 panel frames (AR02-AR05); AS04 logo lettering (code); AS05 ending background (AR08); AS06 crafts (AR09-AR14); AS07 achievement icons (AR16); AS08 curtain rows (code); AS09 statistics icons (code); AS10 music and effects (section 9, no visual).

## 8. Animation list (frames at 60 Hz; poses and frames, C09.2)

| ID | Animation | Frames |
|---|---|---|
| AN01 | Piece spawn | appears at its spawn cells on the frame EA04/EA05 name; no fade |
| AN02 | Line clear steps | t, t+4, t+8, t+12, t+16: 2 cells per full row vanish, columns (4,5), (3,6), (2,7), (1,8), (0,9); t+18 rows removed and stack drops; t+22 next piece |
| AN03 | Four-row flash | surround white on t, t+4, t+8, t+12, t+16 (1 frame each); SCORE digits white on the same frames [A, A02] |
| AN04 | Lock flash | the 4 locked cells at white for 2 frames after a lock that clears no row [A, A01]; the spawn frame is unchanged |
| AN05 | Level-up | palette swap of stack, piece, stats icons and NEXT on the frame the level changes; S09 starts then |
| AN06 | NEXT hide/show | the piece disappears/appears on the key frame |
| AN07 | Danger tint | well frame colour fades to red over 20 frames at `danger` 1, back over 20 at 0 [A, A04] |
| AN08 | Curtain | row i fills at 16 + 4 i, i = 0..19; full at 96 (SC07); then hold 133 frames before the next screen |
| AN09 | Ending | frames 0-127 hold, 128-509 craft path, 510-659 settle; flame frames alternate every 6 frames |
| AN10 | Cursor/arrows blink | music arrows 3 frames on, 1 off [S V03]; PRESS line 30/30; name cursor 30/30 [G] |
| AN11 | Pause | instant cut to black + PAUSE; no animation |
| AN12 | Level cell focus | instant fill change, no tween |

No hit stop, shake or slow motion exist in the original and none are added (D01.1, D01.3, D04 recorded as not applicable by accuracy; the clear sequence is itself the hold).

## 9. Sound cue sheet (original compositions and sounds; automated runs are silent: dummy audio driver)

Rules for the sound agent (I10.1, I12.1): no melody, bassline or rhythm may quote any existing tune, in particular not the three traditional or classical pieces associated with the original (section 17). Keep from the original only roles, structure and relative tempo: three selectable tracks, a fast variant of each that restarts the track, a high-score track, an ending track, silent title. Voices: two pulse-like voices, one triangle-like voice, one noise voice, original timbres [G; I13.1: the hardware limits are imitated in timbre, but the music is not made to drop out under effects]. Loudness mastered to one fixed reference (I03.3); checked on headphones, laptop speakers and one small cheap speaker (I03.1).

### 9.1 Music (target BPM tied to the scene, I01.1)

| ID | Track | Mood | BPM | Length / loop | Fast variant | Plays in |
|---|---|---|---|---|---|---|
| mus_tetris_1 | TRACK 1 (the main theme, I04.2) | bright, bouncy march, major | 132 | 1:20, loops | 182 BPM, 0:58, restarts the track | play when TRACK 1 |
| mus_tetris_2 | TRACK 2 | driving, minor, steady pulse | 140 | 1:05, loops | 190 BPM, 0:48 | play when TRACK 2 |
| mus_tetris_3 | TRACK 3 | mellow, floating, slightly futuristic | 112 | 0:56, loops | 152 BPM, 0:41 | play when TRACK 3 |
| mus_tetris_hi | high-score | warm fanfare built from motifs of track 1 (main-theme arrangement) | 120 | 0:40, loops | none | SC11 name entry |
| mus_tetris_end | ending | rising fanfare to a liftoff, non-looping | 126 | 11.0 s (660 frames) | none | SC08 |

Silence: SC01, SC02 (title silent in the original [S C7]), SC07 (curtain noise only), SC09 (paused). OFF = no music, effects stay. Track choice persists for the session. Danger switch: EA11; the track restarts in its fast variant and returns to normal when `danger` clears [S C63; return rule G].

### 9.2 Effects (priority 10 = loudest, I02.1; length at 44.1 kHz; I02.2 every input answers)

| ID | Name | Trigger | Length | Priority | Description (attack, tail, pitch, material) |
|---|---|---|---|---|---|
| sfx_ttr_move | menu move | focus change | 40 ms | 3 | soft click, instant attack, no tail, about 1.2 kHz square blip |
| sfx_ttr_ok | confirm | confirm, name accept | 110 ms | 4 | two rising blips (a fifth apart), short tail |
| sfx_ttr_back | back | back | 90 ms | 4 | two falling blips, short tail |
| sfx_ttr_shift | shift | every successful column move | 25 ms | 2 | tiny dry tick, about 800 Hz, no tail |
| sfx_ttr_turn | rotate | every successful turn | 35 ms | 3 | tiny bright blip, pitch glides up 3 semitones |
| sfx_ttr_blocked | blocked turn | a turn refused [A] | 20 ms | 1 | very quiet low tick, 40% of shift volume (answers C12.3; removable) |
| sfx_ttr_lock | lock | piece locks, no row | 70 ms | 5 | low thud, fast attack, 60 ms decay, noise plus 110 Hz |
| sfx_ttr_clear | row clear | 1-3 rows, at frame L+1 | 330 ms | 7 | rising sparkle sweep spanning the five erase steps |
| sfx_ttr_four | four rows | 4 rows, at frame L+1 | 520 ms | 9 | fuller sweep plus a chord stab on the first flash frame, distinct from clear |
| sfx_ttr_level | level up | the frame the level changes | 420 ms | 8 | four-note rising arpeggio, bright, short tail |
| sfx_ttr_curtain | curtain | SC07 start (frame 16) | 1330 ms | 6 | filtered noise sweep falling, one step per row feel |
| sfx_ttr_liftoff | ending liftoff | SC08 frame 128 | 3800 ms | 6 | rising roar (noise and low saw), fades with the craft |
| sfx_ttr_pause | pause | open SC09 | 150 ms | 5 | mid blip with a short echo |
| sfx_ttr_resume | resume | leave SC09 | 130 ms | 5 | the same blip a third higher |
| sfx_ttr_letter | name letter | name-entry change | 30 ms | 2 | tick, 1 kHz |
| sfx_ttr_danger | danger | `danger` 0 to 1 | 0 | none | no separate sound; the track change is the signal [S: tempo change only] |

Ladder (I02.1), loudest first: four rows, level up, row clear, curtain / liftoff, lock, pause/resume, confirm, turn, shift, menu move, name letter, blocked turn. Ambient (I11.1): none, as in the original (accuracy override). Whenever two effects overlap the higher priority wins the mix; music ducks 6 dB under four-row and level-up for their length.

## 10. Achievements, roster, route, rewards

### 10.1 Achievements (the original has none: ALL GENERATED [G], reason: Ore requires a checklist (ACHIEVEMENT_WORKFLOW); each reads existing ui vars or the vars of EA10)
Source: `library/source_achievements.json` records no achievement system for this release; checked by reading ACHIEVEMENT_WORKFLOW rules, no row exists. Roles: Introduction, Mastery, Completion.

| ID | Name | Role | Condition (record: `"at": "/vars/<name>"`, `"n"`) | Earned on the route by |
|---|---|---|---|---|
| AC01 | First Row | Introduction | `/vars/lines` >= 1 | clearing any row in the first minutes |
| AC02 | Four at Once | Mastery | `/vars/tetrises` >= 1 | an I piece into a four-row well |
| AC03 | Warming Up | Mastery | `/vars/level_ups` >= 5 | 5 level gains in one run (50 lines from start 0) |
| AC04 | Hundred Rows | Mastery | `/vars/lines` >= 100 | one run of 100 lines |
| AC05 | Ten Thousand | Mastery | `/vars/score` >= 10000 | scoring 10,000 points in one run (a fixed number, so the name is true whatever TOP has become) |
| AC06 | Four, Four Times | Mastery | `/vars/tetrises` >= 4 | four four-row clears in one run |
| AC07 | Liftoff | Completion | `/vars/score` >= 30000 | the first ending scene (SC08 ES1) |

Each is reachable from every route that starts at level 0 (no required start level). Toast: bottom-right, icon AR16, `toast_scale` 0.78, clear of the well. Test: a qualifying run, a near miss (score 29,990 no AC07), reload keeps unlocked state (the engine's achievement store).

### 10.2 Roster
NA: no playable characters, skills, enemies, NPCs, items or guns [S SOURCE_PACK 1]. The seven pieces are the only actors and are board data (section 3). Roster workflow: nothing to bind.

### 10.3 The 100% route (C17.1 reward table: score, endings, achievements)
Menu entry (about 25 s) then one run of about 15 minutes from level 0: AC01 within the first minute, AC03 at about 5 minutes (50 lines at level 0 = about 5 minutes for a steady player), AC04, AC02 and AC06 by waiting for I pieces with an open column, AC05 and AC07 as the score reaches 10,000 and 30,000. A run started at level 9 reaches AC07 faster but AC03/AC04 stay available at level 0. The ending is seen on top-out with score >= 30,000, then name entry, then SC04. First-clear budget 15 minutes; completion (all seven) 20 minutes; these are the Ore checklist's route lengths, not a play-time budget (the mode is `skill-based, not planned`; nothing is padded, C30.1). Rewards by moment: line clear (score), four rows (1200 x), level-up (speed, colour, sound), TOP and table (rank), endings by score tier (five), achievements (seven).

## 11. Difficulty and balance data (a balance check reads these)

### 11.1 Gravity by level (60 Hz; level 29 and up = 29)
| Level | Frames/row | s/row | rows/s | s to fall 20 rows |
|---|---|---|---|---|
| 0 | 48 | 0.800 | 1.25 | 16.0 |
| 1 | 43 | 0.717 | 1.40 | 14.3 |
| 2 | 38 | 0.633 | 1.58 | 12.7 |
| 3 | 33 | 0.550 | 1.82 | 11.0 |
| 4 | 28 | 0.467 | 2.14 | 9.3 |
| 5 | 23 | 0.383 | 2.61 | 7.7 |
| 6 | 18 | 0.300 | 3.33 | 6.0 |
| 7 | 13 | 0.217 | 4.62 | 4.3 |
| 8 | 8 | 0.133 | 7.50 | 2.7 |
| 9 | 6 | 0.100 | 10.0 | 2.0 |
| 10-12 | 5 | 0.083 | 12.0 | 1.67 |
| 13-15 | 4 | 0.067 | 15.0 | 1.33 |
| 16-18 | 3 | 0.050 | 20.0 | 1.00 |
| 19-28 | 2 | 0.033 | 30.0 | 0.67 |
| 29+ | 1 | 0.017 | 60.0 | 0.33 |

Plateaus: 16-18 and 19-28; cliffs at 9 to 10 (6 to 5), 18 to 19 (3 to 2), 28 to 29 (2 to 1) (B13.1 peaks and valleys). Soft drop: a row every 2 frames after 3 (0.033 s/row); it is no faster than gravity from level 19.

### 11.2 Score per clear (level L = the level after the clear; 1 / 2 / 3 / 4 rows)
Formula: `[40, 100, 300, 1200] x (L + 1)`; cap 999,999.
| L | 1 | 2 | 3 | 4 |
|---|---|---|---|---|
| 0 | 40 | 100 | 300 | 1200 |
| 1 | 80 | 200 | 600 | 2400 |
| 2 | 120 | 300 | 900 | 3600 |
| 3 | 160 | 400 | 1200 | 4800 |
| 4 | 200 | 500 | 1500 | 6000 |
| 5 | 240 | 600 | 1800 | 7200 |
| 6 | 280 | 700 | 2100 | 8400 |
| 7 | 320 | 800 | 2400 | 9600 |
| 8 | 360 | 900 | 2700 | 10800 |
| 9 | 400 | 1000 | 3000 | 12000 |
| 10 | 440 | 1100 | 3300 | 13200 |
| 15 | 640 | 1600 | 4800 | 19200 |
| 19 | 800 | 2000 | 6000 | 24000 |
| 29 | 1200 | 3000 | 9000 | 36000 |

A four-row clear is 30 times a single at any level (B17.2, B27.1). Soft drop adds 1 a row, at most 19 a piece, only when the press moved the piece at least 2 rows [S RULES #35, #58], and at level 29 and up only every other row earns credit (at most about 10 a piece) [S RULES #15]; the BCD inflation stays out [G].

### 11.3 Lines to each level by start level (first level-up F = min(10s + 10, max(100, 10s - 50)); level X is reached at F + 10 (X - s - 1) lines)
| Start s | F | Lines to level 10 | to level 19 | to level 29 |
|---|---|---|---|---|
| 0 | 10 | 100 | 190 | 290 |
| 1 | 20 | 100 | 190 | 290 |
| 2 | 30 | 100 | 190 | 290 |
| 3 | 40 | 100 | 190 | 290 |
| 4 | 50 | 100 | 190 | 290 |
| 5 | 60 | 100 | 190 | 290 |
| 6 | 70 | 100 | 190 | 290 |
| 7 | 80 | 100 | 190 | 290 |
| 8 | 90 | 100 | 190 | 290 |
| 9 | 100 | 100 | 190 | 290 |
| 10 | 100 | start | 180 | 280 |
| 11 | 100 | start | 170 | 270 |
| 12 | 100 | start | 160 | 260 |
| 13 | 100 | start | 150 | 250 |
| 14 | 100 | start | 140 | 240 |
| 15 | 100 | start | 130 | 230 |
| 16 | 110 | start | 130 | 230 |
| 17 | 120 | start | 130 | 230 |
| 18 | 130 | start | 130 | 230 |
| 19 | 140 | start | start | 230 |

Measured check [S V06/V07]: start 9, LEVEL 11 seen at 116 lines (a reading after the level-up; the rule gives 11 at 110), 19 at 190. Entry delay by height: section 4.2 EA04. Lock-to-spawn after a clear: 24-27 frames.

Machine-readable copy (for a balance check):
```json
{"gravity":[48,43,38,33,28,23,18,13,8,6,5,5,5,4,4,4,3,3,3,2,2,2,2,2,2,2,2,2,2,1],
 "points":[0,40,100,300,1200],
 "first_levelup":[10,20,30,40,50,60,70,80,90,100,100,100,100,100,100,100,110,120,130,140],
 "entry_by_row":[10,10,12,12,12,12,14,14,14,14,16,16,16,16,18,18,18,18,18,18]}
```

### 11.4 How a run ends (balance check item 11)
With the kill screen left out (CH20) and the score capped at 999,999 (section 4.1), the run has no win condition and the score cap does not end it: the run's only end is a top-out. This is intended (DC11, accuracy to the endless original; the cap is a display limit, not a finish line).

## 12. Fun mechanics accepted (rows of `tetris_fun_mechanics.md`; the researcher owns the list, this is where each is built)

| ID | Accepted | Implemented in |
|---|---|---|
| F01 charged slide | yes | EA06, DC02 |
| F02 turns, no kicks | yes (blocked turn answers with quiet tick, A) | EA01, kicks [[0,0]], sfx_ttr_blocked |
| F03 soft drop with points | yes (no BCD bug) | EA07 |
| F04 lock on tick, entry delay | yes | lock_frames 0, EA04 |
| F05 one preview, reroll | yes | EA03, EA12 |
| F06 statistics | yes (counted at spawn) | EA10, SC06 |
| F07 line-clear sequence | yes | EA05, AN02 |
| F08 four-row flash and sound | yes | EA05, AN03, sfx_ttr_four |
| F09 HUD numbers | yes | SC06 |
| F10 speed staircase and colour | yes | EA02, section 7.2 |
| F11 fast music near the top | yes, height rule G | EA11, section 9.1 |
| F12 curtain and retry loop | yes | EA14, SC07 |
| F13 level and music select | yes | SC03, SC04, EA19 |
| F14 top-three table with names | yes (persisted, G) | EA15, SC04, SC11 |
| F15 score-gated endings | yes, five tiers | SC08 |
| A01 lock flash | yes, only locks that clear no row (so it never overlaps the clear steps); changes no frame | AN04 |
| A02 score pulse on four rows | yes | AN03 |
| A03 gap to TOP | yes, shown on SC04 (no wait added) | SC04 last-run box |
| A04 danger tint | yes | AN07, EA11 |
| A05 last level remembered | not added: the original already does it (V16, pack section 2); it is a source row | SC04 |

One-line fun reason per mechanic (B02.3; the "Why it fits" of each F row in `tetris_fun_mechanics.md`):

| ID | Why it fits |
|---|---|
| F01 | a tap places, a hold slides, and charge kept through the entry delay is the skill top players build on |
| F02 | a turn must be planned; being cancelled by walls is the cost |
| F03 | speed for a few points: risk next to reward, a shorter wait against a mistake that locks sooner |
| F04 | no lock delay makes every resting piece a commitment; the entry delay gives a breath to read NEXT |
| F05 | one preview with a repeat-protected deal: chance the player can plan around, never a pure streak |
| F06 | the counts let the player judge luck and what is overdue |
| F07 | the five centre-out steps are the beat that makes a clear feel earned |
| F08 | the white flash and a different sound reward the riskiest play, 1200 against 40 |
| F09 | six-digit SCORE against TOP is the competition the run is chasing |
| F10 | the staircase and the colour change are the rising stress and make progress visible |
| F11 | faster music near the top says danger without a word |
| F12 | the curtain is a short, clear failure and the retry loop is instant |
| F13 | choosing the level and track is the only difficulty and mood control, as in the original |
| F14 | names and a top three give the run something to beat |
| F15 | five score-gated scenes give a long-range reward to look forward to |

"What would damage the appeal" (fun doc section 3, items 1-12) is the not-to-change list for the coder.

## 13. Guide book rules applied (Planning lines of chapters B, C, D, N, J, I) and overrides

Genre card `falling-block-puzzle.md`: rows used: card default **next-and-fair** (NEXT beside the well, one preview; the deal is only "slightly fair": the original wins, 7-bag not used); feel **sharp-shift** (tap moves, hold slides after a pause; the "turn pressed just before a piece appears is kept" clause is NOT used: the original keeps no turn buffer [S fun doc section 4]); feel **clear-beat** (cleared rows flash and hold before the stack drops: the five erase steps; the "chain" and "louder each step" parts do not apply); feel variant **classic**; stakes **endless run to a best score**; opponent **none**; "Later, never in a one-shot" (hold slot, spins, boosters, daily, online) all excluded, consistent with the original.

| Rule | How the plan follows it |
|---|---|
| B01.1, B01.2, B22.1 | verb table below; smart way: build a one-column well and wait for the I |
| B01.3 | cell 20 x 18, well 10 x 20, piece sizes are tuning values (W01) |
| B01.5 | highest-risk moment kept with exact rules: a tall stack with one open column, four-row clear |
| B01.6 | success opens the next risk: the clear lowers the stack but raises the level and speed |
| B02.1-B02.3 | stressor: speed plus stack height; release: a clear; flow: stack, clear, faster; each mechanic's push-pull in the rows of section 4. B02.2: a clear lowers the stack (more room for the next piece), and the player chooses which rows to clear, trading height for a bigger clear. B02.3: the one-line fun reason per mechanic is the table under section 12 |
| B04.1 | game essence named in section 1 |
| B05.1, B05.2 | higher start level multiplies score (level + 1); LEVEL screen names it: `LOWER LEVEL = SLOWER BLOCKS`. B05.1: the original offers no easing after a failure, so none is added (accuracy, SOURCE_PACK section 10: level select only); the level screen opens on the last level played and shows that line and the last-run box after a run, and there is no automatic easing |
| B06.1, B10.2 | exploits kept (hypertapping works with DAS 16/6; DAS charge carry); inherited rules that add no push-pull but are kept by accuracy: 96-frame first wait, entry delay by height, frozen charge |
| B08.1 | loop: stress (stack), relief (clear), growth (level), progress (score, TOP) |
| B11.1 | what piles up: the stack; removal: full rows; bigger clears need a taller stack and one open column; the pace rises (section 11.1) |
| B13.1 | difficulty drawn as plateaus and cliffs (section 11.1) |
| B13.3 | calm stretch: levels 0-8 (48 down to 8 frames a row) give time to stack safely; the place to gather extra gains: at those slow levels build one open column and wait for an I piece for a four-row clear |
| B14.1, B14.2 | failure to control: 96 frames (curtain full) for score under 30,000, then confirm; screens in between: curtain only; for a ranked or high score: + ending (11 s, skippable after 128 frames) + name entry. About 1.6 s of effect (original) |
| B15.1 | what is new on repeat: ending tiers by score, the table, TOP, achievements |
| B17.1, B17.2, B27.1 | target player and knob (start level); reward by risk: 40 to 1200 |
| B17.3 | beginner: start level 0, safe stacking, survives to about 100 lines; expert: level 18 and up, tetris hunting (one open column, wait for the I) |
| B19.1 | defaults 10,000 / 7,500 / 5,000 so a typical player reaches rank 3 (5,000) quickly |
| B20.1 | competition (against TOP) and chance (the deal) |
| B21.1 | faithful first; invented only where the pack is silent (section 18) |
| B24.1 | help for a stuck player: choose any start level; the original offers nothing else and neither do we |
| B29.1 | auto-player at reduced skill (`bot_skill`) in the checks |
| C01.1, C01.2, D10.1 | frames at 60 Hz, fixed step |
| C02.1, C13.1, C28.1 | 0:00-0:25 menus (the original's flow), 0:30 first piece falling, 1:00 first row, 3:00 level 1 and the NEXT/stat habits formed; the core is in hand at about 0:30 |
| C03.1 | progress meters: LINES, LEVEL, SCORE vs TOP in the HUD (a "lines to next level" meter is not added: original) |
| C05.1, C05.3 | HUD on the sides, nothing over the well; cell 20 x 18 on 640x480 |
| C06.2, C20.1, D11.3 | each input listed in 4.3; original actions mapped to the genre layout |
| C07.1-C07.3 | core fun: placing under speed, the four-row clear; payoff at the successful end of the risk |
| C09.1, C09.2 | frame anchors in sections 4.2 and 8 |
| C11.1 | praise events: four-row flash and sound, level-up arpeggio, ending scenes, name entry |
| C12.1-C12.3 | every press answers; blocked turn has a quiet tick [A]; menus accept several confirm keys |
| C16.1 | this brief is an outline |
| C17.1, C17.4 | reward table in 10.3; the challenge list is the achievement list |
| C19.1, N11.1, N04.1 | the shared board is extended; engine checks first |
| C22.1 | ours adds: original art, music, achievements, saved scores, danger tint, last-run line |
| C23.1 | the score unit: points, six digits, as in the original (count-up C23.2 not added; see the C23.2 override below: UNVERIFIED) |
| C28.2 | the main threat (a rising stack at a rising speed) is shown by the first piece falling and the NEXT box; the SC04 help line `LOWER LEVEL = SLOWER BLOCKS` and the Keys note name the rules; no extra line is added (accuracy: the original shows none) |
| C25.1, C25.2 | styles plus colours; luminance rule in 7.2 |
| C27.1, C27.2, D06.3 | ending scenes have a purpose and a cap (660 frames), skippable after 128 |
| C30.1, C30.2, D06.1 | non-control list in 5.1 |
| D02.1 | feel numbers: DAS 16/6, gravity table, soft rate 2 |
| D13.1, D13.2, D13.4 | the deal varies; skill still decides placement; seed from the clock |
| D14.1, D14.2 | no catch-up; the only handicap is the start level |
| D16.1 | an end-to-end play of the finished build is part of Stitching |
| D17.1, D17.4 | transitions are hard cuts of 0-2 frames; the curtain is the themed wipe |
| N01.2, N02.1, N09.1 | skill game, simple path (stack, clear), optional depth (tetris-hunting); speed as the original |
| N06.1, N06.2, N06.3 | core fun and squeeze-release named; styles: safe stacking, tetris hunting; checklist = achievements |
| N07.1 | one-sentence loop in section 1 |
| N11.2, N11.4 | text at 16 px minimum on 640x480; 60 fps target |
| N12.1, N12.2 | concept line; tempo (gravity) first |
| J01.1, J01.2, J06.1, J07.1 | style and per-menu design points in section 6 (taken from the original) |
| J02.1, J02.4 | text boxes have room to grow; chunky bitmap-style font |
| J04.1 | load points: none |
| J10.1 | skip: confirm skips every screen except the first 255 frames of SC01 (original wins) |
| J13.1, J14.2 | one help line on SC04, one per item on SC03 and SC09 (short, 16 px, fit the boxes in section 6); confirm pressed repeatedly from the title reaches play |
| J03.9, J03.1 | SC09 SOUND item with separate MUSIC and EFFECTS volume, reusing the engine's `Game::options` (section 6 SC09) |
| J10.2 | R pauses on the ending scenes (SC08, TR06b) |
| N04.6 | `NO HOLD  NO GHOST  NO HARD DROP` on SC04 and under the Keys page (SC10) |
| J15.1, J15.5 | HUD element table in SC06; danger tint reacts to state |
| I01.1, I02.1, I02.2, I03.1, I04.2, I10.1 | tempo, priority ladder, audible feedback, three playback setups, main theme, concrete descriptions in section 9 |

Verb table (B22.1): move (risk: a wrong column cannot be undone; reward: a flat surface); turn (risk: refused at walls, no kick; reward: the right fit); soft drop (risk: a mistake locks sooner; reward: 1 a row and a shorter entry wait); next-toggle (risk: no preview; reward: self-imposed handicap); pause (none).

Rules overridden for accuracy, and what the original does:
- **C28.1 / C02.2 / J10.1** (open on gameplay, skip everything): the original opens on a legal screen whose first 255 frames cannot be skipped, then title, two menus, then play.
- **I08.1 / I12.1** (keep the original melody): the owner forbids arranging the original's music; only roles, structure and relative tempo are kept.
- **I11.1** (ambient everywhere): the original has no ambience.
- **D01.1, D01.3, D04.x** (hit stop, shake, slow motion): the original has none; its clear sequence is the only pause.
- **B14.2** (failure effect about one second): the original's curtain takes 80 frames plus a 16-frame delay (1.6 s).
- **C23.2** (count the score up): accuracy override, UNVERIFIED. The capture step sheets (`captures/V07b`, `V08c`, CAPTURES.md rows) are crops of the well only, so they do not show the SCORE digits and cannot confirm the original's update timing; no other capture row states it. Kept: the digits update once at the end of the clear sequence (frame t+18, CH10), no count-up. Verify against a full-frame capture pair before calling it settled.
- **C03.1** (meter to the next reward): the original shows LINES and LEVEL only.
- **B24.1** (help for a stuck player): the original has none beyond the start level.
- **C10.x, D12.x** (teach in play): the original teaches nothing; no tutorial is added.
- Genre card sharp-shift's kept turn: the original has no input buffer.

## 14. Assignment breakdown for production

| ID | Owner | Inputs | Outputs | Acceptance checks |
|---|---|---|---|---|
| AB01 | coding: ore-game-programmer | sections 3, 4, 11; `gridboard.h/.cpp/_checks.cpp`; KEYS.md | EA01-EA14, EA18, EA19 in `GridBoard` (one board, no second copy); EA10/EA15 vars and table state; the record `tetris` in `prompts.json` replacing the old one; new `board_checks` cases named `tetris_*` | every check column of 4.2 passes in `--sim board_checks`; the Kilnfall-style and match/word boards still pass their checks; `--sim checks` key table passes; title is exactly `tetris` in record, window and Game box |
| AB02 | HUD art: ore-picture (images only) | section 7.4, palette, captures V05, V03, V04, V10 as layout references | AR01-AR05, AR08-AR14, AR16 PNGs in `assets/games/tetris/` with insets recorded | each asset opened at 640x480: no text in any image, seams invisible on AR01, 9-slice stretches without distortion, craft readable at 32 px height, the judge >= 8/10 against the plan |
| AB03 | UI implementation: AI UI worker (PS1 style) | section 6 boxes and text, 7.2-7.3 recipes, AB02 images, vars of EA10 | EA16, EA17: screens SC01-SC11, HUD, tile and logo drawing, curtain, endings, key help, native text | per-screen capture at 640x480 beside its original capture; every string fits and reads at 16 px; focus visible; same bounds for draw and click; the route in section 5 runs by keys only |
| AB04 | sound: ore-sound | section 9, mood and BPM table | the five tracks (and 3 fast variants) and 15 effects, WAV/OGG, named by the IDs, plus a loudness note | lengths within 5% of the table, loops seamless, fast variant restarts the track, no quoted melody, priority ladder mixed on three setups (headphones, laptop, small speaker) |
| AB05 | stitching: Judge directs | all outputs | linked game: keys, vars to HUD, danger event to music and tint, level to palette, route | owner decision 7 route: NEW GAME > play > game over > ending (>= 30,000 seed) or not > name entry > SC04 > title, by keys and by the auto-player |
| AB06 | fun and clean-up: the fun monitor and the coder | stitched build | sped-up auto-player runs; fixes | see below; also (B29.1) a run at `bot_skill` "novice" from level 0 that reaches 100 lines (the plan has no human tester); (N11.4, N11.2) a frame-time check for the four-row clear with the ending background and the full HUD, and a capture at level 29 showing the piece readable at 640x480; (D10.2, N07.4) the difficulty checks (EA05, EA06, balance json, section 11 tables) re-run after the last performance change |
| AB07 | sound judge pass: Judge (N05.1) | AB04 tracks and effects | a judge score for sound, same bar as art | Judge sound judge >= 8/10 against section 9, as AB02 does for art |

Jitter replacement (a board game has no spatial gates to jitter): the checks randomise what a human varies: seeds 1..20 (and `"run"`), input delays of 0-3 frames on every key press and release, `bot_think` between 20 and 40 frames, `bot_skill` at three levels, and start levels 0, 9, 19. Fixed seeds remain for the frame-log checks of 4.2. Sped-up run: the auto-player at 8 frames per tick for 200,000 frames on 5 seeds must show no refused action, no stuck state, correct counters (stats sum, level table, score cap) and always arrive at SC04.

## 15. Elapsed-time estimate (prompt to playable)

| Work | Minutes | Basis and dependencies |
|---|---|---|
| Reference study and planning | 12 | the pack and this brief exist; remaining: plan review and the fun monitor's score |
| Coding | 28 | EA01-EA14, EA18, EA19 in one base file plus checks; compile and check runs included; critical path |
| UI implementation | 25 | SC01-SC11 and skin draw; runs parallel with coding after the vars of EA10 exist (starts at minute 8 with the layouts) |
| HUD art (Picture Maker) | 12 | 11 images, parallel with coding |
| Sound | 20 | 5 tracks + 3 fast variants + 15 effects, parallel |
| World generation and Ore assembly | 0 | single playfield, no levels, no WFC |
| Modelling and materials | 0 | none needed (7.1) |
| Character creation | 0 | no actors |
| Stitching and verification | 12 | packaging, route and achievement checks, seed coverage |
| Fun and clean-up | 6 | sped-up auto-player run, fixes |
| **Total on the critical path** | **58** | 12 + 28 (UI, art and sound hidden inside it) + 12 + 6 |

Contingency: +10 if EA05/EA06 frame logs need a second pass; the ending crafts (AR09-AR13) are the first decoration to simplify if the total reaches 60. Record the actual minutes against this at the end of Stitching.

## 16. Verification route (must be plannable, owner decision 7)

1. NEW GAME > SC01 (wait 255 frames or confirm after) > SC02 > confirm > SC03 > confirm > SC04 > confirm > SC06.
2. Play: lines, a four-row clear, level-up, danger tint, pause (R, Keys, resume).
3. Top-out: SC07; score under 30,000: confirm; score 30,000 or more (a seed and start level 9): SC08.
4. Ranked score: SC11 name entry, confirm; unranked: straight on.
5. SC04 with the last-run box and the cursor on the played level; back, back to SC02 (the title).

## 17. Not-allowed list (what we avoid copying, and where the replacement is)

| Original thing avoided | Replacement (plan location) |
|---|---|
| Saint Basil's Cathedral (title, endings) and every Soviet/Russian theme (Buran, Vostok, "From Russia with Fun") | block skyline (SC02); block-built lighthouse and generic crafts (SC08); no national theming |
| Nintendo, Elorg, "V/O Electronorgtechnica", licence and copyright lines, "Original concept, design and program by" credit, the (c) 1987/1989 lines | credit text of ours (SC01), `(C) 2026 ORE ENGINE` (SC02) |
| Original default names HOWARD, OTASAN, LANCE (and ALEX, TONY, NINTEN) | WILLOW, PEBBLE, COBALT (SC04) |
| Mode labels "A-TYPE", "B-TYPE", "GAME TYPE", "MUSIC TYPE", "MUSIC - n" and the exact name-entry wording "CONGRATULATIONS / YOU ARE A / TETRIS MASTER. / PLEASE ENTER YOUR NAME" | ENDLESS, MODE, MUSIC, TRACK n, NEW HIGH SCORE / YOU MADE THE TOP THREE. / ENTER YOUR NAME (SC03, SC11) |
| The original's grey tetromino-maze border, striped logo art, brick ending frame, tile and palette values, "TM" mark | quilt background (AR01), block-letter logo (7.3), ten original palettes (7.2), quilt ending frame (SC08) |
| The original's music (the Sugar Plum Fairy arrangement, the Korobeiniki-type folk tune, the Toreador song) and any arrangement or ordering of those choices; the original sound effects | five original tracks, fast variants and fifteen original effects (section 9) |
| The original's ending pictures | five original scenes (SC08) |
| The word "TETRIS" as logo art of the original, the box art | `tetris` in block lettering of ours; no box art |

What is matched: mechanics, numbers, timings, screen order and layout arrangement (SC04, SC06 boxes follow the captures).

## 18. Choices made (the owner can change any of these; all taken as the recommended option)

| ID | Choice | Alternative |
|---|---|---|
| CH01 | Title `tetris`, record key `tetris`; mode label `ENDLESS` | any other descriptive word |
| CH02 | 60 Hz fixed step (0.16% slower than the cartridge) | none sensible in the engine |
| CH03 | Cell 20 x 18 px, well 200 x 360 px | square 18 x 18 |
| CH04 | One mode only; no B-type; SC03 keeps a MODE bar with one box | hide the MODE bar |
| CH05 | Keys: A/D move, S soft drop, E turn right, Q turn left, R pause, F next toggle, Left Shift + confirm for level +10; confirm E/R/Enter/Space; back Q/Esc | any other free left-hand keys |
| CH06 | `"input": "controller"` (the original shipped on a pad; the engine pad map lands on these keys) | keyboard |
| CH07 | Credit screen keeps the original timing: 255 frames locked, 255 more skippable | `lock_frames` 0 (skip at once) |
| CH08 | No attract demo (no evidence, U05) | a bot demo after about 1280 idle frames |
| CH09 | High scores persist across launches | forget at exit, as the original |
| CH10 | Score, lines and level apply when the clear sequence ends (frame t+18) | at the lock |
| CH11 | Curtain delay 16 frames (code figure) rather than the measured 94-100 frames (different start event) | 96 |
| CH12 | Soft-drop points without the original's BCD inflation | reproduce the inflation |
| CH13 | `soft.release_after_lock` is a labelled switch, default OFF (false): Down held across a lock keeps soft-dropping the next piece. The re-press rule is UNVERIFIED (not in the source pack) and is not built on; turn the switch on only after a capture shows it | on |
| CH14 | Reroll deal with a uniform source (T/S bias not reproduced) | bias table |
| CH15 | Fast music at stack height 16, back at 14 | other rows |
| CH16 | Music pauses while the game is paused; track preview on SC03; chosen track continues on SC04 | other |
| CH17 | Level grid: Up/Down moves one row (5), no wrap; no cell blink | other step |
| CH18 | Name entry: W/S cycle `-`, A-Z, 0-9; A/D move; E next, Q previous; R/Enter/Space confirm; no timeout | other |
| CH19 | Ending scenes skippable by confirm after 128 frames; 660 frames long | not skippable |
| CH20 | Level/line display clamps (999 lines, 99 levels), no kill screen or glitch palettes | reproduce |
| CH21 | Blocked turn gets a very quiet tick (A) | silent, as the original probably is |
| CH22 | Sound engine imitates 4 voices in timbre but music does not drop out under effects | voice stealing |
| CH23 | Logo, tiles, stats icons, curtain, skyline code-drawn; only frames, backgrounds, crafts and icons are images | all images |
| CH24 | Seven achievements, all generated (the original has none) | fewer |
| CH25 | `genre` label "Puzzle" (assumption for the catalogue) | whatever the catalogue accepts |
| CH26 | Pause shows black + PAUSE + a 4-item menu (RESUME, KEYS, SOUND, QUIT TO TITLE) | the bare original |
| CH28 | The main mode is called ENDLESS in the build and "endless marathon" in the pre plan (`tetris_preplan.md`, not edited): the same mode | rename the label |
| CH27 | `store` file `tetris_scores.json` | other name |

## 19. Generated-entries list (everything not from the source, all labelled `[G]` above)

Layout adaptation and cell size (W01, W05, SC06 boxes); the Ore keys; credit text; title layout, skyline, blink rates; music-select labels; level-grid step and help line; default names; last-run box (A); name entry wording, charset and controls; pause menu; Keys page; ending scenes (art, motion, skip rule); curtain colours; palettes (ten sets); logo masks; tile recipes; the achievements; saved scores; entry delay for rows 19-20 (18); clear-sequence offsets (align_offset 2, drop at t+18, spawn at t+22 from the measured 22); counts applied at t+18; hang input rule (shift and turn allowed); danger heights; music (all five tracks, BPMs, lengths) and all fifteen effects (no source audio exists, U01); level clamps; reroll without bias; soft-drop without BCD bug; auto-player pacing; the 640x480 text sizes.

Open evidence gaps carried as choices, from the pack: U01-U03 (audio), U04 (fast-music height), U05 (demo), U06 (level-grid step), U07, U09 (name entry), U10 (NEXT hidden look), U11 (exact ending compare lines), U12 (palettes), U13, U15 (timings), U14 (game over under 30,000: planned as curtain, confirm), U16 (pause sound).

## Revision 1 (B1-rev, from the Planning gate: fun monitor 85.8% PASS, balance check CONCERNS)

1. CH13 / EA07 / section 4.1 record: `release_after_lock` default false (OFF), kept as a labelled UNVERIFIED switch; EA07 check and CH13 reworded.
2. EA07 and 11.2: soft-drop credit only when the press moved at least 2 rows [S #35, #58], every other row at level 29+ [S #15]; BCD inflation still out [G]; DC07 check extended.
3. DC07 and EA02 checks: start level 9 reads 10 at 100, still 10 at 109, 11 at 110; the "11 at 116" capture reading is noted as an observation in DC07 and 11.3.
4. N04.6: `NO HOLD  NO GHOST  NO HARD DROP` on SC04 (y 262) and under the Keys page of SC10 (y 420).
5. J03.9: SOUND item in SC09 (record `pause_items`, CH26) with MUSIC and EFFECTS steps; coder reuses `Game::options` and its settings file.
6. J10.2: R pauses on SC08 (new TR06b).
7. J13.1 / J14.1: one help line per SC03 item and per SC09 item.
8. C23.2: the capture sheets V07b and V08c are well-only crops and do not show the score, so the override is marked UNVERIFIED; instant update kept.
9. AC05 renamed "Ten Thousand" (condition unchanged, fixed 10,000); production plan JSON condition text matched.
10. New 11.4 (run ends only by top-out, intended); section 14 AB06 gains the novice-bot run, frame-time and level-29 readability checks and the difficulty re-run; new AB07 Judge sound judge pass.
11. Section 13: B02.2, B02.3 (table under section 12), B05.1, B13.3, B17.3, C28.2 statements added.
12. CH28: ENDLESS (build) = "endless marathon" (pre plan); preplan not edited.
