# Breakdown: Galaga (1981, single player or alternating two players, vertical screen)

Facts: Wikipedia ("Galaga"), arcade-history.com (points table); the rest marked "(memory)".
Our side: `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

A single fighter slides along the bottom of a vertical screen and shoots a swarm that flies in curling entry paths,
settles into a formation at the top, then peels off in dives that shoot and try to ram you. Every few stages a
bonus round gives a free shooting gallery. The twist: a boss can beam your ship away, and if you shoot that boss
while it dives you win the ship back and fly two ships side by side with double fire. Cannot be removed: the entry
choreography, the dives, the capture-and-rescue gamble, and the bonus stages.

## 2. Mechanics

**Camera and view**
- **Fixed vertical screen (single screen)**: one screen, no scroll, a scrolling star field behind (memory); resolution about 224 x 288 (memory).
- **HUD (score counter)**: score and high score along the top, reserve ships and a stage badge row along the bottom (memory).

**Movement**
- **Fighter move (new mechanic)**: left and right only along the bottom; two-way stick and one fire button (arcade-history: 2-way joystick, 1 button).
- **Enemy entry (enemy waves)**: each stage, groups of enemies fly in along curved paths from the sides or top and settle into slots (memory for counts per group; groups of 8 appear in bonus stages per arcade-history).
- **Dives (new mechanic)**: enemies leave the formation in turns, loop down in curls, fire at the player, and either return to the top or fly off the bottom and re-enter from above (memory).
- **Formation sway (new mechanic)**: the settled formation breathes in and out sideways (memory).

**Combat**
- **Player shot (shooting)**: straight up; only two shots on screen at a time (memory); with two ships joined, four (memory); Wikipedia notes hardware sprite limits shaped the dual-ship design.
- **Enemy shots (projectiles)**: aimed down from diving enemies; a few at a time; later stages have more shots and faster dives (Wikipedia).
- **Ramming**: touching a diving enemy costs a ship.
- **Boss hits (hit points)**: a boss takes two hits (the first changes its colour), the others take one (Wikipedia).
- **Hit box (new mechanic)**: the dual ship is wider and easier to hit (Wikipedia: larger hitbox).

**Capture and dual ship**
- **Tractor beam (new mechanic)**: a boss dives to a mid-height spot and beams the player's ship, which is lost as a life (Wikipedia).
- **Rescue (rescue the captive)**: if you shoot the capturing boss while it dives, the captured ship is freed and docks beside yours (Wikipedia).
- **Backfire (new mechanic)**: if you kill the capturer while it is in the formation, the captured ship turns against you as an enemy (Wikipedia).
- **Capture needs a spare life (lives)**: the last ship cannot be rescued the same way (memory).
- **Transform enemies (new mechanic)**: some enemies change into other shapes while diving, with a bonus for killing all three (arcade-history: bonus 1,000 / 2,000 / 3,000 by shape).

**Resources and scoring**
- **Points (formation / diving)**: low enemy 50 / 100; middle 80 / 160; boss 150 / 400; boss with one escort 800; with two escorts 1,600 (arcade-history).
- **Transform enemy (score)**: 160 each (arcade-history).
- **Rescued ship (score)**: 500 in formation / 1,000 diving (arcade-history).
- **Bonus stage**: 100 per enemy hit; all 40 destroyed gives 10,000 (arcade-history).
- **Bonus stage group bonus**: 1,000 stages 1-2; 1,500 stages 3-4; 2,000 stages 5-6; 3,000 stage 7 onward, for killing a whole group of 8 (arcade-history).
- **Lives**: 3 on default setting (memory).
- **Extra ship (extra lives)**: at set scores chosen by a dip-switch (arcade-history); default 20,000 then 70,000 and every 70,000 (memory).

**World rules**
- **Stage loop (level clear)**: clear the formation to go to the next stage; no end (memory).
- **Bonus stage schedule**: the 3rd stage and every 4th after (7th, 11th...) (Wikipedia).
- **Stage badges (new mechanic)**: a row of flags counts stages (memory).
- **Two-player**: alternating turns, a turn ends on losing a ship (memory).

**Saving and UI**
- **Sound (music ambience)**: bright arpeggio on the title, a beam warble, explosion pops, a stage jingle; chip sound (memory).
- **High score**: kept until power off (memory).

## 3. Themes and features

- Tone: fast, cheerful, jittery, with a bright star field.
- Modes: endless stages; two-player turns; the bonus stage every fourth round.
- No story; the screen is the whole game.

## 4. Level layout and count

- One screen layout reused: star field, a formation grid at the top, the player lane at the bottom.
- Formation: about 40 enemies (4 bosses, 16 mid, 20 low) arranged in 5 rows (memory; bonus stages confirmed 40 by arcade-history).
- Entry waves: 5 groups of 8 (memory for the count; groups of 8 per arcade-history).
- Stages: unlimited; the dive pace and shots rise until about stage 15, then plateau (memory).
- Bonus stage: 5 groups of 8 fly set curves with no shooting (arcade-history, Wikipedia).
- A stage lasts 30-60 seconds (memory).

**Units in play order** (the original's own units; sources in section 10):

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Stage 1: open star field, abstract (no kind of place) | one screen, 40 enemies in 5 entry groups | about 1 minute (memory) | entry curls, dives, enemy shots, the first capture beam |
| 2 | Stage 2: same screen | 40 enemies | about 1 minute (memory) | slightly faster dives (memory) |
| 3 | Stage 3: bonus stage | 40 targets in 5 groups of 8, no shots | under 1 minute (memory) | free shooting gallery, 10,000 for all 40 |
| 4 | Stages 4-6: normal stages | 40 enemies each | about 1 minute each (memory) | shape-shifters join the dives (memory), more shots |
| 5 | Stage 7, 11, 15...: bonus every 4th stage | 40 targets | under 1 minute each | new flight curves, bigger group bonus |
| 6 | Stages 8-255: normal stages | 40 enemies each | 1-2 minutes each (memory) | dive speed and shots rise, then level off (memory) |
| 7 | After stage 255 | the counter rolls over | not reached in a normal credit | resets or a mixed "stage 0", by difficulty setting (web-search summary) |

A beginner's credit of 3 ships lasts about 3-8 minutes (memory).

**Unit 1 for our build**: stage 1 then the first bonus stage (stage 3): one fixed screen with no kind of place (an abstract star field), 40 enemies per stage, about 3 minutes for stages 1-3.

## 5. Everything with AI

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Low enemies (20 in formation) | Fly in on curved entry paths; sit in the formation; dive in single file and loop; shoot while diving; die in one hit; 50 sitting, 100 diving | **Mine drone** [`hover_mine`]: floating armoured ball |
| E2 | Middle enemies (16) | Same as E1; dive with a wider sweep; 80 sitting, 160 diving | **Glass jelly** [`jellyfish`]: drifting domed bell |
| E3 | Capture bosses (4) | Sit at the formation's top row; take two hits; dive and open a beam to take a ship; may lead 1-2 escorts to score 800 / 1,600; 150 sitting, 400 diving | **Rock gargoyle** [`gargoyle`]: crouching stone flyer; a pulled-in "net beam" |
| E4 | Transform enemies | Mid-dive, change shape and flight pattern; 160 each; bonus for all three | **Ember sprite** [`fire_sprite`]: three shape-shifting flames |
| E5 | Captured player ship | Held by the capturer; turns hostile if the capturer dies in formation; is freed if the capturer dies while diving | no model; the player's own ship in a net |
| E6 | The formation as a group | Handles entry waves, who dives next, speed per stage, shot caps, bonus stage | formation manager (no model) |

Ally: the rescued ship (E5), not AI. The player's fighter is not AI. Opponent in two-player mode: the second player only takes turns.

## 6. Goals and achievements

- **Goal**: score as much as possible; there is no end.
- **Win**: none; a credit is measured by score and stage reached.
- **Lose**: no ships left.

**Unit 1 must-complete** (each one a check can tell is done):
- clear stage 1 (all 40 enemies destroyed);
- destroy a capture boss with two hits;
- reach the bonus stage (stage 3) and finish it;
- score 10,000 or more by the end of stage 3.

- Achievements (our words): first kill; clear stage 1; clear stage 5; clear stage 10; first bonus stage; clear a bonus stage with all 40 hit; get captured; rescue a ship; fly with the double ship; clear a stage with a double ship; kill a boss in two hits; kill a boss with escorts (800 or 1,600); kill all three shape-shifters; kill the capturer in formation by mistake; reach 20,000; reach 70,000; reach 100,000; clear a stage without being hit; lose all ships on stage 1; clear a stage in under 30 seconds; use only the left half of the screen for a stage.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name "Galaga" and "Galaxian" | **Mine Garden** (title is the typed prompt) |
| The bee, butterfly and boss designs | Mine drone, glass jelly, rock gargoyle (section 5) |
| The shape-shifters (the three copies of older enemy designs) | Ember sprites |
| The fighter's white and red ship | A small turret ship [`turret`] |
| The tractor beam look and sound | A net beam, our own sound |
| The star field and the stage flags | Our own sparkle layer and pennant row |
| The title jingle and entry music | Our own notes from `music_title` |

Not allowed: the name; the three enemy silhouettes; the fighter's silhouette; the tractor beam look; the jingle; the flag badges; pasted pixel art.

## 8. Match against what we already have

Base it would run on: walking sim as a fixed level with a locked camera and an overlay, plus a lot of new rules; the sandbox's creature bolt code is the only projectile AI but is first person and voxel based.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Fixed vertical screen | `cam.offset` with lock | 50 | Top-down; test it |
| M2 Star field | none | 5 | Cheap 2D dots |
| M3 HUD (score, ships, stage) | one text label | 30 | 2D counters |
| M4 Fighter move on one axis | `mover.lock` | 40 | Lock to x |
| M5 Player shot (2 at a time) | bow arrows, first person | 25 | Straight shot; cap |
| M6 Entry paths | none | 0 | Path data |
| M7 Dives and returns | none | 5 | Path data |
| M8 Formation sway | none | 0 | Manager |
| M9 Enemy shots | creature bolts 16 m/s | 45 | Aim down, caps |
| M10 Ramming | contact hit | 30 | Hit box rule |
| M11 Boss two hits | creature health | 60 | Data |
| M12 Tractor beam capture | none | 0 | New |
| M13 Rescue and dual ship | none | 0 | New |
| M14 Backfire capture | none | 0 | New |
| M15 Transform enemies | none | 0 | New |
| M16 Points tables | stat counters | 25 | Data |
| M17 Lives and extra ships | player health only | 10 | New |
| M18 Bonus stage schedule | none | 5 | Rule |
| M19 Stage loop | `next` chain | 15 | Endless loop |
| M20 Sound | `shoot`, `explosion`, `enemy_die`, `hurt`, `game_over`, music | 70 | Beam sound new |
| M21 High score | `user://achievements.json` | 30 | New field |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Low enemy | `hover_mine`, `flyer` motion set | 40 | Behaviour in manager |
| E2 Middle enemy | `jellyfish` | 40 | Same |
| E3 Boss | `gargoyle` | 35 | Beam rule |
| E4 Shape-shifter | `fire_sprite` | 30 | Shape swap |
| E5 Captured ship | none | 0 | New |
| E6 Formation manager | none | 0 | New |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Single screen layout | fixed level, TV picture 276 x 191 | 55 | Adjust ratio |
| F2 Formation of 40 | none | 5 | Spawn slots |
| F3 Bonus stage | none | 0 | New |
| F4 Endless stages | `next` chain | 15 | Loop |
| F5 Main menu | `game.cpp _menu` | 90 | Title only |
| F6 Achievements | `achievements.cpp` | 45 | New counters |
| F7 Pause and options | `hud.cpp pause_menu` | 85 | Reuse |
| F8 Auto-player | walking-sim bot | 5 | Dodge-and-shoot brain |
| F9 Units in play order (stage schedule, bonus every 4th, roll-over at 255) | `next` chain | 15 | A stage counter feeding speed and bonus rules |

