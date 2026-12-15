# Breakdown: Wolfenstein 3D (1992, single player, first-person corridor maze shooter)

Facts: Wikipedia "Wolfenstein 3D" (episodes, floors, weapons, health, lives, points, secrets, engine limits); the id Software released source on GitHub (`WL_ACT2.C`, `WL_STATE.C`, `WL_AGENT.C`, `WL_ACT1.C`, `WL_DEF.H`, `WL_INTER.C`, `WL_GAME.C`: hit points, scores, drops, accuracy rolls, speeds, door and secret-wall rules). Gaps are marked "(memory)". Speeds in tiles per second assume the engine's 70 steps a second (memory).
Our side: `library/titles/WHAT_WE_HAVE.md` only. Original Apogee release; the later "Spear of Destiny" add-on is only noted.

## 1. Core idea

You walk a flat grid maze in first person, open doors, find keys, shoot guards that turn and fire when they see you, find pushable secret walls, and reach an elevator. A level is a set of rooms and corridors, every wall the same height at right angles, enemies drawn as flat figures that always face you. Health is a percent, ammo is scarce, and the last floor of an episode has a boss. Remove the grid maze, the door-and-secret-wall exploring or the "see you, then shoot" guards and it is not this game.

## 2. Mechanics

**Camera and view**
- **First person**: eye in the middle of a tile; turn with the mouse or keys; no look up or down, no jump.
- **2.5D look**: all walls are one height at right angles; sprites are flat figures with 8 viewing angles.

**Movement**
- **Walk and run**: base speed value 3000 (units per step), run 6000; with 65,536 units a tile and 70 steps a second this is about 3.2 tiles/s walking and 6.4 running (memory on the step rate). Strafe is a key.
- **Collision**: the player is about a third of a tile wide (0x5800 of 65,536 units half-width); walls and closed doors block.
- **Doors**: slide aside in about 64 steps (under a second), stay open 300 steps (about 4.3 s) then close, but never on you or an enemy; at most 64 doors a level; locked doors need a gold or silver key.
- **Secret walls**: a marked wall block you push with the use button slides back 2 tiles and stops; blocked if an enemy stands behind it; each counts as a secret found.
- **Elevator**: a switch tile ends the floor; a second switch sends you to a secret floor (the 9th map) which returns to a fixed floor.

**Combat**
- **Weapons (4)**: knife (no ammo), pistol, machine gun, chain gun. Each shot uses 1 ammo; a full cycle is 4 frames of 6 steps (24 steps), the machine gun and chain gun repeat the firing frames while held.
- **Ammo**: start 8 bullets; max 99; clip +8, a dropped clip +4, a gun pickup +6.
- **Damage to enemies**: roll based on distance to target (the shot is sure but its damage is a random roll; memory of values) and doubled when the enemy has not noticed you.
- **Player health**: 100 percent max; damage to you depends on enemy kind, distance and your running; on the easiest difficulty damage is quartered.
- **Death**: lose a life, restart the floor with 100 percent health, the pistol, 8 bullets and no keys; at 0 lives the game ends and a high score list shows.

**Resources**
- **Health pickups**: first aid +25; food +10; spoiled food +4; remains +1 (only at 10 or below); a rare full heal +99 with 25 ammo and an extra life.
- **Keys**: gold and silver (keys 1 and 2 drawn; 4 slots in the code).
- **Treasure points**: cross 100, chalice 500, bible 1000, crown 5000.
- **Lives**: 3 to start (memory; Wikipedia says 4 per episode); extra life every 40,000 points; max 9.
- **Level-end bonus**: 500 points per second under the floor's par time; 10,000 each for 100 percent of enemies killed, 100 percent of treasure, 100 percent of secrets (30,000 total); a secret floor gives a flat 15,000.

**World rules**
- **Map**: 64 x 64 tiles; at most 150 enemies and objects a floor (memory on the 150 in the code); rooms are connected by "areas"; a closed door cuts sound and sight between areas.
- **Waking**: an enemy sees you if you are within about 1.5 tiles (automatic) or in clear line and facing; a hit shot wakes a nearby enemy even without a line of sight. Some enemies are marked "ambush" and wait still until they see you.
- **Patrol**: guards stand or walk set patrol arrows (memory).

**Saving and UI**
- **Save**: any moment in the original; the face and bars on the bottom panel.
- **HUD**: panel at the bottom with floor number, score, lives, a face that changes with health, health percent, ammo, keys and the current weapon.
- **Difficulty (4)**: baby (damage quartered), easy, medium, hard; they change enemy count (more on hard) and the hit points of mutants and bosses.

## 3. Themes and features

- Fortress interiors: stone cells, wood-panelled halls, steel and tile; a dark secret add-on adds laboratories and tunnels.
- Six episodes in the original release (two trilogies), 10 floors each.
- Treasure, food and ammo drive risk and reward; secrets are optional.
- Tone: pulp action, the 1940s; our replacement setting is a generic walled stronghold.

## 4. Level layout and count

