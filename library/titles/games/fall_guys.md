# Breakdown: Fall Guys (2020 release, the current free-to-play game; the other contestants are AI)

Facts looked up on Wikipedia (Fall Guys page, two reads) and by web search summaries of game guides (round types, show structure, controls). The Fandom wiki and `fallguysultimateknockout.wiki.gg` refused automated reads, so most per-round numbers are marked (memory). Our project facts come from `library/titles/WHAT_WE_HAVE.md`.

## 1. Core idea

A big party game: a lobby of silly wobbly characters runs through a show of short random obstacle rounds; each round cuts the crowd until a final leaves one winner. The fun is chaos with a little skill: bumping, grabbing, diving, being shoved by spinning bars and falling off things, then bouncing straight back up and trying again. Rounds are under about three minutes. What cannot be removed: many players in one soft physics space, one jump, one dive and one grab, round kinds that mix racing, survival, team and hunt goals, elimination by qualification, a final with one winner, and bright cheerful presentation.

## 2. Mechanics

| # | Mechanic | How it works |
|---|---|---|
| 1 | Third-person follow camera | A camera behind and above the character that you turn with the mouse or right stick; no lock. |
| 2 | Run | Move in camera direction at a steady speed; the character wobbles; speed not looked up (memory: about 6 m/s). |
| 3 | Jump | A single jump with a floaty arc; no double jump; jump height not looked up (memory: about 1.5 m). |
| 4 | Dive | One press gives a short forward burst on the floor; it knocks over others, dodges projectiles and combines with a jump for extra air; the character lies on the floor for a moment after (recovery not found, memory 0.8 s). |
| 5 | Grab | Hold to reach out arms and hold another player or a prop; a held player slows; grabbing is used to stop momentum, to carry an egg-like item or to hold a ledge; the grab drains over time (duration not found, memory 3 s) and has a short wait before another grab. |
| 6 | Ragdoll and getting up | A hard bump, a fall or a hit makes the character flop limp and get up after a second or two (memory). |
| 7 | Bumping between players | Characters collide, push each other and can be knocked off platforms; heavy bumps send you flying. |
| 8 | Moving platforms and conveyors | Many surfaces carry you: belts, see-saws, rotating discs; you must correct. |
| 9 | Respawn and checkpoints | In races, falling off sends you back to the last checkpoint or the start; in some rounds you drop out instead (memory). |
| 10 | Elimination by qualification | A round ends when enough players qualify or time ends; the others are out; the quota varies by round and player count; exact counts not found (memory: about half survive each early round). |
| 11 | Show structure | A show of several rounds (about five, memory from guides) starting with the lobby (up to 32 in the current game, 60 at launch, 100 early in development, 40 in a season). |
| 12 | Round kinds | Seven kinds: course (race), survival, points, team, logic, invisible-bean collection and final; some sources name them race, survival, hunt, team, logic and final. |
| 13 | Random round and variation order | Rounds are drawn at random for each show; many have random layout variations. |
| 14 | Final round | One round that picks one winner; the winner of the final wins the show; in squad modes the win counts for the team. |
| 15 | Team rounds | Players are split into colour teams; the team with the lowest score loses; scoring by carrying eggs, scoring a ball, holding tails and so on. |
| 16 | Points rounds | Collect or score points in a time limit; fewest are out. |
| 17 | Tag and tail rounds | Players wear a tail others can grab; keep a tail at the end or hold the tail at the end; tags change owner. |
| 18 | Logic round | A memory challenge: see a symbol, stand on the matching tile; the wrong ones fall away. |
| 19 | Hidden collectibles | Invisible beans or hidden markers appear in a small space and players hunt them. |
| 20 | Falling and vanishing floor | Tiles fall after you step; floors shrink; platforms drop; used as survival and final rounds. |
| 21 | Moving hazard obstacles | Spinning bars, swinging hammers, rolling balls, wind fans, giant ball cannons, doors that open at random, slime that rises. |
| 22 | Power-ups | Pick-ups give a temporary ability (a bean-ball bounce, invisibility, a party crasher, a rubber chicken) in certain rounds; the list is not read in full. |
| 23 | Modes | Solo shows, duos, trios, squads, ranked knockout, explore (skip ahead once qualified, 5 shards per level), creator levels (up to 20 players). |
| 24 | Fame Pass and seasons | A cosmetic track (70 tiers currently, 40 to 300 earlier); seasons ended in August 2023 and updates became more frequent. |
| 25 | Currencies | Kudos (earned), Show-Bucks (premium), crowns (win count, now rank), crown shards. |
| 26 | Customisation | Costumes, colours, patterns, faces, emotes, victory poses, nameplates. |
| 27 | Emotes and taunts | Short gestures at any time, shown to others. |
| 28 | Spectating | After elimination you watch the remaining players. |
| 29 | Results screens and medals | Round results with placement, show results with ranks and rewards. |
| 30 | Lobby and countdown | A waiting room before the show; a countdown before each round with a short view of the course. |
| 31 | Round time limit | Each round has a clock and ends when it runs out (about 60-150 seconds, memory). |
| 32 | Teams and squads | Friends play the same team; partial scoring for the squad. |
| 33 | Creative mode | Players build rounds from pieces; shared by code. |
| 34 | Anti-cheat | Cheaters are detected and put together (an island). |
| 35 | Sound | Cheery music, crowd sounds, the announcer, bounce and bump sounds. |

