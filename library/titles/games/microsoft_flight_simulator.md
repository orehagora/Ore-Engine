# Breakdown: Microsoft Flight Simulator (2004 edition "A Century of Flight", civil flight simulator, single player)

Edition chosen: the 2004 release (shipped July 2003), the last classic edition before the big-budget redesign, with a manageable feature set (weather, AI traffic, ATC, lessons). Facts from public sources (section 10); our side from `library/titles/WHAT_WE_HAVE.md`. All wording is our own.

## 1. Core idea

You fly a real-feeling civil aircraft from a parked position, through taxi, take-off, climb, cruise and descent to a landing, anywhere on a whole-Earth scenery, in a chosen season, time and weather, while air traffic (AI) shares the sky and an air traffic controller talks you through it. No score and no enemy: the goal is to fly well and arrive. Cannot be removed: a believable flight model with the controls and instruments that go with it, a large world you can fly across, and traffic control. Without those it is a toy.

## 2. Mechanics

**Camera and view**
- **Cockpit views**: an interactive 3D cockpit from the pilot's seat with working instruments, switches, levers; mouse looks round and clicks panel controls.
- **Panel views**: a 2D flat instrument panel as the original default; pop-up windows for radios, GPS and the kneeboard.
- **External views**: spot plane (a chase view orbiting the aircraft), tower view (stationary at the nearest airport looking at you), and a free-look map view.
- **Zoom**: the field of view can be zoomed; look-ahead and look-back keys.
- **Slew mode**: move the aircraft freely through the world without physics to place it.

**Movement and flight**
- **Flight model**: lift, drag, thrust and weight forces and the three control surfaces: pitch (elevator), roll (ailerons), yaw (rudder); stall at a high angle of attack; flaps and gear change lift and drag; trim; engines respond to a throttle, mixture and propeller control (propeller aircraft) or thrust levers (jets). The exact coefficients are per aircraft (memory).
- **Ground handling**: wheel brakes, nose-wheel steering by rudder pedals, differential braking; taxi speed limits (memory).
- **Landing**: touch down on the main wheels at a safe descent rate; a hard touchdown or a crash is detected (settings can switch it off).
- **Autopilot**: a panel of modes: heading hold, altitude hold, speed hold, vertical speed hold, approach hold on a radio landing system, nav hold (follows a radio course); the autopilot master switch.
- **Navigation**: radio navigation (VOR beacons, non-directional beacons, instrument landing systems) with tunable frequencies, plus GPS in the later aircraft, and a moving map.
- **Time acceleration**: the sim rate can be raised in steps (to 4x in this edition, memory) and lowered to 1x; high rates make autopilot overshoot.
- **Pause**: freezes the world.

**World rules**
- **Time of day and season**: any date and time; the sun and sky follow; night has lit runways and instrument lighting.
- **Weather**: a dynamic system with true 3D cloud layers; wind speed and direction at several heights, visibility, cloud base and cover, turbulence, thunderstorms, precipitation; can be set by hand, themed, or loaded from real recorded reports. Weather changes with time and place as you fly.
- **Scenery**: the whole globe with terrain, coastlines, roads, towns by "auto-generated" scenery (houses, trees, buildings placed by terrain type), plus hand-made airports, landmarks and bridges; tens of thousands of airports (exact count not confirmed; memory). Runways have lights, markings and beacons.
- **Realism settings**: sliders for flight model realism, crash detection (end flight on a collision), engine stress damage (overspeed, overtemp), fuel and weight effects; the user switches each.
- **Failures**: optional aircraft system failures can be armed (memory).

**Flight management**
- **Flight planner**: choose departure and destination airports, aircraft, and a route along beacons or straight; the planner builds a list of waypoints and computes distance, time and fuel (memory).
- **Air traffic control**: a menu-driven radio contact: request taxi, clearance, take-off, approach, landing, change a flight plan on the fly; controllers answer in voice and give headings, altitudes and runway; runs at controlled airports (tower, ground, approach).
- **Fuel and weight**: payload and fuel stations, centre of gravity.
- **Kneeboard and checklists**: notes and per-aircraft checklists.

**Learning and challenge**
- **Learning Center**: flight lessons for beginners (control, take-off, landing), pilot lessons (instrument flying, complex aircraft, full radio-guided approach, a checkride) and handbooks; the exact lesson count was not found.
- **History flights**: guided "century of flight" flights in the early aircraft.
- **Aircraft roster**: 24 stock aircraft: 22 flyable (9 historic: first-powered-flight biplane, a World War I trainer, a record-crossing monoplane, a trimotor, a record racer, a famous propeller airliner, a light club aircraft among them; 13 contemporary: light singles and twins, a turboprop, a helicopter, a glider, an aerobatic plane, a business jet, and three large airliners) plus 2 AI-only traffic models.

