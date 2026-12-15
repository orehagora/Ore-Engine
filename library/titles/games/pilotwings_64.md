# Breakdown: Pilotwings 64 (1996, flight-skill sim; single player, scored tests plus free-flight bonus mode)

Facts looked up on Wikipedia (pilots, vehicles, scoring factors, licenses, bonus events, Birdman mode, four islands) and from web-search summaries of a strategy site and a review (four classes, tests per class, 100 points a test, bronze and silver points for the first glider test). Many numbers for the 1996 disc exist only on sites that refuse automated reads, so they are marked (memory). Our own project facts come from `WHAT_WE_HAVE.md`.

## 1. Core idea

You are a student pilot taking flying tests on a toy-like island world. Each test sends you on a short flight in a hang glider, a jet-pack belt or a small gyrocopter: pass through rings, shoot or pop targets, take a photo, then land softly on a marked spot. Points are given for time, damage, fuel, accuracy and landing, and a medal comes from the total. Beating tests opens harder ones and bonus games, and a free-flight mode lets you wander the islands wearing a bird suit. What cannot be removed: gentle analog flight with a different feel per vehicle, scored objective-then-landing tests, medal grades, and the calm, open scenery.

## 2. Mechanics

### Camera and view
- **Chase camera** behind the vehicle that follows its heading with a slight lag; the player's body shown (Wikipedia: all main events use one analog stick; the view is third person).
- **Cockpit/first-person style views** for some vehicles (memory).
- **Cut-in camera** at landing and results (memory).
- **Ground-target view** for the cannon and skydive bonus events (memory).

### Movement (per vehicle)
- **Hang glider**: no engine; you steer by shifting weight (bank and pitch), trade height for speed, and gain height by riding rising warm-air columns (Wikipedia: thermals); wind pushes the path (Wikipedia). Stall if too slow (memory).
- **Rocket belt**: jet pack with thrusters; climb, hover, move, tilt, rotate (Wikipedia); a limited fuel supply that scoring counts (Wikipedia: fuel use is scored); a rotating-nozzle style tilt (memory).
- **Gyrocopter**: take off from a pad or runway, fly, fire missiles at targets, land on a runway (Wikipedia). Rotor throttle and tilt (memory); a fast-forward cruise and a hover (memory).
- **Analog control**: one analog stick for flight in all three (Wikipedia). We have no gamepad; mouse or keys must stand in.
- **Pilot weight**: six pilots with different weight and traits (Wikipedia); light pilots suit the belt, medium the glider, heavy the gyrocopter (search summary); weight changes stability and fall rate (memory).
- **Wind**: gusts that push the glider and belt; stronger on later tests (memory for strength).
- **Thermals**: invisible rising columns shown by drifting objects (memory), glider only.
- **Ring flying**: a ring is "passed" when the vehicle goes through its circle; a hit ring counts for score (Wikipedia: flying through rings; counts for glider beginner test seven yellow and five red rings, search summary).
- **Landing**: touching a marked pad slowly, level and upright; speed, tilt and distance from the centre set the landing score (Wikipedia: landing softness is scored).
- **Crash**: hitting terrain or an object ends the test or damages (Wikipedia: damage scored); a restart (memory).

### Combat and targets
- **Gyrocopter missiles**: fired at ground or air targets, limited ammo (Wikipedia: missiles; ammo count memory).
- **Balloon popping** with the belt: pop large balloons before landing (Wikipedia).
- **Target landings**: land on floating platforms (Wikipedia, belt) and small special targets for a perfect score (search summary: tiny target landing in skydiving, belt or glider gives full landing marks).
- **Photograph a landmark** from the glider (Wikipedia).
- **No enemy attacks** on the player; the only danger is the ground and the clock (memory).

### Scoring and progression
- **Points per test**: time, damage, fuel, accuracy and landing softness add or subtract (Wikipedia); up to 100 points a test (search summary).
- **Medals and licenses**: bronze, silver, gold per vehicle by point total (Wikipedia). First glider test: bronze at 70, silver at 80 (search summary of a strategy site); gold value memory.
- **Classes**: four, Beginner, Class A, Class B, Pilot Class (search summary). Tests per vehicle per class run from 1 to 3 (search summary): Class A two, Class B three (review summary).
- **Class A bronze total** about 140 for two tests (review summary).
- **Unlock rule**: the next class opens after at least bronze with the chosen vehicle (search summary).
- **Bonus events**: skydiving, human cannonball, jumble hopper (Wikipedia), unlocked by doing well in the main tests (Wikipedia; exact rule memory).
- **Birdman mode**: free flight in a bird suit over four islands; collect marks to open it (Wikipedia: four islands, free exploration). Stars hidden on the islands (search summary mentions Birdman Stars; count memory).
- **Results screen**: scores, medal and a replay choice (memory).
- **Saving**: best scores and unlocked tests on the cartridge (memory).

