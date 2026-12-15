# Breakdown: Mario Kart 64 (1996, kart racing, single player with CPU opponents; Grand Prix, time trial, versus, battle)

Facts looked up on Wikipedia (modes, laps, items overview), Super Mario Wiki (course list and hazards, weight classes, scoring, battle rules, rubber banding, items) and TASVideos' game resource page (item odds by rank, mini-turbo timing, speeds, start boost). Our own project facts come from `WHAT_WE_HAVE.md`.

## 1. Core idea

Eight karts race three laps round a track. You steer with an analogue stick, slide round corners to charge a short speed burst, drive through floating boxes to get one random item, and use it to speed up or knock a rival off pace. The item you get depends on where you are in the order: the back gets the strongest tools, the front gets weak ones. The computer drivers keep close to you all race. What cannot be removed: fast arcade kart steering with sliding, item boxes with rank-weighted items, three-lap tracks with obstacles, and the pack that never lets the leader get far ahead.

## 2. Mechanics

### Camera and view
- **Chase camera**: behind and above the kart, 3D tracks with flat 2D driver pictures that always face the camera (so eight racers fit on screen).
- **Split screen** for 2 to 4 players in versus and battle; Grand Prix is 1 or 2 players.
- **Rear view**: look behind (memory).

### Movement
- **Accelerate and brake** with two buttons; reverse accelerates almost at once (TASVideos).
- **Steering**: analogue, many angles; turn-speed stat 1.15 (heavy) to 1.28 (light).
- **Weight classes** (100cc): light (3 racers) weight 0.7 to 0.9, best acceleration, worst handling, lose bumps; medium (2) weight 1.0 to 1.2, best handling, weakest acceleration; heavy (3) weight 1.8 to 2.3, win collisions, lose most speed off the road. Top speeds are 310 to 314 at 100cc, 290 to 294 at 50cc and 320 to 324 at 150cc; battle 245.
- **Engine classes**: 50, 100 and 150cc.
- **Hop and slide**: press the jump button into a turn to slide; sliding adds about 10% speed on the line, and tapping the stick in and out adds a little more.
- **Mini-turbo**: after the slide is charged by a toggle of at least 39 stick units (in several phases of 29 to 35 frames), releasing gives a speed burst of 14 frames.
- **Start boost**: hold accelerate during the countdown and release one frame before "go" for the largest burst (smaller if later).
- **Triple tap**: pressing accelerate every other frame regains speed after a loss, best for light karts and the heaviest.
- **Slipstream**: following closely behind a rival for some seconds gives a small boost.
- **Boost pads and jumps**: pads give a burst; ramps launch; landing from big air can lose speed.
- **Off-road**: rough grass slows all karts; heavies lose the most.
- **Respawn**: falling off the track returns you to the track with a pickup by a floating helper; holding accelerate on the first possible frame gives a boost.
- **Collisions**: heavier kart wins; a light kart bumped at speed spins out (battle: loses a balloon).

### Items
- **Item boxes**: floating cubes with a question mark; drive through one for a random item; they reappear after a short time (memory).
- **One item held**; fire it forward or drop it behind (memory).
- **Roulette weights by rank** (Grand Prix, human): 1st place gets bananas 30%, green shell 30%, fake box 10%, mushroom 10%, and 5% each of banana bunch, triple green shell, red shell, ghost; 8th place gets star 30%, thunder bolt 20%, triple red shells 20%, blue-style shell 15%, super mushroom 10%, triple mushrooms 5%. Separate tables exist for 2, 3 and 4 player versus, battle and CPU.
- **Item list (original, 15)**: mushroom (short boost), triple mushrooms, super mushroom (timed repeated boosts), banana (spin-out), banana bunch (5), fake item box (launches the hitter), green shell (bounces off walls), triple green, red shell (locks onto the racer ahead), triple red, spiny-type shell (targets first place), star (invincible), thunder bolt (shrinks all rivals), ghost (invisible, steals an item), plus feather in battle only (memory).
- **Trailing racers get stronger items**; leaders get light ones (Super Mario Wiki).

### Race rules
- **Laps**: 3 per race (5 in the predecessor).
- **Grand Prix**: 4 cups, 4 tracks each; points per race 9, 6, 3, 1, 0 for places 1 to 5+ (sources list four values for places 1 to 4, then 0); scoring zero points forces a retry of the race; cup trophy ranks the totals.
- **Unlock**: gold in all cups at 150cc opens the mirrored extra cup (Super Mario Wiki; the source said it runs the "100cc tracks mirrored").
- **Time trial**: any track alone, no items, three mushrooms for the whole race; ghost data from a memory card.
- **Versus**: 2 to 4 players on a track; **battle**: 3 balloons, last standing wins; a player with no balloons drives a mini bomb kart that can pop the rest.
- **Battle arenas**: 4.
- **Characters**: 8; each has a small unique voice and tint, only the class matters for the numbers.

