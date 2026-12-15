# Breakdown: Carmageddon (1997, the first game, single-player career)

Facts looked up on Wikipedia (Carmageddon article), the Steam store page of the original's re-release, search-result
summaries of GameSpot, MobyGames and the Carmageddon fan wiki (Fandom refused, TCRF skipped). Our side comes from
`library/titles/WHAT_WE_HAVE.md`. Anything marked "(memory)" is not confirmed.

## 1. Core idea

An arcade car-combat race. You drive a car round an open, looping map against a field of computer drivers, and a
timer runs the whole time. You win a race one of three ways: finish the checkpoint laps, wreck every rival car, or
kill every walking person on the map. Hitting people, wrecking rivals and picking up bonuses all add time, so the
clock rewards violence and exploring, not clean driving. Cars crumple, lose wheels and slow down, so ramming costs
you too. What cannot be removed: a drivable car with weight and visible damage, a clock fed by mayhem, and the three
win routes. Without any of these it is an ordinary racer.

## 2. Mechanics

**Camera and view**
- **Chase view**: the camera sits behind the car; a cockpit/bonnet view can be switched to (memory).
- **Replay camera**: after big crashes the game shows a short cut-away of the hit (memory).

**Movement and vehicle**
- **Arcade driving**: accelerate, brake and reverse, steer, handbrake. Cars grip well and slide only on a handbrake turn (memory).
- **Open maps**: you can leave the road and drive anywhere on the map, through shops, fences and parks (memory).
- **Recovery**: if you are stuck or flipped, a recover action drops you back on the road, at a cost in credits (memory).
- **Air and landing**: jumps off ramps are allowed; a stunt in the air gives bonus points (search summary: wild stunts earn bonus points).

**Combat and damage**
- **Ramming**: contact damages both cars by speed and angle; rivals can be wrecked (confirmed: wrecking all rivals wins a race).
- **Visible damage**: body panels dent and bonnet, doors and wheels can be torn off; a wrecked car stops (memory for the details).
- **Pedestrian kills**: hitting walking people scores points and adds time (confirmed: running over pedestrians gives time credits).
- **Points for style**: extra points for style kills and stunts (search summary).
- **Power-ups**: pickups with a timed effect or a one-use effect; the original has over 40 power-ups and "power downs" (Steam).
- **Offensive pickups**: speed, damage, freeze and the like (memory; the exact list is not confirmed).

**Race rules and clock**
- **Countdown timer**: each race has a time limit (Wikipedia).
- **Time credits**: gained from bonus pickups, damaging rivals and running over pedestrians (Wikipedia). Checkpoints: sources disagree on whether they add time (Steam says yes, Wikipedia says no); we take "no" and flag it.
- **Three win routes**: finish the course, wreck all rivals, kill all pedestrians (Wikipedia, GameSpot).
- **Start line extra**: a flag-waver at the start is worth 1,000 points to whoever hits first (search summary of a review).

**Economy and progression**
- **Credits and the career map**: earned in races, spent on car repair and upgrades, then pick the next race from a map (memory).
- **Cars unlocked**: 30 playable cars, unlocked by racing and wrecking opponents (Steam).
- **Rival roster**: 28 computer opponents, beaten one by one (Steam).

**UI and saving**
- **HUD**: speed, timer, credits and a damage diagram (memory).
- **Saving**: the career is saved between races (memory).
- **Gore setting**: the game was censored in some countries; blood and walkers can be swapped for harmless forms (search summary: heavy censorship and bans).

## 3. Themes and features

- Tone: dark-comedy road rage, loud and cheeky, loud guitar music (memory).
- Settings: city streets, mines, industrial areas (Wikipedia); also countryside and a snow area (memory).
- Mode: single-player career with a car and opponent ladder; head-to-head modes exist in the original (memory, not broken down).
- One special rare vehicle, a police "squad car", on a single map (search summary).

## 4. Level layout and count

- **Count**: 36 tracks across 11 locations, so about 3 tracks per location (Wikipedia). Several tracks reuse the same map with a different route or objective (memory).
- **Layout style**: a large open map the size of a small district, with a looped checkpoint route and many side streets, shortcuts, ramps and building interiors you can drive through (memory).
- **Peds**: dozens to a few hundred people scattered by hand per map (memory); kill-all must be possible in the time.
- **Pickups**: power-ups and bonus pickups placed in fixed spots on each map (memory).
- **Pacing**: each race 5 to 10 minutes with time extensions (memory). Early locations are easier; later ones have stronger rivals and tighter clocks (memory).
- **Progression**: the career map unlocks the next races as you win; rivals get tougher; you win the game by beating the last rival (memory).