### Bonus events in detail
- **Skydiving**: a freefall where you steer to pass through shapes and open the chute before the ground, then land on a target (Wikipedia: skydiving bonus; steps memory).
- **Human cannonball**: set the cannon angle and power, fly onto a far target (review summary: shooting a pilot out of a cannon at a target).
- **Jumble Hopper**: spring-loaded boots that bounce the pilot across land to an end point (Wikipedia).
- **Belt trampoline Birdman event**: launch from a trampoline and hit switches from above (search summary).
- **Glider distance event**: gain height then fly out to sea as far as you can (search summary).

### UI
- **Pilot select**, **vehicle select**, **test select** screens (memory).
- **Flight HUD**: speed, height, fuel, ring count, timer, mission text (memory).
- **Instructor lines** before each test (memory: text and a short voice).

## 3. Themes and features

- **Bright toy-box islands**: four islands with different climates (Wikipedia: four islands; climate kinds memory), calm music.
- **Flight school**: licences and a test-by-test story with a teacher character (memory).
- **Modes**: tests, bonus games, Birdman free flight; 1 player only (memory).
- **Playful scenery**: landmarks, small gags and animals; no enemies.
- **Tone**: gentle and cheerful, no combat theme.

## 4. Level layout and count

- **Four islands** (Wikipedia). One island is shaped like a country map with famous landmarks (Wikipedia); ours uses invented landmarks.
- **Tests**: three vehicles x classes x 1 to 3 tests (search summary), roughly 18 to 24 main tests (computed from 1 + 2 + 3 per vehicle; Pilot Class count memory).
- **Style**: each test is a short route over one part of one island: start pad, a run of 5 to 15 objectives (rings, targets), a landing pad. Tests share islands.
- **Time per test**: about 1 to 3 minutes (memory).
- **Bonus events**: 3 plus the two Birdman-on-vehicle ones (memory; Wikipedia says three bonus games).
- **Birdman**: no goals except exploring and star marks (Wikipedia, search summary).
- **Progression**: Beginner, A, B, Pilot by earning bronze or better; bonus events by high medals.
- **Gates**: medal level per vehicle (search summary); no other gate.
- **Run length**: a full clear in 4 to 6 hours (memory).

## 5. Everything with AI

There are no opponents. AI things are the stationary or scripted targets and ambient creatures. For our version: targets keep the original's role (shoot, pop, pass, land on), look new, and a flight bot must fly the tests.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Ring targets (yellow and red) | Fixed in the air; yellow and red are worth different points (search summary: seven yellow and five red); pass through the circle to count. | **Hoop** [`goal_frame`] with glow tint; two colours. |
| E2 | Balloon targets (belt test) | Large balloons floating up; pop by touching or flying through before landing (Wikipedia). | **Gas bag** [`jellyfish`] drifting up, popped by contact. |
| E3 | Missile targets (gyrocopter test) | Fixed or slow ground and air targets hit by missiles (Wikipedia). | **Drum target** [`oil_drum`], **gas can** [`fuel_tank`], **hover mine** [`hover_mine`] as air targets (inert). |
| E4 | Landing pads and runway | Marked circle; centre gives best landing score. | **Landing pad** [`landing_pad`]. |
| E5 | Landmark to photograph | Fixed building or statue; photo counts when it is in frame. | **Statue plinth** [`statue_plinth`], **lighthouse** [`lighthouse`]. |
| E6 | Switch targets from the trampoline event | Floating switches hit from above. | **Pressure plate** [`pressure_plate`] hung in the air. |
| E7 | Cannonball target ring | A ground bullseye hit by the cannon flight; size sets the points (memory). | **Round target** (new: painted bullseye on a floating lilly `lily_pad`). |
| E8 | Skydiving shapes | Hoops in the air in a fall; pass through for points (memory). | Reuse **Hoop** E1. |
| E9 | Jumble Hopper course markers | Gates and a goal on the ground (memory). | **Goal arch** [`goal_arch`], **checkpoint flag** [`checkpoint_flag`]. |
| E10 | Ambient birds and animals | Fly or graze; no effect on play (memory). | **Bird** [`bird`], **goat** [`goat`], **fish** [`fish`]; wander only. |
| E11 | Instructor | Text and a short voice before tests; scripted (memory). | **Teacher** [`s_granny`] as a text card. |
| E12 | Pilots (6) | Selectable; weight and traits differ (Wikipedia). Not AI but a roster to replace. | Six people bodies: [`s_astro`, `s_chef`, `s_pupil`, `s_worker`, `h_explorer`, `h_trainer`], weights light to heavy. |

