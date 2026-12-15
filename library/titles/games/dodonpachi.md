# Breakdown: DoDonPachi (1997 arcade, one or two players; PlayStation port of 1998 noted where it differs)

Facts came from Wikipedia (game page) and the shmups.wiki page for DoDonPachi. Our side comes from `library/titles/WHAT_WE_HAVE.md`.
This covers the first DoDonPachi only (not the sequels, not the later "Campaign Version", not its Hyper mode). Numbers not found are marked "(memory)".

## 1. Core idea

A vertical-scrolling "bullet hell" shooter: a small fighter at the bottom of the screen, waves of enemies and dense, slow patterns of bullets from above. You choose a ship and between a spread "shot" and a narrow "laser". Score comes from chains: destroying things in quick succession keeps a combo gauge alive and the combo count multiplies the points. Bombs clear bullets and refill lives' worth of safety. A tiny hitbox and tight dodging are the point. Remove the combo chain, the laser/shot choice, or the dense bullets and it stops being this game. Two loops: finish well and the game starts again, harder, with a secret last boss.

## 2. Mechanics

### Camera and view
- **Vertical scrolling top-down screen**, played in portrait; the PlayStation port offers a sideways or tall display (shmups.wiki).
- **Fixed play field**: the ship can go anywhere on screen, never off it (memory).

### Ship and weapons
- **Three ships**: Type A (fastest, narrow shots), B (medium, side guns that rotate), C (slowest, three-way spread) (Wikipedia, shmups.wiki).
- **Shot or laser**: each ship has two fire modes; tapping fires the shot; holding fire turns the guns into a vertical beam that hits harder but slows the ship (Wikipedia).
- **Laser delay**: frames before the laser starts, per ship and mode: A-Shot 23, A-Laser 19, B-Shot 25, B-Laser 16, C-Shot 29, C-Laser 17 (shmups.wiki). Laser types move faster while lasering (shmups.wiki).
- **Power**: four pick-ups reach full power (shmups.wiki); a death drops one level (loop 2 drops both weapons one level) (shmups.wiki).
- **Hit box**: tiny, a few pixels; not looked up (memory).

### Bombs
- **Slots**: 3 at the start; each death adds one, up to 6 (Wikipedia, shmups.wiki).
- **Shot bomb**: a wide blast that wipes bullets and damages screen enemies (Wikipedia: "standard bomb").
- **Laser bomb**: a big beam in front, strong, wipes bullets in its path, ship invulnerable while it grows (Wikipedia, search summary).
- **Bomb pick-ups**: "B" adds one slot of stock; picking one up at full stock starts MAXIMUM mode (below).

### Scoring and combo
- **Combo gauge (Get Point System)**: kills and objects raise the combo; the gauge drains; an empty gauge ends the chain (Wikipedia, shmups.wiki).
- **Laser on a tough enemy**: slows the drain and slowly adds hits (shmups.wiki).
- **Boss hit counter**: no gauge; a counter rises on laser hits and falls fast otherwise (Wikipedia, shmups.wiki). A laser bomb at a boss's red health adds hits fast.
- **MAXIMUM mode**: a bomb collected at full stock starts it; adds at least 220 points per 1/60 s except at bosses; multiplier starts at 2 and rises with each bomb; carries to later stages (Wikipedia).
- **Bees**: 13 hidden per stage; values rise from 100 to 100,000, reset to 100 on a death (Wikipedia).
- **Stars and fruit items**: stars 100 points; giant stars 10,000 from destroyed boss parts; ground "pentagons" 300 (Wikipedia). Boss bullets turn into stars when a mid-boss or boss dies (Wikipedia).
- **Stage bonus**: a no-miss bonus starting at 200,000 in area 1 and rising each area (Wikipedia).
- **Extends**: extra life at 6 million and 20 million points (shmups.wiki); a hidden 1UP in the airship section of stage 3 of each loop (shmups.wiki).
- **MP item**: after losing all lives, a continue can pick it up to restore full power (Wikipedia).

