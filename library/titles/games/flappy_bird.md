# Breakdown: Flappy Bird (2013, single player, mobile original)

Facts came from Wikipedia and web-search summaries (only clone constants were found for the physics); the rest is marked "(memory)".
Our own facts come from `library/titles/WHAT_WE_HAVE.md` only. Edition: the 2013 iOS release (Android 2014); no later clones.

## 1. Core idea

A one-button endless side-scroller. A small bird moves right at a steady speed and falls on its own; each tap makes it
flap up. Pairs of pipes with a gap come at random heights; pass one for 1 point; touching a pipe or the ground ends the
run at once and you restart. Cannot be removed: one input, constant gravity, constant scroll, random-height gaps, instant
death, restart in a second, and the best-score chase with medals.

## 2. Mechanics

**Camera and view**
- **Camera (side scrolling)**: fixed side view, the bird stays at a set screen x while the world scrolls (Wikipedia: side-scrolling).

**Movement**
- **Flap (flapping)**: one tap gives an upward impulse (Wikipedia); the strength is a fixed value (the original's number was not found, so memory).
- **Gravity (flapping)**: constant fall between taps (Wikipedia: it descends automatically); value (memory).
- **Forward speed (auto run)**: constant rightward scroll (Wikipedia); value (memory).
- **Tilt (new mechanic)**: the bird points up when rising and nose-down when falling (memory).

**Combat**
- None.

**Resources**
- **Score**: +1 for each pipe pair passed (Wikipedia).
- **Medals (achievements)** on the game-over screen: bronze 10, silver 20, gold 30, platinum 40 points (Wikipedia).
- **Best score**: kept between runs (memory).

**World rules**
- **Pipes (hazards)**: pairs of green pipes with equal gaps at random heights (Wikipedia); gap size and spacing fixed (memory).
- **Death (one hit)**: hitting a pipe or the ground ends the run (Wikipedia); the ceiling only stops you (memory).
- **Ground (hazards)**: a scrolling ground strip (memory).
- **Time and weather**: none; some versions switch day and night background after a while (memory).

**Saving and UI**
- **UI (score counter)**: big score number at the top, a ready screen with "tap" hint, a game-over card with score, best and medal, a restart button (memory).
- **Save (high score)**: best score only (memory).

## 3. Themes and features

- A cheerful flat side-scene: sky, hills, a ground strip.
- Setting at the start: a flat day sky over a low city skyline with bushes, above a striped ground strip (memory).
- A tiny round bird with a flapping wing.
- Green pipes as the only obstacle.
- Short sound cues for flap, point, hit.
- Very high difficulty and a fast retry as the tone.
- No story, no modes.

## 4. Level layout and count

- **Counts**: one endless level; no stages; pipes spawn forever (memory).
- **Layout style**: a pipe pair every fixed distance, gap centre random within a safe band; gap size constant.
- **Progression**: none; the game does not speed up (memory).
- **Run length**: a run is seconds to a minute; a session is minutes.
- **Style we keep**: one endless strip, random gap height, constant gap and spacing.

**Units in play order** (the original's own units; sources in section 10). There are no levels: one endless strip in front of a city skyline (memory), so the units are the score stages a player meets, which are also the medal thresholds (Wikipedia):

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | The first pipes, score 0-9: the endless strip over a city skyline | 1-9 pipe pairs, a few seconds a run | about 5-10 minutes of retries before a run reaches 10 (memory) | Tap to flap, gravity, the scroll, pipe gaps at random heights, death on touch, the instant retry |
| 2 | Score 10-19 (bronze medal at 10) | 10 more pairs, about 15-30 s a run (memory) | about 10-20 minutes (memory) | The first medal, the best score to beat |
| 3 | Score 20-39 (silver at 20, gold at 30) | 20 more pairs | about 20-60 minutes (memory) | Nothing new in the rules: only the long chain of identical gaps (the game does not speed up, memory) |
| 4 | Score 40 and over (platinum at 40) | open-ended | 1 hour and more (memory) | Endurance only |

**Unit 1 for our build**: the endless strip in front of a low city skyline (kind of place: a city behind the ground strip), pipe pairs until score 10, about 5-10 minutes (memory) of quick runs.

## 5. Everything with AI

There is no AI creature. Obstacle behaviour only.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Pipe pair spawner | Spawns a pair each fixed distance ahead; gap centre random in a band; moves left at the scroll speed; removed when off screen; awards +1 when the bird passes the centre | **Reed gate pairs** (new model: two stone columns, mossy cap; or reuse `pillar` for both columns) |
| E2 | The player's bird | One body; the player controls it | **Our flier** [`bird` or `snow_slider`, different colour] flapping |

Behaviour patterns (for the building agent):
1. Constant scroll; 2. Random gap spawner; 3. Score on pass; 4. Death on touch; 5. Gravity with impulse; 6. Restart; 7. Medal threshold; 8. Best-score store; 9. Tilt by speed; 10. Ground scroll; 11. Ready state; 12. Game-over state; 13. Camera lock; 14. Safe-band rule so every gap is reachable (the gap-to-gap height change must be coverable by flaps (memory)); 15. Despawn off screen; 16. Sound cue per event; 17. Background switch (optional); 18. Retry delay under one second (memory); 19. Seeded random for tests; 20. Auto-player rule (flap when below the next gap's lower edge).

## 6. Goals and achievements

- **Goal**: pass as many pipe pairs as you can.
- **Win**: none; a run only ends in a loss, and the score is the result.
- **Lose**: touch a pipe or the ground.

**Unit 1 must-complete** (each one a check can tell is done):
- Pass the first pipe pair (score 1).
- Reach a score of 10 in one run (the first medal threshold).
- Restart after a death within 1 second.
- Beat the previous best score once.
- Achievement kinds: first point, 10 points (bronze), 20, 30, 40 (platinum), 50, 100 points, new best, 5 runs, 50 runs, score 10 on the first run, score 0 three times in a row, survive 30 s, pass 3 gates without a missed flap, flap 1000 times in total, nearest-miss pass, the second run better than the first, play on two days, a platinum with no pause.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The name "Flappy Bird" and the bird's look | A different title; the bird is a different species and colour (section 5 E2) |
| Green pipes of the original shape | Stone columns (E1) |
| The background art and ground strip | Our own flat scene |
| The sounds | Our own set (`sounds.json`: jump, coin, hit) |
| The medal art | Our own badges |
| The developer and company names | Not used |

Not-allowed list for a building agent: no original pipe art, bird art, title, sound or font; no copy of the score screen layout.

## 8. Match against what we already have

**Read first** (corrected 30 Nov 2026): the base is the **walking sim** in **side view** with the **forced-scroll stage** in "push" mode: `flap` m/s on each jump press, `speed` 6 m/s (set `ramp` 0 for no speed-up), a `ceiling`, `floor` "fail", and the "gates" segments (two pipes with a 3.4 m gap at a random height; untested). The auto-player already flaps to the middle of the next gap. The sandbox is no help. Missing: the tilt, the medal card and the flier model's flap clip.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Fixed side camera | side view mode (finished) | 85 | Record `side` |
| M2 Constant forward scroll | forced-scroll stage, push mode, `speed` 6 m/s | 85 | `ramp` 0 |
| M3 Gravity and impulse flap | forced-scroll `flap` m/s on each jump press | 85 | Tune flap and gravity |
| M4 Tilt of the bird | actor body turns | 20 | Pitch by speed |
| M5 Score per pipe pair | scroll event `passed`, HUD passed count | 85 | Use |
| M6 Medals at 10/20/30/40 | `achievements.cpp` | 75 | Data thresholds |
| M7 Best score kept | scroll HUD best; high-score table | 85 | Use |
| M8 Random gap spawner | "gates" segments: two pipes, 3.4 m gap at a random height | 90 | Use as is |
| M9 Death on touch | `floor` "fail" and boxes with `hurt` fail the run | 85 | Use |
| M10 Instant restart | a fail starts the run again | 85 | Use |
| M11 Ground and ceiling stop | `ceiling` m over the start; fail floor | 85 | Use |
| M12 Game-over card and ready screen | PRESS SPACE hover until the first press; results panel | 80 | Medal on the panel |
| M13 Sounds | `jump`, `coin`, `hit` ids | 85 | Data |
| M14 Achievements | `achievements.cpp` | 75 | Data |
| M15 Auto-player for this game | scroll auto-player flaps to the middle of the next gap | 90 | Use |
### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Reed gate pairs | "gates" segment boxes; `pillar` model | 80 | Pipe look as the box model |
| E2 Our flier | `bird` model, flyer motion set | 80 | Flapping motion exists as a flyer set |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Endless level | endless world with the forced-scroll strip | 85 | Use |
| F2 Flat sky scene | sky colour, fog | 70 | Record colours |
| F3 Ground strip | ground sheet | 70 | Record |
| F4 No story, one mode | menu NEW GAME | 90 | Nothing |
| F5 Day-night switch (optional) | sandbox day only | 20 | Skip |
| F6 Unit 1: the endless strip over a city skyline to score 10 | forced-scroll stage with flap and gates segments | 85 | A record: flap, gates, side view, city backdrop |

Counts: mechanics 15, AI things 2, features 6 = 23 rows. At 80 or more (after the 30 Nov 2026 rescore): 17 of 23 (74%): M1-M3, M5, M7-M13, M15, E1, E2, F1, F4, F6 (was 3 of 22, 14%).

## 9. To build (everything under 80)

Code (most rows were lifted by the forced-scroll stage; what is left):
1. **Tilt by vertical speed** (M4).
2. **Medal thresholds on the results panel** (M6, M14: data on the achievement list).
3. Optional day-night background switch (F5).

Model / art:
- Reed gate (stone column pair), a flat sky scene, a medal badge.
- picture wanted: the gate pair with a clear gap, for the spawner's size.

## 10. Not verified

- Looked up: Wikipedia (one-tap control, pipe pairs with equal gaps at random heights, +1 per pair, death on pipe or ground, medals at 10/20/30/40, iOS 24 May 2013, Android 30 Jan 2014, removal 10 Feb 2014); web-search results only showed other people's clone constants.
- Still from memory: flap impulse, gravity, scroll speed, gap size and spacing, tilt, ceiling rule, best-score save, UI layout, day-night switch, restart delay, reachable-gap rule.
- Read in our project: only `WHAT_WE_HAVE.md`.
- Owner decision flag: none; the flap-through-gaps loop is generic.
- No page text addressed me.
- Deepen pass (30 Nov 2026): no new lookup (the medal thresholds already sourced give the units). From memory: the city skyline backdrop, every minute figure, run lengths per stage. Added a section 3 start line, the unit table (4 score stages), the unit 1 line (a city behind the ground strip), Win line, unit 1 must-complete, row F6; tagged 11 section 2 names (10 mapped, 1 new mechanic). Rescored 13 stale rows against WHAT_WE_HAVE (side view mode, forced-scroll stage push mode with flap, ceiling, fail floor, gates segments, the auto-player's gap rule, HUD best and passed, results panel): 14% -> 74%; corrected the section 8 base line; section 9 cut to what is left.
