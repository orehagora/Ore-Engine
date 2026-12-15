# Breakdown: Assassin's Creed IV: Black Flag (2013, single player only; the 2026 remake and the multiplayer are not covered)

Facts came from Wikipedia, gamepressure.com (ship weapons) and web-search summaries (Prima, PowerPyx, Exophase; several of those described the 2026 remake, so only 2013 figures are used and marked); the rest is marked "(memory)".
Our own facts come from `library/titles/WHAT_WE_HAVE.md` only. Edition: the 2013 game. Compared against `library/titles/games/assassin_s_creed.md` (the 2007 first game): see section 2b.

## 1. Core idea

An open-sea pirate adventure with stealth and sword fighting on land. You sail your own ship across a big warm sea,
fight other ships with broadside cannons, board them to take cargo, raid forts, dive wrecks and hunt animals, then
step ashore in cities and jungles for free-running, stealth kills and duels. Money and loot upgrade the ship and
the character. Cannot be removed: the ship as a second playable body, the seamless sail-to-land hop, sea plus
land loops of loot and upgrades, the crowd and free-running of the land half, and the contracts you pick freely.

## 2. Mechanics

**Camera and view**
- **Camera**: third person on land and at the ship's wheel; a spyglass view scans ships and islands (Wikipedia).
- **Eagle-style sense**: a sense mode that tints people (same idea as the first game) (memory).
- **Viewpoints**: climb high points to reveal map markers (Wikipedia: high points for synchronization).

**Movement**
- **Free-running**: climbing and rooftop running as in the first game, plus tree and jungle running (memory).
- **Swimming and diving**: swim in the sea; a diving bell takes you to underwater wrecks (Wikipedia: wrecks to explore); breath limit (memory).
- **Ship sailing**: steer a brig, wind and sail speed (memory); ship-to-land transitions are seamless, with no loading (Wikipedia).
- **Crowd blending**: stand among a group to hide (memory, from the series).

**Combat on land**
- **Sword and counter**: counter-based melee, hold lock-on on one foe (memory).
- **Multiple weapons**: two swords at once, up to four pistols, a hidden blade pair, darts (sleep and berserk), a rope dart (memory).
- **Hidden blade kill**: silent kill on a foe who has not seen you.
- **Pursuit and escape**: guards chase; hide in haystacks or crowds (memory).

**Combat at sea (Wikipedia, gamepressure)**
- **Round shot**: basic cannon fire, long range, unlimited, aim is adjustable.
- **Heavy shot**: big hull damage, close range, limited ammo.
- **Swivel gun**: breaks hulls and masts after weak spots show; sets off fire barrels.
- **Chain shot**: breaks masts and slows the target, from forward cannons, limited ammo.
- **Mortar**: slow shells with big hull damage from far, limited ammo.
- **Fire barrels**: dropped in pairs behind the ship, explode on contact.
- **Ram**: reinforced bow, damage by contact.
- **Boarding**: your crew boards a weakened ship; capture it or sink it (Wikipedia: engage, board, capture, attack forts).

