# Breakdown: Vintage Story (2016 early access, current 1.22.x stable; single-player survival)

Facts from the game's official wiki (wiki.vintagestory.at, pages read: Main Page, Temporal stability, Temperature, Satiety, Seasons, Classes, Combat, Armor, Tools, Knapping, Smithing, Clay forming, Mining, Farming, Animal husbandry, Rot, Mechanical power, World Configuration, Translocator, Trading, Land claiming, and creature pages) plus Wikipedia and one search summary for day length. Wiki versions differ per page (1.19 to 1.22); where a page says its version the number is as that page gives it. Our side from `library/titles/WHAT_WE_HAVE.md`.
Also compared against `library/titles/review/minecraft.md`: section 2 starts with what differs mechanically, then lists the mechanics.

## 1. Core idea

An open voxel survival sandbox set in a world that is slowly breaking: you start with nothing and build a civilisation up through a believable material ladder (loose stones, then knapped flint, clay, copper cast in clay moulds, bronze, then iron from a bloomery and finally steel), where most items are shaped by hand in a voxel grid. The world is realistic: temperature, seasons and spoiling food matter, farmland has nutrients, animals can be bred into tame generations. The danger is not simple night spawning but **temporal stability**: a hidden number per place that falls underground and during temporal storms, bringing metal-and-flesh monsters out of rifts and, at the bottom, warping the world. What cannot be removed: the voxel grid with hand-shaped items (knapping, clay, smithing), tool and armour tiers through real metals, food with five nutrient groups that also sets your maximum health, cold and seasons with real consequence, and the unstable-world threat that keeps you building a shelter and light.

## 2. Mechanics

### What differs mechanically from `review/minecraft.md`

| Area | Minecraft (as in the sibling file) | Vintage Story |
|---|---|---|
| Starting tools | Punch a tree, then planks, then a wood pick from a crafting table | No instant tools: pick up loose stones, knap flint or other stone in a 10 x 10 voxel grid, bind a head to a stick; no wood tier |
| Tool tiers | wood, stone, copper, iron, diamond, top tier | Tier 1 stone, 2 copper/gold/silver, 3 bronzes, 4 iron and meteoric iron, 5 steel; each metal item is cast, then forged on an anvil |
| Crafting | Pure grid recipes, one smelt gives an ingot | Grid crafting plus knapping, clay forming (voxels) with pit-kiln firing (10-20 h), casting in moulds, anvil smithing in voxels, bloomery for iron, cementation furnace for steel |
| Health | 20 points fixed | 15 base, +2.5 per full nutrient bar up to +12.5; class changes it |
| Hunger | 20 pips, one food bar | Satiety bar of 1500, five nutrient bars (protein, vegetable, grain, fruit, dairy), slower drain when standing still |
| Danger source | Darkness spawns monsters at light 0 | Drifters spawn in light 7 or less and surface ones only within 25 blocks of a rift; temporal storms spawn them everywhere |
| Magic and levels | experience, enchanting, brewing, portals, three realms | none of those: no XP, no enchanting, no dimension; translocators and "temporal gear" use instead |
| Armour | 4 slots, 4% per point | 3 slots (head, body, legs); a hit lands on one at random (50/30/20%); tier of armour against tier of attack |
| Cold and weather | Weather only visual | Body temperature, wetness and cold damage; real seasons (27 days each) change crops and animals |
| Food | Does not rot | Everything rots (freshness hours) |
| Farming | Water plus light, simple stages | Nitrogen, phosphorus and potassium in the soil, fallow and rotation, fertilisers |
| Animals | Breed with food | Domestication across generations; wild animals are dangerous until about generation 10 |
| Machines | Redstone, pistons | Mechanical power: wind and water, axles, gears, quern, helve hammer |
| Day | 20 minutes | 24 hours at the default calendar speed, about 48 real minutes (memory-grade: forum and wiki search summaries) |
| World | About 60 million wide, no regions to claim | Default world 1,024,000 x 1,024,000, 97.5% land; land claims on servers; story ruins |
| Death | Items drop for 5 minutes | Items drop and wait 600 s by default; respawn with limited temporal-gear respawns (config) |

### Camera and movement

1. **First and third person view**: both exist (Wikipedia); default eye height and body size (memory).
2. **Walking and sprinting**: base walk is multiplied by the `playerMoveSpeed` setting (default 1.5); sprinting costs 2.46 satiety a second against 0.96 for moving and 0.24 for standing still.
3. **Sneaking, crawling, swimming**: swimming and a lung capacity of 40 s underwater (config default 40000 ms); creature swim speed 2x config; sneaking slows (memory).
4. **Jumping and falling**: fall damage exists (memory: numbers).
5. **Sit to get closer (new mechanic)** for fine work (voxel grids).

### Survival and time

