# Breakdown: Metal Slug (1996 arcade, first game; two players, a second player would be AI)

Facts: Wikipedia "Metal Slug (1996 video game)" and "Metal Slug" series page (six missions, control scheme, weapon rules, POW bonus, tank hits, ports); a Sega Retro summary read through web search (mission and boss names); a Wikipedia tank note. Sites that refused or were skipped: Fandom (402), Sega Retro direct read (bot wall), Giant Bomb, GameFAQs. Numbers not confirmed are marked "(memory)" and listed in section 10. Edition: the first game only. Later-game things left out: mummies, a second weapon slot, characters chosen freely, the fat-soldier change, the alien final boss.
Our side: `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

A run-and-gun shooter: you run right through a war, shooting soldiers and machines, blowing up scenery, saving prisoners who give you guns, and climbing into a small cannon tank that you can leave and jump out of. One hit kills you, but the tank takes several hits first, so keeping it alive is the game. The scenery is hand-animated and everything is packed with visual jokes and detail. Remove the one-hit death, the drivable tank, the rescued prisoners or the destructible scenery and it stops being this game.

## 2. Mechanics

**Camera and view**
- **Side-scroll**: the camera follows to the right across six missions; most scenes scroll one way (memory). Some parts pause on a fixed screen for a boss.
- **Scenery depth**: several layers behind the action, some destructible.

**Movement**
- **Controls**: one joystick and three buttons: shoot, jump, grenade (Wikipedia). Slug vehicles reuse them (cannon, jump, vulcan, memory).
- **Run, jump, crouch**: run both ways; jump; crouch to dodge low fire and to shoot while crouched (memory).
- **Aim up and down**: aim up while standing; aim down while jumping (memory).
- **Water**: wading is allowed; deep water ends a run on foot (memory).
- **Falls**: falling off the stage costs a life (Wikipedia).

**Combat**
- **One-hit death**: being hit, colliding with solid obstacles, or falling off costs a life (Wikipedia). On foot you die from any bullet or melee.
- **Handgun**: the starting gun with unlimited ammo, semi-automatic in this game (the automatic one is a later game, per Wikipedia).
- **Knife**: a close melee that kills most soldiers at once (Wikipedia).
- **One weapon at a time**: you hold exactly one weapon (Wikipedia). New weapons replace the old one. Weapon kinds in this game: heavy machine gun, rocket launcher, flame shot, shotgun (kinds only, memory); each has a limited ammo count (counts memory).
- **Grenades**: limited; replenished by finding a supply (Wikipedia). Starting count 10 (memory).
- **Prisoners**: freed prisoners hand out random items or weapons (Wikipedia). At the end of a mission you earn a score bonus per prisoner freed (a search summary says 10,000 points each, memory); dying wipes that mission's tally (Wikipedia).
- **Tank (the first small vehicle)**: gives you cover; it takes three direct hits before it is destroyed (Wikipedia). Cannon bombs are limited and the vulcan guns are unlimited (Wikipedia). Walking into a tank mounts it; you can jump out; a wrecked tank can be left empty. An enemy chaser tank has a shield you must destroy first (Wikipedia).
- **Destroyable scenery**: much of it can be shot; some reveal power-ups (Wikipedia).

**Resources and scoring**
- **Lives**: starting lives and extra-life points (memory). Running out ends the game unless credits are added (Wikipedia).
- **Continues**: credit-based (Wikipedia: insert credits).
- **Score**: per enemy and boss, plus the prisoner bonus (memory for amounts).
- **Combat School**: a training mode on one home port; skipped.

**World rules**
- **Hazards**: bridges that break, mines, water, falling debris (memory).
- **Boss area**: a fixed area with a big machine.

**Saving and UI**
- **HUD**: lives, score, grenade count and ammo at the top; "Insert coin" screens; no saving (memory).
- **Two players**: both on screen together; in the first game the red character is for player 1 and the blue one for player 2 (Wikipedia).

## 3. Themes and features

- Hand-drawn comic war: a lively cast, warm colour, gags in the background, loud sounds.
- A tiny cannon tank as a character in its own right.
- Six missions: forest, a pre-dawn river or village, a caravan of tanks, a desert valley, a city, and the final military base and sea (names from the Sega Retro summary: Forest, Morning Glow, Iron Cavalry, Death Valley, City, Memorial Sea).
- Tone: relentless and funny rather than grim.
- Two players, shared screen.

## 4. Level layout and count

- 6 missions (Wikipedia, series page). Each is about 3-6 minutes (memory); a full run about 30 minutes (memory).
- Each mission ends in at least one boss; mission 2 and 3 have two bosses (Sega Retro summary). Missions are fixed sequence.
- Layout style: a long side-scrolling stretch with set-piece ambushes, a tank section, hidden prisoners behind scenery, and one boss fight at the end.
- Our layout: any six places, keeping: 2 forest-type, 1 tank convoy, 1 city, 1 sea or base, 1 final lair; 3-4 prisoners hidden in each mission (memory for counts).
- Gates: none; no stage select.

## 5. Everything with AI

Original soldiers are one-hit; machines have hit points (numbers memory unless noted). Our replacements all differ from the original's soldiers and machines.

| # | In the original (grouped) | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Rifle soldier | Walks or runs toward you; shoots a short volley at medium range; 1 hit; sometimes jumps; spawns from off-screen and from vehicles | **Burrow imp** [`imp`] |
| E2 | Knife soldier | Runs at you to melee; 1 hit; dies to a thrown grenade or knife | **Ridge goblin** [`goblin`] |
| E3 | Grenade thrower | Stops and lobs a grenade in an arc; 1 hit | **Mud goblin** [`goblin`] tinted brown |
| E4 | Bazooka soldier | Kneels and fires a slow rocket; 1 hit; the rocket can be shot | **Rocket skeleton** [`skeleton_warrior`] |
| E5 | Prisoner (POW) | Tied up, sits or hops; freed by touch; gives a random item and runs off; some hide behind scenery | **Lost villager** [`h_civilian`], [`s_granny`] |
| E6 | Soldier waves from vehicles and hatches | Jump out of a truck or boat and run at you; set patterns | **Hatch crawlers** [`rat`] |
| E7 | Small attack helicopter | Hovers, fires bullets, drops bombs on a pass; a few hits | **Wasp squad** [`wasp_swarm`] |
| E8 | Small boat or raft | Floats toward you, one or two gunners | **Fish skiff**: new model, a small raft |
| E9 | Scout tank | Rolls toward you, fires a cannon and machine gun; 5-10 hits (memory); explodes | **Beetle tank** [`giant_beetle`] |
| E10 | Big tank (convoy) | Heavier armour, slower, cannon + guns; 20+ hits (memory) | **Iron beetle** [`mech_walker`] |
| E11 | Chaser vehicle with shield | Has a shield plate to shoot off first (Wikipedia), then a body | **Shield walker** [`robot_guard`] |
| E12 | Wall cannon and turret | Fixed; rotates, shoots bursts; 8-15 hits (memory) | **Pivot turret** [`turret`] |
| E13 | Mine and trap | Fixed or floating; explodes on touch; destroyable | **Hover mine** [`hover_mine`] |
| E14 | Walking mortar | Fires arcs from a distance | **Siege launcher** [`cannon`] |
| E15 | Mission-1 boss (flying/armoured, Tetsuyuki per summary) | Large; moves back and forth; fires bullets and bombs; 30-60 hits (memory) | **Brass hornet**: new model, a large hornet |
| E16 | Mission-2 bosses (a small walker and a bomber) | Walker: steps toward you, fires; bomber: crosses overhead and drops a line of bombs | **Stone giant** [`stone_golem`] and **Sky wyrm** [`wyrm`] |
| E17 | Mission-3 bosses (a pilot-type sub-boss and a tank-walker) | Jump and shoot; tank-walker boss with big cannon | **Ogre captain** [`armoured_ogre`] and **Foundry walker** [`mech_walker`] |
| E18 | Mission-4 bosses (two machines) | A pair of vehicles that fire together | **Twin crawlers** [`scorpion`] x2 |
| E19 | Mission-5 boss | A large armoured machine with turrets and cannon | **Fort walker** [`stone_golem`] large |
| E20 | Final boss (a giant bomber, Hi-Do per summary) | Flies the screen, drops bombs, fires cannons from many points, phased | **Sky fortress**: new model, a flying saucer base |
| E21 | Partner player 2 (AI) | Described below | **Partner trooper** [`h_soldier`] |
| E22 | Slug (your tank) | A vehicle: enter, jump out, 3 hits then destroyed; cannon bombs limited | **Our cart tank**: new model, a small boxy tank |
| E23 | Destructible scenery | Breakable props, some drop items | [`crate`], [`barrel`], [`fence_segment`] etc. |

Partner AI: follows within 8 m; targets the nearest soldier; throws a grenade at clumps; walks to prisoners and frees them; enters the tank only if the player is not in it; dies like the player; shares score.

Roster is under 20 patterns grouped; boss patterns for all six missions are covered.

## 6. Goals and achievements

- Goal: clear all six missions and defeat the last boss. Lose: all lives and credits gone.
- Achievements: clear mission 1; rescue every prisoner in a mission; destroy the first boss; get 5 weapon types; destroy a scout tank with grenades; keep the tank alive to a boss; free 3 prisoners in a row; clear a mission with no deaths; use the knife 10 times in a mission; reach mission 4; reach mission 6; beat the game; beat it with one credit; beat it with the partner alive; destroy five scenery items in a row; clear a mission with the starting gun only; finish on fire with the rocket launcher held; shoot a falling bomb; survive a boss phase without crouching; beat the final boss in 60 seconds.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title "Metal Slug" and "Super Vehicle-001" | **Cart Brigade**; the vehicle is the **cart tank** |
| The red and blue heroes (Marco and Tarma), the rebel army and its general, all boss names | Our **Lead trooper** `h_marine`, **Partner trooper** `h_soldier`; the foe is the **Bog Army** |
| Every enemy, boss and vehicle in section 5 | Section 5 replacements |
| The six mission layouts, bosses' shapes and scenery gags | Our own hand-built levels; counts only |
| Weapon letters (H, R, S, F) and their icons | **Chain gun, rocket, scatter, flame** with our own icons |
| The soldier uniforms (tan with bandana) | Our `h_soldier`, `h_marine` |
| Music, shouts and sounds | Our sounds (`shoot`, `explosion`, `powerup`, `pickup_*`, `game_over`); `music_walk` |
| The prisoner look (bearded, tied) | Our `h_civilian`, `s_granny` |

Not-allowed list: the title; vehicle name; hero and boss names; the voice shouts; the weapon icons; the mission layouts and scenery gags; the prisoner icon; the music.

## 8. Match against what we already have

Base it would run on: Walking sim (fixed levels, `mover.lock` to an axis, side camera) for movement; the block sandbox for creatures, bolts and health. Neither has a shooting aim, one-hit death or vehicles; the walking sim has no combat at all.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Side scroll | `cam.offset`, `mover.lock` | 45 | No bounds, no layers |
| M2 Run and jump | walking `mover` | 45 | Add crouch |
| M3 Crouch | none | 0 | New |
| M4 Shoot and aim up | sandbox bow | 20 | New 2D aim |
| M5 One-hit death | death bundle | 15 | New |
| M6 Handgun and knife | melee, bow | 25 | Combine |
| M7 Weapon replace | `items.json` pickups | 20 | New rule |
| M8 Grenades | `area` attack | 25 | New player throw arc |
| M9 Prisoners | villagers (`h_*`) | 15 | Touch-free rule new |
| M10 Vehicle mount | none | 0 | New |
| M11 Vehicle hit points | `health` | 25 | New |
| M12 Destroyable scenery | block mining | 25 | New props |
| M13 Lives and credits | none | 10 | New |
| M14 Score and bonus | achievement counters | 20 | New |
| M15 Hazards | `harms` block | 25 | New |
| M16 Co-op | tamed pet | 30 | New |
| M17 HUD | one text label | 25 | New |
| M18 Sound | `shoot`, `hit`, `explosion`, `powerup`, `game_over` | 85 | Data only |
| M19 Water | sandbox water | 15 | New side view |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1-E4 Infantry | `imp`, `goblin`, `skeleton_warrior`; hostile/ranged | 35 | Side-run, arc grenade new |
| E5 Prisoner | `h_civilian`, `s_granny` | 35 | Free and reward rule new |
| E6 Waves | sandbox spawning | 20 | Patterns |
| E7 Helicopter | `wasp_swarm` flyer | 30 | New dropping bombs |
| E8 Boat | none | 5 | New |
| E9-E11 Tanks | `giant_beetle`, `mech_walker`, `robot_guard` | 30 | Shield rule new |
| E12-E14 Fixed guns and mines | `turret`, `hover_mine`, `cannon` | 40 | Aim and arc new |
| E15-E20 Bosses | sandbox boss code | 25 | Phases and parts new |
| E21 Partner AI | pet | 30 | New |
| E22 Cart tank | none | 5 | New |
| E23 Scenery | `crate`, `barrel` | 35 | Break and drop new |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 6-mission chain | `next` chain, level editor | 45 | Hand-built |
| F2 Boss at end | boss bar | 30 | New |
| F3 Continues and credits | none | 10 | New |
| F4 Pause menu | `hud.cpp pause_menu` | 85 | Reuse |
| F5 Achievements | `achievements.cpp` | 55 | New counters |
| F6 Auto-player | walking-sim bot | 5 | Knows nothing of enemies |
| F7 Two-player | none | 0 | New |

Counts: mechanics 19 + AI 11 (grouped) + features 7 = 37 rows. At 80 or more: 2 of 37 (5%) (M18, F4).

## 9. To build (everything under 80)

**Code**
1. Shooting platformer core: aim, bullets, crouch, jump, one-hit death, lives and credits (lifts M2-M7, M13, E1-E4).
2. Vehicle system: mount, dismount, hit points, own weapons (lifts M10, M11, E9-E11, E22).
3. Enemy set: infantry, thrown arcs, fixed guns, mines, flyers, boats, waves (lifts E1-E14, M8).
4. Prisoners and rewards: free, run away, drop item (lifts M9, E5, M14).
5. Boss framework with parts and phases (lifts E15-E20, F2).
6. Destructible scenery (lifts M12, E23).
7. Two-player and AI partner (lifts M16, E21, F7).
8. HUD counters, achievements, auto-player (lifts M17, F5, F6).
9. Six hand-built missions (lifts F1).

**Model / art**
- New models: cart tank, fish skiff, brass hornet, sky fortress, shield walker variants.
- picture wanted: a side scene at 276 x 191 with the trooper beside the cart tank and an imp.

## 10. Not verified

- Looked up: Wikipedia (6 missions in most games, one-joystick-three-button, handgun unlimited, one weapon, grenades limited, tank 3 hits and limited cannon with unlimited vulcan, chaser shield, prisoner bonus reset on death, destructible scenery, one-hit death, ports); a Sega Retro summary via search (mission and boss names).
- From memory: crouch and aim rules, starting grenades (10), weapon ammo counts, extra-life points, 10,000 per prisoner (a search summary, memory), boss hit points, enemy hit points, stage time, wading rule, hazards, run length.
- Project: only `WHAT_WE_HAVE.md`.
- Owner decision: the one-hit death, the small tank with a three-hit shell and the prisoner rewards are the signature; kept as mechanics, renamed. The boss shapes are all new.
