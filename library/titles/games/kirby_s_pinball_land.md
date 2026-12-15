# Breakdown: Kirby's Pinball Land (1993, single-player; the Game Boy pinball game with three boss tables)

Facts come from Wikipedia (1993 release, three tables with three floors each, warp stars, springboard, EXTRA letters, a final boss after the three) and a fan wiki that answers automated reads (hub flow, lives, score pool, hit and defeat points, bonus-game kinds, items, nudge, secret cat code). Fandom, GameFAQs and tcrf were not read. Hit counts per boss, flipper numbers, ball physics and enemy details were not found, so they are marked "(memory)". Our project facts come from `library/titles/WHAT_WE_HAVE.md`.

## 1. Core idea

Pinball with a hero for a ball. You play three tables (a hub lets you choose in any order), each a stack of three boards (bottom, middle, top) joined by launchers and warp stars. You bat the ball up with flippers, climb to the top board, hit the boss until it falls, pass a middle-board bonus game for points, and then face a final boss on a fourth table. Falling off the bottom board drops you on a springboard that gives a shrinking chance to bounce back; miss it and a life goes. Cannot be removed: flippers with a ball, three stacked boards per table, a boss at the top that must be hit with the ball, a drain with a one-chance rescue, and a bonus pool added at the end of each life. Without these it is not a pinball game with bosses.

## 2. Mechanics

**Ball and flippers**
1. **Ball as character**: the player is a round hero that is the ball; it keeps rolling and bounces off everything (physics numbers are memory).
2. **Flippers**: a pair at the bottom of each board, on the bottom buttons; held to swing up, released to drop (swing speed and angle are memory).
3. **Several flipper pairs per table**: each board has its own flippers, so the ball is played on all three boards (looked up: "flippers on each floor").
4. **Board nudge**: shake the board left or right with the direction keys or a second button to free a stuck ball; (a tilt lock is memory) (looked up).
5. **Launch**: the ball starts a life from a plunger or springboard kick (memory).
6. **Gravity and rolling**: the ball falls toward the flippers, speed depends on the slope (memory).

**Table structure**
7. **Three stacked boards**: bottom, middle, top, each a screen of its own; the ball climbs by launchers (looked up).
8. **Launchers between floors**: characters or objects that shoot the ball up a floor and warp stars the ball rides (looked up).
9. **Warp stars**: bottom board star back to the hub, middle board star into a bonus game, top board star to the boss (looked up).
10. **Hub table choice**: three lands in any order, a fourth appears when all three are cleared (looked up).
11. **Key after a boss**: a key must be collected to finish a land (looked up).
12. **Gutter slots and energy drink**: a drink fills the side gutter slot for one save, then vanishes (looked up).
13. **Bumpers and walls**: pinball bumpers, posts, rails and rubber walls that bounce the ball and score points (looked up in general; kinds are memory).
14. **Targets and enemies as bumpers**: enemies sit on boards and are bounced off for points; some can be defeated (looked up).

**Drain and lives**
15. **Bottom drain**: the ball falls through the bottom floor (looked up).
16. **Springboard rescue**: a springboard at the drain gives one chance to bounce the ball back up; it shrinks each time it is used and finally fails (looked up).
17. **Lives**: a life is lost only when the springboard fails; no lives means game over (looked up; starting count is memory).
18. **Safety net item**: a tomato sits between the flippers for a short time and blocks the drain (looked up).
19. **Extra lives by letters**: a ball that cycles through five letters appears after a boss; spell the word for a 1-up; they refill on each cleared land and vanish when all three are done (looked up).

**Scoring**
20. **Points for bounces**: walls, bumpers and enemies add points (looked up; values memory).
21. **Bonus pool**: bonus items add 1,000 each to a held pool (looked up).
22. **Multiplier items** multiply the pool; the pool and multiplier are added only after a life is lost (looked up).
23. **Maximum bonus**: the pool caps at 99,000 and the multiplier at 99 (looked up).
24. **Boss scoring**: 5,000 a hit and 50,000 on a defeat for the first three bosses (the twin-boss land awards 50,000 for each of its two); 150,000 on defeating the last boss (looked up).
25. **Score milestones and high scores**: a celebration every 500,000 points; four saved high scores with seven-character names (looked up).

