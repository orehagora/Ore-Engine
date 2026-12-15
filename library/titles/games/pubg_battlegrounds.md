# Breakdown: PUBG: Battlegrounds (2017, the battle royale; the other players are AI)

Facts come from Wikipedia's article, the PUBG wiki on wiki.gg (blue zone table, Erangel page) and web-search summaries for armour. Anything not found is marked "(memory)".
Our project facts come from `library/titles/WHAT_WE_HAVE.md` only.
Version note: the zone table below is the older PC table on the wiki. A 2026 update made zone damage grow with time spent inside the zone and retimed the phases (search summary), so use the numbers a build agent confirms.

## 1. Core idea

Up to 100 players parachute from a plane onto a big map with no gear, scavenge weapons, armour and healing from buildings, and fight while a shrinking safe circle forces them together. One life; the last survivor or squad wins. What cannot be removed: starting with nothing, loot on the ground, a shrinking zone that damages people outside it, one life, last-alive wins, and long-range gunfights with real bullet travel and drop. Here every other player is an AI bot.

## 2. Mechanics

**Camera and movement**
- **View**: first person or third person; official competitive modes are third person only since 2026 (looked up).
- **Stances**: stand, crouch, prone, lean around corners (memory); vault and climb over low walls (memory).
- **Speeds**: run about 6 m/s, sprint about 7 m/s... (memory).
- **Swimming**: you can swim and dive (memory).
- **Plane and parachute**: the plane flies a changing line over the map each round (looked up); you jump when you choose, free fall about 55 m/s then open the parachute (memory) and steer.
- **Fall damage**: landing without a parachute from height hurts (memory).

**Combat**
- **Weapons**: pistols, SMGs, assault rifles, DMRs, sniper rifles, shotguns, light machine guns, melee (a pan, crowbar), throwables (frag, smoke, flash, fire) (memory).
- **Attachments**: scopes, muzzles, grips, magazines (memory).
- **Ballistics**: bullets have travel time and drop at long range (memory).
- **Recoil and spread**: recoil climbs while firing; movement widens spread (memory).
- **Ammo**: several calibres, picked up from loot (memory).
- **Firing modes**: single, burst, auto (memory).
- **Armour**: vest and helmet in 3 levels. Level 1 vest 200 durability 30% reduction, level 2 220 and 40%, level 3 250 and 55%; helmets 80/150/230 durability with the same reduction and they only reduce headshots (looked up in search summaries).
- **Health**: 100 (memory); no passive regeneration (memory); a boost bar from drinks and pills adds slow healing (memory).
- **Healing items**: bandage, first aid kit, medical kit, energy drink, painkiller, adrenaline syringe; each with a use time of 2-8 s and a cap (a first aid kit heals up to 75, memory).
- **Knocked and revive**: in team modes you crawl at zero health and a teammate can revive you; bleed-out about 90 s (memory).
- **Elimination**: at zero health in solo, or when the whole team is down (memory).

**World and match rules**
- **Players**: up to 100 (looked up). **Modes**: solo, duo, squads of up to 4 (looked up).
- **Safe zone**: it shrinks every few minutes toward a random point; outside you take damage; the edge is a blue wall (looked up). Erangel table: 9 phases; wait/shrink/damage per second: phase 1 270 s / 690 s / 0.4%; 2: 180/300/0.6%; 3: 130/220/0.8%; 4: 120/180/1%; 5: 100/160/3%; 6: 90/120/5%; 7: 70/100/7%; 8: 60/90/9%; 9: 30/90/11%; the first wait is 120 s (looked up, pubg.wiki.gg). Percent is of full health per second.
- **Red zone**: random circles are bombed after a warning of a few minutes (looked up).
- **Care packages**: a plane drops a crate at random, or at a flare gun; red smoke marks it; it has gear not found on the ground (looked up).
- **Vehicles**: cars, bikes, boats, buggies; fuel (memory); nine models on Erangel (looked up).
- **Loot**: spawns in buildings and on the ground; rarity by area (memory).
- **Backpack**: three levels that raise carry capacity (memory).
- **Match length**: no more than 30 minutes on average (looked up).
- **Doors and windows**: open and close, breakable glass (memory).
- **Weather**: clear, rain, fog variants and time of day by match setting (memory).

