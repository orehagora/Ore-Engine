# Breakdown: Track & Field (1983, arcade, 1-4 players, others are AI)

Facts looked up on Wikipedia (events, controls, lives, difficulty loop, player slots) and web-search summaries of fan and port pages (version differences). Our side comes from `library/titles/WHAT_WE_HAVE.md`.
Anything marked "(memory)" was not confirmed.

## 1. Core idea
Six short athletics events played back to back on a side-on stadium screen. Running is done by mashing two buttons as fast as you can; the field events add one timing button that sets a launch angle. Each event has a qualifying time or mark; miss it and you lose a life, beat it and you go on. Finish all six and the set repeats with tougher marks. Take away the button-mashing speed meter, the angle timing or the qualify-or-lose-a-life rule and it is no longer this game.

## 2. Mechanics
**Camera and view**
- **Side-on stadium view (side scrolling)**: a fixed side camera that follows the runner along the track in running events; a fixed view for jumps and throws.
**Movement**
- **Run by alternating (new mechanic)**: two run buttons pressed alternately; faster alternation means faster running. Later cabinets swapped the buttons for a trackball because buttons wore out.
- **Action button (power gauge)**: one button used for every jump or throw.
**Events (6, in order)**
- **Sprint (100 m dash)**: run only; qualify in one heat.
- **Long jump (power gauge)**: run, then hold the action button to set the take-off angle; best angle about 42 degrees; three attempts.
- **Spear throw (power gauge)**: run, then time the action button for the release angle; best about 43 degrees; three attempts.
- **Hurdles (110 m) (jumping)**: run and time the action button to clear each barrier; qualify in one heat.
- **Hammer throw (power gauge)**: one run-button press starts the spin, then a timed action press sets the angle; best about 45 degrees; three attempts.
- **High jump (power gauge)**: hold the action button to set the angle, then press run rapidly for extra height in the air; three attempts.
**Fouls**
- A bad release (for example over the line) wastes an attempt; exact rules not looked up (memory).
**Resources and scoring**
- **Qualifying marks (new mechanic)**: each event has its own time or distance to reach; values differ between versions and are not looked up (memory). The Japanese and North American versions use different marks.
- **Lives**: failing to qualify costs one life; the game ends at none. Starting lives are a machine setting (memory).
- **Extra life (extra lives)**: one per 100,000 points.
- **Difficulty loop**: after the sixth event you return to the first with higher marks; the machine can be set to end after the last event instead.
- **Record (high score)**: a published top score of 95,350 (2008).
**Multiplayer rules**
- Up to 4 players. Running events are raced in pairs; other events one at a time. Empty slots are played by the computer. Moving on depends only on reaching the mark, never on beating the other player.
**UI**
- Score, hi-score, lives, a speed or power meter, the event name and the current mark (memory for layout).

## 3. Themes and features
- A big sports stadium with a crowd; bright, loud, cheerful tone.
- Frantic arm-and-button tiring play, a tournament feel.
- Short fanfare, starter-pistol, crowd cheer and boo sounds.
- Attract mode and hi-score table.
- Multiple-player seats at one cabinet.

## 4. Level layout and count
- One stadium; 6 events; no levels besides the loop of the same 6 with higher marks.
- Running events use a long scrolling track strip; field events use a runway plus landing zone (lengths (memory)).
- Order is fixed: sprint, long jump, spear, hurdles, hammer, high jump.
- A run lasts as long as lives last; about 10-20 minutes for a decent player (memory).
- Rule: every event is one attempt block with its own mark; nothing is explored.

