# Breakdown: Golf With Your Friends (2016 early access, 2020 full release, mini-golf with up to 12 players; every other golfer is AI)

Facts from Wikipedia (article text: up to 12 players, 13 levels of 18 holes, release dates), Team17 news pages and web-search summaries (speed golf mode, honey / freeze / cube power-ups, rule options). Our side from `library/titles/WHAT_WE_HAVE.md`.
Edition: the base game as sold after the 2020 release plus the 2024 speed golf mode; paid add-on courses and the 2027 sequel are NOT in this breakdown. Item not confirmed for the base game is marked (memory).

## 1. Core idea

A group of friends plays mini golf on silly, trap-filled courses, and everyone putts at the same time. One ball per player, a power and aim stroke, a hole in the fewest strokes, short rounds, chaos from ball collisions, hazards and power-ups. It stops being this game without: simultaneous play of up to 12 balls on one course, a drag-and-release putt, ball-on-ball bumping, and courses full of moving traps. In our version the human is one golfer and **every other golfer is AI** that must putt believably, jostle, use power-ups and sometimes blunder.

## 2. Mechanics

**Camera and view**
- **Orbit camera behind the ball**: third person, you turn the view round your ball with the mouse and look along the line of the putt; zoom to see ahead (memory).
- **Course fly-over**: a free look at the hole before play (memory).
- **Scoreboard overlay**: a table of players, strokes per hole and totals, shown on a key press and between holes.

**Movement (the ball)**
- **Putt**: hold a button and drag back to set power, release to hit; power sets ball speed; a power bar shows the strength (memory for the bar form).
- **Aim line**: a line out from the ball shows the first direction; it does not show bounces (memory).
- **Rolling physics**: the ball rolls, slows with friction, bounces off walls with energy loss, rolls down slopes, rises on ramps, can airborne briefly.
- **Stopping rule**: the ball counts as at rest when its speed falls below a small number; the next putt may then be taken (memory).
- **Simultaneous putting**: everyone putts whenever ready; there is no turn order (Wikipedia: up to 12 players; search summary: everyone putting at once).
- **Ball collision**: balls bump each other and knock rivals off line; an option can switch it off (summary mentions ball collision as a rule option).
- **Handbrake** (speed mode only): slow your ball while it rolls (summary).

**Combat / interference**
- **Ball knock**: a fast ball strikes a resting ball and sends it away; the main way to interfere.
- **Power-up traps** (summary): trap a rival's ball in honey (sticks it), freeze it, or turn it into a cube (it cannot roll normally).
- **Gravity and ball-shape twists** (summary): warped gravity and misshapen balls are rule options.

**Course rules**
- **Par and stroke limit**: each hole has a par; a maximum number of shots before the hole is forced to end is a rule option (summary).
- **Time limit**: a rule option; a hole ends when the clock runs out (summary).
- **Out of bounds / reset**: a ball that falls off the course or into water returns to its last rest spot with one penalty stroke (memory).
- **Holing out**: the ball drops in the cup if slow enough; a fast ball may bounce out (memory).
- **Hole order**: 18 holes per course, played in sequence; the group moves on once all are done or timed out (memory).
- **Scoring**: lowest total strokes wins the course; the group's overall result is summed (memory).

**Hazards and moving parts**
- **Water**: a ball that enters is out of bounds (memory).
- **Spinners, windmills, pistons, moving platforms, swinging hammers, conveyor belts, launchers, teleporters, bumpers, ramps, jump pads, ice patches, sand traps, glue patches** (memory): each acts on the ball by pushing it, blocking, carrying it, speeding it or slowing it. The base game has many such theme pieces; the exact list is from memory.
- **Speed boost gates** (summary of speed golf): a gate that accelerates a ball through it.
- **Moving obstacles run on timers** so a player must wait for a gap.

**Modes** (summary and Wikipedia)
- **Classic mini golf**: strokes counted, lowest wins.
- **Hoops**: a par-style variant (summary lists "hoops (pars)").
- **Hockey**: the ball is hit into a goal; strokes unlimited by par (summary).
- **Dunk**: a basketball-like hole (summary lists Dunk).
- **Teams**: players grouped into teams; a team score (summary).
- **Speed golf**: everyone starts together and races; points per hole by finishing order or time; par and strokes ignored; a rule option adds time penalties per stroke (summary).
- **Custom rules**: choose your own mix of options.
- **Single player**: a solo run through courses (Wikipedia).

**Customisation and tools**
- **Ball skins and trails**: cosmetic only (Wikipedia: ball customizations).
- **Level editor**: build and share courses (Wikipedia).
- **Course packs**: extra courses sold as add-ons (summary).

**Saving and UI**
- **Lobby**: up to 12, with host settings; a course vote screen (memory).
- **Progress**: unlocked cosmetics and stats are kept; no mid-round save (memory).

