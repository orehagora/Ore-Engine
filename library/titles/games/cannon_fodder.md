# Breakdown: Cannon Fodder (1993, single player campaign; the first game only)

Facts looked up on Wikipedia (release, 24 missions, 72 levels, platforms, weapons, vehicles, terrain) and in the public
OpenFodder source (GitHub, GPL, a rebuild of the game engine: sprite kinds, enemy spawn and weapon rules, terrain kinds,
tile sets). A web search added manual-derived objective kinds. Our side comes from `WHAT_WE_HAVE.md`. "(memory)" = not
confirmed. OpenFodder also runs the 1994 sequel, so every sprite it lists was sorted into "in the first game" or "sequel
only or unconfirmed" (section 10).

## 1. Core idea

A top-down, mouse-driven squad shooter. You steer a small squad (one to a handful of soldiers) across a scrolling map by
clicking where to walk and where to shoot; a machine gun kills a foot soldier in one hit, so every soldier is one hit
from dead too. Enemy buildings keep spawning soldiers until blown up with the limited grenades and rockets you collect
from crates. Soldiers who die are replaced from a fixed pool of named recruits, shown marching onto a hill of
graves between missions: the human cost is the point. Remove the one-hit fragility, the click-to-move-and-fire control, the
limited splash weapons against spawner buildings, or the named-recruit-to-grave bookkeeping, and it stops being this game.

## 2. Mechanics

Numbers marked (OF) are from the OpenFodder source (frames or map pixels, not seconds or metres).

### Camera and view

1. **Top-down scrolling view**: fixed overhead camera over a tile map, centred on the squad leader; scrolls as the squad moves. The reconstruction's default window is 22 x 16 tiles (OF).
2. **Squad-centred camera follow**: camera tracks the active squad's leader; no manual camera pan in the original (memory).
3. **Map tilesets by clime**: five climes in the manual (jungle, desert, ice, moors, interior); the engine also holds a sixth Christmas-special set (OF) that is not in the main game.
4. **Mission briefing and phase screens**: a briefing screen names the mission, its objective and phase number before each level; a "phase complete" and "try again" caption plays after.

### Movement and control

5. **Click to walk**: the left mouse button sends the squad leader to the clicked spot; the rest of the squad follows in a line behind him.
6. **Squad follow line**: followers trail the leader at spacing, each taking the leader's path with a delay; they only break formation to shoot or avoid hazards.
7. **Squad splitting**: the player can divide the squad into two or three smaller squads, each with its own colour icon, its own weapons stock and its own walk and fire orders; one key or icon click picks the active squad.
8. **Squad join**: moving a small squad onto another merges them.
9. **Terrain speeds and rules**: terrain kinds (OF): ground, rough ground, raised rough ground, solid obstacle, soft hazard, shallow water, deep water, slow ground, slippery ground (soldiers slide), ledge drop, pit drop, sinking ground (quicksand), no-fly obstacle, directional slope and jump ramp. Rivers slow soldiers and stop them firing while wading (Wikipedia, OF "in water: no weapons").
10. **Vehicle boarding**: a soldier walks to a jeep, tank or helicopter and boards by moving into it; the vehicle then follows the squad leader's click orders and fires on the right click (see mechanic 17).

### Combat

