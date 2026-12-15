# Breakdown: Wordle (2021 original, daily five-letter word guess, single player)

Facts from Wikipedia (article text: grid, word list size, hard mode, daily rule, share format, history) and a web-search summary of word-list write-ups (answer list 2,315 and guess list 12,972 for the original release). Our side from `library/titles/WHAT_WE_HAVE.md`.
Edition: the game as released in October 2021 and as it stands after the 2022 newspaper takeover (answer list trimmed to 2,309; account stats added). Clones with four-letter, six-letter or multi-board rules are NOT in this breakdown.

## 1. Core idea

One secret five-letter word. You get six guesses. After each guess every letter tile turns green (right letter, right place), yellow (letter is in the word, wrong place) or grey (not in the word, or no more copies of it). You use the colours to narrow the word down. There is one puzzle per day, the same for everybody, so the game is short, shared and finished for the day. Cannot be removed: six rows by five columns, three-colour feedback with the duplicate-letter rule, a guess must be a real word, one secret per day, and the spoiler-free result grid for sharing.

## 2. Mechanics

**Camera and view**
- **Flat board (single screen)**: a 5 x 6 grid of tiles centred on screen, an on-screen keyboard below it; no camera, no 3D.

**Movement**
- **None (no avatar)**: no avatar. Input is letter keys, Backspace and Enter.

**Combat**
- None.

**Rules of a guess**
- **Typing (word game)**: letters fill the current row left to right; Backspace deletes; Enter submits only when the row has five letters.
- **Valid word check (word guess)**: a submitted guess must be in the allowed-guess list (12,972 words in the original: 2,315 answers plus 10,657 other words; per a word-list write-up, so partly memory for the split) or the row shakes and nothing is spent.
- **Feedback colours (word guess)**: green, yellow, grey per tile, revealed one tile after another.
- **Duplicate letters (word guess)**: a letter gets green or yellow only as many times as it occurs in the answer; extra copies are grey. Greens are counted first.
- **Keyboard colours (word game)**: each key on the on-screen keyboard shows the best colour its letter has had so far.
- **Six guesses (word guess)**: the 6th wrong guess ends the day as a loss and shows the answer.

**World rules**
- **One puzzle a day (new mechanic)**: the answer is picked from a curated answer list, one per calendar day, the same for everyone (the exact reset hour is not stated on the page used; memory: local midnight).
- **Answer list (word game)**: 2,309 words after the 2022 trim (Wikipedia); 2,315 at launch (write-up). Obscure words are left out of the answer list but are allowed as guesses.
- **Hard mode** (a toggle): every later guess must reuse each green letter in place and each yellow letter somewhere.
- **High-contrast and dark themes (accessibility options)**: colour-blind palette (orange and blue) and a dark look (Wikipedia).

**Survival and time**
- No clock. The only time rule is the daily reset.

**Saving and UI**
- **Stats**: games played, win percentage, current and best streak, and a bar chart of how many guesses wins took (1-6). Streak breaks on a missed day or a loss (the missed-day rule is memory).
- **Share result (new mechanic)**: a text block of coloured squares, one row per guess, with the puzzle number and score like "4/6"; it never shows letters.
- **Saving (save and load)**: the board in progress and the stats survive closing the game.

## 3. Themes and features

- **Tone**: calm, tidy, newspaper-quiet; black-and-white page with three tile colours.
- **Mode**: single player, once a day, the same puzzle for the world; played in a few minutes.
- **Features**: hard mode, colour-blind palette, dark theme, stats, share grid.
- **No levels, no story, no characters.**

## 4. Level layout and count

- **One screen, one board**: 6 rows x 5 columns, plus a 3-row on-screen keyboard (10, 9, 7 keys, memory).
- **Count**: one puzzle per day; the answer list holds 2,309 (Wikipedia) so about six years of days before it runs out (arithmetic).
- **Progression**: none; only a streak.
- **Run length**: 1-6 guesses, usually under five minutes.
- **Our plan**: one board screen; the "daily" is a date number picked into a word list of our own.

