# Breakdown: The Forest (2018 full release, single player; Early Access from 2014; this is the 1.0 game, not the 2023 sequel)

Facts came from Wikipedia, pindrop.gg (enemy health and damage tables, extracted from game data), gamepressure.com (mutants, cannibals,
energy and stamina) and web-search summaries. Several results were about the sequel and were discarded. Numbers not confirmed
are marked "(memory)". Single player only: co-op is dropped (Wikipedia notes co-op was added during development).

## 1. Core idea

First-person survival on a forested peninsula after a plane crash. You gather sticks, stones and logs, craft tools and weapons,
build shelters and traps, and keep health, stamina, energy, hunger and thirst up (HUD shows all five). Native cannibal
tribes patrol the island, watch you, test you and attack more as you provoke them and as nights pass; deeper caves hold
grotesque mutants. There are no set missions: you roam, build, and follow clues down caves toward an end device. Cannot be removed:
the loop of gather, craft, build a base, defend it at night against an enemy that learns, and explore dark caves with a light.

## 2. Mechanics

### Camera and movement
- **First-person view** with a visible body, held items, and a notebook-style survival guide.
- **Walk, run (stamina), crouch (sneak past caves), jump**; sprint drains the light-blue stamina bar (gamepressure).
- **Swimming and diving**: lakes and the sea can be swum and dived; contaminated water (memory on damage).
- **Climbing**: trees can be climbed by rope or climbing axe (memory), rope ladders and ropes climb at normal speed.
- **Falling damage**: long drops hurt (memory).
- **Caves with lighting**: a torch, flashlight or lighter in the off hand lights caves; a dark cave is nearly black.
- **Rebreather and underwater caves**: breath meter underwater (memory).
- **Log carrying**: logs are carried in hands, up to two, which slows and drains energy (gamepressure).
- **Sled**: a log sled (21 sticks) carries 12 logs (search summary).
- **Hang glider and rope gun** (memory): late tools for movement.

### Survival stats and time
- **Health**: red bar; damage from enemies, falls, fire and cold; regenerates slowly when fed (memory); health regeneration is cut by 75% on Hard (search summary).
- **Stamina**: spent by sprinting, jumping, swimming and attacking.
- **Energy**: represents rest; drained by alcohol, carrying logs, activity and heavier weapons; restored by eating, soda, sitting on a bench, music, sleeping (gamepressure).
- **Hunger (fullness)**: drops with time and effort; eating restores; rotten food hurts (memory).
- **Thirst**: drains over time; lake and river water is often contaminated and hurts; boil it or collect rain (Wikipedia).
- **Cold and hypothermia**: rain and cold slowly freeze the player, draining energy and eventually killing (gamepressure); warmth from clothes and fire.
- **Day and night**: day for gathering and building, night for defence (Wikipedia); a day lasts about 20-25 real minutes (memory).
- **Sleeping**: in a shelter, bed or tent; restores energy; passes the night (memory); the only way to save.
- **Saving**: no autosave; saving only in shelters (Wikipedia) and also tree houses (search summary).
- **Difficulty modes**: Peaceful, Normal, Hard, Hard Survival, Creative (search summary: fan wiki); on Hard polluted water quenches half as much and health regeneration is cut 75%.

### Gathering and crafting
- **Inventory and quick select**: four items assignable to quick-select (Wikipedia).
- **Experimental crafting**: put items on a mat and combine, for example stick + rock + rope = axe (Wikipedia).
- **Resource gathering**: sticks, rocks, logs, leaves, feathers, cloth, rope, metal scrap, skins, bones, tape, bird eggs, mushrooms, berries (memory).
- **Chopping trees**: an axe fells a tree into logs; a felled trunk can be cut again to logs (memory).
- **Hunting**: animals (rabbit, deer, boar, turtle, squirrel, fish, birds, crocodile) give meat and skin (memory); cook meat on a fire.
- **Cooking and boiling**: fire cooks meat and boils water in a can; raw meat and fish may spoil (memory).
- **Armour**: crafted from bones, leaves, creepy armour from mutants and skins (memory).
- **Weapons**: melee (stick, club, axes, machete, katana (memory)) and ranged (bow, crossbow, shotgun, pistol, flare gun, molotov (gamepressure)); heavier weapons tire you.
- **Throwables**: Molotov, bombs, flare gun; burning deals damage over time (gamepressure).
- **Survival guide book**: key B opens a build menu (search summary).

