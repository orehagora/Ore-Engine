# Breakdown: Candy Crush Saga (2012, single player, level map, mobile/Facebook form)

Facts looked up on Wikipedia and in web-search summaries of the Candy Crush fan wikis (the wikis themselves refuse reads); the rest is marked "(memory)".
Our side comes from `library/titles/WHAT_WE_HAVE.md`; no project code was opened.

## 1. Core idea

A board of coloured sweets. You swap two neighbours; any line of three or more of one colour pops, sweets above fall, new ones drop in, and chains can go on by themselves. Each level gives a limited number of swaps and a goal. Bigger matches leave special sweets that clear whole lines, blasts or colours. What cannot be removed: the swap-to-match rule, gravity refill with cascades, special sweets from 4+ or L/T matches, a swap limit, and a goal per level with a lives gate.

## 2. Mechanics

### Board and swap
- **Board**: a grid, about 9 x 9 at most (memory); levels cut holes in it, so shapes differ. Cells can be empty, hold a sweet, or hold a blocker.
- **Swap**: pick a sweet and swap with one orthogonal neighbour. The swap only counts if it makes a match of 3+ (otherwise it swaps back and costs nothing, memory). One swap = one move.
- **Match**: a straight row or column of 3+ same colour pops. Six colours in most levels (memory); early levels use fewer.
- **Refill and cascade**: sweets above fall, new ones enter from the top; automatic matches that follow are cascades and score progressively more.
- **Shuffle**: if no swap is possible the board reshuffles (memory).
- **Hint**: after idle time a possible move is shown (memory).

### Special sweets
- **Striped**: made by matching four in a line; clears a whole row or column depending on its stripe direction (memory for direction rule).
- **Wrapped**: made by a T or L match; blasts a square area, then a second smaller blast (memory for second blast).
- **Colour bomb**: made by five in a line; swapped with a colour it clears every sweet of that colour.
- **Combos by swapping two specials**: colour bomb + striped turns that colour into stripes and fires them; colour bomb + wrapped turns that colour into wrapped ones and fires them; two colour bombs clear the whole board (Soda/Jelly wiki figures; the main game varies by version, so treat as from a spin-off).
- **Other specials** (later): lucky sweet, fish-like seekers, coconut wheel (+15 s in timed levels, from a guide) (memory for the rest).

### Level goals
- **Jelly**: tiles under the board must be cleared by a match on them (one or two layers, memory).
- **Bring down ingredients**: move ingredient items to the bottom row of the board.
- **Order**: collect a stated count of sweets, blockers, specials or combinations.
- **Timed**: score or goal under a clock; some pickups add time.
- **Mixed**: two or more of the above combined. A guide lists six level types in total.
- **Score target**: in moves levels, reaching target scores earns 1-3 stars (thresholds are per level; none looked up).

### Blockers
- **Multi-layer frosting**: takes hits from neighbouring matches; first blocker, introduced in level 2.
- **Locks (liquorice lock)**: hold a sweet in place until it is matched.
- **Marmalade**: weak blocker wrapping a sweet; cleared by a neighbouring match.
- **Spreading chocolate**: grows into a neighbouring cell each turn you do not clear any; must be cleared.
- **Swirls, bombs with countdowns, cannons**: exist (memory); not confirmed here.

### Scoring
- **Per sweet**: 40 points per sweet cleared on the fan wiki figure (a plain 3-match = 120); a King forum post lists 60 per sweet in some version. Use 40; tune later.
- **Creating specials**: striped at least 160, wrapped 200, colour bomb 200 on the same wiki.
- **Firing specials**: striped 500 + 40 per sweet cleared; wrapped 1000 + 40 per sweet or blocker layer.
- **Cascade**: each chain step adds more points (exact bonus not found).

### Lives, progress and money
- **Lives**: start with 5; one is lost on failing a level; one regenerates every 30 minutes (wiki) up to 5; more by asking friends or buying.
- **Levels in order**: finish one to open the next; completed levels can be replayed.
- **Episodes**: 15 levels each with a new mechanic; some need friends or a wait to open (3 days after an update).
- **Boosters**: bought or earned aids (extra moves, hammer-like removers, pre-placed specials) (memory).
- **Money**: boosters, extra moves and lives are the main revenue. We drop the paid layer: no spending, no social asking.
- **Count**: 65 levels at launch; the 2,000th released in September 2016 (Wikipedia).

### Saving and UI
- A level map with a path of numbered nodes, stars per node, lives counter at the top, goal banner before play, move counter and score during play, result screen with stars. Progress is saved per account (memory).

