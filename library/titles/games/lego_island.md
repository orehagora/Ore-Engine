# Breakdown: LEGO Island (1997, PC, single player, first-person toy-brick adventure)

Edition chosen: the original Windows release of 26 September 1997 (Mindscape, developed by Silicon Knights). The later console ports, the sequel (2001) and the spin-offs are not used. Facts came from the English encyclopedia article, a community classic-games wiki, a decompilation project page and search summaries (section 10). Our side comes from `library/titles/WHAT_WE_HAVE.md`. All wording is our own. The toy brand, its brick shapes and its characters go on the must-be-redesigned list (section 7); the mechanics are kept.

## 1. Core idea

A small toy-built island you wander freely, where each of five citizens has the same jobs but a different spot to do them, and every job pays out in coloured bricks. You build vehicles from a pile of parts in a workshop, then drive them: a car on a race track, a jet ski on the water, a tow truck, an ambulance, a helicopter. A prisoner in the island jail can be freed by accident when one character delivers a pizza after the helicopter has been built, which turns the island into a chase to take back a stolen power brick. There is no timer, no lives and no game over: a child can wander, click on people and hear them react. Cannot be removed: the open island, the build-then-drive vehicle loop, five characters with the same jobs in different places, the pizza-and-prisoner story hook, and the soft failure (nothing ever punishes you hard).

## 2. Mechanics

**Camera and view**
- **First-person walk**: the view is the character's eyes; the mouse looks round and the arrow keys or mouse walk; a key toggles between free look and a fixed camera (community wiki).
- **Fixed interior screens**: building interiors (the information centre, workshops, the pizzeria) are fixed or pre-rendered screens with arrow signs you click to move between them, not free-walk rooms.
- **Vehicle views**: while driving you look from the vehicle, with the mouse or keys steering.
- **Cut-scene view**: short scripted shots for the story hook and the ending.

**Movement**
- **Walking**: speed and turning fixed; walk into a doorway or click an entrance to go in.
- **Skateboard**: the hero character can skate (a hero-only move used in the chase mission; speed higher than walking, memory on numbers).
- **Vehicles**: car (road), jet ski (water), dune buggy (off-road), motorbikes (road), helicopter (air), tow truck, ambulance; each has steering and acceleration; no vehicle damage.
- **Flying**: the helicopter flies over the island with up and down control (memory on altitude limits).

**Building and customising**
- **Vehicle builder**: choose parts of a vehicle from a pile at a workshop (race car at the track, jet ski at the beach, dune buggy at the gas station, helicopter at the police station); pick colours and a few shapes; finish and drive it.
- **Colour change**: clicking an island person or a plant changes their clothes or colour (the article says you can customise NPCs and vegetation); some NPCs also change when you click again (memory on cycle).
- **Character choice**: five playable characters picked at the start; each has the same five tasks but different delivery spots.
- **Builder helper**: a mechanic NPC explains building and runs the workshop.

**Missions and rewards**
- **Motor race**: two-lap race on the track against two AI racers; win to earn a brick.
- **Jet ski race**: a race on the water at the beach; win for a brick.
- **Pizza delivery**: take pizzas from the pizzeria to a delivery spot that depends on the character; obstacles can block the shortest route.
- **Tow job**: a gas-station task with a tow truck.
- **Ambulance driving**: a hospital task.
- **Rewards**: a red, blue or yellow brick per task done and per finish rank (three levels); the Score Cube in the information centre shows which character finished which tasks (the encyclopedia article says bricks are viewed there).
- **No timer or lives**: every task can be retried at once.

**Story hook**
- **The prisoner mission**: if you are the pizza-delivery hero and the helicopter has been built, a pizza delivery sends you to the jail; the prisoner takes the pizza and its hot fumes melt his lock (community wiki).
- **The escape**: the prisoner takes the helicopter, steals the power brick, wrecks the helicopter, escapes in an ambulance, drops helicopter pieces around the island and "de-bricks" buildings as he goes.
- **The chase**: you rebuild the helicopter from the dropped parts, lead the two police characters to him and slow his motorbike by throwing pizzas from the air (a search summary).
- **Two endings**: caught and jailed (the island celebrates the hero); if he reaches the pizzeria a bad ending plays and he gloats before the guide says the island can be rebuilt.
- **Optional story**: nothing forces you into the story; without the helicopter the prisoner stays in jail and only taunts.

