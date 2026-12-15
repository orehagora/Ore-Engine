# Breakdown: Roadster City (browser, single player, stunt-driving sandbox; version in the public repo, 2026)

Facts came from the public source repository and its README (read as text on GitHub raw), plus the list entry on the
awesome-rea-games page (data only). Nothing was played. No release year is given in the list; the project is recent (2026).

## 1. Core idea

A small open island you drive, jump and fly around in one electric hypercar. There are no missions and no opponents.
You earn points for stunts: a long drift, a flip in the air, a landing on a rooftop, a run up a huge curved wall, a
jump over a row of parked vehicles, a fly-through of glowing rings. Stunts chained inside 12 s light up to five stars
that multiply the points. Compressed-air thrusters let the car hop, brake a fall, boost forward and (in one mode) fly.
Remove the air thrusters and the stunt scoring and it is just a car in a town. Everything else (weather, radio, people,
traffic) is mood.

## 2. Mechanics

Camera and view
- **Chase camera**: trails the direction of travel at 6.6 m behind, field of view 60 degrees widening 0.16 degrees per m/s, plus 12 more on boost; pulls back 2.5 m and up 1.6 m in the air. A phone-sized variant zooms less.
- **Cockpit camera**: locked to the driver's head; toggled by a key.
- **Stunt cameras (new mechanic)**: a side "broadcast" camera for the wall stunt held 1.6 s after landing; a close orbiting camera for the kickflip launch held 0.7 s.
- **Slow motion**: for big moments (wall release, flip apex) time slows to 0.35 for about 1 s, at most once per 3.5 s; can be switched off; black letterbox bars show while slow.

Movement (ground)
- **Three drive modes (driving)**: Road (accel 15, grip 7.5, steer 0.55, brake 30), Track (accel 18, grip 10.5, steer 0.6, brake 36), Rocket (accel 26, grip 11, steer 0.6, brake 38). No hard top speed: acceleration is power divided by speed and air drag sets the top end (about 400 / 500 / 580 km/h).
- **Throttle, brake, reverse, steer (driving)**: arcade point-mass with a separate forward and sideways velocity.
- **Drift (handbrake) (drifting)**: drops grip to 1.3 and raises steering response; drift angle is measured in degrees from the sideways share of speed.
- **Burnout (new mechanic)**: throttle and brake together under 4 m/s forward spin the rear tyres and smoke.
- **Rear-thrust boost ("nitro")**: 10 m/s2 extra at speed, plus 26 m/s2 from a standstill fading out by 40 m/s (0 to 100 km/h in about 0.6 to 1 s, with an on-screen timer); uses 412 psi/s of air; 12 m/s2 in the air.
- **Thruster hop (jumping)**: tap lift on the ground: 8.2 m/s up, about a 3.4 m hop, costs 330 psi.
- **Wet roads**: rain cuts grip so the car slides sooner.
- **Reset car, warps (fast travel)**: a key puts the car back; the map and number keys warp to the wall, the kickflip row and the runway.

Air and flight
- **Lift thrusters in the air (jetpack)**: hold lift to brake a fall at up to 3.3 G, then climb gently at 2.5 m/s; they push along the car's own up axis (upside down they push down).
- **Air attitude control (new mechanic)**: pitch rate 5.4, yaw 4.4, roll 7.6 rad/s; front and back flip, roll, spin; the car levels itself after 0.3 s without input; steering in the air uses 165 psi/s.
- **Air tank (new mechanic)**: 5,500 psi; thrust uses 1,400 psi/s at full; refills 900 psi/s on the ground when not boosting; 2,500 psi/s on a charging pad; lift-off needs 400 psi.
- **Rocket mode flight (planes)**: hold lift to take off and climb 9 m/s; release and it settles at 2.5 m/s; hold a key to descend 9 m/s; forward thrust 16 m/s2 up to about 250 km/h; ceiling 140 m; about 16 s of flight from full; warning under 20 %; at zero the thrusters cut. You can land on roofs.
- **Wall climb**: hit the curved wall (radius 31.8 m, about 63 m tall) at 95+ km/h; suction fans (2 G) hold the car, it follows the curve past vertical to 172 degrees, then lets go. Entry speed up to 50 m/s accepted; only 20 % of engine force works on the wall.
- **Kickflip launch (ramp tricks)**: crossing an orange line toward a row of five parked vehicles at 60+ km/h throws the car about 7 m up (10.5 m/s) with an automatic full roll; faster throws higher (+0.3 m/s per m/s over 22 m/s, up to 24 m/s, about a 30 m apex); roll yourself for a double.
- **Landing grades (board tricks)**: perfect (under 4 m/s sink and under 15 degrees tilt), good, hard, crash (tilted more than 55 degrees).
- **Wreck (wrecked car)**: landing on roof or side tumbles the car for 1.35 s, then thrusters right it in 0.6 s; combo and streak are lost.
- **Suspension spring (new mechanic)**: visual landing bounce.