11. **Machine gun (primary)**: the right mouse button fires a bullet stream towards the cursor, aimed from the active squad's soldiers at once; a hit kills an infantry soldier outright. Infinite ammo. Soldiers fire after a short delay and then rest a few frames (OF cooldown 12-15 frames).
12. **Grenade (secondary)**: both buttons or a key throw a lobbed grenade that lands at the cursor and explodes; used against buildings, soldiers behind walls and mines. Limited stock per squad, picked up from grenade crates. The squad shows its stock on the HUD.
13. **Rocket (tertiary)**: a faster, flatter projectile with a larger blast; used on vehicles, buildings and bunker doors. Limited stock, rocket crates. A second kind of rocket blast (the "heavy explosion") is the only damage that opens the reinforced bunker doors (OF).
14. **Ammo crates**: shootable or walk-over crates holding grenades or rockets; shooting one is risky because it explodes and kills nearby soldiers (Wikipedia: crates replenish troops and ammo; shooting them is safer for troops, costlier for ammo; the reverse read of this sentence is not confirmed).
15. **Weapon select**: keys G and R (OF) pick grenade or rocket for the active squad; the HUD shows which is armed and the counts.
16. **Blast damage to own side**: your own grenades and rockets kill your own soldiers; vehicle shells kill squad members under them (a soldier run over by a vehicle dies, OF "soldier run over").
17. **Vehicles you can drive**: jeeps (unarmed and gun versions), tanks, helicopters (unarmed, grenade-armed, missile-armed and homing-missile versions), snowmobile and igloo-like vehicles per Wikipedia; a vehicle protects the soldier inside until it is destroyed, then he is thrown out.
18. **Helicopter call pads**: a pad on the map summons a helicopter for the squad when stepped on (OF has `Helicopter_CallPad`; whether it is in the first game is unconfirmed).
19. **Enemy aggression ramp**: each enemy soldier gets an aggression value; the value that is handed out cycles between a minimum and a maximum, and the maximum rises by one every 16 spawns up to 30 (OF), so later enemies in a level react faster.
20. **Spawn cap per level**: new enemies are refused while the number alive is at the level's spawn maximum (OF `mSpawnEnemyMax`); this keeps the flow bounded.

### Resources and recruits

21. **Recruit pool**: a roster of 360 individually named soldiers in the reconstruction (OF `soldier_names.txt` override); the next in line joins when a soldier dies, and the pool refills from the campaign's allowed count per mission.
22. **Hill and grave screen**: between missions a long hill shows one grave per dead soldier with his name and rank, and a queue of recruits waiting to board a truck; the graveyard keeps growing over the campaign.
23. **Ranks**: a soldier gains rank by kills and time in the squad (Wikipedia: gravestones show the rank reached); a rank bonus crate can promote a whole squad (OF: "rank to general" and "rank homing invulnerable" bonus sprites). Rank does not change stats in the original except through the bonus crates (memory).
24. **Bonus crates**: promotion to top rank, extra rockets, armour, a squad leader's invincibility with homing rockets, or the same for the whole squad (OF bonus sprites); which of these exist in the first game is unconfirmed (see section 10).
25. **Squad size per mission**: set by the mission: from one soldier to six or eight (Wikipedia: up to six; a search summary said eight; memory which).

### World and hazards

26. **Spawner buildings**: huts and bunkers keep an enemy door that releases a soldier every few seconds until the building is destroyed; the interval shortens as aggression rises (OF formula: (20 - aggression max) x 8 frames + random 0-15).
27. **Bunker doors**: a spawner door that only a heavy explosion opens; ordinary grenades and rockets do nothing; a reinforced version needs a stronger blast still (OF).
28. **Mines and traps**: ordinary mines, slide-trigger mines (stepped on after a slide), spikes, spider mines (stepping within about 10 pixels sets them off) and seal mines (ice level decoy) are all in the sprite list (OF); first-game membership unconfirmed for the last two.
29. **Quicksand and sinking**: soldiers or vehicles on sinking ground go under; a jeep or tank sinks through two stages (OF).
30. **Water**: shallow water slows and forbids firing; deep water kills.
31. **Destructible scenery**: shrubs, trees, building roofs and snowmen react to blasts; buildings turn into explosion sprites.
32. **Civilians and wildlife**: natives walk, run and throw spears from huts; birds fly across screen and respawn at the camera edge; seals move on ice; a boiling pot is a village scenery gag that kills (OF).
33. **Wildlife and natives killing**: killing civilians is allowed and costs nothing but is on the hill screen in later releases (memory).

### Win, lose, UI and saving

34. **Mission objectives**: destroy all enemy, destroy the buildings, destroy the enemy computer or factory, rescue hostages (return up to four to a tent), kidnap the enemy leader (dressed as a hostage). A level ends when the objective is met and the squad is alive.
35. **Hostages**: unarmed captives wait in place; touching one makes him follow the squad to a rescue tent, where he is removed and counted; a hostage dies in any blast (OF `Hostage` and `Hostage_Rescue_Tent`).
36. **Phase and mission structure**: 24 missions of two or three phases each, 72 levels in all (Wikipedia). Fail a phase and the squad is replaced by the next recruits and the phase restarts.
37. **Game over**: when the recruit pool runs out the campaign ends (memory); the "game over" caption exists in OF.
38. **Save and password**: the original used a per-mission password (memory); no mid-level save.
39. **HUD**: squad icons (one per squad, with soldier count), grenade and rocket counters, a small map in later releases (memory), mission title and phase number.
40. **Mouse cursor modes**: the cursor shape shows crosshair, vehicle-enter, rescue and invalid-click states (memory).

