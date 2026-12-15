# Breakdown: I'm on Observation Duty (2018, the first game of the series; single player)

Facts came from the Steam store page of the first game (release 14 Dec 2018, single-player, rooms watched by live cameras, reports with type and place) and search summaries of fan anomaly guides for the later games (4, 5 and 6). Fandom and the guides' own pages refused or returned nothing, so most first-game numbers are "(memory)".
Edition: the FIRST game only. The sequels add Abyss, Distortion, Ghost, click-and-hold reporting, many locations and more; none of those are counted here unless flagged. The first game's own anomaly kinds are the object-, intruder-, light- and camera-based ones (memory), so those are what section 5 covers.

## 1. Core idea

A small, tense monitoring game. You sit at a desk and watch live camera feeds of a few rooms through a night. Things change: a chair is moved, an object vanishes, a light is off, a figure stands where nobody should be. You must notice each change, then file a report saying what kind and where. Missed changes pile up and, in the end, you lose; a clean night wins. It is a spot-the-difference game made scary by pacing, sound and dim light. Without live cameras, small changes you must remember, and the report-by-type-and-place step, it is not this game.

## 2. Mechanics

### Camera and view
- **Desk view**: a fixed first-person view at a monitor wall; no walking (Steam page: you monitor live footage; memory for the desk).
- **Camera switching**: select one of the room cameras to view full-screen; a thumbnail list shows the others (memory).
- **Camera fixed angles**: each camera never moves; you compare what you saw earlier (memory).
- **Camera picture style**: grainy, slightly green or grey picture with a timestamp (memory).
- **Zoom**: a small zoom on the picture to inspect corners (memory; unsure).

### Observation and memory
- **Live comparison**: you must remember what each room looked like; the game shows no highlight (Steam page: sharp eyes and a good memory).
- **Reference view**: a short look at the normal state of each room at the start of the night (memory).
- **Slow, subtle changes**: some anomalies appear only in one frame region and may not be noticed for a while (memory).
- **Re-checks**: the same room can be changed again later (memory).
- **Room list**: a fixed set of rooms (about 5-8; memory), each watched by one camera.