**World and ambient**
- **Open island**: one outdoor map with named areas (information centre, park, gas station, beach, racetrack, hospital, residential area with a hidden cave, pizzeria, police station); nine listed in the community wiki.
- **Roads and paths**: a road loop joins areas; footpaths and a beach.
- **Ambient shows**: a flying-performer act in the park, a character with a spilled load, a jukebox that plays a song at the pizzeria until it ends or you enter a building.
- **Click-to-react NPCs**: nearly every person says a line or does a small action when clicked.
- **Easter eggs**: hidden things (a cave with a character, special sounds); memory on count.
- **Day length**: no clock; the sky stays at one time of day except in special scenes (memory).

**Saving and UI**
- **Profiles**: sign in by writing your name in a big book at the information centre; progress is kept per name (the wiki says the sign-in is at the information centre; number of profiles: memory).
- **Score Cube**: the 3D cube of coloured bricks per character per task.
- **Guide character**: the island's creator greets you, gives help and takes you into the information centre menu.
- **Settings screen**: a launcher with graphics and sound choices (memory).
- **Music and sound**: a score by area, vehicle engine sounds, character voices on every click.

## 3. Themes and features

- **Tone**: bright, silly, child-friendly; music-box colours, bright primary hues, jokes.
- **Modes**: free play with five characters; vehicle building; missions; one optional story; Score Cube.
- **Characters**: five citizens and a few specials: a creator guide, a mechanic, two rival racers, gas-station pair, a cave hermit, park performers, a prisoner.
- **Places**: nine named areas listed above plus the hidden cave and the jail cell.
- **Vehicles**: 6 (car, jet ski, dune buggy, helicopter, two motorbikes) plus tow truck, ambulance, skateboard.
- **Look**: everything is made of toy bricks, even trees, water and roads; no real brand beyond the toy itself and a fuel-company logo on the gas station.

## 4. Level layout and count

- **Structure**: no levels; one island with nine areas; each area has a single main activity.
- **Counts**: 5 characters; 5 tasks (race, jet ski, pizza, tow, ambulance); 4 buildable vehicles (car, jet ski, dune buggy, helicopter); 2 endings; 3 brick colours; 9 named areas (community wiki).
- **Gating**: none; every area opens from the start; the story hook needs the helicopter and the pizza hero.
- **Run length**: a task takes 2 to 5 minutes; the full set of five characters across all tasks is about 3 to 4 hours (memory); a child can finish the story chase in 15 minutes.
- **Pacing**: wander, learn a task, build, drive, earn a brick; the chase is the only paced event.
- **Our version**: a small island (about 300 x 300 m on the endless ground sheet or a fixed level), 9 areas on a road loop, each with one activity, no gate.

## 5. Everything with AI

