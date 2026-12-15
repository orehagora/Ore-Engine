# Breakdown: Trivia Crack (2013, mobile head-to-head trivia, the original classic mode; the other player is an AI)

Facts looked up on Wikipedia and in web search result summaries (a fan guide, a news article, reviews, a support-centre page that refused the read) in November 2026. Anything marked "(memory)" was not found. Our project facts come from `library/titles/WHAT_WE_HAVE.md` only. Several details differ between app versions; they are noted where they matter.

## 1. Core idea

Two players take turns spinning a wheel that picks a topic, and answer one four-choice question per spin. A right answer lets you keep going; a wrong one passes the turn. Right answers also fill a small crown gauge, and a full gauge gives you a shot at winning that topic's character token. The first player to hold all six tokens wins. It is a game of general knowledge, short turns, and risk: a streak of luck can swing the game, and you can steal a token from the other player in a duel. What cannot be removed: the topic wheel, the four-choice timed question, the "keep going while right" turn, the six tokens and the crown gauge, and an opponent.

## 2. Mechanics

### Camera and view
- **Single menu-style screen (single screen)**: a vertical screen with the board, the wheel, the opponent's name and score, and the question card; no camera and no world. (memory)
- **Animated wheel (new mechanic)**: the wheel spins, slows and settles on a slot; a character stands by it. (memory)

### Wheel and turn
- **Wheel with topic slots (new mechanic)**: a wheel with six topic slots (art, science, history, entertainment, sports, geography) and a special crown slot (web search summaries; one older listing says eight slots; seven is used here).
- **Spin once per turn (turn based)**: the player spins at the start of a turn; an extra spin is possible, once per turn (web search summary; sources differ on how it is earned).
- **Keep the turn while right (extra turn)**: a correct answer gives another spin; a wrong answer or a timeout passes the turn (web search summary).
- **Crown slot (new mechanic)**: landing on it fills the gauge at once and lets you pick the topic yourself (web search summary, Wikipedia: the crown character lets you choose).
- **Turn limit (new mechanic)**: an old review said a game lasted 25 turns and skips were limited to 3 per game; that is outdated and not used here (Windows Central review via summary; "possibly changed").

### Question
- **Four-choice card (trivia questions)**: a question with four answers, one right (web search summary).
- **Answer timer (time limit)**: sources disagree, 20 seconds in some and 30 in others; we use 20 s with a note (web search summaries).
- **Question topic mix (trivia)**: each topic draws from its own pool; a question that fits two topics is placed in one. (memory)
- **No repeated question (new mechanic)**: a player does not see the same question twice in a game. (memory)
- **Feedback (new mechanic)**: a right or wrong colour flash, the right answer shown after a miss. (memory)

### Characters and crown gauge
- **Six character tokens (collectible)**: one per topic: geography, science, sports, history, entertainment, art; and the crown token's character that lets you pick (Wikipedia).
- **Crown gauge (new mechanic)**: three slots; each correct answer fills one; when full you pick a topic and answer one question to win its character (web search summary; one source says "three right in a row", the other says the gauge fills with each right answer in the turn; we use three right in a row).
- **Win a character (new mechanic)**: right answer to the crown question gives you that topic's token; a miss empties the gauge. (memory for the miss)
- **Challenge a token away (new mechanic)**: with a full gauge you may challenge the opponent for one of their tokens: both answer 6 questions and the one with more correct answers gets the token (web search summary). Both players must already own at least one token to challenge.
- **Winning (new mechanic)**: collect all six characters first; the match ends the moment one player holds all six (web search summary).

### Power-ups and money
- **Four power-ups**: bomb (removes two wrong answers), double chance (pick two answers, one right is enough), skip (replace the question), extra time (15 s more) (web search summary).
- **Coin prices (shops)**: skip 3, extra time 1, double chance 5, bomb 5 coins in one source, bomb 6 in another (web search summaries; versions differ).
- **Coins are earned or bought (economy)**: coins come from winning games and purchases; they do not refill by themselves (web search summary). In our version coins are earned from wins only, since there are no purchases.
- **Lives**: a number of games you may hold open; lives return on a timer (web search summary; count memory).

