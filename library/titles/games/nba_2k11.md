# Breakdown: NBA 2K11 (2010, single player vs AI; every other player is AI)

Facts looked up on Wikipedia (NBA 2K11 article) and in web search result summaries (MobyGames, NLSC wiki, PlayStation blog, Silicon Sasquatch review snippets) in November 2026. The NLSC wiki and the Steam manual PDF could not be read by the tool, so rules numbers are "(memory)" or are the real league's rules. Our project facts come from `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

A five-on-five basketball simulation: you control one player at a time (or one created player for a whole career), run plays, pass, shoot and defend against a full AI team in four timed quarters, and everything around it (season, draft, trades, a career of one player) hangs off that match. What cannot be removed: a ball that obeys physics (dribble, pass, bounce off rim), shots whose chance depends on the shooter's skill, distance and defender contest, and the clocks (game clock, shot clock). Without those it is not basketball. The feel is broadcast-style realism: a high side camera, replays, stats, and stars who play like themselves.

## 2. Mechanics

### Camera and view
- **Broadcast camera**: a high camera from the side of the court that follows the ball and pans with play; replays and cut scenes at stoppages. (memory)
- **Alternative angles**: behind-the-basket and low angles can be picked in settings. (memory)

### Movement
- **Walk and sprint**: left stick moves the player; a sprint (turbo) button runs faster and drains a stamina bar; stamina recovers on the bench. (memory)
- **Defensive stance**: holding a button crouches, slows movement and keeps the player between the opponent and the basket. (memory)

### Ball handling and passing
- **Dribble moves**: right stick or buttons give crossovers, spins, behind-the-back and a protect-the-ball shield; signature moves exist per star (NLSC snippet: signature gathers, pro-hops and Euro steps).
- **Passes**: chest, bounce, lob and alley-oop passes to a chosen teammate; icon passing picks the receiver by button. (memory)
- **Ball physics**: the ball bounces, rolls, caroms off the rim and backboard, can be tipped, stolen or knocked out of bounds. (memory)

