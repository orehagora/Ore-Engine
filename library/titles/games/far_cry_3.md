# Breakdown: Far Cry 3 (2012, single-player campaign)

Looked up 28 Nov 2026 on Wikipedia (the game page, gameplay and development sections), the Gamer Guides intro page (counts of towers, relics, missions) and web-search summaries (outposts, map size, skill trees). Fandom, Giant Bomb, StrategyWiki and the Prima guide refuse or gave summaries only. Anything marked (memory) is listed in section 10.
Our side comes only from `library/titles/WHAT_WE_HAVE.md`. Edition: the 2012 original single-player only; co-op, multiplayer, the later spin-off and the sequels are not used.

## 1. Core idea

A first-person shooter on a big open island you may tackle in any order. Hostile camps (outposts) are cleared by stealth or by loud assault; clearing one frees the area and makes it a fast-travel point and a shop. Towers are climbed to reveal the map. You hunt wild animals and pick plants to craft bigger carrying pouches and healing syringes, and you earn skill points that unlock takedowns and survival perks. Wild animals also attack humans, so a fight can be turned by luring beasts. What cannot be removed: the open island with player-chosen order, the clear-a-camp loop with stealth versus assault, hunting for upgrades, and plant-crafted healing.

## 2. Mechanics

### Camera and view
- **M1 First person**: eye-level camera, weapon and hands in view (Wikipedia).
- **M2 HUD and map**: segmented health bar, ammo count, minimap and a full map that fills in as towers are climbed (Wikipedia for map reveal; HUD layout memory).
- **M3 Binoculars and tagging**: look through a lens and mark enemies so they show through walls (memory).

### Movement
- **M4 Walk, sprint, jump, crouch** (memory); swim (memory); climb towers by hand (Wikipedia says towers are climbed; method memory).
- **M5 Vehicles**: 6 kinds: buggies, all-terrain vehicles, cargo trucks, jet skis, boats, hang gliders (Wikipedia); a wingsuit later (Wikipedia).
- **M6 Fast travel**: from freed outposts (Wikipedia).

### Combat
- **M7 Firearms**: assault and sniper rifles, grenade and rocket launchers, silenced weapons (Wikipedia); pistols and shotguns (memory); 4 carry slots (memory).
- **M8 Melee takedowns**: combat knife with stealth and assault takedowns (Wikipedia); many variants per skill tree (search summary).
- **M9 Throwables and traps**: grenades and land mines (Wikipedia); molotov and throwing knife (memory).
- **M10 Weapon shops and upgrades**: weapons bought and modified with money; freeing towers makes regular weapons free (Gamer Guides).
- **M11 Alarm and reinforcements**: enemies that see you can trigger an alarm calling more (search summary).
- **M12 Health and syringes**: health restores by syringes made from green plants (Wikipedia); regeneration to the next segment (memory).
- **M13 Wildlife as weapon**: predators attack humans, AI-driven animal interactions (Wikipedia); luring and caged beasts (memory).
- **M14 Fire**: fire spreads in grass and burns enemies (memory).

### Resources and crafting
- **M15 Hunting**: skin animals for materials used for holsters and ammo pouches (Wikipedia).
- **M16 Plant crafting**: plants make syringes (Wikipedia) and brews with temporary boosts (memory).
- **M17 Money and shops**: cash from loot; shops in freed areas (Wikipedia: trading locations; cash memory).
- **M18 Skill trees**: 3 trees (Wikipedia); points from experience; some skills locked behind a kill challenge (search summary).
- **M19 Experience**: from missions and kills (search summary).

### World and rules
- **M20 Outposts**: 34 hostile camps over both islands (search summary), each cleared once then free (Wikipedia).
- **M21 Radio towers**: 18 (Gamer Guides); climbing and disabling a jammer reveals the map (Gamer Guides).
- **M22 Side missions**: hunting, assassination, timed supply runs, timed combat trials (Wikipedia); 5 side-mission kinds (Gamer Guides).
- **M23 Collectibles**: 120 relics in 4 sets of 30; letters and memory cards (Gamer Guides).
- **M24 Minigames**: poker, knife throwing, shooting challenges (Wikipedia).
- **M25 Day and night**: a cycle and weather (memory).
- **M26 Open island in two parts**: a northern and a southern island, the second opens after a story point (Gamer Guides); about 30 km2 (rough fan estimate, unreliable).
- **M27 Missions**: a linked main story; Gamer Guides lists 20 entries in each of two parts (entry count, not confirmed as missions) (memory).
- **M28 Over 250 hostile encounters** designed into the map (Wikipedia development section).
- **M29 Saving and difficulty**: autosave and manual save (memory); several difficulty levels (memory).

## 3. Themes and features

- A tropical island held by pirates and mercenaries: jungle, cliffs, beaches, ruins.
- Tone: sunburnt, hallucinatory, a tourist turning into a killer.
- Modes: single-player story, open play, side activities.

