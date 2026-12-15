# Breakdown: Baba Is You (2019, single player; rule-word kinds only, none of its levels)

Facts came from Wikipedia (rule-block kinds, 481 levels in three packs, release dates, editor), the Esolangs wiki page on the game (noun and property behaviours, parse order), a web-search summary and the developer's site (no rule detail). Anything marked "(memory)" was not confirmed.
Edition: the game as released 2019, with the 2021 level editor noted as a feature. The later mobile ports and the 2025 update are not counted.

## 1. Core idea

A top-down grid puzzle where the rules of the level are words lying on the floor that you can push. A row or column of three tiles such as NOUN, IS, PROPERTY is a live rule. Break it and the rule stops; make a new one and the world changes. You move one step per key press, everything that moves does so in the same step, and there is an undo. You win by touching something that is "win" while you are "you", so most puzzles are about making that statement true by making new sentences, stealing the "you" from one thing and giving it to another, or turning an obstacle into something harmless. What cannot be removed: movable words on a grid, a parse of three-tile sentences in two directions, many words with simple physical effects that combine, an undo of unlimited depth, and levels that get solved by breaking the game's own rules.

## 2. Mechanics

1. **Top-down fixed grid camera**: whole level in view, no scroll for small levels (memory), slight zoom to fit.
2. **Step-based movement**: one tile per key press in four directions; there is also a wait key; nothing moves in real time (memory).
3. **Synchronous turn**: after every press, all moving things advance one step at the same time.
4. **Undo**: a key reverses one step; unlimited, back to the start (memory); restart key resets (Wikipedia: stuck players can undo or restart).
5. **Rule making**: three or more word tiles in valid order, read left to right and top to bottom, make a live rule; it stays until the tiles are moved apart (Wikipedia, Esolangs).
6. **Word kinds**: nouns, verbs, properties, operators (Wikipedia names four); the game also has prefix conditions (memory, six kinds with the search summary).
7. **Noun words**: name object kinds; special nouns ALL (every non-text object), TEXT (all words, itself too), LEVEL (the level itself and its objects), GROUP, GROUP2, GROUP3 (objects given a group property) (Esolangs).
8. **Verb IS**: links a noun to a property or another noun; "A IS B" turns A into B (memory). Wikipedia names IS and HAS.
9. **Verb HAS**: when the owner is destroyed it leaves the held kind in its place (memory).
10. **Other verbs**: MAKE (creates an object each step; memory), EAT (destroys things of a kind on its tile; memory), FEAR (flees; memory), FOLLOW (chases; memory), WRITE (puts a word where it is; memory), BECOME-like changes. Which verbs exist is (memory); their effect cannot be listed as confirmed.
11. **Operators**: AND joins words in one rule; NOT negates a property or noun (Wikipedia names AND and NOT).
12. **Prefix conditions**: a rule can start with a condition word (ON a thing, NEAR a thing, FACING, LONELY, IDLE, powered, etc.; memory); a condition may take a parameter such as "on X and Y" (search summary).
13. **Property YOU**: the object follows your key presses; YOU2 follows the arrow keys when YOU follows WASD (Esolangs).
14. **Property WIN**: reaching an object that is WIN when you stand on it ends the level (memory; Wikipedia: the level is complete when the controlled object reaches the goal).
15. **Property PUSH**: an actor entering the object pushes it one step; blocked when it cannot move (Esolangs).
16. **Property PULL**: when an actor moves away, the object follows (Esolangs).
17. **Property STOP**: actors cannot enter (Esolangs).
18. **Property MOVE**: moves forward each step and turns around when blocked (Esolangs).
19. **Property SHIFT**: carries actors that share its tile in its facing direction (Esolangs).
20. **Direction properties**: UP, DOWN, LEFT, RIGHT set the facing (Esolangs); TURN rotates facing one step; REVERSE sends it the opposite way.
21. **FALL and NUDGE**: FALL slides it as far as possible; NUDGE moves it one tile (Esolangs).
22. **DEFEAT**: destroys YOU on its tile (Esolangs).
23. **HOT and MELT**: HOT objects destroy MELT objects on the same tile (Esolangs).
24. **OPEN and SHUT**: destroy each other when they meet (Esolangs).
25. **SINK**: destroys itself and anything on its tile (Esolangs).
26. **BOOM**: destroys everything in a square round it, sized by how many BOOM words there are (Esolangs).
27. **SAFE**: stops destruction except leaving the level (Esolangs).
28. **FLOAT**: immune to listed interactions unless the other thing floats too (Esolangs, search summary).
29. **PHANTOM, HIDE**: PHANTOM skips movement checks; HIDE makes invisible and invisible to the "sees" check (Esolangs).
30. **AUTO**: moves forward without turning, and on the level advances a tick without input (Esolangs).
31. **SWAP**: swaps places with anything it touches (search summary).
32. **TELE**: teleports to another TELE object (memory).
33. **MORE**: spreads onto empty neighbouring tiles each step (memory).
34. **WEAK**: destroyed when touched (memory).
35. **Objects as an alphabet**: about 40 sprite kinds (the avatar, a goal flag, rock, wall, water, lava, grass, belt, door, key, ice ...) (memory list size).
36. **Conflict and priority**: rules that disagree resolve by set orders: for example PUSH blocks STOP actors in some cases; (memory) NOT beats positive.
37. **Rule parse corner cases**: words can read in both directions (a word may belong to a row rule and a column rule); sentences can chain with AND (memory); overlapping rules are allowed (Esolangs).
38. **LEVEL noun**: rule words about the level itself change the map screen and the level (Wikipedia: late in the base and museum packs, the map screens become puzzles).
39. **Map world**: levels are on a world map you walk through as an avatar, with locked stages opened by clearing others (memory); areas (memory ~12).
40. **Level editor**: a free update on 17 November 2021 added a cross-platform editor with online sharing (Wikipedia).
41. **Level complete screen and music**: simple chimes; per-area tunes (memory).
42. **Hint-less learning**: levels teach words by safe examples first (memory design note).

