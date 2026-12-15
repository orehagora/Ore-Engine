# Breakdown: The Last of Us (2013, single-player story; multiplayer, Left Behind and later games left out)

Facts looked up on Wikipedia (the 2013 game's article), gamewith.net (enemy kinds), search summaries on difficulty and chapters; the rest is marked "(memory)". Our side comes from `library/titles/WHAT_WE_HAVE.md`. The companion is AI.

## 1. Core idea

A tense third-person survival trip through a ruined country, where ammo, health items and crafting parts are always short. You sneak, listen for enemies through walls, make a weapon from scraps, and fight only when you have to, with a younger companion who helps and talks. The loop is: enter an area, read it (listen, look, plan), stealth or fight, scavenge, craft, move on. It stops being this game without scarce supplies, listening through walls, a blind enemy that hunts by sound, crafting under pressure, and humans who fight smartly.

## 2. Mechanics

**Camera and view**
- **M1 Third-person over-shoulder camera**: third person (Wikipedia); zooms tighter when aiming.
- **M2 Cover**: a dynamic cover system: crouch behind obstacles (Wikipedia); lean and peek from cover (memory).

**Movement**
- **M3 Walk, run, crouch-walk**: crouch walk is quiet; running makes noise heard by enemies (memory).
- **M4 Climb, vault, push**: ladders and dumpsters reach higher areas (Wikipedia); the companion cannot swim, so a floating pallet is used to cross water (Wikipedia). Boosting the companion up is memory.
- **M5 Dodge-from-grab**: grabs by close enemies need a button prompt (memory).

**Combat**
- **M6 Listen mode**: shows enemies and characters through walls as outlines using heightened hearing and spatial awareness (Wikipedia). Works only while you stand still or walk slowly, and has a limited range, higher difficulty weakens it (memory).
- **M7 Firearms**: rifle, shotgun and bow for long range; handgun and short-barrel shotgun for short range (Wikipedia). Ammo carry limits per weapon, sway while aiming, and a hold-breath steady aim (memory).
- **M8 Melee**: pipes and baseball bats as limited-use weapons; they break after a number of hits (Wikipedia names the weapons; durability is memory). Bare hands: a short combo (memory).
- **M9 Shiv**: a crafted stab tool; opens locked doors and kills a blind biting enemy at once from the front, but it breaks (Wikipedia says shivs can be found or crafted; the rest is memory).
- **M10 Thrown things**: bottles and bricks distract, stun or hit (Wikipedia); smoke and nail bombs are crafted (memory).
- **M11 Molotov**: crafted fire jar; burns infected and is the answer to heavy ones (Wikipedia names it; gamewith says all infected are weak to fire).
- **M12 Stealth kills**: attack unnoticed or sneak past (Wikipedia); a stealth choke from behind (memory).
- **M13 Hunger-free health**: health recharges through edible items or health kits (Wikipedia); no automatic regen (memory).

**Resources and crafting**
- **M14 Scavenging**: search drawers and shelves for parts; notes, maps and comics are collectibles in a backpack menu (Wikipedia).
- **M15 Crafting**: health kits, shivs and Molotovs from collected items (Wikipedia); needs ingredients like cloth, alcohol, blades, binding (memory).
- **M16 Weapon upgrades at workbenches**: spend collected items to improve weapons (Wikipedia; upgrade list is memory).
- **M17 Pills and plants**: upgrade the health meter and crafting speed (Wikipedia); number of upgrade steps: memory.

**Difficulty and flow**
- **M18 Difficulty**: Easy, Normal, Hard, Survivor, plus Grounded added as DLC (search summary and Wikipedia: Grounded added a difficulty); Survivor unlocks after beating the game once (search summary).
- **M19 Companion help**: the companion can throw objects to stun threats, announce unseen enemies, and attack with a knife and pistol (Wikipedia).
- **M20 Enemy AI**: hostile humans take cover, call for backup and exploit moments when you are distracted, out of ammo or already fighting (Wikipedia).
- **M21 Checkpoint and save**: autosave at checkpoints; a death returns to the last one (memory).
- **M22 HUD**: small ammo and health display, weapon wheel on hold, a backpack menu (memory).
- **M23 Spore and gas areas**: some rooms have spores that need a mask (memory; unsure for the original).

## 3. Themes and features

- A ruined, overgrown city and countryside after a plague, in seasons: 4 seasons and 12 chapters (search summary about the whole story; Part I's chapters are the same as the original, per that source; treat as memory for 2013).
- Tone: grim, quiet, with surprise violence; story is character-driven (not copied; we write our own).
- Two threats: a fungus-infected crowd and survivor groups who ambush.
- The companion is the voice of the world: she comments, calls out, and joins the fight.
- Set-piece moments: a flood, a hospital, a ski lodge, a fort (type only; not copied).

## 4. Level layout and count

- **Style**: linear route through 12 chapters (memory for 2013), each with 2-6 combat spaces joined by walking and talking; spaces are 20-60 m wide arenas with several routes, cover and a high spot (memory).
- **Seasons**: 4 (summer, fall, winter, spring: search summary).
- **Arena rules**: each arena has a human or infected group, optional loot rooms, one stealth route and one loud route; some arenas are enclosed (sewers, basements) and some wide (street, field).
- **Count**: total combat arenas about 60-80 (memory); big set pieces about 8 (memory).
- **Run length**: about 15 hours (memory).
- **Progression**: chapter by chapter; no backtracking; weapon and upgrade state carries on.

## 5. Everything with AI

Health class: light = one blow, medium = 2-5, heavy = a Molotov or many shots. The infected and humans are replaced by new creatures; our model keys are in brackets.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Runners (first-stage infected) | Passive until provoked, then very agile (gamewith); hear you at about 10 m while sprinting (memory); rush in groups; one or two hits to kill; weak to fire | **Scrabbler** [`goblin`]: wiry goblin that rushes in packs |
| E2 | Stalkers (second stage) | Move from cover to cover while hunting (gamewith); hostile to nearby humans; jump out, flank; hard to see in Listen mode (search summary); light-medium | **Lurker spider** [`spider`]: crawls cover to cover and drops |
| E3 | Clickers (third stage) | Blind, use clicking as echolocation to find targets (gamewith); face growth resists blunt force and small bullets (gamewith); grab and kill in one hit when close (search summary); heavy health to gunfire | **Veil shambler** [`wrapped_shambler`]: tall, bound-head blind walker |
| E4 | Bloaters | Slow, heavily armored, flammable, resists blunt blows, throws gas bombs from range (gamewith); weaker echolocation; heavy health | **Bog bruiser** [`armoured_ogre`]: huge round-bellied ogre hurling spore pots |
| E5 | Hunters (human, ambush survivors) | Wait for people entering their territory (gamewith); coordinate, take cover, call out positions (Wikipedia on human AI); medium health; drop ammo | **Hollow hunter** [`skeleton_warrior`]: bone archers that flank |
| E6 | Soldiers of the military | Keep order in quarantine zones; coordinated squads with better weapons (gamewith); medium health | **Pale guard** [`robot_guard`] squads with **scout drones** [`security_drone`] |
| E7 | Cannibals | Relatively well equipped (gamewith); stalk through snow, shout and melee-rush; medium health | **Snow brute** [`yeti`]: shaggy snow-ape packs with axes |
| E8 | AI companion (young girl) | Follows at 2-4 m; stays in cover and stays hidden in stealth (memory); throws objects to stun threats, announces enemies, attacks with a knife and pistol (Wikipedia); never takes damage to fail the game (memory) | **Little spark** [`s_gremlin`]: small big-headed helper |
| E9 | Other allies (a smuggler, a gruff survivor, a pair of brothers, a sibling) | Fight beside you in set pieces, take orders only via script; fixed health that regens (memory); each gives short help (memory) | **Scrap ally** [`skeleton_warrior`] tamed or `h_builder` variants |
| E10 | Friendly survivors, traders, townsfolk | Stay at a spot, talk in cutscene lines; never fight (memory) | **Townsfolk** [`h_farmer`, `h_healer`] |
| E11 | Spore-room infected (cadavers) | Stationary infected in spore clouds; wake and attack if you stay (memory; one source lists "spore cadavers") | **Sporeheap** [`spore_puff`]: squat warty puffball |
| E12 | Human boss encounter (a cannibal leader in a long late fight) | Pattern A: arena fight with a fast melee (memory); pattern B: he retreats into fire and returns, forcing a chase (memory); heavy health; adds join (memory) | **Rimeclaw chief** [`orc_brute`] with **snow brutes** [`yeti`] |
| E13 | Infected horde set piece (a mixed crowd that floods one corridor) | Runners first, then clickers behind; trigger by noise; ends after a short fixed count (memory) | **Crawler flood** [`goblin`] + [`wrapped_shambler`] |

## 6. Goals and achievements

- **Goal**: keep the companion alive and reach the end of each chapter's route.
- **Win**: finish the last chapter; **lose**: death returns to the last checkpoint; no permadeath in the original (memory).
- **Achievement kinds (our words)**: first silent kill; first crafted tool; first fire kill; kill a blind enemy with a stab; find all notes in a chapter; find all upgrade parts in a chapter; use every kind of throw; finish a chapter unseen; finish without taking damage in one arena; build every upgrade for one weapon; reach full health upgrades; use the companion's help in a fight; hit a thrown-bottle kill; finish a difficulty; finish on the hardest setting; defeat the long boss fight; finish all four seasons.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, studio, characters, story and ending | New story and cast in a record |
| The infected kind names (Runner, Stalker, Clicker, Bloater) and the plague | Our kinds in section 5; our own cause: "the Bloom" (new data) |
| The human faction names (Hunters, Cannibals, Military) | Our factions: hollow band, snow clans, pale guard |
| Place names, maps, set pieces (hospital, lodge, town) | Rules in section 4; generated arenas |
| Item and crafting list (exact recipes) | Our own 5 crafts: patch kit, spike, fire jar, noise jar, thorn bomb |
| Weapon names and upgrade lists | Kinds only |
| The companion and all voices | **Little spark** with our own lines |
| Music and the guitar theme | Our own music |
| The seasons and chapter names | Our own chapter names |

**Not-allowed list for a building agent**: any original character, scene, line, chapter, place or ending; the enemy kind names; the faction names; Listen mode by name (call it **Hush sense**); any music.

## 8. Match against what we already have

**Base**: no base fits. The block sandbox has creatures, a bow, hunger, health, crafting and saving but is first person on a block world; the walking sim has third person but no combat. Third-person combat plus a linear arena level is route (a) or (b) from the sandbox side. Scores are for that merged game.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Third-person camera | `game.cpp` follow camera | 50 | Needs aim zoom |
| M2 Cover | none | 0 | Crouch behind obstacle with a peek |
| M3 Walk, run, crouch | `_move` speed; no crouch | 55 | Crouch and noise value |
| M4 Climb, vault, push | ladders | 30 | Vault and boost are new |
| M5 Grab dodge | none | 0 | Prompt on a grab |
| M6 Listen mode | none | 0 | Outline pass; no outline of hidden creatures today |
| M7 Firearms | bow only | 25 | Guns as data items; aiming sway new |
| M8 Melee with durability | tool uses and swords | 65 | Data; durability exists as uses |
| M9 Shiv | tool wear | 30 | Instant kill from the front is new |
| M10 Thrown things | none | 10 | Throw arc and noise |
| M11 Molotov | burn on creatures | 40 | Throw and fire patch is new |
| M12 Stealth kills | none | 0 | Detection, back attack |
| M13 Health items | food heal, health | 70 | Add kits |
| M14 Scavenging | chests, pickups | 60 | Search drawers |
| M15 Crafting | `crafting.cpp` grids | 70 | A crafting menu or grid with new recipes |
| M16 Workbench upgrades | none | 15 | Upgrade table |
| M17 Pills and plants | `xp` and pickups | 40 | Upgrade pickups |
| M18 Difficulty | none | 10 | Tune flag set |
| M19 Companion help | pet follow and fight | 55 | Throw and call-out are new |
| M20 Human enemy AI | `ranged` hostile | 25 | Cover, flank, call backup |
| M21 Checkpoint and save | save, bed | 55 | Checkpoints |
| M22 HUD | sandbox bars | 55 | Ammo counter, wheel |
| M23 Spore areas | none | 0 | Gas rule |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Rushers | `hostile` packs | 75 | Data and rush speed |
| E2 Ambush crawlers | `climb` hostile | 50 | Hide and drop is new |
| E3 Blind hunters | none | 20 | Hearing-only senses (no hearing exists) |
| E4 Heavy tank with gas | hostile heavy, bolts | 55 | Gas cloud area |
| E5 Human ambushers | `ranged` | 35 | Coordinate |
| E6 Soldier squads | `ranged` | 35 | Squads |
| E7 Cannibals | hostile melee | 70 | Pack data |
| E8 AI companion | tamed pet follow | 50 | Cover, announce, hold |
| E9 Other allies | pets | 40 | Script |
| E10 Friendly survivors | villager | 60 | Idle spots |
| E11 Stationary spore infected | none | 15 | Static trigger |
| E12 Human boss | boss code | 30 | Patterns |
| E13 Horde set piece | spawn pool | 30 | Scripted flood |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Linear chapter route | fixed level with goal | 40 | Chapter chain via `next` |
| F2 Combat arenas | none | 15 | Placed arena with spawn points |
| F3 Loot rooms | chests | 50 | Placed loot |
| F4 Set pieces | none | 10 | Scripted |
| F5 Seasons and weather | none | 10 | Palette changes |
| F6 Collectibles | pickups, achievements | 60 | Notes screen |
| F7 PS1 picture | renderer | 100 | Already |
| F8 Achievements | `achievements.cpp` | 80 | Data |
| F9 Voiced companion | none | 0 | Text bubbles absent |

Counts: mechanics 23, AI 13, features 9 = 45 rows. At 80 or more: F7, F8 = 2 of 45 (4%).

## 9. To build (everything under 80)

### Code
1. **Third-person combat in one game** (M1 50, M7 25, M20 25, F2 15).
2. **Detection with sight, sound and noise** (M12 0, E3 20, E2 50, M3 55).
3. **Hush sense outline** (M6 0).
4. **Cover and peek** (M2 0, M20 25).
5. **Companion AI with callouts, throws and hold** (E8 50, M19 55, M1).
6. **Throwing, crafting menu and workbench** (M10 10, M11 40, M16 15, M9 30).
7. **Squad coordination and calls** (E5 35, E6 35, E12 30).
8. **Arena placement and scripted floods** (F2 15, F4 10, E13 30).
9. **Gas clouds** (M23 0, E4 55, E11 15).

### Model / art
- Little spark companion, bone hounds not needed; arena kit from the existing level pieces (`tunnel_wall`, `barrel`, `cargo_container`).
- picture wanted: a ruined street arena with two routes, for the layout.

## 10. Not verified

- Looked up: Wikipedia (third person, Listen mode, weapon classes, crafting, upgrades, enemy AI, companion help, pallet water crossing, Grounded), gamewith.net (infected kinds and human factions), search summary (difficulty list, chapters and seasons, one-hit clickers).
- From memory, unconfirmed: all numbers for hearing and sight ranges, ammo caps, durability, crafting ingredients, upgrade counts, chapter count for 2013 (a source gave 12 for Part I), arena counts, run length, the boss fight details, spore areas.
- Our project: WHAT_WE_HAVE only.
- Edition check: Shamblers, the Rat King and Part II moves are later and were left out; the 2013 spore cadaver is from one search summary.
- Trademark behaviour: the blind hunter that hunts by sound is the series' signature; mechanics kept, look and name changed; the owner decides.
