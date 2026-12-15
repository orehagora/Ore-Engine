# Breakdown: 1080° Snowboarding (1998, Nintendo 64, single player and two-player split screen; other riders are AI)

Facts came from the Wikipedia article on the game (modes, riders, boards, tricks, courses, AI criticism) and web-search summaries of a Wikipedia mirror, MobyGames, TV Tropes and a review (race lives, difficulty names). The manual PDF could not be decoded; Fandom, StrategyWiki and GameFAQs were not tried. Our side comes from `library/titles/WHAT_WE_HAVE.md` only.
Numbers marked "(memory)" could not be confirmed and are repeated in section 10.

## 1. Core idea

A snowboarding game on the Nintendo 64: ride down a snowy mountain, carve turns, and fly off jumps. Race modes ask you to reach the bottom before computer riders; trick modes ask you to score points with grabs and spins in the air. Weight, speed and board choice change how the rider handles. Cannot be removed: a physical downhill slide that speeds up and slows with the slope and snow, steering by weight and edge, jumps with real airtime, trick inputs that cost air time and risk the landing, and opponents who ride the same course by the same rules. Without those it stops being a snowboarding game.

## 2. Mechanics

### Camera and view
- **M1 Chase camera**: third-person camera behind and above the rider, follows the heading and speed (distance and height values from memory).
- **M2 Speed framing**: camera pulls back and the picture shakes slightly as speed rises (memory).
- **M3 Replay or alternate view**: a choice of at least one other camera angle (memory).

### Movement
- **M4 Downhill slide**: the rider accelerates downhill with gravity; speed is limited by drag, snow type and board.
- **M5 Carving**: left and right on the control stick turns the board; harder lean means a tighter arc and more speed lost.
- **M6 Edge grip**: boards differ in balance and edge control, so some slide wide and some bite hard (eight boards at the start, one more to unlock).
- **M7 Crouch**: holding a crouch gives tighter turns and less air drag.
- **M8 Jump charge**: a held crouch released at a lip gives extra height (memory).
- **M9 Airtime**: leaving a lip or kicker is ballistic flight; height and distance come from speed and lip angle.
- **M10 Landing**: a landing is judged by how level and straight the board is; a good one keeps speed, a bad one costs speed or falls.
- **M11 Snow types**: soft fluffy snow slows and drags; packed snow is fast and grips; ice patches slide (ice from memory). The game is known for a snow look that reacts to light.
- **M12 Solid scenery**: trees, rocks, fences and walls stop or knock down the rider (kinds from memory).
- **M13 Wipeout**: a fall, a heavy hit or a bad landing throws the rider down; getting back up costs a few seconds (memory).
- **M14 Course edges**: invisible or physical barriers keep the rider on the course; a rider sent off is reset (memory).

### Tricks
- **M15 Grabs**: a trick button held with a stick direction grabs the board in the air; one of two trick families.
- **M16 Spins**: circular stick motion spins the rider; the other trick family.
- **M17 Trick count**: 24 tricks plus 5 secret ones. The 1080 spin is the hardest and needs nine separate actions.
- **M18 Combos**: grabs and spins chain in one jump for more points.
- **M19 Trick scoring**: points rise with trick complexity, combo length and time taken; in race modes tricks add score but do not change who wins.
- **M20 Trick risk**: a trick not finished before landing causes a fall (memory).

### Modes
- **M21 Match race**: the player races AI riders in a run of races; difficulty normal, hard or expert changes how complex and how many races; the player gets three chances to beat the AI before the game ends.
- **M22 Time attack**: one rider alone against the clock on a chosen course.
- **M23 Trick attack**: perform a series of tricks over a chosen course; the player cannot be damaged in this mode.
- **M24 Contest**: score by tricks and by riding past flags (flags give points); runs on several courses plus a big jump and half-pipe stage (three courses, memory).
- **M25 Two-player race**: split screen race of two humans (in the game the second human takes the place that the AI normally has).
- **M26 Training mode**: free practice on a jump slope or half-pipe.
- **M27 Damage meter**: fills when the rider falls or is knocked over (race modes).

