# Breakdown: PaRappa the Rapper (1996 PlayStation, single player; the 2006 PSP and 2017 PS4 extras are not covered)

Facts came from Wikipedia (game page) and PSX Data Center (the Japanese disc page, for buttons, unlocks and saving). Our side comes from `library/titles/WHAT_WE_HAVE.md`.
This covers the first game only. Numbers not found are marked "(memory)".

## 1. Core idea

A rhythm game told as a cartoon story. A teacher character raps a short line over a backing track; a lane at the top of the screen shows button symbols for it; the player copies the line by pressing the same buttons on the beat. A "rap meter" with four ranks (Awful, Bad, Good, Cool) rewards staying on beat. Each song is one lesson in a small everyday story (a driving test, cooking, a shop, and so on). Take away the call-and-response lane or the rank meter and it stops being this game. The songs are the game: here every song, lyric and tune must be original.

## 2. Mechanics

### Camera and view
- **Stage view**: a fixed stage picture with a flat paper-cut look; the teacher and the player's character stand in it and a lane runs along the top of the screen (Wikipedia, PSX Data Center). Camera cuts between lines (memory).

### Rhythm input
- **Scrolling lane**: a horizontal meter across the top; symbols scroll left to right; press the matching button as a symbol reaches the mark (PSX Data Center).
- **Buttons**: four face buttons (X, Circle, Triangle, Square) are the prompts; Start gives up; holding the D-pad left or right makes the character repeat the opening line when freestyling (PSX Data Center). L1/R1 are used only for a voice-change cheat (PSX Data Center).
- **Timing window**: no number is published on the pages read; judged on beat, early or late counts as a miss (memory).
- **Call and response**: the teacher raps a line; the player answers it; lines come in pairs (Wikipedia: "only the first line of each pair affects the rank changes").

### Rank meter ("U Rappin'" meter)
- **Ranks**: four, lowest to highest: Awful, Bad, Good, Cool (Wikipedia).
- **Falling**: a bad line makes the next lower rank flash; two bad lines in a row drop one rank; two more drop another (Wikipedia).
- **Rising**: two good lines in a row raise the rank by one (Wikipedia).
- **Start and hold**: staying on beat keeps you in Good (Wikipedia).
- **Pass and fail**: a stage is cleared by finishing the song at Good or better; finishing at Bad or Awful, or dropping below Awful, fails and you restart (Wikipedia).
- **Pair rule**: only the first line of a pair changes the rank flash; a missed second line after a good first one does not flash (Wikipedia).

### Freestyle and Cool mode
- **Freestyle**: while Cool is flashing, rap something other than the set line; the game scores variety (Wikipedia).
- **Cool mode**: only after the game is cleared once (Wikipedia; Hardcore Gaming 101 via a search summary agrees): the teacher leaves, you rap freely for big points; two weak freestyles in a row bring the teacher back at Good.
- **Cool finish**: ending a stage at Cool gives a special ending (Wikipedia).

### Stages and progress
- **Six stages in a fixed order** (Wikipedia); five are teacher lessons and the sixth is a live show with a guest.
- **Replay**: cleared songs can be replayed to chase Cool; there is also a practice stage and a replay feature (PSX Data Center).
- **Scores**: points shown per song; stage thresholds for unlocks of 3000 (stage 1) and 4000 (stage 5) at Cool (PSX Data Center). Other thresholds (memory).
- **Lyrics**: song subtitles in five languages (PSX Data Center).

### Menus, unlocks, saving
- **Unlocks**: clearing every stage at Cool opens a bonus level with two characters dancing; high-score and Cool conditions open two extra playable characters and a voice-swap cheat (PSX Data Center).
- **Saving**: progress and high scores go to a memory card, 1 block (PSX Data Center).
- **Length**: short; a full run is about 30 minutes (memory; critics call it short per Wikipedia).

## 3. Themes and features

- Bright, flat, paper-cut cartoon world; every stage is an everyday place (a training hall, a road, a shop, a kitchen, a bathroom queue, a stage).
- Light romance story: the hero wants to impress someone and has a rich rival.
- Songs in a hip-hop style with silly rhyming lessons; strong comic voices.
- Modes: story (6 stages), replay for rank, practice, Cool-mode bonus level, two extra playable characters.
- Original credits: one designer-composer, one artist (Wikipedia). Names go on section 7.

## 4. Level layout and count

- **Count**: 6 stages, no maps or free movement; each is one song of a fixed length (about 1.5-2 minutes each, memory).
- **Layout style**: a single stage set per song with the teacher in front; the story between songs is a short cutscene.
- **Order and gates**: strict order 1-6; each is unlocked by finishing the last at Good or better (Wikipedia). After the story, replay and Cool mode open.
- **Pacing**: the first song teaches the lane slowly; later songs add faster lines, off-beat gaps and longer phrases (memory).
- **Run length**: story about 30 minutes; replay for Cool several hours (memory).

