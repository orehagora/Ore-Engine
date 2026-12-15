# Breakdown: Secret of Mana (1993 SNES; single player or up to three players, real-time action RPG)

Facts came from the Wikipedia article (gameplay part), the Speed Demos Archive knowledge base page, and web-search result summaries. Fandom, StrategyWiki and TCRF were not read. Numbers marked "(memory)" could not be confirmed. Our side comes from `library/titles/WHAT_WE_HAVE.md` only. This is the 1993 original; the 2018 remake (more save points, 3D art) is not covered.

## 1. Core idea

Three heroes walk a 2D overhead world and fight enemies in real time on the same map. Swinging a weapon empties a power gauge that refills; waiting for it to fill gives a full-strength hit, so fights are a rhythm of hit, step back, hit. One character is yours, the other two are run by AI or by friends who can join or leave at any time. A circular "ring" menu opens over the hero and pauses the game for items, gear and spells. Weapons and spells grow by use. Cannot be removed: real-time hits gated by the refilling gauge, the ring menu, three heroes with AI partners or drop-in co-op, weapon and spell skill that grows by use, and the elemental-spirit spell structure.

## 2. Mechanics

### View and movement
- **Overhead 2D view**: tile maps for overworld, towns and dungeons (Wikipedia: overhead action RPG with real-time fights).
- **Walk and run**: eight-direction movement; fast travel by a cannon that costs a fee and is the only way to other continents (Wikipedia).
- **Flying mount**: late in the game the party flies a large creature across the overworld (Wikipedia).

### Combat
- **Real-time melee**: no separate battle screen; enemies are on the map and hit back (Wikipedia).
- **Power gauge**: swinging empties the gauge, which refills over time; damage scales with how full it was at the swing (Wikipedia). Fill rate (memory).
- **Charge attack**: holding to charge raises a charge level up to 8 depending on weapon skill; a new charge attack unlocks at each weapon upgrade (web results, Wikipedia).
- **Eight weapon kinds**: sword, spear, bow, axe, boomerang, glove, whip, javelin (Wikipedia). Each is upgraded 8 times with orbs at a smith, and skill rises to level 8 through use and kills (Wikipedia, web results).
- **Magic**: eight elementals are rescued, each gives spells costing MP; spell level rises with use, like weapons (Wikipedia, web results). Spells per elemental about 3-4 (memory); healing and revive come from the water spirit (web result).
- **Girl and sprite roles**: the girl casts support magic and the sprite casts attack magic (memory).
- **Hit chance and stats**: strength, agility, stamina, magic stats, evade (memory); levels raise them (Wikipedia). Level cap 99 (memory).
- **Status effects**: sleep, slow, poison, confusion, stone, silence and others (memory).
- **Party of three**: you control one, AI the other two; AI settings can be changed in the ring menu, and you can order an ally to charge (Wikipedia, Speed Demos Archive).
- **Drop-in co-op**: up to three players, with a multitap; players join or leave at any time (Wikipedia).
- **Bosses weak to timing**: bosses can be locked down by slow and defence-down spells (Speed Demos Archive).

### Resources and economy
- **Items**: restorative items, usable from the ring menu (Wikipedia).
- **Shops and inns**: gold from fights, armour and item shops, inns restore HP (Wikipedia: rest in towns).
- **Armour**: head, body, arm slots (memory).
- **Weapon orbs**: found in chests and dropped by bosses (memory for the drop rule).

### World, time, saving
- **Day and night**: shown by the screen tint (memory).
- **Eight sacred places** of the elementals visited in the story (Wikipedia).
- **Save**: at inns and save spots (memory; the remake added more).
- **Music**: one theme per area (memory).

## 3. Themes and features

- A fantasy world of forests, mountains, ice, deserts, underground and sky; a cheerful fairy-tale tone with a dark middle (memory).
- A boy, a girl and a sprite hero trio (Speed Demos Archive names the three roles).
- Modes: solo with two AI partners; co-op with a friend or two.
- Hidden side items and optional bonus rooms (memory).

## 4. Level layout and count

