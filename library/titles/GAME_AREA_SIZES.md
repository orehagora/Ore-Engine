# Playable area sizes by game

Use this reference in the Planning phase when sizing the first area and each later map, region, level, board, or course. These are Ore build targets for original layouts. Rows still say "first slice" for the first area of the plan; there is no early playable build. Use the [slice guide](PLAYABLE_SLICES.md) to order the areas and the [area catalogue](GAME_AREAS.md) to identify the kinds of playable space.

## How to apply a size

- Read the first-area target and the full-game sizing rule before making a build sheet. For a set of separate areas, apply the rule to each playable unit and record its actual footprint, route length, tile count, or screen count in the brief. An authored map can vary within the band to fit its routes and pacing.
- Use **1 Ore world unit per metre** for geometry. Enter 120 × 110 m as X/Z spans of 120 × 110 units and 2 × 2 km as 2,000 × 2,000 units. Metre pairs are horizontal playable spans unless a row specifies height. Area in km² describes the overall footprint. Route length follows the playable path or the centreline of a lap.
- For physical grid maps, multiply the cell counts by the level's cell size to get Ore units. The side-view tile record defaults to 1 unit per cell, while the room-layout importer uses 2-unit cells. For rooms, use the clear playable footprint and add walls and gaps separately. For side-view estimates given in screens, the default Ore camera covers about 15 × 10 units at the player plane at the 276 × 191 aspect ratio. Multiply along the scroll axis for a linear run and size branches or stacked screens separately. Use the configured camera and screen bounds if the title overrides these defaults. Boards and rhythm charts use cells, nodes, or lanes.
- **Reference data** identifies a sourced dimension or a calculation from game data. **Existing layout** identifies a measured Ore layout. **Design target** identifies a provisional scale built from the title's Ore area description or layout. A later original-game measurement can refine a design target. A layout envelope can include gaps between terrain pieces and does not measure the amount of walkable ground.
- Check the area in play. Record the time from start to the first area's milestone and the time along a major route with no combat or menus. Exclude scenery beyond playable bounds. For stacked levels, record playable floors and height separately where they affect traversal.

## Valorant

The source figures use the span between the lowest and highest horizontal callout coordinates on each map, converted from centimetres to metres and rounded. Callouts are landmarks, so their envelope is a lower bound on the actual span and excludes any playable space beyond the outermost markers. The median in this sample is about **103 × 105 m** on the two game axes. Use **120 × 110 m** for the first two-site map, with the full pool spanning compact through broad maps. Riot's map descriptions establish the different pacing and site structures. [Riot map guide](https://playvalorant.com/en-gb/maps/) · [Unreal distance units](https://dev.epicgames.com/documentation/en-us/unreal-engine/units-of-measurement-in-unreal-engine)

