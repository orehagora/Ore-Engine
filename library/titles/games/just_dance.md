# Breakdown: Just Dance (2009, single and local multiplayer, the first game only)

Facts from: Wikipedia (Just Dance video game page), web-search result summaries of the Just Dance fan wiki (the wiki itself refuses automated reads), our own `library/titles/WHAT_WE_HAVE.md`.
Anything marked "(memory)" is not checked. Later games (stars, Gold Moves, duets, medleys, downloads) are NOT in this edition.

## 1. Core idea
A song plays, a dancer silhouette on screen performs a routine, and you copy it. The game watches one Wii Remote held in the right hand and rates each move. It is a party game: no story, no fail screen in the normal mode, just a score at the end of a song. Cannot be removed: music-timed routines on screen, a rating after each move, a total score, up to four people at once.
For us: motion input becomes keys. Each move is a key (or short key pattern) pressed in a time window around the beat. Other dancers are AI that "dance" with a chosen skill. Licensed songs and choreography are never reused; we write original tracks and original routines.

## 2. Mechanics
**Camera and view**
- **Fixed stage view (fixed camera)**: the screen shows the coaches (dancers) facing you, on a flat colour backdrop, a silhouette behind each coach. The first game was the only main-series game with a silhouette behind the coach.
- **Score panel per player**: a running score and a rating word per move.

**Input and rating**
- **One remote, right hand (new mechanic)**: the original tracks just the remote. Ours: keys (below).
- **Move rating (rhythm)**: each move gets one of three results: a miss mark, "OK" (close or tried), "Great" (exact).
- **Shake moves (new mechanic)**: certain moves award bonus points by how fast you shake the remote. These were replaced by Gold Moves in the next game, so only shakes belong here. Ours: rapid key mashing for a bonus.
- **Score targets**: each song has two targets, 10,000 (standard) and 15,000 (master).

**Modes**
- **Standard (rhythm game)**: dance a whole song, alone or with others.
- **Warm Up (new mechanic)**: a practice routine, not part of the song list; it sits in the Extras menu and is danced without points.
- **Strike a Pose (new mechanic)**: dance until the cue to freeze; the stillest hold scores most, and a failed stop costs a large share of points.
- **Last One Standing (lives)**: 7 lives; a bad move costs one; five good moves in a row give one back; last dancer wins.

**Progression and saving**
- **Song list (level select)**: 33 songs on the soundtrack plus the Warm Up. Nothing to unlock (the disc has no unlockable content).
- Not in this game: star ratings, Gold Moves, downloadable songs.

## 3. Themes and features
- Bright pop-party tone, many music styles, a different colour world per song.
- Coaches are cartoon-like figures with simple painted outfits, one or more per song (coach count per song: memory, often 1 to 4).
- Local multiplayer on one screen; one remote per player.
- Warm-up and pose minigames as breaks.

## 4. Level layout and count
- A "level" is a song. 33 songs plus 1 warm up. Each song is one fixed-length routine (about 3-4 minutes, memory) in one fixed backdrop.
- No map, no world. Order is a list screen; every song is open from the start.
- Run length: one song at a time; a party session is 30 minutes to hours.
- Pacing: no gates; the player picks the order. A first session usually goes warm up, a few songs, then the two party modes.

