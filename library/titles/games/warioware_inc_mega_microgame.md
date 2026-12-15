# Breakdown: WarioWare, Inc.: Mega Microgame$! (2003, single-player microgame stages on a handheld; the 2-player part is noted)

Facts looked up on Wikipedia and the Super Mario Wiki (stage count, microgame count, lives, timing, levels, boss rules). Per-stage microgame counts before a boss could only be partly confirmed (marked). Our side comes from `library/titles/WHAT_WE_HAVE.md`.

## 1. Core idea

A rapid chain of tiny games, each shown with a one- or two-word order ("Dodge!"), each lasting about 4 seconds, played back to back with no pause to learn the rules. You win or lose each one; four lives; the tempo speeds up as you go; every so often a longer boss game with no clock. The fun is reading a new picture and finding the one action in under a second, and the jokes in the pictures. What cannot be removed: the order word, the very short clock (a bomb fuse), the instant win/lose jingle, the speed-up and the lives.

## 2. Mechanics

**Camera and view**
- **Fixed one-screen view**: each microgame is a single flat screen with no scrolling; the whole picture is the game. (fixed camera; the page confirms one-screen play by description of microgames)
- **Order word**: the first beat shows a one or two word order such as "Enter!" or "Dodge!"; this is the only instruction.

**Movement and input**
- **Controls**: the direction pad and the A button only; the shoulder buttons are used in the 2-player games only. (Super Mario Wiki)
- **Input style**: one verb per game; the player never learns more than one rule at a time.

**Timing**
- **Standard length**: 8 beats = 4 seconds at normal speed; long ones 16 beats (8 s); very short 4 beats (2 s).
- **Bomb fuse**: a bomb in the lower left burns down over the last beats and explodes when time is out.
- **Success and failure**: time-limit games need the task done before the fuse ends; survival games need you to stay unhurt until the end. A success sound plays once done; failing costs one life.

**Progression**
- **Levels**: every microgame has 3 difficulty levels (Level 1 simplest; 2 and 3 add obstacles, decoys, smaller targets).
- **Speed up**: a "Speed Up!" message makes every later game faster; a "Level Up" moves to the next level and resets speed; after level 3 level-ups become speed-ups.
- **Boss game**: a longer, multi-step microgame with no clock, last in a first run of a stage; failing it makes it come back without scoring; on later runs a failed boss does not return and a won one gives back a lost life. (Super Mario Wiki)
- **Boss timing**: a first-run boss comes after a set number of microgames that differs by stage (about 9 in the first stage, 14 in the remix stage (Wikipedia search summary); the Super Mario Wiki gives 12 normal microgames for the intro set: the two numbers conflict, unconfirmed).
- **Lives**: 4; the stage ends when all are lost; a won boss gives one back.
- **Replay score**: after clearing a stage, scoring counts microgames cleared before losing all lives.

**Content**
- **Stages**: 9 character-hosted stages plus 2 remix stages (11 needed to finish the main mode), then 4 more tower-style stages unlock after finishing.
- **Microgame total**: 213 (Super Mario Wiki; Wikipedia says "over 210"). Remix stages reuse microgames from earlier stages.
- **Stage themes**: introduction, sports, science fiction, strange, classic-console jokes, IQ, reality, nature, anything-goes.
- **Bonus games**: 12 unlockable toys (8 single, 4 two-player); a jump-rope high-score game; two-player best-of-five on one handheld with L and R.

**Saving and UI**
- **Stage unlock**: clear enough microgames and the boss without losing all lives to unlock more stages.
- **Menu**: a stage map with unlocked stages, a high score list. (memory)
- **Music**: each microgame has a short jingle per beat sequence, a boss tune, and a speed-up fanfare. (memory)

## 3. Themes and features

- Silly, fast, a little crude; the joke is the picture of the thing you are doing.
- Nine different "hosts" each with a taste (sports, space, nature, etc.) and a short story card between sets.
- Remix stages replay old games at new speeds.
- Very short play: one stage is about 3-5 minutes. (memory)
- Reward: unlockable toys, high scores, two-player.

## 4. Level layout and count

- **Layout style**: one flat screen per game, no maps. A stage is a queue of microgames drawn from that host's pool, in a random-but-bounded order, ending in a boss.
- **Counts**: 9 character stages + 2 remix stages = 11 main; 4 extra stages after finishing; 213 microgames; 3 difficulty levels each; 12 bonus games.
- **Order of progression**: intro stage first; stages unlock by clearing enough microgames and the boss; remixes unlock after the theme stages; extra stages after the main game.
- **Run length**: a stage 3-5 minutes (memory); whole game 2-4 hours (memory).

