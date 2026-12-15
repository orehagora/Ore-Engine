# Breakdown: Warcraft III: Reign of Chaos (2002, real-time strategy with heroes; every other player is AI)

Facts from Blizzard's legacy Classic Battle.net strategy pages (upkeep, hero rules, unit stats, attack-armor table), warcraft.wiki.gg (campaign chapter counts, races) and Wikipedia (release, modes, heroes, creeps). Fandom, StrategyWiki and Liquipedia were not used. Numbers are the base game (Reign of Chaos, no expansion) unless a row says otherwise; the Battle.net unit pages are the expansion-era pages, so stats marked "(memory)" may differ by a patch. Our side comes from `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

You command a small base from above: workers dig gold and chop lumber, you spend it on buildings and an army, and a few named heroes lead that army. Heroes gain levels from killing neutral monster camps and enemies, learn spells, carry six items and can be revived for a price. Four sides play differently (a steady all-round army, a brute melee horde, a corpse-fed swarm that builds on its own spreading ground, and a night-loving forest force whose buildings walk), but all share the same loop: gather, build, scout through shroud, creep camps for hero levels, fight with counters, expand to a second gold mine. It stops being this game without: gold and lumber gathering, a food cap with a gold tax (upkeep) for big armies, three to ten hero levels and a hero per army, neutral camps that give experience and items, fog of war, selecting and ordering groups, four asymmetric sides, and AI opponents that macro, creep and attack. In our version every opponent and ally is AI.

## 2. Mechanics

Camera and view
- **Angled top-down view**: a fixed angled camera that scrolls with screen edge, keys or a click on the minimap; zoom is limited (memory).
- **Minimap**: whole-map view with units, resource nodes and alert pings.
- **Shroud and fog**: unexplored ground is black; explored ground is dim and shows no enemy units; sight radius of own units and buildings shows live enemies. Sight is 140 by day and 80 at night for a footman (Classic Battle.net unit page).
- **High ground**: ranged units shooting up to higher ground miss 25% of the time (Classic Battle.net strategy page).

Command and control
- **Select**: click, drag a box, double-click for all of a kind on screen; group limit 12 selected at a time (memory).
- **Control groups**: ten hotkey groups (memory).
- **Orders**: move, attack-move, patrol, hold, stop, rally point, follow, repair (human side), cast a spell, queue orders with shift (memory).
- **Right-click context**: ground = move, enemy = attack, mine or tree = gather.
- **Command card**: a 3 x 4 grid of buttons for the selected thing, with a portrait and bars.

Resources and economy
- **Two resources**: gold (from mines) and lumber (from trees). A game begins with 500 gold and 150 lumber (Classic Battle.net). Gold mine start amount 12,500, 10 gold per trip, 10 lumber per trip, 50 lumber per tree (all memory; the page says a mine counts as low at 1,500 and a ghoul carries 20 lumber per trip against 10 for a peasant or peon).
- **Food cap**: every unit costs food (footman 2, grunt 3, ghoul 2, archer 2, a hero 5); the cap is 100 (Classic Battle.net upkeep page). Farms and similar buildings give 6 each (memory).
- **Upkeep**: 0-50 food costs nothing; 51-80 food pays 70% of mined gold; 81-100 food pays 40% (Classic Battle.net upkeep page).
- **Expansion**: gold mines run dry, so a second town hall near another mine is the normal mid-game move; mines are often guarded by creeps.
- **Tech tree**: buildings unlock units and upgrades; the town hall upgrades twice (three tiers); the second hero needs the second tier and the third hero needs the third (Classic Battle.net heroes page).
- **Upgrades**: weapon, armour and unit-specific upgrades, three levels each, researched at the forge-type building (memory for exact costs). Footman armour goes from 2 to 8 and damage from 12.5 to 17 fully upgraded (unit page).

Side-specific building rules
- **Steady side**: peasants build and stay busy; buildings are repaired by peasants; a militia call-to-arms turns peasants into fighters for a time (memory).
- **Horde side**: peons build; defensive-structure rules are plain; a berserk-type buff on grunts (memory).
- **Corpse-swarm side**: five acolytes beside a mine mine it automatically by magic (unit page); buildings are summoned by an acolyte and need blighted ground that spreads from the base; units regenerate only on blight (Classic Battle.net day/night page); corpses become food for a heal (ghoul cannibalize: 10 HP per second, a corpse lasts 33 s to eat) and fuel for a revive spell.
- **Forest side**: wisps build and the buildings are trees that uproot and walk; a wisp can become a building and a wisp can also entangle a gold mine; units regenerate health only at night (day/night page); only 5 workers are needed per mine (economy page).

