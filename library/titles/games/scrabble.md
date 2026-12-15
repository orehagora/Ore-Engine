# Breakdown: Scrabble (as a computer game; 1948 board game, single player against AI opponents)

Facts came from the Wikipedia articles "Scrabble" (rules, board, scoring, computer players) and "Scrabble letter distributions"
(English tile counts and values). The later
part of the Scrabble article (variants, history after the rules) was not read. Numbers marked "(memory)" could not be
confirmed. Our side comes from `library/titles/WHAT_WE_HAVE.md` only. Edition: the standard English 15 x 15 game.

The board game's name, board layout (which squares carry which bonus) and tile values must be redesigned for our copy
(section 7). The mechanics below describe the original so our replacement keeps the same kind of rules with different
numbers and picture.

## 1. Core idea

Two to four players take turns laying lettered tiles on a square grid to form words that read left to right or top to
bottom, each new word linking to the ones already down, and score for the letters in the words they make, with bonus
squares multiplying letters or whole words. Each player keeps a small rack of tiles drawn from a bag, so every turn is a
search: which of my seven letters can make a good word in a place that touches the board, and what does it open for the
next player? Remove the rack-and-bag, the crossing-words rule or the bonus squares and it stops being this game. As a
computer game the human sits against one to three AI players that must find words in a dictionary.

## 2. Mechanics

### Equipment and layout
- **Board**: 15 x 15 grid, 225 squares (Wikipedia).
- **Bonus squares**: 8 triple-word, 17 double-word (the centre star counts as one of these 17), 12 triple-letter, 24 double-letter (Wikipedia). The positions are the board's trademark layout and are not copied (section 7).
- **Tile bag**: 100 tiles, of which 98 carry a letter with a value 1-10 and 2 are blanks worth 0 (Wikipedia).
- **Letter counts**: the English set has 12 E, 9 A, 9 I, 8 O, 6 each of N, R, T, 4 each of L, S, U, D, 3 G, 2 each of B, C, M, P, F, H, V, W, Y, and 1 each of K, J, X, Q, Z (Wikipedia, distribution article). Our own counts must differ (section 7).
- **Values by group**: 68 tiles worth 1, 7 worth 2, 8 worth 3, 10 worth 4, 1 worth 5, 2 worth 8, 2 worth 10, 2 worth 0; total face value 187 (Wikipedia). Our own values must differ.
- **Rack**: each player holds 7 tiles hidden from the others (Wikipedia).

### Turn and placing
- **Players**: 2 to 4 at home; tournaments use 2 (Wikipedia).
- **First player**: each player draws a tile; the nearest to A goes first, with a blank beating an A (Wikipedia, 1976 rule change).
- **First play**: at least two tiles, one covering the centre star (Wikipedia).
- **Later plays**: new tiles must lie in one row or one column, with no gaps in the line formed, and must touch at least one tile already on the board (Wikipedia; touching rule from memory of the box rules).
- **Cross words**: every new tile may also form a word in the other direction; all new words made in a turn are scored (memory, standard rule).
- **Valid words**: only words in the chosen dictionary count; two-letter words are allowed (Wikipedia: word length 2 to 15 letters).
- **Blank tile**: stands for any letter chosen when played, scores 0 (Wikipedia; choice rule memory).
- **Draw back**: after a play the player draws tiles up to 7 from the bag (memory).
- **Pass**: a player may pass the turn (memory).
- **Exchange**: a player may swap tiles for new ones only if 7 or more tiles remain in the bag (Wikipedia); the turn scores 0.

### Scoring
- **Letter score**: sum of tile values in each word (Wikipedia).
- **Letter premiums**: double letter doubles that tile, triple letter triples it, applied before word premiums (Wikipedia).
- **Word premiums**: double word doubles, triple word triples; two word premiums in one word multiply: 4x with two doubles, 9x with two triples (Wikipedia).
- **Premiums count once**: a bonus square only counts on the turn a tile is first placed on it (memory, standard rule).
- **Bingo bonus**: playing all 7 tiles in one turn adds 50 points (Wikipedia).
- **Blank scoring**: a blank on a premium square still multiplies the word but adds 0 for itself (memory).
- **Running score**: a table of scores, one column per player (memory).