**Resources**
- **Health**: one health bar with segments, regenerates by itself and with medicine (memory).
- **Ship health and upgrades**: hull armour, broadside cannons, chase cannons, ram, shot types, mortar, swivel, fire barrels (search summaries; the original had a captain's-cabin menu); crafting from hunted skins and metals, "simplified" (Wikipedia).
- **Crew**: recruited crew boards ships and can be promoted to captain captured ships; crew cannot help in land fights (Wikipedia).
- **Hunting and fishing**: land hunting, fishing, and harpooning big sea animals (Wikipedia).
- **Money and cargo**: loot cargo from captured ships, sell or use it for upgrades (memory).

**World rules**
- **Seas, wind and storms**: weather and waterspouts at sea (memory); no day cycle on rails, there is a day cycle (memory).
- **Regions**: three main cities, two story places and about 50 other locations (Wikipedia). Land versus sea play is about 60/40 (Wikipedia).
- **Spyglass**: shows cargo and strength of ships, and whether an island has animals, treasure, high points and side quests (Wikipedia).
- **Fleet minigame**: a second layer where you send ships on trade routes (Wikipedia mentions Edward's Fleet; the rule is a menu game, memory).
- **Present-day frame**: no combat, explore offices, eavesdrop and hack mini-games (Wikipedia).

**Saving and UI**
- **Save**: automatic with checkpoints (memory).
- **UI**: health bar, ship hull bar, ammo counters, minimap with the wind arrow, map with markers (memory).

### 2b. What differs mechanically from the first game's breakdown (single player)

- **A second body, the ship**: the first game has horse travel only; here a whole sail-and-cannon combat system (seven weapons) is added.
- **Open world**: the first game is three cities and a kingdom; this is a connected sea with about 50 locations (Wikipedia).
- **No fixed nine-target loop**: the first game's "learn, then one kill" loop is replaced by free contracts and a story chain (memory); the investigation types (eavesdrop, pickpocket, informer) are not the main gate.
- **Crafting and economy**: new; the first game has none.
- **Hunting, fishing, diving, harpooning**: new.
- **Multiple weapons and pistols, two swords**: new; the first game's five-weapon set had no guns.
- **Health**: segmented health with regeneration; the first game's sync bar rises as you advance (memory).
- **Fleet minigame and crew**: new.
- **Present-day frame**: office exploration with no combat, replaces the first game's arm-chair frame.
- **Kept from the first game**: free climbing, crowd hiding, counters, hidden blade kill, sense mode, high points, flags-like collectibles.
- **The hub fortress and mentor structure**: gone; the player is a rogue with a pirate base.

## 3. Themes and features

- A sun-soaked island sea with jungle, beaches, sugar plantations, sea forts, ruins and wrecks.
- Three kinds of towns: a Spanish stone city, a British harbour town, and a pirate shanty town (Wikipedia).
- Pirate crew songs and a loud adventure tone.
- Treasure maps, buried chests, collectible song sheets.
- Naval contracts, assassination contracts, legendary ships (4, Exophase for the 2013 game).
- Present-day frame story with an office.

## 4. Level layout and count

- **Counts**: three main cities (Wikipedia: 3 main cities), 2 story places, about 50 other locations (Wikipedia); 4 legendary ships (Exophase for 2013); sequence count about 12 (memory; web results disagreed 7 versus 8 listed pages, unresolved).
- **Layout style**: one connected sea, islands of different sizes; land and sea blended with no loading (Wikipedia). Cities are dense with roofs and lookouts; islands have a jungle, a coast, a few huts; sea forts are walled bases on the sea edge.
- **Progression**: the story is a chain of sequences that unlocks the sea one region at a time; side content is free after the first hours (memory).
- **Run length**: about 20 hours for the story (memory); 40+ with everything.
- **Style we keep**: one sea, three towns, about 50 spots (islands, wrecks, forts, camps), seamless hop from ship to shore.

## 5. Everything with AI

Health class: light = one counter; medium = 2-4 hits; heavy = many hits; ship classes small / medium / large / legendary.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Citizens and workers | Walk routes in cities and plantations; flee in fights | **Villager walker** [`h_civilian`, `h_farmer`, `s_granny`, `h_builder`] |
| E2 | Dock workers and sailors | Stand or walk piers; idle | **Pier hand** [`s_worker`, `h_boarder`] idle |
| E3 | Merchants and shop keepers | Stationary traders (memory) | **Stallkeeper** [`s_chef`] |
| E4 | Town guards (British and Spanish soldiers) | Patrol in pairs; light-medium; swing swords; use pistols at range; chase when you are seen in high-profile actions | **Watch patrol** [`knight_enemy` retinted, `h_soldier`] sight cone about 15 m (memory) |
| E5 | Elite guards (heavy, armoured) | Stand still; block much; wide swings; heavy | **Steel warden** [`orc_brute`, `haunted_armour`] |
| E6 | Rooftop and tower sentries with muskets | Stand on roofs; shoot when you are in the open; light | **Ledge slinger** [`goblin`, `skeleton_warrior` as a ranged base] |
| E7 | Fort garrison | Many guards plus cannon batteries that fire at your ship | **Cliff battery** [`turret`] + guards |
| E8 | Hunters and brutes (bounty hunters, heavy melee) | Chase on notoriety (memory); heavy; a brute with heavy swings | **Dune brute** [`armoured_ogre`] |
| E9 | Animals on land (hares, boars, deer, crocodiles, jaguars, snakes, sharks in water (memory)) | Passive ones flee; predators attack within about 10 m (memory); drop skins | Passive: [`boar`, `goat`, `woolly`]; predators: [`wolf`, `sewer_gator`, `snake`, `alien_crawler`]; fish [`fish`] |
| E10 | Sea animals (whales, sharks) | Whales swim, can be harpooned from a small boat; sharks bite swimmers (memory) | **Sea whale and shark** (new models: long grey whale, fin shark) |
| E11 | Enemy ships (patrol small, medium, large, forts) | Sail a route; see you by a range (about 100 m, memory); close to broadside range; fire round shot; flee when hurt; can be boarded; classes have different health and speed | **Sail patrol** (new model: three-mast boat, our colours) in three sizes |
| E12 | Hostile fleets that hunt you | Spawn after a bounty (memory); larger and more frequent | **Hunter fleet** (same boat, darker) |
| E13 | Legendary ships (4) | Large, strong, with a unique pattern each (a full boss fight) | **Four storm ships** (new model: large ship, a unique mast each) |
| E14 | Your own crew | Follow you on the ship and in boarding; do not fight on land; can be promoted to captains | **Deck crew** [`ghost_pirate` retinted for a living crew; `s_pirate`] |
| E15 | Allied recruits (short-term fighters) | Hired fighters, short use (memory) | **Hired blade** [`h_swordsman`] |
| E16 | Story targets and bosses (about 10 named figures with guard groups) | Each is a set-piece: unaware until struck, then flee or duel; medium-heavy; some via ship chase | **Marks**: new characters [`s_gent`, `s_queen`, `s_knight`, `s_cowboy`, `s_punk`, `s_rocker`, `s_biker`, `s_astro`] each with a guard group |
| E17 | Assassination-contract targets (side) | Stationary or pacing; kill unnoticed for a bonus | **Contract mark** [`s_balding`, `s_gamer`, `s_skater`] |
| E18 | The mentor figure and the gang (allies) | Scripted allies, appear in missions | **Companion crew** [`h_swordsman`, `h_hunter`] scripted |
| E19 | Present-day office staff | Stand and talk; no combat | **Office worker** [`s_worker`, `s_gamer`] |

Behaviour patterns (for the building agent):
1. Citizen route; 2. Flee on danger; 3. Patrol with sight cone; 4. Alert to chase; 5. Lose track after hiding; 6. Musket sniper on roof; 7. Counter-blocker; 8. Guard group surround; 9. Fort battery with range; 10. Ship patrol on a route; 11. Ship broadside duel at range; 12. Ship flees when hurt; 13. Boarding hand-off to sword fight; 14. Legendary ship set piece; 15. Predator hunter; 16. Passive animal flee; 17. Whale and harpoon target; 18. Shark bite in water; 19. Bounty hunter fleet spawn; 20. Mark who flees; 21. Mark in duel; 22. Contract mark unaware; 23. Allied crew follow; 24. Cannon fire at your ship from forts; 25. Merchant idle.

## 6. Goals and achievements

- **Goal**: finish the story chain; free exploration, fleet and crafting are optional.
- **Lose**: health at zero on land (restart at checkpoint); ship hull at zero at sea (restart; memory).
- Achievement kinds: first ship sunk, first ship boarded, first fort taken, first hide, first leap off a mast, first dive, first whale harpooned, first animal hunted, first craft, first ship upgrade, defeat each legendary ship, all high points in one town, all chests in one town, all song sheets, all contracts of one kind, all upgrades of the ship, wreck of every kind explored, the hidden blade kill, a kill without alert, fleet minigame success, finish the story, 100 percent of collectibles.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The hero, his crew, his ship, the order and all named characters | New characters and a new ship (section 5) |
| The three real towns and real islands | Three invented port towns and invented islands |
| The frame story with the office | A different present-day frame (own story) |
| The real pirates and real events | Neutral invented crews (no real people) |
| The hidden blade, symbols, order names | A different silent weapon and different sign |
| The sea shanty list, music and voice | Our own songs; none copied |
| The legendary ship names and designs | Four new storm ships (E13) |
| The ship upgrade and recipe lists | New lists of the same kinds (section 9) |
| Real brand names (the tech company in the frame) | An invented company |
| Specific island layouts and mission chains | Counts and style only |

Not-allowed list for a building agent: no original character, ship, town, mission, shanty, symbol or music; no real pirates or places; no map copies.

## 8. Match against what we already have

**Read first:** the base is the **walking sim** (third person, fixed levels, no combat) and the **block sandbox** (combat, creatures). No boats, no water depth, no swimming, no free climbing, no stealth, no crafting in the walking sim. This needs a new base.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Third-person camera | walking sim follow camera | 50 | Add orbit |
| M2 Spyglass and sense mode | none | 5 | Zoom and tint pass |
| M3 Viewpoint reveal | none | 15 | Map reveal |
| M4 Free running and climbing | `climb` for creatures only | 15 | Player climb |
| M5 Swimming and diving | flowing water only, no depth | 10 | Depth, breath |
| M6 Ship sailing | no vehicles, no boats | 0 | Vehicle body with wind |
| M7 Seamless ship to shore | none | 5 | Streaming |
| M8 Sword counter fight | single swing | 15 | Counter, lock-on |
| M9 Multi-weapon, pistols | bow shots only | 25 | Ranged data |
| M10 Hidden blade kill | none | 10 | Silent kill |
| M11 Pursuit and hide | none | 5 | Alert, hide |
| M12 Ship cannons (7 kinds) | creature bolts, bow arrows | 15 | New projectile system |
| M13 Boarding | none | 0 | Hand-off to melee |
| M14 Segmented health, regen | health 20, heal by hunger | 55 | Data |
| M15 Ship hull and upgrades | armour, tool tiers | 25 | Upgrade list |
| M16 Crafting | `crafting.cpp` (sandbox) | 55 | New recipes; moves to base |
| M17 Hunting and fishing | creatures drop meat | 45 | Skins, fish |
| M18 Harpooning | bow | 25 | Water target |
| M19 Crew recruit and captains | none | 0 | Crew list |
| M20 Money and cargo | no money | 10 | Currency, cargo |
| M21 Fleet minigame | none | 0 | Menu game |
| M22 Weather and storms | no weather | 5 | Sky and wave |
| M23 Day cycle | sandbox day | 60 | Optional |
| M24 Contracts | none | 10 | Mission list |
| M25 Collectibles and map | pickups, compass | 40 | Map |
| M26 Auto save | sandbox save | 45 | Add to base |
| M27 Present-day office frame | none | 10 | Small level |
| M28 Achievements | `achievements.cpp` | 70 | Data |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Citizens | villager strolls | 40 | Routes |
| E2 Pier hands | passive | 40 | Idle |
| E3 Merchants | villager trade list | 45 | List |
| E4 Town guards | hostile | 30 | Patrol, suspicion |
| E5 Elite guards | data attacks | 45 | Block rule |
| E6 Musket sentries | `skeleton_warrior` ranged | 50 | Roof spot |
| E7 Fort and battery | `turret` model, ranged | 25 | Targets a ship |
| E8 Brutes | hostile data attacks | 45 | Heavy swings |
| E9 Land animals | passive/hostile creatures | 60 | creatures.json |
| E10 Sea animals | none | 10 | Water motion |
| E11 Enemy ships | none | 5 | Vehicle AI |
| E12 Hunter fleets | spawning | 15 | Spawn rule |
| E13 Legendary ships | boss code | 10 | Scripted |
| E14 Crew | pet follow | 25 | Follow |
| E15 Hired blades | pet fight | 40 | Short-use pet |
| E16 Story marks | boss code | 25 | Per-mark set |
| E17 Contract marks | neutral | 25 | Unaware state |
| E18 Companion crew | pet | 30 | Scripted |
| E19 Office workers | villager | 40 | Idle |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Connected sea and 50 locations | endless smooth world, fixed level | 20 | Water world needed |
| F2 Three main towns | fixed level of `items` | 20 | Hand-built |
| F3 Forts and ruins | `watchtower`, `gate_tower`, `temple_pyramid` | 65 | Pieces exist |
| F4 Jungles and plantations | worldgen props, `crop_rows_*`, `palm_tree` | 60 | Tune |
| F5 Wrecks | none | 10 | Underwater pieces |
| F6 Ship models (brig, patrol, legendary) | `boat_small` | 25 | New models |
| F7 Pirate look | `s_pirate`, `ghost_pirate`, `ships_wheel`, `anchor`, `cannon` | 80 | Pieces exist |
| F8 Story chain of sequences | `next` chain | 40 | Chain of records |
| F9 Present-day frame | none | 10 | Small room |
| F10 Treasure maps and chests | `treasure_chest`, chest in village | 60 | Placement data |

Counts: mechanics 28, AI things 19, features 10 = 57 rows. At 80 or more: 1 of 57 (2%): F7.

## 9. To build (everything under 80)

Code:
1. **Ship body and sailing: wind, speed, buoyancy, a vehicle** (M6, M7, M22, E11).
2. **Ship combat: seven weapons, hull health, boarding hand-off** (M12, M13, M15, E7, E11-E13).
3. **Water world: depth, swimming, diving** (M5, F1, F5).
4. **Land stealth and combat: climbing, counter, suspicion, hide** (M4, M8, M10, M11, E4, E5).
5. **Economy and crafting: money, cargo, crew** (M16, M19, M20, E14).
6. Hunting, harpoon, contracts, fleet menu (M17, M18, M21, M24, E10).
7. Sense mode and map (M2, M3, M25).

Model / art:
- Brig, small, medium and large patrol boats, four storm ships, whale, shark, fort gun battery.
- Three invented port town sets; jungle island kit; wreck pieces.
- picture wanted: a three-mast ship side view, for the modeller.

## 10. Not verified

- Looked up: Wikipedia (3 main cities, about 50 locations, 60/40 land-sea, crew rules, spyglass, hunting, harpooning, crafting, multiplayer land-only, fleet minigame, no combat in the present day); gamepressure.com (seven ship weapons and their ranges); web-search summaries (Prima, PowerPyx, Exophase; 4 legendary ships for the 2013 game; collectible counts found were for the 2026 remake and were not used).
- Still from memory: sequence count (12; results showed 7 versus 8 pages, unresolved), health regen, weapon set on land, sight range, whale, shark and predator behaviour, weather, bounty hunter fleets, save rule, run length, sense-mode name, crew promotion details, upgrade tiers.
- Prima's naval guide refused automated reads.
- Read in our project: only `WHAT_WE_HAVE.md`.
- Owner decision flag: the free-running hide-and-kill loop is the series' trademark; kept as mechanics with a different weapon and sign. The legendary ship fights may need the owner's call on how like the original they should be.
- No page text addressed me.
