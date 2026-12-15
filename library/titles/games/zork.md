# Breakdown: Zork (first game, 1980 commercial release of the 1977 mainframe game; text adventure, single player)

Facts: Wikipedia ("Zork"), a MobyGames trivia summary via search (rooms, ways to die), two walkthrough summaries; the rest marked "(memory)".
Our side: `library/titles/WHAT_WE_HAVE.md` only. Records kinds of rooms, puzzles and parser, not the original's rooms or text.

## 1. Core idea

You type plain sentences into a prompt and the game answers in prose. You wander a large underground and overground
map of rooms you never see drawn, pick up and use objects, solve lock-and-tool puzzles, dodge a few roaming dangers
and carry treasures back to one display case for points. The feel is dry, witty, solitary and curious. Cannot be
removed: the sentence parser, the room map held in your head, objects that open places, light you must keep, a
wandering thief, and a case where treasure turns into score.

## 2. Mechanics

**Parser and text**
- **Sentence input (new mechanic)**: one-word commands ("north"), verb plus object ("get lamp"), and longer phrases with several objects and "and" ("put the lamp and sword in the case") (Wikipedia).
- **Vocabulary size (new mechanic)**: about 600-700 known words (memory); unknown words get a polite refusal that names the word.
- **Shortcuts (new mechanic)**: single-letter moves and "again" to repeat; "it" and "them" point at the last object (memory).
- **Room text (new mechanic)**: a full description on first visit, a one-line brief afterwards, switchable between brief and verbose (memory).
- **Reply set (new mechanic)**: stock replies for impossible or silly acts, many with jokes (memory).
- **Typed input only (new mechanic)**: no mouse; the prompt is the whole interface.

**Movement and map**
- **Compass movement**: eight compass points plus up, down, in, out (memory).
- **Room count (room graph)**: 110 rooms in the first game (MobyGames trivia summary).
- **Map shape (room graph)**: a house and forest above ground, a cellar and a big underground, with rivers, a dam and a few mazes; some exits are one-way (memory).
- **Mazes**: two maze regions of near-identical rooms; players drop items to mark them (memory).
- **Water travel (boats)**: a boat can be inflated, carries you down a current and can be punctured by sharp things (memory).
- **Dark rooms (darkness hazard)**: moving in a room with no light is risky; the game warns you first, and the next dark step can kill (Wikipedia: grues eat the player without a light).

**Items and score**
- **Carry limit (carry weight)**: by total weight, not by count (Wikipedia); the number is about 100 units (memory).
- **Containers (loot containers)**: a bag, a case and a basket hold or move things; open and closed states matter.
- **Treasures (collectibles)**: 19 in the first game by the Wikipedia article; one search summary says 20 (conflict, see section 10).
- **Score**: 350 maximum (walkthrough page); points for taking some treasures and more for putting them in the case (memory).
- **Ranks (new mechanic)**: a title per score band, from beginner up to a top rank at 350 (search summary: the top rank is named for 350 points; band edges from memory).
- **Moves counter (score counter)**: score and moves shown in the status line; a perfect game is possible in about 228 moves (search summary of a speedrun note).
- **Ways to die (game over)**: 28 (MobyGames summary).

**Light**
- **Lamp (torch battery)**: a lamp with a limited burn time, about 330 turns (memory); a torch that never goes out (Wikipedia/walkthrough: "torch can extend").
- **Grue (darkness hazard)**: in darkness a hidden predator kills you after a warning step (Wikipedia: eats the player without light).

**Puzzles and gating**
- **Tool gates (keys and doors)**: keys, rope, a pump, a sword, a lamp and a few other tools open doors, shafts and barriers.
- **Toggles and machines (switches)**: buttons, a dam gate, a switch, a bell-and-candle ritual (kinds only).
- **Liquids and weights (new mechanic)**: water level changes, objects balanced on a scale, a shaft basket (kinds only).
- **Riddle-style locks (code locks)**: a spoken word, a coded dial, a wheel-of-colours panel (kinds only).
- **Containers that block (use item on)**: a sealed case opened by a tool, a trapdoor under a rug (kinds only).

