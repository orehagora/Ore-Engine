# Breakdown: Star Fox 64 (1997, single-player campaign plus 1-4 player versus; the N64 game)

Facts come from Wikipedia (routes, wingmen, vehicles, medals, all-range mode, multiplayer modes, rumble pak) and web-search summaries (per-stage medal hit counts from a games-news guide, 25 routes and 11 true-ending routes from a guide, medal-unlocked Expert mode). Fandom, StrategyWiki and GameFAQs were not used. Everything about shield size, bombs, enemy health, boss patterns and timings is "(memory)". The 3D remake's numbers differ and are not used. Our project facts come from `library/titles/WHAT_WE_HAVE.md`.

## 1. Core idea

A rail shooter: a fighter flies forward through a short stage on a fixed path, steering within the screen, shooting, locking on to many targets with a charged shot, and rolling to deflect fire. Three wingmen call for help and get shot at; a branching map picks the next stage. Stages end with a boss. Some bosses and the versus mode use free all-range flight. Cannot be removed: the on-rails forward flight with free steering, charged lock-on, barrel roll deflecting shots, shield that drains, wingmen who need rescue, hit count scored per stage, and a branching route.

## 2. Mechanics

**Camera and view**
1. **Rail camera behind the craft**: fixed forward path, craft moves within a box (verified: rail stages; all-range mode for boss fights and multiplayer).
2. **All-range mode**: free flight in a closed arena with a U-turn move (verified).
3. **Cockpit view option**: first-person view toggle (memory).

**Movement**
4. **Steer within the screen** and a tilt of the craft (memory).
5. **Boost and brake**: speed up and slow down for a short time, a meter (memory).
6. **Barrel roll**: deflects enemy shots (verified); done by double-tap or a button (memory); no shield cost (memory).
7. **U-turn and loop**: reverses direction in all-range mode (verified: U-turn); loop move (memory).
8. **Three vehicles**: the fighter, the tank on foot-like ground stages (verified: tank on one stage), the submarine (verified: sub on the water stage).
9. **Tank hover and dodge**: the tank can boost-hover and roll (memory).

**Combat**
10. **Normal laser**: single shot, upgraded to twin or triple by power-up (memory).
11. **Charged lock-on shot**: hold fire to lock multiple targets and release for a powerful shot (verified).
12. **Smart bombs**: a screen-clearing bomb, picked up as a power-up (verified: bombs as power-ups); a held stock (memory: up to nine).
13. **Shield meter**: damage drains it, rings refill it (verified: silver and gold rings refill shields); a gold ring raises the maximum (memory).
14. **Lives**: lose a life at zero shield, a few lives in the stock (memory: three); lives from an extra-life item (memory).
15. **Wingmen**: three allies fly beside you, get chased, call for help, and can be shot down (verified: three wingmen); they pull enemies off and give tips (memory); lost allies come back next stage damaged (memory).
16. **Hit count**: each kill counts; shown at stage end (verified: hits matter for medals).
17. **Medals**: a hit total per stage and every wingman alive earns a medal (verified); the totals run from 50 to 300 per stage, most at 150 (verified, list in section 10); 15 medal stages (verified).
18. **Expert mode**: unlocked by medals (verified); harder enemies and fewer rings (memory).
19. **Rumble pak**: the first N64 game to support it (verified).

**World rules**
20. **Branching map**: all routes start on the first planet and end at the last (verified); choices by what you do in a stage (killing a boss in a certain way, saving a wingman, hitting a hidden target) (memory); 25 possible paths, 11 of which reach the true ending (verified from a guide).
21. **Sixteen stages in total** (verified: 15 medal stages plus a final; guides list 16 planets); a run is about 7-10 stages (memory).
22. **Boss fights** at the end of most stages (memory), many in all-range mode (verified).
23. **Rival squad**: a rival team of four flies in some stages and attacks; defeating them is optional (verified: Star Wolf appears at some stages).
24. **Hazards**: asteroids, walls, falling ice, mines, lava, energy fields, tunnels (memory).
25. **Pause and retry**: a stage restarts on death or at a checkpoint (memory).

**Versus**
26. **Three multiplayer modes** (verified): point match, battle royale, time trial; up to four players on split screen (verified); the pilots use fighter or tank (memory).

**Saving and UI**
27. **HUD**: shield bar, bomb count, wingman health, hit count, boss bar (memory).
28. **Voiced radio**: wingmen and the general talk with subtitles (memory).
29. **Save**: a cartridge save of medals and route unlocks (memory).

## 3. Themes and features

- **Tone**: bright, jokey, fast, with talking animal pilots (not copied).
- **Settings** (memory): a home planet, asteroid fields, an ice planet, a sea, a fire planet, a space station, a desert, a jungle, a tank canyon, and a final planet.
- **Look**: bright colour polygons, voiced radio chatter.
- **Modes**: one campaign, a versus mode, an unlockable expert mode.

## 4. Level layout and count

**Count**: 16 stages (see above); 15 give medals; three vehicles; 25 paths; 11 true-ending paths. Styles (all recorded as style): forward rail run, all-range arena, tank ground run, sub run, chase by a rival.