Notes: no creature enemies. AI is the island's citizens, the helpers, the race opponents, the prisoner and the police pair.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Island citizens (about 20 to 30 walking people, memory) | Walk set paths between spots, turn to face you, react to a click with a spoken line and a colour change or a short animation; avoid vehicles by stepping aside (memory). | **Peg-folk**: our own non-brick body: round-headed cartoon people [`h_mascot`, `h_critter`, `s_pupil`, `s_chef`, `s_farmer`, `s_granny`]. |
| A2 | The creator guide | Greets you, offers help, switches menus; stands in the information centre. | **The Keeper** [`s_wizard` actor]. |
| A3 | The mechanic helper | Explains building; present at workshops; no movement. | **Tinker** [`s_worker` actor]. |
| A4 | Race opponents (two) | Drive a fixed racing line at a speed a little below a good player; do not block or crash; same on the jet ski race (memory). | **Rival racers** [`h_driver`, `h_boarder` actors in new cars]. |
| A5 | Pizza customers | Stand at a spot; accept the pizza when you reach them; thank you line. | **Hungry locals** [`s_cosy`, `h_farmer`]. |
| A6 | Tow and ambulance task people | Stand or lie at a spot until you reach them; cheer on success. | **Stranded folk** [`s_gent`, `s_granny`]. |
| A7 | The prisoner (before escape) | Taunts through the jail window; a scripted pizza handover starts the story. | **Cell Rascal** [`s_gremlin` actor, a new red-striped look]. |
| A8 | The prisoner (after escape) | Rides a motorbike, later an ambulance, along a set path to the pizzeria; drops helicopter pieces at set spots; takes bricks off buildings as he passes; slowed when a pizza hits his bike. | **The Rascal on a scooter** [`s_gremlin` actor and a new scooter model], same path logic. |
| A9 | The two police characters in the chase | Follow your helicopter and run to the prisoner when you lead them; do the catch automatically. | **Constables** [`h_rookie`, `h_agent` actors]. |
| A10 | Park performers | Play an act on a timer; do not react to you. | **Tumblers** [`h_fighter`, `s_ninja` actors]. |
| A11 | Hidden cave hermit | Stands in the cave; says a line when found. | **Cave hermit** [`h_explorer`]. |
| A12 | Gas-station pair and other fixed shop NPCs | Stand and talk; staff the area. | **Stand-and-talk shopkeepers** [`h_builder`, `s_worker`]. |
| A13 | Wildlife and ambient props (birds, fish, seagulls, memory) | Move on loops; no reaction. | **Gull and fish loops** [`bird`, `fish`]. |
| A14 | Jukebox and music cues | Plays a song on a request; stops when you enter. | **Jukebox** [`speaker` prop]. |

## 6. Goals and achievements

**Goals**: earn bricks in every task for all five characters; build every vehicle; free the prisoner and then catch him; click everyone and find the hidden spots.
**Win and lose**: no lose. The "win" is catching the prisoner (good ending) and filling the Score Cube. Failing to catch him only changes the ending.

Achievement kinds (our words):
1. Finish the first build. 2. Win the first race. 3. Win the water race. 4. Deliver the first pizza. 5. Finish a tow job. 6. Finish the ambulance task. 7. Earn one brick of each colour. 8. Fill a character's row on the Score Cube. 9. Fill the whole Score Cube. 10. Finish as every character. 11. Build every vehicle. 12. Free the prisoner by accident. 13. Rebuild the helicopter. 14. Hit the escaping bike with a pizza. 15. Catch the prisoner. 16. See the bad ending. 17. Find the hidden cave. 18. Click ten different citizens. 19. Change the colour of a citizen. 20. Fly the helicopter over every area.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The toy brand, its name, logo and the registered brick shape (studs, hollow underside, minifigure body) | Our own invented building toy: smooth snap-blocks with round pegs; a different figure shape (peg-folk); `library/prompts.json` title and art |
| The title and the island name | Our title and island name |
| The five characters (the delivery hero, the pizzeria pair, the police pair) and all other named characters (creator, mechanic, race rivals, gas-station pair, park clumsy man, cave hermit, performers) | Ten new names and looks, listed in section 5 |
| The prisoner and his name, his backstory, his catchphrases | A "Cell Rascal" with a different name and lines |
| The power brick, the red brick, the "de-brick" and the reversed-name second island | A "golden peg" and a "peg-lift" effect; no reversed-name island |
| The gas-station fuel brand, its logo and name | A made-up fuel brand |
| The score cube and its brick colours | A "ribbon board" with round tokens (same meaning); colours our own |
| Building art, vehicle shapes (the race car, helicopter, jet ski, dune buggy) | New models in our look |
| Music, voice lines, sound effects, jingles, animation of characters | Ours |
| The launcher, menu screens and the large book for sign-in | Our own sign-in screen |

**Not-allowed list for a building agent**: no toy-brand name or logo; no brick-and-stud art or minifigure shape; no original characters, names, jokes or voice lines; no original music or sounds; no copy of the island map, building layouts or road layout; no copy of the mission scripts' text; no fuel-brand name.

## 8. Match against what we already have