## 5. Everything with AI

All characters are scripted performers. Each stage has one teacher whose lines are a fixed timed script; nothing reacts to the player except the rank-driven animation and the teacher leaving in Cool mode.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| P1 | The five teachers (one per lesson stage) | Stand in front; rap a fixed phrase list timed to the backing track; pause while the player answers; react (cheer, frown) to the current rank; in Cool mode leave the stage and return after two weak freestyles | Five **lesson masters**: `mushroom_walker`, `cactus_creature`, `crab`, `slime`, `h_mascot` retinted; each wears a prop (a hat or apron) from the prop list |
| P2 | The guest MC in the last stage | Raps the opening line, then hands to the player; same script rules | `h_critter` (new hat, new colour) |
| P3 | The rival | Scripted: appears between songs, uses the player's weakness (cheats, jokes); in the show stage he performs a fixed gag | `s_gent` (top hat), new name |
| P4 | The love interest | Stands in the crowd; swaps between three poses by the song's rank (smile, neutral, frown) | `h_trainer` retinted, flower hat |
| P5 | Crowd, passers-by and background cast | Dance in a loop; swap to a clapping pose when rank is Cool | `s_bunny`, `s_catfolk`, `s_pupil` retinted, looping `cheer` clip |
| P6 | Bonus-level pair | Two characters dance on a table when every stage is cleared at Cool | Two retinted `s_maid` / `s_cosy`, new dance |

## 6. Goals and achievements

- Win: clear the sixth song at Good or better. Lose: the song fails (rank drops below Awful, or ends below Good); restart that song. No lives.
- Longer goals: clear every stage at Cool, unlock bonus content, chase scores.
- Achievement kinds (our words): clear stage 1; clear all six; clear a song with no miss; reach Cool in a song; enter Cool mode; finish a song at Cool; clear every song at Cool; get 3000 points in one song; use practice; replay a cleared song; unlock a second playable character; unlock the voice swap; open the bonus level; clear a song after failing twice; clear the game in one sitting; save the game; reach Cool in the last stage; freestyle for 10 lines; perfect first lines in a whole song.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title, the hero (a rapping paper-thin dog), his name and look | Original hero: `h_mascot` retinted, new name; section 5 P2 |
| All characters, names, voices and the plot (rival, love interest, five teachers and their lessons) | P1-P6 above; lessons rewritten as different everyday tasks |
| The six songs, their lyrics, melodies and button charts | Six original songs, each with an original chart (see list) |
| The rank names "Awful, Bad, Good, Cool" and the meter name | Own names (e.g. Flat, Off, On, Hot) and our meter name |
| The paper-cut art style and cast designs | Our PS1 flat-shaded look on our own models |
| Stage settings (karate hall, cars, flea market, kitchen, filling station, stage) | Six different everyday places, named by us |

**Original tracks needed** (songs and lyrics are never reused): six original rap-style songs, 1.5-2 min each, with a fixed tempo (about 80-120 bpm, memory), a looping backing track, a teacher line script and an answer line script of 8-16 lines each, a button chart per line, and a speaking voice or sung text for the lines. Plus a short title tune and a bonus-level tune. Written by us; never pitched or phrased like the original songs. The sound set has only two music loops (WHAT_WE_HAVE section 8), so this is all new.

Not-allowed list for a building agent: no original character, song, lyric, melody, chart, level setting, lesson, plot, voice line or art; no names from the original; no copying of the original's hook phrases.

## 8. Match against what we already have

Base it would run on: the **walking sim** (fixed picture, one text label, the third-person follow camera, 2D drawing for the lane). There is no beat clock, no music sync, no real-time button judging.

### Mechanics

