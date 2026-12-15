# Breakdown: Terraria (2011, single player, current 1.4.x desktop version)

Facts looked up on the community wiki (terraria.wiki.gg) page by page, see section 10; every line is in our own words.
Our side comes from `library/titles/WHAT_WE_HAVE.md`. Numbers are Classic (normal) mode unless stated.

## 1. Core idea

A side-view 2D world made of tiles that you dig, build in and fight through. You start with a copper tool set and 100
health, gather materials, craft better gear at stations, house helper characters who sell things, and take on a ladder of
bosses whose defeats open new areas, enemies and gear. Time runs in a day-night cycle (24 real minutes); the night, events
and the bosses' summons set the danger. Remove free digging and building in a 2D tile world, the gear ladder gated by
bosses, or the layered world from sky to underworld, and it stops being this game.

## 2. Mechanics

| # | Mechanic | How it works |
|---|---|---|
| 1 | Side view | Fixed 2D side camera following the player; the world is a grid of tiles with a back-wall layer behind. |
| 2 | Run, jump | Horizontal run with acceleration, variable jump height (hold), auto-step up single tiles, falls with gravity; fall damage above a safe distance (memory). |
| 3 | Mining | Pickaxe breaks tiles by hammer power thresholds; tool speed sets time; ore needs a minimum pick power; liquids block; tiles drop themselves. |
| 4 | Placing | Place blocks, platforms and background walls; furniture and torches need support; tile range about 4-5 tiles (memory). |
| 5 | Inventory | 10 hotbar + 40 main slots, 4 coin and 4 ammo slots, stacks up to 9999; 3 armour slots, 5 accessories (6 Expert, 7 Master), 5 misc. slots; chests, piggy bank, safe. |
| 6 | Crafting | By station nearby (workbench, furnace, anvil, and later stations); recipes listed to the player when materials are held; hundreds of recipes. |
| 7 | Health | Start 100 (five hearts); +20 per life crystal up to 400; life fruit adds 5 each up to 500; regenerates after a pause, faster when still. |
| 8 | Mana | Start 20; +20 per mana crystal (9 of them: 200); cap 400; regen faster standing still and when high. |
| 9 | Weapon classes | Melee swings, ranged with ammo, magic with mana, summoner minions and sentries; modifiers (prefixes) change stats. |
| 10 | Defense | Armour and accessories reduce damage; classic effect is half the defense value, Expert 3/4, Master all. |
| 11 | Hit rules | Hit gives a brief invulnerability, knockback by weapon and knockback resistance of the foe; some foes immune. |
| 12 | Day and night | 24 real minutes a day (about 15 day, 9 night; one in-game hour a minute); day starts 4:30, night 19:30; a bed speeds time x5. |
| 13 | Spawn rules | Enemies spawn by biome, layer, time, event, light and nearby houses (town reduces spawns); counts capped by a spawn rate. |
| 14 | Biome detection | Counts of tiles near the player: snow and desert 1500, corruption and crimson 300, jungle 140, dungeon 250, hallow 125, mushroom 100, ocean 1001 water; town: 3 or more NPCs near. |
| 15 | Liquids | Water, lava (burns), honey (heals, slow), shimmer; flow and settle; swimming in water. |
| 16 | Light | Torches and lamps; darkness limits sight; enemies spawn in dark. |
| 17 | Events | Blood moon, goblin army, slime rain, pirates, Martians, moon events, old-one waves, pumpkin and frost moons: each with its own enemy group, trigger and end (section 5). |
| 18 | Town NPCs | 26 helpers who arrive when a condition is met and need their own house; they sell and defend; arrival list in section 5. |
| 19 | Boss summons | Items, events, or locations; most bosses are night-only; some enrage by day (skull and mechanical bosses, empress). |
| 20 | Hardmode switch | The first late boss changes the world: new ores, a spreading hallowed zone and evil zone, stronger enemies. |
| 21 | World size and layers | Small 4200 x 1200, medium 6400 x 1800, large 8400 x 2400 tiles; layers: space, surface, underground, cavern, underworld. |
| 22 | Difficulty modes | World: Journey (easier), Classic, Expert (enemy health and contact damage x2), Master (x3), Legendary. Character: Classic (drops coins), Mediumcore (drops everything), Hardcore (permanent death). |
| 23 | Death and respawn | Respawn after 10 s (15 s Expert and above); 2 x 2 tombstone; coin loss by mode (50%, 75%, 100%). |
| 24 | Mobility gear | Grappling hooks, wings, mounts, minecarts, boots; open up vertical exploration. |
| 25 | Fishing and quests | Rod catches by biome and time; a quest-giver NPC asks for a fish a day. |
| 26 | Wiring and traps | Wire, switches, pressure plates, dart and spear traps, teleporters; also world-made traps. |
| 27 | Buffs and potions | Timed buffs (regen, ironskin...), debuffs (On fire, poisoned, cursed, slow, frozen); duration x2 in Expert. |
| 28 | Armour sets | Three-piece sets with a set bonus; accessories stack effects. |
| 29 | Saving | Characters and worlds saved as separate files; autosave on exit; world files by size. |
| 30 | Bestiary | A creature list filled by kills and sightings, unlocks a town NPC at 10%. |

