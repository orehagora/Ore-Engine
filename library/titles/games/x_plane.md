# Breakdown: X-Plane 12 (2022 edition, desktop flight simulator, single player with optional network multiplayer)

Edition chosen: X-Plane 12 (full release 19 December 2022, after early access from September 2022). It is the edition with the built-in air traffic control, volumetric clouds and the full flight-school and special-start set, so it is the best partner to compare with the 2004 civil simulator in `library/titles/games/microsoft_flight_simulator.md`. Facts came from the official X-Plane 12 desktop manual, Wikipedia, and news write-ups of the release (section 10). Our side comes from `library/titles/WHAT_WE_HAVE.md`. All wording is our own.

## 1. Core idea

You sit in a flyable aircraft anywhere on a whole-Earth map and fly it as the physics says it must. The aircraft is not a table of scripted handling numbers: its shape is cut into slices and the air pushes on each slice, so a new wing, a rotor or a rocket plane behaves the way its drawing says. Around that sit weather you can set layer by layer, a clock you can speed up, radios and a flight computer, air traffic that obeys a controller, and special starts (carrier deck, formation, glider tow, helicopter pad). There is no score and no enemy: the goal is to fly, arrive and land. Cannot be removed: the shape-driven flight model with real controls and instruments, a world big enough to cross, and a sky that is never the same twice. Without those it is a toy.

## 2. Mechanics

**Camera and view**
- **Cockpit views**: forward view with the 2D panel, forward view with a head-up display, forward view with nothing on screen, and a full 3D cockpit where you click switches and levers with the mouse.
- **External views**: eight listed in the manual: linear spot (chase along the flight path), still spot (a fixed point that watches you pass), runway (a camera at the runway), circling (orbits the aircraft), tower (at the tower looking at you), ride-along (fixed to the airframe), weapon tracking (follows a fired round), chase (behind and above).
- **Quick looks**: you save a viewpoint to keys 0 to 9; 11 to 20 need extra key assignments.
- **Panning and zoom**: the mouse or a hat switch turns the head; field of view can be zoomed.
- **Virtual reality**: head-tracked cockpit in a headset; runs best at 45 frames a second or more on the desktop.
- **Slew and relocate**: the aircraft can be placed anywhere at any speed without physics, then released.

**Flight and aircraft handling**
- **Flight model by blade elements**: every part (wing, tail, fuselage, propeller, rotor blade) is split into slices; each slice makes lift and drag from the local air and angle; the sum moves the aircraft. Stalls, spins, ground effect, prop wash and flutter come out of this, not from a table.
- **Control surfaces and trim**: pitch, roll, yaw, flaps, speed brakes, trim wheels, gear; joystick, yoke and pedals with calibration, response curves and per-aircraft profiles.
- **Engines**: piston with mixture and propeller, turboprop, jet with thrust levers, rotor engines, rocket; engine and fuel systems are simulated part by part; fuel can run dry.
- **Ground handling**: brakes (also one side only), nose-wheel or tail-wheel steering, taxi on taxiways, wind pushing a parked aircraft.
- **Landing and damage**: a hard touchdown, overspeed, over-G or a crash can break the aircraft; by default parts stay on, with options to strip surfaces and to reload the aircraft at the nearest airport after a fatal crash.
- **Autopilot and flight director**: buttons for wing level, pitch hold, heading, altitude, vertical speed, speed, flight-level change, auto-throttle, localizer, glide slope, vertical navigation and back course; the flight director can be off, on (shows magenta guidance wings) or auto (the servos fly).
- **Helicopters**: free-teetering rotors, rotor and collective control, icing on blades; ride smoothly in turbulence.
- **Gliders**: rise in thermals and on the upwind side of a ridge (wind about 30 knots or more into a mountain range); tow start by a tug.
- **Carrier operations**: catapult launch from a special start (full throttle, about half flaps); landing on an angled deck (30 degrees) with a glidepath near 3.5 degrees, tail hook down, no flare, full throttle again on a bounce (a bolter).
- **Formation flying**: a special start loads an AI copy of your aircraft type about 10,000 feet up.
- **Weight and balance**: heavier means harder take-off; a forward centre of gravity makes the nose dart, an aft one makes it unstable or unflyable; fuel position matters.
- **Equipment failures**: a global mean-time-between-failures setting (at 1,000 hours a failure comes every 5 to 20 hours); each system can also be failed by hand; bird strikes and airport equipment failures exist as world events.

