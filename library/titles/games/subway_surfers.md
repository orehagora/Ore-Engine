# Breakdown: Subway Surfers (2012, mobile endless runner, single player)

Facts from Wikipedia (release 24 May 2012, premise, swipes, obstacles, power-ups, revive, hoverboard about 30 s, missions, word hunts, world tour, 18 characters) and web-search summaries of the fan wiki and guides (five main power-ups, jetpack upgrades to about 30 s). The fan wiki (Fandom) was not readable. Our side from `library/titles/WHAT_WE_HAVE.md`.
Edition: the 2012 game as updated; the 2026 sequel is not covered. Lane count, speeds, durations and scoring numbers not found are memory.

## 1. Core idea

An endless runner: your character runs forward on its own along rail tracks, you swipe left or right to change lane, up to jump, down to roll, and dodge trains and barriers while gathering coins. A guard and a dog chase you: one stumble and they close in; a second stumble ends the run. Speed rises with time. It stops being this game without: automatic forward run, three-lane steering with jump and roll, a near-miss chaser, coin trails, and short power-ups.

## 2. Mechanics

**Camera and view**
- **Third person from behind**, slightly high, fixed; the track curves are not turned (memory).

**Movement**
- **Auto-run**: forward speed starts about 12 m/s and slowly rises to a cap (memory).
- **Lane change**: three lanes, a swipe moves one lane in about 0.15 s (memory; Wikipedia gives no lane count).
- **Jump and roll**: up swipe jumps over low barriers; down swipe rolls under overhead bars and speeds the landing (Wikipedia: swipes up and down; roll is memory).
- **Hoverboard**: double-tap to ride; shields the next crash; lasts about 30 s (Wikipedia).

**Combat**
- None. The chaser only catches you.

**Resources**
- **Coins**: on tracks in lines and arcs; used to buy outfits and upgrades (Wikipedia).
- **Keys**: rare; used to revive or unlock (Wikipedia).
- **Power-ups**: coin magnet, jetpack, super sneakers, pogo stick, 2x multiplier, mystery box (Wikipedia, fan-wiki summary); each has a short timer, upgradable; jetpack to about 30 s at the top upgrade (summary); a pogo stick cannot be upgraded (summary).
- **Mystery boxes**: give a random prize (Wikipedia).

**World rules**
- **Obstacles**: moving trains (in lanes, some with ramps), poles, tunnel walls, barriers (Wikipedia). Hitting a wall head-on ends the run; clipping a side makes you stumble and the chaser closer (memory).
- **Chaser**: the inspector and dog follow just behind; after a stumble they are one second behind; a second stumble within a short time ends it (memory).
- **Score**: grows with distance and coins; the multiplier rises with missions done and in-run bonus; the 2x power-up doubles for its time (Wikipedia, summary). The multiplier cap is memory.
- **Revive**: pay keys to continue after a crash (Wikipedia).
- **Setting change**: a new theme every few weeks (Wikipedia).

**Survival and time**
- No timer except the run ends on a crash.

**Saving and UI**
- **Missions**: sets of three goals; finishing a set raises the multiplier (Wikipedia mentions missions; the set rule is memory).
- **Daily challenge**: a word hunt of letters (Wikipedia).
- **HUD**: score, coins, power-up timers, pause (memory).
- **Characters and boards**: up to 18 characters and 17 hoverboards unlock (Wikipedia).

## 3. Themes and features

- **Bright, loud and cartoon**; trains, graffiti, rooftops and city sights.
- **Pick-up-and-play**: one hand, runs of 1-3 minutes.
- **Our version**: kids dodging little cargo trams on a harbour railway, chased by a watchman and his goat.

## 4. Level layout and count

- **Layout style**: an endless track made of chunks 20-40 m long chosen at random from a set of patterns (barrier rows, train corridors, ramps, coin arcs); safe path always exists (memory).
- **Count**: one track per run; themes per update; pattern count not looked up (memory), our build: 30 chunks.
- **Pacing**: a gentle start, then busier; a run is 1-5 minutes.
- **Gates**: none; unlocks by coins and keys.

## 5. Everything with AI

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Inspector | Runs behind you at the player's speed; closes in after a stumble, falls back after clean running; catches on the second stumble (memory). | **Watchman** (`s_worker` body, recoloured). |
| A2 | Dog | Runs beside or ahead of the inspector; same catch rule (memory). | **Goat** [`goat`] with a bell. |
| A3 | Moving trains | Travel along a lane at a fixed speed toward or away; block the lane; their roofs can be run on via ramps (memory). | `bus_city`, `van_delivery` on rails (retinted). |
| A4 | Static barriers | Fixed; jump or roll rule. | `road_barrier`, `traffic_cone`. |
| A5 | Ambient crowd | Stand on platforms and cheer; harmless. | `h_civilian`, `s_pupil`. |

## 6. Goals and achievements

Win: none, only high scores; lose: crash twice or hit a wall. Missions are the goal ladder.

