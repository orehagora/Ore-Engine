# Breakdown: The Witness (2016, single player, first-person puzzle exploration)

Facts came from Wikipedia (article text, read in part) and web-search result summaries of guide sites (Digital Trends, Game Revolution, Gamer Ranx, GamesRadar, TrueAchievements). Fandom refused automated reads and was skipped; the wiki.gg-style wiki had no answer. What could not be confirmed is marked "(memory)". Puzzle rule KINDS are recorded; no puzzle, panel layout or solution is.

## 1. Core idea

You wake on an empty island and walk it freely in first person. Everywhere there are glowing panels: a grid with a round start node and a rounded exit, and you draw one unbroken line from start to exit. Each region teaches one rule family by showing it, never by text, then combines it with earlier families. Solving a region's last panel lights a beam; seven or more beams open the way into the central mountain, where the hardest panels wait. Cannot be removed: the line-drawing panel with rules taught wordlessly by escalating examples, and free order of exploration. Without them it is just a walking game.

## 2. Mechanics

### Camera and view
1. **First-person walk camera**: eye height about human; free mouse look; slow walk; a sprint key (memory) at modest speed. Options for field of view and head bob were added by a patch after players reported motion sickness.
2. **Panel focus mode (new mechanic)**: stepping up to a panel and pressing use snaps the view to face it and locks walking; a white border marks the mode; cancel or finish ends it.
3. **Look-from-the-right-spot rule (new mechanic)**: the environmental puzzles only read as one line from one eye position; the game relies on the player finding it by moving the camera.

### Movement
4. **Free walking, no jump**: no jumping, climbing, swimming or combat; the only vertical travel is stairs, ramps, lifts and a few cable-car-like rides (memory on exact kinds).
5. **Collision with a single-height island (new mechanic)**: terrain, steps and walls are solid; the player cannot leave the island's bounds.
6. **Lift and ride objects (level pieces)**: some areas use a moving platform or a ride, started by solving a panel.

### Puzzle rules (the core; each is a rule KIND)
7. **Plain line maze**: draw one line from a start node to an exit along grid edges; the line may not touch itself or reuse a point. Grid sizes from 1x1 up to about 6x6 (memory).
8. **Several starts and exits (new mechanic)**: a panel with more than one start or more than one exit; any valid pairing counts.
9. **Required marks on the path (dots) (new mechanic)**: black hexagon dots sit on edges or nodes; the line must pass through every one.
10. **Region splitting by colour (new mechanic)**: coloured squares sit in cells; the finished line cuts the grid into regions and each region may hold only one square colour.
11. **Pairing stars (suns) (new mechanic)**: a star in a cell must share its region with exactly one other thing of the same colour.
12. **Block shapes (new mechanic)**: shaped tile outlines in cells; the region round them must be exactly that shape, summed over the cells; rotating variants exist (tilted outlines may be rotated), and negative (subtractive) blocks exist.
13. **Edge-count triangles (new mechanic)**: a cell with one to three triangle marks must have exactly that many of its four sides touched by the line.
14. **Rule erasers (new mechanic)**: an eraser mark removes one other rule from the panel; the solver must work out which mark it cancels.
15. **Mirror symmetry (new mechanic)**: two lines are drawn at once, reflected or rotated about the grid centre; both must reach an exit; coloured dots only bind the matching line.
16. **Broken lines and gaps (new mechanic)**: some edges are cut and cannot be crossed; some grids are partly hidden or irregular.
17. **Sound-driven panels (new mechanic)**: panels whose answer comes from listening to tones and matching them (memory on exact form).
18. **Timed or flowing panels (new mechanic)**: panels that change the line as it moves, such as a drawn line that fills, a moving cursor or a line that must be traced against a clock (memory).
19. **Environmental line puzzles (new mechanic)**: a hidden single path made of scattered scenery pieces (branches, pipes, shadows, reflections) that joins when viewed from the correct angle; the panel's start or exit is placed to show where to look.
20. **Panel-light-and-shadow puzzles (new mechanic)**: a panel whose answer is cast as a shadow or reflection from a nearby object or sun position (memory on count).
21. **Combined rules (new mechanic)**: later panels stack two to four of the above.
22. **Teaching sequence (new mechanic)**: each region starts with trivial panels that show a new rule in isolation, then complicate it; wrong answers give a distinct sound and the line resets.