## 3. Themes and features

- Bright candy-land tone, cheerful, no story needed beyond a map; each episode has its own scenery.
- Level map as a winding path through themed episodes.
- A lives gate and a star rating; replay of old levels to improve stars.
- Timed and moves-limited variants; special-sweet showpiece levels.
- A dream-world side set with a see-saw colour balance existed and is gone (Wikipedia); not carried.

## 4. Level layout and count

- One screen per level: a board of up to ~9 x 9 with cut-out shapes; fixed starting layout for blockers and sweets, random refill (memory).
- Levels in episodes of 15; launch had 65 levels, thousands by 2016. For us: aim for 4 episodes of 15 = 60 levels, each episode adds one blocker or goal kind.
- Order: plain moves + score first, then jelly, ingredients, then blockers one at a time, then orders, timed, mixed. Gate: previous level cleared and a life in hand.
- A level lasts 1-5 minutes (memory); moves per level about 15-40 (memory).
- Never copied: any real level's layout. Ours are generated shapes (symmetric cut-outs) written as data.

## 5. Everything with AI

Single-player puzzle with no creatures, rivals, allies or merchants. The only automated things are the board's own rules: random refill, the reshuffle and the idle hint.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Random refill of new sweets | Falls from the top, colour random from the level's colour set; avoids making an instant match at level start (memory) | Same rule, our sweet set |
| A2 | Hint finder | After a few seconds idle, flashes a legal swap (memory 5 s) | Same rule |
| A3 | Auto-reshuffle | When no legal swap exists, mixes the board | Same rule |
| A4 | Chocolate spread | Each turn with no chocolate cleared, one chocolate grows into an adjacent cell | Our "gel blob", same rule, new look |

No creatures, so no model reuse needed. Count: 4 rule-things, 0 characters.

## 6. Goals and achievements

Goal: clear every level of every episode with 3 stars. Win a level by meeting its goal inside the moves or time; lose by running out, which costs a life; out of lives ends play until one regenerates.

Achievement kinds:
1. First level cleared.
2. First striped sweet made.
3. First wrapped sweet made.
4. First colour bomb made.
5. Two specials swapped together.
6. A cascade of three or more.
7. A cascade of six or more.
8. Clear a level with moves to spare.
9. Earn three stars on a level.
10. Finish an episode.
11. Finish all episodes.
12. Clear every jelly tile in a level.
13. Bring down every ingredient.
14. Clear a chocolate level without letting it spread past a set size.
15. Clear a timed level.
16. Score 100,000 in one level.
17. Clear ten levels without losing a life.
18. Replay a level to better its stars.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name "Candy Crush Saga", "Saga", "Crush" | A new name; the genre font and title come from the record (`library/prompts.json`) |
| The sweet designs (fruit-drop shapes, lollipop colours), striped and wrapped looks, the colour bomb | Our own sweet set: gem-like jelly tokens in new shapes; specials named "line token", "burst token", "colour orb" |
| Characters, the mascot, the map scenery, episode names, story | New map with our own episode themes (new art, 2D layer) |
| Real levels and episode order | Generated or hand-written layout data, not copies |
| Music and sound | Our own loops; use `sounds.json` ids (coin, powerup, goal, level_clear) |
| Blocker looks: liquorice lock, marmalade, chocolate | "Wax seal", "clear jelly", "gel blob" with the same rules |
| Gold bar, booster names, shop, friend requests, in-app purchases | Not carried over; free boosters earned by play only |

Not-allowed list for a building agent:
- the names "Candy Crush", "Saga", "King"; named blockers, sweets and boosters; any real level layout or episode map;
- the exact sweet art, mascot, music, and the paid/social lives gate wording;
- do not copy any level goal list or score thresholds from a wiki.

## 8. Match against what we already have

