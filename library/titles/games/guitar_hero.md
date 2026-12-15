# Breakdown: Guitar Hero (2005, single-player Career plus the two-player face-off)

Facts from the first game's public write-ups (see section 10); the project side from `library/titles/WHAT_WE_HAVE.md`. Everything is in our own words.

## 1. Core idea

Notes scroll towards you down a five-lane highway on a song you hear. You hold the right fret key(s) and strum at the moment each note crosses the strike line. Hits build a streak, the streak builds the multiplier, glowing phrases build Star Power, and a meter that rises on hits and falls on misses decides whether the song is finished or the crowd turns on you. Cannot be removed: the scrolling chart locked to a real song, the five lanes, hold-plus-strum timing, the multiplier, Star Power, the fail meter. The plastic guitar is only the input; here it becomes keys. Without original tracks that carry a full chart each there is no game.

## 2. Mechanics

**Camera and view**
- **Note highway**: a fretboard-like lane strip tilted away from the player; notes in the colour and lane of their key slide towards a strike area. Fixed camera behind the player's stage character in the background. Five lanes.
- **Stage view**: a band, a crowd and a lit stage behind the highway; characters and crowd react to how well you play.

**Input**
- **Five fret keys**: one per lane; in the original, three on Easy, four on Medium, five on Hard and Expert.
- **Strum**: a separate press (up or down, either counts) needed to play a note; notes on the same beat as a chord need all their frets held first.
- **Hammer-on / pull-off**: after a correctly strummed note, a following note on a higher or lower fret in the same run can be played by only changing frets, no strum.
- **Whammy**: a wobble input held on sustained notes; bends the pitch and adds Star Power.
- **Tilt**: lifting the guitar neck sets off Star Power; the standard pad uses a button instead (our keys: a key).
- **Menu keys**: up/down choose, a key confirms, pause.

**Notes and timing**
- **Single notes, chords and sustains**: a chord is 2 or 3 lanes at once; a sustain is a held tail whose length is the song's.
- **Hit window**: a short timing window either side of the strike line (about a tenth of a second, memory); inside it the note scores the same however close, so accuracy is not graded.
- **Missed note and extra strum**: a note passing unhit is a miss; strumming with no note (an over-strum) also breaks the streak and drops the guitar part's sound.
- **Four difficulty levels**: Easy, Medium, Hard, Expert; each song has its own chart per level with more notes and more lanes as it rises.

**Scoring**
- **Note value**: 50 points per single note or hammer-on; 100 for a two-note chord; 150 for a three-note chord; all times the multiplier.
- **Sustain value**: points for every beat held (exact rate: memory).
- **Streak multiplier**: x1 at the start; every 10 correct notes in a row it goes up one step, to a top of x4; a miss or over-strum puts it back to x1.
- **Star Power**: certain notes are marked with a star; hitting every note of a marked phrase fills part of the Star Power meter; whammying the sustains in a phrase adds more. With the meter at least half full the player may activate it: the multiplier doubles (so up to x8) and the rock meter rises more easily; the longer the meter was filled the longer it lasts, until empty. No new Star Power while it is active.
- **Star rating**: 3, 4 or 5 stars at the end of a song from the score against the song's thresholds.

**Rock meter and fail**
- **Rock meter**: a needle that starts in the middle; hits push it up, misses push it down; three colour zones (red low, yellow, green high); if it falls off the bottom the song ends in failure and the crowd boos. Exact gain and loss per note: memory.

**Progress and economy**
- **Career**: 6 tiers of 5 songs (30 songs), each with its own venue, played in sets; finishing songs earns money and unlocks them for Quick Play.
- **Tier unlock**: at the lower levels 3 or 4 songs finished in a tier open the next; at the higher levels all 5.
- **Easy limit**: on Easy only 5 tiers can be played and the bonus songs cannot be unlocked.
- **Store**: money buys the 17 bonus songs, extra guitars, finishes and characters (cosmetic only; no effect on play).
- **Quick Play**: any unlocked song, any difficulty, choose stage character, guitar and venue.
- **Face-off (two players)**: both play the same song in turn, alternating phrases, each on their own highway; the higher score wins.

