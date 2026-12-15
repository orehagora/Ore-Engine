# Breakdown: Buzz! The Music Quiz (2005, PlayStation 2 first game, 1-4 players local, single-player modes included)

Facts looked up on Wikipedia, PSX Data Center (game description page) and two review pages (HonestGamers, Worth Playing summary via search); the rest is marked "(memory)". Our-project facts come from `library/titles/WHAT_WE_HAVE.md`.
Edition: the first Buzz game (2005). Later games (Quiz TV, Mega Quiz, Pop Quiz, Big Quiz, Quiz World) have other rounds (Pie Fight, Pointbuilder at other values); none of those are counted here.

## 1. Core idea

A TV quiz show for up to four people on the same couch. Each player holds a small controller with one big red buzzer and four coloured answer buttons. A loud host asks a music question (who sang it, what is it called, what year, a fact about the artist) while a short clip plays; everyone picks one of four coloured answers against a clock. The match is a fixed run of short rounds, each with its own twist on who may answer and how points move (everyone scores, only the fastest scores, steal from a rival, pass a bomb). It ends on a winner. What cannot be removed: the four-colour answer, the clip that plays during the question, the speed pressure, and the round twists that make players pick on each other.

## 2. Mechanics

Numbers are the original's as checked in section 10; ours can differ.

| # | Mechanic | How it works |
|---|---|---|
| 1 | Buzzer pad per player | One big red button plus four coloured buttons (red, blue, green, yellow in the original colour set (memory)); the red button is "buzz in", the coloured ones are the answer slots. Four pads plug into USB. |
| 2 | One to four players | Up to 4 on one console; single-player has its own modes (Time Builder, Hot Seat). |
| 3 | Avatar choice | Each player picks one of 16 on-screen characters that look like musicians; shown at a podium with the score. |
| 4 | Question bank | About 5,000 questions across a 50-year span of pop (1950s to 2005). |
| 5 | Music clips | About 1,000 clips, played by the console's synthesiser with no vocals. |
| 6 | Era pick | Before play: older music, newer music, or both. |
| 7 | Match length | 15, 30 or 45 minutes chosen before play; the number of rounds follows the length. |
| 8 | Four-choice question | Every question shows four answers, one per button colour; kinds asked: performer, title, release year, artist trivia. |
| 9 | Answer clock | Each question has a time limit that is visible; running out counts as wrong (length of the clock: 5-10 s (memory)). |
| 10 | Host and assistant | A host named Buzz and an assistant called Rose present the show in a made-up TV studio; they react to answers and read the questions. |
| 11 | Studio set and podiums | A coloured game-show stage with a podium per player lit when it answers, a score above each. |
| 12 | Round: Point Builder | Everyone who picks the right answer before the clock ends scores; the opening round. Value per correct answer: 100 (memory). |
| 13 | Round: Snap | The four answers appear one at a time in random order; you buzz when the right one shows; a wrong buzz loses points. |
| 14 | Round: Fastest Finger | Only the order of correct answers matters: first 400, second 300, third 200, fourth 100. |
| 15 | Round: Pass the Bomb | Answer right to pass the lit bomb to someone else; whoever holds it when the fuse ends loses points (amount: not found; 500 (memory)). |
| 16 | Round: Offloader | Players take turns choosing which opponent must answer the next clip; bonus for guessing which rivals will answer correctly. |
| 17 | Round: Buzz Stop | No set question; players buzz on any answer linked to the clip when their buzzer lights; the correct presser answers or passes it on. |
| 18 | Round: Point Stealer | Whoever gains control picks who answers; a right answer steals points from a chosen rival. |
| 19 | Round: Look Before You Leap | The question and the answers are revealed slowly; buzzing early risks a wrong answer, late gives less. |
| 20 | Round order | Rounds are drawn from the eight kinds (no fixed order shown by sources; the order seems shuffled (memory)). |
| 21 | Tie-breaker | A tie at the end starts an extra sudden-death round. |
| 22 | Quickfire Quiz | Skips the round system; you choose how many questions; only the fastest buzzer may answer each; first to the target score wins. |
| 23 | Quizmaster Quiz | One player is the quizmaster and asks their own questions; the pads show who buzzed first; the quizmaster marks right or wrong with a normal controller to give points. |
| 24 | Time Builder (single player) | Fast right answers add seconds to a pool; the player chooses the number of questions. |
| 25 | Hot Seat (single player) | The saved time is spent answering questions; five right in a row banks points toward the final score. |
| 26 | Wrong-answer penalty | A wrong answer scores nothing in most rounds and loses points in Snap and Pass the Bomb. |
| 27 | Answer reveal | After the clock, the right colour is lit and each player's pick is shown beside the podium before scores move. |
| 28 | Score tally and winner | End screen ranks players, the winner gets a cheer; no saved career or unlocks beyond picking avatars (memory). |
| 29 | Music synchronisation | The clip starts with the question and stops when the question closes. |
| 30 | Pause and quit | A pause menu stops the game; quitting returns to the title (memory). |