Combat
- **Attack and armour types**: attacks are normal, pierce, siege, magic, chaos, spells, hero; armour is light, medium, heavy, fortified, hero, unarmoured. Base-game table (v1.06): normal does 150% to light, 100% to medium and heavy, 50% to fortified; pierce 75% light, 100% medium, 150% heavy, 35% fortified, 50% hero, 150% unarmoured; siege 50% light, 150% fortified, 150% unarmoured; magic 200% to medium, 50% to fortified, 75% to unarmoured (Classic Battle.net table). The expansion changed several of these.
- **Armour formula**: reduction = 0.06 x armour / (1 + 0.06 x armour), so each point is about 5.7% at low values and returns shrink (Classic Battle.net).
- **Range and cooldown**: each weapon has range, cooldown, damage dice and a damage type; footman cooldown 1.35 s, grunt 1.6 s, ghoul 1.3 s.
- **Splash and friendly fire**: mortar, siege and area spells hurt friends in the area (memory for which).
- **Air and ground**: some weapons ground only, some air only, some both.
- **Spells, mana and cooldowns**: casters and heroes have mana that regenerates slowly; spells have mana cost, cooldown, ranks; some units auto-cast.
- **Auras and buffs**: passive area bonuses (armour, damage, speed, life regen) and timed buffs.
- **Summons and invisible or invulnerable states**: timed summons, a self-shield that makes a hero invulnerable, burrow-like shadow meld at night for the forest side.
- **Day and night**: a day/night clock shown as a small orb; night shortens sight and puts some creep camps to sleep; some units get bonuses at night (Classic Battle.net day/night page).

Heroes and items
- **Heroes**: max three per player, each hero type only once; level 1-10; experience needed per level 200, 500, 900, 1400, 2000, 2700, 3500, 4400, 5400; heroes get 80%, 70%, 62%, 55% of normal creep experience at levels 1-4 and none from level 5 up; one skill point per level; the ultimate unlocks at level 6 and has a single rank (Classic Battle.net heroes page).
- **Hero stats example**: the tank-support hero begins at 650 HP and 255 mana and ends at 1250 HP and 495 mana; costs 425 gold and 100 lumber, 5 food, build time 55 s (hero unit page).
- **Altar revive**: a dead hero is revived at the altar for about 40% of its price at level 1, rising with level to a cap of 4x its price, at most 550 gold at the altar; revive time scales with level to a cap of 110 s (Classic Battle.net heroes page).
- **Inventory**: 6 slots; items are picked up from the ground, shops or camp drops; usable items have charges or cooldowns; heroes can sell items.
- **Item classes**: permanent stat items, one-use potions and scrolls, summon-charge items, tomes (instant bonus), artefacts for campaign.

World rules
- **Neutral camps (creeps)**: hostile monster groups guard mines, items and shops; each has a level; they drop gold, items and experience; some sleep at night; they stay near their camp and return when left (memory).
- **Neutral buildings**: mercenary camps (hire neutral units for gold), item shops, healing fountains, laboratories with unique machines (memory; goblin items are base-game, tavern heroes are expansion).
- **Terrain**: ramps, cliffs, trees (also a wall), water, doodads, destructible rocks and gates.
- **Game speed and clock**: several speeds, normal is the default (memory).

Saving and UI
- **Resource bar**: gold, lumber, food used/cap and upkeep tag, top right.
- **Campaign**: chapters in order; the hero and a few items carry over between chapters of one campaign (memory); briefings, cinematics, and in-mission dialogue.
- **Custom scenarios**: a World Editor made popular modes (arena, tower defence); out of scope.
- **Chat, replays, ladder**: multiplayer extras; not needed offline.

## 3. Themes and features

- **Tone**: high-fantasy war of four peoples under an invading demonic host; bright, readable, with spoken dialogue and short cinematics.
- **Modes (offline)**: single-player campaign (a prologue and four campaigns), skirmish against computer players, custom games; multiplayer is replaced by AI (Wikipedia).
- **Campaign chapters (base game)**: prologue 5, steady side 9, corpse side 8, horde side 8, forest side 7, total 37 chapters (warcraft.wiki.gg campaigns page).
- **Mission kinds**: base build and destroy, escort and survive, hero-led small squad, hold a point, race to a goal, timed defence, boss kill.
- **Four sides**: each with 4 heroes, about 15-18 unit kinds and about 15 building kinds (Battle.net race pages).
- **Neutral world**: monsters, merchants, mercenary camps, runes, waygates (memory).
- **AI difficulty**: easy, normal, insane (memory) with campaign scripted AIs.
- **Map editor**: exists but out of scope.

## 4. Level layout and count

- **Count**: 37 campaign chapters in five campaigns; skirmish maps for 2-12 players (about 40 shipped, memory).
- **Melee layout style**: a symmetric map for 2-4 or more start spots; each start is a main base with one gold mine, trees and a ramp; a nearby expansion mine guarded by camps; 3-5 more mines; camps of levels from easy to hard scattered around; item and shop camps in the middle; lanes between starts.
- **Map sizes**: small (about 64 x 64 cells) to large (about 256 x 256) (memory).
- **Mission layout style**: a pre-built base or a hero with a small squad; a scripted objective chain; hostile bases with towers; creeps to clear for levels; a boss at the end; map reveals at checkpoints; optional side quests with item rewards (memory).
- **Progression and gates**: chapters open one after another; the hero level and a few items persist; tech is unlocked per chapter; the sides are played in a set order after a prologue.
- **Run length**: a skirmish lasts 15-45 minutes; a chapter 20-60 minutes (memory); the whole base-game campaign is about 30-40 hours (memory).
- **Win and lose**: win by destroying all of an enemy's structures or chapter goals; lose when all structures fall, or when a named hero dies in missions that require it.