## 5. Everything with AI

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Pedestrians (walkers, crowds) | Stand or amble; scatter away from a car that comes close; one hit kills (memory); each kill gives points and a time credit; the whole map's count is the kill-all goal | `mushroom_walker` "sporecap strollers", small wide cap-and-stem walkers in pale colours; when hit they burst into a coloured puff, no gore |
| E2 | Special pedestrians (tougher or worth more, such as a flag-waver at the start) | The flag-waver gives 1,000 points to the first car that hits it (search summary); other special peds give bonus points (memory) | `scarecrow`-sized "pennant sprite", a thin straw figure holding a banner; new model for the banner |
| E3 | Animals (cows or sheep in field maps) (memory) | Wander, flee a nearby car, give points | `snow_slider` and `goat` reused as the farm animals; `goat` is already finished |
| E4 | Racer-type rival drivers | Drive the checkpoint route fast; veer off to ram a car that is close ahead; take damage like the player (memory) | `race_car_open_wheel` driven by "bolt racers"; recoloured per driver |
| E5 | Bruiser-type rival drivers | Ignore the route; hunt the player's car and the nearest rival; ram head-on; retreat if badly damaged (memory) | `truck_pickup` or `van_delivery` as armoured scrap-trucks; recoloured and rusty |
| E6 | Cautious or cowardly rival drivers | Race first, avoid fights, steer away from the player's car (memory) | `go_kart` "pip karts"; small and quick |
| E7 | Heavy rival drivers (big slow cars) | Slow, high health; push cars aside rather than dodging (memory) | `bus_city` as a "rattle bus"; recoloured, plated |
| E8 | The squad car (one map) | A single fast police car that chases the player and rams (search summary says it appears on one level) | `car_police` is too close; use `car_taxi` with a spinning lamp, named "beacon cab" |
| E9 | The flag at the start line and the starting grid | A race-start scene: lights, flag, everyone moves off together | `checkered_flag` already finished; not an AI row proper |

Rival behaviour needed: all rivals follow a checkpoint route with a speed set by a skill number, switch to chasing the
player or another car when damaged or when a target is within about 20 m (memory), take the same damage rules as the
player, and are removed from the race when wrecked. There are 28 rivals (Steam), grouped into five patterns above.

## 6. Goals and achievements

- Win a race by any of the three routes; win the career by beating every rival (Wikipedia / reviews).
- Lose: the timer reaches zero, or your own car is wrecked and you cannot afford a recovery (memory).
- Achievement kinds (our words): win by finishing, win by wrecking, win by clearing the walkers; win a race without a repair; wreck three rivals in one race; hit the start-line banner figure first; clear a race with 60 seconds to spare; use every power-up kind; chain five stunts in a race; unlock a new car; unlock the 10th, 20th and last car; beat a rival from every pattern; finish a map without leaving the road; finish a map only through shortcuts; wreck a rival in the air; earn a full credit total in one race; survive on the last 10 seconds; clear a map with all pickups taken.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name "Carmageddon", logo, the cars' real names and shapes, the 28 named rivals and their faces | Our own title, ten original car shapes (new models), rival names by pattern (this file section 5) |
| The 11 locations and 36 tracks, and their layouts | Our own maps from rules in section 4; never traced from a level |
| The exact list of 40+ power-ups and their names | A new list built from kinds: speed, grip, mass, freeze, blow-up, time bonus, ghost, with our own names |
| Pedestrian look, gore and censorship swaps | Spore-cap walkers that burst into coloured puffs |
| Licensed or original metal music | Our own `music_walk` loop plus new tracks; no licensed music |
| Story text, rival taunts, the original voice lines | New short lines written by us, none copied |

Not-allowed list for a building agent: the original's car shapes and names, rivals, track layouts, power-up names,
sounds, music, logos and the human-looking gore pedestrians.

## 8. Match against what we already have