## 3. Themes and features

- A cartoon game show in a giant colourful toy arena; bean-shaped contestants; a cheerful announcer.
- Seasonal themes (space, jungle, medieval, pirates and others) changing the paint but not the rounds.
- Wobbly physics comedy; no violence, no blood.
- Short sessions, social play, cosmetics instead of power.
- Our version: single player with AI contestants, PS1 look, same round kinds.

## 4. Level layout and count

- Style: each round is one compact arena, about 60-200 m of course or one 40-100 m platform; bright primary colours, big soft shapes, banners, grandstands and finish arches; always readable from above.
- Counts: about 82 distinct rounds in one fan count (31 races, 10 survival, 12 hunt, 12 team, 3 logic, 2 invisible-bean and 12 finals; other sources count differently and older ones say 25 or 66); 7 kinds in the official classification.
- Lobby 32 at most now; 5 rounds a show (memory); qualifiers dropping each round.
- Progression: no gates; each show restarts; Fame Pass unlocks cosmetics.
- Run length: 15-20 minutes a show (memory).
- Never copied: any named round. We use only kinds and rules (section 5).

## 5. Everything with AI

All other contestants are AI. Health does not exist; "outcome" says what happens on contact. The original bean look is replaced by new models.

### Contestant AI (the other players)

Behaviour a bot needs: run toward the next goal along the course line at 85-100% of max speed (skill sets the speed); steer round obstacles using the timing the hazard shows; jump on gaps; dive when a gap is small or a rival is near the goal; grab others only in team rounds and tail rounds; fall and get up with the same ragdoll rules as the player; sometimes make a mistake (stumble, mistimed jump) on a set chance (5-15% by skill); in a team round follow its team's job; pick a random emote after qualifying.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Contestant, careful skill | Waits for hazards to clear, rarely dives, rarely grabs; qualifies steadily in the middle. | **Plump jelly pawn** (new model: round soft body, big eyes, short limbs) in muted colours. |
| A2 | Contestant, rusher skill | Runs the shortest line, dives often, loses time to hazard hits, grabs when blocked. | Same pawn in bright colours. |
| A3 | Contestant, pack follower | Stays behind the nearest rival; copies their jumps; slow to decide. | Same pawn in pastel colours. |
| A4 | Contestant, troll | Goes for the player: bumps, grabs the player's character, steals tails. | Same pawn with a spiky hat. |
| A5 | Contestant, team leader | In a team round, picks the objective (carry, score) and calls it with an emote. | Same pawn with a flag. |
| A6 | Announcer (voice) | Speaks the round name, countdown, results. | Voice lines in data. |
| A7 | Crowd (background) | Applauds. | Static bleacher crowd. |

### Hazards and round objects (every thing that moves or acts in a round)

