# Breakdown: Sonic the Hedgehog (1991, single player, Mega Drive/Genesis original)

Facts: Wikipedia (zones, acts, rings, checkpoints, bonus stages, emeralds, no spin dash in this version), a web-search summary of Sonic Fandom and port pages (3 lives, 10-minute act limit, 8 boss hits, 100-point enemies), a Sonic Stadium forum thread (not usable for numbers). Sonic Retro, Fandom and Giant Bomb refused or blocked. Most enemy and physics numbers are therefore "(memory)".
Our side: `library/titles/WHAT_WE_HAVE.md` only. Original release only; ports and sequels are not covered.

## 1. Core idea

You run a spherical rolling hero through long, curved, slope-filled levels, building speed on downhills and loops, and curl into a ball to jump on or roll through robots. Rings are your health: hit with any, you drop them all and can grab some back; hit with none, you die. Each level has several routes, springs, bumpers and hazards (spikes, water that drowns you, crushers). Six zones of three acts, a boss at the end of every third act, a short final zone. Momentum physics on slopes, the ring-as-health rule and the roll attack are the game; without them it is a plain platformer.

## 2. Mechanics

**Camera and view**
- **Side-scroll camera**: follows the hero with a small delay; scrolls both ways, up and down; the camera looks up or down when you hold up or down while standing (memory).
- **Act length**: wide levels, several screens high; the layout allows high and low routes.

**Movement**
- **Run with momentum**: acceleration and braking values, a top speed set by a cap (memory: about 6 px per frame), speed decided by slope (steeper ground changes speed, running up a slope slows you).
- **Slopes and loops**: the hero sticks to curved ground and loops if fast enough; too slow, he falls off the wall or ceiling.
- **Jump**: fixed jump arc with the button held; releasing early cuts the rise (variable height; memory); the hero is a ball in the air, so any contact in the air hurts enemies.
- **Roll**: pressing down while moving fast curls into a ball; low friction, rolls down slopes faster; unrolls when too slow.
- **No spin dash**: the Genesis original has none (Wikipedia: added in later ports).
- **Springs and bumpers**: springs launch you up, sideways or diagonal at fixed speeds (memory); round bumpers bounce you.
- **Water**: some zones have water; underwater you move slower, jump lower, and an air meter counts down (memory: about 30 s) with a warning chime; air bubbles refill; at zero you drown.
- **Pits**: falling off the bottom costs a life.
- **Crushing**: being squeezed by a wall or block kills at once.

**Combat and powers**
- **Roll or jump attack**: any contact while curled destroys a robot and frees a small animal; the hero bounces off.
- **Ring hit**: taking a hit with rings scatters them (about 32 at most (memory)) that bounce and vanish after about 4 s (memory); you flash for about 2 s (memory); with 0 rings the hit kills.
- **Monitors**: boxes you break by rolling into them: rings (10), speed shoes, shield, invincibility, extra life (kind list from memory).
- **Shield**: absorbs one hit without losing rings; lost on a hit.
- **Invincibility**: about 20 s (memory); touching robots destroys them.
- **Speed shoes**: higher speed for about 20 s (memory).

**Resources and scoring**
- **Rings**: protect once; 100 rings = extra life (Wikipedia); a ring counter on screen.
- **Lives**: 3 at the start (search summary); extra from 100 rings, a monitor, and special-stage prizes (memory); continues earned per multiple of 50 rings at the end (Wikipedia: "continues for each multiple of 50 rings").
- **Score**: each enemy is worth about 100 (search summary); at the end of an act a time bonus and a ring bonus are added; a chain of enemies without touching ground raises the value (memory).
- **Time**: counts up; at 10 minutes the hero dies (search summary).
- **Checkpoints**: a lamp post stores your spot and time for the act (Wikipedia: signposts act as checkpoints).
- **Goal**: a spinning end sign; walking past it ends the act and tallies bonuses.