## 3. Themes and features

- Bright flat pixel pictures on a dark grid; each area a different colour scheme.
- Gentle, odd music and cute sound effects.
- Learning by experiment, no text tutorial.
- The player is an animal-like white creature; our replacement is a different small thing.
- A map that is also a puzzle.
- Our tone: "word-block puzzle in a tiny workshop"; the avatar a `s_robot`-like puppet is not a model here (it is flat art).

## 4. Level layout and count

- Original: 481 levels in three packs: 231 base, 88 museum, 162 new adventures (Wikipedia; one place gives 150 added).
- Level size: small grids, roughly 33 x 18 at most (memory), many much smaller.
- Layout style: each level one screen, walls and edges, word tiles in clusters, the goal visible; a rule is often hidden by being behind walls or looks like decoration.
- Progression gates: clear an earlier level to reveal the next on the map; some stages reveal after clearing a count of others (memory).
- Run length: 15 to 30 hours (memory).
- Our layout: 60 to 100 original levels in 8 areas, each introducing 3 to 6 new word kinds, with one hub map; layouts are made by our own rules (never copy a level or its trick).

## 5. Everything with AI

This game has no enemies and no AI. Things that act on their own come only from words. Each kind below behaves as the property says; our replacements are flat sprites, listed as new art unless a model exists.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | An object that is MOVE | Walks straight, turns round on a block (Esolangs) | New sprite: a tin toy |
| E2 | An object that is AUTO | Moves straight with no turn, and the level can tick without input | New sprite |
| E3 | An object that is FOLLOW (memory) | Moves toward the nearest object named | New sprite |
| E4 | An object that is FEAR (memory) | Moves away from the named object | New sprite |
| E5 | A conveyor (SHIFT) | Carries things on its tile | `boost_pad` look |
| E6 | A faller (FALL) | Slides to the end of the grid | New |
| E7 | A spreader (MORE; memory) | Copies itself to open neighbours each step | New |
| E8 | A maker (MAKE; memory) | Creates a named object each step | New |
| E9 | An eater (EAT; memory) | Destroys named objects on its tile | New |
| E10 | A teleporter pair (TELE; memory) | Sends what enters to its twin | New |
| E11 | Flooding water (SINK) | Removes whatever enters | `water_trough` look |
| E12 | Fire and lava (HOT, MELT) | HOT destroys MELT objects on contact | `campfire` |
| E13 | Spikes, skulls (DEFEAT) | Destroy YOU on contact | `spike_trap` |
| E14 | Explosive (BOOM) | Destroys a square round it | `bomb` |
| E15 | Door and key (SHUT, OPEN) | Cancel each other on contact | `door`, `key` |
| E16 | Pushable block (PUSH) | Slides one step | `crate` |
| E17 | Puller (PULL) | Follows the actor away | New |
| E18 | Wall (STOP) | Blocks | `stone_wall_segment` |
| E19 | Goal (WIN) | Ends the level on touch | `goal_arch` |
| E20 | A swapper (SWAP) | Trades place on touch | New |
| E21 | A phantom (PHANTOM, HIDE) | Skips collisions, invisible | New |

