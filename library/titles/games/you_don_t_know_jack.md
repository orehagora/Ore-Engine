# Breakdown: You Don't Know Jack (1995, quiz-show party game; 1 to 3 contestants vs AI contestants, host scripted)

Facts looked up on Wikipedia (franchise page: question kinds, final round, Screw, player counts; game-show page: the 2001 TV version, used only to say what is NOT this edition) and from search-result summaries (question counts of 7 or 21, Screw timing in later games). The 1995 disc itself has few written-up numbers online, so many cash values and timings are marked (memory). Our own project facts come from `WHAT_WE_HAVE.md`.

## 1. Core idea

A comic quiz show on a screen. A host reads each question with jokes; contestants race to answer, the money value of a question falls while time runs, and a wrong answer costs money. Between plain multiple-choice questions come odd formats: a rhyming-nonsense phrase to decode, a sort-the-facts-into-two-boxes round, and a closing word-association race where scores are hidden. Contestants can "screw" a neighbour to force them to answer fast. What cannot be removed: timed falling cash value, buzz-in against rivals, the odd question kinds, the final hidden-score sprint, and a host whose jokes carry the show. Here the other contestants are AI and every question and joke is our own.

## 2. Mechanics

### Camera and view
- **Fixed full-screen question card**: no 3D, no camera; one card per question, animated text over a coloured backdrop (memory for 1995 look).
- **Contestant strip**: names and money along an edge (memory).

### Movement and input
- **Per-contestant answer keys**: one key set per human; four answer buttons (A to D style) per person (memory). Our PC has keyboard and mouse only.
- **Buzz-in**: the first contestant to press an answer key locks it in; a wrong lock gives rivals a try (memory for exact wrong-answer rule).
- **Typed answer entry**: some questions need a typed word (Wikipedia: fill-in-the-blank exists).

### Question kinds
- **Multiple choice**: four options, the common kind (Wikipedia).
- **Fill in the blank**: typed answer, matched against accepted spellings (Wikipedia; matching rule memory).
- **Gibberish question**: a nonsense phrase whose sound matches a known phrase or title; the player picks which (Wikipedia describes the idea; four-option format memory).
- **DisOrDat**: two answer boxes, a run of facts, each fact belongs to one box, the other, or both (Wikipedia; the TV game-show page confirms six facts per round for the TV adaptation, not for this edition; count in the 1995 disc memory). Seven items in some later disc (search summary), edition unknown.
- **Jack Attack**: final round; a word shows, a stream of words or phrases flies past, contestants buzz in on the ones that fit the category; scores are hidden while it runs (Wikipedia).
- **Screw**: a contestant may force another to answer, with a short time limit (later games give 5 seconds, search summary; 1995 limit memory); the screwer gains if the victim is wrong and may lose if the victim is right (Wikipedia).
- **Special rounds in later games** (Wrong Answer of the Game, Fib-style, etc.): NOT in the named edition; do not build.

### Scoring and rounds
- **Cash scoring**: correct adds the question's value, wrong subtracts it, no answer scores zero (Wikipedia); a negative total is allowed (memory).
- **Falling value**: the question's prize counts down as time passes after the question is read (memory for 1995; confirmed for the TV version only).
- **Rising values across the game**: later questions are worth more (memory, matches the TV version).
- **Game length**: a short game of 7 questions or a long game of 21 (search summary, not tied to an edition); the Jack Attack always closes it (Wikipedia).
- **Winner**: highest cash after the final round; a tie is settled by a sudden-death question (memory).
- **Question pool**: questions drawn without repeats inside one game; later games remember used ones (memory).
- **Answer reveal line**: after the lock-in the host says the answer with a joke and a one-line fact (memory).

### Host and presentation
- **Host voice**: a loud comic host who reads, mocks wrong answers and praises right ones (voice recordings in the original; in ours text lines, voice off since the streamer voice switch is off).
- **Reaction lines** keyed to events: correct, wrong, no answer, a screw, lead change, comeback (memory).
- **Stingers and music** that change per question kind (memory).
- **Between-question patter**: short bits of host talk that carry no scoring (memory).
- **Cursor menus**: title, player count, game length choice, name entry (memory).

