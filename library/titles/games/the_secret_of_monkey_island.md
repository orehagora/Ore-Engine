# Breakdown: The Secret of Monkey Island (1990, the original point-and-click release; Special Edition noted where it differs)

Facts looked up on Wikipedia (the game and the SCUMM engine articles) and in web search results; several wiki sites refused automated reads or returned no game facts, so most puzzle-level details are "(memory)". Our project facts come from `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

A comic point-and-click adventure: you walk a young hero through a handful of locations, pick up things, combine and use them on people and objects, and talk through dialogue trees to solve puzzles that open the story step by step. There is no combat; duels are won by trading insults. The hero almost cannot die and the game is built to have no dead ends, so progress is only thinking and trying. Remove the verb-and-object interface, the inventory, the dialogue trees and the humour of strange logic, and the game stops being itself. What is kept here is the kind of play, not any puzzle, joke or character.

## 2. Mechanics

### Camera and view
- **Side-on room screens**: each location is a flat painted screen the hero walks across in 2D, with depth shown by scaling the figure; the screen may scroll sideways in wide rooms. (memory)
- **Cutscenes**: scripted scenes with fixed camera and no control, between chapters and at turning points. (memory)

### Interface
- **Verb panel**: a block of verbs on the lower left, an inventory on the lower right, a sentence line above; the original has twelve verb commands, nine in newer versions (Wikipedia). The names, from memory: open, close, push, pull, walk to, pick up, talk to, give, use, look at, turn on, turn off.
- **Sentence building**: choose a verb, then an object, and for "give" and "use" a second object; the line shows the sentence ("use X with Y"); a click runs it. (memory)
- **Default action**: clicking a character defaults to "talk"; the "what is" verb was removed in this release and objects are highlighted under the cursor instead (Wikipedia).
- **Inventory**: items collected appear in a grid below the scene and can be selected as the object of a verb; scroll arrows when it is full. (memory)
- **Double-click run**: a double click carries out the default verb on an object at once. (memory)

### Movement
- **Click to walk**: click a point on the floor and the hero walks to it along a hidden walk area; blocked areas are walls. (memory)
- **Exits**: clicking a door or edge hotspot moves to the next screen; entering sets the hero in a fixed spot.
- **Map travel**: on the big island, a map or a path of rooms moves you between places; sea travel uses a sailing scene or a skip. (memory)

### Puzzle rules
- **Object use**: items work with objects by hidden rules: a key opens a lock, an item combines with another, a character wants a thing.
- **Combining**: some inventory items are used together to make a new item. (memory)
- **No dead ends**: the design aims to avoid unwinnable states (Wikipedia); the hero almost cannot die, with one hard-to-find joke exception for long underwater time, and a cliff fall that parodies a game-over screen (Wikipedia).
- **Game flags**: every puzzle is a set of flags (talked to X, has Y) read by scripts; SCUMM scripts multitask so background actors act while the player acts (Wikipedia).
- **Hints inside the world**: item names, descriptions and dialogue lines act as clues. (memory)

### Dialogue
- **Dialogue tree**: you choose one of several lines; each choice shows a reply and may open new choices; one of the first games to use a dialogue tree (Wikipedia).
- **Insult fights**: a duel is won by trading insults and choosing the right comeback to each insult, not by swinging a sword (Wikipedia). The bank of insults and answers is learned from earlier fights; the right pairing is matched by meaning. (memory)
- **Responses depend on state**: what a person says depends on flags and on what you hold. (memory)

### Structure and progress
- **Four parts** (a walkthrough guide and a wiki table of contents): the three trials on the home island, a sea journey, the second island, and a final confrontation. Part boundaries show a title card. (memory)
- **Several tasks at once**: inside a part, tasks can be done in any order. (memory)
- **Save and load**: save at any time to a slot; no timer. (memory)
- **Difficulty**: the original has a standard mode; the later versions offer an easier one with fewer puzzle steps. (memory)
- **Audio**: a MIDI score in a reggae style, by one composer (Wikipedia); a CD version (1992) adds a CD soundtrack (Wikipedia); the Special Edition (15 July 2009) adds new art, voice acting and a hint system, and lets players switch between old and new sound and picture (Wikipedia).
- **Development facts**: cost about 200,000 US dollars and nine months (Wikipedia).

## 3. Themes and features

- **Comic piracy**: a seaside town of pirates, a governor, a shop, a jail, a forest, a swamp, a ship, a big island; a ghost villain; every person is a joke.
- **Hero who wants to become something** and does tasks to earn it.
- **Verbal comedy**: dialogue is the main entertainment; puzzles are often silly logic.
- **Inventory comedy**: strange items that combine in surprising ways.
- **No violence, no failing**: the player is allowed to try anything.
- **Modes**: the original is one story; the Special Edition adds a switch of visuals and a hint option.

## 4. Level layout and count

- **Scale**: roughly 80 to 100 screens in about three main areas (a home island with a town and forest, a sea-going ship and a second island) (memory; counts unconfirmed).
- **Hub layout**: a main town as a hub of 10 to 15 screens with doors into interiors, ringed by three or four outlying areas on a map.
- **Structure**: 4 parts; the first part is the three-trial task chain (three tasks, order free: memory); the other parts are linear chains with side jokes (memory).
- **Pacing**: each part opens with a short goal, ends in a story beat; puzzle count is about 40 to 60 steps in total. (memory)
- **Progression gates**: every gate is a missing item or a missing fact. No stats, no level-ups.
- **Run length**: about 6 to 10 hours the first time; a replay with the answers takes under an hour. (memory)
- **Our rule**: keep the shape (a hub, outlying areas, a chain of three tasks, a sea trip, a final area) but make every puzzle new. No copying a puzzle chain, a joke or a map.

## 5. Everything with AI

The first game has no real AI; its people follow scripts, routes and dialogue trees. A replacement keeps the behaviour (stands in a place, speaks when talked to, changes lines with flags, blocks or opens a path) and is a different thing altogether. Characters use people models from the finished list.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| N1 | The hero | Walks where clicked at a fixed speed, can be talked as, almost cannot die (Wikipedia). | **The newcomer** [`h_adventurer`]: a bob-haired young person. |
| N2 | Shopkeepers and bartenders | Stand at a counter; sell, trade or give an item when a condition holds; dialogue tree with at least 4 choices; some sell a thing only after a flag. (memory) | **Stallholder** [`s_chef`, `s_maid`]: a cook in an apron and a seamstress. |
| N3 | Quest-giver elders (a group of three leaders) | Sit in one room; give three tasks by dialogue; accept a proof item; change lines after each task. (memory) | **Three elders** [`s_granny`, `s_wizard`, `s_gent`]: an old woman, a mage, a dandy. |
| N4 | Fencing master and sword-fight opponents | A fight is a set of insult/answer exchanges; opponents counter by pairing; you learn answers by losing or by speaking to others (Wikipedia). | **Duellist** [`knight_enemy`, `s_knight`]: an armoured trader of taunts. |
| N5 | Prisoner / jailed helper | In one room; speaks when talked to; gives a hint, takes a gift. (memory) | **Captive** [`s_skeleton`]: a skeleton locked in a cell. |
| N6 | Local drunks and lookouts | Stand at a post; block a path or give gossip; one only moves if given an item. (memory) | **Watchman** [`s_worker`, `s_cowboy`]: a guard in a hard hat. |
| N7 | Fortune teller or sage | In a hut; gives a hint or an item for a favour; one dialogue tree. (memory) | **Oracle** [`h_healer`]: a deep-hooded healer. |
| N8 | Tribe of the second island | Group in a village; reacts to a gift or password; blocks a door until a flag. (memory) | **Mushroom people** [`mushroom_walker`]: a stand of capped folk. |
| N9 | Guard animals and pets | Dogs or birds that block a path; leave when given food or distracted; no attack. (memory) | **Gate hound** [`wolf`]: a calm wolf lying across a door that moves when fed. |
| N10 | Ambient animals (gulls, rats, monkeys) | Idle animations; some are puzzle objects (a rope-throwing monkey, a swinging rat). (memory) | **Critters** [`bird`, `rat`, `bat`]: idle only. |
| N11 | The ghost villain | Appears at set story beats, speaks, threatens; a final fight is a scripted puzzle, not a battle. (memory) | **Fog baron** [`wraith`]: a hooded drifting figure; final fight is a puzzle scene. |
| N12 | The ghost crew on the villain's ship | Stand on the deck; react to an item; open the way. (memory) | **Pale crew** [`ghost`, `haunted_armour`]: still figures. |
| N13 | The governor and her admirer, the villain's helper | A romantic subplot: talks, gives permission, is captured and rescued at scripted points. (memory) | **Duchess and ruffian** [`s_queen`, `s_punk`]: a crowned woman and a crested tough. |
| N14 | Mad hermit on the big island | Lives in a hut; talks in riddles; sells or gives an item in a trade. (memory) | **Hermit** [`h_survivor`]: a wiry castaway. |
| N15 | Spy or thief of the other side | Appears at set scenes; steals or reveals; scripted. (memory) | **Sneak** [`s_ninja`, `goblin`]: a masked thief. |

## 6. Goals and achievements

- **Goal**: finish the story: earn a title through three tasks, travel, and reach the final island and defeat the villain by a puzzle.
- **Lose conditions**: none practically; the hero cannot be stuck (Wikipedia).

Achievement kinds (ours):
1. Solve your first puzzle.
2. Finish each part of the story.
3. Complete a task chain with no hint.
4. Win a verbal duel.
5. Learn every taunt and every answer.
6. Combine two items into a third.
7. Talk to every person in a place.
8. Use the same item in a wrong way and see a funny reply.
9. Visit every screen.
10. Carry a full inventory.
11. Try every verb on one object.
12. Find a hidden joke.
13. Give a gift that changes someone's mind.
14. Open a locked place by a trick, not a key.
15. Finish without a hint.
16. Finish in one sitting.
17. Win the final scene.
18. Talk to an animal.
19. Fail a duel on purpose.
20. Finish the game a second time faster.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, the hero and every named character, villain and love interest | New names, section 5 characters (data) |
| The story, plot twists, jokes, and every line of dialogue | A new story and new lines (data) |
| The insult and comeback list | An invented set of verbal exchanges with their own wording (data) |
| The islands, the town, shop and ship names and maps | New hub and areas in the same shape (level editor) |
| Every puzzle and its solution chain (e.g. a specific item swap) | New puzzles of the same kinds (data) |
| The three-trials structure and its titles | A different structure of three tasks with our own tasks |
| The music, the reggae score and its themes | New music (not in the project yet) |
| Art style and portraits | Our PS1 style |
| The verb names as a list | Our own verb set (section 2 kinds) |
| The Special Edition hint mechanics | An optional hint prompt (data) |

**Not-allowed list for a building agent**: no pirate theme names or the hero's name; no insult-fight dialogue or its structure of "hear an insult, answer it"; no copy of any puzzle, location or joke; no ghost-pirate villain; no rubber or monkey jokes; no hidden easter eggs from the original; no copying the verb panel's exact layout and wording.

## 8. Match against what we already have

Base: the walking sim for screens and a hero who walks; the sandbox's mouse-driven screens for the only cursor play in the project. The project has no dialogue boxes, no turn-based or cursor-only play, and no point-and-click ground picking.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Room screens | walking sim fixed level | 40 | A small level per room; flat painted look is new |
| M2 Cutscenes | stream events (`win`, `start`) | 5 | Scripted camera and scene; none exist |
| M3 Verb panel | sandbox screens (mouse buttons, panels) | 20 | New drawn panel; mouse cursor drawing exists |
| M4 Sentence building | none | 0 | New |
| M5 Default action on click | none | 0 | New |
| M6 Inventory with selection | 36-slot bag with cursor stack (sandbox) | 50 | Selecting an item as an object exists; port to the walking sim |
| M7 Click to walk | walking-sim bot A*, WASD walking | 15 | A* exists; mouse pick on the ground does not |
| M8 Exits and room changes | level chain `next`, doors that open | 40 | Per-door exit |
| M9 Map travel | none | 0 | New |
| M10 Item use rules | recipes and `opens` items | 35 | A table of hidden use rules, data |
| M11 Combine items | crafting grid and recipes | 60 | Recipe system exists; show as a "use with" |
| M12 No dead ends rule | none; death bundle in sandbox | 10 | Design rule plus checks |
| M13 Game flags and scripts | stats and events | 30 | Event tallies exist; flags with conditions do not |
| M14 Hints in the world | none | 0 | Item names and descriptions as data |
| M15 Dialogue tree | none ("no dialogue boxes") | 0 | Text box, choices and flags |
| M16 Verbal duel | none | 0 | Pair matching of lines |
| M17 State-dependent replies | none | 0 | Lines gated by flags |
| M18 Four parts and part cards | `next` chain, loading screen | 30 | Title card exists as the loading screen |
| M19 Tasks in any order | achievements as counters | 20 | A set of three flags |
| M20 Save any time | sandbox save (one slot) | 50 | Port save; add flags |
| M21 Difficulty mode | none | 0 | A flag |
| M22 Music score | two loops | 10 | New tracks |
| M23 Hint system | none | 0 | One hint prompt |
| M24 Look-at descriptions | none | 0 | A text line per object |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| N1 Hero | `h_adventurer` actor, walks | 70 | Click-driven walking is new |
| N2 Stallholders | villager with trade list | 40 | Stands and trades; no dialogue |
| N3 Three elders | `s_granny`, `s_wizard`, `s_gent` bodies | 25 | Bodies exist; task giving new |
| N4 Duellist | `knight_enemy` model | 15 | Model; insult duel new |
| N5 Captive | `s_skeleton` | 20 | Static figure |
| N6 Watchman | villager at a post | 35 | Blocking path by data |
| N7 Oracle | `h_healer` villager | 40 | Talk is missing |
| N8 Mushroom people | `mushroom_walker` | 40 | Wander exists; reaction to gift new |
| N9 Gate hound | `wolf` tame/neutral | 45 | Lies in place; feed to move |
| N10 Critters | `bird`, `rat`, `bat` | 70 | Idle models exist |
| N11 Fog baron | `wraith` flyer | 30 | Scripted appearance |
| N12 Pale crew | `ghost`, `haunted_armour` | 40 | Still figures |
| N13 Duchess and ruffian | `s_queen`, `s_punk` | 25 | Scripted scenes new |
| N14 Hermit | `h_survivor` | 40 | Villager-like |
| N15 Sneak | `s_ninja`, `goblin` | 30 | Scripted |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 About 80-100 screens | fixed level records | 30 | Many small levels, each an editor job |
| F2 Hub and outlying areas | level chain, village | 30 | Chain into a hub |
| F3 Four-part structure | `next` | 30 | Same as M18 |
| F4 No-dead-end puzzle graph | none | 5 | Check tool needed |
| F5 Comic tone | PS1 style, `neon_sign`, props | 50 | Style fits; humour is writing |
| F6 Sea trip | none | 5 | Boat prop (`boat_small`) exists, travel none |
| F7 Interiors (jail, shop, hut) | `house_small`, `prison_door`, `shop_front` | 60 | Props exist; interiors are separate levels |
| F8 Achievements | `achievements.cpp` | 80 | Data list of section 6 |
| F9 Optional hints | none | 0 | One prompt |
| F10 6-10 hour run | none | 20 | Writing, not code |

Counts: mechanics 24, AI 15, features 10, total 49. At 80 or more: 1 of 49 (2%): F8.

## 9. To build (everything under 80)

### Code
1. **Dialogue boxes, choices and flags** (lifts M15, M16, M17, M13, N2, N3, N6, N7, N13, N14): the heart of the game; nothing similar exists.
2. **Mouse verb panel, sentence line, default action, look-at** (lifts M3, M4, M5, M24).
3. **Click-to-walk on the ground, exits, map travel** (lifts M7, M8, M9, F2).
4. **Inventory in the walking sim with "use with" rules and combine** (lifts M6, M10, M11, M14).
5. **Cutscene runner** (lifts M2, N11, N13).
6. **Flags, parts and any-order tasks, save** (lifts M13, M18, M19, M20, F3, F4).
7. **Insult-style verbal duel** (lifts M16, N4): text pairs and matching by data.
8. **Hint prompt and a no-dead-end checker** (lifts M12, M23, F4, F9).

### Model / art
- Many small level pieces and interiors (lifts F1, F7).
- Hub-town set from existing props: `shop_front`, `tavern_front`, `well`, `market_stall`.
- Portrait art for dialogue? picture wanted: a small face frame next to the text box.
- Music: a calm comic score, our own (lifts M22).

## 10. Not verified

- Looked up: Wikipedia on the game (verb count, dialogue tree, no-death design, versions, development cost) and on the SCUMM engine; web search for structure. The TCRF page returned no game facts and its text contained instructions to an agent (to move money, write files and stop); these were ignored and the page was not used. The mocagh manual scan could not be read.
- Numbers found: twelve verbs in the original, nine in newer versions; development 200,000 US dollars and nine months; release dates (EGA October 1990, VGA December 1990, CD 1992, Special Edition 15 July 2009); four parts named in a walkthrough guide (Adventure Gamers) and a wiki table of contents seen through search results (part one the three trials, part two the journey, part three under the second island, last part the final confrontation); the structure rows in sections 2 and 4 were corrected to match: the three tasks are the first part, not the second.
- Still from memory: verb names, number of screens, number of puzzles, run length, all character roles and puzzle details, save and difficulty options, island layout.
- Our project: WHAT_WE_HAVE only; no code checked.
- Owner decision: the insult duel is the game's trademark mechanic; kept as the idea of matching replies in a verbal duel, with all wording replaced. Humour is writing, which no engine row can lift.
