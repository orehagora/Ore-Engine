# Breakdown: Destiny 2 (2017 launch edition, co-op and competitive; fireteam members and opponents are AI)

Facts came from Wikipedia (Destiny 2) and Destinypedia (main page), plus search summaries (Bungie news, Game Informer). Detailed numbers (damage, cooldowns, health) were not reachable on those pages, so they are marked "(memory)".
Edition: the September 2017 base game only. Excluded because they came later: Curse of Osiris (Mercury, level cap 25, Light cap 330), Warmind (Mars), Forsaken (Scorn, dungeons), seasons, armour 2.0, subclass trees, Stasis, Strand, new weapon slot changes. Launch had Hunter, Titan, Warlock with 3 subclasses each, 3 weapon slots, 4 destinations, and 4 enemy factions (all confirmed).

## 1. Core idea

A first-person shooter where a small team of "guardians" with recharging super powers fights through waves of alien factions, then shoots the boss for loot that raises their gear level. A session is: land on a destination, take a story mission or roam it for small events, queue a three-player mission with a boss, or a team shooter match, or the six-player raid. Loot drops randomly with a rarity colour and a number; the chase for better numbers is the engine. Cannot be removed: gun feel with three weapon slots, rechargeable abilities (super, grenade, melee, class), regenerating health and shield, enemy ranks that all die to bullets, boss loot and a gear number.

## 2. Mechanics

| # | Mechanic | How it works |
|---|---|---|
| M1 | First-person view | Eye view with a hip and an aimed (zoom) state; third person only in menus, towers and vehicles (memory). |
| M2 | Walk, sprint | Run at a fixed speed, sprint while not shooting (memory). |
| M3 | Jump | One jump with a class air move: Hunter triple jump, Titan lift, Warlock glide (memory); a hover at the top. |
| M4 | Crouch and slide | Crouch and a sprint-slide (memory). |
| M5 | Three weapon slots | Kinetic and energy (primary and some specials) and power (heavy), confirmed. Weapon kinds (memory): auto rifle, pulse, scout, hand cannon, sidearm, bow, SMG, shotgun, sniper, fusion, grenade launcher, rocket, sword (sword was at launch in this edition: unsure), linear fusion. |
| M6 | Shoot and reload | Hit-scan or fast projectile per gun; magazine, ammo reserve, a precision zone (head) with a multiplier of about 1.5x-3x (memory); kills drop ammo bricks. |
| M7 | Health, shield, regen | Health slowly returns after a few seconds without damage; no medkits for players (memory). |
| M8 | Super | Charges over time and by kills; unleashes a big class power for about 10-20 s (memory); 3 per class (confirmed: 9 supers). |
| M9 | Grenade | Short recharge; a thrown area effect (memory: damage, blinding, pulling, sticking). |
| M10 | Melee | Quick melee with a charge-up variant on some subclasses; recharge (memory). |
| M11 | Class ability | Dodge (Hunter), barricade (Titan), rift (Warlock); short recharge (memory). |
| M12 | Subclasses | 3 per class, 9 total (confirmed), elemental: solar, arc, void. |
| M13 | Loot and rarity | Gear drops as engrams that decrypt; rarity colours from common to exotic (memory); armour and weapons carry a Light number. |
| M14 | Level and Light | Launch: experience to level (cap 20 at launch, memory); Light level from gear decides endgame power (Light cap 305 at launch, memory; 330 later, confirmed as later). |
| M15 | Activities | Story missions, Patrol free-roam, public events, adventures, Lost Sectors, strikes (3 players, confirmed), a weekly harder Nightfall strike, the raid (6 players, confirmed), Crucible, Iron Banner, Trials of the Nine (all confirmed at launch or in launch year). |
| M16 | Crucible | 4 versus 4 at launch (confirmed); modes include Control, Clash, Supremacy (quickplay), Countdown and Survival (competitive) (confirmed). |
| M17 | Fireteam and matchmaking | Guided Games and fireteam finder-like lists (confirmed Guided Games); a fireteam is the group you play with, up to 6 in some activities. |
| M18 | Sparrow and vehicles | Sparrow vehicle on patrol; some activities have mounted turrets (memory). |
| M19 | Vendors | A hub (the Tower or a Farm), vendors sell gear for glimmer, legendary shards and faction tokens; Xur sells exotics on weekends (confirmed). |
| M20 | Hub, orbit, load screens | Travel by a launch screen; Ghost companion that scans and speaks. |
| M21 | Public events | Timed local events on patrol zones that anyone nearby joins, with a bonus when done fast (memory). |
| M22 | Boss encounters with phases and damage windows | Boss immune or shielded until a mechanic is solved; damage phase for about 20-40 s (memory). |
| M23 | Respawn | A fallen guardian is revived by a fireteam mate within about 30 s or respawns at the last checkpoint (memory). |
| M24 | Raid mechanics | Six players split into jobs (callouts, cleansers, carry a buff); wipe returns to the encounter checkpoint (memory). |

