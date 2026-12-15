# Breakdown: Bookworm (2003, PC, Classic and Action modes)

Facts looked up: Wikipedia (Bookworm page), search summaries of fan and review pages (FAQ text, review snippets). Many numbers could not be confirmed and are marked "(memory)".
Edition: the 2003 original and its Deluxe release (Classic and Action modes). Not the sequel Adventures (it has an Adventure mode, battles, a mascot hero); none of that is included.

## 1. Core idea

A word puzzle on a single screen. A grid of letter tiles sits in front of you; you click tiles that touch each other in a chain to spell an English word of three or more letters, then submit it. The used tiles vanish, tiles above fall down and new ones drop in. Longer words and rare letters score more, and long words earn special gem tiles that pay extra when used. Red burning tiles creep down their column and end the game if one reaches the bottom, so you must use them up. Cannot be removed: chain-by-adjacency spelling, falling refill, gem rewards for long words, and the burning-tile pressure.

## 2. Mechanics

| # | Mechanic | How it works |
|---|---|---|
| 1 | Letter grid (new mechanic) | A board of letter tiles; size about 7 x 7 (memory). |
| 2 | Chain by adjacency (new mechanic) | Each next tile must touch the last chosen one (includes diagonals, memory). |
| 3 | Minimum length (new mechanic) | Words need at least three letters (search summary). |
| 4 | Word check (new mechanic) | The chain is looked up in a dictionary on submit; invalid words are rejected, no penalty (memory). |
| 5 | Tile reuse rule (new mechanic) | A tile can be picked once per word (memory). |
| 6 | Qu tile (new mechanic) | The rare Q appears as a "Qu" two-letter tile (search summary). |
| 7 | Letter values (score) | Rarer letters count more (search summary). |
| 8 | Word length scoring (score) | Longer words score disproportionately more (Wikipedia). |
| 9 | Falling refill (match three refill) | Cleared tiles leave gaps; tiles above fall, new letters enter at the top (memory). |
| 10 | Letter frequency (new mechanic) | New tiles drawn with English letter frequency so words are possible (memory). |
| 11 | Gem tiles (power up) | Words of 5, 6, 7, 8 letters (green, gold, sapphire, diamond) hand out a gem tile later (search summary, from the mobile version; Deluxe may differ). |
| 12 | Gem bonus (score) | Using a gem tile in a word adds extra score; higher gems more (Wikipedia). |
| 13 | Burning tiles (new mechanic) | Red tiles appear and move down their column (Wikipedia). |
| 14 | Burning reaching the bottom (game over) | The game ends in Classic if the tile is not used on that turn; in Action there are ten seconds (Wikipedia). |
| 15 | Burn resistance (new mechanic) | A green tile takes two turns to burn through, a gold tile three (Wikipedia). |
| 16 | Difficulty ramp | Red tiles appear more often as levels rise (Wikipedia). |
| 17 | Bonus words (new mechanic) | Extra bonus words found in one game give rising bonus values (Wikipedia). |
| 18 | Scramble button (new mechanic) | The mascot, when clicked, shuffles the tiles but then sends a rush of red tiles (Wikipedia). |
| 19 | Classic mode (turn based) | Untimed; turn-based (Wikipedia). |
| 20 | Action mode (time limit) | Time-limited, with random burning tiles (Wikipedia). |
| 21 | Category books (collectibles) | In some versions, the first word in a category unlocks a book listing its words for bonus (Wikipedia). |
| 22 | Hall of Fame | A separate high-score table per mode (search summary). |
| 23 | Score display | Running score and best word (memory). |
| 24 | Sound (new mechanic) | Click, word success, burn warning, game over (memory). |
| 25 | Level progress shelf (new mechanic) | Each accepted word fills a progress display (books on a shelf); full means the next level, with more burning tiles (search summary of a clone guide; the words needed per level are not confirmed, memory). |

## 3. Themes and features

- A cozy library look with a worm mascot (memory).
- Two modes: untimed Classic and timed Action.
- Short sessions, replayed for high score.

## 4. Level layout and count

One screen, one board, no levels as places. Difficulty rises with a level counter (memory) that raises burning-tile frequency. A session ends only by a burning tile reaching the bottom. Run length: 5 to 20 minutes (memory). Two modes, one board size. No copy of any specific board is needed: boards are random.

