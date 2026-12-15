# Breakdown: Breakout (1976, single player, one fixed screen)

Facts: Wikipedia "Breakout (video game)" and the Atari arcade game manual text on archive.org (wall size, points, speed rules, serve rule); a web search for the same. Anything not found is marked "(memory)".
Our side: `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

A paddle slides left and right along the bottom of one screen and bats a ball upward into a wall of coloured bricks. Each brick the ball touches vanishes and scores; the ball bounces off walls and the paddle at an angle set by where it hit the paddle, speeds up as the game goes on, and is lost if it passes the paddle. Take away the paddle-aimed bounce, the rising speed or the wall of bricks and it stops being this game.

## 2. Mechanics

**Camera and view**
- **Fixed single screen**: one playfield with a side wall each side and a back wall on top; no scroll. Pixel size (memory: low-resolution black and white with colour strips).
- **HUD (score display)**: score and balls-left shown on screen at all times.

**Movement**
- **Paddle (new mechanic)**: slides side to side only, near the player's end, on a dial or knob control (memory: a rotary knob, not stated on the checked page).
- **Serve (new mechanic)**: pressing the serve button releases one ball near the middle of the screen, moving toward the paddle at a random start angle; the button relights after the ball leaves the screen.

**Combat (ball and bricks)**
- **Ball bounce (ball physics)**: reflects off the side and back walls; reflects off the paddle in one of four angles chosen by where it hits; never goes straight back at 90 degrees.
- **Brick hit (breakable blocks)**: the ball removes the brick it touches and bounces off it; only one brick can fall per trip from the paddle, so the ball must touch the back wall or the paddle before another counts.
- **Speed (new mechanic)**: each serve starts at the slowest speed; it speeds up after the 4th hit and the 12th; it jumps to maximum on the first hit of a 5- or 7-point brick.
- **Paddle shrinks (new mechanic)**: the paddle becomes half its width after the ball breaks through to the back wall (checked: after the red row and the top wall).
- **Breakthrough (new mechanic)**: opening a gap in the wall lets the ball bounce behind the wall and clear high-value bricks fast.

**World rules**
- **Wall (bricks)**: 8 rows of 14 bricks = 112 bricks; rows come in four paired colours: the two rows nearest the paddle 1 point each, then 3, then 5, then 7 for the top pair.
- **Full wall total (score)**: 448 points; two walls per game give a maximum of 896.
- **Second wall (level clear)**: when every brick is gone a fresh full wall appears after the ball next hits the back wall or the paddle; no extra ball.

**Resources and scoring**
- **Balls (turns, lives)**: 3 or 5 per game by the operator's setting (a console version with 5 turns and 6 rows exists).
- **Game over**: after the last ball is missed.
- **Bonus credit (new mechanic)**: an operator-set score threshold in 100-point steps gives a free game; may be off.
- **Two-player alternate**: players alternate balls, the same number each; on the cocktail cabinet the picture flips 180 degrees.

**Saving and UI**
- **Sound (new mechanic)**: blips for paddle, wall and brick hits at different pitches (memory).
- No saving; score only.

## 3. Themes and features

- Tone: bare, quick, a little stubborn; one more try.
- One mode: arcade scoring; two-player alternate; home-console variants (a "ball goes through bricks" mode in a console version; extra balls in a sequel; both from the checked article).
- No story. The cabinet art showed a prisoner breaking out of a cell (art, not game).

## 4. Level layout and count

- One layout: a wall of 8 rows x 14 bricks at the top, a gap, a paddle line at the bottom.
- Two walls per game, same pattern; no other levels. Length: a game lasts 2 to 8 minutes (memory).
- A clone genre varies layouts; for us: add at most 5 wall patterns (data), not needed to be this game.

**Units in play order** (the original's own units; sources in section 10):

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | First wall (one fixed screen, an abstract playfield: no kind of place) | 8 rows x 14 = 112 bricks, 448 points | about 2-5 minutes (memory) | the whole rule set: paddle, serve, four paddle angles, one brick per trip, speed steps at the 4th and 12th hit and on the back rows, paddle halves on breakthrough |
| 2 | Second wall (the same screen) | another 112 bricks, up to 896 points | about 2-4 minutes (memory) | no new rule; it appears once the first wall is gone and the ball next touches the back wall or the paddle |
| 3 | After the second wall (the same screen, empty) | no bricks | until the last ball is missed | no bricks are made again; the ball only bounces until the game ends (Wikipedia) |

Order and gates: a wall must be cleared before the next appears; a lost ball serves again at the slowest speed on the same wall; the game ends when the balls run out (3 or 5).

**Unit 1 for our build**: unit 1, the first wall on one fixed screen (abstract playfield, no kind of place), 112 bricks, about 2-5 minutes.

## 5. Everything with AI

There are no creatures, allies or opponents; the wall and ball follow fixed rules. The only things that move on their own are:

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | The ball | Moves straight, reflects off walls, bricks and paddle; speeds up by hits and brick colour; four paddle-zone angles; random serve angle | **Glow orb**: a glowing ball on the existing `shield_orb` prop retinted; physics are new code. |
| A2 | The wall of bricks | Static targets; each removed on touch; points by row colour | **Clay tiles**: flat painted slabs from `stone_block_wall` texture on boxes; four colours. |
| A3 | Opponent in two-player | Another human on a turn; no AI | If a second player is wanted: an AI plays its turn with a paddle-tracking bot (aims at the ball's landing point, with a small error). |

## 6. Goals and achievements

- **Goal**: the highest score; clearing both walls (896 points) is the top.
- **Win**: clear both walls; arcade play has no other win screen.
- **Lose**: no balls left.

**Unit 1 must-complete** (each one a check can tell is done):
- Serve a ball and return it with the paddle at least once.
- Remove at least one brick of every row colour.
- Break through to the back wall once (the paddle halves).
- Clear all 112 bricks of the first wall so the second wall appears.

- Achievements: first brick; clear one row; clear one column; clear a wall; clear two walls; score 100; score 250; score 448; score 896; break through to the back wall; clear a top row first; serve and clear 10 bricks without touching the paddle again; reach maximum speed; lose the first ball and still win the wall; finish with all balls left; hit the ball at paddle edge ten times; clear a wall in under 90 seconds; survive 60 seconds with the paddle shrunk; hit 5 bricks in a single trip (only one counts, so: bounce off the back wall and clear another brick five times in one ball).

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name "Breakout" | **Tile Smash** (the title is the typed prompt) |
| Four brick colours and cellophane look | Our four colours, textured slabs `stone_block_wall` |
| The paddle and ball look | A beam paddle on a rail, a glow orb |
| The cabinet art, prisoner | Our title screen |
| Original blips | Our sounds from `sounds.json` (`hit_light`, `bump`) |

Not-allowed list: the name; the cabinet art; the look of the pixel wall in the same colour order; the original sound pattern.

## 8. Match against what we already have

Base it would run on: Walking sim as a fixed level with a locked camera and new rules. No physics objects exist, so the ball, bounce, paddle and bricks are all new.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Fixed single screen | `cam.offset` locked | 50 | Top-down locked camera |
| M2 HUD score and balls | one text label | 30 | Counters on the 2D layer |
| M3 Paddle (one axis) | `mover.lock` | 40 | Lock to x, fixed limits |
| M4 Serve button | pickup/use input | 30 | New serve action |
| M5 Ball bounce off walls | none (no rigid bodies) | 5 | New code |
| M6 Four paddle angles | none | 0 | One lookup table |
| M7 Brick removal on touch | pickups removal | 30 | Boxes that vanish on hit |
| M8 One brick per trip | none | 0 | Small flag |
| M9 Speed steps (4th, 12th, brick colour) | none | 0 | Counter and table |
| M10 Paddle shrinks | none | 5 | Scale change |
| M11 Wall of 112 bricks | fixed level boxes | 35 | Spawn grid |
| M12 Points by row | stat counters | 25 | Per-row points |
| M13 Balls/turns | player health only | 10 | Counter |
| M14 Second wall | `next` chain | 20 | Reload same wall |
| M15 Bonus credit | none | 0 | Cut |
| M16 Two-player alternate | none | 0 | Cut |
| M17 Sound blips | `hit_light`, `bump`, `shoot` | 75 | Add pitch steps |
| M18 High score | `achievements.json` pattern | 30 | New field |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Ball | `shield_orb` model; no physics | 20 | Model done; movement new |
| A2 Brick wall | box items; `stone_block_wall` texture | 45 | Hit-and-vanish rule |
| A3 AI second player | none | 0 | Paddle-tracking bot (optional) |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Single screen layout | fixed level, TV 276 x 191 | 55 | Wider than the original |
| F2 Main menu | `game.cpp _menu` | 90 | Title only |
| F3 Pause and options | `hud.cpp pause_menu` | 85 | Reuse |
| F4 Achievements | `achievements.cpp` | 45 | New counters |
| F5 Auto-player | walking-sim bot | 5 | New: paddle chases the ball |
| F6 Game over screen | `game_over` sound, no screen | 40 | Text label |
| F7 Units in play order: first wall, second wall, empty screen | `next` chain, fixed level | 20 | One wall pattern loaded twice, then nothing (lifted with M14) |

Counts: mechanics 18 + AI 3 + features 7 = 28 rows. At 80 or more: 2 of 28 (7%) (F2, F3).

## 9. To build (everything under 80)

**Code**
1. Ball physics: straight motion, wall bounce, paddle zone angle table, speed steps (lifts M5, M6, M9, A1).
2. Brick grid: 8 x 14 spawn, removal on touch with the one-per-trip rule, row points, second wall, then an empty screen (lifts M7, M8, M11, M12, M14, A2, F7).
3. Paddle on a locked axis with serve and shrink (lifts M3, M4, M10).
4. Counters: balls, score, high score, game over (lifts M2, M13, M18, F6).
5. Paddle-chasing bot and achievements (lifts F5, F4, A3).

**Model / art**
- Paddle beam model (new, a long rounded bar); ball (retint of `shield_orb`); brick tiles in four colours (retint the `stone_block_wall` box).
- picture wanted: the whole screen at 276 x 191 to confirm 14 bricks across stay readable.

## 10. Not verified

- Looked up: Wikipedia (8 rows, colours, points 1/3/5/7, 896 maximum, paddle shrink, speed-ups at 4 and 12 hits and orange/red, 3 turns, console version 6 rows and 5 turns); Atari arcade manual text on archive.org (8 x 14 = 112, one brick per trip, 3 or 5 balls, four paddle angles, serve rule, bonus credit, cocktail flip).
- From memory: pixel sizes, the rotary controller, the sound pattern, game length, whether the maximum speed is reached by the first orange/red row hit exactly as stated.
- Project: only `WHAT_WE_HAVE.md`.
- Owner decision: none; the four paddle angles are the signature mechanic and are kept.
- Deepen pass 30 Nov 2026: web-search summary of Wikipedia and the arcade manual (no bricks after the second wall; speed to maximum on back-row hits; paddle halves on a breakout). No source gives play time: the minutes per wall (2-5, 2-4) are memory.
