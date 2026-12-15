# Breakdown: Fortnite (2017, the battle royale mode; the other players are AI)

Facts come from Wikipedia's article on the battle royale mode and search summaries for the storm, health and shield, inventory and building; Epic's and the fan wikis' own pages refused or were not reachable. Items marked (memory) were not found.
Our project facts come from `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

Up to 100 players drop from a flying bus onto one big island, scavenge weapons and healing, and fight while a deadly storm shrinks the safe area until one player (or one squad) is left. The twist that defines it is building: you harvest wood, stone and metal and place walls, ramps, floors and roofs in seconds for cover and height. What cannot be removed: the shrinking safe zone, loot found on the ground, one life per match, last-alive wins, and (in the building version) fast building. A no-building variant exists and is noted but not the focus. Here every other player is an AI bot.

## 2. Mechanics

**Camera and movement**
- **View**: third person, over the right shoulder, aim moves the camera; you can switch shoulder (memory).
- **Movement**: run, sprint, jump, crouch, sliding on slopes (memory); walk speed about 5-6 m/s (memory).
- **Bus and glider**: the match starts on a flying bus that crosses the island; you jump off whenever you like and free-fall (about 50 m/s; memory), open a glider to steer down to a landing spot; later in the match there are jump pads and rift tools (memory).
- **Fall damage**: landing from a height hurts and may kill (memory); gliding avoids it.
- **Swimming and vehicles**: you can swim and drive cars, boats and quads and other vehicles found on the map (memory); vehicles use fuel (memory).

**Combat**
- **Weapons**: pickaxe, pistols, shotguns, assault rifles, submachine guns, sniper rifles, explosives, bows and special weapons (memory); each has damage per shot, fire rate, magazine size and reload time (memory).
- **Rarity**: seven tiers common, uncommon, rare, epic, legendary, mythic, exotic; higher tiers hit harder (looked up).
- **Ammo kinds**: light, medium, heavy, shells, rockets (memory); picked up from floor and chests.
- **Aim and hits**: hold to aim down sights, bullet spread grows when moving (memory); headshots give extra damage (memory).
- **Health and shield**: start at 100 health and 0 shield; shield items add up to 100 (shield potion +50 up to 100; looked up); health items heal to at most 100 (memory).
- **Downed (squads)**: when health hits 0 in a squad match you crawl; a teammate can revive you; when your whole squad is down you are out (looked up in outline).
- **Elimination and respawn**: in solo play you are out when dead; reboot vans (since April 2019) can bring back a teammate, usually in an exposed spot (looked up).
- **Eliminations drop loot**: a dead player drops all items (memory).

**Resources and building**
- **Harvesting**: hit trees, buildings, rocks with the pickaxe to get wood, stone or metal (looked up); material limit 999 each (memory from search).
- **Building pieces**: walls, floors, ramps, roofs; each costs 10 materials (looked up); each built from a piece menu or shortcut keys.
- **Material strength**: wood builds fast and breaks easily, stone is middle, metal strongest and slowest (looked up); max health about 150 wood, 300 stone, 500 metal (looked up in a patch note; may differ now).
- **Editing**: open a piece and choose cut-outs (door, window) (memory).
- **Zero build version**: building removed and replaced by faster movement (looked up that it exists since 2022).

**World and match rules**
- **Storm**: the safe zone shrinks 12 times in one match (looked up, one source; older says 9+1); damage per second by circle: circles 1-5 do 1, circle 6 does 2, circle 7 does 5, circle 8 does 8, circles 9-12 do 10 (looked up); wait and shrink times per circle not found: wait about 60-120 s and shrink about 45-120 s (memory).
- **Loot**: floor loot in buildings, chests (glowing, make a sound), supply drops from the sky (memory), vending machines that spend materials/gold (memory); five inventory slots plus separate ammo and materials (looked up; later guides say six).
- **Modes**: solo, duo, trios, squads of four (looked up); ranked ladders (memory).
- **Win**: last player or squad standing (looked up).
- **Time**: a match lasts about 20 minutes (memory).
- **Map**: one big island with named places, a few biomes, rivers and mountains; size not found: about 3 x 3 km (memory).
- **Day and weather**: day only in most seasons (memory); the map changes between seasons (looked up: season events change it).
- **NPCs**: friendly and enemy computer characters were added in 2020 (looked up); wildlife such as chickens, boars and wolves (memory).

**Saving and UI**
- **HUD**: health and shield bars bottom left, weapon slots bottom right, minimap top right with the storm circle, players alive count, elimination count (memory).
- **Lobby**: a pre-game area where players wait; counts down to the bus (memory).
- **Progress**: a season pass of cosmetics only; no stat gain (looked up that pass exists; no gameplay effect: memory).
- **Chat and pings**: markers to tell squad where loot or enemies are (memory).
- **Emotes**: dances; used for fun and as a victory move (memory).

## 3. Themes and features

- Cartoony and bright, colourful look; humour and constant pop culture crossovers (not copied).
- Modes: battle royale in solo/duo/squad, with and without building, ranked, and rotating one-offs (looked up).
- Seasonal map changes and a story told by events; ours has none.
- Cosmetic skins, gliders, pickaxes; ours are our own models.
- Fast matches of 15-25 minutes; one life.

## 4. Level layout and count

- One large island map (style: a big landmass with about 15-20 named towns of different size, a ring of countryside, a river, a mountain range and a lake; counts memory), no walls; buildings have interiors with loot.
- Rules for ours: 1 island of about 1.2 x 1.2 km (smaller to fit the engine; chunks are endless in the walking sim but have no buildings with insides; so we need hand-placed towns), 12 towns of 8-20 buildings, 4 road loops, 3 biomes (meadow, snow, dunes from our block templates).
- Progression: land, loot, move with the storm, fight; the storm has 12 stages; the final circle is about 30 m wide (memory).
- Run length: 15-25 minutes (memory).
- Never copied: the island layout, named places, landmarks.

## 5. Everything with AI

Health class: 100 health plus 100 shield for a player; storm damage 1-10 per second; structure health 150-500.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | The other 99 players (AI bots) | Land at a chosen spot; loot until they hold 1 gun and some heals (about 90 s); move to stay inside the storm circle; fight enemies seen within about 60 m; build or hide when hit; heal at low health; at the end keep to cover. 100 players total; our matches may use 30 for engine limits. | **Bots** with random `h_*` / `s_*`-kit bodies (not the streamer's own); weapon use by data |
| E2 | Bot skill tiers | Accuracy 15%-70%, reaction 0.3-1.0 s, building ability none to fast; the "bot" fill in the original used the first level (looked up that bots exist since 2019). | table for bot settings |
| E3 | Squad teammates | Follow the leader within 15 m, revive if downed, share loot calls. | bots in the player's squad |
| E4 | Squad opponents | Move as a group, focus-fire, one reviver. | bot squads |
| E5 | The storm | A circle shrinking in 12 stages; damage by stage; the next safe circle is shown on the map before it shrinks. | **Burning cloud** (new model: red-orange swirling dome, a wall of mist) |
| E6 | Wildlife (chicken, boar, wolf) | Passive flee or hostile chase; drop food or small heals (memory). | [`bird`], [`boar`], [`wolf`] |
| E7 | NPC characters (enemy and friendly) | Guard a named place; hostile ones shoot at 30 m; friendly ones trade or give a quest (memory; added 2020). | **Camp guards** [`knight_enemy`, `robot_guard`] |
| E8 | Boss NPC with a vault key (memory) | A tough NPC (about 500 health, shield) at a fixed place; drops an item that opens a vault with strong loot. | **Vault warden** [`stone_golem`] |
| E9 | Reboot vans | A station that brings back a downed teammate after 10 s (memory). | **Revival pad** [`landing_pad`] |
| E10 | Vehicles (cars, boats, quads) | Driven by players and bots; take fuel; damage players hit (memory). | [`car_sedan`, `boat_small`, `go_kart`] |
| E11 | Supply drops | A crate falls by balloon at a random spot every few minutes (memory); lands with strong loot. | [`crate`] with a parachute (new picture) |
| E12 | Bus | A flying vehicle that crosses the island; at the end of the route it empties. | [`satellite`] or a new airship (new model: long blimp) |

## 6. Goals and achievements

- Goal: be the last alive. Lose: be eliminated. A match has one winner or winning squad.
- Achievements (our own words): land and loot; first elimination; first win; win with 5 eliminations; win without damage; win in squad; revive a teammate; build a ramp tower of 10 floors; harvest 1,000 materials in one match; find a legendary weapon; survive a final circle with 10 health; drive a vehicle 500 m; destroy a house; get hit by the storm and survive; eliminate with a headshot; use all five item slots; open 10 chests in a match; win 10 matches; 100 total eliminations; kill a vault warden and open the vault; drop at the farthest edge and win.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, logo, "Victory Royale", "Battle Bus", "the Storm", pickaxe, glider, V-Bucks, reboot vans | Our names: "Last Standing", airship, burning cloud, harvester, hang-glider, none, revival pad |
| Skins, emotes, named characters and brand crossovers | Our `h_*` and `s_*` bodies and our emotes |
| Island, named locations, landmarks | New island (section 4) |
| Weapon and item names, looks, rarity colours (colours are generic, kept) | Our own weapon models (see section 9) |
| Music and sounds | Our own |
| NPC characters | A1-style camp guards (section 5) |

Not-allowed list for a building agent: no original names or layout; no recreation of a known skin; no copied weapons' exact looks; no brand art.

## 8. Match against what we already have

Base: the block sandbox for health, creatures and the bow; the walking sim for third person and a big smooth world. Neither has a shooter, a team or 100 actors. First-person only in the sandbox, and a third person camera exists only without combat.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Third person shoulder camera, aim | third person fixed follow, no orbit | 25 | New aim camera |
| M2 Run, jump, crouch, slide | walking, no crouch or slide | 45 | Add crouch |
| M3 Bus, jump, glider, free fall | none | 0 | New |
| M4 Fall damage | fall damage in sandbox | 60 | Move to match; add glider rule |
| M5 Swimming and vehicles | flowing water slows; no vehicles | 5 | New |
| M6 Weapons by kind | bow, sword | 25 | Add guns, fire rate, magazine |
| M7 Rarity tiers | none | 5 | Data on items |
| M8 Ammo kinds | arrows | 20 | Several kinds |
| M9 Aim down sights and spread | bow draw | 15 | New |
| M10 Health and shield | health 20, armour | 40 | New 100/100 bars |
| M11 Downed and revive | none (death bundle only) | 5 | New |
| M12 Elimination and spectate | death and wake | 10 | Replace wake with out |
| M13 Dropped loot | death bundle | 55 | Bundle already drops items |
| M14 Harvesting | mining blocks | 50 | Sandbox only; need smooth world version |
| M15 Building pieces | place blocks | 50 | Sandbox blocks; add wall, ramp, floor kinds |
| M16 Material strength | block hardness | 60 | Data |
| M17 Editing | none | 0 | New |
| M18 Zero build | n/a | 100 | Nothing to do (omit building) |
| M19 Storm circle | hazards 3 dmg/0.6 s in a block | 20 | New moving zone |
| M20 Floor loot and chests | chests, loot | 60 | Sandbox chests; place by data |
| M21 Supply drops and vending | none | 5 | New |
| M22 Inventory 5 slots | 36 slots | 50 | Change count |
| M23 Modes solo/squad | none | 0 | New |
| M24 Win rule last alive | none | 0 | New |
| M25 Map and minimap | compass | 10 | New |
| M26 Day and weather | day and night | 50 | Fixed day |
| M27 Season map changes | none | 0 | Not needed |
| M28 HUD | sandbox HUD hearts, hotbar | 35 | New bars, count |
| M29 Lobby | menu | 25 | New countdown |
| M30 Pings, emotes | cheer clip | 15 | New |
| M31 Season pass | none | 0 | Not needed |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Bots (99 players) | sandbox bot (one) | 15 | New many-actor bot; bodies `h_*` 91 |
| E2 Bot tiers | none | 5 | Table |
| E3 Squad teammates | pet follows | 40 | Pet code reused |
| E4 Squad opponents | none | 5 | New |
| E5 Storm | lava hazard | 15 | New |
| E6 Wildlife | wander, flee, hostile | 80 | Existing `bird` `boar` `wolf` |
| E7 Camp guards | hostile creatures | 60 | `knight_enemy` `robot_guard` |
| E8 Vault warden | boss code | 45 | `stone_golem` finished |
| E9 Revival pad | none | 5 | New |
| E10 Vehicles | none | 5 | Props finished only |
| E11 Supply drops | none | 5 | New |
| E12 Bus | none | 5 | New model |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Island layout (12 towns) | endless chunks, fixed level | 30 | Hand build |
| F2 Buildings with insides and loot | house props | 40 | Level pieces 112 |
| F3 Biomes (meadow, snow, dunes) | six biomes | 90 | Reuse |
| F4 Weapon models | `bow`, `sword`, `knife`, `bomb` | 30 | Need guns |
| F5 Vehicles models | `car_sedan`, `boat_small`, `go_kart` | 85 | Reuse |
| F6 Bot bodies | people bodies 53 | 90 | Reuse |
| F7 PS1 look | renderer | 100 | Already there |
| F8 Sounds | `shoot`, `explosion`, `hurt` | 60 | Add more |

Counts: mechanics 31 + AI 12 + features 8 = 51 rows; at 80 or more: 6 of 51 (12%) (M18, E6, F3, F5, F6, F7).

## 9. To build (everything under 80)

**Code**
1. Match shell: many bots, bus drop, glider, shrinking storm, last-alive win (M3, M12, M19, M23, M24, M25, E1, E2, E4, E5, E12).
2. Shooter combat: guns, magazines, ammo, aim, spread, rarity, health and shield (M1, M6-M10).
3. Building in the smooth world: harvest, place wall/ramp/floor, edit, material health (M14-M17, M22).
4. Squads, downed and revive (M11, E3, E9).
5. Vehicles and supply drops (M5, M21, E10, E11).
6. Third person aim camera and crouch/slide (M1, M2).

**Model / art**
- About 8 gun models (pistol, shotgun, rifle, SMG, sniper, launcher, bow reuse, grenade); airship; burning cloud dome.
- picture wanted: the island overhead with 12 towns and a storm circle at 276 x 191.
- Sounds: gun shots by kind, build place, chest, storm hum, bus.

## 10. Not verified

- Looked up: Wikipedia (September 2017 release, 100 players, solo and squads, trios history, storm shrink idea, five items, seven rarity tiers, harvest and build materials, last alive wins, reboot vans, NPCs and bots, Zero Build); search summaries for storm circles (12 circles and the damage per circle, from one fan guide; an older source says 9) and for health 100 / shield 100 / inventory five slots; a patch note for structure health.
- Still from memory: most of section 2 (speeds, free fall, vehicles, ammo kinds, spread, fall damage, vending, supply drops, minimap, edit, emotes, match length, map size, town counts), storm wait and shrink times, final circle size, NPC and boss details.
- Our project: only `WHAT_WE_HAVE.md` read.
- Doubt: current structure health and storm numbers change every season; use the one a build agent confirms.
- Doubt: bot fill is real in the original; our 30-bot limit is an engine guess.
- Owner call: building is the game's trademark; kept as a mechanic, with new piece names and looks.
