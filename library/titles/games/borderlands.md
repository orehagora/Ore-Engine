# Breakdown: Borderlands (2009, single player and 4-player co-op; co-op partners are AI)

Facts looked up on Wikipedia (game page and Lilith page) and web-search result summaries of a bestiary guide and
level-cap news items (fan wikis that block automated reads were not opened). Base game only; the four DLC packs, the
level-cap patch and every sequel are left out except where noted. Our side comes from `WHAT_WE_HAVE.md`.

## 1. Core idea

A first-person shooter where every gun is made by a random generator, so the loop is: shoot things, loot something
slightly better, upgrade, go to a harder place. Four classes each have one timed special move (a "action skill") and
three skill trees. Shields recharge, health does not; death is cheap (you respawn at a station for a money fee) and
a downed player can be revived or can fight back from a second wind. Quests come from bounty boards and people and pay
experience, money and loot. What cannot be removed: random guns with parts and elements, rarity colours, shield plus
health, the class special move, big open hub-and-spoke wasteland maps with vehicles, and loot drops from everything.

## 2. Mechanics

Numbers looked up unless "(memory)" is beside them.

### Camera and movement
- **First person**: aim down the weapon with a zoom button; crosshair spreads when moving or firing (memory).
- **Walk, sprint, jump, crouch**: ordinary shooter movement; sprint speed about 1.5 x walk (memory).
- **Vehicles**: two-seat vehicles with a mounted gun for the passenger; the driver steers, can boost and run enemies over; others in the party ride along. Rides are used to cross the big maps.
- **Fast travel**: from station to station (memory).

### Combat
- **Gun types**: pistol, revolver, submachine gun, combat rifle, shotgun, sniper rifle, rocket launcher; plus grenade mods and melee (memory for the exact list).
- **Weapon slots**: 2 at the start, 4 later; plus 1 shield, 1 grenade mod, 1 class mod.
- **Random weapon generator**: each gun is assembled from parts (body, barrel, stock, sight, element) with a maker brand and level; about 16-17 million variants claimed by the developer.
- **Manufacturer traits**: each brand has a feel (cheap and fast fire, slow and heavy, burst, high accuracy, rocket-style) (memory).
- **Elements**: fire, shock, corrosive, explosive on guns; enemies and shields are weak or strong to them (memory).
- **Rarity colours**: items are colour-graded by rarity (white to orange or similar; tier count not confirmed, memory 7).
- **Shields**: a second health layer that recharges after a few seconds out of fire; types vary in capacity and delay (memory).
- **Health**: does not recharge; restored by pickups, kills and skills (memory).
- **Reload and ammo**: magazines, ammo of each gun type carried and found in boxes (memory).
- **Critical hits**: head shots multiply damage (memory).
- **Melee**: a quick butt strike (memory).
- **Action skill**: one per class, with a cooldown. Brick enters a rage that boosts melee and heals a little; Lilith turns invisible, moves much faster, and sends shock blasts at both ends; Mordecai sends a bird to attack the target in his sights; Roland drops an automatic turret.
- **Skill trees**: 3 trees per class; 1 point per level from level 5 (46 points at level 50, up to 69 with the two quest points); points can be taken back for money.
- **Down and revive**: a dead player can be revived by a partner, or earns a "second wind" by killing an enemy while down.
- **New-U station**: dying respawns you at the last station you passed and costs a share of your money (exact percent not found, memory about 7%).

### Resources and loot
- **Loot drops**: nearly every enemy and chest drops guns, shields, mods, ammo, money.
- **Level cap**: 50 in the base game (memory); free patch plus DLC raised it to 58 with the patch alone and 69 with the Knoxx DLC.
- **Experience**: kills, quests and challenges give it; enemies at higher level than you hit harder (memory).
- **Money and shops**: vending machines for guns, ammo and health; selling loot (memory).
- **Challenges**: per-weapon-type and per-action counters that give small bonuses (memory).
- **Class mods**: gear that adds skill levels.