## 3. Themes and features

- Sci-fi fantasy: a lost city under a floating sphere, a few rings of colony worlds, alien armies.
- Four launch destinations (confirmed): a forest-wasteland on Earth, a methane moon, a jovian moon, a machine-planet. Each has patrol, public events, lost sectors, adventures, a vendor.
- Tone: heroic, a bit grand; a wounded last city to retake.
- Modes: story campaign (about 7-9 hours, memory), strikes, the raid, Crucible, Iron Banner.
- Social: a gathering hub where fireteams form.
- Collecting: shaders, ships, sparrows, emblems, ghost shells (cosmetic).

## 4. Level layout and count

- 4 destinations (confirmed). Each is an open zone with 1-3 sub areas (memory), roughly 1-2 km across (memory), full of patrol loops, a cave or lost sector with a boss.
- Story missions: about 8-9 on the main path (memory), linear corridors and arenas.
- Strikes: about 5-6 at launch (memory; Destinypedia mixes later additions); each is 15-25 min with 1-3 mid fights and a boss arena.
- Raid: 1 (confirmed), about 6 encounters and a few jumping puzzles (memory); 1-3 hours.
- Crucible: 4v4 maps, 8 or so at launch (memory), small symmetrical arenas, 2-3 lanes.
- Order of progression: finish the story to get the destinations open; gear level gates the harder Nightfall and the raid (Light level gate, memory).
- Recorded as rules: open zone with sub-areas and a hub; level order is gear-gated.

## 5. Everything with AI

All enemies keep the original's behaviour; shapes, names and models are ours. Health class: light = dies to 1-3 bursts; medium = a magazine; heavy = several; boss = a long bar with damage windows. "Ultra" ranks have a named bar. Four launch factions (confirmed): an armoured soldier empire, a many-armed scavenger tribe, a swarm of undead-like insect cultists, and a machine collective.

### Fireteam and opponents

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Fireteam mate (guardian) as a bot | Role "gunner": keeps within 15 m of the player, shoots nearest enemy in sight, uses super when it is full and 3+ enemies stand together, grenades on groups, takes cover at under 40% health. | **Squad ranger** [`h_soldier`, retint] |
| E2 | Fireteam mate, role "support" | Revives the player first when they fall, drops a rift or barricade near the player when under fire. | **Squad medic** [`h_healer`] |
| E3 | Fireteam mate, role "heavy" | Prefers power weapons for the boss damage window; sprints to the boss after the phase starts. | **Squad breacher** [`h_marine`] |
| E4 | Crucible opponent (all 4 on the other side as bots) | Pick an objective by mode; hold a lane, flank when the other side has an advantage, avoid duelling when out of ability; super used to turn a fight. | **Rival squad** (E1-E3 bodies, other tints) |
| E5 | Matchmaking partner for a raid (5 bots) | Each follows a callout script per encounter (carry a buff, stand on plate, shoot the right add). | **Raid bots** (same bodies) |