## 3. Themes and features

- **Tone**: bright, silly, friendly; arguments over bumped balls; light chaos.
- **Course themes** (summary: museum, space station, haunted house among them): each course a themed playground with its own traps and music.
- **Cross-over maps** with other games (Wikipedia names two). We do not copy those.
- **Mode**: couch-free online party play for up to 12; also local and solo.
- **Round length**: one 18-hole course takes about 20-30 minutes (memory).

## 4. Level layout and count

Style, not any one course:
- A **course** is 18 short holes, each a self-contained mini arena (a tee area, a path of 10-60 m with turns, ramps and hazards, a cup). Holes are numbered, played in order, and linked by a sign.
- Count: Wikipedia says 13 levels of 18 holes, 234 holes; a summary says 11 large courses at one point and mentions paid extras. Base counts conflict; we plan **6 courses of 9 holes (54 holes)** at first.
- Each hole has a par of 2-5, with one or two signature pieces (a spinner, a pit, a ramp loop).
- Holes ramp up: the first three holes on a course are easy (par 2-3, one hazard); the last two are the hardest.
- A course has one theme: its pieces, colour and sound match.
- Hole footprint: fits a small arena so 12 balls can share it; wide enough to avoid constant blocking.
- Run length: a full course in 20-30 minutes (memory); a session is several courses.
- Progression: none inside a course; a course is picked from a list; no gates.
- Our themes: a toy workshop, a space dock, a mossy ruin, an ice cave, a funfair, a sunken ship; none copies a named original course.

## 5. Everything with AI

In the original every other golfer is human. In ours every other golfer is an AI bot, 1-11 at a time. Every bot has a body (a replacement creature), a name from our own list, a skill level, and a stroke plan for the current hole.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| G1 | Competent putter (most players) | Finds the cup's route by checking the hole's path (a precomputed polyline and bounce list per hole), picks an aim and power, hits when ready; error in aim of +-2 degrees and power of +-5% at "normal" (tuning numbers). Takes about 2-5 s to line up. | **Putt-folk**: small rounded creatures as golfers: [`slime`], [`spore_puff`], [`mushroom_walker`], [`snow_slider`], [`rat`], [`goblin`], [`imp`], [`fire_sprite`]. They stand beside their ball, not carry a club (a tool prop in the hand). |
| G2 | Beginner (wild putter) | Wide aim error (+-10 degrees), power error (+-20%), often overshoots, forgets to avoid hazards, takes long to line up. | Same bodies. |
| G3 | Expert (precise) | Aim error under 0.5 degree, plans banks off walls and timed gaps, waits for a moving trap to open, tries a hole-in-one on short holes. | Same bodies. |
| G4 | Trickster (messes with others) | Aims at a rival's ball when it is near the cup or a hazard edge, uses honey / freeze / cube on the leader, chooses the rival with the best score. | Same bodies. |
| G5 | Speed racer (speed mode) | Hits at full tilt without lining up, uses the handbrake near the cup, chains boost gates; accepts time penalties. | Same bodies. |
| G6 | Stuck / unlucky | Gets knocked off line or into a corner, retries; after several strokes in a row it may give up to the stroke limit. | Rule inside the bot. |
| G7 | Team partner (teams mode) | Plays its own ball but chooses a route that clears the way for a teammate and avoids bumping teammates; bumps rivals instead. | Same bodies. |
| G8 | Taunter / chatter | Plays short emote lines (a cheer after a hole-in-one, a groan after water); never blocks the putt. | Short text lines; the streamer reacts. |
| G9 | Moving hazard (spinner, pendulum, piston) | Rotates or slides on a fixed timer; a ball that touches it is pushed hard; speeds are 30-120 degrees a second (memory). | Prop parts: [`windmill`] blades, [`spike_ball_swing`], [`mine_cart_rail`]; the motion is new. |
| G10 | Bumper / launcher | Hits the ball away with a fixed boost on touch (memory). | [`spring_pad`], [`boost_pad`]. |
| G11 | Teleporter | Sends a ball to a linked pad (memory). | [`checkpoint_flag`] glowing ring pair. |
| G12 | Fan / wind (if present) | Pushes the ball along a direction (memory). | New model: a squat fan housing. |
| G13 | Conveyor | Carries the ball along a belt at a set speed (memory). | New model: a flat belt strip. |
| G14 | Water / pit (fail zone) | A ball that enters is reset with a penalty. | [`lily_pad`] pool, `water_ripple` texture. |
| G15 | Course announcer / UI voice | Not AI. | Skipped. |

## 6. Goals and achievements

**Goals**: finish each hole in as few strokes as possible; win the course by the lowest total (or by points in speed golf); hit hole-ins-one. Lose: finish behind others, or fail to hole out inside the stroke limit.

