# Breakdown: Pinball Fantasies (1992, Amiga original; four tables, one to eight players in turn; table rule kinds only)

Looked up: Wikipedia (release, tables, ramp counters, bonus, extra ball, tilt), a 1990s usenet review of the DOS/Amiga
game (controls, player keys, nudge, tilt, display, one extra-ball rule, one 5,000,000 route), a search summary of retro
sites (dot-matrix display, difficulty levels, ramps and combos). Rule detail the sources did not give is marked
"(memory)". Our side comes from `WHAT_WE_HAVE.md`. We break down the four tables as kinds of rules and counts, never
as layouts: no table drawing, theme, shot order or score list is recorded.

## 1. Core idea

A tall pinball table seen from above that scrolls vertically to follow the ball. You plunge the ball, work two
flippers, and the ball bounces off bumpers, slingshots, targets and ramps. Each table has one main objective that a
set of lit lights, counters and ramp shots drives: light letters, drop a bank, count ramp hits, unlock modes. A table
can be nudged but too much costs the ball (tilt). A lit-bulb message display tells you what to do next. Remove the
rolling-ball physics, flipper timing or the lamp-and-counter rule layer and it stops being this game.

## 2. Mechanics

Grouped; "(memory)" marks numbers not confirmed.

### Ball and table physics
1. **Rolling ball**: a ball moves across a flat tilted table with speed, spin-free bounce and gravity down the slope (ball size and mass (memory)).
2. **Slope gravity**: a constant pull toward the bottom of the table; the pitch of the table is fixed (value (memory)).
3. **Continuous collision**: the ball must never pass through a thin flipper or wall at speed; sub-steps per frame (memory: the Amiga game ran at 50 frames a second PAL).
4. **Wall and guide bounce**: curved and straight guides give a rebound with a little energy loss (loss values (memory)).
5. **Ball in the air on a ramp**: on a ramp the ball is lifted off the main table, cannot hit field parts and rolls down a rail to a return (Wikipedia: each table has a special ramp that counts hits).

### Player controls
6. **Flippers**: two keys, each raises one flipper while held and drops it when released; the swing speed gives the ball its flick (reviewed controls: left and right shift, alt or Amiga keys all work).
7. **Plunger**: the down key or the mouse pulls and releases the plunger to launch the ball; pull strength sets launch speed (pull time and range (memory)).
8. **Nudge**: the space bar bumps the table, shifting the ball a little (strength (memory)).
9. **Tilt**: nudging too often tilts the table and the ball in play is lost, and bonus-based scores can be lost (Wikipedia, review).
10. **Ball count and difficulty options**: the number of balls and several difficulty levels can be set (Wikipedia); the default ball count (memory: three; some versions five).
11. **One to eight players**: F1 to F8 start a game for that many players (the review); each plays a ball in turn (turn order (memory)).

### Table parts (kinds, with the counts a table typically has (memory))
12. **Pop bumpers**: a cluster of three bumpers in the upper field that kick the ball away and score per hit; they light up on a hit (score per hit (memory)).
13. **Slingshots**: two triangular kickers by the flippers that fire the ball sideways when hit; they score a small amount.
14. **Drop-target banks**: a row of targets that fall when hit; knocking all down completes the bank and lights a reward; one table needs three "ducks" down before a target pays (review: hitting the target early shows a "hit some ducks first" message).
15. **Standup targets**: single fixed targets that light lamps or advance a counter; ten hits can earn an extra ball on one table (review).
16. **Rollover lanes**: lanes at the top and sides; passing a lane lights its lamp or letter; completing a word starts an event (Wikipedia: one table lights the letters of a word to start an event).
17. **Spinners**: a flap in a lane that spins when the ball passes and scores per turn.
18. **Ramps with shot counters**: every table has at least one main ramp that counts successful shots; the first shot counts double and each counted shot adds 100,000 to the bonus (Wikipedia, for the racing table); one table has two ramps.
19. **Orbits and loops**: lanes that carry the ball round the table and back to the flippers; used for combos (memory).
20. **Saucer or kicker holes**: a hole that holds the ball a short time, scores, maybe starts an event, then kicks it out (hold time (memory)).
21. **One-way gates**: let the ball pass one way only, often at the plunger lane exit.
22. **Inlanes and outlanes**: side lanes next to the flippers; inlanes feed a flipper, outlanes drain the ball (some give a bonus or a save (memory)).
23. **Drain and ball feed**: a ball past the flippers is lost; the next ball is fed to the plunger after a short pause (pause (memory)).

