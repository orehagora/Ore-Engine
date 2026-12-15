# Breakdown: Kerbal Space Program (2015 full release 1.0, single player; version 1.12 for later numbers)

Facts came from Wikipedia (release history, modes, bodies), the community wiki mirror kerbal.wiki (Kerbin only), and web-search summaries of the official wiki (which refused automated reads).
Numbers marked "(memory)" were not confirmed. Our side comes from `library/titles/WHAT_WE_HAVE.md`.

## 1. Core idea

You run a small space agency. You assemble a rocket or plane from parts in a hangar, launch it, steer it by hand through a physics-simulated atmosphere into orbit, and plan burns on a map view to reach moons and planets, land, and come home. Everything is cause and effect: thrust, mass, fuel, drag, gravity. Failure is funny and part of the loop (things snap, tumble, burn). Without the part-built vehicle, the real orbital physics and the "try, crash, rebuild" loop, it stops being this game. The crew are small cheerful figures who are never the danger: the danger is arithmetic.

## 2. Mechanics

**Camera and view**
- **Flight camera**: orbit camera round the craft (mouse drag, zoom), plus a chase/free mode and an inside-the-cockpit view (IVA).
- **Map view**: the solar system drawn as orbit lines on a flat plane, focus on any body or craft, shows predicted paths (patched conic: one body's pull at a time, no n-body) (Wikipedia).
- **Build view**: orbit camera round a craft in a hangar, with a grid and symmetry ghosts.

**Building**
- **Parts and attach nodes**: parts snap onto nodes (top, bottom, sides) or stick to surfaces; mirror symmetry of 2, 3, 4, 6, 8 (memory) copies parts around the axis.
- **Stages**: parts are put into a numbered stage list; one key fires the next stage (engines, decouplers, chutes). Staging order is the player's design.
- **Part families**: command pods and cockpits, fuel tanks, engines, decouplers, control surfaces and wings, landing legs, parachutes, solar panels, batteries, antennas, science instruments, fairings (procedural, 1.0), heat shields, docking ports, ladders. Total stock count: not confirmed.
- **Limits by building level**: the hangar's part-count and mass limits rise with facility upgrades (career) (search summary).

**Flight physics**
- **Thrust, mass and fuel**: every part has mass; engines have thrust and efficiency (specific impulse) that is higher in vacuum than at sea level (memory); fuel drains and mass drops, so the rocket equation applies.
- **Atmosphere**: Kerbin's air is 70,000 m deep (kerbal.wiki); drag, lift (wings and body lift added in 1.0) and shock heating (1.0) are simulated (Wikipedia). Parts overheat and explode without heat shields or a careful path.
- **Joints and breakage**: joints have limited strength; too much force snaps a craft apart (Wikipedia). Slow, floppy long rockets wobble; struts are the cure.
- **Control**: pitch, yaw, roll from control surfaces, reaction wheels and thrusters; SAS holds or follows set headings (prograde, retrograde, radial, target) (memory); RCS pushes in six directions.
- **Throttle**: a continuous 0-100% throttle with cut-off and full keys.
- **Gravity wells and sphere of influence**: each body has a radius and a pull; a craft is under only one body's pull at a time (patched conic, Wikipedia).
- **Time warp**: on-rails warp (orbits advance by formula) up to 100,000x (memory), and a few steps of physics warp up to 4x (memory); warp is blocked in the atmosphere or while thrusting.
- **Landing**: legs, wheels, chutes; touching down above a crash speed destroys parts; splashing down in water floats if the craft is buoyant.
- **Docking**: two ports align and latch; the craft join into one vessel. Needs rotation and velocity matching.

**Navigation and planning**
- **Maneuver nodes**: place a burn on the orbit line, drag handles for prograde/normal/radial change; shows the resulting orbit and the burn time (memory).
- **Navball**: a 3D attitude ball with markers; the main flight instrument.
- **Trajectory details**: apoapsis, periapsis, inclination, encounter markers.

**Crew**
- **Kerbals (crew)**: small people in the pod; they can leave on a spacewalk (EVA) with a limited jetpack fuel, climb ladders, plant a flag, collect samples, repair parts (engineers). They are physically simulated and can die from hard impacts (Wikipedia).
- **Jobs and experience**: three jobs: pilot, engineer, scientist; level 0 to 5 stars (search summary of official wiki); experience is earned once per body per milestone.
- **Gee forces**: high acceleration causes black-out in the cockpit view (memory); not checked for each job.

**Economy and progress**
- **Three modes**: Sandbox (everything free), Science (parts unlocked by points), Career (funds, reputation, contracts) (Wikipedia).
- **Science**: instruments and crew reports give science points by place and situation (landed, flying low, in space high/low); transmitted data returns less than recovered data (memory); points buy tech tree nodes. Early nodes cost tens of science (45 mentioned in a tutorial, search summary).
- **Funds and contracts**: parts cost money; mission control offers contracts (reach a height, orbit, land, rescue a stranded crew, test a part). Missed deadlines and dead crew cost reputation (Wikipedia). Starting funds: not confirmed (a forum post says 50,000; 25,000 also seen) (memory).
- **Facilities**: launch pad, runway, hangars, tracking station, astronaut complex, mission control, research building, administration; each upgrades in levels (3 per the official wiki search summary; one mod page says 4) and raises limits or unlocks features.
- **Recovery**: landing back near the launch site returns a share of the part cost (memory).
- **Resources**: ore drilled from ground, converted to fuel, carried by mining rigs (1.0).
- **Communications (1.2)**: relay antennas; probes without a link cannot be commanded; crewed craft are exempt (memory for the exact rule).
- **Electric charge**: a battery meter drains with probe cores, lights and wheels; solar panels charge; no charge = no control.

**Saving and UI**
- **Quicksave and revert**: save at any moment; revert to launch or to hangar.
- **Cheats**: sandbox, plus cheat menu (memory).
- **UI**: stage list, altitude/speed readouts, resource bars, navball, part menus (right-click for extra actions).

## 3. Themes and features

- **Cartoon space program**: comic tone, small bright crew, big engineering consequences.
- **A tiny home system**: one star, 7 planets, 9 moons (Wikipedia), all smaller than their real counterparts; the home world has a 600 km radius, about 1/10 of Earth (Wikipedia), gravity 9.807 m/s2 (kerbal.wiki), a day of 6 hours (kerbal.wiki lists 21,600 s) and a 70 km atmosphere.
- **Hangar, launch pad and runway complex** as the hub; tracking and mission buildings as menus.
- **Expansions**: historical rocket parts and a mission builder (2018, Wikipedia), and robotic arms, hinges, pistons, rotors, plant-able surface features (2019, Wikipedia).
- **Easter eggs** and in-jokes (a monolith, odd rock arches); not recorded here.
- **Modding**: huge community part and body mods; not copied.

## 4. Level layout and count

- **No levels.** The whole system is one open space. Bodies: 7 planets and 9 moons around one star (Wikipedia).
- **Progression order** (soft gates by physics and tech): 1) a hop above the launch pad, 2) suborbit, 3) stable orbit of the home planet, 4) the two near moons (a flyby, orbit, landing, return), 5) neighbouring planets (an inner and an outer one), 6) the far planets and moons, with the gas giant's five moons as a big finale, 7) returning crew from far away. Each gate is the delta-v budget (total possible velocity change) a craft can afford.
- **Sizes**: home planet 600 km radius (Wikipedia); atmosphere 70 km; low orbit begins at 70 km (kerbal.wiki).
- **Facilities**: about 8 buildings on a small site, always the same layout.
- **Run length**: first orbit in 1-3 hours for a learner; a full career is 100+ hours (memory).
- **Pacing**: build (minutes to hours) -> launch (10 minutes) -> coast and warp -> burn -> arrival.

