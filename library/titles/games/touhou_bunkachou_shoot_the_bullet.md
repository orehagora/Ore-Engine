# Breakdown: Touhou Bunkachou ~ Shoot the Bullet (2005, single player, one screen, scene-based)

Facts looked up on Wikipedia (camera, film charge, focus speeds, scoring, scenes, release 30 Dec 2005) and a web-search
summary of a fan source (charge start 50-70%, charge from deleted bullets). Our side from `WHAT_WE_HAVE.md`.
"(memory)" = not confirmed. This is a small single-screen arcade game: all ten sections, shorter.

## 1. Core idea

A bullet-hell game turned upside down: you do not shoot. You fly a small figure with a camera round a screen of
dense bullet patterns fired by a boss, and your goal is to photograph the boss with as many bullets in the frame as you
can, without being hit once. The camera needs time to charge, the frame can be shrunk to zoom (more risk, more points),
and holding the button slows the bullets but pins you in place. Remove the camera-as-weapon, the charge, or the
"one life per scene" rule and it is an ordinary shooter.

## 2. Mechanics

**Camera and view**
- **M1 Fixed one-screen play field**: a vertical play area; the player and boss share it; side panel for score (memory for the layout).
- **M2 Viewfinder (photography)**: a frame shown on screen; holding the shoot button lets you adjust it while it shrinks to zoom (stated).
- **M3 Snapshot (photography)**: a tap takes a photo of the area round the player (stated).

**Movement**
- **M4 Three speeds (new mechanic)**: normal, focused and super-focused; super-focused charges the film fastest (stated).
- **M5 Small hitbox (new mechanic)**: only a small point of the player is hurt by bullets (memory, as in the genre).

**Camera rules**
- **M6 Film charge (new mechanic)**: fills passively; a photo of the boss needs full charge (stated by the fan source); after a photo the film resets to 0 (stated).
- **M7 Start charge (new mechanic)**: starts a scene about halfway, 50-70% (search summary).
- **M8 Overexposure (new mechanic)**: holding the shoot button too long ruins the film and forces a reload (stated).
- **M9 Hold slows bullets (slow motion)**: while the shoot button is held every bullet on screen slows, but you cannot move (stated).
- **M10 Defensive photo (new mechanic)**: a photo with no boss in it deletes the bullets in frame and gives charge back, about 0.4% a bullet, up to 60% (search summary).
- **M11 Boss photo charge cap (new mechanic)**: a successful boss photo regains at most 30% of the charge (search summary).

**Scoring and scenes**
- **M12 Score by photo**: points from bullet count, colour variety, density and risk (stated: aesthetics, colours, density, risk).
- **M13 Only photos with the boss count (photography)** (stated).
- **M14 One life per scene (one hit)**: one hit ends the scene (stated).
- **M15 Goal per scene (time limit)**: photograph the boss a set number of times within a time limit (stated).
- **M16 Scene groups (levels)**: scenes are grouped under spell-card-style patterns from earlier games; the first stage groups come from six earlier games (stated: from game 6 to game 9) .
- **M17 Opinion line (new mechanic)**: a line of text on a cleared scene; it turns a different colour when the score is high enough (search summary).
- **M18 Scene retry and select (level select)**: pick any unlocked scene from a menu; clearing unlocks the next (memory).
- **M19 Replay and score save**: best score per scene saved (memory).
- **M20 Empty extra stage (new mechanic)**: a patch added an empty extra stage that never got content (stated; we skip it).

**Pattern kinds the boss fires (generic names, memory for which scene uses which)**
- **M21 Aimed streams (bullet patterns)**: bullets fired at the player in lines.
- **M22 Rings and bursts (bullet patterns)**: a circle of bullets out from the boss.
- **M23 Spirals (bullet patterns)**: bullets from a rotating source.
- **M24 Random scatter (bullet patterns)**: random angle and speed.
- **M25 Laser lines and sweeps (bullet patterns)**: thin long beams.
- **M26 Bouncing or splitting bullets (bullet patterns)**: bullets that split after a delay.
- **M27 Slow field then speed-up (bullet patterns)**: bullets drift, then accelerate.
- **M28 Moving boss (bosses)**: the boss moves between spots and fires while moving.
- **M29 Bullet colours and sizes (bullet patterns)**: many bullet shapes (needed for the score colour rule).

