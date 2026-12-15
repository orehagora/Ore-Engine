# Breakdown: Age of Empires II (1999, skirmish against computer players; the original release, not the expansions)

Facts came from Wikipedia (release, ages, civilisation count, campaigns, modes, victory kinds, population cap, resources, unit types, player count), the official game's learn-to-play pages as seen in search summaries (Feudal and Castle Age costs, the two-building rule) and one unit page summary (militia). Fandom, StrategyWiki, GameFAQs and Liquipedia refused automated reads, and the original manual PDF was image-only, so most unit and building numbers are marked "(memory)". Our project facts come from `library/titles/WHAT_WE_HAVE.md`. A few figures may come from later patches of the game rather than 1999.

## 1. Core idea

A real-time strategy game on a top-down map. Each side starts with a town centre, a few villagers and a scout, gathers four resources (food, wood, gold, stone), builds a town, advances through four ages that unlock stronger buildings and units, raises an army and destroys the opponents. The feel is a race: a tight economy, a timed jump through the ages, and army counters (spears beat horses, archers beat spears, horses beat archers, siege beats buildings). Opponents are computer players that play the same economy and war. What cannot be removed: gathering by workers, building placement, the age ladder, unit counter triangle, fog of war, a population cap, and an opponent AI that builds, ages up and attacks.

## 2. Mechanics

**Camera and view**
1. **Top-down 3/4 camera**: scrolling by mouse at the screen edge or keys; zoom steps in later versions only (memory).
2. **Fog of war and explored map**: black until explored, grey when seen but not watched (memory).
3. **Minimap and selection**: drag a box to select units; control groups; idle-worker button (memory).

**Control**
4. **Select and order**: click a unit, right-click a spot to move, an enemy to attack, a resource to gather (memory).
5. **Formations and stances**: line, box, staggered; aggressive, defensive, stand-ground, no-attack (memory).
6. **Rally points and queue**: a building's rally point; queue up to 15 units (memory).

**Economy**
7. **Resources**: food, wood, gold, stone (verified).
8. **Worker gathering**: villagers gather by task; carry capacity is small (about 10 for most, memory) and they walk to a drop-off building (memory).
9. **Food sources**: berries, farms (finite, rebuilt), fishing ships and hunting (deer, boar, sheep) (memory).
10. **Trade**: carts or ships move goods between two far markets for gold (memory).
11. **Market**: buy and sell resources at a changing rate (memory).
12. **Starting state**: a town centre, 3 villagers, 1 scout, some resources (about 200 each in the standard start, memory); a "deathmatch" mode gives large stockpiles (verified).

**Ages and tech**
13. **Four ages**: Dark, Feudal, Castle, Imperial (verified).
14. **Advancing costs**: Feudal 500 food; Castle 800 food and 200 gold (verified); Imperial about 1000 food and 800 gold (memory). Needs two buildings from the current age built (verified) and a research time (memory).
15. **Technologies**: research at buildings: gather rate, armour, attack, range, hit points; each locked behind an age (memory).
16. **Civilisation bonuses**: 13 civilisations (verified), each with a bonus, a unique unit and a unique technology (memory).

**Building and base**
17. **Buildings**: houses (population), town centre, barracks, archery range, stable, siege workshop, castle, blacksmith, market, monastery, university, dock, mill, lumber camp, mining camp, farms, walls, gates, towers, wonder (memory). Houses add 5 population each, a town centre 15, castles 20 (memory).
18. **Population cap**: set 25-200 by 25s; need houses, castles, town centres (verified).
19. **Building time**: several villagers speed it up (memory); buildings can be repaired by villagers (memory).
20. **Walls and gates**: palisade then stone; units cannot cross except by a gate (memory).

