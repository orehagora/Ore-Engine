# Breakdown: Unpacking (2021, single player; no AI opponents)

Facts came from Wikipedia, Game Developer (two articles: the story-through-objects design piece and the foley talk summary), GameRant (beginner tips) and search summaries. A GamesRadar interview page came back with only its title.
Our own facts come from `library/titles/WHAT_WE_HAVE.md` only. Edition: the 2021 game; later ports (consoles, phone) do not change the rules.

## 1. Core idea

You empty boxes into a series of homes, one room at a time, placing each belonging where it fits, and from what you hold and where it goes you read a life across many years. No words, no timer, no fail state: the game checks only that things are in a sensible place. Cannot be removed: the order in which items come out of boxes, the "where would this go" judgement with a soft check at the end, the wordless story told through objects, and the sound each item makes when handled.

## 2. Mechanics

**Camera and view**
- **Fixed top-down room view** in low-resolution pixel art, one room at a time (Game Developer: rooms drawn on a grid; Wikipedia: 35 rooms).
- **Cursor play (cursor picking)**: pick up and drop with a pointer (memory: mouse or stick).

**Handling items**
- **Take from a box (new mechanic)**: boxes sit in the room; clicking pulls the next item out; you may tip a whole box out on the floor to see everything (GameRant).
- **Carry one item (new mechanic)** at a time (memory).
- **Rotate (new mechanic)** a held item (memory).
- **Place (place furniture)** on floors, shelves, desks, beds, in cupboards, in drawers (Game Developer: grids mark where items can go on floors, shelves and cupboards).
- **Move or take back (place furniture)** an item already placed (memory).
- **Sort-of snapping (new mechanic)**: items sit on grid cells of their surface (memory).
- **Flat items on walls (place furniture)**: pictures and certificates hang on walls (Game Developer: the diploma example).

**Rules and checks**
- **Placement rule (new mechanic)**: each item has areas where it is accepted; judged by where most people would put it in a home (GameRant).
- **Check on empty (new mechanic)**: when the last box is empty the game flashes misplaced items red (GameRant, Game Developer).
- **Some items need an exact place (new mechanic)** to finish a stage (Wikipedia).
- **Deliberate traps (new mechanic)**: a window removed so a bathroom wall becomes a decoy; an item that could hang in an early home but not the last (Game Developer).
- **Items packed in the wrong room (new mechanic)** to guide the player or make completing a set memorable (Game Developer).
- **Placement strictness toggle (settings menu)**: an option lets items go anywhere (GameRant).
- **Hidden extras (new mechanic)**: surprises such as items that only have a place after you do something (memory).

**Progression**
- **Stages (levels)**: 8, each a different year across about two decades; 35 rooms in total (Wikipedia; Game Developer says about 30 were planned, 35 made).
- **Stage with several rooms (levels)**: a home may have a few rooms to unpack in sequence (Game Developer: floorplans drawn first for multi-room homes).
- **Carried belongings (new mechanic)**: the same objects reappear in later homes, giving continuity (Game Developer).
- **Player name prompt (new mechanic)**: a name can be set for the owner (search summary).

**Audio**
- **Per-item foley (new mechanic)**: pick-up and put-down sounds that differ by item and by surface (Wikipedia: over 14,000 files).
- **Softest-material-wins rule (new mechanic)**: the softer of two touching materials sets the sound (Game Developer).
- **Layered detail sounds (new mechanic)**: small extra rattles layered on generic base sounds (Game Developer).
- **Music (music and ambience)** is soft and gentle (memory).

**Saving and UI**
- **No HUD (new mechanic)**: no score, no timer, no counters (memory).
- **Progress saves between rooms (save load)** (memory).
- **Achievements** (memory).

## 3. Themes and features

- Domestic life told through belongings: school desk, hobbies, career, relationships, moves; no words or characters shown.
- Warm, calm tone; small humour; sense of time passing.
- Items as "storytelling with building blocks": simple big beats, small details for careful players (Game Developer).
- Pixel art, soft colours, quiet music, an intimate feeling of rummaging.
- Homes range from a child's bedroom to shared flats and houses (style only).
- A few hours of play (GameRant).

## 4. Level layout and count

- **Counts**: 8 stages, 35 rooms (Wikipedia).
- **Shape**: each room is a small grid with a door, a window, furniture shapes fixed in place and a few boxes; multi-room homes have a floorplan with connected rooms.
- **Connections**: stages play in fixed order; rooms in a stage open one after another.
- **Pacing**: early rooms are tiny and gentle; later rooms are busier with more objects and decoy spots; the last stage has extra rooms (Game Developer: three added).
- **Run length**: a few hours (GameRant).
- **Style**: we keep 8 stages, about 35 rooms, grid-based surfaces, a box order meant to feel meaningful; no home layout copied.