**Units in play order** (the original's own units; sources in section 10):

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Classic, level 1 (one board screen, no place) | about 7 x 7 tiles (memory); words until the shelf fills | about 3-5 minutes (memory) | the core: chain spelling, word check, falling refill, letter values, length scoring, first gems from long words, the scramble button |
| 2 | Classic, levels 2-4 (same board) | one shelf each | about 3-6 minutes each (memory) | bonus word goals for extra points (a clone guide says from level 2), burning tiles appear and creep down |
| 3 | Classic, level 5 and on (same board) | one shelf each, endless | about 5 minutes each (memory) | burning tiles come more often each level; gems that resist burning matter (green 2 turns, gold 3) |
| 4 | Action mode (same board, a second mode) | endless | about 5-15 minutes a game (memory) | a clock: burning tiles arrive on time, ten seconds to use one at the bottom |

The game has no places: rows are its level counter and its second mode, in the order a player meets them. A game ends only when a burning tile reaches the bottom.

**Unit 1 for our build**: unit 1, Classic level 1 on one board screen (no kind of place), about 7 x 7 tiles, about 3-5 minutes.

## 5. Everything with AI

There are no enemies or other players. The only active things:

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Burning tile | Falls one cell per turn (Classic) or on the clock; ends the game at the bottom (Wikipedia) | Plain red tile, new art: an ember tile |
| A2 | Gem tile | Passive, slows burning by 2-3 turns (Wikipedia) | Colour-named stone tiles (`gem` pickup look) |
| A3 | Mascot | Clickable shuffle button (Wikipedia) | A different small animal (`snow_slider`) |

## 6. Goals and achievements

- **Goal**: the highest score, kept in a table per mode.
- **Win**: none as such; a game is "won" by beating the best score in the table.
- **Lose**: a burning tile reaches the bottom unused.

**Unit 1 must-complete** (each one a check can tell is done):
- Submit a valid chained word of three or more letters.
- Have an invalid chain rejected with no tiles spent.
- Spell a word of five or more letters and receive a gem tile.
- Use the scramble button once.
- Fill the level 1 progress shelf so the level counter reads 2.

Achievement kinds: first word; a five-letter word; a six; a seven; an eight-letter word; first gem used; each gem kind used; a Qu word; a word of ten points per tile; survive ten burning tiles; clear a burning tile with a gem; use the shuffle and survive; a bonus word streak; score 1000 in Classic; score in Action; ten words in a row without a miss; a category book; the Hall of Fame entry.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title "Bookworm", the worm mascot and its look | New name and a different mascot (new model) |
| Tile art, library background, music | Our tile textures and music loops |
| The dictionary list | A free word list we ship (a public-domain list) |
| The category-book lists | Not copied; our own word groups |
| Gem names and colours | Our own stone names and colours |

Not-allowed list: the mascot design, the exact tile art, the exact letter-value table if it turns out to match.

## 8. Match against what we already have

Base: neither base fits. The game is a cursor-only puzzle; WHAT_WE_HAVE says cursor play exists only in the sandbox screens and that puzzle games score low everywhere.

Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Letter grid | `grid_board_puzzle` screen board (flat square cells) | 50 | Letter cells and mouse picking are new. |
| 2 Chain by adjacency | None | 0 | Write. |
| 3 Minimum length | None | 0 | Rule. |
| 4 Word check | None | 0 | Dictionary file and lookup. |
| 5 Tile reuse rule | None | 0 | Rule. |
| 6 Qu tile | None | 0 | Data. |
| 7 Letter values | None | 0 | Data table. |
| 8 Length scoring | None | 0 | Function. |
| 9 Falling refill | `grid_board_puzzle` `match` mode: gravity and seeded refill | 60 | Refill letters by frequency instead of colours. |
| 10 Letter frequency | None | 0 | Data. |
| 11 Gem tiles | None | 0 | |
| 12 Gem bonus | None | 0 | |
| 13 Burning tiles | None | 0 | |
| 14 Burn reaching bottom | None | 0 | |
| 15 Burn resistance | None | 0 | |
| 16 Difficulty ramp | None | 0 | |
| 17 Bonus words | None | 0 | |
| 18 Scramble | None | 0 | |
| 19 Classic mode | Real time only | 10 | Turn-based loop. |
| 20 Action mode | `time-limit` count-down (done) | 40 | A per-tile clock is new. |
| 21 Category books | None | 0 | |
| 22 Hall of Fame | `high-score-stats`: best-first table in `high_scores.json` | 80 | One table per mode. |
| 23 Score display | `score-counter` SCORE counter | 80 | Fits as is. |
| 24 Sound | 54 sound ids (coin, door, game_over) | 70 | Reuse. |
| 25 Level progress shelf | screen-mode ui vars and counters | 20 | A word-length meter and level counter are new. |

AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Burning tile | None | 0 | Board rule. |
| A2 Gem tile | None | 0 | Board rule. |
| A3 Mascot | `snow_slider` model | 60 | Button graphic. |

Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Single-screen board | `grid_board_puzzle` board screen | 50 | |
| F2 Two modes | Menu NEW GAME | 15 | |
| F3 Auto-player | Bots know nothing of puzzles | 0 | Needs a word-finding solver. |
| F4 TV picture size 276 x 191 | Draw size | 60 | Tiles must read at that size. |
| F5 Units in play order: Classic level 1, levels 2-4, level 5 on, Action mode | screen mode, `difficulty` | 20 | A level counter that raises the burning-tile rate (lifted with 16, 25). |

Counts: 25 mechanics + 3 AI + 5 features = 33 rows. At 80 or more: 22, 23 = 2 of 33 (6%). (Rescored 30 Nov 2026 from WHAT_WE_HAVE: the board base, high-score table and score counter exist now.)

## 9. To build (everything under 80)

Code
1. Word-board game base: grid, chain by touch, dictionary, submit, score, falling refill (lifts 1-10, 23, F1).
2. Burning tiles and gems: spread rules, turn and timer variants, the level shelf (lifts 11-18, 20, 25, A1, A2, F5).
3. Mouse-click play on the TV picture and a cursor (lifts 2, 5, 19).
4. Solver bot that searches the grid for words (lifts F3).
5. One high-score table per mode (22 is done; lifts F2).

Model / art
- Tile textures (letters, ember, gems), board frame, mascot (new model). picture wanted: the board with tiles and a red tile.

## 10. Not verified

- Looked up: Wikipedia (modes, burning tiles, ten seconds, green and gold burn turns, scramble, books, bonus words), search summaries (three-letter minimum, Qu, gems by word length from the mobile version, Hall of Fame).
- From memory: grid size, adjacency including diagonals, letter values, scoring formula, dictionary behaviour, sounds, run length, theme.
- Sites that refused: oocities page reset the connection; no further tries.
- Nothing read in our code.
- Page text addressing the reader: none seen.
- Deepen pass 30 Nov 2026: web-search summaries (Wikipedia, a clone's guide): red tiles more frequent each level, bonus word goals from level 2 (clone guide), the shelf as level progress. Still memory: grid size 7 x 7, words per level, every minutes figure in the units table. Rescored rows 1, 9, 20, 22, 23, F1 from WHAT_WE_HAVE.
