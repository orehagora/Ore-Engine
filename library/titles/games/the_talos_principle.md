# Breakdown: The Talos Principle (2014, single-player first-person puzzle game; base game only, not Road to Gehenna, not the 2023 sequel, not the 2025 remake)

Facts looked up: Wikipedia (release, engine, puzzle count, tools, drones, endings, DLC), the developer's puzzle-editor Device Reference (taloseditor.croteam.com: every device and its default numbers), gamepressure.com walkthrough pages (world and tower structure, three endings, tool and sigil roles). The Fandom wiki refused (payment error) and was not used. Our side comes from `library/titles/WHAT_WE_HAVE.md` only; no code opened.
Edition note: the editor reference also lists devices that are marked as sequel-only (activator, driller, gravitron, clone, rail drone and more); they are left out here. "(memory)" marks anything not confirmed. The task asks for puzzle TOOL KINDS, not the puzzles: no puzzle, room or solution is recorded.

## 1. Core idea

You are a robot body walking round calm ruins and sealed test chambers in first person. Each chamber is a small closed room of rules: you carry a few portable devices (a signal jammer, a beam connector, a box, a fan, a recording machine) and use them on doors, plates, gates and guardians to bring out one collectible tile piece (a tetromino). Pieces are then fitted together on a board to open the next gate. Between chambers you wander a hub world, read text terminals and answer questions about what a mind is. What cannot be removed: first-person walk and carry, a small set of tools that are introduced one at a time, closed rooms that are solved by thought not by reflexes, the tile pieces and their gates, and a few terminals that talk back.

## 2. Mechanics

### Camera and view
- **First person**: eye-level view with a centre dot; the game can also be played in third person (Wikipedia). Moves and looks like our first-person body.
- **Aim and reach**: you pick things up and press things that you look at within arm's length (distance not found, memory: about 3 m).
- **Held device view**: a carried box, platform or tool is shown in front of you and blocks nothing (memory).

### Movement
- **Walk and run**: walk speed plus a run key (memory: no stamina).
- **Jump**: a short hop used to climb onto boxes and ledges (memory: about one box high with a boost from standing on a box).
- **Ladders**: the editor ladder defaults to 3 segments; climb up and down while holding forward or back.
- **Fan flight**: standing in a fan's stream lifts the player or a box; push speed 9.0, stream 4.0 x 1.5 x 1.5 by default, air control 0.4 (you can steer a little while floating).
- **Stacking and climbing on boxes**: boxes can be stacked and used as steps; a box can also be carried up a fan stream.
- **Falling**: no fall damage is recorded (memory); only a "death area" kills.
- **Respawn at checkpoint**: after death you return to the last checkpoint with the room as it was.

### Puzzle tools (the part this breakdown is for)
- **Jammer**: portable; carried, placed on the floor or on a box; while placed within range it switches off plasma doors, mines and turrets; can be set to jam a target when the level begins. The only tool you have at the very start; every other tool is a reward.
- **Connector**: portable; links a power source (generator) to a receiver in a straight beam; the beam can also be linked onward through another connector and can be put on a pressure plate.
- **Generators and receivers**: red and blue; a receiver must be fed for 1.5 s (default) before its targets switch; wrong colour does not charge it.
- **Box (cube)**: a pickable block used as weight on a plate, as a step, as cargo on a fan, or to hold a jammer or connector so that it rides a fan (a tool must sit on the box to ride).
- **Platform**: a pickable flat tile that carries items; usually used with the recording machine.
- **Fan**: fixed or movable upward air stream, may be angled, with a cover that can be fixed, attached or detachable.
- **Time recorder**: record your own actions (movement, grabs, plate presses), then a ghost copy replays them while you do something else; you can add pause points during recording; no settings.
- **Crystal refractor (light switch kind)**: Wikipedia lists "crystalline refractors" as a tool for light switches; the editor reference has no such device, so its exact numbers are not confirmed (memory: a mirror that bends a beam).
- **Pressure plate**: pressed by the player, a jammer, a connector or a box; releasing it deactivates targets.
- **Switch**: a lever or toggle you press; start state set per puzzle (default off).
- **Plasma door**: closed barrier 3.0 m high and 6.0 m long by default; opens when jammed or when linked to an activator.
- **Lowering fence**: a barrier that drops when activated; cannot be jammed; often a shortcut back.
- **Plasma barrier**: an invisible-until-touched wall 2.0 high and 4.0 long that stops you carrying devices past it, to keep tools inside their room.
- **Locked gate and key**: a key picked up elsewhere opens only its linked gate.
- **Detector area and trigger**: invisible zones; entering turns targets on, leaving turns them off; a trigger can delay a signal, show a message or end the game.
- **Death area**: a zone that kills on entry (water-like pits, drop zones).
- **Checkpoint**: saves where you respawn.