### Building
- **Blueprint placement**: choose a structure, place a ghost, then add materials; progress by adding logs, sticks and the like (Wikipedia).
- **Structures**: bonfire, walls, tree houses, traps, shelters, rain collectors, drying racks, storage, rope bridges, boats (memory on the full count).
- **Foundations and floors**: modular logs for wall, roof, floor, ramp and stairs (memory).
- **Traps**: swing logs, spike pits and snares kill or injure raiders (memory).
- **Destruction**: cannibals and mutants attack structures; fire burns them (gamepressure: leaders and fire throwers go for buildings).
- **Effigies**: built from bones and sticks; burning an effigy often makes cannibals retreat (gamepressure).

### Combat
- **Melee**: a swing per press; attacks cost stamina; knocked-down cannibals take double damage and sleepers take a flat 100 (pindrop).
- **Block**: a held guard reduces damage (memory).
- **Ranged weapon aim**: bow draw and crossbow reload (memory).
- **Fire damage over time**: burning damages enemies (gamepressure).
- **Mutant attacks**: some foes can be launched at you or charge, which must be dodged (gamepressure).
- **Death and respawn**: dying reloads the last save (memory).

### Story hooks
- **Clue drawings**: crayon drawings inside caves point to the next place (Wikipedia).
- **Underground lab and obelisks**: late area with the final choice; two endings, one activating the device, one shutting it down (Wikipedia).
- **Fire-starting items**: a lighter and a flare gun (memory).

## 3. Themes and features

- Survival horror in a green island: dense trees, lakes, a coast and a beach, a mountain, caves.
- Tension at night: distant calls and drums, torches in the trees.
- Caves: dark, tight, with mutants and loot.
- Peaceful mode removes enemies; creative mode gives free building (search summary).
- Over 5.3 million Windows copies sold by November 2018 (Wikipedia).

## 4. Level layout and count

- One large open island, about a 5 x 5 km region (memory), made of beach, forest, lake, river, snowy mountain peak and a coast.
- About 15 to 20 caves (the data shows cave spawns across "10 caves", "11 caves", "8 caves", "5 caves" (pindrop)), all linked to the surface by mouths.
- Surface cannibal villages and encounter zones (pindrop); hostile camps placed around.
- Progression gates: items (a lighter gets you into caves, a rebreather for flooded passages, a rope to descend (memory)); the final area reached by a sequence of caves.
- Pacing: free exploration first, nights give pressure; cannibals grow in number over days (gamepressure: larger patrols and stronger variants).
- Run length: 20-30 hours to complete including building (memory); the ending path can be done in about 5 hours (memory).

## 5. Everything with AI

Health and damage are Normal / Hard from pindrop unless otherwise marked. Replacement rule: new creatures that keep the behaviour.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Cannibal, male | 52 / 91 hp, 20 / 40 per hit; surface villages and encounter zones; attacks last 0.5-2 s; groups of 2-5 with a leader from day 1; knocked-down take double; at night more aggressive (pindrop, gamepressure). | **Barkwalker** [`goblin`]: hunched bark-skinned islander with a thorn club. |
| E2 | Cannibal, female | 44 / 44 hp, 17 / 34 per hit (pindrop). | **Barkwalker** variant, lighter build, [`goblin`] retinted. |
| E3 | Skinny cannibal | 43 / 64 hp, 13 / 26 (cave) and female 38 / 57; faster and weaker, roams in loose patrols up to 5, strikes once and backs off (pindrop, gamepressure). | **Reedrunner** [`wolf`]: lean, fast, reed-brown. |
| E4 | Pale cannibal | 70 / 122 hp, 22 / 36; cave only, 55 cave spawns (pindrop). | **Cavepale** [`yeti`] retinted grey, hunched. |
| E5 | Hunched pale cannibal | 35-70 / 78-122, 10 / 20; 42 cave spawns (pindrop). | **Crawlpale** [`alien_crawler`]. |
| E6 | Fire thrower cannibal | 52 hp, 12 / 24 damage; throws fire at range, appears around day 7, switches to melee when you close in (pindrop, gamepressure). | **Ember slinger** [`imp`]: hurls glowing pots. |
| E7 | Dynamite cannibal | 52 hp, 12 / 24; thrown explosives (pindrop). | **Powder tosser** [`goblin`] retinted red. |
| E8 | Masked and painted cannibals | More health and damage; masked on the surface only, around day 22 (gamepressure). | **Maskback** [`orc_brute`] (no mask resemblance: stone-grey). |
| E9 | Cannibal leaders | Attack buildings, stay neutral until provoked; killing a leader makes the rest flee and return later for revenge (gamepressure). | Leader flag on E1. |
| E10 | Armsy (octopus mutant) | 200 / 300 hp, 30 / 45; 13 cave spawns; one attack move of about 1 s; chainsaw half damage; kills in 2 hits; targets structures (pindrop, gamepressure). | **Many-hand brute** [`stone_golem`]: slow giant with six arms. |
| E11 | Virginia (spider mutant) | 175 / 262, 28 / 42; 6 spawns; leg attacks and a charge; spawns babies (pindrop, gamepressure). | **Weaver** [`spider_queen`]. |
| E12 | Mutant baby | 5 hp, 26 / 52; dies in one hit; can be thrown at the player; 106 spawns (pindrop, gamepressure). | **Spore pup** [`spore_puff`]. |
| E13 | Fat mutant | 200 hp; attacks by charging; 4 spawns (pindrop). | **Bulk bellow** [`armoured_ogre`]. |
| E14 | Bull mutant (Cowman) | Heavy, fast, changes direction mid-charge, jumps and slams; very durable (gamepressure; numbers memory: about 400 hp). | **Tuskhide** [`boar`] scaled up. |
| E15 | Blue variants | More health, damage, speed (gamepressure). | Same bodies retinted. |
| E16 | Animals: rabbit, deer, boar, squirrel, turtle, lizard, bird, fish | Wander; flee when hit; killed for meat and skin (memory). | `goat`, `boar`, `bird`, `fish`, `snake`. |
| E17 | Cannibal camp director | Spawn counts by day; groups scout, observe, retreat from fire, return (pindrop, gamepressure). | Spawn table in data. |
| E18 | Cannibals' ritual behaviour | Rituals at camps, then patrol; camps may be empty (gamepressure). | Scripted camp states. |
| E19 | Raid behaviour | Night attacks on bases; attack structures; flee when a leader falls. | Same rules. |

