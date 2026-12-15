# Breakdown: Braid (2008 original; the 2024 Anniversary Edition noted where it differs)

Facts come from Wikipedia and web-search result summaries (StrategyWiki, Fandom and Giant Bomb refuse automated reads, so their facts are taken from search summaries only). Anything not seen is marked "(memory)". Our project facts come from `library/titles/WHAT_WE_HAVE.md`.

## 1. Core idea

A short 2D puzzle-platformer where time can always be undone. You run, jump and stomp, but dying is never final: hold a button and the world plays backward. Each world changes one rule about time (rewind itself, objects that ignore rewind, time tied to your sideways movement, a shadow that repeats your undone moves, a ring that slows time) and gives about a dozen puzzles that explore that rule from simple to hard. Pieces of a picture are the reward, and the story sits in books in the first room and a surprise in the last level. What cannot be removed: free rewind, one time rule per world, a puzzle with only one clean answer, a collectable jigsaw piece in each puzzle, and no way to lose progress.

## 2. Mechanics

**Camera and view**
1. **Side view, scrolling 2D**: painted backdrop, camera follows the player along a level that is wider than the screen; a fixed camera for single-room puzzles (memory).
2. **Level overview (camera zoom)**: you can zoom out to see the whole puzzle (memory).

**Movement**
3. **Walk, jump, climb ladders**: run and jump (single jump), ladders and chains to climb, no double jump, no crouch (memory).
4. **Stomp (stomp on enemies)**: landing on most enemies from above kills them; a jump from an enemy's head is higher (looked up for stomping; the high bounce is memory).
5. **Bouncy pads and cannons (bounce pads)**: spring pads throw you high; cannons fire a ball you can stand on (memory).
6. **Moving platforms and pulled levers**: platforms on timed tracks, levers that switch gates or platforms (memory).

**Time rules (the heart)**
7. **Rewind**: hold a button and time runs backward; it works even after dying, from World 2 on (looked up). Time can run back to the start of the level (memory).
8. **Time-immune glowing objects (new mechanic)**: some objects glow green and ignore rewind, so they get out of step with the world after a rewind (looked up, World 3).
9. **Position-driven time (new mechanic)**: moving right moves time forward, moving left moves it back, standing still or moving vertically pauses it (looked up, World 4).
10. **Shadow doubles (replay ghost)**: after rewinding, a shadow of yourself repeats what you did before, so you do two things at once (looked up, World 5); a shadow can be killed by touching hazards (memory) and some objects can only be moved by it (memory).
11. **Time-slow ring (new mechanic)**: dropping the ring slows time for things near it; rewind still works (looked up, World 6); it can be carried and thrown (memory).
12. **Reversed time in the final level (time rewind)**: time runs backward unless rewound (looked up); the whole level reads as the story played in reverse.
13. **Keys and doors**: a key opens a lock and vanishes; gates (memory).
14. **Puzzle pieces (collectibles)**: each puzzle holds jigsaw pieces; pieces are needed to build story pictures and unlock the last stage (looked up). 60 pieces in total, 12 per world, over five worlds (search summary of StrategyWiki; looked up). Pieces are out of reach until the puzzle is solved.
15. **Hidden stars (collectibles)**: eight stars matching a constellation outside the house, each needs a special solution (looked up). Stars give an alternative last stage (memory).
16. **Death (time rewind)**: touching a hazard or an enemy kills; rewind recovers; there is no lose state (looked up for rewind after death).

**Saving and UI**
17. **Hub house (hub world)**: a room with a door per world, and a starry sky and books for the story; any world can be replayed (looked up).
18. **No HUD (new mechanic)**: nothing on the screen except a time-direction hint (memory).

Out of scope: the Anniversary Edition's commentary world and extra levels (13 new levels and new pieces per a search summary, count unverified).

## 3. Themes and features

