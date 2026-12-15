# Breakdown: Dig Dug (1982, arcade, single player)

Facts looked up on Wikipedia (rules, 255 rounds, ghost state, last-enemy escape), an Atari 7800 manual text (scoring ladder, lives, rock bonus; a home port, so arcade values may differ), a fan 3D-remake AI write-up (state names, Fygar tell) and search-result summaries (arcade bonus-life setting). Our side comes from `library/titles/WHAT_WE_HAVE.md`. Edition: the 1982 arcade game only, not Dig Dug II or any remake.

## 1. Core idea

You are a small digger in a cross-section garden of earth. You tunnel where you like, and monsters hunt you through your own tunnels. You kill them by pushing a hose-pump into them and inflating each one until it bursts, or by undermining a rock so it drops on them. Deeper kills pay more. The fun is the risk of a tunnel: every tunnel you dig is also a road for them, and the monsters turn into eyes and cut through solid earth to reach you. What cannot be removed: free digging in a side-on grid, the pump that holds an enemy still while you keep pumping, the falling rock, depth-based scoring, monsters that cross earth as ghosts, and the last survivor running for the surface.

## 2. Mechanics

| # | Mechanic | How it works |
|---|---|---|
| 1 | Side-on cut-away view | One fixed screen: a sky strip with the surface, and below it earth in four horizontal layers of different colour; nothing scrolls. |
| 2 | Tile-grid movement | The tunnelling grid is small (a fan hardware report says the tunnel grid is limited to 14 columns by 15 rows). You move in four directions, one axis at a time, and turn only at grid cells. |
| 3 | Digging by walking | Moving into earth removes it and leaves a tunnel behind you; you are a bit slower while digging than in open tunnel (memory). |
| 4 | Dig points | Each chunk dug scores 10 on the home-port manual (one source says 5; arcade value not confirmed). |
| 5 | Air pump: fire | The one action button stops you and shoots a hose forward a short reach (about 3 cells, memory) in the direction you face; it hits the first enemy in line. |
| 6 | Pump: pin | A hit enemy is held in place and cannot move or attack while the hose is attached. |
| 7 | Pump: inflate | Each press of the button inflates the pinned enemy one stage; the manual says a quick hold bursts it. Four pumps to burst (memory). Moving or stopping for too long lets the hose drop off. |
| 8 | Pump: deflate and stun | After the hose drops, the enemy slowly shrinks back; while still puffy it is stunned and can be walked past; touching a normal enemy kills you. |
| 9 | Kill by inflating | A burst enemy scores by depth: 200, 300, 400, 500 from the top layer down (home manual, the arcade listing agrees). |
| 10 | Side bonus for one enemy kind | The fire-breather scores double when pumped from the side (400, 600, 800, 1000 by layer). |
| 11 | Rocks | Rocks sit embedded in the earth; they cannot be dug. |
| 12 | Rock drop | If the earth under a rock is cleared and you move off, it wobbles a moment (memory) and then falls until it lands; it crushes whatever is under it, you included. |
| 13 | Rock kill score | The manual lists 1,000 for one monster, 2,500 for two, 4,000 for three, +2,000 for each extra; a rock kill is worth more than an inflated kill. |
| 14 | Rock vanishes | A fallen rock breaks when it lands. |
| 15 | Bonus item | After two rocks have fallen in a round (hit or not), a fruit or vegetable appears at the centre for about 10 seconds; touching it scores; value rises with the round. |
| 16 | Ghost travel | Any enemy that has not been hurt for a while turns into a pair of eyes, slowly passing through earth in a straight line towards you, harmless and unharmable; it becomes solid again on reaching open tunnel. A rock can still crush it. |
| 17 | Fire breath | The fire-breather stops, flashes, then breathes a short flame forward along its row; the flame also burns a little way into earth, so standing beside its tunnel is unsafe. |
| 18 | Speed-up as enemies fall | The fewer enemies left, the faster and bolder the rest become. |
| 19 | Last enemy escapes | When one enemy is left it stops hunting and runs for the surface and off the screen edge; reaching it ends the round with no points for that monster. You must catch or kill it first. |
| 20 | Round clear | The round ends when no enemy is left; 255 rounds exist with the earth colour, enemy count and speed changing; round 256 wraps to round 0 and ends the run. |
| 21 | Lives | You lose a life when caught, burned or crushed; the home port starts at 5, the arcade at 3 (search-result summary, memory-grade). |
| 22 | Extra lives | Arcade: a bonus life at 10,000 and every 40,000 (search-result summary); the home port gives 20,000, 50,000 and every 50,000. |
| 23 | Score and high score | Points shown top of the screen, with a high score kept while the machine is on. |
| 24 | Round-start routine | You start at the top centre; monsters start in several small pockets already dug in the earth. A short jingle plays. |
| 25 | Death cut-scene | A short animation (squash, burn or flatten), then the round restarts without resetting dug earth or kills (memory). |
| 26 | Flowers round marker | Small flowers on the surface count rounds. |
| 27 | Music tied to movement | A short tune plays only while you walk; it stops when you stand (memory). |

