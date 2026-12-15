# Breakdown: Deep Rock Galactic (2020 full release, co-op for 1-4; the other three miners are AI)

Facts looked up on `deeprockgalactic.wiki.gg` (health, enemy, hazard, mission, mineral, overclock, Bosco and biome pages) and Wikipedia, 28 Nov 2026 (current game version, not the 2018 early access). Our project facts come from `library/titles/WHAT_WE_HAVE.md`.

## 1. Core idea

Four dwarf miners drop into a procedurally built, fully diggable cave, do one job (mine a quota, steal eggs, refine, escort a digger, kill giant bugs and so on), then fight their way back to a pod that waits for them while a never-ending bug swarm comes from the walls. Each of four classes brings tools that fix a different problem (light, climbing, building, heavy firepower), so the team only works when the roles meet. Darkness, tight tunnels, limited ammo and ceilings that open up are the pressure; carving your own path through rock is the freedom. What cannot be removed: the diggable cave, the four-role team, one objective plus a timed escape, limited ammo with a call-in resupply, and the swarm that scales with hazard level and player count.

## 2. Mechanics

Numbers in the table are looked up unless marked (memory).

| # | Mechanic | How it works |
|---|---|---|
| 1 | First-person view | All play is from the dwarf's eyes; a terrain scanner view is a separate hold-to-open screen. |
| 2 | Walk, sprint, jump | Run, sprint, jump up one block of rock; many weapons slow you or stop sprint while firing. Sprint and walk speeds not looked up (memory). |
| 3 | Pickaxe | Every dwarf has a melee pick that mines ore and rock walls and hits bugs; all four do the same damage with it. |
| 4 | Diggable terrain | Walls, floors and ceilings can be carved by pick, drills, explosives, plasma and a cutting tool; some walls are tougher (the Azure biome walls take two hits). |
| 5 | Procedural caves | Every mission builds a new cave of linked chambers and tunnels. The player picks one of 3 lengths and 3 complexities; the cave is shaped by one of 11 biomes. |
| 6 | Terrain scanner | Hold a key to open a 3D map of the cave around you; teammates show as class-coloured arrows, big ore as yellow pyramids, objectives, the pod and your waypoints appear. You cannot move while it is open. |
| 7 | Flares | Every dwarf throws light flares into dark rock (the flare kind depends on class: high-intensity for gunner and scout, medium for driller and engineer). Count, regrowth and radius not looked up (memory: about 15 carried, slow regrowth). |
| 8 | Class traversal tools | Scout: grappling hook to almost anywhere. Gunner: zipline launcher across gaps and slopes. Driller: drills dig a private tunnel. Engineer: platform gun puts floating platforms (platform count and cooldown from memory). |
| 9 | Four classes, six weapons each | Scout, Engineer, Gunner, Driller. Each has 3 primary and 3 secondary weapon choices (for example rifles, shotgun and crossbow for the scout; minigun, autocannon and guided rockets for the gunner; flame, frost and sludge for the driller). |
| 10 | Weapon mods | Five tiers of upgrades per weapon, unlocked at class levels 0/4/8/12/16 (primary) and 0/6/10/14/18 (secondary); weapon licences at levels 10 and 18 (primary) and 15 and 21 (secondary). |
| 11 | Overclocks | 160 weapon overclocks; each fits one weapon and is clean (pure boost), balanced (boost plus an equal penalty) or unstable (huge boost, heavy drawback); unlocked after a first promotion; crafted from random cores, credits and three minerals (examples cost 7,000-9,000 credits plus minerals). |
| 12 | Limited ammo | Each weapon has a carried reserve that does not refill by itself; a weapon fires once, automatically or after a charge; selected weapons wait 0.5 s before firing (one exception). |
| 13 | Supply drop | A dwarf spends red wall mineral (Nitra) to call a resupply pod that refills ammo and health; each call costs a set amount; the pod lands near the caller. Cost amount from memory (about 80 Nitra, rising). |
| 14 | Health and shield | A dwarf has 110 health and 25 shield (armour mods change that: shield 30, health 130, and the best build reaches 200 health). Shield regrows at 3 a second after 5.5 s without damage. |
| 15 | Health regrowth | Under 15% health (10% at hazard 5) after 10 s untouched you regain 1 health every 0.5 s up to that line only; red sugar crystals and resupply heal more. |
| 16 | Downed and revive | At 0 health you are downed; a teammate holds the use key for 6 s to revive; revive health is 60%, 50%, 40%, 20%, 10% of maximum at hazard 1-5. Bleed-out timer not found (memory). |
| 17 | Drone revive (Bosco) | A little drone revives a downed solo or team member for 40% health at any hazard; it starts with 2 charges; if you go down with none left the mission fails. It also mines on command, carries big finds, lights places for 20 s and can carry rockets (120 explosive damage, 2.5 m radius). |
| 18 | Hazard levels | Five standard levels (low risk, challenging, dangerous, extreme, lethal) plus three deep-dive levels 3.5, 4.5, 5.5. Each raises the reward bonus (+25%, +50%, +75%, +100%, +133%), enemy damage (0.5x up to 2.8x solo, 3.4x with 4), attack rate (0.8x to 1.5x), projectile speed, move speed (0.8x to 1.15x), enemy count, and resistance. |
| 19 | Player-count scaling | More players = more enemies, more damage, more resistance; solo gets a small extra spawn rate to make up for no teammates. |
| 20 | Mission types | Ten: mining quota (200-400 Morkite into a mule robot), egg hunt (4-8 eggs), on-site refining (3 wells), salvage (2-3 broken minis), point extraction (7-10 blue crystals), escort (a drilling machine through 1-2 refuels), elimination (2-3 giant bugs), industrial sabotage (2 power stations then a data rack), deep scan (3-5 resonance scans), heavy extraction (3-4 resin masses). |
| 21 | Secondary objectives | Each mission offers extra tasks (8-10 options per type): collect fossils (about 10), flowers, mushrooms, a hollow-ore field (about 35 chunks), kill ceiling creatures, smash small egg clutches, kill rare critters; they pay credits and experience. |
| 22 | Escape timer | After the primary is finished the pod arrives; the team has about 5 minutes (3 min for refining and point extraction; 2 min hold for salvage) to reach it; reaching it is mandatory to bank rewards. |
| 23 | Warnings and anomalies | A mission can carry up to 2 warnings (bad, raise the bonus 15% to 50%) and 1 anomaly (good or neutral). 18 warnings (cave leech cluster, exploder infestation, lethal enemies, low oxygen, mactera plague, regrowing bugs, rival presence, swarm of swarmers, duck and cover, haunted cave and others) and 10 anomalies (double XP, low gravity, rich atmosphere +50% speed, volatile guts, gold rush, mineral mania, golden bugs, critical weakness, secret secondary, blood sugar). |
| 24 | Swarm director | Enemies come in waves, announced by the base voice; most burst out of cave walls and climb walls and ceilings; counts follow hazard and player count; periodic pack rushes (exploders, swarmers) when a warning says so. Wave timings not looked up (memory). |
| 25 | Weak spots and armour | Heads take double damage; special bulbs, abdomens and tails triple; armour plates take zero damage until shot off, then the part takes full damage. Area, damage-over-time and spray damage get no weak-spot bonus. |
| 26 | Damage kinds | Fire, frost (3x damage when frozen on some), explosive, electricity, corrosive (acid), piercing, melee, typeless; each enemy has per-kind resistances. Ignite kills rival machines outright. |
| 27 | Status effects | Burning, freezing, electrocution, fear (enemies flee), stun, slow, goo, rockpox infection from the outbreak enemies; boss and large enemies resist some. |
| 28 | Darkness and light | Caves are dark; flares, weapon lights and a drone light show the way; some biomes have natural glow; some hazards (leech, hidden pit jaws) wait in the dark. |
| 29 | Biome hazards | 11 biomes with their own rules: purple crystals blocking sight, electric crystals, salt stalactites that crush small bugs, toxic spore vapours, radioactive deposits, sub-zero blizzards needing temperature care, invasive vines, glowing plants, lava geysers and earthquakes, sandstorms, bone bridges. |
| 30 | Low oxygen | A warning makes air toxic: an oxygen meter drains, suffocation damage when empty. |
| 31 | Friendly fire | Explosions, fire, grenades and drilling hit teammates (a 10% base friendly-fire share on drone rockets, more at higher hazard). |
| 32 | Fall damage | Falls from a height hurt; low gravity anomaly makes falls safer. Distance threshold not looked up (memory). |
| 33 | Resources | Credits and experience from missions; seven crafting minerals (bismor, croppa, enor pearl, jadiz, magnite, umanite, rare phazyonite) used for upgrades and overclocks; Nitra for resupply; red sugar for healing; gold and rare gems for credits; beer ingredients. |
| 34 | Class levels and promotion | Class rank up to 25, then promotion resets to 1 and grants a badge, perk points and unlocks overclocks. |
| 35 | Perks | Unlocked by challenges; faster running and similar; a perk loadout (active perks) is picked before a drop and reset between deep dive missions. |
| 36 | Deep dive | A weekly three-mission chain, two objectives each (six in all); normal runs hazard 3-3.5 with 2 warnings, the elite runs hazard 4.5-5.5 with 2-3; gear, ammo and health carry over between missions; pays 15,750 XP and credits (normal) or 20,250 (elite) and cores; refreshed every Thursday. |
| 37 | Hub station | A space rig between drops: choose mission on a terminal, forge to craft, a bar for buffs from beer (they carry through deep dive missions), a shooting range, cosmetics, a mule robot. |
| 38 | Rock-and-stone callouts and ping | Voice shouts, laser-pointer waypoints and short lines keep four players together; lines are shouted for revive, ore, danger. |
| 39 | Seasons and cosmetics | A free seasonal track with rewards and a store of cosmetics; no gameplay power. |
| 40 | Mission fail and success | Success: primary done and all (or enough) dwarves in the pod; fail: the whole team down, no drone charges left, or the pod leaves without a team. Rewards pay per mission only on exit. |