**Saving and UI**
- **HUD**: compass bar at top, health and boost bar at the bottom, players alive and kills at top right, minimap, ping markers (memory).
- **Lobby**: a pre-match island where players wait and can shoot freely (memory).
- **Spectate**: after death you may watch a teammate (memory).
- **Progress**: cosmetics and ranks; no gameplay power (memory).

## 3. Themes and features

- Grounded, realistic military look; a plain tone without a cartoon style. Ours is PS1 low-poly.
- Eight maps exist (looked up: from 1 to 64 km2); only one is the focus.
- Modes: normal and ranked; others such as arcade (memory).
- Bad weather and night variants.
- Every match the plane's line changes, so the landing places change.

## 4. Level layout and count

- The first map is 8 x 8 km with 4 major cities, 9 minor cities, 3 major landmarks and 4 terrain types (looked up, pubg.wiki.gg).
- Style: a landmass with a coast, a river, two or three hills, road loops between towns, bridges over water, and spread-out compounds and farms.
- Rules for ours: 1 island of 1.5 x 1.5 km (engine limit and fit), 2 large towns of 15-25 buildings, 4 small towns, 6 compounds, 4 terrain types from the block templates (meadow, wood, hills, dunes), 2 road loops, 1 bridge, 9 vehicles placed by data.
- Progression: land, loot, rotate with the zone phases (9 phases), fight at the end.
- Run length: up to 30 minutes (looked up).
- Never copied: the actual island layout, town names, positions of buildings.

## 5. Everything with AI

Health class: 100 for a player; zone damage 0.4%-11% of 100 per second; armour absorbs 30-55% per hit (looked up).

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Solo bots (up to 99 others) | Pick a landing spot near the plane line, loot to one gun, armour and heals in about 90 s, stay inside the zone, fight enemies seen within 80-150 m, heal when hit | bots with random `h_*`/`s_*` bodies |
| E2 | Bot skill tiers | Accuracy 15-70%, reaction 0.3-1.0 s, recoil control low to high, heal discipline | data table |
| E3 | Squad teammates | Follow the leader within 20 m, share loot calls, revive when down, drive when the player drives | bots in the player's squad |
| E4 | Opposing squads | Move as a group of 4, focus fire, one revives | bot squads |
| E5 | Blue zone | A circle of 9 phases; damage per second by phase (section 2) | **Burning cloud** (new model: red-orange wall of mist) |
| E6 | Red zone | A bombed circle after a warning; fire for about 2 minutes (memory) | **Shelling ring** (new picture: orange marker circle) |
| E7 | Transport plane | Crosses the map on a changing line, drops players | new model: blimp or `satellite`-like airship |
| E8 | Care package plane and crate | A plane drops a crate by parachute at random or at a flare gun | [`crate`] with a parachute |
| E9 | Vehicles driven by bots | Drive toward the zone centre, stop and fight when shot at | [`car_sedan`, `motorbike`, `truck_pickup`, `van_delivery`, `boat_small`] |
| E10 | Healing behaviour | Heal when out of sight and above 60% of the zone time; use boost items before fights | bot code |
| E11 | Camper pattern | Hold one building, shoot from a window, do not rotate until the zone hits | bot style |
| E12 | Rusher pattern | Push the nearest sound or enemy hot-drop | bot style |
| E13 | Looter pattern | Visit buildings in order, skip fights until geared | bot style |
| E14 | Long-range sniper pattern | Prone on high ground, leads moving targets | bot style |

No wildlife exists on the first map (memory).

