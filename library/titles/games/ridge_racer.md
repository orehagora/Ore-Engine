# Breakdown: Ridge Racer (1993 arcade; 1994 PlayStation port, single player)

Facts came from Wikipedia (the 1993 game page and the series page) and the PSX Data Center page for the Japanese PlayStation release. Our side comes from `library/titles/WHAT_WE_HAVE.md`.
This covers the first game only (arcade facts plus the PlayStation port, marked where they differ). Numbers not found are marked "(memory)".

## 1. Core idea

An arcade racing game on one big coastal-and-city course: you start in last place among a field of computer cars, hold the throttle, and slide ("drift") round every corner without lifting off, because losing speed loses the race. A countdown clock ends the race if you are too slow; passing checkpoints adds time. No damage, no repairs, no tuning: speed, line choice and the drift. Remove the drift or the field of rivals to pass and it stops being this game.

## 2. Mechanics

### Camera and view
- **Views**: first person in the arcade; first and third person on PlayStation (Wikipedia).
- **Rear-mirror and replay**: arcade stores the winner's highlights as an action replay (Wikipedia); PlayStation (memory).

### Driving
- **Accelerate, steer, brake**: arcade steering wheel and pedals; PlayStation pad (memory for button map).
- **Drift**: cars slide through corners and keep speed; central to the game (Wikipedia). The numbers (slide angle, grip) were not looked up.
- **Transmission**: choose automatic or a six-speed manual before the race (Wikipedia).
- **Collisions**: no damage, only a slowdown (Wikipedia).
- **Car handling**: each of the 13 cars has its own handling, turning and top speed (PSX Data Center). Values (memory).

### Race rules
- **Field**: you plus 11 computer cars in a race, 1 in Time Trial (Wikipedia). You start last (series page: "starts in last place").
- **Laps**: 3 laps (2 on the novice course) (Wikipedia).
- **Time limit and checkpoints**: a countdown ends the race at zero; checkpoints add time (Wikipedia). Time per checkpoint (memory).
- **Course tiers**: one course in four forms: novice, intermediate, advanced, time trial, the last two longer (Wikipedia). Difficulty makes rival cars faster (a search summary).
- **Time Trial extras**: after winning the race modes, Time Trial is a 3-car fight against a very fast black car you must block for 3 laps by holding the racing line (PSX Data Center).

### Menus, unlocks, saving
- **Menu**: course select, transmission, car select, sound select, start, options (PSX Data Center).
- **Unlocks**: a hidden mirror form of each course; reversed courses after wins; day and night; 8 extra cars unlocked by clearing the loading-screen mini-game (PlayStation); the fast car as a Time Trial rival (Wikipedia).
- **Loading mini-game**: a classic space shooter plays while loading (Wikipedia).
- **Music**: six tracks, selectable; the PlayStation allows your own music disc (PSX Data Center).
- **Save**: memory-card save of unlocks (memory).

## 3. Themes and features

- A fictional seaside city of streets, beach roads, a racetrack, country roads and tunnels (Wikipedia: streets, beaches, cities, mountains).
- Bright, flat-shaded texture-mapped 3D, hard-driving dance music, clean "arcade" voice announcer (memory).
- Cars named after older studio arcade games (Wikipedia, series page); here the names must change.
- Modes: Race, Time Trial, plus the bonus rival race. No multiplayer in this first game (memory).
- Frame rate: PlayStation ran at 30 fps (NTSC) or 25 (PAL), the arcade is said to be faster (Wikipedia conflicts in its wording).

## 4. Level layout and count

- **Count**: one large course cut into three separate races, giving 8 course variations plus mirrored races (PSX Data Center); Wikipedia describes 4 forms (novice, intermediate, advanced, time trial) on the arcade.
- **Layout style**: a looped road with a mix of long straights, wide sweeping bends, tight hairpins, an underpass and a tunnel; scenery of sea, hills, a city centre and billboards. Each higher tier adds an extra stretch of road to make it longer.
- **Progression**: four courses open at the start; winning opens more, mirrored and reversed versions, extra cars (Wikipedia, PSX Data Center).
- **Run length**: a race is about 2-4 minutes per tier (memory).

## 5. Everything with AI

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| R1 | The 11 rival cars | Start ahead of you on the grid; drive the course on a racing line at a speed set by the tier (faster at higher tiers); drift through bends; slow down on contact (no damage); if you pass them they try to retake (memory); a pack, never traffic. | **Rival karts**: `go_kart`, `car_sports`, `car_sedan`, `motorbike`, `race_car_open_wheel`, `truck_pickup` retinted per rival; numbered |
| R2 | The one rival in Time Trial | One car at a set pace; you chase or lead it. | **Pace kart** [`race_car_open_wheel`] |
| R3 | The fast black rival ("devil" car) | Very fast; on a fixed line; very hard to pass; you win by blocking it for 3 laps; unlocked as a car afterwards. | **Night wedge** (new model: black low wedge car with a glowing underside) |

