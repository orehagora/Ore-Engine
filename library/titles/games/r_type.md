# Breakdown: R-Type (1987 arcade, single player)

Facts came from Wikipedia (R-Type page) and the shmups.wiki library and strategy pages (both answer automated reads), plus web search summaries (Giant Bomb, Arcade History, TV Tropes). Numbers marked "(memory)" could not be found. Our side comes from `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

A slow, pattern-learning side-scrolling shooter. A small ship flies right through eight stages of machine-and-flesh enemies, firing a weak rapid shot or a charged beam you release by letting go of the button. A detachable orb (the "Force") is the heart of the game: stuck to the front or back of the ship it shoots, shields and rams; sent away it fights on its own. Each stage ends in a boss with a weak point. Dying throws you back to a checkpoint with every power-up stripped. Cannot be removed: the charge-and-release beam, the indestructible orb that attaches front or back or flies free, level terrain you scrape against, memorise-the-pattern bosses, and losing power-ups on death.

## 2. Mechanics

### View and movement
- **Horizontal forced scroll**: the screen advances right on its own; the ship moves in eight directions within the screen (Wikipedia: horizontally scrolling).
- **Terrain**: walls and floors in several stages; touching terrain kills (memory).
- **Pace**: slower than other shooters of its day, built on memorising patterns (Wikipedia).
- **Ship speed**: raised by speed-up pickups, never lowered; exact steps and the number of pickups that count: (memory) (shmups.wiki).
- **Frame rate**: the arcade board runs at 55 FPS (shmups.wiki). Ours runs at 60; not a gameplay concern.

### Weapons
- **Main shot**: weak but rapid; one button (Wikipedia). Rate: (memory).
- **Beam charge**: hold fire, release to fire; size and damage scale with charge, three strengths (shmups.wiki). Full-charge time: (memory), about 1.5 s. Keep holding past full for a screen-clearing wave only in some versions; not confirmed for the arcade (search summary: it is the supercharge of a later game); skip it.
- **Missiles**: every main shot, including a charged one, also fires two homing missiles; they cannot be upgraded (shmups.wiki).
- **Force orb**: attached to the front or the back; attached it is an indestructible shield that blocks most bullets and damages anything it touches (Wikipedia). Detached it moves apart from the ship, fires on its own and the three attached weapons are not used (Wikipedia).
- **Force levels**: three levels; each extra laser crystal upgrades it, up to two upgrades (shmups.wiki). Detached: level 1 one shot forward, level 2 two forward in a V, level 3 adds one up and one down (shmups.wiki).
- **Three lasers from level 2**: counter-air (red and blue pair forward), rebound (one forward, two at 45 degrees that bounce off walls), counter-ground (two at 90 degrees running along walls); level 3 makes them last longer or longer-reaching (shmups.wiki). Lasers cannot fire while a beam charges.
- **Bit devices**: two orbiting helpers, one above and one below; invincible, block bullets, hurt enemies on contact, pass through walls; picking more up does nothing; they lag the ship slightly and catch up when it stops (shmups.wiki). With the counter-air laser equipped they fire it too.
- **Power-up carrier**: a mobile armoured unit that drops a crystal when destroyed; first crystal summons the orb, later ones upgrade it and set the laser colour (shmups.wiki).

### Flow and score
- **Lives and respawn**: death sends you back to a checkpoint with orb, bits, speed-ups and lasers removed (shmups.wiki, search summary). Starting lives and continues: (memory), 3 lives (memory).
- **Checkpoints**: a few per stage; the strategy page names one late in stage 7 before its boss (shmups.wiki); others: (memory).
- **Loop**: finishing stage 8 restarts at a higher difficulty without your orb; in the second loop enemies take more hits and fire faster, and the game is quicker (shmups.wiki).
- **Extra lives**: timing out one stage-2 boss gives a life and a big score (shmups.wiki); score thresholds: (memory).
- **Score**: points per kill, boss bonus; a stage-end tally (memory). The page's scoring section is empty.
- **UI**: score, charge gauge, lives, high score (memory). No saving (memory).

## 3. Themes and features

- A hostile alien biomechanical empire to be wiped out; tone is cold, dark, with slimy organic corridors against metal (Wikipedia: hybrid machine aliens, unsettling organic creatures).
- Settings, kinds only: open space, an organic cavity, a flying warship, a factory or recycling plant, tubes and chutes, a final base.
- Modes: one-player story run; 2 loops (shmups.wiki).
- Difficulty: fixed by loop; the home ports add options (memory).

## 4. Level layout and count

- 8 stages per loop, 16 across two loops; every stage ends in a boss; one loop takes about 17.5 minutes (shmups.wiki, Wikipedia).
- Layout style: a long scrolling corridor mixing open space and tight terrain, with enemy waves in fixed positions and times; a mid-stage set piece such as a moving wall of terrain or a large capital ship (memory).
- Stage hazards as building blocks: stationary gun nests, narrow corridors, crushing walls, falling debris chutes (shmups.wiki mentions chutes dropping debris), snake-like bodies winding across the screen.
- Progression: stage order is fixed; no stage choice; the only gate is survival with lives.
- Checkpoints: stage 7 has one (shmups.wiki); the rest: (memory).
- Never copied: the stage order, the layout or bosses' exact forms.

## 5. Everything with AI

All enemies fly fixed scripted paths (not hunting) and shoot aimed or fixed shots; they never see walls. The boss list below keeps each behaviour and gives a new body.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Small flying drones in waves | Enter from the right in a line or arc on a fixed curve; die in one hit; some drop a power-up unit; 6-10 per wave (memory) | **Spore pods** [`spore_puff`] in lines; or **wasps** [`wasp_swarm`] |
| E2 | Ground and wall gun emplacements | Fixed on floor or ceiling; fire aimed shots on a timer (memory); one to a few hits | **Turrets** [`turret`] |
| E3 | Hopping or walking ground enemies | Walk along the floor towards the ship and hop over low obstacles; shoot (memory) | **Scorpions** [`scorpion`] |
| E4 | Floating mines and drones that dive | Drift then dive at the ship's current height; explode on contact | **Hover mines** [`hover_mine`], **Saucers** [`tiny_ufo`] |
| E5 | Flesh creatures (worms, insect forms) | Follow a sine path or slither along walls; some spit round shots | **Sand worms** [`sand_worm`], **Beetles** [`giant_beetle`] |
| E6 | Power-up carrier | Armoured walker that crosses the screen once; drops a crystal when destroyed; never shoots (shmups.wiki) | **Cargo drone** [`security_drone`] with a lamp on its back |
| E7 | Detachable orb and bits (the player's) | See section 2; the player owns them; no enemy uses them | **Tether orb** [`shield_orb`, orange re-tinted] and **two sat helpers** [`lantern`] |
| E8 | Stage 1 boss (a big organic hulk) | Tail lash and a snake that fires from its mouth; weak point in the mouth; two charged beams kill (shmups.wiki) | **Stone golem** [`stone_golem`] with a lashing vine |
| E9 | Stage 2 boss | Snake circling four shafts, red segments; blue eye vulnerable only when open; can be timed out for a life (shmups.wiki) | **Wyrm** [`wyrm`] with one eye that blinks |
| E10 | Stage 3 boss (a huge warship) | Turrets, engines firing lasers, a crushing push that can force you off screen; spouts droplets; exposed eye weak point (shmups.wiki) | **Mech walker** [`mech_walker`] enlarged |
| E11 | Stage 4 boss | Three parts; weak points reachable before they separate (shmups.wiki) | **Spider queen** [`spider_queen`] splitting into three |
| E12 | Stage 5 boss | Serpents, piercing lasers, erratic orbs that bounce off walls (shmups.wiki) | **Carnivorous plant** [`carnivorous_plant`] with bouncing seeds |
| E13 | Stage 6 boss | Cube-shaped forms drop down the screen; standing by the wall lets one charged beam kill each (shmups.wiki) | **Falling crate golems** [`treasure_mimic`] |
| E14 | Stage 7 boss | Chutes drop debris and green boxes; a safe gap between chutes (shmups.wiki) | **Giant clam** [`snapping_clam`] with trash chutes |
| E15 | Stage 8 boss (the final core) | A barrier to wait out; whirlwinds and spawned "babies" on fixed timing; three whirlwinds must emerge before it can die (shmups.wiki) | **Ghost** [`ghost`] core with barrier, new model flagged |
| E16 | Second-loop enemies | Same patterns; more hits to kill and faster, denser fire (shmups.wiki) | Same replacements, tuning table |
| E17 | Enemy bullets | Fixed or aimed shots at a set speed; some weapon-stopping orbs; most blocked by the orb (Wikipedia) | **Bolts** (the sandbox bolt, 16 m/s) |

Count: 17 rows.
Behaviour-pattern groups: "scripted wave line" (E1, E4), "fixed gun" (E2), "walker" (E3), "dive" (E4), "snake path" (E5, E9), "carrier" (E6), "boss with weak point" (E8-E15).

## 6. Goals and achievements

Goal: clear all 8 stages, then loop at higher difficulty; lose when all lives are spent.

Achievement kinds (our words):
1. First kill.
2. Take the orb.
3. Fire a full-charge beam.
4. Kill a boss with one charged shot to the weak point.
5. Clear a stage without dying.
6. Clear all stages in a loop.
7. Reach the second loop.
8. Win a boss fight with the orb detached.
9. Win a boss fight with the orb attached.
10. Keep both helpers to the end of a stage.
11. Kill a boss with only the orb.
12. Die at a checkpoint and still clear the stage.
13. Use all three laser types in one run.
14. Time out a boss for a life.
15. Reach a score target.
16. Clear a stage without firing the main shot.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, logo, the ship | A new name such as "Drift Core" and a new ship (new model) |
| The orb ("Force"), bit devices, Wave Cannon name | A tether orb, two sat helpers, a "charge beam"; keep the mechanics, own names (record) |
| The aliens, bosses and all enemy names | Section 5 names |
| The eight stages, their order, shapes and boss forms | Eight new stages in the same style with our own bosses |
| Boss name list | New names |
| Story, intro and ending text | A new short story |
| Music and sounds | New music; our own sound ids |

Not-allowed list for a building agent:
- the title, ship, orb, helper and beam names and shapes;
- any enemy or boss name or design from the original;
- stage layouts and the order of the stages;
- music and jingles.

## 8. Match against what we already have

Base: the walking sim for flat motion and a locked side camera; the sandbox for bolts and data attacks. Neither base has a shooter loop, a charge shot, a fixed forced scroll or a flying player.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Forced side scroll | `cam.offset` to the side (no record uses it) | 20 | Auto-scroll camera |
| M2 Flying in 8 directions within the screen | walk movement, `mover.lock` | 20 | No gravity, screen bounds |
| M3 Terrain kills | fall out of world only; sandbox `harms` | 15 | Wall hit test |
| M4 Rapid main shot | bow arrows, bolts | 35 | Rapid fire rule |
| M5 Charge and release beam | bow draw 1.0 s to full | 35 | Hold-release shot, three charge levels |
| M6 Homing missiles | none | 0 | Seeker projectile |
| M7 Orb: attach front/back, shield, detach | none | 0 | New companion |
| M8 Orb levels and three laser kinds | none | 0 | Weapon tables |
| M9 Bit helpers | none | 0 | Two orbiting shields |
| M10 Power-up carrier and crystals | pickups exist; no weapon pickups | 25 | Drop weapon unit |
| M11 Speed-up pickups | none | 5 | Speed table |
| M12 Death strips power-ups, checkpoint respawn | death bundle; no checkpoints | 15 | Reset rule |
| M13 Lives and continues | none | 5 | Lives counter |
| M14 Loop at higher difficulty | none | 5 | Difficulty table |
| M15 Score and extra lives | counters | 10 | Score label |
| M16 Hit boxes and bullet blocking | bolt boxes, hits | 40 | Bullet vs orb |
| M17 HUD (charge gauge, lives, score) | sandbox bars, label | 25 | New layout |
| M18 Pause | pause menu | 80 | Works |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Wave drones | `spore_puff`, `wasp_swarm`; no scripted paths | 30 | Path script table |
| E2 Gun emplacements | `turret`; ranged AI | 55 | Static shooter, aimed shot |
| E3 Floor walkers | `scorpion`; hostile walk | 50 | Floor path |
| E4 Divers | `hover_mine`, `tiny_ufo`; flyers | 35 | Dive script |
| E5 Snake-path creatures | `sand_worm`, `giant_beetle` | 25 | Sine path |
| E6 Carrier | `security_drone` | 30 | Drops a unit |
| E7 Orb and helpers | `shield_orb`, `lantern` models | 15 | Behaviour new |
| E8-E15 Eight bosses | models exist (golem, wyrm, mech, queen, plant, mimic, clam, ghost) | 30 | Boss scripts with weak points, phases (code has no phases) |
| E16 Loop tuning | data per creature | 50 | Multipliers |
| E17 Bullets | creature bolts | 75 | Bolts exist; fix speed table |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 8 stages, loop | level chain | 35 | Chained records |
| F2 Scripted-wave stage layout | fixed level items | 20 | Timed spawn script |
| F3 Terrain corridors | level pieces (cliff, walls, tunnel wall) | 60 | Tile into corridors |
| F4 TV picture fit | 276 x 191 | 85 | Fits |
| F5 Sound | shoot, projectile_hit, explosion, boss_roar | 65 | Charge sound new |
| F6 Achievements | data lists | 50 | Beam, boss counters |
| F7 Auto-player | A* walker | 5 | New shooter bot |
| F8 Player ship | none | 0 | New model |

Counts: mechanics 18 + AI 10 + features 8 = 36 rows. At 80 or more: 2 of 36 (6%): M18 pause, F4 picture fit.

## 9. To build (everything under 80)

### Code
1. Shooter core: forced scroll, free flight, terrain kill, rapid shot, charge beam, bullet blocking: M1-M5, M16.
2. Tether orb and helpers with weapon tables and the three laser kinds, missiles: M6-M9.
3. Scripted wave spawner, scripted enemy paths and boss scripts with weak points and phases: E1-E15, F2.
4. Lives, checkpoints, power-up loss, loop tuning, extra lives: M10-M15, E16.
5. HUD, score, achievements, shooter auto-player: M17, F6, F7.

### Model / art
- Player ship, tether orb recolour, helper models.
- Eight stage dressings with terrain pieces, a capital-ship backdrop.
- Final core boss (new model).
- Original music and charge sound.
- picture wanted: a side view frame at 276 x 191 with ship, orb, a wave and a boss weak point.

## 10. Not verified

- Looked up: Wikipedia (8 stages, boss at end of each, weak rapid main gun, beam charged by holding, Force attached or detached, indestructible when attached, scrolling); shmups.wiki library and strategy pages (loop and 17.5 minute length, 55 FPS, Force levels and lasers, bits, speed-up, missiles, death resets, stage 7 checkpoint, boss behaviour list, second loop changes); search summaries (laser kinds, the detail about overcharge being from a later game).
- Still from memory: full-charge time, starting lives, extend scores, scoring rules, checkpoint count, wave sizes, enemy health, ship speed steps, power-up carrier spawn rule, run length per stage.
- Edition note: the supercharge screen-clearing wave belongs to a later sequel; left out.
- Flag for the owner: the orb and charge beam are the game's signature gimmick; mechanics kept, look and names changed. The final boss has no WHAT_WE_HAVE model that fits; a new one is flagged.
- Scores from WHAT_WE_HAVE only; no shooter loop exists in either base.
