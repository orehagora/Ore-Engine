# Breakdown: Don't Starve (2013, single-player survival, base game with the free Caves and Adventure updates; no Reign of Giants, no Together)

Facts looked up on the Don't Starve wiki (wiki.gg) pages for each creature and system, in May-Nov 2026 pages; our side from `library/titles/WHAT_WE_HAVE.md`.
Where a number is marked "(memory)" it could not be confirmed. Numbers are the wiki's "Don't Starve" values (the page infobox); units of speed and range are the game's own (tile-like) units, attack periods in seconds.

## 1. Core idea

You are dropped into a random hand-drawn wilderness with nothing, and must stay alive day after day. Three meters pull against you: health, hunger (a slow constant drain, so you must keep finding or cooking food) and sanity (darkness, rain, bad food and monsters wear it down, and at low sanity the world starts attacking you with things only you can see). Each day is a clock of day, dusk and night; night is pitch dark and something unseen bites you in the dark unless you carry light. The seasons cycle, and winter brings a roaming giant and freezing. Every few days a pack of fast dogs hunts you down at your base. What cannot be removed: the three meters, the day/night clock with deadly darkness, gather-and-craft by prototyping recipes, a randomly built world, and permadeath (death ends the world; only a rare revive item saves you).

## 2. Mechanics

### Camera and view
- **Angled top-down view**: a fixed view over a flat world, drawn with tilted 2D art; no camera control.
- **Fog of war**: the map only shows where you have been.

### Movement
- **Eight-direction walking**: click or keys to walk; no jump, no sprint. Running speed is the same for most characters (memory, about 6 units).
- **Roads**: stone and cobbled roads make you move faster (memory).

### Combat
- **Melee with durability**: weapons wear out by uses and break (memory: spear and axe are ordinary tools with durabilities in the tens).
- **Armour and hats**: body armour and head gear absorb a share of damage and wear out (memory).
- **Ranged**: blow dart and boomerang; ice and fire staffs from magic (memory; the staffs are crafted items).
- **Attack timing**: each creature has an attack period (section 5); hitting a creature mid-wind-up interrupts most small ones, so weak enemies are stunlocked.
- **Naughtiness**: killing harmless creatures adds a hidden count; past a threshold between 31 and 50 one or more demons appear to steal your things, and the count falls slowly over time. Each Pig killed adds 3, a Bee adds 1.

### Meters
- **Health**: 150 for Wilson. Base-game characters differ (memory: others range 70-300).
- **Hunger**: 150 maximum for most characters; drains 9.375 a minute (75 a day), so a full belly lasts about 2 days; at 0 you lose 1.25 health a second.
- **Sanity**: 200 for Wilson (120 Willow, 250 Wickerbottom). Drains: dusk, night and caves 5 a minute; rain about 3.3; nearby monsters (each has a drain "aura", from -25 for a Spider to -400 for the Spider Queen); total darkness 50 a minute; eating Monster Meat -10 once. Gains: sleeping in a tent +60 a minute; friendly Pigs +25 a minute each; killing shadow creatures +15 to +33; first crafting of a new recipe +15; many cooked dishes.
- **Insanity effects by sanity share**: 80% or less a shadow-eyed watcher appears; 75% screen shakes, hands appear at night; 60% eyes in darkness; 50% shadow Crawling Horrors become visible; 40% rabbits become hostile Beardlings and Bunnymen become Beardlords; 15% shadow creatures attack; 10% a second kind appears and up to two at once.
- **Darkness**: in total darkness a creature you cannot see attacks you (Charlie); it cannot be seen or fought; any active light stops it. Exact damage and timing not found (memory: about 75 damage once per 10 s after a short grace).
- **Food**: raw, cooked, spoiled; cooked is better; food rots over days (memory: from 1 day for fish to many days for dried foods). Meats are the main source; monster meat hurts sanity and health.
- **Crock Pot cooking**: four ingredients make a dish (memory: more than 50 recipes, an ingredient "value" system with meat, fruit, veg, egg, sweetener).

