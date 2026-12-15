# Breakdown: Day of the Tentacle (1993, single player; only the verb and inventory system and the kinds of puzzles, not its puzzles, jokes or story)

Facts came from Wikipedia (the game's article) and two web-search summaries naming a keyboard-layout page from a
LucasArts manual and Pixel Twelve's interface guide. Our side comes from `library/titles/WHAT_WE_HAVE.md` only.
Numbers not confirmed are marked "(memory)". The remastered edition's extras (a simplified interface, the original game inside it) are not covered.

## 1. Core idea

A point-and-click cartoon adventure: you click a verb, then a thing, and a sentence line shows what you are about to do.
The world never hurts you; progress is solving puzzles by finding, combining and using objects, and by talking.
Its signature is three heroes split across three time periods (the present, about 200 years back, about 200 years
ahead) who pass objects to each other through time, and changes made in the past carry forward. Remove the verb-then-target
interface, the carried-object puzzles, or the cross-time hand-offs and it is a different game.

## 2. Mechanics

**Camera and view**
- **Fixed painted screens**: each room is one flat picture, scrolled sideways if wide; characters are small animated cartoon figures. (Screens scroll: memory.)

**Interface**
- **Verb grid**: nine verbs on the bottom left: open, close, push, pull, pick up, give, use, look at, talk to (the manual layout names these; "walk to" is the default when you click the floor; the original also had a sentence line). The nine count is from Wikipedia.
- **Sentence line**: shows the verb being built and names what the pointer is on; the sentence is verb first, then target; "use" and "give" take a second target (item then target).
- **Inventory**: carried items are small icons beside the verbs; clicking an item can pick the use verb on its own; capacity and scrolling (memory: the grid scrolls when full).
- **Walk**: click the floor and the figure walks there; no stamina or run (memory).
- **Character switch**: after a certain point you can switch freely among the three heroes, each in a different time.

**Puzzles (kinds only)**
- **Find-and-use**: an item in one place is used on a thing in another.
- **Combine**: two carried items used together make a new item.
- **Talk**: a dialogue choice gets a person to hand something over.
- **Time hand-off**: a small item is sent to another period instantly through a special device, or left behind so the character in the later time finds it.
- **Change the past**: an action in an earlier period changes what the same place or object is like later.
- **Multi-character timing**: one hero must do a thing so another can proceed.
- **Disguise/identity swap**: wearing something so a person reacts differently (memory).
- **Dead ends**: no death and no failing; the game cannot be lost (memory: little can be made unwinnable).

**Dialogue and sound**
- **Choice dialogue**: pick a line from a short list; about 4,500 voiced lines in total; floppy edition has no voice.
- **Cutscenes**: an animated opening of about four minutes; story told in short scenes.

**Saving and UI**
- Save and load from a menu at any time (memory); the cursor is the only input.

## 3. Themes and features

- Slapstick cartoon look inspired by classic animated shorts, large expressive faces, bright colours.
- Time travel as the central structure; three eras of one mansion-sized place, each with its own look.
- Voiced comic dialogue; no violence to the player; a friendly tone.
- Unlocked by progress: the second and third heroes, the other periods, and the free switch between them.

## 4. Level layout and count

- **One location in three eras**: the same set of rooms in the present, the past and the future, with the same layout but different contents.
- **Heroes**: three, each starting in a different era; a first stretch is played one at a time in order, then free switching.
- **Rooms**: around a few dozen per era (memory).
- **Pacing**: a long linear opening, then a wide middle where all three are worked on in any order, then a combined finish. Length about 5-8 hours (memory).
- Record as style: a place repeated in several periods, with gating by items. No room or puzzle chain is copied.

## 5. Everything with AI

There is no combat. People are scripted: they stand, walk set routes and answer dialogue. A few are obstacles that move in set patterns.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Talking people (the quest givers and the residents of each era) | Stand or pace in one room; answer when talked to with a short list of choices; hand over or take items when the right item is given | **Villager** [`h_farmer`, `h_builder`, `h_healer` villagers] with a new dialogue list |
| E2 | The three heroes | Controlled by the player; each has their own inventory (memory) | Three new heroes (new model: tall quiet student, short bold one, round cheerful one) built from the kit's parts |
| E3 | Roaming guard-style obstacles | Move on a set route; the player waits or distracts them | **Lantern ghost** [`ghost`] on a set path |
| E4 | Main antagonist-type creatures | Appear in scripted scenes, never fight | **Fog beast** [`mushroom_walker`] shown in scenes only |
| E5 | Animals and pets with a role | Stay put, give a clue or take an item | **Hen** [`bird`], **cat** [`rat` retinted] |
| E6 | Machines that react (a time device, vending-style machines) | Take an item or a use, send an item through time, or give a result | **Time cabinet** [`cryo_pod`], **vending machine** [`vending_machine`] |

## 6. Goals and achievements

Reach the ending by solving enough puzzles in all three eras. There is no lose condition.

Achievements: first item picked up; first item used; first combination made; first conversation choice; first item sent
through time; first switch between heroes; first change that shows up in a later era; every verb used at least once;
second hero freed; third hero freed; every era visited; all items found in one era; no wrong use attempts in a room;
game finished; finished under a set time; every dialogue option tried with one person; every pickup in the game found;
finished without looking anything up (hint count zero).

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The three heroes, their names, looks and story | New heroes (E2) |
| The antagonists, the mansion, the founding-father setting | New place and reason to travel in time |
| The puzzles and their jokes, every item, every solution | New puzzles of the same kinds, new items |
| The time device (a portable toilet) and its look | A different device (E6 time cabinet) |
| Dialogue lines and voices | New writing |
| Music, art style specifics | New music; own cartoon look in the PS1 style |

Not allowed for a building agent: character names, the toilet time device, any puzzle chain or joke, dialogue lines, music, the period setting of its story, the verb-grid art.

## 8. Match against what we already have

Base: neither base fits. Point-and-click is cursor-only and WHAT_WE_HAVE section 6 says card, board, strategy, puzzle and point-and-click games score low everywhere; the only cursor play is in the sandbox screens. The walking sim has fixed levels and props, a goal and one text label.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Fixed painted screens | fixed level of `items` | 30 | Rooms from props; no painted backdrops, no fixed camera |
| M2 Click-to-walk | `game.cpp _bot` A* over a 96 m grid (bot only) | 30 | Reuse the planner for the player's click |
| M3 Verb grid | sandbox screens (mouse driven) | 15 | New screen with nine verbs |
| M4 Sentence line | single text label | 25 | New |
| M5 Icon inventory | sandbox bag with icons, item icons | 60 | Bag exists; fewer slots and use-on-target |
| M6 Use item on target | `use` presses, gateway items | 30 | Needs a generic target |
| M7 Combine items | `crafting.cpp` shapeless recipes | 50 | Needs a two-item grid |
| M8 Open and close | placed doors | 50 | Blocks only |
| M9 Push and pull | none | 0 | |
| M10 Pick up | pickups | 85 | Reuse |
| M11 Give to a person | barter trade list | 40 | One-for-one swaps only |
| M12 Talk with choices | none (no dialogue box) | 0 | New |
| M13 Voiced lines | sound WAV; no voice | 20 | Text lines only |
| M14 Time hand-off | none | 0 | New per-era state |
| M15 Switch among three heroes | none | 0 | New |
| M16 Change the past, later era changes | none | 0 | State per era |
| M17 Never lose | none, no game over | 70 | A missing lose rule is the same |
| M18 Save any time | sandbox save only | 40 | Needs puzzle flags saved |
| M19 Opening cutscene | none | 0 | |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Talking people | villager creatures | 35 | Walk by day; no talk |
| E2 Three heroes | streamer kit bodies | 50 | Bodies exist, controls new |
| E3 Route walkers | wander legs | 50 | Set routes new |
| E4 Scene-only creatures | creature models | 40 | Models fine; scripted scene system new |
| E5 Animals with a role | `bird`, `rat` models | 50 | |
| E6 Reactive machines | `lever`, `vending_machine` props | 35 | No scripted effects |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 One place in three eras | none | 5 | Same level data with three variants |
| F2 Many small props and rooms | props, level pieces | 85 | Reuse |
| F3 Ordered then free gating | `next` level chain | 30 | Flag-based gates new |
| F4 Cartoon look | PS1 look | 40 | Different style, same renderer |
| F5 Dialogue UI | none | 0 | |

Counts: mechanics 19 (80+: 1), AI 6 (80+: 0), features 5 (80+: 1). At 80 or more: 2 of 30 (7%).

## 9. To build (everything under 80)

Code
1. A cursor-driven adventure base: verb grid, sentence line, click-to-walk, use/give/combine, item targets (M2-M11, M17).
2. A dialogue system with choices and a text box (M12, M13, E1, F5).
3. Per-era world state with time hand-offs and past changes (M14, M16, F1).
4. Switching among three heroes with their own inventories (M15, E2).
5. Scripted scenes and route walkers (E3, E4, E6, M19).
6. Puzzle-flag save and gates (M18, F3).

Model / art
- Three new hero models, a time cabinet, and re-lit prop sets for the three eras.
- picture wanted: the bottom-left verb grid with a sentence line over a small room, to settle the screen layout at 276 x 191.

## 10. Not verified

Looked up: Wikipedia (nine verbs, three heroes, three time periods about 200 years apart, device that sends small items, about 4,500 voiced lines, the SCUMM engine, release 25 June 1993). Search summaries: the exact verb list from a manual keyboard layout and walk to, the sentence line, icon inventory, clicking an item picks use.
From memory: scrolling screens, inventory capacity, room count, length, save anywhere, unwinnable states, disguise puzzles, the cursor being the only input. The remastered edition's interface is not covered. Our project: only `WHAT_WE_HAVE.md` read. The bot's A* is from that digest. Trademark flag: the time-hand-off device is the game's signature; the mechanic is kept, the look and name changed, for the owner to decide.