**Rules**: each stage is short (2-4 minutes, memory); early stages are easy and branch into a medium or hard route; hard routes need rescuing or a hit-count/secret condition (verified in principle); a stage ends with a boss.

**Pacing**: opening easy stage with a tutorial, split to two branches by stage 2-3, a mid-run difficult stage set, a joining stage before the final planet, final boss with two forms (memory).

**Scaled for our TV game (suggestion)**: 8 stages (4 rail, 1 tank, 1 sub, 2 all-range arenas), 2 branches, 3 wingmen, 4 bosses.

picture wanted: a branching route map of 8 stages.

## 5. Everything with AI

Enemy health, speeds and patterns are from memory; the classes are not from a readable source.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Small enemy fighters | Fly in formations toward you, fire straight shots; one or two hits (memory) | **Wasp swarm** [`wasp_swarm`] and **drone flock** [`security_drone`] |
| E2 | Lock-on targets (groups) | Many in a line; one charged shot kills them (verified: charged lock-on) | [`tiny_ufo`] groups |
| E3 | Turrets and ground guns | Fixed, fire when you are near (memory) | [`turret`], [`wheel_sentry`] |
| E4 | Mines and floating hazards | Drift or hang; explode on contact (memory) | [`hover_mine`] |
| E5 | Walkers and big machines | Slow, tough, fire volleys (memory) | [`mech_walker`] |
| E6 | Fish, krakens, sea enemies | Water-stage swimmers and a boss-sized tentacled thing (memory) | [`jellyfish`], [`fish`], [`snapping_clam`] |
| E7 | Ice and rock formations | Crush or block the path (memory) | [`ice_elemental`], [`stone_golem`] |
| E8 | Bosses (about 10 in the run, memory) | Each has two or three phases and a weak point; some are all-range | [`spider_queen`], [`sand_worm`], [`wyrm`], [`gargoyle`], [`armoured_ogre`], [`reactor_core`] |
| E9 | Final boss | Several forms; last form must be hit on a weak point (memory) | [`idol_head`] with `dragon_red` as a second form |
| E10 | Wingmen (three) | Fly beside you; get chased; call out for help; can be shot down (verified) | **Three scout pilots** [`h_marine`, `s_astro`, `s_robot`] |
| E11 | Leader contact (a general on radio) | No AI; speaks | **Base commander** [`s_knight`] radio only |
| E12 | Rival squad (four) | Fly in all-range, follow and shoot you, break off when hit (verified: rival team) | **Four rival pilots** [`h_hunter`, `s_ninja`, `s_punk`, `s_pirate`] |
| E13 | Versus bots | Fly in an arena, hunt the nearest rival, take pickups, retreat on low shield (memory); in four-player, three bots play | **Bots**: aim, chase, dodge with a roll on incoming shots |
| E14 | Power-up and ring carriers | Pickups that hang in a line (verified: rings) | [`gem`], [`heart`], [`shield_orb`] |

**Players in multiplayer**: AI bots take the other seats in point match, battle royale and time trial. Each bot picks the nearest target, fires lock-on when three or more are lined, rolls on incoming shots, retreats to rings under 30% shield, and takes bombs when cornered.

## 6. Goals and achievements

- **Goal**: reach the last planet by a route and beat the final boss; optionally earn all medals.
- **Win**: final boss falls. **Lose**: shield gone with no lives.

Achievement kinds:
1. Finish the first stage.
2. Earn a medal.
3. Earn five medals.
4. Earn every medal.
5. Finish with every wingman alive.
6. Use a charged shot on five at once.
7. Deflect a shot with a roll.
8. Use a bomb.
9. Beat the first boss.
10. Unlock a hard route.
11. Take a secret route.
12. Finish a tank stage.
13. Finish a sub stage.
14. Beat a rival pilot.
15. Win a versus match.
16. Reach the last planet.
17. Beat the final boss.
18. Unlock expert mode.
19. Finish a stage without damage.
20. Take the true ending route.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title "Star Fox", the craft, the vehicles' names | Our own game name; section 5 models |
| The team pilots (names, species, voices) | E10 scout pilots with our own names |
| The rival squad, the general, the villain | E11-E12, E9 |
| The planets and stages (names, order, layout) | Our own 8 stages (section 4) |
| The route map | Our own route map |
| The medal and "hit total" art | Our medal icons |
| The radio lines and music | New lines and loops |
| The ring and bomb art | Our own pickups |

**Not-allowed list for a building agent**: no talking-animal pilot team, no fox leader, no named rival squad, no monkey or ape villain, no named planet or stage, no original music or radio lines. Report each to the owner with the replacement and where it lives.

## 8. Match against what we already have