## 5. Everything with AI

How the AI plays (memory unless noted): a script gives each computer player a build order, hero choice, creep route and attack waves; it expands when a mine runs low, researches upgrades, repairs, uses spells and hero abilities with fixed rules, retreats badly hurt units and calls for defence. Difficulty changes speed of expansion, wave size, whether it creeps, and handicaps; campaign AIs have scripted wave timers and fixed targets. Allies follow your attack targets, build their own base and send waves. The replacement rule: each of the four sides becomes a new faction with the same roles and numbers; behaviour mechanics stay exactly, the kind, shape, colour and name change.

The four replacement factions: **Cogwright Guild** (steady side: brass clockwork soldiers and machines), **Thornhide Herd** (horde side: horned and hoofed herd beasts and swarm insects), **Mycelium Choir** (corpse side: fungus, spores, spiders and drifting jellies), **Cinder Conclave** (forest side: fire spirits, imps and stone gargoyles; its buildings are lava-rock domes that crawl).

### Opponent and ally behaviours

| # | In the original (grouped) | Behaviour mechanics | Our replacement |
|---|---|---|---|
| P1 | AI opponent (any race), easy to insane | Scripted build order; keeps 5 workers per mine and builds farms before the cap; creeps with its hero and one or two units, goes for item camps; expands to a second mine; attack waves when the army reaches a set food; retreats hurt units; rebuilds. | **Rival marshal bot** (a coloured banner and a hero); no body model. |
| P2 | AI ally | Builds its own base, follows your attack target, shares vision, does not give orders. | **Allied marshal bot** in team colour. |
| P3 | Campaign scripted AI | Timed waves, fixed targets, strong heroes, towers; may start with a big base. | **Warden bot** with a per-chapter script. |

### Steady side (all-rounders and machines)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| H1 | Peasant (worker) | Gold and lumber (10 per trip), builds, repairs, becomes a militia for a time; cost 75 gold (memory). | **Cog hauler** [`robot_guard` small, retinted brass]. |
| H2 | Footman (basic melee; Defend ability) | 420 HP, armour 2 heavy-type, 12.5 average normal damage, cooldown 1.35 s, 135 gold, 2 food, build 20 s, speed 270; Defend (researched 150 gold, 100 lumber, 45 s) halves pierce damage, slows 30%, reflects 30% of ranged hits (unit page). | **Tin sentinel** [`robot_guard` retinted tin and teal]. |
| H3 | Rifleman (ranged, long range) | 230 HP (memory), long-range pierce attack, upgrades to range and damage. | **Spark gunner** [`s_robot` actor, grey, with a barrel]. |
| H4 | Knight (heavy cavalry) | 835 HP (memory), heavy armour, fast, high damage, 245 gold (memory), 4 food. | **Gear rhino** [`armoured_ogre` retinted brass, or new model: a plated charging rhino machine]. |
| H5 | Priest (healer, dispel, inner fire) | Heal on an ally (auto-cast), dispel magic, inner fire armour buff; mana bar. | **Mender bot** [`h_healer` actor]. |
| H6 | Sorceress (slow, invisibility, polymorph) | Slow a target, make an ally invisible, turn an enemy into a harmless sheep for a few seconds. | **Prism sprite** [`fire_sprite` retinted, a lens]. |
| H7 | Mortar Team (ground siege artillery) | Long-range splash siege damage, ground only, slow; needs friendly spotting. | **Pot lobber** [`cannon` on `mech_walker` legs, new model: tracked mortar crawler]. |
| H8 | Siege Engine (armoured siege, hits buildings well) | Tough; high siege damage to buildings. | **Hammer tank** [`mech_walker` with a ram]. |
| H9 | Gryphon Rider (flying hammer thrower) | 675 HP (memory), air with storm hammers, slow cast; counters air and ground. | **Kite owl-rider** [`bat` large, a rider actor]. |
| H10 | Flying Machine (scout, gunship) | Fast fragile flyer; a weaker air attack; a detector is needed to spot invisible (memory). | **Whirl scout** [`tiny_ufo`]. |
| H11 | Water Elemental (summon) | Timed summoned ranged unit from the archmage; 45 s (memory). | **Brine sprite** [`jellyfish` small]. |
| H12 | Buildings (town hall, farm, barracks, tower and others) | Fixed HP and armour (fortified type), built by workers, upgrade in tiers; the town hall hosts the first three tiers; towers need a build-up. | **Camp structures** [`house_small`, `barn`, `silo`, `watchtower`, `lighthouse`, `cargo_container`]. |