**Base it would run on**: the walking sim (first person is not what it does by default: it is third-person follow with WASD world-relative; the sandbox is first person). The walking sim supports a fixed level of `.glb` models with a start and a goal, an endless ground sheet, creatures that wander, and one text label. There are no vehicles (WHAT_WE_HAVE: every vehicle game scores 0 to 10), no dialogue boxes, no click-on-person interaction in the walking sim (the sandbox "use" on a villager opens trades). So the base is the walking sim with a new vehicle module, and the sandbox's cursor screens could carry the builder.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 First-person walking | first person at 1.6 m in the sandbox; walking sim is third person | 50 | Walking sim with `fp` camera; needs the first-person flag tested |
| M2 Free look and fixed camera toggle | `look` pitch clamp; no toggle | 30 | Key to lock the mouse |
| M3 Fixed interior screens | none; levels only | 10 | Flat picture rooms with click arrows in 2D |
| M4 Skateboard | walker 4 m/s; no dash | 15 | Faster mover state |
| M5 Cars and motorbikes | none | 5 | Vehicle module: steering, gas, brake |
| M6 Jet ski on water | water flows in sandbox only | 5 | Water vehicle and water plane |
| M7 Dune buggy and tow truck | none | 5 | Vehicle module variants |
| M8 Helicopter flight | the dragon scripts a circle | 5 | Simple up-down-forward flight |
| M9 Ambulance driving | none | 5 | Vehicle module variant |
| M10 Vehicle builder | crafting grid in sandbox (47 recipes, 2x2 and 3x3) | 30 | Pick-and-snap parts screen on the cursor-play screens |
| M11 Colour change by click | per-part tints on actors | 35 | Click on a person: cycle tint |
| M12 Character choice of 5 | menu NEW GAME; no character select | 15 | Select screen |
| M13 Motor race, 2 laps | none | 5 | Lap counter and AI racers |
| M14 Jet ski race | none | 5 | Same race code |
| M15 Pizza delivery | walking sim pickups and a `goal` | 40 | Pick up, carry, reach a spot |
| M16 Tow and ambulance tasks | none | 5 | Pick up a thing and drop it |
| M17 Rewards in three brick colours | `achievements.cpp` data list; stats | 45 | Token counters per task |
| M18 Score Cube display | none; one text label | 15 | 2D grid screen |
| M19 No timer, retry at once | NEW GAME and CONTINUE | 60 | Level reload |
| M20 Prisoner mission trigger | `happened` events; achievements; no triggers | 15 | State flags in a record |
| M21 Chase with dropped parts | none | 10 | Path follower plus pickups |
| M22 Pizzas thrown from the air | creature bolts | 20 | Projectile from vehicle |
| M23 Two endings | `win` event | 25 | Two end screens |
| M24 Optional story | achievement aim only | 35 | Flag |
| M25 Open island with 9 areas | endless world; fixed level | 50 | Fixed level of areas |
| M26 Click-to-react NPCs | villager use opens trade; no talk | 20 | Click triggers a text and a tint |
| M27 Ambient shows and jukebox | music loops only | 25 | Timed props and one song loop |
| M28 Profiles and save | `user://levels.json` progress; one block save slot | 30 | Profile file with task flags |
| M29 Guide character and menus | text label; no dialogue | 10 | Dialogue box |
| M30 Music, engine sounds, voices | 54 sound ids; no engine pitch | 35 | Loops with pitch; short lines |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Citizens | `h_` and `s_` actors; villager strolls near hut | 45 | Path strollers and turn to face |
| A2 Guide | villager stands | 20 | Stand and talk lines |
| A3 Mechanic | villager | 20 | Stand and talk lines |
| A4 Race opponents | none | 5 | Racing-line followers |
| A5 Pizza customers | villager | 25 | Stand until reached |
| A6 Tow and ambulance people | villager | 25 | Same |
| A7 Prisoner in cell | villager standing | 25 | Scripted line |
| A8 Prisoner on the run | creature flee 2.2x; no scripted path | 20 | Path follower with drops |
| A9 Police pair | pets follow beyond 3.5 m | 35 | Follow and wait |
| A10 Park performers | creatures idle | 20 | Timed animation |
| A11 Cave hermit | villager | 25 | Stand and talk |
| A12 Shopkeepers | villager | 30 | Stand and talk |
| A13 Birds and fish | `bird`, `fish` models; wander | 55 | Loops over the island |
| A14 Jukebox | `speaker` prop; no switch | 30 | Prop with a song |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Island map with 9 areas | `landing_pad`, `shop_front`, `house_small`, `lighthouse` pieces; fixed level | 60 | Compose |
| F2 Road loop | `asphalt` texture; no roads in worldgen | 45 | Placed road pieces |
| F3 Race track | `track_kerb`, `start_gantry`, `checkered_flag` props | 60 | Compose |
| F4 Beach and water | water texture; sandbox water | 40 | Water plane |
| F5 Hospital, police, pizzeria buildings | `shop_front`, `apartment_block`, `tavern_front` | 65 | Compose, interiors as screens |
| F6 Gas station | `fuel_tank`, `shop_front`, `street_lamp` | 70 | Compose |
| F7 Hidden cave | `cave_mouth` | 80 | Place |
| F8 Jail | `prison_door`, `iron_gate` | 80 | Place |
| F9 Brick-built look for everything | PS1 renderer with grey tiling textures; no stud texture | 55 | Tinted block parts |
| F10 Achievements | `achievements.cpp` | 65 | New list |
| F11 Pause and settings | pause menu | 75 | Add volume only |

