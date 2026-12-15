# Breakdown: Asteroids (1979, single player, one wrapping screen)

Facts: Wikipedia "Asteroids (video game)" and a web search for scoring (several wiki and archive pages agreed on the point values). A code-disassembly site was tried but showed no gameplay text. Anything not found is marked "(memory)".
Our side: `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

A small ship in the middle of an empty screen turns, thrusts and fires into a field of drifting rocks. The ship keeps its drift (it slows only when you stop thrusting), the screen wraps on both axes, and each rock splits into two smaller, faster ones when shot. Flying saucers cross now and then and shoot at you. You lose a ship on any touch or hit; a panic button teleports you at random. Without drifting inertia, wrap-around, splitting rocks or the saucers it stops being this game.

## 2. Mechanics

**Camera and view**
- **Fixed single screen**: top-down, wrap-around on both axes (what leaves one edge enters the other); one screen, no scroll.
- **Vector look (new mechanic)**: thin white lines on black (vector display); no fills.
- **HUD (score counter)**: score, high score and ships left shown as small ship icons.

**Movement**
- **Rotate (new mechanic)**: left and right buttons turn the ship in place.
- **Thrust (spaceflight)**: pushes the ship along its facing; it keeps drifting in that direction and slows to a stop when thrust is released (the article says it eventually stops; rate of slowing is (memory)).
- **Hyperspace**: the ship vanishes and reappears at a random spot; it can blow up or land on a rock. Exact chance of self-destruct (memory, it rises with the wave).
- **Wrap (wrap around)**: ship, rocks, shots and saucers all wrap round the screen edges.

**Combat**
- **Fire (shooting)**: a short straight shot from the nose that flies a limited distance (range and speed: memory); bullets on screen at once are capped at 4 for the player (memory).
- **Rock split (new mechanic)**: a large rock shot becomes two medium; a medium becomes two small; a small vanishes. Smaller pieces are faster and harder to hit.
- **Big saucer (enemy ai)**: appears periodically; shoots in random directions, aims badly; slow.
- **Small saucer (enemy ai)**: fires often and aims at the ship; its aim tightens as the score rises. After 40,000 points only the small saucer appears.
- **Edge-lurk exploit (new mechanic)**: saucers can aim only when both are on screen; hiding at the opposite edge and shooting across the wrap was possible and was patched later.
- **Collision (one hit death)**: any touch between the ship and a rock, saucer or saucer shot destroys the ship; the player's shots can destroy saucers and rocks; saucer shots can destroy rocks too (memory).
- **Rock cap (new mechanic)**: at most 26 rocks at once; if the cap is reached, splits produce fewer pieces.

**World rules**
- **Waves (enemy waves)**: a wave starts with several large rocks (4 at wave one, 2 more each wave up to 11 or 12: (memory); one source says maximum 12); clearing every rock and saucer starts the next; difficulty peaks at scores of 40,000 to 60,000.
- **Respawn (new mechanic)**: the new ship appears in the middle once it is clear of danger (memory).

**Resources and scoring**
- **Rock points (score)**: large 20, medium 50, small 100 (cross-checked in search sources); a whole large rock is 520 in all.
- **Saucer points (score)**: big 200, small 1000.
- **Lives**: 3 to 5 ships by setting; an extra ship every 10,000 points.
- **Score rollover**: the display turns over at 99,990.
- **Two-player alternate**: turns end on a lost ship (memory).

**Saving and UI**
- **Sound (music ambience)**: 13 effects from custom circuits (no sound chip); a two-note "heartbeat" that speeds up as a wave goes on.
- **High score**: kept until the machine is off; initials entry (memory).

## 3. Themes and features

- Tone: lonely, spare, jumpy; a bright thin outline in the dark.
- Modes: one arcade endless game; two-player alternate.
- No story, nothing but the screen.

## 4. Level layout and count

- One empty screen; no walls, no obstacles beyond rocks and saucers.
- Rock waves: unlimited; the starting rock count rises by two per wave to a cap (11 or 12).
- Saucer visits: one at a time, at timed intervals that shorten as rocks fall (memory).
- A wave takes 30 to 90 seconds (memory); a game lasts as long as you survive.

**Units in play order** (the original's own units; sources in section 10). The game has one endless screen, so the units are its waves and score bands, in play order:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Wave 1: empty black screen, abstract (no kind of place) | one wrapping screen, 4 large rocks (memory) | about 1-2 minutes (memory) | rotate, thrust and drift, wrap, splitting rocks, the first big saucer |
| 2 | Waves 2-3 | 6 then 8 large rocks (memory) | about 1-2 minutes each (memory) | more pieces at once, saucers come sooner as rocks thin out (memory) |
| 3 | Waves 4 onward to the start cap | 10 to 11 or 12 large rocks (memory); 26 rocks on screen at most | 2-3 minutes each (memory) | the rock cap; splits give fewer pieces when it is full |
| 4 | Score past 10,000 | any wave | reached in about 5 minutes (memory) | first extra ship; small saucers appear more |
| 5 | Score 40,000 to 60,000 | any wave | 20 minutes or more (memory) | only small saucers, tighter aim; the hardest band |
| 6 | Score past 99,990 | any wave | an expert's long game | the score turns over to zero |

A beginner's game of 3 ships lasts about 3-6 minutes (memory).

**Unit 1 for our build**: wave 1 on one wrapping screen with no kind of place (an empty dark field), 4 large rocks, about 2 minutes.

## 5. Everything with AI

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Large rocks | Drift in a straight line at a slow random speed, wrap; split into two mediums when shot; touch kills the ship; 20 points | **Boulder** [`boulder_round`]: big faceted round rock; same rules. |
| A2 | Medium rocks | Faster, wrap, split into two smalls; 50 points | **Rock** [`rock_large`]: slab-sided chipped rock. |
| A3 | Small rocks | Fastest, wrap, vanish when shot; 100 points | **Pebble cluster** [`rock_small`]: three small stones. |
| A4 | Big saucer | Crosses at a slow speed from a side; shoots random-direction bolts; wraps; 200 points; one at a time | **Brass lantern** [`security_drone`, retinted brass]: hovering lantern with one lens; random shots. |
| A5 | Small saucer | Faster; shoots often with aim at the ship, aim error shrinks as the score rises; 1000 points; only kind after 40,000 | **Needle mine** [`hover_mine`, retinted bronze]: small floating studded ball; aimed bolts. |
| A6 | Saucer shots | Straight lines at a fixed speed, wrap, hurt the ship, can break rocks (memory) | **Spark bolt**: new model, a small bright bead. |
| A7 | Wave manager | Spawns rocks by wave number, caps at 26, spawns saucers on a timer that depends on rocks left and score | wave manager (no model) |

Ally: none. The player's ship is not AI.

## 6. Goals and achievements

- **Goal**: the highest score.
- **Win**: none; there is no win state.
- **Lose**: no ships left.

**Unit 1 must-complete** (each one a check can tell is done):
- destroy every rock of wave 1, down to the last small piece;
- shoot one big saucer;
- survive one hyperspace jump;
- finish wave 1 with at least one ship left and a score of 1,000 or more.

- Achievements: first rock split; clear a wave; clear 5 waves; clear 10 waves; shoot a big saucer; shoot a small saucer; shoot every rock of a wave without hyperspace; use hyperspace and survive; reach 10,000 for an extra ship; reach 40,000; reach 99,990; shoot three rocks with one bullet's path (two kills in a straight line); clear a wave with one ship; shoot a pebble from across the wrap; clear a wave without thrusting; shoot a saucer by wrap-around; survive 60 seconds without firing; lose and still score 5,000; clear a wave with only 5 shots missed; fly from edge to edge twice in one thrust.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name "Asteroids" | **Rockfall** (title is the typed prompt) |
| The triangle ship | A new dart-shaped ship model (new, small) |
| Rock outlines (lumpy vector shapes) | `boulder_round`, `rock_large`, `rock_small` |
| The saucer shape | `security_drone` and `hover_mine`, retinted |
| The two-note heartbeat | Our own two-beat from `music_walk` sounds |
| The thin white vector look | Our PS1 look |

Not-allowed list: the name; the exact rock outlines; the saucer silhouette; the two-note heartbeat as written; the vector line art.

## 8. Match against what we already have

Base it would run on: Walking sim as a fixed level, camera above, new rules. There are no physics objects, no drift, no wrap, no projectiles outside the sandbox (first person).

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Fixed top-down screen | `cam.offset` straight above | 50 | Test it |
| M2 Wrap-around edges | none | 0 | Small teleport rule |
| M3 HUD (score, ships) | one text label | 30 | Counters and ship icons |
| M4 Rotate in place | walking sim turns the body | 25 | Dedicated rotate input |
| M5 Thrust with drift (inertia) | walking sim accel 30, stops at once | 15 | New momentum code |
| M6 Hyperspace | `teleport` for creatures | 30 | Reuse idea for player |
| M7 Fire (limited bullets) | bow shot code, first person | 25 | Straight shot, cap 4 |
| M8 Rock split | none | 0 | New |
| M9 Big saucer random fire | creature bolts | 40 | Random direction |
| M10 Small saucer aimed fire | creature bolts | 45 | Aim error by score |
| M11 Collision destroys ship | sandbox health/hurt | 35 | One-hit death rule |
| M12 Rock cap and wave rules | none | 0 | Manager |
| M13 Wave growth | none | 5 | Counter |
| M14 Rock points, saucer points | stat counters | 25 | Table |
| M15 Lives, extra ship at 10,000 | player health only | 10 | Lives rule |
| M16 Score rollover | none | 0 | Cut (cosmetic) |
| M17 Sound (13 effects, heartbeat) | `shoot`, `explosion`, `hit`, `enemy_die`, `game_over` | 75 | Heartbeat loop is new |
| M18 High score | `achievements.json` pattern | 30 | New field |
| M19 Edge-lurk fix | none | 0 | Cut (rule only) |
| M20 Two-player alternate | none | 0 | Cut |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Large rock | `boulder_round` prop, no motion | 20 | Model done; drift and split are code |
| A2 Medium rock | `rock_large` prop | 20 | Same |
| A3 Small rock | `rock_small` prop | 20 | Same |
| A4 Big saucer | `security_drone` model, static motion set | 30 | Crossing path new |
| A5 Small saucer | `hover_mine` model, flyer motion set | 30 | Same, aimed shots |
| A6 Saucer shot | creature bolt | 50 | Wraps, unaimed or aimed |
| A7 Wave manager | none | 0 | New |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Single wrapping screen | fixed level, TV 276 x 191 | 40 | Wrap is new |
| F2 Endless waves | `next` chain | 15 | Needs an endless loop |
| F3 Main menu | `game.cpp _menu` | 90 | Title only |
| F4 Pause and options | `hud.cpp pause_menu` | 85 | Reuse |
| F5 Achievements | `achievements.cpp` | 45 | New counters |
| F6 Auto-player | walking-sim bot | 5 | New: aim and shoot nearest rock, dodge |
| F7 Game over | `game_over` sound | 40 | Text label |
| F8 Units in play order (waves, score bands) | `next` chain | 15 | Wave counter and score thresholds feed the manager |

Counts: mechanics 20 + AI 7 + features 8 = 35 rows. At 80 or more: 2 of 35 (6%) (F3, F4).

## 9. To build (everything under 80)

**Code**
1. Top-down ship with rotate, thrust and drift, wrap-around world (lifts M1, M2, M4, M5, F1).
2. Rock objects: straight drift, three sizes, split into two, cap 26, waves, points (lifts M8, M12-M14, A1-A3, A7, F2, F8).
3. Straight shots with a cap, collision death, lives and extra ship (lifts M7, M11, M15).
4. Saucers: crossing paths, random and aimed fire, spawn timer, shots that wrap (lifts M9, M10, A4-A6).
5. Hyperspace, heartbeat loop, high score, achievements, shoot-and-dodge bot (lifts M6, M17, M18, F5, F6).

**Model / art**
- New: dart ship, spark bolt. Retints: `security_drone` brass, `hover_mine` bronze.
- picture wanted: the full screen at 276 x 191 to check that a pebble and a spark bolt stay visible.

## 10. Not verified

- Looked up: Wikipedia "Asteroids (video game)" (rotate, thrust, hyperspace, split behaviour, saucer behaviour, 40,000 rule, 3-5 ships, extra ship at 10,000, 26-rock cap, 13 sounds and the heartbeat, vector display, lurking exploit, 99,990 rollover); web search results for scoring (20/50/100 and 200/1000, a whole large rock worth 520, one source giving a 12 cap on starting rocks).
- From memory: 4-bullet cap, shot range, thrust slowing rate, start of 4 rocks and the 11 cap (one source says 12), saucer timer, hyperspace odds, respawn rule, whether saucer shots break rocks, wave length.
- Project: only `WHAT_WE_HAVE.md`.
- Deepen pass 30 Nov 2026: one web search (Wikipedia, arcade-history summaries) for rocks per wave and the bullet cap; neither number was found. New (memory): rocks per wave 4/6/8/10/11-12, minutes per wave, time to reach 10,000 and 40,000, beginner game 3-6 minutes.
- Owner decision: the hide-and-wrap aimed saucer is a signature behaviour; kept, look changed.