### World and rules
23. **Beam towers (the main goal switch)**: finishing one region's final panel activates a tower that shoots a beam; there are eleven regions; seven or more beams open the mountain (checked); lighting all eleven opens an extra reward (checked); one beam must be reflected up to the mountain from a separate spot in the town (checked).
24. **Door and gate panels (level pieces)**: a panel opens a door, lowers a bridge, powers a lift or turns on a power line elsewhere; the effect can be far from the panel.
25. **Power links (new mechanic)**: some panels run only when another panel (a cable or a socket) has been solved.
26. **Tutorial gate**: the start area is shut until its first panels are solved.
27. **Central mountain (new mechanic)**: a vertical hall with a lock made of many panels in set groups, a lift down, and a final room (checked: orange and green groups plus others).
28. **Optional timed challenge (new mechanic)**: a set of about a dozen generated panels solved against a short clock to a music track (checked: about 12 puzzles, 7 minutes; set to two classical pieces); the panels differ each try.
29. **Hidden alternate ending (new mechanic)**: solving one specific optional environmental puzzle early changes the ending (checked).

### Survival and time
30. **No survival (new mechanic)**: no health, hunger, enemies or timer outside the challenge; day and weather are fixed per region (memory).

### Saving and UI
31. **Auto-save by progress (level flags)**: solved panels stay solved; the game saves automatically on leaving (memory on exact points).
32. **Audio logs (collectibles)**: collectible recordings play quotes read by actors (checked: voiced quotations from philosophers and scientists); picking one up plays it and it can be replayed in the pause menu (memory).
33. **Film theatre (cutscenes)**: a small room playing short film clips (checked); unlocks by finding a door.
34. **No HUD (new mechanic)**: no map, no objective list, no icons; only the world and the panel.
35. **Puzzle-solved feedback (new mechanic)**: a bright line colour and a tone on success; a different tone and a faded line on failure.

## 3. Themes and features

- A quiet empty island with eleven themed regions around a central mountain (checked: eleven).
- Each region has its own plants, buildings and light: orchard-like, desert-like, jungle-like, snow-like, mill-like, etc.
- A bunker start and a cage-lift return after the final puzzle (checked).
- Philosophical audio logs; no spoken plot.
- Large number of panels: over 650 (checked), about 80 hours by the author's estimate (checked).
- Optional environmental puzzles, hidden audio logs and a theatre as discovery rewards.
- Optional timed challenge and an alternate ending.
- Cleanly-lit colour (bright, saturated against pale sky); no horror, no combat.
- Statue-like human figures stand throughout the island (memory), some posed to hint at a puzzle.

## 4. Level layout and count

- **Layout style**: one connected open island, no loading between regions; regions are reachable from a hub-like central place by several paths; many gates are doors a puzzle opens from the other side, so shortcuts form as you progress.
- **Count**: eleven regions plus the mountain (checked); over 650 panels (checked).
- **Pacing**: first hour a short tutorial; after that the player picks any region; each region ramps from one-rule panels to mixed-rule panels and a final panel that lights its beam.
- **Gates**: some regions need another region's solved panel (power, a door); the mountain needs seven beams (checked).
- **Run length**: 20 to 100+ hours depending on completionist play (checked: 80 and 100 quoted).
- **Environmental puzzle placement**: placed at spots with a clean sight line across the island; their start nodes face the right standing point.
- **Layout of panels within a region**: panels are mounted on walls, posts, floors and standing stones near the route; some are across water or high up and only readable from a distance.
- **Our rule**: a replacement island has our own regions, our own panel groups, and a rule family order that is not the original's.