### Guardians and hazards
- **Mine (drone)**: stands still unless it has a path; kills you within 5.0 m and can carry a box; waits a set time before patrolling; each marker points to the next and the last one reverses the route.
- **Passive mine**: like the mine but pushes you away instead of killing.
- **Auto turret**: fires within 10 m (minimum 1 m); its yaw sweeps -45 to +45 degrees; activators switch it on and off; a jammer silences it.
- **Wikipedia's flyers**: drones that blow up when you come close; same behaviour as the mine entry, and also silenced by jammers.

### Collectibles and rewards
- **Tetromino pieces**: the seven shapes I, J, L, O, S, T, Z in five colours: green, gold, red, white, blue. Green opens new areas, gold gives new tools, red is for the tower, white or grey is for a deeper secret (per search summary of the walkthrough: gray opens the sixth floor).
- **Tetromino door**: a door whose lock is a fitting board between 1x1 and 8x8; you must fit the pieces you hold; the board is solved without a timer.
- **Stars**: special collectibles hidden in or outside a puzzle; they need a surprising use of the tools; they open star doors and some boards. Total of 30 (search-result summary, not confirmed).
- **Star doors and bonus areas**: doors that need stars; lead to bonus levels.
- **Portal**: teleports to another chamber or hub of the same episode; can demand a number of stars.

### Resources, story and world rules
- **Terminals**: text pages with answer options that can switch targets on; used for story and questions. There is also a chat-style companion in the library terminal.
- **Signs**: markers that point left, right or plain towards objectives.
- **Hub worlds with gates**: three hub worlds plus a central area, unlocked by green sigils; tower entrance by red sigils.
- **The Tower**: a tall building of 5 floors plus a sixth, climbed in the late game; each floor is harder. The top is the way to the middle ending.
- **Messengers (secret)**: hidden story figures that you free; three are needed for the last ending (gamepressure).
- **Three endings**: easy (walk through a big gate after basic puzzles), medium (climb the tower to its top and finish with the fan), hard (all stars, bonus levels, three messengers, the sixth floor and a grey-sigil riddle, then a portal). A hidden extra ending also exists (Wikipedia mentions a restart path and a messenger path).
- **No clock, no fail state**: you cannot lose except by dying to a guardian; the room resets itself on death.

### Saving and UI
- **Autosave**: progress is saved at checkpoints and on solving (memory).
- **Collection screen**: lists pieces and stars you hold (memory).
- **Options**: sound, graphics, view; no combat HUD at all.

## 3. Themes and features

- **Calm ruin worlds**: sunlit ancient-looking ruins and green gardens, with a tidy sci-fi feel inside the test rooms; we use a plain mixed-era look in PS1 style.
- **Three hub worlds**: each has its own look (one mild, one dry, one cold or stormy; memory), each reached by a gate.
- **Test chambers**: small enclosed rooms with walls that show the shape of the problem.
- **A tower to climb**: a vertical late-game place with a sky view.
- **Voice and philosophy**: a god-like narrator voice and a library chat; the questions are about minds and choices. We replace both with our own quieter voice.
- **Collectible tile pieces**: seven shapes that fit together.
- **Hidden extras**: stars and messengers rewarding odd use of tools.
- **Bonus areas** for star holders.
- **Tone**: quiet, thoughtful, no combat, no time pressure.

## 4. Level layout and count