## 3. Themes and features

- A grimy, jokey blue-collar space-mining company; four dwarf engineers; huge alien bugs; humour and chants.
- Eleven underground biomes, each with a different colour, danger and creature mix.
- Pure co-op, no player-versus-player; solo is supported with the drone.
- Weekly deep dives, weekly assignments, seasonal events (meteors, rockpox outbreak, core stones, bone collectors).
- Unlock and customise loop: classes, weapons, overclocks, perks, cosmetics.
- Mood: dark, loud, dusty, with a big swarm that always comes from outside the light.

## 4. Level layout and count

- Every cave is built at run time. Layout style: a chain of big chambers joined by narrow tunnels, vertical shafts and open caverns, with a starting pod chamber, mineral clusters, one or more objective locations and a long walk back; the player digs shortcuts at will.
- Counts: 11 biomes (plus a tutorial cave not counted); 10 mission types; 3 lengths; 3 complexities (so 9 size settings); 5 hazard levels plus 3 deep-dive levels; 3 missions in a deep dive.
- Length: the page gives only the escape windows (about 3-5 min); a full mission runs about 15-25 min (memory).
- Progress: no map unlocks; you pick any mission from a rotating list; bigger rewards at higher hazard and deep dives.
- Never copied: any named biome, any hand-made cave or the exact objectives chain; we record only kinds and rules.