## 6. Goals and achievements

- Goal: be the last player or squad alive. Lose: be eliminated (or your whole squad is down).
- Achievements (our own words): land and loot; first elimination; first win; win with 5 eliminations; win without healing; win as a squad; revive a teammate; drive a vehicle 1 km; reach the final circle; take a care package; survive a red zone; use every healing item; wear full level 3 armour; headshot a target at 200 m; win a match in third person only; get 10 eliminations in a match; play 10 matches; win 10 matches; finish with 5 health; eliminate someone from a moving vehicle.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, logo, "winner winner chicken dinner", map names, town names | "Last Standing", our own island and town names |
| Real gun names and looks (the assault, sniper, SMG lines), real brand logos | Invented weapon names and shapes (section 9) |
| Skins, clothing, emotes, the pan | Our own `h_*`/`s_*` outfits |
| Island layout and landmarks | Invented layout (section 4) |
| Vehicle names and looks | Our vehicle models |
| Music, voice, sounds | Our own |

Not-allowed list for a building agent: no real gun names or exact looks, no original map layout or town, no original logo or slogan.

## 8. Match against what we already have

Base: the block sandbox for first person, bow arrows with gravity, health, armour, hostile AI and chests. The walking sim has the third person camera and a large endless world, with no combat. No base has guns, teams, a zone or many actors.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 First and third person | first person (sandbox), third person (walking sim) | 40 | Both in one base |
| M2 Stances and lean | walking, no crouch | 25 | Add crouch, prone, lean |
| M3 Vault and climb | ladders, half-block steps | 20 | Add |
| M4 Plane, jump, parachute | none | 0 | New |
| M5 Transport plane | none | 0 | New |
| M6 Gun kinds | bow, sword | 15 | New guns |
| M7 Attachments | none | 0 | New |
| M8 Ballistics (travel, drop) | arrow gravity 12 m/s2 | 40 | Retune for bullets |
| M9 Recoil and spread | none | 0 | New |
| M10 Ammo and reload | arrows count | 10 | New |
| M11 Firing modes | none | 0 | New |
| M12 Throwables | `boomer` area attack | 15 | New thrown items |
| M13 Melee | melee 0.45 s | 50 | Retune |
| M14 Health 100, no regen | 20 health, hunger regen | 40 | Change |
| M15 Boost and healing items | food held 1.2 s | 30 | New items |
| M16 Armour levels, durability, headshot helmet | armour, wear | 45 | Add helmet slot |
| M17 Knocked and revive | none | 5 | New |
| M18 Fall damage | fall damage | 60 | Add parachute rule |
| M19 Swimming, diving | flowing water | 5 | New |
| M20 Vehicles | none | 5 | New |
| M21 Loot in buildings | chests, village loot | 40 | Place by data |
| M22 Backpack levels | 36 slots | 35 | Capacity levels |
| M23 Blue zone phases | lava hazard 3 per 0.6 s | 20 | New moving circle |
| M24 Red zone bombing | none | 5 | New |
| M25 Care packages and flare | none | 5 | New |
| M26 Match: 100 players, last alive | none | 0 | New |
| M27 Solo, duo, squad | none | 0 | New |
| M28 Minimap, map and pings | compass | 10 | New |
| M29 HUD | hearts, hotbar, compass | 30 | New bars |
| M30 Lobby island | menu | 25 | New |
| M31 Spectate | none | 0 | New |
| M32 Day and weather | day and night | 30 | Add weather |
| M33 Doors and glass | placed doors, glass | 60 | Reuse |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Solo bots | sandbox bot (one) | 15 | Many bots |
| E2 Bot tiers | none | 5 | Table |
| E3 Squad teammates | pet follows | 40 | Reuse code |
| E4 Opposing squads | none | 5 | New |
| E5 Blue zone | hazard | 15 | New |
| E6 Red zone | none | 5 | New |
| E7 Transport plane | none | 5 | New model |
| E8 Care package | none | 5 | New |
| E9 Bots driving | none | 5 | New |
| E10 Healing behaviour | bot eats | 30 | Extend |
| E11 Camper | none | 10 | New |
| E12 Rusher | hostile chase | 30 | Extend |
| E13 Looter | bot crafts and fetches | 30 | Extend |
| E14 Sniper | bot bow vs flyers | 25 | Extend |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Island layout | endless chunks | 30 | Hand build |
| F2 Towns, small towns, compounds | one block village | 40 | More towns |
| F3 Buildings with insides | huts, props | 45 | Level pieces |
| F4 Four terrain types | six block biomes | 85 | Reuse |
| F5 Roads and bridges | trails, `bridge_segment` | 50 | Roads |
| F6 Vehicle placement | none | 5 | By data |
| F7 Bot bodies | people bodies 53 | 90 | Reuse |
| F8 Weapon models | `sword` `knife` `bow` | 25 | Need guns |
| F9 Vehicle models | `car_sedan` `motorbike` `truck_pickup` `van_delivery` `boat_small` | 85 | Reuse |
| F10 Sounds | `shoot` `explosion` `hurt` | 60 | Add |
| F11 PS1 look | renderer | 100 | Already |
| F12 Care package crate | `crate`, no parachute | 70 | New parachute |
| F13 Music | two loops | 40 | More |