**World events**
- **Thief (new mechanic)**: wanders alone; steals objects, especially lit lights and treasures; fights with a knife; drops loot when dead; his hoard room can be raided (Wikipedia, walkthrough).
- **Blocking brute**: guards a passage with an axe; fights until one side dies; can be fed an object and calms (walkthrough: feeding is one solution).
- **Cyclops-like giant (new mechanic)**: guards a passage; leaves when frightened by a word or fed (memory).
- **Bat (teleport)**: grabs you and drops you elsewhere unless you hold a repellent (memory).
- **Spirits (new mechanic)**: block the entrance to a lower region until a ritual is done (memory).
- **Combat (turn based)**: text turns; hit chance from your weapon and the foe's strength; you recover with time (memory).
- **Save and restore (save slots)**: type "save"/"restore" to a named file (memory).

## 3. Themes and features

- Tone: wry and spooky, with big old ruined halls and absurd props.
- Settings: an abandoned cottage and woods, a cellar, wet caves, a dam, a coal mine, a temple, a maze, a hall of treasure.
- Modes: one single player quest; a run is 1-5 hours first time (memory).
- Features: a case that scores treasure, a wandering thief, a light that runs out, jokes in every reply.

## 4. Level layout and count

- One connected graph of 110 rooms in three bands: a small surface area (house and woods), a first cellar band with several key and tool puzzles, and a large underground reached through gates.
- Hubs: one starting house, a cavern hub, a river with a dam, two mazes of look-alike rooms, a final treasure hall.
- Roughly 1 in 8 rooms is dark; about 10 rooms are maze rooms (memory).
- Gating: early rooms are open; a lamp, a key, a rope, a sword and a few spoken or struck things open the next band; treasures spread across all bands; no fixed order but a hard minimum order for the last third.
- Pacing: opening exploring, then a long middle of tool puzzles, then a final dash with the thief and the closing rooms.
- Our version keeps counts and style: about 110 rooms, 19 treasures, 2 mazes of 8-10 rooms, one-way chutes, 5 tool gates per band; with our own drawn graph.

