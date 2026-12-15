# Breakdown: Shapez (2020, single player; the first game, shapez.io, standalone 26-level mode; its later puzzle DLC and mods left out)

Facts came from the game's open source on GitHub (config, level, upgrade, hub, map-chunk and colour code files, read as raw text) and the repository page. Shapez 2 (trains, fluids, multi-layer factories) is a different game and is not covered.
Our side comes from `library/titles/WHAT_WE_HAVE.md`. Lines are my own wording.

## 1. Core idea

A calm, top-down, endless-map factory builder. The map shows patches of raw shapes and colours. You place extractors on patches, run belts, and chain machines that cut, turn, stack, paint and mix pieces into ever more complex shapes. A central hub asks for a named shape in a set amount; delivering it levels you up, unlocks a new machine, and asks for a harder shape. Between levels you spend more of the same shapes on upgrades that make belts, extractors, processors and painters faster. After the story levels the goal becomes an endless, ever-higher demand. There is no enemy, no health and no time limit. Cannot be removed: the shape-and-colour system, belts moving items, machines placed on a grid, the hub goal that unlocks the next machine, and upgrades paid in shapes.

## 2. Mechanics

Numbers are from the source files read (section 10).

### View and controls
| # | Mechanic | How it works |
|---|---|---|
| 1 | Top-down camera | Straight-down view; pan with keys or mouse drag, zoom with the wheel; the world has no height. |
| 2 | Grid of tiles | Everything snaps to a grid of 32-pixel tiles; the map is built from 16 x 16 tile chunks that appear as you pan. |
| 3 | Endless map | Chunks generate without limit in every direction from a map seed; no edge. |
| 4 | Building bar and hotkeys | A bottom bar with one slot per building; number keys pick one; Q cancels; R rotates the building to place. |
| 5 | Drag placement | Hold and drag to lay a line of belts or a row of the same building; the belt bends follow the drag. |
| 6 | Delete and select | Right-drag clears; a selection box lets you copy, cut or delete many at once. |
| 7 | Blueprints | Unlocked at level 12: copy a selection as a blueprint and paste it for a cost paid in shapes; tools for cut/paste before that exist as selection (memory on cost formula). |
| 8 | Overview zoom | Zoomed far out, building art is replaced by flat coloured blocks and resource patches show as icons (memory). |

### Shapes and colours
| # | Mechanic | How it works |
|---|---|---|
| 9 | Shape code | A shape is up to 4 stacked layers; each layer has four quarters; each quarter is empty or one of four kinds (square, circle, star, windmill) with one of eight colours (red, green, blue, yellow, purple, cyan, white, uncolored); written as a short text code. |
| 10 | Layers | Layers stack from bottom; shapes may have up to 4 layers; the freeplay layer count rises with level (level/25 clamped 2 to 4). |
| 11 | Colour mixing | Three primaries: red, green, blue. Red + green = yellow; red + blue = purple; green + blue = cyan; all three = white; mixing with uncolored returns the other colour; a colour mixed with itself stays. |
| 12 | Gravity of quarters | When stacking, a quarter falls onto the layer below only where that quarter is free (memory on full rule); if it would not fit it is dropped. |

### Extraction and logistics
| # | Mechanic | How it works |
|---|---|---|
| 13 | Extractor on a patch | Placed on a patch tile; outputs 0.4 items per second at the start (belt speed 2 per second divided by 5); a chainable version arrives at level 11. |
| 14 | Resource patches | Start patches near the origin: red colour, a square, a circle, a green colour, and a star one chunk away; random patches follow with size 2 to 5 (grows with distance). |
| 15 | Patch rules by distance | Blue colour from 3 chunks out; stars and windmills only from 7 chunks; patches mix more quarter kinds past 10 and 15 chunks away; so far map = more complex raw shapes. |
| 16 | Belts | Carry items in one direction at 2 items per second at the start; belts bend, join and branch. |
| 17 | Underground belts | A pair of in/out pieces that cross anything between; range 5 tiles, upgraded range 9 (level 13 reward). |
| 18 | Balancer / splitter / merger | Split one belt into two or merge two into one; the balancer works at twice the belt rate. |
| 19 | Throughput limit | A belt that is too slow backs up; a full belt stops; no item is lost, items queue. |
| 20 | Hub inputs | The hub is a 4 x 4 block with 16 inputs, 4 per side; shapes go in from any belt that touches it. |
| 21 | Storage | A 2 x 2 container that holds up to 5000 items and passes the overflow on (level 15 reward). |
| 22 | Trash | A 1 x 1 sink that deletes anything entering; used to clear a jammed belt. |