## 5. Everything with AI

Health from the wiki is base health (rises with hazard and players). "Notices" = how it finds you. Replacements keep the behaviours and change the look; the original's bug look becomes non-bug creatures.

### The three AI miners (the other players)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| B1 | Teammate driller | Digs side tunnels to flank and to reach ore; stays within about 25 m of the group; uses a heavy weapon (flame, frost); revives downed dwarves within 3 s of seeing them; shouts when ore found. | **Mole-miner bot** (new model: stocky digger, orange hard hat, stubby drill; the `h_` and `s_` people bodies are streamer presets and are not reused): follows the leader, digs towards objectives. |
| B2 | Teammate engineer | Builds platforms and turrets at choke points; uses a shotgun and grenade launcher; carries the objective item if the others are busy. | **Tinker bot** (new model: lean builder, tool belt, goggles): places block ramps and a torch stand, reloads allies. |
| B3 | Teammate gunner | Stays in front and kills swarms; sets a zipline on request; revives; keeps 30-60% ammo reserve. | **Heavy bot** (new model: broad armoured gunner, ammo drum): walks point; fires on anything within 20 m. |
| B4 | Teammate scout | Lights dark areas with flares first; climbs to high ore with a grapple; kills flyers; scouts ahead up to 40 m and calls out enemies. | **Spotter bot** (new model: slim climber, rope coil, lamp helmet): climbs rope or grapple points, throws light, aims at flyers. |

The bot rules, for any class: follow the human within 20 m; pick the goal's next step from a mission list; mine ore it sees within 8 m if the quota is not met; fight enemies within 25 m; revive any downed dwarf first; call a resupply when its ammo is under 25% and the team has red mineral; run to the pod when the escape starts; never dig directly under the human.

### Enemies and creatures (grouped by behaviour pattern)

