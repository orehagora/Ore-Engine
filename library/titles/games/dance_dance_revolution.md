# Breakdown: Dance Dance Revolution (1998, one- and two-player step-chart game; dance pad becomes arrow keys, a second dancer is AI)

Facts come from Wikipedia, RemyWiki (scoring page) and a Japanese fan timing-window page; items marked (memory) were not found.
Our project facts come from `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

Arrows scroll up a lane to a fixed target row in time with a song. The player presses the matching arrow at the moment
each one reaches the row. Every press is judged by how close it is to the beat; a streak builds a combo, misses drain a
life gauge, and an empty gauge ends the song. Remove the song-locked timing and the arrows mean nothing: the audio
clock, the chart and the judgment windows are the game. Everything else (stage, dancer, grades) is dressing.

## 2. Mechanics

**Input and view**
- **Four-arrow input**: left, down, up, right; the pad has 4 panels per player. On a keyboard: the four arrow keys.
- **Jumps**: two arrows due at the same instant, both pressed together (feet on two panels).
- **Double (8 panels, one player)**: dropped; four keys cannot cover eight panels.
- **View**: a flat screen: a row of four receptors near the top, arrows rise from below; dancer and stage behind; no camera control.

**Chart and timing**
- **Chart**: a list of notes, each with a beat position and a lane; BPM can change inside a song, and a "stop" freezes the scroll for a short time.
- **Note colours**: notes are coloured by how finely the beat is split (quarter, eighth, twelfth, sixteenth...); a reading aid.
- **Judgments**: Marvelous, Perfect, Great, Good, then Miss (older versions had Boo/Almost for a late hit). Looked-up windows: Marvelous about 16.7 ms and Perfect about 33 ms either side of the beat (fan-measured, unofficial); Great about 90 ms and Good about 140 ms (memory).
- **Combo**: consecutive hits that are Good or better; a Miss resets it.
- **Scroll speed option**: the player picks how fast arrows travel (a multiplier, or a fixed speed that follows BPM).
- **Freeze (hold) arrows**: a long bar; press at its head and keep the key down until its tail passes; letting go early gives "N.G." (lost life, combo break); success gives "O.K.". Added in the MAX era.
- **Shock arrows**: a hazard note; do NOT press that row; pressing gives N.G.; avoiding gives O.K.; briefly hides upcoming notes. Added in the X era.

**Life, score and run**
- **Life gauge**: a bar that fills on accurate steps and drains on Miss/N.G.; empty = song failed. Start level and amounts (memory): start about half, Perfect/Great fill a little, Good 0, Miss about -5% of the bar.
- **Dance points** (MAX-era rule, looked up): Perfect +2, Great +1, Boo -4, Miss -8, O.K. +6; a freeze arrow counts 6 points against 2 for a normal arrow; the result is the share of the possible points.
- **Grades** (MAX era): AAA 100%, AA 93%, A 80%, B 65%, C 45%, D below, E if failed.
- **Stages per credit**: 3 songs by default (operator sets 1 to 5); a failed song ends the credit.
- **Song select and tiers**: pick a song and one of five chart tiers; a foot rating shows hardness (early 1-7, later 1-10, the X era 1-20).
- **Results screen**: judgment counts, max combo, score, grade.
- **Pause / retry**: the arcade has none; we keep ours.

**Modes**
- **Single**: one player, four lanes.
- **Versus**: two players each in a Single lane, same song at once, each with its own gauge and score; the higher score wins the song.
- **Course / Nonstop**: a set of songs on one gauge (it returned in later versions).

**Presentation**
- **Dancer on screen**: a character dances in time (bigger on high combos, sad on fail).
- **Background dancers and stage**: lights, speakers, backing dancers (set dressing).

## 3. Themes and features

- Neon dance-hall stage, bright and noisy; exercise and showing off; no story.
- Fast electronic dance tracks with a few slow ones; every song has one chart per tier.
- Unlock songs by playing; grade collection (not core).
- Songs are 1.5-2 minutes, three in a row, so a session is a workout.
- Tone is cheerful and competitive; the second dancer is a friendly rival.

## 4. Level layout and count

A "level" is a song and its chart. Layout style as rules (no copy of any chart):
- A chart has 4 lanes, 90-120 s, 100-700 notes depending on tier. Easiest tier: mostly quarter beats, no jumps or holds. Next: eighths and some jumps. Hard tiers: streams of eighths and sixteenths, jumps, holds, crossovers (the next arrow needs a foot across), a few shocks. Top tier: the same at higher speed and BPM.
- The arcade game has hundreds of songs; ours needs 12 original songs x 5 tiers = 60 charts, 85 to 190 BPM.
- Progression gate: a set is 3 songs; clear = gauge never empty; one finale song unlocked by passing a set.
- Run length: 3 songs, about 5-7 minutes.
- Each song needs an original track (section 9). The original songs are never reused.

## 5. Everything with AI

The original has no AI player: the second dancer is a human. Per the brief the second dancer is a bot. Every number in the
middle column is our design.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| R1 | The second player in Versus mode | Reads the same chart; for each note it draws a judgment from a skill profile (Perfect-or-better / Great / Good / Miss): Easy 40/35/15/10 %, Medium 65/25/7/3, Hard 85/12/2/1; timing jitter inside the matching window; misses 3x as likely on jumps and holds; own gauge, combo and fail rule. | **Rival dancer** [`h_critter`]: an upright cartoon animal mascot on its own lane; cheers on high combo, slumps on fail. |
| R2 | Backing dancers and crowd on the stage | No play role; loop dance clips, brighter when the player's combo passes 50 and 100. | **Stage troupe** [`s_robot` and `h_mascot`, 3-4 copies, tinted]: dancing machines and chibi dancers behind the lane. |

## 6. Goals and achievements

- Goal: clear songs with the gauge alive, raise grades, beat the rival, finish full sets.
- Lose: the gauge empties. Win a song: reach the last note alive. Win versus: higher score at the end.
- Achievements: first song cleared; first full combo; 50-combo; 100-combo; 200-combo; first A grade; first AA; first AAA; clear a song on each tier; clear a set of 3 without a fail; beat the rival on Easy, Medium, Hard; 100 top judgments in one song; finish a hold chain; dodge 10 shocks; pass a top-tier chart; clear at a high scroll speed; clear 12 songs; finish with the gauge nearly empty.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title and series word | Our own title in the main menu (prompt record) |
| "Marvelous" (and Boo/Almost) | FLAWLESS; PERFECT, GREAT, GOOD, MISS may stay (HUD text) |
| Tier names Beginner/Basic/Difficult/Expert/Challenge | EASY, NORMAL, HARD, EXPERT, WILD (song select text) |
| Groove Radar, Dance Gauge, Dance Points | Hype bar, hype points; no radar (HUD text) |
| Arrow art and pad layout art | Our own chunky 8x8-mark arrows (F5) |
| Every song, artist, chart, stage video, announcer | 12 original tracks and charts (section 9); our own stage |
| Dancers and their names | The rival and troupe in section 5 |
| Cabinet look and sound effects | Our own `sounds.json` ids |

Not-allowed list for a building agent: no original song, chart, artist or licensed music; no copied chart layout or arrow
art; none of the words Marvelous, Groove Radar, Dance Gauge; no original dancer characters; no copy of stage screens.

## 8. Match against what we already have

Base: no rhythm base exists. The nearest is the walking sim (third-person body, a text label, the 2D layer, a pause menu,
achievements). No audio clock, no chart, no scoring loop exists.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Four-arrow input | arrows read in `hud.cpp`/`game.cpp` as movement | 40 | Read arrows as timestamped key down/up events |
| M2 Scrolling lanes | 2D layer: rectangles, 8x8 marks, pictures (`hud.cpp`) | 35 | Draw arrows as marks moving up |
| M3 Chart and beat clock | `music_walk` loop only; no audio position | 5 | New: audio clock, chart file (beat, lane, type), BPM changes, stops |
| M4 Judgment windows | none | 5 | New: press time vs note time against window data in `tune.json` |
| M5 Combo | one text label | 10 | Counter and HUD number |
| M6 Life gauge and fail | sandbox hearts/hunger bars (sandbox only) | 20 | New bar on the 2D layer; fail like the sandbox death screen |
| M7 Dance points and grades | achievement tallies (`achievements.cpp`) | 15 | New counter; grade table as data |
| M8 Freeze arrows | none | 0 | New note type with a held-key check |
| M9 Shock arrows | none | 0 | New note type with a press penalty |
| M10 Jumps | two keys can be down together | 30 | Group two same-beat notes, judge both |
| M11 Note colours | 8x8 marks tinted per part | 20 | Colour table by beat split |
| M12 Scroll speed option | pause OPTIONS list | 30 | One more option row |
| M13 Song select and tiers | menu NEW GAME / CONTINUE only | 10 | New list screen with tier choice |
| M14 Three-song run, stage fail | level chain `next`, LEVEL CLEAR text | 15 | Chain 3 song records; fail ends the run |
| M15 Results screen | one centred text block | 25 | Panel with counts and grade |
| M16 Versus with a bot | walking-sim auto-player (movement only) | 5 | New bot that "plays" a chart from a skill table |
| M17 Double (8 panels) | none | 0 | Dropped (four keys) |
| M18 Dancer avatar | third-person body; clips idle/walk/run/jump/cheer | 35 | Needs dance clips |
| M19 Pause and retry | `hud.cpp pause_menu` | 70 | Pause must also stop the audio clock; add RETRY |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| R1 Rival dancer bot | walking-sim auto-player | 10 | Different job: a chart-driven judgment sampler, no movement |
| R2 Stage troupe | wandering creatures; `h_*` bodies | 30 | Actors on a loop with the new dance clips |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Stage dressing | `neon_sign` 95, `speaker` 95, `ceiling_light` 95 | 70 | Props in a fixed level; light tint per song |
| F2 12 original songs, 60 charts | two music loops only | 0 | New music and charts |
| F3 Five chart tiers | none | 10 | Chart data fields |
| F4 Three-song run, 5-7 min | level chain | 15 | See M14 |
| F5 Arrows legible at 276 x 191 | TV picture limits | 60 | Arrows about 16 px; four lanes under 90 px wide |
| F6 PS1 look inside the TV | PS1 renderer | 100 | Already there |

Counts: mechanics 19 + AI 2 + features 6 = 27 rows; at 80 or more: 1 of 27 (4%).

## 9. To build (everything under 80)

**Code**
1. Audio clock and chart player (lifts M1-M5, M10-M12, F4): play a song file, read its position each frame, spawn and scroll notes from a chart, judge presses against windows.
2. Life gauge, points, grade, results screen (M5-M7, M15).
3. Hold and shock notes (M8, M9).
4. Song select and 3-song run with fail (M13, M14, F3).
5. Rival bot (R1, M16): judgment sampler from three skill tables, own gauge.
6. Dance clips and dancer actor (M18, R2).

**Model / art**
- Arrow, receptor and hold-bar art; note colour set (M2, M11, F5).
- 12 original dance tracks, 85-190 BPM, 90-110 s, upbeat electronic; one slow warm-up, one fast finale (F2).
- picture wanted: a lane mock-up at 276 x 191 with four receptors, a combo number, a hype bar and the dancer.
- Stage backdrop set (F1; mostly existing props).

## 10. Not verified

- Looked up: Wikipedia (panels, modes, judgments, feet ratings, freeze and shock arrows, 3 songs per credit); RemyWiki scoring page (dance points, grades); a fan timing-window page (Marvelous 16.7 ms, Perfect 33 ms, unofficial).
- From memory: Great and Good windows, life gauge amounts, tier names, shock arrow's hiding length.
- Not found: official millisecond windows; RemyWiki's life gauge page was not readable.
- The original has no AI player; the rival's numbers are ours. Owner call: rival skill defaults.
- Our project: only `WHAT_WE_HAVE.md` read; `s_robot`, `h_mascot`, `h_critter` come from the streamer-kit body list; confirm they are not streamer presets.