**Units in play order** (the original's own units; sources in section 10). Each unit is one song on one flat stage backdrop (a screen, no kind of place); the rows are the modes in the order a new player meets them, since no song is locked:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Warm Up (Extras menu, stage backdrop) | 1 routine, no points | about 3 minutes (memory) | following the coach, move cues, the rating words |
| 2 | Standard songs, first picks | 1 song each, of 33 | about 3-4 minutes per song (memory) | scored moves, shake bonus moves, the 10,000 and 15,000 targets |
| 3 | Standard with 2-4 dancers | 1 song, several slots | about 3-4 minutes (memory) | per-player scores side by side; songs with more than one coach (memory) |
| 4 | Strike a Pose | 1 song with freeze cues | about 3-4 minutes (memory) | freeze on cue, hold judged, a failed stop costs points |
| 5 | Last One Standing | 1 song, 7 lives each | about 3-4 minutes (memory) | lives lost on bad moves, one back for five good in a row, elimination |

**Unit 1 for our build**: the warm up, then one standard song: one fixed stage screen, one coach, about 3-4 minutes.

## 5. Everything with AI
The original has no enemies. AI here means the other players and the on-screen coaches.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | The coach (lead dancer) shown on screen, one per player slot | Performs the routine perfectly in time; the move timeline is fixed per song; loops its poses to the beat; a silhouette backs it | **Stage mascot dancer** [`h_mascot` body, new dance clips]: chibi stage dancer. Needs dance clips (we have none). |
| A2 | Other human players in a party | Dance the routine with their own accuracy; each gets their own score and ratings | **AI dancer**: a bot that presses the right key at the right beat with a skill setting (beginner hits "OK" 50-70% of moves; average mixes OK and Great; expert hits Great 90%+); skill drifts a little over the song; miss runs of 2-3 moves are common. Uses a streamer body (`s_robot`, `s_bunny`, `s_ninja`...) so it looks different from the coach. |
| A3 | Last One Standing rivals | Lose a life (of 7) on a bad move; drop out at 0; AI skill decides who lasts | Same AI dancer; skill chosen so the player can beat or lose to it. |
| A4 | Strike a Pose rivals | Freeze on cue; judged on hold | AI dancer freezes after a reaction delay (0.2-0.6 s by skill); holds exactly. |

## 6. Goals and achievements
- **Goal**: dance each song as well as you can and beat the score targets and the other dancers.
- **Win**: finish a song with the highest score, reach 10,000 (standard) or 15,000 (master); in Last One Standing be the last with lives left.
- **Lose**: nothing in normal play; in Last One Standing lose all 7 lives.

**Unit 1 must-complete** (each one a check can tell is done):
- Finish the warm up routine to its end.
- Finish one standard song to its end.
- Get at least one "Great" rating in that song.
- Finish one song with a score of 10,000 or more.

- Achievement kinds (our own): finish a first song; finish 5 / 20 / all songs; reach each score target; best score of the day; finish a song with no miss; a run of 10 or more "Great" in a row; win a round against an AI; win Last One Standing with 4 or more lives left; hold a pose perfectly; shake bonus above a given amount; dance with 2 or more people; try all four modes; finish warm up; play a song at night; a lowest-rank finish and still smile (a joke one); finish a whole session of 5 songs; beat an expert AI.

## 7. What must be renamed or redesigned
| The original's own | Our replacement (where it lives) |
|---|---|
| Title "Just Dance", logo, menu art | Our own name and art (a new title string in a record) |
| All 33 licensed songs and their lyrics | Original short loops composed by us; none lookalike |
| All choreography, per-song routines and moves | Our routines as beat-timed key sequences we write ourselves |
| Coaches, their faces, outfits and silhouettes | Our streamer-kit dancers and new outfits |
| Backdrops per song | Our own colour stage sets |
| Rating words and score thresholds as written | Own words ("Nice", "Perfect") and our own numbers |
| Real people/brands in songs | Not used |

Not-allowed list for a building agent: no licensed song or lyric, no copy of a song's routine, no copy of a coach look, no original logo, menu art or rating art, no song titles.

## 8. Match against what we already have
Base: walking sim (smooth world, text label only). No rhythm, timing windows, audio sync, or rated input exists. Only two music loops; no positional audio. Clips: idle, walk, run, jump, cheer, nothing dance-like.

### Mechanics
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Fixed stage camera | `cam.offset` third-person follow | 55 | Fixed offset, no follow; data change plus no-move lock |
| M2 Beat clock tied to music | none; music is two loops, no position read | 10 | Song clock and beat list in code |
| M3 Move cue to key press with timing window | none (input is raw keys) | 5 | Compare key time to the beat; write a rating |
| M4 Move rating (miss / OK / Great) | none; HUD is text label | 10 | Three windows in ms; text rating on the label |
| M5 Running score and per-player scores | `achievements.cpp` counters; no score on HUD | 15 | Score counter and drawn panel per player |
| M6 Shake bonus | none | 5 | Count key presses in a short window |
| M7 Song targets (10,000 / 15,000) | achievements kind "stat reaches n" | 40 | A stat plus data in achievements |
| M8 Strike a Pose mode | none | 5 | Cue, freeze, score hold |
| M9 Last One Standing (7 lives) | player health in sandbox only | 10 | Lives counter, one back per five good moves, elimination rule |
| M10 Warm Up practice | none | 20 | A slower song |
| M11 Song list menu | main menu (NEW GAME / CONTINUE only) | 15 | List screen; no select exists |
| M12 Local multiplayer on one screen | none (one body) | 0 | Several dancers, several key sets or all-AI |
| M13 Dance clips for coaches | actor clips idle/walk/run/jump/cheer | 15 | New clip sets as data per routine |
| M14 Backdrop sets per song | fixed level `items` boxes and models | 45 | A record per song with props |
| M15 Silhouette behind coach | none | 5 | Tinted flat copy; small |
| M16 Music playback (song per level) | `sfx.cpp`, 2 loops | 20 | New tracks; sync clock |

### AI things
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Coach dancer | actor kit (`h_mascot`), cheer clip | 25 | Needs dance clips and a beat-synced pose track |
| A2 Skill-based AI dancer | walking-sim bot (no timing) | 10 | A bot that presses the timeline with set accuracy |
| A3 Last One Standing rivals | none | 5 | Same bot plus lives |
| A4 Strike a Pose rivals | none | 5 | Bot with reaction delay |

### Features and layout
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 33-song list | 67 records in `prompts.json` | 40 | One record per song; data |
| F2 One fixed stage per song | fixed level record | 60 | Records, boxes and models |
| F3 Four modes | none | 10 | Mode switch in code |
| F4 Party mood visuals | PS1 renderer, glow parts, fog | 50 | Coloured stage; no spot lights beyond omni |
| F5 Achievements | `achievements.cpp` | 55 | New list, new counters |
| F6 Auto-player plays a song | bot (no rhythm) | 5 | Bot must follow the beat list |
| F7 No unlock needed | any | 100 | Nothing |
| F8 Units 1-5 in play order (warm up, songs, party modes) | main menu, fixed level records | 15 | Song and mode pick screen; one record per song |

Counts: 16 + 4 + 8 = 28 rows. At 80 or more: 1 of 28 (4%).

## 9. To build (everything under 80)
**Code**
1. Beat clock and rated key input (lifts M2, M3, M4, M5, M6, M7, M9, M8, A2, A3, A4, F6, F3).
2. Several dancers at once on one screen, with AI bot dancers (lifts M12, A2, A3, A4).
3. Dance clip playback synced to the beat (lifts M13, A1).
4. Song list menu and mode switch (lifts M11, F1, F3).
5. Lives and pose-hold rules (M8, M9).

**Model / art**
1. Dance clips: about 12 original moves per routine, original, in the kit (lifts M13, A1).
2. Original songs, around 6 for a first set (lifts M16, F1).
3. Stage sets per song (lifts M14, F4).
picture wanted: a screen layout with four dancer slots and the rating word for each, for the HUD.

## 10. Not verified
- Looked up: Wikipedia (rating words, two targets, 33 songs, four modes, 7 lives, no unlockables, sales); web-search summary of the fan wiki (no stars and no Gold Moves in the first game, silhouette behind coaches).
- From memory: song length, coach count per song, how many songs allow more than one coach, exact timing windows, shake move counts per song, whether pictogram cues exist in this edition (likely not; memory).
- Project: read only WHAT_WE_HAVE; nothing in code opened.
- 30 Nov 2026 deepen pass: web-search summaries (Wikipedia, GameSpot, Worthplaying and other reviews) for the three side modes: Warm Up in Extras without points, Strike a Pose judged on stillness with a penalty for a failed stop, Last One Standing giving a life back for five good moves in a row. No source gave per-song difficulty. New (memory): minutes per unit in the section 4 table, the play order of a first session.
- Flag for owner: a shape-matching "mascot dance" is the genre; the silhouette-behind-coach style is a trademark of this first game, so we should not copy it in look.
