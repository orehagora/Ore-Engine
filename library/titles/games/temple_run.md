# Breakdown: Temple Run (2011, the original single-player mobile game)

Facts looked up on Wikipedia (Temple Run) and search-result summaries of a 2011 iMore review and TV Tropes. Anything unconfirmed is marked "(memory)".
Edition: the 2011 original only. Temple Run 2 and spin-offs (giant monster, mine carts, zip lines, ice slides, daily quests) are left out.

## 1. Core idea

An endless third-person runner: you start running down a narrow ruined path with a pack of pursuers behind you, never stopping. You steer by swiping to turn at corners, jump, slide and lean, to dodge obstacles and collect coins. One mistake slows you and the pursuers close in; a second ends the run. Cannot be removed: forced forward motion that speeds up, one-gesture reactions, a pursuer always behind, endless generated path, coins and score.

## 2. Mechanics

**Camera and view**
- **Behind-the-back third person**, fixed distance, looks down the path [Wikipedia: the explorer is seen from behind; memory for distance].
- **Turns pivot the camera (new mechanic)** 90 degrees around each corner (memory).

**Movement**
- **Auto-run**: the runner never stops [Wikipedia]. The game speeds up as you play [Wikipedia]; exact curve not published (memory: capped around a top speed).
- **Turn (new mechanic)**: swipe left or right at a corner [Wikipedia].
- **Jump (jumping)**: swipe up; **slide**: swipe down [Wikipedia].
- **Lean (lane switching)**: tilt the device to move sideways inside the path [Wikipedia]. Keyboard version: A/D to lean.
- **Path width (new mechanic)**: about 3 lanes' worth of space (memory).

**Combat**
- None. The pursuers only matter as the loss condition.

**Resources**
- **Coins (collectibles)**: gold worth 1, red worth 2, blue worth 3 [Wikipedia]; collected coins fill a meter at top left [Wikipedia].
- **Power-ups** (bought and upgraded with coins): coin magnet, invisibility or a shield-like save, a speed boost [search summaries; exact list memory]; timed; longer when upgraded.
- **Extra characters (new mechanic)**: unlocked with coins [Wikipedia].
- **Real-money coin buys** exist [Wikipedia]; excluded here.

**World rules and hazards**
- **Obstacles (hazards)**: large barriers and gaps in the path, water to fall into [Wikipedia]; tree roots to jump, low branches to slide under, fire traps, large trunks, wall gaps [iMore summary].
- **Turn gating (new mechanic)**: path forks at 90-degree corners; missing a turn runs you off the path or into a wall (memory).
- **Game over**: hit a large obstacle, fall into water, or be caught by the pursuers [Wikipedia].
- **Stumble (new mechanic)**: a small obstacle hit makes the runner trip and lets the pursuers close; a second stumble soon after ends the run (memory).

**Survival, time, saving**
- **Score**: distance shown top right with the run's coin total beneath [Wikipedia]; score is distance-based with coin bonuses (memory). World record reported at 67,702,984 [Wikipedia].
- **Progress save (save slots)**: coins, unlocks and upgrades persist (memory).
- **UI (score counter)**: coin meter top left, score top right [Wikipedia]; pause button (memory).

## 3. Themes and features

- Jungle-temple ruin: stone walkways, rope bridges over water, overgrown roots (memory).
- Tone: tense, light, arcade; no story beyond the fleeing explorer.
- Platforms: iOS 4 Aug 2011, Android 27 Mar 2012, Windows Phone 2013, arcade Nov 2013 [Wikipedia].
- Unlockable characters and power-up shop; leaderboards (memory).

## 4. Level layout and count