### Launch enemies, grouped by behaviour pattern

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E6 | Rank-and-file soldiers (infantry of the armoured empire) | Notice at 25-30 m; advance in lines, stop, burst fire with a rifle (light damage); carry a shield-in-front variant that opens a gap on reload. | **Plated grub** (new model: squat plate-armoured crawler) |
| E7 | Shield bearer | Walks forward behind a frontal shield; shield breaks to one precise shot at the visor; slow turn. | **Domeback** [`giant_beetle`] |
| E8 | Pack skirmishers (the many-armed scavengers, small ones) | Fast, 3-6 in a rush, teleport-dash short hops, arc melee at 4 m; light health; die to melee. | **Skitter swarm** [`rat`] |
| E9 | Scavenger gunners with an arc rifle | Lean out from cover, fire a beam burst at 15-20 m (memory), retreat on damage. | **Spike spitter** [`goblin`] |
| E10 | Scavenger snipers with a long barrel | Perch high, red line aim for 1 s then a heavy shot, instant on-the-spot retreat. | **Ledge owl** [`gargoyle`] |
| E11 | Scavenger brawler with a rocket | Fires one slow rocket then charges; heavy health. | **Ember brute** [`orc_brute`] |
| E12 | Hive-style rank and file (small thralls) | Rush in huge packs at melee, explode or lunge, trivially light health; drop ammo. | **Pale crawlers** [`slime`] |
| E13 | Hive acolytes and knights | Acolytes: standing fire, blink-shift; knights: heavy melee and a ground wave that travels 6 m; medium to heavy health. | **Pilgrim shades** [`wraith`] |
| E14 | Hive ogre | Slow big thing that fires a short beam, then smashes at 3 m; heavy health, weak spot on the head. | **Rumble giant** [`stone_golem`] |
| E15 | Hive wizard | Floats and casts a slow orb that tracks the player, teleports away when shot; medium health. | **Orb witch** [`ghost`] |
| E16 | Machine collective foot soldier | Walks forward and teleports short, fires a quick beam; light. | **Gear drone** [`robot_guard`] |
| E17 | Machine floating head | Hovers and fires a precise beam, shields allies with a bubble; medium health. | **Halo drone** [`security_drone`] |
| E18 | Machine heavy walker | Slow tank; blinding cannon bursts every 4 s (memory); armour plates cover weak spot. | **Cannon crab** [`mech_walker`] |
| E19 | Suicide or mine units | Float toward you; explode in 3 m; light health. | **Spark ball** [`hover_mine`] |
| E20 | Turrets and stationary guns | Fixed; shoot on sight at 30 m with a long line; destroyed in a few hits; some on moving gantries. | **Wall emplacement** [`turret`] |
| E21 | Elite "major" of any faction | Same behaviour as its family but 3x health and an extra ability (shield, cloak). | **Family elite**: tint, scale 1.3 |
| E22 | Mid-level "ultra" captain with a named bar | A family move plus an area or ability change every 20 s (memory); drops a rare. | **Captain variant** [`knight_enemy`] |
| E23 | Teleporting stalker | Blinks near the player from behind, one strike, retreats and cloaks. | **Hush stalker** [`shadow_hound`] |
| E24 | Corrupted warbeast animals (patrol) | Charge in a straight line 12 m, slam, flee at low health. | **Dust charger** [`boar`] |
| E25 | Flying gunship | Strafes the arena in a circle at 15 m up; heavy; plates peeled by rockets; call-in reinforcements. | **Sky barge** (new model: one large wasp-winged gunship) |
| E26 | Large exploding sac bug (Vex-adjacent, memory) | Rolls at the player and bursts. | **Burst pod** [`spore_puff`] |

### Bosses (the pattern types the game uses)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| B1 | Strike boss: big armoured brute with an add wave | Phases: arena fills with adds; boss shielded until adds are cleared; heavy health; on 50% brings a second wave. | **Hollow warden** [`armoured_ogre`] |
| B2 | Strike boss: sniper-class boss that cloaks | Cloaks, blinks around the arena, reveals for 5 s when hit. | **Shade huntress** [`wraith`] |
| B3 | Strike boss: giant living-machine heart | Stationary boss; glowing weak spots open every 20 s; adds spawn from side doors. | **Core engine** [`reactor_core`-style: new model with legs] |
| B4 | Strike boss: hive wizard-lord | Floating, shields with a bubble, summons knights, damage window when the shield falls. | **Veil sovereign** [`ice_elemental`] |
| B5 | Raid boss: a mounted machine with a stage of tasks | The raid team splits to three jobs; wrong action wipes; final damage window about 30 s (memory). | **Hall turbine** (new model: giant bellows machine) |
| B6 | Raid: gauntlet of hazards (platform and turret room) | Timed lanes; each player gets a role; a miss costs a revive timer. | environment, no model |
| B7 | Raid: dining or gauntlet room with a caller | A named boss shouts patterns every 20 s; adds spawn. | **Maître** [`s_chef`-like: new model, tall host with ladle blade] |
| B8 | Final story boss: a conquering warlord | Three phases with growing add waves; one shield phase at the end. | **Iron regent** [`knight_enemy`, larger] |

## 6. Goals and achievements