| Ore slot | Reference callout span | Ore playable envelope |
| --- | --- | --- |
| 1. First-slice two-site map | 118 × 98 m, [Ascent data](https://valorant-api.com/v1/maps/7eaecc1b-4337-bbf6-6ab9-04b8f06b3319) | 120 × 110 m |
| 2. Compact map | 105 × 90 m, [Split data](https://valorant-api.com/v1/maps/d960549e-485c-e861-8d71-aa9d1aed12a2) | 115 × 100 m |
| 3. Three-site map | 101 × 101 m, [Haven data](https://valorant-api.com/v1/maps/2bee0dc9-4ffe-519b-1cbd-7fbe763a6047) | 120 × 120 m |
| 4. Broad map | 145 × 131 m, [Bind data](https://valorant-api.com/v1/maps/2c9d57ec-4431-9c5e-2939-8f9ef6dd5cba) | 155 × 145 m |
| 5. Long-axis map | 95 × 115 m, [Icebox data](https://valorant-api.com/v1/maps/e2ad5c54-4114-a870-9641-8ea21279579a) | 105 × 130 m |
| 6. Narrow three-site map | 83 × 114 m, [Lotus data](https://valorant-api.com/v1/maps/2fe4ed3a-450a-948b-6d6b-e89a78e680a9) | 95 × 130 m |
| 7. Mid-sized map | 98 × 101 m, [Sunset data](https://valorant-api.com/v1/maps/92584fbe-486a-b1b2-9faa-39b0f486b498) | 110 × 115 m |
| 8. Wide two-site map | 116 × 109 m, [Pearl data](https://valorant-api.com/v1/maps/fd267378-4d1d-484f-ff52-77821ed10dc2) | 130 × 120 m |

### Accepted Ore tactical maps

These 13 layouts are in the [Ore tactical rotation](../build_plans/TACTICAL_MAP_ROSTER.md). Walking-surface spans are approximate X/Z bounds calculated from each coordinate guide’s floor polygons and rotated panels. The bounds include internal gaps. The editor grid gives the full authoring envelope. Both columns are in Ore units.

| Map | Walking-surface span | Editor grid X/Z |
| --- | --- | --- |
| [Cinder Exchange](../build_plans/games/cinder_exchange.md) | 131 × 94 | 144 × 108 |
| [Freight Junction](../build_plans/games/freight_junction.md) | 110 × 102 | 124 × 132 |
| [Elevator Works](../build_plans/games/elevator_works.md) | 75 × 120 | 88 × 132 |
| [Bellows Court](../build_plans/games/bellows_court.md) | 117 × 97 | 140 × 112 |
| [Glacier Relay](../build_plans/games/glacier_relay.md) | 113 × 111 | 128 × 124 |
| [Saltpan Array](../build_plans/games/saltpan_array.md) | 180 × 83 | 196 × 96 |
| [Spindle Basin](../build_plans/games/spindle_basin.md) | 136 × 121 | 152 × 136 |
| [Glass Orchard](../build_plans/games/glass_orchard.md) | 114 × 96 | 128 × 116 |
| [Reservoir Steps](../build_plans/games/reservoir_steps.md) | 135 × 105 | 148 × 120 |
| [Pottery Mile](../build_plans/games/pottery_mile.md) | 132 × 105 | 148 × 120 |
| [Trestle Vault](../build_plans/games/trestle_vault.md) | 127 × 107 | 140 × 124 |
| [Foundry Row](../build_plans/games/foundry_row.md) | 137 × 104 | 152 × 120 |
| [Floodline Station](../build_plans/games/floodline_station.md) | 102 × 84 | 116 × 100 |

## Minecraft

**Infinite horizontal world generation** is the Ore target. Stream terrain as the player travels from the first slice onward. Use a **2 × 2 km spawn validation window** to check that three overworld biomes, a deep cave route, and a reachable Nether-style gateway are available early. Start with a **128-block surface-to-deep-cave vertical budget** for the slice. These are validation targets and the world continues past the window. The full game still streams horizontally and adds six overworld biomes in total, mineshafts, a stronghold-equivalent path to the End, and the complete Nether- and End-style realms. Check the End arrival and boss zone as a **250 × 250 m** local play area before testing its surrounding generation. [Minecraft Education world settings](https://education.minecraft.net/lessonsupportfiles/7073388268974764-Intro%20to%20Python%20AZNB.pdf) · [Ore realm data](../../game/sandbox/realms.json)

## Skyrim

Use **about 37.1 km²** of playable exterior world for the full base-province target. The commonly cited estimate comes from a community comparison of the world maps using exterior cell scale and excludes separate interiors and expansion worlds. The Ore target applies to the original province's design scale. [Skyrim world-area calculation](https://gaming.stackexchange.com/questions/39338/how-large-is-skyrim)

For the first slice, budget a **120 × 90 m** fort envelope across the escape spaces inside, plus a **2.5 × 1.5 km** connected exterior containing the fort exit, route, nearby city, and countryside. Put the city inside that exterior budget, with a **400 × 350 m** city envelope. These are Ore layout targets within the full province. For additional areas, start with **250–500 m across per city**, **80–180 m across per fort**, and **80–180 m across per dungeon floor**. Count interiors separately and keep the exterior total near 37.1 km².

## Ratchet & Clank

Use the **2002 PS2 game**, which has **19 playable level records** including the opening and finale on Veldin and the separate orbital levels. The reference identifies the stages by level ID. The original playable metre spans are unverified. The first value comes from the traced Ore layout and the rest are individual provisional build sizes based on each stage's scope. They cover its playable landing site, mission routes, and arenas. [Disc level IDs](https://github.com/re-rac/rerac2/blob/main/docs/plan/game_state.md#6-levels-and-the-ship-menu) · [OpenRAC collision extraction](https://github.com/OpenRAC/OpenRAC/blob/master/editor/README.md) · [First Ore layout](../layouts/games/ratchet_and_clank.v2.json)

| ID | Stage reference | Ore playable envelope | What to size within it |
| --- | --- | --- | --- |
| 0 | Veldin, opening | 123 × 122 m | First slice. Landing, opening traversal, and encounter clearings. |
| 1 | Novalis, Tobruk Crater | 250 × 210 m | Landing, settlement route, and separate low route. |
| 2 | Aridia, Outpost X11 | 280 × 220 m | Open flats and branches for traversal objectives. |
| 3 | Kerwan, Metropolis | 320 × 240 m | Street and elevated routes, with stacked areas counted separately. |
| 4 | Eudora, Logging Site | 200 × 160 m | Forest approach, industrial clearings, and machinery. |
| 5 | Rilgar, Blackwater City | 340 × 270 m | City routes and racing course. Use a 450–650 m lap within the envelope. |
| 6 | Nebula G34, Research Station | 220 × 160 m | Station wings, connecting passages, and encounter rooms. |
| 7 | Umbris, HQ | 230 × 160 m | A directed obstacle route and a final encounter space. |
| 8 | Batalia, Fort Krontos | 310 × 220 m | Battle approaches, fort area, and traversal branch. |
| 9 | Gaspar, Depot | 310 × 250 m | Industrial routes and separated platforms with vertical transitions. |
| 10 | Orxon, Refinery | 280 × 250 m | The shared refinery plus spaces accessed on a later visit. |
| 11 | Pokitaru, Resort | 350 × 300 m | Shore route and navigable water. Keep air combat within a separate 600 × 600 m flight envelope. |
| 12 | Hoven, Bomb Factory | 230 × 200 m | Factory path and outdoor encounter spaces. |
| 13 | Oltanis Orbit, Gemlik Base | 280 × 200 m | Base approach and structure. Reserve 700 × 700 m for the separate flight phase. |
| 14 | Oltanis, Gorda City | 340 × 260 m | Broken urban routes and vertical traversal. |
| 15 | Quartu, Robot Plant | 260 × 210 m | Interior route with a larger arena for the alternate-scale encounter. |
| 16 | Kalebo III, Gadgetron Site | 360 × 280 m | Hub and traversal branches. Use a 500–700 m race lap. |
| 17 | Veldin Orbit, Drek's Fleet | 260 × 180 m | Ship corridors and deck encounters. |
| 18 | Veldin, finale | 310 × 250 m | Expanded finale zone including the approach and boss space. |

Use the stage collision and gameplay route boundaries to confirm original measurements if the 2002 level data becomes available. Separate traversal surfaces and flight areas before comparing extents. An engine unit requires a calibrated conversion before reporting metres.

## Gran Turismo

Size each lap along its centreline. Use the original PlayStation game as the reference, with the documented lap lengths rounded into Ore targets. Reverse events use the same lap length. The benchmarks come from two contemporaneous player guides. The two lengths without published values in those guides are provisional. [1997 circuit list and lengths](https://gamefaqs.gamespot.com/ps/197468-gran-turismo/faqs/3911) · [Independent track guide](https://gamefaqs.gamespot.com/ps/197468-gran-turismo/faqs/3909)

| Ore circuit | PlayStation reference length | Ore centreline |
| --- | --- | --- |
| First-slice speed circuit | High Speed Ring, 3.100 km | 3.1 km |
| Mountain circuit | Trial Mountain, 3.979 km | 4.0 km |
| Short road circuit | Grand Valley East, 3.025 km | 3.0 km |
| Short street circuit | Clubman Stage Route 5, 2.466 km | 2.5 km |
| Technical circuit | Autumn Ring, 2.950 km | 3.0 km |
| Wooded circuit | Deep Forest, 3.580 km | 3.6 km |
| Night street circuit | Special Stage Route 5, 3.776 km | 3.8 km |
| Long road circuit | Grand Valley, 4.960 km | 5.0 km |
| Long city circuit | Special Stage Route 11, 4.894 km | 4.9 km |
| Starter short layout | Autumn Ring Mini | 1.5 km design target |
| High-speed test oval | Test Course | 3.2 km design target |

## Other sourced scales

The title index uses these where the source gives a meaningful comparable measure. First slices inside these worlds are Ore build targets.

| Title | Reference scale |
| --- | --- |
| Battle Chess | Use the standard **8 × 8** chessboard. [FIDE laws](https://handbook.fide.com/chapter/e012023) |
| DayZ | Chernarus **230 km²**, Livonia **168 km²** as listed by Bohemia. [Publisher listing](https://store.steampowered.com/app/221100/) |
| Elite Dangerous | Frontier uses a **1:1 Milky Way** with about **400 billion star systems**. Use that scale basis for generated space and size the starter system in travel legs. [Publisher listing](https://store.steampowered.com/app/359320/) |
| Factorio | Generated map limit **2,000,000 × 2,000,000 tiles**, using chunks of 32 × 32 tiles. [Factorio map structure](https://wiki.factorio.com/Map_structure) |
| FIFA 23 and Pro Evolution Soccer 6 | Use **105 × 68 m** as the target pitch within IFAB's **100–110 × 64–75 m** international range. [IFAB field dimensions](https://www.theifab.com/laws/latest/the-field-of-play/) |
| John Madden Football | **120 × 53⅓ yd** including end zones. [NFL field facts](https://static.clubs.nfl.com/image/upload/v1772778538/hof/aphhdf2rw4nhgi7hhwst.pdf#page=9) |
| Just Cause 2 | Approximately **1,036 km²**, converted from the publisher's 400 square miles. [Publisher listing](https://store.steampowered.com/app/8190/Just_Cause_2/) |
| NBA 2K11, NBA Jam, and NBA Street | Use the **94 × 50 ft** court baseline for the full-court titles, and apply its half-court proportions to street venues. [NBA court dimensions](https://official.nba.com/rule-no-1-court-dimensions-equipment/) |
| No Man's Sky | The developer describes a seed-generated universe and announced a **64-bit planet space** at launch. Use streamed systems and size individual bodies by radius. [Hello Games technical scale description](https://www.nomanssky.com/2014/08/no-mans-sky-at-gamescom/) |
| PUBG: Battlegrounds | **8 × 8 km** for Erangel and other large maps. Small formats are **4 × 4 km** (Sanhok), **3 × 3 km** (Paramo), and **2 × 2 km** (Karakin). [PUBG developer map categories](https://pubg.com/en/news/10878) |
| Rocket League | Standard arena **8,192 × 10,240 × 2,044 Unreal units**, from the two wall offsets and ceiling. Use approximately **82 × 102 m** of playing field and **20 m** vertical clearance as Ore targets. [RLBot coordinate reference](https://wiki.rlbot.org/v5/botmaking/useful-game-values/) |
| Rust | A **4,500-unit** world is a published reference configuration. Use a **4.5 × 4.5 km** target for the full generated world. [Facepunch world-size notes](https://rust.facepunch.com/changelist/3868) |
| Satisfactory | **30 km²** of explorable terrain. [Publisher listing](https://store.steampowered.com/app/526870/Satisfactory/) |
| Terraria | World presets of **4,200 × 1,200**, **6,400 × 1,800**, and **8,400 × 2,400 tiles**. Use the small preset for the first complete world. [Terraria world-size table](https://terraria.wiki.gg/wiki/World_size) |
| The Long Dark | The developer reported **55 km²** of playable world after adding Blackrock. Use that survival-world milestone as the scale target. [Hinterland survival update](https://www.thelongdark.com/survival-update-december-2021/) |
| Vintage Story | The default generated extent is **1,000,000 × 1,000,000 blocks**. [Vintage Story world-generation presets](https://wiki.vintagestory.at/Game_Modes) |

## Title index

The index covers all 448 titles in the Ore queue and the separate base Rebirth entry. It gives a starter size and a later-area rule or full-world envelope. Where a row gives a range, choose a value for each playable map in its build brief. Rows with reference data link to their evidence. Other values are approximate Ore build targets.

- **Finite** means a bounded playable level, arena, course, or continuous world. It includes bounded maps generated per seed or run.
- **Streamed regions** means the playable local areas have a size target within a larger streamed world, globe, or space network. Use local coordinates for those areas.
- **Board or screen** means the primary playfield is bounded in cells, lanes, nodes, or viewports.
- **Endless** uses a viewport, reusable segment, or validation region in place of a total world footprint.
- **No spatial map** uses an interface or scene count as its scope. Its world dimensions are NA.

For breakdowns with a numbered area list, see [size targets for individual areas](PLAYABLE_AREA_UNITS.md).
For checked source maps, use the [individual finite map register](finite_map_sizes.json) to look up the map name, edition, approximate Ore dimensions, and evidence.

<!-- TITLE INDEX START -->

### 0–9 and A–C

| Game and Ore starting layout | Map bounds | First playable slice | Full game or later-area size | Basis |
| --- | --- | --- | --- | --- |
| [1080° Snowboarding](../layouts/games/1080_snowboarding.json) | Finite | One downhill route of 700 m, 20–45 m wide | 0.7–1.8 km per downhill route, with vertical drop specified | Design target |
| [20 Minutes Till Dawn](../layouts/games/20_minutes_till_dawn.json) | Finite | One 120 × 90 m arena | 30–120 m across per arena, with vertical tiers measured separately | Design target |
| [3D Pinball for Windows: Space Cadet](../layouts/games/3d_pinball_for_windows_space_cadet.json) | Finite | One table with a 0.55 × 1.1 m playfield target | One table of that size with the full suite of table missions | Design target |
| [A Short Hike](../layouts/games/a_short_hike.v2.json) | Finite | 270 × 270 m island envelope including the summit route | One 270 × 270 m island envelope with side trails and landmarks | Existing layout |
| [Ace Combat 04: Shattered Skies](../layouts/games/ace_combat_04_shattered_skies.json) | Finite | One 16 × 16 km air mission | 16–35 km across per mission and a 0–8 km flight altitude band | Design target |
| [Advance Wars](../layouts/games/advance_wars.json) | Finite | One 15 × 15-tile scenario | 12–30 tiles per side per scenario | Design target |
| [AdVenture Capitalist](../layouts/games/adventure_capitalist.json) | No spatial map | One complete screen or board | NA for world dimensions. Use the title’s interface or scene count. | Design target |
| [Age of Empires II](../layouts/games/age_of_empires_ii.json) | Finite | One 64 × 64-tile scenario | 48–128 tiles per side per scenario | Design target |
| [Alien Swarm](../layouts/games/alien_swarm.json) | Finite | One stage with a 150 × 50 m envelope | 120–300 m of primary route per mission, with separate encounter spaces | Design target |
| [Alien: Isolation](../layouts/games/alien_isolation.json) | Finite | One 120 × 90 m starting region | 8–18 linked spaces per region, 25–80 m across per major space | Design target |
| [Alone in the Dark](../layouts/games/alone_in_the_dark.json) | Finite | 18 connected spaces in one opening area | 6–18 rooms per chapter or floor, each 5–25 m across where physical scale applies | Design target |
| [Amnesia: The Dark Descent](../layouts/games/amnesia_the_dark_descent.json) | Finite | 17 connected spaces in one opening area | 6–18 rooms per chapter or floor, each 5–25 m across where physical scale applies | Design target |
| [Among Us](../layouts/games/among_us.json) | Finite | One 80 × 40 m match or mission map | 80–200 m across per separate map | Design target |
| [Angry Birds](../layouts/games/angry_birds.json) | Finite | One puzzle spanning 2 camera widths | 1–3 camera widths per puzzle | Design target |
| [Animal Crossing](../layouts/games/animal_crossing.json) | Finite | 300 × 300 m for the homestead and first services | 0.5–1 km² for the town and outlying activity areas, with interiors measured separately | Design target |
| [Anno 1800](../layouts/games/anno_1800.json) | Finite | One 1 × 1 km island | 0.5–4 km² of land per island, with water or air travel recorded separately | Design target |
| [Antichamber](../layouts/games/antichamber.json) | Finite | A 60 × 60 m hub with a 180 × 70 m first destination | 100–300 m across per destination, sized separately from the hub | Design target |
| [Apex Legends](../layouts/games/apex_legends.json) | Finite | One 2 × 2 km complete match map | 4–8 km per side per large match map, with smaller 2 × 2 km formats sized separately | Design target |
| [ARK: Survival Evolved](../layouts/games/ark_survival_evolved.json) | Finite | 2 × 2 km beach and inland starter region | One 48 km² design world including land and usable coastal water | Design target |
| [Armored Core](../layouts/games/armored_core.json) | Finite | One 120 × 100 m match or mission map | 80–200 m across per separate map | Design target |
| [Assassin's Creed](../layouts/games/assassin_s_creed.json) | Finite | One 600 × 600 m city district | 2–4 km² per city, with 0.25–0.6 km² per district | Design target |
| [Assassin's Creed IV: Black Flag](../layouts/games/assassin_s_creed_iv_black_flag.json) | Finite | A 2 × 2 km sea area with at least one landfall | 6–12 km across per sailing region, with islands and interiors sized separately | Design target |
| [Asteroids](../layouts/games/asteroids.json) | Board or screen | One complete screen or board | One screen or board per ruleset or puzzle | Design target |
| [Astro Bot](../layouts/games/astro_bot.json) | Finite | A 60 × 60 m hub with a 180 × 70 m first destination | 100–300 m across per destination, sized separately from the hub | Design target |
| [Baba Is You](../layouts/games/baba_is_you.json) | Finite | 10 × 10 tiles for an opening puzzle | 8–20 tiles per side per puzzle | Design target |
| [Back 4 Blood](../layouts/games/back_4_blood.json) | Finite | One stage with a 135 × 50 m envelope | 120–300 m of primary route per mission, with separate encounter spaces | Design target |
| [Balatro](../layouts/games/balatro.json) | Board or screen | One complete screen or board | One screen or board per ruleset or puzzle | Design target |
| [Baldur's Gate 3](../layouts/games/baldur_s_gate_3.json) | Finite | One 1 × 1 km starting region | 2–8 km² per major region, excluding separate interiors | Design target |
| [Banjo-Kazooie](../layouts/games/banjo_kazooie.json) | Finite | A 60 × 60 m hub with a 190 × 80 m first destination | 100–300 m across per destination, sized separately from the hub | Design target |
| [Battle Chess](../layouts/games/battle_chess.json) | Board or screen | One 8 × 8 square board | One 8 × 8 board per visual setting | [Reference scale and targets](#other-sourced-scales) |
| [Battlefield 1942](../layouts/games/battlefield_1942.json) | Finite | One 800 × 800 m combined-arms map | 0.6–2 km per side per match map, including playable sea or air approaches where relevant | Design target |
| [Bayonetta](../layouts/games/bayonetta.json) | Finite | One stage with a 140 × 50 m envelope | 120–300 m of primary route per mission, with separate encounter spaces | Design target |
| [Beat Saber](../layouts/games/beat_saber.json) | Board or screen | One chart with 4 note lanes and one 2–4 minute song | 4 note lanes per standard chart and 2–5 minutes per song by design | Design target |
| [Bejeweled](../layouts/games/bejeweled.json) | Board or screen | One 8 × 8 jewel grid | One 8 × 8 grid per standard mode | Design target |
| [Besiege](../layouts/games/besiege.json) | Finite | One 80 × 60 m arena | 30–120 m across per arena, with vertical tiers measured separately | Design target |
| [BioShock](../layouts/games/bioshock.json) | Finite | One 180 × 70 m district | 100–250 m across per connected district, with interiors on separate floors | Design target |
| [Blazing Angels: Squadrons of WWII](../layouts/games/blazing_angels_squadrons_of_wwii.json) | Finite | One 8 × 8 km flight area | 8–20 km across per flight mission, with altitude recorded separately | Design target |
| [Bloodborne](../layouts/games/bloodborne.json) | Finite | One 135 × 105 m starting region | 8–18 linked spaces per region, 25–80 m across per major space | Design target |
| [Bloons TD 6](../layouts/games/bloons_td_6.json) | Finite | One 60 × 55 m match or defence map | 1 complete map per ruleset, measuring every lane from spawn to objective | Design target |
| [Bomberman](../layouts/games/bomberman.json) | Finite | One 31 × 13-tile starter maze | One 31 × 13-tile maze per standard stage; use a 1-unit tile for a 31 × 13 Ore-unit envelope | Design target |
| [Bookworm](../layouts/games/bookworm.json) | Board or screen | One approximately 7 × 7-tile letter board | About 7 × 7 cells per board | Design target |
| [Borderlands](../layouts/games/borderlands.json) | Finite | One 1 × 1 km starting region | 2–8 km² per major region, excluding separate interiors | Design target |
| [Braid](../layouts/games/braid.json) | Finite | One stage of 6 camera screens | 6–18 screens per stage, or one scrolling viewport plus a timed course for autoscrollers | Design target |
| [Brawlhalla](../layouts/games/brawlhalla.json) | Finite | One 40 × 20 m arena | 30–120 m across per arena, with vertical tiers measured separately | Design target |
| [Breakout](../layouts/games/breakout.json) | Board or screen | One complete screen or board | One screen or board per ruleset or puzzle | Design target |
| [Brotato](../layouts/games/brotato.json) | Finite | One 60 × 60 m arena | 30–120 m across per arena, with vertical tiers measured separately | Design target |
| [Burnout 3: Takedown](../layouts/games/burnout_3_takedown.json) | Finite | One 1.5 km lap | 1–4 km of centreline per circuit, with the road width sized separately | Design target |
| [Buzz! The Music Quiz](../layouts/games/buzz_the_music_quiz.json) | No spatial map | One complete screen or board | NA for world dimensions. Use the title’s interface or scene count. | Design target |
| [Call of Duty 4: Modern Warfare](../layouts/games/call_of_duty_4_modern_warfare.json) | Finite | One stage with a 145 × 50 m envelope | 120–300 m of primary route per mission, with separate encounter spaces | Design target |
| [Call of Duty: Warzone](../layouts/games/call_of_duty_warzone.json) | Finite | One 2 × 2 km complete match map | 4–8 km per side per large match map, with smaller 2 × 2 km formats sized separately | Design target |
| [Candy Crush Saga](../layouts/games/candy_crush_saga.json) | Board or screen | One board in a 9 × 9-cell template | Up to 9 × 9 cells for standard boards; count cut-outs inside the template | Design target |
| [Cannon Fodder](../layouts/games/cannon_fodder.json) | Finite | One stage with a 115 × 115 m envelope | 120–300 m of primary route per mission, with separate encounter spaces | Design target |
| [Carmageddon](../layouts/games/carmageddon.json) | Finite | One 1 × 1 km driving district | 1–4 km² per district, with checkpoint route lengths recorded separately | Design target |
| [Castle Crashers](../layouts/games/castle_crashers.json) | Finite | One stage of 8 camera screens | 6–18 screens per stage, or one scrolling viewport plus a timed course for autoscrollers | Design target |
| [Castlevania 64](../layouts/games/castlevania_64.json) | Finite | One stage with a 135 × 55 m envelope | 120–300 m of primary route per mission, with separate encounter spaces | Design target |
| [Castlevania: Symphony of the Night](../layouts/games/castlevania_symphony_of_the_night.json) | Finite | One 150 × 80 m starting region | 8–18 linked spaces per region, 25–80 m across per major space | Design target |
| [Catan](../layouts/games/catan.json) | Board or screen | One 64 × 64-tile scenario | 48–128 tiles per side per scenario | Design target |
| [Celeste](../layouts/games/celeste.json) | Finite | One stage of 16 camera screens | 6–18 screens per stage, or one scrolling viewport plus a timed course for autoscrollers | Design target |
| [Centipede](../layouts/games/centipede.json) | Board or screen | One complete screen or board | One screen or board per ruleset or puzzle | Design target |
| [Chrome Dinosaur Runner](../layouts/games/chrome_dinosaur_runner.json) | Endless | One side-view viewport and a 15-unit opening segment | 15–30 Ore units of length per reusable obstacle segment; stream continuously | Design target |
| [Chrono Trigger](../layouts/games/chrono_trigger.json) | Finite | One 32 × 32-tile overworld sector and a 6-room dungeon | 32–64 tiles per side per sector and 6–16 rooms per dungeon | Design target |
| [Cities: Skylines](../layouts/games/cities_skylines.json) | Finite | One 2 × 2 km starting tile | Nine contiguous 2 × 2 km tiles for a 36 km² base build target | Design target |
| [Civilization](../layouts/games/civilization.json) | Finite | One 40 × 24-tile starter world | 40 × 24 to 128 × 80 tiles per world preset | Design target |
| [Clicker Heroes](../layouts/games/clicker_heroes.json) | No spatial map | One complete screen or board | NA for world dimensions. Use the title’s interface or scene count. | Design target |
| [Clubhouse Games: 51 Worldwide Classics](../layouts/games/clubhouse_games_51_worldwide_classics.json) | Board or screen | One complete screen or board | One screen or board per ruleset or puzzle | Design target |
| [Colossal Cave Adventure](../layouts/games/colossal_cave_adventure.json) | Finite | 30 connected spaces in one opening area | 6–18 rooms per chapter or floor, each 5–25 m across where physical scale applies | Design target |
| [Command & Conquer](../layouts/games/command_and_conquer.json) | Finite | One 64 × 64-tile mission | 48–128 tiles per side per campaign or skirmish map | Design target |
| [Commando](../layouts/games/commando.json) | Finite | One stage of 8 camera screens | 6–18 screens per stage, or one scrolling viewport plus a timed course for autoscrollers | Design target |
| [Conker's Bad Fur Day](../layouts/games/conker_s_bad_fur_day.json) | Finite | A 60 × 60 m hub with a 180 × 70 m first destination | 100–300 m across per destination, sized separately from the hub | Design target |
| [Contra](../layouts/games/contra.json) | Finite | One stage of 10 camera screens | 6–18 screens per stage, or one scrolling viewport plus a timed course for autoscrollers | Design target |
| [Cookie Clicker](../layouts/games/cookie_clicker.json) | No spatial map | One complete screen or board | NA for world dimensions. Use the title’s interface or scene count. | Design target |
| [Cooking Mama](../layouts/games/cooking_mama.json) | Board or screen | One complete screen or board | One screen or board per ruleset or puzzle | Design target |
| [Counter-Strike](../layouts/games/counter_strike.json) | Finite | One 120 × 100 m two-site map | 90–150 m across per objective map | Design target |
| [Crash Bandicoot](../layouts/games/crash_bandicoot.v2.json) | Finite | 118 × 24 m first corridor stage envelope | 110–240 m along each main path with 15–35 m cross span | Existing layout and design targets |
| [Crash Team Racing](../layouts/games/crash_team_racing.json) | Finite | One 750 m lap | 0.6–1.5 km per kart circuit | Design target |
| [Crazy Taxi](../layouts/games/crazy_taxi.json) | Finite | One 600 × 600 m starting district | 6–16 km² per continuous city, with separate interior footprints | Design target |
| [Crimson Skies](../layouts/games/crimson_skies.json) | Finite | One 8 × 8 km flight area | 8–20 km across per flight mission, with altitude recorded separately | Design target |
| [Crysis](../layouts/games/crysis.json) | Finite | One 1.5 × 1.5 km open mission block | 1–4 km² per open outdoor mission and 100–300 m across each indoor site | Design target |
| [Cuphead](../layouts/games/cuphead.json) | Finite | One boss screen and one 6-screen route | One to two screens per boss arena and 6–12 screens per platforming stage | Design target |
| [Cut the Rope](../layouts/games/cut_the_rope.json) | Board or screen | One complete screen or board | One screen or board per ruleset or puzzle | Design target |
| [Cyberpunk 2077](../layouts/games/cyberpunk_2077.json) | Finite | One 600 × 600 m starting district | 6–16 km² per continuous city, with separate interior footprints | Design target |

### D–H

| Game and Ore starting layout | Map bounds | First playable slice | Full game or later-area size | Basis |
| --- | --- | --- | --- | --- |
| [Dance Dance Revolution](../layouts/games/dance_dance_revolution.json) | Finite | One 4-panel pad and one song chart | 4 panels per singles chart, 8 across both pads for doubles, and 1.5–3 minutes per chart | Design target |
| [Dark Souls](../layouts/games/dark_souls.json) | Finite | One 180 × 110 m starting region | 8–18 linked spaces per region, 25–80 m across per major space | Design target |
| [Dauntless](../layouts/games/dauntless.json) | Finite | A 60 × 60 m hub with a 180 × 70 m first destination | 100–300 m across per destination, sized separately from the hub | Design target |
| [Day of the Tentacle](../layouts/games/day_of_the_tentacle.json) | Finite | 22 connected spaces in one opening area | 6–18 rooms per chapter or floor, each 5–25 m across where physical scale applies | Design target |
| [DayZ](../layouts/games/dayz.json) | Finite | 3 × 3 km coastal starter sector | 230 km² for the base reference world and 168 km² for a second world if in scope | [Reference data and targets](#other-sourced-scales) |
| [Dead Cells](../layouts/games/dead_cells.json) | Finite | One floor of 19 connected room units | 8–20 room units per floor, with large rooms using multiple units | Design target |
| [Dead or Alive Xtreme Beach Volleyball](../layouts/games/dead_or_alive_xtreme_beach_volleyball.json) | Finite | One 1 × 1 km island | 0.5–4 km² of land per island, with water or air travel recorded separately | Design target |
| [Dead Rising 2: Case Zero](../layouts/games/dead_rising_2_case_zero.json) | Finite | One 400 × 400 m starting town | 0.5–1 km² of continuous town, with interiors measured separately | Design target |
| [Dead Space](../layouts/games/dead_space.v2.json) | Finite | 148 × 36 m first ship section envelope | 100–250 m of route through each ship section, with stacked rooms budgeted per deck | Existing layout and design targets |
| [Dear Esther](../layouts/games/dear_esther.json) | Finite | One 800 m playable walking route | 1–3 km of connected route, with 100–300 m across each open stop | Design target |
| [Death Stranding](../layouts/games/death_stranding.json) | Finite | One 1.5 × 1.5 km regional sector | 4–12 km² per region and 0.1–0.5 km² per separate mission site | Design target |
| [Deep Rock Galactic](../layouts/games/deep_rock_galactic.json) | Finite | One floor of 13 connected room units | 8–20 room units per floor, with large rooms using multiple units | Design target |
| [Destiny 2](../layouts/games/destiny_2.json) | Finite | One 1.5 × 1.5 km regional sector | 4–12 km² per region and 0.1–0.5 km² per separate mission site | Design target |
| [Detroit: Become Human](../layouts/games/detroit_become_human.json) | Finite | 10 connected spaces in one opening area | 6–18 rooms per chapter or floor, each 5–25 m across where physical scale applies | Design target |
| [Deus Ex](../layouts/games/deus_ex.json) | Finite | One 180 × 70 m objective site | 150–400 m across per mission site, grouped into larger outdoor sectors where needed | Design target |
| [Devil May Cry](../layouts/games/devil_may_cry.json) | Finite | One 95 × 80 m mission site | 150–350 m across per mission site, with hub and boss arenas sized separately | Design target |
| [Diablo](../layouts/games/diablo.json) | Finite | One floor of 25 connected room units | 8–20 room units per floor, with large rooms using multiple units | Design target |
| [Diablo II](../layouts/games/diablo_ii.json) | Finite | One floor of 23 connected room units | 8–20 room units per floor, with large rooms using multiple units | Design target |
| [Diddy Kong Racing](../layouts/games/diddy_kong_racing.json) | Finite | One 1.5 km lap | 1–4 km of centreline per circuit, with the road width sized separately | Design target |
| [Dig Dug](../layouts/games/dig_dug.json) | Finite | One 15 × 10 Ore-unit playfield on the side-view plane | One 15 × 10-unit excavation field per stage | Design target |
| [Digimon World](../layouts/games/digimon_world.json) | Finite | A 60 × 60 m hub with a 190 × 80 m first destination | 100–300 m across per destination, sized separately from the hub | Design target |
| [Diner Dash](../layouts/games/diner_dash.json) | Finite | One 16 × 12 m starter restaurant floor | 12–28 m wide × 10–22 m deep per restaurant | Design target |
| [Dishonored](../layouts/games/dishonored.json) | Finite | One 50 × 25 m objective site | 150–400 m across per mission site, grouped into larger outdoor sectors where needed | Design target |
| [DoDonPachi](../layouts/games/dodonpachi.json) | Finite | One stage of 8 camera screens | 6–18 screens per stage, or one scrolling viewport plus a timed course for autoscrollers | Design target |
| [Dogz](../layouts/games/dogz.json) | Finite | One 5 × 4 m home room | 4–8 m across per pet-care room | Design target |
| [Doki Doki Literature Club!](../layouts/games/doki_doki_literature_club.json) | No spatial map | One complete screen or board | NA for world dimensions. Use the title’s interface or scene count. | Design target |
| [Don't Starve](../layouts/games/don_t_starve.json) | Finite | 1 × 1 km starting district | 16 km² connected exterior, with 0.5–2 km² per local region | Design target |
| [Donkey Kong](../layouts/games/donkey_kong.json) | Finite | One single-screen stage | 1–3 screens per stage, allowing larger later challenges | Design target |
| [Donkey Kong 64](../layouts/games/donkey_kong_64.json) | Finite | A 60 × 60 m hub with a 190 × 80 m first destination | 100–300 m across per destination, sized separately from the hub | Design target |
| [Doom](../layouts/games/doom.json) | Finite | 24 connected spaces in one opening area | 6–18 rooms per chapter or floor, each 5–25 m across where physical scale applies | Design target |
| [Dota 2](../layouts/games/dota_2.json) | Finite | One 1 × 1 km three-lane match map | One 1 × 1 km main map, including three lanes and the full jungle | Design target |
| [Double Dragon](../layouts/games/double_dragon.json) | Finite | One stage of 7 camera screens | 6–18 screens per stage, or one scrolling viewport plus a timed course for autoscrollers | Design target |
| [Dr. Mario](../layouts/games/dr_mario.json) | Board or screen | One 8 × 16 tile bottle | One 8 × 16 tile bottle per player, with later virus layouts sharing the field | Design target |
| [Dragon Ball Z: Budokai Tenkaichi 3](../layouts/games/dragon_ball_z_budokai_tenkaichi_3.json) | Finite | One 100 × 100 m arena | 30–120 m across per arena, with vertical tiers measured separately | Design target |
| [Dragon Quest](../layouts/games/dragon_quest.json) | Finite | One 32 × 32-tile overworld sector and a 6-room dungeon | 32–64 tiles per side per sector and 6–16 rooms per dungeon | Design target |
| [Dragon Quest Builders](../layouts/games/dragon_quest_builders.json) | Finite | 1 × 1 km starting district | 16 km² connected exterior, with 0.5–2 km² per local region | Design target |
| [Dragon's Lair](../layouts/games/dragon_s_lair.json) | Finite | 19 connected spaces in one opening area | 6–18 rooms per chapter or floor, each 5–25 m across where physical scale applies | Design target |
| [Dredge](../layouts/games/dredge.json) | Finite | One 1 × 1 km harbour and nearby fishing area | One 5 × 5 km navigable sea containing its planned island groups | Design target |
| [Driver](../layouts/games/driver.json) | Finite | One 1.5 × 1.5 km driving district | 6–16 km² per separate city, with route lengths specified per mission | Design target |
| [Duck Hunt](../layouts/games/duck_hunt.json) | Board or screen | One complete screen or board | One screen or board per ruleset or puzzle | Design target |
| [Dungeon Crawl Stone Soup](../layouts/games/dungeon_crawl_stone_soup.json) | Finite | One floor of 29 connected room units | 8–20 room units per floor, with large rooms using multiple units | Design target |
| [Dungeon Master](../layouts/games/dungeon_master.json) | Finite | One floor of 33 connected room units | 8–20 room units per floor, with large rooms using multiple units | Design target |
| [Dwarf Fortress](../layouts/games/dwarf_fortress.json) | Finite | One 96 × 96-tile embark site and 32 playable vertical layers | 96–192 tiles per side per embark, with 32–120 useful layers and a separate world map | Design target |
| [Dynasty Warriors 2](../layouts/games/dynasty_warriors_2.json) | Finite | One 160 × 120 m arena | 30–120 m across per arena, with vertical tiers measured separately | Design target |
| [EarthBound](../layouts/games/earthbound.json) | Finite | One 32 × 32-tile overworld sector and a 6-room dungeon | 32–64 tiles per side per sector and 6–16 rooms per dungeon | Design target |
| [Elden Ring](../layouts/games/elden_ring.json) | Finite | 2 × 2 km starter field and one 200 × 180 m legacy site | A 60 km² exterior design envelope with major dungeons measured separately | Design target |
| [Elite Dangerous](../layouts/games/elite_dangerous.json) | Streamed regions | One system with a station and a second navigable destination | 10–50 km across per local station or belt encounter; use light-seconds for system legs and light-years for jumps | [Reference scale and targets](#other-sourced-scales) |
| [Enter the Gungeon](../layouts/games/enter_the_gungeon.json) | Finite | One floor of 23 connected room units | 8–20 room units per floor, with large rooms using multiple units | Design target |
| [Euro Truck Simulator 2](../layouts/games/euro_truck_simulator_2.json) | Finite | One 25 km drivable delivery route between depots | 30–100 km per regional link in the road graph | Design target |
| [EVE Online](../layouts/games/eve_online.json) | Streamed regions | One system with a station and one warp destination | Size station approach and interaction maps at 10–50 km across; retain AU-scale distances between warp destinations | Design target |
| [Everybody's Golf](../layouts/games/everybody_s_golf.json) | Finite | One complete 150 × 40 m venue | One regulation or mode-specific playing surface per venue, with spectator space excluded | Design target |
| [F-Zero](../layouts/games/f_zero.json) | Finite | One 1.5 km lap | 1–4 km of centreline per circuit, with the road width sized separately | Design target |
| [Factorio](../layouts/games/factorio.json) | Streamed regions | 256 × 256 tiles for the starter factory and nearby resources | Up to 2,000,000 × 2,000,000 generated tiles, streamed in 32 × 32 chunks | [Reference data and targets](#other-sourced-scales) |
| [Fall Guys](../layouts/games/fall_guys.json) | Finite | One 250 m obstacle route or 75 × 75 m survival arena | 150–400 m per race or 50–110 m across per arena | Design target |
| [Fallout 3](../layouts/games/fallout_3.json) | Finite | 1 × 1 km starting district | 16 km² connected exterior, with 0.5–2 km² per local region | Design target |
| [Far Cry 3](../layouts/games/far_cry_3.json) | Finite | 1 × 1 km starting district | 16 km² connected exterior, with 0.5–2 km² per local region | Design target |
| [Farming Simulator 22](../layouts/games/farming_simulator_22.json) | Finite | One 500 × 500 m farm and route to a nearby service | 2 × 2 km per farm map with field areas recorded in hectares | Design target |
| [Fatal Frame](../layouts/games/fatal_frame.json) | Finite | 16 connected spaces in one opening area | 6–18 rooms per chapter or floor, each 5–25 m across where physical scale applies | Design target |
| [Fez](../layouts/games/fez.json) | Finite | One 100 × 80 m starting region | 8–18 linked spaces per region, 25–80 m across per major space | Design target |
| [FIFA 23](../layouts/games/fifa_23.json) | Finite | One 105 × 68 m pitch | 105 × 68 m per standard stadium pitch | [Reference scale and targets](#other-sourced-scales) |
| [FIFA Street](../layouts/games/fifa_street.json) | Finite | One 28 × 16 m street pitch | 20–40 m long and 12–22 m wide per court | Design target |
| [Fight Night Round 3](../layouts/games/fight_night_round_3.json) | Finite | One 10 × 10 m arena | 30–120 m across per arena, with vertical tiers measured separately | Design target |
| [Final Fantasy Tactics Advance](../layouts/games/final_fantasy_tactics_advance.json) | Finite | One 64 × 64-tile scenario | 48–128 tiles per side per scenario | Design target |
| [Final Fantasy VII](../layouts/games/final_fantasy_vii.json) | Finite | One 32 × 32-tile overworld sector and a 6-room dungeon | 32–64 tiles per side per sector and 6–16 rooms per dungeon | Design target |
| [Final Fight](../layouts/games/final_fight.json) | Finite | One stage of 8 camera screens | 6–18 screens per stage, or one scrolling viewport plus a timed course for autoscrollers | Design target |
| [Fire Emblem: Three Houses](../layouts/games/fire_emblem_three_houses.json) | Finite | One 20 × 16-tile tactical field and 200 m hub route | 16–32 tiles per side per tactical field and a 250 × 250 m hub | Design target |
| [Firewatch](../layouts/games/firewatch.json) | Finite | One 800 m playable walking route | 1–3 km of connected route, with 100–300 m across each open stop | Design target |
| [Fishing Planet](../layouts/games/fishing_planet.json) | Finite | One 200 × 120 m arena | 30–120 m across per arena, with vertical tiers measured separately | Design target |
| [Five Nights at Freddy's](../layouts/games/five_nights_at_freddy_s.json) | Finite | One 4 × 4 m security office with camera views | 4–6 m across for the office; allow 15–30 m across for connected camera rooms if built as one set | Design target |
| [Flappy Bird](../layouts/games/flappy_bird.json) | Endless | One side-view viewport and a 15-unit opening segment | 15–30 Ore units of length per reusable set of pipe gaps; stream continuously | Design target |
| [Fortnite](../layouts/games/fortnite.json) | Finite | One 2 × 2 km match island | One 4 × 4 km design island for the fuller map | Design target |
| [Forza Horizon 4](../layouts/games/forza_horizon_4.json) | Finite | One 3 × 3 km driving sector and a complete 3 km event | One 8 × 8 km design region with 2–10 km event routes | Design target |
| [Freelancer](../layouts/games/freelancer.json) | Streamed regions | One system with a station and one gate | Size station and gate approach maps at 10–50 km across; budget inter-zone travel separately | Design target |
| [Friday Night Funkin'](../layouts/games/friday_night_funkin.json) | Board or screen | One four-lane chart per side and one song | Four note lanes per side; one performance viewport per song | Design target |
| [Frogger](../layouts/games/frogger.json) | Finite | One 15 × 10 Ore-unit crossing with road, river, and goal lanes | One 15 × 10-unit playfield per route, with lanes and safe areas inside it | Design target |
| [Frostpunk](../layouts/games/frostpunk.json) | Finite | One 128 × 128-tile build site | 128–512 tiles per side per build site or scenario | Design target |
| [Galaga](../layouts/games/galaga.json) | Board or screen | One complete screen or board | One screen or board per ruleset or puzzle | Design target |
| [Garry's Mod](../layouts/games/garry_s_mod.json) | Finite | One 200 × 200 m build-and-test space | 200–800 m across per separate sandbox map | Design target |
| [Gears of War](../layouts/games/gears_of_war.json) | Finite | One stage with a 55 × 25 m envelope | 120–300 m of primary route per mission, with separate encounter spaces | Design target |
| [Geometry Wars: Retro Evolved](../layouts/games/geometry_wars_retro_evolved.json) | Finite | One 40 × 25 m arena | 30–120 m across per arena, with vertical tiers measured separately | Design target |
| [God of War](../layouts/games/god_of_war.json) | Finite | One stage with a 60 × 25 m envelope | 120–300 m of primary route per mission, with separate encounter spaces | Design target |
| [GoldenEye 007](../layouts/games/goldeneye_007.json) | Finite | One stage with a 60 × 20 m envelope | 120–300 m of primary route per mission, with separate encounter spaces | Design target |
| [Golf With Your Friends](../layouts/games/golf_with_your_friends.json) | Finite | One 25–40 m miniature-golf hole | 20–70 m along each hole, grouped into connected courses | Design target |
| [Gone Home](../layouts/games/gone_home.json) | Finite | One 60 × 20 m floor with 8 spaces | 5–15 rooms per floor, with 40–150 m total building span where applicable | Design target |
| [Gradius](../layouts/games/gradius.json) | Finite | One stage of 4 camera screens | 6–18 screens per stage, or one scrolling viewport plus a timed course for autoscrollers | Design target |
| [Gran Turismo](../layouts/games/gran_turismo.json) | Finite | One 3.1 km circuit | 11 separately sized circuits with 1.5–5.0 km laps | [Reference data and circuit targets](#gran-turismo) |
| [Grand Theft Auto III](../layouts/games/grand_theft_auto_iii.json) | Finite | One 1 × 1 km starter borough | 8 km² across connected boroughs, including usable shoreline | Design target |
| [Grand Theft Auto V](../layouts/games/grand_theft_auto_v.json) | Finite | One 2 × 2 km starter city sector | 75 km² across the main city and countryside design world | Design target |
| [Grand Theft Auto: San Andreas](../layouts/games/grand_theft_auto_san_andreas.json) | Finite | One 2 × 2 km starter city sector | 36 km² across the three cities and their connecting countryside | Design target |
| [Green Hell](../layouts/games/green_hell.json) | Finite | 1 × 1 km starting district | 16 km² connected exterior, with 0.5–2 km² per local region | Design target |
| [Grim Fandango](../layouts/games/grim_fandango.json) | Finite | 8 connected spaces in one opening area | 6–18 rooms per chapter or floor, each 5–25 m across where physical scale applies | Design target |
| [Guitar Hero](../layouts/games/guitar_hero.json) | Board or screen | One viewport and the first complete song or run | One viewport, using lane count and song duration or generated segment length for new content | Design target |
| [GunBound](../layouts/games/gunbound.json) | Finite | One 2-screen-wide terrain field | 2–4 camera screens across per destructible map | Design target |
| [Gwent: The Witcher Card Game](../layouts/games/gwent_the_witcher_card_game.json) | Board or screen | One two-sided card board | One board per ruleset or opponent scene | Design target |
| [Hades](../layouts/games/hades.json) | Finite | One act with 10–15 room units and a boss arena | 10–16 room units per act, with the branching outdoor act sized in encounter zones | Design target |
| [Half-Life](../layouts/games/half_life.json) | Finite | One stage with a 60 × 30 m envelope | 120–300 m of primary route per mission, with separate encounter spaces | Design target |
| [Halo: Combat Evolved](../layouts/games/halo_combat_evolved.json) | Finite | One stage with a 115 × 60 m envelope | 120–300 m of primary route per mission, with separate encounter spaces | Design target |
| [Harvest Moon](../layouts/games/harvest_moon.json) | Finite | 300 × 300 m for the homestead and first services | 0.5–1 km² for the town and outlying activity areas, with interiors measured separately | Design target |
| [Hearthstone](../layouts/games/hearthstone.json) | Board or screen | One two-sided board with 7 minion slots per side | One board with the same slot scale per scene variant | Design target |
| [Heavy Rain](../layouts/games/heavy_rain.json) | Finite | 6 connected spaces in one opening area | 6–18 rooms per chapter or floor, each 5–25 m across where physical scale applies | Design target |
| [Helicopter Game](../layouts/games/helicopter_game.json) | Endless | One side-view viewport with a 15-unit seeded tunnel segment | 15–30 Ore units of length per tunnel segment; generate onward continuously | Design target |
| [Her Story](../layouts/games/her_story.json) | No spatial map | One complete screen or board | NA for world dimensions. Use the title’s interface or scene count. | Design target |
| [Heroes of Might and Magic III](../layouts/games/heroes_of_might_and_magic_iii.json) | Finite | One 64 × 64-tile scenario | 48–128 tiles per side per scenario | Design target |
| [Hitman: Blood Money](../layouts/games/hitman_blood_money.json) | Finite | One 50 × 30 m objective site | 150–400 m across per mission site, grouped into larger outdoor sectors where needed | Design target |
| [Hollow Knight](../layouts/games/hollow_knight.json) | Finite | One 70 × 30 m starting region | 8–18 linked spaces per region, 25–80 m across per major space | Design target |
| [Hotline Miami](../layouts/games/hotline_miami.json) | Finite | One 45 × 20 m floor with 8 spaces | 5–15 rooms per floor, with 40–150 m total building span where applicable | Design target |
| [Hyper Light Drifter](../layouts/games/hyper_light_drifter.json) | Finite | A 60 × 60 m hub with a 75 × 35 m first destination | 100–300 m across per destination, sized separately from the hub | Design target |

### I–M

| Game and Ore starting layout | Map bounds | First playable slice | Full game or later-area size | Basis |
| --- | --- | --- | --- | --- |
| [I'm on Observation Duty](../layouts/games/i_m_on_observation_duty.json) | Finite | One 35 × 20 m floor with 6 spaces | 5–15 rooms per floor, with 40–150 m total building span where applicable | Design target |
| [ICO](../layouts/games/ico.json) | Finite | One 65 × 25 m starting region | 8–18 linked spaces per region, 25–80 m across per major space | Design target |
| [Ikaruga](../layouts/games/ikaruga.json) | Finite | One stage of 4 camera screens | 6–18 screens per stage, or one scrolling viewport plus a timed course for autoscrollers | Design target |
| [Inscryption](../layouts/games/inscryption.json) | Finite | One 12-node branch and one playable room | 12–20 nodes per act and 1–4 single-room story spaces per hub | Design target |
| [Into the Breach](../layouts/games/into_the_breach.json) | Finite | One 8 × 8 tile battlefield | 8 × 8 tiles per tactical battlefield | Design target |
| [Jak and Daxter: The Precursor Legacy](../layouts/games/jak_and_daxter_the_precursor_legacy.json) | Finite | 1 × 1 km starting district | 16 km² connected exterior, with 0.5–2 km² per local region | Design target |
| [Jalopy](../layouts/games/jalopy.json) | Finite | One 1–2 km course | 1–4 km per course, measured along the route | Design target |
| [Jetpack Joyride](../layouts/games/jetpack_joyride.json) | Endless | One active viewport with a 30 m starter obstacle segment | 30–80 m per reusable corridor segment; stream successive segments with no total course length | Design target |
| [Job Simulator](../layouts/games/job_simulator.json) | Finite | One 3 × 3 m starter workstation | 3–5 m across per job station; keep frequently used objects within reach | Design target |
| [John Madden Football](../layouts/games/john_madden_football.json) | Finite | One 120 × 53⅓ yd field including end zones | 120 × 53⅓ yd per venue playing field | [Reference scale and targets](#other-sourced-scales) |
| [Journey](../layouts/games/journey.json) | Finite | One 1–2 km course | 1–4 km per course, measured along the route | Design target |
| [Just Cause 2](../layouts/games/just_cause_2.json) | Finite | 3 × 3 km starting island sector | About 1,036 km² of continuous island terrain and traversable water at reference scale | [Reference data and targets](#other-sourced-scales) |
| [Just Dance](../layouts/games/just_dance.json) | Board or screen | One performance screen with a full 2–4 minute song | One performance screen and 2–5 minutes per chart | Design target |
| [Kerbal Space Program](../layouts/games/kerbal_space_program.json) | Streamed regions | One 2 × 2 km launch-site envelope with a route to low orbit | 2–5 km across per local launch or landing site; set body radii and orbit distances separately | Design target |
| [Kill Switch](../layouts/games/kill_switch.json) | Finite | One stage with a 65 × 25 m envelope | 120–300 m of primary route per mission, with separate encounter spaces | Design target |
| [Kingdom Hearts](../layouts/games/kingdom_hearts.json) | Finite | A 60 × 60 m hub with a 65 × 30 m first destination | 100–300 m across per destination, sized separately from the hub | Design target |
| [Kingdom Rush](../layouts/games/kingdom_rush.json) | Finite | One 60 × 30 m match or defence map | 1 complete map per ruleset, measuring every lane from spawn to objective | Design target |
| [Kirby's Adventure](../layouts/games/kirby_s_adventure.json) | Finite | One stage of 8 camera screens | 6–18 screens per stage, or one scrolling viewport plus a timed course for autoscrollers | Design target |
| [Kirby's Pinball Land](../layouts/games/kirby_s_pinball_land.json) | Finite | One 12 × 8 Ore-unit table section on the side-view plane | Two to four stacked 12 × 8-unit sections per table, with separate boss or bonus views | Design target |
| [L.A. Noire](../layouts/games/l_a_noire.json) | Finite | One 600 × 600 m starting district | 6–16 km² per continuous city, with separate interior footprints | Design target |
| [Larax & Zaco](../layouts/games/larax_and_zaco.json) | Finite | One stage of 5 camera screens | 6–18 screens per stage, or one scrolling viewport plus a timed course for autoscrollers | Design target |
| [Layers of Fear](../layouts/games/layers_of_fear.json) | Finite | One 35 × 20 m floor with 6 spaces | 5–15 rooms per floor, with 40–150 m total building span where applicable | Design target |
| [League of Legends](../layouts/games/league_of_legends.json) | Finite | One 1 × 1 km three-lane match map | One 1 × 1 km standard map, with 0.3–0.6 km for any separate single-lane format | Design target |
| [Left 4 Dead](../layouts/games/left_4_dead.json) | Finite | One stage with a 65 × 25 m envelope | 120–300 m of primary route per mission, with separate encounter spaces | Design target |
| [LEGO Island](../layouts/games/lego_island.json) | Finite | 1 × 1 km starting district | 16 km² connected exterior, with 0.5–2 km² per local region | Design target |
| [Lemmings](../layouts/games/lemmings.json) | Finite | One stage of 6 camera screens | 6–18 screens per stage, or one scrolling viewport plus a timed course for autoscrollers | Design target |
| [Limbo](../layouts/games/limbo.json) | Finite | One stage of 5 camera screens | 6–18 screens per stage, or one scrolling viewport plus a timed course for autoscrollers | Design target |
| [Lost Odyssey](../layouts/games/lost_odyssey.json) | Finite | One 32 × 32-tile overworld sector and a 6-room dungeon | 32–64 tiles per side per sector and 6–16 rooms per dungeon | Design target |
| [Luigi's Mansion](../layouts/games/luigi_s_mansion.json) | Finite | One 45 × 25 m floor with 8 spaces | 5–15 rooms per floor, with 40–150 m total building span where applicable | Design target |
| [Magic: The Gathering Arena](../layouts/games/magic_the_gathering_arena.json) | Board or screen | One two-sided card board | One board per ruleset or opponent scene | Design target |
| [Mario Golf](../layouts/games/mario_golf.json) | Finite | One 300 m hole from tee to green | 100–500 m per hole, with out-of-bounds footprint marked separately | Design target |
| [Mario Kart 64](../layouts/games/mario_kart_64.json) | Finite | One 700 m lap | 0.55–1.5 km per racing circuit, with 80–140 m across battle arenas | Design target |
| [Mario Party](../layouts/games/mario_party.json) | Finite | One playable route or board of 20 nodes | 20–50 nodes per separate act or board | Design target |
| [Mass Effect 2](../layouts/games/mass_effect_2.json) | Finite | One 80 × 35 m mission site | 150–350 m across per mission site, with hub and boss arenas sized separately | Design target |
| [Max Payne](../layouts/games/max_payne.json) | Finite | One stage with a 60 × 25 m envelope | 120–300 m of primary route per mission, with separate encounter spaces | Design target |
| [MechWarrior 2: 31st Century Combat](../layouts/games/mechwarrior_2_31st_century_combat.json) | Finite | One 8 × 8 km flight area | 8–20 km across per flight mission, with altitude recorded separately | Design target |
| [MediEvil](../layouts/games/medievil.json) | Finite | One stage with a 65 × 30 m envelope | 120–300 m of primary route per mission, with separate encounter spaces | Design target |
| [Mega Man 2](../layouts/games/mega_man_2.json) | Finite | One stage of 4 camera screens | 6–18 screens per stage, or one scrolling viewport plus a timed course for autoscrollers | Design target |
| [Metal Gear Solid](../layouts/games/metal_gear_solid.json) | Finite | One 80 × 30 m starting region | 8–18 linked spaces per region, 25–80 m across per major space | Design target |
| [Metal Slug](../layouts/games/metal_slug.json) | Finite | One stage of 5 camera screens | 6–18 screens per stage, or one scrolling viewport plus a timed course for autoscrollers | Design target |
| [Metroid Prime](../layouts/games/metroid_prime.json) | Finite | One 50 × 30 m starting region | 8–18 linked spaces per region, 25–80 m across per major space | Design target |
| [Microsoft Flight Simulator](../layouts/games/microsoft_flight_simulator.json) | Streamed regions | One 50 × 50 km training region with one airfield and onward route | Whole globe and individually measured runway and route lengths | Design target |
| [Midnight Club: Street Racing](../layouts/games/midnight_club_street_racing.json) | Finite | One 600 × 600 m starting district | 6–16 km² per continuous city, with separate interior footprints | Design target |
| [Minecraft](../layouts/games/minecraft.json) | Endless | Infinite horizontal generation, with a 2 × 2 km spawn validation window | Infinite horizontal generation with full biome, cave, stronghold and realm coverage | [Owner target](#minecraft) |
| [Monster Hunter: World](../layouts/games/monster_hunter_world.json) | Finite | A 60 × 60 m hub with a 90 × 35 m first destination | 100–300 m across per destination, sized separately from the hub | Design target |
| [Monster Train](../layouts/games/monster_train.json) | Board or screen | One 12-node route and one battle board | 12–20 nodes per act and a single multi-floor board per fight | Design target |
| [Mortal Kombat](../layouts/games/mortal_kombat.json) | Finite | One 8–14 m wide ring or 10–20 m long fight strip | 8–14 m across per ring or 10–20 m along each fight strip | Design target |
| [My Summer Car](../layouts/games/my_summer_car.json) | Finite | One 3 km drive and surrounding stops | 15–30 km of connected drivable roads in one region | Design target |
| [Myst](../layouts/games/myst.json) | Finite | A 60 × 60 m hub with a 50 × 45 m first destination | 100–300 m across per destination, sized separately from the hub | Design target |

### N–R

| Game and Ore starting layout | Map bounds | First playable slice | Full game or later-area size | Basis |
| --- | --- | --- | --- | --- |
| [N++](../layouts/games/n.json) | Finite | One single-screen stage | 1–3 screens per stage, allowing larger later challenges | Design target |
| [NBA 2K11](../layouts/games/nba_2k11.json) | Finite | One 94 × 50 ft full court | 94 × 50 ft per regulation venue playing surface | [Reference scale and targets](#other-sourced-scales) |
| [NBA Jam](../layouts/games/nba_jam.json) | Finite | One 94 × 50 ft arcade full court target | One full court per venue, 94 × 50 ft reference proportions | [Reference scale and targets](#other-sourced-scales) |
| [NBA Street](../layouts/games/nba_street.json) | Finite | One half-court around 15 × 14 m | 14–20 m across per street venue | [Reference scale and targets](#other-sourced-scales) |
| [Need for Speed: Most Wanted](../layouts/games/need_for_speed_most_wanted.json) | Finite | One 600 × 600 m starting district | 6–16 km² per continuous city, with separate interior footprints | Design target |
| [NetHack](../layouts/games/nethack.json) | Finite | One floor of 6 connected room units | 8–20 room units per floor, with large rooms using multiple units | Design target |
| [NieR: Automata](../layouts/games/nier_automata.json) | Finite | 1 × 1 km starting district | 16 km² connected exterior, with 0.5–2 km² per local region | Design target |
| [Night Trap](../layouts/games/night_trap.json) | No spatial map | One 45 × 20 m floor with 8 spaces | NA for world dimensions. Use the title’s interface or scene count. | Design target |
| [Ninja Gaiden](../layouts/games/ninja_gaiden.json) | Finite | One stage with a 55 × 30 m envelope | 120–300 m of primary route per mission, with separate encounter spaces | Design target |
| [Nintendogs](../layouts/games/nintendogs.json) | Finite | One 6 × 5 m home room and a 150 m neighbourhood walk | 4–8 m across per indoor room; 150–400 m per neighbourhood walking route | Design target |
| [No Man's Sky](../layouts/games/no_man_s_sky.json) | Streamed regions | One system with a home world, a station and a flyable second destination | 1–2 km across per starter surface sector; set planet radii and interplanetary legs separately | [Reference scale and targets](#other-sourced-scales) |
| [OlliOlli](../layouts/games/olliolli.json) | Finite | One stage of 4 camera screens | 6–18 screens per stage, or one scrolling viewport plus a timed course for autoscrollers | Design target |
| [Ori and the Blind Forest](../layouts/games/ori_and_the_blind_forest.json) | Finite | One 65 × 25 m starting region | 8–18 linked spaces per region, 25–80 m across per major space | Design target |
| [osu!](../layouts/games/osu.json) | Board or screen | One screen and a complete song chart | One screen per chart, with targets and play duration by song | Design target |
| [Outer Wilds](../layouts/games/outer_wilds.json) | Streamed regions | One starter planet with a 200 m surface route | 150–600 m diameter per small explorable body; size orbital travel separately | Design target |
| [Outlast](../layouts/games/outlast.json) | Finite | One 70 × 20 m floor with 8 spaces | 5–15 rooms per floor, with 40–150 m total building span where applicable | Design target |
| [OutRun](../layouts/games/outrun.json) | Finite | One 1–2 km course | 1–4 km per course, measured along the route | Design target |
| [Overcooked](../layouts/games/overcooked.json) | Finite | One 10 × 8 m kitchen | 8–18 m wide × 6–14 m deep per kitchen | Design target |
| [Overlord](../layouts/games/overlord.json) | Finite | A 60 × 60 m hub with a 80 × 30 m first destination | 100–300 m across per destination, sized separately from the hub | Design target |
| [Overwatch](../layouts/games/overwatch.json) | Finite | One 60 × 40 m match map | 90–160 m across per infantry map, with larger vehicle maps budgeted separately | Design target |
| [P.T.](../layouts/games/p_t.json) | Finite | One 25 × 20 m floor with 6 spaces | 5–15 rooms per floor, with 40–150 m total building span where applicable | Design target |
| [Pac-Man](../layouts/games/pac_man.json) | Finite | One 28 × 31-tile maze design | One 28 × 31 tile envelope per standard maze, including its tunnels | Design target |
| [Palworld](../layouts/games/palworld.json) | Finite | 1 × 1 km starting district | 16 km² connected exterior, with 0.5–2 km² per local region | Design target |
| [Panzer Dragoon](../layouts/games/panzer_dragoon.json) | Finite | One 1–2 km course | 1–4 km per course, measured along the route | Design target |
| [Paper Mario](../layouts/games/paper_mario.json) | Finite | A 60 × 60 m hub with a 60 × 30 m first destination | 100–300 m across per destination, sized separately from the hub | Design target |
| [Paperboy](../layouts/games/paperboy.json) | Finite | One 1–2 km course | 1–4 km per course, measured along the route | Design target |
| [Papers, Please](../layouts/games/papers_please.json) | Finite | One 3 × 2 m checkpoint booth including the working desk | One 3 × 2 m booth throughout the campaign, with queue scenery beyond the window | Design target |
| [PaRappa the Rapper](../layouts/games/parappa_the_rapper.json) | Board or screen | One complete screen or board | One screen or board per ruleset or puzzle | Design target |
| [Path of Exile](../layouts/games/path_of_exile.json) | Finite | One floor of 8 connected room units | 8–20 room units per floor, with large rooms using multiple units | Design target |
| [Persona 5](../layouts/games/persona_5.json) | Finite | One 300 × 300 m city hub and one 8-room dungeon leg | 200–500 m across per district and 8–18 rooms per dungeon wing | Design target |
| [Peter Jackson's King Kong](../layouts/games/peter_jackson_s_king_kong.json) | Finite | One stage with a 55 × 35 m envelope | 120–300 m of primary route per mission, with separate encounter spaces | Design target |
| [Phasmophobia](../layouts/games/phasmophobia.json) | Finite | One 50 × 15 m floor with 10 spaces | 5–15 rooms per floor, with 40–150 m total building span where applicable | Design target |
| [Phoenix Wright: Ace Attorney](../layouts/games/phoenix_wright_ace_attorney.json) | Finite | 5 connected spaces in one opening area | 6–18 rooms per chapter or floor, each 5–25 m across where physical scale applies | Design target |
| [Pikmin](../layouts/games/pikmin.json) | Finite | One 60 × 35 m objective site | 150–400 m across per mission site, grouped into larger outdoor sectors where needed | Design target |
| [Pilotwings 64](../layouts/games/pilotwings_64.json) | Finite | One 1 × 1 km island | 0.5–4 km² of land per island, with water or air travel recorded separately | Design target |
| [Pinball Fantasies](../layouts/games/pinball_fantasies.json) | Finite | One 0.55 × 1.1 m table playfield | 0.5–0.65 m wide × 1–1.3 m long per table | Design target |
| [Plants vs. Zombies](../layouts/games/plants_vs_zombies.json) | Finite | One 5 × 9-lane-and-column lawn | 5–6 lanes by 9 columns per standard lawn or pool variant | Design target |
| [Pokémon Red and Blue](../layouts/games/pokemon_red_and_blue.json) | Finite | One 32 × 32-tile overworld sector and a 6-room dungeon | 32–64 tiles per side per sector and 6–16 rooms per dungeon | Design target |
| [Pokémon Snap](../layouts/games/pokemon_snap.json) | Finite | One 1–2 km course | 1–4 km per course, measured along the route | Design target |
| [Pong](../layouts/games/pong.json) | Board or screen | One 4:3 playfield viewport | One playfield viewport per ruleset | Design target |
| [PowerWash Simulator](../layouts/games/powerwash_simulator.json) | Finite | One 40 × 10 m arena | 30–120 m across per arena, with vertical tiers measured separately | Design target |
| [Princess Maker 2](../layouts/games/princess_maker_2.json) | Finite | One town menu and one 60 × 45 m excursion site | 50–120 m across per outdoor excursion area; one screen per town activity | Design target |
| [Pro Evolution Soccer 6](../layouts/games/pro_evolution_soccer_6.json) | Finite | One 105 × 68 m pitch | 105 × 68 m per standard pitch | [Reference scale and targets](#other-sourced-scales) |
| [Project Winter](../layouts/games/project_winter.json) | Finite | One 1 × 1 km match map | 1–2 km per side per match map | Design target |
| [Proteus](../layouts/games/proteus.json) | Finite | 1 × 1 km starting district | 16 km² connected exterior, with 0.5–2 km² per local region | Design target |
| [PUBG: Battlegrounds](../layouts/games/pubg_battlegrounds.json) | Finite | One 2 × 2 km match map | 2 × 2 to 8 × 8 km per map format, with an 8 × 8 km major map target | [Reference scale and targets](#other-sourced-scales) |
| [Punch-Out!!](../layouts/games/punch_out.json) | Finite | One 8–14 m wide ring or 10–20 m long fight strip | 8–14 m across per ring or 10–20 m along each fight strip | Design target |
| [Puyo Puyo](../layouts/games/puyo_puyo.json) | Board or screen | One 6 × 12-cell visible well | 6 × 12 visible cells per player | Design target |
| [Puzzle Bobble](../layouts/games/puzzle_bobble.json) | Board or screen | One staggered grid, approximately 8 columns × 12 rows | Allow about 8 columns × 12 rows per screen, with alternate rows offset | Design target |
| [Quake](../layouts/games/quake.json) | Finite | 8 connected spaces in one opening area | 6–18 rooms per chapter or floor, each 5–25 m across where physical scale applies | Design target |
| [Quake III Arena](../layouts/games/quake_iii_arena.json) | Finite | One 50 × 20 m arena | 30–120 m across per arena, with vertical tiers measured separately | Design target |
| [R-Type](../layouts/games/r_type.json) | Finite | One stage of 7 camera screens | 6–18 screens per stage, or one scrolling viewport plus a timed course for autoscrollers | Design target |
| [Raft](../layouts/games/raft.json) | Finite | A 2 × 2 km sea area with at least one landfall | 6–12 km across per sailing region, with islands and interiors sized separately | Design target |
| [Ratchet & Clank](../layouts/games/ratchet_and_clank.v2.json) | Finite | 123 × 122 m for the opening stage | 19 individually sized stage envelopes including the two orbital stages and the finale | [Existing layout and stage targets](#ratchet--clank) |
| [Rayman](../layouts/games/rayman.json) | Finite | One stage of 6 camera screens | 6–18 screens per stage, or one scrolling viewport plus a timed course for autoscrollers | Design target |
| [Red Dead Redemption](../layouts/games/red_dead_redemption.json) | Finite | 1 × 1 km starting district | 16 km² connected exterior, with 0.5–2 km² per local region | Design target |
| [Resident Evil](../layouts/games/resident_evil.json) | Finite | One 60 × 25 m floor with 10 spaces | 5–15 rooms per floor, with 40–150 m total building span where applicable | Design target |
| [Resident Evil 4](../layouts/games/resident_evil_4.json) | Finite | One stage with a 65 × 30 m envelope | 120–300 m of primary route per mission, with separate encounter spaces | Design target |
| [Return of the Obra Dinn](../layouts/games/return_of_the_obra_dinn.json) | Finite | One 40 × 15 m floor with 10 spaces | 5–15 rooms per floor, with 40–150 m total building span where applicable | Design target |
| [Rez](../layouts/games/rez.json) | Finite | One 1–2 km course | 1–4 km per course, measured along the route | Design target |
| [Ridge Racer](../layouts/games/ridge_racer.json) | Finite | One 1.5 km lap | 1–4 km of centreline per circuit, with the road width sized separately | Design target |
| [RimWorld](../layouts/games/rimworld.json) | Finite | One 250 × 250-tile colony site | 250 × 250 tiles typical, 200–400 tiles per side when varying the local map | Design target |
| [Risk of Rain](../layouts/games/risk_of_rain.json) | Finite | One 8-screen stage | 6–14 screens per stage with one distinct end encounter | Design target |
| [Rivals of Aether](../layouts/games/rivals_of_aether.json) | Finite | One 45 × 10 m arena | 30–120 m across per arena, with vertical tiers measured separately | Design target |
| [Roadster City](../layouts/games/roadster_city.json) | Finite | One 600 × 600 m starting district | 6–16 km² per continuous city, with separate interior footprints | Design target |
| [Roblox](../layouts/games/roblox.json) | Finite | One 100 × 100 m starter experience | 50–500 m across per built experience, with mode-specific scales set before generation | Design target |
| [Robotron: 2084](../layouts/games/robotron_2084.json) | Finite | One 40 × 25 m arena | 30–120 m across per arena, with vertical tiers measured separately | Design target |
| [Rocket League](../layouts/games/rocket_league.json) | Finite | 82 × 102 m field and 20 m height clearance | 82 × 102 × 20 m per standard arena, with variant bounds defined separately | [Reference data and targets](#other-sourced-scales) |
| [Rogue](../layouts/games/rogue.json) | Finite | One floor of 9 connected room units | 8–20 room units per floor, with large rooms using multiple units | Design target |
| [RollerCoaster Tycoon](../layouts/games/rollercoaster_tycoon.json) | Finite | One 128 × 128-tile build site | 128–512 tiles per side per build site or scenario | Design target |
| [Rome: Total War](../layouts/games/rome_total_war.json) | Finite | One 64 × 64-tile scenario | 48–128 tiles per side per scenario | Design target |
| [RuneScape](../layouts/games/runescape.json) | Finite | 1 × 1 km starting district | 16 km² connected exterior, with 0.5–2 km² per local region | Design target |
| [Rust](../layouts/games/rust.json) | Finite | 1 × 1 km coast-to-first-monument sector | 4.5 × 4.5 km per full seeded map | [Reference data and targets](#other-sourced-scales) |

### S–Z

| Game and Ore starting layout | Map bounds | First playable slice | Full game or later-area size | Basis |
| --- | --- | --- | --- | --- |
| [Saints Row](../layouts/games/saints_row.json) | Finite | One 600 × 600 m starting district | 6–16 km² per continuous city, with separate interior footprints | Design target |
| [Satisfactory](../layouts/games/satisfactory.json) | Finite | 600 × 600 m for the first production site and resource trips | 30 km² for the world, with individual factory sites sized by production tier | [Reference data and targets](#other-sourced-scales) |
| [Scorched Earth](../layouts/games/scorched_earth.json) | Finite | One 2-screen-wide terrain field | 2–4 camera screens across per destructible map | Design target |
| [Scrabble](../layouts/games/scrabble.json) | Board or screen | One 15 × 15-cell board | 15 × 15 cells per standard board | Design target |
| [Sea of Thieves](../layouts/games/sea_of_thieves.json) | Finite | A 2 × 2 km sea area with at least one landfall | 6–12 km across per sailing region, with islands and interiors sized separately | Design target |
| [Secret of Mana](../layouts/games/secret_of_mana.json) | Finite | One 32 × 32-tile overworld sector and a 6-room dungeon | 32–64 tiles per side per sector and 6–16 rooms per dungeon | Design target |
| [Sega Bass Fishing](../layouts/games/sega_bass_fishing.json) | Finite | One 45 × 15 m arena | 30–120 m across per arena, with vertical tiers measured separately | Design target |
| [Sekiro: Shadows Die Twice](../layouts/games/sekiro_shadows_die_twice.json) | Finite | One 70 × 35 m starting region | 8–18 linked spaces per region, 25–80 m across per major space | Design target |
| [Shapez](../layouts/games/shapez.json) | Finite | One 128 × 128-tile starting plot | 250–512 tiles per side per local site, with campaign travel sized in world tiles | Design target |
| [Sid Meier's Pirates!](../layouts/games/sid_meier_s_pirates.json) | Finite | A 2 × 2 km sea area with at least one landfall | 6–12 km across per sailing region, with islands and interiors sized separately | Design target |
| [Silent Hill](../layouts/games/silent_hill.json) | Finite | One 400 × 400 m town district and one building | 2–4 km² of town streets plus 6–15 rooms per building floor | Design target |
| [SimCity](../layouts/games/simcity.json) | Finite | One 128 × 128-tile starting city | 128–256 tiles per side per city, with any regional map separate | Design target |
| [Skate 3](../layouts/games/skate_3.json) | Finite | One 600 × 600 m starting district | 6–16 km² per continuous city, with separate interior footprints | Design target |
| [Ski or Die](../layouts/games/ski_or_die.json) | Finite | One 300 m downhill run | 200–600 m along a downhill route; 20–60 m across per freestyle event arena | Design target |
| [Slay the Spire](../layouts/games/slay_the_spire.json) | Board or screen | One branching act of 17 decision and endpoint rows, plus one combat board | Three branching acts using 15–18 rows each, with a separate short endgame act if in scope | Design target |
| [Sleeping Dogs](../layouts/games/sleeping_dogs.json) | Finite | One 600 × 600 m starting district | 6–16 km² per continuous city, with separate interior footprints | Design target |
| [Slender: The Eight Pages](../layouts/games/slender_the_eight_pages.json) | Finite | 1 × 1 km starting district | 16 km² connected exterior, with 0.5–2 km² per local region | Design target |
| [Sly Cooper and the Thievius Raccoonus](../layouts/games/sly_cooper_and_the_thievius_raccoonus.json) | Finite | One 45 × 35 m mission site | 150–350 m across per mission site, with hub and boss arenas sized separately | Design target |
| [Smash TV](../layouts/games/smash_tv.json) | Finite | One 60 × 30 m arena | 30–120 m across per arena, with vertical tiers measured separately | Design target |
| [Smite](../layouts/games/smite.json) | Finite | One 95 × 20 m match or defence map | 1 complete map per ruleset, measuring every lane from spawn to objective | Design target |
| [SOMA](../layouts/games/soma.json) | Finite | 8 connected spaces in one opening area | 6–18 rooms per chapter or floor, each 5–25 m across where physical scale applies | Design target |
| [Sonic the Hedgehog](../layouts/games/sonic_the_hedgehog.json) | Finite | One stage of 6 camera screens | 6–18 screens per stage, or one scrolling viewport plus a timed course for autoscrollers | Design target |
| [Sonic Unleashed](../layouts/games/sonic_unleashed.json) | Finite | A 60 × 60 m hub with a 135 × 10 m first destination | 100–300 m across per destination, sized separately from the hub | Design target |
| [Soulcalibur](../layouts/games/soulcalibur.json) | Finite | One 8–14 m wide ring or 10–20 m long fight strip | 8–14 m across per ring or 10–20 m along each fight strip | Design target |
| [Space Channel 5](../layouts/games/space_channel_5.json) | Board or screen | One stage screen and one complete song chart | One screen per performance stage, with 2–5 minutes per song chart | Design target |
| [Space Invaders](../layouts/games/space_invaders.json) | Board or screen | One shooter viewport | One viewport throughout, changing formation and pace per wave | Design target |
| [Spec Ops: The Line](../layouts/games/spec_ops_the_line.json) | Finite | One stage with a 70 × 40 m envelope | 120–300 m of primary route per mission, with separate encounter spaces | Design target |
| [Spelunky](../layouts/games/spelunky.json) | Finite | One floor of 8 connected room units | 8–20 room units per floor, with large rooms using multiple units | Design target |
| [Splatoon](../layouts/games/splatoon.json) | Finite | One 50 × 25 m match map | 90–160 m across per infantry map, with larger vehicle maps budgeted separately | Design target |
| [Spyro the Dragon](../layouts/games/spyro_the_dragon.json) | Finite | A 60 × 60 m hub with a 75 × 40 m first destination | 100–300 m across per destination, sized separately from the hub | Design target |
| [SSX](../layouts/games/ssx.json) | Finite | One 1–2 km course | 1–4 km per course, measured along the route | Design target |
| [Star Fox 64](../layouts/games/star_fox_64.json) | Finite | One 2 km rail route with a separate encounter space | 2–5 km of route per rail mission; 0.5–1.0 km across per free-flight arena | Design target |
| [StarCraft](../layouts/games/starcraft.json) | Finite | One 64 × 64-tile scenario | 48–128 tiles per side per scenario | Design target |
| [Stardew Valley](../layouts/games/stardew_valley.json) | Finite | One 80 × 65-tile farm and a nearby town route | One village network of 40–120 tiles across per exterior area, plus separately generated mine floors | Design target |
| [Starsiege: Tribes](../layouts/games/starsiege_tribes.json) | Finite | One 110 × 15 m match map | 90–160 m across per infantry map, with larger vehicle maps budgeted separately | Design target |
| [Steep](../layouts/games/steep.json) | Finite | 1 × 1 km starting district | 16 km² connected exterior, with 0.5–2 km² per local region | Design target |
| [Steins;Gate](../layouts/games/steins_gate.json) | No spatial map | One complete screen or board | NA for world dimensions. Use the title’s interface or scene count. | Design target |
| [Stellaris](../layouts/games/stellaris.json) | Finite | One 64 × 64-tile scenario | 48–128 tiles per side per scenario | Design target |
| [Stranded Deep](../layouts/games/stranded_deep.json) | Finite | A 2 × 2 km sea area with at least one landfall | 6–12 km across per sailing region, with islands and interiors sized separately | Design target |
| [Street Fighter II](../layouts/games/street_fighter_ii.json) | Finite | One 8–14 m wide ring or 10–20 m long fight strip | 8–14 m across per ring or 10–20 m along each fight strip | Design target |
| [Streets of Rage 2](../layouts/games/streets_of_rage_2.json) | Finite | One stage of 7 camera screens | 6–18 screens per stage, or one scrolling viewport plus a timed course for autoscrollers | Design target |
| [Subnautica](../layouts/games/subnautica.json) | Finite | 1 × 1 km of shallow and nearby deep water to 300 m depth | A 4 × 4 km design ocean footprint with bottom reach near 1.5 km at the deepest planned site | Design target |
| [Subway Surfers](../layouts/games/subway_surfers.json) | Endless | One 60 m track segment with three lanes | 40–100 m per streamed track segment; keep lanes continuous across joins | Design target |
| [Super Mario 64](../layouts/games/super_mario_64.json) | Finite | A 60 × 60 m hub with a 85 × 40 m first destination | 100–300 m across per destination, sized separately from the hub | Design target |
| [Super Mario Bros.](../layouts/games/super_mario_bros.json) | Finite | One stage of 6 camera screens | 6–18 screens per stage, or one scrolling viewport plus a timed course for autoscrollers | Design target |
| [Super Mario Galaxy](../layouts/games/super_mario_galaxy.json) | Finite | One route of 3–6 traversal bodies | 3–10 bodies per galaxy route, each roughly 15–100 m across where traversable | Design target |
| [Super Mario Sunshine](../layouts/games/super_mario_sunshine.json) | Finite | A 60 × 60 m hub with a 85 × 40 m first destination | 100–300 m across per destination, sized separately from the hub | Design target |
| [Super Meat Boy](../layouts/games/super_meat_boy.json) | Finite | One single-screen stage | 1–3 screens per stage, allowing larger later challenges | Design target |
| [Super Metroid](../layouts/games/super_metroid.json) | Finite | One 65 × 30 m starting region | 8–18 linked spaces per region, 25–80 m across per major space | Design target |
| [Super Smash Bros. Melee](../layouts/games/super_smash_bros_melee.json) | Finite | One 8–14 m wide ring or 10–20 m long fight strip | 8–14 m across per ring or 10–20 m along each fight strip | Design target |
| [Supersonic Acrobatic Rocket-Powered Battle-Cars](../layouts/games/supersonic_acrobatic_rocket_powered_battle_cars.json) | Finite | One complete 45 × 15 m venue | One regulation or mode-specific playing surface per venue, with spectator space excluded | Design target |
| [Swing Copters](../layouts/games/swing_copters.json) | Endless | One active viewport with a 15-unit vertical starter segment | 12–30 Ore units of height per reusable segment; stream successive segments with no total height | Design target |
| [Syphon Filter](../layouts/games/syphon_filter.json) | Finite | One stage with a 50 × 30 m envelope | 120–300 m of primary route per mission, with separate encounter spaces | Design target |
| [Tamagotchi](../layouts/games/tamagotchi.json) | No spatial map | One complete screen or board | NA for world dimensions. Use the title’s interface or scene count. | Design target |
| [Team Fortress 2](../layouts/games/team_fortress_2.json) | Finite | One 50 × 20 m match map | 90–160 m across per infantry map, with larger vehicle maps budgeted separately | Design target |
| [Tekken 3](../layouts/games/tekken_3.json) | Finite | One 8–14 m wide ring or 10–20 m long fight strip | 8–14 m across per ring or 10–20 m along each fight strip | Design target |
| [Temple Run](../layouts/games/temple_run.json) | Endless | One 60 m running route segment with a turn or gap | 40–100 m per streamed route segment; keep the track continuous across joins | Design target |
| [Temtem](../layouts/games/temtem.json) | Finite | One 32 × 32-tile overworld sector and a 6-room dungeon | 32–64 tiles per side per sector and 6–16 rooms per dungeon | Design target |
| [Terraria](../layouts/games/terraria.json) | Finite | 4,200 × 1,200 tiles for a small world | 4,200 × 1,200, 6,400 × 1,800, or 8,400 × 2,400 tiles per world preset | [Reference data and targets](#other-sourced-scales) |
| [Tetris](../layouts/games/tetris.json) | Board or screen | One 10 × 20 visible-cell well | 10 × 20 visible cells per standard well | Design target |
| [The Binding of Isaac](../layouts/games/the_binding_of_isaac.json) | Finite | 8–12 room units per floor through the Mother-equivalent first-slice boss | 8–16 room units per floor, using up to 2 × 2 units for big rooms, through the Isaac- or Devil-equivalent ending | Design target |
| The Binding of Isaac: Rebirth (base game) | Finite | 8–12 rooms per starting floor; 13 × 7 Ore units of clear floor for a standard room using 1-unit tiles | About 8–18 room units per standard floor. Use double-width, double-height or 2 × 2 room modules where needed. Budget at most a 13 × 13 room-slot grid, including gaps. | [Room and floor structure](https://bindingofisaacrebirth.wiki.gg/wiki/Level_Generation); dimensions are Ore design targets |
| [The Darkness](../layouts/games/the_darkness.json) | Finite | One stage with a 50 × 20 m envelope | 120–300 m of primary route per mission, with separate encounter spaces | Design target |
| [The Elder Scrolls III: Morrowind](../layouts/games/the_elder_scrolls_iii_morrowind.json) | Finite | 1 × 1 km starting district | 16 km² connected exterior, with 0.5–2 km² per local region | Design target |
| [The Elder Scrolls V: Skyrim](../layouts/games/the_elder_scrolls_v_skyrim.json) | Finite | 120 × 90 m fort and 2.5 × 1.5 km connected exterior including the city | About 37.1 km² of playable exterior, plus individually sized interiors | [Reference estimate and targets](#skyrim) |
| [The Forest](../layouts/games/the_forest.json) | Finite | 1 × 1 km starting district | 16 km² connected exterior, with 0.5–2 km² per local region | Design target |
| [The Hitchhiker's Guide to the Galaxy](../layouts/games/the_hitchhiker_s_guide_to_the_galaxy.json) | Finite | 7 connected spaces in one opening area | 6–18 rooms per chapter or floor, each 5–25 m across where physical scale applies | Design target |
| [The Last of Us](../layouts/games/the_last_of_us.json) | Finite | One stage with a 50 × 30 m envelope | 120–300 m of primary route per mission, with separate encounter spaces | Design target |
| [The Legend of Zelda](../layouts/games/the_legend_of_zelda.json) | Finite | One 32 × 32-tile overworld sector and a 6-room dungeon | 32–64 tiles per side per sector and 6–16 rooms per dungeon | Design target |
| [The Legend of Zelda: A Link to the Past](../layouts/games/the_legend_of_zelda_a_link_to_the_past.json) | Finite | One 32 × 32-tile overworld sector and a 6-room dungeon | 32–64 tiles per side per sector and 6–16 rooms per dungeon | Design target |
| [The Legend of Zelda: Breath of the Wild](../layouts/games/the_legend_of_zelda_breath_of_the_wild.json) | Finite | One 3 × 2 km starter plateau and an enterable trial site | 60 km² exterior design budget with interiors counted separately | Design target |
| [The Legend of Zelda: Majora's Mask](../layouts/games/the_legend_of_zelda_majora_s_mask.json) | Finite | A 60 × 60 m hub with a 40 × 25 m first destination | 100–300 m across per destination, sized separately from the hub | Design target |
| [The Legend of Zelda: Ocarina of Time](../layouts/games/the_legend_of_zelda_ocarina_of_time.json) | Finite | One 32 × 32-tile overworld sector and a 6-room dungeon | 32–64 tiles per side per sector and 6–16 rooms per dungeon | Design target |
| [The Legend of Zelda: Skyward Sword](../layouts/games/the_legend_of_zelda_skyward_sword.json) | Finite | A 60 × 60 m hub with a 45 × 20 m first destination | 100–300 m across per destination, sized separately from the hub | Design target |
| [The Legend of Zelda: Tears of the Kingdom](../layouts/games/the_legend_of_zelda_tears_of_the_kingdom.json) | Finite | One 2.5 × 2 km starter sky region | 60 km² design budget each for surface and underground, with skies budgeted by individual island | Design target |
| [The Legend of Zelda: The Wind Waker](../layouts/games/the_legend_of_zelda_the_wind_waker.json) | Finite | One 1 × 1 km sailing cell and an island with a 150 m playable span | 7 × 7 sailing cells, roughly 1 km per cell, with island spans of 100–400 m | Design target |
| [The Little Prince: Among the Stars](../layouts/games/the_little_prince_among_the_stars.json) | Finite | One walkable body about 80 m in diameter | 50–150 m diameter per traversal body | Design target |
| [The Long Dark](../layouts/games/the_long_dark.json) | Finite | One 2 × 2 km wilderness starter region | 55 km² across the connected survival regions, with cabins and caves sized separately | [Reference scale and targets](#other-sourced-scales) |
| [The Lord of the Rings: The Two Towers](../layouts/games/the_lord_of_the_rings_the_two_towers.json) | Finite | One stage with a 50 × 25 m envelope | 120–300 m of primary route per mission, with separate encounter spaces | Design target |
| [The Secret of Monkey Island](../layouts/games/the_secret_of_monkey_island.json) | Finite | 7 connected spaces in one opening area | 6–18 rooms per chapter or floor, each 5–25 m across where physical scale applies | Design target |
| [The Simpsons Game](../layouts/games/the_simpsons_game.json) | Finite | One stage with a 45 × 20 m envelope | 120–300 m of primary route per mission, with separate encounter spaces | Design target |
| [The Simpsons Wrestling](../layouts/games/the_simpsons_wrestling.json) | Finite | One 8–14 m wide ring or 10–20 m long fight strip | 8–14 m across per ring or 10–20 m along each fight strip | Design target |
| [The Sims](../layouts/games/the_sims.json) | Finite | One 30 × 30-tile residential lot | 20 × 20 to 60 × 60 tiles per lot, with neighbourhood map sized in lot count | Design target |
| [The Talos Principle](../layouts/games/the_talos_principle.json) | Finite | A 60 × 60 m hub with a 50 × 20 m first destination | 100–300 m across per destination, sized separately from the hub | Design target |
| [The Thrill of the Fight](../layouts/games/the_thrill_of_the_fight.json) | Finite | One 8–14 m wide ring or 10–20 m long fight strip | 8–14 m across per ring or 10–20 m along each fight strip | Design target |
| [The Witcher 3: Wild Hunt](../layouts/games/the_witcher_3_wild_hunt.json) | Finite | One 1 × 1 km starting region | 2–8 km² per major region, excluding separate interiors | Design target |
| [The Witness](../layouts/games/the_witness.json) | Finite | One 200 × 200 m opening district and a puzzle gate | One roughly 0.8 km² design island divided into puzzle districts | Design target |
| [Theme Hospital](../layouts/games/theme_hospital.json) | Finite | One 128 × 128-tile build site | 128–512 tiles per side per build site or scenario | Design target |
| [Theme Park](../layouts/games/theme_park.json) | Finite | One 128 × 128-tile build site | 128–512 tiles per side per build site or scenario | Design target |
| [Thief: The Dark Project](../layouts/games/thief_the_dark_project.json) | Finite | One 50 × 20 m objective site | 150–400 m across per mission site, grouped into larger outdoor sectors where needed | Design target |
| [Time Crisis](../layouts/games/time_crisis.json) | Finite | One 1–2 km course | 1–4 km per course, measured along the route | Design target |
| [Tom Clancy's Rainbow Six Siege](../layouts/games/tom_clancy_s_rainbow_six_siege.json) | Finite | One 70 × 50 m objective building with 2–3 playable floors and a 110 × 90 m outer approach | 50–100 m across per building, 2–4 playable floors, and 15–25 m of usable approach past each active side | Design target |
| [Tom Clancy's Splinter Cell](../layouts/games/tom_clancy_s_splinter_cell.json) | Finite | One 90 × 60 m infiltration site with a complete exit route | 90–250 m across per mission site, budgeting egress and stacked floors separately | Design target |
| [Tom Clancy's The Division](../layouts/games/tom_clancy_s_the_division.json) | Finite | One 600 × 600 m starting district | 6–16 km² per continuous city, with separate interior footprints | Design target |
| [Tomodachi Life](../layouts/games/tomodachi_life.json) | Finite | A 60 × 60 m hub with a 45 × 25 m first destination | 100–300 m across per destination, sized separately from the hub | Design target |
| [Tony Hawk's Pro Skater](../layouts/games/tony_hawk_s_pro_skater.json) | Finite | One 45 × 30 m arena | 30–120 m across per arena, with vertical tiers measured separately | Design target |
| [Torchlight](../layouts/games/torchlight.json) | Finite | One floor of 7 connected room units | 8–20 room units per floor, with large rooms using multiple units | Design target |
| [Touhou Bunkachou: Shoot the Bullet](../layouts/games/touhou_bunkachou_shoot_the_bullet.json) | Board or screen | One complete screen or board | One screen or board per ruleset or puzzle | Design target |
| [Touhou Koumakyou: the Embodiment of Scarlet Devil](../layouts/games/touhou_koumakyou_the_embodiment_of_scarlet_devil.json) | Finite | One stage of 3 camera screens | 6–18 screens per stage, or one scrolling viewport plus a timed course for autoscrollers | Design target |
| [Town of Salem](../layouts/games/town_of_salem.json) | No spatial map | One complete screen or board | NA for world dimensions. Use the title’s interface or scene count. | Design target |
| [Track & Field](../layouts/games/track_and_field.json) | Finite | One complete 50 × 5 m venue | One regulation or mode-specific playing surface per venue, with spectator space excluded | Design target |
| [TrackMania Nations Forever](../layouts/games/trackmania_nations_forever.json) | Finite | One 1–2 km course | 1–4 km per course, measured along the route | Design target |
| [Trivia Crack](../layouts/games/trivia_crack.json) | No spatial map | One complete screen or board | NA for world dimensions. Use the title’s interface or scene count. | Design target |
| [Tunic](../layouts/games/tunic.json) | Finite | One 45 × 20 m starting region | 8–18 linked spaces per region, 25–80 m across per major space | Design target |
| [Turbo Golf Racing](../layouts/games/turbo_golf_racing.json) | Finite | One 1–2 km course | 1–4 km per course, measured along the route | Design target |
| [Twisted Metal](../layouts/games/twisted_metal.json) | Finite | One 45 × 20 m arena | 30–120 m across per arena, with vertical tiers measured separately | Design target |
| [Ultima IV: Quest of the Avatar](../layouts/games/ultima_iv_quest_of_the_avatar.json) | Finite | One 32 × 32-tile overworld sector and a 6-room dungeon | 32–64 tiles per side per sector and 6–16 rooms per dungeon | Design target |
| [Ultima Underworld: The Stygian Abyss](../layouts/games/ultima_underworld_the_stygian_abyss.json) | Finite | One floor of 7 connected room units | 8–20 room units per floor, with large rooms using multiple units | Design target |
| [Uncharted 2: Among Thieves](../layouts/games/uncharted_2_among_thieves.json) | Finite | One stage with a 50 × 25 m envelope | 120–300 m of primary route per mission, with separate encounter spaces | Design target |
| [Undertale](../layouts/games/undertale.json) | Finite | 7 connected spaces in one opening area | 6–18 rooms per chapter or floor, each 5–25 m across where physical scale applies | Design target |
| [Unpacking](../layouts/games/unpacking.json) | Finite | One 4 × 4 m bedroom | 3–8 m across per room or 12–25 m across a multi-room home | Design target |
| [Unreal Tournament](../layouts/games/unreal_tournament.json) | Finite | One 45 × 25 m arena | 30–120 m across per arena, with vertical tiers measured separately | Design target |
| [Valheim](../layouts/games/valheim.json) | Finite | 2 × 2 km starter biome sector with a first dungeon | A generated disk of 10 km design radius, with dungeons sized separately | Design target |
| Valorant | Finite | 120 × 110 m starter benchmark | 13 accepted tactical maps with individual walking-surface spans and editor bounds | [Reference sample](#valorant) and [existing Ore layouts](#accepted-ore-tactical-maps) |
| [Vampire Survivors](../layouts/games/vampire_survivors.json) | Finite | One 30 × 20 m arena | 30–120 m across per arena, with vertical tiers measured separately | Design target |
| [Vandal Hearts](../layouts/games/vandal_hearts.json) | Finite | One 64 × 64-tile scenario | 48–128 tiles per side per scenario | Design target |
| [Vigilante 8](../layouts/games/vigilante_8.json) | Finite | One 50 × 20 m arena | 30–120 m across per arena, with vertical tiers measured separately | Design target |
| [Vintage Story](../layouts/games/vintage_story.json) | Streamed regions | A 2 × 2 km validation window around spawn | A streamed world with 1,000,000 × 1,000,000 blocks at default-preset scale | [Reference scale and targets](#other-sourced-scales) |
| [Virtua Fighter](../layouts/games/virtua_fighter.json) | Finite | One 8–14 m wide ring or 10–20 m long fight strip | 8–14 m across per ring or 10–20 m along each fight strip | Design target |
| [Warcraft III: Reign of Chaos](../layouts/games/warcraft_iii_reign_of_chaos.json) | Finite | One 64 × 64-tile scenario | 48–128 tiles per side per scenario | Design target |
| [WarioWare, Inc.: Mega Microgame$!](../layouts/games/warioware_inc_mega_microgame.json) | Board or screen | One complete screen or board | One screen or board per ruleset or puzzle | Design target |
| [What Remains of Edith Finch](../layouts/games/what_remains_of_edith_finch.json) | Finite | One 50 × 15 m floor with 8 spaces | 5–15 rooms per floor, with 40–150 m total building span where applicable | Design target |
| [Wii Sports](../layouts/games/wii_sports.json) | Finite | One complete 25 × 10 m venue | One regulation or mode-specific playing surface per venue, with spectator space excluded | Design target |
| [Wild Hearts](../layouts/games/wild_hearts.json) | Finite | A 60 × 60 m hub with a 45 × 25 m first destination | 100–300 m across per destination, sized separately from the hub | Design target |
| [Wipeout](../layouts/games/wipeout.json) | Finite | One 1.5 km lap | 1–4 km of centreline per circuit, with the road width sized separately | Design target |
| [Wolfenstein 3D](../layouts/games/wolfenstein_3d.json) | Finite | 6 connected spaces in one opening area | 6–18 rooms per chapter or floor, each 5–25 m across where physical scale applies | Design target |
| [Wordle](../layouts/games/wordle.json) | Board or screen | One 5-column, 6-row guess grid | One 5 × 6 grid per puzzle | Design target |
| [World of Goo](../layouts/games/world_of_goo.json) | Board or screen | One complete screen or board | One screen or board per ruleset or puzzle | Design target |
| [World of Warcraft](../layouts/games/world_of_warcraft.json) | Finite | One 2 × 2 km starting zone and one enterable dungeon | 3–12 km² per mainland zone across connected continents, with dungeons 100–350 m across | Design target |
| [Worms](../layouts/games/worms.json) | Finite | One 2-screen-wide terrain field | 2–4 camera screens across per destructible map | Design target |
| [WWE SmackDown vs. Raw 2011](../layouts/games/wwe_smackdown_vs_raw_2011.json) | Finite | One 8–14 m wide ring or 10–20 m long fight strip | 8–14 m across per ring or 10–20 m along each fight strip | Design target |
| [WWF No Mercy](../layouts/games/wwf_no_mercy.json) | Finite | One 8–14 m wide ring or 10–20 m long fight strip | 8–14 m across per ring or 10–20 m along each fight strip | Design target |
| [X-COM: UFO Defense](../layouts/games/x_com_ufo_defense.json) | Finite | One 40 × 40-tile tactical site | 32–60 tiles per side per tactical site with a separate globe campaign layer | Design target |
| [X-Plane](../layouts/games/x_plane.json) | Streamed regions | One 50 × 50 km training region with an airport and route | A global flyable surface, with runway and route lengths specified separately | Design target |
| [You Don't Know Jack](../layouts/games/you_don_t_know_jack.json) | No spatial map | One complete screen or board | NA for world dimensions. Use the title’s interface or scene count. | Design target |
| [Yu-Gi-Oh! Forbidden Memories](../layouts/games/yu_gi_oh_forbidden_memories.json) | Board or screen | One complete screen or board | One screen or board per ruleset or puzzle | Design target |
| [Zelda II: The Adventure of Link](../layouts/games/zelda_ii_the_adventure_of_link.json) | Finite | One 32 × 32-tile overworld sector and a 6-room dungeon | 32–64 tiles per side per sector and 6–16 rooms per dungeon | Design target |
| [Zone of the Enders](../layouts/games/zone_of_the_enders.json) | Finite | A 60 × 60 m hub with a 45 × 15 m first destination | 100–300 m across per destination, sized separately from the hub | Design target |
| [Zork](../layouts/games/zork.json) | Finite | 6 connected spaces in one opening area | 6–18 rooms per chapter or floor, each 5–25 m across where physical scale applies | Design target |