### World and saving
- **Quests**: given by people and by bounty boards; reward experience, money, sometimes an item. Main quest is a chain; side quests are small hunts, deliveries and collections.
- **Co-op scaling**: up to 4 online or LAN, 2 split-screen on consoles; enemy health and loot rise with player count (memory).
- **Saving**: automatic at stations and on quest steps; characters are kept across games.
- **Trading and dropping items between players** (memory).

## 3. Themes and features

- A dry, dusty, scrap-built frontier planet: canyons, mining towns, salvage yards, ice, a final desert.
- Cel-shaded comic style with thick ink outlines (our PS1 look replaces this).
- Dark-humour comic tone with named loud characters; every shop and station talks (replaced by our own).
- Co-op play with shared loot rules and a lead player who owns the story state.
- A vault-hunt story: collect key pieces, reach a final boss behind a big door.
- DLC themes (zombie island, arena, military base, robot attack) are out of scope.

## 4. Level layout and count

- Layout style: a few large open "region" maps (open desert, mining area, salvage yard, ice area) joined by gates and vehicle roads; each region has a safe town or station with shops and bounty board, outposts with camps, and nests (skag, spiderant, rakk). Roughly 8-10 regions in the base game (memory); no exact count found.
- Progression: story quest unlocks the next region; side quests inside each region are optional. Enemy level rises per region, so the order is nearly fixed.
- Pacing: arrive in a town, take 3-6 quests, clear camps, fight a boss at the end of a chain, ride on.
- Run length: 20-25 hours for main plus side quests, about half for main only (memory).
- Gates: vehicle-only roads, locked doors opened by quest objects, a final vault door.
- Never copied: any region's actual shape, the quest list, the vault.

## 5. Everything with AI

