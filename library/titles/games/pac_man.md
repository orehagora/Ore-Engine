# Breakdown: Pac-Man (1980, single player, the original arcade game)

Facts come from the Pac-Man Dossier (Game Developer), Wikipedia, a dip-switch page and a fan page for Elroy counts; items marked (memory) were not found.
Our project facts come from `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

You steer a hungry round creature through a single maze, eating every dot while four hunters chase you, each with its own
way of choosing a target. Four big energizer dots turn the hunters harmless and edible for a short time. The rule that
cannot go: a one-screen maze with tile turns, four hunters that follow fixed targeting rules (not randomness), and the
safe-then-chase rhythm of the mode timer. A fifth feel element is the fruit that appears twice a level.

## 2. Mechanics

**Camera and movement**
- **View**: fixed top-down view of the whole maze, 28 x 36 tiles of 8 px (playfield 28 x 31 tiles plus score rows).
- **Tile movement**: everyone moves along a grid; turns happen only at tile centres in open junctions; no diagonal moves; reversing is allowed for the player at any time.
- **Turn queue and cornering**: the joystick direction is remembered and takes effect at the next junction; the player may start a turn slightly early and cut the corner, gaining a little distance.
- **Player speed by level** (looked up, share of top speed): level 1 80%; levels 2-4 90%; levels 5-20 100%; level 21 on 90%. While eating a dot the player is slower: 71% / 79% / 87% / 79% respectively.
- **Dot-eating pause**: eating costs a tiny stop (about 1 frame per dot, 3 per energizer; memory), shown as the dot-frame speeds above.
- **Warp tunnels**: two side tunnels; leave one side, appear on the other; ghosts slow down inside: 40% (level 1), 45% (levels 2-4), 50% (level 5 on).

**Dots, score, fruit, lives**
- **Dots**: 244 in total: 240 small dots at 10 points and 4 energizers at 50 points; a maze clear is worth 2,600 points; the level ends when all are eaten.
- **Fruit**: appears under the ghost house after 70 dots and again after 170 dots; stays 9-10 s; eaten for points by level: cherries 100 (L1), strawberry 300 (L2), peach 500 (L3-4), apple 700 (L5-6), grapes 1,000 (L7-8), galaxian 2,000 (L9-10), bell 3,000 (L11-12), key 5,000 (L13 on).
- **Lives and extra life**: dip switches allow 1, 2, 3 or 5 lives (3 by default, memory); a bonus life at 10,000, 15,000 or 20,000 points or none (10,000 by default, memory).
- **Death**: touching a hunter when it is not frightened costs a life; short pause, a collapse animation, then the maze resets (dots stay eaten).
- **Level count**: 256 levels; level 256 loads broken (a half-garbage screen), the "kill screen" (looked up).
- **Intermissions**: short cartoon scenes after levels 2, 5, 9, 13, 17 (memory).
- **Score and high score**: shown on top; the high score is kept until power-off.

**Frightened mode**
- **Energizer effect**: all hunters reverse direction, turn blue and slow down; eating a frightened hunter scores 200, 400, 800, 1,600 for the 1st-4th in one energizer (all four = 3,000; with all 4 energizers 12,000 bonus total); an eaten hunter turns into eyes and runs to the house, then restarts.
- **Frightened speed** (share of top speed): player 90% / 95% / 100% / none (level 1 / 2-4 / 5-20 / 21+); hunters 50% / 55% / 60%.
- **Frightened duration**: shrinks fast with level to about 1 s and then none; blue time ends by level 19 (looked up). Seconds by level (memory): L1 6, L2 5, L3 4, L4 3, L5 2, L6 5, L7 2, L8 2, L9 1, L10 5, L11 2, L12 1, L13 1, L14 3, L15 1, L16 1, L17 0, L18 1, L19+ 0. Hunters flash for the last few seconds.
- **Frightened movement**: a hunter picks its direction at random at each junction (memory).

**Hunter rules**
- **Mode timer** (looked up, seconds; scatter = go to your home corner, chase = use your target): level 1: scatter 7, chase 20, scatter 7, chase 20, scatter 5, chase 20, scatter 5, then chase for good. Levels 2-4: scatter 7, chase 20, scatter 7, chase 20, scatter 5, chase about 1,033, scatter 1/60 s, chase for good. Level 5 on: scatter 5, chase 20, scatter 5, chase 20, scatter 5, chase about 1,037, scatter 1/60 s, chase for good. The timer stops while frightened. Every switch makes the hunters reverse once.
- **Hunter speeds** (share of top): level 1 75%; levels 2-4 85%; level 5 on 95%.
- **Turning rule**: at a junction a hunter picks the exit that gets its next tile nearest (straight-line) to its target; it never reverses on its own; ties go in the order up, left, down, right; four "no up-turn" junctions exist in the maze (memory).
- **Targets (chase)**: the "red" hunter targets the player's tile; the "pink" one targets 4 tiles ahead of the player (a known bug: facing up it is 4 up and 4 left); the "blue" one takes a spot 2 tiles ahead of the player and doubles the line from the red hunter to it (same bug when facing up); the "orange" one targets the player when farther than 8 tiles, and its own corner when closer.
- **Corners (scatter)**: each hunter has a home corner (two top, two bottom) of the maze (memory).
- **Ghost house release by dot counters**: pink: 0 dots (leaves at once); blue: 30 dots on level 1, 0 later; orange: 60 on level 1, 50 on level 2, 0 after; after a death a shared counter releases pink at 7, blue at 17, orange when the counter hits 32. A timer also releases one after the player stops eating: 4 s, 3 s from level 5 (looked up).
- **Elroy (red hunter speed-up)**: when few dots remain, the red hunter gains speed and then more at half that count, and chases the player even in scatter. Remaining dots at the first step: 20 on level 1, 30 on level 2, 40 on levels 3-5, 50 on 6-8, 60 on 9-11, 80 on 12-14, 100 on 15-18, 120 on 19 and later (fan page; the first level matches the Dossier). Second step at half. It turns off while an orange hunter is in the house.

**Presentation**
- **Sound**: a repeating two-note eating sound, a siren that gets faster as dots run out, a different siren while frightened, a start jingle, death sound.
- **READY!** pause at each level start, about 2 s with the maze shown.

## 3. Themes and features

- A simple arcade maze with a cheerful, round-and-cute look; no story but cartoon intermissions.
- Four distinct pursuers whose paths make "personality" without randomness.
- Risk and reward: energizers are a safe tool and a trap (run too long into a corner).
- A pure score game: learn patterns, repeat; fruit is a side bonus.

## 4. Level layout and count

- There is one maze of 28 x 31 playfield tiles: a mirrored layout with 244 dots, 4 energizers (one near each corner), a central ghost house with a door, two side tunnels at one row, and no dead ends. All corridors are 1 tile wide; junction count about 40 (memory). Never copy the exact maze; our maze is a new mirrored layout of the same rules and counts.
- Levels reuse the same maze; difficulty comes only from the per-level table (speeds, timers, frightened time).
- Gates: clear all dots to go on; no other gates. Run length: level 1 about 1-1.5 minutes; a good run lasts under an hour; 256-level cap.
- Our version: 1 maze, a table of 21 level rows (the last repeats).

## 5. Everything with AI

Health class: not applicable; each hunter kills in one touch; each is eaten in one touch while frightened.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| G1 | The red hunter ("shadow") | Starts outside the house; chase target = player's tile; scatter corner top right; speed 75% / 85% / 95% by level group; speeds up at 20, 10 dots on level 1 (see Elroy), chases in scatter then; reverses on mode change; frightened = random turns at 50-60% speed; when eaten returns as eyes at high speed. | **Chaser orb** [`hover_mine`, retinted bronze]: a floating armoured ball. |
| G2 | The pink hunter ("speedy") | Starts in the house, released at once; chase target = 4 tiles ahead of the player (with the up-facing offset quirk); scatter corner top left. | **Ambusher saucer** [`tiny_ufo`]: a small flying saucer. |
| G3 | The blue hunter ("bashful") | Released after 30 dots on level 1; target = a point 2 tiles ahead of the player, then the line from the red hunter to it doubled; scatter corner bottom right. | **Mirror bell** [`jellyfish`, retinted teal]: a floating jelly bell. |
| G4 | The orange hunter ("pokey") | Released after 60 dots on level 1 (50 on level 2); target = player when over 8 tiles away, else its own corner; scatter corner bottom left. | **Shy puff** [`spore_puff`]: a squat warty puffball. |
| G5 | The demo player (attract mode) | A scripted run that plays itself on the title loop. | **Our auto-player** (existing) |
| P1 | The player character | Not AI; for the replacement: **Gobbler** (new model: round green gourd with a big hinged mouth). | new model |

## 6. Goals and achievements

- Goal: eat every dot, then play on for score; reach as many levels as possible; beat the high score.
- Lose: all lives lost. Win: no real win; level 256 is a wall.
- Achievements: first dot; first energizer; eat a frightened hunter; eat four in one energizer; first fruit; clear level 1; clear 5, 10, 21 levels; reach 10,000 points; reach 50,000; earn the extra life; clear a level without losing a life; clear a level without an energizer; all four energizers in one level used for a four-chain each; eat a fruit of each kind; escape through the tunnel with a hunter adjacent; finish a level with a hunter in the "sped up" state; reach level 256 in a test mode.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, the pie-with-mouth character, its sound and jingle | Our title; the Gobbler; our own sounds |
| Ghost shapes, eyes, the blue-flash look, names Blinky/Pinky/Inky/Clyde and nicknames | Chaser orb, Ambusher saucer, Mirror bell, Shy puff (section 5) |
| The maze layout | A new mirrored layout, same counts (section 4) |
| Fruit art | Our pickups: `fruit_apple`, `gem`, `coin`, `star`, `key` and others (feature F4) |
| Intermission cartoons | Our own short scenes |
| The music, the siren, the waka sound | Our own tracks (section 9) |

Not-allowed list for a building agent: no original maze layout; none of the hunter names, shapes or colours exactly;
no copied intermissions; no recording of the original sounds; no exact reuse of the character shape.

## 8. Match against what we already have

Base: the walking sim (fixed level of boxes, pickups, a text label). It is free movement, not tile movement, creatures
only wander, there are no health or lives, no top-down record exists, and no counters beyond one text label.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Maze (fixed layout, counts) | fixed level: `items` boxes, `start`, `goal` | 50 | Build walls from boxes; counts and mirroring by data |
| M2 Tile-grid movement | free mover with capsule and steps | 25 | Move on a grid, snap at tile centres |
| M3 Player speed table by level | record `mover` speed 4 m/s | 40 | Per-level table in a record |
| M4 Turn queue and cornering | none | 10 | Direction buffer at junctions |
| M5 Dots and energizers | walking-sim pickups | 60 | Pickups with a counter; 244 of them |
| M6 Eating slowdown | none | 5 | Speed factor on eating |
| M7 Energizer frightened mode and chain | none | 10 | State and chain scoring |
| M8 Frightened duration table | none | 5 | Data table |
| M9 Scatter/chase timer | none | 5 | Timer table |
| M10 Hunter modes: house, release, eyes | none (creatures wander) | 5 | State machine |
| M11 Hunter speed table | wander only | 5 | Table |
| M12 Warp tunnel and slowdown | none | 5 | Teleport tile |
| M13 House release counters | none | 0 | Counters and timer |
| M14 Elroy speed-up | none | 0 | Dot-remaining trigger |
| M15 Junction turning rule and targets | A* for the bot (`_point_path`) | 10 | Straight-line-to-target at junctions |
| M16 Fruit bonus pickups | pickups | 15 | Timed spawn on dot counts |
| M17 Score, high score, extra life | achievement tallies, one label | 15 | Score counter, HUD |
| M18 Lives and death sequence | sandbox death only | 10 | Lives counter and reset |
| M19 Level chain and 256 cap | `next` chain | 40 | A level counter with table rows |
| M20 Intermissions | cheer clip, pictures | 10 | Small scene |
| M21 READY pause and jingles | menu; sounds | 30 | A wait state |
| M22 Fixed top-down camera | `cam.offset` straight above | 60 | Record with a high offset; no record uses it |
| M23 Sounds (eat, siren) | sound ids (coin, pickup, game_over) | 20 | New tracks and sfx |
| M24 Frightened random turns | none | 5 | RNG at junctions |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| G1 Chaser (red) | creatures wander 1.5 m | 5 | New hunter AI; `hover_mine` model finished |
| G2 Ambusher (pink) | same | 5 | Target 4 tiles ahead |
| G3 Mirror (blue) | same | 5 | Needs G1's position |
| G4 Shy (orange) | same | 5 | Distance rule |
| G5 Demo player | walking-sim auto-player | 40 | Needs to know the maze and hunters |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Maze style: one mirrored layout | level editor (adds models) | 40 | Hand-build 28 x 31 walls |
| F2 Table of 21 level rows | record data | 40 | Data file |
| F3 Hunter models | `hover_mine` 92, `tiny_ufo` 92, `jellyfish` 93, `spore_puff` 91 | 90 | Reuse, retint |
| F4 Fruit and dot pickups | `fruit_apple` 93, `gem` 93, `coin` 93, `star` 93, `key` 92 | 90 | Reuse |
| F5 Player model Gobbler | none | 0 | New model |
| F6 PS1 look in the TV | renderer | 100 | Already there |

Counts: mechanics 24 + AI 5 + features 6 = 35 rows; at 80 or more: 3 of 35 (9%).

## 9. To build (everything under 80)

**Code**
1. Grid movement and the hunter state machine (lifts M2, M4, M6-M15, M24, G1-G4): tiles, junction targeting, modes, house release, eyes return, Elroy, one table of per-level numbers.
2. Score, lives, high score, fruit, extra life, HUD (M16-M18, M21).
3. Level progression table and top-down camera (M3, M19, M22).
4. Demo player that knows the hunters (G5).
5. Intermission scenes (M20), warp tunnel (M12).

**Model / art**
- Gobbler (new model, F5, P1): round green gourd, big hinged mouth, small stubby legs.
- Hunter retints (F3).
- Maze walls: tiling hedge or stone pieces (F1; existing `hedge_segment` 91).
- picture wanted: an overhead mock-up of the 28 x 31 maze at 276 x 191 with four hunters and the HUD.
- Sounds: a two-note eating tick, a looping siren in 4 speeds, a frightened siren, start jingle, death jingle; original music of a bouncy chiptune kind.

## 10. Not verified

- Looked up: Pac-Man Dossier on Game Developer (maze size, dot counts, speed table, scatter/chase timer, targeting rules, house release counters, fruit points and timing, 2,600 clear value, kill screen); Wikipedia (lives are not stated, 256 levels, tunnels, ghost names, year); a dip-switch page (lives 1/2/3/5, bonus at 10,000/15,000/20,000/none, default not stated); a fan search summary for Elroy counts (the strategy site and the fan wiki refused automated reads).
- From memory: frightened seconds by level, default 3 lives and 10,000 bonus, intermission levels, junction count, the "no up" junctions, the dot-pause frames, hunter home corners, random frightened turns.
- Doubt: the Dossier text lists "1033" and "1037" seconds for the third chase; I read them as 1,033 s and 1,037 s.
- Doubt: a page fetched during research contained text addressed to an AI agent asking for a payment and a file; I ignored it and used no data from that page.
- Owner call: the four-hunter targeting mix is the game's trademark; kept exactly, with new look and names.
- Our project: only `WHAT_WE_HAVE.md` read.
