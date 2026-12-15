# Breakdown: Helicopter Game (about 2002, browser, single player, one button)

Looked up 28 Nov 2026 on Wikipedia (no page for it: 404), a web-search summary of an itch.io and Lexaloffle listing, the Other Strangeness history post (earliest known date and host site) and a search summary of a game-history blog. The exact numbers of the original (speeds, gaps) were found nowhere and are marked "(memory)".
Our side comes only from `library/titles/WHAT_WE_HAVE.md`.

## 1. Core idea

A tiny side-view endurance game. A helicopter moves forward on its own through a cave tunnel; one button (hold) makes it climb, letting go lets gravity pull it down. You steer only height, between a ceiling and floor that wobble and, in most copies, with blocks hanging in the way. Touch anything and the run ends; your score is how far you got. What cannot be removed: one button, constant forward motion, gravity against lift, a tunnel that gets harder, instant fail on contact, and distance as the score.

## 2. Mechanics

- **M1 Side-view fixed camera**: a flat 2D view; the helicopter sits at a fixed screen column and the tunnel scrolls past (memory for the exact column).
- **M2 One-button lift (flapping)**: holding the mouse or key raises the helicopter; releasing lets it fall (search summary).
- **M3 Automatic forward motion (auto-run)**: the helicopter moves forward by itself; you control height only (search summary).
- **M4 Gravity and lift as smooth speeds (new mechanic)**: climb and fall speeds ramp up the longer the button is held or released (memory); no thrust steps.
- **M5 Cave tunnel walls (hazards)**: ceiling and floor are rough lines; touching either ends the run (search summary: touching a wall ends the run).
- **M6 Procedural tunnel (new mechanic)**: the tunnel is endless and made on the fly; copies vary the gap and narrow it over time (search summary: narrows procedurally, memory for the original).
- **M7 Hanging obstacles (new mechanic)**: blocks or pillars placed in the middle of the tunnel to dodge (search summary: tunnel "full of obstacles").
- **M8 Instant game over**: any contact stops the run; the helicopter falls or explodes in a short animation (memory).
- **M9 Distance score**: the score is distance travelled and counts up as you fly (search summary).
- **M10 Best score**: the highest distance kept for the session (memory; many copies keep a stored best).
- **M11 Restart (game over screen)**: a press starts a new run at once (memory).
- **M12 Speed rise (new mechanic)**: forward speed grows slowly with distance in many copies (memory).
- **M13 Start screen and pause (pause menu)**: a title panel and a "click to play" prompt (memory).
- **M14 Sound (new mechanic)**: a rotor loop and a crash sound in some copies (memory).

## 3. Themes and features

- A cave with dark, jagged walls and a small toy-like helicopter, usually in a plain flat style.
- Tone: arcade, short runs, "one more go".
- A trail or exhaust puff behind the craft in several copies (memory).
- No levels, no modes; the clones add speed or colour variants.

## 4. Level layout and count

- **F1 Endless single stage**: one tunnel without a goal (search summary).
- **F2 Generation rule**: wall heights drift up and down in random steps and the gap between them narrows with distance (memory).
- **F3 Obstacle rule**: a block every set distance, placed at random height inside the gap (memory).
- **F4 Run length**: a good run lasts a minute or two; a first run 5 to 15 seconds (memory).
- **F5 No gates, no checkpoints, no save**.

**Units in play order** (the original has no levels: one endless cave tunnel; these are its stages of difficulty by distance, sources in section 10):

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | The opening stretch of the cave tunnel, wide gap, gentle walls | the first 100-200 m of distance (memory) | about 1 minute or less; a first run 5-15 s (memory) | hold to climb, let go to fall, walls end the run, the distance counter |
| 2 | The middle cave tunnel, the gap closing in | 200-1,000 m (memory) | 1-2 minutes (memory) | hanging blocks at random heights, steeper wall drift, faster scroll in many copies |
| 3 | The deep cave tunnel, a narrow gap | past 1,000 m (memory) | 2-3 minutes for a good run (memory) | the narrowest gaps, blocks close together, top speed |