Flight bot (our own): a test-flying auto-player that steers toward the next objective, keeps a safe glide speed, uses thermals, lands at an even rate.

## 6. Goals and achievements

- **Win**: earn the top medal in every class for every vehicle and find the free-flight stars; there is no end film fail state. **Lose**: a test is failed when the vehicle crashes or time or fuel run out (memory); retry.

Achievement kinds (our words):
1. Pass a first test.
2. Earn bronze in a vehicle's beginner test.
3. Earn silver.
4. Earn gold.
5. Open Class A.
6. Open Class B.
7. Open the last class.
8. Land on the exact centre of a pad.
9. Fly through every ring in a test.
10. Finish a test without damage.
11. Finish a belt test with fuel to spare.
12. Hit every target with the first missile.
13. Open each bonus game.
14. Win a bonus game with the top score.
15. Gain 300 m with thermals only.
16. Photograph a landmark on the first try.
17. Fly with each of the six pilots.
18. Find every star in free flight.
19. Land on the smallest target.
20. Clear a class with a perfect landing each time.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title and logo | Our own title in the record |
| The six pilots, their names and looks | Six new people-body pilots (section 5) with new names |
| The four islands and every landmark on them | Our own four islands with invented landmarks; layout by section 4 rules (records) |
| Every test layout (ring and target placement) | Our own routes by the counts in section 4 |
| The instructor character and lines | **Teacher** card with new lines |
| The famous-mountain carvings and national landmarks | Original statues and mountains |
| Licence names, medal look, class names (Beginner / A / B / Pilot) | Our own class names: Novice, Second, First, Master |
| Music and stings | Our own loops |
| Brand-name cameos and character gags | None |

Not-allowed list for a building agent: no copy of any test course or island, no real landmark copied, no Nintendo character or gag, no original music.

## 8. Match against what we already have