## 3. Themes and features

- Cheerful pixel fantasy sandbox with a dark undertone: corruption/crimson, dungeon, hell.
- Biome variety on one map: forest, snow, desert, jungle, ocean, glowing mushrooms, corruption, crimson, hallow, space,
  mini-biomes (granite, marble, spider nest, hive, meteor, graveyard, aether).
- Progression through boss tiers; hundreds of items; a very large enemy roster.
- Humour and references in item and NPC names (do not copy).
- Modes: world difficulty, character difficulty, seeds, Journey sandbox with duplication.
- Seasonal events (a pumpkin and a frost moon).

## 4. Level layout and count

- One huge world per save, not levels: a wide band of tiles with 5 layers. Sizes above; accessible area is the map minus
  40 tiles of border each side.
- Surface: biomes side by side across the width (forest at spawn, snow, desert and jungle on opposite wings, ocean at both
  edges), a corruption or crimson zone chosen at world creation, a floating island group in the sky.
- Underground: caves, tunnels, mini-biomes, a dungeon beside the spawn side (placed at one of the world edges, with
  3 branches), an underground jungle with a temple deep inside, an underworld sea of lava across the bottom.
- Gate order (bosses and their unlocks): slime king, eye boss, the evil-zone worm or brain, bee queen, ice stag, skull
  lord, flesh wall (Hardmode); then the three mechanical bosses (any order), plant boss, stone golem, fish duke, light empress,
  lunar cultist, moon boss. Dungeon is blocked by the skull lord's curse for entry below; the jungle temple needs a
  jungle key after the three mechanical bosses.
- Run length: first playthrough 30-60 hours; an experienced 12-15 hour speedrun-style clear.
- Pacing: first night survive zombies, dig down, tools by ore tier: copper, iron, silver, tungsten, gold, platinum,
  demonite/crimtane, meteorite, hellstone; Hardmode ore tiers: cobalt, mythril, adamantite and their pairs, hallowed.

## 5. Everything with AI

All AI patterns below come from the wiki's AI table; the replacement is a new thing with the same mechanics. Health
classes (Classic): light = under 60, medium = 60-300, heavy = 300+, boss = 1,250-145,000.

### Regular enemies by pattern

