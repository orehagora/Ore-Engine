# Breakdown: Puyo Puyo (1991 MSX2, the first game; the opponent is AI)

Facts came from Wikipedia (the 1991 game page), the Puyo Nexus wiki (1991 and 1992 game pages, rule page), and web search summaries (Hardcore Gaming 101, a Giant Bomb summary, fan wikis). Direct reads of Hardcore Gaming 101 failed. Numbers marked "(memory)" could not be found. Our side comes from `library/titles/WHAT_WE_HAVE.md` only.

Edition: the 1991 MSX2 / disk-system game. Chain-offsetting (added in the second game), the arcade 1992 scenario mode, and every later sequel's features are NOT included.

## 1. Core idea

A falling-pair puzzle game. Coloured blobs fall in pairs into a narrow well; you move and turn the pair, and when four or more of one colour touch, they pop, blobs above fall, and further pops chain. Against an opponent, each chain sends grey junk blobs onto the other player's well; the one whose well fills loses. Cannot be removed: the falling pair that you rotate, the pop-on-four-connected rule, gravity-driven chains, junk sent by chains, and a rival whose well you are racing.

## 2. Mechanics

### Camera and view
- **Fixed front view**: one 2D well per player, side by side in two-player play (memory); a next-pair preview beside the well (memory).

### Pieces and movement
- **Falling pair**: two blobs fall together; you move them left and right, turn them, and push them down faster (memory for exact controls; the arcade game has one rotate button, clockwise: Puyo Nexus 1992 page).
- **Colours**: the Puyo Nexus rule page says the 1991 game uses six colours; a search summary of another source says single-player starts with four and adds more as you progress. These disagree; both kept (see section 10).
- **Well size**: 6 columns by 12 rows (memory).
- **Pop rule**: four or more same-colour blobs connected up, down, left or right (not diagonal) pop together (Puyo Nexus; search summary).
- **Gravity**: after a pop, blobs above fall as a group, one cell at a time (memory).
- **Chain**: a fall that makes a new group of four pop is the next step of a chain (Puyo Nexus).