Patterns: P1 swarm rusher, P2 wall climber, P3 suicide exploder, P4 arc spitter, P5 slow web caster, P6 heavy melee with armour, P7 shielded or armoured guard, P8 stalker sprinter, P9 tail stinger at range, P10 buffer of others, P11 giant exploder-boss, P12 egg or nest spawner, P13 flying shooter, P14 flying grabber, P15 ceiling grabber (stationary), P16 stationary ranged plant, P17 roller charger, P18 fleeing loot carrier, P19 shock flocker (flying swarm), P20 rival machine, P21 relentless invulnerable chaser, P22 boss with regrowing shell, P23 healing-pod boss, P24 ally drone, P25 passive critter.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Spawn (5 hp) and Swarmer (12 hp), the numerous small bugs (P1) | Burst from walls in groups; fast; bite for small damage; climb walls and ceilings; very light. | **Skitter** [`rat`, dust grey]: knee-high pear-bodied scuttlers; groups of 6-12; wall climbers (data `climb`). |
| E2 | Grunt (90 hp), the standard front liner (P2) | Notices by wall movement within about 16 m; climbs walls; melee swipe; armoured legs and body; staggers on heavy hits. | **Cave goblin** [`goblin`, rock-brown]: hunched, long arms, climbs walls, swings both fists. |
| E3 | Grunt Slasher (148 hp) | Tougher melee grunt with explosion resistance; faster swipe. | **Blade imp** [`imp`, ash-grey]: wiry, bone blades on forearms. |
| E4 | Grunt Guard (270 hp) (P7) | Plated body, resists fire, frost, explosives and acid; attacks from the front; weak at the rear. | **Slab guard** [`haunted_armour`, moss]: empty plate suit with a slab. |
| E5 | Exploder (20 hp) (P3) | Runs at you and detonates on contact; weak to melee, with a melee resistance penalty; pack rushes with a warning. | **Puffbomb** [`spore_puff`]: round warty puffball that rolls in and bursts (data attack `area`, `self_destruct`, windup 0.6 s). |
| E6 | Acid Spitter (120 hp) (P4) | Stays at range, spits an acid blob on an arc that leaves a puddle; some electricity resistance. | **Thorn spitter** [`cactus_creature`]: flings a green gel glob on an arc; ranged 6-11 m. |
| E7 | Web Spitter (39.9 hp) (P5) | Ranged; shoots a web blob that slows the player for a few seconds (memory); weak and fragile. | **Mold lobber** [`mushroom_walker`]: lobs sticky grey strands that slow you (our status `snare`). |
| E8 | Septic Spreader (270 hp) | Walks with a sac that is a weak point; when it pops it leaves a poison cloud (memory). | **Gasbag walker** [`slime`, sickly green]: a swollen sack on its back; bursts into poison. |
| E9 | Stalker (360 hp) (P8) | Fast, comes from behind in the dark, takes extra melee damage; resists electricity. | **Night hound** [`shadow_hound`]: gaunt, black, fast, bites from the side. |
| E10 | Stingtail (400 hp) (P9) | Tail flings a spike at range; resists fire and explosives, weak to electricity and piercing; weak spots mouth and back. | **Spine whip** [`lamplight`]: eyeless beast with a long barbed tail that flicks a thorn. |
| E11 | Sentinel (450 hp) | Mid-tier melee with a back weak spot, no resistances. | **Bound shambler** [`wrapped_shambler`]: slow, wide swings. |
| E12 | Menace (700 hp, head 100) | Disruptive large bug with a weak head and side sacs; armoured back and chest. | **Pit yeti** [`yeti`, cave-white]: charges and roars; weak head. |
| E13 | Praetorian (750 hp) (P6) | Heavy; front armour plates; acid spray at close range and a stomp; resists piercing. | **Plate brute** [`orc_brute`]: armoured front, swings a bone club and spits acid. |
| E14 | Warden (800 hp) (P10) | Large; head and rear bulb weak (triple damage on bulb); buffs or heals nearby bugs with a pulse (memory). | **Hum idol** [`stone_golem`]: glowing back bulb; pulse every 6 s speeds nearby creatures. |
| E15 | Oppressor (900 hp) | Very heavy; resists most damage; weak to acid and melee; slams. | **Gate ogre** [`armoured_ogre`]: huge, slow; resists blows. |
| E16 | Bulk Detonator (4,000 hp) (P11) | Huge; explosive-resistant; bulbs take triple damage and explode when popped; walks at you. | **Boiler golem** [`mech_walker`]: vents bright bulbs; each pop blasts nearby (data `area` attack). |
| E17 | Brood Nexus (1,800 hp, eyes 300 each) (P12) | Fixed; eyes take double damage; spawns smaller bugs while alive. | **Hatch tree** [`carnivorous_plant`, scaled x3]: stationary; pods spawn skitters. |
| E18 | Dreadnought (5,000 hp + 1,700 shell) (P22) | Boss, regenerating shell, back weak only once the shell is broken; slams, spits; objective of elimination missions. | **Hollow wyrm** [`wyrm`, scaled x2]: shell regrows after a pause. |
| E19 | Dreadnought Arbalest / Lacerator / Hiveguard (4,500-5,000 hp) | Armoured boss variants with ranged bolts, slashes, or spawn pods (Hiveguard has protrusions at 200 hp each). | **Ridge titan** [`yeti`, x2.5], **Spike titan** [`mech_walker`], **Pod titan** [`armoured_ogre`, x2]. |
| E20 | Mactera Spawn (223 hp) (P13) | Flies in; shoots a ranged bolt while airborne; abdomen triple damage, weak to melee. | **Dusk bat** [`bat`]: flies at 6-10 m and spits a pellet. |
| E21 | Mactera Tri-Jaw (350 hp) | Same pattern, larger; abdomen triple. | **Glide ray** [`tiny_ufo`, matte]: flat gliding thing, three-way pellet. |
| E22 | Mactera Grabber (500 hp) (P14) | Grabs a dwarf and carries them away from the team; weak abdomen tip. | **Snatcher** [`wraith`, brown]: swoops, carries the player 6 m, then drops. |
| E23 | Mactera Brundle (600 hp) | Armoured underside is weak; tougher flyer. | **Slate gargoyle** [`gargoyle`]: armour on the back, weak underside. |
| E24 | Mactera Goo Bomber (800 hp) | Drops goo bombs; sacs 50 hp each take triple damage. | **Pod drifter** [`hover_mine`, wet green]: floating, drops sticky pods. |
| E25 | Cave Leech (100 hp) (P15) | Hangs from the ceiling in the dark; fixed; its tentacle covers a 10 m radius with no depth limit; grabs a dwarf, lifts it, small tentacles damage once a second (about 5 to 68 by hazard and players); holds until it or you die; 10 s grace after revive; ignores pheromone lure and fear. | **Rafter tendril** (new model): dark root-like stalk hanging from the roof with a clawed end. |
| E26 | Spitball Infector (800 hp) and Barrage Infector (1,200 hp) (P16) | Stationary plant; shoots balls at players in view; barrage version fires bursts. | **Spore turret plant** [`carnivorous_plant`]: single and burst. |
| E27 | Q'ronar Shellback (450 hp) (P17) | Rolling mode: high-speed charge, launches off slopes, ram damage and knockback; standing mode: three acid globes (shootable); armour plates 30 and 70 hp; weak at eyes and tail tip (double); rolling resists explosive 80%, electric 100%. | **Boulder armadillo** (new model): stony ball that rolls, then stands. |
| E28 | Young Q'ronar (100 hp) | Small version in the salt biome. | **Pebble pup** [`snow_slider`, retinted]. |
| E29 | Nayaka Trawler (300 hp) | Separates an unaware dwarf from the team (pulls or drags, memory). | **Lure eel** [`snake`, black]: drags a lone player. |
| E30 | Huuli Hoarder (1,500 hp) (P18) | Passive; flees at x1.5 speed when dwarves are near, burrows after seconds unseen; carries 50-60 chunks (gold and two minerals; average about 110 units); 15% spawn chance. | **Hoard hog** [`boar`, gem-spotted]: runs and digs in; drops ore. |
| E31 | Loot Bug (100 hp) | Passive flier that drops resources on death. | **Gleam moth** [`bird`]. |
| E32 | Naedocyte Shocker and Hatchling (5 hp), Roe (120), Breeder (1,500) (P19, P12) | Jellyfish-like flyers flock and sting; breeder lays roe that hatches; shock damage. | **Spark swarm** [`fire_sprite`] x4; **Egg mother** [`floating_eye`]. |
| E33 | Korlok Sprout (550), Healing Pod (250), Tyrant-Weed boss (3,000) (P23) | A patch of plants; pods heal the boss; boss drops shards; fixed place. | **Thicket mother** [`carnivorous_plant`] + healing bulbs. |
| E34 | Lithophage (rockpox) variants: larva, exploder, grunt, spitter, praetorian, goo bomber (800), breeder (1,500), Corruptor (7,200 hp) | Same patterns as the normal bugs but tougher; inflict rockpox infection; yellow blisters take heavy damage; spikes must be cleaned. | Same models retinted rust and pink; **Husk heart** [`stone_golem`, pink] as boss. |
| E35 | Ossiran Scrab (65), Pit Jaw (560) (P16), Bone Collector (not hostile) | Scrab flies like a swarmer; pit jaw stationary, ambushes and grabs; collector flees when hurt. | **Bone bat** [`bat`], **Pit clam** [`snapping_clam`], **Dust scrapper** [`skeleton_warrior`]. |
| E36 | Rival machines: Shredder (35), Sniper Turret (300), Repulsion Turret (600), Burst Turret (750), Patrol Bot (900), Appendage (675), Prospector Drone (3,000), Nemesis (3,500) (P20) | Machines die fast under ignition; turrets guard an area; patrol bot walks a route; drone flies and carries data cells; Nemesis hunts. | `turret`, `hover_mine`, `robot_guard`, `security_drone`, `mech_walker`; all retinted gold. |
| E37 | Caretaker boss (5,500 hp, intakes 550) | Machine boss in sabotage; cannot be fully ignited; destroyed at intakes. | **Clockwork warden** [`reactor_core` + `mech_walker`]. |
| E38 | Xynarch Charge-Sucker (1,300), Core Spawn Crawler (280), Vartok Scalebramble (100), Flying Rock (250), Stabber Vine (300), Carnivorous Larva (10) | Event creatures: crawler comes from a corrupted stone; vine stabs at range; flying rock rams. | `alien_crawler`, `carnivorous_plant`, `hover_mine`, `rat`. |
| E39 | Haunted cave horror (P21) | Invulnerable; chases you all mission; slow; visible on the scanner as a dark orb. | **Pale shade** [`ghost`]: unkillable, drifts at 60% player speed. |
| E40 | Critters: Maggot (1), Bha Barnacle (25), Cave Cruiser (35), Gniffer (80), Fester Flea (80), Cave Vine (100), Cave Angel (100, carries a dwarf), Silicate Harvester (250) (P25) | Mostly passive or stationary; a few are mission kills; the angel lifts a dwarf. | `fish`, `crab`, `bird`, `jellyfish`, `snow_slider`, `goat`. |
| E41 | Bosco (the drone) (P24) | Follows, revives (2 charges), mines on a laser mark, lights and shoots. | **Bobber** [`tiny_ufo`]: hovering lamp, ally. |
| E42 | M.U.L.E. robot | Walks to the drop and waits; accepts ore; a mini version needs repair. | **Cart hound** [`wheel_sentry`]: ore deposit. |
| E43 | Mission control (voice) | Announces swarms, objective steps, time left; no body. | Voice lines only; **base operator** (new model: a face on a wall screen). |

