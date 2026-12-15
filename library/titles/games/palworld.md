# Breakdown: Palworld (2024 early access; the full 1.0 release of July 2026; single player only, no online, no guilds, no player-versus-player)

Facts came from Wikipedia (release, counts, structure) and the `palworld.wiki.gg` wiki (work types, capture spheres, bases, raids, breeding, towers, hunger, elements, dungeons, mounts, alpha pals, temperature, technology points). Several wiki pages were outdated for 1.0 and say so; where numbers conflict between versions the 1.0 value is given and flagged. Our side comes from `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

A third-person open-world survival game in which you shoot, build and craft like a survival game, but your helpers and your weapons are tamed creatures. You throw a ball at a weakened wild creature to catch it. Each caught creature has an element, a "partner skill" (ride it, glide with it, use it as a gun, carry more, drop items on a ranch), a set of fighting moves, and a rating from 1 to 10 in several kinds of base work (lumbering, mining, planting, crafting, power, cooking, cooling, medicine, hauling and so on). You build a base, assign creatures to its stations, and they work, eat, sleep, get tired and ill without you. Breeding makes new creatures from two parents. Bosses guard towers, and some raids attack the base. What cannot be removed: catching with a thrown ball after weakening, per-creature work ratings that decide what it can do at a base, creatures as party fighters and mounts, a base that runs on its own workers, a hunger-and-craft survival loop, and a large roster that is grouped by role.

## 2. Mechanics

Numbers are as looked up (1.0 values where known); "(memory)" marks unconfirmed ones.

### Camera, movement and travel
- **M1 Third-person shoulder camera**: over-the-shoulder follow camera with aim zoom; free mouse look (memory for zoom values).
- **M2 Run, sprint, jump, crouch, slide, climb**: walking speed 350, sprint 500 base units; stamina drains while sprinting and climbing (stamina is a shared bar).
- **M3 Gliding**: a glider item, usable from heights; stamina-free until it ends; cannot throw balls while gliding; glider partner skills (7 species) improve it.
- **M4 Mounts**: about 99 mountable species (about 60 ground, about 10 swimming, about 22 flying, 7 glider helpers); a saddle crafted at a gear bench is needed (saddle levels 6 to 79); the mount's stamina is 100 usually, up to 400 on a few; the fastest runs at 1700 and sprints at 3300; ground mounts lose stamina in water and then drown; flying ones ascend while the jump key is held and lose stamina doing so.
- **M5 Fast travel**: statue points unlocked in the world; every unlock gives 1 technology point (75 in all).
- **M6 Swimming and drowning**: swim with stamina; drowning damage when empty.

### Combat
- **M7 Gun and melee combat (shooting)**: firearms are central (pistols, rifles, shotguns, launchers) plus bows, spears and clubs (memory for the classes); ammunition crafted; weapons need technology unlocks.
- **M8 Throw a Pal out (summons)**: a party of up to 5 Pals (memory); throw one onto the field to fight on its own; recall with a key; each fights with 3 equipped moves.
- **M9 Active skills (special abilities)**: each Pal equips 3 moves from those it learned; learned by level, by skill fruit (permanent) or by breeding; each move has a cooldown (2 s quick, 4 s heavy), a cast time (about 3 s, some up to 7) and an element (memory for the power numbers).
- **M10 Nine elements (damage types)**: Dark, Dragon, Electric, Fire, Grass, Ground, Ice, Neutral, Water. Strong/weak pairs from the wiki: Dark over Neutral; Dragon over Dark; Electric over Water; Fire over Grass and Ice; Grass over Ground; Ground over Electric; Ice over Dragon; Water over Fire; Neutral has no strength. (The wiki table lists weak-to the other way round; one entry looks inconsistent: Dark-weak-to-Dragon, Dragon-weak-to-Ice.)
- **M11 Status effects**: burn, wet, freeze, shock, poison, dark and sleep (memory).
- **M12 Pals faint, not die (downed)**: a downed Pal is carried back to the box and recovers; the player at 0 health drops an item bundle where they fell and respawns at a bed; items recovered on return.
- **M13 Alpha Pals and weak spots (elite variants)**: alphas have much more HP (incoming damage scaled by 0.2 to 0.4), give 10 times the XP, drop more items, have a lower capture multiplier (0.7 or 0.77); respawn once per game day (overworld) or in 1 hour (sealed realms); all overworld legendary Pals are alphas; hatched eggs have a 5% chance of alpha.
- **M14 Tower boss fights**: 8 towers with 2 named bosses each (16 in all); normal-mode levels 10, 20, 30, 40, 50, 55, 60, 68 (hard mode 72 to 80); up to 4 players; 5 minutes to win (10 before 1.0); time out kills you; some arenas have hazards (electric grids, poison craters); bosses cannot be caught; first win grants 5 ancient technology points each (35 total).
- **M15 Dungeons (room graph)**: pre-made layouts of connected rooms; 13 tiers from level 13 to 65; guaranteed alpha at the end; at least two chests at the exit; dungeons despawn and move after about 200 minutes; no time limit.
- **M16 Raids on your base (base defence)**: a Negotiator arrives and starts a 5-minute timer; pay or lose and waves attack; Grade 2-5 up to 18-99; 1 to 5 waves (unverified); raiders from named factions and animal herds; walls and turrets defend; rewards after: manuals, bait, coins; raids can be turned off in the world options.

### Capture
- **M17 Capture throw (monster collecting)**: weaken a Pal, throw a sphere; capture chance rises with sphere power, falls with Pal level and a lower HP bar helps (memory; the wiki's page for HP and status did not load); extra chance from behind; sphere throwing costs no stamina.
- **M18 Ten sphere tiers (new mechanic)**: capture power 7, 14, 20, 27, 33, 38, 44, 50, 58, 64 (unlock levels 2, 14, 20, 27, 35, 44, 51, 58, 67, 74; recommended Pal level windows 1-13 up to 74-80).
- **M19 Capture bonus levels**: five capture bonuses raise chance; collectables (effigies) give them.
- **M20 Humans capturable (new mechanic)**: spheres work on human enemies, who become weak workers (inhumane, per the wiki).

### Base and workers
- **M21 Palbox base (base building)**: one base centre; a cylinder of about 9 foundation tiles (about 35 m) holds structures; walls, floors, roofs, stations, storage; structures inside are protected from decay and from non-guild theft; destroying the box destroys the base.
- **M22 Base level and count (new mechanic)**: max bases 1 (player level 1-7), 2 (8-14), 3 (15-24), 4 (25 and up); max base level 35 in 1.0; working Pal slots rise with base level to 30; (the 1.0 slot cap from memory).
- **M23 Work types (new mechanic)**: 12 kinds (kindling, watering, planting, generating electricity, handiwork, gathering, lumbering, mining, medicine production, cooling, transporting, farming). Ratings run 1-8 naturally and 10 at most in 1.0.
- **M24 Workload and speed (new mechanic)**: each task has a workload; higher ratings finish sooner.
- **M25 Auto work (new mechanic)**: Pals go to stations that need their skill; the player can also carry a Pal and put it at a station to assign it.
- **M26 Sanity (SAN)**: drains with work; at low level a Pal rests at a hot spring or bed; very low and it slacks, then gets ill.
- **M27 Hunger**: Pals and player have a satiety bar (100 for the player, 100 to about 620 for Pals); hungry at 30% (attack and defence -20%); starving at 0 (-50% and HP drain to 1); a Pal at 50% pauses to eat from a feed box.
- **M28 Illness and injury (status effects)**: sick, sprain, overfull, ulcer, fracture, weakened, depressed, troublemaker; each slows work; medicine ranks 1 to 4; a clinic prevents illness.
- **M29 Breeding farm**: unlock at level 19 (ancient point 2); a male and a female are assigned; cake in a chest starts breeding; max 20 eggs; child's species is the closest to the parents' averaged hidden rank; unusual pairs make special species; most species 1:1 gender with exceptions (90% male, 20% male, 10% male).
- **M30 Eggs and hatching (breeding)**: incubate in an incubator; passive skills inherited (memory).
- **M31 Ranch drops (farm animals)**: ranch Pals produce items (eggs, milk, wool and so on) on their own.
- **M32 Pal inventory and storage**: a box holds all caught Pals; a party holds a few.

### Resources, survival and progress
- **M33 Survival loop (hunger)**: hunger, cooking, gathering wood, stone, ore; night cold; hot or cold biome damage to a temperature gauge; undershirts, armour and some mounts give resistance (levels 1-3); fire Pals raise heat by one level, ice Pals raise cold by one.
- **M34 Crafting stations and recipes**: workbenches from basic to forge to assembly lines; hundreds of recipes (memory for the number).
- **M35 Technology tree (tech tree)**: 6 technology points per player level gained (384 total), 1 per fast-travel unlock (75 total), plus ancient points from alphas (72) and tower bosses (35); tiers up to at least 39; unlock by level; some need a boss win.
- **M36 Player level and stats**: level up gives points to spend on health, stamina, weight and so on; (memory for the list and cap).
- **M37 Pal levelling and condensing (experience and levels)**: Pal XP from fights, bred or condensed duplicates raise a rank for stat bonus (memory).
- **M38 Passive skills (new mechanic)**: random traits on each Pal (swift, lucky, glutton) that change speed, work or damage; "lucky" pals glow and have higher attack and work speed.
- **M39 Day and night, weather**: a day cycle; some Pals wake or sleep by hour; weather events (memory).
- **M40 Saving and modes (save slots)**: single player or co-op up to 32 (online left out here); autosave; world settings that change rates and turn raids on or off.

## 3. Themes and features

- **Pastel archipelago**: grass plains, forests, deserts, snow mountains, volcano, a swamp, a sea (memory for the biome list).
- **Creatures with a job**: the base is a workshop where tamed creatures are staff.
- **Factions**: several human gangs and cults hold towers and attack the base (names go in section 7).
- **Humour**: absurd weapons, creatures as food, a black-market trader.
- **Survival craft**: tools and bases from raw materials.
- **Open exploration**: an open world with towers, dungeons, hidden chests and raid events.

## 4. Level layout and count

- **Layout**: one big open map (several islands in 1.0) with biome zones and level-banded regions. Roughly 8 towers, many dungeons that appear and move (13 tiers), alpha spots (87 listed, outdated for 1.0), fast-travel statues (75), merchants and a black market.
- **Progression**: gated by level and by technology; later regions are far from the start and have hazards (heat, cold).
- **Order**: the first tower is level 10, the last 68; hard mode afterwards.
- **Run length**: tens of hours; Wikipedia says 287 Pal species (1.0).
- **Dungeons**: pre-made room layouts with loot chests and a guaranteed alpha at the end.
- **Base area**: about 35 m radius per base.

**Units in play order** (the original's own units; sources in section 10). One open map; the rows are its level-banded regions in the order of the towers (tower levels from the wiki; region kinds and minutes from memory):

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Start: grass plains and woods round the first plateau, with the first tower | levels 1-10 (memory) | 2-4 hours (memory) | capture, the first base and workers, guns and crafting, the level-10 tower boss |
| 2 | Lowland forests and coast with the second tower | levels 10-20 | 3-5 hours (memory) | mounts, gliders, the first dungeons and alphas, raids begin |
| 3 | Snow mountains with the third tower | levels 20-30 (memory) | 3-5 hours (memory) | cold, ice creatures, cold resistance gear |
| 4 | Desert with the fourth tower | levels 30-40 (memory) | 3-5 hours (memory) | heat, breeding at scale |
| 5 | Volcano region with the fifth tower | levels 40-50 (memory) | 3-5 hours (memory) | heat, metal tiers, flying mounts |
| 6 | The later islands with the last three towers | levels 50-68 | 10+ hours (memory) | legendary alphas, the top spheres, the last tower bosses |
| 7 | Hard mode towers | levels 72-80 | hours (memory) | tougher rematches |

**Unit 1 for our build**: unit 1, the start: grass plains and woods round one plateau, about 400 x 400 m, with one base spot, 6-8 docile and neutral creature kinds and one small tower, about 60 minutes.

## 5. Everything with AI

All creatures keep the original's behaviour and work ratings; each becomes a different thing. We group the 287-species roster by behaviour and work pattern into 24 patterns (P1-P24); a species' individual stat table is data.

### Creature patterns (wild and party)

| # | In the original (grouped) | Behaviour mechanics | Our replacement |
|---|---|---|---|
| P1 | Docile small grazers (flee when hit; early sphere targets) | Wander; flee when hurt; low HP; no attack; rating 1 in one or two work types (transporting, gathering). | `goat`, `woolly` (reuse), `bird` |
| P2 | Neutral small fighters (fight back when hit) | Wander; angered by being hit; level 1-10 skills; weak melee or small shot. | `rat`, `fish`, `slime` |
| P3 | Aggressive predators | Spot the player from a distance, chase and bite; medium health. | `wolf`, `boar`, `shadow_hound` |
| P4 | Herd animals | Move as a herd of 3-6; flee together or defend together; some flee from fire. | `goat` herd |
| P5 | Nocturnal ambushers | Active at night; rest by day. | `bat`, `wraith` |
| P6 | Flying scouts | Hover and swoop; harder to hit. | `bat`, `wasp_swarm` |
| P7 | Ground-mount runners | Ridable; faster than the player on flat ground; lose stamina in water. | `wolf`, `boar` |
| P8 | Swimmer-mounts | Ridable in water without stamina loss. | `fish`, `sewer_gator` |
| P9 | Flier-mounts | Ridable in air; stamina used; descend on dismount. | `gargoyle`, `jellyfish` |
| P10 | Glider helpers | Boost the player's glider rather than being ridden. | `bird`, `tiny_ufo` |
| P11 | Fire workers (kindling) | Work: kindling 2-8; element fire; raise nearby heat; carry coals. | `fire_sprite` |
| P12 | Water workers (watering) | Water element; water crops. | `jellyfish` |
| P13 | Plant workers (planting, gathering) | Grass element; seed and harvest. | `mushroom_walker`, `cactus_creature` |
| P14 | Electric workers (power) | Electric element; run generators. | `hover_mine`, `security_drone` |
| P15 | Handiwork crafters | Craft, build and repair; usually humanoid. | `goblin`, `imp` |
| P16 | Heavy miners and lumberers | Mining 3-8 or lumbering 3-8; large strong bodies. | `stone_golem`, `armoured_ogre` |
| P17 | Medicine and cooling workers | Brew medicine; cool food; ice element helps. | `ice_elemental`, `yeti` |
| P18 | Carriers | Transporting 3+ and big carry weight. | `giant_beetle`, `snow_slider` |
| P19 | Ranch producers | Farming: drop items on a timer; docile. | `woolly`, `bird` |
| P20 | Gun-partner Pals | Partner skill: you fire a launcher, rifle or shotgun attached to the Pal. | `turret`, `mech_walker` |
| P21 | Buff partners | Boost the player's carry weight, attack or speed. | `ghost`, `spore_puff` |
| P22 | Alpha bosses (87 overworld alphas) | Large, tanky (0.2 to 0.4 damage taken), one per spot, respawn per day or hour, 10 times XP, lower capture multiplier. | `armoured_ogre`, `sand_worm`, `wyrm` |
| P23 | Legendary Pals (all alphas) | Fixed boss spots; unique drops. | `dragon_red`-type new models |
| P24 | Raid animal herds | Whole herd attacks the base; Tocotoco-style explosive runners (explode on contact). | `boomer` pattern via new `bomb_runner` model |

### Human opponents and non-Pal characters

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| H1 | Tower bosses (8 pairs, 16 bosses) | Fight with a Pal partner; levels 10 to 68; hazards in arena; 5-minute limit; cannot be caught. | `knight_enemy`, `h_mage`, `wolf` partners |
| H2 | Faction grunts (several gangs) | Patrol camps; spot, shoot and call help; melee and guns; carry spheres, keys, ammo. | `h_soldier`, `h_agent`, `h_marine` |
| H3 | Raid negotiator | Arrives, offers to end the raid for a payment within 5 minutes. | `h_explorer` retinted |
| H4 | Raid factions (11 listed) | Waves with gunners and Pal packs; retreat after losing 50-75%. | `h_agent`, `h_hunter` |
| H5 | Merchants and the black market | Sell and buy items and Pals; fixed stock. | `h_adventurer` |
| H6 | Dungeon alphas | End-of-dungeon boss with a chest room. | `spider_queen`, `stone_golem` |
| H7 | Defenders at the base | Pals guard with their moves and are not directed (autonomous). | party creatures |
| H8 | The player's mounted partner | Does not attack by itself while ridden; skills on keys. | none |

Co-op players and online-only creatures are left out (single player). In single player no AI stand-ins are needed.

## 6. Goals and achievements

- **Goal**: catch creatures, build a working base and beat the tower bosses.
- **Win**: none required; the game has an end-game of towers, dungeons and a final area after tower bosses; the owner can choose "defeat all tower bosses".
- **Lose**: player death drops items and respawns; Pals faint; the base can be destroyed with the box.

**Unit 1 must-complete** (each one a check can tell is done):
- Catch 5 creatures.
- Place the base stone and build one workbench.
- Put one caught creature to work at a station.
- Craft one gun or bow and its ammunition.
- Beat the first tower's boss pair.
- **Achievement kinds**:
  1. Catch a first creature.
  2. Catch a creature of each element.
  3. Fill the box with 100 creatures.
  4. Build a base.
  5. Put a creature to work.
  6. Build a base with all 12 work types covered.
  7. Hatch a first egg.
  8. Breed a special combination.
  9. Defeat a tower boss.
  10. Defeat all tower bosses.
  11. Beat an alpha.
  12. Beat a dungeon.
  13. Survive a raid.
  14. Ride each kind of mount.
  15. Glide across a gap.
  16. Reach each technology tier.
  17. Cure a sick creature.
  18. Catch a lucky creature.
  19. Reach the highest sphere tier.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Palworld, Pal, Palbox, Pal Sphere and every sphere tier name | "Companion", "Haven stone", our own ball names |
| All 287 creature names and designs (Lamball, Foxparks, Pengullet, Anubis, Jetragon and so on) | Section 5 models and new names |
| Tower boss names, factions, gangs (Rayne Syndicate, Free Pal Alliance, Brothers of the Eternal Pyre, PIDF, PAL Genetic Research Unit, Moonflower, Azure Covenant, Anti Pal Tamer Alliance) | Our own factions |
| Seven Bringers, Fan Girls and other raid names | Our own |
| Map, island and biome names and layouts | Our own map as rules and counts |
| The tech tree list, recipe list, weapon list | Our own lists with new names |
| Condensing and passive skill names, partner skill names | Our own |
| Egg and breeding hidden rank table and special parent pairs | Our own table |
| Currency and item names (Dog Coins, Ancient Civilization Parts) | Our own |
| Music, UI, sounds | Our own |
| Crossover Terraria dungeon | Not used |

Not-allowed list for a builder: all creature names, designs and stat tables, all faction and boss names, the sphere names, the map layout, the tech and recipe lists, the breeding table, the item names, the music.

## 8. Match against what we already have

**Read first (rescored 30 Nov 2026):** the block sandbox is still the base: it now also has the orbit camera, stances, swimming, guns, status effects, waves, boss phases and squad allies. Mounts, gliders, creature capture panels and quests live in the walking sim only, so they stay at 50 or less. The old note follows. The only base with combat, survival, taming and spawning is the block sandbox, and it is first person only. The walking sim has third person but no enemies. Palworld needs third-person combat with a shooting weapon, creature capture, workers at a base and open-world travel, none of which runs in either base. Taming exists (feed N times, then the pet follows and fights) but no capture throw. The sandbox has hunger, health, armour, crafting, furnaces, inventory, a bow, one village, day and night, spawning pools and saving. It has no mounts, gliders, vehicles, workers, raids, breeding, element table or technology tree.

### Mechanics

| Item | Closest we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Third-person shoulder camera | orbit camera (block sandbox too); over-the-shoulder aim with a drawn bow or gun | 80 | Use as is |
| M2 Run, sprint, jump, crouch, climb | stances in the sandbox: sprint, crouch, slide, mantle, climbing with stamina | 85 | Use as is |
| M3 Gliding | flight mover `glider` (walking sim ride) | 30 | Glider item in the sandbox |
| M4 Mounts | `mounts` (vehicles kind `mount`, walking sim only) | 30 | Ride mode in the sandbox |
| M5 Fast travel | `fast-travel` points (extras_f) | 45 | Statues as points |
| M6 Swimming and drowning | swimming base in the sandbox (breath, drowning damage) | 80 | Use as is |
| M7 Gun and melee combat | guns base in the block sandbox; sandbox melee | 70 | Third-person aim with guns |
| M8 Throw a Pal out | squad allies; `summons` | 45 | Throw out and recall |
| M9 Active skills | data attacks; character build abilities | 45 | Three equipped moves per creature |
| M10 Nine elements | `damage-types-resist` (extras_a, logic only) | 20 | Nine-element table |
| M11 Status effects | status effects in the sandbox (burn, slow, stun, poison) | 75 | Add wet, freeze, shock as data |
| M12 Faint and death bundle | Death bundle | 70 | Use, add Pal faint |
| M13 Alphas | boss phases from any kind; `elite-variants` (logic only) | 55 | Alpha as a scaled kind |
| M14 Tower boss fights | boss phases (one circle arena) | 55 | Timer and hazards |
| M15 Dungeons | generated floors and runs (walking sim) | 30 | Room sets in the sandbox |
| M16 Raids | enemy waves and director (sandbox) | 50 | Negotiator and raid waves |
| M17 Capture throw | creatures caught and kept (party panel, no models); taming | 25 | Throw and capture chance |
| M18 Ten sphere tiers | None | 10 | Data |
| M19 Capture bonuses | XP levels | 10 | New |
| M20 Human capture | None | 0 | New |
| M21 Palbox base | bed home point; snap pieces (walking sim) | 20 | Base cylinder |
| M22 Base level and count | None | 0 | New |
| M23 Work types | None | 0 | New |
| M24 Workload and speed | Furnace smelts at a rate | 15 | New |
| M25 Auto work | Bot loop is not for NPCs | 5 | New AI |
| M26 Sanity | Hunger bar | 25 | New bar |
| M27 Hunger | Hunger 20 points, food | 70 | Tune, per Pal |
| M28 Illness | status effects | 35 | Work illnesses |
| M29 Breeding farm | `breeding-family` (extras_a, logic only) | 15 | Farm with two parents |
| M30 Eggs | `breeding-family` | 10 | Incubator |
| M31 Ranch drops | `farm-animals` (walking sim) | 35 | Ranch drops in the sandbox |
| M32 Pal inventory | creature party `box` 30 (walking sim) | 30 | Box screen |
| M33 Survival loop | Sandbox survival | 70 | No temperature gauge, add |
| M34 Crafting | `crafting.cpp`, 47 recipes | 70 | More recipes |
| M35 Technology tree | `tech-tree` (strategy base); `upgrades` | 30 | Points-bought recipe tiers |
| M36 Player stats | character build stats (sandbox) | 70 | Data |
| M37 Pal levelling | character build (player only) | 15 | Creature levels |
| M38 Passive skills | None | 5 | Data |
| M39 Day and night, weather | sandbox day; world clock weather (looks only) | 60 | Weather events |
| M40 Saving | Sandbox save | 65 | Extend with Pals |

### AI things (behaviour patterns)

| Item | Closest we have | Score | How we would use or adapt it |
|---|---|---|---|
| P1 Docile grazers | `passive` goat | 90 | Data |
| P2 Neutral fighters | `neutral` | 85 | Data |
| P3 Aggressive predators | `hostile`, wolf | 80 | Data |
| P4 Herds | packs (`nav`) | 50 | Herd flee and defend |
| P5 Nocturnal | Night spawn pool | 70 | Data |
| P6 Flying scouts | Dragon only flyer | 15 | New |
| P7 Ground mounts | `mounts` (walking sim) | 30 | Ground mounts |
| P8 Swimmer mounts | swimming base; mounts | 15 | Swimmer mounts |
| P9 Flier mounts | flight mover (walking sim) | 20 | Flier mounts |
| P10 Glider helpers | None | 0 | New |
| P11-P17 Workers by element | None | 5 | New |
| P18 Carriers | None | 5 | New |
| P19 Ranch producers | `farm-animals` | 40 | Timer drops |
| P20 Gun partners | Bolts | 25 | New |
| P21 Buff partners | effects as data | 20 | Buffs to the player |
| P22 Alpha bosses | boss phases | 60 | Data |
| P23 Legendary | boss phases | 45 | Fixed spots |
| P24 Raid herds | enemy waves; area attack | 55 | Herd raid with runners that blow up |
| H1 Tower bosses | boss phases | 55 | Boss with a partner |
| H2 Faction grunts | shooter bot brain on sandbox creatures; stealth guard patrols | 60 | Faction camps |
| H3 Negotiator | conversations (walking sim only) | 25 | Payment offer |
| H4 Raid factions | enemy waves | 50 | Waves that retreat |
| H5 Merchants | Villager trades | 55 | Add currency |
| H6 Dungeon alphas | boss phases | 50 | Dungeon end boss |
| H7 Base defenders | squad allies; pets fight near you | 55 | Defend the base |
| H8 Mount control | `mounts` | 25 | Mount skills on keys |

### Features and layout

| Item | Closest we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Open world | Voxel world, endless smooth world | 45 | Merge the two |
| F2 Biomes | 6 sandbox biomes | 50 | More |
| F3 Towers | Fixed level | 20 | New |
| F4 Dungeons | generated floors and runs (walking sim) | 25 | Dungeon rooms |
| F5 Bases | None | 5 | New |
| F6 Quest and tech progress | quests base (walking sim) | 30 | Tech progress |
| F7 Menus and pause | Exist | 80 | Use |
| F8 PS1 look | Renderer | 80 | Use |
| F9 Auto-player | Sandbox bot | 45 | Extend to Pals |
| F10 Unit 1: grass plains and woods round one plateau | voxel world meadow and broadleaf biomes; sandbox survival | 55 | One start region with one tower |

**Counts**: mechanics 40, AI things 32, features and layout 10, total 82 rows. At 80 or more: 8 of 82 (10%): M1, M2, M6, P1, P2, P3, F7, F8.

## 9. To build (everything under 80)

### Code
1. **Third-person combat in the sandbox with guns** (lifts M1, M2, M7, M8, H2).
2. **Capture and party system** (throw, capture rate, party of 5, box; lifts M17-M20, M32, P22).
3. **Workers at a base** (work types, auto-work, sanity, hunger, illness; lifts M21-M28, P11-P19).
4. **Mounts and gliding** (lifts M3, M4, P7-P10, M6).
5. **Elements and status effects** (lifts M10, M11).
6. **Breeding and eggs** (lifts M29, M30).
7. **Tech tree and stats** (lifts M35, M36, M37, M38).
8. **Raids, towers and dungeons** (lifts M14-M16, H1-H4, H6).

### Model / art
- Roughly 24 behaviour-pattern models from the finished list; new ones: `bomb_runner`, humans for factions.
- picture wanted: a base layout sketch with stations.
- picture wanted: ten sphere designs.

## 10. Not verified

- **Looked up**: Wikipedia (release dates, 287 species, 32 players, towers as boss fights); `palworld.wiki.gg` pages for work suitability, partner skills, base, breeding, pal spheres, base raids, hunger, alpha pals, towers, active skills, elements, technology, temperature, dungeons, mounts. Several pages are marked outdated for 1.0 (alpha list, mounts); the raid wave count says "needs verification".
- **Still from memory**: weapon classes, status effects list, party size 5, the capture formula (HP and status factors), player stat list and cap, condensing, passive skills, biome list, weather, recipe count, slot cap, glider and shoulder camera details.
- **Read in our project**: only `WHAT_WE_HAVE.md`.
- **For the owner to decide**: the work-rating base, the throw-a-ball capture and the 'Pal as gun' idea are the original's trademark mechanics; kept, redesigned in names and looks. Wiki says Dark is weak to Dragon but Dragon is strong over Dark; the table looks inverted for one pair; check before use.
- **Deepen pass 30 Nov 2026**: no new lookups (the tower levels 10-68 and hard-mode 72-80 are from the wiki towers page above). New "(memory)" facts: the region kind and level band of each tower, every time in the units table, our unit 1 size. Added the units table, unit 1 line, Goal line, must-complete list, bracket words on section 2 names (8 marked new mechanic), row F10. Corrected section 5: streamer presets used for humans swapped for people bodies (TEMPLATE rule). Rescored 49 stale section 8 rows (orbit camera, stances, swimming, guns, status effects, waves, boss phases, squad allies, mounts, glider, fast travel, farm animals, character build, packs, conversations): 6% -> 10% at 80+.