Health class: light = 1-3 mags of a starter gun; medium = about 5-10; heavy / badass = tens; boss = a long bar.
Replacements are different creatures or people; all named things are new. Co-op partner AI is E19.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Small canine-like beasts, pups and whelps (skag family, young) | Notice by sight at medium range, charge in packs of 3-6 and bite; light health; leap when close. | **Gristle runner** [`alien_crawler`]: eyeless four-legged crawler; packs of 4. |
| E2 | Adult and elder skags (bigger, with spitting or acid versions) | Charge and bite; adults can rear back and spit a ball of acid or fire at range; fire / shock / corrosive variants; medium to heavy health. | **Dune wyrmling** [`wyrm`] low scaled beast; spits a coloured glob for the element. |
| E3 | Alpha skag (big, rare, leads a pack) | Heavy health; bite and a lunge; spawns in a nest with pups. | **Matriarch wyrm** [`wyrm`] retinted, larger, ridged back. |
| E4 | Large ant-like insects, small to king and queen (spiderants) | Swarm in numbers; fast scuttle; bite and, in bigger sizes, a spat attack; badass types with fire, shock or corrosive; queen heavy, spawns lesser ones. | **Quarry beetle** [`giant_beetle`] and **Hive mother** [`spider_queen`] for the big one. |
| E5 | Winged scavenger flyers (rakks) | Fly in loose groups; dive at the player; feeders and bloated ones are bigger; hive nest spawns defenders and kamikaze ones that explode on contact. | **Husk wasp** [`wasp_swarm`] groups of three; kamikaze = **hover mine** [`hover_mine`]. |
| E6 | Large ape-like heavy melee brutes (bullymongs) | Throw rocks at range, pound and charge in melee; heavy health, slow turns; some are badass. | **Boulder yeti** [`yeti`] retinted grey-green; throws stones, ground slam. |
| E7 | Human outlaws, three tiers (thug, raider, killer) with guns, plus badass leaders | Patrol camp; notice at 20-30 m; shoot from cover and flank; throw grenades; pistols to rocket launchers by tier; light to medium health; shield on the stronger. | **Scrap raiders**: use `goblin` and `orc_brute` bodies kitted differently; shoot with bolts (bolts exist), grenades new. |
| E8 | Maniac melee outlaws (psychos: normal, burning, badass) | Run at you at high speed screaming, melee swing; burning type is on fire and explodes. | **Ragged runner** [`imp`] wiry, wrapped in rags, blue instead of red. |
| E9 | Big armoured human enforcers (bruisers) | Slow, heavy health and shield, rapid heavy swings and charge. | **Plate marauder** [`armoured_ogre`] or [`stone_golem`]. |
| E10 | Burrowing arthropods (scythids; crawlers, bursters, giants) | Pop out of the ground, clamp or spit poison, burst into smaller ones on death; giant types heavy. | **Sand worm** [`sand_worm`] (bursting) and **scorpion** [`scorpion`]. |
| E11 | Ancient guardian machines (eridian guardians, tiers up to arch and badass; spectres and wraiths in one quest) | Heavy; fire energy bolts at range, teleport short distance; some spectral. | **Hum sentinel** [`floating_eye`] and **wraith** [`wraith`]. |
| E12 | Fixed turrets (gatling, rocket, small) | Stand still, shoot when in sight within 30 m, high damage, armoured front. | **Turret** [`turret`] as is. |
| E13 | Enemy patrol vehicles (outriders, patrols) | Drive in circles near camps, mounted gun, chase the player's vehicle. | New model **rust buggy** (open frame, blunt grille); needs enemy driving AI. |
| E14 | Scavenger birds (trash eaters, corpse eaters) | Wander near bodies, flee when shot; harmless ambient. | **Bird** [`bird`]. |
| E15 | Named boss outlaws (starter boss with two pet beasts; a bruiser trio; a fort lord; a plot boss) | Fixed arena with guard waves, one signature move each (charge, grenade volley, shield bubble), loot a drop; boss bars. | One **boss pattern set** (see below); each a new named character. |
| E16 | Optional big bosses (giant beetle-worm with adds; hive queens; skag giant) | Huge health, summons adds, weak spot, long arena loop; rare loot. | **Hive mother** [`spider_queen`], **wyrm** large version. |
| E17 | Final boss ("the destroyer") | Huge tentacled thing in a vault; summons small parasites; attacks with tentacle slams and a beam; weak points. | **Pit warden**: new model, huge eyed bulb with six arms; keep slam, beam and add summons. |
| E18 | Town people, shopkeepers, quest givers and a companion robot | Stand in towns; talk through a text box; shops sell items. | Our own named people from the presets (`h_*`); a **vending kiosk** [`vending_machine`]. |
| E19 | The three co-op partners (other players) | AI that keeps within 20 m of the lead, picks a class and plays it: soldier-type deploys turret then shoots, hunter-type snipes from range, brawler-type charges melee, siren-type uses speed and area burst; revives downed partners within 5 s if safe; shares ammo; picks up loot only for its own class; switches targets to the one nearest the lead; retreats to heal at health below 30%. | New **partner AI**; bodies from `h_soldier`, `h_hunter`, `h_fighter`, `s_ninja`. |

Boss pattern coverage: charge, rock throw, grenade volley, shield bubble, beam, adds summon, weak-point exposure,
burrow and pop out, ground slam, retreat to cover; covered by E6-E17.

## 6. Goals and achievements