Achievement kinds:
1. Run 1,000 m.
2. Run 5,000 m.
3. Collect 500 coins in a run.
4. Finish a set of missions.
5. Use each power-up once.
6. Use a hoverboard.
7. Dodge 50 trains.
8. Roll under 50 bars.
9. Jump 50 barriers.
10. Reach the top multiplier.
11. Open a mystery box.
12. Revive once.
13. Unlock a character.
14. Unlock a hoverboard.
15. Finish a daily challenge.
16. Run a minute without changing lane.
17. Get a score of 100,000.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name, characters, inspector, dog and their looks | Watchman and goat; new runners (`s_skater`, `s_bunny`, `s_ninja` bodies). |
| The world-tour cities and special boards | Our own themes by kind (harbour, hills, snow). |
| Mission lists and the word-hunt words | Our own goals and our own words. |
| Music and logo | Our own loop; our own title. |

Not allowed for a building agent: the characters and outfits, the song, real city themes, original mission text.

## 8. Match against what we already have

Base: walking sim (smooth world, one body). Nothing about lanes, forced forward motion or swipe input; the digest says no sprint, crouch, dash or HUD counters.

**Mechanics**

| # | Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|---|
| M1 | Auto-run forward | Walking sim body | 30 | Needs forced forward and rising speed. |
| M2 | Three-lane steering | Side-scroller `mover.lock` | 25 | New lane snap. |
| M3 | Jump | Walking sim jump | 70 | Tune. |
| M4 | Roll under bar | None | 0 | New (needs a low pose). |
| M5 | Coins | Pickups `coin` | 85 | Data. |
| M6 | Coin lines and arcs | Items placed in a record | 60 | Needs chunk patterns. |
| M7 | Power-up timers | None | 10 | New timers and HUD. |
| M8 | Magnet | None | 10 | New. |
| M9 | Jetpack, pogo, sneakers | None | 10 | New jump variations. |
| M10 | Hoverboard shield | None | 10 | New. |
| M11 | Obstacle collision ends run | Solid boxes | 40 | Needs stumble and end rule. |
| M12 | Chaser catch rule | None | 0 | New. |
| M13 | Score and multiplier | One text label | 15 | Needs HUD counters. |
| M14 | Missions | Achievements | 40 | Data plus new counters. |
| M15 | Revive with keys | Death bundle (sandbox) | 10 | New. |
| M16 | Unlocks and shop | None | 0 | Meta progression: none. |
| M17 | Swipe input | Keyboard | 40 | Map arrows to lanes. |

**AI things**

| # | Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|---|
| A1 | Inspector | Hostile chase | 35 | Needs follow-behind logic. |
| A2 | Dog | Pet follow | 35 | Same. |
| A3 | Moving trains | None | 5 | No moving obstacles. |
| A4 | Static barriers | Props | 85 | Place pieces. |
| A5 | Crowd | Wanderers | 80 | Data. |

**Features and layout**

| # | Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|---|
| F1 | Endless chunked track | Endless chunk world | 55 | Needs a straight track from patterns. |
| F2 | Pattern set with safe path | None | 10 | New generator rules. |
| F3 | Speed ramp | None | 15 | New. |
| F4 | Themes | World `biomes` | 50 | Data. |
| F5 | Character unlock | Streamer presets | 30 | Bodies exist. |
| F6 | Music | `music_walk` | 60 | Add run loop. |
| F7 | Auto-player | Walking-sim bot | 20 | Must learn lanes. |

Counts: mechanics 17, AI 5, features 7 = 29. At 80 or more: 3 of 29 (10%) (M5, A4, A5).

## 9. To build (everything under 80)

Code
1. **Auto-run lane runner**: forced forward, three lanes, jump and roll, speed ramp (lifts M1-M4, F3, M17). Biggest item.
2. **Chunk track generator with a safe path** (M6, F1, F2, A3, A4).
3. **Stumble, chaser and end-run rule** (M11, M12, A1, A2).
4. **Power-ups and timers with a HUD** (M7-M10, M13).
5. **Missions, shop and revive** (M14-M16).
6. **Bot that reads lanes** (F7).

Model / art
- Rail track chunk kit; tram obstacles; runner characters; goat and watchman; coin and key pickups.
- picture wanted: a three-lane track from behind with a tram, bar and coin arc.

## 10. Not verified

- Looked up: Wikipedia Subway Surfers (release date, swipes, obstacles, power-ups, revive, hoverboard 30 s, missions, word hunts, 18 characters, 17 boards); web-search summaries of the fan wiki and guides (power-up list, jetpack upgrades). The Fandom wiki itself refused.
- Still from memory: lane count, speeds, lane-change time, chaser and stumble rule, multiplier cap, pattern counts, power-up durations other than the two above, HUD, mission set rule, run length.
- Owner decision: the chaser (watchman and dog) is the game's trademark; we kept the mechanic and changed look and names.