## 3. Themes and features

- **Garden underground**: cheerful cartoon garden with comic monsters; no violence beyond bursting.
- **Four earth layers**: each its own colour, fixed layout of layers with kill value rising by layer.
- **Single mode**: one player (the original has a two-player alternating mode, left out here).
- **Arcade pacing**: short rounds (about 30-60 seconds, memory), score chase, no ending except the overflow.

## 4. Level layout and count

- Layout style: one screen, four earth bands, a sky strip; a few pre-dug pockets hold the enemies; a few rocks (roughly 3-5, memory) sit in the earth at set places per round; the pockets and rock spots change round to round in the original (not copied).
- Counts: 255 playable rounds in the original; we need 8-12 handmade rounds that repeat with growing speed and count.
- Progression: one round after another, each harder; no gates; run length 20-30 minutes for a good player (memory).

## 5. Everything with AI

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Round red goggled monster | Hunts you through tunnels (pathfinds, re-paths when it loses the way); touching you kills you; pumpable (about 4 pumps, memory); cycles patrol, chase, then ghost phase; 200-500 by depth. | `spore_puff` recoloured mustard, with a squash-and-stretch inflate; it plays like a balloon puffball |
| E2 | Green fire-breathing dragon | Same hunting and ghost rules but slower than the red kind (memory); stops and flashes, then breathes a flame about 3 cells forward (memory); double score from the side; pumpable. | `giant_beetle` recoloured orange, spits a flame jet from its mouth (new attack clip: flash, then flame); new model if the beetle reads as too small |
| E3 | Ghost phase of both | After a time without progress an enemy becomes eyes only, moves straight through earth to the target cell near you, invulnerable, harmless, then solidifies in open tunnel; a rock still kills it. | Same two creatures drawn as two floating glow dots (`fire_sprite` head dimmed to two glow parts) |
| E4 | Last enemy | Switches to flight: heads for the central shaft and the surface, then runs to the screen edge; speeds up; reaching the edge removes it and ends the round without points. | Same creature kinds with an escape state; no new model |
| E5 | Falling rock | A static hazard that falls when its support is gone, crushing monsters and you; destroyed on landing; two falls make a bonus item. | `boulder_round` |
| E6 | Bonus fruit | Appears after two rocks fall, sits 10 s, scores more each round. | `fruit_apple`, `peach`, `gem`, `coin`, `star` by round (our own list of five) |
| E7 | The player | Digs, pumps, can die three ways. | `s_worker` (hard hat), recolour orange; hose is a thin line part |

Round difficulty is data: enemy count, ratio of the two kinds, speed multiplier, how soon ghosting starts.

## 6. Goals and achievements

Win: none; the game never ends except by losing all lives or round 256. Lose: lives at 0.

