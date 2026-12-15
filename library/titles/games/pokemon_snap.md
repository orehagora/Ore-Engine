# Breakdown: Pokémon Snap (1999, Nintendo 64, single player; the first game, not the Switch sequel)

Facts came from Wikipedia (courses, count, items, rating, film), serebii.net (the course pages for Beach, Tunnel, Volcano, River, Cave and Valley: which creature does what, what unlocks the next course) and a web-search summary of fan guides (Rainbow Cloud unlock, Mew bubble, scoring example). The Rainbow Cloud page returned 404; Bulbapedia returned 403; Fandom, StrategyWiki and GameFAQs were not tried.
Numbers marked "(memory)" could not be confirmed and are repeated in section 10. Our side comes from `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

You ride a rail vehicle through seven wild courses and photograph creatures with a camera. You cannot steer the route: the car moves along a fixed path, you aim, zoom and shoot, and throw things to change how creatures act. The fun is finding what makes each creature do its best pose: lure with fruit, scare out of hiding with a ball, wake with a pipe, or start a chain of events. After each course an expert scores your best picture of each kind. Cannot be removed: the on-rails ride, a camera with limited film, props that change creature behaviour, hidden triggers, replay of courses with new tools, and an expert who judges size, pose and framing.

## 2. Mechanics

### Camera and view
- **M1 On-rails ride**: the vehicle follows a fixed path at a fixed speed; the player does not steer (confirmed by Wikipedia).
- **M2 First-person view**: you see through the camera from the vehicle (confirmed).
- **M3 Aim**: the stick moves the view left, right, up and down within a limited arc (limits memory).
- **M4 Zoom**: a zoom in and out of the camera (zoom range memory).
- **M5 Focus and framing**: a creature must be in frame; keeping the creature in frame is a score factor (confirmed).
- **M6 Speed boost**: a Dash Engine item speeds the vehicle up (confirmed); it makes some scenes faster to reach and changes some triggers.
- **M7 Alternate routes**: some courses have a fork or secret exit (confirmed for Tunnel to Volcano, River to Cave, from serebii); the fork is chosen by a trigger event.
- **M8 Slowdown and stop**: the car slows or pauses at set points (memory).

### Photography and score
- **M9 Film limit**: up to 60 shots per visit (Wikipedia).
- **M10 Shutter**: one press, one picture; no burst (memory).
- **M11 Size score**: bigger in frame is worth more; an example sheet lists a size score of 1000 (a fan guide, one example).
- **M12 Pose score**: special poses score more; an example lists 1200 for pose (same example).
- **M13 Technique multiplier**: a multiplier for how a pose was caused, e.g. 2x in the example (same example; Wikipedia does not mention it).
- **M14 Multiple creatures bonus**: more than one of the same kind in one frame scores extra (confirmed).
- **M15 Special pose bonus**: rare behaviour scores extra (confirmed).
- **M16 Expert judging**: after the course the player picks the best picture of each kind; the expert rates it and saves it into a report (confirmed).
- **M17 One picture per kind**: only one picture of each creature kind is shown to the expert (fan guide).
- **M18 Report book**: the rated pictures are kept and can be viewed and reordered (fan guide).
- **M19 Progress gate**: advancing needs a good report and a wide range of kinds photographed (Wikipedia; numbers memory).
- **M20 Print and keep**: photos can be printed or saved to a cartridge (memory).

### Props and creature handling
- **M21 Lure food**: a thrown fruit stuns or attracts creatures (confirmed); it draws a creature to a place, makes it eat, or wakes it into a pose.
- **M22 Stun ball**: a thrown ball knocks a creature down or flushes it from hiding (confirmed), or sets off an event (egg, volcano, switch).
- **M23 Flute**: wakes sleepers, makes some dance or use a power, and hatches eggs (confirmed).
- **M24 Throw into water**: any thrown item into a pool makes the fish-kind jump out (serebii, many courses).
- **M25 Item unlock by progress**: items are handed out as the player advances (Wikipedia).
- **M26 Hit count rules**: some events need a set number of hits (three balls on one, four into a whirlpool; serebii).
- **M27 Photo-triggered events**: photographing something makes a new thing appear (Diglett, aura, Staryu; serebii).
- **M28 Chain events**: one creature's action changes another's (a thrown item knocks a creature onto a switch; serebii).
- **M29 Release a big creature**: hatching a large legend changes later scenes of the same course (serebii).

### Course and world
- **M30 Seven courses**: six main plus one special; each one is a fixed ride (Wikipedia).
- **M31 Day and time**: all courses are in daylight; no clock (memory).
- **M32 Hazard-less ride**: nothing can hurt the player or the car (memory).
- **M33 Replay with new tools**: because items arrive late, earlier courses are replayed for new events (Wikipedia).
- **M34 Signs**: six hidden "signs" (a shadow, a constellation, a mountain shape and more; serebii names three) that count towards opening the last course (fan guide).
- **M35 Final bubble target**: the last course has one creature inside a protective bubble that must be broken by hits before it can be photographed (fan guide; hits four to six).

### UI and saving
- **M36 HUD**: film count, a crosshair, item selector (memory).
- **M37 Pause and menus**: course select, report, options (memory).
- **M38 Save**: report and unlocks kept on the cartridge (memory).
- **M39 Sound**: ambience per course, creature calls, a shutter click, a short music loop (memory).

## 3. Themes and features

- A wild island with seven moods: shore with grass and a bridge, an indoor power-plant tunnel, a lava field, a river with banks and rapids, a dark cave with pools, a canyon valley with rapids and a whirlpool, and a short sky course with a rainbow.
- Tone: gentle, funny, nobody gets hurt; creatures play, fight each other, evolve or dance.
- Feature: a rule for each creature that only appears when you try things.
- Feature: items that add new ways to act on the world.
- Feature: hidden secret exits and signs.
- Feature: a judge who gives plain feedback on each picture.
- Feature: roughly 60 creature kinds (63 per Wikipedia, 62 per one review).

## 4. Level layout and count

- Count: 7 courses (6 main + 1 special).
- Layout style: one fixed rail loop through a themed place; 5-10 minutes (memory) per ride; around 10-13 creature kinds on each course (counts from serebii: Beach 12, Valley 13, Tunnel 12 and others).
- Unlock order (serebii and fan guide): course 1 open; course 2 by finishing course 1; course 3 by a secret exit in course 2 (a hit on an exploding thing at the end); course 4 by finishing course 3; course 5 by a secret exit in course 4 (hit the last hidden thing onto a switch); course 6 by finishing course 5; the special course by sending in pictures of all six signs.
- Pacing: the first course is easy, later ones more complex with chains; the special course is short and has one target.
- Rules for our own courses: ride length 250-500 m at 3-6 m/s, 10-13 creature kinds each, 6 chain events, 1 secret exit per two courses, 2 signs per three courses.

## 5. Everything with AI

Creatures are scripted by behaviour. Most are not enemies: they stand, wander, flee, play or follow set scenes. Items change their state. Grouped into 25 patterns (kinds named from serebii for courses 1-6; count of members in brackets). Replacements keep the pattern exactly and are different kinds (no Pokémon-like creature is reused).

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| P1 | Fliers drifting past (Pidgey pair, Butterfree x4 near a bridge) | Fly on a loop along the path; photographed from far; no reaction to items except a scatter | `bird` and `fire_sprite` |
| P2 | Runners crossing (Doduo, Rapidash, Vulpix, Mankey) | Leap from cover or run across the car's path at a set point; stopping them with an item gives a good shot | `goat`, `boar`, `wolf` |
| P3 | Lured to a prop (Pikachu to a surfboard; Slowpoke to a sign) | Food draws the creature to a prop where it plays or fishes for a bonus pose | `rat` and `woolly` |
| P4 | Sleepers (Snorlax, Vileplume, Jynx, Graveler x3) | Lie asleep; the flute wakes them and they dance or move; the stone kind needs a hit | `armoured_ogre`, `mushroom_walker`, `stone_golem` |
| P5 | Hiders (Scyther in grass, Bulbasaur in stumps, Poliwag on a bank) | Stay hidden until a ball or food flushes them; shows only on a trigger | `spider`, `snake`, `crab` |
| P6 | Water jumpers (Magikarp in every course, Goldeen, Shellder, Cloyster) | Leap out when an item lands in the water; Shellder and Cloyster jump on their own | `fish`, `snapping_clam`, `jellyfish` |
| P7 | Evolvers by event (Weepinbell into a pool, Charmander to Charmeleon to Charizard, Grimer to Muk with three balls, Magikarp to Gyarados, Staryu to Starmie, Slowpoke to Slowbro) | A set hit or event changes the model into a bigger one that scores more | `slime` to `carnivorous_plant`; `imp` to `gargoyle`; `fish` to `wyrm` |
| P8 | Gatherers (three Magnemite into Magneton; Diglett into Dugtrio) | Photograph or lure them together and they merge or pop up | `hover_mine` x3, `rat` x3 |
| P9 | Exploders (Electrode) | Rolls or stays still; a thrown item makes it explode, which opens a secret exit | `spore_puff` |
| P10 | Scripted fighters (Magmar pair attack each other, Pidgey attack Meowth) | Item or event makes two creatures fight; the fight is the pose | `scorpion` pair, `bat` vs `imp` |
| P11 | Emerging from holes (Growlithe and Arcanine from mini volcanoes, Sandshrew, Dratini, Dragonite from a whirlpool) | A ball thrown into a hole or pool makes a creature appear; four hits for the big one | `sand_worm`, `crab`, `wyrm` |
| P12 | Egg hatchers (three legendary birds from eggs) | Egg is blocked by an event; a flute or thrown item hatches it; the large bird flies off or powers up something | `fire_sprite`, `ice_elemental`, `wraith` (large scale) |
| P13 | Carriers and riders (Zubat carrying Pikachu; Pikachu on Electrode) | A ball makes the carrier drop its rider; the rider glides with balloons | `bat` + `rat` |
| P14 | Chase scene (Eevee chasing a pink ball that is Chansey) | A rolling target is chased; a hit stops the roll and makes it pose | `wolf` + `mushroom_walker` |
| P15 | Clingers (Kakuna on ceiling, Metapod in trees, Geodude on rocks) | Hang until hit; fall into frame; groups score extra | `spider`, `spore_puff`, `giant_beetle` |
| P16 | Sign triggers (Haunter aura, Mewtwo constellation, Pinsir shadow, Mt. Dugtrio shape) | Photograph a light or shape to reveal a hidden event or a creature | `ghost` as the reveal |
| P17 | Concert (Jigglypuff harassed by Koffing) | Knock out 3 harassers in time and the creature sings at the end | `plush_toy`-sized `mushroom_walker` |
| P18 | Disguised (Ditto as Bulbasaur, Porygon in camouflage, Squirtle as rocks) | A ball breaks the disguise; two hits for the camouflage | `treasure_mimic`, `ore_rock` |
| P19 | Interference (Magnemite) | Blocks the camera until lured away | `hover_mine` |
| P20 | Far reveal (Lapras at sea) | Photograph all of them and they come close later | `jellyfish` |
| P21 | Circler (Staryu) | After a photo it circles the player, then transforms | `hover_mine` ring |
| P22 | Playful pairs (Pikachu and Diglett) | Two kinds playing together; photo of the pair counts as multiples | `rat` + `crab` |
| P23 | Watery idlers (Psyduck on logs, Slowpoke fishing) | Bobbing or fishing; an item makes them jump or evolve | `sewer_gator`, `woolly` |
| P24 | Cliff chain (Mankey punches Magikarp; Squirtle knocks Mankey to a switch) | Event chain along the ride, ending in a switch that opens a secret exit | `boar`, `crab`, `fish` |
| P25 | Final guarded target (the last creature in a bubble) | Hits break the shield 4 to 6 times (fan guide); one more hit stuns it for a photo; it flies off if you wait | `floating_eye` in a `shield_orb` bubble |

Other AI things: the expert (judge, no behaviour beyond a rating after each course), the rail vehicle (fixed path and speed).

## 6. Goals and achievements

Goal: fill the report, open all seven courses, and get high pictures for every kind. Lose: no lose state; a poor report blocks progress.

Achievement kinds (our words):
1. Finish the first course.
2. Photograph every kind on a course.
3. Use each of the three props at least once.
4. Cause an evolve event.
5. Hatch each big egg.
6. Find a secret exit.
7. Take a picture with 3 of one kind in frame.
8. Take a picture over a set score.
9. Take a perfect-size picture (full frame).
10. Photograph every hidden sign.
11. Open the last course.
12. Break the bubble in the last course.
13. Finish a course using fewer than 40 shots.
14. Finish a course with all 60 shots used.
15. Use the boost on every course.
16. Photograph a sleeping creature awake.
17. Trigger every chain event on a course.
18. Fill the report (all kinds).
19. Photograph a creature jumping out of water.
20. Get the expert's top rating on one kind.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, the creature franchise and every creature name | New creature names from section 5 models (`creatures.json`) |
| The seven courses' names and layouts | Our own seven courses by style and counts, section 4 |
| The expert character | A new field naturalist, `h_explorer` model |
| The rail vehicle and its name | A new vehicle, new model |
| The item names (food, ball, flute, engine) | Our names: lure fruit, stun pod, chime pipe, boost pack |
| Specific puzzle chains (the exact scenes per course) | New chains, same pattern kinds |
| Signs and the last course, the final creature | New signs and a new final target |
| Music and sounds | New music |

Not-allowed list: every creature from the original, the mascot, the expert's name, course names, scene scripts as written.

## 8. Match against what we already have

Base: the walking sim has fixed levels, pickups, goals, a third-person camera and a bot; creatures only wander 1.5 m round their spot, no camera or photo logic, no throwing, no items. The sandbox has creature behaviours but is first person with combat (WHAT_WE_HAVE 0, 3).

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 On-rails ride | none (walking only) | 10 | Move a body along a spline |
| M2 First-person view | first person camera (sandbox) | 55 | Mount camera on the vehicle |
| M3 Aim | mouse look, pitch clamp | 60 | Clamp yaw and pitch |
| M4 Zoom | none (no FOV change) | 5 | New |
| M5 Frame test | none | 5 | Project box to screen |
| M6 Speed boost | none | 10 | Rail speed |
| M7 Alternate routes | none | 5 | Spline branch |
| M8 Slowdown and stop | none | 10 | Rail events |
| M9 Film limit | none | 5 | Counter |
| M10 Shutter | none | 5 | New |
| M11 Size score | none | 0 | Screen area |
| M12 Pose score | none | 0 | State table |
| M13 Technique multiplier | none | 0 | Data |
| M14 Multi-creature bonus | none | 0 | Count |
| M15 Special pose bonus | none | 0 | Data |
| M16 Expert judging | none | 5 | Screen |
| M17 One per kind | none | 5 | Data |
| M18 Report book | none | 5 | Saved list |
| M19 Progress gate | gates found tally | 30 | Score gate |
| M20 Print and keep | none | 5 | Save images |
| M21 Lure food | bow arrows thrown; `tame_food` | 20 | Thrown item, creature reacts |
| M22 Stun ball | bow arrow hit, creature knockback | 25 | Thrown item and flinch |
| M23 Flute | none | 5 | Event |
| M24 Throw into water | none | 5 | Event |
| M25 Item unlock | achievements | 20 | Unlock list |
| M26 Hit count rules | none | 10 | Counters |
| M27 Photo-triggered events | none | 0 | Event |
| M28 Chain events | none | 0 | Event graph |
| M29 Release big creature | none | 0 | Scene state |
| M30 Seven courses | `next` chain of levels | 45 | Records |
| M31 Day and time | none in walking sim | 10 | Sky data |
| M32 Hazard-less ride | walking sim has no hazards | 85 | Already so |
| M33 Replay | level reached save | 20 | Course select |
| M34 Signs | notables, gates | 25 | Hidden things |
| M35 Final bubble | boss bar (sandbox) | 15 | Shield counter |
| M36 HUD | text label | 25 | Counters |
| M37 Pause, menus | pause menu | 70 | Course select |
| M38 Save | levels.json | 25 | Report |
| M39 Sound | shutter none, ambience, pickups | 55 | New sounds |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| P1 Fliers | `bird`, `fire_sprite`, flyer motion set | 40 | Scripted loop |
| P2 Runners | `goat`, `boar`; wander only | 25 | Scripted crossings |
| P3 Lured | `tame_food`, pet follow | 25 | Prop-seeking |
| P4 Sleepers | none | 10 | State |
| P5 Hiders | none | 10 | State |
| P6 Water jumpers | `fish` static | 15 | Arc motion |
| P7 Evolvers | none | 5 | Model swap |
| P8 Gatherers | none | 5 | Event |
| P9 Exploders | boomer area attack | 35 | Reuse blast logic |
| P10 Fighters | none | 5 | Scripted |
| P11 Emergers | none | 10 | Spawn on event |
| P12 Egg hatchers | none | 5 | Event |
| P13 Carriers | none | 0 | Attach |
| P14 Chase scene | none | 5 | Scripted |
| P15 Clingers | `climb` | 25 | Drop on hit |
| P16 Sign triggers | notables | 15 | Hidden marker |
| P17 Concert | none | 0 | Scripted |
| P18 Disguised | `treasure_mimic` model | 25 | Reveal |
| P19 Interference | none | 0 | Camera effect |
| P20 Far reveal | none | 5 | Event |
| P21 Circler | none | 5 | Orbit |
| P22 Playful pairs | none | 5 | Scripted |
| P23 Watery idlers | none | 5 | Scripted |
| P24 Cliff chain | none | 0 | Event graph |
| P25 Final target | boss bar | 15 | Shield |
| Expert judge | none | 0 | Screen |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Course kits (shore, tunnel, lava, river, cave, canyon, sky) | textures, `cave_mouth`, `bridge_stone_arch`, `cliff_face`, `lily_pad` | 60 | Built from pieces |
| F2 Creature set | 52 enemy and 5 critter models | 75 | Reuse |
| F3 Props and secret doors | `lever`, `pressure_plate`, `stone_arch_gate` | 55 | Event wiring |
| F4 Course order and unlocks | `next` chain | 45 | Gates |
| F5 Rail path | none | 10 | Spline |
| F6 Auto-player | walking-sim bot | 10 | Aim bot |
| F7 TV picture fit | 276 x 191 | 80 | Large crosshair |
| F8 Achievements | data lists | 55 | Counters |
| F9 Expert model | `h_explorer` | 90 | Reuse |
| F10 Music | `music_walk` | 60 | New loops |

Counts: mechanics 39 + AI 26 + features 10 = 75 rows. At 80 or more: 3 of 75 (4%): M32 no hazards, F7 picture fit, F9 expert model.

## 9. To build (everything under 80)

### Code
1. Rail ride with camera, aim, zoom, frame test, film, shutter: lifts M1-M10.
2. Photo scoring and judge (size, pose, bonus, multiples, report book, progress gate): M11-M20, M19.
3. Props and their effects (thrown food, ball, flute, water throw, boost): M6, M21-M24.
4. Event system (triggers, counters, chains, secret exits, signs, evolve, hatch, emerge, spawn): M26-M29, M34, M35, P4-P8, P10-P14, P16-P25.
5. Scripted creature movement (loops, runs, jumps, circling, sleeping): P1-P3, P6, P21, P23.
6. Save of report and unlocks: M18, M38.
7. Bot that aims and throws: F6.
8. HUD counters: M36.

### Model / art
- Rail vehicle (new model), nature pieces for seven courses.
- picture wanted: a camera crosshair and film counter at 276 x 191.
- Eggs, a bubble shield, sign props.
- Creature pose clips: sleep, dance, jump, evolve flash, fight.
- Music loops per course.

## 10. Not verified

- Looked up: Wikipedia (release, seven courses, 63 creatures, 60 shots, items, expert rating, no technique term); serebii (course pages 1-6: creature lists and triggers, unlock links); a fan-guide summary (Rainbow Cloud needs six signs, bubble hits, one picture per kind, example score sheet with 2x technique).
- Rainbow Cloud page on serebii and Bulbapedia were not readable; Fandom, StrategyWiki, GameFAQs not tried.
- Still from memory: aim limits, zoom range, ride speed and length, camera shutter detail, HUD, save, music, score point values beyond the one example, report threshold numbers, signs list beyond three, item arrival order.
- Count of creatures is a conflict: 63 vs 62 vs "over 60".
- Flag for owner: the signature mechanic (photograph the creature kinds) is the whole game; the creatures are replaced fully and the core mechanic stays.
- Scores from WHAT_WE_HAVE only; the sandbox lacks a camera or rail.
