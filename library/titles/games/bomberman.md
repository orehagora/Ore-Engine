# Breakdown: Bomberman (1985 Famicom/NES edition, single player; the first console game)

Facts: Wikipedia ("Bomberman (1983 video game)": 1983 original and the 1985 Famicom port); search summaries of Hardcore Gaming 101, the NES manual listing, Bomberpedia and a fan strategy site; the rest marked "(memory)".
Edition check: this is the 1985 console game. It has no other players and no battle mode; battle play came in later games and is NOT broken down here. The request said "other players are AI", so section 5 ends with an optional bot note for a battle mode the owner would add; flagged in section 10.
Our side: `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

A top-down grid maze of fixed pillars and breakable bricks. You drop timed bombs that blow in a cross shape, destroy bricks, kill enemies and kill you if you stand in the blast. Under one brick hides the exit; open it by clearing the enemies. Power-ups found under bricks raise your bomb count and blast reach. Every five stages a bonus stage lets you hunt enemies while you cannot be hurt. Cannot be removed: grid movement, the timed cross-shaped bomb, bricks hiding things, bombs that can kill yourself, and chain explosions.

## 2. Mechanics

**Camera and view**
- **Top-down grid view**: the stage is wider than the screen and scrolls sideways following the player (search summary: horizontally scrolling stages added in the Famicom version).
- **Stage grid (new mechanic)**: about 31 x 13 cells with solid pillars on every other cell and random bricks between (memory).
- **HUD (new mechanic)**: time left, score and lives across the top (memory).

**Movement**
- **Walk (grid steps)**: four directions only, moving along the grid with some corner assist (memory); speed starts slow, raised by a power-up.
- **Blocked by (new mechanic)**: pillars, bricks, and your own bombs once you step off them (memory).

**Combat**
- **Bomb (explosives)**: placed on your cell; fuse about 3 seconds in the 1983 game (Wikipedia; Famicom value memory); blast goes up, down, left and right to a range that starts short (memory) and stops at the first brick or pillar.
- **Bomb count (explosives)**: up to five bombs at once in the 1983 game (Wikipedia); the Famicom start is one (memory).
- **Blast damage (explosives)**: kills enemies and the player alike (Wikipedia, search summary).
- **Chain reaction (explosives)**: a blast sets off other bombs it touches (Wikipedia).
- **Bricks**: a blast destroys one brick per direction, and shows what was under it (memory for details).
- **Contact (one hit death)**: touching an enemy costs a life (Wikipedia for 1983; Famicom memory).
- **Remote control and passes (power ups)**: power-ups let you detonate by hand, walk through bricks, through bombs, or survive flames (kinds from memory; search summary says eight power-ups in total).

**Resources and scoring**
- **Power-ups** (eight kinds in all: search summary): more bombs, longer blast, speed, wall pass, remote detonation, bomb pass, flame pass, and a short invincibility (list memory). Bomb count and blast length are kept after death; the other kinds are lost (search summary).
- **Points (score)**: per enemy 100 to 1,000 depending on kind (memory; no table looked up); clearing a stage adds a time bonus (Wikipedia for the 1983 game).
- **Lives**: 3 to start (memory).

**World rules**
- **Exit (new mechanic)**: hidden under a brick; it works only once every enemy is dead (search summary: the exit can be used only when enemies are gone; a blast on the exit makes new enemies appear).
- **Time limit**: 200 seconds per stage (search summary of Hardcore Gaming 101); at zero all enemies vanish and 10 fast chasers appear (search summary).
- **Bonus stage**: every fifth stage; an empty arena, enemies respawn, the player is invincible, aim is score (search summary).
- **Stages (new mechanic)**: 50 (search summary).
- **Game over**: out of lives (memory); the last stage is followed by a finish screen and a restart (memory).

**Saving and UI**
- **Save (save slots)**: none; a password is not offered (memory).
- **Sound (music ambience)**: a bouncy stage tune, bomb tick, blast boom, power-up jingle, a different tune for the bonus stage and the time-out (memory).

## 3. Themes and features

- Tone: cheerful, toy-like, a robot in a toy maze with balloon-faced enemies; no story needed.
- Modes: stage mode and a bonus stage every five stages. The 1983 game also had an instant restart on exit (Wikipedia); not used.
- Ending: a short finish picture after stage 50 (memory).

## 4. Level layout and count

- Layout style: pillar lattice with random brick fill (about a third of free cells are bricks: memory); the player starts in a safe top-left corner pocket; the exit and power-up are under bricks chosen at random each time (memory).
- Count: 50 stages, with a bonus stage after every fifth, so 10 bonus stages (search summary).
- Enemy count: grows with the stage, from a handful to a dozen or more (Wikipedia: starts at one balloon in the 1983 game; Famicom count memory).
- Progression gate: clear all enemies and walk into the exit; kinds of enemy are introduced in order across the stages (memory).
- Run length: about 3 minutes a stage at most (200 s limit); full run 2-3 hours (memory).

**Units in play order** (the original's own units; sources in section 10). Each stage is the same abstract grid maze of pillars and bricks on a plain floor, not a kind of place, so no place word is used:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Stage 1 (abstract grid maze) | about 31 x 13 cells (memory), slow wanderers only | about 2-3 minutes (200 s limit) | grid walk, bomb, cross blast, bricks, hidden exit, first power-up |
| 2 | Stages 2-4 | same maze, more enemies | about 2-3 minutes each | medium wanderer (stage 2), a 400-point kind (stage 3), fast chaser that turns toward you (stage 4) |
| 3 | Stage 5, then the first bonus stage | bonus: empty maze, about 30 seconds (memory) | about 3 minutes in all | bonus stage with invincibility and respawning enemies |
| 4 | Stages 6-10 | same maze | about 2-3 minutes each | slow brick-passer (stage 7), very slow brick-passer (stage 9) |
| 5 | Stages 11-50 | same maze, mixed kinds, counts rising | about 2-3 minutes each | a bonus stage after every fifth; nothing new beyond mixes (memory) |

**Unit 1 for our build**: stage 1, one abstract grid maze of about 31 x 13 cells with slow wanderers, about 2-3 minutes.

## 5. Everything with AI

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Slow wanderers (the first, orange kind) | Walk the grid at slow speed; pick a random direction when blocked; no chasing; one blast kills; the only kind in stage 1 (fan site via search); low points (memory) | **Bog slime** [`slime`]: wobbly blob |
| E2 | Standard wanderers (second kind) | Medium speed, turn at random at open junctions; kill on touch; 200 points; from stage 2 (fan site via search); may change direction toward the player when close (memory) | **Puffball** [`spore_puff`]: squat warty ball |
| E3 | Chasers | Fast; turns toward the player on both axes; die in one blast; 800 points; from stage 4 (fan site via search) | **Mud rat** [`rat`] |
| E4 | Wall-passers | Slip through bricks as if open; slow; one kind switches between chasing and avoiding, 1,000 points, from stage 7; a very slow kind from stage 9 (fan site via search) | **Brick ghost** [`ghost`]: hooded sheet |
| E5 | Fast erratic walkers | Medium speed, 400 points, from stage 3 (fan site via search); changes direction often; one hit (memory that this is the erratic kind) | **Kiln hound** [`shadow_hound`] or **Ember sprite** [`fire_sprite`] |
| E6 | Heavy walker (the barrel-like one) | Slower, takes more than one blast or changes shape when hit (search summary: red barrel that squashes and stretches; hit count memory) | **Crate mimic** [`treasure_mimic`] |
| E7 | Time-out chasers (10 of them) | Appear when time hits zero; replace all other enemies; fast, ignore bricks; kill on touch (search summary) | **Wasp swarm** [`wasp_swarm`] set as 10 singles |
| E8 | Bonus-stage respawning enemies | Spawn again on being killed; harmless-to-player stage since the player is invincible; each kill scores (search summary) | Same models as E1-E5, respawn rule |
| E9 | Hidden-exit guardians | When a blast hits the exit tile, new enemies come out (search summary) | Spawn rule, no model |
| E10 | Battle-mode players (optional; not in this edition) | A bot that plays like a person: places a bomb next to bricks and enemies, retreats to a cell the blast cannot reach (checks all four lanes for a safe cell before placing), picks power-ups, avoids chain danger, traps a rival when a lane is open, attacks at about 1 bomb per 3-5 seconds | **Maze bot**: any `h_` person body such as `h_critter` or `h_mascot` |

Ally: none. The player is the white-robot character, replaced by **Pocket critter** [`h_critter`]. No other multiplayer in this edition.

## 6. Goals and achievements

- **Goal**: clear all 50 stages.
- **Win**: walk into the exit after stage 50.
- **Lose**: lose every life (death by blast or touch).

**Unit 1 must-complete** (each one a check can tell is done):
- Destroy at least one brick with a bomb.
- Kill every enemy in stage 1.
- Find the exit under a brick and walk into it once it opens.
- Finish stage 1 before the 200-second limit.
- Achievements (our words): first brick destroyed; first enemy killed; first power-up; clear stage 1; clear stage 5; reach the first bonus stage; clear a bonus stage with 20 kills; clear stage 10; clear stage 25; clear stage 50; kill an enemy with a chain blast; get caught in your own blast; clear a stage with no power-up; clear a stage in under 60 seconds; survive until the time-out chasers appear; clear a stage after the time-out; carry five bombs; get a blast reach of four or more; use remote detonation; walk through a wall with the pass; kill three enemies with one blast; score 100,000.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name "Bomberman" and "Eric and the Floaters" | The typed prompt's title |
| The white-robot hero and his look | Pocket critter [`h_critter`] |
| The balloon, barrel and other enemy designs and their names | Section 5 models, our own names |
| The bomb's look and the flame cross sprites | Our `bomb` pickup and our own flame boxes |
| The power-up icons and names | Our own six or eight icons (Extra bomb, Longer blast, Boots, Ghost step, Fuse remote, Fire guard, Bomb step, Shield) |
| The stage layouts and the exact brick / pillar picture | Our own generator rules (pillar lattice, brick fill) |
| Music and sound | Our own notes from `music_walk` and `explosion` |

Not allowed: the name; the hero's silhouette; any enemy silhouette; the bomb sprite; the power-up icons; the stage tunes; the exact stage maps; pasted pixel art.

## 8. Match against what we already have

Base it would run on: the sandbox for bombs (the owner's `boomer` has a 3-second windup blast that breaks blocks) on a flat grid of blocks seen from above, because the walking sim cannot break anything; the walking sim for fixed levels and the top-down camera offset. Both are first person or free-walk today; grid movement is new.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Top-down grid view with scroll | `cam.offset` above, sandbox flat arena | 35 | Camera follow; test |
| M2 Grid movement, four directions | `mover.lock`, sandbox walking | 20 | Snap to cells |
| M3 Solid pillars and bricks | block world blocks | 60 | Block data |
| M4 Placed timed bomb (3 s) | `boomer` 3 s windup | 40 | Place-on-cell item |
| M5 Cross-shaped blast | `area` attack radius (round, not cross) | 35 | Shape rule |
| M6 Bricks destroyed by blast | `breaks_blocks` (limit 4 m) | 60 | One brick a direction |
| M7 Chain reactions | none | 10 | Bomb triggers bomb |
| M8 Blast kills player and enemies | `area` hits all | 55 | Reuse |
| M9 Bomb count and blast reach as upgrades | none | 15 | Counters |
| M10 Power-ups under bricks | block drops, pickups | 35 | Hidden item rule |
| M11 Eight power-up effects | none | 5 | New |
| M12 Keep bomb/fire on death | death bundle | 10 | Rule |
| M13 Exit under a brick, opens when clear | `goal`, fixed level | 35 | Rule |
| M14 200 s time limit and time-out chasers | none | 5 | Timer, spawn |
| M15 Bonus stage, invincible | none | 5 | Mode |
| M16 Lives and game over | health only, `game_over` sound | 10 | Rule |
| M17 Points and stage bonus | stat counters | 25 | Table |
| M18 50 stages in sequence | `next` chain | 15 | Content |
| M19 HUD (time, score, lives) | one text label | 20 | 2D drawing exists |
| M20 Sound | `explosion`, `powerup`, `door`, `level_clear`, `game_over`, music | 75 | Bomb tick new |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Slow wanderers | `slime`, hop motion | 40 | Grid wander rule |
| E2 Standard wanderers | `spore_puff` | 40 | Same |
| E3 Chasers | `rat`, hostile 16 m sense | 40 | Grid chase |
| E4 Wall-passers | `ghost` | 15 | Ignore bricks |
| E5 Fast erratic | `shadow_hound` | 40 | Data |
| E6 Heavy walker (more hits) | `treasure_mimic`, health | 55 | Data |
| E7 Time-out chasers | `wasp_swarm` | 15 | Spawn rule |
| E8 Bonus respawners | `_try_spawn` | 15 | Respawn rule |
| E9 Exit guardians | none | 5 | Spawn rule |
| E10 Maze bot (optional) | sandbox bot (no bomb avoidance) | 10 | New bomb-safety brain |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Pillar lattice with brick fill | fixed level, voxel world | 25 | Generator rule |
| F2 Hidden exit and items placement | none | 10 | Random placement |
| F3 Bonus stage every five stages | none | 5 | Rule |
| F4 Safe start corner | `start` | 70 | Level rule |
| F5 Main menu and loading | `game.cpp _menu` | 90 | Title only |
| F6 Achievements | `achievements.cpp` | 45 | New counters |
| F7 Pause and options | `hud.cpp pause_menu` | 85 | Reuse |
| F8 Auto-player | sandbox bot, walking-sim bot | 10 | Blast-safe brain |

Counts: mechanics 20 + AI 10 + features 8 = 38 rows. At 80 or more: 2 of 38 (5%) (F5, F7).

## 9. To build (everything under 80)

**Code**
1. Grid bomb game core: cell movement, placed bomb with fuse, cross blast, brick destruction, chain reactions, own-blast deaths (lifts M2, M4, M5, M6, M7, M8).
2. Stage rules: pillar and brick generator, hidden exit and power-ups, exit opens when clear, time limit and time-out chasers, bonus stage, 50 stages (lifts M10, M13, M14, M15, M18, F1, F2, F3, E7, E8, E9).
3. Power-ups and counters, lives, points, HUD (lifts M9, M11, M12, M16, M17, M19).
4. Grid enemy AI: wander, chase, pass bricks, multi-hit, fast (lifts E1-E6).
5. Bomb-safe auto-player and optional battle bot (lifts F8, E10).
6. Top-down follow camera and block-grid arena in the sandbox base (lifts M1, M3).

**Model / art**
- A bomb in two states, flame boxes, power-up icons; every creature model exists. picture wanted: the arena from above at 276 x 191 with the cell size, to check the grid reads.

## 10. Not verified

- Looked up: Wikipedia "Bomberman (1983 video game)" (1983 rules, 20 levels, fuse about 3 seconds, chain explosions, up to five bombs, exit and balloons, power-ups added in the Famicom port, single player); search summaries of Hardcore Gaming 101 (200 s limit), the NES manual list (enemy kinds), Bomberpedia and a fan wiki (50 stages, bonus stage every five, invincible bonus stage, exit rule, 10 chasers at time-out, eight power-ups, which stay on death).
- From memory: grid size, start pocket, brick share, bomb and blast start values, fuse in the Famicom game, enemy speeds and points, lives, power-up kind list, exit rule details, run length, music, no save.
- Project: only `WHAT_WE_HAVE.md`.
- Doubts: the request said "other players are AI", but this edition has no other players; the bot (E10) is an optional extension for the owner to decide. Not checked: whether the Famicom game shows a finish picture.
- Owner decision: the signature behaviour is the plant-and-flee cross blast that can kill the planter; kept, look and names changed.
- Deepen pass 30 Nov 2026: one web search; a fan site's NES pages (summary only, the site did not answer a direct read) give first stages (1, 2, 3, 4, 7, 9), speeds and points (200, 400, 800, 1,000) for six enemy kinds. Pontan's NES stage was not found. New (memory): bonus stage length, grid size in the unit table, which kind is the erratic one.