Behaviour patterns: melee group, scout and retreat, fire thrower, explosive, leader, cave sleeper, charger, spawner, launcher, building attacker, fear of fire, day-scaled spawn, sleep ambush, animal flight: 14.

## 6. Goals and achievements

- Goal: survive, find the missing child's trail through caves and finish at the device; win by one of two endings; lose by dying (reload from save).
- Achievement kinds: first night survived; first fire; first axe; first tree felled; first meal; first shelter; sleep once; save in a shelter; kill ten raiders; kill a leader; scare off a patrol with an effigy; build a tree house; build a trap that kills; clear a cave; find a rebreather; cross a lake; defeat a many-hand brute; defeat a weaver; reach the end; see both endings.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, studio, "Eric" and his son | New narrator and a missing companion |
| The island's map and named caves | Procedural island and caves (counts only) |
| Cannibals, Armsy, Virginia, Cowman, mutant baby, names and looks | E1-E15 replacements |
| The crayon drawings story, the lab and obelisks, the endings | New trail with our own device |
| Item and recipe lists | Our own recipe list |
| Plane crash, red-painted man | Different opening (boat wreck) |
| Music and sounds | Own loops |

Not-allowed list: no copied names, map, cave order, lab, endings or recipes; keep behaviours only.

## 8. Match against what we already have