Collision
- **Body circles and hull (new mechanic)**: three circles of 1.0 m radius along the car for walls and traffic; eight hull corners for tumbling.
- **Sub-steps (new mechanic)**: no more than 0.6 m of travel per physics step so fast cars cannot pass through walls.
- **Car condition (vehicle damage)**: 0 to 1; hits cost up to 0.3 (0.015 per m/s), a hard landing 0.15, a crash 0.35; it repairs itself at 0.04 per second; under 0.3 the car smokes. It never ends the game.

Scoring and goals
- **Points and best score**: kept in browser storage; reset in settings.
- **Trick combo**: every trick in one jump adds to a pending pot paid out on landing on the wheels, times 1 + 0.5 per extra trick up to x8; lost on a crash.
- **Trick values (tricks)**: wall climb 500, air time 150 per second, perfect landing 800, good landing 300, clean landing 300, line-up cleared 1,000; flips and spins are 400 to 800 each (kickflip 800, front/back flip 700, 360 spin 400, from the README).
- **Streak stars (new mechanic)**: each stunt resets a 12 s timer; every 2 stunts is one star up to 5; stars multiply points.
- **Drift points (drifting)**: build at drift angle x speed x 0.25 per second while sliding over 12 degrees and 10 m/s; paid when the slide has ended for 0.6 s; 300+ counts as a stunt, 100+ is plain points.
- **Rings (collectibles)**: 15 glowing rings (radius 6.5 m) in the air; passing through one scores 250 as a stunt.
- **Rooftop landing (new mechanic)**: 500 once per roof.
- **Tasks (missions)**: 15 one-off goals with bonuses (200 to 5,000), see section 6.
- **Online leaderboard and telemetry**: a server route stores a leaderboard; a share button posts the best score.

World rules and time
- **Time of day (day and night)**: day, dusk, night; lamps, windows, headlights, stars and a moon appear.
- **Rain and lightning (weather)**: streaks, wet reflective roads, tyre spray, thunder.
- **Traffic lights**: every junction has working lights that city traffic obeys.
- **Air stations (refuel station)**: three red charging lots refill air in about 2 s.

Saving and UI
- **HUD (radar)**: rotating radar with three bars (car condition, air, stunt streak), clock, score, five stars, arc speedometer, telemetry (G force, air psi, altitude), a minimap.
- **Pause menu**: big map you can warp from, tasks list, settings, controls.
- **Controls (new mechanic)**: keyboard, touch (joystick and buttons) and gamepad.
- **Radio (music ambience)**: three stations of synthesised music, a horn, synthesised engine and tyre sound.
- **Billboards and ads**: a large LED screen cycling ad images.

## 3. Themes and features

- A warm, neon, art-deco holiday island: beach, shallows with waves, palms, umbrellas, clouds.
- A downtown of hotels, condos, glass towers and one round tower; neon signs; rooftop neon trim.
- A ring road round the island and a short runway.
- One showcase hypercar that can drive, hop, flip and fly; real car models can be dropped in for traffic.
- Tone: playful, arcade, bright, no violence, no police, no damage consequences.
- Modes: Road, Track, Rocket; day, dusk, night; dry and rain.
- Presentation extras: slow motion, letterbox bars, speed lines, rank effects, bloom post-processing.