- Layout style: an overworld linking towns and dungeons by walking, cannon fees and a flying mount; dungeons are corridors with doors, switches and a boss room at the end (memory for the shape).
- Counts: eight elemental temples/places (Wikipedia); about 20 areas and a dozen towns (memory); about 8-10 main bosses and a final fortress (memory).
- Pacing: a short start in one village, then each elemental is found in turn, then a final fortress and the last fight.
- Order and gates: mostly linear; a few areas open by story item or by spell (memory).
- Run length: about 20-30 hours (memory).

## 5. Everything with AI

Enemies idle, wander or stand until you come close, then walk at you and strike on a timer (memory). Roster is about 100 enemy kinds (memory), so grouped by behaviour pattern. Enemy numbers were not found (memory).

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Small melee critters (rabbit, bee, rat, blob types) | Wander, notice at short range, walk at the party, one touch or bite per second or two; low health (memory). | **Small bands** [`rat`, `imp`, `goblin`, `slime`] |
| E2 | Big slow bruisers | Slow, heavy hit with a windup; high health (memory). | **Heavy brutes** [`orc_brute`, `armoured_ogre`, `stone_golem`] |
| E3 | Fliers (bats, bees, birds) | Float over gaps, swoop; ranged-only attacks can reach them (memory). | **Fliers** [`bat`, `wasp_swarm`, `floating_eye`, `jellyfish`] |
| E4 | Plant and mushroom monsters | Rooted or slow; spit spores that confuse, poison or put to sleep (memory). | **Spore things** [`carnivorous_plant`, `mushroom_walker`, `spore_puff`] |
| E5 | Beasts (wolves, tigers, hounds) | Fast, circle and lunge, packs (memory). | **Beasts** [`wolf`, `shadow_hound`, `boar`] |
| E6 | Insects and arachnids | Hop or crawl, poison bite (memory). | **Crawlers** [`spider`, `scorpion`, `giant_beetle`] |
| E7 | Undead and ghosts | Slow, drain or curse, weak to light and holy magic (memory). | **Ghostly** [`ghost`, `wraith`, `skeleton_warrior`, `zombie`] |
| E8 | Magic users (wizards, sprites) | Keep distance, cast bolts or status magic (memory). | **Casters** [`fire_sprite`, `ice_elemental`, `gargoyle`] |
| E9 | Machines and golems (late area) | Fire bolts, shields, weak to lightning (memory). | **Machines** [`robot_guard`, `turret`, `mech_walker`, `hover_mine`] |
| E10 | Water and swamp things | Surface, bite, retreat (memory). | **Marsh things** [`sewer_gator`, `crab`, `snapping_clam`, `snake`] |
| E11 | Armoured knights | Block, then counter; strong melee (memory). | **Guards** [`knight_enemy`, `haunted_armour`] |
| E12 | Mid-bosses of dungeons | One large body with two or three attack patterns and an enraged second half (memory); each dungeon has one (memory). | **Dungeon bosses** [`spider_queen`, `armoured_ogre`, `wyrm`, `sand_worm`, `yeti`] |
| E13 | Elemental guardians in temples | Elemental breath or bolts, immune or weak by element (memory). | **Elementals** [`fire_sprite`, `ice_elemental`, `stone_golem`] |
| E14 | Dragon-like bosses | Breath and tail sweeps, flies late fights (memory). | **Wyrms** [`wyrm`, `dragon_red`] |
| E15 | Final bosses (fortress, final beast) | Multiple forms; magic barrages (memory). | **Hollow star** (new model: layered glowing spiked sphere), forms as layers |
| E16 | AI party partners (the two heroes you do not control) | Follow within a few tiles, attack nearby enemies, wait for the gauge to fill, cast their role magic, heal when allies are low; ring menu sets how aggressively they move and fight (Wikipedia, Speed Demos Archive); can charge on order. | New party bodies [`h_adventurer` girl role, `h_mascot` sprite role, `h_swordsman` boy role] |
| E17 | Other human players (co-op, up to 3 total) | Drop-in; AI takes over a free slot, per Wikipedia drop-in rule; our players are all AI: the two partners of E16 plus an optional third. | Same as E16 |
| E18 | Townsfolk, smiths, inn and shop keepers | Walk small loops, talk, sell, forge orbs (Wikipedia: smith uses orbs). | **Folk** [`h_farmer`, `h_builder`, `h_healer`, `s_granny`] |
| E19 | Flying mount | Player-flown vehicle (Wikipedia). | New model: broad-winged glider creature |

