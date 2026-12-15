# Breakdown: Twisted Metal (1995, single player contest; two-player duel dropped, other drivers are AI)

Facts looked up via Wikipedia and two review pages read through search plus search summaries quoting a fan wiki; Fandom and Neoseeker refused, so gaps are marked "(memory)".
Edition: the 1995 first game only; later games' modes, car lists, bosses and the sequel's weapons are not included.

## 1. Core idea

Armed cars fight in open city arenas. You drive anywhere, collect missiles, mines and oil slicks from pickups, and destroy every enemy car in the arena; then the next, larger arena comes. Each driver has a unique special weapon, a regenerating one. Last car alive wins; the last arena ends with a boss tank. What cannot go: driving and shooting at once, the pickup hunt, the unique specials, the health stations, the destroy-everyone goal.

## 2. Mechanics

- **Camera (chase camera)**: third person behind the car; a behind-the-wheel view exists (the rear-view mirror costs frame rate).
- **Driving**: loose, slow steering; a delay going from forward to reverse (review). Heavy cars slower, fast ones fragile.
- **Car stats**: armour, handling, special weapon power, speed.
- **Machine guns**: two guns, unlimited ammo, weak, overheat.
- **Pickups**: missiles (some homing), rear attacks, mines, tire spikes, oil slicks; stock missile (slight homing); freeze missile exists in the enemy AI's hands. A vehicle carries up to 30 weapons in all (Wikipedia; the first draft said per kind).
- **Special weapon (special abilities)**: unique to each car, regenerates on its own; one crushes automatically in close range.
- **Turbo**: limited boost, refilled by turbo pickups.
- **Health (hit points)**: a bar per life; blue health stations restore part of it, then must recharge. Cars show dents.
- **Lives**: 3; a lost car costs a life; all lost = restart or a password.
- **Radar**: shows opponents.
- **Smashables (destructible props)**: parked cars and crates reveal pickups.
- **Pedestrians**: mostly hostile, low damage.
- **Modes (local multiplayer)**: one-player contest, two-player duel (split screen).
- **Weapon select (weapon switching)**: one weapon is armed at a time; a button cycles the stack and another fires it (memory on buttons).
- **Machine gun heat (overheat)**: the gun has a warning light; fully red stops fire until it cools (Wikipedia).
- **Stock missile (projectiles)**: every car's basic missile; the homing missile locks on and throws a target into the air; a power missile hits hardest (search summaries; whether all are in this game is unsure).
- **Dropped weapons (hazards)**: mines, tire spikes and oil slicks are left behind the car (memory); each hurts or slows a car that drives over it.
- **Aiming**: shots go forward along the car; lining up is awkward and you inch sideways (review); homing and specials ease it.
- **Special power rating (special abilities)**: each driver's special has its own power stat, a cooldown after use, and recharges over time or by pickup (one reviewer and a search summary).
- **Ram and close specials (vehicle ram)**: a ramming car damages by hitting, a taser works only at short range (review); both need no ammo.
- **Handling versus control (arcade handling)**: better handling ratings make a car harder to control; steering is loose enough to spin when turning around (review).
- **Weight and collisions (vehicle damage)**: ramming damage depends on both cars' weight and speed (memory).
- **Health station rules (healing items)**: restores part of the bar; how much and how fast it recharges depends on the difficulty setting (Wikipedia).
- **Difficulty setting**: chosen before play; changes health station help and probably enemy toughness (memory).
- **Clear condition (level clear)**: an arena ends when every enemy car is destroyed.
- **Opponent growth (enemy waves)**: arenas bring more opponents and get bigger as you go (Wikipedia); about a dozen competitors in all.
- **Pickup race (pickups)**: weapons and specials lie on the ground; whoever reaches them first usually wins; respawn timing (memory).
- **Edge falls (fall respawn)**: rooftop and highway edges can drop a car out of the arena (memory).
- **Life loss (lives)**: an empty bar costs a life and the car restarts in the arena (memory on restart place); no lives left ends the game.
- **Final boss (bosses)**: after the sixth arena one boss must be beaten to win (Wikipedia); only this one boss exists (review).
- **Gun overheat for AI**: the same gun rules bind the AI (memory).

## 3. Themes and features

- Dark, loud, smashed-up city; every driver has a macabre backstory (not copied).
- Twelve vehicles, from small to huge; one hidden/secret arena.
- Rock-style soundtrack (licensed; not copied).

