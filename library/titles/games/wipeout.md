# Breakdown: Wipeout (1995, single player and two-player link race; the first game only)

Facts looked up via Wikipedia (this game and the second game's comparison text) and review and guide pages read through search; Fandom pages and several guides refused, so gaps are marked "(memory)".
Edition: the 1995 first game. Later additions (destroyable ships, pit stops, Vector class, quake weapon, 4-lap races) belong to later games and are not included.

## 1. Core idea

Futuristic anti-gravity ships race on narrow tracks at very high speed against seven AI ships. Steering is light with side-brakes for sharp turns. Pads on the track hand out random weapons and shields. A championship moves through the tracks and unlocks a faster class. What cannot go: floaty high-speed steering with airbrakes, pickup pads with random weapons, ships you race against in a pack, a stack of tracks with a faster class.

## 2. Mechanics

- **Camera (chase camera)**: third-person chase behind the ship; fixed (camera options memory).
- **Steering (hover craft)**: D-pad turns; two airbrake buttons (left and right) help in tight bends. A stick-style controller with twist was supported.
- **Ship stats**: each ship differs in acceleration, top speed, mass and turning radius. Four teams, two ships each, eight total.
- **Classes (new mechanic)**: Venom (start) and Rapier (faster ships, slightly changed tracks), Rapier unlocks by winning the Venom Championship.
- **Tracks (race track)**: 6 plus a hidden 7th, set in different countries/planets. The 7th unlocks after finishing Rapier.
- **Laps (racing laps)**: 3 per race in Single Race and Time Trial; Championship lap count not found.
- **Pads and weapons (kart items)**: random pickup from pads. List: shield, turbo, rockets, homing missiles, shockwave, mines. Rockets fly straight ahead and are aimed by pointing the nose; missiles and the shockwave home in on rivals (a review; the first draft wrongly called the shockwave short range); mines are good for the leader; homing is hard to aim.
- **Shield (energy shield)**: protects for a short time (a couple of seconds, from a guide). No pit lane and no ship destruction in this game (memory; those arrive in the second game).
- **Walls (new mechanic)**: ships stop hard against edges rather than scraping (second game's article states the first behaved this way).
- **Championship (new mechanic)**: qualify by finishing in the top three to move on (one site summary).
- **HUD (new mechanic)**: laps, current weapon, race position, speed meter, lap time.
- **Modes (new mechanic)**: single race, time trial, championship, two-player link race (needs two consoles).
- **Racers (bot racers)**: eight ships in a race; two humans plus six AI in link mode.
- **Music (music ambience)**: licensed electronic tracks (not copied).
- **Cockpit view**: one button switches between the chase and the cockpit view; the cockpit view shakes more in bends (Push Square, pixeltwelve).
- **Throttle and item buttons (vehicle only)**: one button accelerates (held); one fires or uses the ready item; pause on start. Release the airbrakes as the track straightens.
- **One ready item (kart items)**: a pickup fills one slot shown top middle; using it empties it; a new pad while holding one probably replaces it (memory).
- **Shield blocks firing (energy shield)**: while the shield is up you cannot fire other weapons until it fades; it blocks missiles.
- **Mines go behind (explosives)**: mines are the only weapon dropped backwards; all others go forward.
- **Turbo item**: a short burst on demand; best saved for a long straight; the most useful pickup (review).
- **Speed-up chevrons (speed boost)**: blue arrow pads on the road give a brief boost when flown over; no item needed.
- **Speed bar (new mechanic)**: lower-right strip of colour blocks, not a health bar; it turns yellow on a clean, well-braked run. There is no energy bar and ships are never destroyed in this game.
- **No catch-up (bot racers)**: the AI does not slow down or speed up to keep the pack close (Push Square); falling behind stays behind, and no single pickup lifts you from last to first.
- **Hover feel (hover craft)**: the ship bobs and feels heavy at first; D-pad steering only turns by a fixed rate (memory on numbers).
- **Pilot choice (new mechanic)**: pick one of four teams, then one of its two pilots.
- **Points (score)**: top three in a race score 9, 7 and 5 points toward the league (one guide via search summary; points for 4th and below not found).
- **Qualify to continue (new mechanic)**: finish in the top three to open the next track; reviews mention three attempts per track (memory on how they reset).
- **Rapier unlock**: needs all six Venom tracks finished and the points table led (pixeltwelve); Rapier also changes the time of day on each track (Push Square).
- **Time trial**: weapons and rivals are removed, you race the lap record alone; HUD shows the lap record.
- **Single race (racing laps)**: choose a track, race the seven AI with weapons.
- **Pad colours (kart items)**: weapon pads are X-shaped coloured pads (one source; colour rules not confirmed for this game).

## 3. Themes and features

- Hard-edged clean future; neon, billboards, banked tubes and jumps.
- Four rival teams each with a look and logo.
- Speed as the main thrill; fast loading; tracks of different countries or planets.
- Hidden final track that is set apart.

## 4. Level layout and count

- 6 tracks + 1 secret = 7. Each is a closed loop with turns, dips, jumps and speed pads; some have tunnels.
- Lap length and times: memory (about one to two minutes a lap).
- Progress: Venom Championship through the six tracks, then Rapier, then the secret track.
- Do not copy any track. Our tracks use: a ribbon of road with banked edges, 8-10 sharp turns, 2 jumps and one tunnel as rules.

**Units in play order** (the original's own units; sources in section 10). Each unit is a closed race track loop of 3 laps against seven AI ships; settings are by country (search summary), the kind of place by memory:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Track 1 of the first class (a mountain valley with forest and a tunnel, memory) | one loop, 3 laps | about 4-6 minutes with a retry (memory) | hover steering, airbrakes, speed chevrons, weapon pads, the top-three rule |
| 2 | Tracks 2-3 of the first class (a city circuit and an industrial site, memory) | 3 laps each | about 5-8 minutes each with retries (memory) | tighter bends, jumps; AI blocking matters |
| 3 | Tracks 4-6 of the first class (an industrial site, a desert canyon, an icy coast, memory) | 3 laps each | about 5-10 minutes each with retries (memory) | the hardest bends of the class; points table to lead for the unlock |
| 4 | Second, faster class: the same six tracks | 3 laps each, changed time of day | about 30-60 minutes for all six (memory) | higher speed, faster AI |
| 5 | Hidden seventh track (on another planet, Mars) | one loop | about 5-10 minutes (memory) | opens after the second class; no new mechanics |

**Unit 1 for our build**: track 1 of the first class, one closed loop through a mountain valley with forest and a tunnel (memory), 3 laps, about 4-6 minutes.

## 5. Everything with AI

All other racers are AI. Replacement ships are new models (we have no flying racer; `race_car_open_wheel` and `go_kart` are ground cars and not a match).

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Team 1 ships (two pilots) | Follow the racing line; stats differ by team (accel, top speed, mass, turn); the AI picks up and fires weapons; difficulty by class. (details memory) | **Needle ship** (new model: slim arrow hull, teal) |
| E2 | Team 2 ships | As above, a different stat mix: faster in a straight, worse in bends. (memory) | **Wedge ship** (new model: blunt wing, orange) |
| E3 | Team 3 ships | Better handling, slower top speed. (memory) | **Ring ship** (new model: round cockpit, violet) |
| E4 | Team 4 ships | Balanced beginner craft. (memory) | **Dart ship** (new model: dart hull, white) |
| E5 | Rapier-class AI | Faster ships, same rules, slightly changed tracks. | Same four shapes at higher speed |
| E6 | AI weapon use | Fires rockets and missiles on sight; mines dropped behind; shockwave when close. (memory) | Same rules, our own names |
| E7 | Blocking AI | Aggressive pilots swing across the line to block and slow the player; no catch-up help (Push Square) | Same four hulls; "blocker" setting in the racing AI |
| E8 | AI pacing | Holds a fixed pace per team and class; never slows to let you catch up, never speeds up when behind | Pace table per hull and class, no rubber band |
| E9 | AI shield use | Raises its shield against a missile in flight (memory) | Same rule |
| E10 | AI pickup use | Uses turbo on straights; mines dropped when the player is close behind (memory) | Same rules |

## 6. Goals and achievements

- **Goal**: win the championship in the first class, then the second; unlock the hidden track.
- **Win**: lead the points table after the second class's six tracks.
- **Lose**: miss the top three on a track and run out of attempts.

**Unit 1 must-complete** (each one a check can tell is done):
- Finish 3 laps of track 1.
- Finish in the top three of eight ships.
- Pick up and use one item from a weapon pad.
- Fly over one speed chevron.

Achievement kinds: first race; first win; first pickup used; shield saves; mine hits a rival; rocket kills a lead; shockwave hit; finish a track with no wall touch; fastest lap; podium on every track; win Venom; win Rapier; unlock the hidden track; beat every team's pilots; win with each team; finish a lap without weapons.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Game name, team names, pilot names, logos | New league, teams and pilots |
| The tracks and their country/planet names | New tracks built to section 4 rules |
| Licensed soundtrack | Our own tracks; `music_walk` loops until then |
| The ship designs | New hull set from section 5 |
| Class names (Venom, Rapier) | "Class A / Class B" |
| Real brands in the art | No real brand ads; only invented ones |

Not-allowed list: no real brand, no copied track, no team name or logo, no song.

## 8. Match against what we already have

Base: **walking sim** (fixed level, third-person follow camera) plus **sandbox** creature AI. Nothing flies or races.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Chase camera | `cam.offset` third person | 40 | Follow behind a heading; ours is world-relative |
| M2 Hover-ship flight model | none (no vehicles) | 5 | New: accel, mass, turn radius |
| M3 Airbrakes | none | 0 | New |
| M4 Wall bounce | slopes over 45 degrees are walls | 10 | |
| M5 Random pickup pads | pickups, `boost_pad` model | 20 | Random weapon roll |
| M6 Rockets and missiles | creature bolts | 15 | Bolts hit only the player |
| M7 Mines | none | 10 | |
| M8 Shockwave | area attack | 35 | |
| M9 Shield | armour (sandbox) | 10 | |
| M10 Turbo / speed pad | `boost_pad` model | 10 | Behaviour needed |
| M11 Laps and checkpoints | `checkpoint_flag`, goal | 5 | |
| M12 Race HUD | one text label | 10 | |
| M13 Championship and unlock | `levels.json` chain | 20 | Points table |
| M14 Time trial | none | 0 | |
| M15 Two-player link | none | 0 | Drop or hot-seat |
| M16 Input on D-pad | keyboard | 30 | |
| M17 Cockpit view toggle | first person eye 1.6 m, no toggle | 20 | Switch camera mode |
| M18 Throttle and item buttons | keyboard | 40 | Key map |
| M19 One ready item slot | hotbar only in sandbox | 15 | One slot, HUD icon |
| M20 Shield blocks firing | armour | 10 | Timed flag |
| M21 Mines dropped behind | none | 10 | Spawn behind |
| M22 Turbo item | none | 10 | Timed speed boost |
| M23 Speed-up chevrons | `boost_pad` model | 10 | Trigger on touch |
| M24 Speed bar HUD | one text label | 10 | Draw rects, `hud.cpp` |
| M25 No catch-up pacing | none | 10 | AI data |
| M26 Points and qualify rule | `levels.json` chain, achievements | 20 | Table 9/7/5 |
| M27 Class unlock rule | `next` chain | 20 | Data and flag |
| M28 Single race and pilot choice | menu | 40 | New menu rows |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Team-1 AI | none | 5 | Path-following racer |
| E2 Team-2 AI | none | 5 | |
| E3 Team-3 AI | none | 5 | |
| E4 Team-4 AI | none | 5 | |
| E5 Rapier AI | none | 5 | |
| E6 Weapon use AI | `Mobs` ranged | 15 | |
| E7 Blocking AI | none | 5 | Lateral line choice |
| E8 AI pacing | none | 5 | Data |
| E9 AI shield use | none | 5 | |
| E10 AI pickup use | `Mobs` data attacks | 10 | |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 PS1 renderer | `core/ps1.cpp` | 80 | Fits the look |
| F2 Track scenery props | `start_gantry`, `track_kerb`, `billboard`, `grandstand_piece`, `checkered_flag` | 60 | Needs a road ribbon |
| F3 Road loops with banking | ground sheet only | 10 | |
| F4 Seven tracks | fixed levels | 25 | |
| F5 Sound | `assets/sounds` | 40 | No engine hum |
| F6 Menus | `game.cpp _menu` | 60 | Class and team select |
| F7 Achievements | `achievements.cpp` | 60 | |
| F8 Auto-player | none for racing | 0 | |
| F9 Level editor | `level_edit` | 40 | No paths or splines |

Counts: mechanics 28 + AI 10 + features 9 = 47 rows; at 80 or more: 1 of 47 (2%).

## 9. To build (everything under 80)

Code
1. Hover racer vehicle: flight model, ship stats, airbrakes, bounce (M1-M4, M16; unblocks all).
2. Track system: road spline, laps, checkpoints, position, speed pads (M11, M10, F3, F4).
3. Racing AI: line following with team stat differences, rubber-free, blocking, shield and item use (E1-E5, E7-E10, M25, F8).
4. Pickup pads and weapons: one-slot item, shield, turbo, rockets, missiles, shockwave, mines, chevrons (M5-M10, M19-M23, E6).
5. Race HUD (speed bar, lap, position, item) and championship points, unlocks (M12, M13, M24, M26, M27).
6. Time trial, single race, pilot choice, cockpit view (M14, M17, M18, M28).

Model / art
- Four teams of two ship hulls; track kit (tunnel, jump, banked piece); neon billboards with invented brands.
- picture wanted: one concept of our four hull shapes side by side.

## 10. Not verified

Looked up (second pass): pixeltwelve (buttons, HUD, item symbols, Rapier unlock), Push Square review (no catch-up, AI blocks, homing, cockpit shake, time of day), a search summary of a GameFAQs guide (9/7/5 points, no lap count). Wikipedia series article summary: the shield rule there is for later games; this game has no energy bar (pixeltwelve).
Looked up: Wikipedia (7 tracks, 4 teams, 8 ships, weapons list, 2 players + 6 AI, HUD); the second game's article (original walls stop ships); a Saturn review and a retro review (3 laps, Venom and Rapier, top-three rule, weapon notes, controls).
Still from memory: points for 4th and below, three-attempt rule detail, pad colours, AI shield and pickup use, ready-slot replacement, championship lap count, pit-free rule, AI behaviour per team, camera options, lap length, ship stat details, exact pickup odds.
Unsure: whether Rapier changes the track set in layout.
Our project: only WHAT_WE_HAVE was read.
Deepen pass 30 Nov 2026: one web search; summaries of a fan wiki and quiz pages give the seven tracks' countries (Canada, Japan, Germany, Russia, USA, Greenland, Mars for the hidden one). No lap lengths found. New (memory): the kind of place for each track (valley and forest, city, industrial, desert canyon, icy coast), minutes per track and per class. Track names were not written into this file.
