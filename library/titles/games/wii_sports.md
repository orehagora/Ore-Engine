# Breakdown: Wii Sports (2006, all five sports, one player against AI, motion controls mapped to keys and mouse)

Facts looked up on Wikipedia (the game article) and a Nintendo fan wiki (training and controls); search summaries for
format numbers; the rest marked "(memory)". Our side comes from `library/titles/WHAT_WE_HAVE.md`.

## 1. Core idea

Five quick sports games, each played by swinging the controller like the real thing, against computer players or a
friend. A match is a few minutes; a win moves a hidden skill score toward "pro"; a training mode and a daily fitness test
sit beside it. Cannot be removed: the sports are simple to read at a glance, the swing decides power, timing and spin,
and the opponent's skill climbs with your own. Here the swing becomes a mouse flick or a held key; everything
else is kept.

## 2. Mechanics

Control mapping (motion to keys and mouse)
- **Swing gesture (power shot)**: a mouse flick across the screen (speed gives power, direction gives angle) or hold-and-release of the left button (hold length gives power); a key press stands for a swing in timing sports.
- **Held-button modifiers (new mechanic)**: A and B on the remote choose pitch kinds and bowling spin; here shift and ctrl.
- **Two-hand boxing (new mechanic)**: left and right mouse buttons are the two fists; the movement keys lean and block.

Tennis
- **Automatic movement (new mechanic)**: the player moves by itself to the ball; you only choose the swing and its timing (Wikipedia).
- **Swing timing (new mechanic)**: early or late contact sends the ball left or right; a flat or slow swing makes a soft ball (memory).
- **Power and spin (power gauge)**: swing speed gives power and a wrist twist spin (memory); serve is a ball toss with a swing.
- **Scoring (score)**: points 0-15-30-40 per game (memory); a match is 1 game, best of 3 or best of 5 (search summary).
- **Doubles (team play)**: tennis is always doubles, four on the court; a lone player swings for both players on their side, and the computer fills empty places (search summary of a fan wiki and Giant Bomb; corrected 30 Nov).

Baseball
- **Format (new mechanic)**: 3 innings (search summary); batting and pitching only, the computer does fielding and baserunning (Wikipedia).
- **Batting (new mechanic)**: swing at the right moment; early pulls the ball one way, late the other; a bunt is not included (memory).
- **Pitching (throwing)**: hold a button to pick the pitch (fast, curve, slider-like, memory), tilt to aim; the pitch speed shows on screen.
- **Outs, strikes, balls (new mechanic)**: 3 outs a half-inning, 3 strikes, 4 balls (memory).

Bowling
- **Ten frames, two rolls each (new mechanic)** with a final-frame bonus (search summary).
- **Aim**: slide to place the ball, turn to set the angle; hold to wind up; release timing sets power; a wrist turn adds spin.
- **Pins (physics objects)**: ten pins per frame, knock-down by collisions; a ball in the gutter scores nothing.
- **Hotseat**: up to 4 players share one controller in bowling and golf (Wikipedia).

Golf
- **Nine holes (new mechanic)**, split into three 3-hole courses (beginner, intermediate, expert) and one 9-hole course joining them (search summary).
- **Swing (golf swing)**: back-swing sets power by speed; a twisted face gives a hook or slice; the club is picked for you (memory).
- **Wind (weather)**: shown by an arrow and a number; the player adjusts aim (memory).
- **Putting (golf swing)**: a slope grid is shown; power is a tap-swing.
- **Penalties (new mechanic)**: out of bounds or water adds a stroke (memory); in the training game a ball off the green counts as 100 ft (30 m) (fan wiki).

Boxing
- **Three rounds (fighting rounds)** (search summary); each round is a few minutes (memory).
- **Punch kinds (melee attack)**: jab, hook, uppercut by swing direction; a hit with a fast swing hurts more (memory).
- **Guard and dodge (blocking)**: both arms up block; leaning the body dodges to either side (memory).
- **Stamina and knockdown**: every miss and block costs stamina; a drained fighter is slower; three knockdowns in a round end it (memory).

Progress and training
- **Skill points (new mechanic)**: each sport keeps a score from 0 up; reaching 1,000 gives pro status in that sport (Wikipedia). Rate of change per win from memory.
- **Pro reward (unlockables)**: bowling and boxing give a cosmetic prize for pro (Wikipedia).
- **Training (practice mode)**: 15 mini-games, 3 per sport, medals from bronze to platinum (Wikipedia, fan wiki). Examples: returning a ball until the first miss; hitting 10 balls aimed at a five-zone target; 5 chances to clear 20 lanes; 10 holes of putting; 1 minute of bag work.
- **Fitness test (new mechanic)**: 3 random training challenges, once a day per player, giving an age between 20 and 80 (20 is best); results graphed over 1-3 months (Wikipedia).
- **Profiles (character select)**: players are loaded from the Mii list (Wikipedia); a name and a look choose who is on screen.