**Achievement kinds (our words)**:
1. Hole in one.
2. Win a course.
3. Win three courses in a row.
4. Finish a hole under par.
5. Finish a course without a penalty stroke.
6. Knock a rival's ball into a hazard.
7. Win a hole with a bank shot.
8. Win a speed hole.
9. Use every power-up once.
10. Finish a hole in the stroke limit.
11. Come from last place to win a course.
12. Finish a hole before anyone else has putted.
13. Win a teams match.
14. Play 100 holes.
15. Win on every theme.
16. Win using only the slowest balls.
17. Build and finish your own course.
18. Win a hole with the clock under 5 seconds.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title "Golf With Your Friends", logo, all menu text | Our title (record data), e.g. "Putt Pals" |
| Every named course, hole layout and hole signature trap | Six new themed courses built from the style rules in section 4 |
| The cross-over maps (a prison escape game, a worms game) | Dropped; never reproduced |
| The ball skins, hats and trail list | Our own cosmetic data |
| The golfer characters and any mascot | Putt-folk bodies from section 5 |
| Named power-ups and mode names (honey, cube, hoops, dunk, hockey as exact names) | Our own names (sticky, freeze, cube may stay as plain words) |
| Music and sound effects | Our own from `assets/sounds` |
| Developer and publisher marks | Not shown |

**Not-allowed list for the building agent**: no original course or hole layout, no named cross-over map, no original ball skin, no original music, no original title wording.

## 8. Match against what we already have

**Base it would run on**: neither base fits well. The Walking sim has the smooth ground world and a third-person follow camera, but **no rigid bodies, no rolling, no bouncing and no throwing** (WHAT_WE_HAVE section 1). Block sandbox is first person with block physics only. A ball sports game therefore needs a new physics core; everything physical scores 0-15.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Orbit camera behind the ball | third person fixed follow camera (`cam.offset`) | 25 | No orbit, no mouse turning in third person |
| M2 Fly-over of the hole | none | 0 | New camera path |
| M3 Scoreboard overlay | text HUD label only | 10 | New table on the 2D layer |
| M4 Drag-and-release putt | none | 0 | New: hold to set power, a power bar, direction from the camera |
| M5 Aim line | none | 0 | New: a drawn line (2D drawing exists, no world lines) |
| M6 Rolling ball physics | none (no rigid bodies) | 5 | New: a ball integrator with friction and spin |
| M7 Wall bounces | none | 0 | New: reflect with restitution |
| M8 Slope and ramp response | walking sim slopes only affect a capsule | 10 | New: gravity on a ball over a height sheet or mesh |
| M9 Ball at rest rule | none | 0 | New: a speed threshold |
| M10 Simultaneous putting | none | 0 | New: independent ball states |
| M11 Ball-ball collision | none | 0 | New: two-sphere impulse |
| M12 Handbrake (speed mode) | none | 0 | New |
| M13 Honey / freeze / cube effects | none (no status effects) | 0 | New: ball state modifiers |
| M14 Gravity and shape twists | none | 0 | New |
| M15 Par and stroke limit | none | 0 | New: counters per hole |
| M16 Time limit per hole | none | 5 | New countdown |
| M17 Out of bounds reset | walking sim fall-out respawn (8 m under, last floor spot) | 40 | Idea exists; per-ball rest spot and a penalty are new |
| M18 Cup and holing out | `goal_frame`, `goal_arch`, reaching a goal = LEVEL CLEAR | 20 | Goal trigger exists for a body; a ball drop and speed check are new |
| M19 Hole sequence and course flow | level chain `next` (no record uses it) | 40 | Chain exists; per-hole scores are new |
| M20 Scoring and winner | none | 5 | New |
| M21 Water and pit hazard | walking sim lacks hazards; sandbox lava `harms` | 25 | A ball reset zone is new |
| M22 Moving hazards (spinner, piston) | none (fixed level has no moving platforms) | 0 | New: scripted motion parts |
| M23 Bumpers and launchers | `spring_pad`, `boost_pad` models (no behaviour) | 20 | Models exist; the behaviour is new |
| M24 Teleporters | none | 0 | New |
| M25 Fans, wind, conveyors | none | 0 | New |
| M26 Speed boost gates | `boost_pad` model | 20 | Behaviour new |
| M27 Classic mode rules | none | 5 | New rules page |
| M28 Hockey / dunk / hoops modes | none | 0 | New goals and scoring |
| M29 Teams | none | 0 | New |
| M30 Speed golf mode | none | 0 | New |
| M31 Custom rules and lobby | pause menu options | 10 | New settings page |
| M32 Cosmetics (ball skins) | colour modifiers on models | 40 | Ball colours as data |
| M33 Level editor | `core/level_edit.*` level mode | 40 | Adds models only; no tracks, spawn or hole tools |
| M34 Single player | walking sim round | 15 | Needs the putt core |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| G1 Competent putter bot | walking-sim bot (A* path) | 10 | Needs hole route data and a bounce solver; the planner is new |
| G2 Beginner bot | none | 5 | Same planner, large errors, tuning data |
| G3 Expert bot | none | 5 | Same planner, tiny errors |
| G4 Trickster bot | none | 0 | New target picking |
| G5 Speed racer bot | none | 0 | New |
| G6 Stuck / give-up logic | walking-sim stuck fixes | 25 | Idea exists; new rule |
| G7 Team partner bot | none | 0 | New |
| G8 Chatter lines | streamer reacts to events | 30 | Event hook exists; lines new |
| G9 Moving hazard | none | 0 | New |
| G10 Bumper / launcher | `spring_pad` model | 20 | Behaviour new |
| G11 Teleporter | `checkpoint_flag` model | 15 | Behaviour new |
| G12 Fan | none | 0 | New model and push |
| G13 Conveyor | none | 0 | New model and carry |
| G14 Water / pit | `water_ripple` texture, `lily_pad` | 20 | Model and look; the reset is new |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 18-hole courses, hole path pieces | fixed level with pieces (`stairs_block`, `skate_ramp`, `goal_arch`, `bridge_segment`, `tunnel_wall`) | 50 | Pieces exist; curved rails and cups new |
| F2 Six themes | `scifi_corridor_wall`, `igloo`, `mausoleum`, `fountain`, `shop_front` | 60 | Models for most themes |
| F3 Up to 12 players as bots | colour modifiers on creatures | 15 | Crowd logic new |
| F4 Ball and course sounds | 54 sound ids incl. `hit`, `goal`, `coin` | 60 | Reuse; add a roll loop and a cup drop |
| F5 Scoreboard and results screens | none | 10 | New |
| F6 Golfer body variety | finished creature models | 85 | Use section 5 list |
| F7 Achievements | `achievements.cpp` data list | 60 | New counters (strokes, holes in one) |
| F8 Saving of stats | `levels.json` only | 20 | New stats store |
| F9 Cup and tee props | `goal_frame`, `flag`-like `checkered_flag`, `traffic_cone` | 75 | Models exist |
| F10 Toy-like colourful look | PS1 tinted textures | 60 | Fine for the look |

