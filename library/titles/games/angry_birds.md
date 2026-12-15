# Breakdown: Angry Birds (2009, the first game, single player, side view)

Facts: Wikipedia ("Angry Birds (video game)"), Wikibooks ("Angry Birds/How to Play"), web-search summaries of fan wikis (the big fan wiki refuses automated reads). Anything not found is marked "(memory)".
Our side: `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

A fixed side-on screen: a catapult on the left, a stack of blocks on the right with targets hidden inside it. You drag back, aim along a shown arc, let go, and the launched critter flies, hits the stack and brings it down. A level gives a small, fixed queue of shots and some of them have a tap ability in mid-air. You win when every target is gone; leftover shots add score. Three stars are given per level. Take away the real physics (stacks that wobble, slide and topple), the limited shot queue, or the aim-and-release feel and it stops being this game.

## 2. Mechanics

**Camera and view**
- **Fixed side view**: one flat 2D scene; the screen can scroll and zoom out to show the whole stack and the launcher (pinch zoom and a trajectory line were added late in development, per Wikipedia).
- **HUD**: score at the top, a pause button, a count of shots waiting beside the launcher.

**Movement and aiming**
- **Slingshot aim**: press on the launched critter, drag back and down, release. Drag length sets speed, drag angle sets direction. Maximum pull length is fixed (memory).
- **Trajectory preview**: a dotted arc of the first part of the flight (added in polish, per Wikipedia); its length is a few dots only (memory).
- **Flight**: free ballistic arc under gravity; the critter keeps rolling and sliding on the ground after landing until it stops or leaves the screen (memory).

**Combat**
- **Impact damage**: damage depends on how hard a thing is hit, so a fast hit hurts more than a slow one; the physics engine is Box2D (Wikipedia). Exact formula (memory).
- **Block materials**: three main kinds, wood, glass and stone (Wikibooks). Glass breaks easiest, then wood, then stone (memory). Each kind breaks in stages: it cracks and then shatters (memory).
- **Special blocks**: explosive crates and loose rocks appear in some stages (Wikibooks).
- **Tap abilities**: each critter kind has its own tap while flying (see section 5, B1-B7). One use per flight.
- **Collapse kills**: a target also dies when a block falls on it or when it falls from a height (Wikipedia: crushing).

**Resources and scoring**
- **Shot queue**: every level has a fixed number, kind and order of critters (Wikibooks); 3-5 shots is usual (memory).
- **Points**: points for each target killed, for each block broken (by material) and a large bonus for each unused critter (Wikibooks). Point values (memory).
- **Stars**: 1 to 3 per level. Wikipedia says the rating depends on how many birds are used; Wikibooks says on score. Treat as score bands per level, with thresholds set in each level's data (memory).
- **Bonus content**: hidden golden items unlock bonus stages (Wikipedia); a helper that clears a stuck level once per hour (Wikipedia, "Mighty Eagle", a later addition); complete clears give a feather.

**World rules**
- **Level order**: levels unlock in order; later levels open when the earlier ones are cleared (memory).
- **Retry**: a level can be restarted any number of times at no cost.
- **Lose**: out of shots with a target alive = failed, retry.

**Saving and UI**
- **Progress**: stars per level and the level reached are saved (memory).
- **Sound**: short cartoon sounds for launch, wood, glass, stone, target pop; a simple tune (memory).

## 3. Themes and features

- Tone: comic, light, loud; destruction is the reward.
- Chapters are skinned by a backdrop theme; the first game had three chapters (Wikipedia: 21 levels each).
- One mode: level by level; a "demolish everything" replay mode came later (Wikipedia: Total Destruction).
- No story beyond the premise.

## 4. Level layout and count

- Launch point on the left; the stack stands on flat ground to the right; some levels add hills, ledges or floating platforms; the ground ends at both screen ends.
- Count: 63 levels at release, 3 chapters of 21 (Wikipedia).
- A level is built from three block materials plus targets, sized to fit about 2 screens wide (memory).
- Pacing: the first 5-7 levels use only the plain critter and one structure; a new critter kind appears in a new chapter run and is taught in a level where it is the obvious tool (memory).
- Run length: 1-3 minutes a level; a full playthrough 2-3 hours (memory).
- Gate: clear a level to open the next; stars never gate (memory).

## 5. Everything with AI

The critters are the player's ammunition and have no AI; they are listed because they carry mechanics. The targets do not think: they only stand, take damage and die.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| B1 | Plain red-type critter | Launched, no tap ability; normal weight and damage | **Burrow rat** [`rat`]: low pear-shaped body, plain shot. |
| B2 | Blue triple critter | Tap splits it into three small copies spread in a fan; each is weak against stone and good against glass (Wikibooks, search summary) | **Wasp trio** [`wasp_swarm`]: three giant wasps; tap fans them out. |
| B3 | Yellow speed critter | Tap gives a burst of forward speed; strong against wood (search summary) | **Ember sprite** [`fire_sprite`]: tap dashes forward. |
| B4 | Black bomb critter | Tap (or a timed delay after the first hit) makes it explode and push everything away (search summary) | **Mine drifter** [`hover_mine`]: tap detonates. |
| B5 | White egg-dropper | Tap drops a bomb straight down and the critter shoots upward (Wikibooks: drops an explosive egg) | **Dust ghost** [`ghost`]: tap drops a spore bomb below it. New small model for the bomb. |
| B6 | Boomerang critter | Tap turns it back on a curve and flies back toward the launcher (Wikibooks: boomerangs) | **Cave bat** [`bat`]: tap curves it back. |
| B7 | Big heavy brother critter | No tap; much heavier and hits harder than the plain one (Wikibooks) | **Stone roller** [`boulder_round`]: huge rock ball, no tap. |
| P1 | Small pig | Target; stands on a block or the ground; dies on a hit, a fall or a block landing on it; lowest health; weak (search summary) | **Bog slime, small** [`slime`], recoloured purple: wobbly drop. |
| P2 | Medium pig | Same, more health (search summary) | **Spore puff** [`spore_puff`]: squat warty puffball. |
| P3 | Large pig | Same, most health of the plain targets; bigger hit box (search summary) | **Reef crab** [`crab`]: wide flat shell. |
| P4 | Helmet pig | Medium pig wearing a hard helmet that must be broken first, then dies as P2 (search summary) | **Clam guard** [`snapping_clam`]: heavy thick clam. |
| P5 | King pig | Largest target, the highest health of all (search summary); appears in some levels as the main target | **Chest brute** [`treasure_mimic`]: chest monster; the boss target. |
| X1 | Wood, glass, stone blocks | Passive blocks with health by material; break in stages; can slide, fall and push | blocks from `crate`, `stone_wall_segment` and glass panes [`crate`, `stone_block_wall` texture, `glass` texture]. |
| X2 | Explosive crate | Block that explodes when hit hard or by another blast, hurting everything near | **Powder keg** [`barrel`]. |

Ally: none. The "stuck-level helper" is cut.

Patterns used: thrown ammunition with one tap each (B1-B7); stationary targets by size (P1-P5); passive blocks (X1, X2).

## 6. Goals and achievements

- Goal: kill every target with the shots you have. Win = all targets dead. Lose = no shots left and a target alive.
- Achievements: clear level 1; clear 7 levels; clear 21 levels; clear all 63; get 3 stars on a level; 3 stars on 10 levels; 3 stars on every level of a chapter; kill a target with the plain shot; use each tap kind once; clear a level with one shot; clear a level with shots to spare; kill 2 targets with one shot; kill a target by a falling block; break a stone block with a fast shot; blow up a keg that kills 3 targets; destroy every block in a level; score over a set number in one level; clear a level on the first try; clear a level after 5 failed tries; find a hidden bonus item.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name "Angry Birds" | **Pebble Panic** (title is the typed prompt) |
| Every named critter and its look (red cardinal, canary, bomb loon, bluebirds, the hen, the toucan, the big brother) | Section 5 B1-B7 |
| The green pigs, the helmet pig, the king | Section 5 P1-P5 |
| The slingshot Y-fork look | A wooden sling frame [`signpost`-style post pair; new model "sling frame"] |
| Chapter names, backdrops and the 63 specific levels | Our own levels built from the layout rules in section 4; never traced |
| The tune and the sound clips | Our own sounds from `sounds.json`; new tune |
| The stolen-eggs premise | Our own premise: stones are being stolen by the slimes (we need no story) |
| The star and feather images | Our own star icon [`star` pickup] |

Not-allowed list: the name; every character name and look; the premise of eggs; the pigs and helmet; the exact structures of any level; the golden egg bonus item; the Mighty Eagle; the original music and sounds; the logo.

## 8. Match against what we already have

Base it would run on: Walking sim as a fixed level with a side camera (`cam.offset` to the side, `mover.lock` x). The block sandbox has the only creature health, area blasts and arrow flight, but is first person only. There are no rigid bodies at all (WHAT_WE_HAVE section 1), so the heart of this game is missing.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Fixed side view | `cam.offset` to the side with `mover.lock` | 55 | Works in principle; no record uses it; add pan and zoom out |
| M2 Slingshot drag-aim | bow draw 1.0 s, speed 12-38 m/s (`bow.cpp`), first person | 20 | Needs mouse-drag with a cursor in the world; only sandbox screens have cursor play |
| M3 Trajectory preview | none | 0 | Draw dots from the same maths as the flight |
| M4 Ballistic flight | arrow gravity 12 m/s2, sticks in blocks | 40 | Keep gravity maths; replace sticking with rolling |
| M5 Rigid-body stack physics | none | 0 | The biggest build: boxes that fall, slide, topple |
| M6 Impact damage by speed | none (block hardness is for mining only) | 5 | Needs a collision-speed measure |
| M7 Block materials and break stages | block hardness and drops | 15 | Stage model and shatter pieces are new |
| M8 Special explosive blocks | area attack `breaks_blocks`, `self_destruct` | 40 | Data attack exists for creatures; blocks cannot hold it |
| M9 Tap abilities in flight | none | 0 | Six small flight behaviours |
| M10 Shot queue and order | arrow count | 15 | A per-level list |
| M11 Points and bonus for unused shots | stat counters | 25 | New scoring |
| M12 Stars per level | achievements by stat | 25 | Per-level thresholds in data |
| M13 Level order of 63 levels | `next` chain | 50 | Works for the order; no level select |
| M14 Win / lose and retry | goal = LEVEL CLEAR; no lose | 40 | Need a lose and a restart |
| M15 Collapse kills (crush, fall) | fall damage (sandbox) | 10 | Part of M5 and M6 |
| M16 Sound set | `shoot`, `hit`, `explosion`, `enemy_die`, `level_clear`, `game_over` | 75 | Mostly covered; wood/glass/stone breaks need new clips |
| M17 Progress saving | `levels.json` level reached | 45 | Stars per level are new |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| B1 Plain shot critter | `rat` model | 20 | Model done; the launch is M2 and M4 |
| B2 Triple split | `wasp_swarm` model | 20 | Model done; splitting is new |
| B3 Speed burst | `fire_sprite` model | 20 | Model done; dash is new |
| B4 Bomb | `hover_mine` model; creature area blast | 35 | Blast exists; trigger on tap is new |
| B5 Egg dropper | `ghost` model | 15 | Model done; drop is new |
| B6 Boomerang | `bat` model | 15 | Model done; curve is new |
| B7 Heavy brother | `boulder_round` prop | 15 | Needs weight in physics |
| P1 Small target | `slime` (hit points, dies) | 35 | Health exists in sandbox only; static motion set |
| P2 Medium target | `spore_puff` | 35 | Same |
| P3 Large target | `crab` | 35 | Same |
| P4 Helmet target | `snapping_clam` | 30 | Two-layer health is new |
| P5 King target | `treasure_mimic` | 35 | Same as P1 with more health |
| X1 Blocks by material | `crate`, `stone_wall_segment`, glass texture | 25 | Models done; health and breaking new |
| X2 Explosive crate | `barrel` | 30 | Blast code exists for creatures only |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Launch point + stack layout | fixed level `items` boxes and models | 55 | Level data exists; solid boxes but they do not move |
| F2 Three chapters of 21 | `next` chain | 40 | No chapter grouping or select |
| F3 Level editor for stacks | level editor, level mode | 45 | Adds models only; stacks of boxes are possible |
| F4 Main menu | `game.cpp _menu` | 90 | Title and level select needed later |
| F5 Pause and options | `hud.cpp pause_menu` | 85 | Reuse |
| F6 Achievements | `achievements.cpp` | 45 | New counters |
| F7 Score HUD and shot counter | one text label | 30 | Counters on the 2D layer |
| F8 Auto-player | walking-sim bot | 5 | New brain that picks a launch angle |
| F9 Hidden bonus items | pickups in a fixed level | 55 | Pickup kinds exist |

Counts: mechanics 17 + AI 14 + features 9 = 40 rows. At 80 or more: 2 of 40 (5%) (F4, F5).

## 9. To build (everything under 80)

**Code**
1. Rigid-body 2D physics for blocks and critters: boxes that fall, slide, stack and topple, with a fixed step (lifts M5, M6, M7, M15, B7, X1, P1-P5 survival of falls).
2. Drag-and-release aiming with a cursor and trajectory dots, and the flight with rolling (lifts M1, M2, M3, M4, B1).
3. Impact-based damage with material health and break stages (lifts M6, M7, P1-P5, X1).
4. Tap abilities: split, dash, detonate, drop, return (lifts M9, B2-B6) and blast blocks (M8, X2).
5. Per-level shot queue, score, stars, lose and restart, level select (lifts M10-M14, M17, F2, F7).
6. A bot that chooses angle and power by simulating the throw (F8).

**Model / art**
- New small models: sling frame, spore bomb, plus glass pane and stone block pieces that break into 3-4 shards.
- picture wanted: one finished level at 276 x 191 to check the stack and sling stay readable at TV size.

## 10. Not verified

- Looked up: Wikipedia "Angry Birds (video game)" (December 2009 release, 63 levels as 3 chapters of 21, Box2D, three-star rating, trajectory line added late, Mighty Eagle, golden eggs, total destruction); Wikibooks "Angry Birds/How to Play" (bird kinds and taps, pig sizes, three materials, TNT and rocks, bonus for unused birds); a web-search summary of fan wikis for bird abilities and pig size order.
- From memory (all are marked in the text): maximum pull length; shots per level; point values; star thresholds; the order of material strength; damage formula; the dotted arc length; sound details; save format; how levels unlock; pacing of new bird kinds. No health numbers for pigs or blocks could be found.
- Conflict: Wikipedia says stars follow birds used, Wikibooks says score. Chosen: score bands.
- Project: only `WHAT_WE_HAVE.md`.
- The original's four-bird set in the first release is uncertain; B5 to B7 were added in later updates (memory). We include them as optional.