## 5. Everything with AI

The game has no enemies, animals or non-player characters that think. The only agents are crew, scheduled space bodies and automatic helpers. Health and damage class: crew die from one hard impact or from their craft failing.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | The crew figures (the same small green-skinned cartoon people, three jobs) | Sit in a seat; when out on a spacewalk move by the player's jetpack (limited fuel, memory); walk at a low speed on ground, climb ladders; animate panic when the craft is falling and cheer on landing (memory); die on high-speed impact or when their pod is destroyed; random generation of new hires with names and a "courage" and "stupidity" rating (memory). No autonomous decisions. | **Pod crew** [`h_mascot`, retinted and given a new helmet]: cheerful chibi figures, new name, new skin tone. Moves only under the player's control; animations idle/walk/jump/cheer (we have these clips). |
| A2 | Planets and moons on rails | Each body follows a fixed orbit formula (no collisions between bodies); their pull and size are fixed; day and night follow rotation. | Not a creature: a data record per body, moving along a formula. |
| A3 | Wandering asteroids | Appear in space, orbit the star, can be captured by a craft's claw; have sizes from small to huge (memory). | **Drift rock** [`asteroid_chunk`]: lumpy potato-shaped space rock, on rails. |
| A4 | Crew in distress (rescue contracts) | A stranded crew is shown in orbit or on a surface; they do nothing until picked up by docking or by crew transfer (memory). | **Stranded crew** [`h_mascot`, a different tint]: stands or floats next to a lifeboat; waits. |
| A5 | Automated probe core / autopilot | Holds a set heading (SAS) and thrust; runs out of power and goes dead; needs a signal in later versions. | A control-hold data feature; no model. |
| A6 | Mission control contract giver | A menu list that creates tasks; the player accepts; deadlines run in time. | Offers a UI list; no character. |
| A7 | Non-player vessels from contracts (a satellite or station to rendezvous with) | A craft on a stored orbit; stays still unless you touch it. | **Beacon sat** [`satellite`]: boxy foil-wrapped body with two long arms, on a stored orbit. |
| A8 | Other players | None; single player. | n/a |