Counts: mechanics 33 + AI 14 + features 13 = 60 rows; at 80 or more: 4 of 60 (7%): F4, F7, F9, F11.

## 9. To build (everything under 80)

**Code**
1. Match shell: many bots, plane, parachute, zone phases, red zone, last-alive win, spectate, lobby (M4, M5, M23-M27, M30, M31, E1, E2, E5-E8).
2. Gun combat: guns, attachments, ballistics, recoil, ammo, firing modes, throwables, helmet slot, headshots (M6-M12, M16).
3. Survival kit: 100 health, boost bar, healing items, knocked and revive, backpack levels (M14, M15, M17, M22).
4. Squads and bot styles: teammates, opposing squads, camper, rusher, sniper, healer (E3, E4, E10-E14).
5. Vehicles: driving, fuel, bots driving (M20, E9).
6. Third person aim camera with crouch, prone, lean, vault, swim (M1-M3, M19).
7. Map: island with towns, roads and loot data (F1-F3, F5, F6).

**Model / art**
- About 12 gun models (pistol, SMG, 2 rifles, DMR, sniper, shotgun, LMG, pan-like melee, frag, smoke, flare), helmet and vest, backpack, blimp or plane, burning-cloud dome, parachute crate.
- picture wanted: the island top view with 2 towns, 2 road loops and a 9-phase circle plan at 276 x 191.
- Sounds: gun kinds, footsteps by floor, healing, zone hum, plane.

## 10. Not verified

- Looked up: Wikipedia (up to 100 players, solo/duo/squad of 4, first and third person, third person only for competitive since 2026, eight maps 1-64 km2, plane line changes, blue wall, red zones, care packages with flare, vehicles, average length 30 minutes at most, release dates); pubg.wiki.gg (the 9-phase table, Erangel 8 x 8 km with 4 major cities, 9 minor cities, 3 landmarks, 4 terrain types, 9 vehicle models); search summaries (armour durability and reduction by level).
- Still from memory: speeds, free-fall speed, stances, weapon lists, ballistics, recoil, healing items and caps, bleed-out time, backpack levels, lobby, HUD, weather, loot rarity.
- Our project: only `WHAT_WE_HAVE.md` read.
- Doubt: the zone table is an older PC table; a 2026 revamp changed damage to grow with time inside and moved phase times.
- Doubt: sources disagree on whether armour at zero durability still helps.
- Owner call: 100 AI players is far beyond what the engine runs today; choose a smaller count after the first test.
