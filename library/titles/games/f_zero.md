# Breakdown: F-Zero (1990 SNES, the first game, single player; all rivals are AI)

Facts came from Wikipedia (F-Zero page) and web search summaries (StrategyWiki and Giant Bomb text as quoted by the search tool; MobyGames; review blogs). Direct reads of Fandom, mutecity and the archive.org manual failed or gave no text. Numbers marked "(memory)" could not be found. Our side comes from `library/titles/WHAT_WE_HAVE.md` only.

Edition: the first F-Zero only (SNES, 1990 Japan). No later machines, boost-meter, tracks, or modes from X, GX or the handheld games.

## 1. Core idea

Fast hover-racing from behind the car, seen on a flat plane that is scaled and rotated to look three dimensional. You race a crowd of rivals around a short circuit for five laps; to stay in the race you must be placed high enough at the end of each lap, so one slow lap ends your run. Your car has an energy meter drained by hits; pit areas refill it. A short speed boost is earned each lap. Cannot be removed: the rear view, the very high speed, the field of about twenty cars, the lap-by-lap rank cut, the energy meter, and the boost earned by finishing laps.

## 2. Mechanics

### Camera and view
- **Rear chase view**: from behind the car, the track drawn as a rotating, scaling flat plane (Wikipedia: Mode 7 rotates and scales one background layer around the vehicle, no polygons).
- **Mini map**: an overview map of the track on screen (memory).
- **Horizon and sky**: a flat backdrop (memory).

### Driving
- **Steering, accelerate, brake**: left and right steer, accelerate button, brake button (memory).
- **Side-shift or drift**: hold a shoulder button to slide sideways in a bend (memory).
- **Top speed**: several hundred km/h, differing per machine (memory for numbers).
- **Machines**: 4 playable hovercars, each with its own performance traits (Wikipedia). One is balanced, one has the quickest acceleration but is fragile, one has the highest top speed but slow acceleration, one is tougher but slower to accelerate (search summaries from reviews). Exact values: (memory).
- **Air**: jump plates throw the machine up and add forward speed (Wikipedia).

### Hazards and track pieces
- **Dash zones**: a ground strip that gives a speed boost (Wikipedia).
- **Jump plates**: launch the car for extra acceleration (Wikipedia).
- **Slip zones**: low-grip areas that slide the car (Wikipedia).
- **Magnets**: pull cars off the centre of the track (Wikipedia).
- **Land mines**: damage the power meter on contact (Wikipedia).
- **Walls and rough edges**: hitting a wall drains power (Wikipedia: walls and collisions drain power); falling off a gap (track edge without walls) loses the machine (memory).
- **Pit area**: a strip you drive through to refill the power meter (Wikipedia).

### Race rules
- **Cars in the race**: 20 including the player (the rule "below 20th place disqualifies" via StrategyWiki search summary; implies 20).
- **Laps**: 5 per race (Wikipedia).
- **Rank gates**: you must cross the line in the top 15 after lap 1, top 10 after lap 2, top 7 after lap 3, top 5 after lap 4, top 3 on the last lap; falling below 20th at any moment also ends the race (search summaries quoting StrategyWiki and Giant Bomb).
- **Super Jet boost**: earns one use per completed lap, up to 3 stored; each lasts about 4 seconds (Wikipedia; search summary for the lap link).
- **Spare machines**: you start each league with 2 spares and earn one at every 10,000 points, max 5 (search summary; Wikipedia says only that points give spares).
- **Power meter**: per machine, drained by mines, walls, and other cars; empty power destroys the machine and costs one spare (Wikipedia gives the drains; the loss rule is memory).
- **Game over**: no spare left when a machine is lost or disqualified (memory).

### Modes and structure
- **Grand Prix**: choose machine, league and class; race all 5 tracks of the league (Wikipedia, search summary).
- **Practice**: a free-run mode on 7 of the Grand Prix tracks (Wikipedia).
- **Leagues**: 3 (Knight, Queen, King) of 5 tracks each, ordered by difficulty (Wikipedia: 15 tracks).
- **Classes**: 4 difficulty levels per league: beginner, standard, expert, master (Wikipedia).
- **Score**: points for rank at the finish and for remaining power (memory).
- **Saving**: none; each Grand Prix is one session (memory).

## 3. Themes and features

- Tone: far-future sport racing, bright and hard-edged (Wikipedia: set in 2560).
- Places (kinds only): a city circuit in three times of day, a desert, a canyon, a port town, a wasteland, ice and snow, a fiery area, a lakeside, a space-like ring (memory: kinds only, no names kept).
- Hidden short-cut variants on three tracks: a path that opens only on another version of that track, closing the old one (Wikipedia).
- Presentation: fast sprite scaling, a short 8-page comic in the manual (Wikipedia; the manual is not copied).

## 4. Level layout and count

