# Breakdown: Factorio (base game, version 2.0 rules without the Space Age expansion, single player)

Facts from the official wiki (wiki.factorio.com pages for enemies, evolution, pollution, character, science packs, rocket silo, electric system, technologies) and Wikipedia. Our side from `library/titles/WHAT_WE_HAVE.md`.
Edition: 1.0 came out 14 August 2020; 2.0 (free) and Space Age (paid) on 21 October 2024 (Wikipedia). We break down the base game; the Space Age planets, platforms and new creatures are excluded. Where the wiki gives a base-game number that differs from Space Age (rocket parts), the base-game number is used.

## 1. Core idea

You crash on a hostile planet and build a factory: mine ore, smelt it, craft parts, and chain machines with belts, pipes and power so that production runs by itself. Research unlocks better machines; the goal is to launch a rocket. Native creatures dislike your pollution and attack in growing waves. The loop is "build something that works, find the bottleneck, make it bigger, stay ahead of the attacks". It stops being this game without three things: automated production chains you place yourself, an endless map with resource patches, and research gated by science items you produce.

## 2. Mechanics

**Camera and view**
- **Overhead view**: fixed top-down camera, zoom in and out with the wheel; the character is small; a map view with a pollution overlay and resource marks.
- **Cursor play**: everything is placed by pointing: build, mine, rotate (hotkeys), copy a machine's settings, drag belts and pipes.

**Movement**
- **Character**: runs at 8.9 tiles per second (wiki), no jump; vehicles (car, tank, trains) add speed; robots later. Health 250 (wiki), regenerates at 6 a second after a few seconds without damage.
- **Respawn**: dies, respawns after 10 s at the world's centre (wiki); the body holds all items and can be picked up.

**Combat**
- **Hand weapons**: a pistol-type gun, a submachine gun, a shotgun-type, a rocket launcher, flamers; ammo types by tier (yellow, red piercing, uranium in the base game). (memory for the list)
- **Defences**: walls, gun turrets (loaded with ammo), laser turrets (power), flame turrets (oil), artillery (late). (memory)
- **Armor**: heavy armor, modular armor, power armor with slots for shields, exoskeletons, batteries, a personal laser (memory).
- **Resistances**: damage classes (physical, fire, acid, explosion, laser) and damage upgrades by research.

**Resources and crafting**
- **Raw ore patches**: iron, copper, coal, stone, crude oil, uranium; trees give wood; water.
- **Mining by hand** (mining speed 0.5, wiki) then drills: burner and electric; drills output on a tile; output limited by ore patch size.
- **Smelting**: furnaces (stone, steel, electric) turn ore into plates; fuel for the first two.
- **Hand crafting** with a queue; **assemblers** (three tiers) automate recipes; chemical plants, refineries, centrifuges, labs, rocket silo.
- **Logistics**: belts (three speeds; memory: 15, 30, 45 items a second), splitters, undergrounds, inserters (many types), chests, pipes and tanks, pumps, **trains** (rails, signals, stations, schedules), **robots** (construction and logistic) with requester/provider chests.
- **Fluids**: water, crude oil, petroleum gas, heavy/light oil, lubricant, sulfuric acid, steam; each pipe tile holds a fluid flow limited by length.
- **Modules** and **beacons** raise speed, productivity and cut energy (memory).
- **Circuit network**: wires carry signals; combinators and conditions drive inserters, trains and lamps (Wikipedia mentions circuit networks).
- **Blueprints**: copy a built area and paste it, also from a library, with ghost buildings built by robots (Wikipedia).

