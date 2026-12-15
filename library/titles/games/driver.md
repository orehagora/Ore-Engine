# Breakdown: Driver (1999, single player; the first game only, not Driver 2)

Facts from Wikipedia (game and series articles), Push Square's review, a GamePressure retrospective, and web-search summaries (GameSpot, an archived manual line). Driver 2 added on-foot play and more cities: none of that is used here. Our side comes from `library/titles/WHAT_WE_HAVE.md`.

## 1. Core idea

A 1970s-style car-chase game: you are a getaway driver in a big city, and each mission is a driving job (A-to-B on a timer, chase a car, tail a car without being noticed, escape police). Cars have real weight and soft suspension, handbrake turns are the skill, every car (including traffic) can be wrecked, and the police react to how badly you break the law. Without the heavy, drift-friendly driving, the felony meter that makes police harder, the damage bar that ends the job, and the open city with traffic, it stops being this game.

## 2. Mechanics

**Camera and view**
- M1 **Chase camera** behind the car (Wikipedia describes the game as 3D; camera numbers: memory).
- M2 **Director mode**: after a mission, a replay from many outside camera angles; replays can be saved and edited into a chase film (GamePressure, Push Square).
- M3 **Inside-car view**: memory (a cockpit camera exists in the original; unconfirmed).

**Driving**
- M4 **Driving model**: heavy, soft suspension (body sways), strong drift on handbrake, burnout starts (GamePressure). Speeds and masses: memory.
- M5 **Handbrake turn / 180 / 360 spin**: needed in the tutorial (GamePressure).
- M6 **Reverse and braking**: the tutorial uses reverse into a 180-degree turn and braking to a stop before a wall (GamePressure).
- M7 **Car damage model**: wrecking a car lowers its performance and adds to a damage bar; severity of the crash sets how much is added; a full bar fails the mission (Push Square, archived manual line). Visible dents and lights breaking: memory.
- M8 **Destructibles**: bollards and street posts fly away when hit (GamePressure).

**World and traffic**
- M9 **Four open cities** built on grids with straight roads and right-angle turns (Push Square). Sizes: memory.
- M10 **Traffic**: civilian cars on the road that follow lanes, stop at lights, and are damaged by crashes (GamePressure: every vehicle has damage). Density: memory.
- M11 **Day and night**: night drives exist in the story (GamePressure). Weather: memory (none).
- M12 **Pedestrians**: memory (none in the first game).

**Law and failure**
- M13 **Felony meter**: every collision with police and every law-break raises it; higher meter means stronger police response (Push Square). Law-break list and fill amounts: memory.
- M14 **Police response**: officers drive aggressively and head straight for you once they see you at any speed; roadblocks that you must crash through (taking damage); they chain attacks (Push Square).
- M15 **Mission timer**: many missions have a time limit (Push Square).
- M16 **Fail and retry**: wrecked car or timer or full felony fails the job; restart the mission (Push Square).

**Missions**
- M17 **Training**: a first 60-second test in an empty underground car park: tire-squeal start, hit a target speed, brake before a wall, reverse through a 180, circle, slalom between pillars, handbrake turn, finish with a 360 spin (GamePressure, Push Square). Can be skipped to the story in the original (memory).
- M18 **Story missions**: nearly 50 (GameSpot via search summary), spread over four cities in a set order Miami, San Francisco, Los Angeles, New York (GamePressure). Mission kinds: reach a point on a time limit, chase a target car, tail a car, deliver a vehicle undamaged, act as getaway driver for a robbery (Push Square, search summaries).
- M19 **Choice of missions** at some points in the story, with no change to the plot (Push Square).
- M20 **Free roaming** ("Take a Ride", name from memory): drive any city with no job (Push Square describes roam).
- M21 **Bonus games** opened after the story: skill drives (GameSpot via search summary). Which ones: memory (the original has a police-escape game, a survival game and a time-pressure game: names and rules memory).
- M22 **Bonus city**: a fifth small city reachable by cheat or unlock, no missions (Wikipedia).
- M23 **Direction aid** (arrow or compass to the target): memory.

**Saving and UI**
- M24 **HUD**: damage bar, felony bar, timer, speed (user review in search summary names damage, felony and timer).
- M25 **Saving**: story progress and saved replays on a memory card (Push Square mentions replays; format memory).

## 3. Themes and features

- 1970s car-chase film tone (Wikipedia names classic chase films): undercover cop working for criminals, double life.
- Four American-style cities, each with its own colours and street layout, but all grid streets (Push Square).
- Missions mix quiet driving ("do not attract attention") and flat-out chases.
- Night driving in some missions.
- Replay film-maker as a feature in its own right.
- Short 60-second hard opening test, widely disliked.

## 4. Level layout and count