**Bonus games (one per land, reached from the middle board)**
26. **Block-breaking bonus**: enemies and items pass along rows of blocks; the ball breaks them for points (looked up).
27. **Food-feeding bonus**: the ball bounces food up to a cloud copy of the hero that eats it for points (looked up).
28. **Kick-into-goal bonus**: the hero kicks himself toward a goal guarded by a blob (looked up).
29. **Bonus rewards**: points, multipliers and sometimes a 1-up (looked up).

**Bosses**
30. **Land boss, top board**: hit it with the ball a number of times (memory) while a drain-side star stays active; bosses may switch a flipper off briefly (looked up).
31. **Final boss table**: a separate table whose boss is both bumper and target (looked up).
32. **After the final boss**: the tables replay for higher scores, with score and lives kept (looked up).

**Items and extras**
33. **Pickup items**: invincibility candy, a spicy item, a leaf, a cake and a bomb each give points, a bonus or a multiplier (looked up for the list; effects mostly memory).
34. **Save points**: save and quit, each save point works once (looked up).
35. **Secret cat codes**: held direction plus Select plus a button before play brings a cat; one colour sends the next star to a bonus game, the other to the boss (looked up).
36. **Sound**: bumper and flipper sounds, boss music (memory).

## 3. Themes and features

- Tone: bright cartoon world, cheerful and silly, bosses are friendly rivals.
- Places: a forest table, a sky table, a toy-world table, a castle for the last boss; each themed set of bumpers and enemies.
- Modes: one single-player mode with a hub; replay for score.
- Look: Game Boy monochrome, chunky sprites, one screen per board.
- Features: bonus-pool scoring, extra-life letters, secret cats.

## 4. Level layout and count

- **Count**: three tables plus one final-boss table; each table has three boards (bottom, middle, top); three bonus games, one per table; four bosses (plus junior bosses on one table).
- **Layout style**: a stacked vertical pinball machine; each board is one screen of rails, bumpers and enemies with a flipper pair at the bottom.
- **Connections**: launchers and warp stars connect boards; the hub connects tables.
- **Gates**: middle-board star to the bonus game; top-board star to the boss; the final table opens only after three bosses are down.
- **Run length**: a clear takes about 30 to 45 minutes (memory); the loop repeats forever for score.
- Never a copy of one table: we record only style, rules and counts.

## 5. Everything with AI

| In the original | Behaviour mechanics | Our replacement |
|---|---|---|
| B1 Tree boss (land one) | Fixed on the top board; takes ball hits a set number of times (memory); each hit 5,000 points, defeat 50,000; may throw things at the ball (memory) | `carnivorous_plant` model, rooted, new name |
| B2 Cloud boss and his junior (land two) | Floats above the board; boss pair, two stages (memory); may disable a flipper; 5,000 a hit, 50,000 on defeat | `floating_eye` with a smaller `spore_puff` junior |
| B3 Twin-brother boss (land three) | Two characters that throw bombs, two defeats each worth 50,000 | `imp` and `goblin` pair, new names |
| B4 Final king boss | Table of its own; bumper and target; 5,000 a hit, 150,000 on defeat; reaction to hit unknown (memory) | `armoured_ogre`, new name |
| E1 Fixed bumper enemies | Sit still; the ball bounces off them for points; some break after a hit (memory) | `spore_puff`, `turret` |
| E2 Row walkers | Walk back and forth along a board shelf; a hit defeats them or scores (memory) | `mushroom_walker` |
| E3 Floaters | Drift in a loop in the air above the board; touching them scores (memory) | `jellyfish`, `wasp_swarm` |
| E4 Shooters | Fire a projectile at the ball at intervals (memory) | `turret` |
| E5 Mace swingers | Swing an arm in an arc; the ball is knocked away (memory) | `haunted_armour` |
| E6 Rising-value enemy | A small creature whose points rise with each hit (looked up) | `rat` or `snow_slider` |
| E7 Launcher characters | Catch the ball and shoot it up a floor on a fixed timer (looked up in part) | `spring_pad` as the launcher body, new model eyes |
| E8 Goal-keeper blob (bonus game) | Moves left and right in front of a goal; the ball scores past it (looked up) | `slime` |
| E9 Cloud copy eater (bonus game) | Opens its mouth at the top; catches food bounced up (looked up) | `floating_eye` recoloured |
| E10 Block-row passers (bonus game) | Enemies and items move along rows of blocks | `wasp_swarm` and pickups |
| E11 Secret cat | Appears on code entry; chooses the next star; no AI | new model "small round fox" |