Screens and sound
- **One broadcast camera per sport (fixed camera)**: fixed and framed like a TV picture, with a cut-in on big moments (memory).
- **Scoreboards and meters (score counter)**: simple score, inning, frame, power bars.
- **Crowd and cues (crowds)**: crowd cheers, pin crashes, bat cracks; rumble feedback on the controller (memory).
- **Menu (title menu)**: a sport picker with Training and Fitness entries; a small stats page.
- **Ball and body physics (ball physics)**: bouncing, rolling, spin, wind and pin scatter are all real-time physical.

## 3. Themes and features

- **Light, cheerful look**: plain bright arenas, big crowds of small cartoon figures, soft music.
- **Single, fast pick-up play**: no story; each sport is its own menu item.
- **Two ways to play**: versus modes against computer players or friends, plus training and fitness.
- **Display**: 16:9, 60 frames a second (Wikipedia).
- **Sales**: 82.9 million by March 2021 (Wikipedia), the best-known family game.

## 4. Level layout and count

- **Five arenas**, one per sport: a court with a net, a four-base field, a single lane with ten pins, a nine-hole course, a ring with ropes. Each is one flat space seen from a fixed camera.
- **Counts**: golf has 9 holes in 3 courses; tennis has one court; baseball one park; bowling one hall; boxing one ring. Training adds 15 small set-ups on the same arenas.
- **Progression**: no gates; the skill number rises with wins and decides how strong the next opponent is; pro at 1,000 points.
- **Run length**: a match 2-10 minutes; a full session a few matches.
- **Our version**: five arenas of the same flat style and counts, none copied: a lawn with a net, a diamond, a lane, a nine-hole fairway set, a roped ring.