**Read first:** the block sandbox is the closest base: first person, hunger, health, crafting, building, day and night, hostile spawns at night, taming, caves, a village and a save. It uses 1 m blocks, not a smooth world, and has no cold, thirst, fire, sprint, stamina, rain or trees you chop into logs.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 First person | `game.cpp look` | 100 | As is |
| M2 Walk, jump | sandbox mover | 80 | Tune |
| M3 Run with stamina | none | 10 | Meter |
| M4 Crouch sneak | none | 5 | Noise state |
| M5 Swim and dive | flowing water only | 15 | New |
| M6 Climbing | ladders | 40 | Ropes |
| M7 Fall damage | `_move` | 80 | Tune |
| M8 Cave lighting | torches, light level | 80 | Hand torch |
| M9 Breath underwater | none | 0 | New |
| M10 Carry logs | none | 10 | Carry state |
| M11 Sled | none | 0 | Pull object |
| M12 Glider, rope gun | none | 0 | Late tools |
| M13 Health | `survival.cpp` | 80 | Bar |
| M14 Stamina | hunger `tire()` | 25 | Meter |
| M15 Energy | none | 15 | Rest meter |
| M16 Hunger | `survival.cpp` | 90 | Tune |
| M17 Thirst | none | 10 | Like hunger |
| M18 Cold | none | 0 | New |
| M19 Day and night | `_day` | 90 | Length |
| M20 Sleep and save | bed and save | 85 | Shelter save |
| M21 Difficulty modes | records | 50 | Data |
| M22 Inventory | 36 slots | 70 | Four quick slots |
| M23 Experimental crafting | crafting grid | 55 | Free-form recipes |
| M24 Gathering resources | mining and pickups | 55 | Sticks, rocks |
| M25 Chopping trees | axe on blocks | 55 | Trees into logs |
| M26 Hunting | melee on creatures | 70 | Drops data |
| M27 Cooking and boiling | furnace | 60 | Fire and can |
| M28 Armour | armour slot | 60 | Material recipes |
| M29 Melee weapons | `attack` | 60 | Items |
| M30 Ranged weapons | `bow.cpp` | 55 | Add guns |
| M31 Throwables and fire | burst arrow | 25 | Fire over time |
| M32 Build menu and blueprints | placing blocks | 40 | Ghost and progress |
| M33 Modular structures | blocks, slabs, doors | 70 | Fine |
| M34 Traps | none | 10 | Trap blocks |
| M35 Effigies | torch blocks | 20 | Fear radius |
| M36 Structure destruction by AI | `breaks_blocks` | 50 | Creature attack on blocks |
| M37 Block melee combat | melee | 60 | Block key |
| M38 Clue drawings and end device | realms | 25 | Authored |
| M39 Death reload | death bundle | 50 | Reload save |
| M40 Rain and weather | none | 0 | New |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1-E2 Cannibal melee groups | `zombie` hostile | 65 | Group leader and patrol |
| E3 Skinny hit and run | `wolf` | 55 | Backoff timer |
| E4-E5 Cave pale | `slime`, caves | 55 | Cave-only spawn |
| E6 Fire thrower | `ranged` | 55 | Fire bolt |
| E7 Dynamite | `boomer` | 55 | Throw not walk |
| E8 Masked tough | creature data | 70 | Stats |
| E9 Leader | none | 20 | Group flag |
| E10 Armsy | boss `_boss` | 40 | Slam and breaks blocks |
| E11 Virginia | `spider_queen` | 40 | Spawner |
| E12 Baby | `slime` | 55 | Thrown by E11 |
| E13 Fat mutant | charge `attacks` | 50 | Charge |
| E14 Bull | `boar` | 45 | Charge and slam |
| E15 Blue variants | data | 80 | Tint |
| E16 Animals | `goat`, `boar` | 90 | Data |
| E17 Spawn by day | `_try_spawn` | 55 | Day table |
| E18 Camp rituals | villager | 25 | Camp states |
| E19 Raids on base | hostile at night | 45 | Target blocks |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Open island | voxel world | 55 | Island biome |
| F2 Caves | caves in `voxel.cpp` | 70 | More |
| F3 Villages | `village.cpp` | 55 | Hostile camps |
| F4 Progress gates | realms and items | 40 | Item gates |
| F5 Two endings | `win` event | 40 | Flag choice |
| F6 Saving | sandbox save | 80 | Shelter only |
| F7 Achievements | `achievements.cpp` | 80 | List |
| F8 Auto-player | sandbox bot | 60 | Add stamina and fire |

Counts: mechanics 40, AI 19, features 8: total 67. At 80 or more: 14 of 67 (21%).

## 9. To build (everything under 80)

### Code
1. **Stamina, energy, thirst, cold meters** (lifts M3, M14-M18, M40).
2. **Cannibal group AI**: leader, patrol, retreat, fire fear (lifts E1-E9, E17-E19).
3. **Building ghosts and traps** (lifts M32, M34-M36).
4. **Mutants**: charge, spawner, thrown baby (lifts E10-E14).
5. **Water and swim** (lifts M5, M9).
6. **Free-form crafting and weapons** (lifts M23, M30, M31).

### Model / art
- Log sled, rope gun, effigy; island trees as chop targets.
- picture wanted: a bark-skinned islander at night lit by a torch.

## 10. Not verified

- Looked up: Wikipedia (gameplay, plot structure, modes); pindrop.gg (health, damage, spawn counts of eight cannibals and four mutants, version before 1.10); gamepressure (mutants, cannibal behaviour, energy); search summaries (modes, saving at tree houses, sled).
- From memory: day length, cold numbers, swimming, rebreather, most tools, structure count, island size, cave count, bull mutant health (about 400), weapon list; marked above.
- Version note: pindrop figures are from game data for a version before 1.10, so some numbers may differ in the final build.
- Our code: no code opened.