Count: 19 AI things.

## 6. Goals and achievements

Goal: free the elementals, learn the magic, reach the final place and defeat the last beast. Lose: all three heroes at zero health ends the run at the last save (memory).

Achievement kinds:
1. Win a first fight.
2. Fill the gauge and land a full hit.
3. Reach charge level 2, then 8 on any weapon.
4. Upgrade any weapon at a smith.
5. Upgrade all eight weapon kinds to the top.
6. Rescue a first elemental, then all eight.
7. Cast a first spell; raise a spell to its top level.
8. Heal an ally with magic.
9. Revive a fallen ally.
10. Defeat a first boss; defeat every boss.
11. Use the cannon travel.
12. Fly the mount.
13. Play a fight with three players.
14. Change an AI ally order.
15. Open a first chest; open all chests in an area.
16. Win a fight with no damage taken.
17. Reach a high level.
18. Finish the story.
19. Earn a large amount of gold.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, logo, hero names, elemental names, spell names | New names (record) |
| The ring menu as drawn | Our own radial menu look (hud) |
| Every area, town, dungeon and map | Our own areas as style and counts (record `items`) |
| Story, dialogue, villains, final beast | New short story and a different threat |
| Enemy names, boss designs, bosses' fight scripts as sequences | Replacements in section 5 |
| The weapon list and charge attack names, item lists, spell lists | Our own lists of the same kinds |
| Music, sound, the cannon and flying mount as drawn | New music; new vehicle model |

Not-allowed list for a building agent:
- hero, enemy, boss and place names or designs;
- the story and its scenes;
- the exact weapon, item and spell lists;
- music;
- any specific dungeon layout.

## 8. Match against what we already have