- **Tone**: sad, quiet and strange; a man searches for a princess; the ending shows he is the pursuer (looked up, intentionally unclear).
- **Art**: hand-painted 2D, soft focus backgrounds, sharp foreground, particle trails for motion (looked up). Our PS1 renderer cannot do that look; a 3D side-scroller with a painterly fog style would be the nearest.
- **Music**: a few slow classical-style tracks (memory).
- **Modes**: single player only.
- **Start setting**: the hero starts outside a house in a city at dusk (memory); the first world played is a painted green countryside of hills and cloud platforms with a castle in the distance (search summary).

## 4. Level layout and count

- **Structure**: a hub room with 6 doors to six worlds; per world 4 to 8 levels (the first world played has 4, search summary; the rest memory), each a single-screen or wide scrolling puzzle. Puzzle count per level is 1 to 6 pieces (memory). The final level is one scrolling run with a time reversal. Full game 60 pieces over five worlds (looked up).
- **Progression**: worlds in order; a world is finished when its levels are cleared; the last world opens after all 60 pieces are placed (looked up).
- **Run length**: 3 to 5 hours at most for one play (memory; critics call it short, looked up).
- **Style and rules**: each puzzle fits on one or two screens; one piece in plain sight but unreachable; the rule to solve it is the world's rule; ladder and cannon types repeat with small twists.
**Units in play order** (the original's own units; sources in section 10). The worlds are numbered from 2, and the one numbered first is played last:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | The first world played: a painted green countryside of hills and cloud platforms, a castle in the distance | 4 levels, 12 pieces (search summary; 12 a world, Wikipedia) | about 30-45 minutes (memory) | Run, jump, ladders, stomp, keys and doors, plain rewind, rewind after death |
| 2 | The second world: things that glow ignore rewind | about 6 levels, 12 pieces (memory for the level count) | about 30-60 minutes (memory) | Glowing time-immune objects, levers and gates out of step after a rewind |
| 3 | The third world: time follows your sideways movement | about 6 levels, 12 pieces (memory) | about 30-60 minutes (memory) | Position-driven time |
| 4 | The fourth world: a shadow repeats your undone moves | about 6 levels, 12 pieces (memory) | about 30-60 minutes (memory) | Shadow doubles, switches only the shadow can work |
| 5 | The fifth world: a ring slows time round it | about 7 levels, 12 pieces (memory) | about 30-60 minutes (memory) | The time-slow ring, carried and dropped |
| 6 | The last world: one level where time runs backward | 1 level in parts (memory), opens after all 60 pieces | about 10-15 minutes (memory) | Reversed time; the story twist |

**Unit 1 for our build**: the first world played as a painted green countryside of hills and cloud platforms with a castle in the distance (kind of place: open country, a castle far off), 4 levels and 12 pieces, about 30-45 minutes (memory).

- **Scaled for our TV game (suggestion)**: 5 worlds of 5 puzzles, each with a spring, a lever and 2 enemies, one rule per world; 25 puzzles, about 60 minutes.

picture wanted: a one-screen plan of "a gate, a lever, a pad, a piece out of reach" in our style for the level builder.

## 5. Everything with AI

All Braid enemies are short mechanical loops; replacements keep the loop exactly. Original names are omitted from the left column when the creature is a trademark.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Walking enemy (the common "monster") | Walks along a platform at fixed speed, reverses at edges and walls, kills on touch; stomp kills it; a stomp bounces you (memory) | **Mire biter** [`sewer_gator`] walking one lane |
| E2 | Cannon | Fixed; fires a ball at set intervals; ball hurts, you can ride it in some levels (memory) | **Hover mine** [`turret`] firing round shots |
| E3 | Snapping plant | Rooted; rises and snaps on a fixed timer; cannot be stomped unless it is down (memory) | **Carnivorous bud** [`carnivorous_plant`] |
| E4 | Flying or falling object (bullet, rock) | Moves in a straight line; kills on touch (memory) | **Dart** [`hover_mine` small] |
| E5 | Knight or boss figure in the story levels | Walks, carries the princess or throws things; when "defeated" returns in a later level (looked up that boss fights exist; details memory) | **Grey host** [`knight_enemy`, retinted], same loop |
| E6 | The princess | Runs away at a fixed speed and a door opens; she is passive (memory) | **Runaway pup** [`goat`, retinted] |
| E7 | The player's shadow | Replays the player's undone path and actions exactly; trigger for switches (looked up) | **Echo** [`ghost`] playing a recorded track |
| E8 | The ladder-climbing enemy | Climbs ladders in a loop (memory) | **Wall mite** [`giant_beetle`] |
| E9 | Time-immune glowing objects | Not creatures; ignore rewind (looked up) | a tint on any prop + a `time_immune` flag |

Multiplayer: none.

## 6. Goals and achievements

- **Goal**: finish every world, collect all pieces and see the last level.
- **Win**: last level.
- **Lose**: none.

**Unit 1 must-complete** (each one a check can tell is done):
- Collect all 12 pieces of the first world played.
- Use rewind after one death and carry on.
- Open one locked door with a key.
- Stomp one walking enemy.
- Reach the end door of the world's last level.
- **Achievement kinds**:
1. First rewind used.
2. First puzzle piece collected.
3. First world cleared.
4. A puzzle solved in a given time.
5. A piece collected with a shadow.
6. A piece collected with the ring.
7. First enemy stomped.
8. Ten enemies stomped.
9. First star found.
10. All stars found.
11. All 60 pieces collected.
12. Last level finished.
13. A level finished without rewinding.
14. A cannon ride.
15. A key opens a door in a clean way.
16. Story pictures complete.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The hero, the princess and the whole story, the ending twist | our own small story; the twist must not be reused |
| Each world's name and its puzzles (every single puzzle) | own puzzles built from the rule per world |
| The enemy designs ("Monstar"-like walking monsters, plant, cannon art) | section 5 |
| The painted art and the music | our art and tracks |
| The stars-as-constellation secret | any other secret |
| The word "Braid" | working title in the record |

Not allowed for builders: any original puzzle solution layout, level, story text, art, song or the hero design.

## 8. Match against what we already have

Base (corrected 30 Nov 2026): the **walking sim** in **side view** (finished) with the **platformer move set** (variable jump, coyote time, stomp, bounce pads; finished), **level pieces** (doors, keys, levers, plates, moving platforms, lifts, hazards, exits), **walking-sim combat** for walkers and turrets, and the `collectibles` count. Missing: every time rule (rewind of the whole world, glowing exceptions, position-driven time, the shadow, the ring) and a hub room (we have no hub world).

**Mechanics**

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 side scrolling camera | side view mode (finished) | 85 | Record `side`; no look-ahead |
| M2 level overview zoom | `camera_zoom` (keypad + and -) | 50 | Zoom out to the whole puzzle |
| M3 walk and jump | platformer move set: variable jump, coyote time; ladders | 85 | Use |
| M4 stomp | platformer `stomp-enemies` with walking-sim combat | 85 | Higher bounce off a head as data |
| M5 pads and cannons | platformer `bounce-pads` | 80 | Cannon ball to ride new |
| M6 moving platforms, levers | level pieces: moving `platform`, `switch` lever, gates by flag | 90 | Use |
| M7 rewind | none | 0 | whole-world state recording |
| M8 time-immune objects | none | 0 | |
| M9 position-driven time | none | 0 | |
| M10 shadow doubles | none | 0 | |
| M11 time-slow ring | none | 0 | |
| M12 reversed final level | none | 0 | |
| M13 keys and doors | level pieces: `key` and `locked_door` | 85 | A key that vanishes on use (keys are never used up) |
| M14 puzzle pieces | `collectibles` count "NAME n/N" (drawn with combat) | 65 | Jigsaw screen new |
| M15 hidden stars | notables | 20 | |
| M16 death with no lose | hazards cost a death and a continue point | 40 | Rewind instead of a respawn |
| M17 hub house | level chain `next` (no hub world) | 10 | Hub room new |
| M18 no HUD | text label | 60 | |

**AI things**

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 patrol walker | walking-sim combat creatures in side view | 50 | Edge-turning patrol new |
| E2 cannon | `turret` ranged kind in walking-sim combat | 55 | Rideable ball new |
| E3 snapping plant | `carnivorous_plant` model; combat | 30 | Timed snap new |
| E4 dart | combat bolts | 45 | Straight dart |
| E5 knight host | `knight_enemy` | 20 | |
| E6 runaway pup | goat | 30 | flee behaviour exists (sandbox) |
| E7 echo | none | 0 | |
| E8 wall mite | climbers (sandbox) | 30 | |
| E9 time-immune flag | none | 0 | |

**Features and layout**

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 hub with six doors | level chain | 20 | |
| F2 5 worlds, many levels | `next` chain and level select | 60 | Data |
| F3 achievements | per record list | 80 | data |
| F4 painted 2D look | PS1 renderer | 10 | style change |
| F5 music | two loops | 30 | |
| F6 level editor | level mode (models only) | 40 | cannot place enemies or triggers |
| F7 saving | levels.json | 55 | pieces not saved |
| F8 Unit 1: four side-view levels, 12 pieces, plain rewind | side view, platformer set, level pieces, collectibles | 50 | Whole-world rewind (M7) missing |

Counts: mechanics 18 + AI 9 + features 8 = 35 rows; at 80 or more (after the 30 Nov 2026 rescore): 7 (M1, M3, M4, M5, M6, M13, F3) of 35 (20%; was 1 of 34, 3%).

## 9. To build (everything under 80)

**Code**
1. World-state recorder with reverse playback and glowing exceptions (M7, M8, M12, E7, E9).
2. Position-driven time, shadow and slow ring (M9, M10, M11).
3. Enemy loops in side view: an edge-turning walker, a timed snapping plant, a cannon ball you can ride, a ladder climber (E1-E5, E8; stomp, pads and combat exist).
4. Jigsaw screen and a hub room (we have no hub world; a level chain stands in) (M14, M17, F1, F7).
5. Zoom-out overview (M2).

**Model / art**
- Runaway pup, hover darts, echo tint, painterly backdrops.
picture wanted: three story-picture jigsaws in our own style.

## 10. Not verified

- **Looked up** (Wikipedia and search summaries): release dates, six worlds named by the time rule, glowing objects, position-driven time, shadow, ring, final reversed time, eight stars, 60 pieces over five worlds with 12 each, ending, art style, Anniversary Edition additions, rewind after death.
- **From memory**: per-world level and puzzle counts, jump details, enemy behaviours, cannon-ride, stars and last-stage link, zoom-out, run length, piece reachability.
- **Edition**: original plus Anniversary additions noted; the Anniversary new levels are not broken down.
- **Our project**: WHAT_WE_HAVE only; `mover.lock` side-scroll is untested.
- **Owner to decide**: the rewind mechanic is the trademark; kept exactly, theme changed.
- **Deepen pass (30 Nov 2026)**: looked up a web-search summary of walkthroughs (the first world played has 4 levels and 12 pieces; a castle is seen in the distance there; the last world's level starts on a bridge with a burning city behind). Corrected section 4's levels per world (5-8 -> 4-8). From memory: the hub house's city start, the level counts of the other worlds, every minute figure, the last world's parts. Added a section 3 start line, the unit table (6 worlds in play order), the unit 1 line (open country with a castle far off), unit 1 must-complete, row F8; tagged 13 section 2 names (9 mapped, 4 new mechanic). Rescored 14 stale rows against WHAT_WE_HAVE (side view mode, platformer move set with stomp and bounce pads, level pieces, walking-sim combat, `collectibles`, `camera_zoom`, level chain): 3% -> 20%; corrected the section 8 base line and section 9.
