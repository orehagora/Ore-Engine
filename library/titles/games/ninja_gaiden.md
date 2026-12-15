# Breakdown: Ninja Gaiden (2004, single-player third-person action; the original Xbox release, not Black, Sigma or the sequels)

Facts looked up on Wikipedia (chapters, release, blocking, ultimate technique, essence use) and a web-search summary of a Hurricane-Pack guide (weapon and enemy counts, boss list). That guide mixes base-game and expansion content, so counts are marked where they may include later additions. Our side comes from `library/titles/WHAT_WE_HAVE.md`.

## 1. Core idea

One ninja, one blade, a long run of fast fights against groups that attack from all sides, in a chain of 16 chapters ending in boss fights. Combat is about reading attack tells, blocking or rolling, and answering with light/heavy combos and a ranged attack, then collecting the glowing essence the dead drop to heal, recharge magic and buy gear. It is hard on purpose; checkpoints are statues. What cannot be removed: fast melee with a dodge roll, block and a high-damage finisher, enemies that surround and grab, the three-colour drops, and bosses that need a learned pattern.

## 2. Mechanics

**Camera and view**
- **Follow camera**: the default camera centres on the player but is criticised for locking onto scenery; a manual camera arrived in the later Hurricane Packs (so absent in the base game). (Wikipedia)

**Movement**
- **Run and jump**: fast run, jump, double jump (memory), a roll to dodge.
- **Wall running**: runs along walls, jumps off them, swings between poles, runs over water. (Wikipedia)
- **Wall climb and wall jump** between two near walls. (memory)

**Combat**
- **Light and heavy attack**: two buttons chained into combos; each weapon has its own combo list. (memory)
- **Block**: a dedicated block button; guard can be broken by strong hits and grabs; rolling dodges. (Wikipedia)
- **Counter-throw**: special move on a blocking-recovery moment; needs no stats. (memory)
- **Ranged secondary**: shuriken, incendiary shuriken, windmill shuriken, bow, strongbow, explosive arrows, big-cannon shells (7 secondary types, guide mixed with expansion).
- **Ninpo (magic)**: spells such as a fire ring, ice storm, lightning; uses a red-essence-charged meter; the caster cannot be damaged while casting. (search summary)
- **Ultimate technique**: draw nearby essence to unleash a heavy hit; brief invincibility; later editions removed the essence need. (Wikipedia)
- **Signature move**: a spinning piledriver on a downed or airborne enemy, done with the light weapons. (Wikipedia)
- **Health**: one life bar with an amber (recoverable) segment; blue essence restores life; a healing item can be held. (memory)
- **Enemy grabs and breaks**: some enemies grab you, break your block with strong blows or a throw. (Wikipedia: strong attacks or grapples)

**Weapons and items**
- **Melee weapons**: the guide lists 11 (Dragon Sword, nunchaku, flail, warhammer, great sword, spear gun, wooden sword, "unlabored flawlessness", a katana, a sealed dark blade, plus the staff marked as new); the base game had fewer, about 8 (memory).
- **Muramasa's shop**: buys with yellow essence: 14 stock items (elixirs, a rebirth talisman, ammo, scrolls, arts); weapons are earned by giving him golden scarabs (5 for the first weapon up to 50 for the sealed blade).
- **Collectables**: 45 life upgrades, 6 jewels, 5 spirit items, 8 big upgrades, 4 talismans, 50 scarabs (guide count may include the expansion).
- **Keys**: three key items open gated areas.
- **Trick chests**: 7 fish chests, 5 bat chests (expansion mix).

**Essence**
- **Three colours**: blue restores health, red recharges ninpo, yellow is money.
- **Weapon upgrade**: shop purchase of weapon levels. (memory)

**Saving and UI**
- **Save points**: dragon busts spread through levels; resting at one saves and can heal.
- **Difficulty**: the demo had 2 settings; the original had normal and hard (memory); the later editions added more.
- **UI**: life bar and ninpo meter, weapon icon, essence count; no minimap.

## 3. Themes and features

- Modern-ninja action, a ruined city, canals, a tunnel, airships, a jungle, caves, a fiery lower world; tone dark and serious.
- Enemies are mostly "fiends" (humans turned monstrous) led by three greater fiends; a rival clan of black-clad ninja; a mechanised army.
- Long chapters, one hub-less path, back-tracking through unlocked areas.
- Lots of secrets, a shopkeeper who appears at statues.
- Hard: death is common; many players restart a section many times.

## 4. Level layout and count