**World rules**
- **Special stage**: reach the end of act 1 or 2 with 50 or more rings and a large ring appears (Wikipedia); it leads to a rotating maze with a hidden emerald; touching a GOAL block ends it.
- **Emeralds**: six in total; all six and a full clear show the true ending (Wikipedia).
- **Moving platforms, switches, gates, spikes, lava, crumbling ledges, pushable blocks, conveyor belts, teleporters, bumper rooms, the dark spot with a visible circle only**: per-zone gimmicks (memory for exact list).
- **Boss arenas**: each Act 3 ends in a fixed arena, no rings to farm, and a boss with 8 hits (search summary).
- **Final zone**: one short act with the last boss.

**Saving and UI**
- **HUD**: score, time, rings at top left; lives bottom left.
- **No saving**: continues only.
- **Sounds**: ring, jump, roll, spring, monitor, hit-and-scatter, 1-up, drowning countdown chime.

## 3. Themes and features

- Bright and varied: green hills with checkerboard ground, marble ruins with lava, a neon pinball city, a water temple, a night sky with loops, an industrial factory.
- One mode (the original has no two-player).
- Secrets: hidden rooms, extra-life and shield spots, rings in loops, special-stage rings.
- Tone: speedy, bright, cartoon.

## 4. Level layout and count

- 6 zones x 3 acts, plus 1 final zone = 19 stages (Wikipedia: 6 zones x 3, then a final).
- Acts 1 and 2 are long running routes; act 3 is shorter and ends in a boss (Wikipedia).
- Layout rules: lots of curved ground, loops and ramps; two or three height routes; hazards placed after a boost; enemy placement teaches the roll first; checkpoints about 3-4 per act (memory).
- Pacing: zone gimmick introduced in act 1, mixed in act 2, tested in the boss.
- Progression: strictly in order; the special stage is optional; the true ending needs all emeralds.
- Run length: about 20 to 40 minutes for a good first run; 8 to 12 minutes per zone (memory).

## 5. Everything with AI

Almost every robot dies to one roll or jump hit (Fandom summary); contact while not curled hurts the hero.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Ground rolling robot (red beetle) | Crawls back and forth on the ground, turns at ledges and walls, one hit (memory) | **Burr roller** [`giant_beetle`] |
| E2 | Flying wasp robot | Hovers, shoots one forward shot, then flies on; one hit (memory) | **Sting dart** [`wasp_swarm`] |
| E3 | Jumping fish robot | Leaps from water or lava in an arc at a fixed spot; one hit (memory) | **Pond leaper** [`fish`] |
| E4 | Walking crab robot | Walks sideways, fires two arcing shots from its claws; one hit (memory) | **Rock crab** [`crab`] |
| E5 | Caterpillar robot | A string of segments crawls along ground and ceilings; the head is the only weak point; one hit to the head (memory) | **Vine worm** [`alien_crawler`] segment chain |
| E6 | Spiked orbiter | A core with orbiting spiked balls; destroy the core to end it (memory) | **Mine ring** [`hover_mine`] with satellites |
| E7 | Walking bomb robot | Walks toward you, explodes after a short fuse, shrapnel up and down; one hit (memory) | **Fuse beetle** [`bomb`-style walker: `spore_puff`] |
| E8 | Burrowing drill robot | Drives along walls and floors on a fixed line, fires a shot; one hit (memory) | **Digger drone** [`sand_worm`] |
| E9 | Piranha robot | Swims at you in water, a fast dart; one hit (memory) | **Needle eel** [`fish`] |
| E10 | Bat robot | Hangs, drops to you in a line when near, flies on; one hit (memory) | **Rafter bat** [`bat`] |
| E11 | Bouncing ball robot | Hops on a pattern; one hit (memory) | **Rubber lump** [`slime`] |
| E12 | Cannon turret | Fixed; fires a ball on a timer; indestructible by default (memory) | **Wall mortar** [`turret`] |
| E13 | Spike and crusher | Not AI: fixed hazards on timers or switches | **Iron comb** (new model) |
| E14 | Boss, the villain's craft, nine kinds | Floating craft with a ball, drop, bomb, pillar or flame tool; 8 hits each, flashes after a hit, then invulnerable about 1 s (memory); the final arena adds a crusher or trap | **Rust baron's lander** [`mech_walker` flying pose] and one tool each |
| E15 | Freed small animals | Pop out of broken robots, hop away, no effect | **Fluff critters** [`bird`] |
| E16 | Villain in the last zone | Runs from you in the last room; invulnerable until a switch is pressed | **Hatch master** [`armoured_ogre`] |