Patterns: E1/E2 movers; E3/E4 pursuit pair; E5/E6 forced movement; E7/E8/E9 creators and destroyers; E10/E20 position changers; E11-E15 hazards; E16-E18 blockers; E19 goal; E21 ghost. Also 12 or more patterns covered.

## 6. Goals and achievements

Win: reach a win object while controlling something. Lose: nothing fails outright; the game can be stuck without any YOU, answered by undo or restart (Wikipedia).

Achievements (own words): clear the first level; clear 10, 50 and 100 levels; solve a level with no undo; solve using a rule broken open; give the control to a different object; make something win in a way you have not used before; use a word that changes the level itself; clear an area; use only the minimal number of word moves (memory); make a new level in the editor; share a level; solve a level in under 20 steps; solve a level without touching a word; make a tele-chain; survive a BOOM; clear the hub; find a hidden level; use ten different words in one level; solve with all rules false once.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The avatar and its name, the object cast (flag, rock, skull, etc. as drawn) | New flat sprites; own creature |
| Word wording "IS", "YOU", "WIN" etc. | Generic grammar words may stay; the whole title word "BABA" must not appear; our own "YOU" word can be named "HERO" |
| The levels, their solutions and the museum | New levels written by us |
| The map and area names | Own map |
| The music | Own `music_walk` loop |
| The exact rule-word set | A smaller own set of words with our own names where the game's names are not generic |

Not allowed for a building agent: any specific level, any copy of the map, the sprites, the sound and music, the title, the avatar.

## 8. Match against what we already have

Base: neither base fits: there is no grid puzzle, no cursor-free step-based turn, no undo. Closest is the walking sim for the map, and the block sandbox for blocks; both real-time.

### Mechanics
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 grid top-down camera | cam.offset straight above | 30 | Fixed grid |
| M2 step movement | walking (continuous) | 5 | New grid mover |
| M3 synchronous turn | none | 0 | New |
| M4 undo | none | 0 | New state stack |
| M5 rule making | none | 0 | New parser |
| M6 word kinds | none | 0 | New |
| M7 nouns | none | 0 | New |
| M8 IS | none | 0 | New |
| M9 HAS | `drops` | 10 | New |
| M10 other verbs | none | 0 | New |
| M11 operators | none | 0 | New |
| M12 conditions | none | 0 | New |
| M13 YOU | player control | 40 | Tie to object |
| M14 WIN | goal reach | 40 | Tie to object |
| M15 PUSH | none (no rigid bodies) | 5 | Grid push |
| M16 PULL | none | 0 | New |
| M17 STOP | solid boxes | 40 | Reuse |
| M18 MOVE | creature wander | 20 | Grid |
| M19 SHIFT | boost pad model only | 5 | New |
| M20 direction props | none | 0 | New |
| M21 FALL, NUDGE | sand falling | 20 | Move to grid |
| M22 DEFEAT | lava `harms` | 30 | Grid |
| M23 HOT, MELT | none | 0 | New |
| M24 OPEN, SHUT | doors | 10 | New |
| M25 SINK | water | 10 | New |
| M26 BOOM | boomer `area` | 40 | Grid |
| M27 SAFE | none | 0 | New |
| M28 FLOAT | none | 0 | New |
| M29 PHANTOM, HIDE | none | 0 | New |
| M30 AUTO | none | 0 | New |
| M31 SWAP | none | 0 | New |
| M32 TELE | tallerman teleport | 20 | Grid |
| M33 MORE | wheat growth | 10 | New |
| M34 WEAK | none | 0 | New |
| M35 sprite set | catalog props | 10 | Flat sprites new |
| M36 priority | none | 0 | New |
| M37 parse corners | none | 0 | New |
| M38 LEVEL noun | none | 0 | New |
| M39 map world | `next` chain | 30 | New map |
| M40 editor | level editor | 30 | New grid editor |
| M41 sounds | 54 ids | 50 | Add chimes |
| M42 hint-less learning | none | 0 | Level design |