## 3. Themes and features

- A glossy, noisy TV game show with a hyper host and a studio audience feel; tone is loud, silly and friendly.
- Pop music across five decades as the only subject; every question is a music question.
- Couch competition: shouting, teasing and stealing points are the point; the single-player modes are an extra.
- Quick matches (15 to 45 minutes) with no progression across sessions.
- Real-looking musician avatars (a licence matter; see section 7).
- Variety of rule twists so no two rounds feel alike.
- Clips are short synthesiser versions, never the recording.
- Quizmaster mode turns the game into a prop for a live host.

## 4. Level layout and count

There are no levels. A match is a list of rounds on one fixed studio stage.

- Rounds: 8 round kinds in multiplayer; a 15-minute match runs a handful of rounds (about 5 (memory)), 45 minutes about 15 (memory).
- Each round: 5-10 questions (memory), a title card, then play, then a score screen.
- Order: opening round is Point Builder (a "simple opener" per a preview); later rounds bring the stealing and bomb twists.
- Single-player: Time Builder then Hot Seat is one run of the chosen number of questions.
- Stage: one set per match, with two camera angles on the host and the podiums (memory).
- Run length: 15, 30 or 45 minutes by choice.
- Gates: none; all rounds and modes are open from the start (memory).

## 5. Everything with AI

The original has no computer opponents in a multiplayer match (people only); one review says single-player is dull and the game "requires" four players. In ours the other three seats are AI, so section 5 describes the AI a quiz seat needs. Cast and audience are also listed.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| 1 | Host "Buzz" | Reads each question aloud, runs and jumps on stage, throws catch-phrases after right and wrong answers, announces the round name and the winner; never answers. | New model: tall screen-faced robot compere (`s_robot`) with new name and phrases; lines written fresh. |
| 2 | Assistant "Rose" | Introduces scores, reacts to the leader changing, counts down the clock. | `h_mascot` as a small cheering helper, new name. |
| 3 | Avatars (16 musician look-alikes) | Idle at the podium, cheer on right, slump on wrong, lean in when buzzing. | 16 of the finished people bodies (`s_gent`, `s_rocker`, `s_punk`, `s_maid`, `s_pirate`, `s_wizard`, `s_skater`, `s_granny`, `s_chef`, `s_ninja`, `s_astro`, `s_cowboy`, `s_hero`, `s_queen`, `s_catfolk`, `s_bunny`) with fresh names. |
| 4 | Other contestant, quick type (AI seat) | Answers first within 1.5-3 s of the clip start, right 70% of the time on easy, 40% on hard. | `s_gamer` model; one skill row of data. |
| 5 | Other contestant, careful type | Waits until 70-90% of the clock, right 85% on easy, 65% on hard; never buzzes early in Look Before You Leap. | `s_farmer` model. |
| 6 | Other contestant, gambler type | Buzzes at random early in Snap and Look Before You Leap, right 50% on all; steals greedily. | `s_biker` model. |
| 7 | AI in Point Builder | Picks one colour at its answer time; right with its accuracy, otherwise a random wrong colour. | Behaviour data, no model. |
| 8 | AI in Snap | Presses when the answer appears that it believes; wrong guesses cost points, so a weak AI waits for a second sight. | Same. |
| 9 | AI in Fastest Finger | Answer time is the contest: draws a time from its speed curve (mean 2.5 s, spread 0.8 s (memory)); the slower seats lose rank. | Same. |
| 10 | AI in Pass the Bomb | When holding the bomb, answers at once if sure; with 2 s of fuse left, picks a colour at random rather than hold; passes to the leader on a right answer if the game allows a choice. | Same; the bomb is a new prop (`bomb` pickup model). |
| 11 | AI in Offloader | Chooses the opponent with the lowest recent accuracy as answerer; guesses who will answer right from past results. | Same. |
| 12 | AI in Buzz Stop | Buzzes on a lit answer after a reaction delay of 0.6-1.2 s (memory); passes if unsure. | Same. |
| 13 | AI in Point Stealer | Targets the current leader, or the closest rival behind it, with a coin flip; answers right with its accuracy. | Same. |
| 14 | AI in Look Before You Leap | Buzzes after the answer count it needs: a sure bot after 1 reveal, a careful one after 3-4. | Same. |
| 15 | AI in Quickfire | Buzzes with its speed curve; accuracy as in Fastest Finger; stops when the target is hit. | Same. |
| 16 | AI as Quizmaster guest | Not applicable (a person is the quizmaster); a bot may play as quizmaster by reading from the bank and marking answers by the stored key. | Same. |
| 17 | Crowd and studio extras | Applause on a big score swing, groans on a bomb. | Sound only; no model. |
| 18 | Tie-breaker | Not a thing with AI; the rule is covered by the AI's normal play. | None. |