**Unit 1 for our build**: the first stage, the opening stretch of the cave tunnel, wide gap over the first 100-200 m, hold-to-climb only, about 1 minute.

## 5. Everything with AI

There are no creatures, allies or other players. The only moving things are the obstacles and the walls, which are static scenery; there is nothing to give an AI.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Hanging blocks | Fixed in the tunnel, never move; touch ends the run | **Rock block** [`rock_small`] prop, or `crate` |
| E2 | Tunnel walls | Fixed rough ground and ceiling; touch ends the run | **Cliff bands** [`cliff_face`] |
| E3 | The helicopter | The player's craft; not AI | **Gyro pod** [`tiny_ufo`] as the flyer body (no rotor model exists; picture wanted: a toy craft with spinning blades) |

## 6. Goals and achievements

- **Goal**: fly as far as you can; no end.
- **Win**: there is no win state; the run's distance against the best is the target.
- **Lose**: touch a wall or block; restart at once.

**Unit 1 must-complete** (each one a check can tell is done):
- the craft climbs while the button is held and falls when it is let go;
- one run passes 100 m of tunnel without a touch;
- one run passes 3 hanging blocks;
- a touch ends the run and a new run starts on the next press;
- the best distance is shown after the run.

Achievement kinds (our words):
1. Fly 100 m.
2. Fly 500 m.
3. Fly 1,000 m.
4. Pass 10 blocks in one run.
5. Pass 25 blocks in one run.
6. Survive 30 s.
7. Survive 60 s.
8. Beat your own best.
9. Fly through the narrowest gap.
10. Stay in the top quarter of the tunnel for 10 s.
11. Stay in the bottom quarter for 10 s.
12. Finish a run without letting go for 5 s.
13. Finish a run without holding for 5 s.
14. Play 10 runs.
15. Play 50 runs.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The name "Helicopter Game" and its host-site title | Our own title |
| The exact look of the cave, the helicopter and the blocks | Our own flyer and rock style (WHAT_WE_HAVE models) |
| Any original sound | Our own sounds |

Not allowed: no copy of the original's art, sounds or its host page text; the idea of one-button flight itself is generic and stays.

## 8. Match against what we already have

Base it would run on: the **walking sim** (side view possible with `cam.offset` to the side and `mover.lock`; no record uses it). It has no flight, no auto-forward, no game-over on touch, and no score counter. The block sandbox has none of this either. (30 Nov 2026: stale. The walking sim now has the side view and the forced-scroll stage base: push mode, `flap`, `ceiling`, hurt boxes that fail the run, a segment generator, speed `ramp`, metres and best on the HUD, and an auto-player that flaps to the next gap; rows rescored.)

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Side-view fixed camera | side view + forced-scroll stage | 85 | Record data |
| M2 One-button lift | forced-scroll `flap` (each press flaps) | 70 | Hold-to-climb instead of a press is a small change |
| M3 Auto forward motion | forced-scroll `mode` "push" at `speed` | 90 | Data |
| M4 Smooth gravity and lift | flap and gravity | 60 | Ramped climb and fall speeds new |
| M5 Tunnel walls kill | `hurt` boxes, `ceiling`, `floor` "fail" | 85 | Data |
| M6 Procedural tunnel | segment generator (`rise`, `shift`, "gates" template) | 60 | Wall bands that drift and narrow new |
| M7 Hanging obstacles | segment boxes at a random height with `hurt` | 80 | A template |
| M8 Instant game over | forced-scroll fail starts the run again | 85 | Crash puff new |
| M9 Distance score | forced-scroll HUD metres | 90 | Data |
| M10 Best score | forced-scroll HUD best | 85 | Data |
| M11 Restart | the run starts again at once | 85 | Data |
| M12 Speed rise | forced-scroll `ramp` up to `max` | 85 | Data |
| M13 Start screen and pause | main menu, loading, pause menu | 80 | Data and text |
| M14 Sound | 54 sounds, 2 loops | 60 | Add a rotor loop |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Hanging blocks | segment boxes (`hurt`); `rock_small`, `crate` props | 75 | Boxes are placeholder colours; models on them new |
| E2 Tunnel walls | segment boxes; `cliff_face`, `tunnel_wall` pieces | 65 | Rough wall look over the boxes |
| E3 The helicopter body | `tiny_ufo` model; flight `copter` kind (placeholder) | 50 | Body on the scroll stage; rotor model new |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Endless single stage | forced-scroll stage with no `length` | 85 | Data |
| F2 Generation rule with narrowing | segment `rise` / `shift` | 40 | Narrowing with distance new |
| F3 Obstacle rule | segment templates by `weight`, `calm` start | 75 | Gap-aware height |
| F4 Run length of a minute | forced-scroll auto-player flaps to the next gap's middle | 85 | Data |
| F5 No gates or save | no save needed | 100 | Nothing to build |