Base: neither base fits. Both are 3D worlds; this is a 2D cursor/touch grid game drawn on the 2D layer (`hud.cpp`). WHAT_WE_HAVE says no turn-based or cursor-only game exists outside the sandbox screens, and the sandbox's mouse cursor play (cursor stack in crafting) is the nearest thing.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Board grid with cut-outs | 2D filled rectangles in `hud.cpp` | 20 | Draw cells; grid data new |
| M2 Swap by cursor | sandbox mouse cursor stack (`hud.cpp`, `crafting.cpp click`) | 30 | Click two cells; logic new |
| M3 Match finding (3+, lines) | none | 5 | New code |
| M4 Fall and refill, cascades | sand/gravel falling in `sandbox_world.cpp` | 25 | Same idea on a grid, new code |
| M5 Colours and seeded refill | seeded random in `worldgen.cpp` | 25 | Seeded picker |
| M6 Striped, wrapped, colour bomb creation | none | 0 | Shape detection new |
| M7 Special effects and combos | area attack data (`creatures.cpp area`) is 3D | 10 | New code |
| M8 Move limit | none | 5 | Counter |
| M9 Level goals (jelly, ingredients, order, timed, mixed) | none | 5 | Goal records as data |
| M10 Blockers (frosting, lock, marmalade, chocolate spread) | none | 0 | New cell states |
| M11 Scoring and cascade bonus | stats and tallies (`achievements.cpp`) | 15 | Score counter |
| M12 Stars | none | 5 | Thresholds per level data |
| M13 Lives with regeneration timer | `user://` saves only in sandbox | 15 | Small save, real-time clock |
| M14 Shuffle and hint | none | 5 | New code |
| M15 Boosters | none | 0 | Earned items, new |
| M16 Level-to-level progress | `next` chain, `user://levels.json` (`game.cpp`) | 55 | Chain of records with stars saved |
| M17 Pause | pause menu in both bases | 80 | Works |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Random refill | seeded random | 25 | Part of M4 |
| A2 Hint finder | none | 5 | Scan for legal swaps |
| A3 Auto-reshuffle | none | 5 | Same scan |
| A4 Chocolate-like spread | block spreading rules (water rills, `_flow_step`) | 20 | Cell spread rule on a grid |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Level map screen | main menu only (`game.cpp _menu`), no level select | 15 | New 2D map screen |
| F2 Episodes of levels | `next` chain | 40 | Data records chained |
| F3 Level count (60 levels) | none | 0 | Write the data |
| F4 Result screen with stars | "LEVEL CLEAR" text label | 35 | Extend the label to stars |
| F5 HUD (moves, score, goal) | text label only in walking sim | 30 | Draw counters |
| F6 TV picture fit | 276 x 191 picture | 80 | 9 x 9 cells at 16 px is 144 px, fits |
| F7 Sound and music | 54 sounds, two loops | 65 | Reuse pickups, level_clear |
| F8 Achievements | `achievements.cpp` data lists; new counter kind needs code | 50 | New stats |
| F9 Auto-player | walking-sim bot knows nothing of puzzles | 5 | New bot that tries swaps |
| F10 Sweet art and animations | tinted rectangles, 8 x 8 mark shapes | 20 | Draw shapes/tiles |
| F11 Save of progress and lives | none outside sandbox | 25 | New small file |

Counts: mechanics 17 + AI 4 + features 11 = 32 rows. At 80 or more: 2 of 32 (6%): M17 pause, F6 picture fit.

## 9. To build (everything under 80)

### Code
1. 2D match-grid base (board, swap by cursor, match, fall, refill, cascade, move limit, score): lifts M1-M5, M8, M11, A1, F5 to about 80.
2. Specials and combos: M6, M7.
3. Goals, blockers and stars: M9, M10, M12, A4, F4.
4. Lives, level chain and saves: M13, M16, F2, F11, F3.
5. Hint, shuffle, boosters: M14, M15, A2, A3.
6. Level map screen: F1; achievement counters: F8.
7. Puzzle bot: F9.

### Model / art
- Sweet tokens (six colours), three specials, four blockers, board frame, background, map scenery, result stars: F10.
- picture wanted: a mock of the 276 x 191 screen with a 9 x 9 board, move counter and goal strip, to settle the layout.
- Music: one new original loop.

## 10. Not verified

- Looked up: Wikipedia (rules, 5 lives, 30 minute regeneration, 15-level episodes, 65 launch levels, 2,000th level in 2016, April 2012 launch, level goal kinds); web-search summaries of the Candy Crush wikis for specials, blockers, points (40 per sweet; 160/200/200 for creating specials; 500 / 1000 fire values), six level types, coconut wheel +15 s. The wikis (Fandom) were not opened.
- Combos of two specials come from the Soda/Jelly wiki and may differ in the main game.
- Still from memory: 9 x 9 board size, six colours, invalid swap swaps back, shuffle, 5 s hint, moves per level, 1-3 star thresholds, second wrapped blast, other specials, booster kinds, cascade bonus values, progress saved per account, bomb countdown and cannon blockers.
- Scoring in the main game differs by version (a forum post gives 60 per sweet); 40 used.
- Scores are from WHAT_WE_HAVE only; no project code was opened.
