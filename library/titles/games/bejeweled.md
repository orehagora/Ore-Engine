# Breakdown: Bejeweled (2001, single player, original PC release; first seen 2000 as a browser game)

Facts looked up on Wikipedia (release, name history, swap rule, modes); the rest is marked "(memory)". Later sequels added special gems and many modes; this breakdown covers the original only.
Our side comes from `library/titles/WHAT_WE_HAVE.md`; no project code was opened.

## 1. Core idea

An 8 x 8 board of coloured gems. Swap two neighbours to line up three or more of one colour; they vanish, gems above fall, new ones drop in, and chains can run on their own. A swap that makes no line swaps back (Wikipedia). Play is a score chase: untimed ends when no move remains; timed ends when a time bar runs out (Wikipedia). What cannot be removed: swap-to-match, gravity refill with cascades, and an end when no moves exist or time ends.

## 2. Mechanics

### Board and swap
- **Board (match three)**: 8 x 8 grid (memory), full of gems at the start with no starting match (memory).
- **Gem kinds (new mechanic)**: seven colours and shapes (memory).
- **Swap (match three)**: pick a gem, then a neighbour; if no line of 3+ forms, the swap reverts (Wikipedia).
- **Match (match three)**: lines of 3, 4 or 5 in row or column; a swap may make two lines at once (memory).
- **Fall and refill (match three)**: gems above drop; new gems enter at the top; automatic matches are cascades (memory).
- **Hint (new mechanic)**: after idle time a legal move glows (memory); pressing the hint button shows a legal move but costs points and pulls the progress bar back (bejeweled.wiki.gg).
- **No-move end (new mechanic)**: untimed play ends when no swap can match (Wikipedia); in timed play the board is reshuffled instead (bejeweled.wiki.gg).

### Modes and levels
- **Untimed (main mode) (high score)**: score high until no moves (Wikipedia).
- **Timed (new mechanic)**: the bar starts half full and drains every second; matches refill it, bigger moves more; a full bar is the next level, an empty bar ends the game (bejeweled.wiki.gg). It drains faster in later levels (web-search summary). It was the original default, and untimed became the main mode (Wikipedia).
- **Levels**: a progress bar fills with matches; filling it advances a level, clears the board and raises the points per gem (memory).
- **Special gems (not in the original)**: none in the original (Wikipedia names bomb gems only in a later multiplayer spin-off); four-in-line and five-in-line bonuses are from sequels, so not used.

### Scoring
- **Per match (score)**: 3-gem match about 30 points, bigger ones more (memory); cascade multipliers rise with chain length (memory).
- **Level bonus**: points per gem grow each level (memory).

### Saving and UI
- Score and level display, a progress bar, a game-over screen, a high-score list kept locally (memory). A pause key hides the board (memory).

## 3. Themes and features

- Bright jewel colours, shiny gem shapes, soft sound chimes.
- Short sessions of 5-15 minutes; arcade high-score feel.
- Two modes sharing one board.
- Rising speed of falling and pace by level (memory).

## 4. Level layout and count

- One board, 8 x 8, always full; no cut-outs, no blockers.
- Levels are escalation only: the same board with a higher gem value; the count is open-ended (about 20-30 before most players end, memory).
- Order: level n opens when the bar fills at level n-1; no gates besides play.
- Run length: untimed runs last until no moves; timed runs a few minutes (memory).
- Never copied: none to copy (no authored levels).

