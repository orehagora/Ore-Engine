# Breakdown: SimCity (1989, single-player city builder, first game; numbers from the open-sourced engine)

Facts looked up on Wikipedia (release, disasters, scenarios, classes) and in the public source of the open-sourced version of the first game (a GitHub mirror of its simulation: tool costs, zone rules, power, traffic, scans, budget, disasters, sprites, evaluation). Our own project facts come from `WHAT_WE_HAVE.md`.

## 1. Core idea

You are the city's planner. You paint land as three kinds of zone (homes, shops, workplaces), lay roads, rails and power lines, and place services. Small unseen people then decide whether to move in, build bigger or leave, based on jobs, power, traffic, crime, pollution, land value and taxes. You watch demand bars, keep the money balance above zero, and survive disasters. There is no fixed goal in free play; scenarios add a time limit and a target. What cannot be removed: the zone-and-road editing on a grid, the simulated demand that answers your choices, and the slow cause and effect between money, taxes and growth.

## 2. Mechanics

### Camera and view
- **Map view (top down)**: a top-down (slightly tilted) tile map, 120 x 100 tiles; scroll with a hand tool and zoom later versions; overview map at 1/4 scale.
- **Windows (new mechanic)**: main map, overview map, graph window (10-year history), budget window, evaluation window, a menu bar and a tool palette.
- **Query tool (new mechanic)**: click a tile to read its zone type, density, land value, crime, pollution, growth and power state.

### Tools (cost in dollars, footprint in tiles)
- **Bulldozer (new mechanic)** 1 (1 x 1), **road** 10, **rail** 20, **power line** 5, **park** 10 (all 1 x 1).
- **Residential, commercial, industrial zone** 100 each (3 x 3).
- **Police station (building placement)** 500 and **fire station** 500 (3 x 3).
- **Stadium (building placement)** 5000 (4 x 4), **seaport** 3000 (4 x 4), **airport** 10000 (6 x 6).
- **Coal power plant (building placement)** 3000 and **nuclear power plant** 5000 (4 x 4).
- **Bridge (roads)**: a road or rail across water; cost per tile (not looked up).
- **Terrain tools (new mechanic)**: plant trees, make rivers (memory).

### Zones and growth
- **Residential (zoning)** density levels hold 16, 24, 32 or 40 people per 3 x 3 zone; a lone house (up to 8 people) can precede it. Growth is tried about 1 tick in 8.
- **Commercial (zoning)** zones hold 1 to 5; **industrial** zones 1 to 4.
- **Growth rule (population needs)**: a zone grows when its score is above -350 and the score minus 26380 beats a random signed 16-bit number; it shrinks when the score is below 350 and score plus 26380 is below that random number.
- **Needs (population needs)**: an unpowered zone is forced to a score of -500 so it cannot grow and tends to shrink. Pollution above 128 stops homes moving in. Land value minus pollution decides the building quality (four levels).
- **Hospitals and churches (new mechanic)**: a residential zone with no people may roll 1 in 4 to cause a hospital to be built; needs are counted citywide; extra ones are removed 1 in 20.
- **Demand valves (supply and demand)** (bars): residential, commercial, industrial demand each capped at ratio 2; labour base 1.3; birth rate 0.02; internal market divisor 3.7; external market by difficulty 1.2, 1.1, 0.98.

### Power
- **Plants (new mechanic)**: a coal plant powers 700 tiles; a nuclear plant powers 2000 tiles (counted in tiles; later versions quote megawatts, memory).
- **Spread (new mechanic)**: power flows along line and conductive tiles from a plant; each powered zone tile uses 1 unit; if used units pass capacity, a "not enough power" message shows and the rest go dark.

### Traffic
- **Drives (traffic)**: each zone checks if it can reach a destination of the other two kinds by road: it looks at 12 tiles around its edge for a road, then a short random walk of at most a fixed number of steps (up to 4 directions each step, dead ends back up).
- **Density (traffic)**: +50 per road tile used, capped at 240, decays; heavy traffic raises pollution (75) and pushes zones to leave (a -1 result forces emigration).
- **Road upkeep** is part of the budget.

