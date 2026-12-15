# Breakdown: John Madden Football (1990 Genesis, one or two players; the other side is AI)

Facts came from Wikipedia (the 1990 game page and the Madden NFL series page, first 100,000 characters) and web search summaries (MobyGames, Sega Retro, Sega Does, an infographic). Sega Retro refused direct reads. Numbers marked "(memory)" could not be found. Our side comes from `library/titles/WHAT_WE_HAVE.md` only.

Edition: the 1990 Sega Genesis game. The 1988 computer game is the ancestor (paused action for passing); the SNES port (28 teams) and every sequel (ambulance, more teams) are NOT part of this breakdown.

## 1. Core idea

American football as a two-side, 11-a-side, play-calling and one-player-control game. Before every snap you pick a play from a menu (offence from a formation, defence from a formation); after the snap you steer one player (the passer, runner, or one defender) while everyone else runs the play on their own. Passing is done with the camera behind the quarterback and a button per receiver. Cannot be removed: the pre-snap play menu, 11 players per side acting together, the down-and-distance rules, the passing view from behind the passer, and a computer opponent that calls plays and covers receivers.

## 2. Mechanics

### Camera and view
- **Play view**: from above and behind the quarterback, looking down the field, not the usual side view (Wikipedia).
- **Scrolling field**: the field scrolls with the ball; full field length is 100 yards plus two end zones (rules of the sport, memory for how the game draws it).
- **Passing view**: receivers are tied to controller buttons; the 1988 computer game paused to pass, the Genesis version replaced that (Wikipedia).

### Players and control
- **11 players per side**: all on the field at once (Wikipedia: Madden insisted on 11).
- **One controlled player**: you steer the ball carrier or one defender, switching defender by button (memory).
- **Player traits**: each player has several ratings (speed, strength, hands, and so on); the 1988 game started with 8 to 12 per player (Wikipedia). How many the Genesis game keeps: (memory).
- **Generic teams**: no league or players association licence, so no real team or player names (Wikipedia).

### Teams, modes, saving
- **Teams**: 16 generic teams loosely based on 1990 league clubs, plus one bonus all-star "All-Madden" team (Wikipedia, MobyGames).
- **Modes**: regular season, playoffs, sudden death (MobyGames search summary); one or two human players, single or versus (Wikipedia: single-player and multiplayer).
- **Saving**: the console game uses passwords, not a save file (Wikipedia). Password length: (memory).
- **Weather and field**: snow, rain and mud exist; regular-season and sudden-death games are played in fair weather, playoff games can roll bad weather (Sega Retro via search summary).

### Offence
- **Play menu**: the offence picks a formation, which decides which plays are offered (Sega Does via search summary). Playbook total across both sides: 113 plays (Wikipedia). Split between offence and defence: (memory).
- **Plays kinds**: runs (inside, outside, sweep), short passes, medium passes, long passes, screens, play-action (memory).
- **Audibles**: change the play at the line (Wikipedia: audibles exist).
- **Pass**: choose a receiver with its button as the play unfolds (MobyGames); a pass can be dropped, caught, intercepted, batted (memory).
- **Run**: the carrier runs, dives forward, is tackled (MobyGames: dives, block tackles, sacks).
- **Kicks**: kickoff after every score (Sega Retro); field goal, extra point, punt (memory).

### Defence
- **Formation and play pick**: choose a formation and a coverage or blitz from it (memory).
- **Control one defender**: dive to tackle, swat, chase the ball carrier (MobyGames: dives, tackles, sacks).
- **Pass rush and sack**: the quarterback can be sacked (MobyGames).

### Game rules
- **Four quarters, a clock, downs**: 4 downs to move 10 yards (rules of the sport, memory for how the game implements them). Quarter length is adjustable (infographic) but the default is (memory).
- **Scoring**: touchdown 6, extra point 1, field goal 3, safety 2 (rules of the sport, memory).
- **Penalties**: (memory) whether the 1990 game has any; leave out of our version unless the owner asks.
- **Injuries and fatigue**: listed as adjustable features in a series infographic; whether the 1990 game has them is (memory). The injury ambulance is NOT in this game (Wikipedia).
- **Stats**: team stats screens exist (GamesNostalgia via search summary).

