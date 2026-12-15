# Breakdown: Advance Wars (2001, the first game; the opponent is AI)

Facts looked up on Wikipedia and a web-search summary (Fandom, StrategyWiki and Giant Bomb refuse reads; their pages were not opened). Edition: the 2001 handheld original only; later units, a second power tier and tag play are not part of it. Numbers not found are marked "(memory)". Our project facts: `library/titles/WHAT_WE_HAVE.md`.

## 1. Core idea

Turn-based war on a square grid. Each side builds and moves units, attacks, captures buildings for income, and plays until the enemy HQ falls or the enemy has no units. Terrain, unit type matchups and hit points make every fight a calculation. A commander (CO) gives passive bonuses and a charged power. Cannot be removed: grid turns, unit matchups, capturing for income, units built from funds, the CO power meter.

## 2. Mechanics

Camera and view
- **View**: top-down grid, a cursor moves tile to tile; a menu on the selected unit (Wikipedia gives the mode names only; the rest is memory).

Turns and movement
- **Turn structure**: two to four armies take turns, each led by a CO (Wikipedia).
- **Move**: each unit has a move allowance and a move type (foot, tread, wheel, air, sea); terrain costs depend on type (Wikipedia: terrain affects movement and defence, air units are not affected).
- **Fuel**: each turn burns some; ground units without fuel cannot move, air and sea units without fuel are destroyed; a submerged submarine burns more (Wikipedia).
- **Weather**: when on, it changes vision and ground movement (Wikipedia).

Combat
- **Hit points**: units start with 10 (search summary).
- **Damage**: base damage by attacker-defender pair, scaled by attacker hit points, defender cover stars and luck (formula is from a sequel's guide; the first game's is (memory)).
- **Counter**: a surviving defender hits back in proportion to its remaining hit points (memory).
- **Direct and indirect**: indirect units cannot move and fire in one turn and cannot hit adjacent targets (memory).
- **Ammo**: limited; refilled by a supply unit or a city (memory).
- **Terrain**: roads, plains, woods, bases, HQs, ports, cities, airports, sea, reefs, shoals, rivers, mountains (Wikipedia). Each gives 0 to 4 cover stars (memory).
- **Units**: 18 types in the first game: infantry, vehicles, ships and air; direct and indirect attackers and unarmed transports (Wikipedia); the exact kinds are (memory) at the edition level (foot soldier, rocket foot soldier, scout car, light tank, medium tank, artillery, rocket truck, anti-air, missile truck, supply truck, landing ship, cruiser, submarine, battleship, attack helicopter, transport helicopter, fighter, bomber).
- **Loading**: transports carry foot units and some vehicles (memory).
- **Hiding**: a submarine can dive and a unit can be seen only when adjacent (Wikipedia on fog).

Economy
- **Income**: 1000 funds per property per turn by default (search summary); communication towers give none.
- **Building units**: build at a base, port or airport from funds; a built unit cannot move that turn (memory). Costs from 1,000 to 28,000 funds; an artillery-type 6,000 (memory); one source gave 15,000 for a rocket truck (search summary, unconfirmed).
- **Capture**: infantry capture a property by reducing a 20-point counter by their hit points; a hurt unit captures slower (memory).
- **Repair**: a property repairs a unit 2 hit points for funds (memory).

Fog and vision
- **Fog of war**: vision limited to each unit's sight; infantry see farther from mountains; woods and reefs hide units unless adjacent (Wikipedia).

CO
- **Passive bonus**: each CO has strengths and a weakness (Wikipedia on examples).
- **Power meter**: fills by killing units or taking a heavy blow; at full the CO powers up friendly units, hurts enemies, or both for a turn (Wikipedia). Only one power level in the first game (memory).
- **Ten COs** are named: four Orange Star, two Blue Moon, two Yellow Comet, two Green Earth, and a villain leader (Wikipedia).

