# Breakdown: Grim Fandango (1998, the original release; only its kinds of puzzles and its inventory system)

Facts looked up on Wikipedia (Grim Fandango article, first half), and web-search summaries of MobyGames, reviews and
the published puzzle design document's blog post. Our side comes from `library/titles/WHAT_WE_HAVE.md`. Anything
marked "(memory)" is not confirmed. The original's puzzles, story and dialogue are deliberately not recorded.

## 1. Core idea

A third-person point-and-wander adventure. You move one character through a chain of pre-drawn rooms, talk to people,
collect objects and use them on things in the world to open the way on. There is no death and no dead end. What
cannot be removed: a carried-object inventory, objects used on the scenery or on people, and puzzles that block a
route until solved. Without those it is a walking tour.

## 2. Mechanics

**Camera and view**
- **Fixed camera per room**: pre-rendered static backgrounds with 3D characters on top (Wikipedia, GrimE engine); cuts between angles.
- **Tank-style movement (fixed camera)**: forward and turn keys, not camera-relative; the remaster adds mouse and point-and-click (Wikipedia).

**Interaction**
- **Look-at hints (things worth a look)**: no hover labels; the hero turns his head toward points of interest as he passes (Wikipedia).
- **Use and talk (interact use)**: examine, pick up, use, talk (memory); a context action on the thing in front.
- **No HUD (new mechanic)** at all (Wikipedia).

**Inventory**
- **Coat inventory**: carried items are shown by the hero pulling each one out of his coat; you cycle through them (Wikipedia, search summary).
- **No combining in the inventory**: reviews say items are not combined with each other in the inventory; the few combinations happen out in the world (search summary).
- **Capacity (inventory)**: no weight and no slot limit stated (memory).

**Puzzle kinds (not the puzzles)**
- **Item on world (use item on)**: the right carried object used on a prop, door or machine (Wikipedia: combine objects with items, scenery or characters).
- **Item on person (use item on)**: give or use something on a character.
- **Conversation hints and gates (dialogue choices)**: talking trees give hints and unlock plot (Wikipedia).
- **Machinery puzzles (switches)**: levers, valves, elevators, timed sequences; reviews say these outnumber classic inventory puzzles (search summary).
- **Pattern recognition and interlocking chains (new mechanic)**: puzzles tied to each other and the story (search summary).
- **Fetch chains (quests)**: get A to get B to reach C (memory).
- **No fail state (new mechanic)**: the player cannot die or reach an unwinnable state (Wikipedia).

**More mechanics**
- **Input schemes (click to move)**: keyboard, joystick or gamepad in the original; the remaster adds mouse point-and-click and analog stick (Wikipedia).
- **Item combined with item, scenery or person (combine items)**: the page says items are combined with other items, scenery or characters; reviews add that inventory-to-inventory combining is rare (conflict kept; most uses happen in the world).
- **Look-at head turn doubles as an examine hint**: the head turn when passing something tells you it is usable (Wikipedia).
- **Head and body move apart (new mechanic)**: the head turns on its own while the body walks or talks; dialogue lines sync to body and arm motion (Wikipedia).
- **Branching dialogue trees**: pick a line from a list; some lines give clues, some unlock plot; lines once used may disappear (memory for the last part).
- **Camera cuts by room zone (fixed camera)**: each room has several fixed camera angles and the view cuts when you pass a boundary (Wikipedia: only the background needs re-rendering).
- **Doors and exits (keys and doors)**: walking into an exit loads the next room; some exits need an object or a flag (memory).
- **Elevators and lifts (moving platforms)**: a machine with a call button and a travel time; reviews single them out as awkward (Wikipedia).
- **Vehicles as progression (enter vehicle)**: foot travel is too slow, so a car, a ship, a train and a fuel-powered cart each open a new area by being obtained and used (Wikipedia; our design keeps the idea: transport is a gate).
- **Timed set piece (scripted triggers)**: one sequence depends on keeping up high speed to revive a character; the rest of the game has no timers (Wikipedia).
- **Pre-rendered cutscenes**: long sequences play when a chain ends, in the game's look (Wikipedia).
- **Inventory as a carried set**: items are drawn one at a time, cycling forward and back; the held item is the one used (memory).
- **Object states (level flags)**: props change after use (door open, valve turned, switch flipped) and stay changed (memory).
- **Hot spot interaction (interact use)**: a thing is used by standing close and pressing the action key; no cursor (memory).
- **Hints (new mechanic)**: none in game; reviewers asked for them (Wikipedia).
- **No auto-save in the remaster (save load)**; the original saved by player choice (memory).