### Saving and UI
- **Name entry** for each contestant, kept for the session.
- **Wins record**: last results kept (memory; the 1995 disc may not save).
- **Pause and quit**: leaving mid-game ends it (memory).
- **Captions**: the host's words also written on the card (memory; useful for our text-only build).

## 3. Themes and features

- **Irreverent humour** aimed at the contestants and at culture of all kinds; tone of a sarcastic radio show.
- **Mixed categories**: history, science, pop culture, sport, language, geography in one game (memory); ours uses our own invented categories.
- **Modes**: short game, long game; solo play against empty seats (memory); the franchise later added up to eight players (Wikipedia).
- **Show dressing**: lights, podiums, buzzer sound, an applause track (memory).
- **Rhythm**: fast, no downtime, jokes inside the question text.

## 4. Level layout and count

- **No levels.** One game is a run of question cards: 7 or 21 plus the Jack Attack (search summary).
- **Order rule**: plain questions first, special kinds sprinkled between, the Jack Attack last (Wikipedia for the last part; sprinkling memory).
- **Special kinds per game**: at least one Gibberish and one DisOrDat in a long game (memory).
- **Run length**: a short game about 5 minutes, a long game about 15 to 20 minutes (memory).
- **Progression and gates**: none; every game is fresh. Unlocks: none.
- **Question bank**: the original ships hundreds of questions on the disc (memory); ours is a data file of our own questions, written fresh, at least 150 for variety, tagged by kind and category.

## 5. Everything with AI

In a quiz game the AI takes the place of every other contestant and of the host. A contestant bot needs: a skill level (chance to know an answer by category), a reaction delay before it buzzes, a falling-value greed rule (buzz early or late), a wrong-answer risk, a rule for when to screw and a rule for answering a screw, and a Jack Attack match speed. The host is a script, not a free AI.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Host | Reads each question, jokes, reacts to results; fully scripted, never wrong; lines picked by event and tone. | **Show host** [`s_gent`, top hat, in a booth]: a text-line host with our own jokes, written fresh. |
| E2 | Contestant, quick and greedy | Buzzes in 1.0 to 2.5 s after the question is read (memory), knows 70% of answers, wrong often, screws early. | **Dash** [`s_skater`]. |
| E3 | Contestant, careful | Waits until 40% of the value is gone, knows 80%, rarely wrong, screws only when ahead. | **Prof** [`s_wizard`]. |
| E4 | Contestant, specialist | Knows 90% in two categories and 40% elsewhere; buzzes fast in its own categories only. | **Cook** [`s_chef`] (food and home), **Gamer** [`s_gamer`] (games and tech). |
| E5 | Contestant, gambler | Buzzes at once on everything, 50% right; often screws; high swings. | **Rocker** [`s_rocker`]. |
| E6 | Contestant, trailing and desperate | Raises risk when behind by more than one question's value; screws the leader. | **Punk** [`s_punk`]. |
| E7 | Contestant, protector | When far ahead stops buzzing on guesses, answers only when sure. | **Gent** [`s_cosy`]. |
| E8 | Contestant, typist | In typed questions answers slowly but accurately; misspells 10% (memory). | **Clerk** [`s_worker`]. |
| E9 | Screw target behaviour | A screwed bot answers within the time limit with its normal accuracy minus 10%. | Same rule applied to all bots. |
| E10 | Jack Attack bot | Taps matches at one hit every 0.8 to 2 s with 85% accuracy by skill; hidden score. | Same rule, skill by profile. |
| E11 | Gibberish and DisOrDat bot | Accuracy lower than plain questions (Gibberish 50%, DisOrDat 60%, memory); slower to answer. | Same rule by profile. |
| E12 | Empty-seat filler (solo play) | Seats filled with default contestants (memory). | Two bots picked at random from E2 to E8, seeded. |