Achievement kinds (our words): first burst; first rock kill; two enemies with one rock; three with one rock; clear a round untouched; clear round 5; clear round 10; first bonus fruit; five fruits in a run; score 10,000; score 50,000; first extra life; burst a flame-breather from the side; kill the last enemy before it escapes; dig under a rock without being hit; clear a round with no pumping (rocks only); survive a ghost chase; reach the bottom layer; finish a round in under 30 seconds; clear round 12.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title, the character's name and his look | our digger `s_worker`, own name |
| The red goggled round monster and the dragon, their names and looks | `spore_puff` and `giant_beetle`, new names |
| The exact earth colours per round, the exact rock and pocket layouts per round, the round sequence | our own layer colours and 8-12 own layouts, by rules in section 4 |
| The bonus vegetable and fruit list and its order | our five-item list in E6 |
| The jingles and the walking tune | `music_walk` and our own short tune |
| The flower round counters | our own marker |

Not allowed for the building agent: the original names, sprites, tunes, round layouts, the vegetable list, the character look. Score values and mechanics (inflate, rock drop) are rules and may stay.

## 8. Match against what we already have

Base: the walking sim is nearest (fixed level, `cam.offset` side camera, `mover.lock`), but it has no combat, no enemies, no HUD bars. The block sandbox has creatures, hits, a bow and a score-like xp number, but is first person. Neither can show a cut-away earth grid; a tunnelling side-on game needs the block sandbox's voxels with a side camera, or a new 2D grid mode.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Side-on cut-away view | walking sim `cam.offset` to the side with `mover.lock` "z"; no record uses it | 30 | Fixed side camera on a thin voxel slab; needs a camera that shows a grid cut-away |
| 2 Tile-grid movement | sandbox box walk | 15 | Four-direction snap-to-cell mover; new |
| 3 Digging by walking | `sandbox.cpp _dig` (hold mine, time by hardness) | 35 | Instant removal on walking into a block; changes the dig rule only |
| 4 Dig points | `achievements.cpp` counters, xp number | 20 | Score counter and display; no score HUD exists |
| 5 Pump: fire | `bow.cpp` (projectile, first creature on path) | 30 | A short straight line hit; new hose drawing |
| 6 Pump: pin | none | 10 | Hold a creature still while hose attached |
| 7 Pump: inflate | none | 5 | Stage counter on a creature with size change |
| 8 Pump: deflate and stun | none (`c.wind` windup pulse exists) | 10 | Reverse the size pulse; stun timer |
| 9 Kill by inflating | `creatures.cpp hurt` drops/xp | 25 | Depth-based score on death |
| 10 Side bonus | none | 5 | Facing check at the hit |
| 11 Rocks | `blocks.json` solid blocks, `deepstone` unbreakable | 60 | An undiggable block kind: data |
| 12 Rock drop | sand and gravel fall (`sandbox_world.cpp`) | 55 | Fall when support is removed; add crush on creatures and the player |
| 13 Rock kill score | none | 10 | Count of kills per fall |
| 14 Rock vanishes | none | 30 | Remove block on landing |
| 15 Bonus item | pickups exist (`fruit_apple`, `coin`) | 40 | Timed spawn after two falls |
| 16 Ghost travel | `teleport` (jump to a standing cell) | 15 | Straight pass through blocks; new state |
| 17 Fire breath | data attacks `ranged`/`area` with windup tell | 60 | Short forward cone with a flash windup; data plus a clip |
| 18 Speed-up as enemies fall | none | 20 | Speed multiplier from count remaining |
| 19 Last enemy escapes | `leaves_at_dawn` (walks away and is removed) | 35 | Target the shaft; needs path to the surface |
| 20 Round clear | `game.cpp goal` / LEVEL CLEAR | 40 | Condition "no enemy left"; `next` chain exists |
| 21 Lives | `Survival::_die` (wake with full health) | 25 | A lives counter and game over; none today |
| 22 Extra lives | none | 5 | Score threshold |
| 23 Score and high score | none | 5 | New |
| 24 Round-start routine | spawn point, `start` | 60 | Placement from record |
| 25 Death cut-scene | KNOCKED OUT screen | 30 | Short anim then reset |
| 26 Flowers round marker | none | 10 | Small HUD marker |
| 27 Music tied to movement | `music_walk` loop | 40 | Start and stop with motion |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Round monster | `hostile` + `slime`/`spore_puff` models | 35 | Chase exists but has no path finding and does not follow tunnels; needs pump states |
| E2 Fire-breather | hostile with data attacks (`windup`, `ranged`) | 45 | Fits a flame-jet attack; speed tuning |
| E3 Ghost phase | `teleport` | 15 | New state: pass through blocks |
| E4 Last enemy flee | passive flee | 35 | Flee to a target cell instead of away |
| E5 Falling rock | falling sand block | 55 | Crush rule |
| E6 Bonus fruit | pickup models | 40 | Timed pickup |
| E7 Player digger | `s_worker`, `h_builder` models; mover | 30 | Side-on digger clip set missing |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| L1 One-screen layered earth | voxel layers, biome colours | 40 | Four band blocks in a slab; level editor block mode |
| L2 Pre-dug pockets and rocks | block editor fills boxes | 55 | Hand-built by the editor |
| L3 8-12 rounds | `next` chain | 55 | Records chain |
| L4 Round difficulty data | `tune.json`, record `creatures` overrides | 45 | Counts as data |
| L5 Score HUD | HUD text label (walking sim) | 20 | Needs score text |
| L6 Achievements | `achievements.cpp` | 70 | Data list with new counters |