Player replacement: **Blue runner**: new model, a round quilled critter, not a hedgehog (spiky ball body with legs).

## 6. Goals and achievements

- Goal: clear all six zones and the final zone; collect six emeralds for the true ending. Lose: lives at 0 (continue if earned).
- Achievements: finish an act; reach a checkpoint; collect 50 rings; collect 100 rings; get an extra life; break a monitor; use a shield; become invincible; clear a loop at speed; defeat a boss without a hit; finish a zone with 100 rings; finish a zone in 2 minutes; pass 5 enemies without landing; escape drowning at the last second; use a spring to reach a high route; enter a special stage; collect the first emerald; collect all emeralds; finish the game without losing a life; finish with 20 lives.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name "Sonic the Hedgehog", the hero, the villain, the friends, the animals | **Burrow Blitz**, the **Blue runner**, the **Rust baron**, **Fluff critters** (`library/prompts.json` record) |
| Every robot kind in section 5 | Section 5 replacements |
| Zone names, their look and every act layout | Own six biomes of the same moods (hills, ruin, pinball city, water temple, night sky, factory); layouts hand-built |
| Ring, monitor, shield, sneakers, lamp post, goal sign | **Gem ring**, **supply crate** [`item_crate`], **buckler** [`shield_orb`], **stride boots**, **checkpoint post** [`checkpoint_flag`], **finish board** [`signpost`] |
| Emerald | **Prism stone** [`gem`] in six colours |
| Music and sound | Our `music_walk`, `coin`, `jump`, `hurt`, `level_clear` |
| The special-stage rotating maze | Own rotating maze with a different goal |

Not-allowed list: all names; the quilled-hedgehog look; chequered green hills; the 1991 stage layouts; music; the trademark ring drop sound; zone gimmick layouts.

## 8. Match against what we already have