## 6. Goals and achievements

- **Win**: finish with the most cash after the final round. **Lose**: finish behind; no game over mid-way; a negative score is possible.
- **Stats**: nothing else to chase; the fun is the show.

Achievement kinds (our words):
1. Finish a first game.
2. Win a short game.
3. Win a long game.
4. Answer five in a row correctly.
5. Answer a question in the first second.
6. Win a question with under a quarter of its value left.
7. Make a rival miss with a screw.
8. Survive a screw from a bot.
9. Answer a Gibberish question right.
10. Sort every fact right in a DisOrDat.
11. Win the final round while trailing before it.
12. Finish a game without a wrong answer.
13. Finish with negative cash and then win a later game.
14. Beat every kind of bot.
15. Win a game with three rivals present.
16. Type a long answer correctly.
17. Lead from the first question to the last.
18. Lose a lead on the last question and win it back.
19. Answer in every category.
20. Win ten games.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title, the logo, the show's own name | Our own show name and logo, set by the record's title |
| The host, his voice, catchphrases and every joke | **Show host** with new text lines in a new data file |
| Every question, answer and joke in the original bank | A fresh bank of our questions (`questions.json`, new) |
| Named question formats and their exact names (Gibberish, DisOrDat, Jack Attack, Screw) | **Sound-alike** (nonsense phrase), **Sort-two** (two boxes), **Word storm** (final), **Push** (force a rival to answer) |
| The contestant characters and art | Section 5 contestants (`library/titles` models) |
| Theme music, stings, voice clips | Our own loops from `assets/sounds` |
| Exact cash values and formula | Our own values, tuned by data |

Not-allowed list for a building agent: no original question or joke text, no host lines, no format names, no logo or colours of the original, no sound clips.

## 8. Match against what we already have

Base it would run on: **neither as built, but nearest the walking sim's one text block plus the sandbox's cursor-driven screens**. Our table says UI has text and 2D drawing, mouse-driven screens only in the sandbox, no dialogue boxes, no timers, no gamepad. Every game now is real time at 60 steps a second, which suits a countdown.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Full-screen question card | HUD text label, 2D rectangles and text | 45 | New card scene on the 2D layer |
| M2 Contestant strip | sandbox HUD bars | 30 | Name and cash row |
| M3 Per-contestant answer keys | keyboard controls fixed | 15 | Key map per seat |
| M4 Buzz-in | none | 10 | First press wins |
| M5 Typed answer entry | none (no text field) | 5 | Text entry widget |
| M6 Multiple choice | sandbox trade list (cursor list) | 35 | Four buttons |
| M7 Fill-in answer match | none | 5 | Accepted-spelling list |
| M8 Sound-alike question | none | 10 | Multiple choice with a data kind |
| M9 Sort-two round | none | 10 | Fact list and two boxes |
| M10 Word storm final | none | 5 | Flying text and a hit rule |
| M11 Push (screw) | none | 0 | Force-answer rule |
| M12 Cash scoring with negatives | counters | 30 | Cash counter |
| M13 Falling value | none (no timers) | 15 | Value timer |
| M14 Rising values | none | 20 | Table by index |
| M15 Game length choice | main menu only | 15 | Menu option |
| M16 Winner and tie-break | none | 10 | Compare and extra question |
| M17 No-repeat question pool | `library` data, seeds | 40 | Seeded shuffle |
| M18 Answer reveal line | message strings | 40 | Show a line |
| M19 Host text and reaction lines | stream reactions to events | 35 | Event to line map |
| M20 Host voice | sound ids only; voice off | 0 | Text only |
| M21 Stingers per kind | 54 sound ids | 45 | Pick sounds per kind |
| M22 Menus (players, length, names) | main menu | 25 | New menu pages |
| M23 Name entry | none | 5 | Text entry |
| M24 Wins record | `achievements.json`, `levels.json` | 40 | Save wins |
| M25 Pause and quit | pause menu | 85 | Reuse |
| M26 Captions | text label | 70 | Same text |
| M27 Timeout (no answer) | none | 10 | Timer expiry |
| M28 Player count 1 to 3 | none | 5 | Seat setup |
| M29 Question data format | JSON records | 55 | New JSON schema |
| M30 Auto-player for human seat | goal-loop bots, no quiz | 5 | Quiz bot |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Host | stream reactions text; `s_gent` model | 40 | Script and text line picker |
| E2 Dash | `s_skater` model; no quiz bot | 10 | Skill profile row |
| E3 Prof | `s_wizard` model | 10 | Profile row |
| E4 Cook, Gamer | `s_chef`, `s_gamer` | 10 | Category skill table |
| E5 Rocker | `s_rocker` | 10 | Profile row |
| E6 Punk | `s_punk` | 10 | Catch-up risk rule |
| E7 Gent | `s_cosy` | 10 | Lead-protect rule |
| E8 Clerk | `s_worker` | 10 | Typing accuracy rule |
| E9 Screw target | none | 5 | Fast-answer rule |
| E10 Word storm bot | none | 5 | Hit timer |
| E11 Sound-alike and sort-two bot | none | 5 | Accuracy table |
| E12 Seat filler | none | 15 | Seeded pick |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Question run (7 or 21 + final) | level chain, `next` | 25 | Run script |
| F2 Kind ordering rule | none | 20 | Data rule |
| F3 Question bank of at least 150 | none | 0 | Write it |
| F4 Show dressing (podium, lights) | `podium`, `scoreboard`, `neon_sign` | 75 | Place as backdrop |
| F5 Irreverent tone | none | 20 | Write host lines |
| F6 Run length 5 to 20 minutes | session | 40 | Same |
| F7 Music and sound | music_title, music_walk, secret_found, game_over | 40 | Add quiz loops |
| F8 Contestant models | people bodies list | 85 | Use as is |

