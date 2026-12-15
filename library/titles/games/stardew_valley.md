# Breakdown: Stardew Valley (2016, single player)

Facts looked up on Wikipedia and in web-search summaries of stardewvalleywiki.com pages (energy, friendship, mines, bundles, skills); the wiki itself refused direct reads (403), so every number below came from search summaries or Wikipedia; the rest is marked "(memory)".
Our side comes from `library/titles/WHAT_WE_HAVE.md`; no project code was opened.

## 1. Core idea

You inherit a run-down farm next to a small town. Each day you clear land, plant seeds, water, harvest, tend animals, mine and fight in a nearby cave, fish, forage, and talk to townspeople, until your energy or the clock runs out and you sleep. Seasons turn every 28 days and decide what grows. The loop is "plan the day, spend limited energy and time, sleep, see the results". What cannot be removed: the daily clock with a bedtime, an energy limit, crops that grow overnight by season, a mine to fight in, townspeople with friendship, and long-term goals (a restored hall, skills, a family) with no fail state pushing you.

## 2. Mechanics

### Camera and view
- Top-down 2D with four-way movement, tool on a hotbar, a clock and calendar panel and an energy bar on screen (memory).

### Time and survival
- **Seasons**: four seasons, 28 days each (Wikipedia). A year = 112 days.
- **Day clock (day and night)**: day starts about 6:00; at 2:00 the player passes out wherever they are, with a penalty on money (one guide gives 1,000 gold lost to a company bill; memory for exact start time; the real-time length of a day, about 14 min, not confirmed).
- **Energy (stamina)**: starts at 270 max; each tool use costs energy; eating restores; each rare fruit-like item adds 34 max up to 508 with all of them (wiki summary). At 0 you become exhausted and slow; below about -15 you pass out, and next morning is cut short (sources disagree on the exact cutoff).
- **Sleep**: bed before midnight refills energy to max; later bedtimes refill less (wiki summary).
- **Health (hit points)**: separate from energy; monsters hurt it; knocked out in the mine costs gold and loses recent depth (memory for gold amount).
- **Weather**: sun, rain, storms, wind, snow; rain waters crops (memory).

### Farming
- **Land work (farming)**: clear trees, rocks and weeds, till soil, plant seeds, water daily, harvest when grown. Crops need the right season and die when the season changes unless they suit the next one (Wikipedia).
- **Crops (farming)**: grow in set stages (days per crop vary); some regrow after harvest (memory).
- **Animals (farm animals)**: barns and coops hold animals that give eggs, milk and similar; they are fed and petted daily and will not die if neglected (search summary; friendship effect from memory).
- **Machines (production chains)**: furnace smelts ore (Wikipedia); kegs, jars and others make goods (memory).
- **Tools (new mechanic)**: hoe, watering can, pickaxe, axe, scythe, fishing rod; upgraded at a blacksmith through several metal tiers (memory).
- **Crafting**: recipes learnt from levels and people turn gathered things into fences, sprinklers, scarecrows, chests, machines and bombs (memory).
- **Cooking**: a kitchen in an upgraded house turns crops, fish and forage into dishes that restore energy and health and some give timed buffs (memory).

### Skills
- Five skills: farming, foraging, fishing, mining, combat; ten levels each; at levels 5 and 10 you pick one of two professions (search summaries).
- Skills level by doing the matching work or by reading books (summary).

### Mining and combat
- **The mines (new mechanic)**: 120 floors; an elevator point every 5 floors; the last ten floors of each section have a variation of the section's theme; an infested floor must be cleared before the ladder appears; a staircase can be crafted from 99 stone with mining level 2 (wiki summary).
- **Dying (new mechanic)**: you lose access to the most recent elevator floors (about 5 to 11) (summary).
- **Deeper cave (new mechanic)**: a second endless-style cave, harder, with flying and fire monsters (memory).
- **Weapons (melee attacks)**: sword, dagger, club; damage ranges, crit chance and speed per weapon (memory).
- **Health pickups and food**: eat to heal in a fight (memory).

