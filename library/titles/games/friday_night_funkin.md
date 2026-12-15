# Breakdown: Friday Night Funkin' (2020, single player; the current 0.7-line build with story weeks, freeplay, practice and bot play)

Facts looked up on Wikipedia, the wiki.gg wiki for the game, a documentation mirror for the game's gameplay page (search summary only), and the game's own open source files on GitHub (`util/Constants.hx`, `play/scoring/Scoring.hx`, `play/PlayState.hx`, the `play/event` and `play/notes/notekind` folders). Numbers read from the source are exact for the current main branch; older versions differ. The rest is marked "(memory)".
Our side comes from `library/titles/WHAT_WE_HAVE.md`; no project code was opened. No song, chart, character, line or week content is recorded: only kinds of building blocks.

## 1. Core idea

A song plays. Notes scroll along four lanes (left, down, up, right) toward a row of four target arrows. The player presses the matching key as each note crosses its target, with the song's rhythm as the only clock. A rival character sings its own notes in a second set of four lanes, perfectly, then the player answers; a shared health bar tugs towards whoever is doing better. Hit well and the bar moves your way; miss and it drains; reach the bottom and the song restarts. The feel is a bright, cheeky cartoon concert with short songs (about 2 minutes (memory)). What cannot be removed: notes locked to music time, four lanes, hit-quality judgement, the tug-of-war health bar, an opponent who "sings" their half, and a character on screen who visibly sings each note and reacts to misses.

## 2. Mechanics

### Camera and view
- **Stage camera**: a fixed 2D stage seen from the front with a game camera that follows whoever is singing, and a separate fixed HUD layer (the note lanes and health bar) over it. A song event moves the camera focus between the two singers (source: `FocusCameraSongEvent`).
- **Zoom bop**: the camera pushes in a little on a regular beat rate (default every 4 beats, source `DEFAULT_ZOOM_RATE` 4) and eases back; a song event can set the zoom (source: `ZoomCameraSongEvent`, `SetCameraBopSongEvent`).
- **Camera follow rate**: eased follow with a rate constant of 0.04 (source `DEFAULT_CAMERA_FOLLOW_RATE`).
- **HUD layout**: lanes placed at a fixed offset (48 px left, 24 px top, source), player lanes right, opponent lanes left; downscroll option flips the lanes to the bottom.

