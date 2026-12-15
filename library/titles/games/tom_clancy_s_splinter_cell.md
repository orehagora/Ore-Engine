# Breakdown: Tom Clancy's Splinter Cell (2002, single player, the first game)

Facts from Wikipedia (platforms, gear, light meter, engine, settings) and a web-search summary of a review; everything marked
"(memory)" could not be confirmed. Own words throughout. Our side from `library/titles/WHAT_WE_HAVE.md`.

## 1. Core idea

A lone covert agent works through night-time indoor sites in third person, staying in shadow, keeping quiet and taking
guards out silently or avoiding them. A visibility meter shows how lit you are, and light and noise are what guards
react to. Alarms are limited: trip too many and the mission fails. Without shadow-based hiding (light level decides
detection), non-lethal and silent takedowns, and a limited alarm budget, it is not this game.

## 2. Mechanics

| # | Mechanic | How it works |
|---|---|---|
| 1 | Third-person camera | Follows the agent from behind; first-person look and aim on a button, pressed to walls for cover views. |
| 2 | Light meter (stealth) | HUD bar shows how visible you are, from dark to fully lit; guards spot you in light much sooner. |
| 3 | Sound meter (noise detection) | A second reading of how loud you are; walking speed and floor type change it (memory: three speeds, crouching quietest). |
| 4 | Speeds and crouch | Walk at stick pressure, crouch-walk; running is loud. |
| 5 | Climbing | Mantle and climb ledges, hang from pipes, split jump between narrow walls. |
| 6 | Silent takedown (stealth takedown) | Sneak behind a guard to grab; then interrogate, knock out, or use as a human shield. |
| 7 | Light shooting | Shoot out lights (and most cameras; armoured cameras are bulletproof) to make shadows. |
| 8 | Night and thermal vision (new mechanic) | Goggles help in darkness, smoke or fog. |
| 9 | Weapons (shooting) | Suppressed pistol (some missions), suppressed rifle with scope (a few missions). Limited ammo. |
| 10 | Rifle launcher (grenade launcher) | Fires ring airfoil rounds, sticky shockers, gas grenades; also a sticking camera for surveillance. |
| 11 | Alarm budget | Raised alarms make guards more aggressive and wear armour; too many fails the mission (memory: limit varies, often 3). |
| 12 | Body discovery (stealth) | A guard who finds a downed body raises alarm; hide bodies in shadow (memory, confirmed only for a sequel). |
| 13 | Objectives (missions) | Each mission has a list of tasks (hack, steal, rescue, destroy) given by radio. |
| 14 | Hacking and doors | Keypads, retinal scanners and computers take items or codes (memory). |
| 15 | Saving (save slots) | Quick save with a count limit per mission on higher difficulty (memory). |
| 16 | Difficulty | Several levels changing AI alertness and save count (memory: three). |
| 17 | Extra missions | Three downloadable missions for the Xbox and Windows editions (a sub infiltration and others). |

## 3. Themes and features

- Modern spy thriller: night, shadows, tech gadgets, a cold clinical tone.
- Settings are enclosed sites, in play order: a training facility at a military base (the first mission), a police station in a city at night, a government ministry, an oil platform at sea, an intelligence office building, an office tower, an embassy, a slaughterhouse, a government palace; the download missions add a power plant and a submarine.
- Teen-rated violence: the design leans toward silent and non-lethal play.
- Ports on several systems; one has a bomb-type weapon added and another a link-cable map (version differences noted in section 10).

## 4. Level layout and count

- About 9 missions in the story (memory) plus 3 download missions; each is one self-contained site of several rooms and floors, loaded in at most a few parts.
- Layout style: dim corridors with pools of light, vents, balconies, catwalks and side routes; a main path and one or two stealthy alternatives; guards in loops of 2-4 plus fixed cameras.
- Gate order: strictly linear missions; inside one, locked doors and codes gate the next area.
- Run length: about 8-12 hours for the campaign (memory); a mission 20-40 minutes (memory).