- 6 episodes x 10 floors = 60 floors; each floor 1-8: a main route; floor 9: a secret floor; floor 10: the boss floor. (Final order is memory; Wikipedia gives 10 per episode.)
- Floors are a grid of rooms and corridors with doors; rooms are sized 3-12 tiles (memory); a floor has 2-10 secrets (memory).
- Pacing: early floors have guards and dogs; officers and mutants from the 2nd or 3rd floor; bosses at the end of each episode.
- Gates: gold and silver keys open locked doors; the elevator ends a floor.
- Run length: about 5-15 minutes a floor (memory), 1-2 hours an episode.

## 5. Everything with AI

Health class (code, medium difficulty): dog 1, guard 25, officer 50, SS 100, mutant 55, bosses 950-1050.

| # | In the original (grouped) | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Guard | 25 HP; reaction 1 + random/4 steps; speed x3 when alerted; fires a shot with hit chance 256 minus 16 per tile (160 if you run), damage 0-63 close, 0-31 mid, 0-15 far; 100 points; drops a clip | **Gate imp** [`imp`] |
| E2 | Officer | 50 HP; reaction 2 steps; speed x5 (fast); same shot rules; 400 points; drops a clip | **Warden goblin** [`goblin`] |
| E3 | SS soldier | 100 HP; reaction 1 + random/6; speed x4; more accurate (distance counts 2/3); 500 points; drops a machine gun if you lack one, else a clip | **Rampart brute** [`orc_brute`] |
| E4 | Dog | 1 HP; cannot open doors; speed x2; bites only when adjacent, 70 percent chance for 0-15 damage; 200 points; no drop | **Cave hound** [`wolf`] small and tinted |
| E5 | Mutant | 55 HP (45 baby, 65 hard); reaction like SS; speed x3; fires like a guard; 700 points; drops a clip | **Tank goblin** [`yeti`] |
| E6 | Ghosts (four, in a few floors) | 25 HP; speed x2; hurt when overlapping you; walk through walls (memory) | **Wisp** [`fire_sprite`] |
| E7 | Boss one: armoured gunner | 850-1200 HP; speed x3; fires chain-gun shots like SS; 5000 points; drops key 1 | **Bulwark** [`armoured_ogre`] |
| E8 | Boss two: poison doctor | 850-2400 HP; fires needle shots (damage 20-51); 5000 points | **Needle sprite** [`wraith`] |
| E9 | Boss three: female guard | 850-1200 HP; speed x3; 5000 points; drops key 1 | **Shieldmaiden** [`s_knight`] |
| E10 | Boss four and five: rocket launcher guard and fat gunner | 850-1200 HP; rockets damage 30-61 | **Mortar giant** [`stone_golem`] |
| E11 | Fake leader | 200-500 HP; flame shots damage 0-31; cannot open doors; 2000 points | **Decoy bot** [`robot_guard`] |
| E12 | Mecha armour boss | 800-1200 HP; speed x3; four-gun burst; 5000 points; then releases the real leader | **Walker rig** [`mech_walker`] |
| E13 | Real leader | 500-900 HP; speed x5; fires like a guard; 5000 points | **Pilot** [`s_robot`] |
| E14 | Pushable walls, doors, elevators | Not creatures: movers on timers (door 300 steps, wall 2 tiles) | Props: **door** [`door_dungeon`], **wall switch** [`lever`] |

All enemies move like this: straight toward you by the longer axis first, then continue, then a random sweep of directions; they open doors on the way (except dogs and the decoy); pain comes in two states by odd or even hit points; dodging picks one of five directions.

## 6. Goals and achievements

- Goal: clear every floor of an episode, defeat the boss, and keep going through the episodes. Lose: no lives left.
- Achievements: clear floor 1; kill every enemy on a floor; find every secret on a floor; collect all treasure; clear a floor under par; use the elevator secret; defeat the first boss; find a machine gun; carry 99 ammo; hit 40,000 points (extra life); finish an episode; finish without dying; finish on the highest difficulty; kill 10 guards with the knife; kill a dog; open 10 doors in a floor; clear a floor with 100 percent of everything; finish all six episodes; finish with no damage taken on one floor; use all keys.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title "Wolfenstein 3D", the hero and the leaders, bosses by name, and every enemy name and look | **Keep Breaker**; hero **Tin gunner**; section 5 replacements |
| The story, factions, symbols, uniforms and the historical setting | A generic **walled stronghold** and its **guards** |
| Treasure kinds (cross, chalice, bible, crown) | **Coin star, goblet, ledger, circlet** (new models from `coin`, `trophy_cup`, `book_stack`, `star`) |
| Food and first-aid look | **Bread bowl** [`food_bowl`], **medkit** [`medkit`] |
| Every floor layout and episode order | Our own maps, counts only |
| Music, voices ("Achtung" and similar), gun sounds | Our `shoot`, `hit`, `explosion`, `powerup`, `door`; no voices; `music_walk` |
| The hero face panel art | Our own face panel |

Not-allowed list: the title; every name and symbol of the original's setting and its leaders; the hero and boss designs; the floor layouts; the speech lines; the music; the face panel; the treasure look; the "flat figure with 8 angles" art as drawn.

## 8. Match against what we already have