**Navigation and flight management**
- **Radios**: tune VOR, NDB, ILS and communication frequencies; needles and flags on the instruments.
- **Flight computer and GPS**: a built-in GPS unit and a flight management plan that you load and fly; routes between airports on beacons or direct.
- **Navigation maps**: a moving map with the plan, airports, airspace and traffic.
- **Air traffic control window**: open with Enter; file a flight plan; clearances need a radio tuned and selected to transmit on the right frequency; the window marks the recommended controller and can auto-tune it.
- **AI that flies your aircraft**: hand the aircraft to the AI for taxi, take-off and landing, or to control the views.

**World rules**
- **Time acceleration**: Alt+T goes 2x, 4x, 6x and back to 1x; if the frame rate falls under 20, the sim slows its own clock.
- **Time, date and season**: any local time and date; sun, sky, night lights and seasonal ground textures follow.
- **Weather**: a slider with 8 steps of cloud and rain; a weather screen with 9 presets and up to 6 layers (3 cloud, 3 wind); cloud types cirrus, cumulus, stratus with heights; wind layers with altitude, speed, turbulence, gusts and shear; storminess makes convective cells with heavy turbulence; thermals for gliders; real weather can be downloaded and refreshed on a timer.
- **Standard atmosphere**: 15 degrees C and 1013 millibars at sea level; pressure and temperature fall with height.
- **Volumetric clouds**: 3D clouds you can fly through; rain, snow and wet windscreens.
- **Scenery**: whole-Earth terrain and 3D water, global 3D forests, an airport database covering nearly every airport on Earth, thousands of airports with hand-made layouts from a community gateway (about 38,000 airports listed there, per the encyclopedia article); where no scenery is installed you land on a runway over open sea.
- **Frame-rate fog**: fog is added when the machine cannot hold about 20 frames a second; the manual suggests 25 to 35 as the target.

**Saving, learning and UI**
- **Flight setup screen**: pick aircraft, start point (airport and ramp, runway, in the air, special start), weather and time.
- **Situations and replays**: save a whole moment as a reusable situation; built-in replay (Alt+R) records from the last load and plays back at many speeds in both directions; replays are saved as `.rep` files; a flight data recorder file can also be replayed.
- **Flight school**: a tutorial menu for new pilots (control, take-off, landing, navigation); how many lessons: not confirmed (memory: about 20).
- **Logbook, checklists, kneeboard**: hours and flights recorded; per-aircraft checklists.
- **Instructor operator station**: a second screen or pop-out window where an instructor fails systems, changes weather and time, relocates the aircraft and changes weight and fuel.
- **Network multiplayer**: up to 19 other people on the same network, each with their own copy; text chat with Enter; a slider for transmissions a second.
- **Mobile app link**: tablet navigation apps connect over the local network for position and attitude.
- **Smoke trails, sound, screenshots and movies**: aircraft smoke on or off; engine and environment sound; screenshot and movie capture.

## 3. Themes and features