Counts: 30 mechanics + 14 AI + 11 features = 55 rows. At 80 or more: 2 of 55 (4%): F7 and F8.

## 9. To build (everything under 80)

**Code**
1. **Vehicle module**: car, bike, jet ski, buggy, tow truck, ambulance and helicopter on one steering-and-gas script; water and air variants; lap counter. Lifts M5-M9, M13, M14, M22, A4.
2. **Builder screen**: pick and snap parts, colour choice, save the build; on the sandbox cursor-screen code. Lifts M10, M11.
3. **Missions and tokens**: pick-up-and-deliver, tow, ambulance, token counters, ribbon board, retry. Lifts M15-M19.
4. **Story script**: flag chain (build helicopter, deliver pizza, escape, chase, ending), path follower for the Rascal, drops, pizza throw. Lifts M20, M21, M23, M24, A7-A9.
5. **Click interactions and dialogue**: click a person: line and tint change; dialogue boxes; guide menus; sign-in screen. Lifts M11, M26, M29, M12, A1-A3, A5, A6, A10-A12.
6. **Interior screens and first-person flag**: flat room screens with click arrows. Lifts M1-M3.
7. **Profiles, ambience, sounds**: profile file, engine loop pitch, jukebox. Lifts M27, M28, M30, A14.

**Model / art**
- New toy body shape for the people (peg-folk) in the stock head, body and hat parts, and new vehicle models: car, bike, jet ski, buggy, tow truck, ambulance, helicopter, scooter.
- Block-style vehicle parts for the builder (about 30 parts).
- Island building set in our toy look; ribbon board.
- picture wanted: an island map sketch with nine areas, for style only.
- picture wanted: the builder screen layout with parts pile and a preview.

## 10. Not verified

- **Looked up**: the English encyclopedia article (release date 26 September 1997, five playable characters, five missions, vehicle builds, bricks on the Score Cube, the prisoner and the story hook); a community classic-games wiki (nine areas, vehicles, delivery spot per character, story and two endings, free-look toggle key, fixed interior screens); a decompilation project page (English 1.1 build, asset folder); search summaries from two guides and a database site (pizza hook, helicopter rebuild, pizzas thrown at the bike). The wiki sites with the most detail (a fandom wiki and a brick wiki) refused or blocked automated reads and were skipped.
- **Still from memory**: number of citizens; whether the hero skateboard speed differs; helicopter altitude limits; race opponent count on the water race; vehicle damage rules; number of save profiles; day length and sky changes; easter egg count; run length; how colour change cycles; the launcher settings; brick count per task and colour rules; the exact tow and ambulance task steps.
- **Read in our project**: `WHAT_WE_HAVE.md` only.
- **Flag for owner**: the toy brick itself is the trademark; the mechanics (build vehicles from parts, same five tasks per character, pizza-prisoner-chase hook) are kept with a new toy and new names. Whether the Rascal's "pizza melts the lock" gag counts as a unique gimmick to change is the owner's decision.
- **Edition note**: the 1997 PC release only; the console ports' control schemes and the sequel's missions were not used.