### Horde side (brutes and beasts)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| O1 | Peon (worker) | Same worker loop; can go into a burrow and shoot in an upgrade; 75 gold (memory). | **Thornhide dray** [`boar` small]. |
| O2 | Grunt (melee mass) | 700 HP, armour 1, 19.5 average damage, cooldown 1.6 s, 200 gold, 3 food, build 30 s, speed 270 (unit page). | **Herd bull** [`yeti` retinted brown]. |
| O3 | Troll Headhunter (ranged thrower, regen) | Ranged pierce, regenerates life (memory); upgrades to throw bigger spears. | **Dart harrier** [`scorpion` upright, new model: a spear-flinging stilt-walker]. |
| O4 | Raider (wolf-rider; Ensnare) | Fast melee; ensnare pins a flyer or runner so it can be hit; Orb of Venom (memory). | **Hooflasher** [`wolf` large]. |
| O5 | Kodo Beast (drum aura; swallow) | Big tank; drum aura raises damage; swallows an enemy (memory). | **Drumback** [`boar` huge, drum on its back; new model]. |
| O6 | Shaman (heal, bloodlust) | Lightning shield, purge, bloodlust speed and damage buff. | **Charm reed** [`s_wizard` retinted]. |
| O7 | Witch Doctor (wards, hex-lite) | Stasis trap, healing ward, sentry wards. | **Totem keeper** [`scarecrow` as unit, `idol_head` small ward]. |
| O8 | Spirit Walker (ethereal healer) | Ethereal form (immune to normal attacks), spirit link, disenchant (memory). | **Veiled drifter** [`ghost` retinted]. |
| O9 | Demolisher (long siege) | Ground-only slow siege artillery; hits buildings hard. | **Boulder flinger** [`cannon` and `wooden_club`, new model: a log catapult]. |
| O10 | Wind Rider (flyer, hex bombs, bomb) | Air unit that drops bombs on ground (memory). | **Wind kite** [`wasp_swarm` retinted]. |
| O11 | Troll Batrider (air raider) | Fast flyer; burns mana; liquid fire slows building attack. | **Spit bat** [`bat`]. |
| O12 | Tauren (huge melee) | Tough brute with a stomp-like slam (memory). | **Slate bison** [`stone_golem` retinted]. |
| O13 | Summons: spirit wolves, serpent ward | Timed melee wolves (3 sizes by rank); a ward that shoots (memory). | **Dust hounds** [`shadow_hound` retinted] and **pillar ward** [`turret`]. |

### Corpse-swarm side

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| U1 | Acolyte (worker, builds by summoning) | Mines by magic when five stand at a mine; summons buildings on blight; 55 gold (memory). | **Spore tender** [`spore_puff` small, retinted]. |
| U2 | Ghoul (melee, lumber 20 per trip, cannibalize) | 340 HP, armour 0, 13 damage, cooldown 1.3 s, 120 gold, 2 food, build 18 s, speed 270; cannibalize heals 10 HP per second from a corpse; frenzy adds speed. | **Mold crawler** [`mushroom_walker` retinted]. |
| U3 | Crypt Fiend (web, burrow) | Ranged webber that pins flyers; burrow; attacks with spiny fire (memory). | **Webspinner** [`spider`]. |
| U4 | Gargoyle (stone flyer) | Flying; turns to stone at will to heal; heavy. | **Fungal moth** [`bat` large, retinted pale green]. |
| U5 | Abomination (big melee, plague cloud, corpse carrier) | Heavy melee; carries corpses; disease cloud poisons nearby units. | **Bloat lump** [`armoured_ogre` pale retinted, or new model: a swollen puffball titan]. |
| U6 | Meat Wagon (siege, corpse store) | Slow siege cart that stores corpses and throws. | **Bone cart** [`cart` with a sling, new model]. |
| U7 | Necromancer (raise skeleton, unholy frenzy) | Raises corpses as skeleton warriors; unholy frenzy buff (memory). | **Spore matron** [`s_wizard` retinted green]. |
| U8 | Banshee (curse, possession, anti-magic shell) | Curse makes attackers miss; possess takes a unit for good; shell blocks spells. | **Whisper puff** [`ghost`]. |
| U9 | Frost Wyrm (big bone flyer) | Large air unit; freezing breath slows and damages buildings. | **Pale kite-whale** [`jellyfish` huge, retinted]. |
| U10 | Destroyer (flyer, drains mana, devour magic) | Heavy air unit; absorbs spells for mana. | **Husk sail** [`wyrm` flying or `gargoyle` retinted]. |
| U11 | Skeleton warrior, skeletal mage, carrion beetle, infernal | Timed or raised minions; the infernal falls from the sky and stuns; beetles from a spell; mage ranged. | **Husk fighters** [`skeleton_warrior` retinted; `giant_beetle`]. |
| U12 | Obsidian Statue (support building to unit) | A statue that heals and mana-restores, turns into a flying unit (memory). | **Glass idol** [`idol_head`]. |
| U13 | Buildings (necropolis, crypt, ziggurat, graveyard, altar) | Built from summoned blight; ziggurat gives food and can become a tower. | **Spore dens** [`mud_house`, `mushroom_big`, `mausoleum` retinted]. |