## 3. Themes and features

- Dark war comedy with a straight face: recruits as expendable, graves counted, a mock-pacifist poppy sign. Our version keeps the cost-of-lives tone.
- Five climes: green jungle, dry desert, ice with snow and igloos, dark moors/mud, an interior base (Wikipedia: jungle, snow, desert with terrain-specific features; manual: five climes).
- Time-of-day: none.
- Enemy infrastructure: huts, bunkers, factories, computers, gun turrets, helicopter pads, rescue tents.
- Native villages and wildlife as set dressing and hazards.
- Modes: single-player campaign only; mission passwords; no multiplayer in the first game (a later reconstruction adds network play).
- Weapon pickups and rank bonuses placed by hand in each phase.

## 4. Level layout and count

- **24 missions, 72 levels** (Wikipedia). Each mission has several phases (two to four) played in order; the mission "map" is a set of phases in one clime.
- **Phase size**: a scrolling map several screens wide and tall (memory: roughly 3 x 3 screens or more).
- **Progression**: strictly linear; later missions bring more enemy kinds (enemy grenades only from mission 4 in the retail game, OF), tanks, helicopters and spawner bunkers.
- **Per phase**: start zone, a few objective buildings, a pickup trail (crates), hazards (rivers, quicksand, mines), the spawn buildings guarding the objective.
- **Clime order**: jungle first, then desert, ice, moors and interior mixed through the later missions (memory).
- **Run length**: roughly 2 to 6 minutes a phase, a few hours for the campaign (memory).
- Layouts are recorded as style and counts only; no map is copied. Our maps are generated or hand-built from level pieces.

## 5. Everything with AI

