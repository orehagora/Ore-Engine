# Breakdown: NBA Street (2001, single-player City Circuit plus versus and exhibition play)

Facts came from Wikipedia (release, rules, modes, teams, reception) and web-search summaries of fan and cheat pages; most review and wiki sites refuse automated reads, so many numbers are from memory and marked "(memory)". First game only (PS2 June 2001, GameCube 2002), not Vol. 2 or later: two-meter gamebreaker levels, Gamebreaker 2, "trick" chains with Street Legend teams beyond the first, and create-a-court are later features and are left out.

## 1. Core idea

Three-against-three half-court street basketball with no fouls, no clock, no out of bounds: first to 21, win by 2 (looked up). A basket is worth 1, or 2 from behind the arc (looked up). The twist is tricks: every fancy dribble, fake, flip-off-the-backboard dunk, steal and block earns trick points that fill a meter, and a full meter lets you fire a gamebreaker shot that adds to your score and takes points off the opponent's (looked up). Take away the trick meter and the gamebreaker, or the fast loose rules, and it is just a basketball game. Everything is arcade: exaggerated jumps, quick resets, and an AI tuned to keep matches close.

## 2. Mechanics

| # | Mechanic | How it works |
|---|---|---|
| M1 | Side-on court camera | A broadcast-style camera shows one half court from the side and a little above, following the ball (memory); no player control of it. |
| M2 | Three-a-side half court | 3 players per team on one half court; the other two are AI when one human plays; each team has 5 playable players (looked up). |
| M3 | Player movement | Run with a stick; a turbo button speeds you and drains a turbo bar (memory); direction changes are quick. |
| M4 | Turbo meter | A bar that drains while sprinting and refills when not (memory). |
| M5 | Dribble | The ball sticks to the handler; the handler can protect it with the body. |
| M6 | Pass | One button; the pass goes to a chosen teammate; lob and bounce variants (memory). |
| M7 | Shoot | One button: a jump shot when held and released, a layup when close; shot success depends on distance and defence (memory). |
| M8 | Shot clock | None; no time limit at all (looked up). |
| M9 | Scoring | 1 point inside the arc, 2 points outside (looked up). |
| M10 | Win rule | First to 21 and by at least 2 (looked up). |
| M11 | Dunk | Hold direction near the hoop; a dunk is an exaggerated jump; tricks are performed in the air (memory). |
| M12 | Trick moves | Dribble moves, fakes, pass tricks, leaping flips and dunk variants performed with button combinations; each adds trick points (looked up that moves earn them). |
| M13 | Trick points and combo bonus | Points come from dribbling, faking defenders, blocking, diving for loose balls and dunking (looked up); chains of different tricks score more (memory). |
| M14 | Trick meter | A bar for each team that fills from trick points; full means a gamebreaker is available (looked up). |
| M15 | Gamebreaker | With the meter full, a button combo (circle plus two turbo buttons, looked up) fires a special shot or dunk that cannot be blocked (memory), adds points, and subtracts points from the other team (looked up). |
| M16 | Steal | A button reaches for the ball; a steal also earns trick points (memory). |
| M17 | Block | Jumping at a shooter; blocks earn trick points (looked up). |
| M18 | Rebound | The ball off the rim goes to whoever jumps best; no box-out rule (memory). |
| M19 | Loose-ball dive | A dive for the ball that earns trick points (looked up). |
| M20 | Alley-oop | Pass to a jumping teammate for a dunk (memory). |
| M21 | Backboard bounce | Throw the ball off the board to yourself, then dunk (memory). |
| M22 | Player ratings | Each player has ratings, such as shooting, dunk, handling, block, steal (memory); tuned to the real roster, which our version replaces. |
| M23 | Create-a-player | Make your own player in City Circuit and spend earned points on ratings (looked up that the mode has creation; points system from memory). |
| M24 | Recruiting | During the circuit the player wins players over to his team (looked up: "recruit teammates"). |
| M25 | City Circuit | A single-player tour of places; win games to open the next court; at the end a legend (looked up). |
| M26 | Street Legends | Fictional boss players, each strong at one skill, tied to a region (looked up); beating them unlocks courts and players (search summary). |
| M27 | Court selection | Many courts (about 12, from a listing, unverified) with different surfaces and backdrops; unlocked in the circuit. |
| M28 | Exhibition and versus | Pick teams and a court and play a single game against AI or another player. |
| M29 | Team select | 29 teams with 5 players each (looked up); pick three. |
| M30 | Unlockables | Hidden players and looks unlocked through play or codes (search summary). |
| M31 | Difficulty setting | Easy to hard; AI shooting accuracy, tricks and gamebreaker use change (memory). |
| M32 | Crowd and announcer | A commentator says lines for tricks and baskets; hip-hop soundtrack (memory). |
| M33 | Pause and settings | Pause with a menu for substitutions and moves list (memory). |
| M34 | Stats and records | Game stats saved to a profile; saves progress between sessions (memory). |

## 3. Themes and features