### Junk (nuisance) blobs
- **Junk blobs**: grey blobs that cannot be cleared by connecting, even four together; they clear only when a same-colour group popping next to them touches them (search summary of Puyo Nexus).
- **Sending**: a chain sends junk; the amount grows with each chain step (search summary). Exact amount per step: (memory).
- **Cap**: at most 30 junk blobs from one chain in this version (Puyo Nexus), which is 5 rows of 6.
- **Waiting junk**: sent junk waits above the other well and drops only after the sender's chain ends (search summary).
- **Overflow**: if a column lacks room for its share, the extra goes to another column (Puyo Nexus).
- **No offsetting**: your own chain cannot cancel the junk waiting for you; the best play is to build a long chain (5 or 6) and wait (Puyo Nexus). Offsetting came in the second game.
- **Lose**: the well fills to the top (memory for which cell: the third column's top is the death cell in later series games; whether the same here is memory).

### Modes (Wikipedia, Puyo Nexus)
- **Single mode (story)**: 12 opponents in a fixed order, then the final dark opponent; one of 3 courses (Wikipedia). Start point set by difficulty (search summary: harder setting starts at the 4th opponent).
- **Double mode**: two humans out-chain each other.
- **Endless mode**: match as long as you can for a high score; a giant helper blob appears now and then (Puyo Nexus); ends when the screen fills.
- **Mission mode**: 52 preset boards with a goal such as a 3-chain or clearing 8 at once, with a limited piece count (Wikipedia, Puyo Nexus).
- **Difficulty**: pairs fall faster as a battle goes on (memory); more colours as you progress (search summary).
- **Score**: points per pop and chain bonus (memory).
- **Saving**: none; high score only (memory).

## 3. Themes and features

- Tone: cute, comic, magical school-and-dungeon cast with a one-line talk before a battle (Wikipedia: the cast comes from an earlier dungeon role-playing game).
- Presentation: bright colour blobs with faces that squash when they pop (memory).
- Modes: story, two-player, endless, mission.
- Opponent picture beside the well reacts to chains (memory).

## 4. Level layout and count

- Layout style: one fixed well; no levels in the map sense. Progress is a ladder of opponents.
- Counts: 12 opponents then 1 final opponent in single mode, 3 courses (Wikipedia), 52 missions (Wikipedia), 6 columns by 12 rows (memory), 4 to 6 colours, 1 well per side.
- Pacing: the ladder starts with easy and slow rivals and ends with fast, long-chain rivals (memory).
- Progression gate: beating each opponent; losing returns to a continue prompt (memory).
- Run length: a story run is about 20 to 30 minutes (memory); each battle 1 to 3 minutes (memory).
- Never copied: the exact order of the opponents, the courses.

## 5. Everything with AI

In single and mission play the opponent is AI. It plays on its own well and sends junk; it never attacks any other way.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| P1 | Beginner-tier opponents (first 3-4 of the ladder) | Place pairs with no plan; build 2 to 3 chains at most; slow drop speed (memory) | **Ladder opponents 1-4**: [`slime`], [`spore_puff`], [`rat`], [`bird`] |
| P2 | Middle-tier opponents (next 4-5) | Group same colours, build 3 to 4 chains, mid speed (memory) | **Ladder opponents 5-8**: [`goblin`], [`crab`], [`imp`], [`jellyfish`] |
| P3 | Hard-tier opponents (next 3-4) | Build and hold a long chain (5+) and release it; faster drop (memory) | **Ladder opponents 9-12**: [`stone_golem`], [`wraith`], [`gargoyle`], [`mushroom_walker`] |
| P4 | The final opponent | Fastest drops, keeps a big chain ready, answers your junk with a long chain (memory) | **Final opponent** [`dragon_red`] |
| P5 | The one opponent who is not sent by the final one (an optional rival) | Same rules as P3 at a different position in the ladder (Wikipedia: one opponent differs only in story) | **Odd rival** [`ghost`] |
| P6 | Helper giant blob in Endless | Appears now and then; when it lands it clears blobs under it (Puyo Nexus) | **Helper drop**: new model "big glass bead" |
| P7 | Mission boards | Fixed layouts with a goal; no opponent | Data boards |
| P8 | Opponent portrait and talk | Cosmetic reaction to chains and losses (memory) | **Portrait** from the same creature |

AI play rules (a bot must follow): scan the well each piece; place the pair to extend a same-colour group; keep a stack of one colour ready; when a chain of its target length (class-set 2-6) is possible, fire it; drop speed set by tier; a weak tier sometimes drops a pair with no plan (memory); never offsets, so it times releases to land junk after your chain ends.
Pattern groups: no-plan placer (P1), group builder (P2), chain saver (P3, P4), scripted board (P7).
Count: 8 rows (13 opponents counted in P1-P5; rows are grouped by behaviour).

## 6. Goals and achievements

Goal: single mode, beat every opponent in order; mission, clear all 52 boards; endless, score high. Lose: your well fills, or you are out of pieces in a mission.

Achievement kinds (our words):
1. Pop your first group.
2. Make a 2-chain.
3. Make a 5-chain.
4. Make a 7-chain or longer.
5. Win a first battle.
6. Win 5 battles in a row.
7. Win every battle in a story run.
8. Win a battle without receiving junk.
9. Send the maximum junk in one chain.
10. Win with the well nearly full.
11. Clear a mission board.
12. Clear 10 mission boards.
13. Clear every mission board.
14. Reach a score target in endless.
15. Clear junk with a single pop touching 6 of it.
16. Win a battle in under a minute.
17. Win on the hardest setting.
18. Win a two-player round.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title "Puyo Puyo" and the blob name | New title e.g. "Beadfall"; blobs become "beads" (record) |
| The blob shapes and faces (cute round blobs with eyes) | New glossy beads or gems with no faces (art) |
| The heroine, the dark prince, the rival, all 12 opponents and their names, looks, lines | New cast from section 5, new names and lines (record) |
| The cast taken from a dungeon role-playing game | None |
| The story, courses, and talk text | New original short talk lines |
| The 52 missions' exact boards | New boards from the kinds "make an N-chain" and "clear N at once" |
| Music and sound | Our own songs and sound ids |
| Junk blob look | Our grey stone beads |

Not-allowed list for a building agent:
- the title, the blob look and name, the cast, their order, lines and story;
- the 52 original boards, courses, and the exact opponent order;
- the songs and sound effects.

## 8. Match against what we already have

Base: neither. The walking sim and block sandbox are real-time 3D; this is a 2D falling-piece puzzle. "Card, board, strategy, puzzle and point-and-click games score low everywhere" (WHAT_WE_HAVE section 6).

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Fixed 2D well view | 2D drawing layer over the picture | 30 | Draw a grid with filled rectangles |
| M2 Falling pair with move and rotate | none | 5 | New piece controller |
| M3 Pop four connected | none | 0 | Flood fill check |
| M4 Gravity after a pop | falling sand and gravel (sandbox) | 15 | Same idea, grid in 2D |
| M5 Chains | none | 0 | Loop of pop and fall |
| M6 Junk blobs and sending | none | 0 | Queue and drop rules |
| M7 Junk cap and overflow | none | 0 | Rule code |
| M8 No offsetting | none | 0 | Rule choice |
| M9 Lose by full well | game over sound only | 10 | Fill test |
| M10 Single mode ladder | level chain | 25 | Opponent table |
| M11 Double mode | none | 0 | Needs two controllers |
| M12 Endless with helper | none | 0 | Rule plus bead |
| M13 Mission boards | none | 0 | Data list |
| M14 Difficulty and speed rise | none | 5 | Speed table |
| M15 Colour count rising | none | 0 | Rule |
| M16 Score | text label | 10 | Counter |
| M17 Next-pair preview | none | 0 | 2D draw |
| M18 Pause | pause menu | 80 | Works |
| M19 Save or high score | achievements store | 30 | Score file |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| P1 Ladder opponents 1-4 | `slime`, `spore_puff`, `rat`, `bird` models | 30 | Portrait use; puzzle AI new |
| P2 Ladder opponents 5-8 | `goblin`, `crab`, `imp`, `jellyfish` | 30 | Portrait use; AI new |
| P3 Ladder opponents 9-12 | `stone_golem`, `wraith`, `gargoyle`, `mushroom_walker` | 30 | Portrait use; AI new |
| P4 Final opponent | `dragon_red` | 35 | Portrait use; AI new |
| P5 Odd rival | `ghost` | 30 | Portrait use |
| P6 Helper bead | `crystal`, `gem` props | 40 | Reuse a gem |
| P7 Mission boards | none | 0 | Data boards |
| P8 Portrait reaction | stream avatar reactions to events | 20 | Reaction frames |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Well and bead drawings | filled rectangles, rounded panels, mark shapes | 55 | Draw beads |
| F2 12-opponent ladder in 3 courses | level chain | 25 | Table of opponents |
| F3 52 missions | none | 0 | Data list |
| F4 TV picture fit | 276 x 191 | 85 | Fits (6 x 12 well is small) |
| F5 Sound (pop, drop, chain) | coin, pickup, hit, explosion, ui | 55 | New chain rising pops |
| F6 Main menu with modes | main menu NEW GAME and CONTINUE | 30 | Mode list |
| F7 Achievements | data lists | 50 | New counters |
| F8 Auto-player | A* walking bot | 0 | Puzzle bot |
| F9 Cursor-only or keyboard play | none outside sandbox screens | 10 | Needs key controls (left, right, rotate) |
| F10 Opponent talk text | text label | 20 | Text boxes |

Counts: mechanics 19 + AI 8 + features 10 = 37 rows. At 80 or more: 2 of 37 (5%): M18 pause, F4 picture fit.

## 9. To build (everything under 80)

### Code
1. New puzzle base: grid, falling pair, move and rotate, flood-fill pop, gravity, chain loop, lose test: M1-M5, M9, M17, F1.
2. Junk rules: send, queue, drop, cap 30, overflow, no offset: M6-M8.
3. Puzzle AI with tiers and chain saver: P1-P5.
4. Mode shells: single ladder, endless with helper, mission boards, double mode (needs a second controller): M10-M13, M15, F2, F3.
5. Speed and difficulty tables, score: M14, M16, M19.
6. Puzzle bot and achievement counters: F7, F8.
7. Menu and talk text: F6, F10, F9.

### Model / art
- New bead art (six colours, junk, helper), well frame, 13 opponent portraits (reusing the section 5 creature models as pictures).
- Chain, pop and junk sounds, two original songs.
- picture wanted: the two-well battle screen at 276 x 191 with the opponent portrait and score.

## 10. Not verified

- Looked up: Wikipedia (1991 release Oct 25 1991 on MSX2 and disk system; single, double, endless, mission modes; 12 opponents then the final one; 3 courses; 52 missions; offsetting added in the second game); Puyo Nexus (1991, 1992 and rule pages: six colours stated on one page, 30 junk cap, overflow rule, no offsetting, giant helper in Endless, mission goal examples, four-connected pop concept); search summaries (junk cannot be cleared by connecting four; clears by adjacent colour pop; junk waits until the chain finishes; four starting colours then rising; harder setting starts at the 4th opponent). Hardcore Gaming 101 and fan wikis refused or not read in full.
- Conflict: six colours (Puyo Nexus rule page) vs four rising (search summary). Not settled.
- Still from memory (marked): well size 6 by 12, drop controls, junk amount per chain step, game-over cell, drop speed, score, opponent order and AI skill per tier, run length, portraits, missions' details beyond two examples, 52 total says Wikipedia but the page flags it uncited.
- Opponent names were deliberately not kept; the tiering by position (easy, mid, hard, final) is a guess marked (memory).
- Flag for the owner: the falling-bead puzzle format is the trademark; kept as mechanics with a new look.
- Scores from WHAT_WE_HAVE only; no puzzle base exists.