Health/damage class: one-hit = dies from any bullet; blast = dies only to grenades or rockets. Replacements keep behaviour,
change look and name. Ours are placed in a top-down view, so "our replacement" gives a model and its role.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Foot soldier with a machine gun | Spawns at an enemy door; walks to the nearest squad member; fires a short burst then rests 15 frames; one-hit death; after mission 4 throws a grenade about once in 32 attack ticks (OF); aggression sets how soon it reacts | **Cinder gnome** [`goblin`]: stubby gnome with a spitting reed-gun, dull brick red |
| E2 | Grenadier | Same as E1 but prefers a lobbed grenade; the grenade explodes after a short flight and can hit its own side | **Pot lobber** [`imp`]: grey imp tossing clay pots, same arc |
| E3 | Rocket soldier | Fires a rocket only at range over 24 pixels; stays put and shoots; one-hit death; the rocket kills the squad member it lands on and damages a vehicle | **Flare-tube moth man** [`bat`]: crouching bat-folk with a long tube |
| E4 | Sniper hiding in shrubs | Waits in scenery, fires rockets from cover; invisible until it moves (Wikipedia/manual: "sniper hides in undergrowth") | **Bush lurker** [`carnivorous_plant`]: stationary plant that spits seeds |
| E5 | Enemy leader (kidnap target) | Dressed to look like a hostage; stands in a hut; fleeing and shouting when found; killing him fails the mission, capturing wins (manual) | **Pale mayor** [`armoured_ogre`]: huge ogre in a patched sack |
| E6 | Enemy spawn building (hut) | Door opens every (20 - aggression max) x 8 + 0-15 frames, releases up to two soldiers, then closes; dies to blast; blocked while the spawn cap is full (OF) | **Mud den** [`mud_house`]: small adobe den with a dark door |
| E7 | Enemy spawn building (large door) | Same as E6 with a different sprite and a harder-to-destroy door | **Rock burrow** [`cave_mouth`]: craggy hill with an arched hole |
| E8 | Bunker door (heavy-explosion only) | Spawner; ordinary grenades and rockets do nothing; only the heavy blast opens it (OF) | **Slab hatch** [`door_dungeon`]: studded plank door set in a rock wall |
| E9 | Reinforced bunker door | Same, needs a larger blast (OF) | **Iron lid** [`iron_gate`]: wrought gate over a pit |
| E10 | Enemy computer / factory | Objective prop: destroy to complete; takes several blasts (OF `Computer_1-3`) | **Thinking stone** [`reactor_core`]: stepped plinth with a glowing core |
| E11 | Enemy helicopter, unarmed | Slow patrol around a home spot; drops soldiers when parked at its pad (manual: lets out grunts); shot by rockets only; bullets do not harm it (OF "bullets don't hit choppers") | **Seed pod** [`tiny_ufo`]: small saucer carrying a seed pod |
| E12 | Enemy helicopter, grenade armed | Hovers within range; drops a grenade on a squad member | **Drop wasp** [`wasp_swarm`]: three wasps carrying a clay pot |
| E13 | Enemy helicopter, missile armed | Fires a straight missile in the squad's direction | **Dart mine** [`hover_mine`]: floating ball firing darts |
| E14 | Enemy helicopter, homing missile | Fires a homing missile that curves at its target; fired less often | **Seeker drone** [`security_drone`]: egg drone spitting seekers |
| E15 | Enemy called helicopter | Arrives at a call pad when triggered; homing version (OF `Homing_Enemy_Called`) | **Summoned drone** [`security_drone`], retinted blue |
| E16 | Enemy tank | Drives toward the nearest squad member on drivable ground; turret turns separately; fires shells at range; blasts only (one rocket weakens, two destroy: memory) | **Rubble walker** [`mech_walker`]: wide flat war walker, brown |
| E17 | Enemy jeep (unarmed) | Patrols between waypoints and runs over soldiers | **Sled beetle** [`giant_beetle`]: domed beetle that charges |
| E18 | Enemy jeep (with gun) | Same plus a bullet gun | **Spit beetle** [`giant_beetle`] retinted green with a spout |
| E19 | Enemy gun turret (cannon) | Fixed; turns to face the target; fires a shell every 1-2 s while the squad is within about 40 pixels; in moors and interior it cannot be destroyed (OF comment) | **Stone eye** [`turret`] |
| E20 | Enemy missile turret | Fixed; fires a straight missile | **Spike eye** [`turret`] retinted |
| E21 | Enemy homing turret | Fixed; homing missile | **Hunter eye** [`wheel_sentry`] |
| E22 | Cannon (field piece) | Stationary gun that rotates; used as a gate guard (OF `Cannon`) | **Long gun** [`cannon`] |
| E23 | Landmine and trap kinds | Ordinary mine: explodes within a small radius when stepped on; slide trigger; spike; spider mine (jumps and explodes at about 10 pixels); seal mine | **Thorn bomb** [`bomb`], **spike plate** [`spike_trap`], **pop-up burr** [`spore_puff`], **buried clam** [`snapping_clam`] |
| E24 | Native civilian (walk) | Wanders; opens and closes hut doors; killed by any bullet; harmless | **Reed dweller** [`cactus_creature`] |
| E25 | Native civilian (fast) | Same, running | **Reed dweller** retinted sand |
| E26 | Native spear thrower | Throws a spear in an arc at the squad when within range; one-hit death | **Dart dweller** [`yeti`] |
| E27 | Boiling pot | Scenery that scalds anything stepping beside it | **Bubbling urn** [`oil_drum`] |
| E28 | Bird | Flies across screen at fixed speed and respawns at the camera edge; harmless | **Gull** [`bird`] |
| E29 | Seal / ice animal | Moves on ice; dies to bullets | **Snow slider** [`snow_slider`] |
| E30 | Snowman | Static scenery; dies to a blast | **Ice spire** [`ice_spire`] |
| E31 | Hostage | Waits; follows the squad when touched; dies in any blast; counts only at the rescue tent | **Fleeceback** [`woolly`] |
| E32 | Rescue tent | Hostage exit; removes followers that reach it | **Tent** [`tent`] |
| E33 | Player's own soldiers | Follow the leader in a line; fire at the cursor; one-hit death; named; ranked | **Cap-walkers** [`mushroom_walker`], tinted per squad |
| E34 | Player vehicles (jeep, tank, helicopters) | Controlled by the squad leader; one soldier inside takes the first hit | **Pod buggy** (new model: round clay buggy), **stone walker** [`stone_golem`] cart, **drone lifters** [`security_drone`] |
| E35 | Captured turret (human cannon/missile) | A turret a squad can take over and aim with the cursor | [`turret`] retinted friendly |