- Layout style: closed circuits drawn as a thin ribbon on a grid, with a start line, a pit zone beside the line, ramps and mines on the way, usually tight corners after long straights (memory).
- Counts: 15 tracks in 3 leagues of 5 (Wikipedia); 4 difficulty classes; 3 time-of-day versions of one city track (Wikipedia); 3 tracks carry a hidden route (Wikipedia); 5 laps a race.
- Connection: tracks are raced in a fixed order per league; no free roaming.
- Pacing: leagues rise in difficulty; classes change opponent speed and aggression (memory).
- Run length: a track is a short race of about 1.5 to 3 minutes (memory); a full league run is about 15 minutes (memory).
- Progression gate: the lap rank cut and the spare-machine count. Never copied: any specific track layout, name, or order.

## 5. Everything with AI

All rivals are AI. The race has 19 of them. They do not shoot; they race, bump and follow lines.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| R1 | Rival field (19 cars) | Follow a stored line round the track; speed set by class (beginner slowest to master fastest) (memory for numbers); hold their rank, do not wait for the player; react to track pieces (ride dash zones, jump plates) | **Hover pods** (new model: low wedge hover pod) in 8 colour sets |
| R2 | Same-class pack leaders | The first few cars on higher classes are a little faster than the rest (memory) | **Leader pods** (same model, gold trim) |
| R3 | Collision behaviour | Cars bump and push each other sideways; hits cost power for both (memory) | Same rule on pods |
| R4 | Rival lap stagger | At the start the field is in a grid of 20; rivals pass each other so rank moves on its own (memory) | Start grid, rank list |
| R5 | Opponent mistakes | Faster classes make fewer mistakes; slow classes brake early and drift wide (memory) | Skill value per class |
| R6 | The four named player pilots (rival pilots: none confirmed) | Cosmetic portraits (not AI behaviour) | New pilot faces [`s_robot`, `s_astro`, `h_driver`, `s_biker`] |
| R7 | Mine layers and hazards | Track hazards are static: mines sit still, magnets pull, slip zones slide (Wikipedia) | **Mines** [`hover_mine`] |
| R8 | Pit crew / pit area | No people; the strip refills power (Wikipedia) | **Repair strip** [`landing_pad`] |
| R9 | Track-side crowd and signs | Static background (memory) | **Props** [`billboard`, `floodlight_tower`, `start_gantry`] |

Behaviour patterns: line-follower with class-set speed (R1, R2), bump-and-push (R3), static hazard (R7, R8, R9). Count: 9 rows; no big roster to group.

## 6. Goals and achievements

Goal: finish every race in the league without being cut, win the league on each class. Lose: placed below the lap target, power runs out, or the field leaves you below 20th, with no spare left.

Achievement kinds (our words):
1. Finish a first race.
2. Finish a race in first place.
3. Win a whole league.
4. Win every league.
5. Win a league on the hardest class.
6. Finish a race without touching a wall.
7. Finish a race without using a boost.
8. Use a boost on every lap.
9. Finish a lap in under a set time.
10. Take a hidden short route.
11. Win with each of the four machines.
12. Hit a jump plate and land cleanly.
13. Pass 10 cars in a single lap.
14. Finish with a full power meter.
15. Earn all five spare machines.
16. Win without losing a spare.
17. Drive through a pit zone at low power and survive.
18. Win a practice record on every track.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, logo, "F-Zero" name | New title, e.g. "Skyrail Circuit" (record) |
| The four pilots (names, looks, back-stories) | New four pilots on existing bodies; our own names (record) |
| The four machines, their names and shapes | Four new hover designs on our new pod model, our own names and traits table |
| The 15 tracks, their names, layouts, order, and the leagues | New 15-track set built from rules: our own names, layouts, order (record, level data) |
| The three-times-of-day city track and hidden-route tracks | Our own track with day/evening/night variants and our own short-cut rule |
| Music and sound | New original songs and engine sounds |
| The comic and manual story | New original lines |
| The rival cast | Section 5 pods |

Not-allowed list for a building agent:
- the title, pilots, machines, track names and shapes, league names, tracks' order;
- the songs and jingles;
- the story and comic;
- the real track outlines (no tracing).

## 8. Match against what we already have