### Scoring
- **Shot Stick shooting**: the right stick flicks to shoot, with dozens of shot types by direction (PlayStation blog); a shot button also gives most of the same shots (NLSC snippet).
- **Shot adjustment in the air**: a shot can be changed while the player is airborne (MobyGames snippet, "shot branching").
- **Shot chance**: depends on the shooter's ratings, distance, release timing, and how close and how high the defender is; a missed shot rebounds off rim by physics. (memory)
- **Layups and dunks**: driving to the basket picks a layup or dunk by player rating and height; contact can give a foul. (memory)
- **Free throws**: two or three shots after certain fouls with a timing or stick-based release. (memory)
- **Three-point line**: shots from behind the arc count three. (the real game's rule; memory for distance 7.24 m)

### Defence and loose balls
- **Steals and blocks**: a button reaches for the ball or jumps to block; a failed attempt can foul. (memory)
- **Rebounds**: players box out and jump; the ball goes to whoever wins the position and timing. (memory)
- **Post play**: back-to-the-basket moves and post defence. (memory)

### Rules and clocks
- **Quarters**: four quarters; 12 minutes in the real league; the game lets you shorten them. (memory)
- **Shot clock**: 24 seconds in the real league (memory); expiry gives the ball to the other team.
- **Violations**: 8 seconds to cross half way, 3 seconds in the lane, out of bounds, travelling, double dribble. (memory)
- **Fouls**: personal fouls and a team-foul count that gives free throws; six fouls fouls a player out. (memory)
- **Overtime**: a five-minute extra period on a draw. (memory)
- **Substitutions and fatigue**: the coach rests tired players; the human can sub by menu. (memory)

### Teammates and plays
- **Play calling**: set plays and offensive/defensive schemes called with a button or menu. (memory)
- **Player ratings and signature skills**: each player has numeric ratings (shooting, passing, athletics, defence) and a few named skills that change what he does. (memory)
- **Teammate Grade (My Player)**: the created player is graded each game on playing his role; a good grade earns more playing time and growth (Silicon Sasquatch review snippet).
- **Hot and cold streaks / momentum**: a scorer on a run gets a better shot chance. (memory)

### Saving and UI
- **Scoreboard HUD**: score, clock, shot clock, quarter, fouls, player names; pause menu with substitutions, strategy and stats. (memory)
- **Box score and stats**: points, rebounds, assists and shooting per player, per game and per season. (memory)
- **Saving**: season and career files saved between games.
- **Commentary**: three-voice commentary and a sideline reporter (Wikipedia: Harlan, Kellogg, Kerr; Burke).

## 3. Themes and features

- **Quick game**: pick two teams and play one match, with settings for difficulty and quarter length. (memory)
- **Association**: run one franchise for many seasons: schedule, roster, draft, trades, free agency and off-season (Wikipedia).
- **My Player**: create a player (looks, attributes, position) and play a career from draft prospect up (Wikipedia, returns from the 2010 game).
- **Jordan Challenge**: ten recreations of one star's career feats, such as a 69-point game; finishing unlocks his shoes and a career mode starting as a rookie (Wikipedia).
- **Classic teams**: 18 historical teams to play with (Wikipedia).
- **Draft combine**: a pre-draft test of the created player (NLSC snippet).
- **Online play**: ranked and friendly matches against other people (Wikipedia mentions online modes; technical trouble was the main complaint).
- **Motion controller support**: first in the series to support a console motion controller (Wikipedia).
- **Difficulty levels**: several steps from beginner to expert; one reviewer found the top end hard (UpcomingDiscs snippet). Exact list (memory).
- **Tone**: licensed league presentation, TV broadcast graphics, crowd roar, a 27-song soundtrack (Wikipedia).

## 4. Level layout and count

- **One court type**: a rectangular indoor court, 28.7 x 15.2 m (94 x 50 ft, real league size, memory) with two baskets 3.05 m high (memory), a three-point arc, a paint lane, half-way line and sidelines; the same layout in every arena, only floor art, stands and lighting change.
- **Arenas**: one per team (30 in the real league, memory) plus classic arenas for the historical teams (memory).
- **Run length**: a match is 4 quarters of up to 12 minutes (memory); a season is 82 games plus playoffs in the real league (memory), shortenable in the game (memory).
- **Progression and gates**: Quick game has none; Association runs season after season; My Player unlocks by performance and grade; Jordan Challenge unlocks career mode when all ten are passed (Wikipedia).
- **Modes count**: five main menus (quick play, Association, My Player, Jordan Challenge, online). (Wikipedia lists four plus online)

## 5. Everything with AI

All people on court other than the human are AI. Replacements are different creatures and people, but they keep the behaviour of a basketball player exactly. Each team is five on court from a bench.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Teammates (four on court) | Run to a spot from the called play; call for the ball; pass when open or when the human asks; screen; rebound; defend assigned man. Skill from ratings. (memory) | **Home squad** [`h_mascot`, `h_critter`, `s_catfolk`, `s_bunny`]: new team kit colours; roles below |
| A2 | Opponent players (five on court) | Same behaviour as A1 against the human; double-team a hot scorer; foul when beaten; adjust to match score at the end of a close game. (memory) | **Away squad** [`s_gremlin`, `s_robot`, `s_skeleton`, `h_boarder`, `s_astro`] |
| A3 | Point guard role | Brings ball over half way within 8 s, reads the defence, calls the set, passes to the open man, drives when the lane opens; tends to take the last shot only if he is the star. (memory) | role of one of A1/A2 bots, short-legged `h_mascot` body |
| A4 | Wing role | Spots up behind the arc, cuts to the basket when the ball handler drives, takes open three-point shots when his rating is above a threshold. (memory) | role of a bot; lanky body (new model: tall slim athlete, 2.1 m) |
| A5 | Big man role | Sets screens, posts up near the basket, rebounds, blocks shots, rarely shoots outside the lane. (memory) | role of a bot; heavy body (`armoured_ogre` is too dangerous; new model: broad tall athlete) |
| A6 | Star player behaviour | Takes more shots, uses signature moves, demands the ball when hot; ratings 10-20 points above the roster average. (memory) | a bot flag: higher ratings and a personal signature move set (data) |
| A7 | Bench players | Come in when a starter is tired (stamina below a threshold) or in foul trouble; slightly lower ratings. (memory) | bots standing at the sideline [`h_boarder`, `s_gamer`] |
| A8 | Defender AI | Man-to-man: stays between his man and the basket; helps when the ball handler drives; contests shots by jumping when within about 1.5 m (memory); zone option. | one rule set shared by all bots |
| A9 | Coach AI | Picks starters, subs by stamina and fouls, calls timeouts when the other team scores a run, switches defence late in a quarter. (memory) | **Coach** [`s_gent`] stands at the sideline; no model needed beyond a standing figure |
| A10 | Referees (three) | Blow the whistle for fouls and violations after contact and out of bounds; they stand near play and do not block it. (memory) | **Officials** [`s_worker`, `s_chef`, `s_farmer`] in striped colours |
| A11 | Franchise GM AI (other 29 teams) | In Association, AI teams trade, sign free agents and draft by need and value; accept or refuse trade offers by a value sum. (memory) | no model; a data table and rules |
| A12 | Crowd and mascot | Stand and cheer on scoring; no behaviour that affects play. (memory) | **Spectators** [`s_pupil`, `s_granny`, `s_cosy`] in static rows; mascot [`h_critter`] |
| A13 | Commentators (three) | Voice lines keyed to events: basket, steal, run, close finish. | none: text lines or no voice; the real voices go on the redesign list |
| A14 | Online opponent humans | Replaced by bots in our game (A2 behaviour) with a skill setting. | A2 |

Real basketball players, their looks and ratings go on the section 7 list.

## 6. Goals and achievements

- **Win a game**: more points after four quarters (overtime if tied). **Lose**: fewer points at the end.
- **Season**: win enough games to reach the playoffs and win the championship (memory); in My Player, earn a good grade and a long career; in the challenge mode, pass each of ten feats.
- **Achievement kinds** (our words):
  1. Win a first match.
  2. Win a season with one franchise.
  3. Win a championship.
  4. Score 30 points in one game with the created player.
  5. Score 50 points in one game.
  6. Make five three-point shots in a row.
  7. Make a dunk after a lob pass.
  8. Block three shots in a game.
  9. Steal the ball five times in a game.
  10. Get a triple-double (10+ in three stats, memory).
  11. Win a game after trailing by 15.
  12. Win in overtime.
  13. Finish a game with no turnovers.
  14. Trade for a star player.
  15. Draft a rookie who becomes the league's best.
  16. Finish all challenge feats (ten).
  17. Play against every classic team (18).
  18. Win on the hardest difficulty.
  19. Reach the highest grade in My Player.
  20. Win an online match (here against a bot of the same skill).

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The NBA league, its logo, its name | A made-up "Hoop Cup" league with a generic ball-and-hoop mark (data) |
| The 30 real teams and their names, colours, logos | 8 invented teams: city-free names such as Rivets, Gulls, Cinders (data, our own kit colours) |
| Every real player, coach, rating and signature move | Invented players with invented names and random ratings; signature moves described as generic (data) |
| Michael Jordan and the Jordan Challenge's ten feats | A "Legend Challenge" of ten invented feats of an invented star; the ten real feats are not copied (data) |
| The 18 classic teams | 6 invented "old" teams in retro colours (data) |
| Real arenas | One generic arena (`scoreboard`, `bleachers_metal`, `grandstand_piece`) |
| Commentators and sideline reporter (real people) | no voices; text caption lines in our wording |
| The 27 songs and the menu music | `music_title`, `music_walk` (our own); no licensed music |
| Shoe brands, sponsor logos, league sponsors | invented plain shoe colours, no brand text |
| The game's title, logo and the 2K brand | our own prompt-derived title |
| The My Player created character art and the cover | our `h_*` / `s_*` people bodies |

Not-allowed list for a building agent: no real player, team, arena, league, coach or brand name; no real ratings table; no licensed music; no commentator lines copied; no list of the ten Jordan feats; no copy of the league's real schedule or draft order.

## 8. Match against what we already have

Base: the walking sim (third person, fixed `cam.offset`, `scoreboard`, `bleachers_metal` props). It has no ball, no rigid bodies, no combat, no timers and one text label. The block sandbox has combat and bots but is first person and cannot host a court. Nearly everything is new.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Broadcast camera | `cam.offset` fixed follow; side view with `mover.lock` (unused) | 30 | Add follow-the-ball pan and look-ahead |
| M2 Walk and sprint with stamina | walking sim mover; sandbox hunger bar | 25 | Add sprint and stamina; bars exist only in sandbox HUD |
| M3 Defensive stance | none | 5 | New slowdown state |
| M4 Dribble moves | none | 0 | New ball control |
| M5 Passes and alley-oop | none | 0 | New ball and receiver choice |
| M6 Ball physics | none (no rigid bodies, bouncing, rolling) | 0 | New |
| M7 Shot Stick shooting and in-air adjust | bow draw timing in sandbox | 10 | New shot input and arc |
| M8 Shot chance from ratings and contest | stat records in `prompts.json` | 10 | New formula, data per player |
| M9 Layups, dunks and contact | none | 0 | New |
| M10 Free throws | none | 0 | New |
| M11 Three-point line and scoring | `goal_frame` prop, goal trigger | 20 | Goal trigger exists as level clear; new rim and ball test |
| M12 Steals and blocks | sandbox melee hit test | 15 | Reuse a hit test, new rules |
| M13 Rebounds and post play | none | 0 | New |
| M14 Quarters, game clock, overtime | none (one text label only) | 10 | New timer and HUD |
| M15 Shot clock | none | 5 | New |
| M16 Violations (8 s, 3 s, out of bounds, travelling) | none | 0 | New rule engine |
| M17 Fouls and bonus | none | 0 | New |
| M18 Substitutions and fatigue | sandbox health, hunger | 10 | New roster and stamina |
| M19 Play calling | none | 0 | New menu, play data |
| M20 Ratings and signature skills | `prompts.json` fields | 25 | Data per player; effects new |
| M21 Teammate Grade | none | 0 | New |
| M22 Momentum streaks | none | 0 | New |
| M23 Scoreboard HUD | one text label; `scoreboard` prop | 15 | Add score, clock, fouls |
| M24 Box score and stats | stat tallies | 20 | New per-player table |
| M25 Save career | sandbox save system | 25 | New data layout |
| M26 Commentary and crowd | sound ids (`level_clear`, `goal`) | 15 | Crowd loops; no voice |
| M27 Replay | none | 0 | New |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Teammate bots | sandbox pet follows and fights | 10 | New court roles |
| A2 Opponent bots | sandbox hostile creature | 10 | New team AI |
| A3 Point guard role | none | 5 | Role data on top of bot |
| A4 Wing role | none | 5 | Role data |
| A5 Big man role | none | 5 | Role data |
| A6 Star behaviour | none | 5 | Role flag |
| A7 Bench | none | 5 | Standing figures |
| A8 Defender AI | sandbox chase/flee | 10 | Man-to-man mark logic is new |
| A9 Coach AI | none | 0 | New |
| A10 Referees | none | 5 | Standing figures; rules new |
| A11 Franchise GM AI | none | 0 | New data logic |
| A12 Crowd and mascot | walking-sim creatures wander | 30 | Static rows; standing figures |
| A13 Commentators | none | 0 | Text lines only |
| A14 Online opponents as bots | auto-player (`sandbox_bot.cpp`) | 10 | New bot goal loop |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Quick game | main menu NEW GAME | 25 | Team picker is new |
| F2 Association (franchise) | none | 0 | New data game |
| F3 My Player career | none | 0 | New |
| F4 Challenge mode of ten feats | achievements data | 20 | Feat objectives as scripted states |
| F5 Classic teams | none | 0 | Data only once teams exist |
| F6 Draft combine | none | 0 | New |
| F7 Online play | none | 0 | Replaced by bots |
| F8 Motion controller | none | 0 | Dropped |
| F9 Difficulty levels | `library/tune.json` | 40 | Data per level |
| F10 One court layout | fixed level `items` | 40 | Court as boxes and `goal_frame` hoops |
| F11 Arena per team | fixed level `items` | 40 | Colour and prop swaps |
| F12 Season length and standings | none | 0 | New |
| F13 Pause menu and options | pause menu | 70 | Add substitutions and stats |
| F14 Achievements | per record achievements | 60 | Data list plus counters |
| F15 Music | `music_title`, `music_walk` | 75 | Menu and crowd loops |
| F16 Teams and roster editor | level editor models only | 10 | New |

Counts: mechanics 27 rows, AI 14 rows, features 16 rows, total 57. At 80 or more: 0 of 57 (0%).

## 9. To build (everything under 80)

### Code
1. **Ball physics and possession** (lifts M4, M5, M6, M7, M9, M10, M11, M13): a ball with bounce, rim and backboard contact, held by a player, passed, shot.
2. **Court rule engine and clocks** (lifts M14, M15, M16, M17, M10): game clock, shot clock, fouls, violations, throw-ins, free throws.
3. **Team AI roles** (lifts A1-A8, A14): five-man offence and defence from a play list, man marking, passing and spacing.
4. **Shooting and contest model** (lifts M7, M8, M20, M22): chance from ratings, distance, defender height and timing.
5. **Sport HUD** (lifts M23, M24, M2): score, clocks, fouls, stamina bars and box score in the walking sim.
6. **Franchise layer** (lifts F2, F3, F5, F6, F12, A11): schedule, standings, draft, trades, created player, career save.
7. **Camera follow-the-ball** (lifts M1) and **sprint/stance states** (lifts M2, M3).
8. **Coach and substitution logic** (lifts A9, M18).
9. **Replay** (lifts M27), **crowd loops** (lifts M26, A12).

### Model / art
- One generic indoor court with lines, two hoops with backboards (new model: hoop and backboard on a post), a basketball (new model: orange ball with seams).
- Tall slim and broad tall athlete bodies (new model each), team kits as tints.
- picture wanted: a cartoon court from the broadcast angle with our two teams, for the HUD style.
- picture wanted: a scoreboard banner design that reads at 276 x 191.

## 10. Not verified

- Looked up: Wikipedia NBA 2K11 (release dates 5, 8 and 14 October 2010 by region, platforms, cover star, modes, ten feats, 18 classic teams, 27 songs, commentators, Metacritic 89 on two consoles, 5.5 million sold). Web-search summaries for MobyGames, PlayStation blog, NLSC wiki, Silicon Sasquatch and UpcomingDiscs gave Shot Stick, shot adjustment, signature moves, Teammate Grade and Draft Combine.
- Still from memory: quarter length (12 min), shot clock (24 s), number of teams (30), difficulty names, fouls limit (6), violation times, overtime length, court and hoop sizes, the whole AI role table, all controls and button details, shot chance factors, the Association feature detail.
- The Steam PDF manual and the NLSC page could not be read by the tool, so the exact quarter and difficulty options are unconfirmed.
- Read in our project: `WHAT_WE_HAVE.md` only. No code opened.
- Owner decision flag: the stars-with-signature-moves behaviour is the game's trademark; kept as a plain rating and move-set data flag, with invented players.