Counts: mechanics 14 + AI things 3 + features and layout 5 = 22 rows. At 80 or more: 13 of 22 (59%). Mechanics 10/14 (M1, M3, M5, M7-M13), AI things 0/3, features 3/5 (F1, F4, F5).

## 9. To build (everything under 80)

Code (ordered by how much of the game each unblocks):
1. **Hold-to-climb on the forced-scroll stage**: a held lift with ramped climb and fall speeds in place of the flap press (M2 70, M4 60).
2. **Tunnel walls that drift and narrow**: wall bands as segments whose gap closes with distance (M6 60, F2 40, F3 75, E2 65).
3. **Models on the scroll boxes**: rock blocks over the hurt boxes, the craft body (E1 75, E3 50).

Model / art:
- A toy flyer with a spinning rotor (new model or part); picture wanted: our toy craft in profile.
- Cave wall tiling pieces.

## 10. Not verified

- Looked up: the Other Strangeness history post (earliest known date 2002 from an archived page of a companion site of a TV show; other sites list 2004; the creator is unknown and a comment naming a person was not confirmed); a web-search summary of itch.io and Lexaloffle listings (one-button control, auto forward, endless cave with obstacles, distance score, narrowing tunnel); a history blog summary (date about 2003; its "first to go viral" claim was not used).
- Disagreement: dates range from 2002 to 2004; I wrote "about 2002".
- Still from memory: every number (climb and fall speeds, forward speed, gap size, block spacing, run lengths, the speed rise), the best-score and sound details, and which copies add exhaust trails.
- Wikipedia has no article under this name (404), so the facts come from searches only.
- Our side: only WHAT_WE_HAVE; no code opened. `mover.lock` side view is untested per WHAT_WE_HAVE.
- Flag for the owner: none; the one-button flight is generic.
- 30 Nov 2026 deepen pass: no new search (the first pass found no source for any distance or speed); added the stage table (three stages by distance, no levels in the original), unit 1 line and must-complete list, a Win line, catalogue words on section 2 names. New (memory): the stage distances 100-200 m and 1,000 m, stage minutes. Rescored against WHAT_WE_HAVE (side view, forced-scroll stage with flap, hurt boxes, segment generator, ramp, HUD metres and best, its auto-player): M1 40 -> 85, M2 10 -> 70, M3 15 -> 90, M4 25 -> 60, M5 25 -> 85, M6 20 -> 60, M7 40 -> 80, M8 20 -> 85, M9 10 -> 90, M10 20 -> 85, M11 30 -> 85, M12 10 -> 85, E1 60 -> 75, E2 55 -> 65, E3 40 -> 50, F1 40 -> 85, F2 15 -> 40, F3 45 -> 75, F4 70 -> 85; share at 80+ 9% -> 59%.