### Saving and UI
- **Menus**: team select, play menu with a small play diagram, scoreboard, field picture (memory). Pictures: `picture wanted: the play-select screen with diagram`.

## 3. Themes and features

- Tone: a serious sports simulation guided by a famous coach's playbook knowledge (1980 pro playbook was the source for the first game, Wikipedia), friendly commentary-style text (memory).
- Setting: one stadium look, grass field, crowd as a flat strip (memory).
- Modes: season, playoffs, sudden death, two-player.
- Presentation: arcade-style action over the computer game's exact simulation (Wikipedia: Park Place favoured action).

## 4. Level layout and count

- Layout style: one rectangular field, the same for every game; the only variation is weather (playoffs only) and home/away look.
- Counts: 1 field, 2 end zones, 11 players a side, 16 teams plus 1 bonus team, 113 plays, 4 quarters (memory), regular season length (memory), playoff bracket (memory).
- Pacing: a game is four quarters of play-calling, about 20 to 40 minutes real time (memory).
- Progression: win games to reach the playoffs, then the championship (memory); passwords record the stage.
- Gates: none, other than winning. Never copied: any real club, stadium, roster or schedule.

## 5. Everything with AI

All other players are AI: the 21 other players on field in a one-player game, and the whole opposing side. Plus a play-calling computer coach.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Opposing coach (computer plays opponent) | Picks offence and defence plays from the same menus, with a bias to run on short yardage and pass on long (memory); changes plays by down and distance (memory); never audibles from your formation (memory) | **Coach AI**: table of plays by down, distance, field zone, score; new code |
| A2 | Quarterback (AI side) | Takes the snap, drops back 3-7 steps (memory), looks for the first open receiver, throws or scrambles when pressured; sacked if the line fails | **Passer**, [`h_footballer`] in a new team colour |
| A3 | Running back (AI) | Takes the handoff, runs to the called hole, breaks tackles by strength vs tackler (memory) | **Runner**, [`h_fighter`] |
| A4 | Receivers and tight ends | Run the route in the play diagram, turn to the ball, catch by hands rating vs defender (memory) | **Catchers**, [`h_survivor`], [`h_boarder`] |
| A5 | Offensive line (5 blockers) | Block the nearest rusher, hold position; fail by strength rating | **Blockers**, [`h_builder`], [`s_cosy`], [`s_strong`] |
| A6 | Defensive line (4) | Rush the passer or hold the gap; sack chance by strength | **Rushers**, [`s_strong`], [`h_builder`] |
| A7 | Linebackers (3) | Read run or pass, fill a gap or drop into coverage or blitz as called | **Middle guards**, [`h_marine`], [`h_soldier`] |
| A8 | Cornerbacks and safeties (4) | Man or zone cover the receivers, jump the ball, last tacklers | **Deep guards**, [`s_ninja`], [`h_swordsman`] |
| A9 | Kicker and punter | Kick for distance and accuracy rating; field goal range depends on rating (memory) | **Kicker**, [`h_trainer`] adult variant: new model "slim kicker" |
| A10 | Your own teammates (AI on your side) | Same position rules as A2-A8, doing the called play while you steer one | Same bodies, your team colour |
| A11 | Second human (versus) | Replaced by AI when playing alone | Coach AI + positions |
| A12 | Crowd, referee, commentator | Cosmetic or text only (memory) | **Crowd strip** (picture), text label |

How an AI side must play a round: a drive of 3-12 plays; pick plays by situation; run the play as drawn; the quarterback throws to the first open receiver within about 3 s (memory), else scrambles; the defence reacts to the ball, tackles on contact by rating; on 4th down it punts or kicks a field goal inside a fixed range (memory), goes for it when behind late (memory).
Pattern groups (>= 20 needed only for a huge roster; not applicable): offence line pattern, rusher pattern, coverage pattern, kicking pattern, run-read pattern, pass-route pattern.

