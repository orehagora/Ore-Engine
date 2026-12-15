# Breakdown: Geometry Wars: Retro Evolved (2005, single-player score-attack arena shooter, Xbox 360 edition)

Facts looked up: Wikipedia article (controls, lives, bombs, arena, release dates) and web-search summaries of Giant Bomb (refuses reads) for three enemy point values and spawn notes. Our side from `library/titles/WHAT_WE_HAVE.md`.
"(memory)" marks numbers I could not confirm. The Retro Evolved enemy list and exact scoring rules are mostly from memory; Galaxies and Retro Evolved 2 pages mix in geoms and other enemies, which are NOT in this edition.

## 1. Core idea

A tiny ship in a flat neon arena with a warping grid. Left stick moves, right stick fires in any direction, independently. Swarms of simple geometric enemies spawn in rising numbers and variety; touching one costs a life. You shoot to score, and your score multiplier climbs with every kill until you die. Bombs clear the screen. Play ends when lives run out and the only goal is a higher score. What cannot be removed: twin-stick move-and-aim, enemy swarms with distinct simple behaviours, the kill-streak multiplier, lives and bombs, and the fast restart loop.

## 2. Mechanics

### Camera and view
- **Fixed top-down arena**: one flat playfield seen from above; it is slightly larger than the TV picture and the camera follows the ship (Wikipedia). A background grid bends away from shots and from some enemies (Wikipedia).

### Movement
- **Twin-stick ship (twin stick aim)**: stick 1 moves in any direction at one fixed speed (memory: no acceleration shown, ship slightly slides); the ship faces its aim. Arena edges are walls (memory).

### Combat
- **Fire (shooting)**: stick 2 fires in that direction; a stream of bullets with a fixed rate (memory: about 10 per second), bullets die at the arena edge or on an enemy.
- **Weapon changes (upgrade)**: the primary weapon changes every 10,000 points (Wikipedia); upgrades are wider or double streams (memory).
- **Bomb (explosives)**: limited supply; detonating one destroys every enemy on the field (Wikipedia). Starts with 3 (memory).
- **Lives**: touching an enemy destroys the ship, costs a life and loses the multiplier built that life (Wikipedia); starts with 3 (memory). Respawn at the middle after a short pause (memory).
- **Extra lives and bombs**: awarded at set score steps (Wikipedia confirms steps exist; thresholds not confirmed: memory).

### Resources and crafting
- None. The one resource is the multiplier: rises with kills without dying (Wikipedia); the cap is not confirmed (memory: 150x or higher).

### World rules
- **Spawning (enemy waves)**: enemies spawn in larger numbers and more often as play goes on (Wikipedia). Spawn groups, edges and corners are used (memory). A black hole group comes in the four corners with diamond enemies (search summary).
- **Enemy collisions (new mechanic)**: some enemies push each other apart; black holes pull everything nearby (search summary).
- **Deaths and respawn (new mechanic)**: after a death all enemies on the field are cleared (memory).

### Survival and time
- No clock. The run lasts as long as lives do; a good run is 10-30 minutes (memory).

### Saving and UI
- **HUD (score counter)**: score top left, lives and bombs as small icons, multiplier number, all in a plain vector style (memory).
- **Scoreboards (leaderboard)**: local high score and online leaderboard on Xbox Live (memory).
- **Game modes (new mechanic)**: Retro Evolved is one mode; the 360 version also had a Retro mode that the PC release dropped (GameSpot via Wikipedia, with one-line check).

## 3. Themes and features

- **Tone**: abstract neon vector look, glowing lines, particle bursts on every kill, warping grid, electronic music.
- **Single arena, single mode**: no story, no levels, no characters.
- **Spectacle**: dozens of enemies and particles at once.
- **Online and local scores**: ranking only.
- **Platforms**: Xbox 360 (November 2005 North America), Windows (7 March 2007), both from Wikipedia. It began as a minigame in a racing game in 2003 (Wikipedia).

## 4. Level layout and count

- **Layout style**: one rectangular arena, flat, no obstacles, walls at the edges (memory).
- **Counts**: 1 arena, 1 mode, 9 to 10 enemy kinds (memory), 3 lives and 3 bombs at start (memory).
- **Progression**: difficulty climbs on a timer and with the score through enemy kinds unlocking in sequence (the snake kinds arrive at a third spawn level: search summary).
- **Run length**: until lives run out; 5 to 30 minutes (memory).