### Resources and crafting
- **Gathering**: pick grass, twigs, flowers, seeds; chop trees (axe); mine rocks and gold (pickaxe); dig turf and graves (shovel); fish, trap, net.
- **Crafting tabs**: 19 tabs in the game and its DLCs (tools, light, survival, food, science, fight, structures, refine, magic, dress, plus later ones). The first time you craft a recipe you must stand at a "prototyper" machine, which unlocks it for good (+15 sanity); after that it can be crafted anywhere. A basic prototyper is tier 1 (the Science Machine) and a second one is tier 2 (the Alchemy Engine); magic has a similar pair (Prestihatitator, Shadow Manipulator).
- **Fire**: campfire, fire pit, torch, lantern; fuel burns down; fire spreads to grass, trees and structures; lightning and summer heat can start wildfires.
- **Structures**: walls, chests, tents (sleeping heals and restores sanity but costs hunger), farms (plots grow crops over days), bee boxes, drying racks, traps.
- **Farming**: plant seeds or fertilise with dung; crops need a season to grow; winter stops plant growth.
- **Chester**: an eye-bone summons a walking storage chest (memory).

### World, time and seasons
- **Day**: 480 s (8 minutes), made of sixteen 30-second segments split into day, dusk and night; night length changes with the season (mid-summer night is only 2 segments, winter night is about a third of the clock, dusk nearly half).
- **Seasons in the base game**: summer (default 20 days) and winter (15 days); the first winter begins on Day 21. Summer: long days, easy food. Winter: long nights, freezing risk, no plant growth, winter-only animals appear, summer ones leave. (Autumn and spring are Reign of Giants and are NOT in this breakdown.)
- **Random world**: a new map is generated each run from biomes (grassland, forest, savanna, marsh, rocky, desert-like areas), with set pieces of ruins, camps and traps; a start-point "portal" and a number of fixed set-piece chances.
- **Caves**: part of the base game; reached through sinkholes found on the surface (a plug is mined open); each sinkhole leads to its own generated cave; always dark so sanity drains; earthquakes drop minerals (shadows show where they land); light comes only from your own light, cave light flowers, mushroom trees and nightmare fissures; below the caves lie the Ancient Ruins.
- **Hound waves**: periodic attacks every 3 to 13 days; sizes by day: 2 (days 1-10), 3-4 (11-25), 4-6 (26-50), 5-7 (51-100), 7-10 (101+); warning before a wave 120 s early then 60, 45, 30 s on later ones; gap between spawns inside a wave 3-8 s early, down to 0.5-1.5 s after day 101.
- **Lightning**: strikes during rain/storm and can ignite things (memory).

### Saving and UI
- **Permadeath**: dying ends the world; you may start again; resurrection items (a heart amulet, a touchstone, a meat statue) bring you back once.
- **Auto-save** at the end of each day (memory); one slot at a time.
- **UI**: round meters (health, hunger, sanity) with a day clock and day count; a crafting menu on the left; inventory of 15 slots plus equip slots (memory: hand, body, head).
- **Playable characters in the base game**: ten, each with a perk and a drawback (Wilson has no drawback). The list is on the section 7 sheet.
- **Adventure mode**: entered through a door found in the main world; five chapters then an epilogue; six possible worlds but a run uses five and the last chapter is always the dark one; to leave a chapter you gather four parts of a machine, assemble and use it; up to four chosen items carry over; recipes and items from the sandbox do not; dying sends you back to the sandbox with your sandbox progress intact; the epilogue ends by freeing the villain and taking his throne, which unlocks him as a playable character.

## 3. Themes and features

- **Tone**: gothic, wry and dark, with a charcoal-and-sepia cartoon look; a narrator voices the cruelty. We use our own: a wry "wild garden at dusk" tone.
- **Wilderness biomes**: grass plains, forest, savanna with herds, marsh with hostile tentacles, rocky outcrops, desert patches, winter ice.
- **Underground**: caves with mushroom forests, ruins with a clockwork chess-piece garrison and an ancient labyrinth guardian.
- **Hunting trails**: suspicious dirt piles lead you along a trail of 6 to 12 piles to a large beast (a Koalefant), or to a bad surprise.
- **Giants on a calendar**: a winter giant, hound waves, spider dens, a tree-giant that you provoke by chopping.
- **Merchants**: a boastful pig king who trades gold for items, a tent of cheerful pigs in a village.
- **Meta**: a story mode (adventure) and a sandbox; unlockable characters with experience points (memory).