**Sound**
- **Chart-locked song**: one full-length recording per song; the guitar part is on its own track that cuts out or goes sour on a miss. The song must be sample-accurate against the chart.

## 3. Themes and features

- **Tone**: a loud, cheerful rock-and-roll fantasy of starting in a basement and ending on the biggest stage.
- **Venues**: six, climbing from a tiny rehearsal basement to a giant arena.
- **Characters**: a roster of stage players, each with a look and a guitar; unlocked by money.
- **Guitars and finishes**: cosmetic, bought.
- **Songs**: 47 in all: 30 well-known cover versions in Career, 17 original recordings from small bands as bonus; a few per tier are marked as the tier's closer.
- **Modes**: Career, Quick Play, two-player face-off, with a setting for left-handed play.

## 4. Level layout and count

- **Structure**: 6 tiers x 5 songs = 30 Career songs; the 17 bonus songs are bought, not played through. Each tier has its own venue (6 venues).
- **Run length**: a song is a few minutes (memory); a set of five is 15-25 minutes; the full Career is about 3-4 hours once.
- **Progression and gates**: finish enough of a tier's songs (3-4 low, 5 high) to open the next tier; the tier's last song is the hardest chart; money from every song buys the bonus songs and cosmetics.
- **Pacing inside a song**: quiet intro, verse and chorus patterns, a solo of the densest notes, a closing run; Star Power phrases are placed at the song's strong sections.
- **Chart density per difficulty**: Easy 3 lanes and sparse, Medium 4 lanes, Hard 5 lanes, Expert same lanes as Hard with the most notes.
- **Our version**: same shape: 6 tiers x 5 original songs, 6 original venues, plus bonus originals; no copy of any real setlist or chart.

## 5. Everything with AI

Notes: the single-player game has no creatures. The AI roles are the second player (the opponent in face-off), the crowd and the on-stage band. A "bot" is how an AI plays a chart: it is given a skill rating and plays by a hit probability per note.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | The other player in two-player face-off (the AI takes this seat) | Plays the same chart on its own highway, alternating phrases with you; hits a note by its skill chance (chosen to match the difficulty: Easy about 0.9, Medium 0.85, Hard 0.8, Expert 0.75 per note, tuning numbers, not from the original); a miss breaks its streak and multiplier just like yours; it collects Star Power on star phrases and activates it as soon as half full (when it does not spoil a streak); it fails the song if its own rock meter empties; picks a stage character from the roster at random. | **Tune-rival**: a stage opponent drawn from our people actors, e.g. [`s_rocker` actor, new clothes]; its play is the bot above. |
| A2 | The crowd | Cheers louder as the rock meter climbs; in the red zone it jeers; at failure it boos and the lights drop; a clapping sway in the green zone. Pure display, driven by the meter. | **Packed pit**: rows of chibi fans [`h_mascot` actors, many tints] that jump, wave and slump by meter zone. |
| A3 | The band behind you (drummer, bassist, singer) | Stand on stage and animate in time with the song; slump and stop when you fail; no scoring role. | **House band**: three of our actors on a small stage [`s_robot`, `s_gremlin`, `s_punk`] playing fantasy instruments. |
| A4 | The player's own stage character | Plays a guitar animation; head shakes with the beat; flinches on a miss. | **Chosen performer** [any `s_` actor]. |

## 6. Goals and achievements

**Goals**: play every song without failing the meter; clear all 6 tiers on the hardest level; buy every bonus song and cosmetic; beat the rival in face-off; reach five stars on each song.
**Win and lose**: a song is won when the chart ends with the meter still on the stage; lost when the needle leaves the bottom.