### Machines
| # | Mechanic | How it works |
|---|---|---|
| 23 | Cutter | Splits a shape vertically into a left and a right half on two outputs; 0.5 items per second at the start (speed fraction 1/4); the quad cutter (level 16) splits into four quarters. |
| 24 | Rotater | Turns the whole shape 90 degrees clockwise; 2 per second; counter-clockwise version at level 7, 180 degrees at level 18. |
| 25 | Stacker | Puts one shape on top of another to make a multi-layer shape; 0.25 per second at the start (1/8). |
| 26 | Painter | Takes a shape plus a colour from a side belt and colours it; 0.33 per second (1/6); double painter paints two shapes at once (1/8, level 17); the quad painter paints each quarter with its own colour (1/2, via wires). |
| 27 | Mixer | Takes two colours and outputs the mix; 0.4 per second (1/5). |
| 28 | Speed upgrades | Four categories: belt, extractor, processors (cutter, rotater, stacker), painting (painter, mixer); each has tiers 1 to 7 with an improvement of 0.5, 0.5, 1, 1, 2, 1, 1 added to the speed multiplier; a tier is paid by delivering a named shape and amount (tier 1 costs 30 to 600; later tiers up to 50,000). |
| 29 | Endless upgrade tiers | Past tier 7 up to 999 more tiers exist (only when the extended mode is on); each adds a small improvement (0.1 at first falling to 0.0125). |

### Wires and logic (levels 20 to 25)
| # | Mechanic | How it works |
|---|---|---|
| 30 | Wire layer | A second view layer where wires carry signals at 6 items per second between buildings; separate from the belt layer; wire tunnels cross. |
| 31 | Levers and constant signals | Levers switch a signal on or off; a constant-signal block outputs a chosen value (a colour, a shape, or a number). |
| 32 | Logic gates | NOT, AND, OR, XOR gates over booleans and shapes (memory on the exact list). |
| 33 | Filter | Sends belt items one way if they match a signal and another way if they do not (level 21). |
| 34 | Display | Shows the signal's shape or colour on the map (level 23). |
| 35 | Reader | Reads the item passing on a belt and outputs it and the rate as signals (level 14 reward). |
| 36 | Analyzer, comparator, transistor | Read a shape's parts, compare two values, and pass a signal if a gate is open; part of the logic set (memory on exact level). |
| 37 | Virtual processor | A building that does cut, rotate, unstack, stack and paint in software on shapes passed as signals (level 25). |

### Goals, levels, saving
| # | Mechanic | How it works |
|---|---|---|
| 38 | Hub goal and levels | The hub asks for a shape and amount; 26 story levels; each pays a building or feature; deliveries count only if the shape code matches. |
| 39 | Freeplay after level 26 | Required amount = min(200, floor(4 + (level - 27) x 0.25)) per goal; no reward; random shapes with 2 to 4 layers, uncolored shapes only past level 35, a missing quarter only past level 75 (5% chance). |
| 40 | Statistics and throughput | A statistics panel shows shapes per minute and goal progress; the level 14 goal asks for a rate (8 per second) rather than a count. |
| 41 | Saving | Autosave and manual save slots (memory). |
| 42 | Mods | The source supports mods (memory on the shipped version). |
| 43 | Achievements | A Steam list of build goals (shape milestones, throughput, no-cutter levels etc., memory). |
| 44 | Tutorial hints | Short pop-up hints at the first levels (memory). |

