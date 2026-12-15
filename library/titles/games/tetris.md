# Breakdown: Tetris (1984; NES edition 1989; modern Guideline rules, single player)

Facts looked up on tetris.wiki (Guideline, Scoring, NES page, SRS, Marathon pages) and a web search on the NES B-Type; the rest is marked "(memory)".
Our side comes from `library/titles/WHAT_WE_HAVE.md`; no project code was opened.

## 1. Core idea

Seven shapes made of four squares fall one at a time into a narrow well. You slide and turn each one so it settles into a gap, and any full row disappears. The stack rises when you make holes and the game ends when it reaches the top. The loop is "place, clear, speed up". What cannot be removed: the four-square shapes, the full-row clear, gravity that speeds up, and a fair stream of pieces. Without them it is another puzzle game. Hold, ghost, T-spins and lock delay are modern extras; the NES form has none of them.

## 2. Mechanics

Numbers are NES (NTSC) unless marked "Guideline". The Guideline is the rule set used by modern official games.

### Field and pieces
- **Playfield**: 10 columns by 20 visible rows; the Guideline adds 20 hidden rows above where pieces appear. Stack over the top ends the game.
- **Seven shapes**: bar, square, T, S, Z, J, L, each four squares. Each has four turn states (square has one visible state).
- **Spawn**: flat-side down or top horizontal form, centred or shifted one column left; the Guideline spawns them in the rows just above the visible field and they begin falling at once.

### Movement and control
- **Slide**: left and right one column per press. Holding repeats: the NES waits 16 frames, then moves every 6 frames (60.1 frames a second). The Guideline suggests about 10 frames wait and 2 frames repeat.
- **Turn**: one button each way. NES: a plain turn, refused if blocked; no wall kicks. Guideline (Super Rotation System): if blocked, up to 5 nearby spots are tried in order; the bar has its own table; the square never kicks.
- **Soft drop**: hold down to fall faster. NES scores 1 point per row dropped; the Guideline also scores 1 per row and does not lock the piece.
- **Hard drop** (Guideline only): one press drops the piece to the bottom and locks it at once; 2 points per row.
- **Lock delay** (Guideline only): after landing, 0.5 s before it locks (below 20G gravity); three variants: reset on every move, reset at most 15 times, reset only when it drops a row. NES has no delay; it locks at the next gravity step. 
- **Delay between pieces**: about 6 frames in the Guideline suggestion (about 100 ms).

### Falling speed
- **NES gravity**: frames per row by level 0-9: 48, 43, 38, 33, 28, 23, 18, 13, 8, 6; levels 10-12: 5; 13-15: 4; 16-18: 3; 19-28: 2; 29 and up: 1.
- **Guideline gravity**: seconds per row = (0.8 - (level - 1) x 0.007) raised to (level - 1). Level 1 is about 0.017 G, level 15 about 2.36 G, level 20 about 36.6 G; above 19 games differ.

### Clearing and scoring
- **Line clear**: each full row is removed and the rows above fall. A clear delays the next piece by about 17-20 frames on NES with a five-step flash.
- **NES scoring**: 40, 100, 300, 1200 for 1, 2, 3, 4 rows, times (level + 1) using the level after the clear. Soft drop 1 per row.
- **Guideline scoring**: single 100, double 300, triple 500, four-row clear 800, times level (level before the clear).
- **Back-to-back** (Guideline): a "difficult" clear (four rows, or a T-spin that clears) right after another earns 1.5 times the score; drop points are not included. A single, double or triple clear breaks the chain; a T-spin with no rows does not.
- **Combo** (Guideline): each consecutive clearing piece adds 50 x combo count x level.
- **T-spin** (Guideline): a T piece turned into a tight spot, found by three of the four corner cells being filled. Values times level: T-spin no rows 400 (mini 100); single 800 (mini 200); double 1200; triple 1600. Perfect clear (empty field) adds 800 / 1200 / 1800 / 2000 times level for 1-4 rows, 3200 for back-to-back four rows.
- **Level up**: NES A-type: the first level-up comes at the lower of (start level x 10 + 10) lines or max(100, start level x 10 - 50) lines, then one level per 10 lines. Guideline Marathon: 10 lines a level, capped at level 15 (150 lines) unless endless.