### Loops, difficulty, game flow
- **Stages**: six in the first loop; a seventh area exists only in the second loop (shmups.wiki; Wikipedia says seven areas). Each stage has a mid-boss and a boss (shmups.wiki).
- **Second loop requirement**: clear all six on one credit, solo, plus any one of: two or fewer deaths; a boss hit count of 270 (A) / 300 (B) / 330 (C); 50 million points by the end of stage 6; all 13 bees in four stages (Wikipedia, shmups.wiki).
- **Second loop**: same stages and bosses but many more bullets; some enemies fire back when destroyed (Wikipedia, search summary); chain gauge drains slower (shmups.wiki).
- **Secret bosses**: after the second-loop stage 6 boss, a hidden stage with a giant mechanical bee, then the true last boss (Wikipedia; shmups.wiki names an EX boss and the true last boss).
- **Difficulty**: the arcade has no menu setting; a hidden rank rises with play (memory). PlayStation version: Kids, Easy, Hard, Very Hard and 1, 2 or 5 lives (shmups.wiki).
- **Lives**: starting lives in the arcade not found (memory: 3).
- **Two-player co-op**: a partner can join at the start of the second loop (shmups.wiki).

### Menus, saving, ports
- **PlayStation port**: no slowdown but a slow button and optional wait setting; autofire on one button; 60 Hz; memory-card save; no extra modes (shmups.wiki).
- **Score save**: high-score table (memory).

## 3. Themes and features

- A military science-fiction setting: bases, fortified ground and sky, airships, mechanical insects; heavy, loud arcade sound (memory).
- Modes: arcade (two loops), high-score focus, two players at the loop start, PlayStation difficulty menu.
- Pace: constant hazard; slow-moving bullets in dense patterns, almost no random shots (memory).
- Look: sprite-based enemies on scrolling layers; here, 3D top-down models in our look.

## 4. Level layout and count

- **Count**: 6 stages in loop 1, 7 in loop 2 (shmups.wiki).
- **Stage length**: roughly 2-3 minutes each (memory); the full run about 20 minutes (memory).
- **Layout style**: each stage scrolls over one kind of terrain (ground, sea, air, base interior), with a first wave section, a mid-boss, a second section, then a boss. Stage 3 has an airship section with a hidden bonus life.
- **Progression**: strict order; no stage select. Loop 2 requires the clear conditions above; the true last boss only through loop 2.
- **Hidden bonuses**: 13 bees per stage, hidden under or behind scenery and enemies.
- **Pacing**: waves ramp up in the stage, spike at the boss with multi-phase patterns; bosses have several health stages.

## 5. Everything with AI

