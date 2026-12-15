# Breakdown: Jetpack Joyride (2011, the mobile original, single player)

Facts looked up on Wikipedia (Jetpack Joyride article) and in one web search result summary (MobyGames, Windows Central, fan wiki snippets) in November 2026. The Fandom wiki was not opened (refuses automated reads). Many numbers are "(memory)". Our project facts come from `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

A one-button endless side-scrolling runner: a man with a jetpack flies through a long laboratory corridor that scrolls by itself; holding the screen thrusts him up, letting go makes him fall. He dodges zappers, missiles and lasers, collects coins, and dies on one touch. A run lasts seconds to minutes and ends in a score of metres. What cannot be removed: the hold-to-rise, release-to-fall control with automatic speed, instant death from hazards, the three active missions that give every run a purpose, and the coin shop that makes the next run stronger. The feel is quick, silly and one more try.

## 2. Mechanics

### Camera and view
- **Fixed side view**: the camera is locked on the player's horizontal position; the corridor scrolls past; the player stays near the left third. (memory)

### Movement and control
- **One-touch thrust**: holding the screen fires the jetpack, releasing lets him fall; speed is automatic, only vertical movement is the player's (Wikipedia).
- **Ground and ceiling**: floor and ceiling limit the height; he runs on the floor when he lands. (memory)
- **Automatic speed**: the corridor scroll speeds up as distance grows; the first 1000 m or so is easy (windows central snippet); exact speeds not found.
- **Distance score**: metres travelled are the main score. (memory)

### Hazards
- **Zappers**: the most common obstacle; yellow and orange rotating ones; they differ in length; contact is instant death (fan wiki snippets, Wikipedia).
- **Missiles**: a warning sign appears, the missile locks onto the player's height and flies across the screen (search snippets); sources disagree on side (left or right), so the side is version-dependent.
- **Lasers**: fired between two beam emitters at the sides of the screen; last about 1 second; above about 6000 m lasers stop appearing (fan wiki snippet).
- **Rule of exclusion**: zappers do not appear during a laser sequence or while riding the Strong Arm Machine (snippet).

### Pickups and economy
- **Coins**: patterns of coins in the air or on the floor; collected for the shop. (memory)
- **Spin tokens**: collected in a run and spent at the end on a slot machine, one token a spin; unused tokens cash in at 100 coins each (Wikipedia).
- **Slot prizes**: coins, extra tokens, a head start, a revival and explosives that fling the body after death (Wikipedia).
- **Missions**: three active at any time, each worth 1 to 3 stars; finishing adds its stars to the level and gives a new mission; unlocking a star directly costs 500 coins (Wikipedia). Examples: pass scientists, avoid coins for a distance, fly near zappers, near-miss missiles (search snippet).
- **Gadgets**: two equipped at once, three after a purchase (Wikipedia); for example one that deactivates some zappers, one that lets him jump on the ground without firing (snippet).
- **Jetpacks**: alternative jetpacks change the way the thrust looks and some stats; the number was not found.
- **Badges**: 125 random badge awards after reaching the top level (Wikipedia).

### Vehicles
- **Vehicle boxes**: pick up a box and ride a vehicle with its own control (a hog, a flying bird, a gravity switch suit, a teleporter and so on); a hit destroys the vehicle first and the player survives once. (memory)
- **Eight base vehicles** plus five event ones and a later ninth; most come in magnetic and golden versions (Wikipedia). Their names go on the redesign list.
- **Strong Arm Machine**: a later large walking mech vehicle (Wikipedia).

### Saving and UI
- **HUD**: distance in metres, coins this run and mission progress. (memory)
- **End screen**: distance, coins, missions done, spin slot, then Retry. (memory)
- **Saving**: coins, level, missions, gadgets and unlocks kept on the device.

## 3. Themes and features

- **Laboratory interior**: a long corridor with windows, vents, hatches, scientists and wall gadgets; decor changes by area. (memory)
- **Tone**: silly and bright; the hero escapes with a stolen prototype.
- **Outfits and jetpack looks**: cosmetic costumes bought with coins. (memory)
- **Events**: seasonal vehicles and missions (Wikipedia: five special event vehicles).
- **Platforms**: iOS first (1 September 2011); many ports (Wikipedia).

## 4. Level layout and count

- **One endless corridor, built from set pieces**: the game strings together rooms (blocks) of about one screen width, each a hazard pattern chosen from a pool; no fixed level order. Recorded as rules: a block is a screen wide; the next block is picked at random; difficulty by distance (memory).
- **Pool size**: dozens of hazard patterns per hazard type (memory); not looked up.
- **Zones**: a few visual areas that repeat as you go (memory).
- **Run length**: 20 seconds to several minutes; average run is under 2 minutes. (memory)
- **Progression**: no gates; coins buy gadgets, jetpacks and costumes; mission level grows with stars.

## 5. Everything with AI

There is almost no AI: hazards follow set patterns. Replacements keep the behaviour and are new things.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| J1 | Zappers (static and rotating, varied length) | Fixed beam between two nodes; some rotate at set speed; kill on touch; length 1-3 units. (memory) | **Thorn bars** [new model: a glowing vine bar between two knobs] |
| J2 | Missiles | Warning sign shows for a moment at the lock height, then the missile flies across the screen at a set speed; kills on touch; the warning gives a reaction time of about 1 s. (memory) | **Darts** [`fire_sprite` as the flying hazard; the warning mark a new HUD icon] |
| J3 | Lasers (beam emitters) | Warning flash for a moment, then a one-second beam across the whole screen between side emitters; rows of beams in sets; no lasers above about 6000 m (snippet). | **Beam walls** [`turret` at each side; beam a new glowing line] |
| J4 | Scientists | Walk along the floor, stop, wave or panic when the player passes; no threat; counted in missions. (memory) | **Floor critters** [`snow_slider`]: wander the floor, scatter when the player passes |
| J5 | Vehicle boxes | A pickup that gives a vehicle for one hit's worth of life; appears every few hundred metres. (memory) | **Ride pods** [`treasure_pedestal` plus `item_crate`] giving a mount |
| J6 | Coin patterns | Rows, arcs and word shapes placed at set heights; collected on touch. (memory) | `coin` pickups in our own shapes |
| J7 | Strong Arm Machine (a big walking mech) | A walking mech vehicle: a different control mode, no zappers while riding it (Wikipedia/snippet). | **Stomp frame** [`mech_walker` with the player as rider] |
| J8 | Rotating spinning hazards ("flame" or "saw" blocks in set pieces) | Fixed pieces that rotate; kill on touch. (memory) | `spike_ball_swing` |
| J9 | Background wall gadgets (vents, hatches, computers) | Decor only; some react to a passing hit (hatch opens). (memory) | `wall_vent`, `computer_console`, `ceiling_light` |

## 6. Goals and achievements

- **Goal**: fly as far as possible; finish missions; earn coins; unlock gadgets and costumes; **lose**: any hazard touch with no vehicle or revival.
- **Achievement kinds** (our words):
  1. Fly 1000 metres in a run.
  2. Fly 5000 metres in a run.
  3. Collect 100 coins in one run.
  4. Finish a first mission.
  5. Finish a mission of three stars.
  6. Reach mission level 10.
  7. Pass 10 floor critters in one run.
  8. Near-miss five darts in one run.
  9. Fly past 20 thorn bars without touching them.
  10. Survive a beam wall.
  11. Ride a pod and survive a hit.
  12. Spin the prize wheel ten times.
  13. Win a revival from the wheel.
  14. Buy a gadget.
  15. Equip three gadgets.
  16. Buy a costume.
  17. Fly 6000 metres, past the last beam wall.
  18. Collect 1000 coins over many runs.
  19. Finish a run without touching the ground.
  20. Finish all three active missions in one run.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title Jetpack Joyride and the working title | our own prompt-derived title |
| Hero Barry Steakfries and his story | an invented hero, `h_adventurer` kit or a new small pilot model |
| The eight base vehicles, event vehicles and the walking mech by name and look | invented pods: e.g. a hopping cart, a glider, a gravity-flip suit (new models, see section 9) |
| Real or branded event vehicles (a time machine car, a ghost-hunting car, a shuttle) | not used; own seasonal pods |
| Gadget names and effects list | invented gadgets: a spark damper, a tiptoe boot, a coin pull |
| Jetpack names and looks | invented thrusters |
| The slot machine screen art and prize order | our own wheel layout |
| The 125 badge list | our own 20 achievement kinds |
| Level and background art, corridor set pieces | not copied; own blocks (section 4) |
| Sounds and music | `music_walk`, `powerup`, `coin` |

Not-allowed list for a building agent: no hero name, vehicle name, gadget name or art; no copy of any set-piece pattern; no copy of mission texts.

## 8. Match against what we already have

Base: the walking sim (third person, `cam.offset`; `mover.lock` can pin one axis for a side view, no record uses it). It has `coin`, `heart`, `gem` pickups, `spike_trap`, `boost_pad`, sounds `coin`, `powerup`, `hurt`. It has no enemies, no health, no timers, no scrolling world, no zappers and no auto-run; hazards are "none" in the walking sim.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Fixed side view | `cam.offset` to the side, `mover.lock` x or z | 45 | Look-ahead and bounds are missing |
| M2 Hold to thrust, release to fall | mover jump 1 m, gravity 22 | 30 | Needs a hold-thrust force and speed cap |
| M3 Ceiling and floor limits | collision boxes | 60 | Corridor of boxes |
| M4 Automatic scroll with rising speed | none (player-driven) | 15 | New auto-run speed curve |
| M5 Distance score | none | 10 | New counter and HUD |
| M6 Instant-death hazard touch | sandbox hurt only | 15 | Walking sim has no health |
| M7 Zappers | none | 5 | Hazard objects with a kill test |
| M8 Warned missile | sandbox creature bolt (16 m/s) | 20 | New warning icon and lock logic |
| M9 Laser beam sets | none | 5 | New |
| M10 Coins | `coin` pickup, sound | 90 | Place patterns |
| M11 Spin tokens and wheel | none | 5 | New menu |
| M12 Three active missions with stars | achievements per record | 40 | Mission pool and rotation new |
| M13 Gadgets and slots | items in sandbox | 15 | New equip screen |
| M14 Jetpack variants | none | 5 | Data on thrust force |
| M15 Badges | achievements | 50 | Data list |
| M16 Vehicle pods (one-hit shield) | none | 10 | New mount system |
| M17 Revival | sandbox death and bundle | 15 | New one-time rescue |
| M18 HUD (distance, coins, missions) | one text label | 15 | Extra counters |
| M19 End screen and retry | LEVEL CLEAR text, menu | 35 | Retry button and slot |
| M20 Saving coins and unlocks | `user://levels.json` only | 25 | New save of shop data |
| M21 Shop for costumes and gadgets | none | 5 | New |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| J1 Thorn bars | `spike_trap`, `spike_ball_swing` props | 35 | Models exist, kill test and rotation new |
| J2 Darts with warning | sandbox bolts | 20 | New warning |
| J3 Beam walls | `turret` model | 20 | New beam and timing |
| J4 Floor critters | wandering creatures, `snow_slider` | 55 | Add scatter |
| J5 Ride pods | `item_crate`, pickups | 15 | Mount mechanic new |
| J6 Coin patterns | `coin` | 85 | Pattern data |
| J7 Stomp frame | `mech_walker` model (quadruped) | 15 | Rideable control new (`rideable` is a flag only) |
| J8 Rotating pieces | `spike_ball_swing` | 40 | Rotation new |
| J9 Wall gadgets | `wall_vent`, `computer_console` | 90 | Props placed |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Endless corridor of set pieces | endless chunks; fixed level `items` | 30 | Needs scrolling block pool |
| F2 Hazard pool by distance | none | 10 | New difficulty curve |
| F3 Laboratory look | `scifi_corridor_wall`, `scifi_door_frame`, `airlock_door` | 85 | Tile the corridor |
| F4 Costumes and thrusters | streamer kit hats and parts | 55 | Swap data; shop new |
| F5 Event vehicles | none | 0 | Dropped or later |
| F6 Music and sounds | `music_walk`, `coin`, `powerup`, `hurt` | 80 | |
| F7 Pause menu | pause menu | 75 | |
| F8 Progress loop (missions and levels) | achievements | 40 | |