**Units in play order** (the original's own units; sources in section 10): the six events in their fixed order, then the loop.

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Sprint, 100 m (stadium running track) | one straight, one heat in a pair with a rival | about 1 minute (memory) | the two-button mash and its speed meter, the qualifying time, losing a life on a miss |
| 2 | Long jump (stadium runway and sand pit) | one runway, three attempts | about 1-2 minutes (memory) | the action button held for the take-off angle (best about 42 degrees), fouls at the line |
| 3 | Spear throw (stadium runway and field) | one runway, three attempts | about 1-2 minutes (memory) | release timing for the angle (best about 43 degrees) |
| 4 | Hurdles, 110 m (stadium track with barriers) | one straight, one heat in a pair | about 1 minute (memory) | timed jumps over each barrier while mashing |
| 5 | Hammer throw (stadium throwing circle) | one circle, three attempts | about 1-2 minutes (memory) | a spin started by one press, angle timing (best about 45 degrees) |
| 6 | High jump (stadium bar and mat) | one bar, three attempts | about 1-2 minutes (memory) | angle by hold, then mashing for height in the air |
| 7 | Loops 2 and on (the same stadium) | the six events again | about 8-12 minutes a loop (memory) | higher marks each loop, or the game ends after event 6 by machine setting |

**Unit 1 for our build**: unit 1, the 100 m sprint on a stadium running track, one heat against one rival, about 1 minute; the first full set (units 1-6) is about 8-12 minutes (memory).

## 5. Everything with AI
Health: none; no combat. The other players are the only AI.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| 1 | Computer opponent in running events (fills the unused seat; races the human in a pair) | Runs at a set speed profile that rises with loop number; never decides who advances (you are judged only against the mark) | **Rival runner**: a `h_critter` mascot in a different tint. Speed curve: start about 85% of the qualifying pace, plus a few percent a loop; small random wobble so it can be beaten |
| 2 | Computer opponent in field events (takes its turn after or before the human) | Produces a distance that is a random draw around a mark for that loop; no control input needed | **Rival thrower/jumper**: `h_rookie` or `s_pupil`. Draws a result around the mark with a spread of about 10% |
| 3 | Extra computer seats when 2-4 humans are absent | Same as 1 and 2; the bot never gets lives | Same bots; they show a score but do not lose lives |
| 4 | Crowd and officials (scenery) | No behaviour; cheer on a good result | **Crowd** as a flat row of tiny figures; `h_civilian` for one judge |

Behaviour a bot needs: in a pair race both start on the gun; the bot's progress is a speed value set by the loop number and a fixed random seed, not by input.

## 6. Goals and achievements
- **Goal**: clear the six events, then keep going on harder marks for a high score.
- **Win**: no final win; clearing all six on one loop is the first top mark.
- **Lose**: lives run out.

**Unit 1 must-complete** (each one a check can tell is done):
- Start on the gun and run the 100 m by alternating the two run keys.
- Cross the line in a time at or under the qualifying mark.
- Have the time shown against the mark and the next event open.
- Race beside one rival runner in the other lane.

1. Clear the first event. 2. Clear all six events once. 3. Reach the second loop. 4. Reach the fourth loop. 5. Win a race against a bot by a body length. 6. Qualify on the first try of every field event in one set. 7. Set a new personal best in any event. 8. Win with no life lost in a whole set. 9. Earn an extra life. 10. Reach 100,000 points. 11. Hit the ideal angle on a throw (within 1 degree). 12. Clear every hurdle in one run. 13. Clear a jump on the third try. 14. Finish the sprint under a set time. 15. Play one four-seat match.

## 7. What must be renamed or redesigned
| The original's own | Our replacement (where it lives) |
|---|---|
| The name "Track & Field" (and "Hyper Olympic") and its title tune and fanfares | Our own title and new jingles in `music_walk` style |
| The exact qualifying marks per event and the event order | Our own marks and order; counts only recorded here |
| Its athlete sprites, stadium art and sign art | New PS1 athletes (`h_critter`, `h_rookie`, `s_pupil`) and a new stadium |
| The cabinet button layout as a brand | Our own keys (two run keys, one action key) |

Not allowed for a builder: the name, the original tune, the exact marks, the sprite look, any real athlete or sponsor.

## 8. Match against what we already have
Base: walking sim, side-scroller via `mover.lock` (WHAT_WE_HAVE section 1); no scoring, timers, lives or bots.

**Mechanics**
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Side-on camera | `side-scroller` (side camera, dead zone, look-ahead, bounds) | 70 | Tune only, plus follow the runner |
| M2 Run by alternating two buttons | Walk with W (held), no mash meter | 15 | New input counter that sets speed |
| M3 Action button angle timing | `aim-power-shot` power gauge and swing meter | 50 | An angle meter instead of power |
| M4 Sprint | Walking at a fixed speed | 30 | Fixed track and a timer |
| M5 Long jump | Jump 1 m, no arc control | 15 | Ballistic body with chosen angle |
| M6 Spear throw | `aim-power-shot` launch with trajectory | 50 | Run-up speed feeds the power |
| M7 Hurdles | Jump only | 20 | Barriers and a timing window |
| M8 Hammer throw | None | 5 | Spin meter plus launch |
| M9 High jump | Jump | 10 | Bar height and clear test |
| M10 Qualify mark and attempts | None | 0 | New rule |
| M11 Lives and game over | `lives` hearts and the GAME OVER screen | 70 | A missed mark costs the life instead of a death |
| M12 Extra life per 100,000 | Stats only | 20 | Score threshold |
| M13 Difficulty loop with higher marks | `next` chain | 40 | Data per loop |
| M14 HUD (score, lives, meter, mark) | `score-counter`, `lives` hearts | 50 | Speed meter and mark text are new |
| M15 Sounds | `swing`, `goal`, `game_over`, `level_clear`, `jump` | 75 | Data plus a crowd loop |

**AI things**
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Bot runner racing in a pair | `race-ai` rivals in lanes with a skill share of top speed | 50 | On foot instead of a vehicle |
| A2 Bot field-event result | None | 5 | Random draw around a mark |
| A3 Spare seats as bots | None | 0 | Seat logic |
| A4 Crowd and judge scenery | `h_civilian` model, props | 70 | Placement as items |

**Features and layout**
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 One stadium, fixed items | Fixed level of `items` | 65 | Place track, runway, pit, stands as items |
| F2 Six event sequence | `next` chain | 40 | Chain records or in-game phase list |
| F3 Scrolling running track | Fixed level | 40 | Long strip, fine on the walking base |
| F4 Multi-player seats | `hot-seat` turns (local multiplayer base) | 60 | Other seats are AI |
| F5 Achievements | Data lists | 70 | New list; counters for events and marks |
| F6 PS1 retro look | PS1 renderer | 85 | Data and props |
| F7 Hi-score table | `high-score-stats` table in `high_scores.json` | 80 | Fits |
| F8 Units in play order: sprint, long jump, spear, hurdles, hammer, high jump, then loops | `next` chain, fixed level | 40 | Six phases in one stadium (lifted with F2, M13) |

Counts: 15 + 4 + 8 = 27 rows. At 80 or more: F6, F7 = 2 of 27 (7%). (Rows M1, M3, M6, M11, M14, A1, F4, F7 rescored 30 Nov 2026 from WHAT_WE_HAVE.)

## 9. To build (everything under 80)
**Code**
1. Alternating-button speed meter, action-button angle timing meter, qualify-or-lose-a-life rule (lifts M2, M3, M10, M11).
2. Event runner: attempts, foul test, mark compare, loop with higher marks (lifts M4-M9, M13, F2).
3. Bot athletes with a speed curve and a result draw (lifts A1-A3).
4. HUD: speed meter and mark next to the score and hearts (lifts M12, M14).
5. Hot-seat players (F4).
6. Six-phase event chain in one stadium, then the loop (lifts F2, F8, M13).
**Model / art**
- A stadium set from `grandstand_piece`, `bleachers_metal`, `track_kerb`, `goal_frame` plus a new lane-line texture.
- Athlete animation clips for run, throw, jump (new; only idle/walk/run/jump/cheer exist).
- picture wanted: a side-view mock of the six event screens for layout.

## 10. Not verified
- Looked up: Wikipedia (events, controls, three attempts, extra life per 100,000, 4 players, difficulty loop, record), web-search summaries (marks differ by version; advancing depends only on marks).
- From memory: qualifying marks, foul rules, starting lives, runway lengths, run time, HUD layout.
- Our side from WHAT_WE_HAVE only; no code read.
- Original is a 1983 Konami arcade; later ports and sequels were not mixed in.
- Deepen pass 30 Nov 2026: no new lookup (the event order, three attempts and best angles were already sourced). New (memory): every unit's minutes and the 8-12 minutes a loop. Rescored M1, M3, M6, M11, M14, A1, F4, F7 from WHAT_WE_HAVE.
