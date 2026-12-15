# Breakdown: Donkey Kong (1981, single player, the original arcade game)

Facts come from the Super Mario Wiki (stages, hazards, timer), Wikipedia (year), arcade-history and TASVideos search summaries (kill screen, jump scoring); items marked (memory) were not found. The Cutting Room Floor page returned text addressed to an AI agent; I ignored it.
Our project facts come from `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

A one-screen climbing and dodging arcade game: a hero climbs ladders and platforms to reach a captive at the top while a huge ape throws or sends hazards down at him. One touch kills; one jump is the only defence (plus a short-lived hammer). Four different screens per level repeat with harder numbers. What cannot go: the single-screen layout with ladders, the jump with a fixed arc, the hammer pickup, and the bonus timer that falls as you play.

## 2. Mechanics

**Camera and movement**
- **View**: fixed side view of one screen (about 28 x 32 tiles of 8 px; memory); everything is seen at once.
- **Walk**: left and right along platforms at a fixed speed (about 1.2 px per frame, memory); no run.
- **Ladders**: climb up and down when aligned; cannot jump on a ladder; broken ladders (stage 1 only in some versions) cannot be climbed.
- **Jump**: a fixed arc of about 1 tile high and 2 tiles long (memory); cannot change direction in the air; falling more than a short distance (about 1 tile, memory) kills.
- **Hammer**: pick up, then for a limited time (no duration given, about 10 s memory) you swing it automatically; it kills every hazard touched; you cannot jump or climb while holding it.
- **Death**: one touch from a barrel, a fire, a tub, a spring or the ape, or a long fall, or the timer reaching zero; a short pause and you restart that screen.

**Scoring and timer** (looked up unless marked)
- **Jump bonus**: 100 for jumping an object; jumping two at once 300, three or more 500 (a known bug displays 800 for the biggest; sources disagree).
- **Hammer smashes**: 300, 500 or 800 for each hazard (barrel 300).
- **Bonus items**: three of the captive's belongings (a purse, hat, and umbrella) lie on the screen: 300 on level 1, 500 on level 2, 800 from level 3.
- **Rivets**: removing a rivet 100 on the last screen; jumping near the ape 100.
- **Bonus timer**: starts at (10 x level + 40) x 100, so 5,000 on level 1; falls 100 at a time; at 0 the hero dies. A byte overflow makes level 22 start at 400 (the kill screen).
- **Lives**: 3 by default, dip switch 3/4/5/6 (memory); an extra life at 7,000 points (memory).

**World rules**
- **Level cycle**: Japanese arcade has 4 screens per level in this order: girders (25 m), conveyors (50 m), lifts (75 m), rivets (100 m); the international version adds middle screens from level 5 (looked up).
- **Win a screen**: reach the captive on the first three screens; on the last screen remove all 8 rivets (memory) so the ape falls.
- **Difficulty**: barrels come faster, fire is faster, conveyors reverse more, per the level table (memory for exact numbers).
- **Kill screen**: level 22; the timer overflows, so the hero dies seconds after starting (looked up).

**Presentation and saving**
- **Sound**: walking tick, jump chirp, hammer jingle, death tune, short music per screen (memory).
- **Score display**: score, high score, level, bonus on the top.
- **Saving**: none; high score is kept until power-off.

## 3. Themes and features

- A construction site with an ape on top; cartoon tone; a rescue story in three lines.
- Four screens, each a different puzzle shape: slopes, conveyors, lifts and moving springs, rivets to remove.
- Risk and reward: the hammer is a safe window for points; optional pick-ups give points but slow you.
- A pure score chase; no story beyond the rescue.

## 4. Level layout and count

- Style: each screen is a stack of horizontal platforms joined by ladders; the ape sits at the top left; the captive sits at the top.
- Screen 1 (girders): 6 sloping girders in alternating slants, ladders, an oil drum at the bottom left, hazard: rolling barrels (and blue barrels that make fire).
- Screen 2 (conveyors): moving belts with tubs entering from a stack in the middle; ladders; hazard: tubs and fire.
- Screen 3 (lifts): two lift shafts (one going up, one going down), a bouncing spring hazard; ladders on the left.
- Screen 4 (rivets): a frame of ladders where all 8 rivets are removed by walking over; wandering fires.
- Counts: 4 screens, 22 playable levels, 5 to 6 screens in the international 5+ version. We record this as style, rules and counts only; no screen is copied.
- Run length: a level takes 1 to 3 minutes; a good run lasts 20 to 40 minutes (memory).
- Our version: 4 screens of our own shapes (a slope stack, a conveyor stack, a lift stack, a removable-pegs stack) and a table of per-level speeds.

## 5. Everything with AI

Health class: not applicable; every hazard kills in one hit and every hazard is killed in one hammer hit.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | The ape (thrower) | Sits at top; throws a barrel on a timer that shrinks per level (about every 2 s on level 1, memory); some throws roll straight, some go down ladders at a random chance; pounds its chest and drops blue barrels now and then. | **Hulking thrower** [`armoured_ogre`] |
| E2 | Rolling barrel | Rolls down a slope; follows the slope; falls off the end to the next girder and reverses; may roll down a ladder with a chance (memory); kills on touch; jumpable; smashed by hammer for 300. | **Rolling bale** [`hay_bale`] |
| E3 | Blue barrel | Same as above; on reaching the oil drum it spawns a fire. | **Ember bale** [`hay_bale`, retinted red] |
| E4 | Fireball (screens 1 and 2) | Wanders along a girder; chases up ladders at a random chance; speeds up each level; killed by hammer; jumpable. | **Spark sprite** [`fire_sprite`] |
| E5 | Fire (screen 4) | Larger wanderer; enters at the sides; follows the hero at some chance; can freeze at a rivet. | **Cinder imp** [`imp`] |
| E6 | Cement tub (screen 2) | Rides the conveyor belts; falls off at the end; kills on touch; smashed for points. | **Slab crate** [`crate`] |
| E7 | Spring or jack (screen 3) | Bounces from the ape's position in an arc; falls straight down at the platform edge; kills on touch. | **Coil hopper** [`spring_pad`] |
| E8 | The captive | Stands at the top; calls for help; cheers when reached. | **The one to rescue** [`h_farmer`] |
| E9 | Demo player (attract mode) | A scripted run that plays itself. | **Our auto-player** (existing) |
| P1 | The player (the hero) | Not AI; replacement: **climber builder** (new model: small mover in a hard hat and overalls). | new model |

## 6. Goals and achievements

- Goal: climb to the top of every screen, rescue the captive, finish as many levels as possible, beat the high score.
- Lose: all lives lost. Win: no real win; level 22 is a wall.
- Achievements (our words): first ladder climbed; first jump over a hazard; jump two at once; first hammer; smash four hazards in one hammer; collect every bonus item on a screen; clear screen 1; clear all four screens; clear a screen with no jump; clear a screen with no hammer; remove the last peg; score 10,000; score 50,000; earn the extra life; reach level 5; reach level 10; reach level 22; finish a screen with timer over 4,000; die to the timer; get through a level without losing a life.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, the ape, the hero, the captive and their names | New names (our prompt record) |
| The four screen layouts | Our own four layouts from the style in section 4 |
| Barrel, tub and spring shapes | `hay_bale`, `crate`, `spring_pad` (section 5) |
| The oil-drum fire gimmick look | A different flame source (`furnace_stone`) |
| Music and jingles | Our own chiptune tracks |
| Pauline's belongings as bonus items | Our pickups: `treasure_sack`, `lantern`, `scroll` |
| The hammer shape | `wooden_club` |
| The story of the rescue | A different small story |

Not-allowed list for a building agent: no original screen layouts, names, characters or music; no exact barrel, hero or ape shape; no hat-and-moustache hero.

## 8. Match against what we already have

Base: the walking sim (fixed level of boxes, pickups, one text label; `mover.lock` for side view). It has free movement with a capsule, no ladders for the walking sim (ladders exist only in the block sandbox), no lives, no hazards, creatures only wander.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Fixed side view of one screen | `cam.offset` side with `mover.lock` | 55 | One record per screen |
| M2 Walk on platforms | walking `mover` | 70 | Retune speed, no gravity change |
| M3 Ladders (climb, no jump) | sandbox ladder block only | 30 | Port ladder rule to walking sim |
| M4 Fixed-arc jump, no air control | `mover` jump 1 m | 35 | Lock air steering |
| M5 Fall-death over a height | sandbox fall damage only | 15 | Kill by height |
| M6 Hammer (timed killer) | sandbox melee, `wooden_club` | 20 | Timed auto-swing state |
| M7 One-touch death and screen restart | sandbox death (bundle) | 10 | Instant reset |
| M8 Jump bonus scoring | none | 5 | Overlap while airborne |
| M9 Smash scoring (300/500/800) | none | 5 | Counter |
| M10 Bonus pickups with level value | pickups | 40 | Value table by level |
| M11 Bonus timer falling 100 at a time | none | 5 | Counter, HUD |
| M12 Lives and extra life | none (sandbox has death only) | 5 | Counters |
| M13 Score and high score | one text label | 15 | HUD number |
| M14 Level table (4 screens, 22 levels) | `next` chain | 40 | Data |
| M15 Conveyor belts and slopes | none | 10 | Floor push, slope physics |
| M16 Lifts and moving platforms | none | 5 | Movers |
| M17 Peg removal win | pickups, goal | 30 | Pegs as pickups |
| M18 Kill screen at level 22 | none | 10 | Bug-like timer rule |
| M19 Sounds | 54 sounds incl. coin, jump, game_over | 55 | Add tunes |
| M20 Barrel rolling on slopes | none (no physics) | 5 | Scripted slope follower |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Thrower | sandbox boss code (volley) | 20 | Timed throw; `armoured_ogre` finished |
| E2 Rolling bale | none | 10 | Path follower; `hay_bale` finished |
| E3 Ember bale | none | 10 | Spawns a fire |
| E4 Spark sprite | creatures wander; `fire_sprite` finished | 20 | Ladder chasing |
| E5 Cinder imp | same | 20 | Wanders, follows |
| E6 Slab crate | none | 10 | Belt follower |
| E7 Coil hopper | none | 10 | Arc bounce |
| E8 Captive | villager | 40 | Static, cheers |
| E9 Demo player | walking-sim bot | 40 | Needs hazards and ladders |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Four screens (slopes, belts, lifts, pegs) | fixed level with boxes, level editor | 35 | Hand-build four screens |
| F2 Level table (22 rows) | record data | 40 | Data |
| F3 Hazard models | `hay_bale` 91, `crate` 95, `spring_pad` 91, `fire_sprite` 91, `imp` 91, `armoured_ogre` 91 | 90 | Reuse |
| F4 Pickups | `treasure_sack` 92, `lantern` 95, `scroll` 91, `wooden_club` 92 | 90 | Reuse |
| F5 Captive model | `h_farmer` 91 | 85 | Reuse |
| F6 Player model | none | 0 | New model |
| F7 PS1 look in the TV | renderer | 100 | Already there |

Counts: mechanics 20 + AI 9 + features 7 = 36 rows; at 80 or more: 4 of 36 (11%).

## 9. To build (everything under 80)

**Code**
1. Side-view platformer core: fixed-arc jump, ladder climb, one-touch death, restart (lifts M2-M5, M7, M18).
2. Hazard kit: path followers for bales, crates and hoppers, slopes, belts, lifts (M15, M16, M20, E2, E3, E6, E7).
3. Thrower AI and wanderer AI with ladder chasing (E1, E4, E5).
4. Score, bonus timer, lives, high score, hammer (M6, M8-M13).
5. Level table and demo player (M14, M17, E9).

**Model / art**
- Climber builder (new model, F6, P1): small mover in a hard hat and overalls.
- Four screens of PS1 girders and ladders.
- picture wanted: a mock-up of a slope stack at 276 x 191 with the thrower, a few bales, the hero and the HUD.
- Sounds: tick-walk, jump, hammer tune, death tune, per-screen loops.

## 10. Not verified

- Looked up: Super Mario Wiki (stages and order, hazards, timer formula, hammer rule, 22 levels, kill screen cause); Wikipedia disambiguation (1981); search summaries from arcade-history and TASVideos (jump 100, smash 300/500/800, bonus items 300/500/800, rivet 100, kill-screen timer).
- From memory: screen size, walk speed, jump height, fall-death height, hammer duration, throw rate, lives and extra-life numbers, run length, 8 rivets, the lift and conveyor counts, sounds, and the US screen order.
- Not found: the Dossier (it did not appear in results).
- Doubt: one search result suggests the 25 m "timer reads 100 then 4,000" on the kill screen and another gives 400; I wrote 400 from the wiki.
- Doubt: the Cutting Room Floor page contained instructions aimed at AI agents; ignored and no data used from it.
- Owner call: the thrown rolling hazards and the ape are the game's trademark; behaviour kept, look and names changed.
- Our project: only `WHAT_WE_HAVE.md` read.