## 4. Level layout and count

- **Layout style**: one large random overworld (memory: about 400 x 400 tiles in the default size, "medium"), built from biome patches joined by roads and trails, with set pieces dropped in; no fixed start screen except a portal start.
- **Counts**: one sandbox world per run; caves are created per sinkhole (several); ruins below the caves; adventure mode has 5 chapters out of 6 candidate worlds plus an epilogue world.
- **Progression**: soft gates by season and by the clock: first winter starts Day 21 and is survivable only with warm gear, food stocks and a base; hounds begin within the first 13 days; spiders and the tree giants appear from about Day 4 on; caves are optional but hold the nightmare materials; ruins hold the labyrinth boss.
- **Run length**: until death; a good run lasts 100+ days (about 13 hours at 480 s per day); an adventure run takes a few hours.
- **Pacing**: early days are exploration and gathering, day 10-20 base building, winter a stress test, and then optional boss hunting.

## 5. Everything with AI

Health/damage classes: light = under 120 HP, medium = 120-400, heavy = 400-1500, boss = 1250+. Tile units as in the wiki. All replacements are new look-alikes of nothing: they keep behaviour mechanics exactly.

### Dogs, spiders and the dark

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Hound (plain, base game) | 150 HP, 20 damage a bite, one bite per 2 s, range 3, run speed 10 (faster than you); arrive in scheduled waves announced by growling 30-120 s ahead; spawn in a stream 0.5-8 s apart; drop 1 Monster Meat, 12.5% chance of a tooth; one can be fought with a pig ally. | **Ash runner** [`alien_crawler`, retinted ash grey]: fast four-legged eyeless crawler, packs. |
| E2 | Spider (regular) | 100 HP, 20 damage, one bite per 3 s, range 3, walk 3 run 5; nocturnal, roams alone at dusk, returns to its den at dawn; asleep when caught in daylight, wakes if you stand near; others in earshot join when one is hit; chases and eats meat; flees bright light unless hungry or already chasing; stunlocked when hit; drops 50% meat, 25% silk, 25% gland. | **Rafter mite** [`scorpion`, retinted slate]: low flat armoured mite; same behaviour; a den is a hanging nest. |
| E3 | Spider Warrior and Spitter (den tier 2 and 3) | Larger, stronger spiders from bigger dens; a Spitter shoots from range (memory: 3 HP-class 200, damage 20-ish, spit 100 range); emptying a den before attacking it prevents warriors; dens grow by tier over time. | **Rafter mite warrior** [`scorpion`, scaled x1.4]; **Rafter spitter** [`spore_puff`]: round puffball that spits a sticky glob. |
| E4 | Spider Queen | 1250 HP, 80 damage a swing, one swing per 3 s, range 5, walk 1.75; spawns from an overgrown tier-3 den; produces one spider every 20 s (one in three a warrior when she has a target); up to 16 followers; they retreat to her when you leave; her den falls to tier 1 when she spawns, regrows to tier 2 in 60 s and may spawn another; she drops 4 meat, 4 silk, eggs and a spider hat; 3 ice blasts freeze her, 4 sleep darts put her to sleep; not nocturnal, sleeps at night out of combat; sanity aura -400. | **Hollow Mother** (new model): huge pale-blue moth larva with a lantern abdomen; spawns mite swarms. |
| E5 | Crawling Horror (shadow creature) | 300 HP, 20 damage, one hit per 2.5 s, range 3, slower than you; visible at 50% sanity and below; attacks when sanity falls under 15% (up to 1 at once; 2 at 10%); above 15% it wanders, keeps its distance and teleports near; drains 100 sanity a minute while aggressive; drops 1-2 Nightmare Fuel and gives +15 sanity (the wiki infobox of another page says +20 on kill, so use 15-20); killing is the only way to rid it. | **Dusk haunt** [`wraith`, black with white eye-dots]: floating hooded shape; same rules. |
| E6 | Terrorbeak (shadow bird) | Stronger shadow creature; attacks below 15% sanity; spawns from 10% and below; up to 2 shadow creatures at once; +33 sanity on kill. Stats not found (memory: 400 HP, 40 damage). | **Dusk haunt, bird form** [`bat`, scaled x3, black]. |
| E7 | Charlie (the dark) | Not visible; in complete darkness she attacks; protected by night vision or light; no model; hit sound and screen flash only. | **The Dark**: a screen-edge flash and damage in the player code; no model. |