Bots keep one rule: they never see the right answer in advance; accuracy is a die roll against the question's difficulty, with a delay drawn from the seat's speed curve. Three skill levels (easy, normal, sharp) shift accuracy by 15 points and the mean delay by 0.7 s (memory).

## 6. Goals and achievements

Win: finish a match with the highest score. Lose: finish behind. A tied match goes to sudden death. There is no failing a match early.

Achievement kinds (our own words):
1. Win a match against three bots.
2. Win a match by more than 1,000 points.
3. Get four right in a row.
4. Get a whole round of Point Builder right.
5. Come first in Fastest Finger three times in one match.
6. Steal points from the leader.
7. Pass the bomb on a right answer with under a second of fuse left.
8. Never hold the bomb when it goes off in one match.
9. Win a Snap round without a wrong buzz.
10. Buzz in on the first reveal in Look Before You Leap and be right.
11. Win a match on each of the three lengths.
12. Win a Quickfire game to the target score.
13. Win after being last at the half-way mark.
14. Play every round kind once.
15. Answer a year question within one year right (a bonus-style question).
16. Win a match in the older music setting and in the newer setting.
17. Win a tie-breaker.
18. Finish Time Builder with a large pool.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title "Buzz" and the host's name and look | New show name and a robot compere with fresh catch-phrases (`library/prompts.json` record text; model `s_robot`) |
| Assistant "Rose" | A new helper name and `h_mascot` model |
| The 16 musician-like avatars | Our people bodies with fresh names (`s_*`); no real musician look-alikes |
| The 5,000 questions and answer lists | Newly written questions about invented bands and songs, or generic music knowledge written fresh (data file `library/` quiz bank) |
| The 1,000 licensed clips and the real songs and artists named | Original synth loops written for the game; invented artist names |
| The studio set and its look | A different stage: new colours and podium shapes |
| The round names (Point Builder, Snap, Fastest Finger, Pass the Bomb, Offloader, Buzz Stop, Point Stealer, Look Before You Leap) | Our own names for the rules (e.g. Everyone Scores, Wait For It, Race, Hot Potato, Pass It On, Hands Up, Steal, Slow Reveal) |
| The buzzer controller design and colour layout | Keyboard keys 1-4 as the four colours and Space as the buzz; coloured on-screen tiles in our own palette |
| The catch-phrases and the voice lines | Newly written lines |
| Real brands, record labels, chart names | None kept |

Not-allowed list for a building agent: no licensed music or real artist, band or song names; no copied questions or answer sets; no host name, voice lines or round titles from the original; no copy of the studio set or avatar designs; no real person's likeness.

## 8. Match against what we already have