Count: 12 rows. Roster is regular (22 players, 8 position groups), so no 20-pattern grouping is needed.

## 6. Goals and achievements

Goal: score more points than the other side in four quarters; win the season, reach and win the playoffs. Lose: finish behind; in the playoffs, one loss ends your run (memory). Sudden death: first score wins (MobyGames).

Achievement kinds (our words):
1. Score a first touchdown.
2. Win a game.
3. Win a game by 20 or more points.
4. Throw 3 touchdown passes in one game.
5. Run for 100 yards in a game (memory: yard stat exists).
6. Complete a pass of 40 or more yards.
7. Make a sack.
8. Make an interception.
9. Kick a field goal from long range.
10. Win in sudden death.
11. Win a playoff game.
12. Win the title.
13. Beat the bonus all-star team.
14. Win in bad weather.
15. Shut the other side out.
16. Win with no turnovers.
17. Win a season with every team beaten.
18. Win a versus game on the last play.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title and the coach's name and likeness | New title, e.g. "Playbook Pro"; no real person (record) |
| The 16 clubs and the All-Madden team | 16 invented clubs with our own city-less names and colours, plus a bonus "Star Squad" (record) |
| League, rules brand, real players | No league name or players; our own made-up ranks |
| The 113 plays and the playbook names | Our own play list built from kinds (run inside, run outside, short, deep, screen, blitz, zone) with fresh names (data file) |
| The two-colour field look, scoreboard, menus | Our own drawn field and boards |
| The coach's commentary text and manual notes | New original lines |
| The cover art | New art |
| The music and sound | Our own sound ids |
| Passwords | Our own save format (no copied scheme) |

Not-allowed list for a building agent:
- the title, the coach, any real team, player, league, stadium, or logo;
- the original 113 plays by name, number or diagram, and the real playbook it was drawn from;
- the original menu layout, music, voice, and text;
- the real schedule or bracket.

## 8. Match against what we already have

Base: neither. The walking sim has no teams, ball, or turn menus; the block sandbox has no ball or rules. Football needs a new base. A mechanic that exists only in the sandbox scores at most 50 (WHAT_WE_HAVE section 0).

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Behind-the-passer camera | third person follow camera, fixed offset | 45 | Move offset behind and higher; scroll with ball |
| M2 Side-scrolling field view | top-down / side cam offsets (no record uses them) | 25 | Lock one axis |
| M3 Pre-snap play menu with diagram | pause menu, list screens in sandbox | 15 | Cursor menu plus diagram drawing |
| M4 Control one player | walking movement, one body | 35 | One steered body, others on rails |
| M5 11 v 11 players moving by a play | creatures only wander | 5 | Route and role follower |
| M6 Receiver buttons for passes | none | 0 | Button-to-target mapping |
| M7 Passing a ball | bow arrows only | 15 | Ball with arc, catch test |
| M8 Tackles and dives | melee hit, knockback | 15 | Contact test, tackle state |
| M9 Run, break tackle | none | 5 | Strength vs tackle roll |
| M10 Kicks and punts | none | 5 | Ball arc plus accuracy |
| M11 Down and distance, line of scrimmage | none | 0 | Rules state machine |
| M12 Four quarters and game clock | day clock only | 20 | Game clock label |
| M13 Scoring and scoreboard | text label | 10 | Scoreboard drawing |
| M14 Player ratings | none | 0 | Rating table per body |
| M15 Season, playoffs, sudden death | level chain only | 20 | Fixture table |
| M16 Passwords or save | sandbox save | 25 | Save a season state |
| M17 Weather | none | 0 | Rain or snow drawing, slip rule |
| M18 Audibles | none | 5 | Menu at the line |
| M19 Pause | pause menu | 80 | Works as is |
| M20 Two-player versus | none | 0 | Second controller, not supported |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Coach AI | none | 0 | Situation table |
| A2 Passer | `h_footballer` body | 30 | Body only; throw logic new |
| A3 Runner | `h_fighter` body | 30 | Body only |
| A4 Catchers | `h_survivor`, `h_boarder` | 30 | Bodies only |
| A5 Blockers | `h_builder`, `s_cosy`, `s_strong` | 30 | Bodies only |
| A6 Rushers | `s_strong`, `h_builder` | 30 | Bodies only |
| A7 Middle guards | `h_marine`, `h_soldier` | 30 | Bodies only |
| A8 Deep guards | `s_ninja`, `h_swordsman` | 30 | Bodies only |
| A9 Kicker | new body | 15 | Slim kicker model |
| A10 Teammates on your side | creatures | 5 | Same role AI |
| A11 Versus AI | none | 0 | Coach AI |
| A12 Crowd and referee | none | 0 | Crowd picture |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Football field with markings | walking sim flat level | 35 | Painted ground sheet |
| F2 16 teams plus bonus team | none | 0 | Data table of colours |
| F3 113-play playbook | none | 0 | Data list |
| F4 Stadium and crowd | `bleachers_metal`, `grandstand_piece`, `scoreboard`, `goal_frame` | 80 | Ring the field |
| F5 Goal posts | `goal_frame` | 85 | Place at each end |
| F6 Player bodies | people bodies in many looks | 70 | Team colours per part tint |
| F7 TV picture fit | 276 x 191 | 85 | Fits |
| F8 Sound (whistle, crowd, hits) | hit light and heavy, music loops | 40 | New whistle and crowd |
| F9 Achievements | data lists | 50 | Counters for yards, sacks |
| F10 Auto-player | A* walking bot | 0 | Needs a football bot |
| F11 Passwords or saves | sandbox save | 25 | Season file |
| F12 Weather | none | 0 | Overlay effects |