## 5. Everything with AI

There is almost no enemy AI. The AI things are the microgame kinds (each an opponent-like set of rules), the hosts and the bosses. The 24 kinds below are the pieces a building agent makes from our own verbs; none is a copy of a specific microgame.

### Microgame kinds (24; generic verbs, our own pictures)

| # | In the original (kind of microgame) | Behaviour mechanics | Our replacement |
|---|---|---|---|
| K1 | Press a button at the right moment | A moving thing crosses a zone; press once while it is inside; 2 s; level 2-3 shrink the zone | **Moth in the lamp ring**: a moth crosses a lit ring; press once while it is inside. |
| K2 | Dodge falling or thrown things | Items fall or fly from edges; touching one fails; survive 4 s; level 3 adds more and faster | **Rain of crates** dropped from a gantry; stand clear. |
| K3 | Catch falling things | A basket-like thing at the bottom; move left-right and catch N items; missing too many fails | **Fruit catch**: [`food_bowl`] moved under falling [`fruit_apple`]. |
| K4 | Pick the odd one out from decoys | A grid of 6-12 items, one different; press on it before the fuse; decoys at higher levels | **Odd mushroom**: a patch where one [`mushroom_big`] has a different cap. |
| K5 | Mash a button | Press a button N times in 4 s to fill a bar or pull an object | **Heave the cart**: mash to pull a [`cart`] over a line. |
| K6 | Hold and release | Hold a button to charge, release inside a window; too early or late fails | **Pump and stop** a [`fountain`] at a mark. |
| K7 | Aim and fire | A reticle moves; press to hit a target; level 3 moves the target | **Bow at a lantern** [`bow`] target. |
| K8 | Steer through a maze or path | Move a small thing through a short maze before the fuse; walls fail | **Tiny marble run** through a [`stone_wall_segment`] maze. |
| K9 | Find the hidden thing | A cluttered picture with one named item; move a cursor on it and press | **Find the key** [`key`] in a pile of props. |
| K10 | Match shapes or colours | Match a shown shape in a set of choices | **Match the lamp** colour among [`ceiling_light`] choices. |
| K11 | Count and answer | Count items flashed for 1 s and choose a number | **Count the coins** [`coin`] and press the number. |
| K12 | Rhythm echo | Repeat a short beat pattern shown in 2 beats | **Clap-back**: repeat 3 taps heard. |
| K13 | Jump an obstacle | A bar sweeps; press jump at the time; level 3 double bars | **Rope skip** [`rope_ladder`] sweeping. |
| K14 | Balance | Hold a tilting stack level with left-right | **Tea tray**: keep a [`book_stack`] on a tray. |
| K15 | Cut or slice | Move to cut a line in the right place | **Cut the rope** to drop a [`barrel`]. |
| K16 | Pour and fill | Hold to pour, release at a fill line | **Fill the trough** [`water_trough`]. |
| K17 | Stack | Press to drop a block onto a stack; align | **Stack the crates** [`crate_stack`]. |
| K18 | Chase and tag | Move to touch a moving small thing before the fuse | **Tag the chick** [`bird`]. |
| K19 | Avoid being caught | A watcher turns toward you; stay still when it looks | **Statue freeze**: a [`grave_obelisk`] eyes turn. |
| K20 | Pick the larger or faster | Compare two moving things, press under the larger | **Which is bigger**: two [`boulder_round`]. |
| K21 | Fix a broken thing | Move a piece into a hole | **Put the cog back** in a [`pipe_run`]. |
| K22 | Spin and unwind | Rotate a crank with direction presses in a circle | **Wind the well**: [`well`] crank. |
| K23 | Remember and select | Show a picture 1 s, hide it, choose which changed | **What moved**: 4 [`pillar`]. |
| K24 | Timing a swing | A pendulum; press when it passes the centre | **Bell pull**: [`ships_wheel`]-like swinging weight. |

