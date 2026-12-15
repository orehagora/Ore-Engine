# Breakdown: OutRun (1986 arcade, single player)

Facts came from Wikipedia (Out Run page, first 100,000 characters) and web search summaries (Giant Bomb, Arcade Museum, a sequel description). Sega Retro refused automated reads. Numbers marked "(memory)" could not be found. Our side comes from `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

A third-person rear-view driving game against a countdown. You drive a convertible down a long road that rises, dips and bends, weave through slower traffic, and reach a checkpoint before the timer hits zero; each checkpoint adds time. At the end of every stage the road forks and you pick a side, so one run visits only some of the stages and ends at one of five destinations, each with its own ending. You also pick one of three music tracks before the start. Cannot be removed: the low rear camera that hides what is ahead, the time-limit-and-checkpoint loop, traffic you must pass, the forking road with several endings, the choice of music, and the feel of drifting through bends.

## 2. Mechanics

### Camera and view
- **Rear view, low camera**: third person behind the car, close to the ground, so the road ahead is hard to see (Wikipedia).
- **Pseudo-3D road**: the road bends, climbs and drops; hills and bends hide the traffic ahead (Wikipedia). Our version must do this with real 3D or a faked road.

### Driving
- **Steering, throttle, brake**: wheel plus two pedals on every cabinet (Wikipedia).
- **Gears**: a stick shift with two gears in the arcade (memory); the manual lists five speeds for the car (Wikipedia). Which one the arcade uses: (memory).
- **Handling model**: horsepower, torque, gear ratios and tyre grip are simulated, with help for drifting; too much grip makes the car twitchy (Wikipedia).
- **Drift**: the car slides through bends when you hold throttle and steer (Wikipedia: AI help for drifting).
- **Top speed**: about 290 km/h (memory).
- **Off-road**: grass and roadside slow the car sharply (memory).

### Traffic and crash
- **Traffic**: slower cars share the lanes; the road shape hides them (Wikipedia). Passing them is the main hazard.
- **Crash**: the design intent was no explosions on contact (Wikipedia). In the original the car spins and flips, the passenger tumbles and the car restarts slowly (memory).
- **Slowdown on contact**: speed is lost, which costs time (memory).

### Time and route
- **Countdown timer**: reach the checkpoint before it ends or the game is over (search summary).
- **Checkpoints**: each stage ends at one; reaching it adds time (Wikipedia). Starting time and bonus size: (memory).
- **Forks**: near the end of each stage the road splits into two; the full tree leads to five destinations (Wikipedia, search summary). A run visits 5 stages (search summary).
- **Five endings**: tied to the destination; some are a trophy, one is a breakdown (Wikipedia).
- **Stage total**: 15 stages across the tree is the usual figure (the search summary traced it to the sequel; memory for the original).
- **Score**: points for distance and speed (memory); finishing all stages pays a very large bonus per second left on the clock (search summary: one million points a second).
- **Music select**: three tracks to choose at the start; a fourth plays at the end screen (Wikipedia).

### Saving and UI
- **HUD**: speed readout, time, score, stage number, gear (memory).
- **No saving**; each credit is one run (memory).
- **Cabinet variants**: upright with force feedback, or a sit-down motion cabinet (Wikipedia). Our version only needs the keyboard.

## 3. Themes and features

- Sunny, relaxed holiday tone: a car with a passenger, roadside scenery that changes by stage (beach, desert, forest, snow-free hills, cities, farmland: kinds only).
- Scenery repeats in bands: palms, flat grass, billboards, tunnels, rock walls.
- Ending screens: a short picture and a score table; the good ends hand over a prize (Wikipedia).
- Modes: one arcade run. No versus mode.

## 4. Level layout and count

- Layout style: one long road drawn forward, one stage at a time; each stage a few minutes (memory), ending in a checkpoint gate and, except the last, a fork.
- Count: 5 stages per run, 15 stages in the whole tree, 5 endings (counts from sources above, the 15 is memory).
- Fork rule: at the end of stage 1, 2, 3 and 4 the road splits into a left and a right branch; branches merge into five finishing stages. How the real tree merges: (memory); ours is a new tree.
- Pacing: stage one is the gentlest, later stages are harder (tighter bends, denser traffic) on the right-hand branches (memory).
- Progression gate: the timer only. Running out ends the run (search summary).
- Run length: about 15 to 20 minutes for a full run (memory).
- Never copied: the order, shape and scenery sequence of a specific stage.

## 5. Everything with AI

Traffic is the only AI. It never hunts the player; it follows its lane at a set speed and the player passes it. There are no rivals in the original.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| T1 | Small slow cars (family cars) | Stay in a lane at a fixed speed well below the player's top speed (numbers: memory); never change lane (memory); crash on contact | **Hatch cars** [`car_taxi`, re-tinted] |
| T2 | Trucks and vans | Wider and slower; block most of a lane; same lane rule | **Cargo vans** [`van_delivery`], **pickups** [`truck_pickup`] |
| T3 | Sedans and fast cars | Faster than T1 but still slower than the player; occasional lane drift (memory) | **Road sedans** [`car_sedan`] |
| T4 | Motorbikes | Narrow, quick, appear in groups on some stages (memory) | **Bikes** [`motorbike`] |
| T5 | Buses and big rigs | Slowest and widest; a stage-specific hazard (memory) | **City buses** [`bus_city`] |
| T6 | Passenger in the player's car | Rides beside the driver; reacts to crashes and endings (cosmetic) | **Co-driver** [`s_gamer`] |
| T7 | Spawner and density | Traffic spawns ahead beyond the horizon and is removed behind; density rises on later stages (memory) | **Traffic spawner** (new code) |
| T8 | Roadside props (signs, palms, billboards, tunnels) | Static; some solid (hitting one counts as a crash) (memory) | **Props** [`palm_tree`, `billboard`, `street_lamp_city`, `cactus_saguaro`] |

Count: 8 rows.
Behaviour-pattern groups: "slow lane follower" (T1, T2, T5), "faster follower" (T3), "narrow quick" (T4), "static solid" (T8).

## 6. Goals and achievements

Goal: reach every checkpoint before the timer runs out and arrive at a final destination with a good time and score. Lose: the timer reaches zero before a checkpoint.

Achievement kinds (our words):
1. Reach the first checkpoint.
2. Reach a final destination.
3. Reach every final destination (across runs).
4. Finish a run with more than 30 s unused.
5. Pass a whole traffic pack without touching one.
6. Drift round a hard bend without losing speed.
7. Finish a stage without a crash.
8. Finish a run without a crash.
9. Reach top speed.
10. Take a left fork, then a right fork.
11. Choose each of the three songs.
12. Cross a stage on the grass edge only.
13. Score target reached.
14. Get a best time on each stage.
15. Finish after a crash at the last second.
16. Beat the timer by a full gear change down.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title and logo | A new name such as "Sunstrip Run" (record) |
| The red real-brand sports car | A new generic convertible [`car_sports`], other colour (record) |
| The couple in the car | New pair: [`s_gamer`] and a second body such as [`s_hero`] |
| The three songs and the end-screen song | New original songs; no melody from the original (music) |
| Stage designs, order, scenery sequence, fork tree, destinations and endings | New five-destination tree with our own scenery order and endings |
| Real-brand traffic vehicles | Section 5 models |
| Cabinet and shift-stick art | None needed |
| Sound effects, voice | Our own sound ids |

Not-allowed list for a building agent:
- the car's brand or shape, the title, logos, characters;
- the songs, their names and melodies;
- the stage order, fork layout, scenery order and the endings;
- real vehicle brands on traffic.

## 8. Match against what we already have

Base: walking sim (third-person camera, flat ground, a goal). Vehicles are not built at all: "Every vehicle, ball or physics game scores 0-10 here."

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Rear chase camera | third person follow camera, fixed offset | 50 | Place behind the car, raise sensitivity to speed |
| M2 Pseudo-3D road with hills and bends | smooth endless ground sheet | 25 | A road ribbon with curve and slope data |
| M3 Steering, throttle, brake | walk movement only | 10 | A car controller from scratch |
| M4 Gears | none | 0 | Gear table |
| M5 Drift handling | none | 0 | Slip model |
| M6 Top speed and speed readout | none | 5 | New HUD number |
| M7 Off-road slowdown | none | 10 | Road width test |
| M8 Crash and spin | knockback on the player | 15 | Spin state, timer penalty |
| M9 Countdown timer | none in walking sim | 10 | Text label counting down |
| M10 Checkpoint adds time | gates found, goal | 30 | Gate reward |
| M11 Fork choice | gates only; `next` level chain | 25 | Branch table of records |
| M12 Five endings | `next`, LEVEL CLEAR | 20 | Five end records |
| M13 Score and per-second bonus | text label | 10 | Score counter |
| M14 Music select | music loops (two) | 15 | Selection screen |
| M15 HUD | text label only | 15 | Speed, time, score, gear |
| M16 Pause | pause menu | 80 | Works |
| M17 Saving | level reached only | 40 | Not needed |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| T1 Hatch cars | `car_taxi` model; no vehicle AI | 25 | Lane follower |
| T2 Cargo vans, pickups | `van_delivery`, `truck_pickup` | 25 | Same follower, wider hit box |
| T3 Road sedans | `car_sedan` | 25 | Faster follower |
| T4 Bikes | `motorbike` | 25 | Narrow follower |
| T5 City buses | `bus_city` | 25 | Slow wide follower |
| T6 Co-driver | `s_gamer` actor | 40 | Seated, cosmetic |
| T7 Traffic spawner | sandbox spawn pool | 20 | Ahead-of-horizon spawn |
| T8 Roadside props | many props exist | 80 | Place along the road ribbon |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Five-stage run | level chain | 35 | Five records |
| F2 15-stage tree | level chain, no level select | 20 | Branch table |
| F3 Scenery bands | endless world biomes | 40 | Scenery per stage |
| F4 Convertible car model | `car_sports` | 85 | Use as is, recolour |
| F5 Third-person TV fit | 276 x 191 | 85 | Fits |
| F6 Sound | footstep, ui, level_clear, game_over, music | 35 | Engine and tyre sounds new |
| F7 Achievements | data lists | 50 | Time, crash counters new |
| F8 Auto-player | A* walking bot | 5 | New driving bot |
| F9 Ending pictures | none | 0 | Small 2D scenes |

Counts: mechanics 17 + AI 8 + features 9 = 34 rows. At 80 or more: 4 of 34 (12%): M16 pause, T8 props, F4 car model, F5 picture fit.

## 9. To build (everything under 80)

### Code
1. Car controller: steering, throttle, brake, gears, drift, top speed, off-road slowdown, crash spin: lifts M3-M8, M2.
2. Road ribbon with curves, hills, branches, checkpoints and forks, fork tree and end records: M2, M10-M12, F1, F2.
3. Timer, score, HUD: M9, M13, M15.
4. Traffic followers and spawner: T1-T5, T7.
5. Music select and end screens: M14, F9.
6. Driving auto-player and its achievement counters: F7, F8.

### Model / art
- Roadside scenery bands: five biomes, tunnels, billboards.
- Original songs (three plus end) and engine sounds.
- Convertible re-skin, co-driver pose in seat.
- picture wanted: a rear-view road frame at 276 x 191 with timer, speed and a fork sign.

## 10. Not verified

- Looked up: Wikipedia (rear view, five-speed manual note, timer, checkpoints add time, fork to five destinations, five endings, three selectable songs and a fourth for the end screen, cabinet types, handling model and drift help); search summaries (a run has 5 stages, one million points a second left at the end, game over on timer end). Sega Retro refused; the 15-stage count traces to a sequel's description, so it is marked memory.
- Still from memory: starting time, bonus per checkpoint, number of gears used in the arcade, top speed, crash details, traffic speeds and lane rules, score rules, HUD layout, run length, scenery of each stage, off-road slowdown.
- Flag for the owner: the road, fork tree and endings are replaced, but the fork-to-five-endings structure is kept as a mechanic.
- Scores from WHAT_WE_HAVE only; no vehicle code exists, so the base is a stretch for this game.