Modes and meta
- **Win**: rout (no enemy units) or HQ capture; some maps set other goals (capture count, survive days) (Wikipedia).
- **Modes**: Field Training, Campaign, War Room (score maps), multiplayer, map design (Wikipedia).
- **Multiplayer**: against AI or humans on one console passed around, or linked consoles (Wikipedia).
- **Rank**: campaign and war room raise a rank from 100 to 1 and earn coins to unlock COs and maps in a shop (Wikipedia).
- **Grade after a win**: speed (days), power (units destroyed), technique (share of your units that survived) (Wikipedia).
- **Save**: battery save of campaign progress and maps (memory).

## 3. Themes and features

- A bright, cartoon toy-war tone; no gore; units as colour-coded sprites.
- Four rival armies with colour identity.
- Short readable battles: 10 to 30 turns (memory).
- A shop of unlockable maps and commanders.
- A design room for custom maps.

## 4. Level layout and count

- **Style**: rectangular tile maps with two to four HQs, rivers and mountain walls, and clusters of cities, bases, ports, airports; bases mirror each other on fair maps (memory).
- **Counts**: the number of campaign maps is not stated (cited up to mission 16 on Wikipedia); about 20 (memory). War Room maps count not stated; about 30 (memory). Map size from 10 x 10 to about 30 x 20 (memory).
- **Pacing**: tutorial, three army story chapters in order, each introducing unit types, then a finale vs the villain army (Wikipedia names four armies plus the Black Hole force; sequence memory).
- **Gates**: win a map to unlock the next; coins unlock extras.
- **Run length**: about 15-20 hours with extras (memory).

## 5. Everything with AI

AI = the enemy CO. A bot plays by these pattern groups (all memory unless noted; Wikipedia only calls the AI "diverse and complex").

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Foot units (soldiers, rocket soldiers) | Cheap; capture buildings; hold chokepoints; 10 hit points; cover from woods and mountains. | **Pip soldier** [`goblin`, retinted per army]. |
| E2 | Ground vehicles (scout car, light and medium tank) | Move 6-8 tiles; hit infantry hard; the AI rushes them to open ground. | **Beetle carts** [`giant_beetle`]. |
| E3 | Indirect (artillery, rocket truck, missile truck) | Range 2-3 or 3-5 tiles; no move and fire; the AI keeps them behind a line. | **Stone throwers** [`mech_walker`]. |
| E4 | Anti-air | Strong vs air, weak vs ground. | **Spike pods** [`turret`]. |
| E5 | Supply truck and transports | Unarmed; supplies ammo and fuel; carries foot units. | **Pack mules** [`goat`]. |
| E6 | Ships (cruiser, submarine, battleship, landing ship) | Sea only; sub dives; battleship long range. | **Boat kinds** [`boat_small`] plus new hull models. |
| E7 | Air (helicopters, fighter, bomber) | Fly over all; fighters kill air; bombers hit ground. | **Kite flyers** [`tiny_ufo`, `wasp_swarm`]. |
| E8 | The AI player | Each turn: build to fit funds and map (more foot units early, then tanks), move to capture the nearest property, attack the best damage trade first, keep indirect units safe, retreat hurt units to a property, fire the CO power when full and enemies are near, defend HQ when threatened (memory). | **Rival bot**: one enemy planner (`sandbox_bot` style). |
| E9 | COs (10 named) | Each gives a passive buff on one or two unit types, a nerf, and a power; Orange Star balanced, Blue Moon hard hitters, Yellow Comet fast movers, Green Earth heavy air or sea (Wikipedia names only). | **Ten captains** (new portraits); effects as data. |
| E10 | Villain leader | Final boss-style CO with a strong power (Wikipedia names the leader). | **Marshal Hush** (new portrait). |
| E11 | Tutorial guide | A talking character that gives hints in Field Training (Wikipedia names the mode; the character memory). | **Drill officer** (new portrait). |

## 6. Goals and achievements

- Win: HQ captured or enemy routed, or map goal; lose: our HQ falls or no units.
- Achievements: first capture; first build; first kill; counter win; win with every unit alive; win in 10 turns; win under fog; use CO power; fill the meter twice; win with no loss; win with only foot units; all four armies; rank 50, rank 1; unlock a map; unlock a captain; finish training; win a link match (vs bot); design a map; every unit type built; a night/weather win; sea landing win.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Army names, colours with names, every CO and the villain | Four new armies and ten captains (section 5) |
| All 18 unit names and sprites | Our unit kinds (section 5) |
| Every campaign map, War Room map and its layout | New maps from rules in section 4 |
| The story, dialogue and the black-army twist | New story, ours |
| The shop and coin names | Our own shop list |
| Music | Our own sounds |