**Saving and UI**
- **Flights**: save a flight at any point (aircraft, position, weather, time); load later; saves can be shared.
- **Menus**: a bar of menu tabs, a map with pickable airports and the free-flight setup screen.
- **Instruments HUD**: instruments are the HUD; no score, no ranks.

## 3. Themes and features

- **Tone**: calm, technical, tourist-friendly: a quiet hobby with a hint of nostalgia.
- **Modes**: free flight; lessons; history flights; multiplayer over a network (memory: peer-to-peer in this edition).
- **Time and weather**: any time, any weather.
- **Aircraft**: vintage biplane to a long-haul airliner, a glider and a helicopter.
- **Airports**: from grass strips to large international airports with gates, jetways, taxiways, ground traffic.
- **Add-ons**: a very large community of added aircraft and scenery (out of scope).

## 4. Level layout and count

- **Structure**: no levels: one continuous world; the player picks a start airport and aircraft.
- **Size**: the whole Earth, with detail scaled by area: a hand-made airport has a built runway and terminals; empty areas are terrain and auto-generated scenery.
- **Counts**: 24 stock aircraft; a large airport list of tens of thousands (memory); lessons of 20-30 (memory); history flights for each historic aircraft.
- **Progression**: none locked: all aircraft and airports open from the start.
- **Run length**: a short pattern circuit is 10-15 minutes; a regional flight 1 hour; a long-haul flight several hours (compressed by time acceleration).
- **Pacing in a flight**: start-up and taxi, take-off roll, climb, long cruise, descent and approach (the busiest part), landing and taxi to a stand.
- **Our version**: an invented planet-scale or large island world made of the endless ground sheet, with a modest number of hand-made airfields (suggest 12-20), a runway at each, and weather zones; all names invented.

## 5. Everything with AI