- **Layout style**: 16 chapters (Wikipedia), each a linear run through connected areas with side rooms and loops; fight arenas are small rooms or courtyards that fill with enemies; platform sections use wall-run and pole-swing; some chapters are just a boss.
- **Chapters**: 16; boss entries in 14 chapters (27 listed fights, guide; chapters 4 and 8 have none).
- **Gates**: key items and an upgrade you must have; doors that open after a fight; the ending chapters are boss runs.
- **Run length**: about 15-20 hours (memory).

## 5. Everything with AI

Grouped by behaviour pattern (22). Health classes: light = dies in 2-3 hits, medium 5-8, heavy 10-20, boss = long bar. Replacements are new creatures; our models in brackets.

### Regular enemies

| # | In the original (grouped) | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Black-clad clan ninja (basic) | Notice by sight about 15 m; run in, 1-3 hit strikes, throw shuriken at range, wall-run to flank; groups of 3-6; light health. | **Ash wisp-runners** [`imp`, retinted ash grey]: small imps with hooked knives; throw darts. |
| E2 | Sword soldiers (samurai-like) | Walk slowly, block, counter after a block; heavy swing with a clear tell; medium health. | **Plate walkers** [`haunted_armour`]: empty plate suits with a long blade. |
| E3 | Archers and knife throwers | Stay at distance, fire in volleys of 2-3, retreat when you close in; light health. | **Ledge goblins** [`goblin`] with slings. |
| E4 | Scythe fiends | Two-handed scythe sweeps (wide arc), a hop attack, a throw of the scythe; medium health. | **Reaper crabs** [`crab`] with long claws. |
| E5 | Ghost fish | Fly through air in groups of 3-5 or swim in water; fast lunge on a line; light health. | **Gill sprites** [`jellyfish`] hovering. |
| E6 | Laser or beam crabs | Slow ground creatures that fire a charged beam on a line; medium health; shell blocks. | **Beam beetles** [`giant_beetle`] with a lens on the back. |
| E7 | Large dung-style beetles | Roll a ball at you; big hit on contact; light health on the body. | **Rolling boulderbugs** [`scorpion`] rolling a rock. |
| E8 | Warlocks and casters | Stay behind groups; cast bolts and a heal on allies; teleport short; light health. | **Kindle wisps** [`fire_sprite`]. |
| E9 | Ogre fiends with maces | Slow, huge swings, ground slam; knock back far; heavy health. | **Stone brutes** [`orc_brute`]. |
| E10 | Ice and fire fiends | Elemental breath or slash; resistant to one element; medium to heavy. | **Frost and ember shades** [`ice_elemental`, `fire_sprite`]. |
| E11 | Bat swarm | Swarm of 6-10, dive, bite, light health each; retreat in the light. | **Sting cloud** [`wasp_swarm`]. |
| E12 | Snakes and spiders | Strike from a coil or a ceiling drop; poison; light health. | **Rafter spiders** [`spider`], **snakes** [`snake`]. |
| E13 | Flying armoured insects (later chapters) | Fly, dive-bomb in a line; medium health. | **Hover mines** [`hover_mine`]. |
| E14 | Machine soldiers (later; added in expansions only, so not in our scope) | Skipped: not in this edition. | skipped |
| E15 | Grabbers (a throw that deals big damage) | Move in fast, grab if you are not blocking from the side; break guard; medium health. | **Hush hands** [`wraith`]. |
| E16 | Jumping ambushers from rooftops | Wait on a ledge, leap at you from above; light health. | **Rooftop sprites** [`gargoyle`]. |
| E17 | Fiend giants (big fiends in the late game) | Heavy health, several attacks, ground quakes. | **Slab giants** [`stone_golem`]. |

### Bosses (patterns, never the game's own boss list)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| B1 | Opening boss (a clan master) | Fast sword duel with 3-hit strings, a dash, a throw; phases at half life; learnable. | **Duelist wraith** [`s_skeleton`]. |
| B2 | Horse-mounted charger | Charges along a line, wheels about; must be hit between charges. | **Bone rider** [`skeleton_warrior` on `wolf`-style mount]. |
| B3 | Electric fiend | Dashes and electric bolts; 3-phase. | **Spark ape** [`yeti`] with sparks. |
| B4 | Dinosaur-like beast | Charge, tail sweep, ground stomp. | **Lurch wyrm** [`wyrm`]. |
| B5 | Tentacle fiend (a recurring boss) | Tentacle strikes in a ring, a grab; rises from the floor. | **Reach worm** [`sand_worm`]. |
| B6 | Three greater fiends (return fights) | Each a long multi-form fight: magic, clones, a huge final; return at later chapters with new moves. | **Three Hollow Lords**: [`dragon_red`], [`spider_queen`], [`armoured_ogre`]. |
| B7 | Tank and helicopter set pieces | Fixed vehicles fire shells; you climb on or throw shuriken at the weak spot. | **Siege crawler** [`mech_walker`] and **kite drone** [`security_drone`]. |
| B8 | Worms and dragons in the lower world | Burrow, flame breath, divebomb. | **Flame worm** [`sand_worm`] and **cinder dragon** [`dragon_red`]. |
| B9 | Boss gauntlet in a final arena | Two past bosses then the greater fiend in a row, no checkpoints between. | Same rule: a rush of 3. |
| B10 | Final boss, two forms | Form 1: close fight; form 2: huge, ranged and arena attacks. | **Gilded tyrant** [`stone_golem`] and its **gaunt second form** [`wraith`]. |
| B11 | Evil double of a hero | Same moves as the player turned against you. | Mirror of the player's moves, same combos. |