Base: the walking sim has no vehicle, no collisions between bodies, no health; the block sandbox has creature AI and
damage but is first person on foot. Section 1 of WHAT_WE_HAVE says vehicles score 0 to 10, so almost everything here
is low.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Arcade car driving | none (`rideable` flag only) | 5 | New vehicle mover: steering, grip, slide |
| M2 Chase camera | `main.cpp` third-person follow | 50 | Follow a car instead of a body |
| M3 Open drivable map | `worldgen.cpp` smooth ground | 40 | Ground sheet is drivable but has no roads or buildings |
| M4 Recovery to road | `game.cpp` fall out of world respawn | 35 | Reuse "last floor spot" as a recover point |
| M5 Ramming damage between cars | `creatures.cpp` area hit and knockback | 15 | Collision speed damage between two bodies |
| M6 Visible damage and torn parts | none | 0 | New: parts hide as health falls |
| M7 Pedestrian kill score | `creatures.cpp hurt`, kill counts in stats | 40 | Count hits on walkers, give points and time |
| M8 Timer with time credits | none (no timer in walking sim) | 10 | New countdown, credits from events |
| M9 Checkpoints | `game.cpp` gates found every `gate_every` m | 45 | Gates as ordered checkpoints with a lap counter |
| M10 Three win routes | `game.cpp` LEVEL CLEAR on goal | 30 | Add finish, rival-wreck and walker-clear checks |
| M11 Power-ups, timed | none | 5 | New pickup effects with timers |
| M12 Credits shop and repair | `crafting.cpp` repair and trade list | 20 | Spend credits between races |
| M13 Car unlocking | `achievements.cpp` unlock-like events | 20 | Unlock a car per milestone |
| M14 Career map and race choice | `game.cpp` level chain `next` | 30 | Chain with a map screen on top |
| M15 Start-line bonus | none | 10 | One pickup point at start |
| M16 Stunt points | none | 0 | Air-time and flip scoring |
| M17 HUD with damage diagram | `hud.cpp` bars in sandbox | 25 | Speed, timer, credits, car outline |
| M18 Saving the career | `user://levels.json`, sandbox save | 40 | Save credits, cars, race reached |
| M19 Gore swap | `Mobs::_puff` | 40 | Puff instead of gore |
| M20 Music and sound | `core/sfx.cpp` 54 sound ids | 50 | Engine, crash, horn sounds are missing |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Pedestrian walkers | `creatures.cpp` passive wander, flee when hit | 55 | Add flee from an approaching car; `mushroom_walker` exists |
| E2 Special walkers | `creatures.cpp` data attacks | 30 | Bonus value as a creature trait |
| E3 Farm animals | `goat`, `snow_slider` passive | 80 | Data only |
| E4 Racer drivers | `sandbox_bot.cpp` goal loop, A* in walking-sim bot | 15 | Route following with speed skill; vehicles missing |
| E5 Bruiser drivers | hostile chase in `_think` | 25 | Chase target car, ram |
| E6 Cautious drivers | passive flee | 20 | Route following that avoids contact |
| E7 Heavy drivers | creature health traits | 20 | Mass as a trait |
| E8 Squad car | hostile creature chase | 25 | One chase vehicle |
| E9 Starting grid and flag | none | 10 | Scripted start |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 36 tracks in 11 places | fixed level records | 25 | Many level records needed; none drivable |
| F2 Open maps with shortcuts and ramps | `worldgen.cpp`, `level_edit` | 25 | Ramps and interiors absent |
| F3 28 rivals | creatures list | 10 | Roster of driver records |
| F4 30 cars | models `car_sedan`, `car_sports`, `car_taxi`, `race_car_open_wheel`, `truck_pickup` | 35 | Models exist as props, not drivable; visuals only |
| F5 40+ power-ups | none | 5 | New effect list |
| F6 Three rival styles on one map | none | 5 | New |
| F7 Career progression | level chain | 30 | Map and unlock system |
| F8 Loud-guitar tone | `music_title`, `music_walk` | 30 | New tracks |

Counts: mechanics 20 rows, AI 9 rows, features 8 rows, total 37. At 80 or more: 1 of 37 (3%).

## 9. To build (everything under 80)

**Code**
1. Vehicle mover with steering, grip, slide and car-to-car collision (lifts M1, M5, M3, E4 to E8, F4). Nothing drivable exists.
2. Race rules: countdown timer, time credits, ordered checkpoints and the three win checks (M8, M9, M10, M15, F1).
3. Damage model with parts that tear off and health per car (M5, M6, E7).
4. Rival driver AI: route following with skill, then ram/avoid by pattern (E4 to E8, F3, F6).
5. Pedestrian flee-from-vehicle and kill scoring (E1, E2, M7, M19).
6. Power-up and credits system, shop, car unlocks (M11, M12, M13, F5).
7. HUD for speed, timer, credits and car outline (M17); saving of career (M18).

**Model / art**
- Ten drivable car shapes (new models) and `race_car_open_wheel`, `truck_pickup`, `van_delivery`, `bus_city` as rival bodies.
- Banner figure, spinning beacon on `car_taxi`.
- Map pieces for ramps, shortcuts and drive-through buildings. picture wanted: a ramp-and-shortcut piece set.

## 10. Not verified

- Looked up: track count and win routes and time credits (Wikipedia), 30 cars, 28 opponents, 40+ power-ups (Steam page), start flag bonus (search result summaries of reviews), edition (original 1997 only; later sequels not used).
- Fandom, Giant Bomb and TCRF were skipped. Checkpoint time-credit conflict stays open (Steam says yes, Wikipedia says no).
- Still from memory: camera options, recovery cost, damage detail, pickup list, pedestrian counts, animals, rival patterns, HUD and save details, race length, location names.
- Our project facts come from WHAT_WE_HAVE only; no code was opened.
- Flag for the owner: the three-way win rule and pedestrian-clearing goal are the game's trademark; we kept the mechanics, changed the look.