Overall: 1 foot-soldier family (E1-E5), 2 spawner families (E6-E10), 3 air families (E11-E15), 3 ground-vehicle families (E16-E18) and 3 turret and gun kinds, 2 mine groups, 3 civilian/native kinds, wildlife, props, and allies. That is 35 rows.

## 6. Goals and achievements

- **Goal**: clear every mission's objective in turn with as few lost recruits as you can; a campaign ends when all 24 missions are done.
- **Win**: complete the last mission. **Lose**: the squad dies in a phase (phase restarts with new recruits); the campaign ends when no recruits remain (memory).
- **Achievement kinds (ours)**:
  1. Clear a phase with no soldier lost.
  2. Clear a mission with no soldier lost.
  3. Clear the first five missions.
  4. Finish the campaign.
  5. Finish with fewer than 100 graves (memory for the tuned number).
  6. Blow up a spawn building with a rocket.
  7. Open a bunker door with a heavy blast.
  8. Destroy a tank.
  9. Shoot down a helicopter.
  10. Rescue every hostage in a phase.
  11. Capture an enemy leader.
  12. Drive a vehicle for a whole phase.
  13. Split a squad and use both halves to finish an objective.
  14. Cross a river without losing a soldier.
  15. Survive a mine field.
  16. Promote a soldier to the top rank.
  17. Use a bonus crate.
  18. Complete a phase with only the machine gun.
  19. Kill 1,000 enemies.
  20. Use every vehicle type.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title and "cannon fodder" phrase | The game's name from the prompt record |
| The poppy emblem and the anti-war slogan | A plain tally sign; no slogan; `hud.cpp` text |
| Mission titles, briefing texts, the "dead soldier" tune | New titles from a generated list; our own music loops |
| The soldier name list (360 names) | A new generated list of fictional names, no real people |
| Hill of graves layout | A generic row of markers; no copy of the original hill |
| Every enemy and vehicle look | Section 5 replacements |
| The five clime maps and mission layouts | Generated or hand-built phases; no map copied |
| Original sprites, sounds, music | Our own PS1-style models and sounds |
| Real brand names (the publisher, the developer) | None used |

Not-allowed list for a building agent: the original map layouts; the original rank names list; soldier names; the poppy
motif; sprite look of soldiers, helicopters and tanks; mission texts; the tune.

## 8. Match against what we already have