### Giants and landmarks

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| B1 | Deerclops (winter giant, one eye) | 2000 HP, 75 damage to a player (150 to mobs), one swing per 3 s, range 6, walk 3; appears in winter near the player, announced by a deep moan; first goes for the structure nearest you and only then for you; area stomp or swipe damages everything in a wide radius including structures and trees; despawns when summer comes; respawns 3-6 days after death; drops 8 meat and an eyeball that never rots; 4 ice blasts freeze it, 4 darts sleep it; drains sanity (about -400 a minute in combat). | **Rime Strider** [`yeti`, scaled x2.2, frost-white with a single glass eye]: winter-only giant with the same targeting. |
| B2 | Treeguard (living tree) | 1400 / 2000 / 2500 HP across three sizes, damage 35 / 50 / 62 (105 / 150 / 186 to mobs), attack every 3 s, range 2.1 / 3.0 / 3.75, speed 0.735 / 1.5 / 2.34; may wake when you fell a tree from Day 4 on (1.33% chance, one nearby tree within about 4 tiles; up to 2 after Day 30, 3 after Day 80); chases the chopper until new saplings (pine cones) are planted near it; calmed by planting; neutral Treeguards sleep at night; drops 6 living logs plus monster meat (cooked meat and ash if it dies in fire); can be set as a living-forest set piece of up to 10 sleeping ones on Day 1. | **Briar Warden** [`cactus_creature`, scaled x1.5 to x2.5]: walking thorn bush with a scowl; wakes when its kin are cut. |
| B3 | Ancient Guardian (ruins boss, "minotaur") | 2500 HP, 100 damage a hit; charges like a clockwork rook; if it hits a pillar it is stunned 1.5 to 6 s (longer for longer runs); below 1500 HP it gains a leaping ground slam (dodge it to stun 3.6 s) and calls shadow tentacles when hit (invulnerable, 60 damage, vanish after 30 s); drops 8 meat, a horn and a large chest; respawns when the ruins reset. | **Gantry Juggernaut** [`mech_walker`, retinted bronze-green]: charging war engine; pillars stun it. |
| B4 | Shadow tentacles of the Guardian | See B3. | **Gantry arms** [`sand_worm`, black]. |
| B5 | Clockwork Knight, Bishop, Rook (ruins garrison, chess pieces) | Not looked up (memory: the knight is a melee mid enemy, the bishop shoots lightning-like bolts, the rook charges in a straight line and crashes into obstacles; they spawn from marked ruin set pieces and can be made to fight others). | **Gear Pawn** [`robot_guard`], **Gear Ringer** [`hover_mine`], **Gear Charger** [`wheel_sentry`]. |