**Units in play order** (the original's own units; sources in section 10). After the start the regions are free in order; the rows follow a common first route:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Start: an underground tunnel opening into a walled courtyard | about 10 panels (memory) | 10-20 minutes (memory) | the plain line maze, the panel focus mode, gate panels |
| 2 | The ground round the start: a gate yard, a small workshop and a small island in the bay | 20-40 panels (memory) | 1-2 hours (memory) | dots, several starts and exits, mirror symmetry, the first environmental puzzles |
| 3-13 | The eleven beam regions in any order (an orchard, a desert ruin, a quarry, a shadow wood, a castle keep, a monastery, a town, treehouses, a swamp, a jungle, a greenhouse bunker) | 11 regions (checked), 20-80 panels each (memory) | 1-4 hours each (memory) | colour regions, stars, block shapes, triangles, erasers, sound and light panels, power links, one beam per region |
| 14 | The central mountain: a vertical hall with caves below | 2 floors and caves (memory) | 3-6 hours (memory) | combined rules, the lock, the final room and the lift back |
| 15 | Optional: the timed challenge room and the hidden ending | about 12 panels in 7 minutes (checked) | 30-60 minutes of tries (memory) | generated panels against a clock |

**Unit 1 for our build**: unit 1, the start: an underground tunnel opening into a walled courtyard about 40 x 40 m with 8-10 panels and one gate panel, about 15 minutes.

## 5. Everything with AI

There are no enemies, allies, animals or merchants in the original; the only things that act on their own are scenery and recordings. One row per thing that might need an AI or an animation.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | The player's body on the island | No AI. Player-driven walking and puzzle drawing. | The streamer's avatar (any `h_*` or `s_*` kit actor) in first person. |
| A2 | Statue-like figures posed round the island | Static; never move; face one way; some pose so their silhouette matches a hint; some block the view until the player steps aside. Never react. | Static posed `mannequin_torso` or `statue_plinth` pieces; or a new model "stone scarecrow, bare hands" in poses. |
| A3 | Lights and beam towers | A beam turns on once its region's final panel is solved; the beam travels in a straight line and needs a clear sight line; one beam is a reflected one that the player re-aims at a mirror. | Our own beam tower: `crystal` on a `statue_plinth` shooting a thin glow line; a new model for the mirror post. |
| A4 | Lift or ride platforms | Run when a panel is solved: move between two stops at constant speed; stop and wait. | Our lift: a `platform_floating` slab moving between two points. |
| A5 | Doors, gates and bridges that panels open | Open and close on a panel result; never block the same way after solved. | `door_dungeon`, `iron_gate`, `bridge_segment` with a switch. |
| A6 | Recorded voices | Play once on pickup; stop if the player picks up another; rest of the world is silent. | Our own invented audio logs (new text; voice by Voice Studio narration, not the original's). |
| A7 | Film in the theatre | Plays one clip on entering; player can leave. | A short invented picture sequence; `crt_monitor` showing it. |
| A8 | The timed challenge's clock | A countdown with a failure state; resets the puzzle set. | A text counter on screen; new rule code. |
| A9 | Other players | None; no multiplayer. | None needed. |

## 6. Goals and achievements

- **Goal**: light the beam towers, open the central mountain and solve it.
- **Win**: solve enough beam panels to open the mountain, solve the mountain's panels and walk back to the start via the final lift.
- **Lose**: none; no death, no failing.

Optional goals: all eleven beams; all environmental puzzles; all audio logs; the film; the timed challenge; the secret ending.

**Unit 1 must-complete** (each one a check can tell is done):
- Solve the first panel in the tunnel.
- Solve each courtyard panel (8-10).
- Open the courtyard gate with its gate panel.
- Walk out of the courtyard onto the open island.

Achievement kinds (our words):
1. Solve your first panel.
2. Finish the tutorial region.
3. Light your first beam tower.
4. Light three, five, seven beam towers.
5. Light all eleven.
6. Enter the central mountain.
7. Solve a panel using every rule family at least once.
8. Solve an environmental line puzzle.
9. Solve ten environmental puzzles.
10. Find the hidden alternate ending trigger.
11. Pick up your first audio log.
12. Pick up every audio log.
13. Watch every film clip.
14. Re-aim the reflected beam.
15. Complete the timed challenge.
16. Beat the timed challenge on the first try.
17. Solve a symmetry panel.
18. Solve a panel that includes an eraser mark.
19. Solve a panel in under 30 seconds.
20. Return to the start via the final lift.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The island, its eleven regions and their visual identities | Our own island, our own regions and names; new layout from `worldgen.cpp` or a hand-built level |
| Every specific puzzle, panel layout, line solution and region puzzle order | Generated panels (new code) with our own sequences; never copied |
| The mountain's lock layout and final room | Our own lock with our own group counts |
| The audio logs' speakers, quotes and recordings | Our own invented lines in the Voice Studio |
| The film clips | Our own invented clips |
| The challenge's music | Our own music, not any licensed piece |
| The title, logo, panel visual style (black line on dark tile, bright line colours) | Our own panel look: a different line colour and tile tint |
| The statues' poses and arrangement | Our own prop poses |
| The secret ending's live-action sequence | Our own ending |
| The author's name and personality | None used |

**Not-allowed list for a building agent**: no copy of any panel, region, route, puzzle chain, solution, the mountain layout, the audio text, the film, the music, the title, the island's silhouette, or the statue arrangement. Rule KINDS (path, dots, colour regions, pairing, blocks, edge counts, erasers, symmetry) are generic puzzle mechanics and may be reimplemented in new combinations.

## 8. Match against what we already have

**Read first**: the base is the **walking sim** fixed level in first person, with level pieces (doors opened by flags, switches, lifts), the trigger table (zones, look rules, counters, timers), level flags and save slots, collectibles and cutscenes. The panel line drawing itself is new: the grid puzzle board base has no line mode, so the rule rows stay low. (Rescored 30 Nov 2026: the old note said there were no switches, doors, triggers or first person in the walking sim.)

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 First-person walk camera | first person (eye 1.6 m, mouse look) in either base | 85 | Use as is |
| 2 Panel focus mode | screen mode panels; the camera bank holds the body still | 30 | Lock body and camera, show a 2D grid layer |
| 3 Look-from-the-right-spot | trigger `look` at a point (within 15 degrees, 12 m, hold 0.3 s) | 45 | Stand-point zone plus a look rule |
| 4 Free walking, no jump | `game.cpp _move` | 85 | Turn off jump in the record's mover |
| 5 Island collision | fixed level items with solid boxes | 75 | A hand-built level with edge walls |
| 6 Lift and ride objects | level pieces: lifts and moving platforms carry the body | 80 | Data |
| 7 Plain line maze | grid puzzle board (screen mode; fall, match, word modes only) | 25 | A line mode on the board base |
| 8 Several starts and exits | none | 5 | Data on the same code |
| 9 Required dots | none | 5 | Data on the same code |
| 10 Colour regions | none | 5 | Region flood fill on the grid |
| 11 Pairing stars | none | 5 | Same region code |
| 12 Block shapes | none | 5 | Polyomino fit test |
| 13 Edge-count triangles | none | 5 | Count touched sides |
| 14 Erasers | none | 5 | Disable one rule at a time and test |
| 15 Mirror symmetry | none | 5 | Second line mirrored from the first |
| 16 Broken lines and gaps | none | 5 | Edge mask |
| 17 Sound-driven panels | `core/sfx.cpp` plays sounds | 10 | Tone matching logic |
| 18 Timed or flowing panels | HUD widget timer | 15 | Timer panel on the line mode |
| 19 Environmental line puzzles | trigger `look` rule | 30 | Scattered props that join from one eye spot |
| 20 Light and shadow puzzles | none; no shadows in the renderer | 0 | Not possible without shadows |
| 21 Combined rules | none | 5 | Data after the rule code |
| 22 Teaching sequence | level chain; `level-select` | 30 | Ordered panels in a fixed level |
| 23 Beam towers | trigger counters and flags; `light-beam-mirrors` (extras_e) | 40 | Count solved panels, light a tower |
| 24 Door and gate panels | level pieces: door opened by a flag, switch | 75 | A solved panel sets the flag |
| 25 Power links | flags read by level pieces | 60 | Dependency as flags |
| 26 Tutorial gate | level pieces door with a flag | 75 | Shut until its panels are solved |
| 27 Central mountain | fixed level; trigger counters | 50 | Hand-built level plus a lock counter |
| 28 Timed challenge | HUD timer down then `lose`; triggers | 25 | Generated panels on a clock |
| 29 Hidden alternate ending | flags and trigger rules; `win` | 40 | Alternate end |
| 30 No survival | walking sim has no health | 100 | As is |
| 31 Auto-save | level flags; save slots | 80 | Solved panels as flags |
| 32 Audio logs | `collectibles`; adventure `read` spots | 50 | Pickup plus a long clip |
| 33 Film theatre | cutscenes | 40 | A picture-sequence scene |
| 34 No HUD | one text label | 95 | As is |
| 35 Success and failure feedback | sound ids (`secret_found`, `game_over`) | 70 | Pick two existing sounds |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Player body | streamer avatar actor | 80 | Already walks |
| A2 Statue figures | prop models | 85 | Place props |
| A3 Beam towers | `crystal`, `statue_plinth` | 50 | Model fits; beam line is new |
| A4 Lift platforms | level pieces moving platforms | 80 | Data |
| A5 Doors and bridges | level pieces door and switch | 80 | Data |
| A6 Audio logs | conversations lines; Voice Studio | 50 | Pickup plays a line |
| A7 Film | cutscenes; `crt_monitor` | 40 | Screen content is new |
| A8 Challenge clock | HUD widget timer down then `lose` | 75 | Data |
| A9 Other players | none | 100 | Not needed |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Open island | endless chunks in `worldgen.cpp` | 55 | A fixed level or a seeded world with regions as biomes |
| F2 Eleven themed regions | biome record `world` | 45 | Per-biome tints and props |
| F3 650+ panels | none | 0 | Generator, not hand-made |
| F4 Gate-by-count mountain | trigger `counter` rules | 55 | Count towers |
| F5 Bunker start and return | `start` and `goal` | 70 | Existing level start and goal |
| F6 Philosophical logs | none | 10 | Content |
| F7 Audio style | `ambience` and `music` | 70 | Pick existing loops |
| F8 Bright cartoon island look | PS1 renderer | 60 | Tuned colours; no shadows |
| F9 Alternate ending | flags; trigger rules | 40 | See 29 |
| F10 Run length 20 hours+ | fixed levels are minutes | 5 | Generator-driven |
| F11 Unit 1: tunnel into a walled courtyard | fixed level, level pieces door with a flag | 60 | One courtyard level; panels are the new code |

Counts: mechanics 35 rows, AI 9, features 11, total 55. At 80 or more: 11 of 55 (20%): rows 1, 4, 6, 30, 31, 34, A1, A2, A4, A5, A9.

## 9. To build (everything under 80)

### Code
1. **Panel mode and grid line solver** (lifts rows 2, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 21, 22): body lock, cursor, one line with start/exit, per-rule validators on a grid; the single biggest piece.
2. **Switches, doors and moving platforms in fixed levels** (lifts 6, 24, 25, 26, A4, A5): a trigger-and-state layer.
3. **Beam towers and tower counting** (lifts 23, 27, 29, F4): count solved panels, light a tower, unlock a lock.
4. **Panel generator** (lifts 22, 28, F3, F10): a seeded set of valid panels per rule family so we need no hand-made puzzles.
5. **Save solved panels** (lifts 31).
6. **Viewpoint-gated environmental puzzles** (lifts 3, 19): stand-point and view test; pieces that join from one eye position.
7. **Timer panel and challenge** (lifts 18, 28, A8).
8. **Audio-log pickup and theatre screen** (lifts 32, 33, A6, A7).

### Model / art
- Panel tile look: black slab with a bright line (picture wanted: our own panel colours, different from the original).
- Beam tower, mirror post, lift slab, statue figures in poses (new models or props).
- Island region sets: six to eleven prop sets as biome tints.

## 10. Not verified

- Looked up: Wikipedia article for The Witness (first 100000 characters): regions count (eleven), puzzle count (650+), play time, environmental puzzle idea, alternate ending, challenge (12 puzzles, 7 minutes), no mention of saves. Web-search summaries (Digital Trends, Game Revolution, Gamer Ranx, GamesRadar, TrueAchievements): rule families, seven beams to open the mountain, eleven for the reward, the reflected beam.
- Still from memory: sprint speed; grid size range; sound-driven and flowing panel kinds; light-and-shadow panel count; statues; auto-save points; lift and ride types; region theme names; panel counts per area; the exact number (677 not confirmed).
- Our project: only WHAT_WE_HAVE was read. Whether a walking-sim record with `fp: true` plays is unverified.
- Owner decision: panel line-drawing is the original's trademark mechanic; kept as a generic rule family, flagged.
- Deepen pass 30 Nov 2026: no new lookups; the units table rests on the checked facts above (eleven beam regions, the mountain, the 12-panel 7-minute challenge). New "(memory)" facts: the panels and minutes per unit, the tunnel-and-courtyard start, the kinds of the eleven regions, the mountain's floors. Added the units table, unit 1 line, Goal line, must-complete list, bracket words on section 2 names (26 marked new mechanic), row F11. Rescored 25 stale section 8 rows (first person, level pieces, trigger look and counter rules, level flags and save slots, HUD timer, collectibles, cutscenes, conversations, the grid board base): 11% -> 20% at 80+.
