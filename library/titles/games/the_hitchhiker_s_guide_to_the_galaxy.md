# Breakdown: The Hitchhiker's Guide to the Galaxy (1984, Infocom text adventure, single player)

Facts looked up on Wikipedia (game, Infocom, Z-machine, text adventure), IFWiki (the game's page) and a long design essay on a history blog (puzzle kinds, structure, room count). This file records the game's parser and puzzle KINDS only. Its text, story, characters, jokes and puzzle chains belong to the novel and the original and are not recorded. Edition: the 1984 Infocom release (later graphical editions only add map pictures; you still type). Our side comes from `library/titles/WHAT_WE_HAVE.md`.

## 1. Core idea

You type short English commands into a story told in prose; the game answers in prose. You move through about thirty small, dense places, pick things up, and combine them with verbs until a blocking situation breaks. There is no graphic play and no combat: failure is being stuck, running out of turns, or dying and coming back. The game is famous for being unfair on purpose: it lies to you, it makes some mistakes unrecoverable many turns before you notice, it has a timed multi-step puzzle, and it has a narrator with an attitude. What cannot be removed: the typed sentence parser, the object world that answers to verbs, a library you can look things up in that sometimes helps, and puzzles of mixed kinds (logic chain, lateral leap, hidden dependency, timing).

## 2. Mechanics

| # | Mechanic | How it works |
|---|---|---|
| 1 | Typed sentence input (new mechanic) | One text line per turn; Infocom's parser reads whole sentences such as verb, noun, preposition, noun ("put the book on the desk"), not only two-word pairs. |
| 2 | Compound input (new mechanic) | Several commands in one line joined by "then" or a full stop; "all" for many objects and "but" to leave one out (memory for the exact words). |
| 3 | Pronouns and repeat (new mechanic) | "it" means the last thing named; "again" (or "g") repeats the last command; "oops" fixes one mistyped word (memory). |
| 4 | Dictionary (new mechanic) | A fixed list of known words; unknown words get a rejection line; only the first six letters of a word count (memory). |
| 5 | Movement verbs (room graph) | Compass directions plus up, down, in, out, and a "go to" form that walks a known route (the parser took "go to" a named place, per Wikipedia). |
| 6 | Look and examine | "look" re-describes the place; "examine" gives a longer description of a thing; both do not advance the turn counter. |
| 7 | Inventory | "inventory" lists what you carry; a carried-weight limit exists (memory); items can be inside containers you carry. |
| 8 | Taking, dropping, putting (inventory) | Take, drop, put in or on; some things cannot be picked up; some cannot be dropped (a carried item that stays with you unless you swap it). |
| 9 | Containers and surfaces (loot containers) | Things hold other things; opening, closing and locking exist; items can hold things without ever being described as containers. |
| 10 | Turn counter (turn based) | Only actions that change the story advance the clock; look, inventory and unknown input do not. |
| 11 | Timed events (time limit) | Some situations count turns; if you are too slow, the situation ends and you either die or lose a needed item and the game becomes unwinnable. |
| 12 | Dying and restart (checkpoints) | Death shows a message and returns you to a safe place in the story, not to the title; saves and restart also exist. |
| 13 | Unwinnable states (new mechanic) | Several early mistakes silently make the end of the game impossible; the game does not tell you. |
| 14 | Save and restore (save slots) | Standard text commands save to a file and load it back; "restart" begins again; "undo" exists only in later parsers (memory). |
| 15 | Reference book (look-up) (new mechanic) | Once you hold the Guide you can ask it about any topic by typing a request; it answers in prose, some answers are hints, some are jokes, some are footnotes you can read by a further command. |
| 16 | Footnotes (new mechanic) | Numbered notes appear in some text; a command shows them; the first known game to do so (IFWiki). |
| 17 | Lying narrator (new mechanic) | The narrator can answer falsely about the room or about an object; invalid input is sometimes answered as part of the story. |
| 18 | Undescribed properties (use item on) | A thing can have an ability the text never says (it can hold things; a light switches on); the player must try verbs the text does not suggest. |
| 19 | Abstract inventory items | Intangible things (a headache, a lack of something) are carried like objects, can conflict, and take part in puzzles. |
| 20 | Several playable characters (new mechanic) | Short stretches are played as other viewpoint characters, each with their own starting items and goals; items you do not carry across are lost. |
| 21 | Vignette order variation (new mechanic) | Some linked scenes can occur in different orders, sometimes in random order. |
| 22 | Hidden dependency (level flags) | An action early (feeding, leaving, taking) has an effect many scenes later with no signal. |
| 23 | Lateral guess puzzles (word puzzle) | A spoken or written answer that the player must guess; trivial once known. |
| 24 | Randomised or foresight puzzles (new mechanic) | A choice that depends on a glimpse of the future or a random pick: the thing you need changes between plays (memory for how widely). |
| 25 | Timing and cruelty traps (time limit) | Taking a thing too soon is bad and taking it too late is bad. |
| 26 | Hint system (new mechanic) | None in the 1984 release; later "Solid Gold" editions added one. |
| 27 | Dense small map (room graph) | About 31 locations, each packed with interactions; mapping is of little use (design essay). |
| 28 | Feelies (new mechanic) | Physical extras in the box (a pin button, a packet of fluff, cardboard sunglasses, a "peril sensitive" card) that a few puzzles refer to. |
| 29 | Status line (area names) | A top line showing place name and turn count (memory; the 1984 interpreter shows place and moves rather than a score). |

## 3. Themes and features

- **Absurd science fiction comedy**: dry, deadpan jokes, bureaucracy, misfortune, irritating machines.
- **Voice**: a narrator with a character, mocks the player; footnotes; the Guide's own articles.
- **Modes**: single player, one game, about 15 hours first time (IFDB figure on IFWiki); no scores; no combat.
- **Interface style**: text on a dark screen with a status line.

## 4. Level layout and count

- Layout style: about 31 compact locations (design essay) arranged as linked vignettes, mostly short corridors of rooms each stuffed with objects; connections are in plain compass directions, a few are one-way or illogical.
- Rules: each vignette ends in a transition; the order is mostly fixed with some random order; some places cannot be revisited once you leave.
- Pacing: opening scenes are gentle; then a sudden spike with one very hard timed puzzle; later scenes ease off; ends at an unreachable-looking goal, with no sequel.
- Run length: first playthrough about 15 hours, a practised run well under one hour (IFDB figure; speed memory).

**Units in play order** (the original's own units; sources in section 10):

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Opening on the home planet: a small country home (bedroom, garden), the lane outside, a village pub | 5-6 rooms (memory) | about 60-90 minutes (memory) | the parser, look and examine, taking, the first timed scene, the first silent trap |
| 2 | Held aboard a hostile spaceship: a dark hold and a crew cabin | 3-4 rooms (memory) | about 60-120 minutes (memory) | the dispenser-style step puzzle with a turn limit, the hostile talker's script, the look-up book in earnest |
| 3 | A stolen spaceship's decks (bridge, galley, corridors) as the hub | 6-8 rooms (memory) | about 2-3 hours (memory) | the dispenser machine chain, the depressed machine follower, the improbability jumps to the vignettes |
| 4 | Short vignettes played as other characters (a dark place on another planet, a spaceport, a creature's lair), in partly random order | 3-4 vignettes of 2-4 rooms each (memory) | 3-5 hours (memory) | viewpoint swaps, lost items, foresight and random puzzles, the hidden dependencies paying off |
| 5 | The final planet: a vast factory interior and the closing scenes | 4-6 rooms (memory) | 2-4 hours (memory) | needs the items kept from earlier; ends at a goal that looks out of reach |

**Unit 1 for our build**: the opening at a small country home, its lane and a village pub, about 6 text rooms, about 60 minutes.

## 5. Everything with AI

There is no combat and no pathfinding AI; the other beings act on scripts and on your verbs. Replacements are our own invented characters; the original's cast stays unrecorded.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Narrator | Answers every input; chooses a witty line per refused verb; sometimes lies about the room or an object; commentary on repeated failures. | Our own narrator voice, new text |
| A2 | The look-up Guide | Reacts to a topic word: returns one of many fixed paragraphs, some hint-bearing; a topic you have not met returns a polite blank; footnotes by number. | Our own book called a "pocket almanac", own entries |
| A3 | Companion character (friendly, fast talking) | Follows a fixed script that advances when you take certain actions; reacts to being given or shown items; does not follow you into places. | `h_explorer`, new lines |
| A4 | Hostile bureaucratic crew | Advance a countdown each turn; each turn they act without you; if their goal completes before you stop them, the situation ends. | `robot_guard` group, new dialogue |
| A5 | Depressed machine character | Appears after a trigger; follows you; carries out a request only when given an item of the right kind; refuses or complains otherwise. | `wheel_sentry`, new lines |
| A6 | Dispenser machine | Replies to a precise ordered list of actions with a state change each; resets or jams on a wrong step; has a turn limit. | `vending_machine` prop, new routine |
| A7 | Animal that reacts to items | Changes behaviour when given food or left alone; the effect shows many scenes later. | `goat`, new rules |
| A8 | Hostile talker (reads poetry) | Performs a long script that harms you each turn; stopped only by one of a few responses the player must find. | `s_gent`, new script |
| A9 | Other playable viewpoint characters | Pre-scripted actors during the swap; they do not run when you do not control them. | `h_survivor`, `s_astro`, new goals |
| A10 | Computer with a crude personality | Replies to short prompts with stock lines and sometimes a hint. | `s_robot`, new lines |
| A11 | Time-based traps | Fall into a failure at a set turn count unless a prior action was done. | Scripted timers, no model |
| A12 | Random event rolls | A short roll chooses one of several outcomes for a puzzle. | Data table, no model |

Behaviour patterns (kinds): scripted follower (A3, A5, A9), countdown antagonist (A4, A8, A11), reactive machine (A2, A6, A10), item-triggered animal (A7), narrator (A1), random picker (A12).

## 6. Goals and achievements

- **Goal**: get through every scene to the final place with the needed items intact (several early items are required).
- **Win**: the final place is reached with those items.
- **Lose**: stuck unwinnably (silent), or dying (returns you to a safe place).

**Unit 1 must-complete** (each one a check can tell is done):
- Get out of bed and out of the house (the player is in the garden room).
- Get through the opening timed scene before its turn count runs out (flag set).
- Reach the village pub and carry out the exchange there (the needed item is carried).
- Leave the planet in time, with the unit's needed item still carried.

Achievement kinds (our words): first command understood; first item carried; opening a container; first death; reading a book entry; reading a footnote; first thing combined from two others; solving a timed machine puzzle; solving a lateral-guess puzzle; giving an item to a non-player character; reading the almanac ten times; finishing a viewpoint swap; finding a hidden property; being lied to and catching it; solving a hidden-dependency puzzle; completing the game in under 300 turns; completing it without dying; finding every almanac topic; a run without using a saved game; discovering the early silent trap.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, the novel's characters (hero, companion, robot, president, crew), races, planets, ships, the Guide as a named book | our own comedy-of-misfortune setting, own names; `library/titles/` records |
| The story, the opening, every room, every puzzle chain, every joke, every almanac entry and footnote | new rooms and puzzles of the same KINDS (section 2 rows 11, 13, 22-25) |
| The towel, the fish, the fluff, the sunglasses, the button, the tea, the tool request and all named objects | our own object set, generic words |
| The phrases the player must guess, the text of poetry | invented phrases |
| The narrator's voice and lines | new voice |

Not allowed for the building agent: any text from the game or the novel, any character name or object name, any room sequence, any puzzle solution, the feelies, the cover look.

## 8. Match against what we already have

Base: screen mode (ui_hud_and_screen_mode) with the conversation system's visual-novel mode (full-screen text box, choices, flag and item conditions), the one flag store, HUD widgets and save slots. Still missing: a text input box and keyboard text entry (controls are named keys), a dictionary or parser, and a loop that advances by typed turns. A text adventure on the TV is a new parser base on top of these.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Typed sentence input | `hud.cpp` text drawing; keys are actions, not text | 5 | Needs a text entry line, key events to characters |
| 2 Compound input | none | 0 | Parser feature |
| 3 Pronouns and repeat | none | 0 | Parser feature |
| 4 Dictionary | none | 0 | Word list data |
| 5 Movement verbs | `game.cpp _move` (walking) | 5 | Map graph and compass step |
| 6 Look and examine | text label HUD | 10 | Text strings per room and item |
| 7 Inventory | pack bag in screen mode (carry-weight only in extras_a, not wired) | 50 | Text list view of the pack |
| 8 Taking, dropping, putting | pack `give` / `take` ui actions | 40 | Verb-driven; things in rooms new |
| 9 Containers and surfaces | chests (27 slots) | 30 | Nested container records |
| 10 Turn counter | HUD widget counter, ui `add` | 20 | Counter on each story command |
| 11 Timed events | trigger `counter` `at_least` and flags | 30 | Count turns, not seconds |
| 12 Dying and restart | continue points, `Progress::died` | 50 | Safe room as the continue point |
| 13 Unwinnable states | one flag store | 30 | Flags only; design burden |
| 14 Save and restore | save slots, rule `anywhere` | 50 | Flags and pack in a slot; screen mode untested |
| 15 Reference book | none | 0 | Topic table and lookup |
| 16 Footnotes | none | 0 | Number notes |
| 17 Lying narrator | none | 0 | Per-state line tables |
| 18 Undescribed properties | none | 0 | Data flags per object |
| 19 Abstract inventory items | none | 0 | Items with no body |
| 20 Several playable characters | streamer kit actors | 5 | State swap of current actor and inventory |
| 21 Vignette order variation | `next` chain | 15 | Shuffled scene list |
| 22 Hidden dependency | one flag store, kept in slots | 60 | Long-lived flags read many scenes later |
| 23 Lateral guess puzzles | none | 0 | String matching puzzle |
| 24 Randomised puzzles | seeded picks in other bases (board, loot) | 30 | Seeded pick per play |
| 25 Timing traps | none | 0 | Counters on pickups |
| 26 Hint system | none | 0 | Optional hint line table |
| 27 Dense small map | fixed level `items` | 10 | A graph of 31 text rooms; not 3D |
| 28 Feelies | none | 0 | Printed extras; a menu image |
| 29 Status line | HUD widget `label` | 70 | Place and turn count line |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Narrator | conversation `lines` with `if` / `else` | 30 | Per-state line tables; refusal lines new |
| A2 Look-up book | conversation choices as topics | 30 | Typed topic look-up new |
| A3 Companion | conversation person, `on` events, item conditions | 40 | Script steps by flags |
| A4 Hostile crew | hostile creature | 5 | Countdown, not chase |
| A5 Machine follower | pet follow (`_pet`) | 20 | Follow plus item-gated action |
| A6 Dispenser | none | 0 | Step sequence state |
| A7 Item-reactive animal | taming with food (`feed`) | 35 | Reaction flags |
| A8 Hostile talker | none | 0 | Script and countermeasure |
| A9 Viewpoint characters | none | 0 | Actor swap |
| A10 Computer | conversation person with stock lines | 60 | Lines and a hint line |
| A11 Time traps | trigger counter and flag rules | 30 | Turn counts instead of seconds |
| A12 Random rolls | spawn random picks | 15 | Table roll |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| L1 31 text rooms | none | 5 | Data graph |
| L2 Linked vignettes | level chain `next`, flags | 30 | Scene list |
| L3 One-way and illogical links | none | 0 | Edge data |
| L4 Pacing with one hard spike | none | 0 | Design |
| L5 Text-on-dark screen | visual-novel mode `bg` colour, text box | 60 | Full-screen text page with the genre font |
| L6 Achievements | `achievements.cpp` | 55 | Data list; counters for commands |
| L7 Auto-player | bots know no text | 0 | A scripted solution walker |
| L8 Five units in play order (units table) | level chain `next`, flags | 30 | One record per unit, the opening first |

Counts: mechanics 29, AI 12, features 8 = 49 rows. At 80 or more: 0 of 49 (0%). Highest: status line 70, text screen 60, hidden dependency 60, computer 60, achievements 55.

## 9. To build (everything under 80)

Code (order by what each unblocks):
1. A text base: full-screen text page, a line input with keyboard characters, a command history, and a loop that advances only on turns (lifts M1, M10, L5, M29).
2. The parser: dictionary, verb-noun-preposition-noun grammar, compound commands, pronouns, repeat, "all", error lines (M2-M5, M17).
3. The world model: rooms as a graph, objects with flags, containers, carrying, lookup tables for descriptions (M6-M9, M18-M19, L1-L3, M27).
4. State machinery: turn counter, timers, hidden flags, random rolls, silent-trap bookkeeping, death and restart, save and restore (M11-M14, M21-M25, A11, A12).
5. Non-player scripts: followers, countdown antagonists, item-reactive animals, a dispenser step machine, a topic-lookup book with footnotes (A1-A10, M15-M16).
6. A scripted auto-player that follows a solution list and a check that proves the game is winnable (L7).

Model / art:
- A text screen design in the genre font, with a status line; no 3D models needed (optional TV picture of room props from the prop list).
- picture wanted: a TV-sized text page with a status line and an input cursor, for font size and line length at 276 x 191.

## 10. Not verified

Looked up: Wikipedia game page (parser form, turn counter rule, turn-limited puzzles, Babel-style failure making the game unwinnable, feelies, Solid Gold hints, later graphic editions); IFWiki (footnotes, lying, several viewpoint characters, undroppable item, release versions, 15 hours); a history-blog design essay (31 rooms, puzzle kinds, narrator voice, death returns you to a safe place, vignette order); Wikipedia Infocom, Z-machine and text adventure pages (sentence parsing, Z-code, Quetzal saves, compound input).

From memory, not confirmed: the exact special commands (oops, again, all, but, "go to"), six-letter dictionary truncation, inventory weight limit, undo in this release, the status line content, practised run length, the extent of random outcomes. The Infocom difficulty rating appears in a search summary as "Standard" and is left out of the table. No scoring system was found for this game and none is assumed.

Owner decisions: the game's trademark is its unfair, lying narrator and silent traps; the mechanics are kept, the voice must be wholly new.
Our project: read only WHAT_WE_HAVE; the engine has no text entry (not checked in code).
- Deepen pass 30 Nov 2026: no new web lookup (the unit order and kinds of place come from the play order already recorded in the essay and IFWiki notes above). New (memory): every unit's room count and minutes, the kinds of place of units 1-5. Section 2 names tagged with catalogue words. Rescored 17 rows against WHAT_WE_HAVE's conversation system, flag store, HUD widgets, save slots, triggers and pack (7, 8, 10-14, 22, 24, 29, A1-A3, A10, A11, L2, L5); share at 80+ stays 0% (0% -> 0%); added L8; section 8 base line corrected.
