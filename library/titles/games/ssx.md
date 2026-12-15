# Breakdown: SSX (2000, Race and Showoff, single and multiplayer; PS2 launch edition)

Facts came from Wikipedia (SSX 2000 page and series results) and web-search summaries of guide pages for the sequel.
Numbers not found are marked "(memory)" and listed in section 10. Other riders are AI. This is the first game only.

## 1. Core idea

A snowboard downhill game: race a short course against AI riders or score points with tricks in a trick contest.
Doing tricks in the air fills a boost meter that you spend on speed. What cannot go: downhill snow terrain with jumps
and rails, the trick-for-boost trade, and rivals who bump and race you.

## 2. Mechanics

- **Camera and view**: Third-person chase camera behind and above the rider (memory).
- **Movement**: Downhill gravity slide; steer left and right; edge to turn; crouch for speed and jump (memory). No walking.
- **Jumps and air control**: Launch off kickers, spin in the air, land on snow; bad landings cause a wipe-out (memory).
- **Tricks**: Grabs and flips by button and direction in the air (memory); bigger, more extreme tricks score most (looked up).
- **Boost meter**: Tricks fill a boost meter that gives extra acceleration (looked up). The "Tricky" meter and "Uber Tricks" are from the sequel, not this game (looked up).
- **Rails and grinds**: Courses have rails; grinding scores and keeps speed (looked up that courses contain ramps, rails and jumps).
- **Collisions**: Riders bump each other and scenery; a hit slows or wipes out (memory).
- **Race mode**: Reach the bottom first against AI riders (memory number of riders: about 5-7); timed medals (looked up that modes are race and trick).
- **Showoff (trick) mode**: Score points by tricks down a course in a time or run limit (looked up general description).
- **Freeride**: Practice or explore courses with no opponent (looked up).
- **Riders and unlocks**: 8 riders, 4 available at the start, each of the first four gold medals unlocks one more in a fixed order (looked up).
- **Medals**: Gold, silver and bronze by finishing place or score (memory for exact thresholds).
- **Difficulty**: A few difficulty tiers (memory).
- **Board and gear**: Upgrade of boards or stats unlocked by medals (memory).
- **Multiplayer**: Split-screen race and trick modes (looked up: single and multiplayer).
- **Pre-jump wind-up**: Holding crouch before a kicker stores a spring that adds height, but the rider must stop steering well before the lip, so the line must be set early (looked up: reviewers complained about this; the hold time is memory, about 0.5-1 s).
- **Landing quality**: A landing flat to the slope keeps speed; landing sideways, on a rail end or upside down slows or wipes out (memory).
- **Trick set per rider**: Each rider has a unique trick list; only 4 tricks are open at the start and the rest unlock with progress (looked up from a game-page summary).
- **Rider stats**: Each of the 8 riders has strengths and weaknesses (speed, edge grip, air, trick skill) and a boarding style (looked up that they differ; the stat names and values are memory).
- **Trick scoring**: Points depend on trick kind, spin amount and air time; bigger and more extreme tricks score most; many tricks defy real physics (looked up); chaining several tricks in one jump multiplies the total (memory).
- **Boost spending**: A held button spends the meter for a speed burst; a meter that fills to full allows a longer burst; the meter drains while used and refills only from tricks (looked up that tricks fill it; spend rule memory).
- **Edging and carving**: Hard turns bleed speed, light turns keep it; a straight tuck is fastest (memory).
- **Grind balance**: On a rail the rider must keep centred; leaning too far falls off; grinding scores in showoff and adds boost (memory).
- **Pushing rivals**: A rider can shove an opponent off the route (looked up); a hard hit off a ramp edge or into scenery wipes the other rider out (memory).
- **Wipe-out and recover**: After a crash the rider is back on the board after about 2-3 s (memory), at the spot with no speed, losing time and boost keeps (memory).
- **Course bounds**: Edges are lined by cliffs, trees and fences; leaving the course is blocked or a fast reset (memory).
- **Career structure**: A world-circuit career with training, showoff and race entries per course; later courses open after a medal on the one before (looked up from cheat guides; sources disagree on which course needs what).
- **Two-player play**: Two humans on one console split the screen in a race (looked up: two players on one console).
- **Saving and UI**: Saves medals and unlocks to memory card (memory); HUD shows speed, boost bar, trick name and score, place.

