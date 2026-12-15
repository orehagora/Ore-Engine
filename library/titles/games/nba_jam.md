# Breakdown: NBA Jam (1993 arcade; two-on-two, one or two humans, every other player is AI)

Facts: Wikipedia "NBA Jam (1993 video game)" (rules, on-fire, tournament edition differences, rosters); a long-standing player FAQ hosted at cs.cmu.edu (shot clock, catch-up, dunks, codes kinds, team and guest counts); a web-search summary of an arcade-museum entry and a Genesis manual (quarter length). Sites that refused or were skipped: Fandom, GameFAQs, Giant Bomb. Numbers I could not confirm are marked "(memory)" and listed in section 10. The FAQ may describe a later revision, so counts are flagged where unsure. Edition: the base 1993 game; the 1994 Tournament Edition changes are named only to leave them out.
Our side: `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

Two players per side on a half-size court, a few seconds of play per possession, and no fouls: you shoot, pass, steal, shove, and dunk absurdly. Make three baskets in a row and a player goes "on fire" (better aim, endless sprint) until the other side scores. The computer quietly helps whoever is behind. Remove the no-fouls shove-and-dunk speed, the on-fire streak, or the catch-up help, and it stops being this game. Short quarters make a whole match a quarter of an hour.

## 2. Mechanics

**Camera and view**
- **Side-on court camera (side scrolling)**: the view follows the ball along a long court from the side, a little above (memory). Players are large sprites; the hoop sits at each end.
- **Half court (new mechanic)**: with two on two, the whole court fits a few screens of scroll.

**Movement**
- **Run and turbo**: a stick runs; a turbo button makes you faster, jump higher, and shoot and pass better. The turbo meter drains while used and refills when you stop (summary of a sequel's page; the base game matches by design, memory).
- **Jump and dunk (jumping)**: jumps are very high; dunk kind depends on where you are on the court and the buttons held. You must be moving for the biggest dunks (FAQ). In the fourth quarter and overtime, dunks can break the backboard (FAQ).
- **Fall (knockback)**: a hard shove or a steal with turbo knocks a player down (FAQ).

**Combat (the contest)**
- **Shove and elbow (shoulder charge)**: no foul is called. Shove is a defensive press; turbo twice plus shoot throws an elbow (FAQ).
- **Block and steal (blocking)**: a jump near a shooter blocks; steal is a swipe at the ball carrier.
- **Goaltending (new mechanic)**: the only violation besides the clock; the arcade rules say it is the one you can be called for (Wikipedia). A summary of one source says it is never called when a player is on fire (memory, sources disagree).
- **24-second shot clock**: the only other rule (Wikipedia). Fan sources say the computer holds until the clock is under 5 s, then forces a move (FAQ).

**Scoring**
- **Two- and three-point shots (shoot at goal)**: shot chance depends on court spot, distance to the hoop, defence faced and the score (FAQ: "hot spots" give a steady pattern per spot).
- **On fire (streak reward)**: three baskets in a row by one player. Unlimited turbo and better shooting; ends when the other team scores, or after four more straight baskets (Wikipedia). The FAQ says it usually ends around 30 points (sources differ).
- **Alley-oop (new mechanic)**: the player without the ball runs under the hoop and jumps; the ball carrier turbo-passes (FAQ).
- **Catch-up help (new mechanic)**: the FAQ says that when a lead is over 20 points, the computer lowers the leader's shooting chance and raises the trailer's. A cheat code can turn this off (FAQ, "Fair Shake"). Critics call it heavy.
- **Overtime (match clock)**: played when tied (rules not looked up, memory).

**Game structure**
- **Quarters (match clock)**: 4 quarters of 3 minutes (a Genesis manual summary; arcade likely the same, memory). Whole match about 15 minutes.
- **Tournament Edition (not our base)**: three players a team with two on court, substitutions, fatigue; left out.

**Saving and UI**
- **HUD (score counter)**: score, quarter clock, shot clock, turbo bar, a name by the controlled player (memory).
- **Team select (character select)**: pick a team and one of its pair to start (memory); initials entry unlocks secrets.
- **Codes (cheat codes)**: initials plus a birthday unlock special guest characters; button codes toggle effects. FAQ code kinds: big heads, defensive and offensive power-ups, combos, shot-percentage display, "fair shake" (no catch-up), a design-team screen and a hidden tank mini-game (Wikipedia: held buttons before the court appears, one minute).
- **No saving (new mechanic)**: none; a "beat all teams" run unlocks harder computer opponents (FAQ).

## 3. Themes and features

- Loud sports-show tone: fast, over-the-top, a shouting announcer (memory).
- Pairs on a court, with three-point and dunk specialists by team.
- Real teams and players in the original; ours are made-up teams from our people bodies.
- Hidden guest characters and hidden effect codes (a long tradition of the original).
- One or two human players, the rest AI.

## 4. Level layout and count

- One basketball court in an indoor arena. No levels. One match is 4 quarters of 3 minutes.
- Original rosters: 27 teams (FAQ) with two player slots each (Wikipedia says the arcade used 1992-93 rosters). 18 special guests, 13 public and 5 hidden (FAQ).
- Progress: win a match, play the next team, wins add up; beating all teams unlocks a harder run (FAQ).
- Our design: 16 made-up teams of two, a round-robin ladder, 3-minute quarters.
- Run length: 15 minutes a match; a full ladder is hours (memory).

**Units in play order** (the original's own units; sources in section 10). Every unit is a match on the same basketball court in an indoor arena:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Match 1: basketball court, indoor arena, two on two | one full court; 4 quarters of 3 minutes | about 12-15 minutes (memory for the real time) | run, turbo, pass, shoot, dunk, shove, block, steal, on fire, shot clock |
| 2 | Matches 2-9 against new teams (memory for count before it gets hard) | the same court | 12-15 minutes each (memory) | rival pairs with three-point or dunk strengths; catch-up help shows |
| 3 | Matches 10-27: the rest of the 27 teams | the same court | 12-15 minutes each (memory) | stronger computer pairs (memory) |
| 4 | Overtime, only after a tie | the same court | a few minutes (memory for length) | sudden finish rules (memory) |
| 5 | The harder run after all teams are beaten (FAQ) | the same court | 12-15 minutes a match | harder computer opponents |

**Unit 1 for our build**: match 1 on a basketball court in an indoor arena, two on two against an easy pair, about 15 minutes (shorter quarters are allowed for the stream).

## 5. Everything with AI

Multiplayer rule: The AI plays every other player. Health class: nobody dies. Everything is shot chance, speed and knock-downs.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Opponent ball handler (CPU) | Runs the ball up in the first seconds, passes to its partner when guarded, shoots at the clock under about 5 s (FAQ), dunks when it gets under the hoop; shoots on a head-fake read | **Rival guard**: new roster of `s_skater`, `s_punk`, `s_rocker` bodies |
| E2 | Opponent big man (CPU) | Camps near the hoop, dunks, rebounds, sets a screen for his partner (screens open threes per FAQ) | **Rival centre**: `s_strong`, `s_cosy`, `h_fighter` bodies |
| E3 | CPU defence | Presses the ball, jumps on a shooter for a block, shoves at close range, steals; leaves its man to help (memory) | Same roster |
| E4 | Teammate AI (your partner) | Stays in an open spot, takes passes, shoots from spots, goes for an alley-oop when you call, defends the other side's second player | **Partner**: `s_hero`, `h_footballer`, `s_rocker` |
| E5 | Catch-up referee | Not a body: a rule. Lead over 20 points means a worse shot chance for the leader, better for the trailer (FAQ) | Our own tune number |
| E6 | Special guests (18, 13 public) | A normal player with different strengths: more three-point or more dunk, a trade-off (FAQ) | **Guest bodies** from `s_*`/`h_*` with joke names; codes ours |
| E7 | Mascots and crowd | Static background, no AI (memory) | `h_mascot`, `h_critter` on the side |
| E8 | Hidden tank mini-game | A one-minute tank side game with its own AI (Wikipedia) | Skip; or our own `mech_walker` practice mode |

Bot rules for AI players of any team: three roles (ball carrier, screener/rebounder, defender); each decides every 0.25 s from the shot clock, distance to the hoop, defender distance and the score; the harder the setting, the stronger the catch-up; no AI can foul because nothing is a foul.

## 6. Goals and achievements

- **Goal**: win the match by more points than the other side after 4 quarters (with overtime); win the ladder.
- **Win**: more points at the end of the fourth quarter or overtime.
- **Lose**: lose a match (you may play again; no game over, memory).

**Unit 1 must-complete** (each one a check can tell is done):
- win match 1 (more points after 4 quarters or overtime);
- score at least one dunk and one three-pointer;
- make one steal or one block;
- score 30 points or more as a team.

Achievement kinds:
1. Win a first match.
2. Win by 20 or more.
3. Score on fire for the first time.
4. Score four on fire in a row.
5. Dunk in the fourth quarter after breaking a backboard.
6. Hit three three-pointers in one quarter.
7. Block three shots in a match.
8. Steal three times in a match.
9. Win an alley-oop dunk.
10. Win without using turbo for a full quarter.
11. Win with a lead of 20 given back to the catch-up rule.
12. Beat every team in a ladder.
13. Win while on fire at the buzzer.
14. Score in the last second.
15. Win overtime.
16. Win with partner points over yours.
17. Win a match with the shot clock never expiring.
18. Try the practice mode.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title "NBA Jam", the league and every team name, logo and city | **Street Hoops**; made-up teams named after places in our world (new data) |
| Every real player and likeness; special guest names | Made-up players on our people bodies; our own joke guests |
| The digitized photo look | Our PS1 actors (`s_*`, `h_*`) |
| The announcer lines ("He's on fire", "Boom shakalaka") | Our own call lines, recorded fresh |
| Music and sound | Our sounds (`hit_light`, `hit_heavy`, `goal`, `level_clear`); `music_walk` |
| Hidden codes and guest-unlock initials | Our own list, none copied |
| The court markings, scoreboard art and the arcade attract screen | Our own court and HUD |
| The tank mini-game | Our own or none |

Not-allowed list: the title; league, team and player names; real people and brand marks; announcer phrases; guest codes; the court look; the score board; the attract mode; the tune.

## 8. Match against what we already have

Base it would run on: neither. Neither base has a ball, a court, a score board or a side camera: both are about one body in a world. The walking sim gives movement, a side camera by `cam.offset`, and one text label. The sandbox gives the bot idea and a boss bar. Anything about physics bodies scores 0-10.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Side court camera | `cam.offset` to the side, `mover.lock` | 40 | No ball follow, no bounds |
| M2 Run | walking `mover` | 45 | Add turbo speed and meter |
| M3 Turbo meter | none | 5 | New |
| M4 Big jump and dunk | walking jump 1 m | 15 | New hang time and arc |
| M5 Ball with real flight | none (bow arrows only) | 10 | New bounce, bounce off the rim |
| M6 Shoot, aim at the hoop | sandbox bow | 15 | New shot chance table |
| M7 Pass | none | 0 | New |
| M8 Steal | melee hit | 10 | New |
| M9 Block | none | 5 | New |
| M10 Shove and knock-down | creature knockback | 25 | Apply to a player body |
| M11 Goaltending and shot clock | none | 5 | New |
| M12 On fire streak | achievement counters | 15 | New streak rule |
| M13 Catch-up help | none | 0 | New |
| M14 Quarters and clock | sandbox day timer | 25 | New match clock |
| M15 Score board HUD | one text label | 20 | New |
| M16 Team select and codes | `game.cpp _menu` | 20 | New |
| M17 Alley-oop | none | 0 | New |
| M18 Backboard break | `breaks_blocks` data attack | 15 | New |
| M19 Hot-spot shot chance | none | 0 | Data table |
| M20 Sound | `hit`, `goal`, `level_clear`, `game_over`, `music_walk` | 80 | Data only |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Rival guard | people bodies; hostile creature | 20 | New ball-carrier behaviour |
| E2 Rival centre | people bodies | 20 | New |
| E3 CPU defence | hostile melee | 20 | New |
| E4 Partner AI | tamed pet follow | 25 | New |
| E5 Catch-up rule | none | 0 | New |
| E6 Guest players | people bodies | 40 | Data per player |
| E7 Mascots | `h_mascot`, `h_critter` | 80 | Place |
| E8 Tank mini-game | `mech_walker` | 15 | Own mode |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 One court | level pieces (`scoreboard`, `goal_frame`, `bleachers_metal`) | 55 | Hand-built level |
| F2 Ladder of matches | `next` chain | 40 | Needs scores |
| F3 Two humans | none | 0 | New local split input |
| F4 Team data | prompts records | 30 | New |
| F5 Pause menu | `hud.cpp pause_menu` | 85 | Reuse |
| F6 Achievements | `achievements.cpp` | 55 | New counters |
| F7 Auto-player | none for a ball game | 0 | New |
| F8 Units in play order (27-team ladder, harder run) | `next` chain | 30 | Ladder of team records |

Counts: mechanics 20 + AI 8 + features 8 = 36 rows. At 80 or more: 3 of 36 (8%) (M20, E7, F5).

## 9. To build (everything under 80)

**Code**
1. Ball and hoop physics: bounce, rim, flight, pass, steal, block (lifts M5-M9, M17, M18).
2. Match rules: score, quarters, shot clock, goaltending, overtime, on-fire streak, catch-up (lifts M11-M14, M19, E5).
3. Basketball AI: ball-carrier, defender, partner and centre roles (lifts E1-E4, F7).
4. Turbo, jump, dunk arcs (lifts M2-M4).
5. Court camera with ball follow (lifts M1).
6. Two humans, split inputs, scoreboard, team select, codes (lifts F3, F4, M15, M16).
7. Ladder (lifts F2, F8).

**Model / art**
- New models: basketball, hoop and backboard, a court tile set.
- picture wanted: the side court at 276 x 191 with the ball, scoreboard and two small players.

## 10. Not verified

- Looked up: Wikipedia (no fouls but goaltending and 24 s, on-fire rule, tournament edition, codes, tank game, roster years); the player FAQ at cs.cmu.edu (shot clock reading, catch-up over 20 points, 27 teams, 18 guests, hot spots, dunk and alley-oop inputs, backboard break); a search summary of arcade-museum and a Genesis manual (3-minute quarters).
- From memory: camera height, HUD content, overtime rule, whether goaltending is called while on fire, a "no game over" loss, turbo meter size and refill rate, number of buttons, run length.
- The FAQ may describe a later revision (Tournament Edition); the arcade team and guest counts are uncertain.
- Deepen pass 30 Nov 2026: no new search; the unit table uses the 27 teams, the 3-minute quarters and the harder run already sourced above. New (memory): real minutes per match, when the ladder gets harder, overtime length and rules. The court is named as an indoor arena (memory: the arcade court art).
- Project: only `WHAT_WE_HAVE.md`.
- Owner decision: real players and teams are replaced by made-up ones; the catch-up help is a hidden rule kept as a mechanic.