| # | In the original (examples) | Behaviour mechanics | Our replacement |
|---|---|---|---|
| P1 | Walking fighters: zombie, skeleton, goblin warrior (health 45, damage 14, defense 6 for a zombie; 198/50/12 in Hardmode) | Walks toward the player on the ground, jumps single gaps, lines up vertically first, backs off and retries when blocked; zombies spawn on the surface at night and push on closed doors; knockback resist 50%. | **Dusk Walker**: use existing `zombie` mechanics, new model **Mulch Troll** (`stone_golem`-small variant: new model, lumpy moss bundle). |
| P2 | Slimes (blue slime 25/7/2) | Hops in one direction, slides on slopes, floats in water; passive unless hit, at night or underground; spawns underground any time, surface by day in forest. | **Bog Slime** [`slime`]: reuse existing records. |
| P3 | Bouncing eye flyers (demon eye 60/18/2) | Flies toward the player with a slow turn rate and bounces up off blocks; cannot enter water; nights on the surface, 20% knockback resist. | **Wisp Orb** [`floating_eye`]: floating veined ball with a tail; reused body. |
| P4 | Flying chasers (bee, corruptor, eater of souls 40/22/8) | Flies facing the player, follows; eaters circle at range then dive; spawn from the evil zone and chasms. | **Cinder Mote** [`fire_sprite`]. |
| P5 | Bats (cave bat 16/13/2, giant bat, vampire, harpy) | Flies toward the player in erratic bursts; cavern only; no water; small hitbox. | **Mouse Bat** [`bat`]: reuse. |
| P6 | Burrowing worms (giant worm, devourer, digger) | Passes through blocks, burrows and follows, bursts out; segments each have a health pool; despawns if off screen 12.5 s (worm boss rule). | **Dust Wyrm** [`sand_worm`]: segmented, pale. |
| P7 | Passive critters and town animals (bunny, squirrel, duck, snail, butterfly, firefly, fish) | Wander semi-randomly, jump holes, flee when hit; butterflies and fireflies drift; fish stay in water. | **Burrow Hare** [`goat` reskin] and others: [`bird`], [`fish`], [`snow_slider`], [`rat`] as stand-ins; new models for butterfly. |
| P8 | Casters (dark caster, diabolist, necromancer, goblin sorcerer) | Stays still and casts a spell; teleports after three casts or when falling; stops casting when damaged; warps if left alone. | **Hex Robe** [`haunted_armour`]: empty armour that casts bolts (use `ranged` and `teleport`). |
| P9 | Spell projectiles (burning sphere, chaos ball, vile spit) | Straight line at the player, can pass through blocks, bursts on hit. | Reuse creature bolt (bolt 16 m/s, no gravity). |
| P10 | Cursed skulls (cursed skull 40/35/6) | Slow drift toward the player, may circle then lunge; passes through tiles; 33% chance to apply a curse for 4 s that blocks items; 80% knockback resist. | **Lantern Wisp** [`ghost`]: sheet ghost; curse = disable item use 4 s. |
| P11 | Rooted plants (man eater, snatcher, clinger) | Extends a vine toward the player; dies if the root tile is removed. | **Snapjaw Bulb** [`carnivorous_plant`]. |
| P12 | Swimmers (shark, piranha, orca, angler fish) | Swims back and forth, chases a player in water; goldfish passive. | **Reef Needle** [`fish`] and [`jellyfish`] for jellyfish pattern. |
| P13 | Jellyfish (pink, blue, squid, fungo fish) | Floats side to side, darts at the player in short bursts while the player is in water. | **Bell Drifter** [`jellyfish`]. |
| P14 | Sleeper birds (vulture, raven, cardinal, owl) | Stays still until the player is within 5 blocks or takes damage, then flies like a chaser; small birds fly away. | **Dust Kite** [`bird`]. |
| P15 | Antlion types (antlion, charger, swarmer) | Faces the player, climbs over blocks, shoots falling sand at near players; chargers rush; swarmers fly. | **Pit Skitter** [`scorpion`]. |
| P16 | Hovering ghosts (ghost, wraith, pixie, poltergeist) | Like the walker but floats, no jumping; passes through blocks for some. | **Mist Veil** [`wraith`]. |
| P17 | Flying weapons (cursed hammer, enchanted sword, crimson axe) | Ignores gravity and tiles, spins several times, then charges; any damage resets the spin. | **Spin Shard** (new model: spinning slab of crystal). |
| P18 | Mimics (Hardmode 500/80/30; biome mimic 3,500/90/34) | Looks like a chest until hit or the player is within 7 tiles (5 for biome mimic); then leaps; 70% knockback resist. | **Locked Hoard** [`treasure_mimic`]: reuse. |
| P19 | Chargers (unicorn, wolf, hellhound, headless rider) | Gains speed gradually, jumps obstacles. | **Plains Gazer** [`wolf`]. |
| P20 | Tortoises (giant tortoise, shelly, ice tortoise) | Crawls briefly then leaps at the player; in water leaps continuously; spins as a shell. | **Barrel Shell** [`snapping_clam`]. |
| P21 | Snow runners (snowman gangster, frost legion) | Jumps and runs at the player like a walker; throws; arrive as an event. | **Powder Brawler** [`snow_slider`]. |
| P22 | Wall climbers (spider, blood crawler, black recluse) | Climbs background walls and platforms; leaves the wall and reverts to a walker; webs. | **Silk Crawler** [`spider`]. |
| P23 | Ranged circlers (hornet 48/26/12) | Floats just out of reach then charges while firing stingers (33% poison 10 s); lives in the hive biome. | **Thorn Wasp** [`wasp_swarm`]. |
| P24 | Rolling traps (spike ball, blazing wheel) | Rolls along ground or ceiling in a fixed path, bounces off walls; high contact damage. | **Rolling Iron** [`spike_ball_swing`] as a prop with data attack. |
| P25 | Fixed turrets (tesla turret, dart trap, cannons) | Stationary; shoot when the player is in range and line; can be broken or disarmed. | **Brass Nest** [`turret`]. |
| P26 | Rain clouds (angry nimbus) | Hovers and drops rain-bolts under it while above the player; rain events. | **Gale Puff** (new model: storm-grey cloud bundle). |
| P27 | Spores and floaters (spore, fungi spore, mushroom floaters) | Drift slowly, burst into small clouds. | **Puff Cluster** [`spore_puff`]. |
| P28 | Ranged fighters (skeleton archer, goblin archer, pirate crossbower) | Walker AI plus a bow or crossbow at 6-11 m; stops to fire. | **Slingback** [`goblin`] with `ranged` traits. |
| P29 | Mounted riders and gunners (Scutlix gunner, cannon rider) | A stand-alone gun crew riding a mount; rider fires while the mount charges. | **Cart Crew** (new model: two gnomes on a wheeled cart). |
| P30 | Mini-bosses (mothron, sand elemental, ice golem, dungeon guardian) | Large single enemy with a strong attack and spawns of small ones; the dungeon guardian ignores walls and chases the player below the dungeon limit with huge damage. | **Boulder Warden** [`stone_golem`]; **Rubble Chaser** (new model: huge rolling stone) for the dungeon guardian rule. |
| P31 | Town NPCs (guide, merchant, nurse, arms dealer, etc., 26 total) | Wander near their home, talk, sell, fight nearby enemies with a weapon; arrive by a condition; flee at night to homes; the nurse heals for a fee. | **Villagers** [`h_farmer`, `h_builder`, `h_healer`] with `village.json` trades; others reuse the `h_*` bodies. |