6. **Health (hit points)**: 15 base points; every full nutrient bar adds 2.5, up to +12.5; armour reduces healing effectiveness; healing poultices exist.
7. **Satiety and nutrition (new mechanic)**: satiety max 1500; five nutrient types, each gains 40 nutrition per 100 satiety eaten; below 75% satiety passive healing slows and so does consumption; at zero you take damage until you die. Hunger rate multiplier is a config.
8. **Hunger modifiers**: a Blackguard burns 30% more, an item in the off hand 20% more, cold outdoors up to 25% more.
9. **Body temperature**: with real winters you must stay at or above 33.4 degrees C body temperature; unprotected you are safe down to 0 degrees C air; below it, 0.2 damage every 10 s after 3 hours of being too cold; no penalty for heat (1.22.7).
10. **Clothing warmth (body temperature)**: each worn item adds protection in degrees (5 degrees lets you stand -5); clothing wears out and does nothing indoors; indoors you are treated 1 degree warmer; heat sources (firepit, forge, bloomery, pit kiln, lava, boiling water) warm you, 3x range in an enclosed room.
11. **Wetness (new mechanic)**: rain soaks you, snow 20x slower, swimming instantly; dries over 1 hour (twice as fast near heat); lowers felt temperature by up to 13.5 degrees.
12. **Seasons**: four seasons of 3 months, 9 days per month, 27 days a season, 108 days a year; default start in spring; summer heat hurts crops; winter freezing below -10 degrees C is common and deep snow stops grass harvesting.
13. **Climate and elevation (temperature)**: yearly average about 30/10/-20 degrees at equator, temperate, poles; every 10 blocks of height lowers it by about 1.5 degrees; day peak 4 pm, low 4 am.
14. **Food spoilage (rot; new mechanic)**: every food has fresh hours and a transition period to rot; partly rotten food gives less; sealed crocks and cool cellars slow it; rot can be collected.
15. **Temporal stability (new mechanic)**: scale 0 to 150%, 100% neutral; each area has its own random value, underground less stable; in a stable area it rises about 1% every 4 s, in an unstable one falls about 1% every 7.5 s; below 60% an ominous sound; below 25% bowtorns spawn even in light (a tier more every 5% down); below 12% unavoidable damage every 4 s (0.02 up to 0.15), screen jitter and terrain warping; below 10% sounds spliced and chat garbled; below 7% giant cogs and a huge figure appear in the sky.
16. **Restoring stability (new mechanic)**: a temporal gear in the off hand with a knife in the main hand restores 30% at the cost of the gear and about 2 HP; killing supernatural creatures gives small amounts; a rift drains about 3% a second.
17. **Temporal storms (new mechanic)**: by default every 10 to 15 days; light, medium or heavy (stable ground drops to about 60%, 40% or 5%); about 50% medium, 30% heavy, 20% light; first storm never heavy; last about 2.4 to 4.8 hours (grows over time); warnings 8.5 hours ahead, 29 minutes ahead and when ending; creatures spawn anywhere valid.
18. **Rifts (new mechanic)**: a rift draws surface drifters within 25 blocks and drains stability close by.
19. **Death and respawn (new mechanic)**: items drop and last 600 s (config), `playerlives` can limit respawns, a temporal gear respawn point has uses (config 20 in the standard preset); `graceTimer` delays hostile spawns at world start.
20. **Sleep**: a bed saves the spawn point; sleeping does not change stability rates and is off during storms unless `temporalStormSleeping` is on.

### Crafting and building

21. **Grid crafting**: a crafting grid for ordinary recipes (no table needed for most; a grid in the bag); class-exclusive recipes exist.
22. **Knapping (new mechanic)**: 10 x 10 voxel grid; remove highlighted voxels with a second stone; detached voxels fall off; tool heads for axe, hoe, knife, shovel, spear, arrowheads; obsidian best, then flint, other stones; the game prevents ruining the piece; a bone handle adds 10 durability.
23. **Clay forming (new mechanic)**: add and remove clay voxels layer by layer (brush 1x1, 2x2, 3x3, copy); items fired in a pit kiln (10 to 20 hours) except the clay oven; bowls, crocks, crucibles, jugs, storage vessels and tool moulds (costs 2 to 35 clay, e.g. pickaxe mould 12).
24. **Casting (new mechanic)**: copper and bronze melted in a clay crucible and cast into a mould; an ingot mould costs 2 or 5 clay.
25. **Anvil smithing (new mechanic)**: heat an ingot in a forge (charcoal 750 degrees C, coke 800, anthracite lasts about 4 hours a unit) above half of its melting point; place it on an anvil, choose an item (permanent); an ingot is 42 voxels, a plate 81; hammer to move voxels from the purple outline to the green; hammer modes heavy hit, upset, split; reheating keeps progress; a failed piece can be chiselled into 20 bits and recast.
26. **Bloomery and steel (smelting)**: iron needs a bloomery (blooms above 700 degrees C worked on an anvil, or with a helve hammer) and steel a cementation furnace; quenching steel and iron improves tools but can destroy them.
27. **Tool tiers and mining speed**: tier 1 stone, 2 copper/gold/silver, 3 the bronzes, 4 iron and meteoric iron, 5 steel; pickaxe multipliers copper 4.0, gold/silver 5.0, tin bronze 6.0, black bronze 6.5, iron 7.5, meteoric 8.0, steel 9.0; axe stone 2.6 to steel 11.0; shovel copper 4.0 to steel 7.0; durabilities e.g. copper pick 300, steel pick 2,500.
28. **Chiseling (microblocks; new mechanic)**: a chisel carves blocks into small voxels (config: off, stone and wood, all); the size of the grid per block (memory: 16 x 16 x 16).
29. **Armour**: three slots, a hit picks body 50%, legs 30%, head 20%; protection tier against attack tier: below or equal costs 0.1 flat and 3% protection per tier, above costs 0.2 flat and 15% per tier; wood tier 0 up to steel tier 4; speed penalty per piece (gambeson 2% up to steel plate 14%); armour is repairable.
30. **Mechanical power (new mechanic)**: windmill and water wheel; axles (resistance 0.0005), angled gear, large gear (ratio 5.5, resistance 0.004), brake, clutch; quern 0.1, pulverizer 0.085, helve hammer 0.125, Archimedes screw 0.015; speed needs torque above resistance.
31. **Brewing, cooking pot, meals, sewing, leatherworking**: recipes that need containers and a fire; clothing is crafted (tailor class); alcohol brewing (names on the main page; no numbers read).