### Piece supply and helpers
- **NES randomiser**: roll 0-7; if it equals the last piece or 7, roll again among 0-6. It rarely repeats but does not guarantee a spread.
- **7-bag** (Guideline): all seven in shuffled order, then a new bag; the longest wait between two of one kind is 12 pieces.
- **Next preview**: NES shows 1; the Guideline shows up to 6.
- **Hold** (Guideline): swap the falling piece with a stored one once per piece.
- **Ghost** (Guideline): an outline of where the piece will land.

### Modes, saving and screens
- **A-type**: endless, pick start level 0-9 (NES), play until top-out; score decides.
- **B-type**: constant level (0-9 chosen), start with random rubble at the bottom (height setting 0-5; on the Game Boy each step adds 2 rows, NES step size not confirmed), goal 25 rows; the ending animation grows richer with level and height.
- **High score**: kept on the title menu (NES saves only while powered; modern versions keep a table).
- **Pause**: stops everything. The field is hidden on the NES while paused (memory).
- **Game over**: pieces fill up the field; a fill-animation and a score screen follow (memory).

## 3. Themes and features

- Pure abstract puzzle with a cheerful, folk-tune feel; bright primary colours, a plain dark well.
- A-type endless score chase; B-type short goal with rubble; marathon with fixed level cap; sprint (clear 40 rows fast) and ultra (score in 2 minutes) are common modern modes (memory, not looked up).
- Reward endings in B-type: a celebration scene whose size grows with level and height.
- Level select and height select on the title screen.

## 4. Level layout and count

- One screen, one well, no stages. 10 x 20 visible, 20 hidden rows (Guideline).
- 30 speed steps on NES (levels 0-29); 15 in Guideline marathon (up to 20 and beyond in some).
- B-type: 10 start levels x 6 heights = 60 combinations of the same screen.
- Order of progression: score and speed rise together; the only gate is the start level you choose. A run lasts about 5-15 minutes at normal skill; 150 rows is about 400 pieces.
- Rubble rows: random pattern of filled and empty cells at the bottom, never a full row (memory).

## 5. Everything with AI

The original has no AI character, enemy, ally, merchant or rival: it is a single-player game. The only non-player thing is the piece supply, and that is a random rule, not an AI.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| (none) | Nothing in this game acts on its own | Random piece supply only (section 2). A versus bot exists in later versions but not in the original; skip. | None needed. |

Count: 0 AI things.

## 6. Goals and achievements

Goal: keep clearing rows as the speed climbs; A-type has no win, only a score; B-type is won at 25 rows; lose by stacking out.

Achievement kinds (our words):
1. First row cleared.
2. First four-row clear.
3. Ten rows in one game.
4. Fifty rows.
5. A hundred and fifty rows (marathon done).
6. Reach level 5 / level 10 / level 15.
7. Score 10,000 / 100,000.
8. Clear a row in a stack that reached the top half.
9. Three four-row clears in a row.
10. Chain of five clears with no gap.
11. Win a rubble round at height 0 / height 5.
12. Win a rubble round at the top level.
13. Clear the field entirely.
14. Spin a T into a slot and clear two rows.
15. Play a game without using soft drop.
16. Play five games.
17. Beat your own best score.
18. Last two minutes at level 10.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name "Tetris" and "tetrimino" | A new name, e.g. "Brickfall"; the shapes are "quads" (`library/prompts.json` record) |
| Piece letter names, standard colour set (cyan bar, yellow square, etc.) | Our own palette; pieces named by shape: bar, block, hook, mirror hook, step, mirror step, tee |
| Folk-tune title music and arrangements | New music loop (`music_title`, `music_walk` in sounds or a new loop) |
| NES screen frame, the rocket and dancer ending art | New celebration scene (original drawings) |
| Official score font and layout | Genre font from the record |
| Recognisable T-spin and SRS table naming | Generic words "spin" and "kick table" |

Not-allowed list for a building agent:
- the name "Tetris", "tetrimino", any official mode or product name;
- the standard colour per piece, the exact title/ending music and art;
- the NES menu screen layout and ending animations;
- do not copy the exact SRS kick offset table text from a wiki; derive our own offsets.

## 8. Match against what we already have

