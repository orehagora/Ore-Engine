# Breakdown: Satisfactory (1.0, 2024, single player)

Facts looked up on Wikipedia (release, scope, map size) and the Satisfactory wiki on wiki.gg (milestones, space elevator phases, belts, miners, power, pipes, hypertubes, rifle, hostile fauna, hard drives, power slugs, vehicles, player page). Edition: version 1.0 and 1.1/1.2 single player; multiplayer, friendly fire and the removed Walker creature are left out. Our side comes from `library/titles/WHAT_WE_HAVE.md`.

## 1. Core idea

First person on a large hand-made alien planet. You land, hand-mine a few ores, then build machines that mine, smelt and assemble goods without you, link them with belts and pipes, power them, and ship ever more complex parts up a space elevator, which unlocks the next set of tiers. Most play is designing a bigger and tidier factory: a puzzle of ratios, routing and power. Fauna is a nuisance that wanders into your build, not the point. What cannot be removed: the free-placement build gun, automated mining and production lines with measured rates per minute, belts and pipes that carry real flow, a power grid that can trip, tiered milestones that gate buildings and recipes, the delivery of project parts at the end of each phase, and vehicles and fast travel over a big world.

## 2. Mechanics

| # | Mechanic | How it works |
|---|---|---|
| 1 | First-person view | Eye-height camera, mouse look; you can also slide, crouch (body about 0.8 m high when crouched or sliding, 1.8 m standing; wiki player page). |
| 2 | Movement | Walk, sprint, jump; sprint has no stamina bar in this game (memory); crouch and a slide; fall damage exists (amounts memory). |
| 3 | Health | 100 points; recovers slowly on its own; food or an inhaler restores faster; no hunger system (wiki). |
| 4 | Death and respawn | You return to the HUB (or the start point if none) and keep equipped gear; lost carried items stay in a drop crate at the death spot (memory). |
| 5 | Interaction reach | Default reach 3.5 m; the reach grows to 20 m while gliding with a hover tool (wiki). |
| 6 | Hand gathering | Mining a node by hand, chopping or picking plants and small rocks; yields a few items per swing. |
| 7 | Resource nodes | Fixed ore deposits with purity impure, normal, pure (multipliers 0.5, 1, 2); one miner per node; bigger nodes of iron, copper, limestone, coal, caterium, sulphur, quartz, bauxite, uranium, plus oil and water as fluids (type list memory). |
| 8 | Miners | Mk.1/2/3 give 60/120/240 items a minute on a normal node (30/60/120 impure, 120/240/480 pure); take 10 s to start; draw 5/15/45 MW at full speed (wiki). |
| 9 | Overclocking | Clock from 50% to 250% by inserting power shards (above 100% needs shards; below is free); output scales with clock, power grows faster than output (Mk.1 at 250% = 75/150/300 items a minute for 16.8 MW; wiki). |
| 10 | Production machines | Smelter, constructor, assembler, manufacturer, foundry, refinery, blender, packager, particle accelerator, converter, quantum encoder; each takes inputs by belt or pipe, produces on a timer, needs power; recipe chosen by the player (the list is memory). |
| 11 | Alternate recipes | 106 alternates unlocked by researching hard drives; each swaps inputs for different ratios (wiki). |
| 12 | Conveyor belts | Marks 1-6 carry 60, 120, 270, 480, 780, 1200 items a minute; a segment up to 56 m, 2 m minimum bend, 35 degree maximum slope (wiki). |
| 13 | Splitters, mergers, lifts | Split one belt into two or three, merge into one; smart, programmable and priority variants sort by rule; lifts carry belts upward (details memory). |
| 14 | Pipelines | Mk.1 300 m3 a minute, Mk.2 600; 1.327 m3 stored per metre; fluid needs head lift to climb (about 1.3 m to fill a horizontal run), pumps add head lift; junctions and valves throttle slightly (wiki). |
| 15 | Fluids and gas | Water, crude oil, heavy oil, fuel, turbine fuel, acids, gases; extracted by water extractors and oil extractors; resource wells need a pressuriser (memory). |
| 16 | Power grid | Poles and lines link generators and machines; if demand beats supply and storage is empty the whole circuit trips until a reset; a circuit with no generators just stays off (wiki). |
| 17 | Generators | Biomass burner 30 MW, coal 75, fuel 250, geothermal 50-600 by node purity, nuclear 2,500, alien power augmenter 500 plus a share boost (wiki). |
| 18 | Power storage | Each unit holds 100 MWh, charges at 100 MW, discharges to cover a shortfall (wiki). |
| 19 | Fuel and waste | Burning generators need a fuel supply on a belt or pipe; nuclear gives waste that must be stored (memory). |
| 20 | Build gun | Place buildings with a hologram, rotate, snap to a grid of foundations and to each other; foundation tiles 8 m (memory); delete with a dismantle tool that refunds a share. |
| 21 | Architecture | Foundations (flat, ramps), walls, windows, roofs, pillars, stairs, catwalks, half-height variants, paint and patterns (list memory). |
| 22 | Blueprints | Select a built group, save it as a named blueprint, place copies later in other places (memory for the cap). |
| 23 | Storage | Containers of 24 and 48 slots, stackable; item stacks of 100, 200, 500 by item kind (memory). |
| 24 | Inventory | A backpack of slots with item stacks, equipment slots for hand, body, back, head and legs (wiki), unlocks from hard drive research add slots. |
| 25 | Tiers and milestones | 10 tiers (0-9) with 48 milestones in all (6, 3, 5, 4, 5, 5, 5, 5, 5, 5 from tier 0); each milestone is a set of items delivered to a central building; paying them unlocks buildings, recipes, equipment (wiki). |
| 26 | Research station | A research building unlocked early; items given in return for recipe and equipment research of four branches named by resource; a scan of a found drive takes about 10 minutes (wiki). |
| 27 | Space elevator | Needed from tier 3 up; five phases of ever more complex parts (50 smart plating for phase 1; 1,000 of three goods for phase 2; and so on to fifth with 1,000 of two goods and 256 and 200 of two more); you load, seal, send; costs can be scaled 0.25x to 100x at setup (wiki). |
| 28 | Sink and shop | A waste-disposal building turns anything into points; points buy coupons; the shop sells cosmetics, crafting extras and later hard drives (wiki and memory). |
| 29 | Hard drives and crash sites | 118 crashed ships each hold one drive (wiki); the drive must be carried to the research station before the wreck is removed. |
| 30 | Power slugs | 1,242 glowing collectables (596 blue 1 shard, 389 yellow 2 shards, 257 purple 5 shards; 2,650 shards in total, wiki); shards are made from them and used to overclock. |
| 31 | Sloops and spheres | Rare collectables that boost a machine's output or unlock late recipes (counts not read; memory). |
| 32 | Vehicles | Tractor, truck, explorer, cyber wagon, factory cart; fuelled by coal, fuel or battery (tractor 55 MW rating, truck 75, explorer 90, cyber wagon 150; wiki); a path can be recorded and followed by the vehicle automatically (wiki). |
| 33 | Trains | Electric locomotives and freight cars on built rails, a timetable at stations, no derailing; locomotive 25 MW idle and up to 110 MW accelerating, stations 50 MW each (wiki). |
| 34 | Drones | A drone shuttles items between two ports; about 51 s to take off and land together (wiki). |
| 35 | Hypertubes | Pipe-like tubes fling the player; speeds about 54 km/h with one entrance rising to 114 km/h with five, cannons chain past 500 km/h (wiki); every entrance needs power. |
| 36 | Equipment | Rifle (5 damage a shot with standard ammo, 15 a magazine, 5 shots a second, 3.2 s reload; wiki), melee tool, chainsaw, hand scanner, jetpack, hoverpack, parachute, blade runners, zipline, gas mask, hazmat suit, nobelisk bombs, portable miner (20/40/80 items a minute on impure/normal/pure nodes; wiki). |
| 37 | Hazards | Poison gas clouds, radiation fields, deep water, caves, out-of-world damage under about -244 m and over about 1,997 m (wiki). |
| 38 | Map | A hand-made open map of about 30 square km (Wikipedia) with biome regions, caves, cliffs, lakes, and four starting areas to choose from. |
| 39 | Saving | Autosave and manual save slots; a pause exists in single player since 1.2 (Wikipedia). |
| 40 | Creative option | A mode that removes costs (reworked in 1.2; Wikipedia); not part of the main loop. |

