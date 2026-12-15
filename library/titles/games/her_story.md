# Breakdown: Her Story (2015, single-player; the search-and-clip system only, not the story)

Facts looked up on Wikipedia and search-result summaries (Pixel Twelve guide, Kairos review, a spoiler-free review); Giant Bomb and Fandom were not read. Anything unconfirmed is marked "(memory)".
Edition: the original 2015 release (Windows, OS X, iOS; Android in 2016). No sequel features.

## 1. Core idea

You sit at a fake old police-computer desktop with one searchable video database. There is no avatar, no goal text and no timer. You type words into a search box; the database returns the first few video clips whose spoken words match, in order of recording; you watch them, notice new words, search again, and slowly piece together what happened. The player decides what to look for and when to stop. Cannot be removed: a transcript search box, a short list of results capped so you must refine, short clips (not whole interviews), your own tags on clips, a database of many fragments out of order, and a quiet end triggered by the player's own sense of having understood.

## 2. Mechanics

**Interface and view**
- **Desktop view**: a single fixed screen like an old computer desktop with windows and icons; no 3D; mouse only (Wikipedia, review summaries).
- **Database window**: the search box and a result list; this is the main app (Wikipedia).
- **Text files on the desktop**: files that explain how the interface works (Wikipedia).
- **Database checker**: a list showing which clips you have seen; a clip's marker turns red to green once watched (Wikipedia).
- **Side minigame**: a small board game on the desktop (a Reversi-like) (Wikipedia).

**Search**
- **Keyword search**: matches words in the spoken-word transcripts of every clip (search summaries).
- **Result cap**: only the first five matching clips are shown, in chronological order (search summaries, looked up); to get past the cap you add more terms.
- **Order by recording time**: results sort by the date the clip was filmed, not by relevance (search summaries).
- **Clip list over several searches**: results from earlier searches stay in a viewed list; a clip already seen is marked (Wikipedia).
- **Search of the clip text only**: the transcript, not the speaker's tone or the picture, drives a match (memory).

**Clips**
- **Clip database size**: 271 clips (Wikipedia); sources describe them as fragments of seven interviews filmed in 1994 (search summary).
- **Short fragments**: you cannot watch an interview in full; each clip is a few seconds to a minute (Wikipedia; length numbers memory).
- **Video playback**: a clip plays in a window with sound; the player can replay or close; the timestamp is shown (memory).
- **Tags**: the player adds own tag words to a selected clip; tags become searchable terms (Wikipedia).
- **Clip order unknown**: clips are out of story order; a continuity picture comes from dates, clothing and words (review summaries).

**Progression and end**
- **No fixed route**: any word can start; some words unlock more clips because earlier clips mention them (memory).
- **Ending trigger**: once enough has been uncovered, a chat window asks whether you are finished; yes ends the game with a reveal (Wikipedia). The number of clips needed is not shown; I record it as "a threshold that is hidden" (memory on the number).
- **Chat window prompt**: a pop-up that comes at a point in time or after a number of clips seen (memory).

**Saving and UI**
- **Autosave**: the state of watched clips and tags is saved and restored when you reopen (memory).
- **Run length**: about two hours (memory; one source says 4 hours average).
- **Sound**: computer fan-hum and clip audio; no music (memory).

## 3. Themes and features

- Single room, single screen: a dated work computer; the interface is the game.
- Tone: slow, quiet, intimate; one person talking to the camera in many moods.
- Self-directed discovery: the player invents the questions.
- A short play time, designed to be finished in one or two sittings.
- Reflection on how memory and search work.

## 4. Level layout and count

- One screen, no levels, no map. One database of 271 clips (Wikipedia).
- Layout rules: a fixed desktop with a few icons (database, text files, checker, minigame) and a faint reflection of the player on the screen in the original (memory).
- Order and gates: none; the only gate is the player's hidden sense of how much is enough.
- Run length: about 2 hours (memory).
- For our version: one desktop, a database of our own 120 short clips in a made-up case, and a threshold of about 40% clips seen.

## 5. Everything with AI

There is no enemy or ally. The speaker in the clips is a recorded person, not AI. Our replacement: no AI mover is needed. The "AI" is the search engine and the chat prompt.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | The interviewee in the clips | Fixed recordings; never reacts to the player | Our own original speaker (a drawn or modelled `h_civilian`-style figure or a voice with a still frame), never the original actor or story |
| E2 | The search engine | Matches words across transcripts, returns up to 5 clips sorted by recording date (search summaries) | New: ours, same rule |
| E3 | The ending chat prompt | Appears once enough is done; asks if you are finished (Wikipedia) | New: ours, same rule |
| E4 | The interviewer's voice | Off-screen questions in the clips (memory) | A fixed voice line set |

