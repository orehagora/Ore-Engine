# Breakdown: Pong (1972, one player against an AI paddle)

Facts: the arcade original's design as described by Wikipedia and a Raspberry Pi history article, plus general knowledge (marked "(memory)").
Our side: `library/titles/WHAT_WE_HAVE.md` only. Two-player mode is replaced by "the other player is AI".

## 1. Core idea

Two paddles face each other across a plain court. A ball bounces between them. You move your paddle up and down only; where the ball touches the paddle decides the angle it leaves at, and the longer a rally lasts the faster the ball goes. Miss it and the other side scores; first to 11 wins. Take away the paddle-angle control, the speed-up, or the miss-and-score loop and it stops being this game. Nothing else is needed.

## 2. Mechanics

**Camera and view**
- **Fixed court view (single screen)**: one screen, side-on or top-down, no scrolling, no camera movement.
- **Score display**: both scores as big numbers at the top of the court.

**Movement**
- **Paddle slide**: each paddle moves along one line only (up/down), driven by a dial on the original; we use a key or stick held for speed.
- **Reach limit (new mechanic)**: the paddles cannot quite reach the top edge. This was a side effect of the original circuit and was kept on purpose; it shortens long rallies.

**Ball and combat**
- **Ball travel (new mechanic)**: moves in straight lines and bounces off the top and bottom edges.
- **Paddle zones (new mechanic)**: the paddle is split into 8 segments; the middle ones send the ball back flat and straight, the outer ones at a sharper angle.
- **Speed-up (new mechanic)**: the ball gets faster the longer a rally lasts; a miss resets the speed. Some sources describe steps after a number of hits (3, then 12) and others a smooth ramp; the exact step values were not found (memory).
- **Serve (new mechanic)**: after a point the ball restarts at the centre and is aimed at the player who just missed.

**World rules**
- **Scoring (points counter)**: a miss gives one point to the other side; 11 points wins the match.
- **Match end (new mechanic)**: the game stops and shows the result; a new match starts from 0 to 0.

**Saving and UI**
- **Sounds (hit feedback)**: three plain tones for paddle hit, wall bounce and point scored; no music.
- **Mode (new mechanic)**: one player against the AI (our change; the original has two humans).

## 3. Themes and features

- Tone: bare, quiet, instant to understand; white shapes on a dark field.
- Single mode: you against an AI paddle; AI strength is the only difficulty setting.
- No levels, no unlocks, no story.

## 4. Level layout and count

- One court only. Long rectangle, a dashed centre line, a paddle line at each short end, two solid edges (top and bottom).
- Aspect: wider than tall. Paddle about one-sixth of the court's height (memory).
- No progression gates; a match runs about 2-5 minutes at 11 points.