Counts: mechanics 21 rows, AI 9 rows, features 8 rows, total 38. At 80 or more: 5 of 38 (13%): M10, J6, J9, F3, F6.

## 9. To build (everything under 80)

### Code
1. **Auto-run side scroller mode** (lifts M1, M2, M3, M4, F1): locked axis, auto speed curve, hold-thrust force, floor and ceiling.
2. **Hazard kill and health-free death** (lifts M6, M7, J1, J8, M17): touch test, one-hit rule, run end and retry.
3. **Block pool spawner and difficulty by distance** (lifts F1, F2, M9, J3): pick set pieces, laser cut-off at a distance.
4. **Missile with warning** (lifts M8, J2).
5. **Run HUD and end screen** (lifts M5, M18, M19).
6. **Mission, token and slot systems with saved shop data** (lifts M11, M12, M13, M14, M15, M20, M21, F4, F8).
7. **Ride pods** (lifts M16, J5, J7).

### Model / art
- A small pilot with a jetpack (new model: round-helmeted figure with a flame pack).
- Thorn bar (new model: glowing vine between two knobs), beam line (new effect), dart warning icon.
- Three ride pods (new models: hopping cart, glider, flip suit).
- picture wanted: a one-screen corridor with hazards for style.
- picture wanted: the prize wheel layout.

## 10. Not verified

- Looked up: Wikipedia Jetpack Joyride (first release 1 September 2011, developer, platforms and dates, one-touch control, zappers, missiles, lasers, spin tokens at 100 coins each, slot prizes, eight base vehicles and event vehicles, three active missions of 1 to 3 stars at 500 coins a star, 125 badges, two gadgets expandable to three, Metacritic 90). Search summary of fan wiki and review pages: laser one second and 6000 m cut-off, warned missiles, zapper types, gadgets.
- Still from memory: scroll speed values, set-piece pool size and block width, coin pattern shapes, vehicle-hit rule, run length, number of jetpacks, HUD details, scientist behaviour, corridor zones, saving details.
- The Fandom wiki was not read; sources disagree on the missile's side, so it is version-dependent.
- Read in our project: `WHAT_WE_HAVE.md` only.
- Owner decision flag: the jetpack-with-a-machine-gun gimmick is the game's trademark; kept as plain hold-to-thrust, own look.