- **Layout style**: no levels. The path is built from short straight segments joined by corners, left or right, stitched at random; obstacle patterns are chosen from a hand-made set and placed at a growing rate (memory).
- **Counts**: segment types in the dozens (memory); one run is a few minutes at most; no end.
- **Progression**: only speed rises; coins fund upgrades between runs.
**Units in play order** (the original's own units; sources in section 10). The game has no levels: the units are its stages of speed in one endless jungle-temple path, in play order:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Speed stage 1: the run's opening stretch of jungle temple walkway | first 500-1000 m (memory) | about 1 minute; new players' first runs often end in 20-60 s (memory) | Auto-run, turns at corners, jump roots, slide under branches, coins |
| 2 | Speed stage 2: the same path, faster, denser obstacles | 1000-3000 m (memory) | about 1-3 minutes (memory) | Fire traps, wall gaps, water gaps under bridges, closer corners |
| 3 | Speed stage 3: near top speed | 3000 m and on (memory) | about 3-5 minutes (memory) | Little time between hazards; power-ups matter |
| 4 | Between runs: the shop | one screen | about 1-2 minutes (memory) | Power-up upgrades and characters bought with coins |

**Unit 1 for our build**: unit 1, the opening 500-1000 m of a jungle temple walkway with corners, roots and branches; about 1 minute first time (memory).

- Never copy: a specific segment, temple or obstacle pattern. Record as "straight, left-turn, right-turn, T-fork, bridge over water, root gauntlet".

## 5. Everything with AI

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | The pursuing pack of demon-like monkeys | Start close behind on the path at run start; chase at the player's speed, cannot be shaken; after the first stumble they close to just behind; a second stumble or a fall ends the run; they run on the path in a bunch (memory: three) | **Skitterpack** [`rat` x3, retinted ember-red]: a bunch of long-tailed rats that scurry in a tight clump |
| E2 | No other creatures | – | – |

## 6. Goals and achievements

- **Goal**: run as far as possible, collect coins, beat your best, unlock characters.
- **Win**: none; a run only ends. Beating your best distance is the win.
- **Lose**: caught, hit a big obstacle, or fall in the water.

**Unit 1 must-complete** (each one a check can tell is done):
- Run 500 m in one run.
- Make 5 corner turns in one run.
- Jump one root and slide under one branch.
- Collect 50 coins in one run.
- **Achievement kinds**: run N metres; run N metres in one go; collect N coins in a run; collect N coins total; reach a speed tier; dodge N roots; slide under N branches; survive a stumble; make N turns in a row; finish a run without jumping; use each power-up kind; fully upgrade a power-up; buy a character; trip and recover; get a blue coin streak; run N seconds with the magnet; cross N bridges.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, the explorer, the idol, the demon monkeys | Own title, an own runner (`s_gamer` or `h_survivor`), a stolen "gem" prop, Skitterpack |
| The characters list and their art | Own `s_*` and `h_*` presets |
| Segment art and traps | Our own level pieces |
| Music and sounds | Our own sounds |
| The game's UI art | Own HUD |

**Not allowed for a building agent**: the original's exact idol-and-monkeys premise, character roster, the shop list, and any segment layout.

## 8. Match against what we already have

**Base**: walking sim (third-person follow camera, endless chunks from a record's `world`). No auto-run, no turns on lanes, no obstacles or hazards.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Behind-the-back camera | Third-person follow camera | 75 | Fixed offset, record data |
| M2 Auto-run | Forced-scroll stage `mode` push (`auto-run`) | 80 | Data (rescored from 35) |
| M3 Speed ramp | Forced-scroll `speed` 6 + `ramp` to `max` 12 | 80 | Tune (rescored from 10) |
| M4 90-degree turns | None; WASD is world-relative | 10 | Corner nodes, input mapped to turns |
| M5 Jump | Jump 1 m | 80 | Tuning |
| M6 Slide | Stances slide (half height, 0.75 s); the scroll stage has no duck under things | 40 | Slide in the scroll stage (rescored from 0) |
| M7 Lean | Forced-scroll keys move across inside the stage | 80 | Path width as data (rescored from 55) |
| M8 Coins | Pickups with pickup sounds (`coin` model) | 70 | Add counter; HUD |
| M9 Coin value tiers | Pack `pickups` give money by name | 60 | Coins on the scroll track (rescored from 35) |
| M10 Power-ups | Pickups, no timed effects | 20 | Timed effect system |
| M11 Obstacles that end the run | Forced-scroll boxes with `hurt` fail the run | 80 | Models over the boxes (rescored from 10) |
| M12 Water death | Forced-scroll `pit` 4 m under the start fails; segment gaps | 70 | Water drawn in the gap (rescored from 20) |
| M13 Stumble, then death | Forced-scroll `fail_damage` with combat health and `grace` 1 s | 50 | Two-strike rule and the pursuer closing (rescored from 5) |
| M14 Score and coin counters | Forced-scroll HUD (metres, best) and HUD `counter` | 80 | Layout data (rescored from 20) |
| M15 Persistent shop | Pack shops (not saved to disk) | 50 | Save coins between runs (rescored from 10) |
| M16 Characters | Streamer presets | 55 | Choose runner preset |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Pursuing pack | Forced-scroll `catch` 3 m behind the stage point fails (no pursuer drawn) | 40 | A drawn pack at the catch line that closes on stumbles (rescored from 25) |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Endless generated path | Forced-scroll segment generator (weighted templates, seed, calm start) | 70 | Corners: straight runs only (rescored from 45) |
| F2 Segment kit | `bridge_segment`, `rope_bridge`, `stone_wall_segment`, `log`, `tree_*`, `fence_segment` | 80 | Reuse pieces as segments and obstacles |
| F3 Obstacle patterns | Segment templates (`boxes`, `hurt`, `lane`) | 70 | Models over boxes (rescored from 55) |
| F4 Temple look | `temple_pyramid`, `idol_head`, `vine_pillar`, `sandstone_wall` | 85 | Reuse |
| F5 Water edges | `water_ripple` texture, `lily_pad` | 45 | Water pit |
| F6 Achievements | Per-base list and counters | 70 | Distance and coin stats |
| F7 Game over flow | Forced-scroll run restart; results panel GAME OVER, PLAY AGAIN | 80 | Data (rescored from 25) |
| F8 Auto-player | Forced-scroll auto-player picks the clear lane, jumps low things and gaps | 70 | Turns at corners (rescored from 15) |
| F9 Sounds | `coin`, `jump`, `game_over`, `hit` | 80 | Reuse |
| F10 Unit 1 jungle walkway opening | Forced-scroll stage with the runner segments and temple props | 70 | Corners and slide missing (M4, M6) |

Counts: mechanics 16, AI 1, features 10 = 27. At 80 or more: 10 of 27 (37%): M2, M3, M5, M7, M11, M14, F2, F4, F7, F9.

## 9. To build (everything under 80)

### Code
1. **Corners and slide on the forced-scroll stage** (M4 10, M6 40, F1 70, F8 70, F10 70).
2. **Obstacle models over segment boxes** (F3 70).
3. **Stumble state and water drawn in gaps** (M12 70, M13 50).
4. **Pursuer drawn at the catch line, closing on stumbles** (E1 40).
5. (done: scroll HUD and results panel).
6. **Coin tiers and timed power-ups** (M9 60, M10 20).
7. **Persistent coins and shop** (M15 50).
8. **Bot that turns at corners** (F8 70).

### Model / art
1. Retint three `rat` models ember-red for the pack.
2. Slide and stumble clips for the runner.
3. Water pit and corner pieces (F5 45).

## 10. Not verified

- Looked up: Wikipedia for controls, coin values 1/2/3, obstacles, release dates, game-over conditions, record score; search summaries (iMore, TV Tropes) for roots, fire traps and power-ups.
- From memory: camera distance, lane width, speed curve, stumble rule, number of pursuers, segment counts, exact power-up list and prices, persistence details, path widths.
- Unsure in our code: how well the walking sim's endless chunks can be forced to corridors; not opened.
- Owner decision: none beyond replacing the pursuer.
- Deepen pass 30 Nov 2026: no new web search. The game has no levels; the unit table lists its speed stages and the shop, with every distance and minute from memory. Rescored 14 section 8 rows against WHAT_WE_HAVE's forced-scroll stage (auto-run, ramp, hurt boxes, pit, catch line, HUD, segment generator, auto-player), stances slide, pack shops and the results panel: 15% -> 37%; added F10.