- Setting: outdoor and indoor playgrounds in US cities, wire fences, rooftops, harbour courts.
- Tone: loud hip-hop streetball, comic-book exaggeration, flashy dunks.
- Modes: City Circuit, exhibition, versus, create-a-player.
- Our version: four-person-court neighbourhood ball in a made-up harbour city; mascots and fictional players.

## 4. Level layout and count

- Layout style: every court is the same half-court: one hoop, a three-point line, a free-throw spot, a surface and a backdrop (walls, fences, rooftop edges); rules do not change by court (memory).
- Count: about 12 courts (listing, unverified), mostly unlocked by circuit wins; 29 NBA-based teams (looked up).
- Progression: City Circuit goes through regions; each region has several games, then a Street Legend; the last legend ends the circuit (looked up; Stretch is the last one in the GameCube version).
- A game ends at 21 by 2; length depends on play, about 5-8 minutes (memory).

## 5. Everything with AI

All other players are AI; one human plays at a time, other human only in versus.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | AI teammate: ball handler | When it holds the ball, dribbles toward the hoop, tries tricks if the meter is low, passes when a defender is within 2 m (memory), shoots from open spots. | **Teammate guard**: a fast small human actor. [`h_boarder`] |
| A2 | AI teammate: big man | Stays near the hoop, asks for the ball, rebounds, dunks. | **Teammate big**. [`h_builder`] |
| A3 | AI teammate: wing | Spots up outside the arc, shoots when passed to, cuts when you drive. | **Teammate wing**. [`h_footballer`] |
| A4 | Opponent: on-ball defender | Follows the handler at a set gap, reaches for steals on a timer, can be faked out. | **Opponent guard** [`h_driver` kit, red]. |
| A5 | Opponent: help defender | Leaves his man to cover a drive, leaving a pass open. | **Opponent wing** [`s_skater`]. |
| A6 | Opponent: shot blocker | Jumps at jump shots near the hoop at a probability that scales with difficulty. | **Opponent big** [`s_strong`]. |
| A7 | Ball-hawk steals | Chooses steal attempts when the handler pauses or turns his back. | Same, reused. |
| A8 | Rebounder | Moves to the ball on a miss, jumps if close. | Same, reused. |
| A9 | Trick attempter | When the meter is below full and no defender is near, the AI chains tricks (memory). | Same rule. |
| A10 | Gamebreaker user | When the meter is full the AI uses the gamebreaker right away or on a good shot (memory). | Same rule. |
| A11 | Difficulty rubber-band | AI shoots better when behind, turns over the ball more when ahead (memory, a common arcade trick). | Same. |
| A12 | Street Legend (boss team) | A hand-made trio led by a legend with one extreme skill (a shooter, a dunker, a handler, a blocker, memory); has gamebreaker use that is more frequent than normal. | **Neighbourhood legends**: four fictional hand-built characters, one skill each; actors by skill (`s_gent`, `s_rocker`, `s_gremlin`, `s_hero`). |
| A13 | Recruitable NBA stars | Appear as free agents; after you win once they join your team; they play like a normal teammate with the roster's ratings. | **Free agents**: our own invented players. |
| A14 | Announcer and crowd | No AI; stock lines by event. | Text popups only. |

## 6. Goals and achievements

- Win: finish City Circuit by beating every legend. Lose a game: opponent first to 21 by 2; the circuit lets you retry.
- Side goals: unlock all courts and players, build a top-rated created player, win with no points allowed.

Achievement kinds (ours): first win; first gamebreaker; first block; first steal; first alley-oop; trick chain of 5; trick chain of 10; win by 10 or more; win a game without conceding a point; win with no gamebreakers used; beat a legend; beat all legends; unlock a new court; recruit your first free agent; recruit them all; score 5 outside shots in a game; dunk 10 times in a game; win on the hardest difficulty; win a game when 10 points down; reach top created-player ratings.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title and brand, "NBA", team names, logos, kits | "Courtside Harbour Ball"; our fictional teams |
| Every real player and team (the 29 teams, 145 players, and the one retired star) | Invented players and teams, own names, own looks |
| The Street Legends (Stretch and the others) | Our four legends (A12) |
| Cover athlete | none |
| Real cities and venue names | A made-up harbour city and its districts |
| Commentary lines, music | Our own text lines, own music loops |
| Court look and branding | Our own courts: fences, boats, rooftops |

Not-allowed list: real player names and likenesses, team names and logos, league branding, the real arenas, the Street Legend characters and names, the announcer's lines, licensed hip-hop music, mocap routines copied move for move (we use our own tricks).

## 8. Match against what we already have