### Riders, equipment, progress
- **M28 Rider choice**: five riders at the start (two from Japan, one each from Canada, USA, UK) and three unlockable; each differs in technique, speed and weight.
- **M29 Board choice**: eight boards per rider; each has its own balance and edge feel; one more unlockable.
- **M30 Unlocks**: three riders and one board are unlocked by finishing certain courses and modes (which ones from memory).
- **M31 Course count**: eight courses/levels in all (six downhill slopes, a half-pipe and a jump arena, from the search summary; the mirror lists six named courses, so the split is partly memory).
- **M32 Difficulty**: normal, hard, expert (another source says easy, medium, hard).
- **M33 Records**: best times and scores kept per course (memory).

### UI and sound
- **M34 HUD**: speed or position, lap time, trick name and points popping while in the air (memory).
- **M35 Menus and options**: rider, board and course pick screens, controller options, a pause (memory).
- **M36 Sound and music**: wind, board on snow, crash sounds, a rock and electronic soundtrack (memory).

## 3. Themes and features

- Snowy mountain slopes of several moods: bright open snowfield, forested slopes, an icy cavern, a snow village, a steep cliff run. Names and layouts are not copied.
- Mood: sporty, quick, 90s extreme sport, no story.
- Feature: snow that looks different when lit, soft against packed.
- Feature: eight riders with different handling, nine boards.
- Feature: two families of tricks with a secret top trick.
- Feature: a run of races with limited tries, like an arcade ladder.
- Feature: contest scoring with flags and tricks.
- Feature: practice slopes (jump slope and half-pipe).

## 4. Level layout and count

- Count: 8 level types (6 downhill slopes + half-pipe + jump arena, partly memory). One slope is the first to open and the others open by finishing modes.
- Layout style: a single long downhill course, 60-120 s per run (memory), with one main line and a few shortcuts; kickers and cliffs placed along it; a start gate and a finish line; flags on contest courses.
- Pacing: each slope has a gentle first section, a mid section with jumps and trees, and a steep finish.
- Progression: race ladder in match race unlocks later slopes and riders; contest and trick attack unlock others (memory).
- Run length: a race lasts about 1-2 minutes, a whole match race a handful of races.
- Rules for our own slopes: width 20-40 m, length 600-1500 m, drop 150-400 m, 3-6 kickers, 5-10 obstacle clusters, 1 half-pipe of 40 m length and walls 4 m high.

## 5. Everything with AI

Other riders are AI. They ride the same slopes by the same physics as the player. The original's AI follows a limited set of fixed routes and catches up too easily at the end of a race (reviewer complaint), so our rule is: keep these mechanics but with some route variation. Patterns are fewer than 12 because the game has no creatures; there is no enemy kind other than rivals.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Fast technical rival (rider archetype 1) | Rides a fixed racing line; high speed stat, medium weight; rarely trick-oriented (stat values from memory) | `snow_slider`, belly-sliding, own tint and name |
| A2 | Heavy rival | Slow to turn, high top speed on packed snow, hard to knock over | `snow_slider`, bigger scale, dark tint |
| A3 | Light technical rival | Quick edge changes, strong tricks, slides wide on soft snow | `snow_slider`, smaller scale, bright tint |
| A4 | All-round rival | Balanced stats; the best first opponent | `snow_slider`, middle scale |
| A5 | Unlockable rivals (3) | Higher stats, use more shortcuts; appear in later races and match race top tiers | `snow_slider` with a hat or crest part |
| A6 | Predetermined route following | Each rival follows a set path with a small side offset; falls happen at the same places, so they are predictable (reviewer note) | Same, with a random offset of 0-2 m per run |
| A7 | Catch-up behaviour | When far behind, a rival speeds up near the end so the race stays close (reviewer note, strength from memory) | Same, capped at +8% speed |
| A8 | Fall and recovery | A rival that hits scenery or lands badly falls and loses 3-5 s (memory), then rejoins the line | Same fall states |
| A9 | Player collision | Touching the player knocks both; the damage meter fills for the player | Same; rival falls too |
| A10 | Start behaviour | Rivals leave the start gate together at a similar speed | Same, with 0.3 s jitter |
| A11 | Difficulty scaling | Normal, hard, expert changes number of races and rival pace (values memory) | Three tables of speed multipliers |
| A12 | Trick behaviour in contest | A rival does a few set tricks at set jumps for contest score (memory) | Same: a list of 2-3 tricks per jump |
| A13 | Half-pipe behaviour | A rival does a scripted run of alternating tricks (memory) | Same |
| A14 | Race ladder lives | The player has three chances to beat the AI before game over | Three tries; no AI part |