**Combat**
21. **Unit types**: infantry, archers, cavalry, siege, naval (verified five groups).
22. **Counter system**: spear and camel bonus vs horses, archers vs infantry, skirmishers vs archers, siege vs buildings, monks convert (memory).
23. **Armour kinds**: melee and pierce armour; attack bonus classes (memory).
24. **Ranged fire**: arrows travel; accuracy falls with range; minimum range for catapults and bombards (memory).
25. **Healing and conversion**: monks heal friends and convert enemies; relics boost monasteries (memory).
26. **Elevation and line of sight**: height gives a bonus and sight (memory).
27. **Garrison**: units hide in towns, castles and towers and add arrows (memory).
28. **Naval war**: docks make fishing, trade, transport and war ships (verified naval as a unit type).

**Rules and modes**
29. **Modes**: random map, deathmatch, regicide (verified); king of the hill (memory).
30. **Victory**: conquest (destroy the opponent's military and structures), a wonder held for a time, all relics held for a time (verified).
31. **Maps**: randomly generated by type; sizes from tiny to giant for 2-8 players (verified 8 players; sizes memory).
32. **Campaigns**: five campaigns, with a tutorial one (verified).
33. **Game speed and pausing** (memory).
34. **Save and load**: anywhere in single-player (memory).

## 3. Themes and features

- **Setting**: medieval world with named people-groups; castles, cathedrals, siege; a bright, readable look.
- **Tone**: light, strategic, no gore (memory). Units shout acknowledgments in their own language (memory).
- **Modes**: skirmish with computer players, campaigns, multiplayer (verified).

## 4. Level layout and count

- **Style**: random maps built from a seed by map type: open grassland, forest, islands, rivers, a mountain-ringed lake; each start has a clump of resources near the town: trees, berries, gold and stone, plus animals (memory).
- **Sizes and players**: 2-8 players (verified); map size grows with player count (memory).
- **Campaigns**: five, each a chain of 4-8 scenarios with set goals (memory for chain lengths); one is a tutorial (verified).
- **Pacing of a match**: dark age economy 0-10 minutes, feudal 10-15, castle 15-25, imperial after; a game is 30-60 minutes (memory).
- Not recorded: any campaign scenario, historical battle layout or named map.

## 5. Everything with AI

In a skirmish the other players are computer players, so the AI must play a full RTS. Units are grouped by behaviour pattern (the roster is about 100 kinds, memory). Our replacements keep the behaviours and change the look. No streamer preset or `boomer` or `tallerman` is reused.

| # | In the original (grouped) | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Villager (worker) | Gathers a resource in tasks (food, wood, gold, stone), carries about 10 then returns to the nearest drop-off (memory); builds and repairs; flees when attacked by default; low health; 25 food cost (memory) | **Burrow goblin** [`goblin`] |
| A2 | Builder tasks (houses, farms, camps) | Same worker; place a blueprint; several builders speed it up | same |
| A3 | Scout (cavalry) | Fast, wide sight; explores; avoids fights (memory) | **Gallop wolf** [`wolf`] |
| A4 | Militia line (swordsmen) | Melee, 40 health, 4 attack at 2.0 s (militia: search summary); trained at barracks; upgrades through four tiers (memory) | **Rust trooper** [`haunted_armour`] |
| A5 | Spear line | Melee; bonus damage against horses; slow; cheap (memory) | **Thorn pike** [`cactus_creature`] |
| A6 | Skirmisher | Ranged, short; bonus against archers; weak vs melee; good armour vs arrows (memory) | **Dart goblin** [`imp`] |
| A7 | Archer line | Ranged (7-9 tiles, memory); low armour; weak in melee; great in groups | **Lantern slinger** [`skeleton_warrior`] |
| A8 | Cavalry archer | Ranged mounted; kites; needs space; trained at archery range | **Hoof gunner** (new model): four-legged beast with a rider seat and a dart tube |
| A9 | Knight line (shock cavalry) | Fast, heavy armour, big melee; hard counter by spears and camels | **Plate stag** (new model): armoured stag with a spiked saddle |
| A10 | Camel (anti-horse) | Melee mounted; bonus vs horses | **Dune strider** (new model): tall long-legged runner |
| A11 | Stone thrower (mangonel line) | Siege; area blast; fires at buildings and groups; minimum range; slow | **Bog lobber** [`mech_walker`] |
| A12 | Battering ram | Siege; huge bonus vs buildings; weak vs melee; slow; needs escort | **Boulder roller** [`wheel_sentry`] |
| A13 | Trebuchet | Siege; very long range; must pack to move and unpack to fire; helpless in melee | **Sling tower** [`turret`] on wheels |
| A14 | Scorpion and bombard cannon | Siege; bolt line damage or cannon blast; short and long range | **Bolt snail** (new model) |
| A15 | Monk | Heals friends; converts enemies by chance, range 9 (memory); fragile; can carry a relic | **Lamp friar** [`lamplight`] |
| A16 | King (in regicide) | One per player; slow; losing it loses the game | **Crown bird** [`bird`] on a throne cart (new prop) |
| A17 | Trade cart / trade cog | Auto-moves between two markets or docks, pays gold by distance | **Pack mule** [`goat`] |
| A18 | Fishing ship and fishing | Gathers fish in water; low combat | **Dip boat** [`boat_small`] |
| A19 | Transport ship | Carries 5 land units over water (memory) | **Ferry barge** [`boat_small`] |
| A20 | War ship line | Ranged, naval; bonus vs ships; weak vs land | **Shoal ram** (new model) |
| A21 | Fire and demolition ship | Short range; kills ships, explodes (memory) | **Spark skiff** [`tiny_ufo`] |
| A22 | Unique units (13) | One strong unit per civilisation with a special trait; counters a normal one | 13 custom units, named later |
| A23 | Wild animals (deer, boar, sheep, wolves) | Deer flee, sheep tame, boar and wolves fight back and kill workers; give food (memory) | **Fawn** (new model) for deer, [`woolly`] for sheep, [`boar`] for boar, [`wolf`] for wolves |
| A24 | Defensive buildings (tower, castle, town centre) | Fire arrows at enemies in range; garrison adds arrows; hold position; town centre has 15 pop (memory) | **Brazier tower** (new model) |
| A25 | Computer player (the opponent) | Chooses a goal, assigns workers to resources, builds houses ahead, advances ages on a timer, trains an army of mixed types, scouts, then attacks in waves at a set age; rebuilds; defends when attacked; levels from slow to fast (verified: several levels; names memory) | not a unit: a goal planner |
| A26 | Computer ally (shared team) | Shares vision, defends allies when asked, takes direction for chat commands (memory) | not a unit |

## 6. Goals and achievements

- **Goals**: destroy all enemy military and structures (conquest), keep a wonder, hold all relics, or in regicide kill the king (verified).
- **Win**: last standing or condition met. **Lose**: you lose every building and unit, or your king, or your wonder falls.

Achievement kinds (our words): 1. Win a standard game. 2. Win against two computer players. 3. Win against seven. 4. Reach the second age in under ten minutes. 5. Reach the top age. 6. Win with no army deaths. 7. Win by relics. 8. Win by a wonder. 9. Win by killing the king. 10. Kill ten enemy workers in one raid. 11. Train a hundred villagers. 12. Have a population of 200. 13. Win without building a wall. 14. Win a sea map. 15. Capture a trade route. 16. Convert an enemy unit. 17. Destroy a castle with rams. 18. Win in under thirty minutes. 19. Finish the tutorial. 20. Complete a campaign chapter.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name "Age of Empires II" | Working title "Hearth and Hold" (record title) |
| The 13 civilisations, their bonuses, unique units and techs | 13 invented clans with new names and traits |
| Campaign heroes, battles and scripts | New short story chains |
| Every unit and building name and look | Our names from section 5 and a building set of our own |
| Voice lines and music | New |
| Tech names and the exact tech tree and costs | Our own tree with the same shape (four ages) |
| Real historical figures (kings, leaders) | Invented rulers |

Not-allowed list for a builder: no original unit, building or civilisation name; no campaign scenario, story or hero; no voice; no music; no historical person; no copy of the exact tech tree list.

## 8. Match against what we already have

Base: none. Our two bases are a walking sim and a block sandbox, both first-person or third-person single-body games. There is no top-down camera, no unit selection, no multi-unit control, no economy, no buildings placed by the player, no population, no fog of war. Per WHAT_WE_HAVE section 6, strategy games and cursor-only play score low everywhere; the only cursor UI is the sandbox inventory screen.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Top-down camera | `cam.offset` straight above; no zoom or edge scroll | 15 | New RTS camera: scroll, zoom |
| 2 Fog of war | none | 0 | New |
| 3 Minimap and selection box | none | 0 | New cursor UI |
| 4 Select and order units | none | 0 | New command layer on creatures |
| 5 Formations and stances | none | 0 | New |
| 6 Rally and training queue | none | 0 | New |
| 7 Four resources | inventory items, no global stock | 15 | Resource counters |
| 8 Worker gathering | `takes_blocks` carrier, no orders | 10 | Task state, carry capacity, drop-off |
| 9 Farms, berries, hunting | farming (wheat), animals | 30 | Reuse farm growth and drops |
| 10 Trade | villager swaps | 10 | Cart AI |
| 11 Market | none | 0 | UI |
| 12 Start state | none | 0 | Record start data |
| 13 Four ages | none | 0 | Age state and unlocks |
| 14 Age costs and prerequisites | crafting recipes | 10 | Data |
| 15 Technologies | none | 0 | Research data |
| 16 Civilisation bonuses | none | 0 | Data |
| 17 Placeable buildings | block placement, village huts | 25 | Blueprint placement by workers |
| 18 Population cap | none | 0 | Counter |
| 19 Build time and repair | none | 0 | Task |
| 20 Walls and gates | blocks and doors | 40 | Block walls exist; units must path around |
| 21 Five unit groups | creature kinds | 15 | Data on health, attack, armour |
| 22 Counter bonuses | none | 0 | Per-class bonus table |
| 23 Armour kinds | one armour number | 25 | Two armour classes |
| 24 Ranged fire, minimum range | creature bolts 16 m/s | 40 | Range, accuracy, minimum range |
| 25 Healing and conversion | villager healer model, no skill | 5 | New |
| 26 Elevation | block heights | 15 | Bonus rule |
| 27 Garrison | none | 0 | Hide-in-building |
| 28 Naval war | no boats | 0 | New |
| 29 Modes | none | 5 | Match rules |
| 30 Victory kinds | achievements and win flag | 20 | Win conditions |
| 31 Random maps by type | endless world, biomes | 35 | Map type data and resource clumps |
| 32 Campaign chain | `next` chain | 30 | Records |
| 33 Pause | pause menu | 80 | Game speed only |
| 34 Save | sandbox save | 40 | Save RTS state |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Villager worker | passive wanderer | 10 | Task AI |
| A2 Builder | none | 0 | Task AI |
| A3 Scout | wolf, fast | 20 | Explore order |
| A4 Militia line | hostile walker | 30 | Orders and data |
| A5 Spear | hostile walker | 30 | Bonus rule |
| A6 Skirmisher | ranged | 30 | Order use |
| A7 Archer | ranged, 6-11 m | 40 | Range |
| A8 Cavalry archer | none | 10 | Kite |
| A9 Knights | none | 10 | Mounts |
| A10 Camel | none | 5 | Mounts |
| A11 Stone thrower | area attack | 30 | Min range, ground target |
| A12 Ram | none | 5 | Siege bonus |
| A13 Trebuchet | none | 5 | Pack/unpack |
| A14 Scorpion, bombard | bolts | 25 | Data |
| A15 Monk | none | 5 | Heal and convert |
| A16 King | boss bar | 10 | Win link |
| A17 Trade cart | none | 5 | Route AI |
| A18-A21 Ships | none | 0 | New |
| A22 Unique units | data attacks | 25 | Data |
| A23 Wild animals | passive flee, hostile boar | 65 | Reuse; add hunted-for-food |
| A24 Defensive buildings | none | 5 | Arrow fire from static |
| A25 Computer player | none; sandbox bot is a goal loop for one body | 5 | New army-level AI (build order, ages, waves) |
| A26 Computer ally | none | 0 | New |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 2-8 player skirmish | none | 0 | Many AI players |
| F2 Random map types | worldgen | 35 | Island, forest, grass data |
| F3 Resource clumps near start | props on jittered grid, notables | 40 | Placement rule |
| F4 Five campaigns | none | 15 | Records |
| F5 Tutorial | none | 10 | Records |
| F6 Cursor UI panels | bag and crafting screens | 25 | New panels |
| F7 Medieval buildings and props | castle-like props, huts, barn, windmill | 65 | Many exist |
| F8 PS1 look | PS1 renderer | 90 | Done |
| F9 Unit voice and sound | few sounds | 25 | More sounds |
| F10 Achievements | per-game list | 85 | Data |
| F11 Auto-player | bot for the body only | 5 | New RTS bot |
| F12 Many units on screen | creature cap about 12 | 10 | Raise cap and performance |

Counts: 34 + 26 + 12 = 72 rows; at 80 or more: M33, F8, F10 = 3 of 72 (4%).

## 9. To build (everything under 80)

**Code**
1. **RTS control layer** (M1-M6, A-all, F1, F6, F12): top-down camera, edge scroll, selection box, orders, groups, fog of war, minimap, many cheap units.
2. **Economy and building** (M7-M12, M17-M19, M13-M16): resources, worker task AI, drop-offs, blueprints, ages and tech data.
3. **Opponent AI** (A25, A26, F11): build order, age timing, army mix, waves, defence, scouting; one goal planner per player.
4. **Combat rules** (M21-M27, A4-A16, A22): classes, bonuses, armour kinds, siege, garrison, conversion.
5. **Match rules** (M29, M30, M31, M32, F4, F5): modes, victory kinds, map types, campaigns.
6. **Naval** (M28, A18-A21).
7. **Trade** (M10, M11, A17).

**Model / art**
1. 13 clan unique units; mounted bodies (A8, A9, A10); siege (A12-A14); ships (A18-A21); brazier tower, house, town hall set.
2. picture wanted: one top-down view of a start base with a resource clump, to set building and unit scale.

## 10. Not verified

- **Looked up**: Wikipedia (1999 release, thirteen civilisations, five campaigns, ages, modes, victory kinds, population cap steps, resources, unit groups, eight players); the official learn-to-play pages through search summaries (Feudal 500 food, Castle 800 food and 200 gold, two-building rule); a unit page summary (militia 40 health, 4 attack, 2.0 s; may be a later patch).
- **Still from memory**: nearly every other number: Imperial cost, house and town-centre population, carry capacity 10, starting resources, unit ranges and counters, stance names, sizes of maps, speed, saves, game lengths, king of the hill, the hero and campaign lengths, AI levels and any "cheating" by AI.
- **Refused**: Fandom, StrategyWiki, Liquipedia; the original manual PDF was an image scan so text was not read.
- **Edition**: base 1999 game only. The expansion content (five more civilisations, extra units such as the eagle warrior, conquistador, petard, and the trade ability) was kept out; some unit names listed (hussar, paladin) are from memory and may belong to a later release.
- **Our project**: scores read from WHAT_WE_HAVE only; code not opened.
- **For the owner**: A25 the computer player is the heart of the game and not a model; its play style is the signature to keep.
