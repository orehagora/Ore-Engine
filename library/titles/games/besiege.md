# Breakdown: Besiege (2020 full release, single-player campaign + sandbox; base game only)

Facts looked up on Wikipedia, the game's Steam store page, a community technology wiki (Miraheze) and a Steam community mechanics guide; search-result summaries for the rest. Fandom and the Besiege wiki.gg pages refused automated reads (not retried). Anything unconfirmed is marked "(memory)".
Edition: the 1.0 base game (four islands, 55 levels, "70+" blocks). The water expansion (adds buoyancy, boats, 8 blocks) and the space expansion are left out; the rudder, paddle, sail, harpoon, barrels and aquatic screw are DLC blocks and are not counted. Multiplayer is described only as far as it needs AI opponents.

## 1. Core idea

A physics sandbox where you build a machine out of blocks in a build mode, then press start and watch it run in a real rigid-body simulation to complete a goal: knock down a fortress, kill a crowd of soldiers, carry a cargo, reach a place, move an object. There is no hero to control: your "controls" are keys you bound to the moving blocks (wheels, hinges, cannons) while the machine is running. Failure is physical and funny: a bad machine falls apart. Cannot be removed: free block-by-block building with joints that can break, a start/stop simulation split, key-bound block controls, real forces (mass, speed, impacts), fire and explosions that cause damage, and destructible targets.

## 2. Mechanics

**Camera and view**
- **Free orbit camera (build)**: the camera orbits and zooms round the machine; no avatar. The machine always starts from a flat starting platform (position fixed per level).
- **Follow camera (run; chase camera)**: the camera follows the machine; a camera block adds four view modes, distance 1-80 and field of view 30-70.
- **Slow time and pause (run; bullet time, real time pause)**: you can pause and slow the simulation; exact steps (memory).

**Building**
- **Block attach by face (vehicle building)**: a block snaps onto the face of an existing block or onto the starting block; placing needs the face to be clear; a block counts as placed once it is joined (memory on exact snap rules).
- **Block rotate, flip and mirror (new mechanic)**: rotate in steps; a mirror mode copies the build across a plane (memory).
- **Block scale (new mechanic)**: some blocks (plates, braces, springs, ropes) can be scaled, e.g. a brace scaled to length 0 gives a cube (looked up).
- **Parameters on each block (new mechanic)**: sliders with fixed ranges, e.g. motor speed 0-2 with acceleration 0.1 to infinity, spring strength 0.3-10, piston speed 0.1-2, winch speed 0.3-2, cannon power 0.1-2 (looked up).
- **Key mapping (new mechanic)**: each active block takes one or two keys (drive, reverse, fire, release); several blocks can share a key (looked up as "keys" in a guide; the exact key set is memory).
- **Block count and part limits (new mechanic)**: the campaign may limit the number of blocks or total weight on some levels (memory); the sandbox has none (memory).
- **Undo, copy and group (new mechanic)**: copy and paste a selected group, undo steps (memory).
- **Save and load machines**: a machine is saved to a file and loaded into any level; the workshop shares them (looked up: Steam Workshop has over 200,000 machines).