### CPU racers
- **7 CPU drivers** in single-player Grand Prix (6 in two-player).
- **Rubber band**: CPUs recover speed faster than the player after setbacks; two randomly chosen rival drivers use a handicap to stay near the player; at 150cc and the extra cup some CPUs get very big handicaps (Super Mario Wiki).
- **CPU item use**: its own item table; CPUs fire and drop items (memory).

### Saving and UI
- **Position, lap and item box** on screen; a speedometer is not shown (memory).
- **Records** saved: best times, ghost, cup trophies.
- **Course select**, character select, mode select screens.

## 3. Themes and features

- **Cheerful cartoon world** with simple colours and bouncy sound.
- **Cup structure**: four themed cups from easy to hard, the last cup ends in a long ribbon track.
- **Track themes**: farm, beach, desert with trains, highway with traffic, snow, mountain with rockfall, speedway, stadium, ice land, royal garden, castle, jungle, narrow valley, haunted boardwalk, rainbow sky ribbon.
- **Shortcuts**: wall jumps, seam jumps and some out-of-bounds cuts exist but are not part of normal play.
- **Modes**: Grand Prix, time trial, versus, battle.
- **Lakitu-style helper** that starts the race and rescues you (memory).

## 4. Level layout and count

- **Race tracks**: 16, in 4 cups of 4. Lengths range from about 530 m to 2000 m (single lap): the four first-cup tracks 527 to 753 m, the second cup 567 to 1036 m, the third 756 to 1591 m, the fourth 747 to 2000 m.
- **Style**: closed loops, lane width of 3 to 5 karts, a start grid for 8, a visible finish line, a single flowing lap, one or two optional shortcuts per track, some forked road (a few tracks), some tunnels and a jump.
- **Hazards per track** (section 5): about 10 of 16 tracks have moving obstacles; 6 have none or only roadside decoration.
- **Battle arenas**: 4 enclosed arenas, flat with walls, ramps and blocks.
- **Progression**: cups in order 1 to 4; a gold cup in every cup at 150cc opens the extra cup.
- **Gates**: none for tracks inside a cup; speed class and cup order are the gates.
- **Run length**: one race 1.5 to 3 minutes; one cup 8 to 12 minutes.
- **Lap structure**: 3 laps everywhere; Time Trial also 3 laps.

## 5. Everything with AI