### Land value, pollution, crime (scan maps, 2 x 2 tile cells)
- **Land value (new mechanic)**: only cells with roads count; base 34 minus half the distance to the centre, times 4; add terrain, subtract pollution, subtract 20 if crime rate is above 190; clamp 1 to 250.
- **Pollution per tile (new mechanic)**: industry 50, power plants 100, heavy traffic 75, light traffic 50, fire 90, radiation 255; sum capped 255.
- **Crime (new mechanic)**: 128 minus land value, plus population density, at most 300, minus police coverage, clamped 0 to 250.
- **Police and fire coverage (new mechanic)**: station maps smoothed 3 times so effect fades with distance.

### Money and time
- **Clock (time speed)**: a cycle has 16 phases; one city time unit is one week; 4 per month, 48 per year. Tax and evaluation happen once a year. Speeds: pause, slow, fast, very fast.
- **Taxes (income and expenses)**: tax collected = population x average land value / 120 x tax rate x a difficulty multiplier (1.4, 1.2, 0.8 for the three levels); a lookup of 21 values from +200 down to -600 changes growth by the rate.
- **Budget**: each year you set funding for roads, fire and police. When money is short roads are paid first, then fire, then police; funding at 100 percent starts. Road funding multipliers by difficulty 0.7, 0.9, 1.2.
- **Starting money**: 20,000 / 10,000 / 5,000 by difficulty (a strategy guide, via search summary; one review and a C64 page give other sums, so versions differ). Scenarios run on the easy setting.
- **Default tax rate (budget)** 7 percent, maximum 20 (memory).

### Disasters
- **Random chance per tick (random events)**: 1 in 480 (easy), 1 in 240 (medium), 1 in 60 (hard). The type: fire 2 of 9, flood 2 of 9, nothing 1 of 9, tornado 1 of 9, earthquake 1 of 9, monster 2 of 9 only when average pollution is above 60.
- **Fire (random events)**: spreads between tiles; fire stations suppress it.
- **Flood (random events)**: starts beside a river, lasts 30 ticks, spreads to each neighbour with chance 1 in 8, afterwards 1 in 16 tiles revert to bare ground.
- **Earthquake (random events)**: 300 to 999 strikes; hit tiles become rubble 3 of 4 or fire 1 of 4.
- **Tornado (random events)**: roams randomly 2 to 3 px a cycle, lifespan 200 cycles, 1 in 500 per cycle it ends, wrecks tiles and kills aircraft, ships, trains within 30 px.
- **Monster (random events)**: spawns on a river, lifespan 1000 cycles, 2 px per cycle, wrecks tiles it steps on, kills vehicles within 30 px, heads back to its origin to leave.
- **Meltdown (random events)**: nuclear plant odds per tick 1 in 30000 / 20000 / 10000 by level (easy to hard), 200 radiation tiles.
- **Disaster switch (settings menu)**: on/off in the menu; each can be called by the player.

### Moving things (sprites)
- **Helicopter (helicopters)** (traffic report; chases monster, then tornado), **train** (spawns 1 in 25 when population above 20 and rail exists; 4 px per cycle), **ship** (2 px per cycle on channels; horn 1 in 4; runs over banks), **airplane** (up to 8 px per cycle), **bus** (speed 8, 4, 1 px by traffic), **explosion** (starts fires at 5 offsets).
- Crash distance 30 px between vehicles; a crash or a monster causes explosions and fires.

### Score and goals
- **City class (new mechanic)**: village up to 2000 people, town above 2000, city above 10,000, capital above 50,000, metropolis above 100,000, megalopolis above 500,000.
- **Population number (new mechanic)**: (residential + 8 x (commercial + industrial)) x 20.
- **Score** 0 to 1000 starting at 500: from average of seven problems (crime, pollution, housing cost, taxes, traffic, unemployment, fire), each up to 255; penalties for growth caps and unpowered zones; moves halfway to the new number each year.
- **Approval (new mechanic)**: 100 random polls, each "yes" with chance cityScore in 1000; shown as a percentage.
- **Problem poll (new mechanic)**: top three complaints voted by severity.
- **Reward buildings**: the later console version gave mayor's house, casino, park, and so on at set populations (Wikipedia).

