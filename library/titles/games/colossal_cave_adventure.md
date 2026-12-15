# Breakdown: Colossal Cave Adventure (1976-77, the 350-point text adventure)

Facts looked up on Wikipedia (the game article), a Debian manual page for a port, two walkthrough sites (rickadams.org,
naguide via a search summary); the rest marked "(memory)". Our side comes from `library/titles/WHAT_WE_HAVE.md`.

## 1. Core idea

You type short commands to move through an underground cave described only in words, pick things up, solve locked-door
and creature puzzles, and carry treasure back to a starting building for points. The feel is solitary, dry and
curious, with a map in your head. Cannot be removed: the typed two-word command, the room-to-room map you build yourself,
items that unlock places, a limited light, a few wandering threats, and a maximum score to chase.

## 2. Mechanics

Parser and text
- **Two-word commands**: one verb plus one noun, or one word alone (Wikipedia). Replaced here by the same typed line.
- **Short words**: the original read only the first five letters of each word (Debian manual); ours keeps that rule as a tolerance, not a limit.
- **Vocabulary**: 193 words in the first version and 293 in the 1977 version (Wikipedia).
- **Room text**: a long description the first time, a short one afterward; a "look" command repeats it (memory).
- **Typed input**: a prompt and a line of text; no mouse needed.

Movement and map
- **Compass movement**: north, south, east, west, up, down, in, out and diagonals (memory).
- **Map size**: about 140 locations in the 1977 version, 66 in the first one (Wikipedia).
- **One-way and odd passages**: some exits do not lead back; some passages sometimes return you to the room you just left (rickadams walkthrough).
- **Mazes**: ten identical-looking maze room descriptions (Wikipedia) plus dead ends; players drop items to mark them.
- **Magic words**: spoken words that jump to far rooms and work only in certain places (memory).

Items and score
- **Inventory limit**: 7 items at once (rickadams walkthrough).
- **Objects**: 53 in the 1977 version (Wikipedia).
- **Treasures**: 15, from 5 in the first version plus 10 added (Wikipedia); each gives points when picked up and more when put back in the starting building (naguide summary).
- **Score**: 350 maximum in the 1977 version (Wikipedia); examples in the naguide summary: points for starting, for living until the "closing soon" warning, for living until the cave shuts, and for the last blast.
- **Score titles**: a rank name for each score band (memory).