Base it would run on: Walking sim (side camera with `mover.lock`, fixed levels, `goal`, `next`, pickups). It has no slopes, no momentum, no enemies, no health and no physics, so almost all of this is new.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Side-scroll camera | `cam.offset` side + `mover.lock` | 45 | Bounds and look up/down new |
| M2 Momentum run | `mover` speed 4, accel 30 | 20 | Slope speed new |
| M3 Curved ground and loops | ground is a flat sheet, slopes over 45 degrees are walls | 5 | New |
| M4 Jump | fixed jump | 40 | Variable cut new |
| M5 Roll | none | 0 | New |
| M6 Springs, bumpers | `spring_pad` prop | 25 | Impulse rule new |
| M7 Water and drowning | sandbox water flow, no air | 15 | Air meter new |
| M8 Pits | 8 m snap back | 25 | Death instead |
| M9 Crushing | none | 0 | New |
| M10 Roll attack | none | 0 | New |
| M11 Rings as health | none | 5 | Scatter and re-grab new |
| M12 Monitors | pickups | 30 | Break and effect new |
| M13 Shield, invincibility, speed | armour slots | 15 | Timed effects |
| M14 Lives, 100-ring life | none | 10 | New |
| M15 Score and bonuses | stat counters | 25 | New |
| M16 Timer | none | 10 | New counter |
| M17 Checkpoints | `checkpoint_flag` | 40 | Time store |
| M18 Special stage | `next` chain | 15 | Rotating maze new |
| M19 Emeralds and endings | achievements | 30 | Data |
| M20 Moving platforms, switches, gimmicks | none | 5 | New |
| M21 HUD | one text label | 25 | New counters |
| M22 Sounds | present | 70 | Pick ids |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Ground robot | `giant_beetle` model | 25 | Walker with ledge turn is new |
| E2 Flying shooter | `wasp_swarm` | 20 | Flyer in walking sim new |
| E3 Leaper | `fish` | 15 | New |
| E4 Crab | `crab` | 25 | Arc shots new |
| E5 Segmented | `alien_crawler` | 10 | New |
| E6 Orbiter | `hover_mine` | 10 | New |
| E7 Fuse walker | boomer blast | 30 | Area attack exists |
| E8 Drill | `sand_worm` | 10 | |
| E9 Swimmer | `fish` | 10 | |
| E10 Bat | `bat` | 20 | |
| E11 Bouncer | `slime` hop | 35 | |
| E12 Cannon | `turret`, creature bolts | 40 | |
| E13 Spike and crusher | `spike_trap` prop, `harms` | 25 | Timer rule |
| E14 Bosses | sandbox boss code | 25 | 8-hit pattern per boss |
| E15 Animals | `bird` | 50 | Hop away |
| E16 Final boss | boss code | 20 | |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 19 stages | `next` chain, editor | 40 | Hand build |
| F2 Zone moods | level pieces and textures | 45 | Curved pieces missing |
| F3 Multiple height routes | none | 5 | Level design |
| F4 Boss arenas | none | 10 | |
| F5 Main menu | `_menu` | 90 | |
| F6 Achievements | `achievements.cpp` | 45 | |
| F7 Pause | pause menu | 85 | |
| F8 Auto-player | walking-sim bot | 5 | Cannot use momentum |

Counts: mechanics 22 + AI 16 + features 8 = 46 rows. At 80 or more: 2 of 46 (4%) (F5, F7).

## 9. To build (everything under 80)

**Code**
1. Momentum platformer controller: slope speed, curved ground, loops, roll, variable jump (lifts M2, M3, M4, M5, M10).
2. Rings-as-health: scatter, re-grab, flash, death at zero; lives and score (lifts M11, M13, M14, M15).
3. Enemies in the walking sim: walkers, flyers, shooters, bounce-off on hit (lifts E1-E12).
4. Hazards and gimmicks: springs, bumpers, spikes, crushers, water air, moving platforms, switches (lifts M6-M9, M20, E13).
5. Boss and final fight set (lifts E14, E16).
6. Special stage and emerald ending (lifts M18, M19).
7. HUD with rings, time, lives; timer; checkpoints (lifts M16, M17, M21).
8. Level building: 19 stages (lifts F1-F4).

**Model / art**
- New models: Blue runner, iron comb, rust baron's lander, finish board, gem ring, stride boots.
- picture wanted: a side-view loop and slope section with the Blue runner mid-roll and a ring spray, to check readability at 276 x 191.

## 10. Not verified

- Looked up: Wikipedia (6 zones x 3 acts + final; rings; 100 rings = life; checkpoint; 50 rings for the bonus stage; 6 emeralds; no spin dash in the original); a web-search summary of fan wikis (3 lives, 10-minute limit, boss 8 hits, 100 points per enemy).
- From memory: every physics number; ring scatter count and lifetime; flash and invincibility durations; shoe and invincibility time; air meter 30 s; score chains; lamp post and monitor kinds; every enemy behaviour in section 5; the number of bosses (nine); hazards per zone; run length.
- Blocked: Sonic Retro, Fandom, Giant Bomb.
- Project: only `WHAT_WE_HAVE.md`.
- Owner decision: the ring-scatter rule and the roll-through-enemies rule are the game's signature; kept, look and names changed.