Achievement kinds (our words):
1. First full song. 2. Finish a tier. 3. Finish all six tiers. 4. First five-star song. 5. Five-star on every song of a tier. 6. Streak of 50. 7. Streak of 100. 8. Reach the top multiplier. 9. Reach the doubled multiplier with Star Power. 10. Fill Star Power on every phrase of a song. 11. A song without a single miss. 12. Beat the rival in face-off. 13. Beat the rival by a big margin. 14. Finish a song on Hard. 15. Finish a song on Expert. 16. Buy the first bonus song. 17. Own all stage performers. 18. Finish a song after sinking into the red zone. 19. Hold a long sustain with whammy. 20. Do a run of hammer-ons without a strum.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The game's name, logo, and the "Rock Meter", "Star Power" labels | Our own title; we may call the mechanics Crowd Meter and Spark Power (`library/prompts.json` record, `hud.cpp`) |
| Every licensed or cover song; the 17 indie bonus songs; setlist order | Original tracks, one per slot (see below), made in our own tools; setlist is ours |
| Every chart (note placement per song) | Our own charts for our own tracks; never an existing transcription |
| The fictional venues and their names | Six original venues (basement-like rehearsal room, a fairground stand, etc.), our props `crowd`/`scoreboard`/`street_lamp` |
| Playable characters, guitars, finishes and their names | Our `s_` actors with new names; instruments are fantasy instruments, not a copy of the original plastic guitar's shape |
| The plastic controller shape and tilt | Keys: five lane keys + strum key + whammy key + spark key, `hud.cpp` CONTROLS |
| Store items and prices | Our own list, per-tier money numbers set by us |
| Menu art, fonts, jingles, crowd noises | Ours, `assets/sounds` |

**Not-allowed list for a building agent**: no real band, singer or song name; no real song's melody, lyrics or chart (even a cover or imitation of a recognisable riff); no guitar-brand names; no original menu art or tier names (tier names found in fan wikis are not copied); no original character looks.

**Original tracks needed**: 30 Career tracks (6 tiers x 5, rising difficulty, mixed tempos 80-180 bpm) + 17 bonus tracks = 47. Each needs: a full-length audio recording with the lead part on a separate stem (so it can drop out on a miss), a tempo and time map, and a hand-authored chart per difficulty (4 per song = 188 charts). The charts are text data (lane, time, length, star-phrase flags) and can be generated from the stems with a tool, then hand-trimmed. The tracks must be music we make or licence-free by the owner; no cover versions.

## 8. Match against what we already have

**Base it would run on**: the walking sim base (a calm base with a 2D draw layer and sound, no gameplay needed): a rhythm game is a new full-screen 2D game on the existing HUD drawing, not a walk, so it would be a new module. Scores are what is reusable.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Note highway | `hud.cpp` rounded panels and filled rectangles; no perspective strip | 25 | Draw lane strips and note boxes in 2D; fake the tilt by shrinking notes with distance |
| M2 Five lane keys + strum | keyboard input in `hud.cpp` (WASD, Space, Enter) | 30 | New key map; test press-time precision at 60 steps a second |
| M3 Hit window and judging | none (`mechanics.json` has no rhythm timing) | 5 | A time compare against the chart; window as tune.json data |
| M4 Chords | none | 5 | Chart row with 2-3 lanes; need all frets held |
| M5 Sustains | none | 5 | Held tail with per-beat scoring |
| M6 Whammy | none | 0 | One more key; adds Star Power while a sustain is held |
| M7 Hammer-on / pull-off | none | 0 | Chart flag; skip strum if chain is intact |
| M8 Streak multiplier | achievements count stats (`achievements.cpp`), no multiplier | 15 | Counter and a table x1-x4 |
| M9 Rock meter | `survival.cpp` health bar and `hud.cpp` bars | 35 | A third meter with a needle; lose at empty |
| M10 Star Power | none | 5 | Meter fill from phrases, doubling, tilt/spark key |
| M11 Score and stars | `hud.cpp` text label | 30 | Counters on the HUD, end-of-song screen |
| M12 Four difficulties | none (one level per record) | 10 | Chart per level, lane subset |
| M13 Career tiers and unlock | `game.cpp` `next` chain and `user://levels.json` | 40 | Tier = a chain of songs; unlock rule 3-5 of 5 |
| M14 Money and store | villager trades (`village.json`) | 15 | A shop screen, money counter, items as data |
| M15 Quick Play and menu | main menu `game.cpp _menu` | 40 | Add song and difficulty pickers |
| M16 Two-player face-off | none; the AI is in A1 | 0 | Alternate phrases; scoreboard |
| M17 Chart-locked audio, stems | `core/sfx.cpp` plays WAVs; two music loops; no playback position, no stem mute | 20 | Needs long-track streaming with a position clock and a stem fader |
| M18 Stage and crowd view | PS1 renderer, `actor.cpp` actors, props | 55 | A static stage scene with actors and fans, animated by clips |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Rival bot | `game.cpp _bot` (walking-sim bot) plays by goals; no rhythm bot | 10 | Probability player on the chart; Star Power logic |
| A2 Crowd | `actor.cpp` clips, `h_mascot` actors; no crowd system | 40 | Many instances; cheer/jeer clips per zone (idle, walk, cheer exist) |
| A3 House band | actors with idle/cheer clips; no instrument animation | 45 | Idle clip with a head bob |
| A4 Performer character | `s_` actors, head/hair/hat swaps | 85 | Pick one; cosmetics are swaps |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Six tiers x five songs | `next` level chain, no record uses it | 30 | 30 records or a tier data file |
| F2 Six venues | prop and level-piece models (`scoreboard`, `street_lamp`, `bleachers_metal`, `grandstand_piece`) | 50 | Build 6 small stage scenes from props |
| F3 Bonus songs bought with money | none | 10 | Tied to M14 |
| F4 Easy-level restriction | none | 5 | A rule in the unlock data |
| F5 Cosmetic characters and instruments | `s_` actors, `guitar` prop (a leaning electric guitar) | 80 | Roster of actors; instruments as props |
| F6 Original tracks, 47 | `assets/sounds` has 2 music loops, no charts | 0 | Make music and charts (section 7) |
| F7 Achievements | `achievements.cpp` data-only list | 70 | A new list; counters (streak, stars) need stat events |
| F8 Pause menu, controls help | `hud.cpp pause_menu` | 75 | Add pause for the song (stops the clock and audio) |