Counts: 30 mechanics + 12 AI + 8 features = 50 rows. At 80 or more: 3 of 50 (6%): M25, F4, F8.

## 9. To build (everything under 80)

### Code
1. **Quiz round engine**: question card, four buttons, timers, falling value, cash, buzz-in, timeout, order rules (lifts M1, M4, M6, M12 to M18, M27, F1, F2).
2. **Contestant bot**: skill table, reaction delay, greed, risk, push rule (lifts E2 to E12, M30).
3. **Special kinds**: sound-alike, sort-two, word storm, typed answer (M5 M7 to M10 M11).
4. **Text entry and per-seat keys** (M3, M5, M23, M28).
5. **Host line picker** by event (M19, M20, E1).
6. **Menus and saving** of wins and names (M15, M22, M24).

### Model / art
- Reuse people models for contestants; a booth and podium set from `podium`, `scoreboard`, `neon_sign`.
- New content: a question bank of at least 150 original questions (F3) and a host line file.
- picture wanted: the question card with four buttons and the cash strip, at the 276 x 191 TV size.

## 10. Not verified

- Looked up: Wikipedia franchise page (four-option and fill-in questions, Gibberish idea, DisOrDat idea, Jack Attack final with hidden scores, Screw idea, up to eight players in the franchise), Wikipedia game-show page (TV adaptation numbers, used only as a contrast), a web-search summary (7 or 21 question games; Screw 5 seconds in later games).
- Still from memory: the 1995 disc's question count per mode, cash values, falling-value curve, wrong-answer rule for rivals, Screw limit and scoring in this edition, number of facts in its DisOrDat, number of players in the 1995 disc (about 3), host reactions, tie-break, the bot numbers in section 5 (those are our design, not looked up).
- Edition warning: Wrong Answer of the Game and later special rounds belong to later discs; excluded.
- Read in our project: only `WHAT_WE_HAVE.md`.
- Owner decision: the format names are the game's trademark style; mechanics kept, names changed in section 7.