### Bosses (Classic stats)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| B1 | Slime king (2,000 HP, damage 40, defense 10) | Hops: two normal, one low, one high; scale 125% down to 75% as health falls; teleports to the player after a 5 s timer if blocked or 10+ tiles vertical; spawns 1-3 minions below 95% and every further 5% lost; 4-7 on death. | **Mudcrown** (new model: huge crowned slime) built from `slime`. |
| B2 | Eye boss (2,800 HP, 15 damage, defense 12) | Phase 1: summons 3-4 servants and charges 3 times; below 50%: defense 0, damage 23, rams 3 times, hovers; no servants; spawns at night. | **Lantern Eye** [`floating_eye` boss version]. |
| B3 | Worm boss in the corruption world (67 segments, 150/210/268 each) | Segmented body, each with its own health; killing a body segment splits the worm in two; speed up in Expert; burrows; despawn rules. | **Great Dust Wyrm** [`sand_worm`]. |
| B4 | Brain boss in the crimson world (1,250 HP + 20 creepers, damage 30, defense 14) | Phase 1: 20 small creepers attack, brain invulnerable and teleports; phase 2: rapid teleport, fast approach; Expert: 3 illusions. | **Mind Husk** (new model: grey brain bulb with eyelets). |
| B5 | Bee queen (3,400 HP, 30 contact, 22 stinger, defense 8) | Charge 3 times back and forth; summon 6/12/18 bees; fires stingers (33% poison 10 s); swoops from above. | **Hive Matron** [`spider_queen`] reskin. |
| B6 | Ice stag (7,000 HP, 20 contact, 26 ice spike, 36 debris, defense 10) | Close: ice spike waves (each wave stronger; each third shorter spreads both ways, 0.33 s freeze); far: throws debris arcs through blocks; roar slows within 50 tiles for 12 s; shadow hands if you stand above it; cloaks and is immune beyond 30 tiles. | **Frostwraith Elk** [`yeti`]. |
| B7 | Skull lord (head 4,400 + two hands 600 each, damage 32/20, defense 10, hands 14) | Head hovers above while hands slash for about 13.3 s, then spins chasing for about 6.7 s (defense 0 while spinning); at dawn it enrages (9,999 damage and defense). | **Knuckle King** [`stone_golem`] head + new hand pair. |
| B8 | Flesh wall (8,000 HP, wall touch 50, laser 22-30, mouth defense 12, eyes 0) | Fills the screen vertically, sweeps across the underworld; speed 8 mph rising to 17 under 10% health; a tongue pulls you back if you pass behind it; mouths (The Hungry) attach by veins and detach at low health; leeches; laser rate rises with damage; ends at world edge; defeat starts Hardmode. | **Ember Curtain** (new model: giant lava membrane with eyes). |
| B9 | Queen slime (18,000 HP, 60 contact, 80 smash, defense 26) | Phase 1 hops, 4 quick jumps, gel spread of 6, smash; teleports if player 20+ tiles away vertical; summons 1-2 slimes per 2% health; phase 2 (50%): wings, floats 15 tiles above, 10 gel, smash only when above; minions per 1.5% lost. | **Jelly Duchess** (new model: winged crystal slime). |
| B10 | Twin eyes (20,000 and 23,000 HP) | Phase 1: red twin shoots lasers (40) and charges 4 times; green twin spits cursed fire (50) and charges 10 times; at 40% each transforms: red stops charging, fires death lasers (50) and barrages (36); green becomes a mouth, 6 charges alternating with about 7 s fire streams (60); both must die. | **Sun and Moon Pair** (new models: two paired orbs with lens eyes). |
| B11 | Giant worm machine (80,000 HP shared, 82 segments, probes 4% per hit) | Burrows, head 70 touch, body 55, lasers 44; flees at dawn; probes 50 damage laser; high defense (body 30). | **Great Iron Wyrm** (new model: bolted metal worm) from `sand_worm` motion. |
| B12 | Skull machine (head 28,000 + arms: cannon 7,000, saw 9,000, vice 9,000, laser 6,000) | Head hovers; cannon bombs every 2.33 s; laser every 3.33 s; every 10 s the head spins 6.67 s (cannon 0.67 s, laser 1.33 s, saw homes, vice lunges); dawn enrage. | **Brass Idol** [`mech_walker`] with arm sockets. |
| B13 | Plant boss (30,000 HP, defense 36, then 10; hooks 3, tentacles 8 x 1,000 HP) | Form 1 above 50%: creeps and fires seeds (44), poison seeds (54) and thorn balls (62) below 80%; form 2 at 15,000: petals gone, contact 70, hooks pull her through walls, spores (70) pass blocks, spore rate rises to 1.18 s. | **Overgrowth Bloom** [`carnivorous_plant` big]. |
| B14 | Stone golem (total 60,000: head 25,000, body 15,000, fists 10,000 each; defense 20-28) | Jumps onto the player, passes through blocks; fists launch more often as they die; head fires bouncing fireballs and eye beams below 50% head health; phase 2: head detaches and floats, two beams; enraged outside the jungle. | **Cairn Giant** [`stone_golem`]. |
| B15 | Fish duke (60,000 HP, defense 50/40/0) | Phase 1: five lunges then bubbles (21 bubbles) or two sharknados; phase 2 at 50%: three lunges then a 31-bubble loop or a homing cthulunado; phase 3 at 15% (Expert): invisible, charges 1, 2, 3 then teleports; enrage off ocean doubles damage and defense. | **Tide Warden** (new model: armoured angler fish with legs). |
| B16 | Light empress (70,000 HP, defense 50 then 60, contact 80, dash 120) | Phase 1: 10-attack cycle with 0.75 s gaps: bolts 20, rainbows (ring of 13), lances behind, dash; phase 2 (below half): 0.33 s gaps, spiral bolts, sun dance, lance waves; daytime enrage kills in one hit; reverts at night. | **Prism Dame** (new model: winged glass figure). |
| B17 | Cultist (32,000 HP, defense 42 then 27) | Cycle fireball (3 homing), ice mist (6 shards), lightning orb (5 bolts, 0.5 s), then a ritual with 2 decoys around a rune; below 50% adds ancient light and (Expert) ancient doom; hitting the real one removes decoys. | **Hex Prior** [`s_wizard` body]. |
| B18 | Moon boss (total 145,000: head 45,000, hands 25,000 each, core 50,000) | Eyes open and close (hands loop 10 s, 80% open; head loop 20 s, 62% open); core takes damage only when all three eyes are destroyed; head: deathray after 3 s charge, sweeping 120 degrees over 3 s, reaches 150 tiles; hands: 7 homing eyes, 6 spheres, 2 bolts; leeches heal by 1,000 each via clots; destroyed eyes become invulnerable True Eyes. | **The Lantern Titan** (new model: huge three-eyed stone hermit). |
| B19 | Old-one waves bosses (dark mage, ogre, dragon) | Event bosses at the end of the wave tiers; the mage casts and heals; the ogre stomps; the dragon flies and breathes. | **Smoke Mage** [`s_wizard`], **Moor Ogre** [`orc_brute`], **Rift Wyrm** [`wyrm`]. |
| B20 | Moon-event bosses (pumpkin and frost moons: tree, pumpkin king, reindeer, ice queen) | Wave points, endless final wave, each boss with a scythe, spread, sleigh or ice rain. | **Gourd King** (new model), **Frostbark** (new model), **Rime Queen** [`ice_elemental`]. |
| B21 | Martian saucer and pirate flagship | Saucer with four turrets, lasers; flagship with cannons. | **Beacon Saucer** [`tiny_ufo`]; **Anchor Barge** [`boat_small`]. |
| B22 | Celestial pillars (4) | Immune until 100 event enemies die; 4 versions each with a mob group. | **Sky Obelisk** [`grave_obelisk`] x4 with new tints. |