### Rule layer
24. **Event or mode start**: completing a set (letters, a target bank) unlocks an event; one table's target bank unlocks eight modes (Wikipedia); another rewards combinations of ramp shots.
25. **Bonus**: shots, ramp counts and high-scoring rounds add to a bonus that is paid when the ball ends; it can be lost by tilt (Wikipedia); a multiplier on the bonus (memory).
26. **Extra ball**: awarded for a target count, a bank, an event (Wikipedia: one extra ball when the best score is beaten and when the end-of-match check succeeds); shown as a lit lamp.
27. **Big jackpot route**: one table has a very large route score of 5,000,000 points (review); in kind: a hard combo paying a large lump.
28. **Score scale**: scores run into tens of millions (the review saw 40,000,000).

### Display, saving and sound
29. **Dot-matrix message display**: a lit-bulb panel at the top shows score, ball number, events, hints, countdowns ("4 more times for extra ball" style) and some small animations (review, search summary; mini-games on it (memory)).
30. **Vertical scrolling view**: the table is taller than the screen and scrolls to keep the ball in view (review; the SNES version showed under half the table, Wikipedia).
31. **High-score list**: best scores per table with initials; a score above the list's top gives an extra ball (Wikipedia).
32. **Sound**: bumper, flipper and ramp sound effects plus a music track per table (music per table (memory)).

## 3. Themes and features

- Four tables, each a different theme and objective: a carnival with letters to light, a racing one with two ramps, a TV game show rewarding ramp combinations, a haunted one with an eight-mode target bank. Kinds only; names, art and music are not reused.
- Modes: single and multiplayer in turn, difficulty levels, a shareware first table (Wikipedia, kind only).
- Tone: bright, noisy, arcade humour.

## 4. Level layout and count

- **Four tables**, each a single tall fixed playfield, a little over two screens tall (memory). Not recorded: positions of parts.
- **Typical parts per table**: 2 flippers, 2 slingshots, about 3 pop bumpers, 1 or 2 ramps, 1 to 3 drop or standup banks, 2 to 4 rollover lane groups, 1 to 2 holes, 1 spinner, 2 outlanes, 2 inlanes, 1 plunger lane (all counts (memory)).
- **Style**: the lower third is reaction play, the middle is shot play, the top is rule play.
- **Progression**: no levels; four independent tables; each ball adds to the score and rule state.
- **Run length**: a game is about 10 to 20 minutes for three balls (memory).
- Our table: one new drawing with the same kinds and counts, then a second with different counts if wanted.

## 5. Everything with AI

There are no creatures. AI things are only other players and the attract mode.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Second to eighth human player (turns) | Takes its own balls in turn; keeps its own score, bonus and event state; no interaction with other players | Bot player (no model; scoreboard shows a name tag). New model optional: `s_robot` as the little referee |
| A2 | Attract / demo play (memory: the game idles with an on-screen show) | Plays by itself when nobody touches the keys | Same bot at low skill |

How a bot must play (A1, A2): pull the plunger to a random 70-100% strength; each frame predict where the ball
reaches flipper height and raise the right flipper when it is within a swing's reach, with 30-80 ms of timing noise; when
a ramp or bank is lit prefer that shot, holding the ball on a flipper for about 0.5 s to aim; nudge rarely and never
more than twice in 5 seconds; lose a ball every 60 to 150 seconds at normal skill; skill set by tuning value.

## 6. Goals and achievements

- **Goal**: highest score over the set balls; complete the table's main objective; get on the high-score list.
- **Lose**: last ball drained. **Win**: none in single play; in multiplayer the top score wins.
- **Achievement kinds**:
  1. Score 1,000,000.
  2. Score 10,000,000.
  3. Score 40,000,000.
  4. Light every letter of a word.
  5. Complete a drop-target bank.
  6. Make five ramp shots in a row.
  7. Make a ramp shot as the first (double) shot.
  8. Win an extra ball.
  9. Start an event.
  10. Start all modes of the bank table in one game.
  11. Score a 5,000,000 route.
  12. Beat the top of the high-score list.
  13. Finish a ball with no nudge.
  14. Survive a ball with two nudges but no tilt.
  15. Play a game with eight players.
  16. Win a multiplayer game.
  17. Keep one ball alive for two minutes.
  18. Collect a bonus of 1,000,000.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, the four table names and themes | Our own title and one new table theme in the prompt record |
| The exact table layouts and shot order | A new drawing with the same kinds and counts |
| The word the letters spell and event names | Our own word and event names |
| Music tracks, voices, sound effects | Our own sounds and a loop in `sounds.json` |
| Dot-matrix messages and animations | Our own message strings |
| The publisher and developer names | None |
| Exact score values and 5,000,000 route | Our own score table (the generic scale of millions may stay) |

Not-allowed list for a building agent: the four tables' layouts, art, names and music; the event and mode names; the
exact word letter sets; and the message wording on the display.

## 8. Match against what we already have