**Read first:** the walking sim has one centred text label and no cursor play; the block sandbox has mouse-driven screens (bag, crafting, trade) and a HUD, but neither runs a question screen. A quiz is turn-and-time play on the 2D layer, with text, rectangles and keys; WHAT_WE_HAVE section 6 says turn-based and cursor-only play scores low everywhere. The base it would run on is a new 2D screen mode inside the walking-sim shell (menu, loading, sound, bot hooks); the 3D avatars would be kit actors on a fixed stage in the walking-sim base.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Buzzer pad | Keyboard input (`hud.cpp` CONTROLS) | 40 | Keys 1-4 plus Space; no gamepad or rebinding; a new input map |
| 2 One to four players | Single player only | 10 | AI fills three seats; one human on the keyboard |
| 3 Avatar choice | Streamer presets with head/hat swaps | 40 | A pick screen of 16 existing people bodies; swap logic exists in actors |
| 4 Question bank | None | 5 | New JSON data of questions; a loader |
| 5 Music clips | `sounds.json` WAV ids, two music loops | 25 | Short synth clips as data; sound ids load fine, positional not needed |
| 6 Era pick | Menu text with NEW GAME / CONTINUE | 30 | A new menu step on the same menu code |
| 7 Match length | Menu only | 30 | Same; length becomes a question count |
| 8 Four-choice question | `hud.cpp` text and rectangles | 45 | Draw the question and four coloured tiles on the 2D layer at 276 x 191 |
| 9 Answer clock | None (no timers outside the bot) | 25 | A timer and a bar drawn with rectangles |
| 10 Host and assistant | Actors with clips, no speech bubbles | 30 | Actor on stage plus text caption line; no voice (streamer voice is off) |
| 11 Studio set | Fixed level items and boxes | 55 | Props from level pieces (`scoreboard`, `podium`, `neon_sign`) on a fixed level |
| 12 Point Builder | None | 20 | Rule as data over the question flow |
| 13 Snap | None | 20 | Timed reveal rule |
| 14 Fastest Finger | None | 20 | Rank by answer time; data table 400/300/200/100 |
| 15 Pass the Bomb | None | 15 | Fuse timer and holder state; bomb prop (`bomb`) |
| 16 Offloader | None | 15 | Turn choice and a pick of target |
| 17 Buzz Stop | None | 15 | Lit answer sequence |
| 18 Point Stealer | None | 15 | Control choice and score transfer |
| 19 Look Before You Leap | None | 15 | Progressive reveal timer |
| 20 Round order | None | 15 | A list in data |
| 21 Tie-breaker | None | 15 | One extra round when scores tie |
| 22 Quickfire | None | 20 | Mode that skips round titles |
| 23 Quizmaster | None | 5 | Needs a second human at one keyboard; probably dropped |
| 24 Time Builder | None | 15 | A time pool counter |
| 25 Hot Seat | None | 15 | Spend the pool; streak counter |
| 26 Wrong-answer penalty | None | 20 | Score rule |
| 27 Answer reveal | Short HUD messages (sandbox) | 40 | Tile highlight and pick markers |
| 28 Score tally and winner | LEVEL CLEAR text, `achievements.cpp` | 50 | End screen text; achievements list as data |
| 29 Clip sync | `sfx.cpp` | 55 | Play on question start, stop on close |
| 30 Pause and quit | `hud.cpp pause_menu` (both bases) | 90 | Reuse as is |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Host | Walking-sim actors, no talk | 30 | Actor + caption lines from data |
| 2 Assistant | Same | 30 | Same, smaller part |
| 3 Avatars (16) | Finished `s_*` bodies | 70 | 16 bodies exist; names, podium pose, cheer clip (`cheer` exists) |
| 4 Quick bot | Walking-sim bot (path only) | 15 | New quiz bot with speed and accuracy data |
| 5 Careful bot | Same | 15 | Data row |
| 6 Gambler bot | Same | 15 | Data row |
| 7 Bot in Point Builder | None | 15 | Colour pick with accuracy roll |
| 8 Bot in Snap | None | 15 | Wait rule |
| 9 Bot in Fastest Finger | None | 15 | Speed curve |
| 10 Bot in Pass the Bomb | None | 10 | Fuse-aware choice |
| 11 Bot in Offloader | None | 10 | Target pick by accuracy history |
| 12 Bot in Buzz Stop | None | 10 | Reaction delay |
| 13 Bot in Point Stealer | None | 10 | Leader-target rule |
| 14 Bot in Look Before You Leap | None | 10 | Reveal count threshold |
| 15 Bot in Quickfire | None | 15 | Same speed curve |
| 16 Bot as quizmaster | None | 5 | Probably dropped |
| 17 Crowd extras | `sfx.cpp` applause not present (no crowd id) | 20 | New sound ids (`cheer` clip exists for actors; sound `level_clear`) |
| 18 Tie-breaker bot | None | 15 | Same bot rules |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Rounds as the structure | `next` level chain | 20 | A round list instead of levels |
| 2 Fixed studio stage | Fixed level of `items` | 65 | One authored level with a start and cameras |
| 3 Camera on host and podiums | Fixed follow camera | 30 | A fixed shot; no cuts between angles |
| 4 Match lengths 15/30/45 | None | 20 | Question counts |
| 5 Single-player modes | Menu | 15 | New screens |
| 6 Saves | `user://levels.json` | 40 | Only best scores needed |
| 7 Menu and loading | `_menu`, `_loading_screen` | 90 | Reuse |
| 8 Achievements | `achievements.cpp` | 70 | New list (data) plus quiz counters in code |
| 9 Auto-player | Walking-sim bot | 10 | The bot is a quiz seat; the stream's auto-player needs a quiz plan |
| 10 TV picture legibility | 276 x 191 PS1 picture | 60 | Large text and 4 big tiles |
| 11 Silent testing | Dummy audio driver | 90 | As is |
| 12 Question difficulty and era filters | None | 10 | Data tags on each question |