Patterns: P1 rotating bar, P2 swinging pendulum, P3 rolling ball, P4 falling tile, P5 rising slime, P6 gate (breakable among solid), P7 random door, P8 wind fan, P9 conveyor, P10 bounce pad, P11 ball cannon, P12 hidden fake floor, P13 moving platform, P14 projectile launcher, P15 goal object (egg, ball, tail, orb), P16 power-up box.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| H1 | Spinning beams and wheels | Turn at a steady speed (0.3-0.6 rev per second, memory); hit sends you flying; some turn faster over time. | **Wheel arm** [`ships_wheel` scaled] or [`spike_ball_swing` removed spikes] on a pole. |
| H2 | Swinging hammers | Swing across the path on a fixed period (about 2-3 s, memory); hit shoves strongly. | **Pendulum mallet** [`spike_ball_swing`, soft ball]. |
| H3 | Rolling balls | Roll down a slope in waves; a hit knocks you down. | [`boulder_round`] in a bright colour. |
| H4 | Falling tiles | A tile drops shortly after you step; whole rows vanish in survival rounds. | **Drop tile** (new model: hex plate). |
| H5 | Rising slime | A rising liquid floor; touching it eliminates or resets you. | **Rising goo** (a plane, moves up at 0.3 m/s, memory). |
| H6 | Gates | A wall of gates, most solid, a few break when hit. | **Paper gates** [`wooden_gate`]. |
| H7 | Doors | A row of doors, some real, some fake; fake ones do not open. | [`door`] x 5. |
| H8 | Fans and wind | Blow you aside in a set direction. | [`wall_vent`] plus push zone. |
| H9 | Conveyors and rotating platforms | Carry you; change direction. | [`platform_floating`] moving. |
| H10 | Bounce pads | Launch you high. | [`spring_pad`]. |
| H11 | Ball cannons | Fire balls at a rhythm. | [`cannon`] shooting [`bomb` sized soft balls]. |
| H12 | Fake floor tiles | Look solid, drop when stood on (a path hides among them). | Same as H4 with a hidden map. |
| H13 | Goal objects | Eggs, balls, tails, orbs, hoops, tokens. | [`fruit_apple`], [`gem`], [`coin`]. |
| H14 | Power-up boxes | Grant a short effect. | [`item_crate`]. |
| H15 | Finish arch | Ends the round for the first qualifiers. | [`goal_arch`], [`checkered_flag`]. |

### Round kinds (at least 12; grouped by behaviour pattern)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| R1 | Gate dash race | Run a straight course through a gate wall; time and first qualifiers move on. | **Paper gate sprint**: 3 gate rows, 1 in 4 breaks. |
| R2 | Obstacle gauntlet | A long course of spinning bars and hammers. | **Pendulum run** with H1, H2. |
| R3 | Slime climb race | Race upward while goo rises. | **Goo climb** with H5. |
| R4 | Rolling ball chute | Dodge balls down a ramp. | **Boulder slope** with H3. |
| R5 | Door dash | Pick a real door among fakes. | **Door puzzle** with H7. |
| R6 | Fake tile path | Cross a field of fake tiles by memory. | **Stepping field** with H12. |
| R7 | Floating-platform climb | Hop between bouncing and moving platforms. | **Bounce hill** with H9, H10. |
| R8 | Wind and conveyor run | Walk against belts and fans. | **Belt race** with H8, H9. |
| R9 | Falling-tile survival | Stay on a floor that drops in rows until time ends. | **Tile drop** with H4, last stand. |
| R10 | Rotating bar jump survival | Jump a big bar that speeds up. | **Bar hop** with H1 growing speed. |
| R11 | Tail tag survival | Keep your tail; others steal it; keep it at the end. | **Ribbon tag**: 1 ribbon each, steal by grab. |
| R12 | Hunt for items (points) | Hit or collect items fast; fewest out. | **Fruit grab** with H13. |
| R13 | Team egg carry | Teams steal and hold eggs; lowest team out. | **Egg dash**: 3 teams. |
| R14 | Team ball scoring | Push a ball into a goal. | **Ball goal** 2 teams. |
| R15 | Team hoops | Score by throwing and jumping through rings. | **Hoop toss**. |
| R16 | Team infection | A team of infected touches others. | **Tag teams**. |
| R17 | Memory logic | Stand on the correct symbol after a show. | **Symbol match**: 4 icons, floors fall. |
| R18 | Invisible-bean hunt | Find hidden beans in a small space. | **Seed hunt**. |
| R19 | Final: shrinking hex floor | Floor of many hex tiles that vanish after you step; last stands. | **Hex fall final**. |
| R20 | Final: mountain climb | One final race up a moving obstacle hill; first to the top wins. | **Hill final**. |
| R21 | Final: tail fumble | One tail held by one player; hold it at the end. | **Ribbon final**. |