### Neutral animals, herds and people

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| N1 | Pig (townsfolk) | 250 HP, walk 3 run 5; 33 damage, hit once and back off (period 3, range 3); neutral; becomes friendly and follows you after one meat-type gift (loyalty depends on the food: fresh morsel 240 s; "hungry" under 60 s, "happy" above 360 s; goes home when loyalty ends or you die); each friendly pig +25 sanity a minute (stacks); attacking one angers up to 5 pigs within 30 m; lives in a house, goes home at dusk, torches calm them; killed pig respawns from its house after 4 days (32 minutes); drops meat 75% or skin 25%; killing one adds 3 naughtiness. | **Burrow-folk** [`h_critter`, retinted tan]: upright cartoon animal townsfolk; same loyalty rules. |
| N2 | Werepig | A Pig turns into one after eating four monster-meat foods or when outside during a full moon; about 350 HP; drops richer loot and killing one does not anger the village. | **Moonbound** [`wolf`, retinted white]: lean bristling beast. |
| N3 | Pig King (merchant) | Sits in the village; trades gold nuggets for items (memory: the exchange has fixed rates; he gives a small "game" of fed items). | **Throne Toad** (new model): huge squat toad on a stone seat, wearing a paper crown. |
| N4 | Beefalo (herds) | Up to 500 HP, 34 damage once per 4 s, short range; runs much faster than you; sleeps in a pile at night; herd merges below 4 members, up to 12; mating season twice a year (mid-summer and mid-winter) when they turn hostile to anyone near; shave sleeping for 3 wool; adult drops 4 meat, 3 wool, 33% horn; can be domesticated over days and ridden; periodically drops dung. | **Hump ox** [`boar`, scaled x1.4, russet]: heavy herd animal; riding is a new rule. |
| N5 | Koalefant (summer and winter) | 500 HP, 50 damage, one swing per 4 s; neutral, avoids you until hit, then everyone on screen joins; flees by day when approached while asleep; found by following 6-12 trail piles; drops 8 meat and a trunk (coat); winter version replaces the summer one in winter and drops a winter trunk; fire kills yield cooked meat and ash. | **Tufted mammoth-mole** [`armoured_ogre`, scaled x0.8, dull teal]: lumbering herbivore. |
| N6 | Tallbird (nest guard) | 400 HP, 50 damage, one hit per 2 s, range 3, speed 7; guards its nest and attacks anything near; sleeps curled in the nest at night and sometimes by day; lays a pale-blue egg that never rots; stealing it triggers a chase of 3-5 screens; respawns from the nest 2.5 days after death; drops 2 meat; baby: 50 HP, 10 damage, speed 6, eats seeds, grows in about 10 days. | **Stilt wader** [`giant_beetle`, scaled x1.3, glossy green]: nest-guard beetle; a clutch of pearl eggs. |
| N7 | Bees and Killer Bees | 100 HP, 10 damage, bee 1 sting per 2 s, killer bee 1 per 3 s, range 0.6; walk 4 run 6; bees leave the hive one at a time in the morning to visit flowers, return at dusk or after 6 flowers; neutral, only fight back when provoked, others outside join; killer bees attack anything within 8 tiles and pursue a hive attacker; drops honey 16%, stinger 80%, blueprint 4%; naughtiness +1. | **Mote swarm** [`fire_sprite`, retinted pollen yellow]: tiny floating motes with the same hive routine. |
| N8 | Merman (swamp) | 250 HP, 30 damage, one hit per 3 s; walks 3, runs 8 (faster than you); semi-neutral: turns hostile only when you get too close to its house; attacks in groups and retreats once you get distance; each hut holds up to 4 and refills a killed one after 4 days; drops raw fish and frog legs. | **Reed goblin** [`goblin`, retinted green with reed skirt]: marsh dweller with huts. |
| N9 | Tentacle (marsh) | 500 HP, 34 damage (often hits twice per swing), one attack per 2 s, range 4; stays underground; bubbles show before it rises; cannot chase and sinks when you leave its reach; -40 sanity aura even underground; drops 2 meat, 50% spike, 20% spots; found in marshes and caves; does not respawn. | **Mire thrasher** [`sand_worm`, olive]: trap-in-the-ground. |
| N10 | Walrus camp (MacTusk, Wee MacTusk, hounds) | MacTusk 150 HP, 33 damage per dart, one per 3 s, walk 2 run 4; darts out-range yours; active by day, back in the igloo at dusk; the camp includes hounds who sleep and wake when you hit them; group follows but does not fire if you keep walking away; both flee when approached; dead members return after 2.5 days; drops 1 meat, 1 blow dart, 50% tusk, 25% tam. | **Sled trapper** [`orc_brute`, retinted snow-grey], **small trapper** [`goblin`], dogs: **Ash runner** [`alien_crawler`]. |
| N11 | Bunnyman (caves) | 200 HP, 40 damage, one hit per 2 s, range 3; neutral, attacks monsters, flees under 67 HP, regenerates; befriended by a carrot (one carrot about 4 minutes, +25 sanity a minute while following); turns hostile when you carry meat or eggs unless wrapped; at about 40% sanity it becomes a Beardlord (200 HP, 60 damage, faster, -40 sanity aura); hutch respawn after 1 day. | **Slidefoot** [`snow_slider`, retinted brown]; Beardlord **Slidefoot, mad** [`haunted_armour`, scaled x0.7]. |
| N12 | Krampus (naughtiness demon) | 200 HP, 50 damage, one hit per 1.2 s, range 3, speed 7; appears when the naughtiness count passes a threshold (31-50); steals items from chests and the ground, keeps away from you, vanishes into his sack once items are gone; some containers are safe; drops monster meat, 2 charcoal, stolen items, 1% sack. | **Pilfer rat** [`rat`, scaled x2, black with a sack]: runs off with your stuff. |
| N13 | Small passive animals | Rabbits (burrows, flee), birds (land near seeds), butterflies, fish, frogs? and penguin-like winter birds; they flee when approached and are the base food chain (memory: ground pickups and traps). | **Burrow hare** [`rat`, scaled x0.5], **songbird** [`bird`], **pond fish** [`fish`], **winter swimmer** [`snow_slider`]. |
| N14 | Ghost (after death) | Player's own ghost with the characters' ability to be revived by items; no separate AI (memory). | **Shade** (new model): faint outline of the player. |