## 6. Goals and achievements

- Win: finish the primary objective and have the team in the pod; lose: team down, drone out of revives, or pod missed.
- Longer goals: level a class to 25 and promote; unlock every weapon and mod; craft overclocks; clear a deep dive; earn seasonal rewards.

Achievement kinds (our words):
1. Finish a mission of each of the ten types.
2. Finish a mission at the top hazard.
3. Finish a deep dive.
4. Revive five teammates.
5. Survive a pack rush of exploders without a hit.
6. Mine a set amount of ore in one mission.
7. Find a rare critter and bank its loot.
8. Kill the first big boss bug.
9. Kill a flyer mid-air with a trap or a sniper shot.
10. Escape with all dwarves alive.
11. Use every class once.
12. Dig a straight tunnel of 60 blocks.
13. Light a dark chamber with only six flares.
14. Win a mission with every warning on.
15. Reach class rank 25 and promote.
16. Craft one unstable overclock.
17. Escape a ceiling grabber after being lifted.
18. Complete a mission alone.
19. Call a resupply while the team is down to the last 25% ammo.
20. Finish a mission without using the drone.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title and the company name | "Underhall Survey" (menu text in the record) |
| The word "dwarf" miners, the name of the planet and mine company | "tunnel crew", "Moonrock"; name data in the record |
| The catchphrase and chant (rock and stone) | A short crew call of our own, in `sounds.json` text and HUD messages |
| Glyphid, Mactera, Naedocyte, Q'ronar, Korlok, Ossiran, Lithophage and all other bug names | Our creature names in section 5 (`creatures.json` keys) |
| The classes (driller, engineer, gunner, scout) | Digger, builder, shooter, climber (keep the roles) |
| Bosco and Molly | Bobber, Cart hound |
| Named weapons, overclocks, mods | New data-driven weapon list by kind (rifle, shotgun, flame, frost, minigun) with our names |
| Specific biome names | Our own: Violet Hollow, Salt Cellar, Spore Marsh, Ember Vault and so on (`library` text) |
| Mission names and mineral names (Morkite, Nitra, Bismor and so on) | Ore kinds with our names in `items.json` |
| Music and voice lines | New audio only |
| Hub area, bar, cosmetics | A bunk room with our own props |