**Units in play order** (the original's own units; sources in section 10). One connected map, so the units are its bands in the order a first run meets them:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | The surface: a small white house in a forest clearing, its kitchen and living room, the woods round it | about 10-12 rooms (memory) | about 20-30 minutes (memory) | the parser, moving, taking, opening, the lamp, the first treasures, the case, the way down under a rug |
| 2 | The cellar band: the first underground rooms, the guarded passage, the first maze | about 20-25 rooms (memory) | about 45-60 minutes (memory) | darkness and the predator, the brute and text combat, the thief appears, a maze to mark |
| 3 | The deep underground: a dam and reservoir, a river by boat, a coal mine, a temple, a second maze | about 60-70 rooms (memory) | about 2-3 hours (memory) | machines and water levels, the boat and current, the basket shaft, the ritual at the spirits, the giant |
| 4 | Endgame: the thief's lair, the last treasures carried to the case, the closing room | about 5-10 rooms (memory) | about 20-40 minutes (memory) | the fight in the lair, all 19 treasures home, 350 points opens the end |

The whole first run is 1-5 hours (memory); a perfect run is about 228 moves (search summary).

**Unit 1 for our build**: the surface band, a small house in a forest clearing and the woods round it, about 10 text rooms, about 25 minutes.

## 5. Everything with AI

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Thief (one, wanders) | Moves between rooms on its own after the early game; steals treasures and lit lights when you are in or near its room; fights with a short blade (strong when in its own lair, weak elsewhere); drops all loot on death; keeps a lair with a hoard; sometimes gives an item back or gifts junk | **Magpie thief** [`bird`]: a plump magpie that grabs shiny things and nests them; same move rules |
| A2 | Axe-armed brute (one, guards a passage) | Stays in one room; blocks the exit; text combat each turn with hit and wound states; can be knocked out; can be fed an object, then leaves; killed with a good weapon | **Cave ogre** [`armoured_ogre`] with a club |
| A3 | Giant with a passage (one) | Stays in a room; blocks a stair; does not fight; leaves when a particular word is spoken or an object is given | **Slab golem** [`stone_golem`]: sits across the stair, leaves on a password word |
| A4 | Grue (invisible predator) | Not seen; kills after a warning if you stay or move in a dark room without light; no health | **Dark mouth**: no model; text only; a dark-room timer |
| A5 | Bat (one) | In one room; grabs the player and drops him in a random room; avoided if the player holds an item it dislikes | **Dusk bat** [`bat`] |
| A6 | Spirits at a threshold (several) | Block a passage; leave only after a ritual of three actions | **Hooded wraith** [`wraith`]: the same block, banished by three acts |
| A7 | Water current (boat river) | Moves the boat one room each turn; cannot be steered; can be left at set banks | no model; a river rule |
| A8 | Machine-puzzle guard (a robot in a later part of the map) | A helper that obeys commands in text and can carry things (memory) | **Wheel sentry** [`wheel_sentry`] that obeys short typed orders |

Ally: A8 only. Merchants: none. Animals that are only scenery: a songbird (memory).

## 6. Goals and achievements

- **Goal**: put all treasures in the case for 350 points, then enter the final room.
- **Win**: the final room is entered with 350 points.
- **Lose**: a death ends the run or sends you back with a points penalty (memory).

**Unit 1 must-complete** (each one a check can tell is done):
- Get into the house.
- Take the lamp and light it.
- Put the first treasure in the case (score above 0).
- Open the way down to the cellar and reach it with the lamp lit.
- Achievements (our words): first command understood; first treasure; first score; light the lamp; survive a dark step; get past the brute; get past the giant; first meeting with the thief; recover a stolen item; kill the thief; use the boat; cross a maze; map a maze; open a locked gate; solve a ritual; reach 100 points; reach 200 points; all treasures in the case; reach the final room; finish with no deaths; finish in under 300 moves; die in a new way; leave a joke reply unread (find 10 different stock replies).

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The name "Zork" and the "Great Underground Empire" setting | Our own title from the typed prompt; setting: a collapsed old tunnel kingdom |
| Every room name, description, joke and reply | Our own text for our own rooms (data file) |
| The map layout and puzzle chain | A newly drawn graph with the same counts and gate styles |
| The treasure list and the trophy case | 19 of our own shiny things; a display shelf in our start building |
| The thief, brute, giant, bat, spirits, grue | Section 5 names; the grue becomes "the dark" with no name |
| The lamp, the sword and other named tools with their text | Our own tool names and descriptions |
| The score ranks and their titles | Our own rank names |
| Magic words and codes | Our own invented words and codes |
| The status line format and the opening text | Our own layout and opening |

Not allowed for a building agent: the original title; any room or object text; the map; the puzzle chain; the treasure list; the rank names; the magic words; the grue name; the opening text; the reply jokes.

## 8. Match against what we already have

Base it would run on: screen mode with the conversation system's visual-novel text box, the one flag store, the pack, HUD widgets, save slots and the turn-based battle loop for text combat. Still missing: typed input and a parser (no base accepts typed text) and a room graph runtime.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Sentence parser | none (keys only) | 0 | New text-line input and word table |
| M2 Vocabulary and unknown-word reply | none | 0 | Data table |
| M3 Shortcuts, "it", again | none | 0 | In the parser |
| M4 Long and short room text | visual-novel text box (types out, log of 6 lines) | 50 | Scroll pane and brief/verbose new |
| M5 Reply set | none | 0 | Data |
| M6 Compass movement | walking, no map | 10 | Room records |
| M7 110-room map | fixed level record | 15 | Room graph data |
| M8 Two mazes | none | 0 | Look-alike records |
| M9 Water travel | no boats | 0 | Rule |
| M10 Dark-room rule | flags per room, trigger timer | 30 | Room flag plus timer |
| M11 Weight-limited bag | pack bag; carry-weight (extras_a, not wired) | 45 | Weight field |
| M12 Containers | sandbox chests; pack | 45 | Open/closed items |
| M13 19 treasures and case | pack items, flags; `coin`, `gem`, `treasure_chest` models | 40 | Deposit rule |
| M14 Score 350 and ranks | HUD counter, quest results `grade` rows | 40 | Points table and titles |
| M15 Moves counter | HUD widget counter | 20 | Count each command |
| M16 Lamp with burn time | torch battery (extras: drains, recharged by battery items) | 60 | Turns instead of seconds |
| M17 Tool gates | conversation `need item:` conditions, flag doors | 50 | Per-exit data |
| M18 Toggle machines | flags and switches (level pieces) | 40 | State rules in text |
| M19 Liquids and levels | flags | 25 | Water state |
| M20 Riddle locks | code-lock panel (extras_e: digits) | 40 | Word answers new |
| M21 Thief wandering | creature wander, theft none | 25 | New |
| M22 Text combat | turn-based battles on the effect interpreter | 50 | Text replies for hits |
| M23 Death and ways to die | continue points, `Progress::died` | 50 | Lists of 28 causes |
| M24 Save and restore | save slots | 60 | Room and items in a slot |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Thief | `bird` model; creatures wander in a loop | 25 | Room-based wander and steal are new |
| A2 Brute | `armoured_ogre`; a turn-based battle unit | 50 | Room-bound, fed to calm |
| A3 Giant | `stone_golem`; conversation person with a flag effect | 40 | Leaves on a word |
| A4 Dark predator | none | 5 | Timer |
| A5 Bat | `bat` model | 35 | Random-drop rule |
| A6 Spirits | `wraith`; trigger counter of three acts | 40 | Ritual gate |
| A7 Current | none | 0 | Rule |
| A8 Helper robot | `wheel_sentry`; conversation choices as orders | 35 | Command table |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Room graph of 110 | fixed level record | 15 | New data format |
| F2 Three bands and gating | one flag store | 30 | Data |
| F3 Mazes | maze generator struct (extras_c) | 20 | Look-alike rooms as data |
| F4 Status line | HUD widget `label` | 70 | Two counters |
| F5 Main menu | `game.cpp _menu` | 90 | Title only |
| F6 Achievements | `achievements.cpp` | 50 | New counters |
| F7 Pause, options | `hud.cpp pause_menu` | 85 | Reuse |
| F8 Auto-player | both bots | 5 | A text-game bot is new |
| F9 Four bands in play order (units table) | flags, level chain | 30 | Surface band first |

Counts: mechanics 24 + AI 8 + features 9 = 41 rows. At 80 or more: 2 of 41 (5%) (F5, F7).

## 9. To build (everything under 80)

**Code**
1. Typed-line input, parser, word table and scrolling text pane (lifts M1-M5, M4, F4).
2. Room graph runtime: rooms, exits, one-way and maze data, long/short text, dark flag (lifts M6, M7, M8, M10, F1-F3).
3. Items with weight, containers, tools and gates, lamp charge (lifts M11, M12, M16, M17, M18, M19, M20).
4. Treasure case, score, ranks, moves, deaths (lifts M13, M14, M15, M23).
5. Roaming thief and blockers, text combat (lifts M21, M22, A1-A8).
6. Save and restore to the room graph; a typed-command bot (lifts M24, F8, F6).

**Model / art**
- Only a few: all creature models exist. picture wanted: the TV picture with a text pane (276 x 191), to check readability of 60 characters across.

## 10. Not verified

- Looked up: Wikipedia "Zork" (1980 TRS-80 release; 19 treasures in Zork I; longer sentences with "and"; carry limit by weight; thief, grue, lamp behaviour); a MobyGames trivia result via web search (110 rooms, 28 ways to die; the page itself returned 403); two walkthrough pages (350 maximum, troll fed, thief steals lights).
- Conflict: one search summary says 20 treasures; Wikipedia article text says 19. We use 19.
- From memory: vocabulary size; carry limit number; lamp burn count; rank band edges; compass directions; room text brief/verbose rule; ratios of dark and maze rooms; death penalty; the exact thief fight numbers.
- Project: only `WHAT_WE_HAVE.md`.
- Deepen pass 30 Nov 2026: no new web lookup (the band order comes from the map shape and walkthrough notes above). New (memory): rooms and minutes per band, first-run length. Section 2 names tagged with catalogue words. Rescored 23 rows against WHAT_WE_HAVE's conversation text box, flag store, pack, HUD widgets, save slots, continue points, turn-based battles and extras (torch battery, code lock, carry weight, maze generator); share at 80+ stays 5% (5% -> 5%); added F9; section 8 base line corrected.
- Owner decision: the thief's wandering theft is a signature behaviour; kept, look changed.