Behaviour patterns covered: 1 controlled figure, 3 on-rails objects, 1 waiting rescue, 1 menu giver. The game has no boss.

## 6. Goals and achievements

- **Goal**: no single win. Typical self-made goals: reach orbit, reach each world, land and return, build a base, mine fuel, rescue stranded crew, finish contracts, grow a facility. No lose state other than losing a craft or running out of funds (career).
- **Lose**: crew die, the craft is destroyed, in career funds hit zero and no craft can be built (memory).
- **Achievement kinds** (own words):
  1. First powered lift-off; 2. first suborbital arc; 3. first stable orbit; 4. first return from orbit; 5. first landing on the nearest moon; 6. first return from a moon; 7. first orbit of a neighbour planet; 8. first landing on a neighbour planet; 9. first craft joined in space; 10. first fuel refilled in space; 11. first spacewalk; 12. first ground sample collected; 13. highest science from one trip; 14. longest burn; 15. farthest craft from home; 16. first aircraft flight and landing on a runway; 17. first recovered craft with 100% of the value back; 18. all facilities at the top level; 19. all tech nodes bought; 20. a crew of ten in one craft.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The crew race, their name, their look and the crew names | New crew called "pod crew", a retinted `h_mascot`; names from our own list (section 9). |
| The home planet, its moons, and the star and planet names | Our own planets: a home world "Terra Pico", moons and neighbours with our own names, in `library/` data. |
| The agency, its buildings and fictional companies | "The Pico Program"; building names ours. |
| Every part name and its look (engines, tanks, pods) | Our own part kit with generic words ("lifter engine", "round tank"); built from `cannon`, `fuel_tank`, `silo` shapes. |
| The navball and its exact art | A different attitude indicator (a flat cross-hair with a horizon bar). |
| Contract text and tutorial text | New plain sentences. |
| Music and sound of the original | Our own loops. |
| The "Kraken" joke name and other in-jokes | Our own jokes. |

