# Breakdown: Scorched Earth (1991, DOS, version 1.5 for numbers, 2-10 players)

Facts looked up on Wikipedia and the game's own manual text (SCORCH.DOC, version 1.5, read on a text archive site). Version differences: 1.0 (1991), 1.1, 1.2 (1992), 1.5 (1995); lasers and Super Mags arrived in 1.5, smoke tracers and liquid dirt in 1.1.

## 1. Core idea

Turn-based artillery on a side-on destructible landscape. Each player owns one tank. On your turn you set a barrel angle and a power, pick a weapon, and fire a shell on a gravity arc that wind pushes sideways. Shells carve the ground; tanks fall when their ground is removed. The last tank standing wins the round and money; money buys bigger weapons and defences in a shop between rounds. Remove the arc aiming, the carving ground, the wind or the shop and it is not this game.

## 2. Mechanics

### View and layout
1. **Side-on single screen**: the whole battlefield is visible. No scrolling; shots may leave the top of the screen and return.
2. **Tanks along the ground (new mechanic)**: tanks start spread along the terrain.
3. **Sky options (new mechanic)**: plain, stormy, stars, shaded, sunset, cavern, black, random (looked up). Looks only, except stormy.

### Turn and aiming
4. **Aim by angle and power**: arrow keys change barrel angle and power; the arc is shown only by watching shots.
5. **Turn order (turn based)**: sequential by default; options: simultaneous (all aim and fire at once) and synchronous (all aim, then all fire together). Play order: random, losers first, winners first, round-robin.
6. **Wind (weather)**: pushes shots sideways. Maximum 0 to 500 (default 200); optional change between shots.
7. **Gravity (launch physics)**: 0.05 to 10, default 0.2.
8. **Air viscosity (new mechanic)**: 0 to 20, default 0; slows shots and breaks ballistic guidance and some computer players.
9. **Firing delay and falling delay (new mechanic)**: pauses between shots (default 100 and 10).