In a racing game the AI takes the place of every other driver. Bot behaviour: follow a racing line round the track at the class speed, use items at the right moment, take shortcuts rarely, and stay near the player by the rubber-band rule. Health class does not apply; hits spin the kart for about a second (memory). Models are driver creatures sitting in `go_kart` or `race_car_open_wheel`.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Light-class CPU drivers (3) | Top speed 100cc 314, best acceleration, turn 1.28, weight 0.7 to 0.9; spin out easily when bumped; lose speed worst when hit by heavies; follow the racing line; use items by the CPU table; recover speed faster than the player after a loss. | **Pip** [`rat`], **Wren** [`bird`], **Skim** [`snow_slider`] as small drivers in light karts. |
| E2 | Middle-class CPU drivers (2) | Top speed 310, acceleration 2, turn 1.25, weight 1.0 to 1.2; win head-on bumps against light; best handling. | **Tumble** [`goat`], **Gnash** [`goblin`]. |
| E3 | Heavy-class CPU drivers (3) | Top speed 310, acceleration 1.5 (one of them 3), turn 1.15, weight 1.8 to 2.3; win bumps; lose most speed off road. | **Lug** [`armoured_ogre`], **Thorn** [`orc_brute`], **Slab** [`stone_golem`]. |
| E4 | The two rival CPU drivers chosen at random | Use a handicap to stay level with the player; do not change with the cup standings; at 150cc and the extra cup some get big handicaps. | Two of the 7 above picked by a seeded random per cup, with a speed handicap rule. |
| E5 | Mini bomb kart (an eliminated battle player) | Drives a wheeled bomb after balloons are gone; a crash into another player knocks a balloon; ends after hitting someone. | **Fuse cart** [`bomb` on `go_kart` wheels]: walking-sized bomb that rolls at a racer. |
| E6 | Burrowing launchers (Moo Moo Farm style) | Pop from holes and jump, launching a racer who touches them. | **Hole jumper** [`snake`]: springs from the ground in a loop. |
| E7 | Beach crabs | Walk on the sand; contact spins a racer out. | **Sand skitter** [`giant_beetle`]. |
| E8 | Desert trains (2) | Circle the course and cross the road at a rail crossing; launch a racer who does not wait. | **Freight sled** [`cargo_container` on `mine_cart_rail`]. |
| E9 | Highway traffic | Cars, trucks and buses in lanes; knock racers airborne. | **Van, pickup, bus** [`van_delivery`, `truck_pickup`, `bus_city`]: generic vehicles (not trademark; flagged). |
| E10 | Snowmen on track | Standing on the road; launch a racer who hits. | **Glass sentry** [`ice_elemental`]: floating faceted ice figure. |
| E11 | Falling boulders | Drop from a mountain edge; flatten racers. | **Rockfall** [`boulder_round`] dropping on a timer. |
| E12 | Piranha plants | Roadside, in some sources stationary decoration, in others briefly spin a racer. | **Gape bloom** [`carnivorous_plant`]. |
| E13 | Penguins (baby ones slide across; adult ones walk round icicles) | Slide across the road; contact spins a racer. | **Ice otter** (new model): sleek brown otter that belly-slides. |
| E14 | Thwomps | Slam down on the road; some slide side to side. | **Dropstone** [`anvil`]: heavy slab that slams. |
| E15 | Unseen stone throwers | Throw stones at off-road racers, slowing them. | **Ledge flinger** [`goblin`] hidden in rocks (same model as Gnash, tinted). |
| E16 | Giant rolling eggs | Roll along the valley; flatten racers. | **Barrel roller** [`oil_drum`]. |
| E17 | Porcupines | Walk side to side; spin racers out. | **Spiny walker** [`cactus_creature`]. |
| E18 | Bat swarms | Swarms slow any racer driving through. | **Wasp cloud** [`wasp_swarm`]. |
| E19 | Embedded chain chomps | Chomp at random along a ribbon track; launch racers. | **Clam trap** [`snapping_clam`]. |
| E20 | Roadside decoration animals (cows, seagulls, ghosts, big fish, statues) | No gameplay effect. | Scenery models (`hay_bale`, `bird`, `statue_plinth`); no AI. |

## 6. Goals and achievements

- **Win**: finish the cup in first place on points; each race 1st. **Lose**: end a race with zero points (retry or give up).
- **Time trial**: beat your best time; **battle**: last one with balloons.

Achievement kinds (our words):
1. Win a first race.
2. Win a cup.
3. Win all four cups at the slowest class.
4. Win all cups at the middle class.
5. Win all cups at the fastest class.
6. Open the extra mirrored cup.
7. Finish a race without using an item.
8. Win a race after starting last.
9. Win a battle round with all balloons left.
10. Hit the leader with a locking item.
11. Land 20 mini-turbos in one race.
12. Take a rocket start in every race of a cup.
13. Beat a time-trial record.
14. Use a shortcut in the first lap.
15. Avoid every hazard on a race.
16. Win with a light driver, a medium driver and a heavy driver.
17. Pass six racers in one lap.
18. Finish a lap without touching a wall.
19. Dodge an incoming locking item.
20. Win a race at the fastest class by more than 5 seconds.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title and the plumber and princess cast of 8 drivers | Eight new drivers (section 5) with new names |
| The 15 item names and look (mushroom, shells, banana, star, bolt, ghost, fake box) | **Boost tin** (short boost), **triple tins**, **long boost tin** (timed), **oil slick** (spin-out), **slick bunch** (5), **decoy crate**, **bounce disc**, **triple discs**, **seeker disc** (locks onto the racer ahead), **triple seekers**, **leader seeker**, **glow coat** (invincible), **squeeze pulse** (shrinks others), **veil** (invisible, steals an item) (`items.json`) |
| The 16 track names and 4 cup names | Our own 16 tracks and 4 cups (records; themes only) |
| Track layouts | Our own loops by the rules in section 4 (no copy of any one track) |
| The 4 battle arena designs | Our own 4 arenas |
| Hazard characters (section 5) | Section 5 replacements |
| Kart shapes, engine classes' names, the helper that starts races | `go_kart`, `race_car_open_wheel`; our own start helper (a flag-bird with a light) |
| Music, jingles, voices | `assets/sounds` loops; no voices |
| Engine class labels "50cc / 100cc / 150cc" | Our own: slow, quick, rapid |

