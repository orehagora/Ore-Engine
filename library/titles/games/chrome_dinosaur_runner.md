# Breakdown: Chrome Dinosaur Runner (2014, single player; the browser's offline game, version as of the Chromium 106 source)

Facts came from Wikipedia, a freeCodeCamp write-up, and the Chromium source file `components/neterror/resources/offline.js` read from chromium.googlesource.com. raw.githubusercontent.com answered 429 and was not read again. The Cutting Room Floor and Fandom were not used. Numbers marked "(memory)" were not confirmed.
Edition: the endless runner as released September 2014, with the 2015 pterosaurs, the 2018 save of the high score and the birthday easter egg. Later browser additions (a gamepad, a text-to-speech cue, a "Dinosaur" 2020 mode in a few builds) are left out.

## 1. Core idea

A one-button endless runner. A small dinosaur runs right across a desert at a speed that creeps up forever; you jump over cacti and, once the speed is high enough, duck under low flying pterosaurs. One hit ends the run and one press starts the next. What cannot go: the single-input rhythm, the speed that rises without a cap until a ceiling, the instant restart, and the score that is just distance.

## 2. Mechanics

| # | Mechanic | How it works |
|---|---|---|
| M1 | Side view | Fixed camera, one screen of 600 x 150 px (source default size). |
| M2 | Auto-run | The dinosaur stays at x = 50 px and the ground scrolls left. |
| M3 | Jump | Space or Up arrow (or a tap) jumps; initial velocity -10 px/frame, gravity 0.6 px/frame^2 (source and freeCodeCamp); peak about 83 px, about 0.28 s up (freeCodeCamp). |
| M4 | Variable jump | A short press and a long press both give the full jump in the normal config (min and max height are both 30 in the source's config); the key being released early stops the rise (memory). |
| M5 | Duck | Down arrow ducks: the body is 59 x 25 px instead of 44 x 47 (source). |
| M6 | Fast fall | Down in the air multiplies the fall speed by 3 (source: 3; Wikipedia: falls faster). |
| M7 | Speed ramp | Start 6 px/frame; add 0.001 per frame; cap 13 px/frame (source normal config; freeCodeCamp: about 360 to 780 px/s). |
| M8 | Score | Distance in pixels times 0.025 (freeCodeCamp: 0.025). |
| M9 | Score flash | The number flashes at every 100 points (freeCodeCamp). |
| M10 | High score | Saved after November 2018 (Wikipedia). |
| M11 | Obstacle spawn gap | A gap grows with speed: roughly obstacle width x speed + 0.6 x the type's minimum gap, plus randomness (source gap coefficient 0.6; freeCodeCamp). |
| M12 | First clear time | 3000 ms before the first obstacle (source CLEAR_TIME 3000). |
| M13 | Cluster obstacles | Up to 3 cacti side by side (source MAX_OBSTACLE_LENGTH 3). |
| M14 | No same type thrice | The same obstacle type cannot appear more than twice in a row (source MAX_OBSTACLE_DUPLICATION 2). |
| M15 | Collision | Two-stage hit test: a loose outer box, then boxes inside it (running dino has 6 boxes, ducking has 1 long box; source). |
| M16 | Game over | On any hit the run stops; a panel and restart icon show; a restart delay of about 750 ms stops accidental restarts (freeCodeCamp: 750 ms; source panel animation 875 ms). |
| M17 | Instant restart | Press jump to run again with no loading. |
| M18 | Day and night | Switches to night at 700 points (source INVERT_DISTANCE 700) and back, with a 12 s fade (source INVERT_FADE_DURATION 12000); stars and a moon appear at night; the dark-mode setting picks the start colours (Wikipedia). |
| M19 | Clouds and ground | Clouds drift at speed 0.2 with at most 6 on screen (source: 6, 0.2); the ground is a bumpy strip repeated (memory). |
| M20 | Intro | The dinosaur blinks idly (blink about every 7 s, up to 3 blinks, source) and on the first press runs in over 1.5 s (source INTRO_DURATION 1500). |
| M21 | Sound | A short jump sound, a hit sound, and a ping at each 100 points (memory; Wikipedia silent on sound). |
| M22 | Slow mode | A second config (speed 4.2, cap 9) for accessibility (source slowConfig). |
| M23 | Mobile speed boost | 1.2 times speed on mobile (source MOBILE_SPEED_COEFFICIENT 1.2). |
| M24 | Birthday easter egg | In 2018 a cake sat in the desert; eating it gave a party hat (Wikipedia). |
| M25 | Offline link | The game is the page shown when the network is down (Wikipedia). |

The game is single-screen, so the 25-mechanic floor does not apply; the list is kept short on purpose.

## 3. Themes and features

- Pixel desert in one grey tone with a dark-mode inversion.
- A T-rex mascot that is a symbol of "no network".
- Cacti, flying reptiles, clouds, moon and stars.
- Endless mode only; no levels, no story.
- Keyboard, tap and (in some builds) a gamepad.

## 4. Level layout and count

- **Style**: one endless horizontal strip; no levels. Nothing is a copy of a level.
- **Count**: 1 mode, 1 screen, 3 obstacle groups, 2 colour schemes (day, night).
- **Pacing**: easy cacti at speed 6; clusters of small cacti once speed passes 4 (freeCodeCamp: 4); large-cactus clusters above 7; pterosaurs above 8.5 (freeCodeCamp, not confirmed in source); night at 700 points.
- **Run length**: seconds to about 7 minutes; the cap speed of 13 is reached after 7000 frames (about 117 s), from the formula (6 + 0.001 x frames = 13).
- **Our layout rule**: one endless track; same pacing curve; no copy of the sprite art.

## 5. Everything with AI

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Small cactus | 17 x 35 px (freeCodeCamp), cluster-eligible from speed 4, minimum gap 120; stands still on the ground; 3 hit boxes. | **Barrel urchin**: low round spiky barrel on the ground [`cactus_barrel` prop, no creature needed]. |
| E2 | Large cactus | About 25 x 50 px (memory), clusters from speed 7; stands still. | **Tall urchin**: tall ribbed spine post [`cactus_saguaro`]. |
| E3 | Pterosaur | Appears from speed about 8.5, never in groups, three heights (memory: 100, 75, 50 px), flies left a little faster than the ground (speed offset 0.8, freeCodeCamp); 5 hit boxes; wings flap. | **Gull-moth**: a big pale moth in a grey tone [`bat` retinted; fits the "flying low" role]. |
| E4 | The dinosaur (player) | One character, run, jump, duck, blink. | **Hound runner**: a small running dog or lizard [`snow_slider` is a stand-in; wanted: new model of a small biped runner]. |

No allies or merchants exist.

## 6. Goals and achievements

Win: none (endless). Lose: any hit ends the run. Goal: a higher distance.

Achievement kinds (our words): 1. First jump. 2. Pass 100 points. 3. Pass 500. 4. Pass 700 and see night. 5. Pass 1000. 6. Pass 2000. 7. Reach top speed. 8. Duck under a flier. 9. Clear a cluster of three. 10. Run 60 s. 11. Run 120 s. 12. Beat your best. 13. Fast-fall onto the ground. 14. Run a full night and day. 15. Pass 100 points without jumping early.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The T-rex sprite and its pixel art | New small runner (section 5, E4) |
| The cactus and pterosaur sprites | Our urchins and gull-moth (E1-E3) |
| The offline page and its Chrome branding | A plain "no signal" start text of our own |
| The sound effects | Our `jump`, `hit`, `level_clear` sounds |
| Birthday cake easter egg | Skip |

Not allowed for a building agent: the original sprites, sounds and the Chrome and Google names.

## 8. Match against what we already have

**Read first:** the base is the walking sim in side-scroller form (`mover.lock` pins one axis, `cam.offset` to the side). No record uses it yet, and no obstacles, speed ramp, score or restart loop exists.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Side view | `cam.offset` to the side | 50 | Untried; no bounds |
| M2 Auto-run | walking sim mover | 20 | New: forced speed |
| M3 Jump | `mover.jump`, gravity | 80 | Data change to a fixed 83 px arc |
| M4 Variable jump | none | 20 | New |
| M5 Duck | no crouch | 5 | New |
| M6 Fast fall | none | 5 | New |
| M7 Speed ramp | none | 10 | New rising speed |
| M8 Score | none (no counters in HUD) | 5 | New distance counter and label |
| M9 Score flash | HUD text label | 20 | Text flash is new |
| M10 High score | `achievements.json` per prompt | 30 | Store a number |
| M11 Gap by speed | none | 0 | New spawn rule |
| M12 First clear time | none | 0 | New |
| M13 Clusters | none | 0 | New |
| M14 No same type thrice | none | 0 | New |
| M15 Collision | box solid hits | 45 | Needs trigger boxes, not solids |
| M16 Game over | LEVEL CLEAR text, KNOCKED OUT | 30 | New fail text and delay |
| M17 Instant restart | NEW GAME menu | 30 | New |
| M18 Day and night | sandbox clock only | 25 | Not in walking sim; invert tint is new |
| M19 Clouds and ground | prop scatter | 30 | Scroll is new |
| M20 Intro | loading screen | 25 | New |
| M21 Sound | `jump`, `hit`, `level_clear`, `coin` | 80 | Existing sounds fit |
| M22 Slow mode | pause options | 20 | New option |
| M23 Mobile boost | none | 0 | Skip |
| M24 Easter egg | none | 0 | Skip |
| M25 Offline link | n/a | 0 | Skip |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Small cactus | `cactus_barrel` prop | 40 | Prop exists; hazard rule new |
| E2 Large cactus | `cactus_saguaro` prop | 40 | Same |
| E3 Pterosaur | `bat` flyer model | 30 | Fly-by rule new |
| E4 Dinosaur | walking sim body | 30 | New runner model and ducking pose |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Endless strip | endless world | 50 | Needs one-axis lock |
| F2 Pacing curve by speed | none | 0 | New |
| F3 Night inversion | none | 10 | New |

Counts: mechanics 25 rows, AI 4, features 3, total 32. At 80 or more: 2 of 32 (6%).

## 9. To build (everything under 80)

Code:
1. Endless runner mode: forced speed, rising ramp, spawner with the gap rule and the cluster and repeat limits (M2, M7, M11-M14, F1, F2).
2. Score, high score, game over and instant restart (M8-M10, M16, M17).
3. Duck and fast fall; trigger-box collision (M5, M6, M15).
4. Day-night inversion at 700 points (M18, F3).
5. Flier hazard (E3).

Model / art:
- A small runner with duck pose (E4); picture wanted: a simple grey side-view desert for the look.
- Moth and urchin retints (E1-E3).

## 10. Not verified

- Looked up: Wikipedia (controls, release, 2015 pterosaurs, 2018 high score and easter egg, night mode); the Chromium source (config values, sizes, collision boxes, clear time, night distance); freeCodeCamp (score factor, flash at 100, pterosaur minimum speed 8.5, small cactus size, restart 750 ms).
- From memory: large cactus size, pterosaur heights, sounds, clouds shape, early-release jump rule, endless run length.
- Not run: no code opened; match relies on the digest.
- Doubt: source and freeCodeCamp differ on jump velocity in some versions (12 in an older file, -10 now); the version here uses -10.