Counts: mechanics 21 + AI 6 + features 9 = 36 rows. At 80 or more: 2 of 36 (6%) (F5, F7).

## 9. To build (everything under 80)

**Code**
1. Formation manager: entry paths, slots, sway, dive scheduling, stage speed, bonus stage (lifts M6, M7, M8, M18, E1, E2, E6, F2, F3, F4, F9).
2. Straight player shot with a cap, enemy shots, ramming, boss hit counts (lifts M5, M9, M10, M11).
3. Capture, rescue, dual ship and backfire (lifts M12, M13, M14, E3, E5).
4. Shape-shifters (lifts M15, E4).
5. Lives, points, extra ships, high score, counters (lifts M3, M16, M17, M21, F6).
6. Dodge-and-shoot bot (lifts F8).

**Model / art**
- The player ship and a net beam look. All enemy models exist. picture wanted: a stage at 276 x 191 with 40 enemies, to check they stay readable.

## 10. Not verified

- Looked up: Wikipedia "Galaga" (1981 release, boss two hits, capture and rescue and backfire, bonus stage schedule, larger dual hitbox, sprite limits); arcade-history.com (point table, bonus group bonuses, 10,000 for all 40, 2-way stick and one button, extra life set by dip-switch); web-search summaries confirming the same values.
- From memory: formation breakdown 4/16/20; shot caps (2 and 4); lives 3; extra ship thresholds 20,000 and 70,000; screen size; entry waves count; stage badges; plateau stage; capture needs a spare life.
- Project: only `WHAT_WE_HAVE.md`.
- Deepen pass 30 Nov 2026: one web search (Wikipedia, TrueAchievements, TV Tropes summaries) for the stage schedule, the 40-target bonus stage, five waves, and what follows stage 255. New (memory): stage minutes (about 1 minute), beginner credit 3-8 minutes, shape-shifters from stage 4, the dive pace curve.
- Owner decision: the tractor-beam capture is the trademark behaviour; kept as a net beam, look changed.