Not-allowed list for a building agent: no copy of any of the 16 track layouts or names, no original item names or looks, no characters, no cup trophies, no start-light design, no music.

## 8. Match against what we already have

Base it would run on: **neither**. Racing needs a vehicle model, gamepad analogue steering, split screen and race rules. Our table says vehicles and physics score 0 to 10, there is no gamepad, no rebinding, no vehicles, `rideable` is only a flag. The walking sim has the third-person follow camera and fixed levels with a goal, which is the nearest base for a track.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Chase camera behind the kart | walking-sim follow camera (`cam.offset`) | 40 | Make it turn with the kart; speed push-out |
| M2 Kart driving model | none (walk/jump only) | 5 | New vehicle mover |
| M3 Analogue steering | keyboard only; no gamepad | 0 | Gamepad input |
| M4 Weight classes and stats | `mover` values per record | 20 | Per-driver data on a new mover |
| M5 Hop and slide | none | 0 | New |
| M6 Mini-turbo | none | 0 | New |
| M7 Start boost | none | 0 | New |
| M8 Slipstream | none | 0 | Distance check boost |
| M9 Boost pads | `boost_pad` prop model only | 10 | Trigger on the pad |
| M10 Off-road slowdown | none | 10 | Material speed factor |
| M11 Collisions and weight bumps | creature knockback, solid boxes | 20 | Kart-to-kart push |
| M12 Spin-out | none | 5 | Hit state |
| M13 Item boxes | `item_crate` prop, pickups | 25 | Respawning box that gives a random item |
| M14 Rank-weighted item roulette | none | 5 | Table by place |
| M15 Single held item, throw forward or back | one hand item, thrown arrows only | 20 | One slot, two throw directions |
| M16 Boost items | none (food eating only) | 5 | Speed multiplier timer |
| M17 Oil slick and decoy crate (placed hazards) | block placing, trap prop | 25 | Dropped hazard that spins the hitter |
| M18 Bouncing disc (ricochet) | creature bolts stop at blocks | 25 | Bounce off walls |
| M19 Seeker disc (locks onto target) | none (no homing) | 10 | Home on racer ahead |
| M20 Leader seeker | none | 10 | Home on first place |
| M21 Glow coat (invincible) | none | 5 | Timer, ignores hits |
| M22 Squeeze pulse (shrinks all) | none | 0 | Scale effect |
| M23 Veil (invisible, steals) | none | 0 | Hide and take |
| M24 Laps and checkpoints | `checkpoint_flag`, goal, gates | 30 | Lap counter via ordered gates |
| M25 Live race position | none | 0 | Order from progress along track |
| M26 Grand Prix points and retry | counter achievements | 10 | Points table |
| M27 Cups of four tracks | `next` chain | 35 | Cup record |
| M28 Mirrored extra cup and unlock | `levels.json` progress | 15 | Mirror flag |
| M29 Time trial and ghost | none | 5 | Timer and replay |
| M30 Versus (2 to 4 players) | none | 0 | Split screen |
| M31 Battle with balloons | health hearts, bots | 10 | Three lives, bomb cart |
| M32 Engine classes | `tune.json` speed values | 30 | Speed scaling |
| M33 Rubber banding | none | 0 | Speed tweak by distance to player |
| M34 Fall recovery | fall-out-of-world return to last floor spot | 55 | Return to track with delay |
| M35 Countdown start | menu, loading screen | 15 | Countdown HUD |
| M36 HUD (place, lap, item) | sandbox HUD pieces, 2D drawing | 30 | New bars |
| M37 Course and character select | main menu only, no select | 15 | Select screens |
| M38 Solid walls and road barrier | solid boxes, `road_barrier` | 55 | Bounce |
| M39 Reverse | none | 0 | Reverse gear |
| M40 Records saved | `levels.json`, achievements | 40 | Best times |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Light CPU drivers | creature models; no driving | 5 | Needs vehicle and bot |
| E2 Middle CPU drivers | same | 5 | Same |
| E3 Heavy CPU drivers | same | 5 | Same |
| E4 Two rival drivers with handicap | none | 5 | Seeded pick and speed handicap |
| E5 Mini bomb kart | `bomb` pickup, `boomer` blast | 15 | Roll at a racer |
| E6 Hole jumper | `snake` model; hostile melee | 25 | Pop up and launch |
| E7 Sand skitter | `giant_beetle` melee | 35 | Spin-out on touch |
| E8 Freight sled | `mine_cart_rail` model; no vehicles | 5 | Rail path |
| E9 Van, pickup, bus | vehicle models; no movement | 5 | Lane path |
| E10 Glass sentry | static creature `ice_elemental` flyer | 30 | Stationary launcher |
| E11 Rockfall | none (no physics objects) | 5 | Timed drop |
| E12 Gape bloom | `carnivorous_plant` static | 55 | Data attack area |
| E13 Ice otter | none | 5 | New model and slide path |
| E14 Dropstone | `anvil` prop | 10 | Slam timer |
| E15 Ledge flinger | `goblin`, ranged creature with bolt | 60 | Throw at off-road racers |
| E16 Barrel roller | `oil_drum`, no rolling | 5 | Rolling object |
| E17 Spiny walker | `cactus_creature`, wanders | 50 | Side-to-side leg |
| E18 Wasp cloud | `wasp_swarm` model, flyer | 25 | Area slow |
| E19 Clam trap | `snapping_clam` static | 55 | Random chomp attack |
| E20 Scenery | models | 85 | Place them |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 16 tracks in 4 cups | fixed level records | 15 | Records and editor |
| F2 Track length and loop rules | level editor places models only | 15 | Loop closure check |
| F3 Four battle arenas | fixed level | 15 | Arena records |
| F4 Track themes (14 settings) | textures grass, sand, snow, asphalt, brick, rock; props palm, pine, cactus, igloo, mushroom | 70 | Retint |
| F5 Track pieces (kerb, gantry, stands, flag, barrier, bridge) | `track_kerb`, `start_gantry`, `grandstand_piece`, `checkered_flag`, `road_barrier`, `bridge_segment` | 80 | Use as is |
| F6 Kart models | `go_kart`, `race_car_open_wheel` | 85 | As is |
| F7 Music and sounds | music_title, music_walk, level_clear | 25 | Race music loops |
| F8 Split screen | none | 0 | Two cameras |
| F9 Shortcuts | none | 20 | Level design |
| F10 Run length and cup flow | level chain, menu | 40 | Flow |