Base: none fits. WHAT_WE_HAVE section 1 says there are no rigid bodies, no bouncing and no rolling. The nearest is a
fixed walking-sim level with one text label. Pinball needs a new 2D ball physics base.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Rolling ball | none | 5 | New rigid ball |
| 2 Slope gravity | sandbox gravity 26 | 20 | Constant exists, not slope-directed |
| 3 Continuous collision | `move_and_slide` for a capsule | 15 | Ball vs segments missing |
| 4 Wall and guide bounce | none | 5 | New |
| 5 Ball on a ramp | none | 0 | New |
| 6 Flippers | none | 0 | New |
| 7 Plunger | none | 0 | New |
| 8 Nudge | none | 0 | New |
| 9 Tilt | none | 0 | New |
| 10 Ball count and difficulty | pause options | 25 | Option screen exists; counter new |
| 11 One to eight players | none | 5 | New turn system |
| 12 Pop bumpers | none | 5 | New |
| 13 Slingshots | none | 5 | New |
| 14 Drop-target banks | pressure_plate prop | 15 | Prop exists, behaviour new |
| 15 Standup targets | none | 5 | New |
| 16 Rollover lanes | goal and gate triggers | 20 | Zone triggers exist |
| 17 Spinners | none | 0 | New |
| 18 Ramps with shot counters | none | 0 | New |
| 19 Orbits and loops | none | 0 | New |
| 20 Saucer holes | none | 5 | New |
| 21 One-way gates | none | 0 | New |
| 22 Inlanes and outlanes | none | 0 | Part of table drawing |
| 23 Drain and ball feed | fall out of world | 20 | Zone and respawn idea |
| 24 Event or mode start | achievements | 20 | Counter exists; state machine new |
| 25 Bonus | none | 5 | Counter |
| 26 Extra ball | none | 5 | Counter |
| 27 Big jackpot route | none | 5 | Counter |
| 28 Score scale | none | 10 | Number draw |
| 29 Dot-matrix message display | HUD text label | 40 | Label exists; lamp grid and animation new |
| 30 Vertical scrolling view | `cam.offset` camera | 45 | Camera follow exists |
| 31 High-score list | `achievements.json` | 20 | Save idea |
| 32 Sound | `sounds.json` | 50 | Need pinball sounds, one music loop |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Other players (bots) | sandbox bot goal loop | 10 | Idea only; flipper bot new |
| A2 Attract bot | walking-sim bot | 10 | New |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| One fixed table | fixed level record | 25 | New top-down scene |
| Table view from above | `cam.offset` above | 50 | Camera exists |
| Several balls, several players | none | 5 | New |
| High-score progress | achievements | 30 | Reuse |
| Sounds | `sounds.json` | 50 | Add sounds |
| PS1 look | PS1 renderer | 85 | Fits |

Counts: 32 mechanics, 2 AI things, 6 features = 40 rows. At 80 or more: 1 of 40 (2.5%): the PS1 look.

## 9. To build (everything under 80)

Code, ordered by what it unblocks:
1. **2D ball physics on a tilted table** with segment and circle collision, elasticity, continuous detection (rows 1-5, 21-23).
2. **Flippers and plunger** with swing-speed transfer (6, 7, 22).
3. **Table parts as objects sending messages**: bumpers, slingshots, targets, banks, spinners, holes, ramps, lanes (12-21).
4. **Rule layer**: lamps, counters, events, bonus, extra ball (24-28).
5. **Nudge and tilt** (8, 9).
6. **Turn system and bot** (11, A1, A2).
7. **Lamp-grid message display and scrolling camera** (29, 30).
8. **Sounds and high-score list** (31, 32).
Model / art: a table drawing, a ball, flipper, bumper, ramp, target, spinner models and lit lamps. picture wanted: a tall table with the typical parts only as a style reference for counts, not positions.

## 10. Not verified

- Looked up: Wikipedia (1992 release, Digital Illusions, four tables, ramp counters with first shot double and 100,000 to the bonus, bonus and tilt, extra-ball rules, SNES view), a usenet review (controls, 1-8 players keys, nudge, tilt, display, ten-hit extra ball, 5,000,000 route, 40,000,000 score), a search summary (dot-matrix display, difficulty, ramps and combos).
- Still from memory: ball count default, ball size, gravity, flipper speeds, nudge strength, bumper values, typical part counts, run length, mini-games on the display, whether multiball or ball lock exists (no source confirmed it; the sequel is said to have multiball, which is a later game), per-table rule detail beyond the one line each.
- Edition check: a 1992 Amiga game with four tables; later ports differ in resolution and sound only (memory).
- Not read in our code; WHAT_WE_HAVE alone was used.
- Trademark: the table themes are the original's own; replaced by a new theme.
