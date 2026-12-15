# Breakdown: Lemmings (1991, single player, the original puzzle game)

Facts come from Wikipedia's article on the 1991 game and search summaries (Giant Bomb and MobyGames text for level counts); the fan wikis were not reached. Items marked (memory) were not found.
Our project facts come from `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

A door in the sky drops a steady stream of tiny walkers that march blindly forward, off cliffs and into traps, and you cannot steer them directly. You hand out a small, fixed stock of job skills with the mouse (dig, build a bridge, block, climb and so on) so enough of them reach the exit before the clock ends. What cannot be removed: walkers that keep walking by themselves, a limited number of each skill, a save quota, a time limit, and terrain that you can cut or build into.

## 2. Mechanics

**View and control**
- **View (side scrolling)**: side-on, a level wider than the screen that scrolls left and right (memory: about 3,200 px wide on a 320 px screen); a small window map at the bottom.
- **Cursor control (cursor only)**: you move a square cursor over a walker and click to give the picked skill; the cursor can be sped up with a key; the game can be paused to pick a skill without time passing (looked up: pause exists).
- **Skill panel (new mechanic)**: eight skill buttons with the number left of each, plus release-rate buttons, pause, and nuke (looked up for the buttons that exist).
- **Release rate (new mechanic)**: runs from 1 to 99 per level; the player can raise it but never lower it below the level's starting value (looked up).

**Walkers**
- **Walking**: every walker walks forward at a constant pace (memory: about 15 px/s) and turns round at a wall too high to step over (memory: a step of 3-4 px is climbed, more is a wall).
- **Falling (new mechanic)**: a short drop is fine (about 3 body lengths; memory), a longer fall kills when landing (memory) unless a floater skill is on; drowning or burning in water, lava, fire pits and spinning traps kills (looked up that water, lava and traps exist).
- **Entrance and exit (new mechanic)**: walkers appear at a trap door, spaced by the release rate; one to three doors per level (memory); walking into the exit door saves them.
- **Count and quota (new mechanic)**: a level starts with a set number of walkers (up to 100; memory) and needs a save quota (percentage; set per level); the result shows saved vs needed (looked up in outline).
- **Time limit**: each level has one (up to 99 minutes; memory); at zero all remaining walkers explode (looked up).
- **Nuke (new mechanic)**: press to turn every remaining walker into a bomber, ending the level (looked up).

**The eight skills** (looked up that the set is these eight; counts per level are set by the level)
- **Climber (wall climbing)**: the walker climbs up a wall it meets, forever; permanent.
- **Floater (new mechanic)**: opens an umbrella when falling; permanent; safe from any height.
- **Bomber (explosions)**: starts a 5 s countdown (looked up), shouts it, then explodes and blasts a small hole in the ground (not steel); the walker dies.
- **Blocker (new mechanic)**: stands still and turns back all walkers that meet it; it stays until it is freed by a bomber or dug away; cannot be removed by itself.
- **Builder (new mechanic)**: lays a staircase upward, 12 steps (looked up) then stops; walkers climb it.
- **Basher (digging)**: digs horizontally through terrain until it hits an open space or steel.
- **Miner (digging)**: digs diagonally downward; stops at open space or steel.
- **Digger (digging)**: digs straight down until it breaks out or hits steel.

**Terrain rules**
- **Destructible terrain (new mechanic)**: dirt that can be dug, bashed, mined and built on; pixel-based.
- **Indestructible steel (new mechanic)**: patches that a tool cannot go through; a basher stops with a clink (looked up that steel exists).
- **One-way walls (new mechanic)**: arrow-marked walls that can only be dug in the arrow's direction (looked up that one-way walls exist).
- **Hazards**: water, lava, fire, spinning killers, chains, crushers, and stompers (looked up in outline; the list of all kinds memory).
- Movers and fan pushes are not in this game (memory).

**Score and meta**
- **Level count (new mechanic)**: 120 levels in four difficulty ratings Fun, Tricky, Taxing, Mayhem (looked up); 30 per rating (memory, even split); a code per level lets you jump back (memory).
- **Result (new mechanic)**: at the end of a level a message tells how many were saved and judges the result (looked up in outline); you move on only if the quota is met.
- **Two-player mode**: a separate set of 20 levels (looked up) with two coloured sets of walkers and two cursors; not covered by our version.
- **Sound (new mechanic)**: a music loop per level, a cheerful voice for ``oh no`` on bombers, sound for a walker saved or dying (memory).

## 3. Themes and features

- Cute, simple cartoon: tiny coloured walkers with green hair, bright landscape backdrops (tilesets of dirt, grass, ice, fire; memory).
- Light-hearted tone, a mild gag where the walker cries "oh no".
- Four difficulty tiers, a code per level, a level title (the titles are joke names).
- Tense puzzle-and-time-pressure feel with a calm mouse-only interface.

## 4. Level layout and count

- Layout style: one screen-wide scrolling gap cut into a landscape; entrance high on one side, exit lower or hidden on the other; terrain made of tilesets; walls, pits, water, steel strips and traps in between; each level is one planned puzzle with one or two intended solutions (and often a few cheats).
- Rules and counts: 120 single-player levels, 4 tiers (30 each; memory); skills per level from 0 to 99 each (memory); 20 two-player levels (looked up); level size about 10 screens wide (memory); 1-3 entrances (memory); 1-2 exits (memory).
- Order and gates: tier by tier, each level opens after the last one's quota; the player can also type a code.
- Never copied: the actual level maps, names and codes.
- Our version: 12 levels in 4 tiers (3 each), same rules; a level is one block-world slice as a flat wall-to-wall map.
- Run length: a level lasts 1-10 minutes; a tier about 1 hour (memory).

**Units in play order** (the original's own units; sources in section 10):

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Tier 1, level 1: a rocky earth ledge over a pit, entrance above, exit below | about 2 screens wide (memory) | about 1-2 minutes (memory) | one walker made a digger cuts through the floor; the rest follow it down; teaches the cursor and one skill |
| 2 | Tier 1, levels 2-30: rocky earth, pillars, small pits and water | 2-6 screens (memory) | 2-5 minutes each (memory) | each skill taught alone, then two together; generous counts and the most time |
| 3 | Tier 2, levels 31-60: mixed tilesets (earth, crystal, fire pits; memory) | 4-8 screens (memory) | 3-6 minutes each (memory) | skills chained, fewer of each, first steel and one-way walls, traps |
| 4 | Tier 3, levels 61-90 | 5-10 screens (memory) | 4-8 minutes each (memory) | tight skill counts, high quotas, long drops needing floaters, steel mazes |
| 5 | Tier 4, levels 91-120 | up to about 10 screens (memory) | 5-10 minutes each (memory) | the least time and skills, fast release rates, multi-entrance levels, precise timing |

**Unit 1 for our build**: the first level, a rocky earth ledge over a pit about 2 screens wide in the side view, one digger skill, about 1-2 minutes.

## 5. Everything with AI

Health class: not applicable; every walker dies from any hazard. A walker has no health.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| L1 | The walker (lemming) | Appears at the entrance every `release rate` period; walks forward at a constant pace; turns at a high wall; falls and dies from long drops; takes any skill given at the cursor; enters the exit to be saved; permanent skills (climber, floater) stay. | **Cap walker** [`mushroom_walker`, small, many in different cap colours] |
| L2 | Blocker walker | Stands still, turns every walker back; unaffected by hazards while blocking; can be freed by dig below. | the same model with arms raised (new pose) |
| L3 | Bomber walker | 5 s countdown with a spoken number; then blast hole radius about 12 px (memory); the walker dies. | [`mushroom_walker`] with a growing glow; sound `explosion` |
| L4 | Builder / basher / miner / digger | Animated work cycles; builder places 12 steps; others dig until terrain ends or steel is met. | work poses of the same model (new clips) |
| L5 | Floater / climber | Umbrella while falling; wall climb. | [`mushroom_walker`] with cap-as-umbrella; climb clip |
| L6 | Trap-door entrance | Opens, releases walkers at the rate, shut when the count is out. | [`door_dungeon`] hatch |
| L7 | Exit door | Walkers walking in are saved; a flame on top. | [`goal_arch`] |
| L8 | Water, lava, fire pit | Kill on contact. | `water_ripple`, `melt` textures; [`campfire`] |
| L9 | Spinning and crushing traps | Kill on contact when the trap closes (memory timing 1-2 s). | [`spike_trap`], [`spike_ball_swing`] |
| L10 | One-way wall | Marked with arrows; can be dug only in the arrow direction. | [`wall_vent` panel] or a coloured wall piece (new texture) |
| L11 | The player cursor | A square over a walker; picks the nearest walker when several overlap, prefers the one walking in the cursor (memory). | the mouse cursor in our 2D layer |

## 6. Goals and achievements

- **Goal**: save at least the quota in each level; finish the last level of the last tier.
- **Win**: a level is won when the walkers saved reach its quota once no walker is left out.
- **Lose**: the quota is not met when time ends or when all walkers are lost.

**Unit 1 must-complete** (each one a check can tell is done):
- give the digger skill to one walker with the cursor;
- the digger breaks through the ledge floor into the open space under it;
- at least the quota of walkers walks into the exit;
- the level ends before the timer reaches zero, with the saved count shown on the results panel.

- Achievements (our own words): save your first walker; finish a level; save every walker in a level; finish with under 10 s left; finish a Fun tier; finish a Tricky tier; finish a Taxing tier; finish a Mayhem tier; use each of the eight skills; use only one skill in a level; build a full 12-step bridge; free walkers with a nuke without losing any extra; use a blocker to save 10; finish a level without pausing; finish a level using a single digger; pass a level in the first attempt; save over 100% of the quota; use the one-way wall; go through 10 levels in a row; finish all 12 levels.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, logo, the little green-haired walker, the voices ("oh no") | Our title, the Cap walker, our voices |
| Level maps, names and codes | New levels (section 4) |
| The four tier names | Our tiers: Mild, Sharp, Tough, Wild |
| Skill icons and names | Our icons; our names (diver, bridge-layer, etc.); generic words may stay |
| Music (public tunes) and the sound set | Our own tracks |
| Entrance and exit art; cursor art | `door_dungeon`, `goal_arch` |

Not-allowed list for a building agent: no original maps; no tunes from the original; no same walker look; no original skill-icon art.

## 8. Match against what we already have

Base: a hybrid. The walking sim for a fixed level and the side-view camera (`mover.lock` and `cam.offset`), the block sandbox for digging and placing blocks. Walking-sim creatures only wander. The only cursor play is in the sandbox screens, and a record cannot add behaviours.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Side-on scrolling view | side view base (`"side"`: tiles, bounds, rooms) | 65 | Side view follows a body; a free pan with no avatar is new |
| M2 Mouse cursor over world, pick walker | cursor_world_picking (pointer picks a creature, left click selects) | 70 | Picking is there; giving the picked walker a skill is new |
| M3 Skill panel and counts | HUD widgets (`counter` icon + number) | 50 | Counters there; clickable skill buttons in play are new |
| M4 Release rate | spawning every 2 s | 20 | New timed spawner |
| M5 Walk forward and turn at walls | creature move, wall ends a leg | 55 | Straight walk, turn at wall |
| M6 Step climb and wall height | rides steps up 9 cm | 40 | Change numbers |
| M7 Fall death | fall damage rule | 55 | Make drop-based death |
| M8 Entrance and exit, save count | `goal`, goal arch | 35 | Many walkers, counter |
| M9 Quota and time limit | HUD widgets: `timer` down then `lose`, `counter` | 65 | Timer is data; the saved-walker count needs an event |
| M10 Nuke | none | 5 | Mass state change |
| M11 Pause | pause menu | 80 | Already there (world stops) |
| M12 Climber | creature climb | 70 | Make it a skill |
| M13 Floater | none | 5 | New state |
| M14 Bomber | boomer blast: windup, area, breaks blocks | 60 | Boomer's area with count and break |
| M15 Blocker | none | 5 | New |
| M16 Builder (12 steps) | place blocks | 50 | Auto placement |
| M17 Basher | mining | 50 | Auto horizontal digging |
| M18 Miner | mining | 50 | Auto diagonal |
| M19 Digger | mining | 50 | Auto down |
| M20 Destructible terrain | voxel block edits | 65 | Voxel slice as the map |
| M21 Steel and one-way walls | `deepstone` unbreakable | 40 | Add direction rule |
| M22 Hazards water, lava, fire, traps | lava `harms`, spike trap prop | 45 | Kill instead of damage |
| M23 Level chain 120 levels, tiers | `next` chain | 50 | Data rows |
| M24 Result screen, quota check | HUD results panel (YOU WIN / GAME OVER, end values) | 75 | Panel is data; the quota check is a small rule |
| M25 Level codes | none | 0 | New |
| M26 Two-player | none | 0 | Left out |
| M27 Sound and voice | sound ids | 40 | Count voice new |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| L1 Walker | wander creature, `mushroom_walker` 93 | 40 | Walk-forward AI |
| L2 Blocker walker | none | 5 | New |
| L3 Bomber walker | boomer, windup | 55 | Reuse |
| L4 Builder, basher, miner, digger | none | 15 | Jobs with the voxel edits |
| L5 Floater, climber | climb | 40 | Add floater |
| L6 Trap-door entrance | `door_dungeon` 95 | 60 | Spawner new |
| L7 Exit door | `goal_arch` 92 | 80 | Goal exists |
| L8 Water, lava, fire | `melt`, `campfire` | 55 | Kill rule |
| L9 Spinning and crushing traps | `spike_trap`, `spike_ball_swing` | 55 | Timers |
| L10 One-way wall | none | 15 | New |
| L11 Cursor | cursor_world_picking drawn arrow pointer and hover label | 80 | Reuse; square cursor art |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Level style: cut-gap landscape | voxel biomes | 50 | Build slices |
| F2 12 levels in 4 tiers | record chain | 45 | Hand-build |
| F3 Walker model | `mushroom_walker` 93 | 85 | Reuse, retint |
| F4 Tile and prop art | textures 33, props | 85 | Reuse |
| F5 PS1 look | renderer | 100 | Already there |
| F6 Auto-player | bots | 10 | Needs puzzle solving |

Counts: mechanics 27 + AI 11 + features 6 = 44 rows; at 80 or more: 6 of 44 (14%) (M11, L7, L11, F3, F4, F5).

## 9. To build (everything under 80)

**Code**
1. Walker AI and spawner: constant walk, wall turn, fall death, release rate, exit count, quota, timer (M3-M10, L1, L6, L8, L9).
2. Skill assignment on the picked walker and the skill buttons (M2 70, M3 50).
3. The eight skills as per-walker jobs on the voxel slice (M13, M15-M19, L2-L5).
4. Level data: terrain, steel, one-way, hazards, counts, tiers, result screen (M21-M24, F1, F2).
5. Auto-player that solves a level (F6) and level codes (M25).

**Model / art**
- Cap walker work poses and clips (blocker, builder, basher, miner, digger, floater, climber).
- One-way wall texture and arrow decal.
- picture wanted: a side view of a level with entrance, exit, a pit and a steel strip at 276 x 191.
- Sounds: skill pick, countdown, pop, saved chime, level tune.

## 10. Not verified

- Looked up: Wikipedia (1991 Amiga release, 8 skills, four tiers, release rate 1-99 and not lowered below start, nuke, builder 12 steps, bomber 5 s, time limit and explosion at zero, 20 two-player levels, pause); a search summary (Giant Bomb and MobyGames: 120 levels, steel, one-way walls, water, lava, traps).
- Still from memory: walker pace, step and fall heights, blast radius, per-level walker counts and time maximum, scrolling width, entrance and exit counts, levels per tier, level codes, trap timings, music and voice.
- Our project: only `WHAT_WE_HAVE.md` read.
- 30 Nov 2026 deepen pass: a web search (Wikipedia, MobyGames, c64-wiki summaries) confirmed 30 levels per tier and that the first level needs one digger; added the unit table, unit 1 line and must-complete list, Goal/Win/Lose lines, catalogue words on section 2 names, the tier-name row in section 7. New (memory): every unit's screen width and minutes, tier tilesets, which tier first brings steel and one-way walls. Rescored against WHAT_WE_HAVE: M1 55 -> 65 (side view base), M2 10 -> 70 and L11 10 -> 80 (cursor picking), M3 40 -> 50, M9 15 -> 65 and M24 35 -> 75 (HUD widgets: timer, counter, results panel); share 11% -> 14%.
- Owner call: none needed (no signature creature kept); the walker's no-steering rule is mechanics only.