- **Cities**: 4 story cities plus 1 small bonus city (Wikipedia). Each is a street grid with highways, a few bridges or parks, back alleys and a car park for the driving test (parking lot from GamePressure; others memory).
- **Missions**: nearly 50 in all (GameSpot via search summary): about 12 per city (memory).
- **Pacing**: city by city, each city's jobs harder than the last; some branching between mission choices (Push Square); the last mission is hard (Wikipedia).
- **Progression**: complete jobs in order to move on; failing repeats the job; the bonus games after the story.
- **Run length**: memory (about 8 hours for most players).
- Recorded as rules and counts. No real city layout is copied: our cities are invented grids.

## 5. Everything with AI

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Civilian traffic | Drives lanes at a steady speed (memory), brakes for cars ahead, stops at lights, swerves a little when hit, wrecks when damaged enough; a hit adds no felony unless police see it (memory). Kinds: sedans, vans, taxis, trucks, buses. | **Road users**: [`car_sedan`, `van_delivery`, `car_taxi` repainted, `truck_pickup`, `bus_city`]. Behaviour as stated. |
| E2 | Police patrol cars | Cruise the streets; on seeing you at any speed (Push Square) they become hunters and drive straight at you; ram and trap; keep chasing while felony is high; strength of response scales with the felony meter (Push Square). | **Patrol cars** [`car_police`, fresh paint and no real markings]. New driving AI. |
| E3 | Police roadblocks | A line of cars across a road ahead of you at higher felony; you must break through and take damage (Push Square). | Row of **barrier cars and cones** [`road_barrier`, `traffic_cone`, `car_police`]. |
| E4 | Mission target cars (chased or tailed) | A named car drives a fixed route; for a tail mission it flees if it notices you close for too long (memory); for a chase it flees at speed through the city. | **Target cars** [`car_sports`, `van_delivery`] on a stored route with a spook rule. |
| E5 | Getaway-passengers and mission bosses on the radio | No behaviour (voice only); passengers in car change timing. | Text lines in our words; no model. |
| E6 | Rival and blocking vehicles on special missions | Cars that try to cut or block you on a route; memory. | Same as E4 with a block mode. |
| E7 | Bonus-game cars (pursuer in survival or escape game) | A swarm of police chasing you until time ends or you are wrecked; memory. | E2 in a high-spawn mode. |

## 6. Goals and achievements

**Goal**: finish every story job in the four cities, then the bonus drives. **Win**: end of the final job. **Lose**: car wrecked (full damage bar), timer out, or felony so high police stop you (retry the job). No game over.

Achievement kinds:
1. Pass the driving test.  2. Finish a first job.  3. Finish every job in a city.  4. Clear the final job.  5. Finish a job with no damage.  6. Finish a job under half the time limit.  7. Escape a job at maximum felony.  8. Break through a roadblock.  9. Do a handbrake 180 at speed.  10. Do a 360 spin.  11. Tail a car without being noticed.  12. Wreck a police car.  13. Drive for 5 minutes without any law-break.  14. Finish a night job.  15. Save a replay.  16. Edit and save a film.  17. Finish a job in a different car.  18. Take a free-roam drive of a whole city.  19. Finish a bonus drive.  20. Open the hidden city.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, logo | Working title "Night Wheels" (record name, new). |
| Hero (the undercover detective), the crime boss, all story characters, dialogue, plot | New hero (a plain driver, model `h_driver` is a streamer preset so not allowed as our hero: use a new model "helmeted courier"), new villains, new text. |
| The four real cities (Miami, San Francisco, Los Angeles, New York) and the bonus city | Four invented cities: harbour town, hill town, desert grid, tower city; street grids built from our pieces (`street_lamp_city`, `apartment_block`, `skyscraper_segment`). |
| Every named job and its scripting (e.g. the tutorial garage sequence) | New jobs by kind only (E4 rules). The 60-second driving test is a rule shape, not a copy; ours is a different order of tricks. |
| Car models and licensed cars, police paint schemes | Our car models in E1-E3 with no real marks. |
| Music and radio | Our `music_walk` loop plus new chase loop. |
| Replay mode names | "Film room" (ours). |

**Not-allowed list for a building agent**: real-city street plans or landmark names, the original's mission list, story, characters, voice lines, car shapes copied from real cars, the music, the exact tutorial route, the names "Tanner", "Undercover", and police paint copied from real forces.

## 8. Match against what we already have