**World rules**
- **Research**: spend science packs in labs; seven base-game packs (wiki): automation (copper plate + gear), logistic (belt + inserter), military (piercing ammo + grenade + 2 walls, makes 2), chemical (sulfur + 3 advanced circuits + 2 engines, makes 2), production (electric furnace + productivity module + 30 rails, makes 3), utility (2 processing units + flying robot frame + 3 low density structures, makes 3), and the space pack (1,000 per satellite launched). Infinite techs: nine in the base game (wiki), all needing space packs. Total tech count: memory (about 200).
- **Power**: steam engines + boilers + offshore pumps; solar panels with accumulators (5 MJ each, 300 kW max discharge, wiki); nuclear later; poles connect; if demand exceeds supply all machines slow in proportion (wiki; yellow below 100%, red below 50%). Steam engine 900 kW (wiki). Boiler 1.8 MW (memory).
- **Pollution**: each machine emits per minute: boiler 30, burner drill 12, electric drill 10, stone furnace 2, steel furnace 4, electric furnace 1, assembler 1/2/3 = 4/3/2 (wiki). A chunk (32 x 32 tiles) starts spreading at 15; 2% to each of four neighbours every 64 ticks (about 1 s); tiles absorb (water most about 1.5 a minute per chunk, grass 1.1, sand 0.9) and trees absorb 0.001 a second each (wiki). Spawners eat pollution and turn it into attackers.
- **Evolution** (wiki, defaults): grows from time (0.000004 per second), each spawner destroyed (0.002) and each pollution unit (0.0000009); the total is squashed so it slows near 1. Medium biter appears at 20%, small spitter 25%, medium spitter 40%, big biter/spitter 50%, behemoths 90%; medium worms 0.3, big 0.5, behemoth 0.9 on expansion.
- **Map generation**: infinite random world from a seed; sliders for resource frequency, size and richness, starting area, water, cliffs, trees; an editor of settings; peaceful and "no enemy expansion" modes.
- **Day and night**: a cycle of about 7 minutes (memory); lamps and night darkness; solar stops at night.
- **Win**: launch a rocket with a payload from a rocket silo (wiki). Building a silo costs 1,000 concrete, 200 electric engines, 100 pipes, 200 processing units, 1,000 steel (wiki). A rocket needs 100 rocket parts in the base game, each part 10 low-density structures, 10 rocket fuel and 10 processing units (wiki); launch after about 27 seconds a rocket at the fastest. A satellite launch returns 1,000 space science packs. Play can go on afterward.

**Survival and time**
- No hunger or health items; the only threat is the creatures and your own power and pollution.
- **Inventory**: 80 slots (wiki) with stacks per item (memory 50-200), quickbar, trash slots; reach 10 tiles (wiki).

**Saving and UI**
- Autosave every few minutes with several rotating files (memory), manual saves, a map editor and a scenario system, a production statistics panel, alerts (power, attacks), a research queue, a game-time clock.
- **Mods** in Lua are core to the community (Wikipedia); we do not copy this.

## 3. Themes and features

- **Industrial tone**: quiet, dry, a lone engineer on an alien world; gears, grit, rust, a calm soundtrack.
- **Landscape kinds**: grass, desert, forest, swamp, snow-less; water lakes; cliffs.
- **Modes**: free play on a generated map, a campaign and tutorials (memory), peaceful mode, a scenario/editor set.
- **Multiplayer** exists in the original (local and online, shared research, friendly fire by default per Wikipedia); this breakdown is single player only, so no other player is in the file.
- **Scale**: a late factory runs thousands of machines and trains over many hours.

## 4. Level layout and count

Rules, no single map:
- **One world**, an endless generated map. A starting area (about 150 tiles across, memory) holds iron, copper, coal and stone patches, water and trees, safe from nests.
- **Resource patches** are oval blobs with a richness rising away from the start; oil and uranium are farther and rarer.
- **Biomes by climate** (grass, desert, red-sand; memory) change trees and absorption.
- **Enemy nests** appear at a distance from the start, in clusters by chunks; they **expand** every 10-60 minutes in groups of 5-20 units into chunks 3-5 chunks from spawners (wiki).
- **Attack groups** form and launch every 1-10 minutes when enough pollution reached the nests, then wait up to 2 minutes for stragglers (wiki).
- **Progress order** (research gates): hand crafting and burner stage, electric stage with first labs, oil stage, robots and trains, nuclear, the rocket. Hours to the rocket: 10-30 for a normal first run (memory).
- **Run length**: open ended, a first launch often takes 20+ hours (memory).
- Our plan (if built): one **chunked world** like the endless smooth world but with resource patches; no hand-made levels needed.