Base: neither game base fits. The closest is the block sandbox (creature AI, damage, bolts) but it is first person and
voxel; the walking sim has fixed levels and third-person cameras but no enemies. A top-down squad game needs a new
base: fixed levels with creature AI. Scores say how close each piece is to working in such a base.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Top-down view | walking-sim `cam.offset` straight above | 40 | Works for fixed levels; no bounds or squad centring |
| 2 Squad-centred camera | `main.cpp camera` (third-person follow) | 40 | Re-aim follow target to the squad leader |
| 3 Map tilesets by clime | `worldgen.cpp` biomes, 33 textures | 35 | New tile-based ground sheet with five textures sets; no tile map exists |
| 4 Briefing and phase screens | main menu / loading screen text | 35 | Reuse text draw for a briefing card |
| 5 Click to walk | none (bot A* only) | 15 | Need ground pointer, path request, leader walk |
| 6 Squad follow line | taming pet follow (`_pet`) | 40 | Pet follow code for several followers in a chain |
| 7 Squad splitting | none | 0 | New: squad objects, icons, active squad |
| 8 Squad join | none | 0 | New |
| 9 Terrain speeds and rules | sandbox water/hazard/ladder rules | 40 | Tile attribute lookup for movement; water rule exists in voxels only |
| 10 Vehicle boarding | none | 0 | New: ride a creature as mover |
| 11 Machine gun | bow shot, `Mobs::pick` aimed hit | 30 | Fast burst; creature health 1 |
| 12 Grenade | boomer area attack | 40 | Lobbed arc plus `area` damage exists as data |
| 13 Rocket | creature bolt, bow `burst arrow` | 50 | Burst arrow already: blast radius 3 m |
| 14 Ammo crates | pickups in walking sim | 40 | Pickup exists; needs counters and crate explosion |
| 15 Weapon select | hotbar number keys | 50 | Reuse hotbar select |
| 16 Blast damages own side | area attack hurts player and creatures | 80 | `area` already hits everyone |
| 17 Vehicles you drive | none (`rideable` flag only) | 0 | New |
| 18 Helicopter call pads | none | 0 | New |
| 19 Aggression ramp | `creatures.json` per-creature data | 20 | New: global ramp value changing reaction timers |
| 20 Spawn cap per level | spawn caps 12/8/6 in `_try_spawn` | 50 | Cap exists for the voxel spawner; needs per-level value |
| 21 Recruit pool | none | 0 | New: named roster |
| 22 Hill and grave screen | none | 0 | New screen from death records |
| 23 Ranks | experience levels | 30 | Level counter exists; no rank names or per-soldier state |
| 24 Bonus crates | pickups | 40 | New pickup effects |
| 25 Squad size per mission | record field | 20 | Data field plus squad spawn |
| 26 Spawner buildings | `spawning` pool | 25 | Needs placed spawn points (`level editor` cannot add them) |
| 27 Bunker doors | placed doors | 25 | Door block exists; needs damage threshold |
| 28 Mines and traps | `harms` hazard block | 40 | Hazard block exists; trigger-and-explode missing |
| 29 Quicksand and sinking | none | 0 | New |
| 30 Water | flowing water rule | 40 | Flow exists in voxels; needs walk-in/can't-fire rule |
| 31 Destructible scenery | `breaks_blocks` in area attack | 50 | Works for blocks; props are not destructible |
| 32 Civilians and wildlife | walking sim wanderers, passive creatures | 70 | Passive wander exists |
| 33 Civilian killing | none | 5 | trivial counter |
| 34 Mission objectives | `goal`, gates, achievement events | 40 | Needs an objective list and counters |
| 35 Hostages | taming follower | 40 | Pet follow plus a rescue zone |
| 36 Phase and mission chain | `next` level chain | 70 | Chain exists; needs mission-phase grouping |
| 37 Game over | KNOCKED OUT only | 15 | Need a campaign-fail state |
| 38 Save / password | `levels.json` | 60 | Level reached is saved |
| 39 HUD | sandbox HUD hearts/bars | 25 | New icons and counters |
| 40 Cursor modes | none (no cursor outside menus) | 5 | Need a world cursor |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Foot soldier | `skeleton_warrior` ranged / zombie hostile | 55 | Hostile + ranged traits exist; needs one-hit health and groups |
| E2 Grenadier | `attacks` area shape | 50 | Data attack exists; lobbed arc missing |
| E3 Rocket soldier | ranged creature bolt | 60 | Bolt exists; 24-pixel-minimum range via `range` |
| E4 Sniper | ranged + stationary | 50 | Needs hiding state |
| E5 Enemy leader | neutral creature | 40 | Needs capture/escape |
| E6 Spawn hut | spawn pool | 25 | Needs a placed spawner with timing |
| E7 Large door | same | 25 | same |
| E8 Bunker door | door | 25 | same |
| E9 Reinforced door | door | 20 | same |
| E10 Computer | prop | 35 | prop plus health |
| E11 Heli unarmed | dragon flier circle | 35 | Circling flyer exists (dragon only) |
| E12 Heli grenade | dragon dive | 35 | Needs drop attack |
| E13 Heli missile | flyer + bolt | 40 | Breath fan of bolts exists |
| E14 Heli homing | none | 10 | New homing bolt |
| E15 Called heli | none | 10 | New |
| E16 Tank | `boss` walk + slam | 40 | Slam and volley exist; vehicle turning is missing |
| E17 Jeep | none | 10 | New |
| E18 Gun jeep | none | 10 | New |
| E19 Cannon turret | `turret` model, ranged data | 45 | Model finished; no placed static shooter record |
| E20 Missile turret | same | 45 | same |
| E21 Homing turret | none | 15 | New homing bolt |
| E22 Cannon | prop | 30 | prop only |
| E23 Mines | hazard block, boomer blast | 45 | Hazard and `area` exist |
| E24 Native | passive wanderer | 70 | Passive creature |
| E25 Fast native | passive with speed | 75 | Data |
| E26 Spear thrower | ranged creature | 60 | Ranged exists |
| E27 Boiling pot | `harms` block | 50 | Hazard block |
| E28 Bird | `bat` flyer | 50 | Flyer motion exists |
| E29 Seal | passive | 70 | Data |
| E30 Snowman | prop | 60 | Prop |
| E31 Hostage | tameable follower | 45 | Follow exists |
| E32 Rescue tent | `tent` model | 60 | Needs trigger |
| E33 Player soldiers | pet followers | 25 | Chain follower; one-hit |
| E34 Player vehicles | none | 0 | New |
| E35 Captured turret | none | 0 | New |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 24 missions / 72 phases | `next` chain | 55 | Chain exists; content is the work |
| Phase map editor | level editor, level mode | 40 | Adds models only; no spawners or zones |
| Five climes | biomes / textures | 35 | Texture sets per clime |
| Phase generation | `worldgen.cpp` fixed levels | 30 | Generated phase maps |
| Mission passwords | `levels.json` | 55 | Save exists; no password |
| Tone and look | PS1 renderer | 85 | Looks fine top-down |
| Sound | 54 sound ids | 80 | Have shoot, explosion, hit, die |
| Auto-player | walking-sim bot | 20 | Knows nothing of enemies |

