# Breakdown: Space Invaders (1978, single player, vertical screen)

Facts: Wikipedia, and the Computer Archeology disassembly notes (code of the arcade board). Anything not found is marked "(memory)".
Our side: `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

A single cannon slides along the bottom of the screen and fires one shot at a time at a rack of 55 aliens that marches sideways, drops down a step when it touches a wall, and gets faster as you thin it out. Four shields give cover and wear away. The aliens drop bombs; a bonus saucer flies across the top now and then. You lose by being hit three times or by letting the rack reach the bottom. Take away the speeding march, the single-shot rule or the shields and it stops being this game.

## 2. Mechanics

**Camera and view**
- **Fixed portrait screen (single screen)**: 224 x 256 pixels, black and white, rotated cabinet screen; one screen, no scroll (resolution from memory).
- **HUD (new mechanic)**: score, high score, lives count and the ship icons shown along the bottom edge.

**Movement**
- **Cannon move (new mechanic)**: left and right only, one pixel per update, stops at fixed limits near each side wall.
- **Rack march (new mechanic)**: all 55 aliens move as one rack, but the game moves only one alien per frame, so a full step takes 55 frames (about one second at 60 Hz).
- **Edge turn and drop (new mechanic)**: when any alien reaches a side edge, the whole rack reverses and drops 8 pixels.
- **Speed-up (new mechanic)**: fewer aliens means each one is updated more often, so the rack speeds up. With one alien left it steps 3 pixels one way and 2 the other.

**Combat**
- **Player shot (shooting)**: one straight shot at a time, 4 pixels per update (about 240 px/s). The button must be released and the shot gone before the next. A shot in the top band of the screen hits the saucer.
- **Alien shots (shooting)**: three kinds named after their look: a rolling shot that aims over the player's column, a plunger and a squiggly. One alien shot is handled per refresh. Shots fall 4 pixels a step (5 when 8 or fewer aliens remain), a step every 3 frames. The squiggly shares its task with the saucer, so the saucer waits for it.
- **Reload rate (new mechanic)**: aliens fire faster as the score climbs: 3 or 4 steps by score bands 0-299, 300-1099, 1100-3099, 3100 and up (values 48, 16, 8, 7 frames-ish, from the code; units not checked).
- **Shields (cover)**: four of them; each takes damage from both alien bombs from above and your shots from below, and aliens wear them down from the rack touching them.
- **Saucer (new mechanic)**: launches when 8 or more aliens remain; timer resets at 600 game loops; moves 2 pixels per step from the left or right edge; worth 50, 100, 150 or 300 by a repeating table of 15-16 entries (the 300 comes about every 15 shots after an initial 8).

**World rules**
- **Wave loop (enemy waves)**: clearing all 55 starts a new rack lower down; start height cycles through 8 steps, then repeats. No end.
- **Invasion (new mechanic)**: a rack that reaches the bottom row ends the round at once, whatever lives remain.

**Resources and scoring**
- **Alien points (score)**: bottom two rows 10 each, middle two 20, top row 30.
- **Lives**: 3 to 6 ships by a dip-switch setting; default 3.
- **Extra ship (extra lives)**: one extra at 1500 points (1000 on a switch setting).
- **Two-player alternate**: players take turns, a turn ends when a ship is lost.

**Saving and UI**
- **Sound (music ambience)**: a four-note bass loop that quickens with the rack; separate shot, hit, explosion, saucer sounds; analogue circuits with a sound chip (SN76477).
- **High score**: kept in the cabinet until powered off.

## 3. Themes and features

- Tone: tense, minimal, a creeping threat, from above.
- One mode: arcade endless waves; two-player alternate turns.
- No story; the screen is the whole game.

## 4. Level layout and count

- One screen layout, repeated: rack at the top, four shields about a quarter of the way up from the cannon, cannon on the floor line.
- Rack: 5 rows by 11 columns = 55; rows come in three looks.
- Shields: 4, evenly spaced, equal gaps (23 rows between them in the code).
- Waves: unlimited; start height cycles through 8 steps.
- A wave takes about 1 to 3 minutes; a game lasts as long as you survive.

**Units in play order** (the original's own units; sources in section 10). A screen game on one black screen, no kind of place; the units are its waves:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Wave 1 (one screen, rack at its highest start) | 55 aliens, 4 fresh shields | about 1-3 minutes (memory) | march, edge drop, speed-up, three shot kinds, saucer, shields |
| 2 | Waves 2-8 | same rack, each starts one step lower | about 1-2 minutes each (memory) | less room before invasion; reload faster as score climbs |
| 3 | Waves 9 and on | start height cycles back through the same 8 steps | about 1-2 minutes each (memory) | nothing new; endless loop |

**Unit 1 for our build**: wave 1, the single screen with 55 aliens and 4 shields, about 1-3 minutes.

## 5. Everything with AI

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Top-row invaders (30 points) | Part of the 55-strong rack; moves with it; sideways 2 pixels per update, drops 8 at an edge; any hit from a shot kills it in one hit; animates two frames; can be the shooter if it is the lowest in its column | **Ember wisp** [`fire_sprite`]: small floating blue flame; marching rack member, dies in one hit. |
| A2 | Middle-row invaders (20 points, two rows) | As A1, 20 points; shoots only when it is the lowest alive in the column | **Dust bat** [`bat`]: small furry flyer with a round head; the same march. |
| A3 | Bottom-row invaders (10 points, two rows) | As A1, 10 points, the rack's front line, most likely to be the shooter | **Spore puff** [`spore_puff`]: squat warty puffball; the same march. |
| A4 | Mystery saucer | Crosses the top at 2 pixels per step from a random-looking side; only when 8+ aliens remain; one at a time; 50/100/150/300 points from a table; no shots | **Drift ghost** [`ghost`]: pale hooded sheet gliding across the top; same timing and points. |
| A5 | Rolling shot | Fired from the column over the player, so it follows him; falls 4 px/step (5 late) | **Seeker pot**: a thrown clay pot that is aimed over the player's column. New model: small clay pot. |
| A6 | Plunger and squiggly shots | Fired from columns picked from a fixed table; wavy path; the plunger switches off with one alien left | **Seed pod** and **Wiggle spore**: new models, a seed pod and a wavy spore. |
| A7 | Whole rack as a group | Reverse and drop at walls; speed linked to count; fires with the score-based reload rate; ends the round at the bottom | rack manager (no model) |

Ally: none. The player's cannon is not AI.

## 6. Goals and achievements

- **Goal**: the highest score.
- **Win**: no win state; each cleared wave is a round won.
- **Lose**: out of ships, or the rack reaches the floor.

**Unit 1 must-complete** (each one a check can tell is done):
- Shoot all 55 rack members in wave 1.
- Shoot at least one drift ghost in wave 1.
- Keep at least one ship to the end of wave 1.
- The rack never reaches the floor line during wave 1.

- Achievements: first kill; clear one wave; clear 5 waves; clear 10 waves; shoot the drift ghost; shoot the ghost for the top value; destroy a whole row; shoot the last alien before it speeds past 3 px; clear a wave without losing a ship; clear a wave without touching your own shield; reach 1500 points (extra ship); reach 5000 points; reach 10000 points; destroy three aliens in a row without a miss; clear a wave with one shot per kill; survive a wave with no shield left; finish a wave in under 40 seconds; lose and still score 3000; clear wave 3 with the lowest start; shoot two ghosts in a single wave.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name "Space Invaders" | **Spore Raid** (title is the typed prompt) |
| The three alien shapes (squid, crab, octopus) | Ember wisp, dust bat, spore puff (section 5) |
| The saucer | Drift ghost [`ghost`] |
| The cannon base | A turret on the floor [`turret`] |
| The shields' bunker shape | Stone wall segments [`stone_wall_segment`] |
| The four-note bass loop | Our own four-beat drum from `music_walk` sounds, new notes |
| Cabinet art, the "INSERT COIN" look | Our title screen |

Not-allowed list: the name; the three alien silhouettes and their two-frame animations; the saucer look; the exact four-note bass line; the shield shape; pixel art pasted from the original.

## 8. Match against what we already have

Base it would run on: Walking sim as a fixed level with a locked camera, plus new rules; the block sandbox's creature bolt code is the only projectile AI but is first person and voxel based.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Fixed screen view | `cam.offset` with locked axes | 50 | Above or side-on; test it |
| M2 HUD (score, lives, high score) | one text label; sandbox bars do not run here | 30 | New counters and ship icons on 2D layer |
| M3 Cannon move (one axis) | `mover.lock` | 40 | Lock to x; fixed limits |
| M4 Player shot, one at a time | bow projectile code (`bow.cpp`), first person only | 25 | Move to a straight shot; limit to one |
| M5 Rack march | creatures wander only | 5 | New group manager |
| M6 Edge turn and drop | none | 0 | In the manager |
| M7 Speed-up with count | none | 0 | One formula |
| M8 Alien shots (3 kinds, aimed) | creature bolts: 16 m/s, hurt only the player | 45 | Straight-down version, 3 patterns, aimed over column |
| M9 Reload rate by score | none | 0 | Data table |
| M10 Shields that erode | block removal in sandbox (`breaks_blocks`) | 20 | Needs grid cells that erode; sandbox only |
| M11 Saucer launch rules | none | 5 | Timer and count condition |
| M12 Points per row | stat counters | 25 | Per-kind points |
| M13 Lives and extra ship | player health 20, no lives | 10 | New lives rule |
| M14 Wave loop with lower start | none | 5 | New |
| M15 Invasion loss | none | 0 | New |
| M16 Rack-speed sound | `shoot`, `explosion`, `enemy_die`, `hurt`, `game_over` | 75 | New four-note loop and rate control are new code |
| M17 Two-player alternate | none | 0 | Not needed; cut |
| M18 High score kept | `user://achievements.json` pattern | 30 | New save field |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Top-row rack member | `fire_sprite` model; one-hit kill; no rack behaviour | 40 | Model done; behaviour in the manager |
| A2 Middle-row member | `bat` model | 40 | Same |
| A3 Bottom-row member | `spore_puff` model | 40 | Same |
| A4 Saucer | `ghost` model, `flyer` motion set | 35 | Crossing path and score table are new |
| A5 Rolling shot | creature bolt | 45 | Aim over player column |
| A6 Plunger and squiggly | creature bolt | 40 | Wavy path; two new models |
| A7 Rack manager | none | 0 | New |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Single portrait screen | fixed level, TV picture 276 x 191 | 55 | Wider than the original; adjust |
| F2 Four shields placement | fixed level boxes | 50 | Boxes exist; erosion is not data |
| F3 Rack 5 x 11 formation | none | 5 | Spawn grid |
| F4 Endless waves | `next` chain | 15 | Needs an endless loop |
| F5 Main menu | `game.cpp _menu` | 90 | Title only |
| F6 Achievements | `achievements.cpp` | 45 | New counters |
| F7 Pause and options | `hud.cpp pause_menu` | 85 | Reuse |
| F8 Auto-player | walking-sim bot | 5 | Needs a shoot-and-dodge brain |