## 6. Goals and achievements

- Win a show (be the last standing after the final); lose by being eliminated. Longer goals: collect crowns, unlock cosmetics, rank.
- Achievement kinds (ours):
1. Qualify from your first round.
2. Win a race round.
3. Win a survival round.
4. Win a team round.
5. Win a show.
6. Win three shows.
7. Finish a round without falling.
8. Dive over a hazard.
9. Grab a rival at the finish.
10. Steal a tail in the last second.
11. Escape a ball chute without a hit.
12. Qualify from every round kind.
13. Hold the egg for 20 seconds.
14. Score two goals in a team round.
15. Survive 90 seconds of falling tiles.
16. Choose the correct door three times.
17. Win a final.
18. Finish with five emotes used.
19. Play ten shows.
20. Reach the top skill rank.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title and the bean character shape | "Jelly Stage"; the plump pawn (new model) |
| Every named round (about 82), their specific layouts and the hazard layouts | Our own round kinds R1-R21 above, our own layouts |
| Round names and map names | Our names above (`prompts.json` text) |
| Costumes, collaboration costumes, brand skins | None; our hats |
| The announcer and the lines | New voice lines |
| Music | New loops |
| Crown and Show-Bucks names | Stars, tokens |
| Fame Pass | Skip, or "season track" with our names |
| The creative toolkit | Skip |

Not-allowed list: no original round names, no original layouts, no original costumes or logos, no original announcer lines, no real brands and no licensed music. Generic words (race, gate, hammer, slime, tag) may stay.

## 8. Match against what we already have