### Fishing and foraging
- **Fishing**: cast, wait for a bite, then a short timing mini-game keeps a bar over the fish (memory); fish depend on place, season, time and weather.
- **Foraging (new mechanic)**: pick up seasonal wild items for energy, money and crafting.
- **Crab pots, bait and tackle**: passive catching (summary mentions crab pots).

### People and money
- **Friendship**: each villager has a meter of 10 hearts, 250 points per heart, 14 hearts for a spouse; cap about 2,749 below the last heart for non-marriage candidates (wiki summary; sources disagree).
- **Talking (dialogue)**: 20 points once a day; ignoring a villager for a day costs 2 points.
- **Gifts**: one a day, two a week; loved +80, liked +45 on a normal day; birthday x8; a winter festival gift x5 (summary).
- **Marriage (new mechanic)**: one of 12 candidates regardless of gender; spouse helps with chores; later children (Wikipedia).
- **Shops and selling**: sell crops and goods in a shipping bin overnight; buy seeds and tools from shops (memory).
- **Quests and requests**: a board of town requests (memory).

### Goals, festivals, modes
- **Community hall bundles (quests)**: six rooms and 30 bundles; rooms unlock in order; each room gives a reward; the whole hall restores a ruined building. A corporate alternative route replaces it with a shop (search summaries). Wikipedia says completion unlocks an island among other areas.
- **Festivals (calendar events)**: timed town events on set days each season, with mini-games (Wikipedia mentions them in passing; list memory).
- **Multiplayer (new mechanic)**: added later (Wikipedia). Not in scope: single player only.
- **Farm types (new mechanic)**: several starting layouts that stress different skills (Wikipedia).

### Saving and UI
- Save on sleeping each night, one save per farm (memory). Inventory 12 slots growing to 36, a map, a social tab with heart bars and gift checkboxes (summary).

## 3. Themes and features

- Cosy rural escape: slow pace, bright pixel look, seasonal change, gentle music (memory).
- A hand-me-down farm as the home base; a town cluster of homes and shops; a cave with monsters; a beach, forest and mountain for fishing and foraging.
- Mood: no timer pressure on the long goal, only on the daily clock.
- Relationships as a main system, with marriage and family.
- A late expansion (an island) opened by the hall.

## 4. Level layout and count

- One open farm map plus about six connected areas (town, forest, beach, mountain, cave, desert) (memory); no loading levels except the cave floors.
- Cave: 120 floors in sections; deeper cave and others later. Our version: a farm, a town square with 8 homes, a mine of 60 floors with a lift every 5.
- Progression gates: money and tool upgrades, hall bundle rooms (unlock after 2, 3, 4 bundles, search summary), mine depth, hearts for events.
- Run length: a first year is the common target (112 days); full completion takes tens of hours (memory).
- Never copied: the real farm, town and cave layouts; ours are generated or hand-placed in our style.
- Time: 10 game minutes pass in 7 real seconds, so a full day from 6:00 to 2:00 is about 14 minutes and a 28-day season about 6.5 hours (looked up; the harder desert cave runs slower, 9 s).