## 6. Goals and achievements

- Open goal: no win screen; the usual finish is beating the moon boss, then bonus events.
- Lose: death; costs by character mode (coins, items, or the character).
- Achievement kinds (our words): 1 Craft the first workbench. 2 Survive the first night. 3 Mine ore of each tier. 4 Reach
  the cavern layer. 5 Reach the underworld. 6 Kill the first boss. 7 Kill every pre-flesh boss. 8 Switch to the second
  stage world. 9 Kill each mechanical boss. 10 Kill the plant boss. 11 Beat the stone giant. 12 Beat the last boss.
  13 House 5 villagers. 14 House all villagers. 15 Survive a blood moon. 16 Win an army event. 17 Catch 10 fish.
  18 Fill a quest. 19 Max out health. 20 Max out mana. 21 Build a minecart line. 22 Fall from the sky safely.
  23 Complete a set of armour.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title, logo, the Guide and every named NPC and boss | Own names; replacements in section 5; NPC voice lines new |
| Item, recipe, ore and potion lists (copper..hellstone, specific weapon names) | New ore and tool set (data in `items.json`, `recipes.json`) with new names; tier counts kept |
| The exact boss summon items and loot | Own summon items and drops |
| The art style and tile art, sprites | PS1 look and our models |
| Music and sounds | Our sound ids |
| World seed names, mode names (Master, Journey, Legendary) | Own words (Easy, Normal, Hard, Hardest) |
| Corruption and crimson names and look | Two spreading blights with own names |
| The event names and wave line-ups | Own events, same structure |