Counts: 18 mechanics + 4 AI + 8 features = 30 rows. At 80 or more: 2 of 30 (7%): A4 Performer character, F5 Cosmetic characters and instruments.

## 9. To build (everything under 80)

**Code**
1. **Rhythm engine module**: song clock locked to audio playback position, chart reader, 5-lane judge with window, chords, sustains, hammer-ons, over-strum, miss handling. Lifts M1-M7, M12, M17.
2. **Scoring and meters**: multiplier, rock meter, Star Power, star rating, end screen, with the HUD. Lifts M8-M11, F7.
3. **Audio**: streamed long track with a position clock and a mutable guitar stem; the single biggest gap (M17, F6).
4. **Rival bot** (A1), alternating-phrase face-off (M16).
5. **Career, tiers, store, money** (M13-M15, F1, F3, F4) on the `next` chain with a save.
6. **Crowd and stage animation** (A2, A3, M18, F2).

**Model / art**
- Six stage sets from existing props (F2); picture wanted: a six-venue ladder from basement to arena, as a sketch.
- Fantasy instruments, three to five (F5); picture wanted: the playable instrument held by a performer.
- **47 original tracks and 188 charts** (F6): the largest piece of work, and not code.

## 10. Not verified

- **Looked up**: Wikipedia (Guitar Hero (video game); List of songs in Guitar Hero) for release, controller, 47 songs (30 + 17), 4 difficulties, 6 tiers x 5 songs, unlock rule, Easy limits, store, Star Power >= half rule, development; ScoreHero's scoring page and Fandom/Neoseeker/Giant Bomb pages were read through a web search summary (several refused automated reads): note 50, chords 100/150, multiplier steps every 10 notes to x4, doubling to x8 with Star Power; no Star Power while active.
- **Still from memory**: hit window (about 0.1 s), sustain points per beat, exact rock-meter gain and loss per note, Star Power duration (the 8-measure figure is only a fan-wiki value), song length, tier names (not used), the rival bot hit rates (our own tuning, not original numbers).
- **Read in our project**: only `WHAT_WE_HAVE.md`; no code opened.
- **Flag for owner**: the instrument prop `guitar` exists; the original's brand is its trademark look, so ours should be a different fantasy instrument.