**Counts**: mechanics 34 rows, AI 14 rows, features 10 rows = 58 rows. At 80 or more: F6 = **1 of 58 (about 2%)**.

## 9. To build (everything under 80)

**Code** (ordered by how much of the game each unblocks)
1. **Ball physics core**: roll, friction, bounce, slopes, rest rule, cup drop, ball-ball impulse (lifts M6-M11, M18, M21, G10).
2. **Putt input and camera**: orbit camera, hold-drag power, aim line (M1, M4, M5).
3. **Round engine**: per-hole counters, par, stroke and time limits, scoring, reset rules, course flow (M15-M17, M19, M20, M27).
4. **Moving hazard parts**: spinners, pistons, conveyors, fans, teleporters, bumpers (M22-M26, G9-G13).
5. **Putting bot**: route per hole, aim error, bounce solver, power picking (G1-G7).
6. **Status effects and extra modes**: honey, freeze, cube, speed, teams, hockey, dunk (M13, M14, M28-M30).
7. **Scoreboard and lobby UI** (M3, M31, F5).
8. **Course tools in the editor** (M33).

**Model / art**
- Fan, conveyor strip, spinner arm, piston block, teleport pad pair, honey blob (new models).
- Golfer club prop for the hand.
- Six course theme kits from existing pieces.
- picture wanted: a top-down view of one hole with a spinner and a ramp, to check readability at 276 x 191.
- picture wanted: the scoreboard with eight players.

## 10. Not verified

- **Looked up**: Wikipedia (up to 12 players, 13 levels of 18 holes = 234 holes, modes single and multi, level editor, ball customizations, release dates, two cross-over maps); Team17 news pages and search summaries (speed golf mode, handbrake, boost gates, honey / freeze / cube, gravity and ball-shape options, ball collision option, stroke and time limits, classic / hoops / hockey / dunk / teams, add-on courses). Course counts conflict between sources (11 vs 13).
- **Still from memory**: the putt power bar form, camera zoom, out-of-bounds penalty, cup bounce-out, hole order, scoring sums, the hazard list (spinners, pistons, conveyors, fans, teleporters, sand, ice, glue), round length, lobby and progress details, numbers for aim error and timers (those are our own tuning).
- **Our project**: read only `WHAT_WE_HAVE.md`; no code opened. Scores trust its limits column.
- **Flag for owner**: the whole game rests on a rolling-ball physics core that the project does not have in either base.
- Page note: no instruction text aimed at me was seen.