**Units in play order** (the original's own units; sources in section 10). The game has no levels: its units are the first year's seasons and the cave sections they open, in the order a new player meets them.

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | First week of spring: the overgrown farm and the village beside it (farm, village) | one farm field and a small town; about 60 x 40 m of field in our build | about 14 minutes a day, about 100 minutes for 7 days | clearing, tilling, planting, watering, the shipping bin, the seed shop, first villagers, sleep and the bedtime |
| 2 | Rest of the first spring: cave floors 1-39 opened (cave, earth-and-stone floors) | 40 small floors, a lift every 5 | about 5 hours (21 days) | weapons and health, slimes, crawlers and bats, ores, the first festival, fishing |
| 3 | First summer: cave floors 40-79 (cave, frozen floors) (memory) | 40 floors | about 6.5 hours | colder-floor monsters, summer crops, animals in a coop or barn |
| 4 | First fall: cave floors 80-120 (cave, lava floors) (memory) | 41 floors, the last a reward floor | about 6.5 hours | fire monsters, shooters, the cave bottom, machines and kegs |
| 5 | First winter: no field crops; the town, foraging, the hall bundles and friendships (village) | the whole map | about 6.5 hours | winter forage, finishing hall rooms, heart events, a winter festival |
| 6 | Year two onward: the harder desert cave and the island the hall opens (desert, island) | endless cave floors, a second map | tens of hours (memory) | flying and fire monsters, deeper rewards, marriage and children |

**Unit 1 for our build**: unit 1, the first week of spring on a farm next to a village: a field about 60 x 40 m and a town square of 8 homes, 7 days of about 14 minutes each (about 100 minutes; day 1 alone is a 14-minute playable slice).

## 5. Everything with AI

Single player: townspeople, animals, monsters, merchants. Grouped by pattern; numbers are from the wiki summaries unless marked (memory).

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Villagers (about 30 named, 12 marriageable) | Follow a daily schedule between places by hour, day and weather (memory); talk gives 20 points; gifts per section 2; more hearts unlock short scenes; a birthday per person | New townsfolk from people bodies: `h_farmer`, `h_builder`, `h_healer`, `s_granny`, `s_chef`, `s_pupil`, `s_gent`, `s_worker`, `s_maid`, `s_flat` |
| A2 | Marriageable spouse | After marriage lives on the farm; does chores, speaks on the day; 14-heart meter | Same rule with `h_explorer`, `s_cowboy` etc. |
| A3 | Shop owners | Open at set hours on set days (memory); sell seeds, tools; closed on holidays | `s_chef`, `s_pirate` at stalls (`market_stall`) |
| A4 | Cave slimes | Hop toward the player in a floor; split or weak (memory) | `slime`, `spore_puff` |
| A5 | Cave bats, flyers | Fly at you; fast and erratic (memory) | `bat`, `wasp_swarm`, `fire_sprite` |
| A6 | Cave crawlers, bugs | Slow melee, armour on some (memory) | `giant_beetle`, `scorpion`, `rat` |
| A7 | Cave skeletons / shooters | Walk and fire at range (memory) | `skeleton_warrior`, `goblin` |
| A8 | Cave ghosts | Float through walls (memory) | `ghost`, `wraith` |
| A9 | Fire / lava monsters | Fiery flyers and walkers on the deep floors (memory) | `imp`, `fire_sprite`, `ice_elemental` |
| A10 | Infested floor | Group of one kind; ladder appears when all dead (summary) | Same rule, spawn group rule |
| A11 | Farm animals | Walk in their building and yard; give goods daily after feeding; friendship rises by petting (memory); will not die (summary) | `goat`, `woolly`, `bird`, `boar`, `snow_slider` |
| A12 | Pet dog or cat | Wanders the farm, follows now and then (memory) | `wolf` pup shape, `rat` as small pet |
| A13 | Wild fish | Appear by place, season, time and weather; timing bar (memory) | `fish`, `snake`, `crab`, `jellyfish` |
| A14 | Wild birds, crows | Steal or eat crops unless a scarecrow stands in range (memory) | `bird`, `bat` and `scarecrow` prop |
| A15 | Traveling merchant and other visitors | Appear on some days at set spots (memory) | `s_gent`, `s_pirate` |
| A16 | Festival crowds and mini-game staff | Gather on festival days (memory) | Same people |
| A17 | Boss-like deep floors | Few big enemies per floor (memory) | `stone_golem`, `armoured_ogre` |

Count: 17 rows, covering all roster patterns (no huge roster, so under the 20-pattern rule). Mechanics are kept; looks all differ from the original.

## 6. Goals and achievements

- **Goal**: no fixed end; main aims are to restore the hall, grow the farm into profit, level skills, befriend or marry someone, and delve the mine.
- **Win**: no win screen; finishing the hall (or its shop alternative) is the nearest thing to an ending.
- **Lose**: nothing ends the game; a night out costs money and a knock-out in the cave costs money and items.

**Unit 1 must-complete** (each one a check can tell is done):
- Clear 20 weeds, stones or branches off the farm field.
- Till, plant and water 15 seeds on day 1.
- Harvest the first crop and put it in the shipping bin.
- Talk to 5 different villagers.
- Buy one packet of seeds at the shop.
- Sleep in the bed before 2:00 on each of the 7 days.

Achievement kinds:
1. First crop harvested.
2. Ship ten crops in one day.
3. Finish a season.
4. Finish the first year.
5. Level any skill to 5 / to 10.
6. Reach the first mine lift / floor 40 / floor 120.
7. Catch ten kinds of fish.
8. Befriend any villager to 8 hearts.
9. Give a loved gift.
10. Marry.
11. Complete a hall room.
12. Complete all 30 bundles' worth of our version.
13. Own five animals.
14. Upgrade a tool to a top tier.
15. Earn a large sum.
16. Pass out only once in a year.
17. Complete every request on the board in a week.
18. Cook a dish for the first time.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name "Stardew Valley", "Pelican Town", the town and character names | New game name from the record, our own town and villagers |
| Every villager, their schedules, gift tastes, dialogue and events | New people from `h_*` / `s_*` bodies, our dialogue |
| The farm layouts, mines map, desert and island maps | Generated and hand-placed layouts in our style |
| Bundle lists, bundle names, room names | Our own "task rooms" built from kinds (collect crops, fish, minerals, ...) |
| Specific crop, fish, monster, item and recipe lists | Our own lists of generic kinds (grain, root, fruit; small fish, big fish...) |
| The corporate rival shop route | A "chain store" alternative with our own name |
| Music, sound, art, festival events | New loops and original events |
| Monster designs, pet looks | Existing models from section 5 |

Not-allowed list for a building agent:
- the names Stardew Valley and Pelican Town, any villager, shop, or place name;
- any dialogue, gift list, bundle list, item or recipe list, event, festival or map layout;
- the exact art and music; and the corporate alternative as written.

## 8. Match against what we already have

Base: the walking sim with `"top_down"`, `"clock"` (seasons, weather, calendar), `"life"` (residents), `"pack"` (bag, wallet, shops), `"combat"`, `"character"` and `"run"` (cave floors) (rescored 30 Nov 2026 against WHAT_WE_HAVE). Crops, tilling and crafting exist only in the block sandbox, so they score at most 50 here; the block sandbox has no top-down camera.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Four-season calendar of 28 days | world clock `seasons`, `season_days` 28 | 90 | as is |
| M2 Day clock with bedtime and pass-out | world clock; housing bed as the wake point | 60 | a 2:00 pass-out with a money cost is new |
| M3 Energy bar | character `meters` (energy), `Stance::spend` | 55 | per-tool costs and the exhausted state are new |
| M4 Health and hurt | walking-sim combat health, KO and respawn | 75 | the knock-out costs nothing yet |
| M5 Weather | clock `weather` states by season | 50 | rain watering crops is new; looks only |
| M6 Clearing land and tilling | block sandbox hoe only | 40 | move to the walking sim |
| M7 Crops and watering, seasons | block sandbox wheat in 4 stages | 30 | crops in the walking sim, water and season rules |
| M8 Regrowing crops | none | 15 | Reset growth stage |
| M9 Animals and products | `farm` stand-in: produce when walked up to | 75 | feeding is new |
| M10 Machines (furnace, kegs) | factory_logistics machines with recipes and times | 65 | placed by hand, no belts |
| M11 Tools and upgrades | pack shop, character `gear` | 40 | tool tiers with area effects are new |
| M12 Skills with levels and professions | character build `skills`, `xp` by stat, `classes` | 80 | five skills as data, a pick at 5 and 10 |
| M13 Mine of 120 floors with lifts | roguelike `run` floors with stairs | 55 | lifts and no permadeath are new |
| M14 Combat, weapons, crit | walking-sim combat, melee weapons as data, `critical_hits` | 85 | data |
| M15 Fishing mini-game | fishing_minigame (screen mode) | 70 | cast from the walking sim's shore is new |
| M16 Foraging | pack `pickups`, `collectibles` | 60 | seasonal spawning is new |
| M17 Friendship hearts, talk, gifts | npc_life_sim chat, gifts, hearts | 90 | numbers as data |
| M18 Marriage and family | life `arrives` by hearts (moving in) | 30 | marriage and children are new |
| M19 Shipping bin and shops | pack shops buy and sell, wallet | 80 | the overnight bin is a small add |
| M20 Hall bundles | quests with `have` objectives and rewards | 60 | the bundle screen is new |
| M21 Festivals | calendar `events` ("... TODAY") | 50 | the festival itself is new |
| M22 Inventory (12 to 36) | pack `slots` | 85 | grow the slots by upgrade |
| M23 Save on sleep | save slots, `point` rule at the bed | 80 | as is |
| M24 Day/night light | world clock sky in the walking sim | 85 | as is |
| M25 Pause | pause menu | 80 | Works |
| M26 Crafting | block sandbox crafting; adventure `recipes` combine | 35 | a recipe list in the walking sim |
| M27 Cooking | adventure `recipes`; character `abilities` effects | 40 | a kitchen and buff dishes are new |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Villagers with schedules | npc_life_sim `schedule` by hour, paths | 90 | as is |
| A2 Spouse and chores | life resident moving in | 20 | chores are new |
| A3 Shop owners with hours | pack stall `at` + life schedule | 60 | a shut shop is new |
| A4 Cave slimes | `slime` in walking-sim combat | 85 | Data change |
| A5 Cave bats and flyers | nav `movers` fly | 65 | erratic flight is new |
| A6 Crawlers and bugs | `giant_beetle` hostile climber | 80 | Data change |
| A7 Shooters | `skeleton_warrior` ranged | 85 | Data change |
| A8 Ghosts through walls | none (no wall pass) | 25 | New trait |
| A9 Fire/lava monsters | `voidling_small`, `shadow_hound` Kilnlands | 70 | Data change |
| A10 Infested-floor group rule | `room_clear` opens a door with `clear:<room>` | 80 | stairs piece with the flag |
| A11 Farm animals | `farm` stand-in (goat, boar, bird) | 75 | daily care is new |
| A12 Pet | squad ally that follows | 60 | wander-at-home is new |
| A13 Fish | fishing kinds by cast distance | 60 | by place, season and weather is new |
| A14 Crop-eating birds, scarecrow | none | 5 | New |
| A15 Traveling merchant | life `arrives` / `leaves`, pack stall | 60 | on set weekdays |
| A16 Festival crowds | life schedules on a calendar day | 45 | gathering spot per event |
| A17 Deep bosses | boss_phases from any kind | 85 | data |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Farm map and town | fixed level + life starter village, `housing` | 60 | the farm lot and town layout by hand |
| F2 Fixed camera top-down | top_down_mode | 90 | as is |
| F3 Area map with exits | level chain, `rooms` | 50 | edges back and forth are new |
| F4 Mine floors | roguelike floors with stairs | 70 | |
| F5 Social tab | life HUD for the nearest resident | 40 | a full list screen is new |
| F6 Calendar and clock panel | clock HUD line "Day 3, autumn 1, 14:05, rain" | 80 | as is |
| F7 Achievements | per-base achievement kinds (`/ev/friend_up`, `/ev/caught`...) | 75 | farm stats are new |
| F8 TV picture fit | 276 x 191 picture | 65 | Large tiles needed |
| F9 Sound and music | 54 sounds, two loops, ambience garden | 65 | Reuse |
| F10 Auto-player | walking-sim bot: residents, shops, combat, fishing | 60 | farming goals are new |
| F11 Character look | `s_farmer`, `h_farmer` bodies | 85 | Reuse |
| F12 Farm buildings (barn, coop, silo) | models `barn`, `chicken_coop`, `silo` | 85 | Reuse models; building placement new |

Counts: mechanics 27 + AI 17 + features 12 = 56 rows. At 80 or more: 19 of 56 (34%): M1, M12, M14, M17, M19, M22, M23, M24, M25, A1, A4, A6, A7, A10, A17, F2, F6, F11, F12 (was 7 of 54, 13%, before the 30 Nov 2026 rescore).

## 9. To build (everything under 80)

### Code
1. Crops in the walking sim: tilled tiles, seeds, watering, growth by day and season, regrow, rain waters (lifts M5 50, M6 40, M7 30, M8 15, F10 60).
2. Energy and the day's end: per-tool energy, exhausted state, 2:00 pass-out with a cost (lifts M2 60, M3 55, M4 75).
3. Cave floors with lifts and no permadeath, erratic flyers, ghosts through walls (lifts M13 55, F4 70, A5 65, A8 25).
4. Marriage, spouse chores, festivals with a gathering (lifts M18 30, A2 20, M21 50, A16 45).
5. Crafting and cooking lists in the walking sim, tool tiers (lifts M26 35, M27 40, M11 40).
6. Animal feeding, crows and scarecrows, a home pet (lifts M9 75, A11 75, A14 5, A12 60).
7. Fishing from the shore by place and season; bundles screen; social tab; shop hours (lifts M15 70, A13 60, M20 60, F5 40, A3 60, A15 60).
8. Farm and town layout, area exits (lifts F1 60, F3 50).

### Model / art
- Crops (several stages each), tilled soil, tool icons, seasonal tree sets, house interiors, fish set.
- picture wanted: a mock of the 276 x 191 screen with a top-down farm tile, clock and energy bar, to settle readability.
- Music: a new loop per season.

## 10. Not verified

- 30 Nov 2026 deepen pass: one web search (search summary of the stardewvalleywiki.com Time and Day Cycle pages, a ginx.tv article and a Steam forum thread): 7 real seconds per 10 game minutes (9 in the desert cave), so a day is about 14 minutes and a season about 6.5 hours. Added: the unit table and unit 1 line in section 4, Goal/Win/Lose and the unit 1 must-complete list in section 6, Crafting and Cooking in section 2 (M26, M27), bracket ids on 19 section 2 names. New (memory) marks: the cave's frozen and lava sections at floors 40 and 80, the year-two minutes, crafting and cooking details. Rescored 48 section 8 rows (13% -> 34%): the world clock with seasons and weather, npc_life_sim, pack shops, character build, walking-sim combat, boss phases, roguelike floors, fishing, farm animals and top_down_mode now exist; the base moved from the block sandbox to the walking sim (crops stay sandbox-only).
- Looked up: Wikipedia (2016 Windows release, four 28-day seasons, bundles, skills, mining, marriage to 1 of 12, multiplayer added later, farm types); search summaries of stardewvalleywiki.com for energy (270 start, +34, 508 cap), passing out (sources disagree), friendship (250 per heart, 10/14 hearts, 20 per talk, -2 ignored, gifts 1 a day 2 a week, loved +80, liked +45, birthday x8, winter x5), mines (120 floors, lift every 5, ladder rule, stairs at mining 2), bundles (6 rooms, 30 bundles, unlock after 2/3/4), skills (5, 10 levels, professions at 5 and 10), a guide that says 2:00 passing out and 1,000 gold.
- The wiki itself refused reads (403); no number was read on the page, only in summaries.
- Still from memory: the 6:00 start, day length in real minutes, health values, weather, crop days, animal friendship, tool tiers, festival list, fishing mini-game, villager schedules, monsters per depth, weapon numbers, inventory size growth, save timing, deep cave and boss details, shop hours.
- The 80+ count in section 8 was recounted by hand: 7 of 54.
- Scores are from WHAT_WE_HAVE only; no project code was opened. Whether the sandbox could take a top-down camera is untested.