### Challenges
- **Challenge**: a player may challenge a play they think is not a word; a successful challenge removes the play and the player loses the turn (Wikipedia).
- **Penalty variants**: free (no penalty), single, modified single (5 points, 10 in some countries), double challenge where a failed challenger loses the next turn (Wikipedia).
- **Computer version**: usually checks every word against the dictionary and rejects an invalid play with a message, so challenge is optional (memory).

### End of game
- **Bag empty and a rack empty**: the game ends when one player has used all tiles after the bag is empty (memory).
- **Scoreless turns**: the game also ends after at least 6 consecutive scoreless turns (Wikipedia).
- **Final adjustment**: each player loses the face value of tiles left; a player who plays out gains the sum of the others' leftover tiles (Wikipedia); the tournament form gives the player who goes out double that sum and leaves the opponent's score alone (Wikipedia).
- **Winner**: highest total.

### Tournament and clock
- **Game clock**: tournament games last 50 to 60 minutes; overtime is penalised 10 points per minute; more than 10 minutes over ends the game (Wikipedia). A computer game may use an optional clock (memory).

### Computer-specific
- **Dictionary choice**: official word lists in two main families; versions released every few years (Wikipedia names NWL2023 and CSW24).
- **Hint and word-check tools**: lookups of valid words and a "show best move" hint are common in software (memory).
- **Opponent levels**: software offers weaker and stronger computer players (memory).
- **Saving**: a game in progress can be saved and resumed (memory).

## 3. Themes and features

- Plain tabletop look: wooden tiles, a green or cream board, a rack. Our version: a different look (section 7).
- Modes: vs 1 to 3 computer players; optional timer; optional hints (memory).
- Difficulty by opponent strength: how large a dictionary the AI knows and how well it picks moves.
- No story, no levels; replay value from the random draw.
- Tone: quiet, thinky, short rounds. Typical game 15-30 turns each (memory).

## 4. Level layout and count

- Layout style: one fixed single-screen board; no levels. The board is a square grid with premium squares laid out in a symmetrical pattern that repeats by rotating four ways (Wikipedia gives counts; the symmetry is from memory of the board).
- Counts: 1 board of 225 squares; 1 bag of 100 tiles; 1 rack of 7 per player.
- Run length: 50-60 minutes in tournament; a casual game 30-90 minutes (Wikipedia for tournament, memory for casual).
- Progression: one game after another; no gating.
- Never copied: the exact premium square map and the exact point values. Our board uses a different size and a different bonus map generated by rule (section 7).

## 5. Everything with AI

The human plays against computer players. Wikipedia names two strong programs (a "5-ply or deeper simulation"
program, a program built by Brian Sheppard, and an open-source engine); the rules below describe how a bot must
play. Health classes do not apply.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Computer opponent, easy | Chooses randomly among legal plays that score under a low cap; sometimes passes; ignores bonus squares; dictionary of common words only | **Tablemate: Moss** [`h_adventurer`]: a calm adventurer-body who sits across the table and makes simple plays |
| A2 | Computer opponent, medium | Lists all legal plays; picks a high scorer from the top 5 at random; knows full dictionary; ignores what it leaves open | **Tablemate: Quill** [`h_explorer`]: older explorer-body who plays decent words |
| A3 | Computer opponent, hard | Picks the highest-scoring play plus a rack-leave value (keeps good letter mixes, dumps duplicates or bad letters); avoids opening a big bonus square for the next player when it can | **Tablemate: Ledger** [`h_agent`]: slim agent-body who counts letters |
| A4 | Computer opponent, expert (strong engine) | Simulates ahead several plies with sampled opponent racks; exhaustively solves the end when 0 or 1 tiles remain in the bag; recalls what tiles are unseen | **Tablemate: Orrery** [`h_mage`]: mage-body who plans ahead (new model not needed) |
| A5 | Exchange-or-pass decision | Chooses to exchange when the best play scores less than a threshold and 7+ tiles remain in the bag; passes when exchanging is not allowed | covered by the above |
| A6 | Challenge decision (if challenge is on) | Challenges a human play with a probability depending on how obscure the word is (memory) | covered by the above |
| A7 | Move generation | Finds every anchored placement across and down, checks cross words, scores each | the same bot logic |
| A8 | Opponent timing | Takes 1-5 seconds per move, longer for hard levels, so it feels like a person | the same |
| A9 | Tile-tracking | Hard and expert levels count which tiles have been played and infer the bag plus the human's rack | covered |
| A10 | Endgame solving | With the bag empty the bot sees the human rack by inference and solves the last plays exactly | covered |

