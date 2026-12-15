# Breakdown: osu! (standard mode, current stable and lazer rules; taiko, catch and mania excluded)

Facts come from Wikipedia and the game's own official wiki (osu.ppy.sh/wiki); what could not be confirmed carries "(memory)".
Our project facts come from `library/titles/WHAT_WE_HAVE.md`; no code was opened.

## 1. Core idea

A rhythm game played with a pointer on a flat field. Circles appear on the field one after another; each has a shrinking ring that closes on it at the exact beat, and you click it in time. Some are sliders (hold and follow a path), some are spinners (circle the pointer round the middle). Accuracy windows, a combo that builds while you do not miss, and a health bar that drains all the time decide whether you pass. Remove the music-timed click targets or the shrinking-ring timing and it stops being this game. Licensed songs are never reused: our songs are our own.

## 2. Mechanics

- **Playfield and view (cursor picking)**: a 2D field of 512 x 384 units (memory) shown full screen; the pointer is the player's only body.
- **Hit circle (rhythm)**: appears early, fades in, a ring closes on it; click inside it within the hit window.
- **Approach time (AR) (rhythm)**: objects start fading in `preempt` ms before the hit time: AR 0 = 1800, 5 = 1200, 10 = 450 ms (steps: -120 ms per AR below 5, -150 ms per AR above 5); full opacity at about 2/3 of that time.
- **Circle size (CS) (new mechanic)**: radius r = (54.4 - 4.48 x CS) x 1.00041 in field units; CS runs 0-10; spinners ignore it.
- **Hit windows (OD) (rhythm)**: 300 within 80 - 6 x OD ms; 100 within 140 - 8 x OD; 50 within 200 - 10 x OD; outside the 50 window is a miss.
- **Slider (new mechanic)**: click the head, hold, and follow a ball along a path with a follow circle; ticks along it; repeats bounce it back.
- **Slider scoring (score)**: the whole slider gets 300/100/50 by the share of parts hit (head, tail, ticks, repeats); each tick 10 points; each repeat and tail 30 points.
- **Spinner (new mechanic)**: hold and spin the pointer round the centre; the 300/100/50 comes from the ratio of spins done to spins needed; each full spin before completion 100 points, each after 1,100 (1,000 bonus).
- **Combo (rhythm combo)**: counts hits in a row; a miss resets it; score for a circle = value x (1 + combo multiplier x difficulty multiplier x mod multiplier / 25), combo multiplier = max(combo before - 1, 0).
- **Difficulty multiplier**: a rounded sum of HP, CS, OD and a clamped note-density term, divided by 38 and multiplied by 5.
- **Accuracy (rhythm)**: 300 = full, 100 = one third, 50 = one sixth, miss 0, over the maximum.
- **Grades (rhythm)**: SS = all 300; S = over 90% 300s, at most 1% 50s, no misses; A = over 80% 300s and no misses, or over 90%; B = over 70% and no misses, or over 80%; C = over 60%; D otherwise.
- **HP (health) (health bar)**: a bar that drains by itself; HP setting 0-10 (10 harshest) also sets the miss cost and gain per hit; empty = fail; Easy halves it, Hard Rock x1.4 (max 10), Double Time drains 50% faster, Half Time 25% slower.
- **Mods (difficulty)**: Easy (CS halved), No Fail, Half Time, Hard Rock (CS x1.3 max 10), Sudden Death, Perfect, Double Time, Nightcore, Hidden, Flashlight, Relax, Autopilot, Spun Out, Auto, Cinema; multipliers multiply together. Speed ratios (1.5, 0.75) and score multipliers are from memory.
- **Combo colours and skin (new mechanic)**: a looping list of colours for circles; skins swap graphics and sounds.
- **Hit sounds (new mechanic)**: a hit sound per click; sets (normal, soft, drum); a volume per section from the map (memory).
- **Breaks and map timing (rhythm)**: breaks without health drain; timing points set tempo, slider speed and volume (memory).
- **Results screen and replays (ghost replay)**: results with grade, accuracy, max combo, a hit-error bar; replays and local score saving (memory).
- **Ranking (leaderboard)**: a player's ranking uses top 200 performance scores; ranked maps pass two nominations (confirmed, not needed for our single-player game).

## 3. Themes and features