Light and danger
- **Lamp**: a lamp with a limited charge; when it runs out you must stop or go dark (rickadams walkthrough). Default life is 330 turns (a port's source and a blog on the game).
- **Darkness**: moving in the dark risks a fatal fall (a blog on the game).
- **Death and revival**: each death costs 10 points; a limited number of revivals returns you (a port's source; the count is not confirmed, the port allows up to five) (memory).
- **Hints**: asking for hints costs points (a port's source).

Puzzles and gating
- **Key and tool gates**: keys, rods, an axe, a lamp and a bottle open or pass things.
- **Liquids**: a bottle holds water or oil; they open a rusty door and a plant.
- **Creature puzzles**: a caged bird, a bear to feed and chain, a dragon to kill, a snake and a troll to pass (rickadams: bird, bear, dragon; a port's source: a released bird drives the snake off, the troll lets you across once paid a toll).
- **Plants and growth** (memory), **boat-less river crossings** (memory).

World events
- **Dwarves**: wander in from the second part of the game, throw axes at you (rickadams: the first one throws an axe, the rest must be dealt with); five in total plus the pirate as a sixth (a port's source).
- **Pirate**: steals your treasure once you enter the maze (rickadams) and carries it to a chest.
- **Cave closing**: after the treasures are in, the cave announces it will close; you must reach a final room and finish there (rickadams, naguide). A port's source: about 30 turns inside the cave after the last treasure is in, then a 50-turn countdown (reset to 15 if you try to leave).
- **Save and restore**: save to a name and load later (Debian manual).

## 3. Themes and features

- **Underground exploration**: caves with echoes, streams, pits and a hidden second area.
- **Dry wit**: mock-serious replies and in-jokes in the text.
- **Modes**: the 350-point game; the first part ends around point 276 in the standard route (rickadams); later versions have more points and are not covered.
- **Reply set**: stock replies for impossible actions, so the game feels aware of the player.

## 4. Level layout and count

- **One connected cave graph** of roughly 140 rooms; a starting building above, a cave mouth, upper galleries, a middle section with the creatures, a maze, a deep section, a final repository room (counts from Wikipedia).
- **Rules**: rooms connect by compass exits, some one-way; about 10 are maze rooms; the map is not drawn on screen.
- **Gating**: early rooms are open; the lamp, keys, a rod, a bottle and creature tasks open deeper rooms; no linear order but 15 treasures spread across sections.
- **Pacing**: a first hour of exploring, then focused collecting, then the closing sequence; a run takes 1-4 hours the first time and about 15 minutes with a known route.
- **Our version**: about 140 rooms with the same style: one hub, one maze of 10 look-alike rooms, one-way chutes, locked doors and creature blocks; no copy of the original map or text.

## 5. Everything with AI

The cave has no fighting system; its creatures follow fixed rules. Replacements keep the rules and change the form.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Dwarves (several) | Appear after the first part, wander into your room by chance, throw an axe at distance (hits sometimes), can be killed by your thrown axe; the first one always appears early; each carries a pick | **Burrow imps** [`imp`] throw small knives |
| A2 | Pirate (one) | Appears after the maze; takes treasures you carry and hides them in a chest; leaves a message; can be followed to the chest | **Magpie thief** [`bird`] steals shiny items and nests them |
| A3 | Dragon (one) | Sits on a rug in a room; blocks the way; killed by a direct attack; leaves its rug | **Cinder gator** [`sewer_gator`] on a mat |
| A4 | Snake (one) | Blocks a passage; leaves when a bird is released near it (a port's source) | **Pit scorpion** [`scorpion`] |
| A5 | Troll (one) | Blocks a bridge; wants a treasure as toll; lets you cross once paid (a port's source) | **Bridge golem** [`stone_golem`] |
| A6 | Bear (one) | Chained; must be fed, then unchained; follows you and breaks a chasm barrier; scares other things (rickadams) | **Boar** [`boar`] |
| A7 | Bird (one) | Caged by you; scared by a rod unless caged; frees you of the snake; can be freed again (rickadams) | **Glass wren** [`snow_slider`] |

## 6. Goals and achievements

- **Goals**: collect all 15 treasures and deposit them for the 350-point maximum; survive until the cave closes; reach the final room. Lose: too many deaths. No story beyond that.
- Achievement kinds (our words): first treasure; first deposit; light the lamp; pass the first creature; find the maze; map the maze; first dwarf met; first dwarf slain; survive the pirate; recover a stolen item; free the caged bird; feed and free the bear; kill the dragon; cross the bridge; cross the river; reach 100 points; reach the first section end; all treasures deposited; survive the closing warning; reach the final room; finish with a perfect score; finish without a death; finish under 1,000 turns.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The game's name and the word "adventure" as a genre label in menus | Our own title; `library/prompts.json` |
| The magic words (the nonsense incantations) | Our own spoken words, e.g. made-up |
| Every room name, description and joke line | Our own text for our own rooms |
| The treasure list and object names | Our own list of 15 shiny things |
| The creature and character names and their lines | Section 5 names |
| The score ranks and their titles | Our own rank names |
| The map's shape (room positions, which exit leads where) | A newly drawn graph with the same counts and gating style |
| Stock replies | Our own replies |

Not allowed: the original title, words, text, map, treasure list and replies.

## 8. Match against what we already have

Base: neither base fits: a text adventure is a typed-command game with no 3D view. The **walking sim** supplies a text label on the TV picture and a fixed level; the **block sandbox** supplies an inventory and creature AI. Neither accepts typed text.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Two-word parser | none (keys only; no text entry) | 0 | New text line input |
| M2 Short-word tolerance and vocabulary | none | 0 | Word table data |
| M3 Room text, long and short | HUD text label, one centred block | 25 | Show text, scrolling is new |
| M4 Typed input | none | 0 | New |
| M5 Compass movement | walking, no map | 10 | Move between room records |
| M6 Map of 140 rooms | fixed level record | 15 | New graph data |
| M7 One-way and odd passages | none | 0 | Data flags |
| M8 Maze rooms | none | 0 | Ten look-alike records |
| M9 Magic words | none | 0 | New |
| M10 Inventory of 7 | 36-slot bag | 40 | Cap changes |
| M11 Objects 53 | `items.json` | 40 | New item data |
| M12 15 treasures | pickup models: `coin`, `gem`, `treasure_chest` | 30 | Models exist; deposit rule is new |
| M13 Score 350 | achievements counters | 20 | New score ledger |
| M14 Score titles | none | 0 | Data |
| M15 Lamp with a charge | torches, wear bars | 30 | Light charge counter |
| M16 Darkness fall | `fall damage` | 15 | Dark rooms |
| M17 Death and revival | death and bundle at bed | 45 | Count and lose points |
| M18 Hints | none | 0 | New |
| M19 Key and tool gates | key items (`opens`) | 35 | Per-door data |
| M20 Liquids in a bottle | `pail_water` | 40 | New liquid kinds |
| M21 Creature puzzles | none | 5 | Scripted blockers |
| M22 Plants | wheat growth | 15 | Timer growth |
| M23 Dwarf wandering and throws | hostile creature, bolts | 40 | Random room spawn; text hits |
| M24 Pirate theft | none | 0 | New |
| M25 Cave closing | day clock | 15 | Timed endgame |
| M26 Save and restore | sandbox save JSON | 50 | Add room and items |
| M27 Reply set | none | 0 | Data |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Dwarves | hostile creature with bolts | 40 | Room-based, no 3D |
| A2 Pirate | none | 0 | New |
| A3 Dragon | dragon in realm | 20 | Static block with kill rule |
| A4 Snake | none | 0 | Blocker |
| A5 Troll | none | 0 | Toll rule |
| A6 Bear | taming (feed, follows) | 35 | Feed, chain, follow rules exist |
| A7 Bird | none | 0 | Carried creature |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Cave graph of 140 rooms | fixed levels | 10 | New record type |
| F2 Maze | none | 0 | Data |
| F3 Gating by items | none for doors | 10 | Gate table |
| F4 Run length 1-4 hours | none | 40 | Fits |
| F5 Text on the TV picture | 276 x 191 picture | 40 | Font small |
| F6 Treasure props | `treasure_chest`, `gem`, `coin`, `key` | 80 | Models finished |

Counts: mechanics 27, AI things 7, features 6; total 40 rows. At 80 or more: 1 of 40 (2.5%).

## 9. To build (everything under 80)

Code
1. **Typed command line and parser** (lifts M1-M5, M27): text field, word table, verb handlers.
2. **A room-graph runtime** (lifts M5-M8, F1-F3): rooms, exits, one-way flags, maze and look-alike descriptions.
3. **Item, lamp and score rules** (lifts M10-M16, M19-M20): bag cap, light charge, deposit scoring.
4. **Event rules** (lifts M17, M23-M25, A1-A7): wandering threats, theft, closing sequence, creature blockers.
5. **Save and hints** (lifts M18, M26).

Model / art
- Text-only; optional room pictures: picture wanted: small PS1 picture for each room group.
- Nothing else: pickup models exist (F6).

## 10. Not verified

- Looked up: Wikipedia (1975-77 authors, 66 and 140 locations, 193 and 293 words, 350 points, 15 treasures, 53 objects, one- or two-word commands, ten identical maze descriptions); Debian manual page for a port (5-letter words, save); rickadams walkthrough (limit 7, lamp runs out, dwarf axe, pirate in maze, bird, bear, dragon, first part ends at 276, 350 total); naguide summary (score pieces).
- Now confirmed: lamp 330 turns, fall in the dark (blog on the game and a port's source); five dwarves plus the pirate, snake driven off by a bird, troll toll, 10 points per death, hints cost points, closing countdown 30 then 50 turns (a port's source, a Python port read directly; Wikipedia and the Debian page do not cover them).
- Still from memory (marked above): revival count, magic words and where they work, compass directions, rank titles, room-text rule, plants, river crossings, exact hint costs.
- StrategyWiki refused automated reads (403).
- Our side: WHAT_WE_HAVE only; code not opened.
- Owner decision: the dwarf and pirate rules are the game's signature; the mechanics are kept and the look and names changed.