No other players, no multiplayer.

## 6. Goals and achievements

- **Goal**: clear the three lands, defeat the last boss, and then chase a high score.
- **Lose**: all lives gone; the game ends and the score is saved.
- **Achievement kinds (our words)**:
1. Finish a land. 2. Finish all three lands. 3. Defeat the final boss. 4. Climb to the top board in one life. 5. Reach the middle board without a drain. 6. Spell the extra-life letters. 7. Use the rescue springboard. 8. Win a bonus game. 9. Score 100,000 in one life. 10. Hit a boss five times in a row without leaving the board. 11. Use the nudge to free a stuck ball. 12. Carry a multiplier of ten or more. 13. Lose no life in a land. 14. Reach 500,000 points. 15. Find the secret cat. 16. Clear a land twice. 17. Save a ball with the safety item.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The hero and his franchise (round pink character, name, face, abilities) | **Must be redesigned**: our own ball character, e.g. `shield_orb` body with a new face; new name in the record |
| The three land names and the bosses' names, looks and fights | New names; models in section 5 |
| The final king boss and all junior and sibling bosses | New models and names |
| Every named enemy kind | New names; models in section 5 |
| The exact tables, board layouts and bumper positions | Our own tables, same rules and counts |
| The three bonus games as built | Same kinds of rule with our own art (blocks, feed, goal) |
| The soundtrack and sound effects | New loops in `assets/sounds` |
| The warp-star, tomato, candy, curry and other item looks | New models: `star`, `fruit_apple`, `potion_bottle` and others from the pickup list |
| The secret cat codes | A different code as data |

**Not-allowed list for a building agent**: no hero, franchise, boss or enemy name or look from the original, no copied table, no original tunes. Report each one to the owner with the replacement and where it lives.

## 8. Match against what we already have