### AI things
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 MOVE | wander | 20 | Grid |
| E2 AUTO | none | 0 | New |
| E3 FOLLOW | pet follow | 30 | Grid |
| E4 FEAR | passive flee | 30 | Grid |
| E5 SHIFT | none | 0 | New |
| E6 FALL | falling sand | 20 | New |
| E7 MORE | none | 0 | New |
| E8 MAKE | spawning | 10 | New |
| E9 EAT | none | 0 | New |
| E10 TELE | teleport | 20 | New |
| E11 SINK | water | 10 | New |
| E12 HOT | none | 0 | New |
| E13 DEFEAT | lava | 30 | New |
| E14 BOOM | boomer | 40 | New |
| E15 door/key | doors | 20 | New |
| E16 PUSH | none | 5 | New |
| E17 PULL | none | 0 | New |
| E18 STOP | solid | 50 | Reuse |
| E19 WIN | goal | 50 | Reuse |
| E20 SWAP | none | 0 | New |
| E21 PHANTOM | none | 0 | New |

### Features and layout
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 small levels | fixed level | 30 | Grid format |
| F2 level chain | `next` | 50 | Reuse |
| F3 HUD | text label | 40 | Word display |
| F4 menu | main menu | 80 | Rename |
| F5 achievements | achievements.cpp | 70 | Data |
| F6 auto-player | walking bot | 0 | Needs a solver |
| F7 saves | levels.json | 50 | Reuse |

Counts: mechanics 42, AI 21, features 7, total 70; at 80 or more: 1 of 70 (1%).

## 9. To build (everything under 80)

Code (most unblocking first):
1. Grid world, step input, synchronous turn, undo stack (M2, M3, M4, M1; unblocks all).
2. Word parser: rows, columns, AND, NOT, IS, HAS, conditions (M5-M12, M36, M37).
3. Property engine for about 30 properties (M13-M34, E1-E21; lifts about 45 rows).
4. Noun set and sprite renderer (M7, M35).
5. Level map with chain and the LEVEL noun (M38, M39).
6. A puzzle solver for the auto-player (F6).
7. Level editor for grids (M40).

Model / art: flat sprite sheet of about 40 objects and about 50 word tiles; one avatar creature. picture wanted: a word-tile sheet in our own shapes.

## 10. Not verified

- Looked up: Wikipedia (word kinds, level counts, release, editor, LEVEL noun), Esolangs wiki (noun and property behaviours, parse order), a web-search summary (SWAP, FLOAT, conditions take parameters).
- Failed: Fandom (not tried), appunwrapper (403), developer's site (no detail).
- Still from memory: the verb list beyond IS and HAS, prefix condition names, TELE, MORE, WEAK, WRITE, grid sizes, area count, run length, object count, rule priority, wait key, unlimited undo.
- Our project: only WHAT_WE_HAVE.
- Owner decision: the rule-word idea is the game's trademark; kept with new words, names and art. The file is under 200 lines because the game is a small puzzle.
- Page text addressing me: none seen.