### Forest side (night and trees)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| N1 | Wisp (worker, becomes building) | Floats; harvests lumber (a wisp has a small carry); builds by becoming a tree; needs 5 per mine; can entangle a mine; 60 gold (memory). | **Ember mote** [`fire_sprite` small]. |
| N2 | Archer (ranged mass) | 245 HP, 17 average pierce damage, range 50 raised to 70, 130 gold + 10 lumber, 2 food, speed 270 (unit page). | **Lava slinger** [`imp` retinted red]. |
| N3 | Huntress (bounce glaive, sentinel) | Medium melee with a bouncing glaive; shadow meld at night (memory). | **Blaze skirmisher** [`s_ninja` retinted]. |
| N4 | Glaive Thrower (ground siege) | Long-range siege; hits buildings best. | **Cinder mangonel** [`cannon`, new model: stone sling on cart]. |
| N5 | Dryad (anti-magic, slow poison) | Spell immune from the start; slow poison; abolish magic cleanses. | **Obsidian ward-woman** [`s_maid` actor retinted black]. |
| N6 | Druid of the Claw (bear form, heal) | Casts rejuvenation, roar; shifts to a bear. | **Furnace shaman** [`yeti` small, new model: a coal bear]. |
| N7 | Druid of the Talon (crow form, cyclone) | Faerie fire to reveal, cyclone lifts a unit; shifts to a bird. | **Smoke crow** [`bird` retinted]. |
| N8 | Hippogryph and rider (flyer) | Air anti-air fighter and a rider variant that is a stronger fighter. | **Ash gryphon** [`gargoyle` flying or `bat` large, rider actor]. |
| N9 | Chimaera (two-headed flyer) | Heavy air with acid breath that hits ground. | **Twin-wick wyrm** [`wyrm` flying, retinted red]. |
| N10 | Mountain Giant (tank; taunt, hardened skin) | Huge HP; taunt draws attacks; skin cuts damage; sorcerous buildings heal it. | **Magma colossus** [`stone_golem` retinted]. |
| N11 | Faerie Dragon (spell flyer) | Phase shift; mana burn; spell immunity (memory). | **Spark moth** [`fire_sprite` retinted]. |
| N12 | Summons: treant, owl, spirit of vengeance, avatar | Timed summoned units. | **Lava child** [`slime` retinted] and others. |
| N13 | Buildings (tree of life, ancient of war, wind, lore, protector; uproot) | Buildings walk when uprooted, fight and root again; regenerate at night; trees heal. | **Crawling domes** [`log_cabin`, `tent_dome`, `temple_pyramid` retinted, legged]. |

### Heroes (16 in the base game; all keep the base game's four-per-side rule)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| G1 | Tank-support hero (steady side paladin; horde tauren; corpse crypt lord; forest warden) | High life, aura or revive ultimate, heal on others; cost 425 gold and 100 lumber (paladin), levels 1-10: 650 to 1250 HP, 255 to 495 mana; Holy light 200/400/600 healing; devotion aura +1.5/+3/+4.5 armour; divine shield 15/30/45 s invulnerable; resurrection raises up to 6 corpses at 240 s cooldown (hero unit page). | **Anchor champion** [`s_knight` actor in brass plate; a retinted `armoured_ogre` for the horde equivalent]. |
| G2 | Nuker hero (archmage; far seer; death knight; priestess) | Area spells, mana focus, a summon ultimate; low HP. | **Spell champion** [`s_wizard`, `h_mage` actors, retinted]. |
| G3 | Fighter hero (blademaster; demon hunter; mountain king) | High melee damage, critical or mirror-image or mana-burn, ultimate rage. | **Blade champion** [`h_swordsman`, `s_ninja`]. |
| G4 | Summoner hero (shadow hunter; keeper; lich-type; dread lord) | Healing ward and hex, treant summons, frost armour, vampiric aura and carrion swarm. | **Totem champion** [`s_pirate`, `s_gremlin` retinted]. |
| G5 | Hero ultimates (one per hero, level 6) | One rank only, a long cooldown (paladin 240 s), huge effect (summon, area stun, revive, global heal). | Per-champion ultimate in data. |
| G6 | Hero experience, level-up, skill points | Levels 1-10 at 200/500/900/1400/2000/2700/3500/4400/5400 experience; one skill point per level (ultimate only at 6+). | Same table, new names. |

### Neutral world

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| C1 | Creep camps, easy to hard (about 20 kinds, levels 1-10 plus bosses) | Stand in a camp, attack anything that comes near, return to the camp spot when left; asleep at night for some; drop gold, items and experience; heroes get 80% of normal XP at level 1 falling to 0 at level 5; (memory for camp levels and sleep set). | **Wild camps**: [`wolf`, `boar`, `spider`, `crab`, `snake`, `wasp_swarm`, `giant_beetle`, `scorpion`, `yeti`, `stone_golem`, `wyrm`, `sand_worm`, `ice_elemental`, `ghost_pirate`, `treasure_mimic`, `snapping_clam`]. |
| C2 | Mercenary camps and item merchants | Hire a neutral unit for gold from a camp that restocks; merchants sell potions and scrolls; a few sell magic gear; stock refills on a timer (memory). | **Wayside stalls** [`market_stall`] with ours as hire lists: [`h_critter`, `s_cowboy`]. |
| C3 | Healing fountains, wells | Heal units near it for a rate (memory). | **Spring well** [`well`, `fountain`]. |
| C4 | Boss creeps and campaign final bosses | Huge HP, summons or aoe, a set arena, an item or key for winning (memory). | **Boss champions** [`spider_queen`, `dragon_red`, `armoured_ogre`]; keep their pattern list. |
| C5 | Critters and wandering animals | Wander; give nothing or a little; some provide a heal (memory). | **Dust critters** [`bird`, `rat`, `fish`]. |

