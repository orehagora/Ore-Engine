# Breakdown: Burnout 3: Takedown (2004, single player and multiplayer, the main game)

Facts from Wikipedia and web-search summaries (section 10); own words. Our side from `library/titles/WHAT_WE_HAVE.md`.
Multiplayer other players are AI here.

## 1. Core idea

Fast arcade racing in traffic where aggression is rewarded: ramming rivals into crashes (a "takedown") fills a boost meter,
risky driving (near misses, oncoming lanes, drifting) fills it too, and boost makes you faster. A second kind of game,
Crash mode, scores the cost of a pileup at a junction. Without boost earned by dangerous driving, takedowns of
rivals and the slow-motion crash view, it is not this game.

## 2. Mechanics

| # | Mechanic | How it works |
|---|---|---|
| 1 | Driving camera | Chase camera behind the car at about 60 frames a second (30 in crash sequences). |
| 2 | Boost | A meter filled by risky driving; usable at once, even when not full (earlier games needed a full bar). |
| 3 | Takedown (vehicle ram) | Ram a rival until it crashes; fills and enlarges the meter (up to 4 times its starting size). |
| 4 | Near misses (new mechanic) | Close passes with traffic earn boost. |
| 5 | Oncoming lane and drift (drifting) | Driving against traffic and sliding earn boost (memory for exact rates). |
| 6 | Impact Time (bullet time) | Slow motion during your crash; steer the wreck by aftertouch into a rival for a takedown. |
| 7 | Crash penalty (new mechanic) | A crash loses boost and one bonus segment; an aftertouch takedown cancels that. |
| 8 | Rival marking (lock on) | Hostile rivals are marked with a coloured arrow. |
| 9 | Traffic | Cars in lanes in both directions; they can be rammed. |
| 10 | Crash mode (new mechanic) | A set number of cars is made to join a pileup; Crashbreaker is then triggered (count not found, memory). Power-ups on the junction give boost, cash, a multiplier or an instant Crashbreaker. |
| 11 | Race events (racing laps) | Single race against 5 AI cars over laps. |
| 12 | Road Rage (new mechanic) | Get a set number of takedowns before time or the car runs out. |
| 13 | Eliminator (new mechanic) | Five laps; last car out at the end of each lap. |
| 14 | Burning Lap (time trial) | Beat a preset lap time. |
| 15 | Face-Off (race ai) | One on one; win to take the other car. |
| 16 | Medals and unlocks | A medal each event; medals and milestones unlock cars. |
| 17 | Classes (new mechanic) | 67 vehicles grouped by speed class. |
| 18 | Multiplayer (split screen) | Split-screen and online; Road Rage in teams of up to 6, Party Crash for 8, two-player Crash co-op and versus; no Impact Time online. |
| 19 | Sound (new mechanic) | A licensed soundtrack and crash audio (replaced here). |

## 3. Themes and features

- Start: a lakeside city's streets and highway, the first tour location (search summary: the first place every player sees).
- Arcade speed fantasy with hard-hitting destruction, no police chases.
- Locations across three continents, each with tracks and a mix of daylight and weather conditions (memory).
- Modes: World Tour, single events, crash junctions, multiplayer.

## 4. Level layout and count

- World Tour: 173 events across 10 locations in three regions (US, Europe, Asia).
- Crash mode: 100 junctions in total.
- Track style: wide multi-lane roads with traffic, shortcuts, and short laps or point to point runs; roughly a couple of minutes a lap (memory).
- Gates: medals unlock new cars and later event sets; classes get faster as the tour goes on.
- Run length: about 10-15 hours for the tour (memory).