### Hosts, bosses and the 2-player part

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| H1 | Nine stage hosts with a story card each | Introduce a stage with a short card (2-3 lines), choose its pool of microgames, set theme and music. | Nine hosts using `h_*` bodies: [`h_mascot`], [`h_critter`], [`h_trainer`], [`h_rookie`], [`h_explorer`], [`h_healer`], [`h_hunter`], [`h_farmer`], [`h_builder`]. |
| H2 | Boss microgame, one per stage | Longer, multi-phase game, no clock, ends the stage; restores a life on a replay. | Our **bosses**: a bigger two-or-three step game from one kind K1-K24 combined, e.g. dodge then press. |
| H3 | Remix hosts | Pick 2-3 games from earlier stages and run them quickly; score by speed. | Same rule; reuse pools. |
| H4 | The spoof of an older game (classic console jokes) | A short game drawn like an old console; the details are the original's trademark. | Replace with our own old-console-style microgames (flat 2-colour pictures); not copying the original's. |
| H5 | 2-player opponent | A person on the same device; best of five. | An AI opponent in the same 4 games; skill level set by data. |
| H6 | Jump-rope bonus | Endless one-button rope jumps until a miss. | K13 with endless speed-up. |

## 6. Goals and achievements

- **Goal**: clear every stage and its boss; later score as high as you can before four lives are lost.
- **Lose**: four missed microgames in a row of play; the stage restarts.
- **Win**: the stage's boss won.
- **Achievement kinds** (own words): 1) first microgame won; 2) first stage cleared; 3) first boss won; 4) clear a stage without losing a life; 5) win 20 in a row; 6) reach speed level 3; 7) win a level-3 microgame; 8) get a life back from a boss; 9) all 11 main stages cleared; 10) a remix stage cleared; 11) unlock a bonus toy; 12) all bonus toys; 13) 30 microgames in one run; 14) win a 2-player game against the AI; 15) 100 wins total; 16) win all 24 kinds at least once; 17) win with 0 seconds left; 18) clear an extra stage; 19) cheer streak; 20) score table top.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Names "WarioWare", "Wario", all stage-host characters and their stories | Our nine hosts above, our own story cards (written new) |
| All 213 specific microgames and their pictures and jokes | The 24 kinds above, each given new pictures and a new order word |
| Classic-console game spoofs | Own flat retro-style games (H4) |
| Music and jingles | Our own short beat loops, win/lose/speed-up fanfares |
| The bonus toys list | Our own 12 toys (8 single, 4 two-player) |
| Stage themes list and names | Our own: generic words (sports, nature) are allowed |

Not-allowed list for a building agent: character names, stage names, the exact microgame list, jokes, the spoof games, music, the title word.

## 8. Match against what we already have

**Base**: the walking sim (`game.cpp`) is the closest: it has fixed levels, a goal, LEVEL CLEAR, a level chain and one text label. Every microgame is a very short walking-sim-style level with a clock. Sandbox is not used.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Fixed one-screen camera | `cam.offset` top-down | 55 | A record with a fixed camera; no scrolling needed |
| M2 Order word on screen | HUD text label | 60 | Centre text for 1 beat |
| M3 D-pad plus one button input | keyboard WASD + Space | 80 | Only mapping |
| M4 Beat timing (8 beats) with bomb fuse | none; no timer or HUD bar | 10 | Clock and fuse drawing |
| M5 Win/lose jingle and life cost | `sound` ids (level_clear, game_over) | 55 | Reuse sounds; add lives counter |
| M6 Three levels per microgame | records as data | 40 | Per-record `level` parameter |
| M7 Speed-up and level-up | none | 5 | Global tempo variable that scales clock |
| M8 Boss microgame | none | 5 | A multi-step record |
| M9 Four lives | sandbox health 20; none in walking sim | 15 | Counter and game over |
| M10 Stage queue and ordering | `level chain` (`next`) | 40 | Random pick from a pool; chain exists only in order |
| M11 Stage unlock and map | `user://levels.json` progress | 30 | Per-stage cleared flags; stage screen |
| M12 Replay score | `achievements` tallies | 25 | Score counter and high-score list |
| M13 Bonus toys unlock | none | 5 | Unlock list |
| M14 Two-player | none | 0 | AI opponent (see section 5 H5) |
| M15 Sounds and music | 54 sound ids, two music loops | 55 | Add beat loops and jingles |
| M16 Menus: stage screen, game over | main menu NEW GAME/CONTINUE | 40 | Stage select |
| M17 Cutscene story card | none (no dialogue boxes) | 10 | A text card |