Counts: mechanics 30 rows (1 at 80+); AI things 18 rows (0 at 80+); features 12 rows (2 at 80+, 2 more at 60-70). Total 60 rows, 4 at 80 or more (7%). With the partly adapted rows (3, 5, 11) at 55-70, 7 more are over 55.

## 9. To build (everything under 80)

Code (ordered by what it unblocks):
1. Quiz screen mode on the walking-sim shell: question text, four coloured tiles, a clock bar, podium scores, answer reveal (lifts mechanics 8, 9, 11, 27, 28; features 1, 3, 10).
2. Round engine with all eight rules as data plus the tie-breaker and Quickfire (lifts mechanics 12-22, 26; features 4, 5).
3. Quiz bot: speed curves, accuracy, three skill levels and per-round rules (lifts AI rows 4-18).
4. Question bank format and loader with tags for era and difficulty (lifts mechanics 4, 6; features 12).
5. Input map for keys 1-4 and Space, and a seat model for one human (lifts mechanics 1, 2).
6. Time Builder and Hot Seat modes (lifts mechanics 24, 25).
7. Caption lines for the host (lifts mechanics 10; AI 1, 2).

Model / art:
1. Compere robot and helper placed on a stage, with a cheer pose (AI 1, 2).
2. Studio level from existing pieces plus a podium row (feature 2, mechanics 11).
3. Bomb prop with a fuse (mechanics 15).
4. Quiz tiles and crowd icon (mechanics 8).

Sound:
1. 1,000 clips are too many to make; ship 40 original synth loops tagged by era (mechanics 5).
2. Applause, buzz, bomb tick, sad trombone: new sound ids (AI 17).

picture wanted: a quiz screen at 276 x 191 with four coloured answer tiles, to check text fits.

## 10. Not verified

Looked up (site names): Wikipedia (players, 16 avatars, about 5,000 questions, 1,000 clips, era choice, 15/30/45 minutes, host and assistant, eight rounds, Quickfire, Quizmaster, tie-break); PSX Data Center game page (Time Builder, Hot Seat, Fastest Finger 400/300/200/100, round descriptions, 1950s to 2005); HonestGamers review (host style, single-player dullness, pass-the-bomb text); Worth Playing preview via search summary.
Still from memory: Point Builder per-answer value, bomb penalty, the clock length, the number of rounds per length, questions per round, round order, button colours, the later save/unlock note, bot delay and accuracy numbers (our own design numbers, not facts about the original).
Contradiction: one review says a bomb holder is "eliminated"; Wikipedia and PSX say points are lost; we use points lost.
Not checked in our code: whether the walking-sim shell can draw four coloured tiles each frame (assumed from `hud.cpp` rectangles).
Owner decision flagged: the round twists are the game's trademark behaviour; the rules are kept, names and look changed.