## 6. Goals and achievements

Win: destroy all enemy structures (skirmish) or finish a chapter's goals. Lose: all structures fall, or a required hero or target dies.

Achievement kinds:
1. Win a skirmish against an easy bot.
2. Win against an insane bot.
3. Win with each of the four sides.
4. Win before ten minutes.
5. Win without losing a hero.
6. Reach the food cap of 100.
7. Reach hero level 10.
8. Reach hero level 6 (ultimate).
9. Clear every camp on a map.
10. Win while staying in the lowest upkeep tier.
11. Win while in the highest tier.
12. Hire a unit from a stall.
13. Expand to a second mine.
14. Take down a boss camp.
15. Revive a hero from the altar.
16. Win a team game with a bot ally.
17. Finish a chapter without losing a hero.
18. Finish a chapter in under half the usual time.
19. Finish all chapters of one side.
20. Finish all 37 chapters.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, studio, world, places, factions and unit names | The four factions above; own invented world; names in section 5 |
| All heroes, named characters, story, campaign plot, voice lines | Own champions (G rows) and own short story; own voices |
| The four races' looks (human, orc, undead, elf), buildings and icons | Our models by faction; own icons |
| All spell names (e.g. storm, polymorph-type, bloodlust-type, cannibalize) | Generic words allowed; own names for signature ones |
| Specific missions, maps, creep camp placements and item lists | Style, rules and counts only; own missions |
| Music, cinematics, UI skin, fonts | Own loops, own UI |
| The unique building mechanics (blight, uprooting buildings, wisp-as-tree, acolyte summoning) | Kept as mechanics with new names and looks (see section 10 flag) |

Not-allowed list for a building agent: no unit, hero, spell, faction, place or character names from the original; no map, mission, camp layout, item list or tech tree copied; no sprites, sounds, music or voice; no real icons or HUD layout look.

## 8. Match against what we already have