Not-allowed list for a building agent: the crew race, the real planets' names, any original part name or its silhouette copied, the original soundtrack, the original contract texts.

## 8. Match against what we already have

Base it would run on: neither. The walking sim (`game.cpp`) is closest for a hangar, a launch site and a first-person or follow camera, but `WHAT_WE_HAVE` section 1 says "No rigid bodies, no bouncing, no rolling... Every vehicle, ball or physics game scores 0-10 here." The block sandbox adds nothing here (its crafting is block recipes).

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Part assembly editor | block mode of the level editor (place and remove blocks) | 10 | Needs parts with attach nodes, symmetry, mass; a new editor |
| 2 Staging list | none | 0 | New action list and key |
| 3 Thrust, mass, fuel | none | 0 | New simulation |
| 4 Atmosphere drag and lift | none | 0 | New |
| 5 Heating and part destruction | `Mobs::_puff` (puff effect) | 5 | Needs heat model |
| 6 Joints and breakage | none | 0 | Needs rigid bodies with joints |
| 7 Attitude control, SAS, RCS | none | 0 | New |
| 8 Orbital mechanics (patched conic) | none | 0 | A 2D/3D Kepler solver with sphere of influence |
| 9 Maneuver nodes and map view | `hud.cpp` text and 2D drawing, level editor projects points | 10 | 2D drawing exists; orbit math is new |
| 10 Time warp | `Sandbox._day` clock (sandbox only) | 10 | New scalable clock |
| 11 Landing legs, chutes, crash rule | fall damage rule in the sandbox | 10 | Speed threshold only; part loss is new |
| 12 Docking | none | 0 | New |
| 13 Spacewalk and jetpack | walking body (`game.cpp`) | 20 | Add zero-g free movement |
| 14 Crew jobs and levels | `survival.cpp add_xp` (one level number) | 20 | Jobs as data; XP once per milestone |
| 15 Science experiments and points | `achievements.cpp` counters | 15 | Counters exist; per-place situations are new |
| 16 Tech tree | `crafting.cpp` recipes (unlock by learning) | 25 | Unlock list as data |
| 17 Funds and reputation | none (no money in trading) | 5 | New numbers and UI |
| 18 Contracts | `achievements.cpp` goals shown on screen | 25 | Goal list as data with deadlines |
| 19 Facility levels | `village`/items data | 10 | New |
| 20 Resource mining and fuel | `crafting.cpp` smelting | 20 | Convert input to output over time |
| 21 Comms and power | none | 0 | New |
| 22 Camera orbit and chase | `main.cpp camera` follow camera | 35 | Add orbit and zoom |
| 23 IVA cockpit view | first person camera | 50 | Eye position inside a pod mesh |
| 24 Quicksave and revert | `sandbox_world.cpp save` | 40 | Save any time exists in the sandbox only |
| 25 Three game modes | record data | 40 | Data flags for free parts or paid parts |
| 26 Pause menu | `hud.cpp pause_menu` | 80 | Tuning only |
| 27 Sound set (explosion, hit) | `sfx.cpp`, 54 sounds | 55 | Needs engine roar, wind, decoupler |
| 28 Controls with analogue throttle | keyboard and mouse | 40 | Add held throttle |
| 29 Solar system scale rendering | PS1 renderer with fog | 20 | Needs huge distance range |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Pod crew | `h_mascot` streamer kit actors, clips idle/walk/jump/cheer | 50 | New behaviours: seated, floating, panic |
| A2 Bodies on rails | none | 0 | Formula movement |
| A3 Drift rocks | `asteroid_chunk` model (static) | 30 | Model exists; motion is new |
| A4 Stranded crew | `h_mascot` | 40 | Place and wait; pick-up is new |
| A5 Probe autopilot | `sandbox_bot.cpp` goal loop | 10 | New control logic |
| A6 Contract giver | achievement list on screen | 25 | See mechanic 18 |
| A7 Beacon sat | `satellite` model | 40 | Model exists; stored orbit new |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 One open space with 16 bodies | `worldgen.cpp` endless ground | 5 | Needs spheres, not sheets |
| F2 Home site with hangar and pad | fixed level of `items` | 40 | Hangar and pad models partly exist (`landing_pad`, `start_gantry`) |
| F3 Runway | `landing_pad` | 30 | Needs long flat strip |
| F4 Hangar menu screens | `hud.cpp` sandbox screens (cursor play) | 30 | Mouse-driven screens exist |
| F5 Vehicle parts art | props (`cannon`, `fuel_tank`, `silo`, `race_car_open_wheel`) | 30 | Parts are new but styles exist |
| F6 Soft progression gates | `genres.json` gates, achievements | 25 | Gates are physics, so little needed |
| F7 Auto-player | `game.cpp _bot` | 0 | Bot would have to fly a rocket |
| F8 Cartoon tone | streamer reactions | 50 | Events exist |
| F9 Expansion-style robotic parts | none | 0 | Later |