Base: block sandbox for real-time combat, creatures, health, crafting-like items and a HUD; but it is first person only and voxel. The walking sim has the third-person overhead camera (`cam.offset` above) but no combat. Neither base has a party, AI allies or a ring menu (WHAT_WE_HAVE 0, 1, 2, 6).

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Overhead 2D view | `cam.offset` straight above | 45 | Offset data; walking sim only |
| M2 Walk and run | `game.cpp _move` | 70 | Speed data; no sprint |
| M3 Real-time melee | `sandbox.cpp attack` | 40 | Sandbox only; move to walking sim |
| M4 Power gauge | none (melee 0.45 s fixed) | 10 | Gauge scaling damage |
| M5 Charge attack levels 1-8 | none | 0 | Hold-to-charge |
| M6 Eight weapon kinds | swords, axes, bow, picks | 25 | Four exist as items; new kinds |
| M7 Weapon upgrades with orbs | `crafting.cpp _repair` | 20 | Upgrade levels as data |
| M8 Weapon skill by use | none | 0 | Counter per weapon |
| M9 Magic with MP | none (no MP) | 0 | MP bar, spells |
| M10 Eight elementals | none | 0 | Data and scenes |
| M11 Support and attack roles | none | 0 | Role spell lists |
| M12 Stats and levels | experience level number only | 30 | Spend on stats |
| M13 Status effects | none | 0 | New |
| M14 Party of three, one controlled | one body | 5 | Party data |
| M15 Switch controlled hero | none | 0 | Swap key |
| M16 Drop-in co-op | none | 0 | Dropped (AI only) |
| M17 Ring menu | none | 5 | Radial menu |
| M18 Items in the ring menu | inventory screens | 25 | Radial |
| M19 Armour slots | one armour slot | 25 | Three slots |
| M20 Shops, gold, inns, smiths | barter list | 25 | Gold shop |
| M21 Cannon travel | none | 5 | Travel menu |
| M22 Flying mount | no vehicles | 0 | Scene |
| M23 Day and night | `sandbox.day` clock | 50 | Walking sim has none |
| M24 Save | sandbox save | 55 | Walking sim only saves level |
| M25 Music | two loops | 25 | New music |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Small bands | `rat`, `imp` creatures (hostile AI) | 60 | Sandbox hostile data |
| E2 Heavy brutes | `orc_brute`, `zombie` data attack windup | 55 | Data attacks |
| E3 Fliers | flyer motion set; only dragon flies | 25 | Flying AI |
| E4 Spore things | `slime` models; no status | 35 | Status effects |
| E5 Beasts | `wolf`, `shadow_hound` packs | 70 | Data |
| E6 Crawlers | `giant_beetle` climber | 65 | Poison missing |
| E7 Ghostly | `skeleton_warrior` ranged | 55 | Drain missing |
| E8 Casters | ranged bolts | 55 | Keeps range 6-11 m |
| E9 Machines | models only | 40 | Shield rule new |
| E10 Marsh things | models only | 35 | Water AI |
| E11 Guards | models; no block | 25 | Block counter |
| E12 Dungeon bosses | `_boss` code with slam and volley | 45 | Boss data |
| E13 Elemental guardians | models | 30 | Element rules |
| E14 Wyrms | `dragon` code | 55 | Breath and dive exist |
| E15 Final boss | none | 5 | Forms |
| E16 AI party partners | sandbox pet (follows, fights within 10 m) | 40 | Pet logic extended |
| E17 Co-op slot AI | same | 40 | Same |
| E18 Townsfolk and shops | villager AI | 50 | Walk loops exist |
| E19 Flying mount | none | 0 | Vehicle |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Overworld and towns | endless chunks, village | 40 | Fixed map |
| F2 Dungeons with boss rooms | level pieces | 45 | Boss script |
| F3 Eight temples | fixed levels, `next` | 30 | Eight records |
| F4 Gated progress by spell or item | gates (`opens`) | 30 | Flags |
| F5 Achievements | `achievements.cpp` | 80 | Data list |
| F6 TV picture fit | 276 x 191 | 70 | Fits |
| F7 Sound | hit, swing, magic_cast, chest | 70 | Reuse |
| F8 Auto-player | sandbox bot fights and heals | 25 | Bot for gauge and ring |
| F9 Pause | pause menu | 85 | As is |

Counts: mechanics 25 + AI 19 + features 9 = 53 rows. At 80 or more: 2 of 53 (4%): F5, F9.

## 9. To build (everything under 80)

### Code
1. Real-time melee on a 2D overhead map with a refilling power gauge and charge levels, in the walking sim base: lifts M1, M3-M5, E1-E14.
2. Party of three with AI partners, swap key and orders: M14, M15, E16, E17.
3. Magic with MP, eight spirit spell sets, status effects: M9-M11, M13.
4. Weapon kinds, upgrades and skill by use; stats and levels: M6-M8, M12.
5. Radial ring menu, shops and gold, armour slots: M17-M20.
6. Boss scripts with forms, flying mount, cannon travel: E12, E15, E19, M21, M22.

### Model / art
- Final boss (new: layered glowing spiked sphere); flying mount (glider creature).
- Three hero bodies from `h_*`; eight spirit models (new, small floating figures in element colours).
- picture wanted: the radial ring menu at 276 x 191.
- New music for each area.

## 10. Not verified

- Looked up: Wikipedia (ring menu, real-time fights, power gauge, eight weapons, 8 upgrades, 8 skill levels, eight elementals, three heroes and AI, 3-player co-op, cannon, flying mount, rest in towns); Speed Demos Archive knowledge base (ally orders, boss lock-down spells, charge level 8); web-search summaries.
- Still from memory: level cap, stats list, status list, armour slots, spells per elemental, area and town counts, boss count, enemy roster size and behaviours, save points, run length, day and night, drop rules.
- Flag for the owner: the ring menu plus power gauge is the game's trademark; kept the mechanics, new look and name.
- Scores from WHAT_WE_HAVE only; no code opened.
