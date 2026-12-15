# Breakdown: Frogger (1981, arcade, single player)

Facts looked up on Wikipedia (rules, scoring) and a web-search summary of fan and database pages (lane directions, turtles, hazards). Our side comes from `library/titles/WHAT_WE_HAVE.md`.
Anything marked "(memory)" was not confirmed.

## 1. Core idea
One small creature crosses a busy road, then a river, to reach one of five home bays at the top, one screen, no scrolling. Traffic and river objects move along fixed rows at fixed speeds; the player hops one cell at a time and is killed by touching a vehicle, falling in water, or running out of time. The river is crossed only by riding logs and turtles that carry you sideways. Take away the rows of moving things, the one-hop-per-press grid movement or the ride-on-the-river rule and it is no longer this game.

## 2. Mechanics
**Camera and view**
- **Fixed single screen**: top-down view of the whole field, no scroll.
**Movement**
- **Hop (grid step)**: one press moves one cell up, down, left or right (4 directions); no holding to run. Cell size about one lane height.
- **Riding (moving platforms)**: on a log or turtle the frog is carried at that row's speed; being carried off the screen edge kills it.
- **Lane rows (hazards)**: road rows (vehicles, alternating direction) then a safe median strip, then river rows (logs, turtles, alternating direction), then the home row. Fan guide says river rows alternate direction (not cross-checked).
**Combat and hazards**
- **Vehicle hit (one hit death)**: touching any vehicle kills at once.
- **Water (one hit death)**: stepping on river with nothing under you kills at once.
- **Diving turtles**: some turtle groups (groups of two or three) sink on a cycle; standing on one that sinks kills.
- **Extra hazards in later levels**: alligator-like heads that make a home bay deadly or open and close, snakes on logs and the median, otters in the river (names looked up; counts and start levels (memory)).
- **Wrong home (new mechanic)**: hopping into the gap between bays, or a bay already filled, kills.
**Resources and time**
- **Lives**: 3, 5 or 7 frogs by machine setting.
- **Timer per frog (time limit)**: about 30 s, resets for each new frog.
- **Bonus frog (extra lives)**: one extra life at 20,000 points.
**Scoring**
- 10 per forward hop; 50 per frog home; 10 per unused half-second; 200 for a fly or a lady frog (lady frog rides logs and can be hopped on to carry back; fly appears in a bay); 1,000 for filling all five bays.
**World rules**
- **Level step-up (level based)**: filling all five bays starts the next level with faster traffic and more hazards; difficulty eases a little after five levels, then climbs again.
**UI**
- Score, hi-score, lives as small frog icons, timer bar at the bottom.

## 3. Themes and features
- Roadside-to-river crossing; cheerful, bright cartoon tone.
- Two phases in one screen: dodge, then ride.
- Short jingle music and hop, squash, splash and home sounds.
- Attract mode and hi-score table.
- Bonus pickups (fly, passenger frog).

## 4. Level layout and count
- One fixed screen, laid out as: start strip, 5 road rows, median strip, 5 river rows, row of 5 bays (counts of rows (memory), the 5 bays are looked up).
- Only one level exists; it repeats with harder numbers (speed, density, extra hazards).
- Progression: fill all 5 bays, no gate besides that. A run lasts as long as lives last.
- Rule: every row has its own speed, direction and spacing; neighbouring rows go opposite ways.