### Non-combat AI

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| N1 | Shopkeeper at statues | Appears at a save statue; sells and trades scarabs for gear. | **Pawn broker** [`h_farmer`]. |
| N2 | Guides and story characters | Appear in cutscenes only. | Not AI; cutscene cards. |

## 6. Goals and achievements

- **Goal**: reach the last chapter and kill the final boss; side goals: all collectables, all weapons.
- **Lose**: life reaches zero; reload from the last statue; no permadeath; money kept.
- **Win**: final boss dead; credits.
- **Achievement kinds**: 1) first enemy killed; 2) first combo of 5; 3) first block-and-counter; 4) first boss; 5) all chapters; 6) beat a boss without being hit; 7) clear a group of 6 in 30 s; 8) 1,000 coins; 9) buy a weapon; 10) all weapons; 11) all life upgrades; 12) use ninpo; 13) ultimate technique on a boss; 14) wall-run across 20 m; 15) die once; 16) clear chapter 1 without death; 17) clear the game on hard; 18) find 10 secret items; 19) kill 100 with ranged weapons; 20) finish under 15 hours.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name "Ninja Gaiden", "Ryu Hayabusa", the clans, "Muramasa", the greater fiends | Our own hero and names: hero [`h_swordsman`] under a new name; our rival order and shopkeeper |
| "Dragon Sword", "Dabilahro", every named weapon | Our own weapons: [`sword`], [`wooden_club`], [`knife`], [`bow`], new models for the others |
| "Ninpo", "Izuna Drop", "Ultimate Technique" names and exact move lists | Our own names, our own move lists |
| Every boss and enemy name and look | Our replacements in section 5 |
| Chapters and map of the city, cave, jungle, tunnel | Our own areas (style and counts only) |
| Music, cutscenes, story | Own |
| Statues and scarab collectable list | Our own save stones and a new collectable kind |

Not-allowed list for a building agent: character names, the weapon names, move names, enemy and boss names, level maps, music, the story.

## 8. Match against what we already have