- Long goals: raise gear level; finish the story; clear every strike; clear the raid; win a match; collect a full set of one weapon.
- Win a mission: kill the boss (strike) or complete the final objective; lose: the whole fireteam falls without a revive, restarts at the last checkpoint.
- Achievement kinds (own words): finish the first mission; use each super once; clear a strike; clear a harder weekly strike; open all lost sectors of a place; finish a public event under a time; reach top level; reach top gear level; clear the raid; win 10 matches; win a match without dying; get a first top-rarity drop; spend a currency at a vendor; revive 10 mates; kill 1000 enemies with a certain gun kind; precision kills in a streak; all three classes made; use a sparrow for 10 minutes; visit every destination; wear a full matching armour set.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Destiny, Guardian, the Traveler, the Last City, Ghost companion, Light as a power word | Our own world name, "wayfarer", a glowing moon, "light" stays generic only as a gear number named "grade" |
| Hunter, Titan, Warlock; the nine subclasses and supers | Our three roles (scout, bulwark, mystic) and nine powers invented |
| Cabal, Fallen, Hive, Vex and every unit name | The groups in section 5 |
| Zavala, Ikora, Cayde-6, Dominus Ghaul and every named character | New characters |
| Specific strikes, the Leviathan raid and its encounters, Crucible maps, destinations | New missions built by the style rules in section 4 |
| Exotic weapons, named gear, the loot lists | New items in `items.json`, kinds only |
| Tower, the Farm, Xur, vendors | Our hub and a weekend seller of our own |
| Music, voice lines, ability sounds | Our own |

Not allowed for a building agent: any original item, map, raid encounter, character or music name or copy; unit shapes that look like the factions.

## 8. Match against what we already have

Base it would run on: the **block sandbox** (first person, combat, creatures, bow, HUD bars, boss bar, tames). The walking sim has no combat. The sandbox has hostile AI, ranged creatures, a boss mechanic (`slam`, `volley`), the dragon with phases-of-sorts, bow with draw, armour points and a death bundle; it lacks guns, ammo, abilities, shields, multi-player, loot rarity and the 4-person squad.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 First-person view | sandbox eye 1.6 m | 80 | Zoom/aim state is missing: small change |
| M2 Walk, sprint | sandbox mover 4.3 m/s | 60 | Add sprint |
| M3 Jump classes | jump 1.25 m | 30 | Add double jump / glide |
| M4 Crouch, slide | none | 0 | New |
| M5 Three weapon slots | hotbar 9 slots | 35 | Slot rules and a gun item kind |
| M6 Shoot and reload | `bow.cpp` draw and arrows | 30 | Hitscan or fast bolt, magazine, reload |
| M7 Health regen | health 20, hunger heals | 40 | Regen rule without hunger |
| M8 Super | none | 0 | New charge meter and an effect |
| M9 Grenade | burst arrow area (6 dmg, 3 m) | 35 | A thrown item with timer and area |
| M10 Melee | melee 1 hit/0.45 s | 70 | Tune |
| M11 Class ability | none | 0 | New cooldown ability |
| M12 Subclasses | none | 0 | Three data sets |
| M13 Loot and rarity | drops [item, min, max, chance] | 30 | Add rarity and number |
| M14 Level and Light | xp level | 40 | Rewire to gear number |
| M15 Activities | achievements, bosses in sandbox | 25 | Mission scripting |
| M16 Crucible | none | 0 | Team match with bots |
| M17 Fireteam matchmaking | none | 0 | Bots are the fireteam |
| M18 Sparrow | none (rideable flag only) | 0 | A mount |
| M19 Vendors | villager barter | 45 | A seller list |
| M20 Hub and Ghost | village hut area | 20 | A tower area, a companion |
| M21 Public events | spawning waves not present | 10 | Timed event scripts |
| M22 Boss phases and windows | dragon fallen/bell, `slam`/`volley` | 35 | Phases and shields |
| M23 Respawn and revive | death bundle, wake at bed | 35 | Revive timer by a mate |
| M24 Raid mechanics | none | 0 | Scripts over many jobs |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Squad ranger bot | pet that fights (hit once a second) | 30 | Bot uses guns, cover |
| E2 Squad medic | none | 5 | Revive logic |
| E3 Squad breacher | none | 5 | Power weapon logic |
| E4 Rival squad | none | 5 | Bots for an objective mode |
| E5 Raid bots | none | 0 | Per encounter scripts |
| E6 Plated grub | hostile walker `dusk walker` | 70 | Add range burst |
| E7 Domeback | `giant_beetle` | 55 | Frontal shield needs a hit-zone rule |
| E8 Skitter swarm | wolf/boar packs | 55 | Pack spawn, short teleport |
| E9 Spike spitter | `bone archer` ranged | 80 | Data change |
| E10 Ledge owl | ranged, no perching | 45 | Perch spawns |
| E11 Ember brute | `orc_brute`-like hostile, windup attack | 70 | One rocket projectile |
| E12 Pale crawlers | slime/slag crawler | 75 | Big packs |
| E13 Pilgrim shades | `kiln hound`, `kiln maw` | 55 | Ground wave |
| E14 Rumble giant | area windup attack (`boomer`) | 60 | Beam plus smash |
| E15 Orb witch | teleport when hit plus bolts (`dusk walker` base) | 55 | Homing orb is new |
| E16 Gear drone | hostile + short teleport | 60 | Combine |
| E17 Halo drone | flyer motion set only | 35 | Hovering shooter and shield bubble |
| E18 Cannon crab | `slam` / `volley` (boss code) | 45 | Weak spots |
| E19 Spark ball | `boomer` self_destruct | 70 | Flier version |
| E20 Wall emplacement | ranged creature, static motion | 60 | Never moves rule |
| E21 Family elite | per-creature trait change | 80 | Data |
| E22 Captain variant | boss bar (40 m) | 50 | Named bar for non-boss |
| E23 Hush stalker | teleport when hit / far | 55 | Cloak is new |
| E24 Dust charger | boar-like straight charge | 45 | Charge move |
| E25 Sky barge | dragon flyer | 25 | Strafe path |
| E26 Burst pod | `boomer` area | 70 | Rolls |
| B1 Hollow warden | boss code | 40 | Add waves and phases |
| B2 Shade huntress | teleport | 40 | Cloak |
| B3 Core engine | none | 20 | Stationary weak spots |
| B4 Veil sovereign | dragon bell | 20 | Floating shielded boss |
| B5 Hall turbine | none | 5 | Raid scripts |
| B6 Hazard lanes | none | 0 | |
| B7 Maître | none | 5 | |
| B8 Iron regent | boss code | 40 | Three phases |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Open destinations with sub areas | voxel world, realms (2) | 35 | Hand-built or generated zones |
| F2 Story missions, linear arenas | block-mode editor builds | 25 | Hand-built |
| F3 Strikes (15-25 min) | none | 15 | Mission scripts |
| F4 Raid | none | 5 | Scripts |
| F5 Crucible maps | none | 5 | Symmetric maps |
| F6 Gear-gated progression | `levels.json`, xp | 30 | Gear number rule |
| F7 Hub with vendors | village with trades | 45 | |
| F8 Weapon models | `bow`, `sword`, `wooden_club`, `knife` | 30 | Gun models are new |
| F9 Armour and cosmetics | armour 5-16 points | 35 | |
| F10 Squad bodies | `h_soldier`, `h_marine`, `h_healer` | 70 | Retint |
| F11 Enemy models | list above | 65 | Many fit; some new |
| F12 Sound | sounds.json: shoot, explosion | 60 | More needed |
| F13 Matchmaking text | none | 0 | |
| F14 HUD (radar, ability bars) | HUD bars, boss bar | 40 | Add ability meters |

