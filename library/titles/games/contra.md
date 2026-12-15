# Breakdown: Contra (1987 arcade, 1988 home version; two-player co-op, the second player is AI)

Facts: Wikipedia "Contra (video game)" (stages, weapons, lives, continues, two-player rules, version differences); the community disassembly docs on GitHub (an enemy glossary: hit points and behaviours per enemy, home version). Gaps are marked "(memory)". Where the arcade and home versions differ, the home (8-stage) version is the base.
Our side: `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

You and a partner run and shoot through eight stages against an alien-backed army. You aim in eight directions, jump in a somersault, drop prone, and die from one touch of an enemy or bullet. Pick-ups change your gun until you die, and then you drop back to the plain rifle. Most stages scroll sideways; some are fixed-screen indoor corridors seen from the front, one climbs vertically, and each ends on a boss. Remove one-hit death with fast pressure, the eight-way aim, or the swap-and-lose weapon pick-ups, and it stops being this game.

## 2. Mechanics

**Camera and view**
- **Side-scroll**: the camera follows you right; it does not scroll back (memory). Some stages scroll up (climb) or are fixed screens (boss walls).
- **Indoor corridor stages**: you face into the screen and shoot targets on the back wall; you move left and right only. 2 of the 8 stages (the arcade had a time limit here; the home version has none).

**Movement**
- **Run, jump, prone**: run left/right; jump is a somersault (you are hit-able in it); down while standing makes you prone, which dodges high bullets; down plus jump drops through thin platforms (memory).
- **Water**: wading in water, you can dive; while underwater you cannot shoot (memory).
- **Falls**: falling into a pit costs a life.

**Combat**
- **Eight-way aim**: shoot in 8 directions, standing or running (when running you shoot forward; aim up/diagonal with the pad).
- **One-hit death**: contact with an enemy or bullet, a fall, or (in the arcade) a missed corridor timer costs a life. After death you respawn at once with brief protection (memory) and the plain rifle.
- **Default gun**: plain rifle, unlimited ammo, a few bullets on screen (memory).
- **Weapons (from capsules)**: rapid-fire gun, machine gun, a corkscrew fire gun, a five-way spread gun, and a strong beam; a barrier gives brief invulnerability. Capsules are shot out of a flying carrier or opened sensor boxes; the home version adds an item that clears the screen. Taking a new gun replaces the old one. Damage class (from the disassembly): player weapon strength steps default 0, fire 1, machine 2, beam 2, spread 3 (this raises boss hit points on the last stages).
- **Rapid bullets**: a pick-up raising how fast you fire (memory: stacks with the gun).

**Resources and scoring**
- **Lives**: 3 to start; the cheat code on the title screen gives 30. Extra lives from score (thresholds from memory).
- **Continues**: 3 (arcade), on the home version a few; running out in co-op lets you borrow the partner's spare lives.
- **Score**: points per enemy and boss (not looked up for the home version).

**World rules**
- **Hazards**: pits; exploding bridges that fall as you cross; floating rocks; moving flames on a bridge; falling rocks; fire beams (vertical and horizontal, random duration); spiked walls, some that rise when you get close; mining carts that roll.
- **Boss walls**: a fixed screen with a defended wall or a big creature; you must destroy the cores and plates.
- **Difficulty after a clear**: enemy hit points on the last stage rise with the number of times the game was finished (the disassembly shows a game-completion count in the formulas).

**Saving and UI**
- **HUD**: lives shown as small medals at the top; score; no health bar; no saving.
- **Sounds**: shot, hit, death, pick-up, boss and stage music per stage (all our own).

## 3. Themes and features

- Military sci-fi: jungle, concrete base, waterfall cliff, snow field, energy plant, hangar, alien lair.
- Two-player co-op at once (home and arcade); our second player is AI.
- Tone: loud, relentless, one-mistake-and-you-die.
- A hidden title-screen code for extra lives.

## 4. Level layout and count

- 8 stages in the home version (7 in the arcade). The home version has: a side-scrolling start, an indoor corridor base, a vertical climb, a second corridor base, then four side scrollers (snow, energy, hangar, lair). Our layout: any mix, keeping 4 side-scroll, 2 corridor, 1 climb, 1 final lair-type.
- Every stage ends on a boss or defended wall; each is a fixed screen.
- Corridor stages: 4-8 rooms, each a wall of cores and shooters; no time limit in the home version.
- Run length: about 3-5 minutes a stage, 25-35 minutes for a full clear (memory).
- Gates: none; pure sequence, no stage select.

## 5. Everything with AI

Health class: the player dies in one hit; ordinary enemies die in 1 hit; turrets 8; bosses 16-71 (home version); final stage enemies scale with game completions.

| # | In the original (grouped) | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Foot soldier | 1 HP; runs toward you; turns at edges (at most 2 turns) or walks off; may shoot; spawns from the screen edge | **Tunnel imp** [`imp`] |
| E2 | Sniper | 1 HP; stands and fires 3 bullets, or crouches and fires 1 or 3; hides behind rocks | **Ridge goblin** [`goblin`] |
| E3 | Red-clad carrier soldier | 1 HP; drops a weapon capsule when killed (the arcade) or a capsule via sensor | **Amber imp**: [`imp`] tinted amber |
| E4 | Flying carrier | 1 HP; crosses the screen left to right in a wave, carries a capsule | **Relay saucer** [`tiny_ufo`] |
| E5 | Sensor box | 1 HP when open, invulnerable when closed; opens on a timer; drops a capsule | **Shutter pod** [`treasure_mimic`] |
| E6 | Rotating gun | 8 HP; fires in any direction, 1-3 bullets per burst | **Pivot turret** [`turret`] |
| E7 | Red turret | 8 HP; rises from the ground, shoots, sinks back | **Burrow cannon** [`spore_puff`] |
| E8 | Wall cannon | 8 HP; indoor only; shielded; fires in set directions | **Wall maw** [`snapping_clam`] |
| E9 | Wall plating and plated door | 10-32 HP; blocks a boss wall; takes hits then opens | **Slate shield**: new model, a flat stone slab |
| E10 | Hidden diver | 1 HP; hides in water, pops out, lobs a mortar that splits in 3 at the top | **Lurker crab** [`crab`] |
| E11 | Mounted gunner | 10 HP; fires after a delay set by its data | **Bunker bot** [`robot_guard`] |
| E12 | Roller | 5 HP; rolls along the floor toward you | **Rolling gear**: new model, a spiked wheel |
| E13 | Indoor soldier waves, jumping soldier, grenade launcher, group of four | 1 HP each; run across, jump across, lob grenades, or four enter, fire at most 2 times, split and exit; generators send them in fixed patterns | **Hall drones** [`wheel_sentry`] and [`security_drone`] |
| E14 | Core and wall turret | 4-16 HP; opens after a delay; may be plated; killing all cores opens the electric gate | **Heart lamp** [`floating_eye`] |
| E15 | Twin-helmet boss | 10 HP each; moves in and out; spawns seeking orbs (1 HP) | **Twin masks** [`ghost`] x2 and **seeker orbs** [`fire_sprite`] |
| E16 | Eye boss | 16 HP; fires a ring of fire (the ring has 2 HP) | **Gaze lamp** [`floating_eye`] larger |
| E17 | Cliff dragon boss and tentacle | Mouth 32 HP; arm orb 16 HP, 5 attack patterns | **Cave wyrm** [`wyrm`] |
| E18 | Floating platforms, moving flames, falling rocks | Not killable; platforms slide; flames pace a bridge; rocks fall from a cave | Hazard props; **rock cave** [`cave_mouth`] |
| E19 | Snow grenade thrower and tank | Tank 71 HP; advances, stops, fires bullets, re-aims | **Walker mech** [`mech_walker`] |
| E20 | Alien carrier boss | 32 HP; fades in; spawns saucers and drop bombs (1 HP each) | **Mother disc** [`tiny_ufo`] large |
| E21 | Fire beams | Vertical beam triggers by proximity; horizontal ones random duration; not killable | **Arc emitters**: new prop |
| E22 | Giant soldier boss | 64-88 HP by your gun; walks, jumps, throws spiked discs; no more after 4 throws until it jumps | **Stone giant** [`stone_golem`] |
| E23 | Hangar claws and spiked walls | Claws descend and retract, some seek you; wall 16 HP rises when close | **Press jaws**: new prop |
| E24 | Mining cart and its generator | 3 HP; rolls, reverses at walls; stationary one starts when you land | **Rail trolley** [`cart`] |
| E25 | Mortar boss and soldier waves | Mortar 8 HP; soldier generator sends up to 30 waves | **Siege launcher** [`cannon`] |
| E26 | Alien worm mini-boss and offspring | HP rises with gun and completions (about 55+); opens mouth, spawns 2 HP seekers | **Hall serpent** [`sand_worm`] |
| E27 | Alien mouth and insect gel | HP 4+; spawns 1 HP gel that freezes then homes | **Mire maw** [`carnivorous_plant`] |
| E28 | Jumping spiders and egg | Jump ceiling to floor; egg 24+ HP spews spiders | **Cave spiders** [`spider`] |
| E29 | Final boss heart | HP about 55 plus per gun; pulsing; opens a shield | **Pulse core** [`carnivorous_plant`] enlarged |
| E30 | Partner player 2 (AI) | See below | **Partner trooper** [`h_soldier`] |

Partner AI: follows within 6 m; takes the lead off-screen if the player stalls; shoots at the nearest enemy; picks up capsules it passes; does not use prone; dies like the player; and may use its spare lives if the player is out (borrow rule).

## 6. Goals and achievements

- Goal: reach and destroy the last boss. Lose: all lives and continues gone.
- Achievements: clear stage 1 without dying; pick up each gun kind; kill 10 soldiers in a stage; clear a stage with the plain gun only; get 30 lives with the code (hand-set); clear a boss wall in one life; destroy every capsule carrier in a stage; clear a corridor stage; reach stage 4; reach stage 8; beat the game; beat the game on one life; beat it with no continues; finish with the partner alive; finish with the beam gun held at the end; survive a barrier timeout; clear a stage prone-only for 10 s; stand on a falling bridge for 5 s; destroy 8 turrets with 8 shots; defeat the final boss in one burst.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title "Contra", the two commando heroes and their names, the alien invader and its designations (all boss names) | **Breakout Run**; heroes **Partner trooper** and **Lead trooper** [`h_soldier`, `h_marine`]; final boss **Pulse core** |
| Every enemy and boss in section 5 | Section 5 replacements |
| Weapon letters F, S, L, M, R, B and their falcon capsule look | **Spark gun, wide fan, beam, quick-fire, rate-up, shield bubble**; capsule is a **glowing pill** [`gem` recoloured] |
| The Konami code | Our own title-screen code (any four moves) giving 30 lives |
| The 8 stage layouts, backgrounds and boss rooms | Our own hand-built levels; counts only |
| Music and sound effects | Our `shoot`, `hit light`, `explosion`, `powerup`, `game_over`, `level_clear` sounds; `music_walk` |
| The soldier uniform and bandana silhouette | Our `h_soldier` and `h_marine` |

Not-allowed list: the title; hero and boss names; the capsule falcon icon; the code; every stage's exact layout and boss room; the tune and effects; the red-sensor look; the bandana look; the alien heart design.

## 8. Match against what we already have

Base it would run on: Walking sim (fixed levels, `mover` locked to one axis, third person) for movement and camera; the block sandbox for creatures, bolts, health and hurt flashes. Both are first person or no-combat; neither has an eight-way aim or a one-hit death.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Side-scroll camera | `cam.offset` to the side, `mover.lock` | 45 | No bounds, no one-way scroll |
| M2 Corridor stage view | none | 5 | New camera and movement |
| M3 Run and jump | walking `mover` speed 4, jump 1 m | 45 | Add somersault pose, air control |
| M4 Prone | none | 0 | New |
| M5 Water wade and dive | sandbox water (first person) | 10 | New |
| M6 Eight-way aim | none | 0 | New |
| M7 Shooting and bullets | sandbox bow arrow and creature bolt | 25 | Rapid fire, 8 directions, on screen cap new |
| M8 One-hit death and respawn | death bundle, 20 health | 20 | New life model |
| M9 Weapons by capsule | `items.json` pickups | 20 | Replace-on-pickup rule new |
| M10 Barrier | none | 0 | New |
| M11 Lives, continues, borrow | none | 10 | New |
| M12 Konami-style code | none | 5 | New |
| M13 Score and extra lives | achievement counters | 20 | New |
| M14 Hazards (pits, beams, rocks) | `harms` block, 8 m fall snap | 25 | New moving ones |
| M15 Exploding bridge | none | 0 | New |
| M16 Boss wall (cores and plates) | sandbox boss bar | 25 | New wall target rules |
| M17 Co-op partner | tamed pet follows and fights | 35 | New aim and shoot AI |
| M18 HUD (lives medals, score) | one text label | 25 | New icons |
| M19 Sound | `shoot`, `hit`, `explosion`, `powerup`, `game_over` | 85 | Data only |
| M20 Hard repeat (HP by clears) | none | 5 | Data set |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Foot soldier | `imp` model; sandbox hostile | 25 | Edge-turn run is new |
| E2 Sniper | `goblin`; ranged creature | 35 | Stand/crouch states new |
| E3-E5 Carriers and sensors | `tiny_ufo` model | 15 | Wave flight, capsule drop new |
| E6-E8 Turrets | `turret` model; ranged creature | 40 | Rotating aim, rise and sink new |
| E9 Plating and door | none | 5 | New |
| E10 Hidden diver | `crab` model | 15 | Ambush rule new |
| E11 Mounted gunner | `robot_guard`; ranged | 35 | Delay fire |
| E12 Roller | none | 5 | New |
| E13 Waves and generators | sandbox spawning | 20 | Scripted patterns new |
| E14 Cores | none | 10 | New |
| E15-E17 Early bosses | sandbox boss code (`slam`, `volley`) | 30 | Phases new |
| E18 Hazard props | `platform_floating` prop | 20 | Movement new |
| E19-E20 Tank and carrier boss | `mech_walker`; dragon `breath` | 30 | New |
| E21 Fire beams | none | 5 | New |
| E22 Giant soldier | `stone_golem`; slam | 30 | Jump and throw rule new |
| E23-E25 Hangar set | `spike_trap`, `cart`; boss code | 20 | New |
| E26-E29 Lair set | `spider`; climber | 25 | New |
| E30 AI partner | tamed wolf pet | 35 | New |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 8-stage chain | `next` chain, level editor | 45 | Levels must be hand built |
| F2 Stage types (side, corridor, climb) | level pieces, textures | 35 | Corridor and climb new |
| F3 Boss at every stage end | sandbox boss bar | 30 | New |
| F4 Main menu with code | `game.cpp _menu` | 70 | Code entry new |
| F5 Pause menu | `hud.cpp pause_menu` | 85 | Reuse |
| F6 Achievements | `achievements.cpp` | 55 | New counters |
| F7 Auto-player | walking-sim bot | 5 | Knows nothing of enemies |

Counts: mechanics 20 + AI 18 (grouped rows) + features 7 = 45 rows. At 80 or more: 2 of 45 (4%) (M19, F5).

## 9. To build (everything under 80)

**Code**
1. Shooting platformer: eight-way aim, bullets, rapid fire, prone, somersault, one-hit death, lives and continues, borrow (lifts M3, M4, M6-M8, M10, M11, M13, E1, E2).
2. Enemy set in the walking sim: edge-turn runner, turret kinds, hidden diver, rollers, waves from generators (lifts E1-E13, E21, E23, E24).
3. Weapon pick-ups: capsule carriers, replace rule, five gun kinds, barrier (lifts M9, M10, E3-E5).
4. Boss framework: cores, plates, phases, spawn limits, stage scaling (lifts M16, M20, E14-E17, E19-E29, F3).
5. Corridor and climb stage types: camera, back-wall targets, vertical scroll (lifts M2, F2).
6. AI partner: follow, aim, borrow (lifts M17, E30).
7. HUD counters, code entry, achievements, auto-player for shooting (lifts M12, M18, F4, F6, F7).
8. Hazards: exploding bridge, beams, rocks, flames (lifts M14, M15, E18, E21).
9. Eight hand-built stages (lifts F1).

**Model / art**
- New models: slate shield, rolling gear, arc emitter, press jaws, capsule pill, sensor pod variants.
- picture wanted: a side-scroll scene with the trooper, an amber imp and the capsule pill at 276 x 191.

## 10. Not verified

- Looked up: Wikipedia (8 NES stages and their last four names, arcade 7, 3 lives, 30 with the code, 3 continues, borrow rule, capsule letters, version differences); the GitHub NES disassembly docs (enemy hit points and behaviours, the weapon strength formula, boss formulas by completions).
- From memory: scroll never goes left; somersault and prone details; underwater shoot rule; score values and extra-life points; barrier length; rapid bullets stacking; run length; HUD medals; bullets on screen cap; level counts of rooms in corridors; the partner behaviour is our own design.
- Project: only `WHAT_WE_HAVE.md`.
- Owner decision: the one-hit death, eight-way aim and the swap-and-lose weapon system are the signature; kept as mechanics, renamed.