## 4. Level layout and count

- One open map, no levels and no loading between areas.
- Island: a rounded-rectangle ring road about 700 m by 430 m (half sizes 350 and 215 m, corner radius 60 m, road width 16 m), a city grid inside it (blocks 46 m, streets 18 m, pitch 64 m), a beach strip on the west side about 480 m long, a runway on the south side, an east zone.
- Fixed stunt sites: 1 curved wall (63 m), 1 kickflip row of 5 vehicles, 3 air stations (runway, kickflip zone, wall zone).
- 15 rings spread over runway, beach, junctions, wall exit, kickflip row and ring road.
- Progression has no gates: every stunt is open from the start; the 15 tasks give the order players invent.
- Run length: unlimited; a task round is about 20 to 30 minutes (estimate).
- Rules for building our version: one island, a loop road, a block grid, a long ramp wall, a parked-car row, a beach, 3 refuel pads, 15 rings.

**Units in play order** (the original's own units; sources in section 10). The game has no levels: one open island. The rows are its zones in the order a new player meets them (the car starts in the city), then the modes:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Downtown: city street grid inside the ring road, in Road mode | blocks 46 m, streets 18 m, inside about 700 x 430 m | 5-10 minutes (memory) | driving, drifts, burnouts, hops, city traffic, lights, walkers, rooftops |
| 2 | Ring road and beach coast | a loop of about 2.2 km (from the layout sizes), beach strip 480 m | about 5 minutes (memory) | top speed, ring-road traffic, rings over the road and beach |
| 3 | Stunt sites: the curved ramp wall and the parked-vehicle row | 2 sites, 3 refuel pads | 5-10 minutes (memory) | wall climb, kickflip launch, landing grades, combos, streak stars |
| 4 | Runway and the air (Rocket mode) | the runway, ceiling 140 m, 15 rings | about 10 minutes (memory) | flight, roof landings from the air, ring collecting |
| 5 | Track mode, night and rain | the same island | open-ended; a task round 20-30 minutes (estimate) | grip changes, wet roads, lamps and the night look |

**Unit 1 for our build**: unit 1, the downtown city street grid with its stretch of ring road (a city block grid about 450 x 300 m), Road mode only, about 10 minutes.

## 5. Everything with AI

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | City traffic car (18 on high quality, 8 on phones) | Follows the street grid from junction to junction and picks a random neighbouring junction at each; cruises at 10 to 14 m/s; lane offset 3.2 m; looks 40 m ahead and brakes at 10 m/s2 for any car or the player in its lane (stops 7 to 8 m behind); stops at a red or amber light about 13.5 m before the junction; if the player hits it, it stops for 1 s ("stall"); accelerates at 3 m/s2. Paint chosen at random from 11 colours. | New model: small boxy delivery buggy (not a real car shape); same driving rules |
| A2 | Ring-road car (14 on high, 6 on phones) | Laps the ring road, half each way, lane offset 4 m, cruises 17 to 24 m/s, same braking and stall rules, ignores the traffic lights. | `van_delivery` and `go_kart` shapes in different colours |
| A3 | Parked car (up to 44 on high, 16 on phones) | Stands at the kerb every 6.5 m on city streets; a solid box collider; does not move or react. | `car_sedan`, `truck_pickup`, `bus_city` are too like the original; use `cart` and `crate_stack`-sized props, new model "squat parked pod" |
| A4 | Kickflip row vehicles (5 parked vehicles across a lane) | Fixed solid obstacles to jump over; clearing them scores 1,000 and a task. | new model: five different sized crates-on-wheels in a row |
| A5 | Pedestrian (150 on high, 55 on phones) | Walks a loop path round a block sidewalk or a beach line at 1.0 to 1.7 m/s, either direction; if the player is moving over 4 m/s, within 9 m and heading at them, or the horn sounds within 18 m, it runs sideways away from the car at 2.2x speed for 1.2 s, arm swing bigger, then drifts back to the path (decay 0.8 per second). Random shirt, trousers and skin colours. No damage. | `h_civilian`, `h_farmer`, `h_adventurer` bodies (finished; a streamer preset is not allowed as a replacement) used as walkers; same flee rule |
| A6 | Traffic light controller | Cycles green, amber, red per axis on a timer; cars check it. | a data timer on `traffic_light` (finished prop) |
| A7 | Radio (not a creature) | Three stations; next station on a key. Original synthesised music. | our own two synthesised loops (we have two music loops) |

Behaviour patterns present: 5 (grid driver, loop driver, stationary obstacle, sidewalk walker with flee, light timer). The game does not have 12.

## 6. Goals and achievements

- Aim: top score and all 15 tasks. There is no win or lose; a leaderboard ranks best scores.
- **Goal**: a top score and all 15 tasks.
- **Win**: none in the original; our build counts unit 1 done when its must-complete list is done.
- **Lose**: none; a wreck only loses the combo and streak.

**Unit 1 must-complete** (each one a check can tell is done):
- Drive one drift worth 300 points or more in the city grid.
- Land one rooftop and score its 500.
- Hop over one parked car with the thruster hop.
- Reach a three-star streak.
- Reach 100 km/h on a city street.
- Tasks (original 15, in our words): climb the wall; land perfectly after the wall; clear the five vehicles; land a double kickflip; fly through 5 rings; collect all 15 rings; land on a rooftop; score 2,000 in one drift; reach 300 km/h; refill at an air station; reach a five-star streak; reach 100 km/h in under a second; land a front or back flip; stay up 6 s without flying; bank a x3 combo.
- Achievement kinds for us: longest drift, fastest launch, highest jump, longest air time, perfect landings in a row, rings collected, rooftops visited (count), top speed, streak length, combo size, refuels, flip landings, wall height reached, night drive, rain drive, no-crash minutes, warp tour (all pads), pedestrians spared, first rooftop landing in the city, first drift of 300 points.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name "Roadster City" | a new name chosen by the owner (title screen text, record name) |
| A real electric car brand and its model names, the "reveal" stunts and the telemetry copied from it, the hypercar's look | a different original sports pod, new model, name and colours (`library/` model catalog) |
| A real city-crime game's island-city style, Ocean Drive hotels, "Vice" naming | a made-up resort island with our own street and hotel names |
| Real brand ad images (a chatbot and a space company) and the author's social handle | our own invented advertiser names and logos on billboards |
| Charging-station look and the word "AIR"/"CHARGE" styled after a real charger network | "refuel pad", a new colour and layout |
| Real car models for traffic and the semi (slots named after real cars) | our own pod, buggy and van shapes |
| Radio station names and tune style | our own station names, our own music |
| The curved-wall stunt and kickflip row as a specific set-piece from a real reveal | a generic long ramp and a generic jump gap, with our own sizes |

Not-allowed list for a building agent: no real car brand, model or logo; no real company ad; no copy of the author's wall, runway or ring layouts; no names from the original or the game it imitates; no real person's handle.

## 8. Match against what we already have

Base it would run on: the walking sim with the vehicle mover (car kinds, drift with boost, hop, chase camera), the roads base (grid town, traffic, people), the flight mover (jetpack, copter), board tricks (flips, spins, combo), the world clock, HUD widgets with the score counter, and the minimap. No wall driving, no traffic lights, no weather effects. (Rescored 30 Nov 2026: the old note said there were no vehicles.)

Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Chase camera with speed zoom | vehicle mover chase camera that lags on turns | 70 | Add speed-based distance and fov |
| M2 Cockpit camera | flight mover cockpit camera (C) | 50 | Same camera for the car kind |
| M3 Stunt cameras | cutscene camera moves; fixed camera zones | 25 | Short stunt camera states |
| M4 Slow motion | `bullet-time` (extras_j) | 70 | Trigger on the wall release and flip top |
| M5 Three drive modes | `game/vehicles.json` kinds (top speed, accel, grip, brake) | 80 | Three kinds of one car |
| M6 Throttle, brake, steer car | vehicle mover: throttle, brake, reverse, steering lock narrowing with speed | 90 | Use as is |
| M7 Drift | vehicle mover held drift with 3 stages and a boost | 80 | Tune grip numbers |
| M8 Burnout | none | 10 | Smoke and spin under throttle and brake |
| M9 Rear-thrust boost | drift boost; spacecraft Shift boost; `slipstream` | 45 | Boost that spends the air tank |
| M10 Thruster hop | vehicle mover kart hop and jump | 75 | Tank cost on the hop |
| M11 Wet roads grip | `surface-grip` (extras_b, logic only); weather `wet` number | 30 | Grip from the weather |
| M12 Reset and warps | `fast-travel` points; fall out of world return | 70 | Warp list in the map |
| M13 Lift thrusters | jetpack thrust while fuel lasts | 45 | Thrust along the car's up axis |
| M14 Air attitude control | board tricks flips and spins in the air; flight pitch and roll | 45 | Full rotation with self-levelling |
| M15 Air tank | jetpack fuel; HUD widget bar | 50 | Air tank as a bar |
| M16 Rocket flight | copter hover and jetpack (flight mover) | 50 | Car kind that hovers with a ceiling |
| M17 Wall climb | none (no wall or ceiling driving) | 5 | Curved path-following state |
| M18 Kickflip launch | board tricks ramps (leave the lip) and flips | 40 | Auto-roll launch strip |
| M19 Landing grades and wreck | flight crash rules; board bail; vehicle settled landing | 50 | Grades by sink and tilt |
| M20 Collision circles and sub-steps | vehicle mover walls slide and slow it | 60 | Circles for traffic hits |
| M21 Car condition | `vehicle-damage` (extras_a, logic only) | 30 | Self-repairing condition bar |
| M22 Points and best score | `score-counter`; `high-score-stats` | 80 | Use as is |
| M23 Trick combo | board tricks combo (sum times count, banked) | 75 | Pay out on a wheels landing |
| M24 Streak stars | HUD widgets icons and timer | 35 | Five stars on a 12 s timer |
| M25 Drift points | vehicle mover `drift` event | 40 | Points by angle and speed |
| M26 Rings | flight rings flown in order (craft only); `collectibles` | 55 | Rings for the car in the air |
| M27 Rooftop landing | trigger zones (`enter` a box) | 50 | One zone per roof, once |
| M28 Tasks list | achievements per record | 70 | 15 entries are data; need new counters (rings, tricks) |
| M29 Leaderboard and share | `high-score-stats` (local table) | 40 | Local only; no online |
| M30 Time of day | world clock: the walking sim's sky and sun fading | 80 | Use as is |
| M31 Rain and lightning | weather states (looks only) | 30 | Rain streaks and wet roads to add |
| M32 Traffic lights | roads base (no traffic lights) | 15 | Light timer at junctions |
| M33 Air stations | `docking` (extras_f): drawn in, slowed, refuelled | 60 | Pad that refills the air tank |
| M34 HUD radar, bars, speedometer, minimap | minimap and radar; HUD widget bars | 60 | Add the speedometer arc |
| M35 Pause menu and map warp | map screen; fast travel | 60 | Warp from the map |
| M36 Controls keyboard, gamepad, touch | keyboard and mouse only | 30 | |
| M37 Radio | two music loops | 30 | station switch and more tunes |
| M38 Horn, engine sound | sound ids | 30 | no engine pitch following speed |
| M39 Billboards cycling images | 2D pictures on UI only | 10 | |

AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 City traffic | roads base traffic: lane driver, junctions, gap, stops for the player, random turns | 75 | Add light obeying |
| A2 Ring-road traffic | roads base `nodes` and `edges` for a loop road | 70 | One ring graph, cars each way |
| A3 Parked cars | static props `item_crate` style | 70 | place solid props; models needed |
| A4 Kickflip row | fixed level items | 60 | solid boxes exist |
| A5 Pedestrians | roads base people: walk pavements, step aside from a fast car | 70 | Add the horn scare |
| A6 Traffic light timer | none (roads have no lights) | 15 | Timer on `traffic_light` |
| A7 Radio | music loops | 30 | |

Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Open island with ring road and block grid | roads base `grid` town and road-ground mesh | 60 | Island ground with a loop road |
| F2 Curved ramp wall | none | 5 | |
| F3 Beach, shallows, waves, palms | `palm_tree`, sand texture, `water_ripple` | 50 | no waves |
| F4 Downtown buildings | `apartment_block`, `skyscraper_segment`, `shop_front` | 60 | |
| F5 Neon signs and lamps | `neon_sign`, `street_lamp_city` | 65 | light spill is sandbox only |
| F6 Runway | road-ground pieces | 40 | One long straight |
| F7 Day, dusk, night | world clock | 80 | Use as is |
| F8 Post effects (bloom, speed lines) | `camera-shake` only | 5 | Speed lines |
| F9 Three drive modes as record data | `game/vehicles.json` kinds | 80 | Data |

| F10 Unit 1: downtown grid and its stretch of ring road | roads base `grid` town on a fixed level, vehicle mover | 60 | One grid of blocks with traffic and walkers |

Counts: mechanics 39, AI things 7, features 10, total 56. At 80 or more: 7 of 56 (13 %) (M5, M6, M7, M22, M30, F7, F9).

## 9. To build (everything under 80)

Code
1. Car air physics on the vehicle mover: lift thrust, self-levelling rotation, wall driving, landing grades (M13 45, M14 45, M17 5, M18 40, M19 50; ground driving M5-M7 is now 80-90).
2. Air tank, boost and HUD bars (M9, M15, M33, M34).
3. Trick detection, combo, streak and score (M22-M27, M28; lifts about 7 rows).
4. Traffic: grid and loop drivers with braking and light obeying (A1, A2, A6, M32).
5. Pedestrian flee rule (A5).
6. Cameras: speed chase, cockpit, stunt, slow motion (M1-M4).
7. Weather and time in the walking base (M30, M31, F7).
8. Road, grid and ramp world pieces (F1, F2, F6).

Model / art
- new model: sleek original sports pod (replaces the real hypercar); picture wanted: side view of the pod.
- new model: small buggy, squat parked pod, five-vehicle row.
- ring model from `goal_frame`; billboard and LED screen art; neon strip pieces.

## 10. Not verified

- Looked up: the public source repository and README (GitHub raw): all numbers in sections 2, 4, 5. Constants were read from the code comments, not measured by playing.
- The README's trick values for flips and spins were read; the exact per-trick values in the code beyond those listed were not read (the trick-callout function in `vehicle.js` and `main.js` was only grepped).
- Number of buildings and exact map coordinates were not read in full; only layout sizes in `world.js`.
- Playing time estimate is a guess.
- The list page itself gives only a one-line description; a social media post linked there was not read.
- Our project was read through WHAT_WE_HAVE only; no code opened.
- Page text addressing me: none seen.
- Deepen pass 30 Nov 2026: no new lookups (the repository numbers in section 4 gave the zone sizes; the 2.2 km loop is worked out from them). New "(memory)" facts: the minutes per zone (5-10, about 5, 5-10, about 10). Added the units table, unit 1 line, Goal/Win/Lose lines, must-complete list, two first-unit achievement kinds (ACH1), bracket words on section 2 names (10 marked new mechanic), row F10. Rescored 44 stale section 8 rows (vehicle mover, roads base, flight mover, board tricks, bullet time, fast travel, score counter, world clock, docking, minimap): 0% -> 13% at 80+. Corrected section 5: streamer presets used as replacements were swapped for people bodies (TEMPLATE rule).