Counts: mechanics 20 + AI 12 + features 12 = 44 rows. At 80 or more: 4 of 44 (9%): M19 pause, F4 stadium, F5 goal posts, F7 picture fit.

## 9. To build (everything under 80)

### Code
1. New base: a football rules engine (downs, clock, scoring, possession, kicks) and fixed playing field: lifts M11, M12, M13, M15, F1.
2. Play system: formations, routes, role follower for 22 players, play data: M3, M5, M9, A2-A8, A10, F3.
3. Ball, pass, catch, tackle, kick physics: M6, M7, M8, M9, M10.
4. Coach AI and difficulty: A1, A11.
5. Control of one player, switch defender, receiver buttons, camera: M1, M2, M4, M6, M18.
6. Ratings and team data: M14, F2.
7. Save/season, weather, versus: M15, M16, M17, M20, F12.
8. Football bot for the auto-player: F10, F9.

### Model / art
- Slim kicker body, team kit colour sets (16 plus 1).
- Field ground texture with markings (nothing like this in the 33 textures).
- Crowd strip picture, scoreboard 2D art, play diagram art.
- Football prop (`picture wanted: a ball in our style`).
- picture wanted: behind-passer view at 276 x 191 with the field and a few players.

## 10. Not verified

- Looked up: Wikipedia (1990 game page: 16 teams plus All-Madden, 113 plays, passwords, camera from behind the quarterback, receivers on buttons, no licences, 28 teams on SNES; Madden NFL page: 11 players, 8-12 traits in 1988, 1980 playbook, Park Place action focus, 400,000 copies); web search summaries (MobyGames: modes, tackles, sacks, weather; Sega Retro: weather timing, kickoff after scoring; Sega Does: formation decides the plays; an infographic for adjustable quarter length, fatigue, injuries). Sega Retro refused direct reads; Fandom, GameFAQs not tried.
- Still from memory (marked above): play split between offence and defence, quarter length default, number of quarters, password length, penalties, injuries in this edition, kicking rules and ranges, AI tendencies, rating count in the Genesis game, menu layout, season length, playoff bracket.
- Flag for the owner: the replacement bodies are still humans (it is a human sport); kinds are changed through teams, names, colours. A fully non-human replacement (creature teams) would need a decision. The sport's own rules (downs, scoring) are kept as mechanics.
- Scores from WHAT_WE_HAVE only; no ball, team or rule code exists; the project has no sports base.
