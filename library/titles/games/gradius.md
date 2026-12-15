# Breakdown: Gradius (1985 arcade edition, single player, side-scrolling)

Facts: Wikipedia ("Gradius (video game)"); shmups.wiki "Gradius" (power meter order, stages, loop, options, death); search summaries of gradius fan wiki, StrategyWiki, arcade-history (stages, bosses, lives dip-switch, shield); the rest marked "(memory)".
Edition check: this is the 1985 arcade game only. Later games' weapon slots, bosses and stage lists are not used (the Famicom port cut and simplified stages; ports added Bone and Desert planet stages: not used).
Our side: `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

A small ship flies right through a forced-scroll tunnel of terrain, enemy waves and stationary guns. Killed enemies in coloured groups leave capsules; each capsule moves a highlight along a bar of upgrades at the bottom, and you choose when to buy the highlighted one. You build your own loadout, but one hit loses the ship and every upgrade, so dying at a hard part leaves you weak right where you most need power. Each stage ends with a boss. After the last stage the game loops, harder. Cannot be removed: the capsule-meter upgrade choice, losing everything on death, forced scroll with solid terrain, trailing orbs that copy your shots, and the boss at the end of each stage.

## 2. Mechanics

**Camera and view**
- **Forced horizontal scroll**: the screen moves right at a steady pace (shmups.wiki: horizontal scrolling shooter; Wikipedia); the arcade game is one horizontal strip per stage.
- **Terrain as a hazard**: touching the scenery kills the ship (memory).
- **Starfield and parallax**: layered backdrop (memory).
- **HUD**: score at the top, lives and the upgrade bar along the bottom (memory for layout).

**Movement**
- **Ship move**: eight directions with a joystick, two buttons: fire and "buy upgrade" (Wikipedia and shmups.wiki confirm the buy button; the second action button for missiles memory).
- **Speed**: starts slow; Speed Up can be bought up to 5 times (shmups.wiki).
- **Respawn**: after a death the ship returns at the last checkpoint with only the plain forward shot (shmups.wiki: all power-ups dropped, horizontal standard shot).

**Combat**
- **Plain shot**: a forward bullet; only a few on screen at once (memory).
- **Missile**: fires a missile that drops and follows the floor (search summary: missile fires downward; ground-following memory).
- **Double**: adds a second shot aimed upward at about 45 degrees (memory).
- **Laser**: a long piercing beam that replaces the plain shot (memory).
- **Option** (called Multiple): a glowing orb that trails the ship, repeats its shots and blocks enemy fire; up to 4 in the arcade game (Wikipedia; shmups.wiki; 2 in the Famicom port).
- **Shield** ("?"): two front-facing shields absorbing a few hits each (search summary).
- **Enemy fire**: most enemies shoot aimed bullets; destroyed enemies at higher loops may fire a suicide bullet (shmups.wiki: 50% on loop 2, 100% on loop 3).
- **Bosses**: giant craft with blue cores inside a narrow channel; shoot through to the core, which turns red when badly hurt (Wikipedia). The stage-ending ship needs its four front barriers shot away before the channel opens (search summary).

**Resources and scoring**
- **Capsule drops**: certain enemies, or a whole wave killed, leave a red capsule; a capsule moves the highlight one slot (shmups.wiki).
- **Meter order**: Speed Up, Missile, Double, Laser, Option, then "?" for shields; the last slot wraps back to the first (shmups.wiki). Our six slots are renamed in section 7.
- **Meter use**: you press the buy button on the highlighted slot; the highlight then empties (Wikipedia).
- **Lives**: dip-switch choice of 3, 4, 5 or 7 (arcade-history via search); default 3 (memory).
- **Points**: per enemy kind from about 100 to a few hundred and more for bosses (memory; no table looked up).
- **Extra lives**: at score thresholds (memory).
- **Rank**: a hidden difficulty counter capped at 15 rises as you play well (shmups.wiki).

**World rules**
- **Stages**: 7, then the game loops (shmups.wiki). Wikipedia does not give a count; one search summary said five (conflict: shmups.wiki's 7 is used, flagged in section 10).
- **Loop**: all power-ups are stripped at loop start, some enemies move faster and fire suicide bullets as above (shmups.wiki).
- **Two players**: alternating turns (memory).

**Saving and UI**
- **High score**: kept until power off (memory).
- **Sound**: a bright title theme, a different tune per stage, a buy chime, explosions (memory).

## 3. Themes and features

- Tone: fast, hostile, retro sci-fi, all one long raid on an enemy flagship (shmups.wiki names the goal as the flagship's core).
- Stage moods (themes only, not the layouts): a fiery rocky start (Gradius Wiki search summary: first stage volcano); a stage of stone heads (stage 3, Wikipedia); a stage of grasping tentacles (stage 5, search summary); the rest memory.
- Modes: a looping run; two-player turns.

## 4. Level layout and count

- Layout style: one long horizontal corridor per stage, with a ceiling and floor of terrain that changes shape, waves of flyers, stationary guns, and a boss room at the end (memory for the shape).
- Stages: 7 (shmups.wiki), then the loop. Stages 1 to 5 end with the same type of boss (search summary), later ones differ (memory).
- Checkpoints: the ship restarts at a point earlier in the stage after death (memory).
- Stage length: about 1.5-3 minutes (memory); full run about 15 minutes for one loop (memory).
- Pacing: opening waves are easy; stage 2 onward adds terrain squeezes; the boss pace is steady; progression gate is the boss kill.

## 5. Everything with AI

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Wave flyers (several kinds that fly in a line in sine or straight paths) | Group of 4-6 enter from the right in a snaking path; no or little firing; die in one hit; the last of a red-marked group drops a capsule; 100 each (memory) | **Glass jelly** [`jellyfish`]: drifting domed bell; red variant carries a capsule |
| E2 | Swoopers and returners | Dive from the top or rear, curve toward the player then away; fast; one hit; fire once (memory) | **Night bat** [`bat`]: small flyer |
| E3 | Floor and ceiling walkers | Walk along terrain towards the player, hop, fire aimed bullets; one hit (memory) | **Rust crab** [`crab`]: wide flat shell, walks on rock |
| E4 | Wall hatches | Fixed in terrain; open every few seconds and release small units; killed by shots into the opening; 2-3 hits (memory) | **Snapping clam** [`snapping_clam`]: opens, spits small drones |
| E5 | Fixed cannons | Mounted on floor or ceiling; fire an aimed shot every 2-3 s while you are within range (memory) | **Rock turret** [`turret`] |
| E6 | Volcano eruption rocks | Rocks launched from vents in arcs and falling; no health; cannot be shot (memory) | **Slag boulders** [`boulder_round`] thrown on a timer |
| E7 | Stone-head enemies | Stationary, tall; fire bursts of rings in a spread toward the player; several hits (memory) | **Spit plant** [`carnivorous_plant`]: rooted bulb that spits spore rings |
| E8 | Tentacles | Segmented arms that grow from walls and sweep; a rush of armed tentacles ends stage 5 (search summary); hits needed memory | **Grub chain** [`sand_worm`]: ringed worm segments |
| E9 | Capsule carriers | Same as their kind, flagged by colour; killing the lot makes a capsule (shmups.wiki says capsules drive upgrades) | Colour marker on any model |
| E10 | The stage boss (first five stages) | Giant ship with four front barriers, then a core in a channel; core flashes red when low; fires shots and beams; 2 shots per barrier, 20+ hits on the core (memory for numbers) | **Gate ship**: new model, a long armoured hull with an eye core |
| E11 | Late bosses and the flagship core | Different final designs per stage 6 and 7; the end target is the flagship's core (shmups.wiki) | **Gate ship**, larger, two cores (new model, scaled) |
| E12 | Difficulty rank | Rises with upgrades and survival; capped at 15; speeds enemies and bullets (shmups.wiki) | Director rule (no model) |

Ally: Options (the trailing orbs, our **Glow orbs**: new model, small floating spheres) are not AI, just path followers. The player's ship is **Dart ship**: new model, a thin wedge with two fins. No other multiplayer (two-player is turns).

## 6. Goals and achievements

- Goal: destroy the flagship's core, then survive the harder loops for score. Lose: all lives gone.
- Achievements (our words): first kill; first capsule; first upgrade bought; reach speed level 5; get a missile; get a laser; get four orbs; get the shield; clear stage 1; clear stage 3; clear stage 5; beat the first boss; beat a boss without losing a life; clear stage 7; start loop 2; finish loop 2; die with a full loadout; clear a stage without losing a life; clear a stage without buying a speed-up; shoot a boss's barrier first try; clear stage 1 in under 90 seconds; score 100,000.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name "Gradius" and "Vic Viper", "Bacterion" | The typed prompt's title; Dart ship |
| The power-meter slot names and look | Our six slots: Thrust, Rocket, Twin, Beam, Orbit, Ward; our own bar |
| Option / Multiple | Orbit (glow orbs) |
| Every enemy design and name (waves, walkers, hatches, cannons, stone heads, tentacles) | Section 5 models |
| Big Core and the flagship | Gate ship |
| The stage lineup and layouts (fire cave, stone-head stage, tentacle stage etc.) | Our own seven stage themes, one new layout rule each, in the build plan |
| Music and stage tunes | Our own notes from `music_title` and `music_walk` |
| Konami code | Not used |

Not allowed: the name; the ship's silhouette; the stone-head silhouette; the exact stage layouts; the boss shapes; the music; the meter's labels and colours.

## 8. Match against what we already have

Base it would run on: walking sim as a fixed level with a locked camera; the level pieces (`tunnel_wall`, `rock_large`, `cliff_face`) and the sandbox's creature bolts are the only relevant bits.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Forced horizontal scroll | `cam.offset`, `mover.lock` | 25 | Moving camera rig new |
| M2 Terrain kills | fixed level boxes, no hazards | 10 | Contact rule |
| M3 Eight-way ship move, speed levels | `mover.lock` | 25 | Flight, no gravity |
| M4 Plain shot, few at once | bow arrows, first person | 25 | Straight shot |
| M5 Capsule meter and buy button | none | 5 | New |
| M6 Speed Up x5 | none | 5 | Part of M5 |
| M7 Missile | creature bolts (gravity) | 15 | Floor-following new |
| M8 Double | none | 5 | New |
| M9 Laser | none | 5 | New |
| M10 Orbit followers (4) | none | 5 | Path trail |
| M11 Shield | armour hit-absorb | 25 | New front rule |
| M12 Death drops upgrades | death bundle (opposite) | 10 | Rule |
| M13 Lives, extra lives | player health only | 10 | New |
| M14 Capsule drops | `drops` data | 40 | Capsule pickup |
| M15 Loop with harder rules | none | 5 | Rule |
| M16 Seven stages in a row | `next` chain | 15 | Content |
| M17 Aimed enemy shots | creature bolts 16 m/s | 45 | Caps, aim |
| M18 Contact kill | contact hit | 30 | Rule |
| M19 Points, high score | stat counters, `achievements.json` | 25 | Table |
| M20 Sound | `shoot`, `explosion`, `powerup`, `game_over`, music | 65 | New tunes |
| M21 HUD bar, lives, score | one text label | 15 | 2D drawing exists |
| M22 Parallax backdrop | none | 5 | Cheap |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Wave flyers | `jellyfish`, `flyer` set | 30 | Path AI new |
| E2 Swoopers | `bat` | 30 | Same |
| E3 Terrain walkers | `crab`, climbers (`climb`) | 35 | Hug-terrain path |
| E4 Hatches | `snapping_clam` | 25 | Spawn rule |
| E5 Fixed cannons | `turret`, ranged creature | 55 | Aim in 2D |
| E6 Eruption rocks | `boulder_round` | 10 | Timed arcs |
| E7 Ring spitters | `carnivorous_plant`, ranged | 35 | Ring pattern |
| E8 Tentacles | `sand_worm` | 15 | Segmented chain |
| E9 Capsule carriers | `drops` | 40 | Data |
| E10 Stage boss | creature health, `_boss` slam/volley | 25 | Barrier and core phases |
| E11 Late bosses | same | 20 | Content |
| E12 Rank | none | 5 | Director |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Seven corridor stages | fixed level, `tunnel_wall` | 25 | Build per stage |
| F2 Terrain pieces | `tunnel_wall`, `rock_large`, `cliff_face` | 70 | Tile along the strip |
| F3 Boss room | `goal_arch`, fixed level | 20 | Arena rule |
| F4 Main menu and loading | `game.cpp _menu` | 90 | Title only |
| F5 Achievements | `achievements.cpp` | 45 | New counters |
| F6 Pause and options | `hud.cpp pause_menu` | 85 | Reuse |
| F7 Auto-player | walking-sim bot | 5 | Dodge-and-fire brain |

Counts: mechanics 22 + AI 12 + features 7 = 41 rows. At 80 or more: 2 of 41 (5%) (F4, F6).

## 9. To build (everything under 80)

**Code**
1. Side-scroll flight rig: moving camera, flight movement, terrain kill, speed levels (lifts M1, M2, M3, M18, F1, F3).
2. Meter and upgrades: capsules, buy button, six slots, orbs, shield, loss on death, lives (lifts M4-M14, M13).
3. Enemy paths and patterns: waves, swoopers, walkers, hatches, cannons, rock bursts, ring spitters, tentacles (lifts E1-E9).
4. Boss with barriers then core, late bosses, rank director, loop (lifts E10, E11, E12, M15, M16).
5. Points, HUD bar, high score, counters (lifts M19, M21, F5).
6. Dodge-and-fire bot (lifts F7).

**Model / art**
- Dart ship, glow orbs, gate ship, a capsule. The creature models exist (jelly, bat, crab, clam, turret, boulder, plant, worm). picture wanted: one stage strip at 276 x 191 with terrain, a wave and the ship, to check readability.

## 10. Not verified

- Looked up: Wikipedia "Gradius (video game)" (May 1985 arcade release, meter buy mechanic, options up to four, boss cores that turn red, Moai stage 3, Famicom changes); shmups.wiki "Gradius" (meter order, speed up max 5, 7 stages, loop effects, drops all on death, rank cap 15); search summaries of a Gradius fan wiki (stage 1 fire cave, stage 5 tentacles, boss on first five stages, four front barriers), StrategyWiki and arcade-history (shield, lives dip-switch 3/4/5/7).
- Conflicts: one summary said five stages; shmups.wiki says seven. Seven is used.
- From memory: all enemy numbers and hits, points table, extra-life thresholds, shot caps, missile and double behaviour, checkpoints, stage lengths, two-player turns, default 3 lives, HUD layout.
- Project: only `WHAT_WE_HAVE.md`.
- Owner decision: the capsule meter and the lose-everything death are the trademark behaviour; kept with new slot names and a new look.
