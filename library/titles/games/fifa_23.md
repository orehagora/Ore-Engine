# Breakdown: FIFA 23 (2022, one human against AI: quick match, tournament and career-style league; 11-a-side)

Facts looked up on Wikipedia (FIFA 23 release, modes, licences, crossplay, HyperMotion2, women's club football; Laws of the Game history) and web-search summaries (new shooting, set-piece and penalty systems; default half length). Everything not named there is marked "(memory)".
Our side comes from `library/titles/WHAT_WE_HAVE.md`; no project code was opened. Real players, clubs, leagues, kits, stadiums and licensed music are never recorded as content: they are on the section 7 list.
Edition: this is FIFA 23 only. Later games in the series (the renamed EA series from 2023) are not used.

## 1. Core idea

A real-time 11-a-side football match seen from the side and above. You control one player at a time (the one nearest the ball, or the one you pick) with a stick and a few buttons: pass, through ball, shoot, cross, sprint, tackle, switch player. The other ten are AI that hold shape, run into space and defend. The loop is: win the ball, move it up the pitch with short passes and runs, create a shot, score; and defend the same in reverse; 90 match minutes pass in a shortened real time (about 6 minutes a half by default, see section 2). Around that sit seasons, a table and a manager side. What cannot be removed: the ball and its flight, 11 per side with positions and a formation, a goalkeeper, offside, fouls and cards, set pieces, and a scoreboard.

## 2. Mechanics

### Camera and view
- **Broadcast camera**: a side-on high camera that slides with the ball; alternate cameras (end-to-end, close-up, player-behind) exist (memory).
- **Player marker**: an arrow above the controlled player; switching changes the arrow (memory).
- **Radar and HUD**: a score bar top left (teams, goals, clock), a small radar, a stamina bar by the player (memory).

### Movement
- **Eight-direction move** with analogue speed; players turn slowly when running fast.
- **Sprint**: held; drains stamina over the match (memory).
- **AcceleRATE**: players differ in how quickly they reach full speed ("explosive", "controlled", "lengthy" kinds) (web-search summary: varied acceleration).
- **Jockey** defence: a held button to back off and stay in front of the attacker (HyperMotion2, web-search summary).
- **Technical dribbling**: a button for a low, close control and tight turns, with "Active Touch" paths to the ball (Wikipedia; current-generation versions only).
- **Animations**: HyperMotion2 gave over 6,000 animations (Wikipedia). Not needed for us; we use our clip sets.

### The ball and passing
- **Ball physics**: a rolling, bouncing, spinning ball with air drag, hitting posts and players (memory).
- **Pass kinds**: ground pass, through ball, lob, driven pass, cross (lofted, driven, early), one-two (memory). Pass power by hold length.
- **Trapping and first touch**: player attributes decide control (memory).
- **Passing target pick**: the pass goes to the receiver nearest the stick direction.

### Shooting
- **Shot**: power by hold length, aim by stick; finesse, chip, volley, header, low-driven kinds (memory).
- **Power shot**: a stronger, slower strike with a risk of losing the ball first (web-search summary of FIFA 23's new system).
- **Goalkeeper save**: AI keeper positions and dives, parry or catch.

### Tackling and fouls
- **Standing tackle, slide tackle, shoulder challenge, pressure by an AI teammate** (memory).
- **Fouls**: unfair tackles bring free kicks; yellow card for the first serious foul; a second yellow or a violent one is a red card and the player leaves (memory).
- **Advantage play** (memory).

### Set pieces
- **Kick-off, throw-in, goal kick, corner, free kick, penalty** (memory).
- **Free kicks and corners**: the right stick sets the aim point, curl and height, with a guide line for the first metres; decision time of about 10 s before the game takes the kick; you can score from a corner; a defender can lie down behind the wall (web-search summary of FIFA 23).
- **Penalties**: a timing ring whose speed depends on the taker's skill and match pressure, so the fifth shootout kick is faster than a late consolation penalty (web-search summary).
- **Offside**: a player level with the second-last opponent is onside; the rule has been in this form since 1990 (Wikipedia Laws page).

### Match rules
- **Players per side**: 11 (Wikipedia, since 1897).
- **Match length**: 90 minutes by default in the laws (Wikipedia); the game compresses this into halves of about 6 minutes (web-search summary: sources disagree; some say 5 in Career Mode; options from 3 or 4 up to 20 minutes per half).
- **Substitutions**: five per match in the laws since 2022 (Wikipedia); in game, three or five (memory).
- **Extra time and penalty shootout** in knockout matches (memory).
- **Goal size and pitch**: 7.32 m x 2.44 m goals; pitch about 105 m x 68 m (memory; Wikipedia gives the 130 yard maximum length only).
- **Penalty area** 18 yards, goal area 6 yards, penalty mark 12 yards, an arc 10 yards from the mark (Wikipedia history lines).
- **Injuries and fatigue** (memory).

### AI settings and tactics
- **Difficulty levels**: five or six from beginner to hardest (memory).
- **Formations**: about 30 (memory); each sets the position of 10 outfielders.
- **Team instructions**: attacking width, defensive depth, style of build-up (memory).
- **Player roles and attributes**: speed, shooting, passing, dribbling, defending, physical; positions (GK, CB, FB, DM, CM, AM, winger, striker) (memory).

### Modes (what exists in this edition)
- **Kick-off** (quick match, local and online), **career** (player or manager), **Ultimate Team** (card-pack squad building; Wikipedia only names it as the crossplay mode), **Pro Clubs** (online, one human per player; excluded from crossplay per Wikipedia), **Volta** (small-sided street football; Wikipedia mentions only its music), **men's and women's World Cup modes** (Wikipedia: the men's tournament mode released 9 November 2022 with 32 qualified teams plus 15 non-qualifiers; the women's mode June 2023 with 32 teams).
- **Women's club football**: new in this edition, with two leagues at launch (Wikipedia).
- **Crossplay**: only between same-generation consoles in some modes (Wikipedia).
- **Online and economy modes** (Ultimate Team packs, transfer market, ranked): dropped for us.

### Saving and UI
- **Career save**: season calendar, table, squad, transfers, finances (memory).
- **Menu**: a hub of tiles; match setup screen with teams, kits, stadium, time of day, weather (memory).
- **Replays and highlights** after goals (memory).
- **Training mini-games** (memory).
- **Soundtrack**: about 40 licensed old tracks added in Nov 2022 as a bundle (Wikipedia); we drop all licensed music.

## 3. Themes and features

- Authentic-feel football presentation: stadium atmosphere, chants, commentary, TV-style overlays, club kits and crests.
- Modes as above: quick match, a season, a cup, a career.
- Licensing is the product's selling point: over 30 licensed leagues, over 100 stadiums, over 700 clubs and more than 19,000 players (Wikipedia). We cannot copy any of it.
- Cheerful sports tone with highlights and goal celebrations.
- A cup mode; a women's side of the game; crossplay.

## 4. Level layout and count

- **One pitch type**, 11 a side, with one set of line rules; stadiums differ in look only (stands, roof, crowd), over 100 licensed ones (Wikipedia). For us: one pitch geometry, 6 stadium looks, 3 times of day, 3 weathers (our counts).
- **Progression**: a season of league matches against AI clubs, a cup knockout, optional promotion. No world map.
- **Our scope**: 1 league of 12 fictional clubs (22 matches a season), 1 cup of 16, 2 seasons; one match is about 12 minutes real time.
- **Pacing**: every match is one level. Difficulty is the AI level set per club.
- Never copied: the real clubs, leagues, fixtures, stadiums and kits.

## 5. Everything with AI

Every player on the pitch other than the one you control is AI. Humans in football are replaced by fictional footballers: every real player, club and referee is gone; our players use existing human bodies (`h_footballer`, `s_*`) with new faces and names, and never a streamer preset. The behaviour of the AI must be kept as listed. Roster grouped by role pattern.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Opponent goalkeeper | Holds a line near the goal, steps out to cut angles, dives for shots with a reaction delay (memory), catches or parries, kicks or throws to start play | **Keeper** (`h_footballer` in a lime kit; new face) |
| A2 | Opponent centre-backs | Mark the nearest striker, hold a back line, step up to tackle, clear the ball under pressure | **Back pair** (`s_strong`, `s_knight` bodies in our kit) |
| A3 | Full-backs | Hold the wide lane, join attacks by overlapping runs, track wingers back | **Wide backs** (`h_boarder` and `h_driver` bodies, helmets removed) |
| A4 | Defensive midfielder | Sits in front of the back line, intercepts passes, wins loose balls | **Anchor** (`s_cosy` body) |
| A5 | Central midfielders | Shuttle: support the ball carrier, offer a short pass, press when ball is lost | **Engine pair** (`h_survivor`, `h_soldier` bodies) |
| A6 | Attacking midfielder (playmaker) | Finds pockets, threads through balls, takes shots from range | **Weaver** (`s_hero` body) |
| A7 | Wingers | Hug the touchline, dribble past the full-back, cross early or cut inside to shoot | **Flankers** (`s_skater`, `s_biker` bodies) |
| A8 | Strikers | Make runs behind the line (timed to stay onside), hold up the ball, finish with one or two touches | **Pair up front** (`h_fighter`, `s_punk` bodies) |
| A9 | Teammates of the human (same roles) | Follow the formation, shift with the ball, make runs when you hold the ball, can be given instructions | Same bodies in the human's kit |
| A10 | Referee and assistants | Whistle fouls by contact severity, show yellow or red, point offside, give advantage | **Warden** (`s_worker` body with a whistle; new model prop) |
| A11 | Opponent manager AI (tactics) | Changes formation or substitutes when losing, or when a player is tired or sent off | Data-driven coach, no model |
| A12 | Substitutes and bench | Come on when asked or when the AI manager decides | Same bodies |
| A13 | Crowd | Reacts to chances and goals with sound and a roar | Sound only; a flat crowd image |
| A14 | Team AI shape (all 10 outfielders, each side) | Keep formation lines, a compact block when defending, press the ball carrier with the nearest 1-2, drop back when the ball is behind | One shared "team brain" |
| A15 | Set-piece AI (corners, free kicks, throw-ins) | Defenders mark zones or players; attackers crowd the box; wall of 3-5 for a free kick | Same brain |
| A16 | Difficulty settings | More reaction speed, tackle success, shot accuracy and pass accuracy at higher levels | One data table |
| A17 | Pro Clubs and online opponents | Other humans | Dropped; the AI stand in under A1-A8 |
| A18 | Career-mode AI clubs (transfers, form) | Squad strength, results by a hidden rating | Data table for 12 clubs |

Behaviour notes a bot must follow: shape first (hold the zone), then ball (nearest presses), then the pass (the free player with the best angle), then the shot (inside 25 m with a clear line or when the keeper is off line).

## 6. Goals and achievements

Goal: score more than the opponent in each match; win the league, the cup, or reach set targets in a career. Lose by finishing behind or being knocked out. A match is a draw if level after 90 minutes unless it is a knockout (memory).

Achievement kinds:
1. Score a first goal.
2. Win a first match.
3. Win without conceding.
4. Win by 4 or more goals.
5. Score from outside the box.
6. Score with a power shot.
7. Score a header.
8. Score direct from a corner.
9. Score a free kick.
10. Score a penalty.
11. Win a penalty shootout.
12. Score a hat trick.
13. Make 10 passes in a row.
14. Win a match after being a goal down.
15. Win the league.
16. Win the cup.
17. Win a season with no losses.
18. Win with only one card.
19. Beat the hardest difficulty.
20. Stop a penalty.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name "FIFA", "EA SPORTS", any series mark and the logo | A new game name from the record; genre font from `library/prompts.json` |
| Every real player, name, face and rating | Fictional players (names and faces our own) built from finished human bodies |
| Every real club, league, nation, crest and kit; the exact league tables | 12 fictional clubs, one league, our crests and kits |
| Real stadiums and their names | 6 invented stadium looks |
| Real referees and commentators; real voices | None; a short invented crowd and whistle sound set |
| Licensed soundtrack and the 40 reissued tracks | Our own loops (`sounds.json` ids) |
| Real competition names (World Cup, Champions League and others) | Our own cup and league names |
| Ultimate Team packs, coins, the transfer market, card art and rarity names | Dropped |
| HyperMotion2, AcceleRATE, "PowerShot", "Active Touch" and other feature trademarks | Generic words: "power shot", "acceleration kind", "close control" |
| Icon and Heroes card sets (real retired players) | Dropped |
| Women's league names | Our own 12-club league (can use a women's squad as bodies) |

Not-allowed list for a building agent:
- the names FIFA, EA, the series marks, any real player, club, league, referee, stadium, competition, crest or kit;
- any licensed music, commentary or face scan;
- any Ultimate Team, pack or card art; any real transfer data or ratings.

## 8. Match against what we already have

Base: neither base fits. Football needs a ball with rolling and bouncing physics; WHAT_WE_HAVE section 1 says there are no vehicles, mounts or physics (no rigid bodies, no bouncing, no rolling, no throwing objects). The walking sim has a third-person follow camera and fixed levels; the block sandbox has the AI. Creature AI is real time but built for one human target with no teams, no formation and no ball.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Broadcast side camera | third-person follow camera `cam.offset` | 35 | Wider offset, follow the ball not the body |
| M2 Eight-direction move | walking sim `_move` | 70 | Speed values; WASD is world-relative which suits a pitch |
| M3 Sprint with stamina | none | 10 | Speed multiplier and a bar |
| M4 Acceleration kinds | accel in `mover` record | 40 | Per-player accel value |
| M5 Jockey and close control | none | 5 | Slow-turn mode |
| M6 Ball physics (roll, bounce, spin, drag, posts) | none | 5 | New code |
| M7 Pass kinds and target pick | `Mobs::pick` crosshair pick | 5 | Nearest-in-direction pick |
| M8 Shot with power, aim, curve | `bow.cpp` (draw, speed, gravity, hit) | 25 | Same idea for a ball; spin missing |
| M9 Goalkeeper save logic | none | 0 | New |
| M10 Tackle and challenge | melee hit pick | 10 | Contact test with timing |
| M11 Fouls and cards | none | 0 | Rule code |
| M12 Offside | none | 0 | Line test at pass time |
| M13 Set pieces (6 kinds) | none | 0 | Restart state machine |
| M14 Free kick and corner aiming | none | 5 | Aim guide with 2D draw |
| M15 Penalty timing | none | 0 | Ring |
| M16 Match clock, halves, extra time, shootout | day clock (`sandbox.cpp _day`) | 15 | Timer and rules |
| M17 Substitutions and injuries | none | 0 | Squad data |
| M18 Formations and team instructions | none | 0 | Data |
| M19 Difficulty table | tune.json | 40 | Data |
| M20 Control switch to nearest player | none | 5 | Pick by ball distance |
| M21 Pause | pause menu in both bases | 80 | Works |
| M22 Career save | sandbox save only | 20 | New file |
| M23 Replays | none | 0 | Skip |
| M24 Stamina and fatigue | hunger meter (`survival.cpp`) | 25 | Bar |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Goalkeeper | none (creatures do not defend a line) | 5 | New behaviour |
| A2-A8 Outfield roles | creature AI walks at the player, no formation | 10 | New team brain, no path finding either (straight-line walking) |
| A9 Human's teammates | pets follow the player (`_pet`) | 25 | Shape-based follow |
| A10 Referee | none | 5 | Rule code and model |
| A11 Opponent manager | none | 0 | Data |
| A12 Bench | none | 0 | Squad data |
| A13 Crowd | sound ids | 50 | Reuse |
| A14 Team shape | none | 5 | New |
| A15 Set-piece AI | none | 0 | New |
| A16 Difficulty | none | 15 | Table |
| A18 Career AI clubs | none | 0 | Table |
| Bodies for players | finished human bodies (`h_footballer`, `s_*`) | 85 | Kits are tints, new faces |
| Auto-player for football | bots know no ball game | 0 | Same brain as team AI |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 One pitch with lines, goals, stands | `goal_frame` and `grandstand_piece` models, flat levels | 55 | Pitch box, line texture |
| F2 6 stadium looks | level pieces (`scoreboard`, `floodlight_tower`) | 50 | Level records |
| F3 Score bar and clock HUD | text label only in the walking sim; sandbox HUD bars | 25 | New HUD |
| F4 Match setup menu | main menu | 20 | Add screens |
| F5 League table and fixtures screens | none | 10 | New |
| F6 22 + 16 match season | `next` chain | 30 | Chain with state |
| F7 TV picture fit | 276 x 191 | 25 | 22 players on a pitch at that size is tiny; needs bigger sprites |
| F8 Sound | sounds like goal, whistle (`level_clear`), crowd | 55 | Add a crowd bed |
| F9 Achievements | `achievements.cpp` | 55 | New stats |
| F10 Kits and crests | tinted body parts | 60 | Tint pair |
| F11 Weather and time of day | day clock; no weather | 20 | Light only |

Counts: mechanics 24 + AI 13 + features 11 = 48 rows. At 80 or more: 2 of 48 (4%): M21 pause and the bodies row (a model score).

## 9. To build (everything under 80)

### Code
1. Football physics base: ball with roll, bounce, spin and drag, posts and goals, collision with players, pitch box: lifts M6, M8, F1.
2. Match rules engine: clock and halves, kick-off and restarts, offside, fouls and cards, throw-ins, goal kicks, corners, free kicks, penalties, shootout: M11-M16, M20, A10.
3. Team AI brain: formations, shape, pressing, passing choice, shooting, goalkeeper, set-piece roles, difficulty: A1-A9, A14-A16, M18, M19.
4. Player control: switch to nearest, pass target pick, power bars, sprint and stamina, tackles, close control: M3, M5, M7, M10, M24.
5. Camera that follows the ball and a wide-angle 2D HUD for score bar and radar: M1, F3.
6. Season, cup, table, career save, subs: M17, M22, F4-F6, A12, A18.
7. Bot that plays a match by the same brain: auto-player.

### Model / art
- Pitch with lines, goal nets, corner flags, ball model, stadium stands (reuse `grandstand_piece`, `goal_frame`), referee prop.
- Kits (tints), crests, trophies (`trophy_cup`).
- picture wanted: a mock of the 276 x 191 screen with a full pitch, 22 players and the score bar to settle scale.
- Crowd bed and goal, whistle sounds; a loop.

## 10. Not verified

- Looked up: Wikipedia FIFA 23 (30 September 2022 release, platforms, crossplay rules, HyperMotion2 6,000 animations, women's club football leagues, World Cup modes, over 30 leagues and 700 clubs and 19,000 players, over 100 stadiums, 40 reissued tracks); Wikipedia Laws of the Game (11 per side since 1897, 90 minutes default, offside change of 1990, five substitutes since 2022, area sizes); web-search summaries (power shot, free kick, corner and penalty systems; jockey and AcceleRATE; half length 6 minutes by default with sources disagreeing, 5 in Career Mode in one).
- Still from memory: camera kinds, pass and shot kinds, foul and card rules, goal and pitch size, goalkeeper behaviour, formations count, difficulty levels, team instructions, set-piece details beyond the summary, career details, Volta rules, Pro Clubs details.
- Volta (small-sided) and Ultimate Team packs were left out on purpose; this breakdown is for 11-a-side with AI.
- Scores are from WHAT_WE_HAVE only; no project code was opened.
- Flag for the owner: nothing here is a unique monster; the player bodies reuse `h_footballer` and `s_*` presets, which the owner should confirm are acceptable (never streamer presets).