### Rhythm core
- **Four lanes per side**: left, down, up, right; two strumlines on screen (player and opponent), so eight lanes shown (Wikipedia, source).
- **Input**: arrow keys by default or WASD, plus touch buttons on mobile (Wikipedia, source `controlsScheme`).
- **Song clock**: a conductor holds the song position in ms from the audio; notes are placed by time, BPM can change mid song; 4 steps per beat (source `STEPS_PER_BEAT`); default chart BPM 100 (source).
- **Scroll speed**: each chart carries a speed; a song event can change it mid song, tweened (source `ScrollSpeedEvent`).
- **Hit judgement**: press time minus note time, in ms, picks a rating: killer within 12.5, sick within 45, good within 90, bad within 135, shit within 160; beyond 160 a note is missed (source). Exact-centre inside 5 ms gives the top score (source).
- **Score per note**: current formula is a smooth curve from 500 at the middle down to a floor of 9 at the window edge; a miss costs 100 (source). An older "legacy" table gave 350 / 200 / 100 / 50 and -10 for a miss (search summary of the mirror).
- **Combo**: counter appears after 10 hits in a row, shown as pop-up digits; a miss resets it; it does not add score (wiki.gg).
- **Hold notes**: a long note you keep pressed; +250 score per second held, health +6% of max per second held; letting go early costs 125 score per second left and no health in the current build (source).
- **Ghost miss (anti-spam)**: pressing a key with no note near costs 10 score and 4% of max health (source); a setting lets ghost tapping off.
- **Mine notes**: a note kind that must not be hit; hitting one costs 15% of max health (source constant; whether the shipped songs use mines is unconfirmed).
- **Note kinds (scripted)**: notes can carry a kind that changes animation, hides it from the score, or runs a script (source `notekind` folder: no-animation, non-scoreable, scripted).
- **Opponent autoplay**: the opponent strumline hits every one of its notes exactly on time, playing a sing animation per direction; the player cannot influence it (source: two strumlines, only the player's is user-controlled).
- **Song events**: a timeline of cues inside the chart: focus camera, zoom camera, play an animation, set scroll speed, set camera bop rate, set target bop speed, swap character, swap stage, swap health icon, plus scripted custom ones (source `play/event` folder).

### Health and failure
- **Health bar**: one shared bar, range 0 to 2.0 (source); start at the middle (1.0); the player side is green and the opponent side red (source colours).
- **Health per hit**: killer +2% of max, sick +1.5%, good +0.75%, bad 0, shit -1% (source). Missing a note -4% (source).
- **Health icons**: each singer has a small face icon on the bar end that bops on the beat and changes to a hurt face when its side is losing (memory; the icon swap event exists in source).
- **Death**: at 0 health the song stops, vocals and music pause, a game over screen plays the player's defeat animation, with retry or quit (source `PlayState`: death counter, `isPlayerDying`). The reset key forces this at once (source).
- **Practice mode**: health is not lost; no score saved (source flag `isPracticeMode`).
- **Bot play**: a flag runs the player's side automatically (source `isBotPlayMode`).

### Characters and stage
- **Singing animations**: each character has an idle bob and a sing pose per direction, a separate miss pose per direction, and a hold-sing loop on long notes (memory, consistent with source character classes: sparrow, atlas, packer sheets).
- **Beat bop**: idle characters and the "girlfriend" companion on the speaker bop on every second beat (memory).
- **Companion**: one character sits on a speaker or stage prop and reacts: cheer, scared when health is low (memory).
- **Stage props**: each stage has animated background pieces that react to beats or cues (lightning, passing traffic, a crowd, flickering lights): one-offs scripted per stage (memory).
- **Character swap**: a song event can swap the opponent (or player) to another character partway through a song (source `SetCharacterSongEvent`).
- **Playable characters beyond the first**: some songs and weeks let the player play another character with the same note rules (Wikipedia: "some songs can be played as different characters").
- **Vocals**: separate vocal tracks for the player and opponent; the player's vocal track is muted while notes are being missed (memory).

### Flow and progression
- **Title and menus**: a title screen that bops, a main menu, story mode and freeplay (Wikipedia).
- **Story mode**: weeks played in order, each with 3 songs (Wikipedia says 10 levels of 3 songs; the wiki.gg page lists a tutorial, 7 weeks, 1 weekend and a special collab; the totals disagree), difficulty chosen per week, a cumulative week score kept per difficulty.
- **Freeplay**: any unlocked song on any difficulty plus the two extra remix difficulties "erect" and "nightmare" (wiki.gg); per song best score and rank (source ranks below).
- **Difficulty**: 3 levels, easy / normal / hard; harder means faster notes and denser patterns (Wikipedia).
- **Ranks**: after a song, completion = (sick + good - missed) / total notes; rank perfect at 1.0, excellent at 0.90, great at 0.80, good at 0.60, else lowest; a perfect gold rank needs every note sick (source).
- **Results screen**: shows counts per rating, score, rank, a celebration pose (memory).
- **Cutscenes**: video or in-engine dialogue before or after some songs (source `VideoCutscene`, skip by holding a key).
- **Countdown**: a 4-beat spoken-or-sound countdown before notes start (memory); also replayed after pause (source `Countdown.resumeCountdown`).
- **Pause menu**: pause, resume, restart, options, quit; the song holds and resumes after a countdown.
- **Options**: downscroll, key rebinding, audio offset calibration, camera zoom on/off, subtitles, auto pause (source `Preferences`).
- **Mods**: songs, characters, stages and scripts load from data folders (Wikipedia: Polymod-based modding).
- **Saving**: best score per song per difficulty, week scores, unlocked songs (memory).

## 3. Themes and features

- Tone: loud, goofy, cartoon pop-culture comedy, short songs, a "sing-off against someone's family" premise (Wikipedia premise only, not kept).
- Stages kinds (written as kinds, not copied): a stage in front of a crowd; a spooky house with lightning; a city street with passing cars; a mall with decorations; a pixel-art digital world; a war-torn field; a rooftop at dusk (memory).
- Modes: story week, freeplay, practice, bot play, erect remix, nightmare remix.
- Art style: bright flat 2D cartoon sprites, thick outlines, big heads. Ours becomes PS1 3D low-poly singers on a stage, keeping the "chunky colourful" tone.
- Music: every song is original fast pop-funk or genre mash-up, built for a particular opponent's "voice". We never reuse a song.
- Modes we drop: the web and mobile ports, Newgrounds integration.

## 4. Level layout and count

- Layout style: a song is one level. A "week" is a set of 3 songs against the same opponent in one stage (Wikipedia).
- Counts (source and wiki): tutorial 1 song, weeks 1 to 7 of 3 songs, a weekend of a few songs with another playable character, special collab songs; each in 3 difficulties and 2 remix difficulties.
- Song length: about 1.5 to 3 minutes (memory); note counts from about 150 to over 1,000 (memory).
- Progression and gates: weeks open one after another; freeplay unlocks songs as their week is cleared; remix difficulties unlock after the normal clear (memory).
- Run length: a full story run is about 1 to 1.5 hours (memory).
- Our version: 5 stages and 15 original songs (3 per stage), plus 1 tutorial song; 3 difficulties; freeplay with the two harder remix difficulties generated by raising note density. Not a copy of any week.

### Original tracks we must create (the songs are never reused)
- Needed: 16 original tracks (1 tutorial and 15 in five themed blocks of 3) with loop-free, full-length mixes of 1.5 to 2.5 minutes.
- Per track: a backing mix, a lead "sung" part for the opponent (a synth or sampled voice, no real singer or lyrics copied), a player counter part, and a bass/drum stem each so a missed note can duck the player part.
- Kinds of music (our own genres): four-on-the-floor funk-pop; spooky minor-key swing; city jazz-hop with a walking bass; sleigh-bell-flavoured synth-pop; chiptune-flavoured 8-bit march; war-drum industrial hip-hop; slow-build orchestral stomp as the tutorial or final.
- Tempo range: 100 to 180 BPM, with at least two songs changing BPM mid song (BPM range from memory; the source default is 100).
- Charts needed per track: note times for four lanes for both sides at each of 3 difficulties; easy about 30% density of hard; includes at least 8 hold notes per song on normal and hard.
- Sound effects: 4 sing-pose sounds are not needed; the lanes need a hit tick, a miss stinger, a countdown set, a pop of combo digits, a game over jingle.
- Written as `picture wanted`: one picture of a lane layout and health bar at 276 x 191 so the HUD can be sized for the TV picture.

## 5. Everything with AI

There are no moving enemies. All "AI" is who sings, how the opponent plays its half, and what the stage does on a cue. In the source the opponent has no skill setting: its strumline is auto-played. Our player count is one; nothing else needs a bot for play, but `--sim` needs a bot that can play the player's lanes.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | The first rival (a parent-style character, 3 songs per week) | Autoplays its lanes exactly on time; sing pose per note; strongest in the first half of each phrase; idle bob between phrases; a vocal track of its own | Singing creature on a stage: `armoured_ogre` (huge round-bellied singer with a tiny head) |
| A2 | Call-and-response opponent | Sings a phrase of notes, then stays silent while the player answers the same shape on the player lanes; the camera swaps focus on each turn | `goat` (barrel-bodied goat, sings in turn) |
| A3 | Duet or unison opponent | Both sides' lanes carry notes together; the camera frames both singers | `mushroom_walker` and `slime` pair |
| A4 | Dense "burst" opponent | Streams of fast notes in one lane or all four (chart density spike) while the player lanes rest; no extra rule | `wasp_swarm` (three wasps sing in a flurry) |
| A5 | Opponent with a scroll-speed or BPM change | A cue event changes scroll speed or tempo mid song; the opponent just keeps singing on the new clock | `spider_queen` (huge bloated, scuttles faster) |
| A6 | Opponent that gets a character swap | A cue replaces the singer sprite and health icon partway through the song | `ghost` swapping to `wraith` (veil changes) |
| A7 | Health-chip opponent | In some songs (memory) the opponent's hits drain a little of the player's bar; no player action avoids it | `floating_eye` (stares and nibbles) |
| A8 | Companion on the speaker | Bops every second beat; cheers on a streak; cowers when health is low | `bird` (plump bird on a speaker stack) |
| A9 | Second playable character | Same lane rules, own sprite, own sing poses; chosen by the song, not the player | `s_robot` (boxy head, screen face) |
| A10 | Opponent that fires or dodges on cue (week with guns, memory) | Cue notes in a special kind: hit them to shoot or dodge in time, miss and the player pose shows a hit and health drops | `goblin` (hunched goblin with a sling) |
| A11 | Stage scripted hazard (lightning flash, passing traffic, flickering lights, memory) | A cue triggers a screen flash or a prop animation; harmless, only for show; some also make the companion jump | New model: a swinging lamp prop with a flash |
| A12 | Crowd / spectators | Bounce on beats; react to combos and misses | Group of `bat` on a roof wire |
| A13 | Cutscene antagonist | Plays a set animation before or after a song; no input | `knight_enemy` (dark plate knight, speaks in a text box) |
| A14 | Remix (erect or nightmare) opponent | Same singer, different chart: higher density and sometimes a different vocal take | Same model, second tinted palette |
| A15 | Final opponent of the first tier | Accelerating chart: the scroll speed rises each verse, notes get denser | `stone_golem` (hulking giant, slow stomp that picks up) |
| A16 | The player's own rival on easy (tutorial) | Plays a short, slow chart that teaches the lanes, with the companion giving written hints | `rat` |

Behaviour patterns covered: autoplay, call-and-response, duet, burst, speed change, swap, health chip, bopper, second playable, cue notes, hazard, crowd, cutscene, remix, accelerating (15 patterns). The tutorial and all bosses share the single opponent rule; no row needs path finding.

### Bot that plays the player's lanes (for the sim and for the stream)
- Reads the chart, hits each note within a chosen error: a perfect bot hits inside 5 ms; a human-like bot jitters up to +-60 ms (so it gets mostly good with some bad), misses 3% of notes at random, and never presses with no note near.
- Holds a long note for its full length. Skips a mine note.
- Difficulty is just the error spread and the miss chance.

## 6. Goals and achievements

Goal: keep the health bar above zero for the whole song, then clear every song of the week in order, then the whole run. Lose when health reaches zero (restart or quit). Practice mode removes losing. Win by the score and rank: the best outcome is a gold perfect rank (all notes sick). The two remix difficulties are the "post game".

Achievement kinds (our own words):
1. Finish the first song.
2. Finish every song of a stage in a row.
3. Finish the tutorial without a miss.
4. Hit ten notes in a row for the first combo pop-up.
5. Reach a 50-note combo.
6. Reach a 100-note combo.
7. Clear a song with no misses.
8. Clear a song with every note rated sick or better (the gold rank).
9. Clear a song on hard.
10. Clear a song on a remix difficulty.
11. Finish a song with the bar under a fifth of health.
12. Win after the bar was at the very bottom edge.
13. Hold a long note for its whole length.
14. Hit the exact-centre note (within 5 ms).
15. Complete a song with no ghost presses.
16. Play a song as the second playable character.
17. Clear a song while a scroll-speed change is in effect.
18. Beat every song in freeplay at least once.
19. Fail once and still retry to win.
20. Finish a story run in one sitting.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The player character, his girlfriend, the family opponents, the other week characters, every named person | New singer creatures in our own names (section 5 models), set in `library/prompts.json` as the game's cast |
| The song titles, charts, lyrics, vocal takes, sound-alike genre palettes | 16 original tracks (section 4) with new names, our own charts |
| The weeks and stage settings (each week's place), each stage's set pieces | Five new stage kinds from level pieces (`market_stall`, `fountain`, `street_lamp`, `tavern_front`, `watchtower`) |
| The title, logo, menu art, health icons, arrow art, rating pop-up art | New title text in the genre font, new arrow marks (8 x 8 shapes), new face icons for each of our creatures |
| The "sing against a family" premise and all story and dialogue | A new premise: a travelling band plays against rival crews at a night fair |
| The week cutscenes and videos | Short text-box scenes written by us |
| Any real brand, voice actor or licensed music | None used; all audio is made for the project |

Not-allowed list for a building agent: no original song, chart or lyric; no copy of a character, name or design; no original stage layout; no copy of the arrow or rating art; no sound lifted from the game; use none of the original's dialogue or opening cutscenes.

## 8. Match against what we already have

Base: neither base fits. The walking sim has smooth 3D ground and one text label, the block sandbox has bars but is a survival game. A rhythm game needs a new third base: a fixed stage, a song clock and lane notes. Everything below is scored against the walking sim as the closest start (it already has a fixed camera option, a menu, a pause menu and a text label), except where noted.

### Mechanics
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Stage camera and focus cue | Third-person fixed follow camera, `cam.offset` | 40 | Fixed stage view; add a focus-between-two-points event |
| M2 Beat zoom bop | None (no FOV or zoom) | 10 | Write a small zoom pulse in the camera code |
| M3 Four lanes per side, HUD | Filled rectangles and 8 x 8 marks on the 2D layer | 45 | Draw lanes and arrow marks with existing 2D drawing |
| M4 Key input for four lanes | Keyboard arrows and WASD exist, per-frame read | 55 | Add timestamped press events; no per-key rebinding |
| M5 Song clock and conductor | `music_title`, `music_walk` loops only | 15 | Need a playhead read-back from audio and BPM maps |
| M6 Scroll speed and note placement | None | 0 | New note timeline and mover |
| M7 Hit judgement windows | None | 0 | New: ms difference to rating (numbers in section 2) |
| M8 Score per note and score total | Stat tallies for achievements | 25 | Tally exists; add the curve formula |
| M9 Combo counter and pop-up | Short messages on the label | 30 | Reuse label; add digits |
| M10 Health bar tug of war | Sandbox hearts and a boss bar | 40 | Bar drawing exists in sandbox HUD; a shared two-sided bar needs new code |
| M11 Health gain/loss table | Sandbox hurt and heal, per-hit hunger rules | 30 | Different rule; numbers are data |
| M12 Hold notes | None | 0 | Part of the note timeline |
| M13 Ghost miss | None | 0 | Part of the judgement code |
| M14 Mine notes and note kinds | None | 0 | Add note kind field to chart |
| M15 Opponent autoplay strumline | None | 0 | Same code as the player strumline, flagged as auto |
| M16 Song events timeline | None | 0 | New event list in the chart |
| M17 Singing animations per direction | Clips: idle, walk, run, jump, cheer (no combat clips) | 20 | Add five sing clips and a miss clip per direction on kit actors |
| M18 Beat bop idle | Idle clip exists | 35 | Drive idle on a beat tick |
| M19 Companion reaction | Cheer clip, streamer reacts to events | 40 | Reuse cheer; add scared pose |
| M20 Stage props that react to cues | Fixed props; no cue triggers | 15 | Level pieces exist; add cue-based animation |
| M21 Character swap mid song | Head/hair/hat swaps on actors | 40 | Swap whole actor on cue |
| M22 Vocal track mute on miss | Sound ids only | 10 | Need separate track control |
| M23 Countdown | Loading screen timing | 30 | Reuse the HUD text; add 4-beat count |
| M24 Pause with resume count | Pause menu exists in both bases | 80 | Add the resume countdown and a restart button |
| M25 Game over and retry | KNOCKED OUT screen (sandbox) | 35 | New screen in the third base |
| M26 Practice mode | None | 10 | Flag turns health loss off |
| M27 Bot play | Walking-sim bot, sandbox bot | 20 | New bot (section 5) |
| M28 Story weeks in sequence | Level chain with `next` | 55 | Chain of song records; add cumulative score |
| M29 Freeplay song list | Main menu without a list | 25 | New list screen |
| M30 Rank after song | Achievements with tallies | 25 | Compute rank from the same tallies (thresholds in section 2) |
| M31 Results screen | HUD text label at LEVEL CLEAR | 35 | Extend the label to a table |
| M32 Cutscenes and dialogue boxes | None (no dialogue boxes) | 10 | Text-box scene |
| M33 Options (downscroll, offset) | Options in pause: mouse speed, volume | 35 | Add offset and flip options |
| M34 Save of scores | Level reached; sandbox save | 35 | New per-song score file |
| M35 Difficulty levels | None | 20 | Chart variants selected by menu |
| M36 Health icon swap | Pictures on the 2D layer | 40 | Draw two icons |
| M37 Remix difficulty | None | 15 | Generated charts |
| M38 Mod and chart loading | JSON records and `tune.json` | 50 | Chart data files |
| M39 Note hit feedback | Hurt flash; one puff effect | 20 | Add a hit flash on lanes |
| M40 Achievements | Per-base list in `genres.json` | 65 | New list and counters |

### AI things
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 First rival | `armoured_ogre` model, no sing clips | 20 | Model is finished; autoplay opponent plus sing clips |
| A2 Call-and-response | None | 0 | Chart structure only |
| A3 Duet | None | 0 | Chart structure |
| A4 Burst opponent | `wasp_swarm` model | 20 | Chart density |
| A5 Speed change | None | 0 | Song event |
| A6 Character swap | `ghost`, `wraith` models | 25 | Swap event |
| A7 Health chip | None | 5 | Opponent note rule |
| A8 Companion | `bird` model | 30 | Beat bop clip |
| A9 Second playable | Streamer kit bodies | 45 | Same lane code |
| A10 Cue notes (dodge or shoot) | `goblin` | 10 | Note kind and a pose |
| A11 Stage hazard | None | 5 | New prop model |
| A12 Crowd | `bat` | 30 | Group bop |
| A13 Cutscene antagonist | `knight_enemy` | 25 | Text-box scene |
| A14 Remix opponent | Retint support | 50 | Reuse model |
| A15 Accelerating final | `stone_golem` | 25 | Speed events |
| A16 Tutorial rival | `rat` | 30 | Chart only |
| A17 Bot for the player's lanes | Auto-player bots | 15 | New bot |

### Features and layout
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Stage count (5) | `market_stall`, `fountain`, `street_lamp`, `tavern_front` | 55 | Fixed small levels from level pieces |
| F2 Week of 3 songs | Level chain | 55 | Chain of 3 |
| F3 Original songs (16) | Two music loops | 0 | All new audio |
| F4 Charts per song (3 + 2) | None | 0 | Generate or hand-write |
| F5 Story mode flow | Menu, CONTINUE | 50 | New flow |
| F6 Freeplay list | None | 20 | New menu |
| F7 TV picture fit | 276 x 191 PS1 picture | 60 | Lanes sized to it |
| F8 Sound effects | 54 sounds incl. coin, hurt, game_over, level_clear | 55 | Hit tick uses pickup sounds |
| F9 Title screen with bop | Loading screen and menu | 40 | Add beat bounce |
| F10 Tone: loud cartoon | PS1 look, chunky models | 70 | Fits |

Counts: mechanics 40, AI things 17, features 10 = 67 rows. At 80 or more: 1 of 67 (about 1.5%): the pause menu (M24). The highest next are the walking-sim bot (65) and achievements (65).

## 9. To build (everything under 80)

### Code (in order of how much each unblocks)
1. Rhythm core: song clock from the audio playhead (M5), note timeline, scroll (M6), judgement (M7), score (M8), combo (M9), hold (M12), ghost miss (M13), note kinds (M14). Lifts M5-M9, M12-M14 from 0-30 to the game's centre.
2. Two strumlines and lane drawing (M3, M4, M15); the opponent strumline is the same code on autoplay (A1-A5).
3. Health bar tug of war and the death flow (M10, M11, M25, M26, M36).
4. Song event timeline: camera focus, zoom, speed, character swap, animation cue (M1, M2, M16, M21, A5, A6).
5. Singing clips and beat bop on kit actors: five sing poses, five miss poses, hold loop (M17, M18, M19, A8, A9).
6. Menus: song select, results, ranks, options (M28-M35).
7. Save of scores and unlocks (M34, M40).
8. Bot that plays the player's lanes (M27, A17).
9. Cutscene text-box (M32, A13).
10. Per-track vocal mute (M22).

### Model / art
- New singer set: 5 opponents, 1 companion, 2 playable bodies from existing models plus new sing clips (A1, A8, A9).
- Stage hazard prop: a swinging lamp that flashes (A11).
- Arrow, rating and health icon art in PS1 style at TV picture size.
- 16 original songs and their charts (F3, F4).
- picture wanted: a lane layout sketch at 276 x 191 showing both strumlines, a shared health bar and the combo digits.

## 10. Not verified

- Looked up: Wikipedia (lanes, modes, difficulty, levels, Polymod, erect and nightmare); wiki.gg for the game (story structure, health bar start, combo threshold, rating windows, hold health); the game's open source on GitHub (`Constants.hx`: health max 2.0, start half, gains, miss penalty, ghost miss, hold bonus, mine penalty, score hold and drop values, colours, hit window 160 ms; `Scoring.hx`: scoring thresholds, formula constants, rank thresholds; `PlayState.hx`: practice, bot play, death, reset, camera events; the event and note kind folders). A documentation mirror's search summary gave legacy scores.
- Still from memory: song length (about 2 minutes), BPM range 100-180, note counts, countdown of 4 beats, health icon swap thresholds, companion behaviour, stage hazards by week, vocal mute on a miss, opponent notes that chip health in some songs, story run length, the total week and song count (sources disagree: 10 levels of 3 songs vs 1 tutorial + 7 weeks + 1 weekend + 1 collab), whether shipped songs use mine notes, localisation, save contents.
- The source health comment lines say "+1.0%" for sick but the code computes 1.5%; the code value is used.
- Our side: read from WHAT_WE_HAVE only; whether kit actors can take new clips (and how many) was not checked in code. Scores for M17 to M21 depend on that.
- Trademark behaviour: the opponent as "autoplayed singer plus tug of war bar" is the genre's own trademark mechanic; flagged for the owner.
