# Breakdown: N++ (2015, single player plus local co-op and race; the Ultimate Edition content included)

Facts come from Wikipedia (N and N++ pages), the game's official site (nplusplus.org), a PC Gamer review, review round-ups, and a public GitHub port of the movement and entity rules (abedley/ninja, a clone, not the original code). Items marked (memory) were not found. Fandom, where the entity wiki lives, refuses automated reads, so the enemy list is partly from memory.
Our project facts come from `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

A one-screen momentum platformer: a tiny ninja runs, jumps, wall-jumps and slides through a room of solid tiles and slopes, grabs optional gold, hits a switch and reaches the exit door before a shared clock runs out. One touch of any hazard, or a hard landing, kills at once and the same room restarts in a blink. What cannot go: the inertia-based, slope-launching movement; one-hit death with instant retry; the switch-then-door goal; gold that buys time; and levels that fit one screen and are read in a second.

## 2. Mechanics

Numbers marked "clone" come from the GitHub port and were checked against the original's reference only by that author; the original runs at 60 steps a second and a tile is 24 px (the clone stores positions in 6 px units, 4 per tile).

**View and loop**
1. **View (single screen)**: fixed 2D side view, the whole level on screen, no scrolling; levels are about 31 x 23 tiles (memory).
2. **Level restart (instant retry)**: death or quit restarts the level at once; there is no life count (memory). A "suicide" key restarts on demand (it exists in the first N; memory for N++).
3. **Episode timer (time limit)**: five levels share one clock in an episode. The first N started it at 90 s for the five; the clone starts at 30 s. Time left carries into the next level. The clock starts at the first input and kills at zero.
4. **Gold (pickups)**: each piece adds 2 s (confirmed for N, and in the clone); collecting all of a level's gold is a score goal (memory), optional.
5. **Switch and door (switches and levers)**: a switch opens the exit door; the door (radius 12, clone) completes the level once the switch is hit. Some levels hold several switches and doors (found in N).
6. **Score**: time left at the end of an episode (N); N++ ranks you on online boards per level (official site: online high scores for every level).

**Movement**
7. **Run (new mechanic)**: the ninja accelerates along the floor and keeps speed; direction change takes time (inertia is the game's signature: the PlayStation write-ups describe an exaggerated sense of inertia).
8. **Jump (variable jump)**: height depends on how long the button is held and on speed and surface angle (Wikipedia).
9. **Wall jump and cling**: touching a wall in the air makes the ninja cling and slide; a jump kicks off it. The clone's ninja has a collision circle of radius 10 px.
10. **Slopes (new mechanic)**: mild and steep ramps (two tiles each); running up one converts speed to height; the ends of a slope act as launch ramps; steep slopes can be climbed with speed and slid down.
11. **Greased/slippery walls (surface grip)**: in the clone, "greased" tiles give no grip on their sides.
12. **Fall death (new mechanic)**: a landing from too far up kills (clone and N; the limit is about 4-5 tiles, memory).
13. **Crouch and drop**: down input crouches; no combat moves exist (memory).

**World pieces (non-living)**
14. **One-way platform (new mechanic)**: a 24 px surface solid only from its facing side (clone).
15. **Launch pad (bounce pads)**: throws the ninja at 3.4 px a frame, 6.9 straight up; a jump within 3 frames of the throw adds height (clone). Pads can float.
16. **Bounce block (bounce pads)**: a block that springs and squashes under weight (memory).
17. **Mine (hazards)**: static, radius 4, kills on contact (clone).
18. **Toggle mine (hazards)**: starts safe (radius 3.5); touching it arms it (radius 4.5); once you step off it goes live, so the way back is deadly (clone). Toggle gold works the same way for gold (the clone says it is not in N++).
19. **Locked door and key (keys and locked doors)**: the switch is the "key" (radius 6 in the clone); other doors (locked, trap) exist (the clone lists "other doors" as a separate work item).
20. **Death ball and rolling hazards**: a ball that rolls and bounces (memory).

**Players and modes**
21. **Solo (levels)**: the campaign in columns of episodes; Ultimate Edition totals 4,340 levels (Wikipedia and the Xbox store). Launch-era counts differ: 2,360 (PlayStation blog title) and 1,125 levels in 225 episodes (PC Gamer).
22. **Co-op (co-op partner bot)**: up to four players locally, all must reach the exit (official site; reviews call it the co-op game of choice).
23. **Race (bot racers)**: competitive local play, first to the exit wins; "over 300" co-op and race levels in one review.
24. **Ghosts and replays (replay ghost)**: the best run can be replayed as a ghost (memory); online boards hold replays (memory).
25. **Level editor and sharing (new mechanic)**: a built-in editor makes levels and shares them worldwide (official site); a reviewer called it convoluted.
26. **Colour schemes (new mechanic)**: 119 palettes (official site). Sound: electronic soundtrack.

## 3. Themes and features

- Tone: abstract and cold; a robot-fighting sprite in a grid of tiles; no story told through text.
- Look: vector minimal, flat colours, thin outlines; the world is made of circles and squares.
- Sound: electronic music, a thin chime on gold, a hard crack on death.
- Feel: every failure costs seconds; the game teaches by retrying.
- Optional layer: gold, secret levels (official site mentions hidden secrets), leaderboards.
- Community layer: shared levels, ghosts, challenges.
- Sequel note: a multiplayer sequel is announced for 2027 (Wikipedia); not part of this edition.

## 4. Level layout and count

- Style: each level is one room of tiles, about 31 x 23 (memory), a start, one switch, one exit, 0 to about 30 gold, and 0 to about 20 hazards.
- Grouping: five levels make an episode (Wikipedia); episodes sit in columns, columns in tabs (names memory).
- Count: 4,340 in the Ultimate Edition; the base game 2,360 on PlayStation at launch (title of a PlayStation post) or 1,125 (PC Gamer); the first N had 100 episodes of five (500 levels) and N v2.0 had 120.
- Pacing: early episodes teach one idea (running, wall jump, slope launch, a drone); later ones mix hazards in tight timing; hard tiers ask for time-attack and full-gold runs.
- Progression gate: episodes unlock by clearing earlier ones (memory for exact thresholds); no map to explore.
- Run length: one level takes 10-90 s; an episode a few minutes.
- Our record of it: style, rules and counts only; no level is copied.

**Units in play order** (the original's own units; sources in section 10). Every level is one abstract room of tiles (no kind of place). The tab names and episode counts per tab are memory; the five-level episode is sourced:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | The first episode of the intro tab: five one-screen rooms of tiles (no kind of place) | 5 levels, about 31 x 23 tiles each (memory) | about 3-6 minutes with retries (memory; a level is 10-90 s) | Run with inertia, held jump, wall jump, the switch and exit door, gold, mines, the shared clock |
| 2 | The rest of the intro tab | about 20-25 episodes (memory) | about 2-3 hours (memory) | One idea per episode: slopes, launch pads, one-way platforms, thwumps, the first drones |
| 3 | The main solo tab | several hundred episodes (memory; the base game's total is 1,125 to 2,360 levels by source) | many hours (memory) | Mixed hazards, chaingun and laser drones, turrets, tight timing |
| 4 | The legacy and later tabs, then secret levels | the rest of the 4,340 levels (Ultimate Edition, Wikipedia) | 100 hours and more (memory) | The hardest timing, full-gold runs, hidden levels |
| 5 | Co-op and race tabs (local) | "over 300" levels (a review) | about 2-5 minutes an episode (memory) | Two to four players at one exit; first to the exit wins |

**Unit 1 for our build**: one episode of five one-screen tile rooms (no kind of place: an abstract room of tiles), each with a switch, an exit door, a few gold and mines, under one shared clock, about 3-6 minutes (memory).

## 5. Everything with AI

Class: "touch" = dies if it touches you; N++ has no health or damage numbers, the ninja always dies in one hit. The numbers in the middle column are the ones I could look up; the rest is (memory). The replacement keeps behaviour, changes shape, name and look. Where a catalog model is named it is a finished `assets/enemies/<key>` or prop.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Zap drone (also called a patrol drone) | Floats along a preset path; kills on touch; runs one of six movement patterns that are fixed per drone (fan wiki summary): along walls clockwise or counter-clockwise, back and forth, and others. Never reacts to the player. | **Ember mote** [`fire_sprite`]: small floating flame wisp that hugs walls in one set pattern. |
| A2 | Chase drone | Drifts toward the player while in sight and in range, slower than the ninja, bounces off walls, kills on touch (memory for numbers). | **Peeper** [`floating_eye`]: eyeball that rolls toward you when it sees you. |
| A3 | Laser drone | Follows a patrol pattern; fires a fixed beam in a set direction; the beam kills while it lasts (memory for timing). | **Beam bug** [`security_drone`]: egg-shaped hover robot with a side lens that flashes a line. |
| A4 | Chaingun drone | Patrols; when you are in sight it shoots a burst of small bullets at you, then pauses; bullets die at walls (memory). | **Pellet saucer** [`tiny_ufo`]: tiny saucer with a nozzle that spits a burst of pellets. |
| A5 | Pulse drone (the fan wiki lists five drone types; the fifth could not be confirmed) | Memory: patrols and sends out a ring that kills inside its radius. | **Ripple jelly** [`jellyfish`]: bell that pulses a ring of light. |
| A6 | Floor guard | Walks along a floor or wall, turns at ledges, kills on touch; a variant climbs walls (memory). | **Plodder** [`rat`]: low scuttler that runs along the floor and turns at edges. |
| A7 | Thwump | A heavy block that waits until you are in line in its open direction, slams that way, then drifts back slowly; deadly only on the slamming face (memory). | **Snapper** [`snapping_clam`]: ribbed clam that lunges shut sideways when you pass its open mouth, then reopens slowly. |
| A8 | Shove thwump | Block that shoves instead of crushing when pushed against a wall; you can ride its motion (memory). | **Gatecrasher** [`treasure_mimic`]: chest-shaped block that rams sideways and slides back. |
| A9 | Gauss turret | Fixed turret that aims and shoots a beam at the player in sight, with a charge tell (memory). | **Bolt post** [`turret`]: eight-sided emplacement that tracks and fires after a short glow. |
| A10 | Homing rocket/mine launcher (memory) | Launches a slow homing missile that dies on walls; reload several seconds. | **Seeker bat** [`bat`]: small bat that flies after you and bursts on walls. |
| A11 | Death ball (memory) | A fast ball that bounces on all surfaces and kills on touch. | **Rollrock** [`boulder_round`]: round rock that bounces around the room. |
| A12 | Mine | Static, touch kills (clone: radius 4). | **Puffer** [`spore_puff`]: squat spore ball that stays put. |
| A13 | Toggle mine | Safe, then armed after you step on it, live after you leave (clone). | **Sleeper bloom** [`carnivorous_plant`]: closed bud that opens its teeth once stepped on and stepped off. |
| A14 | Other players in co-op and race | The AI must play as a human racer: take the shortest line to the switch, wait at doors for co-op partners, grab gold only when time allows, retry on death at once, and in a race never wait. | A bot with the same three modes: finishes a level 70-120% of an average human's time, makes one mistake per 10 s on hard levels (memory for human average). |

## 6. Goals and achievements

- Win: clear the switch and door on each level before the clock hits zero; complete all five levels of an episode.
- Lose: touch a hazard, fall too far, or let the clock reach zero; you restart the level.
- Long goals: clear every episode, collect all gold, beat a ghost, top a leaderboard (official site says online high scores).
- **Goal**: clear every episode before its clock runs out, then chase full gold and best times.
- **Win**: clear the switch and door on each of an episode's five levels before the clock hits zero.
- **Lose**: touch a hazard, fall too far, or let the clock reach zero; the level restarts.

**Unit 1 must-complete** (each one a check can tell is done):
- Hit the switch and reach the exit door of the first level.
- Clear all five levels of the first episode before the shared clock reaches zero.
- Pick up at least 5 gold in the episode.
- Wall-jump once to reach a ledge.

Achievement kinds, in our words:
1. Clear your first level.
2. Clear a whole episode.
3. Clear a column of episodes.
4. Collect every piece of gold in a level.
5. Collect every piece of gold in an episode.
6. Clear a level with under a tenth of the clock used.
7. Clear a level without touching a floor after the first jump.
8. Wall-jump up a tall shaft.
9. Launch off a slope across a gap.
10. Use a launch pad then a mid-air jump.
11. Dodge a thwump by a hair.
12. Survive past a chain of drones.
13. Beat a ghost replay.
14. Clear a co-op level with all four players.
15. Win a race.
16. Make and publish a level.
17. Play a level someone else made.
18. Clear a secret level.
19. Retry a level 50 times and still clear it.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name "N++", the ninja character | Our hero: a streamer preset or `h_*` body (e.g. `s_ninja`) named differently, plus a new title |
| Specific levels, episodes and their order | Our levels built from rules and counts in section 4, built by our level tools |
| Drone, thwump, floor guard, turret, mine names and art (A1-A13) | Section 5 names and models |
| Sound set and soundtrack | `assets/sounds` ids; a new music loop |
| Colour scheme names | Our own palette names |
| Menu layout, tab names, editor UI | Our menu text |

Not allowed for a building agent: any copied level, episode name or tile layout; the character look; the soundtrack; the wording of the original's tutorials.

## 8. Match against what we already have

Base it would run on (corrected 30 Nov 2026): the **walking sim** in **side view** (finished) with the **platformer move set** (speed-fading acceleration, variable jump, coyote time, wall jump, bounce pads; finished), **level pieces** (switch, door by flag, key and locked door, one-way gate, spike hazards, exit, moving platforms), **walking-sim combat** for drones and turrets, the HUD `timer` and counters, and `collectibles`. Missing: slopes that launch (walls are boxes only, no ground-slope walls), fall death, the toggle mine, thwumps, the clock carry-over across an episode and a tile editor.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Side view, one screen | side view mode (finished) | 85 | Fit the room on screen |
| 2 Level restart on death | spike hazard death returns to a continue point or the start | 70 | Instant restart without combat |
| 3 Episode clock | HUD `timer` counting down then `lose` | 60 | Carry-over across an episode new |
| 4 Gold adds time | `collectibles` and pickups | 60 | Gold adds seconds new |
| 5 Switch and door | level pieces: `switch` sets a flag, `door` opens by flag, `exit` wins | 85 | Use |
| 6 Score and boards | high-score table; leaderboard saved best (no screen) | 40 | Per-level board screen |
| 7 Run with inertia | platformer acceleration fading with speed, friction | 60 | Low-friction inertia tuning |
| 8 Jump (held height, speed, angle) | platformer variable jump | 85 | Speed coupling as data |
| 9 Wall jump and cling | platformer `wall-jump` | 80 | Cling and slide tuning |
| 10 Slopes launch | platformer (box walls only, no ground-slope walls) | 20 | Slope launch new |
| 11 Greased walls | `surface-grip` id; nothing for wall grip | 20 | Greased wall kind new |
| 12 Fall death | sandbox fall damage only | 15 | Death on height new |
| 13 Crouch/drop | None | 0 | Skip or new |
| 14 One-way platform | level pieces `one_way` gate (through along its yaw) | 50 | Solid-from-above platform new |
| 15 Launch pad | platformer `bounce-pads` | 80 | Throw numbers as data |
| 16 Bounce block | platformer `bounce-pads` | 60 | Squash under weight new |
| 17 Mine | level pieces `hazard` spikes (a death without combat) | 70 | Round mine model |
| 18 Toggle mine | hazard pieces with flags | 40 | Arm-then-live states new |
| 19 Other doors, key | level pieces `key` and `locked_door` | 85 | Use |
| 20 Rolling death ball | ball physics (bounce) | 40 | Kill on touch |
| 21 Solo campaign structure | `next` chain and level select | 60 | Episodes of five |
| 22 Co-op 4 players | seats: 2-4 bodies in one world (walking sim) | 50 | All at the exit rule; bots in seats |
| 23 Race mode | race manager (untested); seats | 40 | First to the exit |
| 24 Ghost replay | replay-ghost logic (extras_a, not wired) | 30 | Wire record and replay |
| 25 Level editor and sharing | level editor: pieces and creatures with links | 40 | Tile painting; sharing out of scope |
| 26 Palettes and sound | Genre fonts, 54 sound ids | 40 | New palette per record |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Zap drone patrol | level `platform` movers on loops; combat creatures | 40 | Wall-hugging path patterns |
| A2 Chase drone | walking-sim combat chase | 55 | Side view plane |
| A3 Laser drone | combat bolts; guns | 45 | Fixed beam timing |
| A4 Chaingun drone | walking-sim combat ranged kinds | 55 | Burst then pause |
| A5 Pulse drone | `area` attack | 25 | Ring on a timer |
| A6 Floor guard | walking-sim combat walkers | 50 | Turn at ledges |
| A7 Thwump | None | 5 | Block mover with triggers |
| A8 Shove thwump | None | 0 | New |
| A9 Gauss turret | `turret` ranged kind in combat | 55 | Charge tell |
| A10 Homing rocket | Bolts (not homing) | 15 | Homing |
| A11 Death ball | ball physics bodies | 40 | Kill on touch |
| A12 Mine | `hazard` level piece | 70 | Use |
| A13 Toggle mine | hazard pieces with flags | 40 | Three states new |
| A14 Bot co-op/race players | side-view auto-player; seats | 40 | Racer and co-op play with timing |
### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 One-screen fixed levels | fixed level boxes and models in side view (finished) | 80 | A side camera that fits the room |
| F2 Five-level episodes | `next` chain | 60 | Group records |
| F3 Thousands of levels | One record per level | 10 | Generate levels from rules |
| F4 Hazard mix | hazards and creatures as level pieces | 60 | Mix by rule |
| F5 Minimal vector look | PS1 renderer | 20 | A flat unlit palette mode is not present; keep PS1 |
| F6 Electronic music | Two music loops only | 20 | One new loop |
| F7 HUD timer and gold | HUD `timer` and `counter` widgets | 75 | Time and gold |
| F8 Menu and level pick | level select (a hop on one map) | 40 | Episode pick screen |
| F9 Achievements list | `achievements.cpp` (data only) | 60 | New data list; new counters need code |
| F10 Leaderboards | leaderboard: saved best, no screen yet | 40 | Local best times |
| F11 Unit 1: one episode of five tile rooms under one clock | side view, platformer set, level pieces, HUD timer | 70 | Clock carry-over and fall death new |

Counts: mechanics 26 rows, AI 14 rows, features 11 rows, total 51. At 80 or more (after the 30 Nov 2026 rescore): 7 (rows 1, 5, 8, 9, 15, 19, F1) of 51 (14%; was 0 of 50).

## 9. To build (everything under 80)

Code (ordered by how much it unblocks)
1. Slopes and momentum on the platformer move set (side view, held jump and wall jump exist): slope launch, low-friction inertia, wall cling, fall death, instant restart without combat (rows 2, 7, 10-13).
2. Hazard framework in the walking sim: touch-kill zones with states (mine, toggle mine, thwump, death ball) (rows 17-20, A7-A8, A11-A13).
3. Timer plus gold pickups and episode carry-over, switch and door (rows 3-5).
4. Enemy movers on fixed levels: patrol patterns, chase, burst fire, beam, ring (A1-A6, A9-A10).
5. One-way platform, launch pad, bounce block tiles (rows 14-16).
6. Multi-body co-op and race with AI bots (rows 22-23, A14).
7. Ghost record and replay; local best times (rows 24, F10).
8. Tile-based level editor (rows 25, F3).

Model / art
- New models: none needed, replacements are in section 5. `hover_mine` could be a second mine look.
- picture wanted: a one-screen test level layout in the PS1 style, for the camera to be tuned against.

## 10. Not verified

Looked up: Wikipedia (N++, N), nplusplus.org (modes, features, 119 colour schemes, editor), PC Gamer and other reviews through search summaries (level counts, co-op and race), the abedley/ninja clone README (entity radii, pad speeds, time rules; this is a clone, not the original), a search summary of the N fan wiki (drone types).
Still from memory: level size (31 x 23 tiles), fall-death height, bounce block, death ball, homing rocket, gauss turret, pulse drone, chase-drone numbers, laser and chaingun timing, secret level rules, ghost replay, locked door kinds, the 90 s start in N++ (N: 90 s from Wikipedia; the clone uses 30 s), the average-player timing used for the bot.
Edition doubt: the N fan wiki claims "five drone types" but the search summary named four; the fifth is a guess. Level counts conflict across sources.
Trademark flags for the owner: the drone and thwump roles are the game's signature; behaviours kept, looks and names changed.
Our project: all from WHAT_WE_HAVE; the side camera was not run (WHAT_WE_HAVE says no record uses it).
Deepen pass (30 Nov 2026): no new lookup. From memory: the tab structure and its episode counts, every minute figure, the co-op episode length. Added the unit table (5 rows; every level is an abstract tile room, no kind of place), the unit 1 line, bold Goal/Win/Lose, unit 1 must-complete, row F11; tagged 22 section 2 names (16 mapped, 6 new mechanic). Rescored 39 stale rows against WHAT_WE_HAVE (side view mode, platformer move set, level pieces, walking-sim combat, HUD timer and counters, `collectibles`, seats, race manager, replay-ghost logic, level editor, high scores and leaderboard): 0% -> 14%; corrected the section 8 base line and section 9 item 1.