- Win: reach and defeat the final boss. Lose: none; death is a fee and a respawn.
- Work towards: levelling to the cap, a better gun for each element, completing quest chains, a full set of challenges.
- Achievement kinds (our words): 1 first kill; 2 reach levels 10, 25, 50; 3 finish the first boss; 4 finish the plot; 5 finish n side quests; 6 collect a gun of top rarity; 7 kill n enemies with each gun type; 8 revive a partner; 9 survive a second wind; 10 ride a vehicle over n enemies; 11 spend all skill points in one tree; 12 fire each element; 13 head-shot n enemies; 14 find all hidden chests in a region; 15 beat an optional boss; 16 earn n money; 17 complete a quest at a level higher than yours; 18 play an hour in co-op; 19 empty a nest.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The planet, the vault, the key pieces story | A new frontier story; replaced in our record's text |
| Four hunter characters (names, looks, voices) | Four new classes: gunner, scout, brawler, trickster; presets `h_soldier`, `h_hunter`, `h_fighter`, `s_ninja` |
| All named bosses and named quest givers | New names; new models per E15-E17 |
| Skags, rakks, spiderants, psychos, bullymongs, scythids | New species per section 5 |
| The robot companion and the shop names | New: a trash robot and our own kiosk names |
| Gun brand names, rarity names, the art style | Our own makers (e.g. "Ironbark"); PS1 style |
| Story dialogue, quest text, region shapes | Written fresh; layout as rules (section 4) |
| The original's licensed or composed music | Our `music_walk`; own tracks |

Not allowed for a building agent: any original name, any quest or region layout, the vault, the voice lines, the
brand names, the cel-shaded look, the gun list.

## 8. Match against what we already have

Base: the block sandbox (first person, combat, health, creatures) is the nearest. Shooting guns exists only as the
bow and creature bolts. No guns, ammo counts, shields, loot generator or multiplayer.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 First person | sandbox first person | 80 | As is |
| M2 Walk, jump | sandbox mover | 80 | Tune speed |
| M3 Sprint, crouch | none | 10 | New speed states |
| M4 Vehicles | none (`rideable` flag only) | 0 | New vehicle controller |
| M5 Fast travel | none | 10 | Teleport between stations |
| M6 Guns and hitscan | `bow.cpp` | 25 | Fast bullets, ammo types, spread |
| M7 Weapon slots | hotbar and bag | 40 | 4 gun slots + shield + mod slot |
| M8 Random weapon generator | `items.json` fixed lists | 5 | Data-driven part rolls |
| M9 Manufacturer traits | none | 5 | Part tables |
| M10 Elements | lava `harms`, fire on creatures | 20 | Status types on shots |
| M11 Rarity colours | none | 5 | Item field and tint |
| M12 Shields | armour slot | 20 | Recharging layer |
| M13 Health | 20 hearts | 70 | Numbers; add scale |
| M14 Reload and ammo | arrow count | 30 | Magazines and per-type ammo |
| M15 Critical hits | none | 0 | Head box on creatures |
| M16 Melee strike | `attack` | 60 | Faster, short |
| M17 Action skills | none | 0 | Per-class timed ability |
| M18 Skill trees | experience only | 10 | Trees, points, respec |
| M19 Down and revive | death bundle | 20 | Downed state, revive by AI |
| M20 Respawn station and fee | bed, `_wake` | 50 | Stations and money fee |
| M21 Loot drops | `drops` | 70 | Gun drops from the generator |
| M22 Level cap and experience | `survival.cpp` xp levels | 60 | Longer curve, enemy levels |
| M23 Money and shops | trade swaps | 25 | Money, kiosks, sell |
| M24 Challenges | achievements | 30 | New counters |
| M25 Quests and boards | none (achievements only) | 5 | Quest system |
| M26 Co-op scaling | none | 0 | Scale per partner |
| M27 Save | sandbox save | 70 | Extend fields |
| M28 Item trading between players | none | 0 | Partner AI trade |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Pack beasts | `alien_crawler`, hostile AI | 70 | Pack counts; add leap |
| E2 Spitting beasts | `wyrm`, ranged | 60 | Spit bolt with element |
| E3 Alpha | `wyrm` | 60 | Larger, nest link |
| E4 Swarm insects | `giant_beetle` climber | 65 | More numbers, king |
| E5 Flyers | `wasp_swarm` motion set | 35 | Flying AI for non-dragon |
| E6 Rock-throwing brute | `yeti`, ranged data attack | 55 | Throw and slam |
| E7 Outlaws | `goblin`, ranged | 50 | Cover, flank, grenades |
| E8 Rushing melee | `imp`, hostile | 70 | Faster, burn blast |
| E9 Heavy enforcer | `armoured_ogre` | 60 | Shield, charge |
| E10 Burrowers | `sand_worm` static | 25 | Burrow and pop |
| E11 Guardian machines | `floating_eye` | 30 | Teleport exists, fly new |
| E12 Turrets | `turret` | 75 | Ranged data attack |
| E13 Enemy vehicles | none | 0 | Vehicle AI |
| E14 Ambient birds | `bird` | 60 | Flee when hit |
| E15 Boss outlaws | boss code, no creature | 30 | Boss data |
| E16 Optional bosses | `spider_queen` | 25 | Adds, weak point |
| E17 Final boss | dragon code | 30 | Arms, beam, adds |
| E18 Town people | villagers | 50 | Talk and shop |
| E19 Partner AI | pet AI, sandbox bot | 25 | Roles, revive, class skills |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Open region maps | endless smooth world | 40 | Handbuilt regions, camps |
| F2 Towns with kiosks | `village.cpp` | 40 | Stations, boards |
| F3 Camps and nests | none | 10 | Placed spawns |
| F4 Quest chain | none | 5 | Quest data |
| F5 Gates and locked doors | none | 10 | Quest-opened gates |
| F6 Boss arenas | realms | 30 | Arena with fog |
| F7 Boss bar HUD | boss bar | 85 | As is |
| F8 Shield and ammo HUD | sandbox HUD | 25 | New bars |
| F9 Gun models | `bow`, `knife` | 20 | Pistol, rifle, shotgun models |
| F10 Desert textures | `sand`, `rock_face` | 60 | More rocks, metal |
| F11 Sounds (shoot, hit, boss) | `shoot`, `projectile_hit` | 70 | Add guns |
| F12 Co-op session | none | 0 | AI partners in one process |
| F13 Day and night | sandbox day | 80 | Optional |
| F14 Achievements | `achievements.cpp` | 75 | New list |