### Reporting
- **Report menu**: open a form; choose a type and the room (Steam page: report type and location).
- **Type list**: object moved, object gone, intruder, light change, camera fault, other (memory; the later sequels' guides list these types; Abyss and Distortion appear in later ones).
- **Report result**: right report removes the anomaly; a wrong report counts against you (memory).
- **Report limit and time**: reports can be filed any time but a cooldown applies (memory; unsure).
- **Report log**: a list of past reports with times (memory).
- **Report accuracy**: the type AND the room must match; "other" is a catch-all (guide summaries for later games).

### Anomaly life cycle
- **Spawn schedule**: anomalies appear on a timer through the night, rarely more than a few at once (memory).
- **Anomaly pressure**: each unreported anomaly counts; too many ends the night (search summary of the series).
- **Escalation**: an old unreported anomaly may get worse (memory; sequels have clear escalation).
- **Type-based warnings**: some kinds make a sound on appearing (memory).
- **Random choice**: the next anomaly's kind and room are random within the night's list (memory).
- **Clean report**: after a right report the room returns to normal (memory).
- **Intruder threat**: an intruder seen in a room may enter nearer rooms over time (memory; sequels explicit).

### Night structure
- **Night clock**: time runs on a shown clock until a morning time such as 6 AM (a search summary on the sixth game says lasting till 6 AM; the first game's exact times are memory).
- **Win**: survive until morning with fewer than the loss number of open anomalies (search summary).
- **Lose**: too many unreported anomalies (search summary).
- **Game over screen**: a short fail scene (memory).
- **Result screen**: reports right and wrong, anomalies missed (memory).
- **One night**: the first game is a single night with one set of rooms (memory; unsure whether it has more).
- **Modes**: a main run and possibly a harder variant (memory; unsure).

### Presentation
- **Audio**: low drone, creaks, a clock tick, a short sting on a new anomaly (memory).
- **Voice**: English audio only (Steam page: full audio in English).
- **Lighting**: night-dim rooms lit by lamps (memory).
- **Secrets**: the Steam page mentions possible secrets to discover (Steam page).
- **Achievements**: Steam achievements (Steam page).
- **Controls**: mouse only (memory).
- **Saving**: results and achievements saved; no mid-night save (memory).

## 3. Themes and features

- Domestic horror: an ordinary house at night seen through a camera, uncanny rather than gory.
- Slow dread: quiet, long waits and short, sharp changes.
- Low-poly, low-resolution look suits a PS1 picture.
- Supernatural and human threats mixed: moved things, visitors, unseen presence.
- A tiny, cheap game (price was low; Steam page shows about $4.50 now) with an 8-game collection, so length is short.
- Mature content note on the Steam page: frightening monsters.

## 4. Level layout and count

- **Layout**: one building of about 5-8 rooms (memory), each with exactly one camera; the camera angles never change.
- **Count**: 1 location, 1 night in the first game (memory); the series later adds a new location per game (Steam collection of 8 games).
- **Room kinds**: living room, kitchen, hall, bedroom, bathroom, stairs and similar (memory).
- **Object counts per room**: 6-15 small things that can be moved or removed (memory).
- **Pacing**: a quiet first part, then growing anomaly rate to a peak, then dawn (memory).
- **Run length**: about 15-30 minutes (memory).
- **Our layout**: one small house of 6 rooms we invent; 20-30 movable props; 1 night and a second, harder night to meet the depth floor of a replay value.

## 5. Everything with AI

There are no monsters that move on their own except intruders. The anomaly kinds are the "AI things": each is a scripted event with a behaviour. Grouped into behaviour patterns; first-game ones are marked, later-game ones are flagged.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| X1 | Object moved | A prop in the room changes place or turn between two frames; stays until reported; no sound (memory) | **Shifted prop**: a lamp, cup or chair [`mug`, `table_lamp`, `office_chair`] slides a short distance |
| X2 | Object vanished | A prop disappears (memory: guide summary for later games) | **Missing prop**: `picture_frame`, `book_stack` removed |
| X3 | Object added or changed | A new prop appears or its look changes (memory) | **Extra prop**: a `cardboard_box` appears in a corner |
| X4 | Light anomaly | A light turns on that was off, or gets brighter; only adds light (guide summary) | **Lamp on**: a `floor_lamp` switches on |
| X5 | Darkness change | A room gets darker; in later games this is a different type (guide summary) | **Dim**: the `ceiling_light` goes out |
| X6 | Camera fault | Grain, colour shift or lost picture (guide summary) | **Static burst**: a noise wash on one camera |
| X7 | Intruder standing | A humanoid stands still in a corner or by a doorway, sometimes looking at the camera (guide summary) | **Lurker** [`wrapped_shambler`]: a bound, gaunt figure that stands |
| X8 | Intruder moving | A humanoid moves toward the camera over time (guide summary: the "moving towards you" example in a later game) | **Creeper** [`wraith`]: a floating hooded figure that glides nearer |
| X9 | Intruder crouched or hidden | A figure squats or hides behind furniture (guide summary: man squatting) | **Squatter** [`goblin`]: a small hunched figure |
| X10 | TV or radio on | A set turns on or changes channel (guide summary, 4th game; flagged later-game) | **Hum box** [`tv_old`] switches on |
| X11 | Painting changed | A picture changes (guide summary, 4th game; flagged later-game) | **Face-turn picture** [`picture_frame`] |
| X12 | Door open or closed | A door position changes (memory) | **Door swing** [`door`] |
| X13 | Other / unlisted | Any change that fits none of the types, for example escalators running the same way in a later game (guide summary) | **Odd one**: a fixed oddity |
| X14 | Abyss (a growing dark hole), Distortion and Ghost | Later-game kinds: a black hole that grows; a bent object; a ghost (search summaries). NOT in game 1 | not used |
| H1 | The desk operator (the player) | No body; the player never appears (memory) | n/a |
| H2 | Voice or caller (memory) | A phone message gives hints (memory; unsure) | **Radio voice**, text only |

## 6. Goals and achievements

- **Goal**: survive the night by filing correct reports.
- **Win**: reach morning with open anomalies below the limit.
- **Lose**: too many open anomalies (search summary).
- **Achievement kinds**: first right report; first wrong report; report an intruder; report every anomaly kind in one night; night with zero wrong reports; night with zero missed; report in under 10 seconds; find a secret; read every note; every room reported at least once; a night finished on hard; zero reports for the first half (and still win); 10 reports in a row right; catch an anomaly just before it escalates; report each type at least 3 times; finish three runs; find all secrets; finish under the clock.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title and the studio's name | Our own prompt title |
| The original house, its rooms and camera angles | Our own invented house from rules in section 4 |
| The specific anomalies in each room (the exact list) | Our own set generated from kinds in section 5 |
| The names and look of recurring figures | Our `wrapped_shambler`, `wraith`, `goblin` |
| The series' soundtrack and stings | Our `ambience` and sounds |
| The report-form art and menu look | Our own screen |
| Collection and series names | None kept |

Not-allowed list for a building agent: no original room, house, anomaly list or camera angle; no recurring series character; no original sound; no menu art.

## 8. Match against what we already have

**Read first:** the project has no security-camera view, no multiple cameras, no menu forms and no timers (WHAT_WE_HAVE sections 1, 6 and 7). Creatures only wander; there is no scripted spawn system. A fixed desk view would be a walking-sim variant with a locked body. The text label is the only HUD in the walking sim.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Desk first-person view | first-person eye, locked | 50 | Lock the body. |
| M2 Camera switching | none | 10 | Several camera points, render one. |
| M3 Fixed camera angles | `cam.offset` | 30 | Per-camera offset. |
| M4 Grainy camera look | PS1 renderer | 45 | Add noise tint. |
| M5 Zoom | none | 5 | |
| M6 Live comparison | none | 0 | Needs no code; design only. |
| M7 Reference view | none | 20 | |
| M8 Subtle changes | prop placement | 40 | Move small props. |
| M9 Re-checks | none | 15 | Timer. |
| M10 Room list | fixed level items | 70 | Level of rooms. |
| M11 Report menu | pause menu | 25 | New form. |
| M12 Type list | menu choices | 30 | |
| M13 Report result | achievement tally | 20 | |
| M14 Report limit | none | 10 | |
| M15 Report log | text label | 25 | |
| M16 Report accuracy | none | 15 | Compare type and room. |
| M17 Spawn schedule | `_try_spawn` timers | 30 | Scripted events instead. |
| M18 Anomaly pressure | none | 10 | Counter. |
| M19 Escalation | none | 5 | |
| M20 Warnings by type | sounds | 55 | Reuse. |
| M21 Random choice | seeded random | 60 | |
| M22 Clean report | none | 10 | |
| M23 Intruder threat | creatures `hostile` | 25 | Cannot enter a view; code new. |
| M24 Night clock | `sandbox.day` | 35 | Walking sim lacks one. |
| M25 Win rule | LEVEL CLEAR | 60 | |
| M26 Lose rule | death | 25 | |
| M27 Game over screen | KNOCKED OUT screen | 40 | |
| M28 Result screen | RUNS text | 50 | |
| M29 One night | fixed level | 70 | |
| M30 Hard mode | none | 15 | Data. |
| M31 Audio | music loops, ambience | 60 | Dungeon ambience. |
| M32 Voice | none | 5 | |
| M33 Lighting | omni lights, ambient | 60 | Lights toggle needs code. |
| M34 Secrets | `secret_found` sound | 40 | |
| M35 Achievements | `achievements.cpp` | 80 | Data. |
| M36 Controls (mouse) | mouse buttons | 75 | |
| M37 Saving | `levels.json` | 40 | |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| X1 Object moved | none | 10 | Prop tween. |
| X2 Object vanished | none | 15 | Hide prop. |
| X3 Object added | none | 15 | Show prop. |
| X4 Light on | omni lights | 25 | Toggle. |
| X5 Dim | ambient | 25 | |
| X6 Camera fault | none | 5 | |
| X7 Intruder standing | `wrapped_shambler` [humanoid] | 55 | Model yes; stand pose. |
| X8 Intruder moving | `wraith` [flyer] | 55 | Slow chase exists. |
| X9 Squatter | `goblin` | 55 | |
| X10 TV | `tv_old` | 55 | Switch on. |
| X11 Painting | `picture_frame` | 40 | |
| X12 Door | `door` | 70 | Open/close exists. |
| X13 Other | none | 10 | |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| L1 A house of rooms | `house_small`, `cottage_round` | 50 | Needs interiors. |
| L2 Furniture | `desk`, `sofa`, `bookshelf`, `bed`, `table_lamp`, `mug` | 90 | As is. |
| L3 Interior walls | `plaster` texture | 45 | |
| L4 Camera monitors | `crt_monitor`, `flat_monitor` | 85 | |
| L5 Ambience | `ambience room` | 80 | |

Counts: mechanics 37 rows, AI 13, features 5 = 55 rows. At 80 or more: 4 of 55 (7%): M35, L2, L4, L5.

## 9. To build (everything under 80)

Code:
1. **Multi-camera view**: several fixed viewpoints, switching, a monitor wall. Lifts M2, M3, M4, M5.
2. **Anomaly director**: event table by kind and room, timer, escalation, limit, clean report. Lifts M17-M19, M22, X1-X13.
3. **Report form**: choose type and room, check against the live event. Lifts M11-M16, M26.
4. **Prop events**: move, hide, show, light on, dim, door, set on. Lifts X1-X6, X10-X12.
5. **Night clock and win rule**: morning time, results screen. Lifts M24, M25, M28.
6. **Intruder behaviours**: stand, creep, hide. Lifts M23, X7-X9.

Model / art:
- A set of small interior rooms; a camera look (grain, timestamp); an intruder animation (stand, glide, squat).
- picture wanted: the monitor wall with six small feeds, in our own style, for the HUD.

## 10. Not verified

- Looked up: Steam store page of the first game (release date, single-player, description, rooms and report types, English audio, price, platforms); search summaries of fan guides to later games (anomaly type lists: object movement, intruder, object disappearance, light anomaly, camera malfunction, Painting, TV/Radio, Other; Abyss and Distortion in later ones; ends at 6 AM in game 6; too many unreported anomalies loses).
- Still from memory: the first game's room count, camera count, anomaly count, night length, spawn timing, report cooldown, wrong-report penalty, escalation, hard mode, sounds, controls, save, secrets and the exact type list of game 1.
- Refused: Fandom, the guide sites for game 1 returned nothing; Wikipedia has no page.
- Edition risk: anomaly kinds X10, X11, X14 come from sequels and are flagged; game 1 may not have them.
- Unsure: whether game 1 has one night or several.
- Read in our project: only `library/titles/WHAT_WE_HAVE.md`.