**Units in play order** (the original's own units; sources in section 10). The unit is one loop of the same screen (road then river, an abstract field seen from above); loops differ only in speeds and added hazards:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Level 1 (road rows, then river rows) | one screen, 5 bays to fill | about 1-2 minutes (memory) | hop, cars and lorries, logs, turtle groups that dive, the timer, bonus fly |
| 2 | Level 2 | same screen | about 1-2 minutes (memory) | faster rows; a floating beast with a deadly mouth in a river row (memory) |
| 3 | Level 3 | same screen | about 2 minutes (memory) | a snake on the median strip or on a log (looked up) |
| 4 | Levels 4-5 | same screen | about 2-3 minutes each (memory) | swimming otters, a beast head blocking a bay for a while, more diving groups (memory) |
| 6 | Level 6 and on (loops) | same screen | about 2-3 minutes each (memory) | speeds ease a little, then climb again with every hazard present |

**Unit 1 for our build**: level 1: one top-down screen of 5 road rows, a safe strip and 5 river rows (memory), 5 bays, about 1-2 minutes.

## 5. Everything with AI
Health: all hazards are one-hit kills of the player; none can be hurt.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| 1 | Cars and small vehicles (road rows, fast) | Slide along a row at constant speed, wrap at the edge, kill on touch; sizes 1-2 cells; row speed rises per level | **Rolling crates on carts** [`cart`]: open plank carts pushed by unseen hands, same speed and spacing rules |
| 2 | Lorries and long vehicles (road rows, slow, long) | Same, length 3 cells (memory), slower | **Hay wagons** [`hay_wagon`] long, slow |
| 3 | Logs of different lengths (river rows) | Carry the player along at row speed; safe to stand on; wrap at edge | **Floating planks** [`log`] retextured pale |
| 4 | Turtles in groups of 2-3, some groups dive | Carry like a log; dive group sinks and rises on a cycle (with a short warning dip); drowns the rider | **Lily-pad rafts** [`lily_pad`]: groups of 2-3 round pads; marked pads sink on a timer |
| 5 | Crocodile heads and bodies | Log that is safe on its back and deadly at its open mouth; in bays a head blocks the bay for a while | **Stonetooth** [`wyrm`] shortened: ridged floating beast; mouth end kills |
| 6 | Snakes (on logs and the median) | Slide along a log or the strip, kill on touch | **Mire adders** [`snake`] |
| 7 | Otters (river, later levels) | Swim across a row quickly and kill on touch | **Whirl eels** (new model): grey eels cutting a ring across the water |
| 8 | Fly in a bay / lady frog | Fly sits a few seconds in a random bay for bonus; lady frog rides a log and is hopped on | **Glim moth** [`bat`, scaled small] in a bay; **passenger hopper** [`snow_slider`] on a log |

The player frog is replaced by **Pipsqueak** [`h_critter`], a small mascot critter (not a frog).

## 6. Goals and achievements
- **Goal**: fill all five bays, then repeat harder, for the highest score.
- **Win**: a level ends when all five bays hold a critter; there is no final win.
- **Lose**: lives run out (a life is lost to a vehicle, water, being carried off the edge, a wrong bay or the timer).

**Unit 1 must-complete** (each one a check can tell is done):
- Reach the safe median strip from the start strip.
- Cross the river on planks or rafts and enter a bay.
- Fill all five bays of level 1 (bay count 5 of 5).
- Finish level 1 with at least one life left.

Achievement kinds:
1. Cross the road once. 2. Reach the river safely. 3. Ride a plank all the way across. 4. Fill one bay. 5. Fill all five bays. 6. Reach level 2, 3, 5, 10 (one each). 7. Finish a crossing with over half the timer left. 8. Catch a bonus moth. 9. Carry a passenger home. 10. Cross without a single sideways hop. 11. Ride a sinking pad and leave in time. 12. Earn a bonus life. 13. Reach 10,000 / 50,000 points. 14. Clear a level without losing a life. 15. Fill a bay in under 10 seconds. 16. Fill a bay on the first level. 17. Beat a level with three lives left.

## 7. What must be renamed or redesigned
| The original's own | Our replacement (where it lives) |
|---|---|
| The frog hero and the lady frog | Pipsqueak and passenger hopper (section 5, row 8) |
| Name "Frogger" and its title music | Our own title and a new jingle in `music_walk` style |
| The exact lane order, vehicle order and log lengths per row | Our own row table (counts only recorded here) |
| Its sprites and screen art | New PS1 rows, bays and strips |

Not allowed for a builder: any frog character, the original row arrangement, its tune, its sprites, the name.

## 8. Match against what we already have
Base: walking sim (grid dodge) is the nearest; no hazards, health or moving platforms exist there.

**Mechanics**
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| Fixed single screen top-down | `cam.offset` straight above, no bounds | 50 | Fix the camera above the field; tune only |
| One-cell hop on a grid | Smooth walking, no step mode | 20 | New grid mover |
| Death on vehicle touch | Creature hit, sandbox only | 20 | New instant-kill hit on the walking base |
| Death in water | Sandbox water, walking only | 10 | New rule |
| Riding moving platforms | None | 0 | New carry rule |
| Sinking turtles | None | 0 | Timed visibility and carry |
| Home bays and fill progress | `goal` and `next` | 30 | Many goals with state |
| Timer per attempt | None | 0 | Counter on HUD |
| Lives and respawn | Death bundle only | 10 | New lives count |
| Scoring and bonus life | Stats only | 20 | Score counter and life threshold |
| Level step-up | `next` chain | 30 | Speed scaling data |
| HUD (score, lives, timer) | One text label | 20 | New HUD pieces |

**AI things**
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| Vehicles in rows | Creatures wander | 10 | New row mover with wrap |
| Long vehicles | Same | 10 | Same |
| Logs | Solid items, static | 10 | Moving and carrying |
| Diving turtles | None | 0 | New |
| Crocodiles | None | 0 | New |
| Snakes | `snake` model, static | 20 | Slide along row |
| Otters | None | 0 | New |
| Fly / lady frog | Pickups exist (`coin`) | 40 | Timed pickup in a bay |

**Features and layout**
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| Fixed one-screen field | Fixed level of `items` | 60 | Place rows as items |
| Road rows and river rows | Ground sheet only | 20 | New row pieces |
| 5 bays | `goal` | 30 | Five goals |
| Endless loop of harder levels | `next` chain | 30 | Reuse with data |
| Achievements | Data lists | 70 | New list, counters for hops and bays |
| Sound set | `hit`, `jump`, `coin`, `game_over` etc. | 80 | Data only |
| Retro look | PS1 renderer | 80 | Data and props |
| Unit loops 1-6 (hazards added per level) | `next` chain with per-level data | 30 | one record per loop: row speeds and which hazards are on |

Counts: 12 + 8 + 8 = 28 rows. At 80 or more: 2 of 28 (7%).

## 9. To build (everything under 80)
**Code**
1. Grid hop mover, lives, timer, death-on-contact (lifts mechanics 2-9, 11).
2. Row mover with wrap and per-row speed, plus carry/riding and sinking (lifts AI 1-4, 7; mechanics 5, 6).
3. Bays as multiple goals and level step-up (lifts mechanics 7, 10; features 3, 4).
4. HUD with score, lives, timer (mechanics 8, 12).
**Model / art**
- Whirl eel (new), lily-pad rafts recolour.
- picture wanted: a top-down mock of the row layout for tuning row speed.

## 10. Not verified
- Looked up: Wikipedia (lives, bays, timer, scoring, level step), a web-search summary of fan pages (turtle groups, hazards, lane alternation).
- From memory: row counts (5 road, 5 river), exact vehicle and log lengths, the level at which each hazard starts, row speeds.
- Our side from WHAT_WE_HAVE only; no code read.
- 30 Nov 2026 deepen pass: web-search summaries (Wikipedia, ExoticA's MAME notes, Technology UK, Giant Bomb) for river hazards and the snake from level 3 on the median or a log. No source gave the level where the floating beast or the otters first appear. New (memory): minutes per level, the start levels of the beast (2) and otters and bay-blocking heads (4-5) in the unit table.
- Flag for owner: the diving-turtle gimmick is the trademark mechanic; kept, looks changed.