**Base it would run on**: neither base fits. WHAT_WE_HAVE says there are no rigid bodies, bouncing, rolling or physics at all (every ball game scores 0-10), no particles, no 2D layout play. A table could be a fixed level of items in the walking sim with a custom rolling body, which is a new system. Creatures only wander (walking sim) or fight (sandbox).

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Ball as character | none (walking body only) | 5 | New ball physics |
| 2 Flippers | none | 0 | Hinged bat with a swing speed |
| 3 Several flipper pairs | none | 0 | One per board |
| 4 Board nudge | none | 0 | Shove impulse |
| 5 Launch | `spring_pad` model only | 10 | Plunger impulse |
| 6 Gravity and rolling | walking gravity 22 | 10 | Ball gravity |
| 7 Stacked boards | fixed level items | 40 | Three platforms in one scene |
| 8 Launchers | `spring_pad`, `boost_pad` models | 15 | Impulse volume |
| 9 Warp stars | `star` pickup, level chain `next` | 35 | Teleport trigger |
| 10 Hub table choice | `next` chain, no select | 25 | A menu with three choices |
| 11 Key after boss | `key` pickup | 45 | Gate item |
| 12 Gutter slots / drink | none | 5 | Plug item |
| 13 Bumpers and walls | solid boxes | 10 | Bounce response |
| 14 Enemies as bumpers | creatures wander | 15 | Static bounce targets |
| 15 Bottom drain | fall out of world | 40 | Drain volume |
| 16 Springboard rescue | none | 5 | Timed bounce |
| 17 Lives | none in walking sim | 10 | Counter in HUD label |
| 18 Safety net item | `heart` pickup | 25 | Short blocker |
| 19 Extra lives by letters | pickups | 25 | Counter and a letter ball |
| 20 Points for bounces | none | 5 | Score counter |
| 21 Bonus pool | none | 5 | Pool counter |
| 22 Multiplier | none | 5 | Multiplier |
| 23 Maximum bonus | none | 5 | Clamp |
| 24 Boss scoring | `boss bar` sandbox | 20 | Points on hit |
| 25 Milestones and high scores | achievements | 30 | Score list file |
| 26 Block-breaking bonus | sandbox block break | 20 | Separate small table |
| 27 Food-feeding bonus | none | 5 | Catch rule |
| 28 Kick-into-goal bonus | `goal_frame` | 20 | Goal and goalkeeper |
| 29 Bonus rewards | pickups | 30 | Reward data |
| 30 Land boss hits | sandbox boss bar and `_boss` | 30 | Hit count and flipper disable |
| 31 Final boss table | same | 30 | As 30 |
| 32 Replay loop | `next` chain | 55 | Loop back |
| 33 Pickup items | pickup models, no effects | 35 | Effect table |
| 34 Save points | sandbox save, `levels.json` | 40 | Save data |
| 35 Secret cat codes | none | 5 | Key code |
| 36 Sound | 54 sounds | 60 | Bounce and boss sounds |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| B1 Tree boss | `carnivorous_plant`, `_boss` code | 40 | Fixed boss with hit count |
| B2 Cloud boss and junior | `floating_eye`, dragon circling | 30 | Floating boss with flipper disable |
| B3 Twin boss | `imp`, `goblin` | 30 | Two linked bosses |
| B4 Final king | `armoured_ogre`, slam attack | 40 | Boss with data attacks |
| E1 Fixed bumper enemies | static models | 50 | Static enemy with a bounce score |
| E2 Row walkers | wander 1.5 m | 45 | Shelf patrol |
| E3 Floaters | dragon circling (flyer set) | 35 | Fixed loops |
| E4 Shooters | creature bolts | 60 | Bolt at the ball |
| E5 Mace swingers | data attack `area` | 35 | Swing arc |
| E6 Rising-value enemy | none | 15 | Counter |
| E7 Launcher characters | none | 10 | Trigger |
| E8 Goal-keeper | wander | 35 | Moving blocker |
| E9 Cloud copy eater | none | 10 | Catcher |
| E10 Block-row passers | wander | 40 | Row moves |
| E11 Secret cat | none | 10 | Rare cameo |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Three tables of three boards | fixed level items | 30 | Hand-built boards |
| F2 Hub and final table unlock | `next` chain | 40 | Unlock flags |
| F3 Three bonus games | none | 15 | Three mini rules |
| F4 Bright cartoon look | PS1 renderer | 50 | Flat colours |
| F5 Auto-player | walking-sim bot | 0 | Needs flipper timing bot |
| F6 Achievements | `achievements.cpp` | 70 | New list; score counters need code |
| F7 Title and loading | menu and loading screen | 90 | Data |

**Counts**: mechanics 36 + AI things 15 + features 7 = 58 rows. At 80 or more: 1 (F7) of 58 (2%).

## 9. To build (everything under 80)

**Code**
1. **Ball physics and flippers** (rows 1-8, 13-15, 30; F1, F5): a rolling body, bounce response, hinged flippers, nudge, drain. Everything else depends on it.
2. **Score system** (rows 17-25, 29, 33; F6): points, pool, multiplier, lives, high-score list.
3. **Boss and enemy kinds** (B1-B4, E1-E10): fixed bosses with hit counts, bumpers, shooters, patrollers.
4. **Bonus games** (rows 26-28; F3): three small separate tables.
5. **Hub, unlocks and saves** (rows 9-11, 32, 34, 35; F2).
6. **Flipper bot** (F5).

**Model / art**
1. Ball hero (new), four bosses and their juniors (new, with reuse in section 5), launcher, flipper, bumper, rails, three table dressings.
2. Item set: letter ball, safety item, key, star (`star` reuse).
picture wanted: a three-board stack, each board a screen, with a flipper pair at the bottom, in our PS1 style.

## 10. Not verified

- **Looked up**: Wikipedia (1993, three tables, three floors, stars, springboard, letters, final boss, replay); a fan wiki (hub, lives, pool, 5,000 and 50,000 and 150,000 points, 99,000 by 99 cap, celebration every 500,000, four high scores of seven characters, bonus game kinds, items, nudge, secret cats). A web-search summary: bosses can switch a flipper off.
- **Still from memory**: boss hit counts, ball and flipper numbers, starting lives, enemy move patterns, bumper layout, launch, tilt rule, sound, run length.
- **Read in our project**: `library/titles/WHAT_WE_HAVE.md` only.
- **Trademark behaviours for the owner to decide**: the springboard that shrinks each use and the boss-on-top-board structure are the product; mechanics kept, look and name changed. The hero and franchise are redesigned as listed in section 7.