Counts: mechanics 24 rows, AI 34 rows (E1-E26 and B1-B8), features 14 rows. Total 24 + 34 + 14 = 72. At 80 or more: M1, E9, E21 = 3 of 72 (4%).

## 9. To build (everything under 80)

Code:
1. Gun item kind: ammo, magazine, reload, hitscan or fast bolt, aim zoom (M5, M6, F8; lifts M1, M9; makes all shooting enemies fight back properly).
2. Ability system: super, grenade, melee, class ability with charges and cooldowns (M8-M12, M3).
3. Squad bot AI: roles, revive, callouts, cover and objective modes (E1-E5, M16, M17, M23).
4. Shields and health regen (M7, E7, E17, B4).
5. Enemy kit: perch, pack spawn, charge, cloak, homing orb, ground wave (E8, E10, E13, E15, E23, E24, E25).
6. Boss phases, damage windows, add waves (M22, B1-B8, E22).
7. Loot rarity and gear number (M13, M14, F6).
8. Mission scripting for strikes, patrol events and the raid (M15, M21, M24, F3, F4).
9. Mounted turrets and a vehicle (M18).

Model / art:
- Gun models (about 6 kinds), 4 enemy family sets, bosses B3, B5, B7 and E25.
- picture wanted: a side-by-side of our four enemy families to check they do not echo the originals.

## 10. Not verified

- Looked up: Wikipedia (Destiny 2): class and subclass counts, 3 weapon slots, activity sizes (strike 3, raid 6, Crucible 4v4), the four destinations, four factions, later-added content; Destinypedia main page: Crucible modes, strike cooperation, launch raid, search summary of Bungie news.
- Still from memory: every cooldown, damage, health, range, level cap (20) and Light cap (305), map and mission counts, strike count, boss moves, enemy ability details, missions length, vendor items.
- Doubts: sword and some weapon kinds may be later; the launch strike count is unconfirmed (Destinypedia mixes later strikes).
- A wikiwand search result carried text aimed at automated readers; ignored.
- Read in our project: `WHAT_WE_HAVE.md` only. The grouped enemy list is 21 patterns (E6-E26) plus 8 boss patterns.