Not allowed list for the build agent: no copied monster or boss shape (slime king with crown, eye with optic nerve,
bee queen, wall of flesh), no copied item names or recipe tables, no exact copied dialogue or NPC names, no music, no tile art, no
exact spawn tables or loot tables beyond the counts above.

## 8. Match against what we already have

Base: the block sandbox (1 m voxel world, mining, crafting, smelting, health, hunger, hostile creatures, bosses, day-night,
light, saving). Terraria is a 2D side view; the sandbox is first person only. A side-scroller needs `mover.lock` axes
and a side `cam.offset` (no record uses them; untested); a thin one-block-deep world is not generated by any template.
So camera, aim and movement rows score low; creature AI and survival rows score on the sandbox as it runs.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Side view | `cam.offset` plus `mover.lock` (walking sim); sandbox is first person | 25 | Add a side camera to the sandbox |
| 2 Run, jump | sandbox `_move` (4.3 m/s, jump 1.25 m, 1 m steps) | 55 | Tune speeds, add auto-step |
| 3 Mining | sandbox mining, tool tiers, ore pick tiers | 80 | Reuse; thin world |
| 4 Placing | block place, no back walls, no platforms | 55 | Add wall layer and platforms |
| 5 Inventory | 36 slots, 1 armour slot | 50 | More slots, 3 armour + accessory slots |
| 6 Crafting | grid crafting, workbench, furnace | 55 | Recipe list by stations; no grid |
| 7 Health | 20 points, hearts | 55 | Scale to 100-500, add increment items |
| 8 Mana | none | 0 | New meter and magic weapons |
| 9 Weapon classes | melee, bow; no magic or summon | 40 | Add magic, summon |
| 10 Defense | armour 4% per point | 55 | Change formula |
| 11 Hit rules | knockback present; no invulnerability frames | 50 | Add i-frames |
| 12 Day and night | `sandbox.day`, sun, bed skip | 75 | Set day = 1,440 s; start 4:30 |
| 13 Spawn rules | caps and pools by light and block | 60 | Add biome/layer/event keys |
| 14 Biome detection | template biomes by world gen only | 25 | Count tiles around player |
| 15 Liquids | water flow only; lava `harms` blocks | 40 | Add honey, flow rules |
| 16 Light | light level 0-15, torches | 80 | Tuning |
| 17 Events | none | 5 | New event director |
| 18 Town NPCs | villagers in huts, 5 trades | 35 | House checks, shops, arrival rules |
| 19 Boss summons | boss code, no summon items | 25 | Summon items and night rule |
| 20 Hardmode switch | realms (two extra worlds) | 15 | World conversion |
| 21 World size and layers | 48 blocks tall; chunk radius | 15 | Much taller and wider world |
| 22 Difficulty modes | none | 20 | Data multipliers |
| 23 Death and respawn | bundle at the death spot, bed respawn | 55 | Coin loss, tombstone |
| 24 Mobility gear | ladders, no hook or wings | 10 | New |
| 25 Fishing and quests | none | 0 | New |
| 26 Wiring and traps | none; `harms` blocks only | 5 | New |
| 27 Buffs and potions | none | 5 | New status effects |
| 28 Armour sets | one suit | 30 | Set bonus |
| 29 Saving | sandbox save | 70 | Multi-slot |
| 30 Bestiary | kill counts per kind in stats | 30 | Add list screen |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| P1 walking fighters | `zombie` hostile 16/4/1.5 | 80 | Data change; side view limits |
| P2 slimes | `slime` neutral 10/2/1.8 | 80 | Data |
| P3 bouncing eye | flyer set only dragon flies | 25 | Needs flyer AI for small creatures |
| P4 flying chasers | no flyer | 25 | Same |
| P5 bats | `bat` model, wander only | 25 | Burst flight |
| P6 burrowing worms | none | 10 | Segmented through-block mover |
| P7 critters | passive goat, boar | 70 | Add butterflies etc. |
| P8 casters | ranged + `teleport` | 60 | Casting count rule |
| P9 spell projectiles | creature bolts | 60 | Through-block flag |
| P10 cursed skull | none | 20 | Through-block drifter, curse effect |
| P11 rooted plant | `carnivorous_plant` model, static | 20 | Attack in reach |
| P12 swimmers | none | 5 | New swimming AI |
| P13 jellyfish | none | 5 | New |
| P14 sleeper birds | none | 10 | Wake radius |
| P15 antlion | `giant_beetle` climbs | 25 | Sand shot |
| P16 hovering ghosts | none | 20 | Hover walker |
| P17 flying weapons | none | 5 | New |
| P18 mimic | `treasure_mimic` model | 25 | Disguise rule |
| P19 chargers | `wolf` 2.4 speed | 50 | Accelerating chase |
| P20 tortoises | none | 15 | Leap attack |
| P21 snow runners | zombie-like | 55 | Throw |
| P22 wall climbers | climb 3 m/s | 70 | Mostly there |
| P23 ranged circlers | ranged keeps 6-11 m | 60 | Charge pass |
| P24 rolling traps | none | 5 | New |
| P25 turrets | `turret` model; data attacks | 40 | Fixed ranged |
| P26 rain clouds | none | 5 | New |
| P27 spore floaters | `spore_puff` model | 25 | Drift |
| P28 ranged fighters | skeleton `ranged` | 75 | Data |
| P29 riders | none | 5 | New |
| P30 mini-bosses | boss code | 35 | Needs phases |
| P31 town NPCs | villager | 35 | Shops, defend, arrival |
| B1 slime king | boss code, slime | 30 | Hop pattern, scale, minions |
| B2 eye boss | none flying | 20 | Phases and charge |
| B3 worm boss | none | 5 | Segments |
| B4 brain boss | teleport + adds | 25 | Phases |
| B5 bee queen | volley/slam | 35 | Add bees |
| B6 ice stag | boss slam | 35 | Spike waves |
| B7 skull lord | no hands | 20 | Parts |
| B8 flesh wall | none | 5 | Wall mover |
| B9 queen slime | boss code | 30 | Two phases |
| B10 twin eyes | none | 15 | Paired boss |
| B11 worm machine | none | 5 | Shared pool |
| B12 skull machine | none | 10 | Arms and timers |
| B13 plant boss | none | 10 | Two forms |
| B14 stone golem | boss code | 35 | Parts |
| B15 fish duke | dragon dive and breath | 35 | Three phases |
| B16 light empress | none | 10 | Attack cycle table |
| B17 cultist | none | 10 | Decoys |
| B18 moon boss | none | 5 | Part timers |
| B19 wave bosses | none | 10 | Event |
| B20 moon-event bosses | none | 5 | Event |
| B21 saucer, flagship | dragon | 15 | Event |
| B22 pillars | none | 10 | Shield rule |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Wide 2D tile world | voxel world 48 tall | 20 | Thin deep world |
| F2 Biome set | six template biomes | 40 | More and counting-based |
| F3 Underworld and sky layers | realms, Kilnlands | 25 | Layered height |
| F4 Dungeon and temple | none | 10 | Structure generator |
| F5 Boss ladder gates | `kiln_lamp` keys | 30 | Gate flags |
| F6 Evil spreading | none | 5 | New spread |
| F7 Events | none | 5 | New |
| F8 Achievements | data list | 70 | Counters |
| F9 PS1 look | PS1 renderer | 85 | Tuning |
| F10 Sound | 54 ids | 55 | New cues |