- **Tone**: serious, technical, hobbyist; a tool that feels like training equipment. Plain menus, a lot of settings.
- **Modes**: free flight; flight school; special starts (carrier catapult, formation, glider tow, helicopter off a ship pad); situations; replay; multiplayer; instructor mode.
- **Aircraft**: a stock list of 19 flyable types in the manual (light singles, twins, turboprops, airliners, a business jet, a helicopter, a glider, a military fighter and a floatplane among them); a huge community of added aircraft (out of scope).
- **Places**: whole planet: deserts, jungle, ice, ocean, mountains, cities; grass strips to large international airports with gates and ground traffic; moving ships and carriers.
- **Environment**: seasons, night with lit runways, rain, snow, thunderstorms, thermals.
- **Tools**: an in-sim plane editor and scenery editor (outside the game; out of scope here).
- **What differs mechanically from `microsoft_flight_simulator.md` (the 2004 civil edition)**:
  - Flight model: slice-by-slice aerodynamics here, against force-and-coefficient tables there; our one build must pick one, and the slice model also serves rotors, gliders and odd shapes.
  - Air traffic: here a rewritten built-in system with AI airliners that follow controller orders and avoid you when you are silent; there a menu-driven radio with scheduled traffic.
  - Weather: 6 layers with gusts, shear, thermals and storm cells, plus cloud you fly into as a volume; there flat cloud layers and a few preset themes.
  - Time acceleration: 2x, 4x and 6x here (the 2004 edition's top step was noted as 4x from memory).
  - Special starts and vehicle classes: helicopters, gliders, carrier decks, tow starts and formation are all native here; the 2004 edition had one helicopter and one glider and no carrier work.
  - Damage and failures: a mean-time-between-failures dial, bird strikes and an instructor station here; a switch and a stress setting there.
  - Scale: one world database with a worldwide airport list either way; this one adds worldwide 3D water and forests.
  - Missing here: no history flights (the 2004 edition's century-of-flight set) and no weighty lesson shell; flight school is shorter.
  - Added here: network multiplayer for up to 19 more people, VR, a tablet-app link and a replay recorder.

## 4. Level layout and count

- **Structure**: no levels; one continuous planet. The player picks an aircraft, a start place and the weather.
- **Counts**: 19 stock aircraft in the manual's table; special starts: carrier catapult, formation, glider and helicopter starts (4 kinds; memory: more exist); weather presets 9; cloud/wind layers 6; external views 8; time-rate steps 3 above normal.
- **Size**: Earth-sized; detail varies: hand-made airports, then generated roads, buildings and forests by terrain type.
- **Progression**: none locked. All aircraft, places and weather are open from the first minute.
- **Run length**: a pattern circuit 10 to 15 minutes; a regional flight about an hour; a long-haul flight several hours (cut down by time acceleration); a carrier landing 5 minutes.
- **Pacing inside a flight**: set up and start engines, taxi, take-off, climb, cruise (long and quiet), descent and approach (busiest), landing, taxi in.
- **Our version**: an invented planet-scale or large island map from the endless ground sheet with 12 to 20 invented airfields (as in the other flight breakdown), one invented floating ship deck, ridges for glider lift, a few weather zones; all names invented. Layout recorded as style, rules and counts only.

## 5. Everything with AI

Notes: no creature enemies. AI is air traffic control, airline and light traffic, the autopilot-like AI pilot, the formation partner, the tow tug, ground and deck crews, other network players, the flight instructor and birds.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Air traffic controllers (clearance, ground, tower, approach, departure; voiced) | Answer only when you transmit on the right tuned frequency; issue taxi route, runway, line-up, take-off and landing clearances; vector heading and altitude on approach; hand you to the next frequency by zone; sequence arrivals, ask you to hold or circle; read weather and active runway. Fixed list of requests (the window shows the recommended controller). Not present at uncontrolled fields. | **Tower keepers**: a speaking character per frequency [`h_agent`, `h_civilian`, `h_rookie` in a booth]; lines are ours. |
| A2 | AI airliner traffic | Fly timetables from gate to gate: push back, taxi to the active runway, take off, climb to a cruise level, descend, land, taxi to a gate; follow controller orders; hold short for a runway you occupy; route around you when you are not talking to ATC. | **Drift-liners**: new model, a plump cargo airship and a twin-propeller shuttle; same cycle on invented routes. |
| A3 | AI light-aircraft traffic | Fly rectangular circuits at fields, announce on the field frequency, land and taxi back; slower and fewer. | **Skiff-flyers**: new model, a boxy two-seat prop plane in our colours. |
| A4 | AI pilot that flies your aircraft | Takes taxi, take-off, cruise and landing for you; obeys ATC; can also steer your camera. Stops when you take the controls. | **Auto-pilot hands**: no model; a toggle that drives the same control inputs as the player. |
| A5 | AI formation partner (a copy of your aircraft type, about 10,000 ft up) | Holds a position off your wing and mirrors your turns and speed changes. | **Wingmate**: a copy of the player's craft in another colour [new model]. |
| A6 | Tow tug for gliders | Pulls the glider to release height on a rope along a set path, then breaks off and dives away. | **Tug-flyer**: new model, a stubby red prop plane. |
| A7 | Carrier deck crew and the ship | The ship steams on a set course; the deck has launch and arrest gear; crew are decoration with waving poses. | **Floating deck crew** [`s_worker`, `h_marine` actors in new vests] on a moving ship [new model: a long flat barge]. |
| A8 | Airport ground vehicles and ground traffic (memory) | Drive fixed loops round aprons and gates, stop for aircraft crossing. | **Apron carts** [`truck_pickup`, `van_delivery`, `go_kart` props] on loops. |
| A9 | Other network players (up to 19) | Fly their own aircraft and appear in your sky with a name; chat by text. AI takes their seats: bots fly the circuit of A3, take turns on the runway, never collide, answer chat with preset lines. | **Wing-bots**: new models in varied colours using A3 rules; a roster of preset call-signs. |
| A10 | The flight-school instructor | Gives spoken or written steps, checks altitude, heading and speed targets, repeats on a miss, then moves on. | **Coach** [`s_worker` actor] reading our own lessons. |
| A11 | Instructor operator (human at a second screen) | Fails systems, changes weather and time, moves your aircraft. | **Random-trouble director**: a timer-based script that does the same on a schedule; no model. |
| A12 | Birds (bird-strike event) | Appear at airports and low altitude by chance; a strike damages an engine or windscreen. | **Gull flock**: [`bird`, `bat`] in groups of 3 to 8 on set routes near fields. |

## 6. Goals and achievements

**Goals**: fly safely from A to B; master a skill (a stable approach, a crosswind landing, an instrument approach, a carrier landing); explore the world; try every aircraft; finish flight school.
**Win and lose**: no formal win. Failure is a crash, running out of fuel or breaking the aircraft; with the crash option on, the flight reloads at the nearest airport.

Achievement kinds (our words):
1. First take-off. 2. First landing. 3. Gentle landing (low descent rate). 4. Land on the centreline. 5. Fly a circuit at an uncontrolled field. 6. First flight to another airfield. 7. Cross a sea or mountain range. 8. Fly through cloud on instruments. 9. Land at night. 10. Land in a strong crosswind. 11. Land by autopilot-guided approach. 12. Fly each aircraft once. 13. Finish the beginner lessons. 14. Be cleared by the tower and take off. 15. Climb for an hour in a glider thermal. 16. Fly a helicopter hover for a minute. 17. Land on the moving deck. 18. Fly in formation for 5 minutes. 19. Survive a bird strike. 20. Fly a dawn-to-dusk day.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Every real aircraft make and model in the stock list (the Airbus airliner, the business jet, the light singles, the fighter, the helicopter, the glider, the floatplane) and their liveries | Fully invented aircraft: names, shapes, colours; a training prop, a twin, a glider, a hover-copter, a jet, an airship, a long-haul craft, a vintage biplane (new models, `assets/vehicles/`) |
| Real airports, names, codes (ICAO/IATA), runway layouts, the real aircraft carrier class and real city scenery | Invented airfields and an invented map; layout as style, rules and counts only; invented ship deck |
| Real navigation beacon names and frequency lists; real airspace maps | Our own generated beacon list and airspace |
| Real weather reports as a source | Our seeded weather themes |
| Game name and logo, the plane-maker and scenery-gateway branding, the sim's panels, instrument faces and menus | Our title; our own instruments and menus in `hud.cpp` |
| Controller phraseology, voices and tablet-app brand links | Our own text lines or recordings; no brand links |
| Flight-school lesson text | Our own lessons |
| Named special starts and the named carrier | Our own: "deck start", "formation start", "tow start" |
| The F-14, A330, R22, Cessna-type names and any other real brand in the manual's table | Same replacements as the first row |

**Not-allowed list for a building agent**: no real manufacturer, airline or airport names or codes; no model that is recognisable as a real aircraft type (do not model a known airliner, fighter, trainer or helicopter shape); no real airport map or real runway layout; no copying of the original's panels, menu text, lesson text, controller scripts or voices; no real-world coastline or city street maps; no brand names in text.

## 8. Match against what we already have

**Base it would run on**: neither base fits. The walking sim has an endless smooth ground world (`worldgen.cpp`) and a third-person follow camera, but the body is a walker with gravity 22; nothing flies. The dragon is the only flyer and it follows a scripted circle. Per WHAT_WE_HAVE, every vehicle or physics game scores 0 to 10. A flight sim is a new vehicle module on the endless world, the same verdict as for `microsoft_flight_simulator.md`.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Cockpit view and 3D cockpit | first person at 1.6 m; 2D drawing in `hud.cpp`; no 3D panel | 20 | Fixed-seat camera; instruments drawn in 2D over the picture |
| M2 External views (8) | third person at a fixed `cam.offset`; no orbit | 35 | Data cameras: chase, tower, circling, still spot, runway |
| M3 Quick looks | none | 5 | Ten saved view slots in data |
| M4 VR | none | 0 | Out of scope |
| M5 Slew and relocate | free camera in the level editor (`core/level_edit.*`) | 40 | Move the craft with that code, no physics |
| M6 Blade-element flight model | none; walker only | 5 | Write a 6-degree-of-freedom loop that sums lift and drag over slices of each part |
| M7 Control surfaces, trim, profiles | none; `hud.cpp` CONTROLS list, no gamepad or rebinding | 10 | Surfaces as inputs; response curves in data |
| M8 Engines and fuel systems | `survival.cpp` hunger meter pattern only | 10 | Piston, jet and rotor engines as data records with a fuel tank |
| M9 Ground handling and brakes | none | 5 | Wheel contact, steering, brakes |
| M10 Landing and damage | fall damage in `sandbox.cpp` | 15 | Touchdown-rate and overspeed checks; damage flags |
| M11 Autopilot and flight director | none; the bot walks via A* | 5 | Hold-heading, altitude, speed, vertical-speed controllers |
| M12 Helicopters | none | 0 | Rotor model on the same slice code |
| M13 Gliders and thermals | none | 0 | Rising-air cells and ridge lift from wind and slope |
| M14 Carrier operations | none | 0 | Moving deck, catapult, arrest hook |
| M15 Formation flying | pets follow the player (`creatures.cpp _pet`) | 15 | Follower that holds an offset |
| M16 Weight and balance | none | 5 | Centre-of-gravity data and effects |
| M17 Equipment failures | none | 5 | Failure dial and per-system flags |
| M18 Radio and beacon navigation | none | 0 | Beacon table, tuning, needles |
| M19 Flight management plan and GPS | none | 5 | Route list and a drawn map |
| M20 ATC window | cursor menus only in sandbox screens | 10 | Radio menu and speech lines |
| M21 AI pilot takes over | `sandbox_bot` goal loop; numpad takeover (`game.h Watch`) | 25 | Bot already takes controls on a timer; needs a flight bot |
| M22 Time acceleration | none; fixed 60 steps a second | 5 | Step multiplier stable at 6x |
| M23 Date, time and season | sandbox day clock (`sandbox.cpp _day`); no calendar | 35 | Add date and sun path |
| M24 Weather layers and storms | none (no weather) | 5 | Wind vector, cloud layers, rain, turbulence cells |
| M25 Real weather download | none | 0 | Replace by seeded weather themes |
| M26 Volumetric clouds | none; no post effects | 0 | Sprite or flat cloud layers; limited by PS1 look |
| M27 Whole-world scenery | `worldgen.cpp` endless chunks with trails, props, notables | 50 | Flight-sized heights, far view, runway features |
| M28 Airport database | none | 0 | 12 to 20 invented airfields in data |
| M29 Frame-rate fog | PS1 distance or exponential fog | 70 | Already there; tie to speed |
| M30 Situations and replay | sandbox JSON save; no recording | 20 | State record; input recording for replay |
| M31 Flight setup screen | main menu; no setup screen | 20 | Setup panel in `hud.cpp` |
| M32 Flight school | none | 5 | Scripted steps checked against flight data |
| M33 Logbook, checklists | achievements stats file | 30 | Counters and a text list |
| M34 Instructor station | none | 5 | Timer-based director script |
| M35 Network multiplayer | none | 0 | Out of scope; bots instead (A9) |
| M36 Mobile app link | none | 0 | Out of scope |
| M37 Sound (engines, wind) | 54 sound ids; no engine loop pitch control | 25 | Loops with pitch from engine speed |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Controllers | `villager` standing; no talk | 5 | State machine plus speech lines |
| A2 Airliner traffic | creatures wander; dragon circles a point | 10 | Timetable route followers |
| A3 Light-aircraft circuits | same | 10 | Rectangular path follower |
| A4 AI pilot for you | `sandbox_bot` | 15 | A flight bot on the same inputs |
| A5 Formation partner | pets follow beyond 3.5 m | 20 | Hold-offset follower |
| A6 Tow tug | none | 5 | Path follower plus rope link |
| A7 Deck crew and ship | villager strolls; props only | 15 | Moving platform with crew props |
| A8 Ground vehicles | props `truck_pickup`, `van_delivery`, `go_kart` | 25 | Props on fixed loops |
| A9 Other players as bots | `sandbox_bot` | 15 | Circuit-flying bots |
| A10 Instructor | none | 5 | Script and checks |
| A11 Instructor operator | none | 5 | Timer script |
| A12 Birds | `bird`, `bat` models [static motion set]; wander only | 30 | Flock paths and a strike check |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Continuous planet, no levels | endless smooth world | 55 | Bigger scale |
| F2 Hand-made airfields (12 to 20) | `landing_pad`, `start_gantry`, `floodlight_tower`, `cargo_container`, `fuel_tank`, `antenna_dish`, `silo` | 50 | Compose from pieces |
| F3 Runway night lights | omni lights (range 8), `street_lamp` | 40 | Light strips |
| F4 Control tower | `lighthouse`, `watchtower` | 55 | Tower from pieces |
| F5 Terrain variety (sea, mountain, ice, desert) | biomes by temperature and moisture, water | 45 | Sea and height fields |
| F6 Worldwide 3D water | water ripple texture, flat water | 25 | Sea plane with waves |
| F7 Global forests and generated buildings | props on a jittered grid | 60 | Houses and trees as props |
| F8 Seasonal ground textures | grey tiled textures tinted per part (`snow`, `grass`) | 40 | Season tint set |
| F9 Special starts (deck, tow, formation) | `start` point in a record | 30 | Start records with state |
| F10 Achievements | `achievements.cpp` data list | 65 | New list; flight counters need events |
| F11 Pause and settings | `hud.cpp` pause menu | 75 | Add flight settings |
| F12 Moving ship | `boat_small` prop; no movement | 20 | Path-following platform |

Counts: 37 mechanics + 12 AI + 12 features = 61 rows. At 80 or more: 0 of 61 (0%). Closest: F11 at 75 and M29 at 70.

## 9. To build (everything under 80)

**Code**
1. **Flight model and vehicle module**: slice-based aerodynamics, controls, engines, ground contact, brakes, crash check at 60 steps; also drives helicopters and gliders. Lifts M6-M10, M12, M13, A2, A3, A5, A9.
2. **Instruments, panels and settings**: cockpit and 2D panel, radios, map, plan, autopilot panel, setup screen. Lifts M1, M7, M11, M18, M19, M31.
3. **World at flight scale**: terrain heights, far view, runways, sea, airfields, ridges and thermals. Lifts M27, M28, F1-F8.
4. **Weather and time**: layers, wind, turbulence, storms, date, sun. Lifts M23, M24, M26, M22.
5. **Air traffic, bots and speech**: ATC state machine, route and circuit followers, formation, tow, flight bot. Lifts M15, M20, M21, A1-A12.
6. **Moving deck and special starts**: moving platform, catapult, arrest hook, start records. Lifts M14, F9, F12.
7. **Saves, replay, logbook, flight school**: state record, input recording, counters, scripted lessons. Lifts M30, M32, M33, F10.

**Model / art**
- **Fictional aircraft roster**, about 9 new models: training prop, twin, glider, hover-copter, jet, airship, long-haul craft, vintage biplane, tug, each flat hull, wing, propeller parts (the largest art piece).
- A long flat ship deck; runway and taxiway textures; instrument faces.
- picture wanted: a cockpit panel layout for the training prop (a sketch).
- picture wanted: a chase view of an invented aircraft over an airfield, for art direction.
- picture wanted: a carrier-style deck seen from behind on approach, for the deck art.

## 10. Not verified

- **Looked up**: the official X-Plane 12 desktop manual (views, time acceleration 2x/4x/6x and slow-down under 20 frames a second, weather slider with 8 steps, 9 presets and 6 layers, autopilot buttons, replay and `.rep`, failures dial, damage options, carrier numbers, formation altitude, multiplayer up to 19 others, stock table of 19 aircraft, VR frame target); Wikipedia (blade-element approach, ATC for 12, about 38,000 airports on the community gateway); news write-ups of the release (release date 19 December 2022, rewritten ATC, volumetric clouds, 3D water, global forests, seasons). One page of the manual was cut short, so ATC mode details, lesson counts and the AI-traffic settings were not read.
- **Still from memory**: flight-school lesson count (about 20); list of special-start kinds beyond the four named; ground vehicles; how many controller roles exist; engine types list (rocket in particular); mobile app details beyond the manual summary; sound behaviour.
- **Read in our project**: `WHAT_WE_HAVE.md` and `library/titles/games/microsoft_flight_simulator.md` only.
- **Flag for owner**: scale (planet size against the 96 m bot grid and chunk sizes); every flight game scores near 0 until a vehicle module exists. The original's signature mechanic (slice-based aerodynamics) is kept as mechanics only; the owner may prefer simpler table-driven handling.
- **Edition note**: the 2004 breakdown names one edition; this one is the 2022 edition. Comparing the two is for scope, not for merging.
