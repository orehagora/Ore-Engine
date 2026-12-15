# Breakdown: Limbo (2010, single player, original release)

Facts looked up on Wikipedia and web-search summaries of a game database, a design analysis and a walkthrough
(fan wikis that block automated reads were not opened). Our side comes from `WHAT_WE_HAVE.md`.

## 1. Core idea

A silent side-view puzzle platformer in grey, grain and fog. A small boy walks right through a forest and then a
broken city and machinery, killed by traps he cannot see until they hit; you learn by dying (a retry is instant at
the last checkpoint) and each death is gory but the screen is abstract. Puzzles come from physics: push and pull
boxes, swing on ropes, use a carcass or trap as a tool, and in the later parts flip gravity and ride magnets. What
cannot be removed: only move, jump and grab; physics objects as the puzzle language; trial and death; no text, no
music score, no HUD; a single run without a break.

## 2. Mechanics

### Camera and view
- **Side-on camera**: follows the boy sideways with some look-ahead; scenes shown in a deep foreground, middle and background (memory for exact framing).
- **Look**: greyscale, film grain, soft focus and fog; backgrounds blurred.

### Movement
- **Walk, run**: left and right (run speed about as walk, memory).
- **Jump**: fixed-height jump; the boy cannot hold a breath long in water (about 2 seconds per a reviewer; memory beyond that).
- **Climb**: ladders and ropes up and down; short ledges climbed automatically.
- **Grab, push, pull**: hold one button to grab an object or a ledge and drag it.
- **Swimming**: the boy swims at the surface; underwater he drowns quickly.

### Physics and puzzle
- **Rigid-body physics**: boxes, planks, a carcass, buoyant crates, swinging chains move with weight.
- **Hidden traps**: bear traps on the forest floor; darts; hidden pits; triggers appear only when hit.
- **Reusable traps**: a trap can be used as a tool (snare a carcass to free a branch).
- **Worm on the head**: a glowing worm attaches and forces the boy to walk one way until it is removed (killed), the controls reversed.
- **Machines**: buzz-saws, sliding gears, cranes, pistons, electric floors, electromagnets.
- **Gravity switch**: levers flip the direction of gravity for the boy and objects for a while.
- **Water and weight**: floating, flooding and drainage puzzles; later areas are flooded.
- **Checkpoints**: automatic; death returns you to the last one at once; unlimited.
- **No death count shown** (an achievement counts deaths).

### UI
- **None**: no HUD. A level-select menu by chapter.
- **Gore filter**: optional black-out of deaths with sound on (console option).
- **Sound**: ambient effects only, no score; the audio runs 19:40 over six tracks per Wikipedia.

## 3. Themes and features

- A dark forest with a spider, a hunting-party of other children, huts and traps.
- A dead city: hotel-like sign, rooftops, factory, broken lifts.
- A machine area: gears, magnets, gravity levers, flooded rooms.
- Tone: lonely, wordless, nightmare logic.
- Hidden eggs and an achievement for finishing with 5 or fewer deaths.
- Length about 2-5 hours (Wikipedia).

## 4. Level layout and count

- Layout style: one long left-to-right line broken into short "set pieces", each a single puzzle or hazard room that fills a few screens; vertical bits through ladders; each ends by walking off screen into the next with no loading. 24 chapters according to one database; Wikipedia does not give a count (so memory-level).
- Progression: forest (traps, spider, other children) then city (industrial, flooded, sawmill) then machine rooms (gravity, magnets) then an ending. The order is fixed.
- Run length: 2-5 hours.
- Secrets: hidden eggs per chapter (number not found, memory).
- Never copied: any specific puzzle chain or room.

## 5. Everything with AI

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Giant spider (early chase) | Chases the boy through the forest; stabs with leg points; its legs can be cut by a trap, later trapped in a bear trap; heavy; one-hit death on the boy. | **Spider queen** [`spider_queen`] retinted pale, or **scorpion** [`scorpion`] on stilts; keep the stab, trap rules. |
| E2 | Hunter children with traps and darts | Appear in groups, throw spears and trigger traps; flee or climb; die easily; hostile on sight within a screen. | **Goblin** [`goblin`] with a spear; hunting pack. |
| E3 | Glowing brain worm | A small slug that creeps and, on contact, takes control: forced walking direction; killed by a physical jump on it. | **Slime** [`slime`] small, glowing green. |
| E4 | Mechanical hazards (saws, pistons, electric floor) | Cycles with fixed timing; touching kills. | **Whirl disc** (new), **electric plate** (new). |
| E5 | Strangers in the machine area (a shadow figure at the ends) | Scripted appearance, flees. | **Ghost** [`ghost`]. |
| E6 | Dead and hanging figures, ambient | Static decor, some dropped by a trap. | **Scarecrow** [`scarecrow`]. |
| E7 | Insects and ambient creatures (flies, eggs) | Ambient background motion. | **Bird** [`bird`]. |

Boss pattern coverage: chase set piece, trap-assisted kill; there are no health-bar bosses.