## 4. Level layout and count

- **F1 One open map in two parts** (Gamer Guides).
- **F2 34 outposts, 18 towers, 120 relics**, over 250 encounters (see section 2).
- **F3 Outpost design rule**: a camp of 4-12 soldiers (memory), several entry routes, a high spot for a sniper, an alarm point, often a caged animal. Style only, not a copy of a camp.
- **F4 Free choice**: story missions pull you across the map; outposts, towers and hunts any time (Wikipedia).
- **F5 Gates**: the second island opens by story; some areas are held back by enemy strength, not locks (memory).
- **F6 Pacing**: cut-scene, mission, free roaming; recurring boss-like confrontations (memory).
- **F7 Run length**: about 12-20 hours main story, 30+ with everything (memory).

picture wanted: a top-down sketch of one outpost showing entry lanes, sniper perch, alarm point and animal cage.

## 5. Everything with AI

Health and damage numbers were not found (memory).

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Light pirates (rifle, pistol) | Patrol in pairs, sight cone, shoot from cover, call alarm; the common unit (memory) | **Bone gunman** [`skeleton_warrior`] |
| E2 | Melee pirates (machete) | Rush the player at close range (memory) | **Hollow brawler** [`zombie`] |
| E3 | Heavy soldiers | Armoured, high health, slow, hit hard; flame or shotgun kinds (memory) | **Boiler brute** [`armoured_ogre`] |
| E4 | Snipers | Hold a high spot, long shots (memory) | **Perch archer** [`gargoyle`] ranged |
| E5 | Mercenary elites | Faster, better aim, flank (memory) | **Pale rider** [`knight_enemy`] ranged |
| E6 | Patrol vehicles and boats | A driver and a gunner on roads and water (memory) | new model: armed cart with two riders; [`boat_small`] |
| E7 | Alarm waves | Alarm or shout adds a wave from road or sea (search summary) | Same rule, wave from a spawner |
| E8 | Predators: big cats, boars, snakes, reptiles | Attack humans and other animals on sight; ambush; some stalk (Wikipedia: animals interact) | **Dune stalker** [`wolf`]; **tusked boar** [`boar`]; **coil** [`snake`]; **pit lizard** [`sewer_gator`] |
| E9 | Prey: deer, goats, pigs, birds | Wander, flee when seen; can be skinned (Wikipedia) | **Goat** [`goat`], **bird** [`bird`], **woolly** [`woolly`] |
| E10 | Sharks and water animals | Hunt near swimmers (Wikipedia mentions sharks) | new model: big grey-finned fish |
| E11 | Caged animals at camps | Released by the player to attack the camp (memory) | Cage prop [`item_crate`] plus a freed creature |
| E12 | Named villains and bosses | Scripted boss fights and a last fight (memory) | **Hulk captain** [`stone_golem`], last boss [`orc_brute`] re-coloured |
| E13 | Friendly islanders and merchants | Give missions, sell items, fight beside you in scripted parts (memory) | **Villager** [`h_farmer`], **trader** [`h_builder`] |
| E14 | Player | Protagonist who changes during the story | our player body |

## 6. Goals and achievements

- **Goal**: free the island and finish the story; the end has a choice (memory).
- **Lose**: health zero; reload the last checkpoint.

Achievement kinds (our words):
1. Finish the story.
2. Free every camp.
3. Climb every tower.
4. Clear a camp silently.
5. Kill ten enemies with fire.
6. Skin every animal kind.
7. Fill every skill tree.
8. Collect all relics.
9. Win at cards.
10. Make a very long-range kill.
11. Free a caged beast and watch it kill.
12. Drive, sail and glide in one run.
13. Do 20 silent takedowns.
14. Own all pouch upgrades.
15. Finish a timed trial.
16. Use every weapon kind.
17. Finish a supply run.
18. Kill a predator with a knife.
19. Free a camp without being seen.
20. Finish on the hardest setting.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, island, characters, villains, voice lines | New names and a new island |
| The 3 skill trees' names and skill lists | Our own three trees, own names |
| Specific camps, towers, missions, story, ending | Our own, from section 4 rules |
| Weapon names, brand-copied guns | Plain names (rifle, dart gun, crossbow) |
| Enemy and animal designs and names | Section 5 stand-ins |
| Music, tattoo art, island art | Ours |
| Relics, letters, memory cards | Our own collectible kinds |

Not allowed: no copy of an outpost, tower, story mission, character, line of dialogue, weapon name, tattoo art or soundtrack.

## 8. Match against what we already have