## 4. Level layout and count

- 6 arenas of growing size, plus a secret arena (5 enemies in it).
- Open city blocks: freeway, rooftops, warehouse district, river park, suburbs; rooftop and ramp style jumping.
- Enemies per arena: 1 main opponent in each arena per a review, growing; the last arena has the boss tank.
- Progress: linear, one arena after another; passwords between.
- Do not copy: our arenas follow these rules (open streets, ramps, 20-60 pickups, 4 health stations).

**Units in play order** (the original's own units; sources in section 10):

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Arena 1: a walled underground arena, the smallest | one bowl about 100-150 m across (memory), few foes (memory: 2-3) | about 5-10 minutes (memory) | driving, machine guns, the first pickups, health stations, the clear-all rule |
| 2 | Arena 2: a downtown warehouse district of city streets | several blocks (memory) | about 10-15 minutes (memory) | more foes, alleys and loading ramps, smashable parked cars |
| 3 | Arena 3: stretches of elevated freeway | long roads with ramps and drops (memory) | about 10-15 minutes (memory) | speed, long sight lines, edge falls off the freeway |
| 4 | Arena 4: a rich district's river park with houses | open park and streets (memory) | about 15 minutes (memory) | water and park cover, wider spread of foes |
| 5 | Arena 5: the suburbs, the largest arena | many streets (memory) | about 15-20 minutes (memory) | the most foes, long pickup hunts |
| 6 | Arena 6: rooftops of the tallest towers, joined by ramps | several roofs (memory) | about 10-15 minutes (memory) | falls between roofs, then the boss fight |
| 7 | The boss fight after arena 6 | one arena | about 5-10 minutes (memory) | the armoured boss firing several specials |

The whole one-player contest is "a couple of hours" (an IGN review quoted on Wikipedia).

**Unit 1 for our build**: arena 1, a walled underground arena about 120 m across with 2-3 AI cars, about 8 minutes.

## 5. Everything with AI

Other drivers are AI. Behaviour (review): aggressive, often chase the player, use freeze missiles often, rarely seek health, mostly ignore each other.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Small fast car drivers | Chase, ram, fire missiles; fragile; fast. | **Dusk racer** [`car_sports`] re-badged |
| E2 | Heavy armoured cars | Slow, tough, crush at close range with an automatic special. | **Brickback** [`truck_pickup`] |
| E3 | Special: napalm cones thrown from a truck | Shoots ranged fire arcs that burn. | **Embertruck** [`van_delivery`] |
| E4 | Special: close-range stun | Gets close, a short-range shock. | **Spark taxi** [`car_taxi`] |
| E5 | Special: homing ghost missiles | Fires a homing missile that goes through walls. | **Haunt sedan** [`car_sedan`] |
| E6 | Special: ramming | Automatic crush when in range. | **Bonk bus** [`bus_city`] |
| E7 | Special: flamethrower | Cone of fire at short range. | **Torch truck** [`truck_pickup`] |
| E8 | Special: slime and acid | Short slime burst. | **Gloop go-kart** [`go_kart`] |
| E9 | Two-wheeled driver | Fast, light, turns tight. | **Spoke biker** [`motorbike`] |
| E10 | Remaining drivers (about 3 more, one a secret) | Each a unique special weapon with a regenerating bar. (memory) | New models, one per special |
| E11 | Boss tank | Armoured tank firing several different specials at once. | **Siege hulk** [`mech_walker`] |
| E12 | Pedestrians | Hostile, low damage, run into the car. | **Roamer** [`goblin`], harmless variant |
| E13 | Duel opponent | A human in the original; AI here. | Same as the arena bots |
| E14 | Pickup-hunting driver | Moves to nearby weapon and special pickups when none are held (memory) | Same cast; "scavenge" habit |
| E15 | Gun-using driver | Fires the machine gun at the player in line of sight and stops when it overheats (memory) | Same cast; heat rules shared |
| E16 | Special-using driver | Fires its special when ready and in range; waits for the cooldown (memory) | Same cast |
| E17 | Secret-arena group | Five enemy cars together, one arena (a review) | Five bots of mixed kinds |
| E18 | Arena-growth spawner | Each arena adds more opponents than the last | Count rises per arena |

## 6. Goals and achievements

- **Goal**: destroy every car in all 6 arenas, then beat the boss.
- **Win**: the boss is destroyed after arena 6; each arena is won when every enemy car is wrecked.
- **Lose**: all 3 lives lost.

**Unit 1 must-complete** (each one a check can tell is done):
- Pick up at least one weapon pickup.
- Fire a special weapon at a foe.
- Use a health station once.
- Wreck every enemy car in arena 1 (enemies left = 0).
- Finish arena 1 with at least one life left.

Achievement kinds: first kill; first special; win an arena with no lives lost; use turbo; use every pickup kind; mines kill; oil slick kill; destroy a parked car for a pickup; use a health station; win with every car; clear arena 6; beat the boss; finish the secret arena; win with 3 lives left; no pedestrians hit; kill with the crush special.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Game name, driver names, car names, backstories | New cast and cars |
| The arenas and the city name | New arenas from section 4 |
| The boss, the clown/ice-cream-truck mascot | Our new boss and look |
| Special weapons' names | Our own wording |
| Soundtrack | Our own |
| Real brands on cars | None |

Not-allowed list: no copied arena, no driver backstory, no mascot, no tune.

## 8. Match against what we already have

Base: the walking sim with the vehicle mover (`"vehicles"`), `"combat"`, `"guns"`, the vehicle-combat and vehicle-ram extras, radar (maps_radar_fog) and health pickups from the bot base. Missing: AI drivers that fight from cars, car health and wrecks, homing and dropped weapons.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Chase camera | vehicle mover chase camera (lags on turns) | 90 | As is |
| M2 Car driving | vehicle mover arcade handling (`car` kind) | 80 | Tune kinds in `vehicles.json` |
| M3 Machine gun overheating | guns auto fire + overheat struct (extras_c) | 50 | Wire overheat to a car gun |
| M4 Homing missile | guns projectiles, no homing | 30 | Homing steer new |
| M5 Mines | guns thrown frag with fuse | 30 | Dropped behind, touch fuse |
| M6 Oil slicks and spikes | surface gels stick patch (extras) | 25 | Slick and spike patches |
| M7 Special weapon (regenerates) | character build abilities with cooldown | 50 | On the car |
| M8 Turbo | vehicle drift boost, slipstream (extras) | 40 | Boost key and meter |
| M9 Health stations | bots `health` pickups {at, hp, every} | 80 | Stations as health pickups |
| M10 Lives | HUD `icons` lives row; combat has no lives | 30 | Lives count new |
| M11 Radar | minimap with `rotate` (radar), creature blips | 85 | As is |
| M12 Smashables with loot | physics breakable pot, loot rolls | 40 | Smash by car |
| M13 Car damage dents | none | 0 | |
| M14 Win by killing all | team match elimination, bots `team_won` | 60 | Car seats as a team |
| M15 Password continue | save slots | 60 | A slot per arena |
| M16 Two-player duel | none | 0 | |
| M17 Weapon select | guns 1-9 switch, `carry` slots | 70 | Cycle key |
| M18 Stock/homing/power missile | guns rocket tube with blast | 40 | Homing new |
| M19 Dropped mines, spikes, oil | gels patches, frag | 20 | Spawn behind a car |
| M20 Special power and cooldown | abilities `cooldown`, meters | 50 | Power stat per car |
| M21 Handling and weight collision | vehicle kinds' grip and top speed; no car hits | 40 | Car-to-car hits new |
| M22 Health station rules, difficulty | health pickups `every` | 60 | Difficulty table |
| M23 Clear-all win and arena growth | waves `list` with growing counts | 60 | Car kinds as wave spawns |
| M24 Pickup race and respawn | guns `pickups`, health pickups `every` | 60 | Respawn timer per pickup |
| M25 Edge fall out | fall out of world; vehicle drives off ledges | 40 | Kill on fall |
| M26 Gun heat bar | HUD widget `bar` | 60 | Fed by the overheat struct |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Fast chaser | race and traffic drivers (`Race::drive`), hostile creature AI | 40 | A combat driver joins them |
| E2 Heavy crusher | vehicle ram (extras), area attack | 40 | Crush in range |
| E3 Napalm | data attacks ranged, burn status | 35 | From a car |
| E4 Stun | data attack, stun status | 40 | From a car |
| E5 Ghost missile | ranged bolts | 30 | Homing through walls new |
| E6 Ram | vehicle ram (extras) | 50 | AI driver rams |
| E7 Flame | area attack, burn | 40 | Cone from a car |
| E8 Slime | data attack, slow status | 40 | From a car |
| E9 Biker | no bike kind (car, kart, mount, boat) | 25 | Bike kind new |
| E10 Other drivers | data attacks | 30 | One special each |
| E11 Boss tank | boss phases (several attacks, phases) | 60 | A driving boss new |
| E12 Pedestrians | roads people on pavements, combat creatures | 70 | Hostile kind on the pavements |
| E13 Duel AI | combat driver (as E1) | 40 | One rival |
| E14 Pickup-hunting AI | bots walk to health and ammo pickups | 50 | In a car |
| E15 Gun AI | shooter bot brain (bursts, reload) | 50 | Fire from a car |
| E16 Special AI | abilities `bot when` | 50 | In range check |
| E17 Secret-arena group | bots `teams` | 60 | Five car bots |
| E18 Arena-growth spawner | waves base | 80 | Counts per arena |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 PS1 renderer | `core/ps1.cpp` | 80 | Good fit for a city |
| F2 City props | `car_*`, `bus_city`, `dumpster`, `street_lamp_city`, `road_barrier` | 80 | Plenty of scenery |
| F3 Open city arena with roofs | road network grid town, fixed level | 60 | Roofs and ramps as boxes |
| F4 Six arenas | level chain `next` | 40 | |
| F5 Sound | `explosion`, `shoot`, `hit` | 80 | |
| F6 Boss bar | boss bar (walking sim combat) | 80 | As is |
| F7 Menu | `game.cpp _menu` | 80 | |
| F8 Auto-player | vehicle auto-player drives its path | 30 | Fight while driving new |
| F9 Seven units in play order (units table) | level chain `next`, waves | 40 | Arena 1 first |

Counts: mechanics 26 + AI 18 + features 9 = 53 rows; at 80 or more: 10 of 53 (19%) (M1, M2, M9, M11, E18, F1, F2, F5, F6, F7).

## 9. To build (everything under 80)

Code
1. Car health on the vehicle mover: dents, wrecks, car-to-car bump damage, a bike kind (M13, M21, E9; driving itself is M2 at 80).
2. Driver AI: chase, shoot, scavenge, use specials (E1-E10, E13-E17).
3. Pickup system and weapons: select, missiles, homing, mines, oil, turbo, heat (M3-M8, M12, M17-M20, M24, M26).
4. Arena rules: health stations, lives, win by clearing, passwords, edge falls, growth (M9, M10, M14, M15, M22, M23, M25, E18).
5. Boss tank (E11).
6. Bot that drives and shoots (F8).

Model / art
- Twelve car models and a tank boss; arena kit with ramps; health station.
- picture wanted: a lineup of our twelve cars.

## 10. Not verified

Looked up (second pass): Wikipedia 1995 article (30-weapon cap total, heat light, health station difficulty, arena order and kinds, final boss, 2 modes); an Infinity Retro review (loose steering, forward-reverse lag, specials rated, aiming, radar, one boss); a search summary for specials and missile kinds (a low-reliability source for some lines).
Looked up: Wikipedia (12 vehicles, 6 arenas, 3 lives, health stations, turbo, weapons, boss, modes); two reviews (stats, oveheating guns, smashables, AI traits, secret arena of 5); one search summary on specials.
Still from memory: weapon select buttons, dropped weapon behaviour, collision weight, edge falls, pickup respawn, AI scavenging and special use,  exact specials per driver, camera detail, count of enemies per arena (one summary says 1; reviews say growing), tire spikes list, the 13th car.
Unsure: whether the homing and power missiles are in this game; whether freeze missile is a standard pickup.
Our project: only WHAT_WE_HAVE was read.
- Deepen pass 30 Nov 2026: Wikipedia (the 1995 game's page) for the arena order and kinds (underground arena, warehouse district, freeways, river park, suburbs as the largest, rooftops) and an IGN quote of "a couple of hours" for the one-player contest. New (memory): arena sizes, foes per arena, all per-arena minutes. Section 2 names tagged with catalogue words. Rescored 47 rows against WHAT_WE_HAVE's vehicle mover, guns, bots and health pickups, radar, waves, boss phases, road network and extras (vehicle ram, vehicle combat, overheat, gels); 8% -> 19%; added F9; section 8 base line corrected.