Counts: 40 mechanics + 20 AI + 10 features = 70 rows. At 80 or more: 3 of 70 (4%): E20, F5, F6.

## 9. To build (everything under 80)

### Code
1. **Kart vehicle mover** with acceleration, steering, weight, slide and mini-turbo, off-road, bump and spin-out (lifts M2, M4 to M12, M32, M38, M39).
2. **Racing track system**: closed loop with ordered checkpoints, laps, live place, respawn on track, countdown (M24, M25, M34, M35, F1, F2).
3. **Racing bot**: follows a racing line, uses items, rubber-band rule, handicap rivals (E1 to E4, M33).
4. **Item system**: box, roulette by rank, one held slot, boost, placed slick and decoy, bounce disc, seeker disc, leader seeker, invincibility, squeeze, veil (M13 to M23).
5. **Gamepad and analogue input** (M3, M37).
6. **Hazard actors**: rolling, sliding, slamming, falling, rail and lane movers (E6 to E19).
7. **Cups, points, unlocks, records and time trial ghost** (M26 to M29, M40).
8. **Split screen and battle mode** (M30, M31, F3, F8, E5).
9. **HUD**: place, lap, item slot (M36).

### Model / art
- New model: **Ice otter**; a lane and rail track set (road, rail crossing); a tint set for the 8 drivers and two kart colours.
- picture wanted: a top view of one closed loop track with a start grid for 8 (style sheet for the track generator).
- picture wanted: the item slot and place bar on the PS1 TV picture.

## 10. Not verified

- Looked up: Wikipedia (laps, modes, 16 tracks, 8 characters, 3 classes, battle rules, time-trial boosts), Super Mario Wiki (course list with lengths, hazards, weight classes table, points, rubber banding, battle balloons, item list), TASVideos resource page (item odds at 1st and 8th place, mini-turbo timing and 14-frame boost, start boost, top speeds, weights, shortcuts).
- Conflict between sources: one source lists moles as a hazard on the first track while another lists none; piranha plants are called both stationary decoration and a spin-out hazard. Both read as a decision for the builder; row E12 treats them as a light hazard.
- Still from memory: rear view; item box respawn time; CPU item table; how long a spin-out lasts; feather item in battle; speedometer; exact item ranks for the middle places; points for 5th to 8th place (sources agree only on 9, 6, 3, 1).
- Read in our project: only `WHAT_WE_HAVE.md`.
- Owner decision: the heavy driver's look and the shell chase are famous, so replacement keeps the mechanics (locking item, leader hit) with new looks; the highway traffic uses generic vehicles.
