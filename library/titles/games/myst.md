# Breakdown: Myst (1993 Mac, 1994 Windows; single player, point-and-click puzzle adventure)

Facts came from the Wikipedia article on the game (gameplay, plot structure and development parts); the rest of the page was not read.
Numbers marked "(memory)" could not be found. Our side comes from `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

You arrive alone on an island with no instructions, no inventory, no enemies and no death. You click your way through a set of still, pre-rendered views, read books, pull levers, watch machines run and work out how they connect. Solving a machine reveals a book that sends you to another small world; each small world holds pieces needed back on the island. Cannot be removed: slow solo exploration, a few interlinked mechanical puzzles that explain themselves through clues in the places, and a mostly silent story told by found writing and short films. Take away the puzzles or the quiet and it is another game.

## 2. Mechanics

### View and movement
- **Click to move**: you click a place on screen; the view crossfades into the next pre-rendered frame (Wikipedia).
- **Frame count**: about 2,500 frames, one per explorable view (Wikipedia).
- **Look turn**: turning in place also changes frame (memory).
- **Zip**: a lightning-bolt cursor lets you jump across places already seen; it can make you miss clues (Wikipedia).

### Interaction
- **Click or drag objects**: switches, levers, dials, handles; some are dragged (Wikipedia).
- **Pick up and read**: some items, such as pages and books, can be picked up and read (Wikipedia).
- **One page at a time**: you carry one journal page; a dropped page returns to where it came from (Wikipedia).
- **Cursor changes**: the hand cursor shows what can be used (memory).
- **Linking books**: a book with a moving picture; touching the picture moves you to that place (Wikipedia, plot structure).
- **Trap books**: two books in the library each hold a person who asks for pages (Wikipedia).
- **Page collection**: five pages per book; after four, the trapped person tells where the fifth is (Wikipedia).
- **Machines**: electrical, mechanical and water systems whose parts must be set in the right order; clues are found in other places (Wikipedia: puzzles are interrelated and logical).
- **Codes and numbers**: some puzzles use a number or tune read in one place and used in another (memory).
- **Short films**: recorded scenes play when you operate things (66 minutes of animation in total, Wikipedia).
- **No time limit, no death, no combat**: nothing can fail permanently (Wikipedia).

### Saving and UI
- **Save**: added late because most players would need months (Wikipedia).
- **UI**: a plain view with a cursor and a thin menu bar (memory).

## 3. Themes and features

- Places: one main island plus four self-contained worlds called ages (Wikipedia): a stone-and-observatory one, a shipwreck and lighthouse one, a machine one and a tree-village one (memory for their flavours).
- Tone: quiet, lonely, curious; mostly nonverbal.
- Audio: sound effects from unusual sources; about 40 minutes of synthesised music (Wikipedia).
- Endings: several, depending on whom you help (Wikipedia); the count is not given. A third book leads to a different character.
- Remakes: real-time 3D versions exist (Wikipedia); this breakdown covers the original.

## 4. Level layout and count

- One hub island with a library, a tower, a clock-like machine and buildings (style only), plus four linked ages. Total five areas.
- Each age is a self-contained walking tour of 40-70% of the frames of its own (memory) with one main machine and hidden clues.
- Pacing: the hub teaches the style; each age must be explored and its main puzzle solved before the hub's final puzzle can be finished (Wikipedia).
- Order: free (you can go to any age once its book is found); a book and its pages gate what you do next.
- Run length: many hours to days (memory); with a walkthrough about 2 hours.
- Gates: books hidden behind mechanisms; page placement.

## 5. Everything with AI

No enemies, animals or merchants. The only characters are:

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Two trapped brothers (shown in book films) | They appear as short recorded scenes inside two trap books; they ask for pages and react depending on which pages are placed (Wikipedia). No movement AI. | Two trapped wardens shown as short 2D scenes [`ghost`, tinted two ways], appearing in books. |
| A2 | The father figure (third book) | Appears in a recorded scene; ending depends on your actions (Wikipedia). | **Old cartographer** [`h_explorer`]: scene only. |
| A3 | Ending variants | Selected by the book you finish with (Wikipedia). | Ending flag per book. |

Count: 3 AI things; none path-find or fight.

## 6. Goals and achievements

Goal: collect the pages for the books, work out the island's final puzzle, and choose how to end. Lose: never.

Achievement kinds:
1. Solve the first machine.
2. Find the first linking book.
3. Visit each age once.
4. Carry a page across an age.
5. Place a first page.
6. Place all five pages in one book.
7. Open the hidden room in the hub.
8. Find a number or tune from a clue and use it.
9. Finish the hub's last puzzle.
10. See the first ending.
11. See all endings.
12. Solve an age without using the zip.
13. Visit every frame area marked as secret.
14. Read every book.
15. Finish in one sitting (short play time).
16. Use the zip once.
17. Open every door.
18. Power every machine at once.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title "Myst" and the ages' names | New name such as "Isle of Pages" (record) |
| The island layout, library, tower, ship, clock machine | Our own island with our own machines (record `items`) |
| Each age's specific puzzle chain and codes | Original puzzles of the same kinds (levers, power order, tune, rotating structure) |
| The brothers, the father, the story and dialogue | Original wardens and a new short story |
| Book and page system as named (red and blue pages) | "Charts and tokens" of our own |
| Music, sounds, short films | New music and sounds |
| Cursor and screen style | Our own |

Not-allowed list for a building agent:
- the island, the four ages, every specific machine and its solution;
- names, story, endings, dialogue, the book plot;
- the exact page count per book (five) if it matches the book mechanic one to one; change the number;
- music and films.

## 8. Match against what we already have

Base: walking sim (fixed level of record `items`, pick up, open lids and levers, goals), but the original is a click-between-stills game with no free walking. A free-walking take is nearer to the walking sim; a stills take is not supported (WHAT_WE_HAVE 0, 6).

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Click to move between views | none; WASD only; no click-to-go | 5 | Free walk instead, or node-click screen |
| M2 Pre-rendered still frames | none | 0 | 3D walk replaces |
| M3 Zip | none | 0 | Teleport to a seen place |
| M4 Click or drag objects | `lever`, `door` (open lids/levers) | 50 | Use buttons; dials new |
| M5 Pick up and read items | pickups, no text pages | 40 | Pickup plus a text label |
| M6 One-item carry rule | no inventory (a pickup is held?) | 30 | One slot |
| M7 Linking books | `next` chain, no teleport between areas | 25 | Teleport item |
| M8 Collect pages in five | pickups, counters | 40 | Counter for goal |
| M9 Machine order puzzles | levers, no logic | 20 | Puzzle states in records |
| M10 Codes and clues | none | 5 | Text clues |
| M11 Recorded scenes | none | 0 | Slide scenes |
| M12 No death or time limit | walking sim has none | 100 | As is |
| M13 Save | `levels.json` only (progress, no pickups) | 30 | Save puzzle state |
| M14 Cursor changes | none | 0 | Crosshair label |
| M15 Pause | pause menu | 80 | As is |
| M16 Audio ambience | ambience garden/room/dungeon | 60 | Reuse; new music |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Trapped wardens | `ghost` model | 15 | Scene only |
| A2 Old cartographer | `h_explorer` | 20 | Scene only |
| A3 Ending flags | achievements | 40 | Event counters |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Hub plus four ages | fixed levels and `next` chain | 30 | Five records |
| F2 Machines with moving parts | props, lever | 20 | Animated props |
| F3 Libraries and books | `bookshelf`, `book_stack` | 40 | Models exist; reading new |
| F4 Island scenery | level pieces, trees, rocks | 70 | Reuse |
| F5 Several endings | achievements | 25 | Ending record |
| F6 TV picture fit | 276 x 191 | 70 | Plain views fit |
| F7 Auto-player | walking-sim bot knows no puzzles | 5 | Puzzle solver |
| F8 Sound | lever, door, chest, secret_found | 70 | Reuse |

Counts: mechanics 16 + AI 3 + features 8 = 27 rows. At 80 or more: 2 of 27 (7%): M12, M15.

## 9. To build (everything under 80)

### Code
1. Puzzle state machine in records: levers, dials, order checks, codes, counters: lifts M4, M5, M8-M10, F2.
2. Teleport book / link: M7, F1.
3. Text pages and scene slides: M5, M11, F3, A1-A3.
4. Save of puzzle state: M13.
5. Click or crosshair use cursor: M14, M1.
6. Endings: F5.
7. Puzzle-aware bot: F7.

### Model / art
- Five area sets (island, four ages) from existing pieces; animated machine parts.
- picture wanted: a hub mock with one machine at 276 x 191.
- New quiet music.

## 10. Not verified

- Looked up: Wikipedia only (click-to-move, 2,500 frames, zip, page rule, four ages, linking and trap books, five pages per book, several endings, no inventory or enemies, save added late, 66 minutes of film, 40 minutes of music).
- Still from memory: look-turn behaviour, cursor shapes, code puzzles, size of each age, run length, UI, flavours of the ages, number of endings.
- Flag for the owner: the book-and-pages idea is the game's signature; kept the mechanic, renamed and renumbered.
- Scores from WHAT_WE_HAVE only; no code opened.