Counts: mechanics 30 rows, AI 53 rows (P1-P31, B1-B22), features 10 = 93 rows. At 80 or more: 5 of 93 (5%) (mechanics 3 and 16, P1, P2, F9).

## 9. To build (everything under 80)

### Code

1. **2D side-view tile mode in the sandbox** (thin world, side camera, tall wide map) (lifts 1, F1, F3, 21).
2. **Flying, burrowing and swimming creature movement** (P3-P6, P12-P14, P16, P20, B2, B3, B11).
3. **Multi-part, phased boss framework** (parts, timers, shared pools, enrage by day, summons) (B1-B22).
4. **Event director** (blood moon, armies, rain, waves, moon events) (17, F7, B19-B22).
5. **Mana, magic and summon weapons, buffs** (8, 9, 27).
6. **Town NPC system** (housing check, arrival rules, shops) (18, P31).
7. **Biome counting, world conversion, layers** (14, 20, F2, F3, F6).
8. **Difficulty modes, death rules, i-frames** (11, 22, 23).
9. **Mobility gear: hook, wings, mounts** (24).
10. **Fishing, wiring, bestiary** (25, 26, 30).

### Model / art

- New models listed as new in section 5: Mulch Troll, Spin Shard, Gale Puff, Cart Crew, Rolling Iron variant,
  Rubble Chaser, the bosses B1, B4, B7 hands, B8, B9, B10, B11, B15, B16, B18, B20.