## 6. Goals and achievements

Goal: win match races through the ladder, set best times, top trick scores, unlock all riders and boards, land the hardest spin. Lose: fail to beat the AI three times in match race; in contest, score under the target.

Achievement kinds (our words):
1. Finish a race in first place.
2. Win all races of a match-race ladder on each difficulty.
3. Finish a slope under a set time.
4. Land a spin of at least three full turns.
5. Land the hardest spin.
6. Chain five tricks in one jump.
7. Score above a set number in trick attack.
8. Pass a set number of flags in contest.
9. Finish a half-pipe run with ten tricks.
10. Unlock every rider.
11. Unlock the extra board.
12. Finish a race without falling.
13. Win by more than five seconds.
14. Finish a course with every shortcut.
15. Perform every grab at least once.
16. Perform every secret trick.
17. Hit a speed over a set value.
18. Land after 5 s of airtime.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title and its number mark | New title from the prompt |
| Rider names, nationalities, looks and stat tables | New riders as `snow_slider` characters with own names (record) |
| The eight courses' names, layouts, jumps | New slopes as style and counts, section 4 |
| Board list and names | Our own boards, same stat axes |
| The trick names and the exact trick list | Our own names for 24 + 5 tricks |
| The soundtrack | Original music (`music_walk` stand-in) |
| Brand logos on boards and clothes | Invented marks |

Not-allowed list: any real brand or athlete name; any real course; the exact rider list; the exact trick list; the soundtrack.

## 8. Match against what we already have

Base: the walking sim (third person, fixed level, goal, A* bot) is the nearest; the sandbox is first person and has combat but no sliding. WHAT_WE_HAVE section 1 says there are no vehicles or rigid-body physics (0-10 for ride physics).

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Chase camera | third person fixed offset | 55 | Add heading follow |
| M2 Speed framing | none | 5 | FOV and shake need code |
| M3 Alternate view | none | 5 | New camera mode |
| M4 Downhill slide | walking `move_and_slide` | 15 | Gravity-driven slide on slopes |
| M5 Carving | none | 10 | Edge and turn model |
| M6 Edge grip per board | none | 5 | Data table |
| M7 Crouch | none | 5 | New state |
| M8 Jump charge | jump 1 m | 20 | Charge-and-release |
| M9 Airtime | jump and gravity | 30 | Ballistic flight |
| M10 Landing | none | 5 | Alignment check |
| M11 Snow types | textures `snow`, `ice` none | 10 | Surface friction |
| M12 Solid scenery | box collisions in fixed level | 50 | Reuse, add knock-down |
| M13 Wipeout | knock-out screen in sandbox | 20 | Fall state |
| M14 Course edges | fall out of world | 40 | Reset |
| M15 Grabs | none | 0 | Trick states |
| M16 Spins | none | 0 | Rotation input |
| M17 Trick list | none | 0 | Data list |
| M18 Combos | none | 0 | Chain counter |
| M19 Trick scoring | none | 0 | Score model |
| M20 Trick risk | none | 0 | Landing check |
| M21 Match race ladder | achievements data | 10 | Race records |
| M22 Time attack | none | 5 | Timer |
| M23 Trick attack | none | 0 | Mode |
| M24 Contest | none | 0 | Flags and score |
| M25 Two-player race | none (AI takes second place) | 0 | Not used |
| M26 Training | none | 10 | Free slope |
| M27 Damage meter | sandbox health | 25 | Move to walking sim |
| M28 Rider choice | character select none | 15 | Menu |
| M29 Board choice | none | 5 | Menu |
| M30 Unlocks | levels reached (`levels.json`) | 25 | Extend |
| M31 Course count | `next` chain | 40 | Records |
| M32 Difficulty | none | 5 | Data |
| M33 Records | achievements save | 25 | Add times |
| M34 HUD | text label | 30 | Counters |
| M35 Menus, pause | menu, pause | 75 | Add select screens |
| M36 Sound | footstep, goal, music | 60 | New loops |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Fast rival | `snow_slider` model, wanderer AI | 30 | Model fine; riding AI is new |
| A2 Heavy rival | `snow_slider` | 30 | Same |
| A3 Light rival | `snow_slider` | 30 | Same |
| A4 All-round rival | `snow_slider` | 30 | Same |
| A5 Unlockable rivals | `snow_slider` | 30 | Same |
| A6 Route following | walking-sim bot A* | 40 | Path following on a slope |
| A7 Catch-up | none | 5 | Speed rule |
| A8 Fall and recovery | none | 5 | State |
| A9 Player collision | none | 5 | Bump rule |
| A10 Start | none | 10 | Spawn |
| A11 Difficulty scaling | none | 5 | Data |
| A12 Contest tricks | none | 0 | Script |
| A13 Half-pipe | none | 0 | Script |
| A14 Ladder lives | none | 10 | Counter |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Snowy slope kits | textures `snow`, `rock_face`, `pine_tall`, `snowy_pine`, `ice_spire`, `igloo`, `cave_mouth` | 60 | Build from pieces |
| F2 Kickers and half-pipe | `skate_ramp` | 55 | Resize pieces |
| F3 Flags, gates | `checkpoint_flag`, `start_gantry`, `goal_arch` | 80 | Reuse |
| F4 Course length 600-1500 m | fixed level | 35 | Large record |
| F5 Mode screens | none | 10 | Menus |
| F6 Rider models | `h_boarder` for the player | 75 | Reuse; riding pose needs clips |
| F7 Bot plays it | walking-sim bot | 20 | Slope-aware bot |
| F8 TV picture fit | 276 x 191 | 80 | Big HUD text |
| F9 Achievements | data lists | 60 | Add counters |
| F10 Sky and fog | PS1 fog, sky | 85 | Data |