Grouped by behaviour pattern (a shooter roster is large; exact counts per stage are not looked up (memory)). All patterns keep the original's mechanics; the look changes.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Small fliers in formation (swarm in lines or V) | Enter from the top edge in a line, fly a curve, 1-2 hit points, shoot one aimed or straight bullet | `tiny_ufo` retinted |
| E2 | Fast kamikaze fliers | Dive straight at the ship position at the moment of entry; explode on contact; 1 hit | `hover_mine` |
| E3 | Ground turret (fixed) | Fixed to the scenery, scrolls with it; fires a ring or an aimed burst every 1-2 s (memory); 3-6 hits | `turret` |
| E4 | Ground tank (slow) | Moves along the ground, scrolling; fires aimed shots; 5-10 hits | `mech_walker` small, retinted |
| E5 | Ground tracked vehicle on a road | Moves on a fixed path with the scroll; fires a spread; drops a pentagon on death | `wheel_sentry` |
| E6 | Helicopter-like gunships | Enter, hover, strafe left and right, fire aimed fans; 8-15 hits | `security_drone` |
| E7 | Circling fliers | Orbit a point then leave; fire as they orbit | `fire_sprite` |
| E8 | Sniper fliers | Stop at the top; fire one fast aimed bullet per second; leave after 5 s | `gargoyle` |
| E9 | Wall-hugging guns (on side walls) | Fixed to scenery edges; fire fans toward the centre | `turret` mounted on `sandstone_wall` |
| E10 | Splitting enemies | On death, split into several small bullets or small fliers | `spore_puff` |
| E11 | Armoured gate / large ground structure | Many hit points; parts break off and drop giant stars; fires patterned bullets | `reactor_core` as a target, plus `gate_tower` |
| E12 | Segmented serpent / snake enemy | Follows a path in segments; each segment can be killed; fires from each | `wyrm` retinted; segmented body is new |
| E13 | Airship (stage 3) | Long scrolling set-piece: six side parts destroyed for the hidden bonus; heavy gun clusters | new model: wide flat grey airship, six side gun pods |
| E14 | Mid-boss (one per stage) | Enters, fires one or two named-style patterns for a fixed time or health, retreats or explodes; boss bullets become stars on death | `armoured_ogre`, `stone_golem`, `mech_walker` and others retinted |
| E15 | Stage boss (one per stage, 6 in loop 1) | Several phases by health; pattern examples: ring, aimed spiral, wall of lines, sweeping fan; hit counter instead of combo gauge | `spider_queen`, `wyrm`, `reactor_core`, `armoured_ogre`, `mech_walker`, `stone_golem` retinted (six, one each) |
| E16 | Loop 2 second-wave bullets | When a loop-2 enemy dies, it returns a bullet toward the ship | Rule on the same enemies, no new model |
| E17 | Hidden secret boss (giant mechanical bee) | Large boss with a swarm of small drones and bullet curtains | `wasp_swarm` plus a new giant: new model, huge mechanical wasp |
| E18 | True last boss | Multi-phase final; the last attack ignores the in-game rank (shmups.wiki) | new model: tall angular fortress craft with a glowing core |
| E19 | Second-player partner (loop 2) | A second human only; no AI | An AI ally ship that shoots straight, avoids bullets, dodges by staying low (new behaviour) |
| E20 | Bees (hidden score items) | Appear when scenery or enemies are hit, rise in value | `coin` retinted yellow |

Notes: no allies, merchants or animals. Each of the six stage bosses and the loop-2 secret and last bosses need distinct bullet patterns, written as data (pattern tables), never copied from the original's patterns.

## 6. Goals and achievements

- Win: beat the last stage of the loop (clear the game) or, for a high-score run, the second loop's true last boss. Lose: out of lives with no continue. Goal: score and the second loop.
- Achievement kinds (our words): clear stage 1; clear stage 6; clear the game on one credit; clear with 2 or fewer deaths; reach 270 hits on a boss; reach 50 million points; collect all 13 bees in a stage; collect them in 4 stages; reach loop 2; beat the secret boss; beat the true last boss; use a laser bomb on a boss; trigger MAXIMUM mode; chain 100 hits; chain 500 hits; clear a stage without a bomb; find the hidden extra life; pick up all four power items; clear with each ship; clear with shot and with laser.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title, "bees", "hit" chain names | Our own names (e.g. "token wasps", "link chain") |
| The three ships (names, designs) | Three original craft: slim fast jet, mid helicopter-like craft, wide slow spread-ship; new models |
| The bosses and their names (a giant bee and the true last boss) | E14-E18 retinted or new models with new names |
| The bullet patterns of each boss and stage wave | Our own pattern tables, never copied; stage waves written fresh |
| Stage layout, enemy placement, the exact stage 3 airship set-piece | Style rules in section 4; E13 as a new set-piece |
| Music and sound effects | Original tracks, originally composed (not from `assets/sounds`) |
| Story and ending text | Own story |

Not-allowed list for a building agent: no original boss, ship, stage wave, pattern, music, name or story text; no ship stat table copied.