Base: **walking sim** (third person, fixed levels, goal) at best. WHAT_WE_HAVE: no vehicle, no rigid bodies, no traffic, no enemies in walking sim, no bars. The only creature AI (sensing, chase, hit, damage) lives in the block sandbox and is first person.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Chase camera | third-person follow | 40 | Add lag and heading follow. |
| M2 Director mode | none | 0 | Record car states, replay with cameras. |
| M3 Inside-car view | first-person eye 1.6 m | 20 | Camera mount on a car. |
| M4 Driving model | `walking` mover | 10 | Vehicle physics are new. |
| M5 Handbrake turn / spins | none | 0 | Part of the vehicle mover. |
| M6 Reverse / braking | mover decel | 20 | Needs a vehicle. |
| M7 Damage model | sandbox player health, armour | 20 | Counters exist on foot; damage by crash severity new. |
| M8 Destructibles | none (blocks only break in sandbox) | 5 | New breakable props. |
| M9 Four open cities | endless world / fixed level | 25 | Walking sim has no roads or towns (WHAT_WE_HAVE: no roads); fixed levels from pieces. |
| M10 Traffic | none | 0 | New. |
| M11 Day and night | sandbox only; none in walking sim | 20 | Needs the clock in a fixed level. |
| M12 Pedestrians | villager stroll | 25 | Wander AI exists. |
| M13 Felony meter | none | 0 | New counter with HUD. |
| M14 Police response | sandbox hostile chase | 10 | Chase code on foot only. |
| M15 Mission timer | none (no timers in walking sim) | 10 | Text label could show; rule new. |
| M16 Fail and retry | KNOCKED OUT screen (sandbox) | 15 | Restart rule new. |
| M17 Training | none | 5 | A fixed level with goals; tricks need a vehicle. |
| M18 Story missions | records, `next` chain | 25 | Chain exists; mission scripts new. |
| M19 Mission choice | none | 0 | |
| M20 Free roam | endless smooth world | 30 | World exists without roads or town. |
| M21 Bonus games | records | 20 | Data plus new rules. |
| M22 Bonus city | records | 25 | |
| M23 Direction aid | text label | 10 | No world-to-screen labels (WHAT_WE_HAVE). |
| M24 HUD bars | one text label in walking sim | 15 | Sandbox HUD has bars, walking sim has none. |
| M25 Saving | `levels.json` only | 35 | |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Traffic | none; `bus_city`, `car_*` models | 15 | Models done; lane-following AI new. |
| E2 Police | sandbox hostile + chase | 10 | New vehicle AI. |
| E3 Roadblocks | models only | 20 | Placement is data; breakable barrier new. |
| E4 Target cars | none | 5 | Route follow new. |
| E5 Radio voices | none | 0 | Text only. |
| E6 Blockers | none | 0 | |
| E7 Bonus swarm | spawn pool (sandbox) | 10 | |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 City street grid | fixed level pieces | 25 | Roads absent from the base; pieces exist for buildings. |
| F2 City dressing | `street_lamp_city`, `apartment_block`, `traffic_light`, `bus_stop_shelter` | 80 | Models done. |
| F3 Cars | 7 car models (sedan, sports, taxi, police, pickup, van, bus) | 80 | Done as props; not drivable. |
| F4 Mission order across four cities | `next` chain | 35 | |
| F5 PS1 look | PS1 renderer | 95 | |
| F6 Sound | `sounds.json` | 55 | Engine, tyre screech, siren new. |
| F7 Menus | main menu, pause | 45 | |
| F8 Auto-player | walking-sim bot | 5 | Needs a driver bot. |

Counts: 25 + 7 + 8 = 40 rows. At 80 or more: 3 of 40 (8%) (F2, F3, F5).

## 9. To build (everything under 80)

**Code**:
1. **Vehicle mover** with handbrake drift, weight, reverse (M4, M5, M6, M3, M1, M20).
2. **Traffic and police AI** with lane following, sight, ram, roadblocks (E1, E2, E3, M14).
3. **Damage and felony system**, HUD bars and fail rules (M7, M13, M16, M24).
4. **Mission scripting**: timer, checkpoints, tail and chase target logic (M15, M17, M18, M19, E4, E6).
5. **City generator or builder**: road grid, junctions, lights (M9, F1).
6. **Breakable props** (M8).
7. **Replay recording and director cameras** (M2).
8. **Day/night in fixed levels** (M11).
9. **Driver bot** (F8).

**Model / art**: four city kits (road pieces, junctions, sidewalks), helmeted courier hero, siren and engine sounds, chase music loop.

picture wanted: a street-grid city overview in our PS1 style, to set road width and block size.

## 10. Not verified

- **Looked up**: Wikipedia (Driver game and series pages), Push Square review, GamePressure retrospective, web-search summaries (GameSpot "nearly 50" missions; archived manual line on damage).
- **From memory** (marked in place): all speeds, camera values, law-break list, traffic density, city size, bonus game names and rules, direction aid, inside-car view, mission count per city, completion length, the "Take a Ride" name.
- **Mixed edition risk**: the series page mentions the sequels; nothing from Driver 2 was used (no on-foot play, no extra cities).
- **Read in our project**: `WHAT_WE_HAVE.md` only.
- **Owner decision**: the felony-and-damage police chase is the signature; kept as mechanics, redesigned in look.