**Units in play order** (the original's own units; sources in section 10). The World Tour's locations by region; the tour opens with the same lakeside city for every player (search summary), the rest of the order is memory:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | The first location: a lakeside city's streets and highway, the first event set | one circuit of about 3-4 km, both ways (memory) | about 15-25 minutes for its first events (memory) | Racing in traffic, boost from near misses, drifts and oncoming lanes, the first takedowns, a first crash junction |
| 2 | The other city locations in the first region: a waterfront and a downtown | 2 circuits (search summary) | about 1-2 hours (memory) | Road Rage, Burning Lap, faster classes |
| 3 | The second region: mountain passes, a winter city, a coast road, vineyards (memory for the split) | 4-5 circuits (memory) | about 3-4 hours (memory) | Eliminator, Face-Off, harder rivals |
| 4 | The third region: a golden city, docks, an island road (memory for the split) | 3 circuits (search summary) | about 3-4 hours (memory) | The fastest classes, the last Grand Prix events |
| 5 | Crash junctions across all locations | 100 junctions (Wikipedia) | about 1-2 minutes each (memory) | Pileup scoring, power-ups, the crash trigger |

**Unit 1 for our build**: unit 1, the lakeside city circuit of streets and highway, about 3-4 km a lap (memory; scaled to about 1 km for our TV-sized roads), about 15-25 minutes first time (memory).

## 5. Everything with AI

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Race rivals (5 per race) | Follow a racing line, boost, fight back when hit (turn hostile with an arrow), speed scaled to class; catch-up speed when behind (memory). | **Rival Kart** (`go_kart` or `car_sports` recoloured; reuse). |
| E2 | Traffic cars in lanes | Drive straight in set lanes at a steady speed, in both directions; swerve a little (memory). | **Plain Sedan** (`car_sedan`), **Box Van** (`van_delivery`), **Shuttle** (`bus_city`), **Pickup** (`truck_pickup`). |
| E3 | Crash-mode traffic | Cars spawn in set patterns across a junction and follow lanes into the pileup. | Same model set. |
| E4 | Multiplayer players | Bots fill teams; each holds a role (race for lead, harass, or help a team) and uses boost when the bar is over half. | Bots driving `race_car_open_wheel`, `car_sports`. |
| E5 | Pursuit traffic buses and trucks | Large heavy traffic; stronger crash weight (memory). | **Shuttle**, **Pickup** variants. |

Look-alike groups: E2/E3/E5 are the same lane-following traffic; E1/E4 same driver AI.

## 6. Goals and achievements

- **Goal**: collect medals in every event of the tour.
- **Win**: finish first, hit the takedown quota, or beat the lap time; the tour is won by collecting the medals.
- **Lose**: a wreck in a time or count event, or finishing too low.

**Unit 1 must-complete** (each one a check can tell is done):
- Win one race on the lakeside city circuit (first place against 5 rivals).
- Take down one rival.
- Fill the boost bar once from near misses, drifts and the oncoming lane.
- Score one crash junction with at least 5 cars in the pileup.
- Earn a medal in the first event set.
- Achievements (our words): 1 Win a race. 2 Win 10 races. 3 Take down 50 rivals. 4 Take down 3 rivals in one race. 5 Finish a race with no crash. 6 Fill a boost meter by near misses only. 7 Drive 500 m in the oncoming lane. 8 Do an aftertouch takedown. 9 Crash 10 cars at one junction. 10 Cause a huge pileup (cost target). 11 Win Eliminator. 12 Beat a Burning Lap. 13 Win Face-Off for a new car. 14 Get every medal on one site. 15 Win Road Rage under half the time. 16 Complete a class. 17 Collect every car. 18 Win an online team round against bots.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title and the series name | Own title |
| Every car (real-world-inspired fictional makes) | Our car models in WHAT_WE_HAVE (section 5) |
| Every track and the exact location set | Own roads from style rules (section 4) |
| The soundtrack | Own tracks, `music_walk` placeholder |
| The crash junction layouts | Own junction patterns |
| Mode names (Road Rage, Eliminator, Burning Lap, Face-Off, Crash, Takedown) | Generic words: Rage Run, Knockout, Lap Chase, Duel, Pileup, Smash |
| Real brands on the HUD or billboards | Own brands |

Not allowed for a building agent: no real car makes, no licensed songs, no one specific junction.

## 8. Match against what we already have

Base: the walking sim with the vehicle mover (arcade handling, drift boost, chase camera), the race base (laps, places, rivals with a racing line and rubber band), the roads base (lanes, traffic), `race_track`, `kart_items`, `slipstream` and HUD widgets (WHAT_WE_HAVE section 1; rescored 30 Nov 2026). Still missing: car-to-car hits (racers pass through each other), crashes and wrecks, a boost meter filled by risk.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Driving camera | vehicle chase camera | 80 | Data |
| 2 Boost | drift boost on letting go, kart boost items | 40 | A meter filled by risk |
| 3 Takedown | creature knockback | 10 | Vehicle collision rule |
| 4 Near misses | none | 5 | Distance test |
| 5 Oncoming and drift | held drift with stages, roads' lanes each way | 40 | Boost from risk |
| 6 Impact Time | `bullet_time` slow motion (extras_j) | 30 | Aftertouch steering of a wreck |
| 7 Crash penalty | none | 5 | |
| 8 Rival marking | lock-on ticks, minimap marks | 40 | Arrow over a hostile rival |
| 9 Traffic | roads base traffic in lanes both ways | 80 | Data |
| 10 Crash mode | none | 0 | New game |
| 11 Race events | race base: laps, places, 5 rivals | 80 | Data |
| 12 Road Rage | none | 5 | |
| 13 Eliminator | race laps and places | 50 | Last car out each lap |
| 14 Burning Lap | race TIME and BEST, HUD timer | 80 | Data |
| 15 Face-Off | race with one rival | 70 | Win the car |
| 16 Medals and unlocks | achievements, unlockables | 50 | Medal rules |
| 17 Classes | `vehicles.json` kinds | 60 | Classes as data |
| 18 Multiplayer | seats split screen (other seats AI), race rivals | 50 | Team Road Rage |
| 19 Sound | explosion, hit sounds | 40 | |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 rival driver | race rivals: racing line, rubber band | 70 | Fight back when hit |
| E2 traffic | roads base lane drivers | 80 | Data |
| E3 crash traffic | roads traffic | 40 | Junction spawn patterns |
| E4 bots | race rivals, seats | 60 | Team roles |
| E5 heavy traffic | roads traffic kinds (bus, truck models) | 70 | Crash weight |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 173 events | record chain, `level_select` | 40 | Record lists |
| F2 Road tracks | `race_track` road with kerbs, roads base | 70 | Shortcuts |
| F3 100 junctions | roads base junctions | 40 | Pileup scoring |
| F4 Car models | many car props | 80 | 8 cars finished (`car_sedan`, `car_sports` etc.) |
| F5 Unlocks | achievements, unlockables | 50 | Car unlocks |
| F6 Day and weather variation | world clock, weather looks | 60 | No rain particles |
| F7 Achievements | data list | 70 | |
| F8 Unit 1 lakeside city circuit | race base, `race_track`, roads traffic | 70 | Lay the circuit |

Counts: mechanics 19, AI 5, features 8 = 32. At 80 or more: 6 of 32 (19%) (1, 9, 11, 14, E2, F4).

## 9. To build (everything under 80)

### Code
1. **Car-to-car hits, crashes and takedowns** (3, 7, 10, 12, E1, E3, E5): racers that collide, wreck and count takedowns.
2. **Risk boost meter and Impact Time** (2, 4, 5, 6): near misses, oncoming lanes, slow motion with aftertouch.
3. **Event rules** (13, 15, 16, 17, F1, F5): knockout laps, duels for cars, medals, classes.
4. **Crash junctions** (10, F3, E3): pileup scoring and power-ups.
5. **Team bots and rival markers** (8, 18, E4).

### Model / art

- Cars reuse the existing models; new models: a boost pickup, a track road kit.
- picture wanted: one road lane layout with traffic for sizing at TV picture.

## 10. Not verified

- Looked up: Wikipedia (modes, 173 events, ten locations, 67 vehicles, 100 junctions, multiplayer counts, release dates, 60 and 30 fps) and web-search summaries.
- Still from memory: the exact Crashbreaker threshold, boost rates, rival catch-up behaviour, lap length, run length, location weather, heavy traffic details.
- Owner decision: none.
- WHAT_WE_HAVE was trusted; no code opened.
- Deepen pass (30 Nov 2026): looked up a web-search summary (the first tour location is the same lakeside city for every player; first-region city circuits; 18 tracks both ways from a Giant Bomb summary). From memory: the other regions' split, circuit lengths, every minute figure. Added the unit table, unit 1 line, a section 3 start line, bold Goal/Win/Lose, unit 1 must-complete, row F8; tagged 15 section 2 names (8 mapped, 7 new mechanic). Rescored 23 stale rows against WHAT_WE_HAVE (vehicle mover, race base, roads and traffic, race track, bullet time, seats, unlockables, world clock) and corrected section 8's base line: 3% -> 19%.
