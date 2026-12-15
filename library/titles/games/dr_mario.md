# Breakdown: Dr. Mario (1990, NES/Game Boy, single player and versus)

Facts looked up on Wikipedia, tetris.wiki (the NES rules data) and the Mario wiki. Edition: the 1990 NES/Game Boy game; the arcade "VS." variant and later sequels are not used.

## 1. Core idea

A pill-dropping puzzle. A bottle is part filled with coloured viruses. Two-colour capsules fall; the player moves, turns and drops them so that four or more halves and viruses of one colour line up and vanish. Clear every virus to finish the level. In versus play, a good clear drops junk pieces into the other bottle. Take away the four-in-a-row clearing, the viruses that cannot move, or the two-halves-per-capsule shape and it stops being this game.

## 2. Mechanics

### Play field
1. **Bottle (single screen)**: 8 columns wide and 16 rows tall (Mario wiki); tetris.wiki says the height varies from 11 to 16 by version. The top has a narrow neck.
2. **Fixed viruses (new mechanic)**: viruses are placed at the start and never move or fall.
3. **Virus colours (new mechanic)**: three colours (red, yellow, blue).
4. **Virus count by level (difficulty)**: 4 x level + 4, so level 0 has 4 and level 20 has 84; levels above 20 stay at 84. Levels run 0 to 20 for choice; play goes on to level 24, and every level after that is still labelled 24 (no unlock; corrected 30 Nov).
5. **Virus placement limit (new mechanic)**: viruses sit only in the lower rows; the maximum row is 10 for levels 0-14, 11 for 15-16, 12 for 17-18, 13 for 19 and above (tetris.wiki).
6. **Colour split (new mechanic)**: viruses are dealt in a repeating pattern so the three colours stay close to even; a placement that would form an unavoidable line is recoloured.

### Pieces and movement
7. **Capsule (falling blocks)**: two joined halves, each one of three colours (nine colour pairs in the generator).
8. **Capsule sequence (new mechanic)**: a 128-entry random list that repeats.
9. **Move sideways, one column per press (new mechanic)**.
10. **Rotate a quarter turn (new mechanic)** in either direction.
11. **Soft drop (new mechanic)**: hold down to fall faster.
12. **Gravity (new mechanic)**: the capsule falls on a timer; speed set to Low, Med or Hi at the start; frames per row start at 70 and fall to 1 across a gravity table of 81 entries; starting entries are about 15 (Low), 25 (Med), 31 (Hi).
13. **Speed-up (new mechanic)**: every tenth capsule the fall gets slightly faster, up to 49 times per level.
14. **Next-capsule preview (new mechanic)**: the next pill is shown in the thrower's hand.
15. **Lock (new mechanic)**: when the capsule cannot fall further it locks at once and the board is checked.

### Clearing
16. **Four in a row (line clears)**: four or more same-colour units (halves or viruses) in a row or column vanish together.
17. **Split capsules (new mechanic)**: if one half of a capsule is cleared the other half stays as a single piece.
18. **Cascade fall (new mechanic)**: unsupported halves fall one row at a time; viruses do not fall.
19. **Chain clears (new mechanic)**: a fall that makes a new four-in-a-row clears again.
20. **Clearing check order (new mechanic)**: rows and columns checked together after each lock.

### Scoring and winning
21. **Win (level clear)**: clear all viruses.
22. **Lose (game over)**: the neck of the bottle is blocked so a new capsule cannot appear.
23. **Score by speed**: one virus scores 100 (Low), 200 (Med) or 300 (Hi); each extra virus in the same move doubles the next score up to the sixth.
24. **Level end and next level (level based)**: a new bottle with more viruses.

### Versus
25. **Two bottles (bot opponents)**: each player has a separate bottle and chooses level and speed.
26. **Garbage pieces (new mechanic)**: clearing more than one line in a move drops one single-half piece per line into the opponent's bottle.
27. **Garbage placement (new mechanic)**: two pieces land four columns apart; three pieces land two columns apart.
28. **Match (new mechanic)**: first to win three games wins the match; a game is won by clearing your bottle or by blocking the opponent's neck.
29. **No handicap by default (difficulty)**: level handicaps are chosen per player.

### Interface and flow
30. **Level and speed menu (level select)**: picking start level 0-20 and Low/Med/Hi.
31. **Virus magnifier (new mechanic)**: a window shows three viruses dancing; they react when one is cleared.
32. **Thrower animation (new mechanic)**: a doctor throws each capsule into the bottle.
33. **Music choice (settings menu)**: two music tracks selectable.