Counts: mechanics 27, AI 7, features 6 = 40 rows. At 80 or more: 0 of 40 (0%). Highest: rocks 60, round-start 60, fire breath 60.

## 9. To build (everything under 80)

Code (order by what each unblocks):
1. A side-on, one-screen digging mode with cell-snapped movement, thin voxel slab and fixed camera (lifts M1-M3, L1, E7).
2. Creature path finding through player-dug tunnels plus the patrol, chase, ghost, escape states (E1-E4, M16, M18, M19).
3. Pump: a short hit line, pin, inflate stages, deflate, burst (M5-M9, M10).
4. Rock fall rule: support removal, crush damage on creatures and the player, break on landing, kill-count score, bonus after two falls (M11-M15).
5. Lives, score and extra-life thresholds, score HUD, round chain (M4, M20-M23, L5).
6. Fire jet attack as data (M17, E2).

Model / art:
- Pooka-like puffball with inflate morph (`spore_puff` recolour) and flame-beetle attack pose.
- Side-on digger clip set (dig, pump, die).
- Hose line part; flower marker; eye-glow ghost parts.
- picture wanted: a side-on cut-away garden with four earth bands, for the layer colours and tunnel look.

## 10. Not verified

Looked up: Wikipedia Dig Dug (255 rounds, round 256 wrap, ghost state, last-enemy escape, rock and bonus rule, no point values); an Atari 7800 manual text (scoring table, 5 lives, 20,000/50,000 extra lives, 10 s bonus item, vegetable list, pump behaviour; this is a port); a 3D-remake AI write-up (state names, Fygar tell); an FPGA project report summary (14 x 15 grid, via search result only); a search-result title for the arcade setting (3 lives, extra life 10,000 and every 40,000).

From memory, not confirmed: four pumps to burst; hose reach about 3 cells; flame length about 3 cells; flame speed; the fire-breather being slower; ghost timing; rock wobble delay; round length; rock count per round; tune behaviour; dig speed; death restart rule; flame side-bonus arcade values (manual values used). Arcade scoring for digging (5 vs 10) conflicts between sources.

Our project: read only WHAT_WE_HAVE. Doubt: whether the engine can run a 4-direction side-on camera on a voxel slab; code not opened.