- Menu: song carousel with preview, search, sorting by difficulty (memory).
- Difficulty ladders: several difficulty levels per song.
- A beatmap editor for making your own (the game's own tool; we need only a data file).
- Skins and backgrounds per song.
- Four modes in the original; we keep standard only.
- Tone: bright, loud, arcade; a playful anime-style frame (not copied).

## 4. Level layout and count

- A "map" is a song with a pattern file of timed objects; patterns are listed per difficulty.
- Counts: ranked maps number in the hundreds of thousands (memory); our game needs 8-12 own songs with 2-3 difficulties each.
- Layout style: streams (rapid same-spacing circles), jumps (far apart), sliders with curves, spinners at the end of a section, breaks between sections.
- Progression: free pick, no gates in the original; ours can unlock by pass.
- Run length: 1-5 minutes a song (a length limit of 4:30, later 6 min applied to approved maps; confirmed).

**Units in play order** (the original's own units; sources in section 10): the game has no places; a song's difficulty ladder is the order a new player climbs, so the rows are difficulty stages (star ranges from the official wiki).

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Easy maps, under 2.0 stars (one flat playfield screen, no place) | one song, 1-5 minutes | about 2-5 minutes a song, 15-30 minutes to pass a first few (memory) | circles with a slow closing ring, plain sliders, a spinner, long breaks, the health drain (memory for the pattern content) |
| 2 | Normal maps, 2.0-2.69 stars (same) | one song | about 2-5 minutes a song | curved sliders, repeats, tighter spacing (memory) |
| 3 | Hard maps, 2.7-3.99 stars (same) | one song | about 3-5 minutes a song | jumps across the field, short streams, faster approach (memory) |
| 4 | Insane maps, 4.0-5.29 stars (same) | one song | about 3-5 minutes a song | long streams, big jumps, high approach and accuracy settings (memory) |
| 5 | Expert and Expert+ maps, 5.3 stars and up (same) | one song | about 3-6 minutes a song | the densest patterns; the hard mods stacked for score (memory) |

**Unit 1 for our build**: unit 1, one Easy song on one flat playfield screen (no kind of place), 1-5 minutes long, about 15-30 minutes for a first player to pass a few.

## 5. Everything with AI

The original has no creatures. Other players are scores and ghosts only.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Other players on a leaderboard (scores shown as a list) | Show a stored score for the same map; no live play in single mode | **Ghost rival**: a stored list of 5 scores with fake names; a replay is a pointer path that plays alongside; accuracy spread chosen from the map's difficulty |
| A2 | Auto mod (the game plays itself) | Moves pointer exactly onto every object at exact time | **Demo pilot**: the existing auto-player pattern, a pointer follow with 100% timing |
| A3 | Spectated player (live watch) | Stream of pointer moves | Not needed |

## 6. Goals and achievements

- **Goal**: pass every song on a harder difficulty and raise each grade towards S and SS.
- **Win**: finish a song with health above 0; pass = grade D or better; chase S and SS.
- **Lose**: health hits 0 (fail) unless No Fail.

**Unit 1 must-complete** (each one a check can tell is done):
- Hit a first circle inside its hit window.
- Follow one slider from head to tail.
- Finish one spinner.
- Reach the end of one Easy song with health above 0 (a pass, grade D or better).
- See the results screen with grade, accuracy and best combo.

- Achievements: first pass; an S; an SS; a full combo; a 100-combo; a 500-combo; pass on Hard; pass with Hidden; pass with Double Time; no 50s; a perfect spinner; a slider with all ticks; a pass in fewer than 3 tries; a pass with accuracy over 98%; pass every song of one set; play for 1 hour; unlock the last song; beat a ghost rival; finish a song with no misses and no breaks.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The name "osu!", the pink circle logo, the mascot characters | A different name and shape: **Pulse Pop** with a drum-like round target |
| Songs, charts and background art of any map | Our own songs in `assets/sounds/`, patterns made from kinds only (streams, jumps, sliders) |
| Skin graphics, hit sounds, combo colours | Our own PS1-style circles and sounds |
| The editor and ranking site | None (no online) |
| Mod names and abbreviations | Generic words: easy, hard, fast, slow, hidden, dark (kept as plain words) |

Not-allowed list: no song, chart, skin, logo, mascot, username or sound set from the original; no licensed music at all.

## 8. Match against what we already have

Base: `rhythm_chart_engine` in screen mode (WHAT_WE_HAVE, 30 Nov 2026: chart, windows, combo, life gauge, ranks, song select; taps on lanes only, no pointer). Earlier note, kept: the nearest was the walking sim for its real-time loop and `hud.cpp` text and 2D drawing (filled rects, marks), plus the sound system. There is no pointer-click play, no timed note system and no menu list.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Playfield and pointer | mouse look in `game.cpp` (look, not cursor) | 20 | Needs a 2D cursor mode |
| 2 Hit circle with ring | `rhythm_chart_engine` notes (lanes, falling) | 40 | Notes placed on a field with a closing ring are new |
| 3 Timing from song | `rhythm_chart_engine` chart clock (60 fixed steps, never sound) | 40 | Lock the clock to a song's position |
| 4 AR, CS, OD windows | rhythm windows perfect 0.05 / great 0.1 / good 0.16 s | 50 | Windows from OD; AR and CS are new |
| 5 Sliders | none | 5 | Path follow |
| 6 Spinners | none | 5 | Angle accumulate |
| 7 Combo and score | rhythm vars `score combo maxcombo` | 80 | Our own combo formula as data |
| 8 Accuracy and grade | rhythm `accuracy`, rank C/B/A/S | 80 | Add D and SS |
| 9 HP bar | rhythm life gauge, fail at 0 | 80 | A steady drain added |
| 10 Mods | none | 10 | Multipliers table |
| 11 Hit sounds | sound ids | 55 | Pick, add a few |
| 12 Results screen | `hud.cpp` text | 50 | Text drawing |
| 13 Song menu | rhythm `songs` list opens SELECT SONG | 80 | Fits as is |
| 14 Local scores | `high-score-stats` table in `high_scores.json` | 80 | One table per song |
| 15 Pause | pause menu | 80 | Reuse |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Ghost rival | none | 5 | Stored scores and replay |
| A2 Auto play | rhythm auto-player hits each note at its time (+- jitter) | 50 | Moving a pointer to the note is new |
| A3 Spectate | none | 0 | Skip |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 8-12 own songs | `music_title`, `music_walk` only | 5 | New songs and patterns |
| F2 Several difficulties | none | 0 | Data files |
| F3 Pattern file format | rhythm written `chart` [[beat, lane]] | 60 | Add x, y and object kind |
| F4 Fail and pass flow | LEVEL CLEAR text | 40 | Adapt |
| F5 Achievements | `achievements.cpp` | 80 | Data |
| F6 Skins | none | 0 | Skip |
| F7 Units in play order: Easy, Normal, Hard, Insane, Expert difficulty stages | rhythm `songs` list, `density` | 50 | Several charts per song by density (lifted with F2) |

Counts: mechanics 15 rows, AI 3 rows, features 7 rows, total 25. At 80 or more: 7, 8, 9, 13, 14, 15, F5 = 7 of 25 (28%). (Rescored 30 Nov 2026 from WHAT_WE_HAVE's `rhythm_chart_engine` base.)

## 9. To build (everything under 80)

### Code
1. Lock the `rhythm_chart_engine` clock to the song position and place notes on a 2D field (lifts mechanics 2, 3, 4, F1, F3, F7).
2. Cursor mode with a visible pointer and click targets (lifts 1, 2, 5, 6).
3. Hit-window judgement, combo, score, accuracy, grade (lifts 4, 7, 8).
4. Sliders and spinners (lifts 5, 6).
5. HP bar and fail rule (lifts 9, F4).
6. Song list screen and results screen (lifts 12, 13).
7. Ghost rival replay (lifts A1) and pointer auto-player (lifts A2).
8. Mods table (lifts 10).

### Model / art
- A round target set, a ring, a slider ball and body, a spinner disc (2D shapes, no 3D models).
- 8-12 own songs and patterns.
- picture wanted: a hit circle with closing ring, for the 2D drawing.

## 10. Not verified

- Looked up: Wikipedia (modes, ranking, osu! facts), the official osu wiki (hit windows, circle size, approach times, ScoreV1 scoring, slider and spinner scoring, accuracy, grade thresholds, HP and mod effects).
- Still from memory: playfield size 512 x 384, exact mod speed and score multipliers, hit sound sets, replay saving, ranked map counts, results screen contents, timing point details, slider ticks' spacing rule.
- Not opened in our project: no code read; scores from WHAT_WE_HAVE.
- Owner decision: none; no licensed songs are reused.
- Deepen pass 30 Nov 2026: the official osu wiki (difficulty names and star ranges: Easy under 2.0, Normal 2.0-2.69, Hard 2.7-3.99, Insane 4.0-5.29, Expert 5.3-6.49, Expert+ 6.5 up). Still memory: what each difficulty stage adds in patterns, all first-time minutes. Rescored rows 2, 3, 4, 7, 8, 9, 13, 14, A2, F3 from WHAT_WE_HAVE.