Base it would run on: **neither as built; the walking sim's third-person camera and fixed-level goal come nearest**. Our table says no vehicles, no physics, no gamepad, no air movement (only the dragon flies); gravity and jump exist for a walking body only.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Chase camera behind vehicle | walking-sim follow camera (`cam.offset`) | 40 | Turn and trail with heading |
| M2 Cockpit view | first-person camera | 30 | Mount at vehicle |
| M3 Cut-in landing camera | none | 0 | Scripted shot |
| M4 Hang glider flight | none (walk/jump only) | 5 | New flight mover |
| M5 Rocket belt with fuel | none | 5 | Thrust mover |
| M6 Gyrocopter flight | none | 5 | Rotor mover |
| M7 Analog single-stick control | keyboard only, no gamepad | 5 | Mouse or gamepad stick |
| M8 Pilot weight traits | `mover` per record | 20 | Per-pilot data |
| M9 Wind | none | 0 | Force field |
| M10 Thermals | none | 0 | Rising columns |
| M11 Ring flying | `goal_arch` prop, goals | 30 | Pass-through check |
| M12 Landing score | goal reach | 25 | Speed, tilt, centre |
| M13 Crash | fall damage numbers only (sandbox) | 15 | Collision end |
| M14 Missiles | bow arrows (first person only) | 35 | Vehicle fire |
| M15 Balloon popping | none | 15 | Contact pop |
| M16 Photo of landmark | none | 0 | Frame check |
| M17 Points per test | achievements counters | 25 | Score formula |
| M18 Bronze, silver, gold | achievements | 30 | Medal table |
| M19 Four classes and unlocks | `levels.json` progress, `next` chain | 40 | Class gates |
| M20 Bonus events | none | 0 | See rows M21 to M24 |
| M21 Skydiving | none | 0 | Fall mover |
| M22 Cannonball | bow flight arc | 20 | Launch arc |
| M23 Jumble Hopper | jump mover | 20 | Bounce boots |
| M24 Trampoline event | none | 0 | Bounce pad |
| M25 Birdman free flight | none | 0 | Glide mover |
| M26 Star collection | pickups, gates found | 50 | Count stars |
| M27 Results screen | LEVEL CLEAR label | 35 | Score card |
| M28 Save of scores | `levels.json`, achievements | 40 | Best scores |
| M29 Flight HUD | sandbox HUD pieces | 30 | Speed, height, fuel |
| M30 Pilot, vehicle, test select | main menu only | 15 | Select screens |
| M31 Instructor card | message strings | 40 | Text card |
| M32 Restart on fail | fall back to last spot | 45 | Reset to start |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Hoop | `goal_frame` prop | 40 | Pass check |
| E2 Gas bag | `jellyfish` flyer model | 30 | Float up and pop |
| E3 Drum, can, hover-mine targets | props and `hover_mine` | 45 | Missile hit data |
| E4 Landing pad | `landing_pad` | 80 | Add scoring |
| E5 Landmarks | `statue_plinth`, `lighthouse` | 85 | Place |
| E6 Hanging switches | `pressure_plate` | 40 | Hit from above |
| E7 Round target | `lily_pad` | 35 | Bullseye score |
| E8 Skydive hoops | as E1 | 40 | Reuse |
| E9 Hopper markers | `goal_arch`, `checkpoint_flag` | 80 | As is |
| E10 Ambient animals | wandering creatures | 70 | Wander only; flight not needed |
| E11 Teacher | `s_granny`, message strings | 60 | Text card |
| E12 Pilots | people bodies | 85 | As is |
| E13 Flight bot | walking-sim bot, A* on a plane | 10 | New flight steering |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Four islands | endless smooth world, biomes | 40 | Four fixed regions with edges |
| F2 Test routes (objective lists) | fixed level records | 30 | Route record |
| F3 Test count about 20 | level chain | 20 | Records |
| F4 Island themes | grass, sand, snow textures and props | 70 | Retint |
| F5 Landing pads, gates, hoops | props above | 80 | As is |
| F6 Bonus games count 3 | none | 0 | Build rows M21 to M24 |
| F7 Birdman free roam | endless world | 35 | Open flight |
| F8 Music and sounds | music_walk, level_clear, pickup sounds | 40 | Calm loops |
| F9 Wide scenic terrain | worldgen height sheet | 55 | Larger chunks, far view |

Counts: 32 mechanics + 13 AI + 9 features = 54 rows. At 80 or more: 5 of 54 (9%): E4, E5, E9, E12, F5.

## 9. To build (everything under 80)

### Code
1. **Flight movers** (glider, belt, gyrocopter, bird suit, skydive, hopper, cannon arc) with weight, wind, thermals, fuel and stall (lifts M4 to M10, M21 to M25, F7).
2. **Test engine**: objective list, ring and target check, landing score, damage, timer, medal, class unlock, results (M11 to M13, M17 to M19, M27, M32, E1 to E3, E6 to E8, F2, F3).
3. **Vehicle weapons and targets**: missile fire, balloon pop, photo check (M14 to M16).
4. **Input**: analog stick or mouse stand-in (M7).
5. **HUD and select screens** (M29, M30).
6. **Flight bot** (E13).
7. **Large scenic terrain** with a far view (F1, F9).

### Model / art
- New model: **round target** (bullseye on a lily pad); six pilot tints; vehicle models: a glider wing, a belt pack, a small gyrocopter (new, none finished).
- picture wanted: a flight HUD for the PS1 TV picture (speed, height, fuel, ring count).
- picture wanted: a top view of one test route as a style sheet.

## 10. Not verified

- Looked up: Wikipedia (six pilots, three main vehicles, scoring factors, bronze/silver/gold licenses, bonus events, Birdman and four islands), web-search summaries of a strategy site and a review (four classes, 1 to 3 tests per vehicle per class, 100 points a test, bronze 70 and silver 80 on the first glider test, Class A bronze about 140, ring counts, unlock by bronze, trampoline and glider Birdman events).
- Still from memory: rocket belt fuel size, gyrocopter ammo, stall rule, wind strength, gold thresholds, Pilot Class test count, total test count (computed from the ranges), Birdman star count, bonus unlock rule, time per test, HUD items, photo and cannon details, cut-in cameras, pilot weights exact, ambient animals, instructor details, results screen, save format.
- Not looked up: the names of the islands and landmarks (deliberately; not to be copied).
- Read in our project: only `WHAT_WE_HAVE.md`.
- Owner decision: hang gliding and the belt are generic; the six pilots are bird-named in the original, ours are people bodies.