## 3. Themes and features

- **Look and tone:** clean, flat, geometric; light grey background; coloured quarters; relaxing; steady music and soft machine sounds.
- **No story, no characters, no enemies.**
- **Modes in this game:** normal mode (26 levels, then endless freeplay), plus a puzzle-making mode as paid add-on (left out here).
- **Map:** one endless map from a seed; rerolled from a menu (memory).
- **Settings:** theme, scroll speed, auto-save, language (memory).
- **Extras:** a per-shape tool to see which quarters make up a code (memory); keybind rebinding.

## 4. Level layout and count

**Count:** 26 story levels (read from the source), then unlimited freeplay goals. One map, no separate levels or arenas.

**Pacing rules (style, not a copy):**
1. Each level asks for one shape and an amount; the first needs only 30 items. Early levels need basic shapes, then cut shapes, then stacked, then painted, then multi-layer painted.
2. Each level pays a machine or feature, always the next thing the next goal needs (cutter and trash first, balancer third, rotater fourth, underground belt fifth, painter sixth, and so on).
3. Amounts rise: 30, 40, 70, 70, 170, 270, 300, 480, 600, 800, 1000, 1000, 3800, then bigger up to 50,000.
4. Level 14 is a throughput check (items per second rather than a total).
5. Levels 20 to 25 each unlock one wire-layer building; level 26 unlocks freeplay.
6. Far resources unlock through map distance, not gates: you reach blue and special shapes by building out.
7. Upgrades are an extra goal track in parallel (4 categories x 7 tiers).

**Run length:** an ordinary first run is about 10 to 20 hours for the 26 levels (memory); then endless.

**Scaled for our TV game (suggestion):** a 64 x 64 tile map with 6 patches, 8 levels, a hub, 6 machines, 2 shape kinds, 3 colours, no wires. It must use a cursor and click placement, a base we lack.

## 5. Everything with AI

There are no creatures, no enemies, no allies and no other players. The "actors" are machines and the hub. They are listed so a builder covers every behaviour pattern. No AI opponent. Machines are shown with our replacement visuals; they do not resemble the original's flat colour-coded buildings.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Extractor | Outputs 0.4 shapes/s from the patch under it; stops when its output belt is full | new model: small drill rig (`ore_rock` colour base) |
| E2 | Belt and underground belt | Moves items 2/s; underground hops 5 tiles (9 at tier 2) | `mine_cart_rail` tile |
| E3 | Balancer/splitter/merger | Two-way split or merge, rate 2x belt | new model: fork rail block |
| E4 | Cutter and quad cutter | Takes one shape; outputs halves or quarters; 0.5/s | new model: saw-table (`crafting_bench` retinted) |
| E5 | Rotater (three kinds) | Takes one shape; outputs it turned; 2/s | new model: turntable pad |
| E6 | Stacker | Takes two inputs, outputs the stack; 0.25/s | new model: press (`anvil`-shaped) |
| E7 | Painter, double, quad | Takes a shape and a colour; outputs painted shape; 0.33/s, double 0.25/s, quad 1/s | new model: sprayer cabinet |
| E8 | Mixer | Two colours in, mix out; 0.4/s | new model: mixing vat |
| E9 | Storage | Holds up to 5000, outputs the oldest first | `crate_stack` |
| E10 | Trash | Deletes what enters | `trash_bin` |
| E11 | Hub | Accepts the goal shape only; counts toward the goal; unlocks a reward when the amount is met | `reactor_core` |
| E12 | Wire-layer gates, filter, display, reader, analyzer, comparator, transistor, virtual processor | Read and output signals; the filter splits belts by match | new models: control boxes (`computer_console`) |
| E13 | Patches | Passive resource tiles, never depleted | `crystal` cluster and `ore_rock` |
| E14 | Other players or AI | None | none needed |