**Structure and saving**
- **Four years (level based)**: the game has four acts, called years; each year holds several branching non-linear puzzle paths all of which must be solved before the next year starts (Wikipedia).
- **Saving (save slots)**: save anywhere (memory).

## 3. Themes and features

- Tone: film-noir comedy, a stylised afterlife (not copied; we use a plain different setting).
- Presentation: stylised 3D figures over painted rooms; long cut scenes pre-rendered (Wikipedia).
- Criticism worth designing around: a steep learning curve, awkward camera angles, awkward elevators, obtuse puzzles, no hint system, slow room-to-room movement (Wikipedia).

## 4. Level layout and count

- **Layout style**: a chain of small rooms and a few larger hubs, connected by doors and travel points; one room visible at a time (memory).
- **Count**: four acts (Wikipedia). Room count per act: dozens (memory, unconfirmed).
- **Pacing**: each act is a set of parallel puzzle paths that all must be finished (Wikipedia), then a gate to the next act.
- **Run length**: about 10 to 15 hours (memory).

**Units in play order** (the original's own units, the four years; sources in section 10; kinds of place from memory):

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Year 1: a city travel office (an office interior) and the city streets round it, then a forest of the dead | about 10-15 rooms (memory) | about 2-3 hours (memory) | tank movement, fixed cameras, talking, the coat inventory, item on person and on machine, the first transport gate |
| 2 | Year 2: a port town by the sea, with a club, docks and a harbour | the biggest year, about 20-30 rooms (memory) | about 4-5 hours (memory) | several parallel puzzle paths, workers and doorkeepers, machinery puzzles, the ship as the next gate |
| 3 | Year 3: at sea on a ship, the sea floor and the edge of the world | about 10 rooms (memory) | about 2 hours (memory) | an underwater walk, a lift and chain puzzles |
| 4 | Year 4: the far city and its train station, then the ending | about 10 rooms (memory) | about 2-3 hours (memory) | the last chains, the closing cut scenes |

**Unit 1 for our build**: year 1's first part, an office interior and two or three city street rooms, about 6 rooms, about 45 minutes.

## 5. Everything with AI

Characters here are only the kinds that matter to puzzles: they talk, give items, and block. We do not copy any named character.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Gatekeeper characters | Stand in the way and give way only after a puzzle step; stationary, talk on use | `s_knight` as "gate warden", fixed in place |
| E2 | Hint givers | Talk and give clues through a conversation tree (Wikipedia) | `s_wizard`, `s_granny` as "advice figures" |
| E3 | Swap characters | Hand over or take an item for another item (memory) | `h_farmer`; trade list like `village.json` |
| E4 | Walk-through crowds and ambience | Idle figures that react to the hero's head turn (memory) | `villager` models on day schedule |
| E5 | Machines that act as puzzle pieces | Elevators, switches and timers that change state on use | `lever`, `pressure_plate`, `door_dungeon` props |
| E6 | Hostile figures | None needed: no death (Wikipedia) | not applicable |
| E7 | Rival and trap-setter characters (confirmed they set traps and block progress) | Stand in set places; change a prop or door to a blocked state after a story step; step aside when a flag is set (memory) | **Rival warden** [`s_gent`] who closes a door after step 2 and opens when flag set |
| E8 | Service workers with jobs (vehicle repair, drink service) | Stand at a post and speak when used; some give an item or refuse; react to a held item (Wikipedia for the jobs; behaviours memory) | **Bench workers** [`s_worker`, `s_chef`] at posts; swap or refuse by item |
| E9 | Drivers and transport characters | Stay by their vehicle; carry the hero to the next area once a condition is met (memory) | **Cart driver** [`h_driver`] beside a `cart`; leaves when you hold the right object |
| E10 | A character who must be revived by a timed drive | Passive, becomes active after the timed sequence is passed (Wikipedia) | **Sleeper** [`s_cosy`] lying down; wakes when a timed run ends |
| E11 | Doorkeepers and bouncers | Stand at a door; ask for an item or a word; let you in on success | **Door sentry** [`s_strong`] reacts by held item |
| E12 | Passive background figures in a crowd | Walk on loops, turn to look at the hero (memory) | **Idle figures** [`h_civilian`, `s_granny`] on a loop |
| E13 | Animated props that act as characters (machines with a head or face) | Have a short talk or sound; state changes on use | **Talking lever** [`lever` with `signpost`] a prop with a line |
| E14 | A villain's helper at a distance | Appears at set scenes as a threat; no chase, no death | **Shadow clerk** [`s_ninja`] shown in cut scenes only |

## 6. Goals and achievements

- **Goal**: reach the end by solving every puzzle path in each of the four acts.
- **Win**: the last act's last chain is solved and the ending plays.
- **Lose**: none; there is no death and no dead end (Wikipedia).

**Unit 1 must-complete** (each one a check can tell is done):
- Talk to the first hint giver (a talk event).
- Use a carried item on a person to get a new item.
- Work a machine in the office (its flag set).
- Leave the office area through the gated exit to the city streets.

- Achievement kinds (our words): finish an act; finish all four; solve a puzzle on the first try; solve with fewest items carried; use every kind of puzzle once; talk to every figure once; find a hidden item; find all hint-givers; clear an act without asking for a hint; trade three times; solve two paths in one room visit; use a carried item on a person; use one on a machine; get through a gate warden; walk every room of an act; finish under five hours; finish an act in a different order; discover a secret room; carry the most items at once.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name, logo, hero, all characters, setting of the afterlife | Our own title, hero and setting (a kit actor from `h_*`/`s_*`) |
| Every puzzle, room and chain, the puzzle design document's contents | Our own puzzle chains, built from the kinds above, in new rooms |
| Story, dialogue, jokes, voice | New writing |
| Music and sounds | Our own sound ids |
| Pre-rendered look | Our PS1 renderer look |

Not-allowed list for a building agent: any specific puzzle or chain of the original, its characters, rooms,
dialogue, story, and the coat-pulling animation as drawn.

## 8. Match against what we already have

Base: the walking sim fixed level with fixed camera zones and tank walking (fixed_and_bank_cameras), the conversation
system (dialogue_and_choices), the pack bag, level pieces (flag doors, switches, lifts, exits), the trigger table and
cutscenes, quests and save slots. Missing: the coat-pull item view, item-on-item combines and the act gate check.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Fixed room camera with 3D figures | fixed camera zones (`cams`: views, zones, tracking corner cameras) | 90 | Painted backgrounds become low-poly rooms |
| M2 Tank-style movement | fixed cameras `"move": "tank"` (A / D turn, W forward, S backs) | 90 | As is |
| M3 Hero turns head toward interest | `core/actor.cpp` looking head | 60 | Aim head at a point of interest |
| M4 Examine, pick up, use, talk actions | key table `use` E (nearest answers), conversations, pack | 60 | Examine and pick up as one context action |
| M5 Carried inventory | pack bag (walking sim) with key items | 70 | Coat-pull view new |
| M6 Cycle through items by a view | sandbox hotbar and mouse wheel | 60 | A cycling view of the bag; new animation |
| M7 Use item on world prop | level pieces key doors; conversation `need item:` | 50 | Item-on-prop table |
| M8 Use item on a person | conversations `need item:<id>`, `take` and `give` effects | 80 | Per-item reaction lines |
| M9 Conversation trees giving hints | conversations: lines, choices, flags, barks | 90 | As is |
| M10 Machinery puzzles | level pieces `switch`, `plate`, `lift`, flags | 60 | Valves and timed sequences |
| M11 Interlocking chains and gates | one flag store, flag doors, quests with `needs` | 70 | Flags that open exits |
| M12 No death and no dead end | walking sim has no death | 70 | Add checks for stuck states |
| M13 Act structure with several parallel paths | quests: main quests with stages and `needs`, level chain | 60 | Act gate when every path is done |
| M14 No HUD | walking sim has one text label | 90 | Already almost nothing on screen |
| M15 Saving anywhere | save slots, rule `anywhere` | 80 | As is |
| M16 Input schemes | keyboard + mouse; cursor base click-to-move | 50 | No gamepad |
| M17 Item on item | sandbox crafting grid | 30 | Few world combines, data |
| M18 Head turn as hint | actor looking head | 60 | Same as M3 |
| M19 Head and body apart | `core/actor.cpp` looking head, two-bone IK | 70 | Add talk sync |
| M20 Branching dialogue trees | conversations `choices` with `if` and `go` | 90 | As is |
| M21 Camera cuts by room zone | fixed camera `zones` (trigger rules that cut) | 90 | As is |
| M22 Doors and exits with flags | level pieces `door` with `flag`, `exit` with its own `next` | 80 | As is |
| M23 Elevators | level pieces `lift` (ride platform up 3 m) | 80 | Call button and travel time |
| M24 Vehicles as progression | vehicle mover; flag doors | 50 | Transport gate by record |
| M25 One timed set piece | HUD timer, quick-time events | 50 | Countdown and speed |
| M26 Pre-rendered cutscenes | cutscenes: scripted camera, fade, say, skip | 70 | No clips per beat |
| M27 Held item cycled | hotbar wheel | 55 | Same as M6 |
| M28 Prop states stay changed | level pieces flags kept by Progress and slots | 80 | As is |
| M29 Hot-spot interaction by proximity | key table `use`: the nearest thing answers | 70 | Prop table |
| M30 No hints | none (nothing to do) | 90 | Nothing to build; consider optional hint |
| M31 Save choice | save slots | 80 | As M15 |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Gatekeepers | conversation person + flag door | 60 | Step aside on a flag |
| E2 Hint givers | conversations | 80 | Lines in our words |
| E3 Swap characters | conversations `give` / `take` items | 80 | Item-for-item swap data |
| E4 Ambient figures | residents with schedules (npc_life_sim) | 70 | Idle and turn |
| E5 Machines | level pieces switches, plates, lifts | 60 | Switch logic |
| E6 Hostile figures | not needed | 100 | Score for "none needed" |
| E7 Rival trap-setters | triggers set flags; flag doors | 50 | Flag-driven prop change |
| E8 Service workers | conversation people with item conditions | 70 | Post and swap |
| E9 Drivers | conversation + vehicle mover | 30 | With M24 |
| E10 Revive character | trigger on a flag | 30 | Wake on flag |
| E11 Doorkeepers | conversation `need item:` + flag door | 70 | Item-check at door |
| E12 Crowd figures | villager schedule | 60 | Loops |
| E13 Talking props | conversation person on any `glb` model | 50 | Line on use |
| E14 Cutscene-only threats | cutscenes | 50 | Scripted entry |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Chain of small rooms | fixed levels, exits with `next`, level chain | 60 | Records plus doors that load next room |
| F2 Four acts | level chain, quests | 50 | Act gating |
| F3 Many puzzle paths per act | none | 10 | Content authoring |
| F4 Tone and style | PS1 look | 40 | New writing |
| F5 Four years in play order (units table) | level chain, quests | 50 | Year 1's office first |

Counts: mechanics 31 rows, AI 14 rows, features 5 rows, total 50. At 80 or more: 16 of 50 (32%) (M1, M2, M8, M9, M14, M15, M20, M21, M22, M23, M28, M30, M31, E2, E3, E6).

## 9. To build (everything under 80)

**Code**
1. Item use on props and scenery on top of level pieces and conversations (M7, M10, M11, E1, E5, F3; item on person is M8 at 80).
2. (Fixed-room cameras and tank movement exist: M1, M2 at 90.)
3. (Dialogue exists: M9, E2 at 80-90.)
4. The coat-pull cycle view of the pack (M5, M6; saves are M15 at 80).
5. Act structure with required-path checks (M13, F2).
6. Item-for-item swap data (E3).
7. Prop state table saved in flags; flag-gated doors and doorkeepers (M22, M28, E7, E11).
8. Per-zone fixed cameras, elevator platform, transport gates, one countdown (M21, M23, M24, M25, E9, E10).

**Model / art**
- Props for puzzle machines beyond lever and pressure plate (new models).
- Coat-pull inventory animation (new clip). picture wanted: how a held item is shown when cycling the bag.

## 10. Not verified

- Looked up: tank controls, no HUD, head-turn hints, coat inventory, no death, four years of branching puzzles, engine, release date (Wikipedia, first half only); no combining in inventory, machinery-heavy puzzles (search summaries of reviews).
- Deepening pass: Wikipedia again (first 100k characters: controls, remaster changes, helper and obstacle kinds, vehicles as progression, timed sequence, engine, no auto-save in the remaster). Rows E7-E14 describe behaviour kinds mostly from memory, replacements invented; no named character, vehicle or sequence is recorded.
- Not read: the second half of the Wikipedia article; the puzzle design document itself (deliberately; its puzzles must not be copied).
- Still from memory: interaction verbs, capacity, save, room counts, run length, character kinds.
- Our project facts come from WHAT_WE_HAVE only.
- E6 scored 100 because nothing is needed; flagged as not a real match.
- Deepen pass 30 Nov 2026: no new web lookup. New (memory): the kind of place of each year (an office and city, a port town, a ship and the sea floor, a far city), rooms and hours per year. Section 2 names tagged with catalogue words. Rescored 39 rows against WHAT_WE_HAVE's fixed camera zones and tank walk, conversation system, pack, level pieces, triggers, cutscenes, quests, residents and save slots; 6% -> 32%; added F5; section 8 base line and section 9 items 1-4 corrected.