### The player's other helpers
- **Maxwell** (adventure villain) has scripted puppetry: spawning waves and locking doors; see section 7. Replacement: **Puppeteer** (new model: a tall thin figure in a tailcoat of paper).

## 6. Goals and achievements

- **Goal**: survive as many days as you can; in adventure mode finish five chapters and end the epilogue.
- **Lose**: health reaches zero with no revive item. **Win**: complete adventure mode and take the villain's place.
- **Achievement kinds** (our wording): 1. survive 10 / 25 / 50 / 100 days; 2. survive your first night; 3. fell a living tree; 4. kill a hound wave without damage; 5. cook every kind of dish; 6. befriend a villager; 7. tame a beast and ride it; 8. kill the winter giant; 9. kill the nest queen; 10. clear a cave den; 11. descend to the caves; 12. reach the ruins; 13. defeat the labyrinth guardian; 14. finish adventure mode; 15. unlock a new character; 16. survive an insane night; 17. build a base with walls and farm; 18. survive a winter without dying; 19. collect every seed; 20. die with a full chest (a joke one).

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title "Don't Starve" and its tagline | Our own title (the record's prompt) |
| Wilson and the nine other characters (their looks, names, perks, quotes) | New characters in `library/` as stream characters; perks as data |
| Maxwell, his door, the machine parts, the epilogue story | Our own villain and a different set of travel objects (see section 9) |
| Pig, Pig King, Werepig, Merm, Krampus, Walrus, Beefalo, Koalefant, Tallbird, Hound, Spider and Queen, Deerclops, Treeguard, Bunnyman, Charlie, Chester, Shadow creatures, Clockworks, Ancient Guardian | The replacements in section 5 |
| All item names of crafting, food recipes, boss loot and the crock-pot dish list (the exact recipe list) | Our own recipe list in `items.json` and `recipes.json` (generic words allowed) |
| The charcoal-and-sepia art style | Our PS1 look |
| Music and the narrator | Our `sounds.json` and no narrator |
| The exact set pieces and adventure worlds | New set pieces by style and counts only |

Not-allowed list for a building agent: do not copy any creature name from the original; do not copy item or dish names or the full recipe list; do not copy the character set or their perks one for one; do not copy the story, the villain, the door or the ending; do not copy the art or music.

## 8. Match against what we already have

Base it would run on: the **block sandbox** (survival, crafting, day/night, creatures, hunger, bed, drops); the camera must change from first person to the game's angled view, which the walking sim has but the sandbox lacks. Scores below say how close each is inside the sandbox.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Angled top-down view | `main.cpp` follow camera (walking sim only) | 20 | Sandbox is first person; a record camera with `fp:false` is untested |
| 2 Eight-direction walking, no jump | `game.cpp _move` / `sandbox.cpp _move` | 60 | Use the walking mover; remove jump |
| 3 Health meter | `survival.cpp` hp 20, hearts | 65 | Change numbers to 150 and a round bar |
| 4 Hunger meter and drain | `survival.cpp` hunger 20, drain per minute and distance | 70 | Rescale; it already starves health |
| 5 Sanity meter and effects | none | 5 | New meter with drains, gains, 4 effect tiers |
| 6 Day and night clock | `sandbox.day`, sun and sky | 70 | Add dusk, 16 segments, clock UI |
| 7 Darkness deals damage | light level 0-15 exists; no damage | 25 | Light 0 for a grace time deals damage |
| 8 Seasons (summer/winter), freezing | none | 0 | Season clock, temperature, per-season spawns |
| 9 Prototyping crafting tabs | `crafting.cpp` grids and recipes | 35 | Tabs, prototyper tiers, unlock flag |
| 10 Crock-pot cooking | furnace container | 30 | A pot with 4 slots and a value-based result table |
| 11 Gathering with tools | mining, chopping, tool tiers | 60 | Add pick, dig, fish, trap |
| 12 Fire, fuel, spreading fire | torches only | 15 | Fuel burn, flame spread to blocks and trees |
| 13 Food rot | none | 0 | Per-stack timer |
| 14 Melee weapon wear | `sandbox.cpp attack`, tool uses | 60 | Data change |
| 15 Armour and hat slots | one armour slot | 45 | Add head slot |
| 16 Farming plots | hoe, farmland, wheat | 45 | Add crop kinds and season rule |
| 17 Tent sleep | bed skips night | 55 | Tent: heal, sanity, hunger cost |
| 18 Naughtiness count and demon | none | 0 | Hidden counter, a thief visit |
| 19 Random biome world | voxel biomes (6) | 35 | Map shape differs; more biomes |
| 20 Caves via sinkholes | sandbox caves exist as terrain | 40 | Separate cave levels, always dark |
| 21 Permadeath with revive items | death bundle and wake at home | 20 | New rule: death ends the world; revive items |
| 22 Scheduled hound waves | `Mobs::_try_spawn` (continuous spawning) | 20 | Timer, warning, fixed wave sizes |
| 23 Hunting trails | none | 0 | Trail props leading to a spawn |
| 24 Riding and domesticating a beast | taming exists, no riding | 15 | Rideable flag + domestication meter |
| 25 Character choice with perks | streamer presets only | 15 | Perks as data per preset |
| 26 Adventure mode chapters | `next` level chain in the walking sim | 25 | Chain of generated worlds, carry-over of four items |
| 27 Boss that wrecks structures | `area` attack with `breaks_blocks` | 55 | Structure-targeting rule |
| 28 Save per day | sandbox save | 70 | Keep; wipe on death |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Hound waves | `shadow_hound` pack AI (hostile pack, speed 3.0) | 45 | Replace model; wave spawner and speed 10 |
| E2 Spider (nocturnal den) | `giant_beetle` hostile climber; night spawn | 55 | Den spawn, daylight sleep, group alert |
| E3 Warrior / spitter | `skeleton_warrior` ranged AI | 55 | Tier-by-den rule |
| E4 Spider Queen | boss `_boss`, `volley`, `slam` | 35 | A spawner boss that makes followers every 20 s |
| E5 Shadow creatures | none; `tallerman` teleport only | 15 | Sanity-gated visible/hostile state |
| E7 Charlie (darkness) | none | 5 | Player-side rule |
| B1 Winter giant | `slam` boss attack, `area` | 50 | Winter-only spawn; structure-first targeting |
| B2 Treeguard | tallerman `takes_blocks`; no tree trigger | 20 | Trigger on chopping with a probability |
| B3 Labyrinth guardian | boss slam; no charge-stun | 30 | Charge-into-pillar stun + phase 2 |
| B5 Clockworks | `robot_guard`, `hover_mine` models; AI none | 35 | Per-type behaviours (charge, bolt) |
| N1 Pig loyalty and home | taming (`tame_food`), villager huts | 50 | Loyalty timer, home, sanity aura |
| N2 Werepig | none | 10 | Full-moon / food trigger |
| N3 King merchant | trading list (swaps) | 50 | Trade list is fixed swaps; add gold |
| N4 Beefalo herd | `woolly` wander; no herd | 25 | Herd merge, mating season, riding |
| N5 Koalefant | passive/neutral | 60 | Trails |
| N6 Nest guard | neutral + angered | 55 | Nest and egg item |
| N7 Bees and hive | none | 15 | Day/night schedule |
| N8 Marsh dwellers | neutral AI | 55 | House respawn |
| N9 Ground tentacle | `sand_worm` model; no AI | 30 | Hidden until near; cannot chase |
| N10 Walrus camp | ranged + pack | 40 | Group rules |
| N11 Bunnyman | neutral | 50 | Befriend with carrot; sanity-shift |
| N12 Krampus | `tallerman` carries blocks, not items | 25 | Item stealing and flee |
| N13 Small animals | passive wander/flee | 80 | Data |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Day count and 480 s day | `sandbox.day` seconds | 60 | Data and UI |
| F2 Random map sized for long runs | voxel chunks | 40 | Different art, size |
| F3 Sinkhole caves | none specific | 25 | |
| F4 Adventure worlds (5 of 6) | `next` chain | 25 | |
| F5 Three round meters HUD | hearts and pips | 45 | |
| F6 Clock HUD | none | 10 | |
| F7 Achievements | `achievements.cpp` | 85 | Data only for stat kinds that exist |
| F8 Pause/options/save | present | 90 | |

Counts: mechanics 28 + AI 23 + features 8 = 59 rows. At 80 or more: 3 (N13 small animals, F7 achievements, F8 pause); share about 5%.

## 9. To build (everything under 80)

Code (largest first):
1. **Sanity and darkness**: sanity meter, drains, gains, insanity tiers, shadow-creature visibility, darkness damage (lifts M5, M7, E5, E6, E7, N11).
2. **Season and temperature clock** with winter spawns and plant stop (M8, M16, B1, N5).
3. **Wave and den spawning**: scheduled raids with warning; dens with tiers and queen spawns (E1-E4, N8).
4. **Camera and controls**: angled view and click movement (M1, M2).
5. **Crafting tabs + prototype unlock and crock pot** (M9, M10).
6. **Fire and fuel** (M12), **food rot** (M13), **permadeath with revive items** (M21).
7. **Boss rules**: structure-first targeting, charge-stun, spawner boss, tree trigger (B1-B3, E4).
8. **Neutral herds, loyalty, nest, hive, riding** (N1, N4, N6, N7, N9, N11, M24).
9. **Naughtiness thief** (M18, N12) and **trails** (M23).
10. **Adventure chain** with carry-over (M26, F4).

Model / art:
- New models: **Hollow Mother** (pale-blue moth larva with lantern belly), **Throne Toad**, **Puppeteer**, **Shade**, **Moonbound variants**, hives, dens, houses, nest.
- Retints of existing models as listed in section 5.
- picture wanted: a round-meter HUD in our PS1 style (health, hunger, sanity) for the three bars.

## 10. Not verified

- Looked up on dontstarve.wiki.gg (the wiki.gg wiki): Sanity, Hunger, Day, Seasons, Hound, Deerclops, Spider, Treeguard, Tentacle, Pig, Beefalo, Tallbird, Krampus, Merm, MacTusk, Crawling Horror, Spider Queen, Wilson, Adventure Mode, Caves, Ancient Guardian, Koalefant, Bunnyman, Killer Bee, Crafting.
- Still from memory (marked above): character health spread, run speed, roads speed, Charlie damage and timing, food spoilage days, Crock Pot recipe count, Chester, Terrorbeak stats, Clockwork stats, Spitter and warrior stats, world size, inventory slot count, Pig King trade rate, temperature thresholds and freezing rate (the Temperature page had no numbers), lightning, auto-save moment, character XP unlocks.
- The wiki's pages often mix Reign of Giants and Together values; where the infobox says Don't Starve I used it. Freeze effects of the ice staff on Deerclops are Reign of Giants only; I left them out except as a weakness note.
- The spawn chance of a Treeguard (1.33%) and the hound wave table come from the wiki page text and may be updated by the 2023 "mega update"; no check of which patch.
- Our side read only from WHAT_WE_HAVE; no code opened. Scores rest on its "limits" column.
- Flag for owner: the dark-bites-you rule and the winter giant are the game's signature behaviours; kept, with new look and name.
