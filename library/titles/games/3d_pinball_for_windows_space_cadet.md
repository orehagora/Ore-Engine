# Breakdown: 3D Pinball for Windows: Space Cadet (1995, single table; one to four players taking turns)

Facts read from the public source reconstruction (GitHub `SpaceCadetPinball`, MIT, a decompile of the game's own code):
score tables, multipliers, caps, nudge and tilt rules, plunger and kickback timings, mission and light logic, ball count,
player count. Wikipedia's Full Tilt page gave release facts, rank count and the table's features. Physics constants
that live in the game's data file (ball radius, flipper angles and speeds, bumper strength, table slope) are not in the
source: they are marked (memory). Our side comes from `WHAT_WE_HAVE.md`. "(memory)" = not confirmed. The Full Tilt
extras in the source (doubling jackpot to ten million, a 100,000 mission award) are ignored; this is the Windows version
(jackpot cap 5,000,000, mission awards 10,000 / 20,000 / 30,000).

## 1. Core idea

One tall pinball table with a launcher, two flippers and a field of bumpers, lanes, ramps, pop-up targets and kickers,
all wired to a rule layer of lights: hit things in an order, light a row, and the table awards a mission, a multiplier,
a bonus, a jackpot, a ball lock or an extra ball. The ball is a real rolling body that bounces off edges, flippers and
bumpers, and you can shove the table a little (nudge) but too much locks it (tilt). Three balls, up to four players in
turn, a rank ladder as long-term progress. Remove the rolling-ball physics, the flipper timing, or the light-and-mission
rule layer and it stops being this game.

## 2. Mechanics

Numbers marked (src) are from the reconstructed source; the rest are from memory or Wikipedia.

### Ball, table and physics

1. **Rolling ball in 2D with height**: the ball has position (x, y, z), direction, speed and a radius read from the data file; it rolls on a sloped table (src `TBall`; radius (memory)).
2. **Table slope gravity (new mechanic)**: a fixed pull down the table; default magnitude 25 with the slope set in the table file (src `GravityDirVectMult` 25.0, `GravityAngleX` 0.5 default).
3. **Physics step (new mechanic)**: the game steps the physics in small time slices (cap 100 ms a frame in src) with continuous collision from rays, so the ball never tunnels at high speed.
4. **Edge collisions (new mechanic)**: walls are line segments and circles; collision gives each edge an elasticity and smoothness from the data file; up to 20 balls tracked (src `ballSteps[20]`).
5. **Rebounders and slingshots**: four rebounder pieces kick the ball away and score 500 each (src `control_rebo_score1`); two of them are the slingshots beside the flippers.
6. **Bumpers (pinball table)**: seven pop bumpers in two groups; hit pushes the ball away and lights up for a short time (src `TBumper`); group 1 scores 500 / 1,000 / 1,500 / 2,000 as it escalates, group 2 scores 1,500 / 2,500 / 3,500 / 4,500.
7. **Flippers (pinball flippers)**: left and right flippers rotate between rest and raised angles with their own extend and retract speeds from the data file (src `TFlipper`; speeds (memory)); the ball is flung by the swing speed.
8. **Flipper control (pinball flippers)**: hold a key to raise a flipper, release to drop it; two keys.
9. **Plunger launch (pull back and release)**: hold to pull the spring back, release to launch; the launch gets a random 0-10% extra boost on top of the pull (src `TPlunger`: elasticity 0.5, smoothness 0.5, pullback step 0.025 s).
10. **Ball feed (new mechanic)**: after a drain, the next ball is fed to the plunger after about 1 second (src: 0.96 and 1.0 s timers).
11. **Nudge (new mechanic)**: three keys push the table left, right or up for 0.4 s, giving the ball a small velocity kick of 1 unit (src `nudge.cpp`: xDiff 2, yDiff 1, scaled by 0.5); the screen shifts a pixel or two.
12. **Tilt counter (new mechanic)**: each frame of nudging adds 4 per second; it falls by 1 per second otherwise; above 0.5 a warning text appears; above 1.0 the table tilts (src `pb.cpp`); it starts at -2 after a new ball, giving some free nudges.
13. **Tilt lock (new mechanic)**: tilt turns flippers and lights off for the rest of the ball, a 30-second timer later releases it (src `TPinballTable::tilt`, `tilt_timeout` 30 s); the ball is lost.
14. **Ball drain (new mechanic)**: a ball that falls down the bottom hole ends the ball; a light-based "shoot again" (ball save) reroutes it back to the plunger.
15. **Kickback (outlane saver) (new mechanic)**: a kickback on one side shoves the ball back up after 0.7 s then resets after 0.1 s (src `TKickback` timers 0.7 and 0.1).
16. **One-way gates (new mechanic)**: a one-way gate lets the ball go through one way only; a skill-shot gate group scores a different amount per gate.
17. **Ramp and chute (new mechanic)**: the launch ramp lifts the ball to a rail; a second route (the escape chute) rolls it back; the ramp scores 5,000.
18. **Kickout holes (new mechanic)**: three holes catch the ball, wait about 1.5 s and fire it out (src `TKickout` 1.5 s; `TSink` for wormhole holes); a held ball blocks others.
19. **Wormhole sinks (new mechanic)**: three holes holding balls for a timed release; scores 2,500 / 5,000 / 7,500 by count (src `control_sink_score1`); a lit one gives a replay or lock.
20. **Spinner flags (new mechanic)**: two flags that spin when hit; 500 for the first, 2,500 for bonus (src `control_flag_score1`).
21. **Pop-up targets (booster, medal, multiplier) (new mechanic)**: three banks of three pop-up targets; hit all three to complete the bank (src `BoosterTargetControl`, `MedalTargetControl`, `MultiplierTargetControl`).
22. **Solo targets (new mechanic)**: single fixed targets that score 750 or 1,000 and drive missions, fuel and hazards (src `TSoloTarget`, `control_target_score4-7`).
23. **Rollovers (new mechanic)**: ten lane groups (reentry 3 lanes, launch lanes 3, out lanes 2, return lanes 2, bonus lane 1, fuel lanes 6, warp lane 1); each lights a lamp when passed (src `control.cpp`).
24. **Blocker (drain gate) (new mechanic)**: a movable post that closes a drain channel as a rescue (src `TBlocker`, `DrainBallBlockerControl`).
25. **Gravity well and black hole kickouts (new mechanic)**: a special hole that scores 50,000 (gravity well) and one that scores 20,000 (black hole) (src `control_kickout_score2-3`).

### Scoring and the rule layer

26. **Score multiplier**: ×1, ×2, ×3, ×5, ×10 (src `score_multipliers`); raised by completing the multiplier bank and lighting its lamps.
27. **Bonus (bonus tally)**: a bonus accumulator collects points while its light is on (60 s timer, cap 5,000,000); paid at the end of the ball (src `AddScore`, `table_set_bonus`, `table_set_bonus_hold`).
28. **Jackpot (new mechanic)**: a jackpot accumulator collects points while on (60 s timer, cap 5,000,000 in this version); paid at the hyperspace hole and reset to 20,000 (src `HyperspaceKickOutControl`).
29. **Hyperspace hole**: five levels of award; 10,000, none, 20,000, 50,000, 150,000 (src `control_kickout_score1`); at each level extra lights light up: the jackpot, the blocker, the extra ball, a multiplier.
30. **Skill shot (new mechanic)**: right after launch, six gates give 15,000 / 30,000 / 75,000 / 30,000 / 15,000 / 7,500 depending on which is lit (src `control_oneway4_score1`).
31. **Reflex shot (new mechanic)**: a 25,000-point shot that the table lights for a short window after a launch (src `ReflexShotScore = 25000`); increments with use.
32. **Ball lock and multiball (new mechanic)**: lock balls in the wormholes; after the third lock, a multiball starts with three balls in play (src `table_set_multiball`: +3 balls, `BallLockedCounter == 2`).
33. **Extra ball (extra lives)**: awarded by hitting the right lit lane, the medal bank on its third completion and the hyperspace level 4; also a "shoot again" replay light (src `table_add_extra_ball`, `ExtraBalls`).
34. **Missions**: lit by hitting three mission targets and going up the launch ramp; 17 selectable missions plus part-mission follow-ons; each has its own timer, lit arrows and goal; awards 10,000 (first four), 20,000 (next nine) or 30,000 (last four) (src `mission_select_scores`). Mission content (names, story texts) is not copied.
35. **Fuel (new mechanic)**: six fuel lanes and three fuel spot targets fill a fuel bar; a mission aborts when fuel runs out (Wikipedia, src `fuel_bargraph`).
36. **Rank ladder (new mechanic)**: nine ranks from the lowest to the highest; a rank rises when all lamps in the middle circle are lit (Wikipedia: nine ranks; src `cheat_bump_rank`, `middle_circle`).
37. **Flag lights and special timers (new mechanic)**: sixty-second light timers for jackpot, bonus, flags (src `table_set_flag_lights`).

### Turns, UI and options

38. **Balls and players (take turns)**: three balls each, up to four players in turn, each with a saved ball count and extra-ball tally (src `MaxBallCount = 3`, `PlayerCount`).
39. **Info text box (new mechanic)**: a small text strip tells you what you just did ("tilt", "bonus", awards) and a mission box for missions (src `TTextBox`).
40. **Score display**: big digits for each player's score and the ball number, drawn in a side panel; a sprite per digit (src `score.cpp`).
41. **High scores**: a top-five table with initials entry at game end (src `high_score`).
42. **Demo mode (new mechanic)**: an attract mode plays by itself on idle (src `TDemo`).
43. **Pause and options (pause screen)**: pause, resolution, music, sound, keys (src `options.cpp`).
44. **Sounds and midi (new mechanic)**: sound effects per object and a MIDI track per mode (src `midi::play_track`, tracks 1 to 3).
45. **Light animation (new mechanic)**: lights flash, run in chains, and light groups animate forward and backward (src `TLightGroup`, `TLight`, 8 modes).

## 3. Themes and features

- A cheerful 1990s space theme: cadets, ships, ranks, missions; bright blue and orange.
- One table only (the Windows version); Full Tilt added two more tables (Wikipedia), not in scope.
- Sound: bleeps, voiced lines, three MIDI songs.
- Modes: normal play, demo, one to four players.
- Our reading: a fantasy-themed table replaces the space theme (section 7).

## 4. Level layout and count

- **One table**, fixed, about 600 x 416 units on screen in the original (memory), tall rather than wide.
- **Zones** (counts from the source): launch lane (1), upper field with bumpers (7) and rollovers, two side ramps or rails (1 launch ramp + 1 chute), a mid-field row of three wormhole sinks, three target banks (booster, medal, multiplier), mission and hazard targets (3 + 3 + 3), a hyperspace hole, a gravity well and a black hole kickout, flag spinners (2), rebounders (4), two lower flippers, outlanes (2) and return lanes (2), a drain (1).
- **Pacing**: the lower half is reaction play, the upper half is rule play; missions give 1 to several minutes of focused play.
- **Progression**: ranks, ball by ball; no levels.
- **Run length**: a three-ball game of about 5 to 15 minutes (memory).
- The layout is recorded as style, rules and counts only; our table is a new drawing with the same kinds and counts of parts.

**Units in play order** (the original's own units; sources in section 10). There is one table and no levels; the units are the mission tiers and the rank steps a player climbs on that one table, in the order they come:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | First ball, learning the table (one table, no place) | 1 ball, the whole table | 2-4 minutes (memory) | plunger and skill-shot gates, flippers, bumpers, slingshots, rollovers, the first target bank |
| 2 | First mission tier (four missions at 10,000 each) | 4 missions, lowest ranks | 5-15 minutes (memory) | mission select by three targets and the launch ramp, fuel bar, mission timers, lit arrows |
| 3 | Middle mission tier (nine missions at 20,000 each) | 9 missions, middle ranks | 30-60 minutes over several games (memory) | part-missions that chain, wormhole locks, the hyperspace hole levels, jackpot |
| 4 | Top mission tier (four missions at 30,000 each) | 4 missions, top ranks | several hours over many games (memory) | multiball after three locks, the gravity well and black hole, the ×10 multiplier |
| 5 | Rank ladder end (rank nine of nine) | whole table | many hours (memory) | no new parts; the middle-circle lamps all lit for the last rank |

The table is an abstract playfield seen from above: no kind of place applies.

**Unit 1 for our build**: one three-ball game on the one table reaching the first mission tier, about 5-15 minutes.

## 5. Everything with AI

There is no enemy or creature in this game. The only "AI things" are: the other players in a multiplayer game (turn
takers), the demo bot, and the auto-play helper for tests.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Second to fourth human players (hot-seat) | They take turns; each owns three balls and an extra-ball tally; the table state (lights, missions) is per player | **Bot player** (no model): plays the plunger and flippers itself; see below |
| A2 | Demo mode player | Plays the table by itself in attract mode; flips the flippers on a timer and shoots at lit targets (src `TDemo`) | **Attract bot**: same bot, at lower skill |

How a bot must play (replaces A1 and A2): plunger pulled to a randomised strength each ball (full 10-90%); each frame it
reads the ball's predicted flipper-contact time, fires the correct flipper when the ball enters its swing zone with 20-50 ms
jitter; preference order: skill-shot gates, ramp when a mission is lit, then the lit target bank; nudges rarely and never
past a tilt count of 0.8; holds a ball with a flipper on a lit hole about 1 s to line up; it loses on average a ball every
1 to 3 minutes at normal skill. It scores like a human at normal level; skill set by a tuning value.

No other creatures: no score is given for them. If our adaptation wants a visible character, it can be a cheerful
"table keeper" model (new model: little clockwork owl) that reacts to events in the text strip.

## 6. Goals and achievements

- **Goal**: score as high as possible over three balls; rank up; complete missions; chase a high score.
- **Win**: none (score-attack). **Lose**: last ball drained.

**Unit 1 must-complete** (each one a check can tell is done):
- Launch a ball with the plunger and hit a skill-shot gate.
- Complete one pop-up target bank (three of three).
- Select a mission and finish it before its timer or the fuel runs out.
- Score at least 100,000 points in one game (memory as a fair bar).
- Play all three balls to the end and see the score and high-score table.

- **Achievement kinds**:
  1. Score 1,000,000.
  2. Score 10,000,000.
  3. Score 100,000,000.
  4. Complete a mission.
  5. Complete five missions in one game.
  6. Reach the middle rank.
  7. Reach the top rank.
  8. Light all three multiplier lamps.
  9. Reach a ×10 multiplier.
  10. Lock three balls and start the multiball.
  11. Score a skill shot of 75,000.
  12. Collect an extra ball.
  13. Collect a jackpot.
  14. Reach the top level of the hyperspace hole.
  15. Finish a ball without using flippers (bumpers only).
  16. Survive a tilt warning without tilting.
  17. Play four players in one game.
  18. Win with the highest score of four.
  19. Keep a ball alive for two minutes.
  20. Bank a bonus of 1,000,000.
  21. Finish the first mission of a game.
  22. Win a skill shot on the first ball.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, "Space Cadet" and every text on the table | Our own title and strings in the prompt record |
| Mission names, mission texts and the story of each | Our own mission set (kinds: training, timed hunt, rescue, defend, escape) |
| Rank names (nine) | Our nine ranks from a fantasy-guild ladder |
| The table's artwork, bumper and ramp shapes | Our table drawing; same counts, different shapes |
| Voice lines, sound effects and MIDI songs | Our own sounds and loops |
| The exact lane, target and ramp arrangement | A new arrangement with the same kinds and counts |
| The company name, bundled-with-a-system context | None used |
| Mission-to-mission chain (which follows which) | Our own chain |

Not-allowed list for a building agent: the table drawing and part positions; mission names and texts; rank names; voice and music; the
cockpit-like decoration; any exact score table beyond the generic numbers in section 2 (use them as defaults only).

## 8. Match against what we already have

Base: none. We have no rigid-body physics, no rolling balls, no flippers (WHAT_WE_HAVE section 1: "No rigid bodies,
no bouncing, no rolling"). The nearest base is the walking sim for a fixed scene and one text label, and its HUD is one
text block. Everything is mostly zero. A pinball needs a new 2D physics base.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Rolling ball with height | none | 5 | Needs a new rigid ball |
| 2 Table slope gravity | sandbox gravity 26 | 20 | A constant exists; not along a slope |
| 3 Physics step | 60 steps a second | 40 | Step exists; continuous collision missing |
| 4 Edge collisions | `move_and_slide` for a capsule | 15 | Ball vs line segments missing |
| 5 Rebounders / slingshots | none | 5 | New |
| 6 Bumpers | none | 5 | New |
| 7 Flippers | none | 0 | New |
| 8 Flipper control | keys | 40 | Keys exist |
| 9 Plunger | none | 0 | New |
| 10 Ball feed | none | 10 | Timer |
| 11 Nudge | none | 0 | New |
| 12 Tilt counter | none | 0 | New |
| 13 Tilt lock | none | 0 | New |
| 14 Ball drain | fall out of world | 20 | Trigger zone |
| 15 Kickback | none | 0 | New |
| 16 One-way gates | none | 0 | New |
| 17 Ramp and chute | none | 0 | New |
| 18 Kickout holes | none | 0 | New |
| 19 Wormhole sinks | none | 0 | New |
| 20 Spinner flags | none | 0 | New |
| 21 Pop-up target banks | none | 0 | New |
| 22 Solo targets | none | 0 | New |
| 23 Rollovers | `goal` and gate triggers | 15 | Zone trigger exists |
| 24 Blocker | none | 0 | New |
| 25 Gravity well / black hole | none | 0 | New |
| 26 Score multiplier | none | 5 | Counter |
| 27 Bonus | none | 5 | Counter |
| 28 Jackpot | none | 5 | Counter |
| 29 Hyperspace hole | none | 0 | New |
| 30 Skill shot | none | 0 | New |
| 31 Reflex shot | none | 0 | New |
| 32 Lock and multiball | none | 0 | New |
| 33 Extra ball | none | 5 | Counter |
| 34 Missions | achievements, stats | 20 | State machine new |
| 35 Fuel | hunger bar | 25 | A drain bar exists |
| 36 Rank ladder | experience level | 40 | Level counter |
| 37 Light timers | none | 10 | Timers exist |
| 38 Balls and players | none | 5 | New |
| 39 Info text box | HUD text label | 55 | Label exists |
| 40 Score display | HUD text | 40 | Text draw |
| 41 High scores | `achievements.json` | 20 | Save file idea |
| 42 Demo mode | auto-player | 20 | Bot exists but not for pinball |
| 43 Pause and options | pause menu | 75 | Reuse |
| 44 Sounds and midi | 54 sound ids | 60 | Need hit, bumper, ramp sounds; one music loop |
| 45 Light animation | unshaded glow parts | 25 | Need many switchable lamps |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Other players (bots) | sandbox bot goal loop | 10 | Goal loop idea only |
| A2 Demo bot | walking-sim bot | 10 | New bot |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| One fixed table | fixed level record | 25 | A new top-down scene |
| Table view from above and tilted | `cam.offset` above | 50 | Camera exists |
| Three balls, four players | none | 5 | New |
| Rank progress | achievements | 35 | Reuse |
| Sounds | `sounds.json` | 60 | Add sounds |
| PS1 look | PS1 renderer | 85 | Fits |
| Mission tiers and ranks in play order | achievements, stats | 15 | A tier table read by the mission state machine (34, 36) |

Counts: 45 mechanics, 2 AI things, 7 features = 54 rows. At 80 or more: 1 of 54 (1.9%): the PS1 look.

## 9. To build (everything under 80)

Code, ordered by what it unblocks:
1. **2D rigid-ball physics on a tilted table**: a ball with a radius, gravity along a slope, collisions against line segments and circles with elasticity and smoothness, continuous detection (mechanics 1-5, lifts 14 and 16).
2. **Flippers and plunger** with swing-speed transfer to the ball (7, 8, 9, 10).
3. **Table parts**: bumpers, slingshots, spinners, kickers, sinks, one-way gates, ramps, targets and rollovers as table objects that send a message to a rule layer (6, 15-25).
4. **Rule layer** (a small state machine of lights and counters): multipliers, bonus, jackpot, hyperspace, skill shot, mission, rank, lock and multiball, extra ball (26-37, and the mission-tier feature row).
5. **Nudge and tilt** (11, 12, 13).
6. **Turn system** with up to four players (38) and bot players (A1, A2).
7. **UI**: score digits, text strip, high-score entry (39-41).
8. **Sounds, light animation** (44, 45).
Model / art: a new table drawing; bumper, ramp and flipper models; a sprite or model for each lamp. picture wanted: the table's flipper and lane arrangement as the style reference for part counts (do not copy positions).

## 10. Not verified

- Looked up: the SpaceCadetPinball source on GitHub (score arrays, multipliers, caps, nudge and tilt, plunger, kickback and kickout timers, ball count, player count, control flow of missions, hyperspace, wormholes, targets, multiball) and Wikipedia's Full Tilt page (release, nine ranks, table features, fuel rule, multiball, Windows bundling).
- Not found in source (live in the game's data file): ball radius, flipper angles and speeds, bumper strength, true table slope, light layout positions, mission goals and texts. Marked (memory).
- Still from memory: table size on screen, run length, bot play figures, which of the 17 missions have part-missions, the exact number of rollover lights per lane, the existence of other flippers beyond the left and right.
- Source ambiguity: the 17-entry mission award list is a score table; the mission count itself was read from a dispatch switch with more states than missions (part missions).
- Trademark flag: this is a bundled system game; the owner decides whether the space-cadet theme must be dropped entirely. We assume yes (section 7).
- Deepen pass (30 Nov 2026): no new lookup; the unit table is built from the source's mission award split (4 / 9 / 4) and Wikipedia's nine ranks already cited above. New (memory): the minutes for every unit row, which ranks go with which mission tier, the 100,000 unit 1 score bar.