## 6. Goals and achievements

**Win:** deliver all 26 level goals and reach freeplay; the game never ends after that. **Lose:** none.

Achievement kinds in our words:
1. Deliver the first shape.
2. Reach level 10.
3. Reach level 26.
4. Fill each upgrade category to tier 5.
5. Complete tier 7 of one category.
6. Make a three-layer shape.
7. Make a four-layer shape.
8. Hit a throughput target for belts.
9. Paint with every colour.
10. Mix white.
11. Build a long underground belt.
12. Place a blueprint of at least 100 buildings.
13. Store 5000 items in one storage.
14. Use the wire layer.
15. Finish a level without a certain machine.
16. Run the factory for a long total time.
17. Deliver a very large total of shapes.
18. Reach freeplay level 50.
19. Reach a shape needing only one stacker.
20. Rebuild a goal shape from scratch within a time.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The game's name and "shapez" wording | Our title in the record |
| The four shape kinds and their look, and the exact shape-code letters | Our own four marks (e.g. disc, gem, bolt, ring) with our own codes |
| The eight colours and their names | Our palette, same mix maths with other names |
| The art style (flat grey ground, coloured outlines) | Our PS1 look |
| The building designs and names, the exact level-goal shape list, the reward order | Our own machine list and our own goal list of the same kinds |
| The hub design | `reactor_core` as our hub |
| The upgrade shape requirements | Our own list of kinds |
| The music and sounds | Our sounds |

Not-allowed list for a building agent: no copy of the level shape list or reward order; no original shape codes; do not reuse the original names for machines or colours; do not copy the building icons or hub art.

## 8. Match against what we already have

Base: **walking sim** is the only base with a world a camera can show from above, but it has no cursor play and no tile placement. The block sandbox has screens with a cursor, but it is first person only. Scores are therefore low.

### Mechanics
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Top-down camera | `cam.offset` straight above (no record uses it) | 45 | Data, plus mouse pan and zoom, which do not exist |
| M2 Tile grid | Block sandbox 1 m grid; editor snaps 0.25 m | 25 | New grid placement |
| M3 Endless map | Endless chunk world in walking sim | 55 | Chunk gen exists, patches new |
| M4 Building bar | Sandbox 9-slot hotbar | 25 | New bar |
| M5 Drag placement | Editor box fill | 20 | New |
| M6 Delete and select | Block editor box fill and undo | 30 | Extend |
| M7 Blueprints | None | 5 | New |
| M8 Overview zoom | None | 0 | New |
| M9 Shape code | None | 0 | New data type |
| M10 Layers | None | 0 | New |
| M11 Colour mixing | None | 5 | Simple function |
| M12 Quarter gravity | None | 0 | New |
| M13 Extractor | Block mining only | 10 | New |
| M14 Resource patches | Ores in depth bands | 20 | New |
| M15 Patch rules by distance | Biome rules in worldgen | 30 | Adapt |
| M16 Belts | None; no moving platforms | 5 | New |
| M17 Underground belts | None | 0 | New |
| M18 Balancers | None | 0 | New |
| M19 Throughput limit | None | 0 | New |
| M20 Hub inputs | None | 0 | New |
| M21 Storage | Chest 27 slots | 25 | Adapt |
| M22 Trash | None | 5 | New |
| M23 Cutter | None | 0 | New |
| M24 Rotater | None | 0 | New |
| M25 Stacker | None | 0 | New |
| M26 Painter | None | 0 | New |
| M27 Mixer | None | 0 | New |
| M28 Speed upgrades | `tune.json` records | 15 | New upgrade screens |
| M29 Endless tiers | None | 0 | New |
| M30 Wire layer | None | 0 | New |
| M31 Levers and constants | `lever` model, no circuits | 10 | New |
| M32 Logic gates | None; no circuits | 0 | New |
| M33 Filter | None | 0 | New |
| M34 Display | None | 0 | New |
| M35 Reader | None | 0 | New |
| M36 Analyzer etc. | None | 0 | New |
| M37 Virtual processor | None | 0 | New |
| M38 Hub goal and levels | Level chain `next`, goal clear | 40 | Loads next record; goals by item count new |
| M39 Freeplay goals | None | 5 | New |
| M40 Statistics | Stats kept only for kills | 10 | New |
| M41 Saving | Walking sim saves level only | 25 | New format |
| M42 Mods | None | 0 | Skip |
| M43 Achievements | `achievements.cpp` | 80 | Data plus counters |
| M44 Tutorial hints | One text label | 40 | Use label |