Base: walking sim (third-person, flat ground, a goal). Vehicles are not built: "Every vehicle, ball or physics game scores 0-10 here."

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Rear chase camera | third person follow camera, fixed offset | 50 | Place behind, scale with speed |
| M2 Flat scaling track view | endless smooth ground | 25 | Real 3D ribbon instead of Mode 7 |
| M3 Steering, accelerate, brake | walk movement | 10 | Vehicle controller |
| M4 Drift or side-shift | none | 0 | Slip model |
| M5 Four machines with traits | none | 0 | Trait table in a record |
| M6 Dash zones | none | 5 | Zone on track data |
| M7 Jump plates | none | 5 | Launch zone |
| M8 Slip zones | none | 0 | Grip zone |
| M9 Magnets | none | 0 | Side-force zone |
| M10 Land mines | `hover_mine` model; knockback on player | 20 | Damage on touch |
| M11 Walls and collisions | solid items, slope walls | 30 | Wall hit costs power |
| M12 Pit refill strip | none | 5 | Refill zone |
| M13 Power meter | sandbox health bar | 35 | Bar in a new HUD (sandbox-only today) |
| M14 Lap count and rank gates | gates found, goal | 20 | Lap checkpoints, rank table |
| M15 Super jet boost | none | 0 | Boost stock |
| M16 Spare machines | none | 5 | Lives counter |
| M17 Score | text label | 10 | Score counter |
| M18 Leagues and classes | level chain | 20 | Records chain |
| M19 Practice mode | none | 5 | Single-track record |
| M20 Hidden route | none | 0 | Branch track data |
| M21 Mini map | none | 0 | 2D map draw |
| M22 Pause | pause menu | 80 | Works |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| R1 Hover pods follow a line | `race_car_open_wheel`, `go_kart` models; no vehicle AI | 20 | Line-follower; new hover model |
| R2 Leader pods | same | 20 | Speed bonus |
| R3 Bump behaviour | creature knockback | 20 | Car-to-car push |
| R4 Start grid and rank | none | 10 | Grid and rank list |
| R5 Class skill | none | 5 | Skill value |
| R6 Pilot faces | `s_robot`, `s_astro`, `h_driver`, `s_biker` | 85 | Use as is |
| R7 Mines | `hover_mine` | 90 | Place on track |
| R8 Repair strip | `landing_pad` | 85 | Use as is |
| R9 Props | `billboard`, `floodlight_tower`, `start_gantry`, `checkpoint_flag` | 85 | Use as is |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Five-lap closed circuit | fixed level with goal | 25 | Loop with lap gates |
| F2 15 tracks in 3 leagues | level chain | 20 | 15 records |
| F3 Track pieces (ribbon, walls, ramps) | `boost_pad`, `skate_ramp`, `track_kerb`, `road_barrier` | 55 | Kerb and barrier ready; ribbon new |
| F4 Four hover machines | `race_car_open_wheel` | 30 | New hover models |
| F5 Scenery bands | endless world biomes | 40 | Per-track scenery |
| F6 TV picture fit | 276 x 191 | 85 | Fits |
| F7 Sound | jump, land, explosion, hurt, music loops | 40 | Engine hum new |
| F8 Achievements | data lists | 50 | New counters |
| F9 Auto-player | A* walking bot | 5 | New driving bot |
| F10 Ending and class screens | none | 0 | 2D scenes |

Counts: mechanics 22 + AI 9 + features 10 = 41 rows. At 80 or more: 6 of 41 (15%): M22 pause, R6, R7, R8, R9, F6.

## 9. To build (everything under 80)

### Code
1. Hover vehicle controller (steer, accelerate, brake, slide, speed-based camera): M1-M4, M5.
2. Track ribbon with walls, lap checkpoints, rank gates and a rank list: M2, M11, M14, F1, F3.
3. Track zones (dash, jump, slip, magnet, pit, mine): M6-M10, M12.
4. Power meter, boost stock, spare machines and score HUD: M13, M15-M17.
5. Rival line-follower with class skill and bumping: R1-R5.
6. Leagues, classes, practice, hidden-route branches: M18-M20, F2.
7. Driving bot and its counters: F8, F9. Mini map: M21.

### Model / art
- Hover pod model plus four machine variants (new model: low wedge hover pod).
- Track scenery bands for several biomes; track surface textures with painted edges and strips.
- Original songs, engine sounds.
- picture wanted: rear view at 276 x 191 with power bar, lap count, rank, and a rival ahead.

## 10. Not verified

- Looked up: Wikipedia (Nov 1990 release, year 2560, 4 machines, 15 tracks in 3 leagues, 4 classes, 5 laps, Super Jet about 4 s and 3 stored, spare machines, practice mode with 7 tracks, hazards, 3 city versions, hidden routes, Mode 7); search summaries (lap rank targets 15, 10, 7, 5, 3; disqualified below 20th; 2 spares at start, 1 per 10,000 points, max 5; machine trait descriptions). Fandom, StrategyWiki, Giant Bomb, mutecity refused direct reads; the manual PDF had no readable text.
- Still from memory (marked): mini map, drift button, top speeds, exact machine values, scoring, wall and edge rules, energy loss rule, class AI details, track kinds, lap time, run length.
- Doubt: the "7 practice tracks" figure from Wikipedia looks odd against 15 tracks; kept as written, not confirmed elsewhere.
- Flag for the owner: the hover racer's look is the original's trademark; kept as a mechanic with a new model and names.
- Scores from WHAT_WE_HAVE only; no vehicle code exists.