Base: block sandbox is the closer, but it is first person, has no ball, no hoop and only hostile or passive creatures. The walking sim gives a third-person body and a fixed level. No ball physics exist at all; both bases forbid scoring games.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 side camera | third-person follow camera, fixed offset | 45 | Change offset to a side view following the ball. |
| M2 three-a-side | none (one body) | 5 | New: three actors per team. |
| M3 movement | walk 4 m/s, jump 1 m | 55 | Tune speed and add sprint. |
| M4 turbo meter | hunger bar and hearts | 30 | Re-skin a bar; HUD bars exist only in the sandbox. |
| M5 dribble | none | 0 | New: ball stuck to a hand. |
| M6 pass | none (no thrown objects) | 0 | New. |
| M7 shoot | bow arc, gravity 12 | 15 | Ball flight with a hoop check is new. |
| M8 shot clock | none | 100 | Nothing to do (no clock). |
| M9 scoring | stat counters | 35 | Score counter; display is a text label. |
| M10 win rule | goal reach, LEVEL CLEAR | 40 | Score check ends the match. |
| M11 dunk | jump 1 m | 15 | New: a scripted jump to the rim. |
| M12 trick moves | none; no combat clips | 0 | New: tricks as clips and a combo reader. |
| M13 trick points | achievement counters | 20 | New counters on trick events. |
| M14 trick meter | xp bar | 35 | Re-skin. |
| M15 gamebreaker | `area` attack | 15 | New scripted shot. |
| M16 steal | melee hit 0.45 s, 3.5 m | 30 | Contact check on the ball. |
| M17 block | none | 0 | New. |
| M18 rebound | none | 0 | New ball ownership. |
| M19 loose-ball dive | none | 0 | New. |
| M20 alley-oop | none | 0 | New. |
| M21 backboard bounce | none | 0 | New. |
| M22 ratings | `creatures.json` traits | 40 | Per-player data table. |
| M23 create-a-player | streamer kit parts and presets | 45 | Looks exist; rating spending does not. |
| M24 recruiting | taming (feed, follow) | 25 | Reuse the follow/join idea. |
| M25 City Circuit | `next` level chain | 35 | Chain exists, unused; win-gated unlocking is new. |
| M26 Street Legends | boss data attacks | 20 | New boss-team play. |
| M27 court selection | none | 15 | Use level records. |
| M28 exhibition | menu with NEW GAME only | 25 | Add pickers. |
| M29 team select | character select none | 10 | New menu. |
| M30 unlockables | achievements stored per prompt | 40 | Data for what is unlocked. |
| M31 difficulty | none | 15 | Settings. |
| M32 announcer | HUD short messages | 35 | Text lines. |
| M33 pause | pause menu | 70 | Add the moves list. |
| M34 stats and saving | achievements and sandbox save | 40 | Save the circuit progress. |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 handler AI | pet and hostile chase | 15 | New ball logic. |
| A2 big man | none | 5 | New. |
| A3 wing | ranged hold-distance behaviour | 15 | New spot-up. |
| A4 on-ball defender | hostile chase at 1.1 m | 25 | A mirror-follow gap rule. |
| A5 help defender | none | 5 | New. |
| A6 shot blocker | none | 0 | New. |
| A7 ball hawk | none | 5 | New. |
| A8 rebounder | none | 0 | New. |
| A9 trick attempter | none | 0 | New. |
| A10 gamebreaker user | none | 0 | New. |
| A11 rubber-band | none | 0 | New. |
| A12 legend team | boss slam and volley | 10 | New. |
| A13 free agents | villager and tamed pet | 30 | Follow rule exists. |
| A14 commentary | HUD messages | 35 | Text lines. |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| Half-court level | fixed level items and start | 40 | A box court with a hoop model. |
| Hoop and backboard | none (no hoop model; `goal_frame` exists) | 35 | `goal_frame` as a hoop, no net physics. |
| Court backdrops | level pieces (fence, bench, shop front) | 80 | Re-use pieces. |
| Circuit of regions | level chain | 35 | See M25. |
| Soundtrack | two loops | 20 | New loops. |

Counts: mechanics 34, AI 14, features 5 = 53 rows. At 80 or more: 2 of 53 (4%).

## 9. To build (everything under 80)

Code
1. Ball: a free object with gravity, bounce, a carried state, pass and a shot arc to a hoop trigger (lifts M5-M7, M11, M18, M20, M21).
2. Three-a-side team AI with roles, on-ball defence and rebounding (A1-A11).
3. Trick system: combo reader, trick clips, trick points, trick meter, gamebreaker (M12-M15).
4. Match rules: score 1/2, win at 21 by 2, restart after baskets and turnovers (M9, M10).
5. Side camera following the ball (M1).
6. Circuit: chain, unlock by win, legends, recruiting, created player (M23-M26, M30).

Model / art
- Hoop with backboard (retint of `goal_frame`), ball, court props from level pieces.
- Four legend characters and free agents (re-dressed actors).
- picture wanted: a court layout photo-style reference of our harbour court.
- picture wanted: the trick meter and gamebreaker HUD.

## 10. Not verified

- Looked up: Wikipedia (rules 1/2 points, win by 2 at 21, 29 teams with 5 players, legends, City Circuit, mocap, scores); web-search summaries of a cheat site and Giant Bomb snippets (12 courts claim, the gamebreaker button combo, unlockables).
- From memory: the camera, turbo meter, shot rules, pass types, alley-oop, backboard bounce, ratings, difficulty, rubber-band behaviour, game length, the number of legends and their exact order, the pause and stats screens, the AI details in section 5 (all marked).
- Our project: scores from `library/titles/WHAT_WE_HAVE.md`; no code opened.
- For the owner: real players and teams and the legend names are on the section 7 list and need hand-made replacements.