### AI things
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Extractor | None | 5 | New building and model |
| E2 Belts | `mine_cart_rail` model only | 5 | Model done, behaviour new |
| E3 Balancer | None | 0 | New |
| E4 Cutter | None | 0 | New |
| E5 Rotater | None | 0 | New |
| E6 Stacker | None | 0 | New |
| E7 Painter | None | 0 | New |
| E8 Mixer | None | 0 | New |
| E9 Storage | `crate_stack` model | 30 | Model done |
| E10 Trash | `trash_bin` model | 30 | Model done |
| E11 Hub | `reactor_core` model | 25 | Model done |
| E12 Wire machines | `computer_console` model | 10 | Model only |
| E13 Patches | `crystal`, `ore_rock` | 40 | Models done |
| E14 Other players | Not needed | 100 | Nothing |

### Features and layout
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 26 story levels | A record chain | 30 | Data and goals |
| F2 Pacing rules | Record `next` | 30 | Data |
| F3 Unlock-by-level | Gates in worldgen | 15 | New |
| F4 Parallel upgrade track | None | 5 | New |
| F5 Run length 10 h | Short games only | 10 | Scale down |
| F6 Cursor-only play | Sandbox screens only | 25 | New cursor mode |
| F7 Calm music | `music_walk` | 70 | Use |

**Counts:** mechanics 44 rows, AI 14, features 7; total 65. At 80 or more: M43, E14 = 2 of 65 (3%).

## 9. To build (everything under 80)

### Code
1. **Grid factory core**: tile placement, belts that move items, hub, goals (lifts M2, M4, M5, M16-M22, M38, E2, E3, E11).
2. **Shape data type** and the four processing machines: cut, rotate, stack, paint, plus mixer (M9-M12, M23-M27, E4-E8).
3. **Extractors and patches** (M13-M15, E1, E13).
4. **Cursor-driven top-down camera** (M1, M8, F6).
5. **Upgrades and levels** (M28, M29, M38, M39, F1-F4).
6. **Wire layer and logic** (M30-M37, E12), last and optional for a TV game.
7. **Blueprints and statistics** (M7, M40).
8. **Save format** (M41).

### Model / art
- Eight machine models listed in E1 to E12 as "new model".
- Four shape marks as flat pickups (new).
- picture wanted: a hand-drawn sheet of the four marks and their colour palette for the modeller.

## 10. Not verified

- Looked up on the project's open source (GitHub raw files): config (tile, chunk, belt, extractor, wire speeds, machine speed fractions), levels (26, amounts, rewards), upgrade tiers and improvements, hub size, storage size, map-chunk resource rules, colour mix table, building registry, freeplay formulas. Source says the repository is no longer actively maintained.
- Still from memory: blueprint cost, quarter fall rule, logic gate kinds and exact level for each wire building, autosave and slots, achievements, tutorial hints, map reroll, mods shipped, run length, overview zoom, the "uncolored" shape drawing rule.
- Our project: only WHAT_WE_HAVE was read.
- Flag for the owner: shape-and-colour maths is the game's trademark; replaced by other marks but keeping the same rules.