**Base it would run on**: none of the two bases fits an RTS. There is no top-down scrolling view, no selecting, no orders, no cursor play outside sandbox screens, no group path finding, no worker economy, no fog of war, no minimap. Reusable: the PS1 renderer, data-driven creature traits (health, damage, speed, ranged bolts, windups, teleport), spawning pool, boss code (unused), the walking-sim A* bot, models, sounds, the level editor, the sandbox day clock, chest and trade UI pieces. So almost every row needs a new strategy base.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Angled scrolling camera | `cam.offset` straight above, no record uses it | 25 | Edge pan, zoom |
| M2 Minimap | none | 0 | New HUD layer |
| M3 Shroud and fog | none | 0 | Per-cell seen grid |
| M4 Click and box select | cursor stack in bag screen | 10 | World cursor, picking |
| M5 Control groups | none | 0 | Hotkey table |
| M6 Orders (move, attack-move, patrol, hold) | none | 0 | Order queue |
| M7 Right-click context | none | 0 | Context rules |
| M8 Group pathfinding | `game.cpp _map` A* bot only | 25 | Reuse for unit groups |
| M9 Gold and lumber gathering | pickups, mining | 10 | Worker loop to a depot |
| M10 Food cap | none | 0 | Counter |
| M11 Upkeep tiers | none | 0 | Income multiplier by food |
| M12 Costs, build times, queues | crafting recipes | 15 | Production queues |
| M13 Tech tree and tiers | recipe unlocks | 10 | Building prerequisites |
| M14 Worker-built buildings | placing blocks | 15 | Footprint placement |
| M15 Side building rules (blight, uproot, wisp, auto-mine) | none | 0 | Per-faction rules |
| M16 Attack and armour type table | armour percent only | 15 | Multiplier table |
| M17 Armour formula | armour points x 4% | 30 | Switch formula |
| M18 Range and cooldown | melee 0.45 s, ranged `reload` | 40 | Per-unit values |
| M19 Splash and friendly fire | `area` attack | 45 | Tune |
| M20 Air versus ground | flyers (dragon, bats) | 15 | Target flags |
| M21 Spells, mana, cooldowns, auto-cast | teleport, area attack | 15 | Spell table |
| M22 Auras and timed buffs | none | 0 | Radius check |
| M23 Summons with timers | none | 10 | Timed spawns |
| M24 Hero levels 1-10 and skill points | player xp level and bar | 20 | Per-hero xp |
| M25 Hero revive at altar | death bundle and wake at bed | 20 | Price, timer |
| M26 Hero inventory of 6 | 36-slot sandbox inventory | 25 | Per-hero slots |
| M27 Item drops and pickups | drops, pickups | 35 | Item table |
| M28 Neutral camps, sleep at night, return home | spawn pool, `leaves_at_dawn` | 25 | Placed camps with leash |
| M29 Mercenary camps and shops | villager trade list | 20 | Stock and restock |
| M30 Day and night clock | sandbox `_day` clock | 40 | Add to strategy base |
| M31 Sight by day and night | notice 16 m | 25 | Per-unit sight |
| M32 High-ground miss chance | none | 0 | Height compare |
| M33 Upgrades (3 levels) | tool tiers | 10 | Research table |
| M34 Resource bar and command card | HUD bars | 20 | New panels |
| M35 Campaign chapters and triggers | level chain `next` | 10 | Trigger system |
| M36 Carry-over of hero between chapters | save of bag | 25 | Hero save |
| M37 Mid-mission save and load | sandbox save | 25 | Save unit lists |
| M38 Terrain: ramps, cliffs, trees, destructibles | ground sheet, level boxes | 20 | Height and tree tiles |
| M39 Hero abilities auto-cast and targeting | none | 5 | Ability UI |
| M40 Sounds (hit, die, alert, level_up) | sound ids | 70 | A few new |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| P1 Opponent bot | sandbox bot goal loop | 10 | Build-order script |
| P2 Ally bot | tamed pet | 10 | Ally orders |
| P3 Campaign scripted AI | none | 5 | Wave timers |
| H1 Peasant worker | `h_builder` model | 15 | Gather loop |
| H2 Footman melee | hostile melee | 55 | Data; Defend ability extra |
| H3 Rifleman ranged | `skeleton_warrior` ranged | 40 | Data |
| H4 Heavy cavalry | hostile melee | 45 | Data |
| H5 Healer | none | 10 | Heal auto-cast |
| H6 Slow/invis/polymorph caster | teleport only | 10 | Spells |
| H7 Mortar | ranged creature | 25 | Splash artillery |
| H8 Siege engine | none | 10 | Hits buildings |
| H9 Air hammer rider | dragon code | 25 | Flyer |
| H10 Scout flyer | flyer set | 25 | |
| H11 Water summon | none | 10 | Timed |
| H12 Buildings (towers, farms) | house models | 25 | Own as units |
| O1 Peon | model only | 15 | |
| O2 Grunt | hostile melee | 55 | |
| O3 Troll thrower | ranged | 40 | Regeneration |
| O4 Raider ensnare | none | 10 | Root |
| O5 Kodo drum aura | none | 5 | Aura |
| O6 Shaman buff | none | 10 | |
| O7 Wards | none | 15 | |
| O8 Ethereal healer | none | 5 | |
| O9 Demolisher | none | 10 | |
| O10 Wind Rider bomber | flyer | 20 | |
| O11 Batrider mana burn | flyer | 15 | |
| O12 Tauren slam | `attacks` area | 40 | |
| O13 Wolf and ward summons | none | 15 | |
| U1 Acolyte | none | 5 | |
| U2 Ghoul and cannibalize | hostile melee | 40 | Corpse heal |
| U3 Web and burrow | `climb` | 15 | |
| U4 Stone-form flyer | flyer | 20 | |
| U5 Abomination plague | `area` attack | 35 | |
| U6 Corpse cart | none | 5 | |
| U7 Raise-dead caster | none | 5 | Corpse system |
| U8 Curse and possession | none | 5 | |
| U9 Frost wyrm | dragon code | 25 | |
| U10 Mana-drain flyer | none | 10 | |
| U11 Skeleton, mage, infernal | hostile, `ranged`, `area` | 35 | |
| U12 Statue to unit | none | 5 | |
| U13 Corpse side buildings | models | 25 | |
| N1 Wisp | none | 10 | |
| N2 Archer | `ranged` | 50 | |
| N3 Huntress glaive | `ranged` | 35 | |
| N4 Glaive thrower | none | 10 | |
| N5 Spell-immune dryad | none | 10 | |
| N6 Shape-shift druid | none | 5 | |
| N7 Bird druid cyclone | none | 5 | |
| N8 Hippogryph | flyer | 25 | |
| N9 Chimaera | dragon code | 25 | |
| N10 Taunt tank | hostile melee | 40 | Taunt |
| N11 Faerie dragon | none | 10 | |
| N12 Summons | none | 10 | |
| N13 Uprooting buildings | none | 0 | Walking buildings |
| G1 Tank hero | `boss` code | 20 | Hero data |
| G2 Nuker hero | `boss` code | 15 | |
| G3 Fighter hero | hostile melee | 25 | |
| G4 Summoner hero | none | 10 | |
| G5 Ultimates | none | 5 | |
| G6 Hero experience | xp orbs | 20 | |
| C1 Creep camps (levels, sleep, XP) | spawn pool, `burns_in_daylight` | 35 | Placed groups |
| C2 Mercenary and item stalls | trade list | 20 | |
| C3 Healing fountains | bed heal | 15 | |
| C4 Boss camps | boss code, dragon | 25 | |
| C5 Critters | `bird`, `rat`, `fish` | 60 | Passive wander |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Melee map for 2-12 | level editor, endless world | 15 | Symmetric map generator |
| F2 Ramp-gated main base | none | 10 | Height tiles |
| F3 Gold mine and tree fields per base | `ore_rock` model, trees | 15 | Node placement |
| F4 Expansion mine with guard camp | `notables` in worldgen | 20 | |
| F5 37 campaign chapters | level chain `next` | 15 | |
| F6 Chapter objectives and triggers | none | 0 | |
| F7 Pre-built enemy base | none | 0 | |
| F8 Hero-led squad missions | none | 5 | |
| F9 AI skill levels | `tune.json` | 25 | |
| F10 Map editor | level editor | 25 | Add tools |
| F11 Teams and free-for-all vs bots | none | 0 | |
| F12 Four asymmetric factions | creature and prop models | 55 | New data tables |
| F13 Campaign story and cinematics | none | 0 | |
| F14 Achievements | `achievements.cpp` | 55 | New counters |
| F15 Creature and unit models for all four sides | 52 creature models | 85 | Retint; about 8 new models |
| F16 Props: farms, towers, shops, fountains | 124 props, 112 level pieces | 85 | Retint |
| F17 Hero item set of 6-slot | `items.json` items | 30 | New table |