Base: neither base fits. The walking sim and the block sandbox are 3D worlds; Tetris is a 2D grid game drawn on the 2D layer (`hud.cpp`: filled rectangles, text, 8x8 mark shapes). A game loop for it would be new code on that layer; no turn-based or cursor-only game exists (WHAT_WE_HAVE 6).

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Playfield grid | 2D filled rectangles in `hud.cpp` | 25 | Draw cells; grid data new |
| M2 Seven shapes | none | 10 | Data table of four-cell shapes |
| M3 Spawn | none | 10 | Place piece at top |
| M4 Gravity by level | 60-step fixed loop (`game.cpp physics`) | 15 | Counter per row, table from section 2 |
| M5 Slide with repeat | keyboard input only (no rebinding, no repeat logic) | 25 | Hold timer for 16 then 6 frames |
| M6 Turn and kicks | none | 10 | Rotate cells, test list |
| M7 Soft drop | none | 10 | Down key speeds counter |
| M8 Hard drop | none | 10 | Drop to bottom, lock |
| M9 Lock delay | none | 5 | Timer with reset rules |
| M10 Line clear and flash | none | 10 | Remove rows, short flash |
| M11 Randomiser | seeded random in `worldgen.cpp` | 20 | NES roll rule and 7-bag, both small |
| M12 Next preview | 2D draw | 20 | Draw next piece in a box |
| M13 Hold | none | 10 | One slot, once per piece |
| M14 Ghost | none | 10 | Outline of landing row |
| M15 Scoring | stats and tallies (`achievements.cpp`) | 15 | Score counter, formulae above |
| M16 Level progression | none | 10 | Lines counter to level |
| M17 T-spin | none | 0 | Corner test after a turn |
| M18 Back-to-back and combo | none | 0 | Two counters |
| M19 Top-out | `game_over` sound exists | 15 | End state when spawn blocked |
| M20 B-type rubble | seeded random | 10 | Fill random cells |
| M21 High score table | achievements saved per prompt in `user://achievements.json` | 20 | Save best score beside it |
| M22 Pause | pause menu in both bases (`hud.cpp`) | 80 | Works; hide the field if wanted |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| (none) | not applicable | n/a | No AI in the original. Rows: 0. |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 A-type endless | none | 5 | Play loop on the 2D layer |
| F2 B-type goal | none | 5 | Goal counter, rubble setup |
| F3 Marathon, sprint, ultra | none | 0 | Add after the core loop |
| F4 Title menu with level and height select | main menu NEW GAME / CONTINUE (`game.cpp _menu`), no select | 55 | Add two number pickers |
| F5 TV picture fit | 276 x 191 game picture | 80 | 10 x 20 cells at 8 px is 80 x 160, fits |
| F6 Sound and music | 54 sounds (land, level_clear, game_over, pickups) and two loops | 65 | Reuse; add a line-clear ring |
| F7 Achievements | `achievements.cpp` data lists, a new counter kind needs code | 50 | New stats (rows, level, score) |
| F8 Save of best score and progress | `user://` save files in sandbox only | 25 | New small file |
| F9 Auto-player | walking-sim bot knows nothing of puzzles | 5 | New bot choosing drop columns |
| F10 Ending scenes | none | 0 | Original art, 2D layer |
| F11 Block look | tinted rectangles only | 20 | Draw bevelled cells |

Counts: mechanics 22 + AI 0 + features 11 = 33 rows. At 80 or more: 2 of 33 (6%): M22 pause, F5 picture fit.

## 9. To build (everything under 80)

### Code
1. 2D puzzle base (grid, piece data, gravity, slide with repeat, turn, drop, lock, clear, top-out, score, level): lifts M1-M10, M12, M15, M16, M19, F1 (to about 80 each).
2. Randomisers and helpers: M11, M13, M14, M17, M18.
3. Modes and menu: F2, F3, F4, M20.
4. Save and achievements counters: M21, F7, F8.
5. Puzzle bot: F9.

### Model / art
- Cell tiles, well frame, background, ending scene: F10, F11.
- picture wanted: a mock of the 276 x 191 screen with the well, next box and score text, to settle the layout.
- Music: one new original loop.

## 10. Not verified

- Looked up: tetris.wiki pages Tetris Guideline, Scoring, NES Tetris, Super Rotation System, Marathon (gravity, scoring, lock delay, DAS, level-up rule, 7-bag, NES randomiser). A web search on the NES B-Type (strategywiki and others) gave the 25-row goal, level 0-9, height 0-5.
- Still from memory: 1984 first release and the 1989 NES edition; sprint 40 rows and ultra 2 minutes; the NES pause and game-over screen details; the rubble never being a full row; the B-type height step size on NES (the 2 rows a step was seen only for the Game Boy); the 12-piece drought of a 7-bag; the Guideline's 20-row hidden field figure was read on the Guideline page.
- Sources disagree on the best B-type ending, so none of its art is described.
- Scores are from WHAT_WE_HAVE only; no project code was opened.