No creatures, no bosses, no merchants. Other players in a 3 to 4 player game are all bots with the above levels;
they take turns clockwise.

## 6. Goals and achievements

- Win by having the higher score when the game ends. Lose by the lower score. Draw on a tie.
- Achievements in our own words:
  1. Play your first word.
  2. Score 30 or more in one turn.
  3. Score 50 or more in one turn.
  4. Use all seven tiles in one turn.
  5. Use a blank tile.
  6. Make two words in one turn.
  7. Make three words in one turn.
  8. Reach a word-premium square.
  9. Hit two word premiums with one play.
  10. Win your first game.
  11. Win against the hard player.
  12. Win against the expert player.
  13. Win by 100 points or more.
  14. Win with a play on the last turn.
  15. Exchange tiles and still win.
  16. Play a word of 8 letters or more.
  17. Win while holding the lowest-value tiles at the end.
  18. Win a three-player game.
  19. Win a four-player game.
  20. Win without passing.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The name "Scrabble" | "Lexicon Table" as the typed title; the record prompt |
| The 15 x 15 grid with the exact premium-square map | A 13 x 13 board whose bonus squares come from a rule: ring bands plus a centre cross, generated in `game` record data; counts differ from the original |
| Tile values 1-10 and the letter counts (the original distribution) | A new value table: value from rarity (log of frequency, rounded) with new counts summing to 90 tiles, 2 wilds; ours in `game/` data |
| 7-tile rack | 6-tile rack |
| 50-point bingo | A different bonus (30) when all rack tiles are placed |
| Tile look (cream tile, black letter) and board look | PS1 wooden tiles with notches, a slate board, new fonts |
| Official word list names | Our own public-domain word list, chosen later; not a branded dictionary |
| Challenge penalty names | Our own wording |

Not-allowed list for a builder: the exact original premium map, the original tile values, the name "Scrabble",
the box colours and logo, the official dictionary names, any text copied from the rule sheet.

## 8. Match against what we already have

Base: neither base fits. A word-grid game needs a cursor, drawn 2D board, text and a turn loop: the sandbox screens
(mouse-driven cursor stack, drawn rectangles, text) and the walking-sim single label are the nearest.