- **Layout style**: a small hub with paths to separate closed chambers; each chamber is one room (or two linked rooms) with a clear start, a clear exit and one collectible.
- **Counts**: over 120 puzzles in total (Wikipedia). Three main worlds, each in seven numbered parts in the walkthrough; the tower has 1 introduction part and 5 floors plus a sixth-floor ending; 3 bonus star worlds; the bonus stage has 8 guide entries.
- **Sizes**: a chamber is a few tens of metres across (memory); doors are 3 x 6 m; tetromino boards 1x1 to 8x8.
- **Progression and gates**: start with only the jammer -> each green piece set opens a new area; gold pieces give the next tool; red pieces open the tower; stars open bonus; grey opens the sixth floor.
- **Order of tools** (looked up only for some): the recorder appears in the middle of World B (gamepressure B4 intro); the rest is from memory: jammer, then connector, then box and fan, then recorder, then refractor.
- **Run length**: about 10-15 hours (memory).
- **Not recorded**: any chamber layout, solution or the order of puzzles.

## 5. Everything with AI

Replacement rule: keep behaviour exactly; new thing altogether. Mines, passive mines and turrets are the only opposing AI; ghost clone is a gameplay tool; terminals are scripted.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Mine (explosive drone) | Idle until a path is given; patrols along markers and reverses at the end; kills within 5.0 m by blowing up; can carry a box on its back; jammer switches it off. | **Hover bug** [`hover_mine`] with a new red-and-yellow shell; drifts along a path |
| E2 | Passive mine | Same patrol; on touching you it bumps you away instead of killing. | **Bumper puff** [`spore_puff`] floating, soft and orange |
| E3 | Auto turret | Fixed on a wall or floor; sweeps -45 to +45 degrees; fires within 10 m (min 1 m); can be switched by an activator; jammer silences it. | **Beam post** [`turret`] recoloured; new look: tall thin lamp-post gun |
| E4 | Recorder ghost | Replays exactly what you recorded (move, grab, plate press); fixed route; no senses. | **Echo shade** (new model: a pale see-through copy of the player body, using the player's clips) |
| E5 | Floating guard drones in the hub (Wikipedia) | Drift on a route; detonate when you come near; jammer works. | **Lantern gnat** [`security_drone`] |
| E6 | Narrator voice and library terminal | Scripted; no movement. | Text panel only; our own lines |
| E7 | Messengers | Static figures; appear after a condition. | **Hooded statue** [`mannequin_torso` on a plinth] |
| E8 | Boxes on fans | Not AI; physics objects ridden up air. | Prop [`crate`] |

## 6. Goals and achievements

- **Goal**: collect enough tile pieces to open every area, climb the tower, and pick one of the endings; stars and messengers are the optional hard goals. **Lose**: none except dying and respawning.
- **Achievement kinds** (our words): 1. open the first door with the starting tool; 2. get the second tool; 3. solve a room with one tool only; 4. fit a board of each size; 5. use a fan to cross a gap; 6. ride a fan with a tool on a box; 7. record a ghost and use it as a weight; 8. jam a guardian; 9. be caught by a guardian once; 10. open a star door; 11. find a star hidden outside a room; 12. find a messenger; 13. finish the first world; 14. finish the second; 15. finish the third; 16. climb to the fifth floor; 17. reach each of the endings; 18. solve a room faster than a short time; 19. talk with the terminal for every answer; 20. collect every piece colour.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, Elohim (the narrator), Milton (the library chat), Uriel, Admin and the DLC cast | Our own narrator and companion with different names and lines in the record text |
| The sigil pieces called sigils and the tetromino-as-sigil framing | **Tiles** or **rune plates** in our own words |
| The Tower and its floors as the one climb; the forbidden-fruit story; the ending text and philosophy | A different tall structure and a different late story; our own endings |
| Every actual puzzle, chamber, hub map, star hiding place, riddle and terminal text | Our own chambers made from kinds and rules only |
| The exact list of tools as a set (jammer, connector, box, fan, recorder, refractor) | Our own six tools with new names and shapes (see section 9) |
| Messengers, grey and gold sigil colour roles, 3-endings tree | Our own collectible colours and ending conditions |
| Art, voice and music | Our PS1 assets, `sounds.json` |

Not-allowed list for a building agent: no puzzle layouts, no copied chamber shapes, no star or secret locations, no text or voice lines, no tool names, no names above, no music. Report each avoided copy with where its replacement lives.

## 8. Match against what we already have

Base it would run on: the **walking sim** (`game.cpp`: first-person walk, pickups, lids, levers, a goal), with a fixed level of record `items`. It has no physics objects, no carrying, no beams, no recording, and no enemies. WHAT_WE_HAVE says no moving platforms, triggers, doors with keys, hazards or enemies exist in the fixed level, and no pause for rigid bodies. So most rows score low; models exist for many props.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 First-person view | first person camera (`game.cpp look`) | 90 | Use as is |
| M2 Aim and reach | `Sandbox::looked_at` (sandbox only), pick-up in walking sim | 40 | Add an interact ray in the walking sim |
| M3 Walk and run | walking `mover` (no sprint) | 70 | Add a run speed in the record |
| M4 Jump | `mover` jump 1 m | 90 | Data only |
| M5 Ladders | `_on_ladder` (sandbox), `ladder` model | 40 | Port to the walking sim |
| M6 Fan flight | none (no lift zone) | 10 | A zone that adds upward speed to the body and to objects |
| M7 Stacking and carrying boxes | none (no rigid bodies, no carrying) | 5 | Carried-object system, snap-stacking |
| M8 Falling and death area | fall out of world returns you; `harms` blocks in sandbox | 40 | A zone that sends you to the checkpoint |
| M9 Checkpoint respawn | `checkpoint_flag` model only; sandbox bed respawn | 25 | Respawn point at flag |
| M10 Jammer tool | none | 0 | A carried item with a radius that disables targets |
| M11 Connector and beam | none | 0 | Carried item; line trace between nodes |
| M12 Generator and receiver (colours, 1.5 s) | none | 0 | Timed activation data |
| M13 Box (cube) as weight | `crate`, `item_crate` models only | 10 | Needs carry and weight |
| M14 Platform that carries items | none; `platform_floating` model | 5 | Moving platform with riders |
| M15 Time recorder and ghost | none | 0 | Record input stream, replay on a copy |
| M16 Refractor | none | 0 | Reflecting beam surface |
| M17 Pressure plate | `pressure_plate` model; no trigger | 15 | Weight sensor that fires a target |
| M18 Switch | `lever` model, `lever` sound; no wiring | 30 | Lever toggles named targets |
| M19 Plasma door | `door`, `door_dungeon` models; sandbox doors | 30 | Door that opens on signal |
| M20 Lowering fence | none | 10 | A barrier that sinks |
| M21 Plasma barrier | none | 5 | A zone that strips carried things |
| M22 Locked gate with key | `key` model; sandbox gateway uses a key item | 35 | Key item opens a linked gate |
| M23 Detector area and trigger | none | 0 | Zones with enter/leave events and delays |
| M24 Death area | `harms` blocks only in sandbox | 30 | Walking sim version |
| M25 Tetromino pieces | `star`, `gem` pickup models; achievements only | 30 | Seven shape pieces and colours as data |
| M26 Tetromino board door | none (no board UI) | 5 | A fitting minigame screen, 1x1 to 8x8 |
| M27 Stars and star doors | `star` model; no counters beyond stats | 30 | A stat and a door check |
| M28 Portal to other chambers | `next` level chain (3 s after LEVEL CLEAR) | 50 | A teleport zone with a star count |
| M29 Terminals with answers | `computer_console`, `crt_monitor` models; no dialogue boxes | 10 | Text panel with choices |
| M30 Signs and direction marks | `signpost` model; no markers | 40 | A pointer prop |
| M31 Hub with gated areas | worldgen `gate_every`, "GATE n FOUND" | 40 | Gates that need a piece count |
| M32 Tower of floors | none (no stacked levels) | 10 | Level chain with a vertical look |
| M33 Endings tree | `win` event only | 15 | Branch on stats at the end |
| M34 Messengers and secrets | `secret_found` sound; none | 10 | Hidden props with conditions |
| M35 Save of progress | `levels.json` level reached only | 20 | Save pieces and stars too |
| M36 No fail state | walking sim has none | 95 | Same |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Patrolling mine | `hover_mine` model [flyer]; creatures only wander in walking sim | 15 | Path patrol and a kill radius |
| E2 Passive mine | none | 10 | Same with a shove |
| E3 Turret sweep | `turret` model [static], sandbox ranged creatures | 25 | Sweep arc and bolts in the walking sim |
| E4 Recorder ghost | none | 0 | Playback actor of the player kit |
| E5 Hub drones | `security_drone` [static] | 15 | Drift path |
| E6 Narrator and terminal | HUD text | 20 | Panel and voice lines |
| E7 Messengers | `mannequin_torso` | 70 | Static prop |
| E8 Boxes on fans | `crate` | 20 | Needs physics |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Closed chambers with one reward | fixed level with `goal` | 40 | Many records chained |
| F2 Three hub worlds | endless worldgen / `next` chain | 35 | Records with gates |
| F3 Tool-by-tool introduction | none | 5 | Sequence in records |
| F4 120+ puzzles | none | 0 | A kinds-and-rules generator is out of scope |
| F5 Tower with six floors | level chain | 15 | |
| F6 Three bonus star worlds | none | 10 | |
| F7 Wall-mounted lights and calm ruin look | PS1 renderer, ruin props (`broken_pillar`, `pillar`) | 80 | Data |
| F8 Sound and ambience | `sounds.json` (door, lever, secret_found) | 75 | Pick ids |
| F9 Achievements | `achievements.cpp` | 55 | New counters needed |
| F10 Auto-player | walking-sim bot | 10 | Knows nothing of puzzles; the bot cannot play these rooms |

Counts: mechanics 36 + AI things 8 + features 10 = 54 rows. At 80 or more: M1, M4, M36, F7 = 4 of 54 (about 7%).

## 9. To build (everything under 80)

Code:
1. **Interact and carry**: ray pick, hold, drop, stack, simple rigid boxes (M2, M7, M13, M14, E8).
2. **Signal network**: plate, switch, receiver, door, fence, trigger, detector, with delays (M12, M17-M20, M23).
3. **Beam tools**: connector, jammer radius, refractor (M10, M11, M16).
4. **Fan lift zone** (M6) and ladders in the walking sim (M5).
5. **Recorder ghost** (M15, E4).
6. **Guardians**: patrol path, kill radius, sweep arc turret, passive bumper (E1-E3, E5).
7. **Piece board screen and star counters** (M25-M27).
8. **Hub gates, tower chain, endings and saves** (M28, M31-M35).
9. **Terminal text with choices** (M29).
10. **Walking-sim bot for puzzle rooms** (F10) - likely out of reach; the bot cannot solve them.

Model / art: Hover bug, Bumper puff, Beam post look, Echo shade, Hooded statue, a box with glowing seams, a jammer, a connector, a fan with a cover; picture wanted: a chamber wall style with beam lines (for the beam tool look).

## 10. Not verified

- Looked up: Wikipedia (release 2014, engine, over 120 puzzles, tools, drones, recorder, endings, DLC date); the developer's Device Reference (all editor numbers: door 3.0 x 6.0, fan 9.0 and 4.0 x 1.5 x 1.5 and air control 0.4, receiver 1.5 s, mine 5.0 m, turret 10 m and -45..45, barrier 2.0 x 4.0, board 1x1 to 8x8, ladder 3 segments, five colours, seven shapes); gamepressure (7 parts per world, tower 5 floors plus a sixth, three endings, recorder arrives in B4, 3 bonus star worlds).
- From a web-search summary only: 30 stars, 49 red sigils, 9 grey sigils; gold = tools, green = areas, red = tower, grey = sixth floor.
- From memory: walk and run speeds, jump height, reach distance, autosave rules, tool order, run length, hub looks, size of chambers, how the recorder and refractor behave in detail.
- The Fandom wiki refused; no page there was read.
- Our side from WHAT_WE_HAVE only; no code opened. The walking-sim bot score assumes it cannot do puzzle rooms.
- Owner decision: the guardian drone and a voice that talks about the mind are trademark gimmicks; behaviour kept, look and wording changed.