**Base it would run on**: the walking sim (`game.cpp`) for a fixed level with a start and goal; the sandbox's ranged-creature bolts and bow for projectiles. WHAT_WE_HAVE says no vehicles, no flying player, no first-person lock-on, no health or enemies in the walking sim, and the mover is on foot with gravity.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Rail camera | `cam.offset` fixed | 35 | A forward path rail |
| 2 All-range | dragon circling only | 10 | Free flight |
| 3 Cockpit view | first person eye | 40 | Eye in the craft |
| 4 Steer in a box | `mover.lock` | 25 | 2D lane steering |
| 5 Boost and brake | none | 5 | Meter |
| 6 Barrel roll | none | 5 | Roll and deflect |
| 7 U-turn | none | 5 | Flip move |
| 8 Three vehicles | none (`rideable` flag only) | 5 | Craft, tank, sub |
| 9 Tank hover | none | 5 | |
| 10 Normal laser | bow arrow | 40 | Fast bolt |
| 11 Charged lock-on | none (bow draw only) | 20 | Target locking |
| 12 Smart bombs | boomer area attack | 35 | Player bomb |
| 13 Shield meter | player health | 40 | Flying version |
| 14 Lives | none | 5 | Lives |
| 15 Wingmen | taming pet follow | 30 | Flying allies |
| 16 Hit count | stats | 40 | Counter |
| 17 Medals | achievements | 50 | Per-stage medal |
| 18 Expert mode | none | 10 | Difficulty flag |
| 19 Rumble pak | none | 0 | No gamepad |
| 20 Branching map | `next` chain | 30 | Two nexts |
| 21 Sixteen stages | `next` chain | 40 | Data |
| 22 Boss fights | `boss` code | 30 | Flying boss |
| 23 Rival squad | none | 10 | AI pilots |
| 24 Hazards | lava | 20 | Flying hazards |
| 25 Retry | respawn | 40 | Stage retry |
| 26 Versus | none | 5 | Arena mode |
| 27 HUD | sandbox HUD | 45 | Flight HUD |
| 28 Radio | text messages | 30 | Voice or text |
| 29 Save | levels.json | 40 | Medals |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Small fighters | `wasp_swarm` flyer | 30 | Formation fly |
| E2 Lock-on groups | `tiny_ufo` | 25 | |
| E3 Turrets | `turret` model; sandbox ranged | 45 | Fixed shoot |
| E4 Mines | `hover_mine` | 40 | Explode on near |
| E5 Walkers | `mech_walker` | 35 | |
| E6 Sea enemies | models; no swimming | 20 | |
| E7 Formations | models | 20 | |
| E8 Bosses | `boss` code, dragon | 25 | Phases |
| E9 Final boss | dragon | 25 | Forms |
| E10 Wingmen | pet follow | 30 | |
| E11 Radio | text | 30 | |
| E12 Rival squad | none | 10 | |
| E13 Versus bots | sandbox bot | 10 | Flight bot |
| E14 Pickups | `gem`, `heart` | 70 | Rings |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Rail stage building | level editor | 25 | Rail path |
| F2 Branch routes | `next` | 30 | |
| F3 Arena stage | none | 10 | |
| F4 Look | PS1 renderer | 85 | Bright colours |
| F5 Sound | 54 sounds incl. shoot, explosion | 70 | Radio and music |
| F6 Auto-player | walking-sim bot | 5 | Flight bot |
| F7 Menu and loading | menu | 90 | Data |

**Counts**: mechanics 29 + AI 14 + features 7 = 50 rows. At 80 or more: 2 (F4, F7) = 2 of 50 (4%).

## 9. To build (everything under 80)

**Code**
1. **Flight rail core** (rows 1-9, 13, 25; F1, F3): flying craft, rail path, steer, boost, roll, U-turn, shield.
2. **Shooting** (rows 10-12, 16; E2-E4): laser, charged lock-on, bombs, hit counter.
3. **Wingmen and rivals** (rows 15, 23; E10, E12): flying allies and enemy pilots.
4. **Boss phases and all-range arena** (rows 2, 22; E8, E9).
5. **Route map, medals, save** (rows 17, 20, 21, 29; F2).
6. **Versus mode and bots** (rows 26; E13; F6).
7. **Vehicles tank and sub** (rows 8, 9; E6).

**Model / art**
1. A fighter craft, tank, sub, rings, and bomb; a radio portrait set; boss retints in section 5.
picture wanted: a stage with rings, lock-on markers and the shield bar.

## 10. Not verified

- **Looked up**: Wikipedia (routes start and end points, wingmen, vehicles, medals unlock Expert, all-range mode, three versus modes, four players, rumble pak, final bill screen); a games-news guide for medal hit totals per stage (15 stages: 150, 200, 150, 50, 150, 150, 150, 100, 250, 150, 150, 100, 150, 300, 200 in guide order); a search summary for 25 routes and 11 true-ending paths. Total planets 16 is from search summaries and conflicts with 15 medal stages.
- **Still from memory**: shield size, bombs held, lives, boss patterns and counts, enemy health, boost meter, stage durations, rival and boss designs, HUD details, save format, hazards, difficulty differences.
- **Read in our project**: `library/titles/WHAT_WE_HAVE.md` only.
- **Conflict**: the medal hit total for one stage differs between sources (150-200); the guide's list is used.
- **Trademark behaviours for the owner to decide**: the barrel roll, the charged lock-on and the wingman rescue are the signature; mechanics kept, look and name changed.