### Modes and extras
- **Classic (new mechanic)**: the 6-token race above (web search summary).
- **Other modes (new mechanic)**: Survival and Triviathon exist (web search summary; rules memory). Later titles add boards and a factory where players write questions (Wikipedia: a factory arrived in 2024 in the sequel). These are later games and are not broken down here.
- **Play with friends (bot opponents)**: a friend or a random player can be invited; the match is asynchronous, you may wait hours or days for a turn (web search summary). In our version the opponent is an AI that takes its turn at once.
- **Statistics (stats)**: per-topic correct rates and wins kept on a profile. (memory)

### Saving and UI
- **Match state saved (save load)**: games are kept between sessions (asynchronous play implies it). (web search summary)
- **Sound (new mechanic)**: a short ping for right, a buzz for wrong, a tick near the end of the timer. (memory)

## 3. Themes and features

- **Quiz-show with cartoon tokens**: bright, friendly, six colour-coded topics, fast turns.
- **Six topics**: art, science, history, entertainment, sports, geography; the crown topic is a free pick.
- **Comeback by stealing**: a challenge lets the player in the lead lose a token.
- **Casual loop**: a 10 to 20 minute match at a time, play in short visits. (memory)
- **Tone**: silly, no violence, no failure beyond losing a match.
- **Modes**: classic race to six tokens; others noted in section 2.

## 4. Level layout and count