**Units in play order** (the original's own units; sources in section 10): 8 stages, each a home at a later year; the rooms per stage are memory (only the total of 35 is sourced).

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Stage 1: a child's bedroom (home interior) | 1 room, a few boxes | about 5-10 minutes (memory) | taking items out, placing on floor, shelves, bed and desk; the red check when the last box is empty |
| 2 | Stage 2: a student's single room (interior) | 1 room (memory) | about 10 minutes (memory) | wall hanging, belongings carried over from stage 1 |
| 3 | Stage 3: a flat shared with others (apartment) | about 3 rooms (memory) | about 15-20 minutes (memory) | several rooms in one stage, kitchen and bathroom surfaces, items packed in the wrong room |
| 4 | Stage 4: a partner's apartment | about 4 rooms (memory) | about 20 minutes (memory) | little free space, items that have no good place, the first decoy spots |
| 5 | Stage 5: back in a single bedroom (interior) | 1 room (memory) | about 10 minutes (memory) | a story turn told only by what is unpacked |
| 6 | Stage 6: a small apartment alone | about 4-5 rooms (memory) | about 20 minutes (memory) | more objects per room, exact-place items |
| 7 | Stage 7: a shared house | about 7-8 rooms (memory) | about 30 minutes (memory) | many rooms, a fuller kitchen, later-life belongings |
| 8 | Stage 8: a family home | about 10 rooms with the three extra (memory) | about 40-50 minutes (memory) | the most rooms and objects; a child's room |

Whole game: about 2-5 hours by different counts (search summary).

**Unit 1 for our build**: unit 1, one child's bedroom (home interior), one room with a few boxes, about 5-10 minutes.

## 5. Everything with AI

There is no enemy, ally, merchant or animal that acts. The only "AI" is the rule check.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Placement checker | After the last box is empty it tests each item against allowed areas and flashes wrong ones red; some items must be in one exact spot (Wikipedia, GameRant) | New "tidy check" over our item data |
| A2 | Story ordering ("director") | Fixed designer-made order of what comes out of each box (Game Developer) | Data file: box contents and order |
| A3 | Unseen owner | A person never shown; implied by items (Wikipedia) | No avatar; optional `h_*` preset shown in a mirror |

Behaviour patterns: 1. rule-check with soft failure; 2. scripted order.

## 6. Goals and achievements

- **Goal**: empty every box in each room, place everything acceptably, and move to the next.
- **Lose**: none.
- **Win**: finish all 8 stages.

**Unit 1 must-complete** (each one a check can tell is done):
- Take every item out of every box in the bedroom.
- Place at least one item on a shelf, one on the bed and one on the desk.
- Hang one flat item on a wall.
- Have the end check flash no item red (every item in an allowed area).
- The stage ends and the next home opens.

Achievement kinds (our words): finish the first room; finish a stage without any red items; place a set of items together; empty a whole box onto the floor; find a hidden-place item; hang a picture; shelve every book; finish with all items in an unexpected but valid spot; make a bed; put a toy where a child would; unpack in under a set time (optional); finish a stage on strict mode; finish all rooms; revisit an old object across homes; stack three plates; finish a stage with no item moved twice; fill a bookshelf; find the oddly packed item.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The unseen protagonist, her name and life story | New unseen owner; own life story |
| The eight year labels and the specific life events | Own eras and events; counts only |
| Every room's layout and furniture arrangement and the specific item list | Own rooms built from our props; style and counts only |
| The pixel art and character look | Our PS1 3D look; our props from `library/catalog` |
| The hidden-trap set (e.g. the diploma, the bathroom wall decoy) | Our own traps |
| The sound set and music | Own sound ids; none copied |
| The title | Our own name |

Not-allowed list for a building agent: no original room layout, item order, life-event or story beat, no decoy trap, no sound or music, no screenshot-matching art.

## 8. Match against what we already have

**Read first**: no base fits. The block sandbox has cursor screens (bag, crafting) and 1 m block placement in first person; the walking sim has fixed levels of `items` and a level editor that moves, turns and scales models. There is no turn-based or cursor-only play outside the sandbox screens, no surface grid, no item-judging rule. Many finished prop models exist.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Fixed room view | `cam.offset` top-down option | 40 | Fix a camera over a room |
| M2 Cursor pick-up and drop | `cursor_world_picking`: thing and grid cell under the pointer, click to select | 55 | Carrying and dropping a thing is new |
| M3 Take from a box | chest open and take | 45 | Box as a chest |
| M4 Carry one item | cursor stack | 45 | One item rule |
| M5 Rotate a held item | level editor turn drag | 30 | Rotate key |
| M6 Place on surface cells | level editor placement, block place | 25 | Surface grids |
| M7 Place in drawers, cupboards | chest slots | 35 | Hidden container |
| M8 Hang on walls | block place on faces | 20 | Wall snap |
| M9 Move or take back | mine or pick up | 40 | Pick up |
| M10 Allowed-area rule | none | 10 | Data per item |
| M11 Red flash check | none | 10 | Tint on wrong items |
| M12 Exact-spot items | `goal` position | 20 | Per item point |
| M13 Decoy traps | none | 0 | Authored |
| M14 Wrong-room packing order | data order | 20 | Data |
| M15 Strictness toggle | pause options | 50 | Option row |
| M16 8 stages, 35 rooms | level chain `next` | 35 | Chain of fixed levels |
| M17 Carried belongings between homes | none | 5 | Item carry data |
| M18 Name prompt | none | 5 | Text entry |
| M19 Per-item sounds | 54 sound ids, no per-item | 15 | Material sound table |
| M20 Softest-material rule | none | 5 | Lookup rule |
| M21 Quiet music | `music_walk` loop | 50 | Own track |
| M22 No HUD | HUD text label | 80 | Same |
| M23 Save per room | `levels.json` level reached | 60 | Extend |
| M24 Achievements | `achievements.cpp` | 70 | Data |
| M25 No fail state | walking sim has no fail | 90 | Same |
| M26 Story through objects | item data | 30 | Authoring |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Placement checker | none | 10 | New |
| A2 Scripted box order | records are data | 40 | Data |
| A3 Unseen owner | none needed | 90 | Nothing to build |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Home rooms (bedroom, kitchen, bath) | room props: `bed`, `desk`, `sofa`, `bookshelf` | 75 | Props exist |
| F2 Hundreds of small belongings | about 150 prop models | 50 | More small items |
| F3 Pixel-art look | PS1 3D look | 30 | Style differs; accept 3D |
| F4 Multi-room floorplans | none (no buildings with insides in the walking sim) | 25 | Build room sets as fixed levels |
| F5 Warm, calm mood | lights, fog tint | 65 | Tune |
| F6 Time-jump between stages | level chain | 40 | Era cards |
| F7 Units in play order: 8 homes from a child's bedroom to a family home | level chain `next`, room props | 40 | Eight fixed levels of growing room count (lifted with M16, F4) |

Counts: mechanics 26, AI things 3, features 7 = 36 rows. At 80 or more: 3 (M22, M25, A3) of 36 (8%).

## 9. To build (everything under 80)

Code:
1. **Cursor placement mode over a room** with item surfaces, rotate, pick up and drop (M1-M9, M12) unlocks the whole game.
2. **Allowed-area data and the tidy check** (M10, M11, A1, M15).
3. **Item data: box contents, order and per-item sounds** (M14, M19, M20, M26, A2).
4. **Level chain of 35 rooms with era cards** (M16, M17, F4, F6, F7).
5. Name prompt and carry-over (M17, M18).

Model / art:
- Many small belongings (books, toys, mugs, plants, clothes, gadgets, kitchenware) from the prop catalog plus new small ones; boxes in several sizes.
- Rooms from existing building pieces and room props.
- picture wanted: a top-down room grid with surface cells marked.
- picture wanted: the red "wrong place" tint on an item.

## 10. Not verified

- Looked up: Wikipedia (8 stages, 35 rooms, rules overview, 14,000 foley files, release dates), Game Developer (room-building process, 35 rooms from 30 planned, strictness change, red marking, packing order, foley rules), GameRant (red flash after the last box, option to place items anywhere).
- Still from memory: rotation controls, carry limit, drawer and cupboard handling, snapping, save rules, music style, exact item counts, hidden extras, achievements.
- Read in our project: only `WHAT_WE_HAVE.md`.
- No design numbers on total items were found; an early plan of 500 items on 15 surfaces with 10 variants was in a talk summary, not the final count.
- Owner decision flag: whether to keep a flat 2D look or accept 3D room view; accepted as 3D here.
- No page text addressed me.
- Deepen pass 30 Nov 2026: web-search summaries (store reviews, an achievement guide, a review site): whole game about 1-5 hours by different counts; one reviewer counts 6 levels, the achievement guide 8 (Wikipedia's 8 kept). New (memory): rooms per stage, every stage's minutes, what each stage adds. Rescored M2 from WHAT_WE_HAVE's `cursor_world_picking` base.