**Units in play order** (the original's own units; sources in section 10). A training mission, nine story missions (memory: the plot on Wikipedia gives the order of places, not the split), then three download missions:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Training: an obstacle course in a training facility at a military base | about 8 stations in a row (memory) | about 15-20 minutes (memory) | Walk, crouch, climb, pipe hang, split jump, the light meter, a first silent takedown on a practice guard |
| 2 | A police station in a city at night: rooftops, a burning flat, the station's offices | 2 parts (memory) | about 30-40 minutes (memory) | First patrol guards, shooting out lights, interrogation, locked doors with codes |
| 3 | A government ministry: courtyard, offices, a lift shaft | about 2 parts (memory) | about 30-40 minutes (memory) | Cameras, the alarm count, a prisoner to grab and question |
| 4 | An oil platform at sea | about 2 parts (memory) | about 30-40 minutes (memory) | Open decks with wind and catwalks, more armoured guards (memory) |
| 5 | An intelligence office building at home | 1 site of several floors (memory) | about 30-45 minutes (memory) | A no-kill rule (memory), friendly guards who must not be shot, a laptop to plant |
| 6 | An office tower held by gangsters | several floors (memory) | about 30-40 minutes (memory) | Hostages, a technician to rescue, a timed escape (memory) |
| 7-9 | An embassy, a slaughterhouse, the embassy again | 3 missions (memory) | about 30-45 minutes each (memory) | Strict no-alarm rules, soldiers to rescue, a general to capture |
| 10 | A government palace (the finale) | about 2 parts (memory) | about 40-60 minutes (memory) | The toughest guards, the last chase, the ending |
| 11-13 | Download missions: a power plant and a submarine | 3 missions (GOG listing) | about 30-45 minutes each (memory) | Harder guard counts, no new mechanics (memory) |

**Unit 1 for our build**: unit 1, the training course in a training facility at a military base, about 8 stations along one indoor and yard course of roughly 120 x 40 m (memory), about 15-20 minutes first time (memory).

## 5. Everything with AI

Health class: light = down in 1-2 shots or one takedown, medium = 3-4 shots.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Patrol guards | Walk loops; see you in light within a cone (memory: about 90 degrees); hear loud steps within a radius; on sight go to alert, shoot, call others; investigate noises and downed bodies; light health. | **Lamp Warden** (`goblin`): hunched lantern-bearer; beam is the cone. |
| E2 | Standing or sleeping guards | Stay put or doze; wake on noise. | **Dusk Sentry** (`wrapped_shambler`): tall bound-head figure standing still. |
| E3 | Armoured guards (after alarms) | Same AI, body armour (more health), appear after an alarm count is raised (memory). | **Helm Hauler** (`armoured_ogre`): round giant, slow. |
| E4 | Wall and ceiling cameras | Fixed or sweeping view, raise alarm on sight; shot out or blinded in the dark; some armoured. | **Eye Pod** (`security_drone`): egg-shaped hover robot on a mount. |
| E5 | Turrets and robots (late sites, memory) | Fire on sight in an arc. | **Brass Stinger** (`turret`): eight-sided gun emplacement. |
| E6 | Guard dogs (memory, few if any in this game) | Chase by sound. | **Kiln hound** (`shadow_hound`): gaunt black hound. |
| E7 | Hostages, scientists and civilians | Cower, follow orders, can be shot by mistake (fail). | **Lamp Warden** civilians use `h_civilian` (reuse). |
| E8 | Final-mission antagonist guards | Same AI with more health and better aim. | **Helm Hauler** variant. |
| E9 | Radio handler (voice only) | Gives objectives and hints. | New voice lines; **Radio Reel** (new model: hand-crank radio set). |

Look-alike groups: E1/E3/E8 same AI at different health; E4/E5 fixed sensors.

## 6. Goals and achievements

- **Goal**: finish every mission's objective list unseen or with few alarms.
- **Win**: finish every mission.
- **Lose**: death, too many alarms, a dead hostage, or a failed objective.

**Unit 1 must-complete** (each one a check can tell is done):
- Reach the end of the training course (the exit flag).
- Climb one ledge, hang from one pipe and cross one split-jump gap.
- Cross one lit stretch while the light meter reads in shadow.
- Take down one practice guard from behind.
- Shoot out one light.

- Achievements (our words): 1 Clear a mission unseen. 2 Finish with zero alarms. 3 Finish with no kills. 4 Take down 20 guards quietly. 5 Use a human shield. 6 Shoot out 10 lights. 7 Finish without using night vision. 8 Hide a body. 9 Interrogate 5 guards. 10 Finish on top difficulty. 11 Finish under 10 minutes for one site. 12 Never fire a shot. 13 Use the camera launcher 5 times. 14 Complete all extra missions. 15 Climb a pipe route. 16 Finish without saving. 17 Hack every console. 18 Finish the first training course. 19 Knock out a guard in the first city mission.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title and the author's brand name on it | Own title |
| The agent, his cover story, handler, plot and voices | New agent, new handler, new plot |
| The named pistol, rifle and launcher gadgets | Generic names: suppressed pistol, silent rifle, launcher |
| The three-bar goggles look and the meter art | Own HUD meter art |
| Every named mission, map and sequence of rooms | Own sites (section 4) |
| Guard uniforms and enemy faction names | New models in section 5 |

Not allowed for a building agent: no real organisation or agency names, no famous characters, no the original's mission layouts, no music themes.

## 8. Match against what we already have

Base: the block sandbox has creature AI and a third-person-like body in the walking sim only; a stealth game needs the walking sim with enemies, which does not exist. Nothing in the walking sim has health or enemies; the sandbox's 16 m through-walls sensing is the opposite of stealth.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Third-person camera | orbit camera, over-the-shoulder aim, cover points | 80 | `"orbit"` with aim; wall cover views from `"cover"` |
| 2 Light meter | stealth light gem (LIT / IN SHADOW / HIDDEN / SEEN), light `zones` | 80 | Light zones laid by hand round each lamp |
| 3 Sound meter | stealth hearing by speed (walk 6 m, run 12 m) | 60 | Join `Stance::noise`, add floor type and a meter |
| 4 Speeds and crouch | stances base: sprint, crouch, prone, noise per stance | 80 | Data |
| 5 Climbing | mantle and `climb` boxes | 50 | Pipe hang and split jump to write |
| 6 Silent takedown | stealth takedown H from behind | 60 | Grab, interrogate and human shield to write |
| 7 Light shooting | guns hit things; light zones are fixed | 30 | A shot lamp turns its zone dark |
| 8 Night and thermal vision | PS1 shader tint | 15 | Colour passes |
| 9 Weapons | guns base: sidearm, rifle kinds, mags, ammo reserve; `camera-zoom` | 80 | Data kinds; shots already make no noise |
| 10 Rifle launcher | guns lobber and blast kinds with a stun `effect` | 50 | Sticky shock, gas cloud, camera round to write |
| 11 Alarm budget | stealth `spotted` events, trigger `counter` rules | 50 | Count alarms, lose at the limit, armour guards after each |
| 12 Body discovery | stealth bodies and `body_found` search | 60 | Carry and hide bodies to write |
| 13 Objectives | quests and missions base | 80 | Stages of objectives per mission |
| 14 Hacking and doors | `code_locks`, `hacking` panels, locked doors | 80 | Data |
| 15 Saving | checkpoints and save slots | 80 | Rule `checkpoint`, a save count per difficulty |
| 16 Difficulty | `difficulty` (extras_g) | 80 | Data |
| 17 Extra missions | level chain (`next`) | 60 | More records; levels to build |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 patrol guard | stealth guards: cone, light, hearing, patrol, call 10 m | 80 | Data |
| E2 sleeping guard | stealth guard at a post with `sweep` | 70 | A dozing state (no sight until a noise) |
| E3 armoured guard | creature health data, waves `start.flag` | 60 | Spawn on the alarm count |
| E4 camera | still stealth guard kind with sweep (no attack) | 50 | A sensor that only alarms; shot out |
| E5 turret | ranged creature, `armed` guns | 60 | Fixed arc |
| E6 dog | stealth hearing, nav paths, packs | 70 | Data |
| E7 civilian | passive flee, conversations | 50 | Cower, fail rule |
| E8 final guard | stealth guard with more health | 80 | Data |
| E9 handler | trigger `say`, conversations | 50 | Radio lines on triggers |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 9 + 3 missions | fixed levels, level chain | 45 | Interior levels |
| F2 Interior sites with shadow pools | no interiors in the smooth world; props from catalog | 35 | Build rooms from level pieces |
| F3 Linear mission gates | `next` chain, locked doors, flag doors | 80 | Records |
| F4 Dark look and fog | PS1 fog, ambient | 80 | Tuning |
| F5 Guard routes | stealth `patrol` points | 80 | Data |
| F6 Mission failure rules | trigger rules, ui `lose` | 50 | Fail on a dead hostage, alarms, objective |
| F7 Achievements | data list | 70 | New counters |
| F8 Unit 1 training course in a training facility | fixed level, level pieces, mantle, stances, stealth | 60 | Build the course; pipe hang and split jump missing |

Counts: mechanics 17, AI 9, features 8 = 34. At 80 or more: 13 of 34 (38%) (1, 2, 4, 9, 13, 14, 15, 16, E1, E8, F3, F4, F5).

## 9. To build (everything under 80)

### Code

1. **Alarm budget and fail rules**: count alarms, armour guards after each, lose at the limit or on a dead hostage (lifts 11, E3, F6).
2. **Takedown extras**: grab, interrogate, human shield, carry and hide bodies (6, 12).
3. **Light and sound**: a shot lamp darkens its zone, stance and floor noise joined to hearing (3, 7).
4. **Sensors**: alarm-only cameras, fixed-arc turrets, a dozing guard (E2, E4, E5, E6).
5. **Movement extras**: pipe hang, split jump (5, F8).
6. **Gadget rounds and goggles**: sticky shock, gas, camera round, night and heat views (8, 10).
7. **Radio lines, civilians, mission content** (E7, E9, 17, F1, F2).

### Model / art

- New models: Radio Reel; reuse the rest from section 5. Interior sets from level pieces (`scifi_corridor_wall`, `scifi_door_frame`, `ceiling_light`).
- picture wanted: a dark corridor with one light pool and a guard cone, for sizing the meter at TV size.

## 10. Not verified

- Looked up: Wikipedia (release dates, platforms, gear, light meter, engine, settings, ports) and a web-search summary of a review (alarm hierarchy, noise, extra missions).
- Still from memory: mission count, alarm limit, cone angle, sound meter levels, armoured guards, body discovery, difficulty count, save limits, mission lengths. Fandom and Giant Bomb were not read.
- Owner decision: none; the game's own gadgets are renamed.
- WHAT_WE_HAVE was trusted; no code opened.
- Deepen pass (30 Nov 2026): looked up Wikipedia (the plot's order of places, light meter, takedowns) and a web-search summary (two embassy missions, the cut power plant, the download missions from the GOG listing). Still from memory: the training course's stations and size, the split of places into missions, every unit's minutes and parts, the no-kill office mission. Added the unit table, unit 1 line, Goal/Win/Lose, unit 1 must-complete, achievements 18-19, row F8; tagged 9 section 2 names (8 mapped, 1 new mechanic).
- Rescored 28 stale rows against WHAT_WE_HAVE (stealth, stances, orbit, guns, quests, code locks, hacking, saves, difficulty bases): 3% -> 38%.