Not-allowed list for a building agent: no original names above; no original weapon lists, no original biome list or the mission list order, no original voice lines, no real brand beers; no layout copy.

## 8. Match against what we already have

Base: the **block sandbox** (voxel caves, mining, first person, creature AI, torch light, survival, fall damage); everything else is added.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 First person | `game.cpp look`, `hand.cpp` hand | 95 | Use as is |
| M2 Walk, sprint, jump | sandbox 4.3 m/s walk, jump 1.25 m | 60 | Add sprint multiplier |
| M3 Pickaxe | `sandbox.cpp _dig`, pick tiers | 85 | Data tuning; dig whole rock |
| M4 Diggable terrain | Mining plus area attack `breaks_blocks` | 40 | Weapons and charges that carve; rock hardness data |
| M5 Procedural caves | voxel caves and ore bands | 40 | A cave-chamber generator with biome palettes and a start pod |
| M6 Terrain scanner | none | 10 | A hold-to-open 3D map screen |
| M7 Flares | torches (place) and omni lights | 30 | Throwable light item that sticks |
| M8 Class tools | ladders only | 15 | Grapple, zipline, drill, platform items |
| M9 Four classes, six weapons each | bow and tools | 20 | Class data and a pick menu |
| M10 Weapon mods | none | 5 | Tiered data upgrades |
| M11 Overclocks | none | 5 | Data-only overclock list |
| M12 Limited ammo | bow arrows count | 30 | Reserve per weapon, no refill |
| M13 Supply drop | none | 10 | Call-in pod entity with ore cost |
| M14 Health and shield | health 20 points, no shield | 40 | Rebuild as 110/25 with regen delays |
| M15 Health regrowth | heal at 18 hunger | 25 | Under-line regrowth rule |
| M16 Down and revive | KNOCKED OUT then wake | 25 | Team revive hold, revive health |
| M17 Drone revive | none | 5 | Ally drone entity |
| M18 Hazard levels | creature traits are data | 40 | Multipliers in the record |
| M19 Player-count scaling | none | 10 | Count based multipliers |
| M20 Mission types | none | 5 | Ten objective types as data |
| M21 Secondary objectives | achievements list | 10 | Per mission extra tasks |
| M22 Escape timer | none | 10 | Pod entity with timer |
| M23 Warnings and anomalies | none | 10 | Modifier data table |
| M24 Swarm director | spawning every 2 s from pools | 35 | Waves, announce, burst spawn from walls |
| M25 Weak spots and armour | none | 5 | Hit zones on creatures |
| M26 Damage kinds | none | 5 | Resist table |
| M27 Status effects | burning flame boxes | 15 | Status system |
| M28 Darkness and light | light level 0-15 | 80 | Tune values |
| M29 Biome hazards | lava harm | 30 | Per biome rule set |
| M30 Low oxygen | none | 0 | Meter and drain |
| M31 Friendly fire | area attack hits all | 50 | Enable for player attacks |
| M32 Fall damage | drop damage floor(drop - 2.5) | 90 | Tune the threshold |
| M33 Resources | ores by depth, xp | 60 | New ore kinds, resupply mineral |
| M34 Class levels and promotion | experience levels | 30 | Per class ranks and reset |
| M35 Perks | none | 5 | Perk data |
| M36 Deep dive | level chain `next` (walking sim) | 15 | Chain of caves in the sandbox |
| M37 Hub station | main menu | 5 | A walkable hub scene |
| M38 Callouts and ping | sounds only | 10 | Waypoint and shout |
| M39 Seasons and cosmetics | none | 0 | Skip |
| M40 Mission fail and success | none | 10 | Mission rules object |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| B1-B4 Bot teammates | `sandbox_bot.cpp` plus pets | 15 | Four role bots that revive and follow |
| E1 Skitter swarm | hostile creature data, `rat` | 70 | Groups, speed data, wall spawn |
| E2 Cave goblin grunt | `giant_beetle` climber data | 75 | Copy trait set to `goblin` |
| E3 Blade imp | hostile data | 80 | Tuning |
| E4 Slab guard | armour as data? creatures have none | 40 | Add per-part armour |
| E5 Puffbomb | `boomer` area attack | 85 | `area`, `self_destruct` |
| E6 Thorn spitter | ranged `skeleton_warrior` bolts | 60 | Arc bolt leaving a puddle |
| E7 Mold lobber | ranged | 50 | Add slow status |
| E8 Gasbag walker | area on death | 55 | Gas cloud |
| E9 Night hound | `shadow_hound` pack | 85 | Retint |
| E10 Spine whip | ranged | 70 | Tune reload |
| E11 Bound shambler | hostile | 85 | Data |
| E12 Pit yeti | hostile | 80 | Data |
| E13 Plate brute | hostile, attacks | 55 | Plate hit zones |
| E14 Hum idol | none | 20 | Buff pulse on others |
| E15 Gate ogre | hostile | 75 | Data |
| E16 Boiler golem | area attack | 45 | Weak-spot bulbs |
| E17 Hatch tree | none (static spawn) | 25 | Spawner creature |
| E18 Hollow wyrm | `_boss` code, no creature | 40 | Shell regrow |
| E19 Titan variants | `_boss` slam and volley | 45 | Per variant data |
| E20-E24 Mactera kinds | `dragon` flyer only | 20 | Small flyer motion, ranged flyers |
| E22 Snatcher carry | none | 5 | Grab and carry |
| E25 Rafter tendril | none | 5 | Ceiling grab |
| E26 Spore turret plant | ranged static | 55 | Static ranged creature |
| E27 Boulder armadillo | none | 10 | Rolling charge |
| E28 Pebble pup | passive/hostile | 70 | Data |
| E29 Lure eel | none | 5 | Drag |
| E30 Hoard hog | passive flee, drops | 65 | Burrow vanish |
| E31 Gleam moth | passive | 70 | Data |
| E32 Spark swarm | flyer | 25 | Flock, sting |
| E33 Thicket mother | none | 10 | Healing boss |
| E34 Rockpox variants | none | 15 | Status and blisters |
| E35 Ossiran group | pit clam static | 30 | Ambush grab |
| E36 Rival machines | turret models | 25 | Ignite-kill rule |
| E37 Clockwork warden | `_boss` | 30 | Boss data |
| E38 Event creatures | partial | 25 | Data |
| E39 Pale shade | none | 10 | Invulnerable chaser |
| E40 Critters | passive wanderers | 80 | Data |
| E41 Bobber ally drone | pet follow | 20 | Flyer pet with revive |
| E42 Cart hound | none | 5 | Ore deposit |
| E43 Base operator voice | messages | 25 | Voice lines in data |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Cave chamber layout | caves exist | 35 | Chamber generator |
| F2 11 biomes | six template biomes | 25 | New palettes |
| F3 10 mission types | none | 5 | Data objectives |
| F4 3 lengths x 3 complexities | none | 5 | Parameters |
| F5 Hazard 1-5 plus deep | none | 20 | Multiplier table |
| F6 Drop pod start | spawn point | 25 | Pod entity |
| F7 Hub | menu | 5 | Scene |
| F8 Weekly deep dive | none | 5 | Fixed seed chain |
| F9 Co-op 1-4 with AI | none | 5 | Bots |
| F10 Save and progress | sandbox save | 45 | Classes and unlocks added |
| F11 HUD bars | hearts, hunger | 40 | New bars |
| F12 Sound set | 54 ids | 55 | New cave sounds |