**Base**: the block sandbox has all combat but first person; the walking sim has third person but no combat. A third-person action game needs the third-person camera and fighting in one base: neither. Fixed levels come from the walking sim; creatures, health, bars, drops and saving come from the sandbox.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Follow camera | `main.cpp camera` | 55 | Exists in the walking sim; add wall push-in, manual look |
| M2 Run and jump | `walking` | 80 | Speed tuning only |
| M3 Double jump | none | 5 | Second jump flag |
| M4 Roll dodge | none | 5 | Burst move with invulnerability |
| M5 Wall run and pole swing | none | 0 | New movement mode |
| M6 Wall climb and wall jump | `ladders` | 15 | Other climb surface |
| M7 Light and heavy attack with combos | `melee` (one swing) | 25 | Attack strings as data |
| M8 Block and guard break | armour percent | 10 | Raised guard cone |
| M9 Counter-throw | none | 0 | Needs grapple |
| M10 Ranged secondary weapons | `bow` | 45 | Shuriken and more types; third person aim |
| M11 Ninpo with meter | `survival` bars | 20 | Meter plus spells |
| M12 Ultimate technique | none | 0 | Big hit and i-frames |
| M13 Piledriver move | none | 0 | Air grab |
| M14 Health bar with recoverable part | `player health` | 40 | Add a second segment |
| M15 Three-colour essence drops | `drops and xp` | 55 | Item orbs with three effects |
| M16 Shop and weapon trade | `trading` | 40 | Currency; sells; new UI |
| M17 Weapon list and levels | `items.json` tools | 55 | New items data |
| M18 Collectables and keys | `key items` | 40 | Gate by key |
| M19 Save statues | `bed` and save | 45 | A statue that saves and heals |
| M20 Difficulty levels | tune.json | 35 | Damage multipliers |
| M21 HUD life, ninpo, essence | `sandbox HUD` | 60 | Layout change |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Clan ninjas, group | `hostile` + `ranged` | 50 | Groups with dart throw and flank; third person |
| E2 Blockers | `hostile` | 30 | Block state |
| E3 Archers | `ranged` skeleton | 75 | Data change; shoot in volleys |
| E4 Scythe sweep | `data attacks` area | 55 | Wide arc attack |
| E5 Ghost fish | flyer, not combat | 25 | Flying dive line |
| E6 Beam crabs | `ranged` | 55 | Beam line attack |
| E7 Rolling beetle | `data attacks` | 35 | Roll move |
| E8 Casters with heal | `neutral`, no healing | 20 | Heal ally |
| E9 Heavy ogres | `boss` code | 50 | Slam; health tune |
| E10 Elemental fiends | `burns_in_daylight` | 20 | Resist table |
| E11 Bat swarm | `wasp_swarm` | 55 | Swarm dive |
| E12 Snakes and spiders | `spider`, `snake` models | 55 | Poison missing |
| E13 Flying dive-bombers | `dragon` dive | 50 | Dive logic exists |
| E15 Grabbers | `data attacks` | 25 | Throw attack |
| E16 Rooftop leapers | `climb`, `hop` | 35 | Pounce from above |
| E17 Fiend giants | `boss` | 40 | Quake attack |
| B1 Duel boss | `boss` slam/volley | 40 | Combo attacks |
| B2 Charging boss | `dive` | 40 | Line charge |
| B3 Electric boss | `ranged` | 35 | Dash + bolts |
| B4 Beast boss | `boss` | 40 | Stomp, tail |
| B5 Tentacle boss | `data attacks` | 30 | Ring strike |
| B6 Greater fiends, 3 phases | `dragon` (no phases) | 20 | Phase system |
| B7 Tank and helicopter | `turret` | 25 | Fixed shooters |
| B8 Worm and dragon | `dragon` | 50 | Reuse breath, dive |
| B9 Boss rush | none | 10 | Chain of boss spawns |
| B10 Final two-form boss | none | 15 | Form switch |
| B11 Mirror double | none | 5 | Copy player moves |
| N1 Shopkeeper | `villager` | 40 | Statue NPC with list |
| N2 Cutscene characters | none | 5 | Text cards |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 16 linear chapters | `level chain` | 40 | Chain of 16 fixed levels |
| F2 Arena rooms that fill with enemies | `spawning` (open world only) | 20 | Placed spawns on trigger |
| F3 Level editor for dungeon rooms | block mode editor | 45 | Hand-built block levels |
| F4 Secrets and collectables | pickups | 50 | Placed collectables |
| F5 Third-person fighting feel | `game-feel` none | 10 | Hit-stop, shake, no effects |
| F6 Camera lock-on | none | 5 | Lock target |
| F7 Hard fail and checkpoint | `death and the bundle` | 45 | Statue respawn |
| F8 Achievements | `achievements.cpp` | 70 | New list |
| F9 Stream events | `events the stream hears` | 80 | died, boss_down |
| F10 Sound | `sound` ids (swing, hit, boss_roar) | 65 | Add music |
| F11 PS1 look and outlines | `core/ps1.cpp` | 80 | In use |
| F12 Bot play | sandbox bot | 25 | Third-person bot needs combat |

Counts: mechanics 21 + AI things 29 + features 12 = 62 rows. At 80 or more: 3 (M2, F9, F11) of 62 (5%).

## 9. To build (everything under 80)

**Code**
1. Combat in third person: attack strings, block, roll, lock-on (lifts M1, M3, M4, M7, M8, M9, F5, F6, E1-E17).
2. A single base that runs combat on a fixed level: move creature AI to the walking sim, or add a third-person camera to the sandbox (M1, F1, F2, F3).
3. Phased bosses and set-piece triggers (B6, B9, B10; E-rows that wait for triggers).
4. Ninpo, ultimate, wall run (M5, M11, M12, M13).
5. Shop and essence economy, weapon levels (M15, M16, M17).

**Model / art**
- Hero and rival order: new; boss models mostly reuse (see section 5).
- picture wanted: a third-person fight against a group in a stone courtyard.

## 10. Not verified

- Looked up: Wikipedia (16 chapters, Xbox release dates, camera note, block button, rolling, ultimate technique draws essence, wall running, difficulty levels of later editions); a Hurricane-Pack guide summary (weapon counts, 27 boss fights, scarab rewards, shop of 14); a search summary (essence colours, ninpo makes caster invulnerable).
- Unconfirmed or mixed with later editions: melee weapon count in the base game, the collectable counts, the enemy count (20 types), the double jump, ninpo list, health recovery segment, difficulty options and play length (memory).
- Machine soldiers, catwomen and the sealed blade are expansion additions, left out of scope.
- Doubt: the dung beetle and fish chest behaviours come from the expansion guide and may not be in the base.
- Read in our project: only WHAT_WE_HAVE.md.