Counts: mechanics 18 + AI 7 + features 8 = 33 rows. At 80 or more: 2 of 33 (6%) (F5, F7).

## 9. To build (everything under 80)

**Code**
1. Rack manager: 5 x 11 grid, march, edge turn and drop, per-count speed-up, wave loop and loss (lifts M5, M6, M7, M14, M15, A1-A3, A7, F3, F4).
2. Straight player shot, one at a time, and alien shots with three patterns and the score-based reload (lifts M4, M8, M9, A5, A6).
3. Erodible shields on a small cell grid (lifts M10, F2).
4. Lives, extra ship, score counters, high score (lifts M2, M12, M13, M18).
5. Saucer launch rules and score table (lifts M11, A4).
6. Rack-speed sound and a shooting bot (lifts M16, F8, F6).

**Model / art**
- Seeker pot, seed pod, wiggle spore (three new small projectile models); a wall segment for shields exists; picture wanted: the rack at 276 x 191, to check that three shapes stay readable.

## 10. Not verified

- Looked up: Wikipedia "Space Invaders" (5 x 11, shields wear down, speed-up from fewer aliens, 8080 and sound chip); Computer Archeology (55 aliens, 4 shields, row points 10/10/20/20/30, 3-6 ships (default 3), extra ship at 1500, saucer table 50/100/150/300 and 600-loop timer, saucer only with 8+ aliens, one player shot at a time, shot speeds 4/5, 8-pixel drops, reload-rate bands, one alien per frame).
- From memory: screen size 224 x 256; exact shield erosion rules; which column the plunger and squiggly pick; the 16-entry saucer table order; the speed of rack steps in pixels per second.
- Project: only `WHAT_WE_HAVE.md`.
- Owner decision: the aimed rolling shot is a signature behaviour; kept, look changed.
- Deepen pass 30 Nov 2026: no new lookup; the unit table uses the 8-step start-height cycle already sourced from Computer Archeology. New (memory): minutes per wave in the unit table.