Counts: 40 mechanics + 65 AI + 17 features = 122 rows. At 80 or more: 2 of 122 (2%): F15 Creature and unit models, F16 Props and shops.

## 9. To build (everything under 80)

**Code**
1. **Strategy base** (a third game type): angled scrolling camera, world cursor with select and orders, shroud and fog, minimap, command card, unit table with HP, armour type, damage type, range, cooldown, food cost. Lifts M1-M8, M16-M20, M31, M34 and every unit row.
2. **Economy and production**: gold and lumber, workers, food cap, upkeep tiers, costs, queues, tech tiers, upgrades, placement. Lifts M9-M15, M33, F3, H1, O1, U1, N1.
3. **Group pathfinding and unit collision** for 100-unit armies. Lifts M8 and all unit rows.
4. **Hero system**: three heroes, levels 1-10, skill points, ultimates, auras, six-slot items, revive at an altar, carry-over between chapters. Lifts M22-M26, M36, M39, G1-G6, F17.
5. **Neutral world**: placed camps with sleep and leash, experience and drops, mercenary stalls and shops, fountains, day and night with sight change, high-ground miss chance. Lifts M27-M32, C1-C5.
6. **Opponent and ally bot** with build-order scripts, creeping routes, attack waves and difficulty levels. Lifts P1-P3, F9, F11.
7. **Spell and mode system**: mana, cooldowns, auto-cast, buffs, summons, shape-shifts, corpses, walking buildings, wards, ensnare, possess. Lifts M21-M23, H5-H11, O4-O13, U3-U12, N3-N13.
8. **Campaign shell and triggers**: chapters, objectives, briefings, save and load. Lifts F5-F8, F13, M35, M37.
9. **Map generator and editor tools**: symmetric maps, mines, camps, ramps. Lifts F1-F4, F10.

**Model / art**
- About 70 unit and building models for four factions; most come from the replacement column. New models: tracked mortar crawler, log catapult, drum-back boar, swollen puffball titan, bone cart, coal bear, stone sling cart.
- Terrain tiles for ramps, cliffs, trees and blight-like spreading ground.
- picture wanted: a symmetric four-start skirmish map from above with mines, ramps and camps.
- picture wanted: the command card layout and the hero panel with six item slots.
- picture wanted: the four factions side by side for colour and silhouette.

## 10. Not verified

- **Looked up**: Classic Battle.net legacy strategy pages (upkeep tiers and the 100 food cap; hero rules: level cap 10, experience table, hero limit 3, revive cost caps; the attack-armour table and the armour formula; day and night effects; unit stats for footman, grunt, ghoul, archer and the tank-support hero); warcraft.wiki.gg (four races, prologue plus four campaigns and chapter counts 5 + 9 + 8 + 8 + 7 = 37); Wikipedia (release 2002, modes, heroes and items, creeps). One search summary disagreed on the food cap (one review said 90); the official upkeep page says 100.
- **Still from memory (marked)**: gold mine amount 12,500, gold and lumber per trip, tree lumber 50, farm food 6, selection limit 12, ten control groups, worker costs, rifleman and knight stats, creep camp levels and sleep, mercenary stock rules, spell lists and costs, map sizes and counts, AI difficulty names and behaviour, campaign hero carry-over, campaign length.
- **Edition check**: the unit pages are from the expansion-era site, so units that exist only in the expansion (the blood mage, the spell breaker, dragonhawk and phoenix on the steady side, the troll berserker, the pandaren-style neutral heroes and the tavern) were left out; the expansion's armour table is not used. Mercenary camps and goblin laboratories are base-game (memory).
- **Not read**: Fandom, StrategyWiki, Liquipedia, Giant Bomb, speedrun.com.
- **Read in our project**: `library/titles/WHAT_WE_HAVE.md` only; no code opened.
- **Flagged for the owner**: the hero-and-creep loop, unit-based building (acolyte, wisp, uprooting trees) and corpse economy are the original's trademark; kept as mechanics with new faction looks and names. Section 5 lists 65 behaviour patterns (3 + 12 + 13 + 13 + 13 + 6 + 5).
- **Rows**: 122 rows in section 8. No web page addressed me.