## 8. Match against what we already have

Base it would run on: **none fits**. The walking sim has a camera, models, goals and a text label but no combat, health, shooting or projectiles. The block sandbox has bolts and a bow in first person but only in a voxel world. A shooter needs a top-down scrolling 2D-play code of its own.

### Mechanics

| Item | Closest we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Top-down scrolling camera | `cam.offset` straight above; no bounds | 30 | Fixed overhead camera; scroll the world past it; no bounds clamp |
| M2 Free 2D ship movement (all screen) | walking sim mover, speed 4 m/s | 35 | Re-tune speed; no screen clamp; no inertia needed |
| M3 Shot (tap) | `bow.cpp` arrows (first person) | 15 | Forward projectiles, rate of fire; needs a new bullet system for many bullets |
| M4 Laser (hold) with slowdown and start delay | None | 5 | Beam hit test along a line; speed multiplier |
| M5 Bombs with slots (clear bullets) | boomer area attack | 15 | Screen-clear blast; `area` shape exists for creatures |
| M6 Power levels and drops | Armour/tool wear | 10 | Weapon level state and pick-ups |
| M7 Lives and invulnerability on respawn | Death bundle, KNOCKED OUT | 20 | Instant respawn with blink; no lives counter exists |
| M8 Tiny hit box vs bullets | Bolts hit a 0.8 x 1.8 m box (`creatures.cpp _fly`) | 20 | Needs a small circle; many bullets |
| M9 Combo gauge and chain score | None (no score) | 5 | Gauge, drain, hit count and score multiplier |
| M10 Boss hit counter | None | 5 | Separate counter by hit type |
| M11 MAXIMUM mode | None | 0 | Mode flag with bonus rate |
| M12 Bees and collectibles | `coin`, `gem` pickups in walking sim | 40 | Hidden item spawns and value ramp; pickups exist |
| M13 Extends by score | Level-up counter exists (xp) | 15 | Score thresholds grant lives |
| M14 Six stages, then loop 2 with requirements | `next` chain, achievements | 25 | Stage records; loop rule is a counter |
| M15 Loop 2 changes (more bullets, bullets on death) | None | 5 | Rank value that scales pattern data |
| M16 Hidden rank / difficulty | None | 0 | Hidden counter |
| M17 Two player co-op | None (single player) | 0 | Replace with AI ally |
| M18 Score table and save | `achievements.cpp`, save files | 30 | Store high scores |
| M19 Sound: shots, explosions, bosses | Sound ids: shoot, explosion, hit, boss_roar | 70 | Use existing ids; fine tuning by data |
| M20 Many sprites at once (hundreds of bullets) | PS1 renderer; one particle-like effect | 10 | Instanced or batched bullets; performance work |

### AI things

| Item | Closest we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Formation fliers | Flyer motion set, `tiny_ufo` model | 25 | Path-follow data, entry times; model exists |
| E2 Kamikaze fliers | Dragon dive, creature chase | 30 | Straight dive; model exists |
| E3 Ground turret | `turret` model, ranged creature | 45 | Fixed shooter with aimed fire; bolts exist |
| E4 Ground tank | `mech_walker` | 30 | Scrolls with the world; path movement |
| E5 Tracked vehicle on a path | `wheel_sentry` | 25 | Path follower |
| E6 Gunship (strafe and fan) | `security_drone` | 30 | Hover and fan of bolts; dragon breath fan exists |
| E7 Circling fliers | Dragon circles its realm's middle | 40 | Orbit logic reusable |
| E8 Sniper fliers | Ranged creature (reload s) | 40 | Aimed single bolt |
| E9 Wall guns | `turret` | 40 | Same |
| E10 Splitting enemies | None | 10 | Spawn children on death |
| E11 Armoured gate with breakable parts | `breaks_blocks`, boss bar | 25 | Part health and drops; new code |
| E12 Segmented serpent | `wyrm` single body | 20 | Segment chain |
| E13 Airship set-piece | None | 5 | New model and scripted set-piece |
| E14 Mid-boss | Boss code (`_boss`: slam and volley) | 35 | Data attacks exist; patterns not |
| E15 Stage boss with phases | Boss, boss bar, no phases | 30 | Phase table by health |
| E16 Death bullets (loop 2) | None | 5 | Bullet at death rule |
| E17 Secret boss | Dragon (no phases) | 20 | Boss + adds |
| E18 True last boss | Same | 15 | Multi-phase pattern table |
| E19 AI ally ship | Pet taming logic | 15 | New AI that dodges bullets |
| E20 Bees as pick-ups | `coin` | 50 | Retint; spawn rule |