### Resources and world rules

32. **Mining and ore**: a pick breaks an ore block into chunks, a hammer crushes chunks to nuggets, nuggets are smelted in a crucible; prospecting pick: density mode needs 3 samples at least 4 blocks apart and within 20 blocks, node mode checks a 13 x 13 x 13 cube (radius 6, 2 durability per block); deposit sizes Trace to Huge (1-9 to 160+ blocks); surface copper chance 0.12 per chunk column, tin 0.007.
33. **Cave-ins (optional; new mechanic)**: off by default; with `caveIns` unsupported rock collapses.
34. **Gravity and fire (new mechanic)**: sand and gravel fall; `blockGravity` can include soil; fire spreads (config true); lightning fire optional.
35. **Farming**: farmland holds nitrogen, phosphorus and potassium; each growth stage uses one; crops grouped by main nutrient; moist soil within 3 blocks of water; growth stops at 0 degrees C; 9 days (turnip) to 54 days (pineapple); fertiliser raises nutrients, potash adds 15% max potassium; salt water kills crops.
36. **Animal husbandry (breeding)**: wild animals are generation 0, offspring generation of mother +1; gen 1 petting, 2 led with rope, 3 pigs calm near piglets, 5 small animals pick-up, 10 aggressive become neutral; feeding portions and gestation per animal (pig 10 portions, 25 days, litter 2-6; sheep and goat 10 portions, 20 days; hare 2, 5 days; chicken 4 portions, eggs incubated 5 days); weight 50-100% sets meat; domesticable: pig, sheep, goat, chicken, hare.
37. **Beekeeping (new mechanic)**: bees cannot be killed or tamed; skeps and hives give honeycomb and wax; an angry swarm chases about 2 minutes.
38. **Classes (character stats)**: Commoner, Hunter, Malefactor, Clockmaker, Blackguard, Tailor (each with percent modifiers, a class-only recipe and a different starting outfit warmth 5 to 9.3).
39. **Combat (melee attacks)**: attack tier against armour tier; thrown stone or stick 1, club 1.5, flint spear 2 melee 5 thrown, bow with flint arrows 2.75, sling 2.5, metal sword 3 to 5.25; ranged accuracy shown by a shrinking rectangle; shields in the off hand.
40. **Translocators (teleport)**: static teleports in ruins; repaired with 2 metal parts and 3 temporal gears (a Clockmaker needs 1 fewer); the partner appears 400 to 8,000 blocks away.
41. **Trading**: nine trader kinds paid in rusty gears, restock every 7 days, starting gears 16-60 depending on kind, 8 to 14 items each.
42. **Land claiming (multiplayer; new mechanic)**: 5x5x5 minimum, up to 3 claims; access levels traverse, use, all (server setting; irrelevant offline).
43. **Map and coordinates (map screen)**: a world map (config), coordinate HUD (config); no fixed minimap (memory).
44. **Saving (save and load)**: auto-save and manual save (memory).
45. **Game modes and tuning (difficulty levels)**: survival or creative, creature hostility aggressive/passive/off, creature strength multiplier, tool durability and mining speed multipliers, food spoil speed, health regen speed, storms off to very often: world configuration is a long list.
46. **Underground farming rule, lighting**: plants underground only if the setting allows, light matters.
47. **Ruins and story locations (new mechanic)**: lore content in generated ruins, cracked vessels, clutter; story structure spacing is a config.

## 3. Themes and features

