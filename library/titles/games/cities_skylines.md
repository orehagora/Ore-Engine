# Breakdown: Cities: Skylines (2015, single player, base game only)

Facts came from Wikipedia (release, map size, zoning, traffic, expansions) and web-search summaries of a gameplay guide and Paradox posts (the game's own wiki and the main guide pages refused or failed to load). Expansion content (from 2015 onwards) is excluded except where noted. Our side comes from `library/titles/WHAT_WE_HAVE.md`.

## 1. Core idea

You are the planner of a growing town. You draw roads, paint zones (homes, shops, factories, offices), connect power, water and sewage, then add services (fire, police, health, schools, rubbish, parks) as the population grows. Tiny simulated citizens and vehicles drive, work, shop, get ill, grow old and die, and what they do shows you your mistakes (jams, fires, rubbish piles, empty shops). The loop is: spot a problem, change the layout, wait, watch the numbers move. Without the free-form road and zone drawing and the thousands of independently moving small agents, it is a different game.

## 2. Mechanics

**Camera and view**
- **Free camera**: from above, orbit/tilt/zoom with mouse and keys; no avatar. Can also follow a citizen or vehicle (memory).
- **Overlay views**: map layers for power, water, pollution, traffic, land value, happiness, etc. (memory for exact list).
- **Pause and speed**: pause and three speeds (memory).

**Building the city**
- **Roads**: drawn as straight or curved segments in several widths and kinds (small lane, two-lane, four-lane, avenue, one-way, highway); roads join into junctions; they cost money per segment and for upkeep. A road gives zoning on both sides up to 4 cells deep (gameplay guide); highways have no zoning space (same guide).
- **Zones**: residential, commercial, industrial, and later office; low and high density; painted onto cells next to roads. High-density residential unlocks at 7,500 population (guide, search summary).
- **Building growth**: zoned cells fill with buildings by themselves when demand exists. Residential buildings level 1 to 5 (guide), levelling depends on education access, land value and nearby services; level 4 needs a university nearby (guide).
- **Land value**: raised by parks, plazas, and policies; lowered by noise and pollution.
- **Demand meter**: three bars (residential, commercial, industrial) show what the city wants (memory).
- **Utilities**: electricity (power plants, lines), water pumps and pipes, sewage outlets and treatment; buildings without any of them are abandoned later (memory for exact timing).
- **Services**: fire, police, healthcare, deathcare, garbage, education (3 tiers: elementary, high school, university, per search summary), parks, public transport (buses and later more). Each building has a coverage radius and a budget.
- **Terrain tools**: raise/lower ground, shift roads over water with bridges and tunnels, reservoirs; unlimited-ish terrain editing was in the game but exact limits not confirmed (memory).
- **Districts**: paint an area and give it its own policies (e.g. no heavy traffic, taxes) (Wikipedia).
- **Taxes and budget**: per zone type tax slider; service budget sliders by day and night (memory); money ticks weekly (memory). Loans can be taken (memory).
- **Policies**: choice cards like free transport, smoke detector, high-tech housing, parks and recreation (guide), citywide or district.

**Simulation**
- **Citizens**: each lives in a home, may have a job, goes to school, shops, visits parks; ages through child, teen, young adult, adult, senior and dies (age groups: memory); education level decides job type.
- **Traffic**: each citizen picks the fastest route on the road graph, which counts speed, slope and bends; a set of 7 driving rules governs vehicles (Wikipedia). Jams slow services too (Wikipedia). Public transport lines can be drawn.
- **Fire**: buildings can catch fire; fire engines respond; fire spreads to neighbours (memory); coverage lowers risk.
- **Crime**: crime builds in unpoliced zones; police cars patrol; criminals can be taken to a jail.
- **Health and death**: sick citizens call an ambulance and go to a clinic; the dead are collected by hearse; if no deathcare, bodies pile up and anger people (memory).
- **Waste**: rubbish accumulates in buildings; trucks carry it to landfill or incinerator.
- **Happiness**: a city-wide face with causes (taxes, jobs, services, noise, pollution, land value).
- **Milestones**: 13 population milestones in the base game; each unlocks roads, services, policies, buildings; thresholds depend on how much buildable land the map has (search summary: segmentnext 13; Paradox post: thresholds vary).
- **Map**: the start plot is 2 x 2 km; up to 25 purchasable tiles in a 10 x 10 km area; a mod can reach the 81 tiles (Wikipedia, 324 km2 total). Tiles are bought with money once milestones allow (memory).
- **Natural disasters**: not in the base game (added later by an expansion on 29 Nov 2016, Wikipedia).

**Saving and UI**
- **Saves**: autosave and manual slots; maps and assets are shared by a workshop (Wikipedia: tens of thousands of assets in a month).
- **UI**: bottom toolbar of tool categories; top bar with money, population, date; info windows for each building and citizen (memory).
- **Map editor and asset editor** (memory).

## 3. Themes and features

- **Modern temperate city**: houses, shops, industry, farmland, forest, ore, oil (resource zones) (memory).
- **Terrain variety**: map themes: temperate, boreal, tropical (memory, base game had only the first at launch).
- **Tone**: calm, builder-friendly, no fail screen (the only loss is bankruptcy and dead zones).
- **Sandbox**: free play; an "unlimited money" mod exists (Wikipedia mentions).
- **Time scale**: days pass in about 6 seconds at normal speed (memory).
- **Mod support**: by workshop (Wikipedia).
- **Realistic size goal**: one million residents possible (Wikipedia).

## 4. Level layout and count

- **Maps**: 8 or 9 premade maps at launch (memory), each with a river or coast, a highway entry, and starting resources; plus map-editor maps.
- **Playable area**: 25 tiles of 2 x 2 km in a 5 x 5 grid; start with 1 tile; next 8 purchasable around it (Wikipedia: 9 tiles at once purchasable) -> 25 total in base game.
- **Progression**: 13 milestones (search summary) with growing population; typical order: roads and power -> zones and water -> services -> education and taxes -> public transport -> districts -> policies -> airports and later services (not in base).
- **Pacing**: first 1,000 people in under an hour; 10,000 in several hours; 100,000 in 10-30 hours (memory).
- **Gates**: each milestone costs no money; it is only a population goal; a few tools unlock by population (7,500 high density, from guide).
- **Run length**: open-ended, 20-100+ hours.
- **Level recorded as style only**: river-split plains with highway entries and a fixed buildable ratio; no layout copied.

## 5. Everything with AI

Health/damage: citizens and vehicles are "points" in the simulation; fire destroys buildings; crime reduces happiness. All creatures below are agents with routes; none fights the player. There are no bosses.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| C1 | Citizens (children, teens, young adults, adults, seniors) | Live at a home; go to school or work and shop; pick the fastest route; walk or use car or bus; age through 5 groups (memory); get sick, commit crime, die; low education = low jobs. Spawn when homes are free and demand exists; move in from outside the map. Thousands at once. | **Townfolk** [`h_civilian`, `s_granny`, `h_trainer` for kids, `s_pupil`, `s_worker`, `s_farmer`; kit actors with different clothes]: tiny walkers/vehicle owners; same ages. |
| C2 | Cars (private) | Drive on the road graph, obey lanes, stop at junctions; park; jam in queues; speed by road type. | **Town cars** [`car_sedan`, `car_sports`, `truck_pickup` recoloured]: same rules. |
| C3 | Delivery and cargo trucks | Carry goods between industry, shops and map edge; use the same road rules. | **Haulers** [`van_delivery`, `truck_pickup`]. |
| C4 | Buses | Run on drawn lines between stops, pick up waiting passengers, wait at stops (memory). | **Town bus** [`bus_city`, recolour]. |
| C5 | Fire engines | Go to a burning building along the fastest route; put out; return; blocked by traffic. | **Spray wagon** [`van_delivery`, red-orange retint with a hose-arm] (retint only). |
| C6 | Police cars | Patrol within coverage; respond to crime; carry criminals to jail. | **Watch car** [`car_police` retinted, our own colour scheme and no marks]. |
| C7 | Ambulances | Pick up sick citizens and drive to a clinic. | **Care van** [`van_delivery`, white and green retint]. |
| C8 | Hearses | Collect the dead and carry them to a funeral site. | **Quiet cart** [`hay_wagon`, dark cloth]. |
| C9 | Garbage trucks | Route to full bins; collect; carry to dump or burner. | **Bin hauler** [`dumpster` on wheels / `truck_pickup`]. |
| C10 | Criminals | A citizen who commits a crime, steals, flees; police car chases (memory). | **Prowler** [`s_ninja`]: a townfolk variant. |
| C11 | Tourists (from the map edge) | Come in by road, rail or later air (memory); visit shops and parks; leave. | **Day visitors** [`s_cowboy`, `s_cosy`]: arrive at the map edge, wander parks, leave. |
| C12 | Fire as an event | A fire starts in a building at random where coverage is poor; spreads at a rate; damages and removes the building. | A hazard record: a fire effect on a building, extinguish with the wagon. |
| C13 | Buildings as lifeforms | Zoned lots grow, level up, get abandoned, are bulldozed; need power/water. | Building records `house_small`, `apartment_block`, `shop_front`, `silo`, `skyscraper_segment`. |
| C14 | Wildlife (birds, fish) as ambience (memory) | Decorative. | **Skybirds** [`bird`], **river fish** [`fish`]. |
| C15 | Map-edge traffic (trucks and cars enter and leave) | Spawn at the highway edge; add to jams. | Same as C2/C3. |
| C16 | Other players | None. | n/a |

Behaviour patterns covered: citizen life cycle, road agent, line-bound transit, emergency dispatch, collector dispatch, hazard spread, building growth, edge spawn, ambient animal. 9 patterns (rest are clone variants).

## 6. Goals and achievements

- **Goal**: no end. Typical aims: grow the population through the milestones, keep money positive, keep traffic moving, keep happiness high. **Lose**: bankruptcy or a city that empties (no end screen).
- **Achievement kinds** (own words):
  1. First road laid; 2. first zone grown; 3. first thousand residents; 4. 10,000 residents; 5. 100,000 residents; 6. all milestones reached; 7. a city without a single jam for a day; 8. all services in one town; 9. first university built; 10. a bus line carrying 1,000 passengers; 11. a building at top level; 12. a map tile bought; 13. all tiles bought; 14. positive budget for a year; 15. a district with a policy; 16. fire put out within a minute; 17. every citizen educated; 18. a city of one million (hard); 19. no deaths in a year; 20. an unusual asset made.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The game's title, milestone names, map names | Our own: "Little Burgh", "Hamlet", etc. in the record; our map names. |
| The real maps and building models | Our own kit: `house_small`, `apartment_block`, `shop_front`, `skyscraper_segment`, `cottage_round`. |
| The exact milestone thresholds and their exact unlock list | Our own thresholds table in data. |
| Real brands, road signs, real cities | Generic signs and fictional place names. |
| Voice, music and radio | Our own music loops. |
| Vehicle and service skins (e.g. specific vehicle liveries) | Our recoloured models from section 5. |

Not-allowed list for a building agent: the original map layouts, the original building art and names, the original milestone names and numbers copied exactly, the original soundtrack, any real brand.

## 8. Match against what we already have

Base: **walking sim** for the world (smooth ground, fixed level of items, A* grid of 1 m cells) and the **block sandbox** for the only creature AI. Neither has a top-down free camera, road building, zoning, a budget, a population or a cursor-driven map UI beyond sandbox screens (`WHAT_WE_HAVE` sections 0, 4, 6). Top-down cam exists as an offset only (section 1). The auto-player knows nothing of buildings.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Free top-down camera | `cam.offset` straight above | 25 | Needs pan, zoom, tilt by mouse |
| 2 Pause and speed | `game.cpp set_pause` | 40 | Add speed multiplier |
| 3 Road drawing (curves, widths, junctions) | none | 0 | New road graph and mesh builder |
| 4 Zoning cells by roads | block mode place/fill | 10 | New zone grid |
| 5 Building growth, levelling, abandon | `sandbox_world.cpp _grow` (crops, saplings) | 15 | Growth by tick exists; needs rules |
| 6 Land value and demand | none | 0 | New fields |
| 7 Utilities (power, water, sewage) | none | 0 | New network graph |
| 8 Services with coverage | none | 0 | Coverage radius records |
| 9 Education levels | `survival.cpp level` | 5 | New per-citizen |
| 10 Taxes and budget | none (no money) | 0 | New |
| 11 Policies and districts | none | 0 | New |
| 12 Citizens life cycle | villager (stroll in the day, hut at night) | 20 | Needs age, job, school, shop |
| 13 Traffic with path finding | `game.cpp _bot` A* over 96 x 96 m | 25 | A* exists; needs a road graph and lanes |
| 14 Fire spread and response | `Mobs` flame boxes, area attacks | 15 | New spread logic |
| 15 Crime and police | none | 0 | New |
| 16 Health, death, hearse | `survival.cpp _die` (player only) | 10 | New for citizens |
| 17 Garbage collection | none | 0 | New |
| 18 Happiness meter | none | 0 | New |
| 19 Milestones | `achievements.cpp` counters | 55 | Counter on population; unlock list as data |
| 20 Map tiles bought | none | 0 | New |
| 21 Terrain tools | block mode edit (voxel) | 20 | Voxel digging; our ground is a height sheet |
| 22 Info windows by clicking | sandbox cursor screens | 30 | Cursor play exists only in sandbox |
| 23 Overlay views | none | 0 | New shader tints |
| 24 Saving | sandbox save | 40 | Extend save to city data |
| 25 Sound set | `sfx.cpp` | 45 | Needs sirens, horns |
| 26 Pause menu | `hud.cpp pause_menu` | 80 | Tuning |
| 27 Main menu | `game.cpp _menu` | 80 | Data |
| 28 Map and asset editor | `level_edit` | 25 | Models only |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| C1 Townfolk | actors `h_civilian` etc. + villager AI | 25 | Models exist; life cycle new |
| C2 Town cars | `car_sedan`, `car_sports` | 20 | Models; no movement on roads |
| C3 Haulers | `van_delivery` | 20 | same |
| C4 Town bus | `bus_city` | 20 | Needs line-follow |
| C5 Spray wagon | `van_delivery` | 15 | Dispatch new |
| C6 Watch car | `car_police` | 15 | same |
| C7 Care van | `van_delivery` | 15 | same |
| C8 Quiet cart | `hay_wagon` | 15 | same |
| C9 Bin hauler | `dumpster` / `truck_pickup` | 15 | same |
| C10 Prowler | `s_ninja` | 15 | Crime logic new |
| C11 Day visitors | actors | 20 | Edge spawn new |
| C12 Fire hazard | `Mobs` burn | 20 | Spread new |
| C13 Buildings | models `house_small`, `apartment_block`, `shop_front`, `skyscraper_segment` | 40 | Models exist; behaviour new |
| C14 Birds and fish | `bird`, `fish` | 70 | Ambient only; place and wander |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 25-tile 10 x 10 km map | `worldgen.cpp` endless chunks | 25 | Need fixed bounded map |
| F2 River/coast start plot | water in worldgen | 30 | Seeded water exists |
| F3 Road types | none | 0 | New |
| F4 City kit models | prop and level pieces (see section 5) | 55 | Many pieces exist |
| F5 Terrain themes | biomes in worldgen | 40 | Colours exist |
| F6 Resource zones (ore, oil, forest, farm) | `ore_rock`, `tree_pine`, `crop_rows_corn` | 40 | Models exist |
| F7 13 milestones | achievement data | 50 | Data |
| F8 Auto-player | `game.cpp _bot` | 0 | A bot would need to plan a city |
| F9 Calm tone | streamer reactions | 50 | Events exist |

Counts: mechanics 28 rows, AI 14 rows, features 9 rows, total 51. At 80 or more: 2 of 51 (4%) (pause menu 80, main menu 80); `bird`/`fish` ambient 70 is just short.

## 9. To build (everything under 80)

### Code
1. **Top-down free camera with pan, zoom, tilt, and cursor picking on the ground** (1, 22, 28).
2. **Road graph, drawing tool, junction and lane model, and a vehicle mover on it** (3, 13, C2-C9).
3. **Zone grid and building growth, levelling, abandon, with demand and land value** (4, 5, 6, C13).
4. **Network layers: power, water, sewage with coverage** (7, 8).
5. **Citizens: life cycle, jobs, school, shopping, travel** (9, 12, C1, C11).
6. **Money: taxes, budget, upkeep, loans** (10).
7. **Emergency dispatch: fire, crime, health, death, garbage** (14-17, C5-C10, C12).
8. **Happiness, policies, districts** (11, 18).
9. **Milestones and bought tiles** (19, 20, F1).
10. **Overlay views and info windows** (22, 23).
11. **City save and bounded map** (24, F1).
12. **Auto-player that can lay roads and zones** (F8).

### Model / art
1. Road pieces: lanes, junction, bridge, ramp (F3).
2. Zone building sets by level 1-5 (C13).
3. Service buildings: fire, police, clinic, school, university, dump, power plant, water pump, parks.
4. Vehicle recolours (C2-C9).
5. Town sounds: sirens, horns, ambience (25).
6. HUD toolbar art.
picture wanted: a one-screen top-down city view in our PS1 style, for tone and scale.

## 10. Not verified

- **Looked up**: Wikipedia (release 10 Mar 2015, expansion dates, 2 x 2 km start, 25 tiles in 10 x 10 km, 81 tiles by mod, 324 km2, one-million goal, traffic route rule and 7 driving rules, services and zoning list, disasters added later); web-search summaries of a gameplay guide (zones on the 4-cell road side, highway no zoning, building levels 1-5, level 4 needs university, 7,500 for high density, low density 2-7 households, high density 9-26 households, 3 education tiers) and Paradox posts (milestone thresholds vary by map); a news site's 13 milestones.
- **Refused or failed**: the game's wiki on paradoxwikis (page did not load), the guide for milestones (410).
- **Still from memory**: age groups, speeds, map theme at launch, map count 8-9, day length 6 s, loans, jail, tourist details, overlays list, run lengths, tile cost, hearse pile-up, camera follow mode.
- **Edition**: base game only; expansions (traffic, transit, industries, campus, harbor) not counted.
- **Project**: scores from WHAT_WE_HAVE only; no code opened.
- **Owner decision**: none; the game has no creature trademark.