## 6. Goals and achievements

Aim: understand what happened by searching; there is no score. Win: the player decides they know enough and answers yes to the chat prompt. Lose: nothing; leaving is allowed.

Achievement kinds (ours):
1. See your first clip.
2. See ten clips.
3. See half the clips.
4. See every clip.
5. Make a search that gives exactly five results.
6. Find a word that gives a single result.
7. Add your first tag.
8. Add ten tags.
9. Find a clip by searching a word you tagged.
10. Search an unexpected word and find something.
11. Win the side minigame once.
12. Open the text files.
13. Finish in one sitting.
14. Finish after leaving and returning.
15. Reach the final prompt.
16. Answer the final prompt and see the end.
17. Find every clip from one date.
18. Find a clip with no spoken words (if any exists).

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title "Her Story" and the desktop's name | Own title; own desktop name (new record) |
| The 271 clips, the interviewee, the story, every spoken line | Our own clip set, own speaker, own plot; none of the original's words |
| The reveal and the identity twist | Own ending |
| The interface's look (fake police system) | Own fictional system look |
| The side minigame | Own tiny board game, own name |
| Music/sounds (little exists) | Own sounds |

Not-allowed list: no original story, line, plot twist, interview, or the original actor's look; no original clip texts; no original desktop art.

## 8. Match against what we already have

**Base**: walking sim (one text label HUD, fixed record) is nearest, but this needs a mouse-driven screen like the sandbox screens (bag, trade list). There is no video playback and no text entry in the project.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Fixed desktop screen | Sandbox mouse screens | 40 | New desktop screen using the 2D layer |
| M2 Mouse-only play | Cursor play in sandbox screens | 55 | Reuse cursor stack code |
| M3 Text entry box | None | 5 | New keyboard text field |
| M4 Keyword search | None | 0 | New: index of clip text |
| M5 Result cap of 5 | None | 0 | Part of M4 |
| M6 Sort by recording time | None | 0 | Part of M4 |
| M7 Clip playback | Pictures and 2D drawing, no video | 15 | Still frames plus voice line |
| M8 Viewed marks | Achievement stat counters | 30 | Per-clip flag |
| M9 Player tags | None | 0 | Tag store searched by M4 |
| M10 Clip size 271 | Records are JSON | 60 | Data file of clips |
| M11 Text files on desktop | None; text label only | 20 | Text window |
| M12 Side minigame | None | 0 | Small board game |
| M13 Ending prompt | Message text | 30 | Chat window |
| M14 Hidden threshold | Stats and achievements | 45 | Counter |
| M15 Autosave | Sandbox save JSON | 55 | Save viewed and tags |
| M16 Sound | Ambience loops | 60 | Add hum and clip audio |
| M17 No avatar | Walking sim has body | 35 | Disable body |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Speaker in clips | People bodies | 30 | Clip frame art |
| E2 Search engine | None | 0 | New code |
| E3 Ending prompt | None | 20 | New |
| E4 Interviewer voice | Sound files | 25 | Voice lines |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 One screen, no levels | Fixed level record | 50 | Treat screen as a level |
| F2 Dated computer look | PS1 renderer | 60 | Pixel style desktop |
| F3 Run length 2 hours | None | 50 | Content |
| F4 Auto-player play | Walking-sim bot | 0 | New: a search bot |
| F5 Achievements | Record list | 70 | Data |

Counts: 17 mechanics + 4 AI + 5 features = 26 rows. At 80 or more: 0 of 26 (0%).

## 9. To build (everything under 80)

**Code**
1. Clip index with keyword search, cap of five, sort by date (M4-M6, E2).
2. Text entry box and the desktop screen (M1, M3).
3. Clip viewer: still frame plus audio with a replay button (M7).
4. Tags and viewed marks (M8, M9).
5. Ending prompt and hidden threshold (M13, M14, E3).
6. Side minigame (M12).
7. A bot that picks search words from clips seen (F4).

**Model / art**
- Desktop windows and icons in a dated pixel look.
- picture wanted: the desktop with a search box, a result list of five rows, and a clip window.

## 10. Not verified

- Looked up: Wikipedia (271 clips, desktop apps, tags, checker, ending prompt, platforms, dates); search summaries for the cap of five, the sort order and the seven 1994 interviews.
- Still from memory: clip lengths, run length, autosave, ending threshold, the interviewer, desktop reflection, sound.
- A search summary said 271 was not stated; Wikipedia's page did state it. I use 271.
- Edition: no sequel in the breakdown.
- Our project: read WHAT_WE_HAVE only; no code opened.
- Owner flag: a keyword database is the whole game; our version must carry an invented case and speaker.