Base: the **walking sim** (third-person follow camera, walk and jump, fixed levels, goal triggers, LEVEL CLEAR, auto-player A*). No combat or physics, so everything about bumping and hazards is new.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Third-person camera | `game.cpp` follow camera | 55 | Needs mouse turning and orbit; WASD is world-relative now |
| M2 Run | walking sim mover | 85 | Speed values |
| M3 Jump | mover jump | 80 | Tune the arc |
| M4 Dive | none | 5 | Burst move |
| M5 Grab | none | 0 | Grab state |
| M6 Ragdoll and getting up | none | 5 | Fall animation, knock-over state |
| M7 Player bumping | none | 0 | Capsule push |
| M8 Moving platforms and conveyors | none | 0 | Moving solids |
| M9 Respawn and checkpoint | fall out of world puts you at last floor spot | 65 | Checkpoint marks |
| M10 Elimination by qualification | goal = LEVEL CLEAR | 30 | Quota per round |
| M11 Show structure | `next` level chain | 40 | Show runner with N rounds and survivors list |
| M12 Round kinds | none | 5 | Round data |
| M13 Random order | none | 0 | Pick from pool |
| M14 Final round | none | 10 | Final flag |
| M15 Team rounds | none | 0 | Teams |
| M16 Points rounds | none | 5 | Score counter |
| M17 Tag and tail | none | 0 | Tail tag |
| M18 Logic round | none | 0 | Symbol floor |
| M19 Hidden collectibles | pickups | 45 | Hidden spawns |
| M20 Falling floor | none | 5 | Timed tile |
| M21 Moving hazards | none | 0 | Rotating, swinging solids with push |
| M22 Power-ups | pickups | 25 | Timed effects |
| M23 Modes | none | 10 | |
| M24 Fame Pass and seasons | none | 0 | Skip |
| M25 Currencies | none | 0 | Skip |
| M26 Customisation | hats and colours on actor | 55 | Menu |
| M27 Emotes | cheer clip | 45 | Emote buttons |
| M28 Spectating | none | 0 | Camera on others |
| M29 Results screens | one text label | 25 | Results panel |
| M30 Lobby | menu | 40 | |
| M31 Round time limit | none | 10 | Clock HUD |
| M32 Teams | none | 0 | |
| M33 Creative mode | level editor | 25 | |
| M34 Anti-cheat | none | 0 | Skip |
| M35 Sound | 54 ids | 70 | Add cheers |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Careful contestant | walking sim bot A* | 50 | Many bots, hazard timing |
| A2 Rusher | same | 45 | Dive |
| A3 Follower | none | 25 | |
| A4 Troll | none | 5 | Targets player |
| A5 Team leader | none | 5 | |
| A6 Announcer | messages | 30 | Voice list |
| A7 Crowd | prop `bleachers_metal` | 70 | Static |
| H1 Spinning arms | none | 5 | Rotating hazard |
| H2 Pendulum | `spike_ball_swing` model, no motion | 15 | Swing code |
| H3 Rolling balls | none | 5 | Rolling code |
| H4 Falling tiles | none | 0 | Trigger |
| H5 Rising goo | none | 0 | Moving plane |
| H6 Gates | none | 5 | |
| H7 Doors | `door` prop, `door` open code | 40 | Random open |
| H8 Wind | none | 0 | |
| H9 Conveyors | none | 0 | |
| H10 Bounce pads | `spring_pad` model | 15 | Launch code |
| H11 Cannons | `cannon` model | 20 | |
| H12 Fake floor | none | 0 | |
| H13 Goal objects | pickups | 70 | Data |
| H14 Power-up boxes | pickups | 45 | |
| H15 Finish arch | `goal` | 90 | |
| R1-R21 Round kinds | fixed levels | 20 | Each kind is data after the hazards exist |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Compact arena level | fixed level | 70 | Build in editor |
| F2 Bright toy look | PS1 renderer | 50 | Palette |
| F3 Grandstand scenery | models | 85 | Reuse `grandstand_piece`, `bleachers_metal` |
| F4 Seasonal themes | none | 10 | Skip |
| F5 Show runner | `levels.json` | 35 | |

Counts: 35 mechanics rows, 22 AI rows (A1-A7, H1-H15 and R1-R21 as one), 5 feature rows = 62. At 80 or more: mechanics 2 (M2, M3), AI 1 (H15), features 1 (F3). Total 4 of 62 = 6%.

## 9. To build (everything under 80)

Code:
1. Round and show runner: pick rounds, qualify quota, eliminate AI, final (M10-M14, M29, M31, F5).
2. Moving and falling hazards with push and ragdoll: rotating, swinging, rolling, tile drop, goo, fans, conveyors (M6-M8, M20, M21, H1-H12).
3. Contestant bots with skill levels and bumping (A1-A5, M7).
4. Dive and grab (M4, M5).
5. Team, tail and points rounds (M15-M17, R11-R16).
6. Logic and hunt rounds (M18, M19, R17, R18).
7. Camera: mouse turning orbit (M1).
8. Results, lobby and spectator screens (M28-M30).

Model / art: the plump jelly pawn with colour variants, hat set, round-specific props (paper gates, hex tiles, goo plane, soft balls). picture wanted: the pawn in three colours, front and side. picture wanted: a round arena seen from above (colour palette).

## 10. Not verified

- Looked up (site names): Wikipedia Fall Guys (two reads), game-guide pages seen only through web search summaries (PlayStation blog, Red Bull, Kotaku, GamePressure).
- Fandom and the game's wiki.gg refused automated reads; those pages were not used.
- Round counts (82 with the split) come from a search summary of a fan wiki; other sources disagree.
- Still from memory: run speed, jump height, dive recovery, grab duration, ragdoll time, round time limits, hazard periods, qualifier fractions, five rounds per show, run length, power-up list, show-bucks details.
- The Wikipedia round categories (seven) differ from guide categories (race, survival, hunt, team, logic, final); both are given.
- Read in our project: only `WHAT_WE_HAVE.md`.
- Owner flag: the bean shape is the game's trademark look; we keep the physics and replace it with a plump pawn.