## 3. Themes and features

- Extreme sports in a bright, loud style with a music-driven sound (memory).
- Snow slopes of different moods: urban, island, canyon, alpine, a night piste (memory; the names are original and not recorded).
- Eight riders with distinct styles and rivalries (looked up count).
- Crowd-free mountain feel: courses are open slopes with set dressing (ramps, rails, ice, trees), snowfall and sun (memory).
- Ground types: packed snow, powder, ice and rock patches change grip and speed (memory).
- Single player and multiplayer.
- PS2 launch title (looked up).

## 4. Level layout and count

- **Courses**: 8 race and showoff courses plus one secret free-ride course (memory; the sequel has 8 tracks, looked up for the sequel only).
- **Shape**: One long downhill run per course, 2-3 minutes at pace (memory), with shortcuts, alternate paths, kickers, rails, halfpipe and big-air sections; the same course runs both race and showoff (looked up each venue has both).
- **Progression**: Courses open in a fixed order as medals are earned; four gold medals open the four extra riders (looked up).
- **Gates**: Medal counts; no key items.
- **Pacing**: Easier courses first; finale is the hardest, mostly off-piste.
- **Run length**: A full medal run is 8-12 hours (memory).

## 5. Everything with AI

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Race rivals (the other 7 riders; AI chooses one of eight riders) | Ride a racing line down the course, use shortcuts at higher levels, do tricks on jumps to fill boost, boost on straights, bump the player when alongside, wipe out at random on landings (memory); rubber-banding keeps them near the player (memory) | **Sliders**: new riders from `s_*`/`h_*` bodies on a sledge: **frost mascot** [`snow_slider`], **imp rider** [`imp`], **goblin rider** [`goblin`], **yeti rider** [`yeti`] etc., each with a personality number set (speed, trick rate, aggression) |
| E2 | Showoff opponents (in trick contests) | Ride and do tricks to compete on score; mostly ignore the player (memory) | Same **Sliders** |
| E6 | Aggressive bumper rider | Steers across into the player when alongside within about 3 m and shoves; may also bump other AI; (looked up that riders push others, AI use memory) | **Sliders**: `yeti` rider, strong, high aggression |
| E7 | Shortcut taker | Picks a branch route at forks; the highest tier takes a risky shortcut at most once a run; falls more often on it (memory) | `goblin` rider |
| E8 | Trick-hungry rider (matters in showoff) | Jumps off every kicker with a spin or grab chain, often leaves the best line to hit rails and fill boost; slower in races (memory) | `h_boarder` body rider |
| E9 | Clean line rider | Holds the ideal line, rarely tricks, low wipe-out chance, spends boost on straights only (memory) | `snow_slider` rider |
| E10 | Wiped-out rider | After a crash lies still 2-3 s, stands and resumes from the spot at zero speed (memory) | Any slider |
| E11 | Catch-up control | Riders far behind get a speed bonus and riders far ahead of the player a penalty by gap (memory: about 10%) so the pack stays near the player | Slider speed multiplier by gap |
| E12 | Rail grinder | Where a rail lies on its line, jumps onto it, balances, drops at the end with a small boost gain (memory) | Any slider |
| E13 | Start-gate behaviour | All riders start together from a gate; a stronger rider gets away first, others jostle in the first 5 s (memory) | Any slider |
| E3 | Trick judges and crowd | None live | none |
| E4 | Course spectators and snow animals at the sides | Static scenery (memory) | **Bird** [`bird`], **snow_slider** as scenery |
| E5 | Ghost/replay rider for time trials | Not present in this game (memory) | none |