Counts: mechanics 29 rows, AI 7 rows, features 9 rows, total 45. At 80 or more: 1 of 45 (2%).

## 9. To build (everything under 80)

### Code
1. **Rigid-body craft physics with joints, mass and breakage** (mechs 1, 3, 5, 6, 11, 13 lifts).
2. **Orbit solver, sphere-of-influence changes and time warp** (8, 10, A2, F1).
3. **Flight dynamics: thrust, fuel, drag and lift, control wheels, SAS** (2, 3, 4, 7, 29).
4. **Hangar editor with attach nodes, symmetry and stages** (1, 2, F5).
5. **Map view and maneuver nodes** (9, 22).
6. **Docking** (12) and zero-g spacewalk (13).
7. **Economy layer**: funds, reputation, contracts, tech tree, facilities (16-19, 25).
8. **Power and communications** (21) and mining (20).
9. **Bot that can fly** (F7).

### Model / art
1. Pod crew retint and a helmet (A1, A4).
2. Part kit (engines, tanks, pods, legs, chutes, panels, ports): picture wanted: a one-page sheet of round, cheerful rocket parts.
3. Hangar, pad, runway and tracking station models (F2, F3).
4. Planets and moons as simple coloured spheres with fog-safe distance (F1).
5. Attitude indicator art.
6. Engine roar and wind sounds.

## 10. Not verified

- **Looked up**: Wikipedia (release dates, three modes, 7 planets, 9 moons, 600 km radius, patched conic, crew death, heating, joint limits, version features); kerbal.wiki Kerbin page (600 km, 9.807 m/s2, 70,000 m atmosphere, 70 km low orbit; its rotation figure conflicts: 21,600 s versus "1 day", so the 6-hour day is a best reading); web-search summaries of the official wiki (levels of experience 0-5, facility levels 3, reputation unlocking contracts, science-node costs).
- **Official wiki** (wiki.kerbalspaceprogram.com) refused automated reads: counts, costs, starting funds, part counts and the facility table are still from memory or conflicting summaries.
- **Still from memory**: symmetry counts, on-rails warp 100,000x, physics warp 4x, vacuum versus sea-level engine efficiency, SAS modes, G black-out, funds start, recovery share, comms exemption, hire "courage/stupidity" ratings, run lengths, 8 buildings, maneuver node details.
- **Edition**: breakdown is the 1.0 baseline with later 1.x items marked; expansion content mentioned only in section 3.
- **Project**: all scores come from WHAT_WE_HAVE; no code was opened. The match is poor because the project has no vehicle physics at all.
- **Owner decision**: the crew's cheerful-cartoon look is the original's trademark; kept the mechanics, changed look and name.