**Physics simulation**
- **Rigid-body physics (physics objects)**: every block has a mass, a collider and friction; the machine runs on gravity and contact forces; units are "blocks" (about 1 m), BMU for mass.
- **Joints can break (new mechanic)**: a joint between two blocks holds up to a force; a bad join snaps apart under load (the original's numbers are not published; memory).
- **Hinges and joints (vehicle building)**: free hinge, steering hinge (100 degrees/s at 1x, angle limits 0-180), steering block (80 degrees/s), swivel joint, ball joint (looked up).
- **Linear motion (new mechanic)**: slider (moves several blocks), piston (speed 0.1-2), suspension (one block of travel), contractable spring (pulls two ends together), rope and winch (2 m/s at 1x) (looked up).
- **Wheels and cogs (vehicle building)**: powered wheels, powered large wheel and cog turn at 100 rpm (600 degrees/s) at 1x speed with auto-brake; unpowered ones spin free; small wheel is frictionless (looked up).
- **Grabber, decoupler, pin (new mechanic)**: the grabber grips ground and blocks in its range; the decoupler lets go of its block on a key press; a pin block freezes a block until freed (looked up).
- **Flight (planes and flying craft)**: propellers and wings give lift and drag from the angle of the surface; balloon with adjustable buoyancy (0.2-1.5) and string length (0-6) pops over about 21 m/s on impact; ballast adds mass (0.2-2) (looked up).
- **Mass classes (physics objects)**: a boulder is the heaviest block (5 BMU against 0.25 for the basic cube); a cannonball weighs 2; metal plates weigh 0.25 (square) and 0.5 (round) (looked up).

**Damage and combat**
- **Tick damage (new mechanic)**: spikes, blades, saw (240 rpm), drill (about 533 rpm) damage anything they touch a little each step; some blocks (plow, spike ball, saw, drill) cannot be hurt by other blocks (looked up).
- **Impact damage (new mechanic)**: a block breaks when it slows too fast; a boulder breaks into 8 pieces at 30 m/s deceleration (looked up).
- **Cannon and shrapnel cannon (vehicle combat)**: cannon fires one ball (power 0.1-2); shrapnel fires four 0.5 pieces that vanish in about 0.3 s (power 0.1-4) (looked up).
- **Crossbow (projectiles)**: repeating crossbow, rate 0.25-4 shots, power 0.25-2, arrows with a non-physical hit box (looked up).
- **Flamethrower, torch and fire**: sets flammable blocks (wood) alight and heats metal; fire spreads (spread rule is memory); a water cannon puts it out and gives six times the push as steam (looked up).
- **Water cannon and vacuum (new mechanic)**: push or pull blocks by force, range scaling with power and size (looked up).
- **Explosives**: a bomb goes off when it slows over 10 m/s per step or catches fire; blast reaches 6.5 blocks; remote grenade and explosive rocket (flight 0.5-10 s, charge 0-1.5) go off on a key (looked up).
- **Destructible buildings and units**: enemy towers, walls and carts are made of blocks that fall apart under force (memory); human units die by impact, fire or being crushed (memory).

**Logic and automation**
- **Sensors (new mechanic)**: sensor (distance 0.5-50), altimeter (height 0.5-250), speedometer (0.5-250 m/s), anglometer (-180 to 180), length detector (looked up).
- **Timer and logic gates (new mechanic)**: timer waits and runs 0-60 s; gates AND, OR, NOR, NAND, XOR, XNOR, NOT (looked up; added in later updates, exists in 1.0).

**Goals and modes**
- **Campaign objectives (objective modes, missions)**: per level one goal: destroy targets or buildings, kill soldiers, carry or reach an object, sometimes a magic-artifact puzzle (Wikipedia).
- **Levels on islands**: 55 levels across four themed islands, played in an order with gates (memory on the gating).
- **Sandbox (new mechanic)**: an open map to test machines and attack inhabitants freely (Steam).
- **Level editor (new mechanic)**: build your own environments, armies of AI, logic-driven rules (Steam, Wikipedia).
- **Multiplayer (new mechanic)**: head-to-head machine fights, co-operative building, custom game modes (Steam); out of scope except as bot play.
- **Workshop and mods (new mechanic)**: workshop sharing of machines, maps, skins; a mod loader (Steam).
- **Achievements and stats**: Steam achievements (memory on the list); leaderboards (Steam feature list).

## 3. Themes and features

- Tone: a light, silly, medieval-fantasy war game; building failure is part of the humour.
- Four islands, each with its own look and its own kind of enemy; sandbox maps of open ground, hills and buildings.
- Building is slow and thoughtful; runs are short (seconds to a few minutes); a level is solved by iterating the machine.
- Three play loops: campaign levels, free sandbox testing, community machines.
- Presentation: low-poly 3D, wood and stone look; a calm builder UI with block category tabs; sound of creaking wood.

## 4. Level layout and count

- 55 campaign levels in 4 islands (Wikipedia, Steam). Level sizes: a small arena of ground, a castle or village of block buildings, a cargo or distance course (memory on the split).
- Layout style: a flat or gently hilled arena with the starting platform at one edge and the goal (targets, objects, soldiers) placed at distance; walls, towers and gates of block pieces; terrain features forcing a locomotion choice (water, ditch, hill, cliff) (memory).
- Order and gates: island after island; a level opens after clearing earlier ones (memory); no bound run length: a level is minutes.
- Sandbox: 4 sandbox maps (one per island) plus the editor's blank map (memory).
- Counting target for us: 15 original levels in 3 themed areas would be enough to show the design.

**Units in play order** (the original's own units; sources in section 10):

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Island 1, first level: a grassy farm field with one wooden farm building to knock down | about 60 x 60 m arena (memory) | about 5-10 minutes (build and two or three tries, memory) | The build mode, a rolling machine, a destroy-target goal, the start platform |
| 2 | Island 1, levels 2-15: green farmland, village and small fort arenas | 60-150 m arenas (memory) | about 5-15 minutes each (memory) | Foot soldiers and archers, kill-count and carry goals, walls and gates, the first locked block kits; about 15 levels (search summary) |
| 3 | Island 2: industrial fortress arenas, some over water or ditches | 100-200 m (memory) | about 10-20 minutes each (memory) | Flight levels, siege machines that fire back, distance and height goals; about 10 levels (search summary) |
| 4 | Island 3: snowy mountain arenas with cliffs and narrow passes | 100-200 m (memory) | about 10-20 minutes each (memory) | Slopes and drops forcing climbing or flying machines, heavy troops; about 10 levels (search summary) |
| 5 | Island 4: desert ruin arenas and puzzle levels | 100-250 m (memory) | about 15-30 minutes each (memory) | Object-moving puzzles, bigger armies, the large enemy machines; about 17 levels (search summary) |
| 6 | Sandbox maps (any time) | one open map per island (memory) | open | Free testing, no goal |

**Unit 1 for our build**: unit 1, a flat grassy farm field about 60 x 60 m with one block-built barn to topple; about 5-10 minutes first time (memory).

## 5. Everything with AI

Original enemy rosters are not fully listed on any reachable site; the patterns below are the observable kinds (all behaviour numbers are memory unless stated). In the base game the enemies are human troops and defensive machines; none chase a machine across the map except in specific levels.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Foot soldiers standing in a camp | Idle in a spot, turn toward the machine when it is near (about 15 m), walk to it and melee; die to one hard impact or fire; ragdoll (memory) | `goblin` (small hunched, humanoid) |
| E2 | Patrolling foot soldiers | Walk a loop path, become E1 on seeing the machine | `goblin` with patrol path |
| E3 | Archers on walls or ground | Stand still, fire an arrow every few seconds at the machine within range (about 25 m), light damage per arrow | `skeleton_warrior` (bone archer) |
| E4 | Heavy armoured troops | Slower, more health; shrug off small hits; killed by a heavy impact or explosion | `haunted_armour` |
| E5 | Mounted or fast units | Charge the machine at high speed, one impact each | `wolf` (fast runner) |
| E6 | Siege machines (catapults, ballistae) | Stationary; aim at the machine every few seconds; fire a heavy projectile; destructible as blocks | new model: "rickety wooden launcher on stone wheels" |
| E7 | Bomb carriers or explosive barrels | Run at the machine and explode on contact, or sit as hazard; blast radius about 6.5 blocks (the player's bomb value) | `hover_mine` (floating armoured ball) |
| E8 | Fire throwers | Set blocks alight at short range | `fire_sprite` |
| E9 | Wall and gate defences | Stationary block structures; the real target of many levels | props (`gate_tower`, `stone_wall_segment`) |
| E10 | Cargo or bait objects | Not an enemy: an object that must be moved or kept intact | `treasure_chest` as cargo |
| E11 | Giant or boss machines (a few levels) | A large block-built opponent with weapons, killed by breaking its core blocks (memory) | `mech_walker` |
| E12 | Civilians or livestock (memory) | Wander or flee; a few levels penalise harming them (memory) | `goat`, `bird` |
| E13 | Level-editor armies | Placed groups using E1-E5 behaviour with chosen counts | (same as E1-E5) |
| E14 | Multiplayer opponents (other players) | Human builds a machine and fights; our AI: a bot that picks a stored machine design from a list of 6 (wedge ram, catapult, flamer, spinner, flyer, crawler) and drives it toward the player's machine with key presses at intervals; avoids pits; fires weapons when the target is in a cone; retreats when its machine has lost over half its blocks | `s_robot` driver icon on a bot-built machine |

## 6. Goals and achievements

Win a level by meeting its objective; lose when the machine is destroyed, the time runs out (only some levels, memory) or the player gives up and resets. There is no health: the machine is the health.

- **Goal**: build a machine that meets each level's objective, island after island, until all four are cleared.
- **Win**: the level's objective (destroy the target, kill the soldiers, carry or reach the object) is met; LEVEL CLEAR.
- **Lose**: no hard loss; a broken or stuck machine means stop, rebuild and run again (a few levels have a time limit, memory).

**Unit 1 must-complete** (each one a check can tell is done):
- Place at least one moving block (a powered wheel) and bind it to a key.
- Start the run and drive the machine off the start platform.
- Topple the farm building target (its blocks knocked off their base).
- See LEVEL CLEAR and the next level open.

Achievement kinds (ours, own words):
1. Finish a level on the first try.
2. Finish a level with fewer than a set number of blocks.
3. Finish using a machine that never touches the ground.
4. Finish without using fire.
5. Finish using only one weapon kind.
6. Knock down a large number of enemies in one run.
7. Carry cargo a long distance.
8. Reach a high altitude with a flying machine.
9. Reach a high speed.
10. Use every block category once in a single machine.
11. Win a level with a machine using only a few wheels.
12. Finish an island.
13. Finish all islands.
14. Build and run a machine with a timer or sensor logic.
15. Break a boulder with a thrown or launched machine.
16. Survive a bomb blast with no block lost.
17. Share a machine to the community list.
18. Pass a level made in the editor.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title "Besiege", the four island names and the campaign map | Own title and four own island themes (new records) |
| Every one of the 55 levels (layouts, goals, maps) | Our own level list written as rules; not copied |
| The block names and exact kit (wooden block, spiked ball, boulder, etc.) | Our own block kit, generic words only |
| Soldier models, uniforms and banners | Section 5 replacements |
| Campaign story, characters, voice lines | None kept; own wording |
| Music and sounds | Our own sound list from `sounds.json`; new music |
| Steam workshop machines of real players | Not used |

Not-allowed list for the building agent: no original level, island or map copy; no original block art; no original soldier or banner look; no original music or sound; no workshop machine copies; no original icon or logo.

## 8. Match against what we already have

**Base**: block sandbox (1 m voxel world, first person, mining and placing, creature AI). It has no rigid bodies, no joints, no wheels, no projectiles with physics other than a bow arrow; so the game is largely a new physics system built on the engine. Hand-built levels via the block editor are possible; nothing places creatures or goals in them.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Free orbit camera | Cursor camera (free pan, zoom, turn; walking sim) and the level editor's free camera | 50 | Orbit the cursor camera round the machine in build mode (rescored from 5) |
| M2 Follow camera and camera block | Third-person fixed offset | 25 | Add a target follow with modes |
| M3 Pause and slow time | `real-time-pause` (time scale 0) and `bullet-time` (scale 0.3) | 80 | Bind both to the run; free the meter (rescored from 35) |
| M4 Block attach by face | Block place on faces | 45 | Machine blocks as entities attached by joints, not voxels |
| M5 Rotate, flip, mirror | Block orientation for stairs only | 20 | New |
| M6 Scale of blocks | None | 0 | New |
| M7 Block parameters sliders | Pause menu sliders only | 15 | A block parameter panel |
| M8 Key mapping | One key table, a record's `keys` moves actions | 40 | Per-block key fields and a binding panel (rescored from 5) |
| M9 Block limits | None | 0 | A level data field |
| M10 Copy, undo, group | Block editor undo, fill box | 35 | Reuse editor undo and box tools for machine edit |
| M11 Save and load machines | Sandbox save JSON | 40 | Machine file, similar format |
| M12 Rigid-body physics | Balls and boxes base: mass, friction, bounce, stacking, sleep | 45 | Boxes never turn: rotation and joined bodies are the big build (rescored from 0) |
| M13 Breakable joints | Physics `joints` ropes and rods with `breaks` | 45 | Rigid joints between blocks with a force limit (rescored from 0) |
| M14 Hinges and joint kinds | None | 0 | New |
| M15 Sliders, pistons, springs, winch | Physics rope and rod joints | 20 | Powered length joints (rescored from 0) |
| M16 Wheels and cogs | None | 0 | New |
| M17 Grabber, decoupler, pin | None | 0 | New |
| M18 Flight and aerodynamics | Flight mover's lift and stall model (whole craft, not parts) | 30 | Lift per wing block (rescored from 5) |
| M19 Mass classes | Physics kinds carry mass (boulder 300 kg, stone block 80 kg) | 80 | Data per block kind (rescored from 0) |
| M20 Tick damage | Lava harm 3 per 0.6 s (data) | 30 | Per-block damage rule |
| M21 Impact damage | Fall damage rule | 25 | Speed-change damage on blocks |
| M22 Cannon and shrapnel | Guns base projectiles (gravity, pellets, blast) | 55 | Fire from a machine block (rescored from 40) |
| M23 Crossbow | Bow arrows | 55 | Machine-mounted bow |
| M24 Fire and flamethrower | Burning creatures flames, lava; no fire spread | 20 | Flammable blocks and spread |
| M25 Water cannon, vacuum | Water spring rills only | 10 | Force fields |
| M26 Explosives | Guns base explosives (rocket blast 3.5 m, frag fuse) and the area attack | 60 | Bomb block on impact speed or fire (rescored from 45) |
| M27 Destructible buildings | Blocks can be broken by player and by boomer | 40 | Make buildings from joined blocks |
| M28 Sensors, timers, gates | None | 0 | New logic blocks |
| M29 Campaign goals | Quests and missions (defeat n, counted events) plus physics goal zones | 60 | Destroy-target counter (rescored from 35) |
| M30 Level chain | Record `next` chain | 70 | Data only |
| M31 Sandbox mode | Block sandbox | 50 | Spawn a flat arena |
| M32 Level editor | Level editor places models, level pieces and creatures | 45 | Add goal zones and armies (rescored from 30) |
| M33 Multiplayer / workshop | None | 0 | Skip; bot play only |
| M34 Achievements | Per-base list in data | 70 | New list; some need new counters |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Camp soldiers | Hostile creature that chases within 16 m | 70 | Tune sight range and speed |
| E2 Patrol soldiers | Wander only, no loops | 35 | Path loop data |
| E3 Archers | `skeleton_warrior` ranged bolts 6-11 m | 85 | Data tune only |
| E4 Heavy troops | Creature health and armour data | 75 | Data |
| E5 Fast chargers | `wolf` hostile 2.4 speed | 80 | Data |
| E6 Siege machines | Ranged creature, static `turret` model | 55 | Turret behaviour of creature with long windup |
| E7 Bomb carriers | Boomer windup area attack | 65 | Rename and repaint model |
| E8 Fire throwers | Ranged bolts, no fire | 40 | Fire effect |
| E9 Wall defences | Props, no destruction by machine | 30 | Joined blocks |
| E10 Cargo | Physics bodies carried (G) and scored in goal zones | 60 | Machine grabbers carry them (rescored from 20) |
| E11 Boss machines | Boss code, no creature uses it | 40 | A boss creature entry plus break-points |
| E12 Civilians | Wandering passives | 80 | Data |
| E13 Editor armies | Level editor places creatures | 45 | Group placement and counts (rescored from 15) |
| E14 Bot opponents | Sandbox bot, no vehicle driving | 5 | Entire machine-driving bot |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 55 campaign levels | Record chain, none | 20 | Write level records |
| F2 Four islands themes | Biome templates | 45 | New palette records |
| F3 Sandbox maps | Endless chunks | 40 | A flat arena record |
| F4 Level goals kill/destroy/carry | Missions (defeat, events) and physics goal zones | 60 | A destroy goal (rescored from 25) |
| F5 Workshop sharing | None | 0 | Skip |
| F6 HUD for a machine builder | Sandbox HUD, no block menu | 20 | Category tab UI |
| F7 PS1 look | PS1 renderer | 90 | As is |
| F8 Sound | 54 ids incl. explosion, shoot | 70 | Add creak sound |
| F9 Auto-player plays the game | Sandbox bot | 5 | A machine designer bot, huge |
| F10 Unit 1 farm field level | Fixed level, physics boxes, LEVEL CLEAR | 50 | A barn of physics boxes, a topple check, the build mode first (needs M12, M4) |

Counts: 34 mechanics + 14 AI + 10 features = 58 rows. At 80 or more: 6 (M3, M19, E3, E5, E12, F7) of 58 = 10%.

## 9. To build (everything under 80)

**Code**
1. Rigid-body step with joints that break, mass, friction, contact (lifts M4, M12-M18, M21, M27, E6, E9, E11, F10).
2. Machine block kit and attach rules, parameters and key bindings (M4-M8, M11, M14-M17).
3. Build-mode orbit and follow camera (M1, M2).
4. Weapons: cannon, shrapnel, crossbow, bomb, flame, fire spread (M22-M26, E7, E8).
5. Goal kinds: destroy, kill, carry (M29, F4, E10, F10).
6. Logic blocks (M28).
7. Editor extension to place goals and enemies (M32, E13).
8. A machine-driving bot for multiplayer opponents and the auto-player (E14, F9).
9. Patrol loops (E2).

**Model / art**
- Wooden launcher on stone wheels (E6), a block-built boss machine look (E11).
- picture wanted: a block kit sheet (wheel, hinge, plate, cannon) in PS1 style, to fix the look of the machine parts.

## 10. Not verified

- Looked up: Wikipedia (55 levels, four islands, modes, dates, level editor, multiplayer December 2017); Steam store page (70+ blocks, 200,000 workshop machines, features); Miraheze technology wiki and a Steam community mechanics guide (all block numbers in section 2 marked looked up); a search summary for the four island names and that the water expansion adds 8 blocks.
- Still from memory: enemy roster and every enemy number in section 5, the block-limit rule, mirror mode, key set, the sandbox map count, the level gating, the fire spread rule, achievements list, joint breaking forces, destructible building details, and time-slow controls. The reachable pages gave no enemy list.
- Edition doubt: the Miraheze list mixes DLC blocks into its names; they were left out of counts.
- Our project: read WHAT_WE_HAVE only; no code opened.
- Owner flag: Besiege's unique trademark is machine building as the whole game; our replacement keeps the mechanics under our own names.
- Deepen pass 30 Nov 2026: one web search (a fan wiki summary) for the per-island level split (15, 10, 10, 17 = 52, against 55 on Wikipedia; kept as "about"). The unit table's sizes, minutes, island themes and the first level's farm target are memory. Rescored 15 section 8 rows against WHAT_WE_HAVE (cursor camera, time pause and bullet time, key table, balls and boxes physics with joints, flight mover, guns, missions, level editor creatures): 7% -> 10%; added F10.