Rider AI summary: four skill tiers from the difficulty setting; each rider has a trick preference; AI avoids obstacles on its line, takes at most one shortcut a run at the highest tier (memory).

## 6. Goals and achievements

Win: win medals on every course, unlock all riders. Lose: finish too low for a medal or run out of time (no game over).

Achievement kinds:
1. Finish a first race.
2. Win a first gold medal.
3. Earn all medals on one course.
4. Unlock each of the 4 extra riders (4 achievements counted as one set).
5. Win a trick contest.
6. Land the biggest air on a course.
7. Grind a rail for its full length.
8. Fill the boost meter and use it fully.
9. Win a race without a wipe-out.
10. Win using no boost.
11. Find a shortcut.
12. Land three tricks in one jump.
13. Finish in first against the hardest riders.
14. Beat a trick score target.
15. Beat a time target.
16. Win a split-screen race.
17. Reach the final course.
18. Finish a run with all riders behind you.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The 8 riders' names, looks, backstories and voices | Invented riders from `s_*`/`h_*` bodies (section 5) |
| The 8 courses, each specific layout, features and names | New invented slopes by counts and style (section 4) |
| Trick names and their button inputs | Generic "grab, flip, spin" with own names |
| Music, licensed tracks, announcer voice | Our own tracks |
| Real brand boards, sponsors, logos | Invented brands |
| Series title and logo | Our own title |

Not-allowed list: any original rider, course layout or name, trick name, licensed music, any brand.

## 8. Match against what we already have

Base: **neither**. Walking sim has third-person camera and ground movement but no slope physics; sandbox has none. A snowboard game needs slope-following physics, which does not exist (WHAT_WE_HAVE: no vehicles, no rigid bodies, no physics).

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Chase camera | walking sim follow camera | 55 | Higher speed follow, FOV change missing |
| 2 Downhill slide and steering | `game.cpp _move` | 20 | Replace walk with slope slide |
| 3 Jumps and air control | jump, gravity | 20 | Launch ramps, spin |
| 4 Tricks | `hand.cpp`/clips (jump, cheer) | 10 | Trick clips and input |
| 5 Boost meter | `survival.cpp` meters | 25 | Fill-on-trick bar, speed multiplier |
| 6 Rails and grinds | none | 0 | Rail pieces and snapping |
| 7 Collisions between riders | none | 5 | Bump |
| 8 Race mode | goal and LEVEL CLEAR | 35 | Placement logic |
| 9 Showoff mode | none | 5 | Score counters, run timer |
| 10 Freeride | walking sim | 70 | Pure exploration |
| 11 Riders and unlocks | `h_*`, achievements | 40 | Unlock by medal count |
| 12 Medals | achievements | 40 | Medal thresholds as data |
| 13 Difficulty | none | 5 | Data |
| 14 Gear upgrades | items | 15 | Data |
| 15 Multiplayer split-screen | none | 0 | Bots fill extra riders |
| 16 Saving and UI | `levels.json` | 30 | Medal save and HUD bars |
| 17 Pre-jump wind-up | `mover` accel, jump | 15 | Hold-to-charge jump with a steer lock |
| 18 Landing quality | none | 5 | Angle check at touchdown |
| 19 Trick set per rider | `h_*` bodies, achievements | 10 | Per-rider trick table, unlock flags |
| 20 Rider stats | `tune.json` per record | 40 | Data per rider |
| 21 Trick scoring and chains | none | 5 | Score counter on the label |
| 22 Boost spending | `survival.cpp` meter | 25 | Button and speed multiplier |
| 23 Edging and carving | none | 10 | Speed loss by turn rate |
| 24 Grind balance | none | 0 | Rail balance state |
| 25 Pushing rivals | none | 5 | Body contact impulse |
| 26 Wipe-out and recover | `survival.cpp` hurt flash, respawn | 20 | Fall state and timer |
| 27 Course bounds | `game.cpp` fall respawn | 40 | Boxes and a reset |
| 28 Career structure | `next` chain, achievements | 35 | Course and event list |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Race rivals | walking-sim bot A* | 15 | Needs line follow and tricks |
| E2 Showoff opponents | none | 5 | Same rider AI |
| E3 Crowd/judges | none | 100 | Nothing to build |
| E4 Scenery animals | `bird`, `snow_slider` models | 75 | Static placement |
| E5 Ghost rider | none | 100 | Not in game |
| E6 Aggressive bumper | none | 5 | Contact steer |
| E7 Shortcut taker | A* in walking-sim bot | 20 | Branch choice by tier |
| E8 Trick-hungry rider | none | 5 | Trick chain on every kicker |
| E9 Clean line rider | A* walk line | 20 | Rider path along a spline |
| E10 Wiped-out rider | none | 10 | Crash timer |
| E11 Catch-up control | none | 15 | Speed multiplier by gap |
| E12 Rail grinder | none | 0 | Rail attach for AI |
| E13 Start-gate behaviour | none | 10 | Staggered start rule |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Downhill courses | worldgen terrain | 25 | Hand-built slope with props |
| F2 Course count (8+1) | records | 40 | New levels |
| F3 Ramps, rails, halfpipe | `skate_ramp`, `boost_pad` props | 45 | Physics on pieces |
| F4 Medal progression | achievements | 40 | Gates by count |
| F5 Auto-player | walking sim bot | 15 | Slope bot |