Notes: no creature enemies. The AI roles are air traffic control, airline and light-aircraft traffic, airport ground traffic and the instructor.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Air traffic controllers: ground, tower, approach/departure (voice on the radio) | Answer menu requests: give taxi route and runway; clear to line up, take off, land; vector headings and altitudes on approach; hand off between frequencies as you cross zones; sequence you with other traffic by holding you short or asking you to circle; read back the weather and runway in use. Only at controlled airports; uncontrolled fields have none. | **Tower keepers**: one speaking character per frequency [`h_agent` actor in a booth, `h_civilian`, `h_rookie`], with text-box lines (voice lines are our own). |
| A2 | Scheduled airline traffic (large jets and regional turboprops, 2 models in the stock set) | Follow timetables of routes, days and times at busy airports; push back or taxi from a gate, take off, climb to cruise on a flight plan, descend, land and taxi to a gate; keep to taxiways and runways; will wait for a clear runway; tied to the traffic density setting; can only operate where a parking spot exists. | **Drift-liners**: our own fantasy aircraft types (new model: a plump cargo-airship; a twin-propeller shuttle) flying scheduled routes with the same cycle. |
| A3 | Light-aircraft traffic at small and uncontrolled airports | Fly circuits (rectangular landing patterns) at fields with no tower; take off, circle, land, taxi back; announce on the field radio frequency; fewer, slower. | **Skiff-flyers** (new model: a boxy two-seat prop plane in our colours). |
| A4 | Airport ground vehicles (ramp vehicles, tugs, trucks; memory) | Drive on fixed ground paths round parked aircraft and terminals; stop for aircraft crossing. | **Apron carts** [`truck_pickup`, `van_delivery`, `go_kart` props] on set loops. |
| A5 | The instructor in lessons | Gives spoken and written steps, checks that you reached the target (altitude, speed, heading) and moves on; repeats if you miss. | **Coach**: a speaking character [`s_worker` actor] reading our own lessons. |
| A6 | Other pilots in multiplayer (not the AI's seat in solo) | In a shared session another human flies; the AI takes this seat as a fellow traffic pilot flying a pattern with callouts. | **Wingmate bot**: flies a circuit and follows your lead; uses the A3 rules. |

## 6. Goals and achievements

**Goals**: complete flights safely; master a flying skill (a stable approach, a crosswind landing, an instrument approach); explore the world and its airfields; fly every aircraft; earn a lesson certificate.
**Win and lose**: no formal win; failure is crashing or running out of fuel; a flight ends on a crash if crash detection is on.

Achievement kinds (our words):
1. First take-off. 2. First landing. 3. Gentle landing (small descent rate). 4. Land on the centreline. 5. Complete a circuit at an uncontrolled field. 6. First flight to another airfield. 7. Cross a sea or mountain range. 8. Fly through cloud on instruments. 9. Land at night. 10. Land in strong crosswind. 11. Land by autopilot-guided approach. 12. Fly each aircraft once. 13. Fly each aircraft for an hour. 14. Finish all beginner lessons. 15. Finish the instrument lessons. 16. Take off after being cleared by the tower. 17. Reach cruise altitude. 18. Fly a long leg (hours). 19. Land all aircraft types without damage. 20. Fly a dawn-to-dusk day.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| All real aircraft makes and models (every one of the 24) and their liveries, airline brands, registration schemes | Fully fictional aircraft: names, shapes, colours; new models for the player (training prop, twin, glider, helicopter-like hoverer, jet, airship, a long-haul craft) `assets/vehicles/` |
| Real airport names, codes, runways and layouts; real city and landmark scenery | Invented airfields on an invented map; layout as style, rules and counts only |
| Real navigation beacon names and frequency lists | Our own beacon list with generated names |
| Real weather reports as a data source | Our own seeded weather themes |
| Game name, logo, editions, the "century of flight" history theme | Our title; history flights replaced by our own invented "early days" craft |
| Menu and panel art, instrument face art | Ours, `hud.cpp` |
| ATC phraseology audio and voices | Our own recordings or text lines |
| Learning Center lessons text | Our own lessons |

**Not-allowed list for a building agent**: no real manufacturer or airline names or logos; no real aircraft silhouette copied (do not model an airliner, trainer or biplane that is recognisable as a real type); no real ICAO or IATA codes or real airport maps; no copying Microsoft's panel layouts, Learning Center text, voice lines or ATC scripts; no real-world city street maps.

## 8. Match against what we already have

**Base it would run on**: the walking sim base has an endless smooth ground world (`worldgen.cpp`) and a third-person follow camera, but the body is a walker with gravity 22 and no vehicles; nothing flies. The dragon is the only flyer and it scripts its circle. A flight sim is a new vehicle module on the endless world. Per WHAT_WE_HAVE, every vehicle or physics game scores 0-10.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Cockpit view with working instruments | first person camera at 1.6 m; 2D text/rect drawing in `hud.cpp`; no 3D panel | 20 | A fixed-seat view; instruments drawn in 2D over the picture |
| M2 Panel and pop-up windows | `hud.cpp` rounded panels, text | 40 | Radio, map, kneeboard as 2D panels |
| M3 External chase and tower views | third-person follow at fixed `cam.offset` | 40 | Orbit and stationary camera as data |
| M4 Slew mode | free camera in the level editor (`core/level_edit.*`) | 40 | Move the aircraft with the free-camera code, no physics |
| M5 Flight model | none; walker only | 5 | Write a 6-degrees-of-freedom flight loop: lift, drag, thrust, control surfaces |
| M6 Ground handling and braking | none; walker only | 5 | Wheel contact and steering |
| M7 Landing and crash detection | fall damage in `sandbox.cpp` | 15 | Touchdown-rate check on the world floor |
| M8 Autopilot | none; the bot walks via A* | 5 | Hold-heading/altitude/speed controllers on the flight model |
| M9 Radio and beacon navigation | none | 0 | Beacon table and a heading needle |
| M10 Time acceleration | none | 5 | Fixed-step multiplier; physics stable at 4x |
| M11 Day, season and time | sandbox day clock (`sandbox.cpp _day`); no calendar or seasons | 35 | Add date; sun path from time |
| M12 Weather | none (no weather) | 5 | Wind vector, cloud layers, rain, turbulence, fog |
| M13 Whole-world scenery | `worldgen.cpp` endless chunks with trails, props, notables | 50 | Terrain heights at a scale for flight; far LOD; runway features |
| M14 Realism and failure settings | pause-menu options in `hud.cpp` | 25 | Settings as data; failures as flags |
| M15 Flight planner | none | 5 | A route list and distances; map |
| M16 ATC menu and voice | cursor menus only in the sandbox screens; no text boxes or speech | 10 | A radio menu and speech lines UI |
| M17 Fuel, weight, balance | `survival.cpp` hunger meter pattern | 10 | Fuel burn and centre-of-gravity data |
| M18 Lessons / Learning Center | none | 5 | Scripted steps tracked by flight data |
| M19 Flight saving | sandbox JSON save; walking sim saves only level | 30 | Save aircraft state, weather, time |
| M20 Aircraft roster | none (no vehicle models) | 0 | New models; see section 9 |
| M21 Multiplayer | none | 0 | Out of scope; AI seat only (A6) |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Air traffic control | `villager` standing and talking data; no talk (`dialogue` not done) | 5 | State machine plus speech lines; sequencing logic |
| A2 Scheduled airline traffic | `creatures.cpp` wander only; the dragon circles a point | 10 | Scripted route followers on a timetable |
| A3 Light traffic circuits | same | 10 | Rectangular circuit as a path |
| A4 Apron carts | props `truck_pickup`, `van_delivery`, `go_kart`; no moving vehicles | 25 | Props on fixed loops |
| A5 Instructor | none | 5 | Script and checks |
| A6 Wingmate bot | `sandbox_bot` goal loop; pets follow the player | 15 | Follower on A3's rules |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Continuous world, no levels | endless smooth world | 55 | Bigger scale, flight-sized terrain |
| F2 12-20 airfields with runways | level pieces (`landing_pad`, `start_gantry`, `floodlight_tower`, `cargo_container`, `fuel_tank`, `antenna_dish`, `silo`) | 50 | Compose airfields from pieces; runway markings as texture |
| F3 Night runway lights | torches, omni lights (range 8), `street_lamp` | 40 | Light strips along runways |
| F4 Tower and control building | `lighthouse`, `watchtower`, `apartment_block` | 55 | A tower from pieces |
| F5 Terrain variety (sea, mountain, desert, snow) | biomes by temperature and moisture, water, trails | 45 | Add sea and mountain-height fields |
| F6 Tens of thousands of airports | none | 0 | We need only 12-20 |
| F7 Autogenerated houses and trees | props on a jittered grid, notables | 60 | Houses as props at settlement notables |
| F8 Achievements | `achievements.cpp` data list | 65 | New list; flight counters need events |
| F9 Pause, settings menu | `hud.cpp` pause menu | 75 | Add flight settings |

Counts: 21 mechanics + 6 AI + 9 features = 36 rows. At 80 or more: 0 of 36 (0%).

## 9. To build (everything under 80)

**Code**
1. **Flight model and vehicle module**: 6-DOF aerodynamics, controls, engines, ground contact, brakes, crash check; a fixed update at 60 steps. Lifts M5-M8, M10, M20 and A2/A3 (which reuse it).
2. **Instruments and panels**: cockpit and 2D panel, radios, map, kneeboard, autopilot panel, in the 2D layer. Lifts M1, M2, M9, M15.
3. **World at flight scale**: terrain heights, far view, runways, sea, airfield composition. Lifts M13, F1, F2, F5, F7.
4. **Weather and time**: wind, clouds, rain, turbulence, date, sun. Lifts M11, M12.
5. **Air traffic control and traffic**: ATC state machine with speech lines, traffic route followers, apron carts, instructor lines. Lifts A1-A6, M16, M18.
6. **Saves and settings**: flight save, realism and failure settings, achievement counters. Lifts M14, M19, F8.

**Model / art**
- **Fictional aircraft roster**: about 8 new models: a training prop, a twin, a glider, a hover-copter, a jet, a long-haul craft, an airship, a vintage biplane, each with flat hull, wing and propeller parts (the biggest art piece).
- Runway and taxiway textures, tower interior, instrument faces.
- picture wanted: the cockpit panel layout (one for the training prop) as a sketch.
- picture wanted: a chase view of an invented aircraft over an airfield, for the art direction.

## 10. Not verified

- **Looked up**: Wikipedia (the 2004 edition: release dates, 24 aircraft, weather and ATC improvements, 3D clouds, real-weather download); a flight-sim support site (the 24 stock aircraft: 22 flyable, 2 AI-only, 9 historic, 13 contemporary); web search summaries of community forums (AI traffic needs parking spots, uncontrolled fields can have traffic, realism and crash-detection are separate settings, sim rate steps and autopilot keys, Learning Center structure). Several sites refused automated reads (a fan wiki, a Microsoft news page).
- **Still from memory**: top time-acceleration step (4x); exact airport count; lesson count; ground vehicles; flight-planner outputs; failures; multiplayer details; flight model coefficients; taxi speed limits; runway lighting details.
- **Read in our project**: `WHAT_WE_HAVE.md` only.
- **Flag for owner**: scale. A real-scale world is far outside the 96 m grid the bot uses and the chunk sizes; a flight game likely needs a rethought world scale before any scores here can be lifted.