**Counts:** 28 mechanics, 19 AI things, 14 features = 61 rows. At 80 or more: 4 of 61 (7%: M1, M2, F7, F13).

## 9. To build (everything under 80)

### Code
1. **Gun system**: hitscan and projectile guns, magazines, ammo types, recoil, element (lifts M6, M10, M14, E7).
2. **Random loot generator and rarity** (M8, M9, M11, M21).
3. **Shield layer and health HUD** (M12, M13, F8).
4. **Partner AI with roles and revive** (E19, M19, F12).
5. **Action skills and skill trees** (M17, M18).
6. **Vehicles and enemy drivers** (M4, E13).
7. **Quest system and boards** (M25, F4, F5).
8. **Enemy extras**: leap, spit, burrow, rock throw, flying non-boss (E2, E5, E6, E10).
9. **Money, kiosks, respawn fee** (M20, M23).
10. **Boss data and arenas** (E15-E17, F6).
11. **Hand-built region maps with camps and nests** (F1, F3).

### Model / art
- Gun models: pistol, revolver, SMG, rifle, shotgun, sniper, launcher (F9).
- Rust buggy (E13); Pit warden (E17); boulder yeti retint; kiosk retint.
- picture wanted: a desert region with a camp, for tone.

## 10. Not verified

- Looked up: Wikipedia (players, weapon slots, classes and skills, generator count, level cap patches, DLC list, respawn rule, vehicles seats); a bestiary guide summary (enemy families and tiers, boss names); a level-cap news summary (46 skill points to level 50, 69 maximum).
- Still from memory: number of regions, exact respawn fee, gun type list, rarity tier count, sprint speed, elements and their effectiveness, shield behaviour, health regen, headshot rule, challenge system, co-op scaling, trading, quest counts, playtime, the attacks of each enemy family. Enemy behaviours in section 5 are from memory on top of the bestiary names.
- Edition: base game only; "Knoxx" level raise and the free patch are noted as later.
- Our project: only WHAT_WE_HAVE was read.
- Owner decision: the four-class co-op and element-loot loop are the trademark; mechanics kept, names and looks changed.