Notes: there is no traffic, no pedestrians and no police in this game (memory). The 13 playable cars are listed in section 7 (they are the player's, not AI).

## 6. Goals and achievements

- **Win**: finish first (or in the place the tier needs) before the clock runs out. **Lose**: the time reaches zero.
- Achievement kinds:
  1. First win on each of the 3 tiers.
  2. Win Time Trial.
  3. Beat the fast rival.
  4. Finish a race without touching a wall.
  5. Take every corner in the course in a drift.
  6. Win with the manual gearbox.
  7. Win with the automatic gearbox.
  8. Win after starting last.
  9. Win with a lap in hand on the clock.
  10. Unlock the mirror course.
  11. Unlock the reversed course.
  12. Win in the dark.
  13. Win with every car.
  14. Unlock all extra cars.
  15. Clear the loading mini-game.
  16. Pass 8 rivals in one lap.
  17. Win in under a set time.
  18. Hit every checkpoint with time to spare.
  19. Win using the third-person view.
  20. Win using the first-person view.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, the fictional city and its place names | New name and city (`library/prompts.json`) |
| The one coastal course, all 8 variants and its shape | A new looped course built from rules in section 4 |
| The 13 cars, their names (many are references to older arcade games), liveries, shapes | Our `car_*`, `go_kart`, `motorbike`, `race_car_open_wheel` models, new numbered names |
| The fast black car and its name | **Night wedge** (section 5) |
| The loading-screen shooter | A different tiny mini-game of our own, or none |
| The six music tracks (licensed) | Our own tracks (`assets/sounds`) |
| Announcer voice lines | Our own |

Not-allowed list: no original names, course shape, car shapes or names, tunes, logos.

## 8. Match against what we already have

Base: **walking sim** for a fixed level with a start and goal (`engine/game/game.cpp`). It has no vehicles, no physics bodies and no race logic; WHAT_WE_HAVE says every vehicle game scores 0-10. A car body and its track could be a fixed level of boxes and models, with a new vehicle mover written.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Third-person view | follow camera | 50 | Chase offset behind the car, follows heading |
| M2 First-person view | first-person eye | 40 | Low eye at the bonnet |
| M3 Accelerate, steer, brake | walking mover | 5 | New vehicle controller |
| M4 Drift | none | 0 | New slide model |
| M5 Automatic gearbox | none | 0 | Speed curve |
| M6 Six-speed manual | none | 0 | Gear table |
| M7 Collisions slow, no damage | `move_and_slide` | 25 | Slow instead of stop |
| M8 Time limit and checkpoint bonus | gates found | 15 | Add a timer |
| M9 Laps | gates, goal | 15 | Lap counter on a loop |
| M10 Race position | none | 0 | Order on track |
| M11 Start grid and countdown | none | 5 | New |
| M12 Time Trial | none | 5 | One rival |
| M13 Menu: course, car, gearbox | NEW GAME menu | 15 | Menu rows |
| M14 Mirror and reverse unlocks | `next` chain | 20 | Flip the level data |
| M15 Day and night | sandbox only | 25 | Add to the walking sim |
| M16 Unlock cars by a mini-game | achievements | 10 | New |
| M17 Selectable music | two loops | 30 | More tracks |
| M18 Speed and lap HUD | one text label | 15 | New HUD |
| M19 Replay highlights | none | 0 | New |
| M20 Saved unlocks | `levels.json`, achievements | 40 | Save unlock flags |
| M21 Engine sound with speed | `sfx.cpp` fixed sounds | 5 | Pitch by speed |
| M22 Camera shake and speed feel | none | 0 | New |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| R1 11 rival cars on a racing line | none (creatures use no path following) | 5 | Waypoint follower with speed and drift |
| R2 Time Trial rival | none | 5 | One follower |
| R3 Blocking-race rival | none | 5 | Faster follower |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 One looped course, 3 races, 8 variants | fixed level of items | 20 | Build in the editor, add waypoints |
| F2 Road look (asphalt, kerbs, barriers, gantry, flag, billboards, tunnel) | textures `asphalt`, props `track_kerb`, `road_barrier`, `start_gantry`, `checkered_flag`, `billboard`, `tunnel_wall` | 75 | Most pieces exist |
| F3 Car models | `race_car_open_wheel` 94, `car_sports` 93, `go_kart` 92, `car_sedan` 92, `motorbike` 91 and more | 85 | Retint and number |
| F4 Course tiers of different lengths | `next` chain | 25 | Several levels |
| F5 Seaside and city scenery | sand, water ripple, tree and house pieces | 55 | Place |
| F6 PS1 look | PS1 renderer | 90 | As is |
| F7 Loading mini-game | none | 0 | Optional |
| F8 HUD and announcer | text only | 15 | New |

Counts: Mechanics 22 + AI 3 + Features 8 = 33. At 80 or more: 2 (F3, F6) of 33 (6%).

## 9. To build (everything under 80)

Code
1. Vehicle mover: accelerate, steer, brake, drift, gearbox, collision slow (M3-M7, M21; lifts R1-R3 too).
2. Race logic: grid, countdown, laps, checkpoints with time, position, finish (M8-M12).
3. Waypoint-following rival cars with speed by tier and a blocking-rival rule (R1-R3).
4. Race HUD: speed, lap, time, position (M18, F8) and menu rows (M13).
5. Track building: loop with waypoints, lengths per tier, mirror and reverse (F1, F4, M14).
6. Day and night in the walking sim (M15) and engine sound (M21).

Model / art
- New model: Night wedge; extra tints for 13 cars.
- Textures for sea and sand edge, a few road signs; picture wanted: a top-down sketch of our looped course.

## 10. Not verified

- Looked up: Wikipedia (1993 page: tiers, 3 laps and 2 on novice, 11 rivals, six-speed or automatic, views, no damage, time limit and checkpoints, port differences, 13th car, 8 extra cars, loading mini-game, six tracks, 30/25 fps); PSX Data Center (8 variations plus mirrors, 13 cars each with different handling, four cars at start, menu, your-own-music option).
- Conflicts: Wikipedia names 4 course forms; PSX Data Center says 8 variations (the port adds mirror and reverse); one search summary said 9 or 13 cars.
- From memory: drift numbers, checkpoint time, car stats, button map, save format, run length, rival catch-up rules, announcer, whether rivals pass again.
- Project: all from WHAT_WE_HAVE; no code read.
- Flag for the owner: the fast black rival and the drift handling are trademarks of the series; mechanics kept, look and name changed.
