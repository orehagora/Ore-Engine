# Breakdown: P.T. (2014, the free playable teaser)

Facts looked up on Wikipedia (the game's page), a Push Square walkthrough (13 loops and the per-loop steps) and search summaries of TV Tropes and others. Anything else is marked "(memory)". Our side comes from `library/titles/WHAT_WE_HAVE.md`.

## 1. Core idea

A first-person horror teaser set in one small house corridor that loops. Each time you reach the end door you start again, and the corridor has changed a little: darker, stranger, with a new puzzle or scare. A ghost stalks you; if she catches you the current loop restarts. You can only walk and zoom, with no weapons. The game is about dread, repetition and working out what each loop wants. What cannot be removed: the loop that returns you to the start, the changing hallway, no combat, the stalking ghost, and cryptic non-obvious triggers.

## 2. Mechanics

**Camera and view**
- **P1 First person**: eye-level view in a house (confirmed).
- **P2 Walk and zoom only**: you can move and zoom on things; no weapons or fighting (confirmed).
- **P3 Run lock (sprint)**: walking only, except one loop where running is allowed (confirmed, loop 11).

**Loop and world rules**
- **P4 The loop (time loop)**: a loop is a run from the front door to the far door; reaching it starts the next, and the hallway changes (confirmed).
- **P5 Loop count (level based)**: 13 loops in the guide I read (confirmed), with the last one a timed wait.
- **P6 Changing hallway (new mechanic)**: each loop is darker and more grotesque (confirmed).
- **P7 Locked and shutting doors (level pieces)**: the exit door locks or shuts until you do something (confirmed).

**Puzzles and triggers**
- **P8 Look-at triggers**: stare at the radio and ignore its orders; zoom a photo to find a mark; look at a cracked door (confirmed from the walkthrough, none are copied here).
- **P9 Item pick-up (pickups)**: a torch in the bathroom (confirmed); once taken the ghost follows you (search summary).
- **P10 Lock-in puzzles (scripted triggers)**: being trapped in a small room and freed by a light action (confirmed in the walkthrough, kind only).
- **P11 Waiting and time (scripted triggers)**: in the last loop time passes and you wait until a clock chimes midnight (confirmed).
- **P12 Controller signals (new mechanic)**: a button mark must be pressed on the pad, and a rumble and a microphone are used (confirmed, rumble; mic unconfirmed).
- **P13 Radio voice lines (scripted triggers)**: a radio carries news and orders; around loops 7-8 it may tell you to look behind you, which spawns a scare (search summary).

**Threat**
- **P14 Caught means loop restarts (stalker)**: no health bar (confirmed).
- **P15 Random jump scare when turning the camera sideways (jump scares)** (confirmed).

**Meta**
- **P16 Hidden ending and teaser reveal (cutscenes)**: finish the last puzzle, then a trailer plays (confirmed).
- **P17 Length (new mechanic)**: designed for at least a week of puzzling; some finished in hours (confirmed).

## 3. Themes and features

- A suburban house in the dark; family tragedy as background noise, never shown.
- Tone: slow, quiet, then loud; mundane objects turn wrong (a fridge, a radio, a sink).
- Uses a light-flicker, a grain look, and sound more than visuals.
- Free, no menus beyond start; removed from sale 29 Apr 2015 (confirmed).
- Released 12 Aug 2014 (confirmed).

## 4. Level layout and count

- **L1 One hallway**: a single L-shaped corridor with a stairway door at the end, a bathroom and a few rooms off it (confirmed).
- **L2 13 loops**: each reuses the same space with small changes of props, light and sound (confirmed).
- **L3 Size**: a corridor of about 10-12 m per leg (memory).
- **L4 Pacing**: early loops short (2-3 minutes), the middle loops longer, the last loop a wait (memory).
- **L5 Gates**: the next loop opens only after the loop's trigger (confirmed).
- **L6 Props**: radio, phone table, mirror, photographs, a door, a bag, a clock (mixed kinds, confirmed in the walkthrough).

**Units in play order** (the original's own units; sources in section 10). Every unit is the same dim home interior hallway; the loops are grouped by what they add:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Loops 1-3: the plain home interior hallway, lights on, a radio talking | one L-shaped corridor, about 10-12 m a leg (memory) | about 2-3 minutes each (memory) | The loop, the end door, first small changes, the first locked door |
| 2 | Loops 4-6: the hallway darker, a figure round the corner | same corridor | about 3-5 minutes each (memory) | Apparitions that flicker out, look-at triggers, the bathroom and its door |
| 3 | Loops 7-10: red light, radio orders, the ghost near | same corridor | about 5-15 minutes each (memory) | Radio orders to look behind you, the torch pick-up, the ghost trailing you, caught restarts |
| 4 | Loops 11-12: hunts and the run loop | same corridor | about 5-10 minutes each (memory) | Running allowed once, lock-in rooms, sideways-turn scares |
| 5 | Loop 13: the last loop, a timed wait and the final puzzle | same corridor | from 10 minutes to hours (confirmed long, minutes memory) | Waiting for the clock, the hidden ending |

**Unit 1 for our build**: unit 1, loop 1 of the dim home interior hallway, one L-shaped corridor about 10-12 m a leg; about 2-3 minutes (memory).

## 5. Everything with AI

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| G1 | The ghost (stalker) | Appears at set moments, mostly unseen; after you take the torch she trails right behind you (confirmed); if she catches you the loop restarts (confirmed); a camera turn sideways can trigger a scare (confirmed); in later loops she may appear unprompted. | **Hush** [`ghost`, retinted pale blue-grey]: a hooded sheet ghost with a round face hole; same stalking and scare rules. |
| G2 | Scripted apparitions | A figure waits round a corner and flickers out when you come close (confirmed, loop 4 kind); other short scripted visions. | **Vesper cut-out**: a flat dark silhouette made from the `mannequin_torso` prop. |
| G3 | Scripted creatures in fixtures | A crying infant-like thing in a sink, another in a fridge (confirmed from article, loop-specific). | **Wet murmur**: a glowing bundle in a pot (prop `potted_plant` with sound); we do not use a fridge or sink. |

## 6. Goals and achievements

- **Goal**: get through every loop of the hallway and solve the last puzzle.
- **Win**: the last puzzle is solved and the ending plays.
- **Lose**: no real lose; being caught repeats the loop.

**Unit 1 must-complete** (each one a check can tell is done):
- Walk the hallway from the start door to the far door.
- Open the far door at the end of the first loop.
- Arrive back at the start with the loop count at 2.

Achievement kinds:
1. Complete loop 1.
2. Complete 5 loops.
3. Complete all loops.
4. Find a hidden mark.
5. Take the torch.
6. Do not turn your head for 30 s.
7. Stare at the radio for 60 s.
8. Get caught once.
9. Get caught five times.
10. Pass the ghost in a loop without a scare.
11. Wait for the clock.
12. Open every locked door.
13. Zoom in on all pictures.
14. Finish in under 30 minutes.
15. Finish without being caught.
16. Make the baby thing laugh.
17. Turn around 10 times in one loop.
18. See the ending.
19. Open the end door of the first loop.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The ghost (her look, name, story) | Hush (`ghost` retinted) |
| The exact L-shaped hallway, stairwell door, bathroom position and the 13 loop puzzles in order | Our own corridor plan and our own puzzle chain (section 4 rules and counts only) |
| The fridge, the sink and the baby cries, the radio messages and wording | Our own set of props and our own voice lines |
| The teaser frame, the famous director and actor tie-ins, the brand it advertised | None; no teaser frame |
| The photographs and wall writing | Our own pictures and text |

Not-allowed list: the L-shape and room order; the loop puzzle chain; the fridge gag; the ghost's design; radio lines; the Silent Hill name; the actor or director credits.

## 8. Match against what we already have

Base: **walking sim** (first person, fixed levels, `next` chain, pickups, levers). No enemies, no doors that open, no triggers.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| P1 First person | `game.cpp look` | 85 | Use as is |
| P2 Walk and zoom only | `camera-zoom` key | 80 | Data (rescored from 50) |
| P3 Run lock | Walking has no sprint; stances sprint can be turned on per loop record | 80 | Data (rescored from 20) |
| P4 The loop | Triggers `level` action and `fade`; `time-loop` | 70 | The changed hallway per loop (rescored from 55) |
| P5 13 loops | record chain | 45 | Thirteen records; data work |
| P6 Changing hallway | per-record items | 50 | Data only per loop |
| P7 Locked and shutting doors | Level pieces `door` open while a flag is on, `locked_door` | 80 | Data (rescored from 15) |
| P8 Look-at triggers | Triggers `look` (15 degrees, 12 m, `hold`) | 80 | Data (rescored from 5) |
| P9 Item pick-up | Pickups; triggers on the `got` event `spawn` the stalker | 70 | Data (rescored from 55) |
| P10 Lock-in puzzles | Triggers `enter` sets a flag that shuts a flag door | 70 | Freeing action as a look or event (rescored from 5) |
| P11 Waiting and clock | Triggers `timer`; world clock | 80 | Data (rescored from 10) |
| P12 Controller signals | no gamepad | 0 | Cut; replace with keys |
| P13 Radio voice lines | Triggers `say` and `sound` | 60 | Voice files (rescored from 20) |
| P14 Caught restarts loop | Stalker catch: jumpscare, wake, the night restarts | 80 | Data (rescored from 10) |
| P15 Scare on camera turn | Stalker jumpscare | 50 | A turn-rate trigger condition (rescored from 5) |
| P16 Hidden ending | Triggers `win`, cutscenes | 70 | Data (rescored from 40) |
| P17 Length | none | 10 | Content |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| G1 Stalking ghost | Stalker base: unkillable, walks to where you were, catch restarts | 70 | Trail right behind after the torch; freeze off (rescored from 15) |
| G2 Scripted apparitions | Triggers `show` / `hide` a placed item on enter or look | 80 | Data (rescored from 10) |
| G3 Scripted creatures | Triggers show an item and play a sound | 70 | Data (rescored from 10) |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| L1 One looping hallway | fixed level, `box` items | 40 | Build from `scifi_corridor_wall` and house props |
| L2 13 loops | chain | 45 | Data |
| L3 Corridor size | n/a | 70 | Plain numbers |
| L4 Pacing | none | 20 | Design |
| L5 Gates by trigger | Flag doors opened by trigger rules | 80 | Data (rescored from 20) |
| L6 Props (radio, photo, clock, phone) | `wall_clock` 96, `picture_frame` 95, `tv_old`, `speaker`, `door` | 70 | Missing phone and radio model |
| L7 Dim grainy look and sound | PS1 renderer, fog, ambience | 75 | Tune only |
| L8 Unit 1 home interior hallway loop | Fixed level, flag door, triggers `level` | 70 | House props for an L corridor |

Counts: mechanics 17, AI 3, features 8 = 28 rows. At 80 or more: 9 of 28 (32%): P1, P2, P3, P7, P8, P11, P14, G2, L5.

## 9. To build (everything under 80)

### Code
1. **Trigger extras**: a camera-turn condition and a freeing action for lock-ins (P10 70, P15 50, G3 70).
2. **Stalker trailing right behind after a pick-up** (G1 70, P9 70).
3. **Voice lines** (P13 60).
4. **Loop chain with per-loop changes** (P4 70, P5 45, P6 50, L8 70).
5. **Ending scene** (P16 70).

### Model / art
- Hush retint; a phone, a radio and a door that can open.
- picture wanted: a long dim corridor with one lit door at the end, our own plan.

## 10. Not verified

- Looked up: Wikipedia (first person, walk and zoom, L-shape, caught restarts loop, release and removal dates, week-long design), Push Square (13 loops, loop kinds), search summaries (radio loops 7-8, pickup of torch).
- From memory: corridor size, pacing minutes, microphone use.
- Not copied: loop puzzle chain and layout; only kinds and counts recorded.
- Owner decision: the stalking ghost's behaviour is the trademark; kept exactly, look and name changed.
- Our side from WHAT_WE_HAVE only; no code opened.
- Deepen pass 30 Nov 2026: no new web search. The loop grouping in the unit table follows the walkthrough's loop kinds already read; per-loop minutes are memory. Rescored 18 section 8 rows against WHAT_WE_HAVE's triggers (look, timer, enter, show/hide, say, level, win), level pieces doors, stalker base, camera zoom, time loop and cutscenes: 4% -> 32%; added L8 and achievement 19.
