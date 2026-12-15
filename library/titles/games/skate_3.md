# Breakdown: Skate 3 (2010, single player career and team play; every other skater is AI)

Facts looked up on Wikipedia (Skate 3 and Skate series articles) and in web search result summaries (Giant Bomb, StrategyWiki, GameFAQs, achievement guide snippets) in November 2026. Giant Bomb, StrategyWiki and GameFAQs pages were not opened; only their search summaries were used. Many numbers are "(memory)". Our project facts come from `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

An open-world skateboarding game: you roll freely round one big city of streets, plazas, parks and lots, and do tricks with your thumbs on the two sticks (the "flick-it" idea: stick movements stand for foot movements). You take on challenges at spots across the city (score, best trick, race, film and photo, injury scoring) to build a team and "sell a million boards" (Wikipedia). What cannot be removed: board physics with momentum and balance, trick input by stick gestures, a body that bails and falls as a ragdoll, and the freedom to skate any surface in the city. The feel is grounded and slightly silly; wiping out is half the fun.

## 2. Mechanics

### Camera and view
- **Chase camera**: third person behind the skater, swings to follow the direction of travel; a replay and film mode lets you edit clips. (memory)
- **Photo and film view**: free camera shots of a trick for challenge goals. (memory)

### Movement
- **Push and coast**: a button pushes; speed builds, then rolls with little friction; manual/brake slows. (memory)
- **Steering**: left stick turns; a powerslide (button) skids round a corner. (memory)
- **Body rotation in the air**: left stick spins the body; right stick controls the board. (Giant Bomb snippet: left stick steers, powerslides and rotates the body.)
- **Off-board movement**: the skater can step off, walk, pick up the board and move objects; hop back on. (memory)

### Tricks
- **Flick-it tricks**: the right stick, with brief rapid movements, does flips, grabs, grinds, tweaks, manuals and bail moves (Wikipedia, Giant Bomb snippet).
- **Ollie**: a downward then upward flick of the right stick jumps; hold for height. (memory)
- **Flips and spins**: kickflip, heelflip, shove-it and combinations; spins by body rotation up to 1080 degrees and more. (memory)
- **Grabs**: a grab button with a stick direction. (memory)
- **Grinds and slides**: board or trucks along a rail or ledge; balance holds the line. (memory)
- **Manuals**: balance on two wheels, held by stick. (memory)
- **New in this game**: holding the "grab the world" button with a kickflip catches the board paint side up for a darkslide; underflips exist (Giant Bomb snippet).
- **Lip tricks, hand plants, handplants and revert**: tricks on pool or ramp edges. (memory)

### Falls and injury
- **Bails**: failed landings or hits turn the skater into a ragdoll that tumbles. (memory)
- **Hall of Meat**: an injury system that tracks wipeout damage, mostly broken bones, and is key for some challenges (Wikipedia); slow motion on a button during it (StrategyWiki snippet, left trigger).
- **Landing check**: landing off-balance or sideways bails. (memory)

### World and tools
- **Object dropper and Create-a-Park**: place ramps, rails and other objects in a custom park (Wikipedia: Skate.Park mode with object dropper).
- **Moving objects**: carry cones, boxes and move pieces in the city. (memory)
- **Skate School**: optional lessons from a coach (Wikipedia: Coach Frank, voiced by an ex-pro skater).

### Score, rules and UI
- **Score and multiplier**: challenge rows count points from trick combos; the longer the line, the higher the multiplier. (memory)
- **Challenge types**: score, best trick, race, film and photo, Hall of Meat, own-the-spot and team goals. (memory)
- **Difficulty**: Easy, Normal and Hardcore (Wikipedia: Easy and Hardcore were added).
- **Sell one million boards**: a counter of boards sold rises with completed challenges (Wikipedia: the goal).
- **Pause map**: a city map with spots, challenge markers, and skate shops. (memory)
- **Saving**: career and created items saved. (memory)

### Online rules (replaced by AI)
- **1-Up**: players take turns to beat the other team's last score in a time period (Wikipedia, search summary).
- **Own The Lot**: two or more players try to complete tasks before their time limit ends (search summary of Wikipedia).
- **Domination**: team points mode (Wikipedia names it; rules in memory).
- **S.K.A.T.E. and Hall of Meat** return (Wikipedia).
- **Team Freeskate**: a 6-player session needed for one achievement (achievement guide snippet).

## 3. Themes and features

- **One fictional city in three districts**: Downtown, University and Industrial (Wikipedia: Port Carverton).
- **Career structure**: you are a skater rebuilding a career after a stunt cost you a deal; you form a team, challenge for boards sold (Wikipedia).
- **Team**: build a team; in a single-player career a team of 5 (one source, GameFAQs summary), online teams up to 12 (same source).
- **Pro skater cameos**: 27 pro skaters in the roster, the highest of the first three games (Wikipedia, Skate series).
- **Coach character**: an ex-pro as a coach in Skate School (Wikipedia).
- **Custom content**: Create-a-Skater, Create-a-Park, a team editor, board and clothing creation. (memory)
- **Music**: 46 licensed songs (Wikipedia).
- **Tone**: street skate culture, comedy in bails, sponsor brand clutter.
- **Downloadable extras and online**: a paid pack for offline party play (Wikipedia: no offline multiplayer on the disc).

## 4. Level layout and count

- **One open city, no loads**: three districts (Wikipedia), joined by streets and paths; the actual size is about a few square kilometres (memory). Spots are scattered: plazas, stair sets, rails, ledges, banks, bowls and skate parks.
- **Spot kinds**: street plaza, stair set, handrail, ledge line, quarter pipe and bank, bowl or pool, big gap, half-pipe. The kinds are recorded; no specific spot copied.
- **Challenge count**: dozens per district, about 3 tiers each (memory). Not looked up.
- **Progression**: career has three areas to unlock by completing challenges and sponsor goals; Skate School and Hall of Meat are optional (memory).
- **Gates**: finish a set of challenges to open the next district or to unlock a team sponsor (memory).
- **Run length**: a challenge lasts 30 to 120 seconds; the career is about 10 to 15 hours (memory).
- **Created parks**: a custom park has a size limit and object-count limit (memory).

## 5. Everything with AI

All other skaters are AI. Replacements keep behaviour and become something else.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| K1 | Pedestrians | Walk on pavements, cross roads, stop and stare; step aside or are knocked down when hit and shout; no senses. (memory) | **Townsfolk** [`s_farmer`, `s_granny`, `s_chef`, `s_cosy`] on loops |
| K2 | Security guards | Stand at a few spots; if you grind or skate on private ground they chase on foot and shout; slower than the skater. (memory) | **Wardens** [`s_worker`, `robot_guard` at one site] chasing 3 m/s |
| K3 | Traffic cars | Drive fixed lanes at constant speed and stop at lights; a hit bails you. (memory) | **Traffic** [`car_sedan`, `van_delivery`, `bus_city`, `car_taxi`] |
| K4 | Buses and trains in places | Move on a set loop and timetable. (memory) | **Rolling hazards** [`mine_cart_rail`, `hay_wagon`] |
| K5 | Rival AI skaters in challenges | Skate a fixed line and score around a target value; race at set pace; in a trick challenge land a set score and a bot repeats the same trick set. (memory) | **Rival skaters** [`h_boarder`, `s_skater`, `s_punk`]; behaviour: line follower with a score target |
| K6 | AI teammates (team in career) | Follow you around the city in a loose pack, skate lines nearby, do challenges when ordered; join team challenges. (memory) | **Crew** [`s_ninja`, `s_gamer`, `s_biker`] follows 6-10 m behind |
| K7 | Coach (Skate School) | Stands in one place; talks you through steps; gives a score; no senses. | **Teacher** [`s_gent`] standing; real voice replaced by text |
| K8 | Opponent in S.K.A.T.E. | Takes turns setting a trick; you must copy it; a miss gives a letter. (memory) | **Letter-game rival** [`h_boarder`]: chooses tricks it can land by a skill value |
| K9 | Opponents in 1-Up, Domination and Own The Lot | Each AI skater picks lines, chains tricks, claims or defends a spot, tries to beat the last score. (memory) | **Rival squad** [`s_robot`, `s_skeleton`, `s_pirate`, `s_wizard`] with roles: scorer, spot-holder, racer |
| K10 | Pro skater characters | Real people who appear as skaters and challengers; the AI plays like any other with a "style". | invented skaters (data); section 7 |
| K11 | Spectators at events | Stand and cheer; no behaviour. (memory) | **Onlookers** [`s_pupil`, `s_afro`] static |
| K12 | Shop clerks / vendors | Stand behind counters; no behaviour. (memory) | [`s_maid`, `s_farmer`] |
| K13 | Photographers and cameramen for film challenges | Follow the player at a short distance during a film challenge. (memory) | **Camera drone** [`security_drone`] hovering |
| K14 | Pigeons or small animals | Wander and flee when approached. (memory) | [`bird`] |

## 6. Goals and achievements

- **Win**: complete career challenges to reach the sales goal; **lose**: nothing is lost on failure, you retry; a challenge fails by running out of time or missing the score.
- **Achievement kinds** (our words):
  1. Finish the first challenge.
  2. Finish a Skate School lesson.
  3. Land a 1080-degree spin.
  4. Hold a manual for a long distance.
  5. Grind a rail from end to end.
  6. Do a trick over a big gap.
  7. Win a race against a rival.
  8. Win a letter game.
  9. Earn a high score in one line.
  10. Break a number of bones in one wipeout.
  11. Own a spot against a rival team.
  12. Take a photo that passes a challenge.
  13. Film a clip that passes a challenge.
  14. Unlock the second district.
  15. Unlock the last district.
  16. Build a team of five.
  17. Reach the board sales goal.
  18. Build and save a custom park.
  19. Finish a team session.
  20. Finish every optional challenge.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title Skate 3, the series name, EA branding | our own prompt-derived title |
| Port Carverton and its three named districts | an invented city of three districts: Old Quay, Campus, Works Yard (data, `level` pieces) |
| The Legend, the career story, the stunt, the team and sponsor names | an invented skater with a short own story (text) |
| Coach Frank and the voice actor | invented teacher text, no voice |
| 27 real pro skaters | invented skaters, no names or likenesses (data) |
| Real skate and clothing brands, shop names, board brands | invented plain brands (colour blocks, no letters) |
| 46 licensed songs and the score composers | `music_title`, `music_walk` only |
| Specific spots, challenge sets, named lines | not copied; kinds only (section 4) |
| Hall of Meat name and its look | "Bone Bank" injury score, our own look |
| Flick-it name | "twin-stick gestures" |
| Online mode names (1-Up, Domination, Own The Lot) | our names: Beat-the-Score, Claim, Hold-the-Spot (data) |

Not-allowed list for a building agent: no real skater, brand, shop, city or song; no copy of the real city layout or any challenge set; no flick-it trick-to-gesture table copied; no voice lines.

## 8. Match against what we already have

Base: the walking sim (third person, `skate_ramp`, `track_kerb`, `boost_pad`, `rope_bridge`, many city props). It has no board physics, rigid bodies, bails, ragdolls, combo or timer. The sandbox has combat, no skating. The closest finished "feel" is a smooth world and city props.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Chase camera | walking sim `cam.offset` | 50 | Needs swing behind travel and speed zoom |
| M2 Photo and film camera | none | 0 | New |
| M3 Push and coast | walking sim mover | 15 | New momentum model |
| M4 Steering and powerslide | WASD world-relative | 15 | Turn rate by speed |
| M5 Body rotation in air | none | 0 | New |
| M6 Walk off board | walking sim mover | 60 | Board on/off state new |
| M7 Gesture trick input | none (mouse buttons only) | 0 | New twin-stick or mouse-gesture reader |
| M8 Ollie | jump, 1 m | 50 | Add charge |
| M9 Flips and spins | `cheer` clip | 5 | New clips and rotation count |
| M10 Grabs | none | 0 | New |
| M11 Grinds and slides | none | 0 | Rails as lines, balance |
| M12 Manuals | none | 0 | New |
| M13 Lip tricks | none | 0 | New |
| M14 Bails and ragdoll | none | 0 | New |
| M15 Injury score system | none | 0 | New |
| M16 Landing check | none | 0 | New |
| M17 Object dropper and park builder | level editor adds models only | 35 | Palette exists; no rails or ramps with surfaces |
| M18 Moving objects | none (no rigid bodies) | 0 | New |
| M19 Skate School lessons | none | 5 | Text label steps |
| M20 Score and multiplier | stat tallies | 5 | New combo counter |
| M21 Challenge types (score, best trick, race, film, injury, spot) | achievements data | 15 | New challenge runner |
| M22 Difficulty levels | `tune.json` | 40 | Data per level |
| M23 Sales counter | stat tallies | 10 | New HUD counter |
| M24 Map and markers | none (compass only in sandbox) | 5 | New map |
| M25 Saving | sandbox save | 25 | Data layout new |
| M26 Replay and clip editor | none | 0 | New |
| M27 Online rules (1-up, claim, hold) | none | 0 | Bots replace players |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| K1 Pedestrians | walking-sim creatures wander 1.5 m | 35 | Longer loops and knock-down state |
| K2 Wardens | sandbox hostile chase | 20 | Walking sim has no enemies |
| K3 Traffic | none (`car_*` props, no movement) | 15 | Lane movement new |
| K4 Rolling hazards | none | 10 | New |
| K5 Rival skaters | none | 5 | Needs skate physics first |
| K6 Crew | sandbox pet follow | 25 | Follow exists; skate version new |
| K7 Teacher | standing figure | 40 | Text steps |
| K8 Letter-game rival | none | 0 | New turn rules |
| K9 Rival squad | none | 5 | Needs board physics |
| K10 Pro skater stand-ins | `h_*` bodies | 40 | Data and bodies exist |
| K11 Onlookers | wandering creatures | 40 | Static rows |
| K12 Vendors | standing figure | 40 | |
| K13 Camera drone | `security_drone` model | 30 | Follow behaviour new |
| K14 Pigeons | `bird`, wander | 55 | Add flee when near |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 One open city of three districts | endless chunks; fixed level `items` | 30 | No roads, no stairs, no rails; built from level pieces |
| F2 Spot kinds (plaza, stairs, rail, ledge, bowl) | `skate_ramp`, `stairs_block`, `track_kerb` | 40 | Surfaces new for skating |
| F3 Career and team | none | 0 | New |
| F4 Challenge counts and tiers | none | 0 | Data |
| F5 Progression gates by districts | level chain `next`, found gates | 30 | |
| F6 Custom park mode | level editor | 35 | |
| F7 Create-a-Skater | streamer kit actors (head, hair, hat swaps) | 60 | Presets and parts |
| F8 Music | `music_*` | 70 | |
| F9 Achievements | per record list | 60 | Counters new |
| F10 Online team modes | none | 0 | Bots only |
| F11 Pause menu and options | pause menu | 70 | Add map |
| F12 City props and signs | many props | 85 | `bench`, `street_lamp`, `fire_hydrant`, `traffic_cone` ready |

Counts: mechanics 27 rows, AI 14 rows, features 12 rows, total 53. At 80 or more: 1 of 53 (2%).

## 9. To build (everything under 80)

### Code
1. **Board physics** (lifts M3, M4, M8, M11, M12, M13, M16): momentum, balance, rails, curved surfaces, landing check.
2. **Trick input and scoring** (lifts M7, M9, M10, M20, M21): gesture reader, spin count, combo and multiplier.
3. **Bails and injury** (lifts M14, M15): ragdoll-like fall and the damage tally.
4. **Skater AI bots** (lifts K5, K8, K9, K6): line follower with trick set, turn-based letter game, spot claim.
5. **Challenge runner and career data** (lifts M21, M23, F3, F4, F5): timer, targets, sales counter, gates.
6. **Camera and film** (lifts M1, M2, M26).
7. **Pedestrian and traffic loops** (lifts K1, K3, K4, K2).
8. **Park builder with surface pieces** (lifts M17, F6, F2).
9. **Map and HUD** (lifts M24, M20).

### Model / art
- Skateboard and board animations (new model: low deck with four wheels, tint by player).
- Rails, curved ramps, bowl and quarter-pipe pieces with surfaces (new model each).
- Trick clip set (new clips: ollie, kickflip, grab, grind, manual, bail, wave).
- picture wanted: a three-district city overview, for layout.
- picture wanted: a trick-input diagram, our own gesture table.

## 10. Not verified

- Looked up: Wikipedia Skate 3 (release 11 May 2010 North America, 13 May Europe and Australia, platforms PS3 and Xbox 360, setting with three districts, modes, difficulty levels, 46 songs, Metacritic 80) and Wikipedia Skate series (27 pro skaters, flick-it, Hall of Meat, Coach role). Web search summaries: Giant Bomb and StrategyWiki (controls, grab the world, underflips), GameFAQs and achievement guides (team size 5 in career, 12 online, 6-player team session).
- Still from memory: all trick details and spin limits, bails, challenge counts and tiers, run lengths, career length, city size, security guard and pedestrian behaviour, rival AI behaviour, online mode rules beyond the two summarized, create-a-skater and park limits.
- Not opened (refused or not read): StrategyWiki, Giant Bomb, GameFAQs pages (summaries only).
- Read in our project: `WHAT_WE_HAVE.md` only.
- Owner decision flag: the stick-gesture trick idea is the game's trademark; kept as a generic twin-stick gesture design, own table.