Base it would run on: the **block sandbox** for first person, health, creatures, bow, crafting and saving; the walking sim only for a smooth open island. Neither has guns, stealth, vehicles or outposts.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 First person | eye 1.6 m, hand | 75 | Add gun view |
| M2 HUD and map | hearts, compass, no minimap | 35 | Add minimap |
| M3 Binoculars | none | 0 | New |
| M4 Movement | no sprint, no swim | 50 | Add sprint, swim |
| M5 Vehicles | none | 5 | New |
| M6 Fast travel | none | 5 | Teleport points |
| M7 Firearms | bow only | 30 | Hitscan guns |
| M8 Takedowns | melee 0.45 s | 40 | Stealth kill |
| M9 Throwables | burst arrow | 25 | Grenades, mines |
| M10 Shops and mods | trade list | 35 | Weapon shop |
| M11 Alarm | none | 10 | Alarm and waves |
| M12 Syringes | food heals | 55 | Plant syringe |
| M13 Wildlife fights | creatures fight only the player | 20 | Creature vs creature |
| M14 Fire | burning creatures only | 15 | Fire spread |
| M15 Hunting | drops | 55 | Skins as drops |
| M16 Plant crafting | crafting grid | 55 | Recipes |
| M17 Money | none | 15 | Currency item |
| M18 Skill trees | none | 5 | New |
| M19 Experience | experience levels | 60 | Spend points |
| M20 Outposts | none | 10 | Camp data |
| M21 Towers | none | 10 | Climb and reveal |
| M22 Side missions | achievements only | 10 | Tasks |
| M23 Collectibles | none | 10 | Pickups |
| M24 Minigames | none | 0 | New |
| M25 Day and night | day cycle | 85 | Data |
| M26 Open island | endless chunks | 50 | Bounded island |
| M27 Missions | `next` chain | 15 | Mission set |
| M28 Encounters | spawning only | 15 | Placed spawns |
| M29 Save and difficulty | one save slot | 55 | Multipliers |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Light gunmen | ranged creature | 55 | Cover and alarm |
| E2 Melee pirates | hostile `zombie` | 75 | Data |
| E3 Heavies | `armoured_ogre` model, data attack | 60 | Data |
| E4 Snipers | ranged creature | 45 | Perch AI |
| E5 Elites | ranged creature | 45 | Flank |
| E6 Patrol vehicles | none | 5 | New |
| E7 Alarm waves | spawning | 25 | Wave trigger |
| E8 Predators | hostile and neutral | 75 | Data, hunt other animals |
| E9 Prey | passive, flee 2.2x | 85 | Data |
| E10 Water predators | none | 5 | Swimmer |
| E11 Caged beasts | none | 10 | Cage and release |
| E12 Bosses | boss code | 25 | Data |
| E13 Islanders and merchants | villager, trade | 45 | Mission giver |
| E14 Player | player actor | 70 | Our body |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Two-part island | endless world, realms | 30 | Bounded map |
| F2 Counts of camps and towers | none | 10 | Placed sites |
| F3 Outpost design | village cluster | 25 | Camp generator |
| F4 Free choice | endless world | 40 | Design |
| F5 Gates | gateways need items | 40 | Reuse |
| F6 Pacing | none | 10 | Design |
| F7 Run length | minutes per game | 5 | More content |

Counts: mechanics 29 + ai things 14 + features and layout 7 = 50 rows. At 80 or more: 2 of 50 (4%). Mechanics 1/29 (M25), AI things 1/14 (E9), features 0/7.

## 9. To build (everything under 80)

Code
1. Hitscan firearms with ammo, reload and recoil (M7, M9, M8, E1, E4, E5).
2. Stealth sense: sight cones, noise, alert levels, alarm and waves (M11, M3, E1, E4, E5, E7).
3. Placed content: bounded island with authored outpost sites, towers and spawns (M20, M21, M26, M28, F1-F4).
4. Skill tree and money with a shop screen (M17, M18, M10, M19).
5. Creature versus creature fights and caged release (M13, E8, E11).
6. Sprint, swim, climb (M4) and vehicles (M5, E6).
7. Fire spread (M14), fast travel (M6), side-task tracker (M22, M23).

Model / art
- Armed cart with two riders (E6), big grey-finned fish (E10), camp props: alarm box, watch perch.
- picture wanted: a minimap and weapon-shop screen for the HUD.

## 10. Not verified

- Looked up: Wikipedia Far Cry 3 (skill trees 3, vehicle kinds 6, over 250 encounters, weapon kinds, syringes from green plants, side mission kinds, minigames); Gamer Guides (18 towers, 120 relics in four sets of 30, list entry counts); web-search summaries (34 outposts, island split, map about 30 km2 from a fan post, skill tree themes).
- Still from memory: HUD layout, sprint/swim/climb details, 4 carry slots, camp soldier counts 4-12, enemy kinds E3-E6 and all health and damage, caged animals, fire spread, weather, difficulty levels, run length, ending choice, story mission totals (the 20 + 20 figure is a guide entry count).
- Edition: not confirmed that no sequel feature slipped in; the animal list in E8 is loose and should be checked.
- Read in our project: only `WHAT_WE_HAVE.md`.
- For the owner to decide: wildlife attacking humans is a series trademark; mechanic kept, designs changed.