| Item | Closest we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Scrolling button lane | `hud.cpp` filled rectangles and 8 x 8 mark shapes | 15 | Draw four symbols on a lane over the picture; needs the beat code |
| M2 Four-button input | Keyboard input, WASD and mouse | 50 | Map four keys; no gamepad exists |
| M3 Beat clock and timing window | Fixed 60 steps a second; no music position | 10 | Add a song clock; judge presses against chart times |
| M4 Call and response script | None | 10 | Timeline of teacher lines and answer lines per song |
| M5 Four-rank meter with change rules | `hud.cpp` bars in the sandbox (hearts) | 20 | A rank counter with the pair rules; a new bar |
| M6 Pass and fail by final rank | LEVEL CLEAR text and `game_over` sound exist | 30 | Evaluate rank at song end; restart on fail |
| M7 Cool mode freestyle | None | 5 | Free input timing window, score by variety; new code |
| M8 Six stages in order | `next` level chain and `levels.json` | 60 | Six song records; no record uses `next` yet |
| M9 Replay for rank, practice mode | CONTINUE and menu | 30 | Per-song best rank saved; menu list |
| M10 Unlocks and bonus level | Achievements per record (`achievements.cpp`) | 30 | Unlock flags as data; counters for ranks |
| M11 Score points | None (no score) | 10 | Points per press quality |
| M12 Lyric subtitles | FreeType text, genre fonts | 60 | Draw current line in time with the chart |
| M13 Stage camera and cutscene cuts | Third-person follow camera, fixed offset | 40 | Cuts need scripted camera moves; none exist |
| M14 Memory card save | `user://levels.json`, sandbox save | 40 | Save best ranks and unlocks; only the level reached is saved now |
| M15 Character animation to beat (rap, cheer, frown) | `cheer` clip, idle, walk | 25 | Add rap and frown clips; motion sets have no talk clips |
| M16 Music playback and song selection | Two music loops only | 10 | Many stems with a position clock; sound engine has loops only |
| M17 Voice or sung lines | None (streamer voice switch is off) | 5 | Needs voice assets or a text-to-speech pass |

### AI things

| Item | Closest we have | Score | How we would use or adapt it |
|---|---|---|---|
| P1 Teachers (script performer) | Walking-sim creatures only wander | 15 | A scripted actor driven by the chart; new code, five new looks (models exist) |
| P2 Guest MC | Same | 15 | Same actor script; new hat |
| P3 Rival | None | 10 | Cutscene-only actor |
| P4 Love interest rank-pose swap | Motion sets idle/move/alert/hit | 25 | Pose swap by rank; needs poses |
| P5 Crowd loop and cheer | `cheer` clip, `h_*` / `s_*` bodies | 60 | Place crowd, loop cheer when rank Cool |
| P6 Bonus-level dancers | Same | 55 | A dance clip; models exist |

### Features and layout

| Item | Closest we have | Score | How we would use or adapt it |
|---|---|---|---|
| L1 Six stages, one set each | Fixed level from `items` with models and boxes | 65 | Level records with props from section "Finished prop models"; no triggers needed |
| L2 Story cutscenes between songs | None (text label only) | 10 | Needs a dialogue or cutscene player; none exists |
| L3 Stage set kinds (gym, road, shop, kitchen, bathroom, stage) | `tavern_front`, `shop_front`, `map_table`, `furnace_stone`, `fountain`, `podium`, `bus` | 60 | Compose from existing props |
| L4 Paper-cut look | PS1 renderer, flat tints | 40 | Our own flat style; no outline effect on props |
| L5 Rank names and menu text | Main menu and fonts | 55 | Data and strings |
| L6 Six original songs | Two loops | 5 | Entire music project (section 9) |
| L7 Bonus content unlocked at all-Cool | Achievements | 30 | Hidden stage record gated by flags |
| L8 Practice stage | Menu | 30 | Same stage with no fail |

Counts: mechanics 17 rows, AI 6 rows, features 8 rows = 31 rows. At 80 or more: 0 of 31 (0%).

## 9. To build (everything under 80)

Code (ordered by what it unblocks):
1. **Song clock and chart judge**: music position, timed charts, press timing, miss/hit (M1, M3, M4, M5, M6, M11, M16; all rows from the game).
2. **Rank meter and pass/fail** with the pair rules and restart (M5, M6, M9).
3. **Scripted performer actors** driven by a chart (P1-P4), plus rap/frown/dance clips (M15, P6).
4. **Cool mode**: free-timing freestyle scoring (M7).
5. **Per-song save**: best rank, points, unlock flags (M10, M14, L7, L8).
6. **Cutscene or text player** between songs (L2, M13).
7. **Voice or sung lines** (M17).

Model / art:
- Six original song sets; new hat and prop kits for the five lesson masters; picture wanted: a flat paper-cut style reference for our own cast (L4).
- Rap and frown clips for every actor body.
- Music: six songs, title tune, bonus tune (original).

## 10. Not verified

- **Looked up**: Wikipedia (release dates, ranks and rules, stage count, Cool mode, credits, sales); PSX Data Center (buttons, unlocks, saving, features); search summaries for Hardcore Gaming 101 and an overview of the lane (not read directly).
- **Still from memory (7)**: timing window; per-song length of 1.5-2 min; tempo range; all point thresholds except the 3000 and 4000; camera cuts; run length; character-animation detail.
- **Our side**: read only WHAT_WE_HAVE; no code opened. Score doubt: a beat clock may be easier than rated if the sound code exposes a playback position (godot-era `AudioStreamPlayer` position; the C++ engine's `core/sfx.cpp` was not checked).
- **Owner decisions**: the rhythm-lane-with-teacher gimmick is the game's trademark; kept as mechanics only, with a new look, songs and names.