Counts: mechanics 36 + AI 14 + features 10 = 60 rows. At 80 or more: 3 of 60 (5%): F3 flags and gates, F8 picture fit, F10 sky and fog.

## 9. To build (everything under 80)

### Code
1. Slope-riding physics (sliding, carving, snow friction, jumps, landing, wipeout): lifts M4-M14, A8, A9.
2. Trick system (grabs, spins, combos, scoring, landing risk): M15-M20, A12, A13.
3. Race and mode logic (match ladder, time attack, trick attack, contest, timer, three tries): M21-M27, A14.
4. Rival riding AI (path on a slope, catch-up, falls, stats, difficulty): A1-A11.
5. Riding camera (speed framing, alternates): M1-M3.
6. Rider and board select, unlocks, records: M28-M33.
7. HUD counters for speed, time, trick points: M34.
8. Slope-aware bot: F7.

### Model / art
- Riding poses and trick clips for `h_boarder` (crouch, grab, spin): picture wanted: a rider crouched on a board with the board flat and the arms low.
- Riding clips for `snow_slider` rivals.
- Eight board shapes (new models).
- Slope kits from existing pieces; picture wanted: a snow slope with a kicker and flags at 276 x 191.
- New race music loops.

## 10. Not verified

- Looked up: Wikipedia (release dates, modes, five plus three riders, eight boards plus one, 24 plus 5 tricks, nine-action spin, scoring rules, damage meter, three chances, difficulty names, eight levels, AI criticism); search summaries of a Wikipedia mirror (six named courses, practice mode), MobyGames (six slopes and a half-pipe, contest course count), TV Tropes (AI efficiency), a review site.
- Manual PDF not readable; Fandom, StrategyWiki, GameFAQs not tried.
- Still from memory: camera values, jump charge, snow kinds beyond fluffy and packed, scenery types, fall recovery time, unlock conditions, rival stats and counts, run times, HUD, music, records, trick-fail rule, AI catch-up size.
- Conflict: Wikipedia says eight levels, a mirror lists six courses: treated as six slopes plus half-pipe and jump arena (partly memory).
- Flag for owner: nothing trademark in mechanics; the 1080 spin is only a trick count, the name is not used.
- Scores from WHAT_WE_HAVE only; no vehicle or ride physics exists.