**Units in play order** (the original's own units; sources in section 10). Pong has no levels: one court, one match. The rows are the stages a match passes through, then the AI settings of our build in the order a player meets them:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Opening rallies, points 0-5 (one abstract court, no place) | 1 court, about 5-10 rallies | about 1-2 minutes (memory) | serve at the centre towards the player who missed; base ball speed; flat returns from the middle segments |
| 2 | Middle of the match, points 6-10 | same court | about 1-2 minutes (memory) | longer rallies reach the faster ball steps; edge-segment angles matter; the top gap starts to decide points |
| 3 | Match point and result | same court | under 1 minute | first to 11 ends it; result shown; a new match resets to 0-0 |
| 4 | Our AI settings in order: easy, normal, hard | one match each | 2-5 minutes per match | shorter reaction delay, smaller aim error, faster paddle (our numbers, row A1) |

The court is an abstract field (dark ground, white lines): no kind of place applies, on purpose.

**Unit 1 for our build**: one full match to 11 on the one court against the easy AI, about 2-5 minutes.

## 5. Everything with AI

Health/damage classes do not apply; the AI opponent plays the match, there are no enemies.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | The second player (human on the right paddle) | Moves its paddle along its line only, same speed limit and reach limit as the player; reads the ball's height and tracks it; a good opponent returns almost everything, so we need an error rule: react with 0.15-0.4 s delay, aim for a random offset up to half a paddle, move at 70-95% of the player's top speed; picks a segment of the paddle to aim the return; aims the ball away from the player's paddle when it can. Difficulty = delay, offset and speed. | **Dusk bird** [`snow_slider`]: stout flightless bird standing behind a plank paddle on the far side; wobbles when the ball is close; throws its wings up when it scores. |

The ball is not a creature (a plain glowing round stone, original: a square dot). The player has no avatar beyond a paddle.

## 6. Goals and achievements

- **Goal**: win matches against harder AI settings and make longer rallies.
- **Win**: first to 11.
- **Lose**: the AI reaches 11 first.

**Unit 1 must-complete** (each one a check can tell is done):
- Score the first point against the easy AI.
- Return the ball 5 times in one rally.
- Reach 11 points before the AI does in one match.
- The result screen shows and a new match starts at 0-0.

- Achievements (our words): first point; first win; win without conceding; win by 11 to 0 or less than 3 conceded; return 5 balls in a row; return 10 balls in a row; return 20 balls in a row; score with an edge-zone shot; score on the AI's reach limit gap; win after trailing 0-5; win a match in under two minutes; win against the hardest AI setting; lose a match 11-10; play 10 matches; play 25 matches; win 5 matches in a row; win 3 matches on easy and 3 on hard; make a rally that ends at top speed; score off a wall bounce; win using only the middle zone.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name "Pong" | **Paddle Rally**; title is the typed prompt, as in `game.cpp _menu` |
| White rectangle paddles and square ball | Plank paddles and a round glowing stone, drawn as boxes with PS1 tint (`library/prompts.json` item list) |
| The three-tone sound set | Our `bump`, `hit_light`, `level_clear` sounds (`assets/sounds/sounds.json`) |
| Cabinet art, TV in a wooden box | Our own television frame; nothing taken |
| Second human player | AI row A1 |

Not-allowed list for a building agent: the name Pong; its logo and "Atari"; the dotted centre line copied as a square-dot art style (a plain line is fine); the three-tone sound pitches; the cabinet look.

## 8. Match against what we already have

Base it would run on: Walking sim (fixed level of boxes, `mover.lock`, text label) with a new rule layer; the Block sandbox does not fit (first person only).

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Fixed court view | `cam.offset` straight above, no record uses it | 55 | Record sets the offset; no changes needed beyond a test |
| M2 Paddle slide | walking mover with `mover.lock` "x" or "z" | 40 | Lock to one axis, add paddle speed and the reach limit; no accel feel needed |
| M3 Ball travel and bounce | none; no rigid bodies, bouncing or rolling | 10 | New simple ball code with reflect off edges |
| M4 Paddle zones | none | 0 | 8-zone angle table in new ball code |
| M5 Speed-up | none | 5 | Counter in the ball code |
| M6 Serve | none | 5 | Reset position, aim at the loser |
| M7 Scoring to 11 | HUD text label, stat counters for achievements | 35 | New counter and win check |
| M8 Score display | `hud.cpp` text and filled rectangles | 70 | Big numbers at the top via the 2D layer |
| M9 Sounds | `bump`, `hit_light`, `level_clear` | 85 | Map events to sound ids; data only |
| M10 Match end and restart | LEVEL CLEAR text and `next` chain | 55 | Show winner, restart on Enter |
| M11 Reach limit | walking mover collision with a box | 70 | One invisible box at the top; data only |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 AI paddle | creatures only wander in the walking sim; no ball sense | 10 | New small tracker: reads ball height, delay, offset, speed cap |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 One court | fixed level of boxes (solid) | 80 | Boxes for walls and paddle line; data only |
| F2 Mode vs AI | none | 0 | Part of A1 |
| F3 Main menu | `game.cpp _menu` NEW GAME | 90 | Title only |
| F4 Achievements | `achievements.cpp`, data lists | 45 | New counters (rally length, score margin) are code |
| F5 TV legibility at 276 x 191 | TV picture rules | 90 | Large paddles and numbers |
| F6 Auto-player | walking-sim bot (A*) knows nothing of balls | 5 | Bot needs ball-chasing; trivial to write |
| F7 Pause and options | `hud.cpp pause_menu` | 85 | Reuse |
| F8 AI settings in play order (easy, normal, hard) | none | 5 | Three data rows of delay, offset and speed for A1 |

Counts: mechanics 11 + AI 1 + features 8 = 20 rows. At 80 or more: 5 of 20 (25%) (M9, F1, F3, F5, F7).

## 9. To build (everything under 80)

**Code**
1. Ball with reflect, 8-zone paddle angle table, speed ramp, serve and reset (lifts M3, M4, M5, M6, M10).
2. AI paddle tracker with delay, offset and speed-cap difficulty (lifts A1, F6, F8).
3. Score counter and win check, big score text (lifts M7, M8).
4. Paddle controller: one axis, speed, reach limit (lifts M2, M11).
5. Rally and margin counters for achievements (lifts F4).

**Model / art**
- Plank paddle, round glowing stone ball, a small bird figure for the opponent [`snow_slider`] standing behind the plank; picture wanted: a top-down view of the court to check the 276 x 191 legibility.

## 10. Not verified

- Looked up: Wikipedia "Pong" (8 segments, ball speeds up and resets on a miss, first to 11, top gap from a circuit defect, hardware tones); Raspberry Pi "history of Pong" (serve at the centre aimed at the player who missed). Searches confirmed the segment and speed-up rules in other write-ups.
- From memory: step values of the speed ramp, paddle height as a share of the court, the exact beep pitches, and the AI's tuning numbers (those are ours, not the original's).
- Project: read only `WHAT_WE_HAVE.md`; no code opened.
- Unsure in our code: whether `mover.lock` truly pins an axis and whether boxes can be moved at run time; no moving solid object exists, so the paddle would need new code.
- Deepen pass (30 Nov 2026): one web search for the speed-up steps; summaries disagree (stepped at some rally lengths, or a smooth ramp), so the step values stay (memory). Unit table is match stages plus our AI settings. New (memory): minutes per match stage, rallies per stage.