- picture wanted: a side-view tile world mock to size blocks and the camera against the TV picture.
- picture wanted: a boss-arena concept for B8 (a long bridge across lava).

## 10. Not verified

- Looked up on terraria.wiki.gg: AI type lists (AI IDs, flying AI page), Boss list, Game mechanics, Biomes, Day and night
  cycle, World size, Health, Mana, Inventory, Difficulty, Death, Events, NPCs, and the pages of King Slime, Eye of
  Cthulhu, Eater of Worlds, Brain of Cthulhu, Queen Bee, Deerclops, Skeletron, Wall of Flesh, Queen Slime, The Twins,
  The Destroyer, Skeletron Prime, Plantera, Golem, Duke Fishron, Empress of Light, Lunatic Cultist, Moon Lord, and the
  enemies Zombie, Demon Eye, Blue Slime, Cave Bat, Eater of Souls, Cursed Skull, Hornet, Mimic. One page note says
  boss pages use stats from game version 1.4.4.9, while the wiki says current is 1.4.6.1.
- Not found: movement speeds and exact attack timers for most bosses (Twins' fire timing aside), boss damage on pages that
  gave health only (Skeletron Prime hands, Golem damage), the numbers of regular enemy counts per biome, fall damage,
  tile reach, house size, some boss summon costs. From memory: all mechanics lines marked (memory), the dungeon
  location rule, the tool tier list, the boss gate order beyond the Boss page's order, the 23 achievement kinds (ours).
- Single player only; multiplayer rules ignored. Console and mobile differences ignored.
- The dungeon guardian rule comes from the Boss and Skeletron pages (the guardian appears below 0 ft before the skull lord).
- WHAT_WE_HAVE was trusted; no code opened. Owner decision: the signature bosses (slime king, eye, wall) kept as
  mechanics only, looks and names changed.