Counts: 40 mechanics rows, 41 AI rows (B1-B4 as one row, E1-E43 with E20-E24 as two rows), 12 feature rows = about 93 total. At 80 or more: mechanics 4 (M1, M3, M28, M32), AI 6 (E3, E5, E9, E11, E12, E40), features 0. Total 10 of about 93 = 11%.

## 9. To build (everything under 80)

Code:
1. Mission rules and objectives (lifts M20, M21, M22, M36, M40, F3, F4, F6, F8): objective types as data, pod and timer.
2. Deformable caves with chamber generation and biome palettes (M4, M5, M29, F1, F2).
3. Squad system: three AI role bots with revive, plus drone (B1-B4, E41, M16, M17, M19, F9).
4. Swarm director: waves, wall bursts, announcements (M24, E1, E17, F5, M18, M23).
5. Hit zones, armour plates and damage kinds with statuses (M25, M26, M27, E4, E13, E16, E36).
6. Flyers and grabbers: flying AI, carry, ceiling grab, roll charge, drag (E20-E24, E22, E25, E27, E29).
7. Class tools: grapple, zipline, platform, drill, flare, scanner screen (M6, M7, M8).
8. Ammo reserves, resupply pod, health and shield rework (M11-M15).
9. Weapon mods, overclocks, perks, class ranks (M9, M10, M34, M35).
10. Boss shell and healing-bulb bosses (E18, E19, E33, E34, E37).

Model / art:
- New: Rafter tendril, Boulder armadillo, Glintstone drops, the pod, the cart hound, scanner screen, flares, drills.
- Retints of existing models per section 5.
- picture wanted: a dark cave chamber in blocky style showing the pod and glowing ore for the biome palettes.
- picture wanted: the hub bunk room.

## 10. Not verified

- Looked up (site names): `deeprockgalactic.wiki.gg` (enemies, mission types, hazard levels, biomes, health, Bosco, minerals, anomaly and warning lists, weapons, overclocks, deep dive, Cave Leech, Huuli Hoarder, Shellback, Glyphid, Mactera), Wikipedia.
- The wiki gives five standard hazard levels, Wikipedia says six hazard settings; I used the wiki.
- Still from memory: sprint and walk speeds, flare count, resupply cost, fall threshold, bleed-out time, platform gun limits, web-spitter slow, septic spreader cloud, warden buff, wave timing, mission length of 15-25 minutes.
- Class stats and grenades were not on the class page (not looked up elsewhere).
- Read in our project: only `WHAT_WE_HAVE.md`.
- Owner decision flag: the glow-lamp roaming "haunted" invulnerable chaser pattern and the ceiling grabber are signature mechanics; kept, look and name changed.