- **No levels**: one board, one wheel, one match. A match ends when someone holds six tokens. A match is 20 to 60 turns long in practice (memory).
- **Counts**: 6 topics, 1 crown slot, 6 tokens, 4 answers per question, 3-slot gauge, 4 power-ups, 6 questions in a challenge, 20 or 30 seconds a question.
- **Progression**: matches against more opponents; no levels, no map; coins buy help.
- **Question bank**: the original has a very large bank (counts not found); ours must be written fresh: at least 100 per topic for a playable run, 600 in total (our scaling).
**Units in play order** (the original's own units; sources in section 10). The unit is one match on one screen (no kind of place); the rows are the phases a first match goes through, in order:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Opening turns (one quiz screen) | first 5-10 questions | about 3-5 minutes (memory) | spin, four-choice timed question, keep the turn while right, the gauge filling |
| 2 | First tokens | gauge full once or twice | about 5 minutes (memory) | the crown question, the free pick from the crown slot, a token won or missed |
| 3 | Power-ups and coins | as coins allow | inside the match, a few minutes (memory) | the four helps and their coin prices |
| 4 | Challenge for a token | 6 questions each | about 3-4 minutes (memory) | the duel: more right answers takes the token |
| 5 | Race to six | until one side holds six | about 5-10 minutes (memory) | the end check; a whole match is about 10-20 minutes against our instant AI (memory) |

**Unit 1 for our build**: one classic match against the easy AI rival on one quiz screen, about 10-20 minutes (memory); the opening turns come first.

- **Our scaling**: one 276 x 191 screen; questions of one short line and four answers of two or three words each, so the text fits at that size.

## 5. Everything with AI

Replacement rule: the other player is an AI; its look is a person body, and the six tokens are different objects.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | The opposing player (a friend or a random person) | Spins, answers within the timer, keeps going while right, challenges when the gauge is full, plays one game or many in a day; answers are right 50 to 80% depending on skill and topic (memory) | **Quiz rival** [`s_gamer`, `s_pupil`, `s_chef` as three faces]: a bot with a skill number per topic. |
| A2 | Bot's answer timing | Takes 3 to 18 s to answer, longer on a hard question; sometimes runs out the timer. (memory) | Delay drawn between 3 s and 16 s, longer when the right answer is not the first it considers |
| A3 | Bot's power-up use | Uses bomb or skip only on topics where its skill is low; spends coins it has. (memory) | Use when skill < 40% in that topic and coins >= price |
| A4 | Bot's challenge choice | With a full gauge it challenges for the token where it is weakest and the opponent strongest, or when behind. (memory) | Choose the token the player holds in its best topic; challenge if behind in token count or ahead by one |
| A5 | Topic character tokens (six cartoon characters) | They do nothing but mark progress; each is tied to one topic; one is gained by a right crown answer (Wikipedia) | **Six badges** [`gem`, `coin`, `star`, `key`, `heart`, `crystal` pickups, one per topic] |
| A6 | The wheel's host character | Stands by the wheel, reacts to right and wrong. (memory) | **Presenter** [`s_gent`]: a man in a top hat who nods or shrugs |

Skill levels (ours): three bots, easy 45% right, normal 62%, hard 78%, each with a topic that is 15 points weaker and one that is 15 points stronger.

## 6. Goals and achievements

- **Goal**: be first to hold all six character tokens (web search summary). Keep coins for help.
- **Win**: hold all six tokens first; the match ends at once.
- **Lose**: the opponent gets all six first. No other failure state.

**Unit 1 must-complete** (each one a check can tell is done):
- Answer one question right and keep the turn.
- Fill the three-slot gauge and answer the crown question right (one token held).
- Hold three or more tokens at once.
- Finish one classic match against the easy rival.

Achievement kinds (ours):
1. Win a first match.
2. Win 10 matches.
3. Win 50 matches.
4. Answer 10 in a row correct.
5. Answer 25 questions right in one match.
6. Win a token of each topic once.
7. Win a token by the crown slot.
8. Win a duel.
9. Lose a token to a duel and win it back.
10. Win a match without a power-up.
11. Use every power-up once.
12. Win with a token lead of three.
13. Answer in the last second.
14. Reach 100 right answers in one topic.
15. Reach 500 coins.
16. Beat the hard bot.
17. Win after trailing by 4 tokens.
18. Play five matches in a day.
19. Finish a match in 20 turns.
20. Beat each bot three times.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name "Trivia Crack" and "Crack" | Game name in the prompt (data) |
| The six cartoon characters and the crown character (their names, looks and one-per-topic pairing) | Six badges (A5) and a presenter (A6), our own names |
| The six topic names and colours as a set | Six topic names of our own, colours of our own (data) |
| Every question, answer and hint | Our own questions, written fresh (data, 600) |
| The wheel art and layout, the board style | Our own wheel (picture wanted: a plain 7-slot wheel) |
| Power-up names and icons | Our own names: "Trim two", "Two guesses", "Swap", "More time" (data) |
| Coin currency name and shop | "Tokens" or "Chips" (data) |
| Sounds and music | New short sounds (some exist) |
| Story, villain and the sequel's board | None |
| Social login and friend lists | None |

**Not-allowed list for a building agent**: no name of the original's characters; no six-topic list copied in order, name and colour together; no question taken from the original or its question bank; no icon, wheel or character art; no music or jingle; no sequel's boards, factory or modes.

## 8. Match against what we already have

Base: neither base. The project has no turn-based or cursor-only play outside the sandbox screens, no text-box or choice UI in the walking sim, and no cards or questions. A "quiz screen" would be a new 2D screen on the HUD layer, which `hud.cpp` already draws (rectangles, text, rounded panels) and which the sandbox crafting screens show can take mouse clicks.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Single menu-style screen | main menu, loading screen, 2D layer | 40 | A fixed 2D screen can be drawn; no game uses one as its whole game |
| M2 Animated wheel | 2D shapes, rounded panels | 20 | Draw a wheel with rotation; no rotating 2D shape drawing is noted |
| M3 Wheel slots and spin | none | 5 | A seeded random pick with a slowing angle |
| M4 Keep the turn while right | none | 0 | A turn state machine |
| M5 Crown slot, free pick | none | 0 | Pick a topic on a list |
| M6 Four-choice question card | sandbox trade list (click a row) | 30 | A list of 4 clickable rows exists as a pattern; question text is new |
| M7 Answer timer | none; one text label | 10 | A countdown bar |
| M8 Question topics and pools | none | 0 | Data file of 600 questions |
| M9 No repeats | none | 0 | A seen list |
| M10 Right and wrong feedback | `sounds.json` pickups, hurt flash | 40 | Colour flash and short sounds exist |
| M11 Six tokens | `achievements.cpp` counters, item icons | 30 | Show six badges on a bar |
| M12 Crown gauge | xp bar over the hotbar | 40 | A three-slot bar drawn like the xp bar |
| M13 Win a token by crown question | none | 0 | Logic on top of M4 |
| M14 Duel for a token (6 questions each) | none | 0 | A short round of 6 questions against the bot |
| M15 Win by six tokens | achievement win event | 30 | A `win` event exists; the check is new |
| M16 Four power-ups | none | 0 | Four small effects on the card |
| M17 Coin prices | trading swaps only; no money | 10 | A counter with prices in data |
| M18 Lives | none | 0 | Drop; not needed with no purchase |
| M19 Other modes | none | 0 | Out of scope |
| M20 Friends and asynchronous play | none | 0 | Out of scope; the AI plays at once |
| M21 Profile statistics | achievement stats | 30 | Per-topic counters |
| M22 Match state saved | sandbox save (one slot) | 40 | A small JSON of the match |
| M23 Sound | right/wrong style sounds (`pickup_coin`, `hurt`, `game_over`, `level_clear`) | 60 | Exists; the timer tick is new |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Quiz rival | sandbox bot is a goal loop, not a quiz opponent | 10 | New: a decision function with topic skills and timings |
| A2 Bot answer timing | none | 5 | A random delay |
| A3 Bot power-up use | none | 5 | A rule |
| A4 Bot challenge choice | none | 5 | A rule |
| A5 Six badges | pickups `gem`, `coin`, `star`, `key`, `heart` | 70 | Models done; `crystal` is a level piece, fine as an icon |
| A6 Presenter | `s_gent` person body | 60 | Body done; no reaction clips except cheer, which fits right answers |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 One board, one match | menu, no board | 10 | A new screen |
| F2 Six topics plus crown | none | 5 | Data |
| F3 Question bank of 600 | none | 0 | Write them |
| F4 Race to six tokens | achievements as goals | 30 | A match end condition |
| F5 Casual short matches | none | 40 | Fits the stream's pacing |
| F6 Bright friendly tone | PS1 style, genre font | 70 | Fine at 276 x 191 |
| F7 Achievements | `achievements.cpp` | 80 | Data list of section 6, with new counters |
| F8 Auto-player | bots know nothing of questions | 5 | Needs a question-answering bot with a skill level |
| F9 Streamer reactions | events `win`, `died`, `level_up` | 70 | Map right to cheer and wrong to rage |
| F10 Match phases 1-5 in order | none | 10 | Comes free once the turn state machine exists (row 2 of section 9) |

Counts: mechanics 23, AI 6, features 10, total 39. At 80 or more: 1 of 39 (3%): F7.

## 9. To build (everything under 80)

### Code
1. **A 2D quiz screen with wheel, card, timer and gauge** (lifts M1, M2, M3, M6, M7, M10, M12, F1): drawn on the HUD layer, clickable like the trade list.
2. **Turn state machine and match rules** (lifts M4, M5, M13, M14, M15, M16, M17, M22, F4): spin, answer, keep turn, gauge, duel, power-ups, win check, match save.
3. **Quiz rival bot** (lifts A1, A2, A3, A4, F8): skill per topic, timing, power-ups and duel choices; it also drives the player's side when the auto-player is on.
4. **Question bank and loader** (lifts M8, M9, F2, F3): a data file with the six topic pools, no repeats.
5. **Statistics and achievements counters** (lifts M21, F7).

### Model / art
- Six badges: use existing pickups; one new model for the crown gauge icon.
- Wheel and card: picture wanted: a seven-slot wheel and a rounded question card with four answer bars.
- Presenter body is finished (`s_gent`); no new bodies.
- Sounds: a timer tick and a wheel click (new).

## 10. Not verified

- Looked up: Wikipedia (characters and their topics, release dates, platforms, later titles); web search result summaries (wheel slots, crown gauge, challenge rule, power-ups and prices, timer, lives, asynchronous play, modes). The etermax support page refused the read (403).
- Numbers found: 6 topics, one crown slot, 4 answers per question, 4 power-ups, power-up prices (differ by source), a challenge of 6 questions, a gauge of three slots, 20 or 30 s per question (sources disagree).
- Still from memory: bot skill levels and timings, number of lives, turn counts, the exact crown-miss rule, sound, profile statistics, what the extra spin costs, the bank size.
- Edition: classic mode of the original; later games (a sequel in 2018, an adventure board game in 2021, the factory in 2024) were not used.
- Our project: WHAT_WE_HAVE only; no code checked. The 2D screen idea rests on its "text and 2D drawing" and "sandbox screens" rows.
- 30 Nov 2026 deepen pass: no new lookup (the rules were already looked up; match length is not published because play is asynchronous). New (memory): every minute figure in the section 4 unit table, and the 10-20 minute match against an instant AI.
- Owner decision: the six-topic pairing with six characters is the game's trademark; kept as a mechanic with new topics, badges and names. The score-based duel and the stealing rule are mechanics we keep.