Not allowed for a building agent: copying a map layout or name, the 18-unit roster with its stats and costs verbatim, CO names or powers, army names, music.

## 8. Match against what we already have

Base: **neither**. The project has real-time bases only; no turn-based play, no grid, no cursor play outside the sandbox screens (WHAT_WE_HAVE sections 0 and 6). Everything below needs a third base.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Grid view and cursor | sandbox screens cursor play | 10 | A top-down grid mode |
| M2 Turn structure | none | 0 | |
| M3 Move allowance and types | walking sim `A*` for the bot | 15 | Grid pathing by move type |
| M4 Fuel | hunger meter | 10 | |
| M5 Weather | day/night only | 5 | |
| M6 10 hit points | `survival.cpp` hp | 20 | |
| M7 Damage table and luck | none | 5 | Data table |
| M8 Counter attack | none | 0 | |
| M9 Direct and indirect | `creatures.cpp` ranged | 10 | |
| M10 Ammo | arrows count | 15 | |
| M11 Terrain cover | none | 0 | |
| M12 18 unit types | creatures list | 10 | |
| M13 Loading transports | none | 0 | |
| M14 Income per property | none | 0 | |
| M15 Build from funds | crafting | 10 | |
| M16 Capture | none | 0 | |
| M17 Repair | `_repair` | 10 | |
| M18 Fog of war | none | 0 | |
| M19 CO power meter | `xp` bar | 15 | |
| M20 Win conditions | `goal`, LEVEL CLEAR | 30 | |
| M21 Rank and shop | `achievements.cpp` | 25 | |
| M22 Map editor | level editor block mode | 30 | Tile editor |
| M23 Multiplayer vs AI | auto-player | 15 | |
| M24 Save | `user://levels.json` | 40 | |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1-E7 Unit kinds | model catalog | 40 | Models exist; no unit logic |
| E8 Rival bot | `sandbox_bot.cpp _plan` goal loop | 15 | New planner over a grid |
| E9 Captains | none | 5 | Data and portraits |
| E10 Villain | none | 5 | |
| E11 Guide | none | 10 | |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Tile maps | block world | 25 | Flat tile slice |
| F2 About 20 campaign maps | `next` chain | 30 | |
| F3 War room score maps | none | 5 | |
| F4 Story chapters | none | 5 | |
| F5 Achievements | `achievements.cpp` | 85 | Data |

Counts: mechanics 24 + AI 11 + features 5 = 40 rows. At 80 or more: F5 = 1 of 40 (3%).

## 9. To build (everything under 80)

Code
1. **A grid strategy base**: tile map, cursor, turns, move ranges, attack, counter (lifts M1-M13, M20).
2. **Economy**: funds, properties, capture, build, repair (M14-M17).
3. **Rival bot planner** (E8, M23) and **fog** (M18).
4. **Captain data and power meter** (M19, E9, E10).
5. **Tile map editor** (M22), **campaign chain and rank** (M21, F2, F3).

Model / art
- Sprites for 18 unit kinds in four colours and tile art for 13 terrains; picture wanted: top-down colour-coded tile art for each terrain.
- Ten captain portraits and a villain; menu screens.

## 10. Not verified

Looked up: Wikipedia (turns, 18 unit types, terrain types, fuel, weather, fog, capture and win, CO power, modes, rank, 10 CO names); a web-search summary (1000 funds per property, 10 hit points, a sequel's damage formula). Not reachable: Fandom, StrategyWiki, Giant Bomb; so costs, move values, cover stars, capture and repair numbers, the first game's damage formula and map counts stay "(memory)". Edition: roster and one-level power match the first game by my knowledge; the sequel units are excluded. WHAT_WE_HAVE trusted; no code opened. Owner decision: a turn-based game cannot run on the current bases; a new base is needed.