**Units in play order** (the original's own units; sources in section 10):

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Daily puzzle, normal rules (one board screen, no place) | 6 rows x 5 tiles; about 4 guesses on average | about 3-10 minutes (survey: most players under 10 minutes) | the whole rule set: typing, word check, three colours, duplicate rule, keyboard colours, six-guess loss |
| 2 | Daily puzzle with hard mode on (same screen) | same board; about 4.2 guesses on average | about 5-10 minutes (memory) | the hard-mode referee: known greens and yellows must be reused |
| 3 | Later days, the streak run (same screen) | one board a day | about 3-10 minutes a day | stats, current and best streak, the guess-count chart, the share grid |

The game has no levels: the rows are its modes and the daily run, in the order a player meets them.

**Unit 1 for our build**: unit 1, the daily puzzle with normal rules on one board screen (no kind of place), 6 x 5 tiles, about 3-10 minutes.

## 5. Everything with AI

There are no creatures, allies or other players. The only automated things:

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| W1 | Daily word picker | Takes the day number, returns one answer from the answer list; same for everyone; never repeats before the list is used up. | A date-to-index function over our own word list (data); no model. |
| W2 | Guess checker | Rejects a row that is not in the allowed list (row shakes, no guess spent); otherwise scores it. | A lookup in our allowed-guess list; shake animation on the row. |
| W3 | Colour scorer | Two passes: greens first, then yellows limited by the answer's remaining copies; the rest grey. | A small pure function with a self-check against the duplicate-letter cases. |
| W4 | Hard-mode referee | Rejects a guess that drops a known green place or a known yellow letter, with a message. | A check run before W2 when the toggle is on. |
| W5 | (not in the original) a player stand-in | The original has none. For the stream our auto-player needs one: keeps the set of words still possible after each colour result and picks a likely one; guess 1 from a fixed opener. | A solver bot in the auto-player: filter the list by the colour constraints, pick the word whose letters are most common among the remainder. |

## 6. Goals and achievements

**Goal**: find the word in six guesses or fewer, once a day. **Lose**: six rows used without the answer. Hard mode adds no extra reward but a constraint.
- **Win**: a submitted row is all five letters right (all tiles in the "right place" colour).

**Unit 1 must-complete** (each one a check can tell is done):
- Type five letters and submit a row that passes the word check.
- See every tile of that row scored as right place, wrong place or absent.
- Have a row rejected for an unknown word with no guess spent.
- Solve the puzzle within six rows, or use all six and see the answer shown.
- The stats count one more game played.

**Achievement kinds (our words)**:
1. Solve a puzzle on the first guess.
2. Solve in two guesses.
3. Solve in three guesses.
4. Solve on the sixth and last guess.
5. Keep a streak of 3 days.
6. Keep a streak of 7 days.
7. Keep a streak of 30 days.
8. Keep a streak of 100 days.
9. Win a puzzle in hard mode.
10. Win ten puzzles in hard mode.
11. Win a puzzle whose answer holds a repeated letter.
12. Finish a puzzle with no grey tile on the first row (all yellow or green).
13. Lose a puzzle (everyone has one).
14. Play 10 puzzles.
15. Play 100 puzzles.
16. Win with a first guess that was all grey.
17. Win after using a letter that turned out grey three times in one puzzle.
18. Share a result.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The name "Wordle", its pun and logo, the title and the newspaper branding | Our own title in the record (e.g. "Five Tiles") |
| The exact green, yellow and grey tile look and the flip animation | Our own palette and a different reveal (slide or stamp), colour-blind option kept |
| The actual answer list and the allowed-guess list | A word list of our own, built from a public-domain dictionary and checked by us; common five-letter words only |
| The share format with coloured squares and the "Wordle 123 4/6" header | Our own header text and our own mark glyphs |
| The puzzle numbering and the date of day 1 | Our own day 0 |
| Real brand and real person names (the creator, the newspaper) | Not shown |
| Music and sounds | Our own from `assets/sounds` (`ui`, `hit light`, `level_clear`, `game_over`) |

Not-allowed list for the building agent: no copied word list, no "Wordle" or newspaper names, no copied tile colours and flip animation, no copied share header.

## 8. Match against what we already have

**Read first**: neither base fits. The walking sim and block sandbox are real-time 3D worlds. What exists that this game could use is the 2D HUD layer (`hud.cpp`: filled rectangles, rounded panels, FreeType text, 8 x 8 marks), the menu, loading screen, achievements data, JSON saving under `user://`, the PS1 picture size (276 x 191) and sound. There is no text-entry widget, no word list, no turn-based game loop outside the sandbox screens.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Flat board view | `grid_board_puzzle` screen board (`game/board.cpp`, flat square cells) | 80 | Draw a 5 x 6 grid of rounded panels with letters; a 276 x 191 picture is small, so tiles about 20 px |
| M2 Letter keys, Backspace, Enter | keyboard input only as actions (WASD, Enter) | 35 | Read raw key presses per letter; no rebinding needed |
| M3 Valid word check | `grid_board_puzzle` `word` mode: guesses from the record's `words` | 80 | Our own allowed-guess list as record data |
| M4 Three-colour feedback | `word` mode hit / present / miss | 90 | Our own palette |
| M5 Duplicate-letter rule | `word` mode ("duplicate letters right") | 90 | Fits as is |
| M6 On-screen keyboard with best colour | HUD rectangles and text | 45 | Draw three key rows; track best colour per letter |
| M7 Six guesses and loss | `word` mode `tries` | 90 | `tries` 6; reveal the answer on loss |
| M8 One puzzle a day | `worldgen.cpp` seeds from a record | 25 | Seed from the calendar date instead of a record seed |
| M9 Answer and guess lists | record `words` | 80 | Two lists of our own as data |
| M10 Hard mode toggle | pause menu OPTIONS (mouse speed, volume) | 40 | Add one toggle in the pause menu plus the referee check |
| M11 Dark and colour-blind themes | none (OPTIONS exist) | 35 | A second palette selected in OPTIONS |
| M12 Stats and streaks | `achievements.cpp` tallies in `user://achievements.json` | 45 | New small stats file; bar chart drawn with rectangles |
| M13 Share result text | none | 5 | Build the string; no clipboard exists, so show it on screen (or write a file) |
| M14 Save in-progress board | `user://` JSON saving exists in the sandbox only | 40 | Save the guesses of the day to a small file |
| M15 No clock, no pressure | (nothing to do) | 100 | Nothing to build |
| M16 Sound | 54 sound ids | 90 | Pick `ui` for keys, `hit light`/`level_clear`/`game_over` for results |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| W1 Daily word picker | seed in a record (`worldgen.cpp`) | 25 | Date to index |
| W2 Guess checker | `word` mode | 80 | Row shake is new |
| W3 Colour scorer | `word` mode, checked in `board_checks.cpp` | 90 | Fits as is |
| W4 Hard-mode referee | none | 5 | Constraint check |
| W5 Solver bot | `word` mode auto-player: "a word that fits every clue" | 90 | Fits as is |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| L1 Single board screen | main menu and HUD label screens | 50 | A fixed screen with its own draw |
| L2 Keyboard rows | none | 40 | See M6 |
| L3 Answer list size (about 2,300) | none | 0 | Data work |
| L4 Daily progression and streak | `levels.json` (level reached only) | 35 | Date-keyed state |
| L5 Run length 1-6 guesses | (a record's play time is free) | 90 | Fits as is |
| F1 Title and menu | `game.cpp _menu` with NEW GAME / CONTINUE | 80 | Title and CONTINUE exist; NEW GAME means "today's board" |
| F2 Loading screen | `_loading_screen` | 90 | Fits as is |
| F3 Achievements | `achievements.cpp` + `genres.json` lists | 60 | A new list is data; new counters (streak, first-guess win) need stats in code |
| F4 PS1 television picture | `engine/game/main.cpp` | 90 | Text must be readable at 276 x 191 |
| F5 Stream reactions | `stream.cpp REACTS` (win, died, stuck) | 70 | Map solved/lost to `win` and `died` events |
| L6 Units in play order: normal day, hard-mode day, streak days | `grid_board_puzzle` `word` mode (one board, `tries`) | 40 | Unit 1 runs on the word board; hard mode and the date-keyed streak are new (W4, L4) |

Counts: 5 AI rows + 16 mechanics + 11 features = 32 rows. At 80 or more: M1, M3, M4, M5, M7, M9, M15, M16, W2, W3, W5, F1, F2, F4 = 14 of 32 (44%). (Rescored 30 Nov 2026: WHAT_WE_HAVE now lists the `grid_board_puzzle` base with a `word` mode.)

## 9. To build (everything under 80)

**Code**
1. Text-key input and the on-screen keyboard on the `grid_board_puzzle` word board (lifts M2, M6, L1, L2, L6).
2. Word logic left to write: the hard-mode referee and the row shake; our own lists (about 2,300 answers) are data (lifts W4, L3, L6).
3. Daily puzzle and saving: date seed, in-progress board, stats and streak file (lifts M8, M12, M14, L4, W1).
4. Options: hard-mode and colour-blind toggles (lifts M10, M11).
5. Solver bot in the auto-player: filters the list by colour constraints (lifts W5).
6. Share text and stat counters for achievements (lifts M13, F3).

**Model / art**
- None needed: a 2D game. Tile colours and a title card only.
- picture wanted: a title card for the new name and a tile colour set for dark, light and colour-blind themes.

## 10. Not verified

- Looked up: Wikipedia (Wordle article: grid, 2,309 answers, hard mode, daily rule, share format, creator, 2022 changes, themes); web-search summaries of word-list write-ups (2,315 answers, 12,972 guess words, 10,657 extra). 5 numbers looked up.
- Still from memory: the reset hour (local midnight), the keyboard row lengths (10, 9, 7), the missed-day streak break, the difference between 2,315 at launch and 2,309 after the trim as the cause of the figure. 4 numbers.
- Our side: WHAT_WE_HAVE only; the HUD's ability to draw a 5 x 6 panel grid and read raw letter keys was not checked in `hud.cpp`.
- Doubt for the owner: no base fits (neither real-time base); this is a new small 2D mode, not an adaptation.
- Deepen pass 30 Nov 2026: web-search summaries of player surveys and solver papers (average about 4 guesses, about 4.2 in hard mode, most players solve in under 10 minutes). Still from memory: hard-mode minutes (5-10). Rescored section 8 rows against WHAT_WE_HAVE's `grid_board_puzzle` `word` mode; whether that mode takes typed letters was not checked.