Counts: 28 mechanics, 13 AI, 5 features = 46. At 80 or more: 2 of 46 (4%) (E3, E5, both because nothing is needed).

## 9. To build (everything under 80)

### Code
1. **Slope-following rider physics**: slide, steer, carve, speed, wipe-out (2 20, 3 20, 1 55, 7 5).
2. **Trick system and boost**: air inputs, clips, bar and speed (4 10, 5 25).
3. **Rails and kickers as interactive pieces** (6 0, F3 45).
4. **Rider AI**: line follow, shortcuts, tricks, catch-up control, crash recovery, rail attach, start jostle (E1 15, E2 5, E6-E13 5-20, F5 15).
5. **Race and showoff scoring, medals and unlocks** (8 35, 9 5, 11 40, 12 40, 13 5).
6. **Split-screen or bot fill** (15 0).
7. **Rider feel set**: wind-up, landing check, edging, grind balance, push, bounds, wipe-out (17 15, 18 5, 23 10, 24 0, 25 5, 26 20, 27 40).
8. **Rider data**: per-rider stats, trick tables, scoring, career list (19 10, 20 40, 21 5, 28 35).

### Model / art
- A rider-plus-sledge model (`h_boarder` on a plank) is the only new model; invent three more rider looks. A snowboard-or-sledge prop and rider trick clips; 4 invented rider looks reusing bodies.
- `picture wanted: a downhill slope with ramps, rails and a halfpipe, for level building`.

## 10. Not verified

- Looked up: Wikipedia SSX 2000 (8 riders, 4 unlocked at start, gold-medal unlock order, race and trick modes, freeride, boost meter from tricks, PS2 launch title, dates), web-search summary of sequel pages (sequel has 8 tracks, Uber Tricks and the Tricky meter are sequel features and excluded).
- Added in the deepening pass: Wikipedia SSX 2000 page again (stats differ per rider, 4 tricks open at start, push opponents, reviewers on the pre-jump wind-up), a game-page summary on gamepressure (8 riders, split screen) and cheat-guide summaries (unlock chain by medal; sources disagree on which course unlocks which). Sources named a World Circuit with Training and Show Off, another a World Tour and Explore; the mode names are unconfirmed. GameSpot, GameFAQs and Fandom refused or gave nothing.
- From memory: camera, physics feel, trick inputs, collision rules, medal thresholds, difficulty, course count of this game (8+1), course length, rider AI details, HUD, run length.
- WHAT_WE_HAVE only; no code opened.
- Edition: first game only; no Tricky, Uber Tricks or later features included.
- Owner decision: none beyond the redesign list.