### Mechanics
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Board grid of squares | 2D rectangles, rounded panels (`hud.cpp`) | 30 | Draw 169 cells in a panel |
| M2 Bonus squares | none | 0 | Colour table drawn per cell |
| M3 Bag of tiles | inventory stacks | 20 | New bag with draw |
| M4 Letter counts and values | none | 0 | New data table |
| M5 Rack of tiles | hotbar | 35 | Drag tiles from a row |
| M6 First-player draw | none | 0 | New |
| M7 First-play centre rule | none | 0 | New |
| M8 Line and touching rule | none | 0 | New |
| M9 Cross words | none | 0 | New |
| M10 Dictionary check | none | 0 | New |
| M11 Blank tile | none | 0 | New |
| M12 Draw back | none | 0 | New |
| M13 Pass | pause menu buttons | 25 | New button |
| M14 Exchange | none | 0 | New |
| M15 Scoring sums | none | 0 | New |
| M16 Letter premium | none | 0 | New |
| M17 Word premium and stacking | none | 0 | New |
| M18 Bonus for all-rack play | none | 0 | New |
| M19 Challenge | none | 0 | New |
| M20 End conditions | LEVEL CLEAR label | 15 | New |
| M21 Leftover tile adjustment | none | 0 | New |
| M22 Clock and overtime | none (no timer) | 0 | New |
| M23 Hints / show best move | none | 0 | New, uses the bot |
| M24 Mouse cursor play | sandbox screens | 55 | Drag tile to cell |
| M25 Save and continue | sandbox save | 35 | New record for board |
| M26 Text and fonts | `hud.cpp` text | 60 | Tile letters need big fonts |
| M27 Turn loop (turn-based) | none (real time) | 5 | New turn state |

### AI things
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Easy bot | none | 0 | New |
| A2 Medium bot | none | 0 | New |
| A3 Hard bot (rack leave) | none | 0 | New |
| A4 Expert bot (simulation) | none | 0 | New |
| A5 Exchange decision | none | 0 | New |
| A6 Challenge decision | none | 0 | New |
| A7 Move generator | `_point_path` A* only | 5 | New anchor-based generator over a word trie |
| A8 Human-like timing | none | 0 | New |
| A9 Tile tracking | none | 0 | New |
| A10 Endgame solver | none | 0 | New |
| Opponent bodies | `h_*` actor bodies | 70 | Sit them across the table; idle clips only |

### Features and layout
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 One fixed board screen | menu screen drawing | 40 | Layer drawn in 2D |
| F2 2 to 4 players | none | 0 | New |
| F3 Menu | main menu | 70 | Add player count |
| F4 Achievements | `achievements.cpp` lists | 50 | New counters (score, bingo) |
| F5 Auto-player (bot plays human) | sandbox bot | 10 | Reuse the AI bot on the human seat |
| F6 Sounds | `sounds.json` (ui, pickup, coin) | 70 | Reuse |
| F7 Streamer reactions | events list | 60 | Add events (word, bingo, win) |

Counts: 27 mechanics + 11 AI + 7 features = 45 rows; at 80 or more: 0 of 45 (0%).

## 9. To build (everything under 80)

### Code
1. **Turn-based word-grid game mode** (state machine, bag, rack, board, scoring, end rules): M2-M22, F2.
2. **Dictionary and move generator** (word list, trie, anchor squares, cross checks): M10, A7.
3. **Bot players at four strengths** (rack leave, simulation, tile tracking, endgame): A1-A10.
4. **Drag-and-drop mouse play and board drawing**: M1, M5, M24.
5. **Hint and timer extras**: M22, M23.

### Model / art
1. Tile and board textures (wood grain, slate, brass corners).
2. Letter sprites for the tile faces (big bitmap alphabet).
3. A table prop and four seated opponent bodies.

picture wanted: a mockup of the board, rack, score list and opponent portraits at 276 x 191.

## 10. Not verified

- **Looked up**: Wikipedia Scrabble (board size, premium counts 8/17/12/24, 100 tiles, 7 rack, bingo 50, 6 scoreless turns, exchange needs 7 in bag, tournament length and overtime, challenge variants, computer players); Wikipedia letter distributions (English counts and values).
- **From memory**: the draw-back rule, the passing rule, blank-choice rule, the "touch the board" rule, bonus squares count once, the end condition when a rack empties, the exact symmetry of the board, whether computer versions force challenges, dictionary names in current use, typical hint tools, bot timing.
- **Our project**: WHAT_WE_HAVE only.
- Unsure: whether the 2D text drawing at 276 x 191 can show a 13 x 13 grid of readable letters.