### AI things (the 24 kinds, hosts and bosses)

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| K1 Press at right moment | none | 10 | New check and moving prop |
| K2 Dodge falling things | none (no hazards in walking sim) | 15 | Falling props with a hit test |
| K3 Catch falling things | pickups (coin, gem) walk-over | 35 | Same pickup test; add falling item |
| K4 Odd one out | pickups, props | 40 | Pick the right prop by touch |
| K5 Mash | none | 5 | Count presses |
| K6 Hold and release | none | 5 | Charge value |
| K7 Aim and fire | `bow.cpp` (sandbox) | 35 | Shoot at target in walking sim; moves only in sandbox |
| K8 Maze steer | walking level with walls | 55 | A small maze level with a goal |
| K9 Find the hidden thing | notables, pickups | 45 | Item pickup among clutter |
| K10 Match | none | 15 | Choice by touch |
| K11 Count | none | 5 | Number entry |
| K12 Rhythm echo | none | 5 | Beat input |
| K13 Jump over | jump and gravity | 50 | Moving bar prop; jump check |
| K14 Balance | none | 0 | Needs physics (none) |
| K15 Cut | none | 5 | Pick edit |
| K16 Pour | none | 5 | |
| K17 Stack | none | 5 | |
| K18 Tag chase | creature wander | 45 | Creature that runs; touch to win |
| K19 Freeze | none | 10 | Watcher turns on a timer |
| K20 Compare size | none | 15 | Pick prop by touch |
| K21 Fix piece | none | 10 | Carry item to hole |
| K22 Crank | none | 5 | |
| K23 Remember | none | 5 | |
| K24 Swing timing | none | 5 | Pendulum prop |
| H1 Nine hosts | `h_*` bodies | 70 | Pick and place; story card missing |
| H2 Boss microgame | none | 5 | Two-step records |
| H3 Remix | records chain | 25 | Pool of old records |
| H4 Old-console spoofs | none | 5 | New art |
| H5 AI opponent in 2-player | auto-player | 15 | Bot plays the same microgame |
| H6 Jump-rope bonus | K13 | 40 | Endless speed up |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 213 microgames content | `prompts.json` records | 10 | Mass authoring of micro records |
| F2 9 stages, 2 remix, 4 extra | `level chain` | 30 | Stage data |
| F3 Level difficulty 3 per game | data fields | 40 | Parameter tables |
| F4 Short sessions 3-5 minutes | any record | 70 | |
| F5 Achievements | `achievements.cpp` | 70 | List; new counters |
| F6 Stream events | `events the stream hears` | 80 | win, died events |
| F7 Auto-player plays microgames | walking-sim bot | 10 | Bot knows nothing of the order word or items |
| F8 PS1 renderer look | `core/ps1.cpp` | 80 | Props already in the style |
| F9 Menu and loading screen | `_menu`, loading screen | 70 | Reuse |
| F10 Save progress | `walking sim progress` | 35 | Stage flags |

Counts: mechanics 17 + AI things 30 + features 10 = 57 rows. At 80 or more: 3 (M3, F6, F8) of 57 (5%).

## 9. To build (everything under 80)

**Code**
1. Beat clock with bomb fuse, lives, speed-up and level-up (lifts M4, M5, M7, M9; every kind K1-K24 needs it).
2. Microgame runner: pick from a pool, show the order word, judge win/lose at the end, hand off to the next (M10, M12, M16, M17, H3).
3. Input checks: moment-press, mash, hold-release, rhythm, crank (K1, K5, K6, K12, K22, K24).
4. Falling/moving prop test for dodge, catch, jump-over, tag (K2, K3, K13, K18, K19).
5. Boss as chained steps (M8, H2); unlocks and stage map (M11, M13).
6. Bot that reads the order word and plays each kind (F7, H5).
7. Physics kinds (K14, K15, K16, K17) need basic rigid-body support: none today.

**Model / art**
- Mostly existing props (list in K1-K24); new: moth, marble, tray, rope-skip bar, bell, retro 2-colour sprites for H4.
- picture wanted: a one-screen microgame with order word and fuse in PS1 style.

## 10. Not verified

- Looked up: Wikipedia (release 2003, 4 lives, 213/210+ microgames, nine stages); Super Mario Wiki (stages, timing 8 beats = 4 s, 3 levels, boss rules, bonus games 12, 2-player 4 games).
- Unconfirmed: microgame counts before each boss (9 and 14 from a search summary, 12 for the intro from the wiki: conflict); how many speed steps exist; stage duration and total length (memory).
- From memory: stage map menu, jingle details.
- Read in our project: only WHAT_WE_HAVE.md.
- Doubt: the 4 extra "tower" stages are stated by the wiki; I assumed they replay the main kinds.