### Features and layout

| Item | Closest we have | Score | How we would use or adapt it |
|---|---|---|---|
| L1 Six stage scrolling levels | Fixed level `items`, endless chunks | 30 | A level plus a scrolling timeline; not triggered by position today |
| L2 Terrain themes (sea, desert, base, sky) | Biome ground sheet, props | 50 | Set props and ground colours per record |
| L3 Hidden bonus placement | Notables and gates | 30 | Placement data |
| L4 Mid-boss then boss ordering | Boss spawn data | 25 | Timeline events |
| L5 HUD (score, lives, bombs, chain) | One text label (walking sim) | 20 | Needs bars and counters |
| L6 Title and menu | Main menu | 70 | Name only |
| L7 PlayStation options (lives, difficulty) | Pause menu options | 50 | Add entries |
| L8 Original music | Two loops | 10 | New tracks |

Counts: mechanics 20 rows, AI 20 rows, features 8 rows = 48 rows. At 80 or more: 0 of 48 (0%).

## 9. To build (everything under 80)

Code (ordered by what it unblocks):
1. **Bullet system**: hundreds of bullets, pattern tables (ring, aim, fan, spiral, line), a tiny hit circle, clear on bomb (M3, M5, M8, M20, E3-E9, E14-E18).
2. **Overhead scrolling stage**: scroll timeline with spawn events and boss events; screen clamp for the ship (M1, M2, L1, L3, L4).
3. **Ship weapon states**: shot, laser with delay and slowdown, bombs, power levels (M3-M6).
4. **Score and combo**: gauge, drain, boss hit counter, MAXIMUM, bees (M9-M13).
5. **Phased bosses** with health stages and adds (E11, E14-E18).
6. **Lives, loops, hidden rank** (M7, M14-M16).
7. **HUD** for score, lives, bombs and chain (L5).
8. **AI ally ship** that dodges (E19).

Model / art:
- Three original ships; the airship (E13); the giant wasp boss and the last boss (E17, E18); stage-set props already exist.
- picture wanted: a one-page overhead layout sheet for the bullet field and the ship scale (for the camera).
- Original music for six stages and the bosses.

## 10. Not verified

- **Looked up**: Wikipedia (release, ships, bombs, MAXIMUM mode, bees, items, loops, ports); shmups.wiki (stage structure, laser frames, loop rules, extends, PlayStation differences); a search summary.
- **Conflict**: Wikipedia says seven areas and names the secret boss "Hachi"; shmups.wiki says six stages plus a loop-2-only stage and an EX boss. Used both as stated.
- **Still from memory (10)**: hit box size, fixed play field, laser frame use of the PlayStation, arcade starting lives, hidden rank, high-score table, enemy behaviour numbers (fire rates in E3), stage length and run length, enemy counts, audio detail.
- **Our side**: read only WHAT_WE_HAVE; no code opened. The scores of M3, M5, M8 assume `bow.cpp` and `creatures.cpp` bolts are the nearest code; unchecked for the overhead camera.
- **Owner decisions**: the bullet-curtain-plus-chain-score pairing is the game's trademark; kept as mechanics, changed names, looks, patterns and music.