## 5. Everything with AI

Single player: no other players, so no bots. The enemies are the only AI, plus nest logic (wiki numbers). Stats from the wiki (Nauvis, normal).

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Small melee runners (biters) | Health 15, speed 43.2 km/h, damage 7 at 1.71 hits a second, range 0.5; join an attack for 4 pollution; appear from the start. | **Burrow rats**: small low pale-grey rats [`rat`] |
| E2 | Medium melee runners | Health 75, speed 51.8, damage 15, range 1; 20 pollution; from evolution 20%. | **Hollow wolves** [`wolf`] |
| E3 | Big melee runners | Health 375, speed 49.7, damage 30, range 1.5; 80 pollution; from 50%. | **Plate gators** [`sewer_gator`] |
| E4 | Behemoth melee runners | Health 3000, speed 64.8, damage 90 at 1.2 hits a second, range 1.5; 400 pollution; from 90%. | **Dune wyrms** [`wyrm`], scaled up |
| E5 | Small spitters | Health 10, speed 40, acid shot 12 plus puddle 7.2 a second, range 13, 0.6 shots a second; 4 pollution; from 25%. | **Dust goblins** [`goblin`], sling-style |
| E6 | Medium spitters | Health 50, speed 35.6, 24 + puddle 28.8, range 14; 12 pollution; from 40%. | **Ember imps** [`imp`] |
| E7 | Big spitters | Health 200, speed 32.4, 36 + puddle 130, range 15; 30 pollution; from 50%. | **Bone archers** [`skeleton_warrior`] |
| E8 | Behemoth spitters | Health 1500, speed 32.4, 60 + puddle 360, range 16; 200 pollution; from 90%. | **Crag hurlers** [`armoured_ogre`] |
| E9 | Worms (static turrets near nests; four sizes) | Health 200/500/1500/3000, range 25/30/38/48, projectile 36/48/72/96 plus puddle (wiki), 0.65 shots a second; medium at 0.3, big 0.5, behemoth 0.9 evolution on expansion. | **Stalk plants** [`carnivorous_plant`], four scales |
| E10 | Spawners (nests) | Health 350 (3,500 at max evolution), regenerate 1.2 a second; absorb pollution (20 + 1% of chunk's pollution every 64 ticks if the chunk holds over 20) and send out a unit when enough eaten; kill one = +0.002 evolution. | **Burrow mound**: new model, a ringed clay mound with a dark mouth |
| E11 | Attack groups | Form at a rendezvous, launch every 1-10 minutes, go for the polluting source, ignore walls only after a gap; all sizes allowed by evolution. | Controller code |
| E12 | Expansion parties | Every 10-60 minutes, 5-20 units, settle 3-5 chunks away. | Controller code |
| E13 | Targets they prefer | Polluters first, then military buildings, then anything in the way; they attack turrets and walls that block. | Rule table |
| E14 | Biters on peaceful setting | Do not attack unless attacked first. | A toggle |

## 6. Goals and achievements

**Goals**: reach the rocket launch (win); survive attacks and keep production alive; any size of factory beyond that. **Lose**: the character dying is not a loss (respawn); the factory being overrun and unable to recover is the soft loss.

**Achievement kinds** (our words):
1. Make the first electric power.
2. Craft the first assembler.
3. Run a belt-fed assembly line.
4. Research the first technology.
5. Kill a nest.
6. Survive a first large attack wave.
7. Build a train line.
8. Make plastic or oil products.
9. Fuel a factory entirely from solar.
10. Have 100 robots in the air.
11. Launch a rocket.
12. Launch a rocket within a time limit.
13. Win without building any solar.
14. Win with no fuel burned for power.
15. Win without hand-mining after the first drill.
16. Make a given item count per minute.
17. Reach 1,000 research done.
18. Build with blueprints only.
19. Lose no building to attack for a long time.
20. Play a long total time.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title "Factorio", the engineer, the planet name | Our title and a new world name (record) |
| Enemy names (biters, spitters, worms, spawners) and looks | Section 5 replacement creatures and names |
| Every named item, building, recipe name and recipe list (the whole tech tree order, the 7 pack names and colours) | Our own item names; recipe shapes our own, same cost classes |
| Machine looks (the yellow inserters, the electric poles, belts) | Our own models, a palette of our own |
| Soundtrack and sound effects | Our sound ids |
| Campaign levels and tutorials | Not built |
| The exact tech tree | Our own tree of the same breadth |
| Mod portal and Lua | Not built |

**Not-allowed list**: no original item, recipe or tech names; no original enemy names or models; no copied tutorial level; no soundtrack; no brand mark.

## 8. Match against what we already have

**Base it would run on**: the walking sim's endless chunk world is the nearest for terrain; mining and smelting and creature AI exist in the block sandbox. No base has placement of machines, belts, pipes, power or automation.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Zoomable overhead camera | `cam.offset` above | 25 | No zoom, no map view |
| M2 Point-and-place building at a cursor | sandbox block placing (first person) | 15 | Cursor placing on a plane is new |
| M3 Walking character 8.9 tiles/s, respawn | walking sim | 55 | Tune; no health or respawn there |
| M4 Hand mining, then drills | sandbox mining only | 30 | Drills with output are new |
| M5 Smelting in furnaces | sandbox furnace (3 s a smelt, fuel) | 65 | Need many placed furnaces with belts |
| M6 Hand crafting queue | sandbox 3x3 crafting | 40 | Add a queue and many recipes |
| M7 Assemblers | none | 0 | New machine with recipe |
| M8 Belts, splitters, undergrounds | none | 0 | New |
| M9 Inserters | none | 0 | New |
| M10 Pipes and fluids | flowing water blocks | 10 | Fluids as volumes is new |
| M11 Power grid and brownout | none | 0 | New |
| M12 Research with science packs | none | 0 | New tree and labs |
| M13 Pollution and spread | none | 0 | New chunk grid field |
| M14 Evolution factor | none | 0 | One number, new |
| M15 Trains, rails, signals | none | 0 | New |
| M16 Robots | none | 0 | New |
| M17 Circuit network | none | 0 | New |
| M18 Blueprints | none | 0 | New |
| M19 Rocket silo and win | `LEVEL CLEAR` text | 10 | New |
| M20 Guns and ammo | bow with arrows | 35 | Auto-fire guns and ammo types are new |
| M21 Turrets with ammo | none | 0 | New |
| M22 Armor and equipment grid | one armour slot | 10 | New grid |
| M23 Infinite generated map with resource patches | endless smooth world with notables | 45 | New patch generator |
| M24 Day and night | sandbox day clock | 55 | Port to this base |
| M25 Inventory 80 slots | 36 slots | 50 | Larger bag |
| M26 Saving | sandbox save, 60 s | 35 | Buildings would be new data |
| M27 Production statistics UI | none | 0 | New |
| M28 Peaceful and settings | records | 30 | Data |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Small runners | hostile `_think`, zombie | 70 | Data; speeds are ground m/s |
| E2 Medium runners | same | 70 | Data |
| E3 Big runners | same | 65 | Data |
| E4 Behemoth runners | same | 55 | Higher health than any current creature |
| E5-E8 Spitters (four sizes) | `ranged` skeleton, bolts | 65 | Acid puddle on the ground is new |
| E9 Worms | none (static turret model) | 25 | Static ranged creature |
| E10 Spawners | spawning pool only | 15 | Placed nests with absorbing logic |
| E11 Attack groups | none (no waves, no placed spawns) | 5 | New controller |
| E12 Expansion parties | none | 0 | New |
| E13 Target preference | targets only the player | 5 | Target buildings |
| E14 Peaceful toggle | `hostile: none` records | 60 | Close |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Starting area and ore patches | `worldgen.cpp` notables | 40 | New |
| F2 Biomes (grass, desert) | temperature/moisture biomes | 70 | Close |
| F3 Nests at distance | spawn pool | 15 | New |
| F4 Research order and gates | `achievements.cpp` tallies | 10 | New |
| F5 Sounds (machines, alerts) | 54 sound ids | 40 | New loops |
| F6 Creature models | finished creatures | 85 | Section 5 mapping |
| F7 Machine and item models | props like `furnace_stone`, `anvil`, `crate`, `pipe_run`, `fuel_tank`, `solar_array`, `mine_cart_rail` | 45 | Many props exist; belts, inserters, drills, assemblers new |
| F8 Run length and save | sandbox save | 30 | Large data |
| F9 Achievements | `achievements.cpp` | 55 | New counters |

**Counts**: mechanics 28 + AI 11 rows (E5-E8 merged) + features 9 = 48 rows. At 80 or more: F6 only = **1 of 48 (about 2%)**.

## 9. To build (everything under 80)

**Code**
1. **Machine placement on a grid with items moving between machines**: belts, inserters, chests, drills, furnaces, assemblers, with a recipe table (lifts M2, M4-M9; the whole game).
2. **Power network and fluids** (M10, M11).
3. **Research and labs**, tech tree data (M12, F4).
4. **Pollution grid, evolution number, nest and attack-group controller, expansion** (M13, M14, E10-E13, F3).
5. **Overhead cursor camera** with zoom and map (M1, M2).
6. **Combat kit**: auto guns, ammo, turrets, armor grid (M20-M22).
7. **Resource-patch world generator** (F1, M23).
8. **Trains, robots, circuits, blueprints** (M15-M18), later.
9. **Rocket silo and win** (M19), then stats UI (M27).
10. **Static ranged creature, acid puddle, bigger health values** (E4, E5-E9).

**Model / art**
- Belts, inserters, drills (burner and electric), assemblers, labs, power poles, boilers, engines, pumps, tanks, rails, trains, robots, rocket silo (new models, plain industrial).
- Burrow mound (new model), enemy size scales.
- picture wanted: a belt line with inserters feeding a machine, for the grid and tile size.
- picture wanted: the production panel and a power graph for the HUD.

## 10. Not verified

- **Looked up** (official wiki and Wikipedia): enemy stats table (biters, spitters, worms, spawner health, expansion 10-60 min / 5-20 units / 3-5 chunks, attack launch every 1-10 min), evolution defaults and tier thresholds, pollution emissions and absorption, character health 250 / speed 8.9 tiles a second / mining speed 0.5 / reach 10 / inventory 80 / respawn 10 s, the seven base-game science packs and recipes, nine infinite techs, rocket silo cost and 100 parts at 10 of each ingredient, base launch interval, steam engine 900 kW, accumulator 5 MJ / 300 kW, release dates, multiplayer facts.
- **Still from memory**: belt speeds, boiler output, weapon and turret lists, armor kinds, tech count about 200, day length about 7 minutes, starting-area size, autosave rhythm, stack sizes, hours to a first rocket, tutorial and campaign content.
- **Version caution**: the wiki rocket page lists 100 parts for the base game and 50 for Space Age; I used 100 but could not check it against 2.0 without the expansion. The character page said health upgrades are Space Age.
- **Our project**: only `WHAT_WE_HAVE.md`.
- **Flag for owner**: the belt-and-inserter factory loop is the game's identity; the enemies are only a side threat. Building this means a third base, not an adaptation.
- No page asked me to do anything.