### Saving and UI
- **Save and load** a city file; **scenarios** loaded from a list; **newspaper-style messages** at the bottom; **graphs** with 120 months and 10 years history; **sounds** for disasters, build, horns.

## 3. Themes and features

- **Free play** on an empty plot: no goal, no end.
- **Scenario play**: eight timed challenges, each a starting city with a trouble and a target.
- **Terrain**: land, river, forest, bare dirt.
- **Industry versus living**: smoke and noise next to homes lowers value.
- **Public works**: roads, rail, power, services, sports, ports.
- **Tone**: playful, a little satirical; newspaper headlines.
- **Difficulty**: three levels changing money and disaster chance.
- **Disasters** can be turned on or off.

## 4. Level layout and count

- **Map**: 120 x 100 tiles, one map per game; terrain is random with a river, some trees; a new map can be generated by seed.
- **Free play**: 1 map, any number of cities; no gates; run length unlimited (typical hour sessions).
- **Scenarios**: 8 in the original (version for home computers), each a pre-built city plus one trouble; time limits of 5, 10 or 30 city years (240, 480, 1440 time units); the disaster fires after a wait (the original delays 2, 10, 40, 20, 3, 5, 5, 96 time units); targets are about population, not blowing up, or recovering (exact targets memory).
- **Scenario kinds (our words)**: a sleepy small town needing growth, a quake city, a bombed port that rebuilds, a river-flood city, a nuclear accident, a monster landing, a decaying city, a traffic jam city. A new scenario set of our own would copy only these *kinds* and counts, never the original city layouts.
- **Progression**: free play unlocks reward buildings as population classes pass; the first game on home computers has no unlocks beyond the class label.
- **Pacing**: start with a power plant, a few roads and zones; the first year is the money squeeze; 2,000 people is a town in about 10 game years for a careful player (memory).