### Weapons (kinds of effect)
10. **Plain explosive shell (explosives)**: a circle blast; blast radius from 10 (baby missile) to 75 (nuke). The baby missile is unlimited for every player.
11. **Multi-warhead (projectiles)**: splits mid-flight into several shells (MIRV, Death's Head, leap frog that bounces in three hops).
12. **Area shower (explosives)**: the funky bomb scatters many small blasts.
13. **Fire (fire damage)**: napalm spreads burning liquid down slopes; hot napalm lasts longer.
14. **Rollers (new mechanic)**: land and roll downhill into valleys, then blow up.
15. **Diggers and sandhogs (digging)**: tunnel into the ground and carve passages rather than a crater; sandhogs go deeper.
16. **Riot bombs (new mechanic)**: remove ground in a ring without hurting tanks much; used to dig out buried tanks.
17. **Dirt weapons (new mechanic)**: dirt clod, dirt ball, ton of dirt, liquid dirt, dirt charge dump earth that buries tanks.
18. **Earth disrupter (new mechanic)**: raises or lowers ground.
19. **Energy weapons (new mechanic)**: plasma blast and laser use batteries as ammunition.
20. **Tracers (trajectory preview)**: zero-damage shots that show the arc; smoke tracers leave a trail.
21. **Weapon bundles and prices (shops)**: every weapon comes in a bundle (1 to 25) with a price from $10 to $40,000 (looked up).

### Defence and utility
22. **Shields (force field)**: shield, force shield, heavy shield, mag deflector and super mag absorb or deflect damage; the shield has an energy value that is used up.
23. **Parachute**: opens automatically when a fall would be too long; threshold 5 by default.
24. **Fuel and movement (new mechanic)**: a fuel tank lets the tank drive a short distance (10 units per tank).
25. **Guidance (new mechanic)**: heat, ballistic, horizontal and vertical guidance steer shells after launch.
26. **Contact trigger (new mechanic)**: makes a shell explode at the first hit.
27. **Batteries (new mechanic)**: add 10 power each.
28. **Lazy boy (auto aim)**: auto-aims at a target.
29. **Auto defense (new mechanic)**: buys shields and parachutes automatically in the simultaneous modes.

### Physics and terrain
30. **Destructible terrain (new mechanic)**: every blast removes ground in a circle; ground above it falls.
31. **Terrain generation (procedural world)**: bumpiness 0-100 (default 20), slope 0-100 (default 20), flatten peaks, random land, scanned mountain ranges at 20% by default.
32. **Falling dirt (new mechanic)**: dirt that is suspended falls; "suspend dirt" is the chance (default 0%).
33. **Tanks fall (new mechanic)**: tanks slide down when the ground vanishes; fall damage applies; can be turned off.
34. **Borders extend (wrap around)**: how far off screen a shot is tracked before counting as a miss (default 75).
35. **Walls (new mechanic)**: none (default), concrete, padded, rubber, spring, wraparound, random, erratic.
36. **Hostile environment (random events)**: sky hazards (lightning in stormy skies, meteors) can hurt tanks; on by default.

### Economy and scoring
37. **Shop between rounds (upgrade shop)**: spend cash on weapons and gear; default start cash is $0, buying phase only if cash is above 0.
38. **Interest (income and expenses)**: 0-30% (default 5%) on unspent cash between rounds.
39. **Rounds (fighting rounds)**: 1 to 1000, default 10; players 2 to 10.
40. **Scoring modes (score)**: basic (points for kills and survival), standard (points per hit on a tank or shield), greedy (ranked by net worth).
41. **Free market (market prices)**: prices rise on popular weapons and fall on unpopular ones.
42. **Teams (team play)**: standard, corporate (shared bank), vicious.
43. **Computers buy (bot opponents)**: AI players shop too.
44. **Tank health (hit points)**: each tank starts with 100 (memory) and loses it from blast damage; at zero it explodes with its own blast.

### UI
45. **Status bar (health bar)**: shows name, weapon, angle, power, wind, fuel.
46. **Mouse and keyboard aiming**.

## 3. Themes and features

- Gunpowder humour: cartoon war between small tanks.
- Silly escalation: weapons go from small missiles to a nuke and a screen-wide funky bomb.
- Mix of strategy (shop) and skill (angle and power).
- Hot-seat multiplayer for up to ten.
- Terrain styles: random hills, scanned mountain ranges, different skies.

## 4. Level layout and count

- One screen per round, always. Size: the whole screen width (320 to 800 pixels across versions, memory).
- Terrain is regenerated every round from bumpiness and slope rules.
- Round count set by the host (default 10).
- Tanks start at random spots spaced apart; 2 to 10 per round.
- No campaign or story; the run is a fixed number of rounds with a final ranking.

**Units in play order** (the original's own units; sources in section 10). There are no levels: the units are the rounds of one game, each on a new random screen of hills and mountains:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Round 1: random hills and mountains, one screen | one screen wide, 2-10 tanks | about 3-5 minutes (memory) | angle and power, wind, gravity, the baby missile, craters, falling tanks |
| 2 | Shop before round 2 | one screen of lists | about 1-2 minutes (memory) | buying weapon bundles, shields, parachutes with round 1's money |
| 3 | Rounds 2-5 | a new random terrain each | 3-6 minutes each (memory) | bought weapons: rollers, diggers, napalm, multi-warheads, dirt |
| 4 | Rounds 6-10 (default count 10) | a new random terrain each | 4-8 minutes each (memory) | interest makes savings grow; nukes, area showers, guidance |
| 5 | Final ranking | one screen | under 1 minute | the winner by money or points |

A default 10-round game against computer players takes about 40-60 minutes (memory).

**Unit 1 for our build**: round 1 on one screen of random hills and mountains, 4 tanks (memory for our count), about 5 minutes.

## 5. Everything with AI

All other tanks are AI. A bot has a name, a skill type, and a shop habit. Skill types come from the manual.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Moron | Picks a random angle and power each turn and fires, even into its own side; beginners only. | **Bot, "wild"** [`h_critter` driving a small cart; or a `goblin` in a cart]: random aim; uses only cheap weapons. |
| A2 | Shooter | Very accurate when it has a clear line (no hill in the way); weak when blocked. | **Bot, "straight"** [`h_soldier`]: aims at the nearest tank in view; ignores blocked lines. |
| A3 | Poolshark | A Shooter that also bounces shots off walls and ceilings when the walls are elastic. | **Bot, "banker"** [`h_agent`]: plans one-bounce shots. |
| A4 | Tosser | Starts like a Moron and corrects its aim after each miss by the error of the last shot until it hits. | **Bot, "adjuster"** [`h_hunter`]: halves its error each turn. |
| A5 | Chooser | Uses the methods above and picks the best for the situation. | **Bot, "mixer"** [`h_explorer`]: switches to the method with the best past hit rate. |
| A6 | Spoiler | Accounts for wind and gravity and nearly always shoots perfectly; cannot cope with viscous air. | **Bot, "calculator"** [`s_robot`]: solves the arc exactly; fails under viscosity. |
| A7 | Cyborg | Aims like a Spoiler but picks targets: weaker tanks, the leader, or whoever shot it last. | **Bot, "avenger"** [`h_fighter`]: spoiler aim plus grudge list. |
| A8 | Unknown | Gets a random type from the above and does not say which. | **Bot, "mystery"** [`s_ninja`]: hides the chosen type. |
| A9 | AI shopping | Computers buy weapons with their money when the Computers Buy option is on; spend according to type (memory). | Shared by A1-A8: bot buys the best weapon it can pay for and one defence; A1 buys little, A7 buys most. |
| A10 | Tank body | A small tracked tank with a rotating barrel; the player never sees a driver. | **Tank**: new model, "squat tracked box with a long thin barrel", team tint. |

## 6. Goals and achievements

- **Goal**: the most money or points after the set number of rounds.
- **Win**: each round is won by being the last tank alive; the game by the top ranking after the last round.
- **Lose**: be destroyed in a round, or finish last in the ranking.

**Unit 1 must-complete** (each one a check can tell is done):
- fire a shot that lands within one blast radius of an enemy tank;
- destroy one enemy tank;
- be the last tank alive in round 1;
- end round 1 with money to spend in the shop.

Achievement kinds:
1. Win a round.
2. Win five rounds.
3. Hit with your first shell.
4. Kill two tanks with one shell.
5. Kill yourself.
6. Survive a nuke through a shield.
7. Bury a tank with dirt and win the round.
8. Win by tunnelling under a tank.
9. Win after taking damage to 10 health.
10. Win a round using only the free missile.
11. Make a shot after a bounce.
12. Make a shot in strong wind.
13. Buy every kind of weapon.
14. End with over $100,000.
15. Beat an advanced bot.
16. Beat a 10-tank round.
17. Use every defence.
18. Win a match of 10 rounds.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name "Scorched Earth" | A different artillery title |
| Weapon names and the exact list (baby missile, MIRV, funky bomb, napalm, nuke, etc.) | Our own kinds from section 2 with new names and numbers |
| Item and defence names and prices | Our own names; own price table |
| AI type names (Moron, Shooter, Tosser...) | Section 5 names |
| Sound effects, explosion art and sky art | Our own `assets/sounds`, our own pictures |
| Exact terrain mountain scans | Procedurally generated hills |

Not allowed for the building agent: the original price table, names and bundles, the original sky and explosion art.

## 8. Match against what we already have

Base: neither base fits. Terrain is a 2D bitmap; ours is a voxel or height sheet. Needs an artillery base.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Side-on screen | top-down `cam.offset` side-scroller mode | 35 | camera offset sideways exists, no record uses it |
| 2 Tanks along ground | none | 10 | |
| 3 Sky options | sky colour in renderer | 40 | colours only |
| 4 Angle and power | bow draw gives speed by hold time | 20 | different input |
| 5 Turn order | none (real time) | 5 | |
| 6 Wind | none | 5 | |
| 7 Gravity on shots | arrow gravity 12 | 45 | constants |
| 8 Viscosity | none | 5 | |
| 9 Delays | none | 20 | |
| 10 Plain shell | boomer `area` attack, burst arrow | 35 | circle blast |
| 11 Multi-warhead | none | 10 | |
| 12 Area shower | none | 10 | |
| 13 Fire | none | 5 | |
| 14 Rollers | none | 5 | |
| 15 Diggers | block breaking | 20 | voxel only |
| 16 Riot bombs | `breaks_blocks` | 25 | |
| 17 Dirt weapons | falling sand | 20 | |
| 18 Earth disrupter | none | 5 | |
| 19 Energy weapons | none | 5 | |
| 20 Tracers | arrow trail | 20 | |
| 21 Bundles and prices | item stacks | 30 | |
| 22 Shields | armour points | 25 | |
| 23 Parachute | none; fall damage exists | 10 | |
| 24 Fuel | none | 5 | |
| 25 Guidance | none | 0 | |
| 26 Contact trigger | arrow hits first creature | 30 | |
| 27 Batteries | none | 0 | |
| 28 Lazy boy | none | 0 | |
| 29 Auto defense | none | 0 | |
| 30 Destructible terrain | voxel digging | 30 | 2D height needed |
| 31 Terrain generation | worldgen | 40 | |
| 32 Falling dirt | falling sand | 40 | voxel |
| 33 Tanks fall | gravity on creatures | 35 | |
| 34 Borders | none | 10 | |
| 35 Walls | none | 5 | |
| 36 Hostile sky | none | 5 | |
| 37 Shop | trading list | 25 | no cash |
| 38 Interest | none | 0 | |
| 39 Rounds | none | 10 | |
| 40 Scoring modes | achievements counters | 15 | |
| 41 Free market | none | 0 | |
| 42 Teams | none | 0 | |
| 43 Computers buy | none | 0 | |
| 44 Tank health | health 20 | 40 | |
| 45 Status bar | HUD text and bars | 40 | |
| 46 Mouse and keyboard | controls | 50 | |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 wild bot | none | 5 | random angle |
| A2 straight bot | none | 5 | |
| A3 banker bot | none | 0 | |
| A4 adjuster bot | none | 5 | |
| A5 mixer bot | none | 0 | |
| A6 calculator bot | none | 5 | closed-form arc |
| A7 avenger bot | none | 5 | |
| A8 mystery bot | none | 5 | |
| A9 bot shopping | sandbox bot crafts what it lacks | 15 | |
| A10 tank | no vehicle model | 0 | new model |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| Single screen round | fixed level | 30 | |
| Random terrain per round | worldgen | 40 | |
| Rounds and ranking | none | 10 | |
| Two to ten tanks | none | 0 | |
| Free-for-all win | none | 5 | |
| Units in play order (rounds 1-10, shop between) | none | 10 | Round counter, shop screen, final ranking |

Counts: 46 mechanics + 10 AI + 6 features = 62 rows. At 80 or more: 0 of 62 (0%).

## 9. To build (everything under 80)

Code:
1. Artillery base: 2D destructible height map, projectile arcs with gravity, wind and viscosity, turn manager (lifts 1, 4-9, 30-36).
2. Weapon engine: blast, multi-warhead, fire, roller, digger, dirt, riot, energy (lifts 10-21).
3. Shop and economy: cash, prices, interest, free market, rounds, scoring (lifts 37-41, 43, and the units row).
4. Defence and utility: shields, parachute, fuel, guidance, trigger, batteries (lifts 22-29).
5. Bot shooters: the eight skill types (lifts A1-A9).
6. Teams (lifts 42).

Model / art:
- New: **Tank** with team tints; bots' drivers are not shown.
- picture wanted: a side-on hill with three tanks and a shell arc, for the layout.

## 10. Not verified

- Looked up: Wikipedia (versions, players, kinds of weapon, options), the 1.5 manual text (all AI type behaviours, weapon radii, prices and bundles, all options and defaults, interest, scoring modes).
- Still from memory: tank health 100, tank fuel use per unit, screen width, how much the AI shops, damage numbers per blast, hazards values. Section 2 weapon prices were read but not copied beyond ranges.
- Deepen pass 30 Nov 2026: no new search; the unit table uses the default of 10 rounds and the shop rules already sourced. New (memory): minutes per round and per shop visit, the weapon order in which rounds bring them, a 40-60 minute default game, our 4-tank count.
- Read in our project: WHAT_WE_HAVE only.
- Flag for owner: the weapon list is the original's content; replace names and numbers.