Base it would run on: the block sandbox (first person, creatures, health, doors, chests) for combat and AI, drawing a flat grid of 1 m blocks as the maze; the walking sim is not first-person combat. The engine already draws first person with a PS1 look, so the "ray-cast look" is not needed.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 First person | `game.cpp look`, sandbox camera | 85 | Lock pitch near 0 if wanted |
| M2 Walk and run | sandbox 4.3 m/s | 60 | Add run button |
| M3 Strafe | none (WASD is walk) | 55 | Add keys |
| M4 Wall collision | box 0.6 x 1.8 m | 90 | Reuse |
| M5 Doors on timers | placed doors | 50 | Auto-close timer new |
| M6 Locked doors and keys | none | 20 | Keys new |
| M7 Secret push wall | none | 10 | New |
| M8 Elevator | `goal`, `next` | 40 | Floor chain exists in walking sim only |
| M9 Four weapons | sword, bow | 25 | New hitscan guns |
| M10 Ammo and clips | bow arrows | 40 | New rules |
| M11 Gun timing, hold-to-repeat | bow draw | 20 | New |
| M12 Damage by distance rolls | sandbox melee | 20 | New |
| M13 Health percent and pickups | hearts, food | 55 | New 100-point scale |
| M14 Death and restart floor | death bundle | 30 | New life rule |
| M15 Lives and extra life | none | 10 | New |
| M16 Treasure and points | `coin`, `gem`, stats | 40 | Score new |
| M17 Level-end bonuses | `LEVEL CLEAR` text | 30 | Tallies new |
| M18 Waking and sight | sandbox 16 m through walls | 35 | Sight line, areas new |
| M19 Save any time | sandbox save | 60 | Adapt |
| M20 Difficulty levels | none | 15 | Data |
| M21 HUD panel | sandbox HUD | 50 | New face and bars |
| M22 Sounds | `shoot`, `hit`, `door`, `pickups`, `explosion` | 85 | Data only |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Guard | `imp`; ranged creature | 55 | Hit chance by distance, reaction time new |
| E2 Officer | `goblin`; ranged | 50 | Faster data |
| E3 SS soldier | `orc_brute`; ranged | 50 | Gun drop new |
| E4 Dog | `wolf` model; hostile | 60 | No door opening, bite chance |
| E5 Mutant | `yeti`; ranged | 50 | Data |
| E6 Ghosts | `fire_sprite`; none | 30 | Wall-walk new |
| E7-E10 Bosses | sandbox boss code; ranged | 40 | Five patterns |
| E11-E13 Late bosses | boss code | 35 | Morph into leader |
| E14 Doors and pushwalls | placed doors | 45 | Movers |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 60 floors | voxel world, editor, `next` chain | 40 | Maze maps by hand |
| F2 Maze layout rules | block mode editor | 50 | Fill box tool exists |
| F3 Main menu | `game.cpp _menu` | 90 | Title only |
| F4 Pause menu | `hud.cpp pause_menu` | 85 | Reuse |
| F5 Achievements | `achievements.cpp` | 55 | Counters |
| F6 Auto-player | sandbox bot | 25 | Fight code present; maze exploring new |

Counts: mechanics 22 + AI 9 + features 6 = 37 rows. At 80 or more: 5 of 37 (14%) (M1, M4, M22, F3, F4).

## 9. To build (everything under 80)

**Code**
1. Hitscan guns, ammo, hold-to-repeat and damage by distance (lifts M9-M12).
2. Enemy shooting AI: reaction time, hit chance by distance and running, sight and area wake, door use, speed multipliers (lifts E1-E5, M18).
3. Level-end tallies, lives, score, extra life, par time (lifts M14-M17).
4. Doors with timers, keys, secret push walls, elevator (lifts M5-M8, E14).
5. Boss set with morph (lifts E7-E13).
6. Difficulty data (lifts M20) and HUD panel (lifts M13, M21).
7. Maze floors and episode chain (lifts F1, F2, F6).
8. Strafe and run keys (lifts M2, M3).

**Model / art**
- New models: coin star, goblet, ledger, circlet, door panel, wall switch, face panel art.
- picture wanted: a first-person corridor with a gate imp at 276 x 191 to check readability.

## 10. Not verified

- Looked up: Wikipedia "Wolfenstein 3D" (episodes and floors, weapons, health percent, treasure and secrets, 4 lives per episode, engine limits); the released source: hit points per difficulty, scores and drops, reaction timers, speed multipliers, accuracy and damage rolls, pushwall 2 tiles, door timers, extra-life threshold 40,000, speed constants, level-end bonus values, health and ammo pickups, death rules.
- From memory: step rate of 70 per second (so the tile-per-second values are derived), starting lives (code says 3 by my memory, Wikipedia says 4), patrol arrows, the damage the player's shots deal, the number of secrets and room sizes, run lengths, floor order, ghost wall-walking, the ambush and area rules beyond what the source showed.
- Project: only `WHAT_WE_HAVE.md`.
- Owner decision: the setting, villains and the leader-in-a-machine boss are the trademark behaviour; mechanics kept, look and names changed.