**Units in play order** (the original's own units; sources in section 10). Free play has one map and no levels, so the rows are its growth stages (city classes) in order, then the scenarios as separate units:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Village: first plot beside a river (town edge, farm land) | a power plant, a few roads, 10-20 zones; up to 2,000 people | about 20-30 minutes (memory) | zoning, roads, power lines, demand bars, the first-year money squeeze |
| 2 | Town (2,000+) | 30-60 zones | about 30 minutes (memory) | police and fire stations, crime and pollution maps, the yearly budget |
| 3 | City (10,000+) | a quarter of the map | about 1 hour (memory) | rail, traffic jams, land value; disasters start to matter |
| 4 | Capital (50,000+) | half the map | 1-2 hours (memory) | stadium, seaport, airport; moving vehicles on rail, water and air |
| 5 | Metropolis and megalopolis (100,000+ / 500,000+) | the whole map, high density | 2-5 hours and on (memory) | nuclear power and meltdown risk, the full evaluation score |
| 6 | Scenarios, 8 (a pre-built city with one trouble each) | the whole map | 10-30 minutes each (memory) | a time limit of 5, 10 or 30 city years and a target |

**Unit 1 for our build**: free play on an empty plot beside a river (town edge, farm land), up to village class: about 20-30 minutes.

## 5. Everything with AI

There are no characters or opponents. The "AI" is the set of moving sprites, disaster agents and the unseen zone dwellers. Health class does not apply; sprites are destroyed by crash or by leaving the map.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Monster (giant reptile) | Spawns on a river (up to 300 tries, fallback middle); 2 px a cycle, lifespan 1000 cycles; wrecks tile under its feet; kills vehicles within 30 px; goes back to origin to vanish; spawns 2 of 9 disasters if pollution above 60; helicopters chase it. | **Mudback** [`sand_worm`]: huge ringed worm that bursts from the river (flagged in section 10: signature disaster). |
| E2 | Tornado | Random walk 2 to 3 px; lifespan 200 cycles, ends 1 in 500 per cycle; wrecks tiles; kills vehicles within 30 px. | **Dust spinner** (new model): tall funnel of grey grit with a flat base. |
| E3 | Helicopter | 32 px sprite; moves 3 to 5 px per cycle, retargets every 4; chases monster, then tornado, else home; lives 1500 cycles; lands within 30 px of home; reports traffic when density above 170 (1 in 8). | **Survey saucer** [`tiny_ufo`]: small flying saucer. |
| E4 | Train | Spawns 1 in 25 if population above 20 and track exists; 4 px a cycle along rail; one at a time; dies off track. | **Ore cart train** [`mine_cart_rail`]: line of mine carts on rail. |
| E5 | Ship | Spawns on channel edges (1 in 4); 2 px a cycle; turns every 9 cycles; horn 1 in 4; wrecks banks; ends off the map. | **Channel gator** [`sewer_gator`]: long armoured reptile swimming along the channel. |
| E6 | Airplane | 8 px a cycle; retargets within 50 px of goal, goal within 200 px of spawn; leaves off map; crash within 30 px. | **Soarer** [`bird`, scaled big]: huge gliding bird. |
| E7 | Bus | Speed 8, 4 or 1 px by traffic density; bulldozes blockage at speed 8; spawns 1 in 25 one at a time; crash within 30 px. | **Wagon** [`hay_wagon`]: long four-wheeled flat wagon. |
| E8 | Explosion | 12 cycles, frame advance every 2; starts fires at 5 offsets. | **Spark burst**: same effect with our puff (`_puff`). |
| E9 | Residential growers (unseen people) | Grow 1 tick in 8; need power, jobs, low pollution; leave if traffic fails. | **Home dwellers**: same rules, housing models `house_small`, `cottage_round`. |
| E10 | Commercial growers | Max 5 per zone; grow if pop below land value / 32. | **Trade dwellers**: shop models (`shop_front`, `market_stall`). |
| E11 | Industrial growers | Max 4; smoke when powered; pollute 50. | **Work dwellers**: `silo`, `blacksmith_forge`. |
| E12 | Fire (spreading) | Spreads tile to tile; suppressed by fire station coverage; 1 tile for random, 40 attempts for user fire. | **Spread flame**: use ground-flame glow boxes. |
| E13 | Flood | Starts beside river, 30 ticks, 1 in 8 spread per neighbour, 1 in 16 revert. | **Water rise**: rule on our flowing water cells. |
| E14 | Police and fire services | Coverage smoothed 3 times from stations; reduces crime/fires. | **Watch house** and **bucket house**: our `torch_wall` and `well` props mark them. |

## 6. Goals and achievements

- **Goal**: grow the city through the classes while keeping money and approval up.
- **Free play**: no end; success = growth and a positive balance. **Fail**: money below zero sustained (the game prints a warning, no formal end).
- **Win**: in a scenario, meet the stated target before the time limit; free play has none.
- **Lose**: in a scenario, time runs out or the city is wrecked.

**Unit 1 must-complete** (each one a check can tell is done):
- Place a power plant and connect at least one zone by power line (zone shows powered).
- Lay roads linking homes to shops and workplaces (each zone kind has at least one).
- End the first city year with money above zero.
- Reach 2,000 people (town class).

Achievement kinds (our words):
1. Reach town class.
2. Reach city class.
3. Reach capital class.
4. Reach metropolis.
5. Reach a megalopolis.
6. First power plant lit.
7. Run a year with a positive balance.
8. Hold approval above 75 percent.
9. Keep crime below a low mark for five years.
10. Survive a monster attack with less than half of the city damaged.
11. Put out a spreading fire quickly.
12. Rebuild after an earthquake within two years.
13. Reach 10,000 residents with taxes at the default rate.
14. Run on one kind of power only.
15. Build a stadium and fill it.
16. A rail line carrying a train that is never crashed.
17. Have no traffic jam above heavy level for ten years.
18. Complete a scenario on hard.
19. Complete a scenario with money left over.
20. Zero unemployment year.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title and the maker's name | Our game name from the prompt (record) |
| Scenario cities and their stories (real-world places and events) | Our own invented towns and troubles (record `scenarios`) |
| The giant monster look and gimmick, and the name | **Mudback** as in section 5, own name |
| The tool palette icons and menu look | Our own pictures on the 2D layer |
| Newspaper headlines, advisor text | Our own message strings |
| Reward buildings list (later versions) | Our own five rewards |
| Music and sounds | `assets/sounds` ids |
| City class names (village, town, city, capital, metropolis, megalopolis) | Our own: hamlet, borough, city, hub, sprawl, giant |

Not-allowed list for a building agent: no original scenario city names or layouts, no copy of the monster's look, no original headlines, no copy of tool icons.

## 8. Match against what we already have

Base it would run on: **neither base fits**. The block sandbox has the closest placing and saving, but everything is first person real time with no money, zones, simulation graphs or cursor map. The project table says cursor-only play exists only in sandbox inventory screens. So almost everything is new.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Top-down map view with scroll | `cam.offset` straight above (no record uses it) | 15 | Cursor panning, zoom |
| M2 Cursor tool placement | level editor block mode (place, fill box) | 25 | Same tools as a game UI |
| M3 120 x 100 map | voxel chunks 16 x 16 x 48 | 30 | Fixed area, flat |
| M4 Terrain: river, trees | water rills, trees, biomes | 35 | Generate a river and trees |
| M5 Bulldozer | block removal (first person) | 30 | Drag tool |
| M6 Roads | none | 10 | Place road tiles with texture `asphalt` |
| M7 Rails | none | 5 | Rail tiles, `mine_cart_rail` model |
| M8 Power lines | none (no circuits) | 5 | Wire tiles |
| M9 Plants (coal 700, nuclear 2000) | `furnace_stone` prop | 5 | Capacity counter |
| M10 R/C/I zones 3 x 3 and growth | none | 5 | New zone simulator |
| M11 Demand valves | none | 0 | Demand maths |
| M12 Traffic | none | 0 | Road walk |
| M13 Land value | none | 0 | Scan map |
| M14 Pollution | none | 0 | Scan map |
| M15 Crime and police | none | 0 | Scan map |
| M16 Fire and fire stations | no fire | 5 | Fire spread rule |
| M17 Taxes and budget | none (no money) | 0 | Money system |
| M18 Disasters (flood, quake, tornado, meltdown) | `area` attack with `breaks_blocks` | 15 | Each as a rule |
| M19 Scenarios with time limits | `next` chain, level clear | 10 | Scenario records |
| M20 City class by population | achievements by counters | 15 | Counter thresholds |
| M21 Evaluation score and polls | none | 5 | Formula |
| M22 Time, speed and pause | sandbox day clock, pause menu | 25 | Calendar and speeds |
| M23 Query tool | `looked_at` (creatures) | 10 | Tile readout |
| M24 Graphs | none | 0 | 2D drawing exists for bars |
| M25 Save and load city | sandbox save (one slot) | 45 | Same JSON pattern |
| M26 Difficulty levels | records and `tune.json` | 35 | Money and chance values |
| M27 Messages | short HUD messages | 30 | Newspaper strip |
| M28 Overview map | none | 0 | Draw the map |
| M29 Money counter | none | 0 | HUD text |
| M30 Calendar (month, year) | none | 0 | Counter |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Monster | `sand_worm` model; boomer area attack, `breaks_blocks` | 35 | Walks by river, wrecks tiles |
| E2 Tornado | none | 10 | New agent and model |
| E3 Helicopter | `tiny_ufo` model; flyer code only for dragon | 15 | Chases monster |
| E4 Train | `mine_cart_rail` model, no vehicle | 5 | Moves on rail |
| E5 Ship | `sewer_gator` model; no swimming | 5 | Channel path |
| E6 Airplane | `bird` model | 10 | Flyer path |
| E7 Bus | `hay_wagon` model | 5 | Road path |
| E8 Explosion | `Mobs::_puff` | 55 | Add fire start |
| E9 Residential growers | none | 0 | Zone simulator |
| E10 Commercial growers | none | 0 | Zone simulator |
| E11 Industrial growers | none | 0 | Zone simulator |
| E12 Fire spread | flame glow boxes | 10 | Tile rule |
| E13 Flood | spring and rills (levels 3) | 20 | Flood rule |
| E14 Service coverage | none | 0 | Smoothed map |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 One 120 x 100 map | endless smooth world or block world | 30 | Fixed bounds |
| F2 Eight scenarios | fixed level records | 15 | Scenario data |
| F3 Free play with no goal | walking sim has no goal | 40 | Mode flag |
| F4 Town look (houses, shops, silos, lights, bridges) | models `house_small`, `apartment_block`, `skyscraper_segment`, `shop_front`, `silo`, `street_lamp`, `bridge_segment` | 75 | Use as tile-sized buildings; textures asphalt, concrete, brick |
| F5 Terrain look | grass, sand, water textures, trees | 70 | As is |
| F6 Sounds | ambience and `game_over`, `explosion`, `level_clear` | 55 | Add horn |
| F7 Menu and pause | main menu, pause menu | 55 | Add tool palette |
| F8 Day length | day cycle | 30 | Calendar |
| F9 Reward buildings | none | 20 | Unlock list |
| F10 Growth stages 1-5 by class and the scenario unit | achievement counters | 15 | Class thresholds as data; scenarios as records (with F2) |

Counts: 30 mechanics + 14 AI + 10 features = 54 rows. At 80 or more: 0 of 54 (0%).

## 9. To build (everything under 80)

### Code
1. **Tile city simulator**: zones 3 x 3, growth rule, demand valves, power, traffic walk, scan maps (land value, pollution, crime, coverage), yearly tax and score (lifts M10 to M17, M20, M21, E9 to E11, E14).
2. **Cursor top-down UI**: pan, zoom, tool palette, drag-place, query, overview map, graphs (M1, M2, M5, M23, M24, M28, M29, M30).
3. **Road, rail, wire and bridge tiles** with models (M6 to M9).
4. **Money and budget system** (M17, M26).
5. **Moving sprites on roads, rails and water** (E3 to E7).
6. **Disaster agents and rules**: fire, flood, quake, tornado, monster, meltdown (M18, E1, E2, E12, E13).
7. **Scenario records and time limits** (M19, F2).
8. **Calendar and speeds** (M22, M30, F8).
9. **Reward and class unlock list** (M20, F9).

### Model / art
- New models: **Dust spinner** (grit funnel), a flat road tile set, power line pole, coal and reactor plant (reuse `reactor_core`, `furnace_stone`).
- picture wanted: an overhead view of one 120 x 100 map with a river (for the generator).
- picture wanted: the tool palette and bars in our 2D style.

## 10. Not verified

- Looked up: Wikipedia (release 1989, zones, disasters, eight scenarios in the home-computer version, class names at 100,000 and 500,000), the public source of the open-sourced engine (tool costs and sizes; zone rules; power 700 and 2000; traffic rule; scans; evaluation; sprite numbers; disaster chances; scenario waits 2, 10, 40, 20, 3, 5, 5, 96 and score waits; difficulty multipliers).
- Still from memory: map 120 x 100 (only seen in a comment), default and maximum tax, bridge costs, the scenario win targets, terrain tool names, time to reach town class, reward building list.
- Read in our project: only `WHAT_WE_HAVE.md`.
- Unsure: values are from the open-sourced "Micropolis" code, which is a revised build; the 1989 release may differ in small numbers.
- 30 Nov 2026 deepen pass: web-search summaries (a strategy guide, MobyGames, the C64 wiki, Wikipedia) for starting money 20,000 / 10,000 / 5,000 (sources differ; now marked looked up with that note) and scenarios set to easy. Not found: the default tax rate, per-scenario targets. New (memory): every minute figure in the section 4 unit table and the zone counts per class.
- Owner decision: the monster's behaviour is itself the trademark; kept as a river worm with a new name.