## 6. Goals and achievements

- Win: reach the end; Lose: none; die and retry.
- Achievement kinds: 1 first death; 2 finish the forest; 3 finish the city; 4 finish the game; 5 finish with 5 or fewer deaths; 6 find the first hidden egg; 7 find n eggs; 8 find all eggs; 9 kill the spider; 10 release a trapped branch; 11 free yourself of a worm; 12 flip gravity for the first time; 13 swim without drowning the first time; 14 finish in one sitting; 15 finish with no deaths in one chapter; 16 push a box over a pit; 17 open the secret room; 18 finish in under 90 minutes.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The boy and the lost sister story | A different small wordless hero from `h_critter` or `s_pupil` |
| The spider, the hunter children, the worm | Per section 5 |
| Every specific puzzle chain and the order of set pieces | New puzzles from the rule set |
| The monochrome fog look, the grain, the title treatment | Our PS1 look; a different colour grade |
| The ambient soundtrack | Our own ambience |
| Level names, secret egg locations | New |

Not allowed for a building agent: any original puzzle layout, the hotel sign style, the sister story, the spider
design, the soundtrack, the title.

## 8. Match against what we already have

Base: the walking sim for fixed levels and side camera; no rigid bodies, no death, no hazards.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Side camera | `cam.offset`, `mover.lock` | 55 | Data plus look-ahead |
| M2 Fog and grain look | PS1 fog | 40 | Greys and grain pass |
| M3 Walk | mover | 80 | Speed |
| M4 Jump | mover | 80 | Height |
| M5 Climb ladders and ropes | `_on_ladder` (sandbox) | 35 | Move to walking sim |
| M6 Grab, push, pull | none | 0 | Contact drag |
| M7 Swim and drown | water slow | 15 | Breath timer |
| M8 Rigid-body physics | none | 0 | Boxes, ropes, buoyancy |
| M9 Hidden traps | none | 5 | Triggered kill |
| M10 Reusable trap as tool | none | 0 | Physics link |
| M11 Worm control reversal | none | 0 | Input flip |
| M12 Machines on cycles | none | 5 | Timed movers |
| M13 Gravity switch | none | 0 | Per-level gravity |
| M14 Checkpoints and instant retry | bed, `_wake` | 20 | Auto checkpoint |
| M15 Death by touch | `harms` | 25 | One-hit kill |
| M16 No HUD | text label | 80 | Switch off |
| M17 Sound set | `footstep`, ambience | 60 | Add water, machine sounds |
| M18 Level select | none | 10 | Menu |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Spider chase | `spider_queen` chase | 45 | Stab, trap-kill, cut legs |
| E2 Hunters | `goblin`, ranged | 50 | Spear, traps |
| E3 Worm | `slime` | 30 | Contact takeover |
| E4 Hazard machines | none | 5 | Cycles |
| E5 Shadow figure | `ghost` | 40 | Scripted |
| E6 Hanging figures | `scarecrow` prop | 70 | Hang from rope |
| E7 Ambient insects | `bird` | 60 | |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Linear side level | fixed level | 55 | Level editor |
| F2 Forest set | `tree_dead`, `fence_segment` | 70 | Fog, dark tint |
| F3 City and factory set | `skyscraper_segment`, `pipe_run` | 65 | Add sign, saws |
| F4 Flooded rooms | water | 20 | Rising water |
| F5 Hidden eggs | pickups | 60 | Hidden items |
| F6 Achievements | `achievements.cpp` | 75 | New list |

**Counts:** 18 mechanics, 7 AI things, 6 features = 31 rows. At 80 or more: 3 of 31 (10%: M3, M4, M16).

## 9. To build (everything under 80)

### Code
1. **Rigid-body physics** (boxes, planks, ropes, buoyancy) and grab, push, pull (M6, M8, M10, M7, M13).
2. **Death on touch and instant checkpoint retry** (M14, M15, M9, F4).
3. **Timed machines and traps** (M12, E4).
4. **Climb and swim in the walking sim** (M5, M7).
5. **Gravity switch and magnets** (M13).
6. **Chase set pieces and worm takeover** (E1, E2, E3, M11).
7. **Level select and hidden-item eggs** (M18, F5).
8. **Grain and fog grade** (M2).

### Model / art
- Small wordless hero, pale spider, cycle machines, rope and sign props (F3).
- picture wanted: a foggy forest edge with a trap, for the grade.

## 10. Not verified

- Looked up: Wikipedia (controls, hazards, spider rules, boys with darts, worm effect, 2-5 hour length, restart rule, achievements for eggs and five or fewer deaths, audio duration, release); a game database summary (24 chapters); a review summary (about two seconds of breath).
- The slug is not in the Wikipedia text; its description comes from the database summary and memory.
- Still from memory: run speed, egg count, level-by-level order, camera framing, machine list, ending.
- Edition: original 2010 release; no other version.
- Our project: only WHAT_WE_HAVE read.
- Owner decision: the wordless side-scroller with physics is the trademark; kept.