**Units in play order** (the original's own units; sources in section 10). The game has no levels: one arena all run (an abstract dark grid, no kind of place). The rows are its difficulty stages, in the order a run meets them:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Opening stage (abstract grid arena, no place) | the whole arena, a few enemies at a time | about the first 1-2 minutes (memory) | drifters and chasers one by one; move, aim, fire; the multiplier starts |
| 2 | Group spawns | same arena | minutes 2-4 (memory) | shot-dodging squares; groups at the edges and corners; first weapon change at 10,000 points |
| 3 | Spawn level 3 | same arena | minutes 4-8 (memory) | snakes in groups of nine; gravity wells in the corners with diamond escorts (looked up) |
| 4 | Dense waves | same arena | minutes 8-15 (memory) | splitters, shielded repulsars (memory), larger corner escorts (one more each spawn level, looked up) |
| 5 | Late run | same arena | 15 minutes and on (memory) | every kind together at top spawn rate; bombs and extra lives earned at score steps |

**Unit 1 for our build**: the opening stage: one bounded grid arena (no place kind), drifters and chasers only, about 1-2 minutes.

## 5. Everything with AI

Enemy behaviours below are described by pattern. Numbers marked (memory) were not confirmed. Our replacements keep the same movement rules but use other creatures, shapes and names. The arena has no friendly AI, bosses or merchants.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Wanderer (purple pin) | Drifts slowly in random directions, turns at walls; 25 points (Giant Bomb summary) | `lily_pad`-sized drifting spore; new model "small magenta floating seed pod" |
| E2 | Grunt (light blue diamond) | Chases the player fast, straight line; 50 points (Giant Bomb summary) | `spore_puff` (wobbling round puffball) |
| E3 | Weaver (green square) | Chases fast and dodges bullets by sidestepping when a shot is near; 100 points (Giant Bomb summary, which lists it under later games: edition not certain) | `wasp_swarm` single wasp (new: small darting insect, green) |
| E4 | Spinner / pinwheel (purple pinwheel) | Moves like the wanderer but faster, erratic spin; points (memory) | new model "spinning four-blade seed" |
| E5 | Clone / dodger (blue square pair) | Splits or multiplies when shot or when it touches walls (memory); points (memory) | `jellyfish` small (drifting translucent pair) |
| E6 | Snake (red/pink segmented chain) | Spawns in groups of nine at the third spawn level (search summary); moves in a sine wave across the arena, followed by trailing segments (memory) | `snake` small segmented chain (new: line of beads) |
| E7 | Black hole (large dark circle) | Spawns one in each corner with a diamond escort (search summary); pulls nearby enemies and bullets; grows when fed, explodes at a size (memory); needs many hits | new model "slow heavy dark star drifting in a corner" |
| E8 | Mine / bomb enemy (memory) | Stationary; explodes on touch (memory: not certain it exists in this edition) | `hover_mine` (not the same look as the original) |
| E9 | Repulsar (named on the Steam listing) | Chases the player behind a front shield that stops shots; must be hit from the side or back (behaviour and points: memory) | new model "armoured beetle with glowing shell" |

Behaviour patterns (every enemy kind falls in one): P1 random drift, P2 chase the player, P3 chase and dodge shots, P4 split on hit or edge, P5 sine-wave line with trail, P6 gravity well that pulls and grows.

Other players: none.

## 6. Goals and achievements

- **Goal**: highest score; there is no win condition.
- **Win**: none; a run is judged by its score against the best.
- **Lose**: all lives gone.

**Unit 1 must-complete** (each one a check can tell is done):
- Survive the opening stage until group spawns begin (about 2 minutes, memory).
- Destroy 20 enemies in one life.
- Reach a multiplier of 5x or more.
- Reach the first weapon change at 10,000 points.

- **Achievement kinds** (own words; the 360 version had a list, details not confirmed: memory):
1. Reach a first score step (a few thousand points).
2. Reach a second, higher step.
3. Reach 100,000 points.
4. Reach 1,000,000 points.
5. Reach a high multiplier (e.g. 50x).
6. Reach a very high multiplier.
7. Use a bomb and clear 20 or more enemies at once.
8. Survive 5 minutes.
9. Survive 15 minutes.
10. Reach the first weapon change.
11. Reach the last weapon change.
12. Earn an extra life.
13. Earn an extra bomb.
14. Finish a run without using a bomb.
15. Destroy a black hole.
16. Beat a friend's leaderboard score.
17. Reach a score within a time limit.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The game title and "Retro Evolved" | Our title from the prompt record (`library/prompts.json`) |
| The claw-shaped player ship look | New model "small bright dart ship" (new model) |
| Enemy names (Wanderer, Grunt, Weaver, Snake, Black hole and the others) | Our names in section 5 |
| The neon vector look, warp grid and its sound design, original soundtrack | Our PS1 look; our `music_walk`/new loop; any music is ours |
| Real brand names (the publisher and the racing game it began in) | Not used |

Not allowed for a building agent: the original's exact enemy shapes and colours, name list, soundtrack, ship design, and the leaderboard branding. Generic words (bomb, life, score, multiplier, grid) may stay.

## 8. Match against what we already have

Base it would run on: none fits. The walking sim has no enemies, health or score; the block sandbox is first-person voxel only. An arena shooter needs a new top-down mode (WHAT_WE_HAVE section 1: no top-down record uses it).

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Top-down fixed camera | `cam.offset` straight above, walking sim | 40 | Works but no bounds; needs arena walls |
| M2 Twin-stick move and aim | WASD move + mouse look (first person only) | 15 | Mouse aim on the ground plane does not exist ("no aim on the ground plane") |
| M3 Continuous fire | sandbox bolts/bow arrow (`bow.cpp`) | 20 | Needs a fire-rate gun, many bullets on screen |
| M4 Weapon tiers by score | none | 5 | Data table score to weapon |
| M5 Bomb | boomer `area` attack in `creatures.cpp` | 40 | Player-triggered area clear of all enemies |
| M6 Lives, respawn | `survival.cpp` death and wake | 30 | Counter, fast respawn, no bundle |
| M7 Extra lives and bombs by score | none | 5 | Score thresholds as data |
| M8 Score multiplier from kills | `achievements.cpp` kill tallies | 10 | New counter and HUD |
| M9 Spawner with rising waves | sandbox `_try_spawn` (caps, pools) | 30 | Sandbox spawns near dark/light; need timed edge/corner spawn groups |
| M10 Particle bursts, grid warp | `Mobs::_puff` only | 5 | New particle effect, no grid shader |
| M11 Score HUD | HUD label (walking sim), sandbox HUD | 35 | Add score, lives, multiplier text; draws fine at TV size |
| M12 Leaderboard | `user://achievements.json` | 15 | Local best score only |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Drifter | passive wander (`creatures.cpp`) | 60 | Wander speed set; works in sandbox only |
| E2 Chaser | hostile chase (sandbox, hits for damage) | 70 | Same: walk straight at player; needs ground-plane use and contact kill |
| E3 Chaser that dodges shots | none (teleport "when hit" dodges) | 20 | Sidestep rule new |
| E4 Spinner | wander | 40 | Faster random drift, new motion |
| E5 Splitter | none | 10 | Spawn on death rule |
| E6 Snake chain | none | 10 | Sine path and trailing segments new |
| E7 Gravity well | none | 5 | Pull force and growing size new |
| E8 Mine | `boomer` windup blast (not allowed as look) | 30 | Blast on contact only |
| E9 Shielded chaser | hostile chase (sandbox) | 30 | Chase exists; a front shield that blocks shots is new |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 One flat bounded arena | fixed level record (`items`, box walls) | 55 | Boxes for walls; no bounds code |
| F2 Run ends when lives end | NEW GAME menu | 30 | A game-over screen does not exist |
| F3 Music/sound | 54 sounds, two music loops | 55 | Explosion, shoot, hurt, game_over exist |
| F4 PS1 neon look | PS1 renderer, unshaded glow parts | 40 | No bloom or lines |
| F5 Auto-player | walking-sim bot | 5 | It does not know enemies; new aim and dodge logic |
| F6 Difficulty stages 1-5 by time and score | none (sandbox spawn caps only) | 15 | A stage table: which kinds spawn, group size, rate |

Counts: mechanics 12 rows, AI 9 rows, features 6 rows = 27. At 80+: 0 of 27 (0%).

## 9. To build (everything under 80)

Code
1. Top-down twin-stick mode in the walking sim: ground-plane aim, fire rate, bounded arena (M1 M2 M3 F1; lifts M5 M6).
2. Arena enemy AI on the ground: chase, drift, dodge, split, snake chain, gravity well; contact kills, hit points 1 (E1-E8).
3. Score, multiplier, lives, bombs, game-over and restart HUD (M4 M6 M7 M8 M11 F2).
4. Wave spawner by timer and corner/edge groups, driven by a stage table (M9, F6 at 15).
5. Particle burst effect on kill and optional grid wobble (M10 F4).
6. Auto-player for the arena (F5).

Model / art
- New models: dart ship, seed pod, spinning seed, dark star; small reuse of `spore_puff`, `jellyfish`, `hover_mine`.
- picture wanted: a plain arena with a grid floor and neon-edged walls, for the modeller.

## 10. Not verified

- Looked up: Wikipedia (controls, lives, bomb, arena, platforms, dates); web-search summaries of Giant Bomb (Wanderer 25, Grunt 50, Weaver 100, snake spawn of nine, black hole corners); I did not open Fandom or speedrun pages.
- Still from memory: start lives and bombs, bullet rate, extra life and bomb thresholds, multiplier cap, weapon tiers, enemy list beyond five, Spinner/Clone/Mine behaviour and points, Snake points, black hole points, achievements, run length, HUD layout.
- Edition doubts: the Weaver and Black hole notes may come from later games; keep as unconfirmed.
- Our project: WHAT_WE_HAVE only; no code opened.
- 30 Nov 2026 deepen pass: web-search summaries (Giant Bomb, the Steam listing) confirmed the three base point values, snakes nine at a time from spawn level 3, corner escorts growing by one per spawn level, and that repulsars exist. No source gave start lives, bombs or extra-life steps. New (memory): the stage minutes in the unit table, the repulsar's shield behaviour, the 2-minute must-complete mark. The arena is an abstract grid, so no place kind is named for unit 1 (PLACE stays flagged by design).
- Owner decision: the black hole's pull behaviour is a trademark gimmick; kept as mechanic, look and name changed.