**UI**
- **M30 HUD (score counter)**: charge bar, score, scene name and time (memory).
- **M31 Music and effects (music and ambience)**: one track per stage (memory).

## 3. Themes and features

- Tone: a light, cheerful bullet storm; a reporter with a camera.
- Many different bosses, each with patterns, each a colourful named character (all replaced).
- Bright, saturated bullets on a dark background.
- The game has no story beyond a one-line premise per scene (memory).
- Windows desktop game; a Steam release later (stated: 18 June 2021).

## 4. Level layout and count

- **F1 Scenes**: grouped in stages (a Giant Bomb listing says ten stages plus one extra; I found no confirmed total of scenes).
- **F2 Scene length**: a time limit per scene, short, about 30-90 s (memory).
- **F3 Layout**: one fixed screen per scene; the only variable is the boss pattern.
- **F4 Order**: stages take their bosses in turn from earlier games; difficulty rises within a stage.
- **F5 Unlocks**: a scene unlocks the next; the extra stage is last (memory).
- **F6 Run length**: a few hours to clear all; replays for scores (memory).

**Units in play order** (the original's own units; sources in section 10). Every unit is one fixed screen over a painted backdrop: no kind of place (an abstract arena in our terms). Ten levels plus an extra one (search summary); scene counts per level are memory except one level's 3 bosses and 9 scenes (a speedrun forum post via search summary):

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Level 1: one screen, backdrop only (no kind of place) | 6 scenes from 2 bosses (memory) | about 10-15 minutes with retries (memory) | The camera, charge, snapshot, focus speeds, aimed streams and rings, a photo count goal per scene |
| 2 | Levels 2-4 | about 6-9 scenes each, 2-3 bosses (one level: 3 bosses, 9 scenes) | about 15-30 minutes each (memory) | Spirals, scatter, moving bosses, tighter time limits |
| 3 | Levels 5-7 | about 8-9 scenes each (memory) | about 30-60 minutes each (memory) | Lasers, splitting and slow-then-fast bullets; the defensive photo becomes necessary |
| 4 | Levels 8-10 | about 8-9 scenes each (memory) | 1 hour and more each (memory) | The densest patterns, several kinds at once |
| 5 | The extra level | empty: added by a patch, never filled (Wikipedia) | 0 minutes | Nothing (skipped) |

**Unit 1 for our build**: level 1 as one fixed screen with a plain backdrop (no kind of place: an abstract arena), 6 scenes (memory) from 2 bosses, each scene 30-90 s (memory), about 10-15 minutes (memory) with retries.

## 5. Everything with AI

Only the boss and its bullets are AI; there are no enemies besides the boss and its pattern.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Each boss character (about one per scene group; counts memory) | Moves to set points and fires one named pattern for the scene; cannot be hurt; must stay on screen to be photographable. | **Pattern spirits**: a set of floating figures [`fire_sprite`, `ghost`, `floating_eye`, `wraith`, `jellyfish`, `hover_mine`] recoloured |
| E2 | Aimed-stream pattern | Fires a line at the player's position at a set rate; the angle updates once per volley. | Same pattern, own colours |
| E3 | Ring and burst pattern | Fires N bullets in a circle every T seconds; the ring turns by a set angle each time. | Same |
| E4 | Spiral pattern | Source rotates at a set rate and fires at a steady speed. | Same |
| E5 | Scatter pattern | Random angle and speed per bullet; fixed rate. | Same |
| E6 | Laser pattern | A warning line shows, then a thin beam sweeps. | Same |
| E7 | Splitting pattern | A bullet splits into N after a set time. | Same |
| E8 | Slow-then-fast pattern | Bullets stop or drift, then speed up. | Same |
| E9 | Bounce pattern | Bullets rebound off the play-field edges once or twice (memory). | Same |
| E10 | Boss path | Moves between points or follows a circle; speeds vary per scene. | Same |
| E11 | Hidden hint scene boss (a boss in one-life "reward" scenes, memory) | Faster, denser version of an earlier pattern. | Same bodies recoloured |
| E12 | Player's photographer character | Controlled by the player. | **Courier sprite** [`s_ninja` or `h_mascot`] carrying a camera |

## 6. Goals and achievements

- **Goal**: clear every scene with the best photos you can take.
- **Win**: clear every scene.
- **Lose**: a hit ends the scene; run out of time; retry freely.

**Unit 1 must-complete** (each one a check can tell is done):
- Take the set number of boss photos in level 1's first scene within its time limit, without a hit.
- Clear all 6 scenes of level 1 (memory for the count).
- Take one defensive photo that deletes at least 10 bullets.
- Unlock level 2.

- Achievement kinds: first photo; first boss photo; clear a scene with no photo that misses; 100 bullets in one photo;
  300 bullets in one photo; a single-colour photo; a photo of seven colours; clear a scene on the first try; clear a
  stage without a single hit-reset; clear a scene using only super-focus; clear using hold-to-slow only; use the
  defensive photo ten times; clear a scene with the frame zoomed in; clear all scenes of a stage; clear every stage; reach
  a score target; finish under half the time; earn the high-score opinion colour; unlock the last stage; clear one level's scenes in one sitting.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, the series name, the reporter, all bosses and their names | New title; **Courier sprite** and the **Pattern spirits** table above |
| Every named spell card (name and exact pattern) | Our own patterns made from the nine kinds above, new names |
| The scene list and order | Counts and kinds only |
| Music, sprites, portraits, dialogue | New |
| The "opinion line" text | New wording |

Not-allowed list: no original characters or names; no card names; no original pattern for pattern; no music. Generic
words (camera, film, bullet, focus) stay. The photograph-the-bullets mechanic and the pattern kinds are kept.

## 8. Match against what we already have

Base (corrected 30 Nov 2026): the **walking sim with combat** in **top-down mode** (a fixed camera held inside `bounds`) and the **forced-scroll stage's bullet patterns** (aimed, fan, ring and spiral volleys per creature kind, untested) and the **boss phases** base. Still missing: the camera and its photo rules, a tiny hit point (bolts keep a 0.4 m box), bullet cancel, lasers, splitting and slow-then-fast bullets.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 One-screen play field | top-down mode held inside bounds | 50 | Fixed field and side panel new |
| M2 Viewfinder | none | 0 | New HUD frame |
| M3 Snapshot | none | 0 | New |
| M4 Three speeds | walking speed; a slow walk key | 40 | Two focus speeds as data |
| M5 Small hitbox | bolts' 0.4 m hit box | 30 | Tiny hit point new |
| M6 Film charge | none | 5 | New meter |
| M7 Start charge | none | 5 | Data |
| M8 Overexposure | none | 0 | New |
| M9 Hold slows bullets | bullet time (slows the player too) | 50 | Slow bullets only and pin the player |
| M10 Defensive photo | none | 0 | New |
| M11 Charge cap | none | 0 | New |
| M12 Score by photo | none | 0 | New |
| M13 Only boss photos | none | 0 | New |
| M14 One life per scene | one-hit death and instant retry (need combat) | 70 | Scene fail on one hit |
| M15 Goal per scene | time limit and a ui var count | 60 | Photo count goal |
| M16 Scene groups | level chain `next` | 50 | Scene groups as data |
| M17 Opinion line | HUD text | 30 | Text |
| M18 Scene select | level select (a hop on one map) | 40 | Scene menu new |
| M19 Score save | `achievements.json` | 30 | Save |
| M20 Empty stage | none | 0 | Skip |
| M21 Aimed streams | bullet patterns: aimed (untested) | 70 | Rate and speed as data |
| M22 Rings | bullet patterns: ring (12 round) | 80 | Count and spin as data |
| M23 Spirals | bullet patterns: spiral | 75 | Spin as data |
| M24 Scatter | bullet patterns: fan | 40 | Random angle and speed new |
| M25 Lasers | none | 5 | New |
| M26 Splitting | none | 5 | New |
| M27 Slow then fast | none | 5 | New |
| M28 Moving boss | boss phases (bosses walk; no flyers but the dragon) | 40 | Flying path between points new |
| M29 Bullet colours | none | 5 | Many bullet sprites |
| M30 HUD | HUD widgets: bar, counter, timer | 70 | Charge bar, score, time as widgets |
| M31 Music | two loops | 25 | New tracks |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Bosses | boss phases on any creature kind; flyer models | 50 | Patterns per phase new |
| E2 Aimed | bullet patterns: aimed | 70 | Rate data |
| E3 Ring | bullet patterns: ring | 80 | Same |
| E4 Spiral | bullet patterns: spiral | 75 | Same |
| E5 Scatter | bullet patterns: fan | 40 | Random scatter new |
| E6 Laser | none | 5 | New |
| E7 Split | none | 5 | New |
| E8 Slow-fast | none | 5 | New |
| E9 Bounce | none | 5 | New |
| E10 Boss path | boss phases (walking boss) | 30 | Flying path script new |
| E11 Hint boss | none | 10 | Data |
| E12 Courier | streamer presets | 50 | Preset, play moves new |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Scenes | `next` chain | 25 | Content |
| F2 Scene length | n/a | 30 | Data |
| F3 Fixed screen | none | 15 | 2D camera |
| F4 Order | `next` | 30 | Data |
| F5 Unlocks | achievements | 40 | Rule |
| F6 Run length | n/a | 30 | Content |
| F7 Unit 1: level 1, one screen, 6 scenes from 2 bosses | top-down mode, bullet patterns, boss phases | 40 | Camera rules (M2-M13) are the missing piece |

Counts: mechanics 31, AI 12, features 7 = 50 rows. At 80 or more (after the 30 Nov 2026 rescore): 2 (M22, E3) of 50 (4%; was 0 of 49).

## 9. To build (everything under 80)

**Code**
1. The missing bullet kinds on the forced-scroll stage's patterns (aimed, ring and spiral exist): scatter, laser,
   split, slow-fast, bounce, a tiny hit point and patterns per boss phase: M1, M5, M24-M29, E5-E10.
2. The camera: viewfinder, frame zoom, charge, overexposure, hold-to-slow, defensive photo: M2, M3, M6-M11.
3. Photo scoring and the boss-only rule: M12, M13, M17, M30.
4. Scene chain: one life, time limit, count of photos, select and unlock: M14-M16, M18, M19, F1, F4, F5.
5. A bot that dodges bullets and takes photos (needed for the auto-player): none of the base bots do it.

**Model / art**
- Bullet sprites in many shapes and colours; boss figures reuse flyers; picture wanted: one scene with a dense ring pattern.

## 10. Not verified

- Looked up: Wikipedia (camera, viewfinder, overexposure, charge slow, three speeds, scoring, one life per scene,
  release dates); a web-search summary of fan sources (charge start 50-70%, charge from deleted bullets, boss photo needs
  full charge, opinion colour, Giant Bomb's "ten stages plus extra").
- Still from memory: the exact scene count, time limits, the hitbox rule, pattern bounce and lasers, scene unlocking,
  HUD layout, bomb or other items, difficulty options.
- Sites refused: the fan wikis (418, 404), TV Tropes (403). Not read again.
- Read in our project: only WHAT_WE_HAVE; no code opened.
- Owner decision flagged: the photograph-the-bullets idea is the game's trademark; we keep it with a new setting.
- Deepen pass (30 Nov 2026): looked up a web-search summary (ten levels plus an extra; a level is cleared by a set number of boss photos inside a time limit without dying; one level has 3 bosses and 9 scenes, from a speedrun forum post). From memory: level 1's 6 scenes from 2 bosses, every per-level scene count and minute figure. Added the unit table (5 rows; no kind of place: one abstract screen), the unit 1 line, bold Goal/Win/Lose, unit 1 must-complete, one unit-1 achievement, row F7; tagged 28 section 2 names (19 mapped, 9 new mechanic). Rescored 20 stale rows against WHAT_WE_HAVE (top-down mode, bullet patterns of the forced-scroll stage, boss phases, bullet time, score counter, level select, one-hit, time limit, flyer models): 0% -> 4%.