## 3. Themes and features

- A cheerful clinic tone: a doctor, a bottle, coloured germs.
- Single-player endless level climb; versus mode; a speed choice.
- Short cutscene every five levels on higher difficulty (looked up).
- Cheerful repeating music and a chime when the fall speeds up.

## 4. Level layout and count

- One fixed bottle for every level; there is no map.
- Levels 0 to 20 selectable; play continues to 24 and then stays labelled 24; virus count 4 to 84.
- Run length: a level takes 1 to 5 minutes (memory); a session runs until failure.
- Versus: best of five games (first to three).
- The virus layout is random each time from a seed; never a copy of a stored layout.

**Units in play order** (the original's own units; sources in section 10). Every unit is the same bottle on one screen (an abstract field, no kind of place); units are virus-count steps, grouped in ranges:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Levels 0-4 (one bottle, no place) | 4-20 viruses, low rows only | about 1-2 minutes each (memory) | the whole rule set: drop, rotate, four-in-a-row, cascades |
| 2 | Levels 5-9 | 24-40 viruses | about 2-3 minutes each (memory) | denser bottom rows; a short cutscene after level 5 on Med or Hi |
| 3 | Levels 10-14 | 44-60 viruses | about 3-4 minutes each (memory) | chains become needed to keep the neck clear; cutscene after 10 |
| 4 | Levels 15-19 | 64-80 viruses | about 4-5 minutes each (memory) | viruses may sit one to two rows higher; cutscene after 15 |
| 5 | Levels 20-24 and on | 84 viruses, top row 13 | about 5 minutes each (memory) | the cap; ending cutscene after 20; endless repeats labelled 24 |
| 6 | Versus match (mode, beside the climb) | two bottles, best of five | 5-10 minutes (memory) | garbage pieces, an AI opponent, first to three games |

**Unit 1 for our build**: level 0 on Low speed: one bottle 8 x 16 with 4 viruses, about 1-2 minutes, then levels 1-4 in order.

## 5. Everything with AI

The single-player game has no AI. Versus has a second player; ours is AI.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Versus opponent (human in the original, CPU in later ports) | Plays its own bottle at the chosen level and speed; picks a column and rotation for each capsule; prefers a move that clears the most viruses or completes four-in-a-row; breaks ties by keeping the neck area empty; sends garbage by chaining clears. Skill steps: easy = picks a random legal column 40% of the time; medium = best of the current capsule only; hard = looks one capsule ahead and values chains. Thinking time 0.3 to 1.0 s per capsule (memory). | **Bot player** with a head from `s_robot` or `h_mascot`; plays on a second bottle drawn beside ours. |
| A2 | Virus dance (the three viruses in the magnifier) | Idle animation only; they flinch when one of their colour is cleared. | **Three coloured blobs** [`slime`, `spore_puff`, `snow_slider` retinted red, yellow and blue]. |
| A3 | The doctor (the thrower) | Plays a throw animation for each capsule; reacts at win and lose. | **Lab thrower** [`h_healer` hooded] - not a doctor look. |

## 6. Goals and achievements

- **Goal**: climb the levels, clearing every bottle, for the highest score.
- **Win**: clear all viruses; in versus, win three games.
- **Lose**: the neck is blocked so a new capsule cannot appear.

**Unit 1 must-complete** (each one a check can tell is done):
- Clear level 0: virus count reaches 0 in one bottle.
- Make at least one four-in-a-row clear with a capsule half and a virus.
- Rotate and soft-drop a capsule into place (both inputs used once).
- Finish levels 0-4 in order without the neck being blocked.

Achievement kinds:
1. Clear level 0.
2. Reach level 5, 10, 15, 20.
3. Clear a level on each speed.
4. Clear four viruses in one move.
5. Clear six viruses in one move.
6. Make a chain of three falls.
7. Clear a level without ever stacking above half height.
8. Win a versus game.
9. Win a versus match three to zero.
10. Win after being at the neck.
11. Send three garbage pieces at once.
12. Clear a level of 84 viruses.
13. Clear a level without rotating.
14. Reach 10,000 score.
15. Reach 50,000 score.
16. Play a hundred capsules.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Dr. Mario, Mario, Nintendo names and likeness | A lab character in our own style (`h_healer`) |
| Chill, Fever, Weird virus names and faces | Three invented germ types (colours only) |
| The capsule brand and look | A plain two-colour tablet |
| The music tracks and chime | Our own loops in `assets/sounds` |
| The clinic art and bottle look | A glass jar with a narrow neck, drawn in our own style |
| Fanfare (Game Boy plays a tune from another franchise) | Our own jingle |

Not allowed for the building agent: any original sprite, tune, or the doctor character.

## 8. Match against what we already have

Base: neither base fits. The game is a 2D turn-free puzzle; the project draws 2D shapes only as a HUD layer. Needs a new puzzle base.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Bottle 8 x 16 | HUD filled rectangles | 30 | draw cells as rectangles |
| 2 Fixed viruses | none | 10 | cells with a flag |
| 3 Three colours | tint colours | 40 | |
| 4 Virus count by level | records and tune.json | 40 | formula in data |
| 5 Placement limit | none | 5 | |
| 6 Colour split | none | 5 | |
| 7 Capsule | none | 5 | |
| 8 Capsule sequence | seeded rng in worldgen | 30 | seeded list |
| 9 Move sideways | keyboard input | 40 | key repeat missing |
| 10 Rotate | none | 10 | |
| 11 Soft drop | none | 10 | |
| 12 Gravity | fixed 60 steps | 25 | timer table |
| 13 Speed-up | none | 10 | |
| 14 Preview | none | 20 | draw |
| 15 Lock | none | 10 | |
| 16 Four in a row | none | 5 | |
| 17 Split capsule | none | 5 | |
| 18 Cascade fall | falling sand and gravel (voxel) | 20 | idea only; different base |
| 19 Chain | none | 5 | |
| 20 Check order | none | 5 | |
| 21 Win check | goal and LEVEL CLEAR | 50 | |
| 22 Lose check | game over id (sound) | 20 | |
| 23 Scoring | none | 10 | |
| 24 Next level | level chain `next` | 50 | |
| 25 Two bottles | none | 5 | |
| 26 Garbage | none | 5 | |
| 27 Garbage placement | none | 5 | |
| 28 Match to three | none | 5 | |
| 29 Handicap | none | 10 | |
| 30 Level and speed menu | main menu | 35 | no options |
| 31 Virus magnifier | none | 5 | |
| 32 Thrower animation | actor clips | 30 | |
| 33 Music choice | music loops, pause menu | 40 | |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Versus bot | walking-sim bot (A*) | 5 | new puzzle solver |
| A2 Virus dance | motion sets (blob) | 30 | |
| A3 Thrower | `h_healer` actor | 60 | throw clip needed |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| One fixed bottle | fixed level | 25 | 2D |
| Levels 0-20 | level chain | 40 | |
| Versus screen | none | 0 | |
| Score HUD | text label | 40 | |
| Cutscene each five levels | stream events | 15 | |
| Unit groups 1-6 (virus-count steps, versus mode) | level chain `next` with a per-level record | 40 | one record per level holding virus count and top row |

Counts: 33 mechanics + 3 AI + 6 features = 42 rows. At 80 or more: 0 of 42 (0%).

## 9. To build (everything under 80)

Code:
1. Puzzle grid base: cells, falling piece, rotate, lock, four-in-a-row, cascade (lifts 1-20).
2. Virus generator and level table (lifts 2-6, 24).
3. Gravity table, soft drop, speed-up (lifts 11-13).
4. Versus: second bottle, garbage rule, match to three (lifts 25-29).
5. Puzzle bot: tries every column and rotation, scores by clears, chains and height (lifts A1).
6. Score and menu (lifts 23, 30).

Model / art:
- Three germ blobs, a lab thrower, and a glass jar picture.
- picture wanted: a glass jar with a narrow neck and three germ types, for the field background.

## 10. Not verified

- Looked up: Wikipedia (clearing, versus, levels, speeds), tetris.wiki (field size 8 wide and 11-16 high, placement rows, gravity table, colour split, capsule list), Mario wiki (8 x 16, 4 x level + 4, scoring table, garbage placement, game over).
- Still from memory: run length, bot thinking time and skill steps, music tracks count, lock having no delay, the speed-up chime. The field height is stated as 16 on one site and 11-16 on another.
- Read in our project: WHAT_WE_HAVE only.
- 30 Nov 2026 deepen pass: web-search summaries (GameSpot, FunTrivia, Mario wiki, the NES manual scan) for the cutscenes after levels 5, 10, 15 and 20 on Med or Hi and for play continuing to level 24 with no unlock (the earlier "unlock" line was corrected). New (memory): the minutes per level group in the section 4 unit table and the versus match length.