- **World**: a realistic planet with climate, a pole-to-equator distance (100,000 blocks in the standard preset), oceans, mountains and forests; a finite default world 1,024,000 blocks square with a traversable edge.
- **Tone**: slow, quiet, real-feeling; the world is dying and ancient ruins hide gears, cracked vessels and a lore; music is sparse and eerie when stability falls.
- **Modes**: survival (this breakdown), creative, multiplayer servers with land claims and an auction house; solo play fully supported.
- **Story**: a lore layer told through ruins and found text (config `loreContent`); no direct narration; storms are the clock.
- **Look**: low-detail voxel look with soft colour; seasons recolour foliage.
- **Modding**: a very open mod API (not part of the original's gameplay).
- **Adventure add-on**: a Hytale-inspired adventure mode "Project Glint" was announced (2025); not in this breakdown.

## 4. Level layout and count

- **Layout**: one procedurally generated world per seed, chunked; no discrete levels. Landforms scale 1.0, geologic activity 0.05 chance of hot springs and lava, ore fields a few hundred blocks wide.
- **Count**: one realm, several climates and biomes (memory: count), ruins, caves and a deep underground; traders and translocator ruins.
- **Order of progression and its gates**:
  1. Forage, knap stone tools, make a firepit and a first shelter (clothing against cold).
  2. Clay: fire pottery and moulds in a pit kiln; find copper (surface or by prospecting).
  3. Cast copper tools, make an anvil; hunt and farm for the five nutrient groups.
  4. Tin or other metals for bronze (better tier, better armour).
  5. Iron: bloomery, then forging; steel via a cementation furnace; mechanical power for helve hammers.
  6. Deep ruins, translocators, temporal gears and trader loot; survive temporal storms of increasing strength.
  7. Open-ended: build, farm, trade, explore; no fixed final boss in the base game.
- **Run length**: no end; first tier-4 iron typically takes many hours (memory).
- **Time**: a day is 48 real minutes at the default settings (time speed 60, calendar speed 0.5; looked up), 24 of daylight; a 27-day season is about 21.6 hours; the first temporal storm comes after 10-15 days, so about 8-12 hours in.

**Units in play order** (the original's own units; sources in section 10). One generated world with no levels: the units are the stages of the progression list above, each with the kind of place it is played in.

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Stone stage at the spawn (forest and meadow, temperate) | about 200 x 200 m round the spawn | about 2-3 hours, days 1-3 (memory) | loose stones, knapping, sticks and grass, a firepit, a first shelter, cold nights, foraging, wolves and boars |
| 2 | Clay and copper (riverbank clay, surface copper in hills) | about 500 m out | about 3-5 hours (memory) | clay forming, the pit kiln, crucible and moulds, prospecting |
| 3 | Copper tools, the anvil, a farm and hunting (farm round the home base) | the home area | about 4-8 hours (memory) | anvil smithing, farmland nutrients, nutrient bars, food spoilage, the first temporal storm |
| 4 | Bronze (mines and caves for tin) (cave) | caves near ore fields | about 5-10 hours (memory) | deep drifters and climbers underground, falling stability, armour tiers |
| 5 | Iron and steel, mechanical power (the home base) | the home area | about 10-20 hours (memory) | bloomery, helve hammer, windmills, the cementation furnace |
| 6 | Deep ruins and gate stones (underground ruins, dungeon) | scattered ruins, partner gates 400-8,000 blocks apart | open-ended (memory) | the summoning shell, locust nests, heavy storms, gears for repairs |
| 7 | Open play: building, trading, exploring (any climate) | the whole world | open-ended | traders, animal generations, big builds |

**Unit 1 for our build**: unit 1, the starting stone stage in a temperate forest and meadow round the spawn, about 200 x 200 m (one block a metre), days 1-3 at 48 minutes a day (about 2.5 hours).

## 5. Everything with AI

Numbers are from the wiki page for the creature (version noted where the page gave it). Stats scaled per world: `creatureStrength` multiplier default 1. Health class here: VS health numbers are small (surface drifter 12) on a 15 base player, so our 20 health player takes VS damage 1:1.

### Hostile creatures

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Drifter, six tiers (surface 12 hp / 2.5 attack, deep 16/4, tainted 22/8, corrupt 30/12, nightmare 40/20, double-headed 54/24 storm only), v1.19.1 | Humanoid; detects you within 20 blocks and pursues; melee cooldown 0.5-1.75 s; throws rocks when you are within 15 blocks but unreachable (1 damage every 1-10 s); spawns in light 7 or less in air, small stone or tall grass; surface ones only within 25 blocks of a rift; deeper tiers at lower Y; sunlight can make them flee (thresholds 0.925 surface, 0.97 deep); flees when hit with chance 15/7/3/1.5/1/1% by tier, runs up to 10 s or 12 blocks; drops flax 20-100%, rusty gear 1-20%, temporal gear 2.7-5.3% (storm kind more); killing restores stability | **Rift walker** [`wrapped_shambler`, tinted by tier, scaled up for higher tiers]: tall gaunt cloth-wrapped figure; the storm kind has two heads (new part). |
| E2 | Bowtorn, six tiers (health 10, 13, 18, 25, 32, gearfoot 50; melee 1.5-14; ranged 5-10), 1.20 draft | Attacks at range with a "turret" shot when it senses you within 30 blocks and fires from 14 to 29 blocks; coming closer than 14 cancels a loaded shot; also a stab with cooldown 0.5-1.75 s; flees below 30% health for 10 s; fears faint sunlight at low tiers (higher tiers tolerate up to level 2); speeds: wander 0.012, chase 0.05, flee 0.03; climbs walls but not ceilings; spawn chance 0.1; despawns 32+ blocks away for 30 s or 64+ for 6 s; spawns below 25% stability even in light; stability on kill 0.01-0.35; harvest 2 s | **Spitting scorpion** [`scorpion` retinted slate, scaled by tier]: low armoured body that arches its tail for a long spit, climbs. |
| E3 | Shiver, eight variants (14 to 66 hp; attack 2.5 to 24; stilt, bellhead, deepsplit), 1.20 | Bites only the player; climbs walls; chase speed 0.05 (deepsplit 0.038), wander 0.018, swim 0.015; flee 10 s after damage at 15/7/3/1.5/1%; bellhead has strong knockback; spawns alone, chance 0.1; despawn rules as bowtorn; stability on kill rises by tier | **Crawling stalker** [`alien_crawler` ash-grey]: eyeless four-legged predator; bellhead variant gets a heavy head [`armoured_ogre` head idea; new part]. |
| E4 | Locust: bronze (6 hp, 1.5 atk), corrupt (12/4), corrupt sawblade (40/16), hacked ally versions | Come from cage and ceiling nests where sky light is below 3 (nests keep producing until broken); stay in groups; within about 15 blocks they glow, pursue and may call others; attack by leaping, sometimes taunt; climb walls; sawblade drops loot without a knife; killed bronze and corrupt drop nothing; Clockmaker's tuning spear hacks one so it follows, defends, waits, teleports to you, regenerates and swims; water on a 2-block pillar stops them climbing | **Clockwork mite** [`spider` retinted brass; the sawblade version `mech_walker`]: ally mode reuses the taming rule. |
| E5 | Bell (100 hp, no attack) | Underground only (to 0.7 of sea level), light 5 or less, alone, chance 0.0018, up to 3 per chunk; seek range 15 blocks; very slow (0.0065 land, 0.01 water); drawn to light level 15; idles hiding (rare) or listening; when you come within 15 blocks it summons within 12 blocks of itself deep/tainted/corrupt drifters, deep shivers, deep bowtorn, corrupt locusts, sawblade locusts, keeping at most 6 alive, one every 1-5 s; hiding is broken by damage or you within 10 blocks; Clockmakers do +25% damage to it; drops rusty gear 0.2-2.2, metal parts 1.5, scraps 1.5-5.5, Jonas part 0.2, a tuning cylinder | **Hollow shell** [`snapping_clam`, scaled x2 and retinted dark bronze]: slow giant clam that lies shut, then calls its monsters. |
| E6 | Double-headed drifter, gearfoot bowtorn, stilt/bellhead shivers, storm-only kinds | Only appear in temporal storms or at low stability; highest health and damage tier; drop extra gears and a "Jonas" part | Higher-tier recolours of E1-E3 with one added feature each. |
| E7 | Giant cogs and a huge sky figure at stability under 7% | Visual only; no attack | Sky model [`reactor_core` far away, a huge spinning prop] and a sound. |

### Hostile or dangerous animals

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Wolf (male 15 hp, female 14, pup 5; attack 8; 1.21.6) | Packs of about 2 (a male alone, or with a female and/or pups); hunts you within 20 blocks, chases far; step height 1.125; chase speed 0.045, flee 0.052; lunges a few blocks, 1% chance to leap; if hit becomes aggressive to players within 15 blocks; pups flee; below -5 degrees C hunts within 25; forests with moderate rain at -15 to 15 degrees; spawn chance 0.0002; despawns after 5 min in dark; drops bushmeat 6-8, hide, fat, bone | **Wolf** [`wolf`, already ours]: tuned to these numbers. |
| A2 | Hyena (12 hp adult, 5 pup; attack 6; groups 0-5) | Warm dry climate pack; adults hunt players; pups harmless; drops bushmeat 4-6, hide 1, fat 0.6, bone 2 | **Dust hound** [`shadow_hound` retinted tan]: gaunt hound in packs of 3-5. |
| A3 | Bear, five kinds (polar 66 hp/16, brown 64/12, black 44/10, panda 38/8, sun 34/4) | Slashing attack 15 at close range (tier 2); step height 2-3; polar swim fast; black, brown and polar attack players and several animals unprovoked, panda and sun only fight back; sleep in set windows; flee when badly hurt (pandas most, brown/polar rarely); no bones, leave a carcass; cannot be domesticated | **Moss hulk** [`yeti` retinted brown, five tint/size variants]: big shaggy ape-man. |
| A4 | Bees (base attack 0.25, seek 15 m, swarm about 2 min) | Ignore you unless provoked; angry swarm attacks players, mobs and tame animals; cannot be killed; a straw dummy can lure it | **Sting swarm** [`wasp_swarm` retinted yellow-brown]: three giant wasps; cannot be killed, only outrun or lured. |
| A5 | Termites | Tiny pests (page not found; behaviour memory) | **Dust grubs** (new model: pale ant-grubs); data only. |

### Neutral and passive animals

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| N1 | Bighorn sheep and mouflon (ram 19 hp / 7.5, ewe 17 / 6, lamb 10 / 0) | Neutral; attacks if you come within 7 blocks or hit one; herd turns aggressive when one is hurt; below 40% health 85% chance to flee when struck; groups of about 3; cold dry highlands; despawn 8+ blocks away in light 8 or less for 300 s; drops redmeat 10-16, hide 1-2, fat, horn, bones | **Ridge goat** [`goat`]: neutral herd animal with a ram variant. |
| N2 | Wild pig family (gray boar 15 hp, sow 4/ boar 5 atk, large 45 hp 10/8) | Adults run from you but fight if you get close; very aggressive when piglets are near; piglets flee; low health = flee; groups 2-3; gen 3 calm; drops red meat 7.5-10.5, hide, fat, tusks | **Boar** [`boar`] with piglet variant. |
| N3 | Fox (adult 5 hp, pup 3, attack 4) | Passive until damaged; alert range 20; hungry foxes hunt chickens and hares; light 7+, dry, never on lit blocks | **Dune stoat** (new model: sleek rust-brown long body) hunting `bird`/hare. |
| N4 | Raccoon (5 hp, attack 3) | Neutral; fights only if hit, sometimes flees; chases within 20 once angry; falls into pits (no obstacle steering), cannot leave 2-deep pits; eats berries and honey; groups 1-3 | **Bandit rat** [`rat` retinted grey with a dark mask band]. |
| N5 | Deer (6 to 30 hp by species; elk 30) | Passive; flees within 20 blocks; adult males chase if hit; sleeps at night; males drop antlers; cannot be domesticated | **Stilt deer** (new model from the Minecraft file's mount): tall long-legged deer. |
| N6 | Gazelle (19 hp adult, 5 calf) | Harmless; family groups; flees at 30 blocks | **Reed antelope** (new model: slim, striped, long horns) in groups of about 6. |
| N7 | Chicken, hare, goat, domesticated pig and sheep | Chicken (eats grain; eggs need fertilising and 5 days in a henbox), hare (eats vegetables; 2 portions, 14 days), goat and sheep as above; all domesticable | **Snow slider** [`snow_slider`] as chicken; hare = **bird-hare** (new model small); goat [`goat`]; sheep [`woolly`]. |
| N8 | Traders (9 kinds: agriculture, artisan, building materials, clothing, commodities, furniture, luxuries, survival goods, treasure hunter) | Stand in place and trade for rusty gears; limited balance; restock every 7 days (stock and balance change) | **Stall keepers** [`h_farmer`, `h_builder`, `h_healer`] in 3 trade lists. |
| N9 | Other players (servers) | Not in solo play | If wanted: a **drifting settler** AI that builds a hut, farms, trades and avoids storms (not required for this breakdown). |

## 6. Goals and achievements

- **What the player works towards**: a safe, warm base; the next tier of tools and armour; a farm that meets all five nutrient groups; surviving temporal storms; finding ruins, translocators and loot; building machines and large builds.
- **Goal**: a warm, lit, safe base and the next metal tier, then surviving the storms and exploring the ruins.
- **Win**: none required (open-ended).
- **Lose**: death; items stay for 600 s unless the world is set otherwise; the game offers respawn with limited uses of a temporal gear anchor.

**Unit 1 must-complete** (each one a check can tell is done):
- Pick up 2 loose stones and knap a tool head, then bind it to a stick.
- Gather 10 sticks and light a firepit.
- Build a shelter with a roof and a door before the first night.
- Raise two different nutrient bars by eating.
- Live to sunrise on day 2.

Achievement kinds (our words):
1. Knap your first tool head.
2. Fire a clay item in a kiln.
3. Cast a copper tool.
4. Forge an item on an anvil.
5. Smelt and work iron.
6. Make steel.
7. Survive a cold night outdoors with clothing.
8. Fill all five nutrient bars.
9. Survive a temporal storm.
10. Restore your stability with a gear.
11. Kill a monster of each kind (rift, spitter, stalker, mite).
12. Hack a locust as an ally (class feature).
13. Grow and harvest a crop and rotate soil.
14. Raise an animal to generation 3.
15. Run a windmill powering a machine.
16. Repair and use a translocator.
17. Trade with each trader kind.
18. Prospect and find a Large ore deposit.
19. Keep food fresh with a crock cellar.
20. Reach a given depth or the deepest ruin.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title, logo, "temporal stability" word | Our own title; call the meter **Steadiness**, storms **fray storms**, the monsters' source **tears** |
| Drifter, bowtorn, shiver, locust, bell and their looks and names | Section 5 E1-E5 replacements |
| Rusty gear, temporal gear, Jonas part, tuning cylinder, metal parts | Our own: **brass cog**, **steady cog**, **cinder part**, **bell clapper** |
| Class names and traits (Commoner, Hunter, Malefactor, Clockmaker, Blackguard, Tailor) | Our own six: forager, hunter, scavenger, tinker, guard, weaver, with the same percent shapes redrawn (not copied numbers) |
| Specific recipes and item lists (full tool and clothing lists, mould shapes, meal lists) | Our own lists by kind: tools by tier, five foods groups, our own clothes |
| Ruin and story content, the lore text, translocator look, story locations | Our own ruins and notes; **gate stones** instead of translocators |
| The world map style, music, sounds | Our own project sounds; no original music |
| Trader names and inventories | Our own **stall keepers** with our own lists |
| Real-world material and technique names (copper, bronze, clay, anvil) | Generic words, free to keep |
| Mechanical power parts and look (windmill, quern) | Generic machines, our models |

**Not-allowed list for a building agent**: no original creature look or name, no original class name and trait numbers, no copied recipe or item list, no lore text, no translocator or storm look, no Jonas-style part names, no music. Report each to the owner with its replacement and where it lives.

## 8. Match against what we already have

**Base**: the block sandbox (voxel world, first person, mine, place, craft, smelt, farm, fight, tame, trade, save). The walking sim cannot host this game. Scores are for that base (rescored 30 Nov 2026 against WHAT_WE_HAVE: the orbit camera, stances and stamina, deep water, the world clock with seasons, character classes, maps, boss summons and waves now work in the sandbox).

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 First and third person | first person; orbit camera works in the block sandbox | 85 | record `"orbit"` |
| 2 Walking and sprinting | stances sprint in the sandbox, stamina; sprinting costs hunger | 85 | satiety drain numbers as data |
| 3 Sneak, swim, lungs | stances crouch with the edge guard; deep water and breath 15 s in the sandbox | 80 | breath 40 s |
| 4 Jumping and falling | `sandbox.cpp` jump 1.25 m, fall damage past 3.5 m | 85 | Tune |
| 5 Sit for fine work | stances crouch lowers the eye | 40 | a sit key for the voxel screens |
| 6 Health 15 + nutrient bonus | character build `health` feeds raise max health | 50 | the bonus from nutrition is new |
| 7 Satiety and five nutrients | hunger 20 pips, one bar | 30 | Replace hunger with 1500 satiety and five counters |
| 8 Hunger modifiers | drain rules for walking and acts | 60 | Add class and cold factors |
| 9 Body temperature | extras_d `temperature` (ambient, gear, zones) | 40 | the clock's weather is not read; sandbox clothing |
| 10 Clothing warmth | `temperature` from pack gear (walking sim pack) | 25 | clothing slots in the sandbox |
| 11 Wetness | swimming `wet` effect | 40 | rain soaking and drying |
| 12 Seasons | world clock `seasons` and `weather` in the sandbox | 60 | crops and animals do not react yet |
| 13 Climate and elevation | biomes by temperature and moisture at generation | 40 | Add a time-varying temperature |
| 14 Food spoilage | none | 5 | Per-item timer, rot item |
| 15 Temporal stability | none | 0 | Hidden per-chunk number, thresholds |
| 16 Restoring stability | none | 0 | Consume an item |
| 17 Temporal storms | waves `start` raids; clock weather `storm` | 45 | the meter drop and spawning anywhere |
| 18 Rifts | waves fixed `points` | 25 | a draining rift marker |
| 19 Death and respawn | bundle at the death spot, wake at bed (`survival.cpp`) | 85 | Same rule; item timer 600 s |
| 20 Sleep | bed, skip night | 80 | Disable during storms |
| 21 Grid crafting | 2x2 and 3x3 grids, 47 recipes | 70 | Data changes for VS recipes (our own set) |
| 22 Knapping | none | 0 | 10x10 voxel carving screen |
| 23 Clay forming and kiln | none | 0 | Voxel editor; timed kiln |
| 24 Casting | smelting only | 15 | Crucible and moulds |
| 25 Anvil smithing | none | 0 | Voxel work item with heat |
| 26 Bloomery and steel | furnace smelts iron ore | 30 | Multi-step iron |
| 27 Tool tiers and mining speed | picks wood..iron, tiers 1-4 (`items.json`) | 65 | Add tiers and multipliers as data |
| 28 Chiseling | none; 1 m blocks only | 5 | Sub-block voxels; heavy |
| 29 Armour with tiers | one suit, 4% per point | 35 | 3 slots, tier maths, random slot |
| 30 Mechanical power | none | 0 | Rotating network |
| 31 Brewing, cooking pot, sewing | none (cooking = furnace) | 15 | Container recipes |
| 32 Mining and ore with prospecting | ores in depth bands, mining time (`sandbox.cpp mine_time`) | 55 | Chunks to nuggets; prospect tool is new |
| 33 Cave-ins | none | 0 | Unsupported rock falls (optional) |
| 34 Gravity and fire | sand and gravel fall; no fire | 55 | Fire is new |
| 35 Farming with N P K | wheat 4 stages, one crop | 25 | Nutrient fields per tile |
| 36 Animal husbandry | taming; extras_a `breeding` (not wired) | 15 | generations and feeding |
| 37 Beekeeping | none | 0 | Skep and honey |
| 38 Classes | character build `classes` (block sandbox too) | 80 | our six classes as data |
| 39 Combat tiers | damage and armour percent | 40 | Tier compare |
| 40 Translocators | realm gateways with key items (`realms.cpp`) | 50 | Pair repair and teleport |
| 41 Trading | villager barter lists | 55 | Gear currency and restock |
| 42 Land claiming | none; single player | 0 | Left out |
| 43 Map | minimap and map screen (either game type) | 75 | coordinates line |
| 44 Saving | `sandbox_world.cpp` | 90 | As is |
| 45 World config tuning | `difficulty`, records, `creatures` switches | 60 | more switches |
| 46 Underground farming rule | light rule exists | 40 | Data |
| 47 Ruins and story locations | village huts only | 15 | Ruin placer |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Rift walker (drifter, 6 tiers) | hostile chase + data attacks; nav paths; `wrapped_shambler` | 65 | tier flee rule and rift spawns are new |
| E2 Spitting scorpion (bowtorn) | `ranged` keep-between, `climb` | 65 | cancel when closer than 14 m |
| E3 Crawling stalker (shiver) | `giant_beetle` climber + hostile | 70 | data; bellhead knockback |
| E4 Clockwork mite (locust, nests, ally) | `climb`, waves `points`; squad allies in the sandbox | 50 | nests and taunts are new |
| E5 Hollow shell (bell, summoner) | boss_phases `summon` adds (sandbox too) | 60 | a hiding, listening summoner |
| E6 Storm variants | waves `endless` health scaling; tier data | 50 | data once storms exist |
| E7 Sky figures | none | 5 | Prop in sky |
| A1 Wolf | `wolf` | 75 | Pack anger and numbers are data |
| A2 Dust hound | `shadow_hound` pack | 70 | Data |
| A3 Moss hulk (bears) | `yeti` model + hostile | 55 | Unprovoked attack rule per kind new |
| A4 Sting swarm | stalker_threat_ai (one unkillable hunter) | 50 | a swarm that gives up after 2 min |
| A5 Dust grubs | none | 5 | New model and data |
| N1 Ridge goat | `goat` + neutral rules | 65 | Herd anger new |
| N2 Boar | `boar`; neutral | 70 | Piglet defence |
| N3 Dune stoat | none | 10 | New model |
| N4 Bandit rat | `rat` model | 30 | Pits trap rule |
| N5 Stilt deer | none | 15 | New model, flee data |
| N6 Reed antelope | none | 15 | New model |
| N7 Chicken, hare, goat, sheep (domestic) | `snow_slider`, `goat`, `woolly`; no breeding | 25 | Breeding system new |
| N8 Stall keepers | `h_farmer`, `h_builder`, `h_healer` villagers | 70 | Restock timer and gear money |
| N9 AI settler | `sandbox_bot` plays alone | 25 | Second bot actor |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Endless chunked voxel world | `voxel.cpp` 16x16x48 chunks | 60 | World height is a limit (VS taller, memory) |
| F2 Realistic climate and landforms | six template biomes | 35 | Latitude and elevation fields |
| F3 Ore fields with depth | ores in depth bands | 60 | Field centre density |
| F4 Ruins, translocators, story | village, realm gates | 20 | New structure placer |
| F5 Progression: stone to steel | tiers 1-4 | 50 | Longer ladder via data |
| F6 Day cycle ~48 min | world clock `day_s` / sandbox `day` | 90 | 2880 s |
| F7 Achievements | per-base achievement kinds | 75 | add kinds |
| F8 Auto-player | `sandbox_bot.cpp` | 35 | Must learn every new mechanic |
| F9 Music and ambience | two loops | 50 | Quieter eerie pieces |

Counts: mechanics 47 rows, AI 21, features 9, total 77. Rows at 80 or more: 9 of 77 (12%): first and third person 85, walking and sprinting 85, sneak swim lungs 80, jump and fall 85, death and respawn 85, sleep 80, classes 80, saving 90, day cycle 90 (was 5 of 77, 6%, before the 30 Nov 2026 rescore). The sandbox is the closest base but VS leans on voxel-crafted tools, temperature, stability and nutrients, all missing.

## 9. To build (everything under 80)

### Code
1. **Temporal stability, rifts and storms** (15-18, E1-E7, F6): per-chunk meter, thresholds, storm event, rift spawn rules, effects (jitter, warp). It is the game's signature and drives monster spawning.
2. **Voxel-crafting screens** (22-26, 28): knapping 10x10, clay forming, anvil smithing, moulds, kiln; item shapes per recipe. Unblocks the whole material ladder.
3. **Temperature, clothing, wetness, seasons** (9-13): meter, calendar, clothing slots, damage rule.
4. **Satiety and nutrition** (6-8, 14): five bars, health bonus, drain rates, spoilage.
5. **Farming with soil nutrients** (35, 46) and **animal husbandry** (36, N7).
6. **Armour tiers and combat tiers** (29, 39) and **summoner/climber/ranged creature data** (E1-E5, A3, A4).
7. **Creature spawning by stability and rifts** (E1, E2, E3, E6) plus **nests** (E4).
8. **Mechanical power** (30) and **prospecting/ore chunks** (32, F3).
9. **Class table** (38), **gate stones** (40), **trader restock** (41, N8).
10. **World size and structures** (F1, F2, F4, 47): taller chunks, ruins.
11. **Sit** (5 at 40), **map coordinates** (43 at 75), **cave-ins** (33), **fire** (34).
12. **Auto-player** learns all of it (F8).

### Model / art
1. **Rift walker tiers and storm variant** (E1, E6): tints, a two-headed part.
2. **Spitting scorpion**, **crawling stalker**, **clockwork mite**, **hollow shell** retints and scales (E2-E5).
3. **Dust hound**, **moss hulk** tints (A2, A3), **sting swarm** retint (A4).
4. **New models**: dune stoat (N3), stilt deer (N5), reed antelope (N6), bird-hare, dust grubs (A5).
5. Clothing set, anvil, kiln, forge, crock, windmill and axle props.
6. Quiet eerie music and storm sounds.

picture wanted: one sketch of the knapping 10x10 grid showing what a finished head looks like, for the voxel screen.

## 10. Not verified

- **30 Nov 2026 deepen pass**: one web search (summaries of the official wiki's Time page, a forum log and a mod page): a 48-minute day at time speed 60 and calendar speed 0.5 (now confirmed, no longer memory), 24 minutes of daylight, length varies with latitude and season. Added: the time line, the unit table (stages as units, unit 1 in a temperate forest and meadow) and unit 1 line, Goal and the unit 1 must-complete list, bracket ids on 31 section 2 names. New (memory) marks: every unit's minutes and size. Rescored 24 section 8 rows (6% -> 12%).
- **Looked up (official wiki and Wikipedia)**: nearly all numbers in sections 2 and 5 (stability thresholds, storm rules, temperature, satiety, seasons, classes, combat, armour, tools, knapping, smithing, clay forming, mining and prospecting, farming, husbandry, rot, mechanical power, world config, translocator, trading, land claiming, creature stats for drifter, bowtorn, shiver, locust, bell, wolf, hyena, bear, sheep, pig, fox, raccoon, gazelle, deer, bees). Wikipedia: release dates, engine rewrite, "Project Glint".
- **Version notes**: pages carry different wiki versions (1.19 to 1.22); the bowtorn page is a draft with a conflicting melee value; the shiver page is marked under construction; bell, bowtorn and shiver numbers may change.
- **Still from memory**: eye height and body size; sneak speed; fall damage numbers; chiseling grid size (16); world height; number of biomes; run length; map UI details; termite behaviour (page 404); drops chance numbers above 100% (read as quantities); saving details; mechanics 3 and 4 details; whether wolves hunt in all biomes.
- **Our project**: read only WHAT_WE_HAVE and `review/minecraft.md`; no code opened.
- **Rule conflict**: "exactly the same behaviour" plus a different look is fine for creatures, but the stability/rift system is the game's trademark; kept the mechanics and renamed the meter and monsters for the owner to decide.
- Text on pages addressing me: none seen.