Counts: 40 mechanics, 35 AI things, 8 features = 83 rows. At 80 or more: 3 of 83 (3.6%): mechanic 16, feature tone and sound.

## 9. To build (everything under 80)

Code, ordered by what it unblocks:
1. **Top-down squad base**: a fixed-level base with creature AI and health (lifts mechanics 1, 2, 5, 6, 11-15, 20, E1-E4, E33; from the sandbox's creatures plus the walking sim's levels).
2. **World cursor and click commands**: ground pick, walk orders, fire orders (5, 40, 11, 12).
3. **Squad system**: several followers, split, join, icons (6, 7, 8, 25, E33).
4. **Placed spawner and door objects with timers and damage thresholds**: (26, 27, 19, 20, E6-E10).
5. **Vehicles and helicopters**: boardable, driven, enemy AI versions (10, 17, 18, E11-E18, E34).
6. **Homing and lobbed projectiles; mines** (12, 13, 28, E2, E14, E21, E23).
7. **Recruit roster, graves screen, ranks, game over** (21-24, 37).
8. **Objective list, hostage rescue** (34, 35, E31, E32).
9. **Terrain attribute map** with water, quicksand, slide (9, 29, 30).

Model / art: squad cap-walkers (new tints), pod buggy, hut/den spawners reuse existing models; a graveyard marker.
picture wanted: the hill-of-graves screen as a style reference (layout only, not to copy).

## 10. Not verified

- Looked up: Wikipedia (release, platforms, 24 missions, 72 levels, weapons, vehicles, terrain, recruits), OpenFodder source on GitHub (enemy spawn timing formula, aggression rules, weapon rules, terrain kinds, tilesets, sprite list), web-search summaries of the manual (objectives, enemy kinds, weapon use). Our side from `WHAT_WE_HAVE.md`.
- Still from memory: damage needed to destroy a tank or helicopter; number of ranks and the rank-gain rule; the campaign passwords; squad size cap (Wikipedia says six, one search summary eight); who a shot crate hurts; the mission-by-mission clime order; exact HUD contents; phase size.
- Sequel-only or unconfirmed in the first game: UFO call pad, invulnerable turrets, looping vehicles (labelled "Cannon Fodder 2" in the source); spider mine, seal mine, armour bonus and homing/invulnerable squad bonuses (sprite list has them, edition not shown).
- Trademark flag: the poppy and mock-anti-war framing is the game's identity; owner decides whether to keep a plain tally sign.
- Wikipedia did not mention the hill graveyard; it is from memory and from OpenFodder's recruit code (`Recruit_Hill`).