## 3. Themes and features

- **Corporate colonisation**: you are a contract worker for an off-world company; sarcastic audio logs and a company voice (not copied).
- **Alien planet biomes**: rocky desert, forest, swamp, grass fields, dunes, plateaus, caves with glowing life (kinds memory).
- **Industrial look**: bright coloured machines, pipes, rails, and sky towers; day and night.
- **Modes**: single player; start choices (spawn area, cost scale, starting options).

## 4. Level layout and count

- One open map, not levels; about 30 square km (Wikipedia); four spawn areas.
- Progression: 10 tiers; tiers 0-2 free, tier 3 onward gated by the space elevator; five elevator phases; the end is the fifth shipment.
- Guidance: milestones (48 in all) tell the player what to build next; resource nodes are scattered with richer ones further from the start; caves and gas areas hold the best slugs and drives.
- Run length: tens of hours; a full completion often 100 hours or more (memory).

## 5. Everything with AI

All non-player life is animal-like; there are no townspeople or bosses in single player. Look-alikes grouped. Walker (a single-eyed striding creature) was removed in a later update and is not part of this edition.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Fluffy-tailed hog (20 HP, common) | Melee charger, sees you at close range, retaliates when hurt, ignores spitters; attacks other hostile kinds only if they hit it (wiki: hogs and spitters ignore each other). | `boar` recoloured grey-blue, tuned hostile 20 HP |
| E2 | Alpha hog (60 HP, tusks) | Same as E1, larger and harder; found with packs of small ones (wiki). | new model: big plated rhino-lizard with a head shield |
| E3 | Cliff hog (100 HP, alone or in pairs) | Melee plus throws rocks at range; falls to heavy hits; kills elite gas stingers when fighting them (wiki). | `scorpion` (low armoured), rock-lob attack |
| E4 | Nuclear hog (150 HP) | As cliff hog plus a radiation damage zone around it; usually solitary (wiki). | `stone_golem` scaled small, glowing green parts |
| E5 | Spitter, four biome variants (20-30 HP) | Ranged fireball; two shot types with long cooldown between the same type and short between different ones; closer targets take more from the melee shot and farther from the ranged shot (1-13 and 1-8); leads your motion; flees when hit from near; ignores a driven vehicle; returns to its spawn; explosive fire sets off bombs (wiki). | `snow_slider` recoloured per biome (stout flightless bird) with a new spit clip |
| E6 | Alpha spitter (60-100 HP) | Spitter with more health and damage, leads a group (wiki); numbers memory. | `snow_slider` scaled 1.5 |
| E7 | Baby stinger (10 HP, 5 slash) | Fast spider-like swarmer, slash only, often with an alpha; dies to one retaliation (wiki). | `giant_beetle` scaled 0.4 as a hopping swarmer |
| E8 | Alpha stinger (50 HP, 30 slash, 50 leap) | Fast; leaps over 50 m to land on you; leap hurts nearby creatures; sometimes misses if you stand under it; fights hogs and spitters when you are not around (wiki). | `scorpion` at full size with a leap clip (a different body from E7's beetle) |
| E9 | Elite gas stinger (100 HP) | Like E8 but leaps often; emits poison clouds of 15 m radius lasting 25 s that deal 5 damage a second to you and creatures other than stingers (wiki). | `alien_crawler` plus green gas particles (new effect) |
| E10 | Flying crab hatcher (20 HP), elite (40 HP) | A fixed nest that wakes when you come close and spawns crabs, elite spawns more; destroying it ends the spawn (wiki). | `carnivorous_plant` as a fixed spawner with eggs, nest as a new prop |
| E11 | Flying crab (1 HP) | A swarm of tiny fliers that attack you constantly until their hatcher is gone; never attacked by other creatures (wiki). | `wasp_swarm` pieces |
| E12 | Spore flower | A fixed plant that emits poison gas when you or any nearby moving creature set it off; other creatures flee the gas rather than fight (wiki). | `spore_puff` as a stationary stalk, gas puff effect |
| E13 | Lizard doggo (15 HP, passive) | Can be befriended with a food item; a tamed one generates items at random times and counts against a creature cap (wiki). | `goat` recoloured, tamed by feeding, drops items |
| E14 | Non-flying bird (10 HP) | Stays low; flies off if you sprint near or attack it (wiki). | `bird` |
| E15 | Beetle (100 HP) | Looks passive; sometimes releases poison gas (wiki). | `crab` with gas puff |
| E16 | Huge land creature (200 HP, passive) | You are thrown high when you jump onto it, even after it is dead (wiki). | `mushroom_walker` scaled 2, springy body |
| E17 | Giant flying manta | Flies on a patrol path and carries birds along; can be ridden (wiki). | `jellyfish` large flyer |
| E18 | Glowing slug (blue, yellow, purple) | Immobile collectable; creatures never attack it; yellow often in gas, purple on high walls (wiki). | `gem` coloured pickup; no AI |
| E19 | Self-driving vehicle | Records the path you drive and replays it on a loop; stops to load at a station (wiki). | A path-record component on a vehicle model, new |
| E20 | Drone | Flies between two ports with load; a trip is a fixed time (wiki). | `tiny_ufo`, new behaviour |
| E21 | Train | Runs a timetable on rails, stops to load, cannot derail (wiki). | New models (locomotive, car) |
| E22 | Machine workers (miners, assemblers) | Not AI, but timers: start up 10 s, produce at a rate, stall when blocked (wiki). | Records on `item_crate` and `computer_console` style props |

Behaviour patterns (12): melee charger (E1, E2), ranged rock thrower (E3, E4), ranged kiter with two shots (E5, E6), swarmer (E7, E11), leaper (E8), gas leaper (E9), fixed spawner (E10), fixed trap plant (E12), tameable producer (E13), skittish flee-from-sprint (E14), passive with gas (E15), bounce pad body (E16), patrolling flyer (E17), recording and loop (E19), timetable (E20, E21), machine timer (E22). Hostiles ignore each other except stingers, which attack hog and spitter kinds when no player is near.

## 6. Goals and achievements

Win: send the fifth project assembly delivery; there is no forced ending after that. Lose: none; death costs only time.

Achievement kinds (our words): hand-mine the first ore; build a first miner; craft a first belt; light up a first generator; complete tier 0; complete tier 2; build the elevator; deliver phase 1; deliver phase 5; trip the grid and fix it; reach 1,000 items a minute of one good; place 100 foundations; ride a vehicle; build a rail line; use a tube; kill a first hostile; survive a gas cloud; find a first drive; unlock an alternate recipe; find 100 slugs; tame a doggo; reach 140 km/h (wiki lists this achievement); finish with no fall damage; build a blueprint.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, the company and its voice, the job title "pioneer", the central building names (HUB, MAM, sink, elevator) | our own company, "builder", names on the section 3 list; `library/titles/` |
| The exact tier, milestone and recipe lists, the item names and the full recipe tree | our own ten tiers of the same size, own goods and ratios |
| The five phase lists and parts | five phases with our own parts |
| The creature roster, names and looks (hogs, spitters, stingers, crabs, flowers, slugs, doggo) | rows E1-E18, new names |
| The map and biome layout, node placement, drive wrecks | a generated world; node counts by rule |
| Equipment names and the rifle | our own tool set |
| The audio logs, music and voice | our own |

Not allowed for the building agent: any original name, the recipe tree, node placements, the map, milestone lists, parts lists, voice lines, music, creature look.

## 8. Match against what we already have

Base: the block sandbox (voxel world, first person, crafting, furnaces, creatures, saving). The walking sim has a smooth world but no inventory. Neither has belts, machines on timers, power, fluids, vehicles or physical carried flow. A smooth-world game with a factory is a new base.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 First-person view | sandbox first person | 80 | Crouch and slide missing; ok |
| 2 Movement | sandbox walk and jump | 50 | Add sprint, slide, crouch |
| 3 Health | `survival.cpp` 20 hearts | 60 | Scale to 100; add regen kinds |
| 4 Death and respawn | `Survival::_die` bundle | 70 | Drop crate instead of bundle; return to start |
| 5 Interaction reach | mining reach 4.5 m | 70 | Value change |
| 6 Hand gathering | `_dig`, `_break` | 55 | Nodes instead of blocks |
| 7 Resource nodes | ores in depth bands | 35 | Fixed node entities with purity |
| 8 Miners | none (furnace timer in `crafting.cpp tick`) | 10 | Timed producer with output rate |
| 9 Overclocking | none | 0 | Clock number per machine |
| 10 Production machines | furnace (input, fuel, 3 s smelt) | 25 | Many recipes, belt inputs |
| 11 Alternate recipes | recipes.json | 30 | Alternate recipe records |
| 12 Conveyor belts | none | 0 | Moving items on a line |
| 13 Splitters, mergers, lifts | none | 0 | Flow graph |
| 14 Pipelines | flowing water cells | 10 | A fluid network |
| 15 Fluids and gas | pail picks up water | 10 | Fluid items |
| 16 Power grid | none | 0 | Graph with trips |
| 17 Generators | none | 0 | Producers |
| 18 Power storage | none | 0 | Battery |
| 19 Fuel and waste | furnace fuel | 20 | Supply input |
| 20 Build gun | block place | 40 | Free placement and snapping; sandbox places on 1 m grid |
| 21 Architecture | slabs and stairs | 45 | Parts set data |
| 22 Blueprints | none | 0 | Copy and paste |
| 23 Storage | chests 27 slots | 70 | Slot counts |
| 24 Inventory | 36 slots | 70 | Equipment slots, stack sizes |
| 25 Tiers and milestones | achievements counters | 25 | A delivery goal list with unlocks |
| 26 Research station | none | 0 | Research timer |
| 27 Space elevator | none | 0 | Delivery building with phases |
| 28 Sink and shop | none | 0 | Points and shop |
| 29 Hard drives and crash sites | village chest loot | 15 | Scattered loot sites |
| 30 Power slugs | pickups | 20 | Many placed collectables |
| 31 Sloops and spheres | pickups | 15 | Same |
| 32 Vehicles | none; `rideable` flag only | 0 | Vehicle body, driving |
| 33 Trains | none | 0 | Rails |
| 34 Drones | none | 0 | Flyer between ports |
| 35 Hypertubes | none | 0 | Rider path |
| 36 Equipment | bow, swords, armour | 35 | Rifle, scanner, jetpack |
| 37 Hazards | lava `harms` | 35 | Gas, radiation zones |
| 38 Map | endless smooth world or voxel world | 30 | Fixed 30 km2 hand map absent; worldgen is endless and smooth |
| 39 Saving | sandbox save JSON | 50 | Factory state to store |
| 40 Creative option | none | 0 | Switch |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Small hog | `boar`, `hostile` data | 80 | Change trait to hostile; data |
| E2 Alpha hog | same | 70 | Bigger data entry and model |
| E3 Rock thrower | `skeleton_warrior` `ranged` bolts | 65 | Bolt as lob; data |
| E4 Radiating hog | `area` attack | 55 | Aura damage over time |
| E5 Two-shot kiter | ranged creature, `attacks` list | 60 | Two attacks and flee when hurt near |
| E6 Alpha spitter | same | 60 | Data |
| E7 Baby swarmer | `giant_beetle` hostile climber | 70 | Groups, speed |
| E8 Leaper | `teleport` jump kind only | 30 | A real leap arc |
| E9 Gas leaper | none | 15 | Gas area over time |
| E10 Hatcher | spawn pools only; no placed spawners | 10 | Spawner entity |
| E11 Flying crab | `bat` flyer motion; none for chasing flyers | 20 | Chasing flyer |
| E12 Spore flower | `carnivorous_plant` static | 30 | Gas area when triggered |
| E13 Tameable producer | taming and pets | 60 | Item drops over time |
| E14 Skittish bird | passive flees when hit | 70 | Flee on sprint nearby |
| E15 Beetle with gas | passive creature | 40 | Gas |
| E16 Bounce body | none | 5 | Launch on stand |
| E17 Patrolling flyer | dragon circles a point | 40 | Patrol path and rider |
| E18 Slug pickup | pickup models | 75 | Data |
| E19 Recorded path | none | 0 | Waypoint replay |
| E20 Drone | none | 0 | Flyer |
| E21 Train | none | 0 | Rail follower |
| E22 Machine timer | furnace tick | 30 | Many producers |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| L1 30 km2 map | endless chunks | 30 | A bounded region with set biomes |
| L2 Biomes | temperature and moisture biomes | 55 | More kinds |
| L3 Caves and gas areas | voxel caves in the sandbox | 40 | Hazard fill |
| L4 10 tiers and 48 milestones | achievement lists (data) | 30 | Goals list; needs delivery |
| L5 Five elevator phases | none | 0 | See M27 |
| L6 Four spawn areas | spawn point | 40 | Options |
| L7 HUD for tiers and power | sandbox HUD bars | 20 | Panels |
| L8 Auto-player | sandbox bot | 5 | Needs a factory bot |

Counts: mechanics 40, AI 22, features 8 = 70 rows. At 80 or more: 2 of 70 (3%). Strongest: first-person view 80, small hog 80.

## 9. To build (everything under 80)

Code (order by what each unblocks):
1. A factory base: placed machines with recipes, timers, input and output ports, item flow along belts and splitters, with a stall rule (M8-M13, M10, E22). This is most of the game.
2. Power graph: generators, lines, demand, trips, storage, reset (M16-M19, M9).
3. Fixed resource nodes with purity and an extractor placed on them (M7, M8).
4. Fluid network with flow caps and head lift (M14-M15).
5. Free-snap build mode, blueprints and dismantle with refund (M20-M22).
6. Tiers and the delivery building with five phases, unlock gating (M25-M27, L4, L5).
7. Vehicles, tube transport, rails, drones, path recording (M32-M35, E19-E21).
8. Creature work: spawners, chasing flyer, leap arc, gas areas, radiation aura, flee near (E3-E12, E15-E17).
9. A bounded hand-built world with biome and cave data; hazard fills (L1-L3, M38).
10. Auto-player that builds a loop factory (L8).

Model / art:
- machines (miner, smelter, constructor, assembler, generator, pole), belts, pipes, rails, vehicles, nest prop, gas puffs, glow slugs, rifle, jetpack.
- picture wanted: a factory floor with belts and machine rows, for the tint and size of machine parts.
- picture wanted: a tier panel for the HUD at TV size.

## 10. Not verified

Looked up: Wikipedia (first person, map about 30 square km, 1.0 date, pause in 1.2, creative mode); wiki.gg pages: milestones (10 tiers, 48 milestones, counts per tier), space elevator (five phases, costs, size, six belt inputs), conveyor, miner, power, pipeline, hypertube, rifle, hard drive, power slug, fauna, spitter, stinger, vehicles, player (health, reach, hitbox), equipment index. The Hog pages were disambiguation only, so hog melee and rock damage, speeds and sense ranges are not looked up. Alpha spitter numbers and all creature speeds and aggro ranges are not looked up.

From memory, not confirmed: sprint and stamina, fall damage, death crate, resource list, machine list, recipe counts, stack sizes, foundation size, blueprint cap, sink details, sloop and sphere counts and uses, nuclear waste, map biomes, run length, belt splitter variants, foundation sizes. A wiki page for stingers is flagged outdated, so its numbers may differ in 1.0.

Our project: read only WHAT_WE_HAVE. Trademark behaviour flagged for the owner: the gas-cloud stinger and the spawning hatcher.
