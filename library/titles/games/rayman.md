# Breakdown: Rayman (1995, single player, side-scrolling platformer; PlayStation/Saturn/DOS/Jaguar original)

Facts looked up through web-search summaries and page reads (Wikipedia, RayWiki, Sega Retro and Fard wiki as quoted in search results, a Boss-guide listing); several sites refused automated reads, so a lot is marked "(memory)".
Edition: the 1995 first game only. Later games (helicopter-hair rework, 3D, Rabbids) are not covered.

## 1. Core idea

A 2D side-scrolling platformer in colourful hand-drawn worlds. A limbless hero runs, jumps, hangs from ledges, swings from rings and
throws a detached fist at enemies. Each level hides cages of captive helpers; freeing them all (first five worlds) opens the last
world. Collectibles (blue sparks) pay for extra lives and bonus rooms. One boss ends each world. What cannot go: the thrown fist,
the hair-propeller glide, cages as the progress gate, and the one-world-one-boss rhythm.

## 2. Mechanics

- **Camera**: side-scrolling, 2D plane, screen follows the hero. No 3D turn.
- **Run and jump**: walk, run (earned late, over halfway through the game: looked up), jump; no double jump. The hero cannot swim, bounce on enemy heads or wall-jump (looked up).
- **Fist**: telescopic fist flies forward and returns; early on it is short and slow. A golden-fist pick-up makes it stronger; a speed pick-up makes it faster. Charging for distance (memory).
- **Hang and grab**: hang from platform edges; grab flying rings and swing. Permanent powers are granted by a fairy NPC at set points.
- **Glide**: hair spun as a propeller to slow descent (memory: first game has the glide; a temporary flight potion lets him fly for a stretch).
- **Health**: 3 hit points at the start of each life, raised up to 5 by pick-ups.
- **Lives**: 5 lives; losing all means loading a save or restarting.
- **Collectibles**: blue sparks; 100 give an extra life. Losing a life drops the collected count. Spark cost for a bonus room: 10 (search summary, unconfirmed).
- **Cages**: 6 hidden in each of the 17 main levels = 102 in total (looked up: a PlayStation review gives 102 and 17 levels, matching Wikipedia's six per level; the earlier "conflict" was a misreading). Freeing all of worlds 1-5 opens the last world (confirmed). Each cage is opened by hitting it with the fist.
- **Bonus rooms**: a hidden magician NPC opens a timed room giving sparks or an extra life if finished in time.
- **Hazards**: spikes, water, falling, enemy and boss hits (memory for the exact list).
- **Checkpoints**: a photographer NPC acts as a respawn point (memory).
- **Save**: save files and a level-select style world map exist; the PlayStation game also gave passwords and a memory-card save (looked up: reviews); save points are far apart (looked up: criticised).
- **Power order from the fairy**: The hero starts with only a grimace that scares some pests; permanent powers arrive in a set order from a fairy NPC at one-time visits: telescopic fist, hanging from ledges, a grabbing fist for rings, the hair helicopter, and last the run (looked up in a review; sources disagree on the first steps).
- **Temporary powers**: A friend NPC may give a one-level power: a seed that grows plant platforms, a steerable super helicopter, a firefly that lights dark caves, and small blue elves that shrink the hero through narrow passages (looked up).
- **Invincibility after a hit**: A short blink after damage lets the player run past enemies (looked up); the blink lasts about 2 s (memory).
- **Instant kills**: Spike beds, bottomless falls and some water edges kill at once whatever the health (looked up: instant-kill spikes and falls).
- **Health pick-ups**: Small energy items restore health points and can raise the maximum; health starts at 3 each life (looked up: 3, raised by extra energy points).
- **Fist range and charge**: The fist can be held to fly further, flies straight or at a slant, can be thrown while ducking to hit low enemies, and comes back to the hand; it breaks cages and presses switches (looked up that ducking-and-throwing works; the rest memory).
- **Moving and vanishing platforms**: Small platforms that sink, crumble or vanish after a second, floating platforms on set paths, springy leaves and bouncing mushrooms (looked up: pixel-perfect jumps on small vanishing platforms; the rest memory).
- **Rideable friend**: After a boss fight a mosquito friend can carry the hero over a stretch (looked up).
- **Extra-life trophies**: Hero-shaped trophies hidden in levels and bonus rooms give a life (looked up).
- **Continues and game over**: Out of lives shows a game-over screen with a few continues; cheat codes exist, ours do not (memory: 3-10 continues).
- **Ropes and vines**: Ropes and climbable vines on some levels move the hero up and down without the fist (memory).
- **Level exit**: A sign or a gate at the right-hand end ends a level; a world ends with a boss fight (memory).

## 3. Themes and features

- Six worlds in order: forest, musical-instrument land, mountains, giant-stationery city, scorpion caves, candy castle (final).
- Whimsical, saturated, hand-painted look; music changes per world.
- Bonus rooms, hidden cages behind secret routes, helper NPCs.
- Boss per world; the final one has a rope-and-fireball fight where the fist is taken away.

## 4. Level layout and count

- Six worlds; 18 levels on the PlayStation edition: 17 main levels (6 cages each) and one last-world level that holds the final fight (looked up: a PlayStation review). Bonus levels sit behind hidden magicians in some stages, at least five.
- Worlds are played in a fixed order on a map; the last world needs all cages of worlds 1-5.
- Levels are one long side-scrolling stretch with branches; cages sit on side routes and above hazards. Typical run 3-8 minutes a level (memory); the whole game is about 3 hours for a first run (a game-database page, unconfirmed).
- Order: world, levels in sequence, then a boss level that ends the world.
- Do not copy any level layout: use our own with these rules and counts.

## 5. Everything with AI

Health class: light = one fist hit, medium = 2-3 hits, boss = a long bar. All boss and enemy specifics beyond the boss list are memory unless stated.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Small bouncing/walking pests (several kinds) | Patrol a floor stretch, turn at edges, touch hurts (1 point); light health. (memory) | **Capling** [`mushroom_walker`] |
| A2 | Hunters that throw spears or shoot from a spot | Stand, throw a fixed arc when the hero is in a horizontal range; light health. (memory) | **Ledge goblin** [`goblin`] with sling |
| A3 | Flying enemies (bee-like, bats) | Hover, dive or sweep side to side; touch hurts; light health. (memory) | **Fire sprite** [`fire_sprite`] |
| A4 | Ceiling or hanging enemies | Hang, drop or swing when the hero passes under. (memory) | **Rafter spider** [`spider`] |
| A5 | Large heavy walkers | Slow, 2-3 hits to defeat, tough; shove on touch. (memory) | **Stone lump** [`stone_golem`] |
| A6 | Fixed turrets and thorn plants | Static; shoot or spike in pulses. (memory) | **Plant spitter** [`carnivorous_plant`] |
| A7 | Boss 1: giant mosquito, two fights | First fight: stinging proboscis; second: also spits spiky fruit. A smaller version precedes it. Dies in a fixed number of fist hits. | **Giant wasp** [`wasp_swarm`], one big, re-tinted |
| A8 | Boss 2: horn player in the instrument world | Blows explosive "wrong notes": 1-3 bombs that burst in 8 directions. | **Bell juggler** [`hover_mine`] throws bursting bells |
| A9 | Boss 3: stone-hatted giant | Thumps the ground constantly; sends smaller stone creatures. | **Rock bully** [`yeti`] with stone adds |
| A10 | Boss 4: space-themed woman with rolling pin, two stages (pirate-themed stage, space-themed stage) | Swings a rolling pin, flings knives out of it. | **Crate matron** [`armoured_ogre`] with a rolling log |
| A11 | Boss 5: scorpion | Claws and a tail that fires a homing laser. | **Dune scorpion** [`scorpion`] |
| A12 | Final boss: masked dark wizard | Hangs the hero's fist out of reach on a rope; fireballs; two fire pillars trap the hero. | **Void abbot** [`wraith`] |
| A14 | Chase sequences (a boss or a rolling hazard chases the hero through a level) | Boss moves right at the hero's speed through a scrolling lane; contact is damage; the hero cannot hurt it yet; the lane has jumps and pits (looked up: two bosses chase before their real fight) | A **runaway log** [`hover_mine`] and a chasing [`armoured_ogre`] |
| A15 | Water and pit leapers | Jump out of water or a pit on a timer or when the hero is within about 4 m, return, touch hurts (memory) | **Cave jumper** [`crab`] |
| A16 | Armoured or shielded foes | Fist bounces off the front; the hero must jump over or hit from behind or after a vulnerable opening; 2 hits (memory) | **Plate beetle** [`giant_beetle`] |
| A17 | Chargers and rolling pests | Notice the hero in range (about 6 m), accelerate in a straight line, turn only at walls (memory) | **Rock rat** [`rat`] |
| A18 | Wall and ceiling spitters | Fixed; spit a slow arc every 2-3 s in the hero's direction (memory) | `turret` with a plant skin |
| A19 | Hoppers | Hop toward the hero in fixed jumps, pausing between; touch hurts (memory) | **Spore hopper** [`spore_puff`] |
| A20 | Swinging and rotating hazards | Not creatures: spiked balls on chains, saws on rails, fire jets in pulses; fixed timing, 1 point or instant kill (memory) | Prop `spike_ball_swing` with `harms` |
| A21 | Friendly mount | A mosquito-like friend flies the hero over a gap on a fixed path while the hero steers up and down (looked up for existence) | **Moth rider** [`bat`], tinted |
| A22 | Mini-boss at world ends in some worlds (smaller version before the real one) | Same attack set as its boss but one pattern and half health (looked up for the first world) | Smaller copy of each boss model |
| A13 | Helper NPCs (fairy, magician, photographer, caged helpers) | Give powers, open bonus rooms, set checkpoint, vanish when freed. | New model: small glowing bellkeeper, reuse `h_mascot` |

## 6. Goals and achievements

Free all cages in worlds 1-5, reach the last world, beat the final boss. Lose: out of lives.

Achievement kinds: first fist throw; first glide; 100 sparks; first extra life; first cage freed; all cages in one level; all in one world; defeat each of six boss kinds (6); finish a level without being hit; finish a bonus room; reach each world; find a secret route; beat the game; finish with no lives lost.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The hero, his name, look and limbless body | A new hero: our own mascot actor, `h_mascot`, with a detachable orb "ping fist" |
| Little caged helpers and the fairy, the magician, the photographer | New helpers: bellkeepers, a lantern monk, a seed collector (new models) |
| World names, boss names, level names | New names in the record's own wording |
| Specific levels, their layouts and cage placements | Newly drawn layouts built to the counts in section 4 |
| Music, level themes and bosses' songs | Our own tracks; the game's own `music_walk` loops until new ones exist |
| Story (stolen helpers, dark wizard) | Our own plot |
| Enemy designs (mosquito, scorpion, etc.) | Table in section 5 |

Not-allowed list for a building agent: no copied level layout, no hero, no boss or enemy design, no names, no tune, no story beat.

## 8. Match against what we already have

Base it would run on: **walking sim** (fixed level, third-person fixed camera with `mover.lock` to one axis, no enemies/health), borrowing creature AI from the sandbox.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Side-scroll camera | `cam.offset` to the side + `mover.lock` "z" (no record uses it) | 30 | Needs bounds and look-ahead |
| M2 Run and jump | walking-sim mover (4 m/s, jump 1 m) | 60 | Tune jump height, add run; no coyote time |
| M3 Throwable returning fist | sandbox `bow.cpp` arrows (3D, first person) | 10 | New projectile that flies out and returns |
| M4 Glide | none | 0 | New: hold jump slows fall |
| M5 Ledge hang | ladders `climb` block, sandbox only | 5 | New grab state |
| M6 Swing from rings | none | 0 | New pendulum |
| M7 Health 3-5 and lives 5 | sandbox 20 hearts, `survival.cpp` | 25 | Move health into the walking sim |
| M8 Spark counter, 100 = extra life | walking-sim pickups, text label | 25 | Counter on the one label |
| M9 Cages gate the last world | gates found, `next` chain | 20 | New breakable cage object and tally |
| M10 Timed power-ups | none | 5 | New |
| M11 Hazards | lava `harms` (sandbox only), `spike_trap` prop | 20 | Damage zones in fixed levels |
| M12 Checkpoint respawn | `checkpoint_flag` model, fall respawn to last floor | 10 | Respawn point rule |
| M13 Bonus room timer | none | 10 | New |
| M14 Water | flowing water sandbox only | 20 | Swim level |
| M15 Moving or bouncing platforms | `spring_pad`, `platform_floating` models only | 5 | New movers |
| M16 World chain and save | `next` chain, `levels.json` | 40 | Add a world map |
| M17 Power order from the fairy | `levels.json` flags | 20 | Unlock flags per level |
| M18 Temporary powers | none | 5 | One-level modifiers |
| M19 Invincibility blink | none | 10 | Timer after hurt |
| M20 Instant kills | `harms`, 8 m fall respawn | 25 | Kill zones |
| M21 Health pick-ups | pickups, hearts | 30 | Heal on touch |
| M22 Fist range, charge, duck throw | none | 5 | With M3 |
| M23 Vanishing and moving platforms | `platform_floating` model | 5 | New movers |
| M24 Rideable friend | none | 0 | New |
| M25 Extra-life trophies | pickups | 30 | Counter rule |
| M26 Continues and game over | `game_over` sound | 10 | Game state |
| M27 Ropes and vines | `climb` block ladders | 15 | Walking-sim climb |
| M28 Level exit sign | goal and LEVEL CLEAR | 85 | `goal_arch` |
| M29 Passwords and memory save | `levels.json` | 40 | Level number only |
| M30 No swim, bounce, wall-jump rules | walking-sim mover | 85 | Nothing to build |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Patrol pest | creature wander, sandbox hostile | 30 | Edge-turn patrol; wander exists only |
| A2 Thrower | ranged creature bolts | 30 | Bolts hurt only the player: ok; sandbox only |
| A3 Flyer | sandbox dragon only | 15 | Flight patterns |
| A4 Ceiling dropper | none | 10 | New |
| A5 Heavy walker | hostile melee | 30 | Move to walking sim |
| A6 Static shooter | ranged, `turret` | 35 | Place in a level |
| A7 Boss mosquito | `_boss` data attacks (unused) | 20 | Needs 2D patterns |
| A8 Bomb boss | area attack `shape: area` | 20 | Projectile bursts in 8 directions |
| A9 Stomp boss | boss slam attack | 25 | Summon adds |
| A10 Rolling-pin boss | ranged + area | 20 | |
| A11 Scorpion boss | ranged bolts | 25 | Homing laser missing |
| A12 Final boss | none | 10 | Theft of the fist, fire pillars |
| A13 Helper NPCs | villagers (stroll), trade list | 25 | Talk/power-give new |
| A14 Chase sequences | none | 5 | Scrolling hazard |
| A15 Leapers | none | 10 | Timed jump |
| A16 Armoured foes | `giant_beetle` model | 15 | Direction-based damage |
| A17 Chargers | hostile melee | 35 | Straight rush |
| A18 Spitters | ranged, `turret` | 35 | Place in a level |
| A19 Hoppers | slime hop motion set | 40 | Hop toward target |
| A20 Swing and rotate hazards | `spike_ball_swing` model, `harms` | 10 | Timed motion |
| A21 Mount | none | 0 | New |
| A22 Mini-boss | `_boss` data attacks | 20 | Copy of boss at half size |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 PS1 renderer on a flat world | `core/ps1.cpp` | 80 | Side view works |
| F2 Sound effects | `assets/sounds` (coin, gem, powerup, door, level_clear) | 80 | |
| F3 Menu and loading | `game.cpp _menu` | 80 | |
| F4 Six worlds of 3-4 levels | `next` chain, no record uses it | 40 | Data for 20+ levels |
| F5 Long side stretch levels with branches | fixed `items` | 40 | Editor |
| F6 Boss bar HUD | sandbox boss bar | 40 | |
| F7 Achievements | `achievements.cpp` data lists | 60 | Needs new counters |
| F8 Level editor | `level_edit` | 50 | Add triggers, cages |
| F9 Auto-player | walking-sim bot | 10 | Doesn't know enemies |
| F10 Music per world | two loops | 25 | |

Counts: mechanics 30 + AI 22 + features 10 = 62 rows; at 80 or more: 5 of 62 (8%) (F1, F2, F3, M28, M30).

## 9. To build (everything under 80)

Code
1. Combat in the walking sim: health, lives, hurt flash, enemy touch damage (lifts M7, A1-A6, A13).
2. Returning projectile fist, with charge and power-up (M3, M10, A7-A12).
3. Enemy patrol/turn-at-edge, flyer, dropper (A1-A4).
4. Platforming kit: glide, ledge hang, ring swing, moving platforms, springs (M4, M5, M6, M15).
5. Cages, counters and extra-life rule, world map gate (M8, M9, M16).
6. Boss patterns (A7-A12).
7. Checkpoints, timed bonus rooms, hazards (M11-M13).
8. Bot that fights and jumps (F9).
9. Hazards and platforms: kill zones, vanishing and moving platforms, swinging hazards, ropes (M20, M23, M27, A20).
10. Power unlocks and temporary powers; invincibility; health pick-ups; continues (M17, M18, M19, M21, M25, M26).
11. Chase lane, mount ride, mini-boss variants (A14, A21, A22).
12. More enemy behaviours: leaper, armoured, charger, spitter, hopper (A15-A19).

Model / art
- New hero with fist orb, bellkeeper helpers (A13), a lurker boss set, level art for six themes.
- picture wanted: one concept sheet of our new hero with the detachable fist.

## 10. Not verified

Looked up: Wikipedia (platforms, 6 cages per level, 5 lives, Tings, the final world), search summaries quoting RayWiki, Sega Retro, Fard wiki and a boss guide (health 3-5, bosses and patterns, cage conflict, bonus rooms).
Still from memory: run unlock, glide detail, level count of about 24, exact enemy lists, hazards, checkpoint photographer, save details, run length, charge distance.
Resolved in the deepening pass: 6 cages in each of 17 main levels = 102; 18 levels in six worlds on PlayStation (a PlayStation review at Push Square). Edition note: the PC and later releases add extra levels (Wikipedia mentions 124 extra levels in the 30th Anniversary Edition); not covered here.
Also looked up: Wikipedia again (5 lives, tings, six cages a level, magician bonus rooms), search summaries quoting RayWiki on the power order and hit points, Push Square review (temporary powers, no swim, passwords, 3 health). RayWiki, Sega Retro and TV Tropes refused direct reads. Enemy lists beyond the bosses and the counts for continues, invincibility time and moving-platform kinds stay from memory.
Our project: only WHAT_WE_HAVE was read; no code opened.
Owner call: the thrown fist and glide are the trademark gimmicks; mechanics kept, looks changed.