**Units in play order** (the original's own units; sources in section 10). Each sport is one arena; the rows follow the menu order a first player meets (every sport is open from the start):

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Tennis (tennis court with a net, outdoor stands) | one court, doubles, 1-game match | about 3-5 minutes (memory) | swing timing, auto-movement, serve, the skill number |
| 2 | Baseball (ball park diamond) | 3 innings | about 8-10 minutes (memory) | batting timing, pitch kinds by held button, auto fielding |
| 3 | Bowling (indoor bowling hall, one lane) | 10 frames | about 5-8 minutes (memory) | aim slide, release timing, spin, pin physics, hotseat turns |
| 4 | Golf (fairway course, first 3-hole set) | 3 holes, then 9 | about 5-8 minutes for 3 holes (memory) | power swing, wind, putting grid, strokes over par |
| 5 | Boxing (boxing ring with ropes) | 3 rounds | about 4-6 minutes (memory) | two fists, punch kinds, guard and dodge, stamina, knockdowns |
| 6 | Training and fitness (the same arenas) | 15 drills, a daily test of 3 | 1-2 minutes per drill (memory) | medals bronze to platinum; a body age from 20 to 80 |

**Unit 1 for our build**: tennis on one tennis court (our lawn court with a net), doubles against two AI players, a 1-game match of about 3-5 minutes.

## 5. Everything with AI

All opponents and partners are computer players. The original opponent shows as a small figure from the player's
profile list; ours are different animals and creatures.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| W1 | Tennis opponent | Moves to the ball by itself; returns with an aim and strength matching its skill band; weaker players miss more and hit softer; serves with a toss | **Tuft goblin** [`goblin`]: hunched goblin with a racket-paddle |
| W2 | Tennis doubles partner and opposing pair | Covers its half; takes balls near it; a skill band decides misses | **Tuft imp** [`imp`] (partner) and pair [`goblin`, `imp`] |
| W3 | Baseball pitcher (CPU) | Chooses between fast and curve pitches by a skill-based mix; speed and aim vary with skill; mixes in a change-up late (memory) | **Slingback rat** [`rat`] |
| W4 | Baseball batters (CPU) | Swings with a timing error that shrinks with skill; hits to field zones | **Slingback rat** squad [`rat`] |
| W5 | Fielders and base runners (both teams) | Run to a hit ball and throw to the right base; runners advance by the hit; all automatic (Wikipedia) | **Diamond crabs** [`crab`] |
| W6 | Bowling opponents | Roll at a power and spin chosen by skill; strikes and spares at rates by skill; take turns | **Lane beetles** [`giant_beetle`] |
| W7 | Golf opponents | Play each hole in turn; choose aim and power with error that shrinks with skill; wind ignored at low skill | **Fairway goats** [`goat`] |
| W8 | Boxing opponents | Mix of jabs, hooks, uppercuts; block and dodge by skill; stamina falls with misses; high-level boxers attack in bursts and counter; three knockdowns end a round | **Ring brutes** ladder [`rat`, `goblin`, `orc_brute`, `yeti`] ranked by skill |
| W9 | Boxing training trainer and mitts | Holds a bag or mitts and raises them; hits back in the throwing drill (hits cost the player a point) | **Mitt sentry** [`wheel_sentry`] |
| W10 | Crowd and bowling-hall spectators | Stand and cheer by event; a Mii crowd fills the bowling hall (Wikipedia) | **Gallery of small [`bird`]s** |

Behaviour a bot needs: each CPU player holds one skill number that raises accuracy, speed and variety; no teamwork
beyond doubles and baseball roles. The original's other players are covered by W1-W9.

## 6. Goals and achievements

- **Goal**: win each match; raise each sport's skill number to 1,000 (pro); earn platinum in all 15 training games; get a fitness age of 20. No story, no loss screen beyond a lost match.
- **Win**: a match won by the sport's own rule (more games, runs, pins, fewer strokes, a knockout or points).
- **Lose**: a match lost; the skill number drops a little.

**Unit 1 must-complete** (each one a check can tell is done):
- Serve and land one serve in the court.
- Return 5 balls in one rally.
- Win one game of tennis against the AI pair.
- See the skill number change after the match.
- Achievement kinds (our words): first win in each of the five sports; first pro; pro in all five; platinum in one training game; platinum in all; a perfect bowling game; three strikes in a row; strike out the side; a home run; a no-hitter-style inning; a hole in one; under par on a course; a knockout in the first round; a perfect fitness result; fitness test three days in a row; win a doubles match; win without missing a serve; beat the top boxer; finish all courses.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title and its console words (remote, nunchuk, channel) | Our own title; "mouse" and "keys" in `CONTROLS_*` text |
| The people-figure (Mii) and its creator | Animal and goblin opponents; our `h_*` kit if a human is needed |
| Named boxers and the named top opponent | Our own ladder names |
| Music (menu and per-sport tunes) | Our own loops; `music_title`, `music_walk` |
| The five sports' look and the arena designs | Own style; counts only |
| The exact 15 training games and medal names | Our own set with the same counts |
| The medal colours as a set | Our own tokens |
| The golf course layouts | None copied; counts and par style only |
| The fitness-age "Wii" wording | Our own "body age" |

Not allowed: the figure name and shape, any named opponent, any original tune or sound, the specific training list, and any course design.

## 8. Match against what we already have

Base: the **walking sim** (fixed level of items, one body); the block sandbox adds combat and creature AI but no ball or sport rules. Both have no ball physics, no motion input and no scoreboard.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Mouse swing gesture | mouse look (`game.cpp look`) | 15 | Sample the mouse path and speed |
| M2 Held-button modifiers | keys and mouse buttons | 40 | New mapping |
| M3 Two-fist boxing input | mine/use buttons | 30 | Two attack buttons exist |
| M4 Tennis auto-movement | `_bot` walk to a point | 25 | Walk to predicted landing |
| M5 Tennis timing and spin | none | 0 | Needs a ball |
| M6 Tennis scoring | none | 0 | Counters plus message |
| M7 Doubles | none | 0 | New |
| M8 Baseball batting | `bow.cpp` timed draw | 15 | Timing window and hit test |
| M9 Pitching kinds | `bow.cpp` arrow arcs (gravity 12) | 25 | Arc with sideways curve |
| M10 Baseball rules | none | 0 | Innings/outs counters |
| M11 Bowling aim and release | none | 0 | New |
| M12 Pin knock-down | none (no rigid bodies) | 0 | New |
| M13 Bowling scoring | none | 0 | New |
| M14 Golf swing and clubs | none | 0 | New |
| M15 Golf ball flight and wind | bow arrow arc only | 15 | New roll model |
| M16 Golf course of 9 holes | fixed level with `goal` | 25 | Record with 9 goals |
| M17 Putting grid | none | 0 | New |
| M18 Boxing punch kinds | melee one swing | 20 | Three punches |
| M19 Guard and dodge | armour percent only | 10 | New states |
| M20 Stamina and knockdown | hunger meter pattern | 20 | New bar |
| M21 Skill points | achievements counters | 15 | Counter per sport |
| M22 Pro reward | hat swaps on actors | 30 | New cosmetic unlock |
| M23 Training mini-games | none | 5 | New scenes |
| M24 Medals | achievements list | 25 | Data |
| M25 Fitness test | none | 5 | Once-a-day gate |
| M26 Profiles | streamer presets | 15 | Pick a look |
| M27 Hotseat players | none | 0 | Turn order |
| M28 Scoreboards and meters | text label, sandbox bars | 20 | New panels |
| M29 Broadcast camera | fixed `cam.offset` | 40 | Per-arena camera |
| M30 Menu with sport picker | main menu | 40 | Add list |
| M31 Crowd and hit sounds | `sfx` ids (hit, goal) | 50 | New sounds |
| M32 Ball and body physics | none | 5 | New |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| W1 Tennis opponent | walking creature; `goblin` model | 10 | Skill-driven returns |
| W2 Doubles pair | none | 5 | New |
| W3 Pitcher | ranged creature (`_shoot`) | 20 | Arc and variation |
| W4 Batters | none | 5 | New |
| W5 Fielders and runners | none | 5 | New |
| W6 Bowling opponents | none | 5 | Scripted rolls |
| W7 Golf opponents | none | 5 | Scripted shots |
| W8 Boxing opponents | hostile with data attacks and windup | 45 | `attacks` already pulse and fire; add guard and stamina |
| W9 Trainer | none | 5 | Role |
| W10 Crowd | none | 5 | Static actors with cheers |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Five sports | none | 0 | Five scenes |
| F2 Per-sport match length | none | 0 | Rule data |
| F3 Arenas: court, field, lane, fairway, ring | `goal_frame`, `fence_segment`, fixed-level props | 35 | Models partly exist |
| F4 Skill ladder and unlock | achievements | 15 | New |
| F5 Session length 2-10 min | none | 30 | Fits run length |
| F6 TV picture readability | 276 x 191 picture | 50 | Meters must read |
| F7 Units 1-6 in menu order (five sports, training) | main menu, fixed level records | 30 | One record per arena; sport picker |

Counts: mechanics 32, AI things 10, features 7; total 49 rows. At 80 or more: 0 of 49 (0%).

## 9. To build (everything under 80)

Code
1. **A ball with real-time physics** (lifts M5, M8, M9, M12, M15, M32, W1, W3): bouncing, rolling, spin and wind.
2. **Mouse-swing input reader** (lifts M1, M2, M3, M8, M11, M14): speed and direction from the mouse.
3. **Match rules for five sports** (lifts M6, M7, M10, M13, F1, F2): counters, scoreboards and turn order.
4. **Skill-driven CPU player** (lifts W1-W8, M21): one skill number that sets accuracy and variety.
5. **Boxing guard, dodge and stamina** (lifts M18-M20, W8).
6. **Training and fitness modes** (lifts M23-M25, W9).
7. **Camera per arena and panels** (lifts M28, M29, M30).

Model / art
- Five arenas (F3): a net lawn, a diamond, a lane with ten pins, nine tee-green pairs, a roped ring. picture wanted: five sport arenas in our flat PS1 style.
- Bat, racket, ball, pins, club, gloves props (no finished model fits).
- Opponent models reuse finished creatures above.

## 10. Not verified

- Looked up: Wikipedia (release dates, five sports, training 3 per sport, medals bronze to platinum, fitness 20-80, pro at 1,000, one controller for up to 4, 60 fps, sales); a Nintendo fan wiki (15 training games with rules, 100 ft training rule); search summaries (bowling 10 frames, baseball 3 innings, boxing 3 rounds, golf 9 holes in 3 courses).
- Still from memory (marked above): tennis scoring and doubles, baseball outs/strikes/balls and pitch kinds, golf penalties and wind, boxing guard/stamina/knockdown count and round length, skill point gain per win, camera cut-ins, rumble.
- A second fan wiki refused automated reads (an access wall).
- 30 Nov 2026 deepen pass: web-search summaries (MiiWiki, Giant Bomb, a fan wiki, Nintendo's page for the later game) for tennis being always doubles with one player swinging for both on their side, and match length 1, best of 3 or best of 5. The doubles line was corrected. Boxing round length still not found. New (memory): minutes per sport in the section 4 unit table, the skill number dropping after a loss.
- Our side: WHAT_WE_HAVE only; code not opened.
- Owner decision: the original's sports are generic; only the figure style and names are changed.