**Units in play order** (the original's own units; sources in section 10). A screen game: one abstract board, no kind of place; the units are its levels and its two modes:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Untimed level 1 (one 8 x 8 board) | one bar to fill | about 2-4 minutes (memory) | swap, match, revert, fall, refill, cascades, hint |
| 2 | Untimed levels 2-5 | same board, more points per gem | about 3-5 minutes each (memory) | higher gem value; bar needs more points (memory) |
| 3 | Untimed levels 6 and on | same board | about 5 minutes each (memory) | no-move end grows likely; run ends when stuck |
| 4 | Timed mode, levels 1-3 | same board, bar starts half full | about 1-3 minutes each (memory) | draining bar, reshuffle when stuck |
| 5 | Timed mode, later levels | same board | 1-2 minutes each (memory) | faster drain |

**Unit 1 for our build**: untimed level 1, one 8 x 8 board on a single screen, fill one progress bar, about 2-4 minutes.

## 5. Everything with AI

A single-player puzzle with no creatures, rivals, allies or merchants. Only board rules act on their own.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Random refill | New gems fall from the top with random colours; start board has no match (memory) | Same rule, our gem set |
| A2 | Hint finder | After a short idle (about 5 s, memory) a legal swap flashes | Same rule |
| A3 | No-move detector | Scans for any legal swap; if none, ends the untimed run (Wikipedia) or reshuffles the timed board (bejeweled.wiki.gg) | Same rule |
| A4 | Timer bar | Starts half full, drains each second, faster at later levels; ends the game at zero (bejeweled.wiki.gg) | Same rule |

No creatures, so no model reuse needed. Count: 4 rule-things, 0 characters.

## 6. Goals and achievements

- **Goal**: get the highest score.
- **Win**: none as such; each full progress bar is a level won.
- **Lose**: no moves left (untimed) or the bar drains empty (timed).

**Unit 1 must-complete** (each one a check can tell is done):
- Make one legal swap that clears a line of three.
- See one swap that makes no line swap back.
- Trigger one cascade (a match made by falling gems).
- Fill the progress bar once to reach level 2.

Achievement kinds:
1. First match.
2. First four-in-line.
3. First five-in-line.
4. First cascade.
5. A cascade of three.
6. A cascade of five.
7. Reach level 5.
8. Reach level 10.
9. Score 10,000.
10. Score 50,000.
11. Score 100,000.
12. A double-line swap.
13. Play a full timed game.
14. Survive five minutes untimed.
15. Match without using the hint for a level.
16. Finish with a board nearly stuck and recover.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name "Bejeweled" and "Diamond Mine" | A new name in the record |
| Gem designs (seven jewel shapes and colours) | Our own seven tokens, new shapes (new art) |
| Sound effects and music | Our own sound ids (coin, gem, level_clear) |
| Board and UI look | Our own frame and panel art |
| Level-up flourish | Our own effect |

Not-allowed list: the names Bejeweled, Diamond Mine, PopCap; the exact gem art; the music; the UI layout look.

## 8. Match against what we already have

Base: neither base fits. A 2D cursor grid game on the 2D layer; WHAT_WE_HAVE says no cursor-only game exists outside the sandbox screens. Same situation as a match-three: all board logic is new.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 8 x 8 board drawn | 2D rectangles in `hud.cpp` | 25 | Draw cells |
| M2 Swap by cursor | sandbox cursor stack | 30 | Two clicks |
| M3 Match finding | none | 5 | New |
| M4 Revert invalid swap | none | 5 | New |
| M5 Fall, refill, cascade | falling sand in `sandbox_world.cpp` | 25 | Grid version |
| M6 Seeded random gems | seeded worldgen | 30 | Picker |
| M7 Level progress bar | stats tallies | 25 | Bar |
| M8 Timer mode | none | 10 | Clock |
| M9 Scoring and multipliers | stats | 20 | Counter |
| M10 No-move end | none | 5 | Scan |
| M11 Hint | none | 5 | Scan |
| M12 High-score list | `user://` saves in sandbox | 20 | Small file |
| M13 Pause | both bases | 80 | Works |
| M14 Timed reshuffle when stuck | none | 5 | Same scan as M10, then shuffle |
| M15 Hint cost (points and bar) | none | 10 | Part of M11 |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Refill | seeded random | 30 | Part of M5 |
| A2 Hint | none | 5 | Same scan as M10 |
| A3 No-move detector | none | 5 | Same scan |
| A4 Timer bar | none | 10 | Bar drawn |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Single board screen | 2D layer | 35 | Draw |
| F2 Level escalation | `next` chain | 30 | Level counter |
| F3 Game-over screen | "LEVEL CLEAR" label | 40 | Extend |
| F4 HUD (score, level, bar) | text label | 30 | Draw |
| F5 TV picture fit | 276 x 191 | 85 | 8 x 8 of 16 px is 128 px, fits |
| F6 Sound | coin, gem pickups, level_clear | 65 | Reuse |
| F7 Achievements | `achievements.cpp` | 50 | New counters |
| F8 Gem art and animation | 8 x 8 mark shapes, tinted rectangles | 25 | Draw |
| F9 Auto-player | walking-sim bot | 5 | Puzzle bot |

Counts: mechanics 15 + AI 4 + features 9 = 28 rows. At 80 or more: 2 of 28 (7%): M13, F5.

## 9. To build (everything under 80)

### Code
1. 2D match-grid base (board, swap, match, revert, fall, refill, cascade, score, game over): lifts M1-M6, M9, M10, A1, A3, F1, F3, F4.
2. Timed mode and level bar, with the reshuffle: M7, M8, M14, A4, F2.
3. Hint scan and its cost: M11, M15, A2.
4. High scores save: M12.
5. Achievement counters: F7.
6. Puzzle bot that tries swaps: F9.

### Model / art
- Seven gem tokens, board frame, background, level and game-over panels: F8.
- picture wanted: a mock of the 276 x 191 screen with an 8 x 8 board, score and progress bar.
- Music: one short original loop.

## 10. Not verified

- Looked up: Wikipedia (first appeared 2000 as a browser game, retail edition 30 May 2001, swap reverts if no line, timed vs untimed modes, untimed became main, no special gems in the original).
- Still from memory: 8 x 8 size, seven gem colours, no starting match, point values and cascade multipliers, level and bar rules, hint delay, level counts, high-score list, run lengths.
- The disambiguation page for the name said the first game came out in 2000; the retail edition is 2001; both are used as noted.
- Scores are from WHAT_WE_HAVE only; no project code opened.
- Deepen pass 30 Nov 2026: looked up bejeweled.wiki.gg (timed bar starts half full, drains each second, reshuffle when stuck in timed, hint costs points and bar) and a web-search summary (seven colours on 8 x 8, drain faster in later levels). Corrected A3: in timed mode no-move reshuffles. New (memory): minutes per level in the unit table, gem value rising per level.
