# Breakdown: Smash TV (1990 arcade, single and two-player co-op/competitive)

Facts looked up on Wikipedia, arcade-history.com, arcadewonder.com and a VGJUNK blog write-up (the enemy and boss list). StrategyWiki and GameFAQs refuse automated reads, so anything only they hold is marked "(memory)".
Edition: the 1990 Williams arcade game only (the SNES, NES and Mega Drive ports have different enemy sets and are not used).

## 1. Core idea

A game show where one or two contestants fight through single-screen arenas. Each arena has four doorways, one per wall. Waves of enemies pour out of the doors while the player runs and shoots with two sticks: the left stick moves, the right stick fires in any of eight directions. Kill every enemy and the exit doors open; you cannot go back. Between waves, money, gift prizes, keys and timed weapon power-ups drop on the floor and must be grabbed in the middle of the crowd. Each stage ends in a large boss room. Remove the twin-stick aim, the doors that spawn waves, the crowd pressure or the pickup scramble and it is no longer this game.

## 2. Mechanics

### Camera and view
1. **Fixed top-down arena**: one screen, one room at a time, no scrolling. The camera never moves inside a room. Room change is a cut through the open exit door.
2. **No backtracking (room graph)**: once through the exit the old room is gone. Rooms form a one-way chain.

### Movement
3. **Eight-way walking**: left stick, constant speed, no acceleration worth naming, no jump, no dodge.
4. **Speed boost**: a timed power-up raises walking speed for a limited time (duration (memory): about 20 s).
5. **Wall and door collision (level pieces)**: the player cannot leave the arena except through an opened exit. Enemy doors are obstacles when closed and entries when open.

### Combat
6. **Independent twin-stick aim**: fire direction is chosen by the right stick, fully separate from movement. The player can run backwards while firing forwards.
7. **Machine gun (default weapon; shooting)**: weakest, fastest rate of fire, unlimited. Source: the write-up calls it the starting weapon.
8. **Spread gun (shooting)**: a three-way fan of shots. Timed pickup.
9. **Grenade sprayer / grenade launcher**: fast firing, wide area blast, kills through crowds. Timed pickup.
10. **Rocket launcher**: heavy single shot with a blast. Timed pickup.
11. **Piercing missiles (shooting)**: pass through every enemy in a line. Timed pickup.
12. **Armour-piercing need**: the default gun does no damage to the first and second boss; a special weapon pickup is required to hurt them.
13. **Energy shield**: timed pickup that absorbs hits (duration (memory): about 15 s).
14. **Orbiting barrier (new mechanic)**: spinning blades round the player that hurt what they touch.
15. **Duplicate shooters ("options")**: small hovering helpers copy the player's shots.
16. **Screen-clear bomb (explosives)**: one pickup that kills every ordinary enemy on screen at once.
17. **Landmines (hazards)**: a hazard pickup or floor object that hurts the player when touched.
18. **Weapon timers (power ups)**: special weapons end after a limited time and the player drops back to the machine gun. A new pickup replaces the old one.
19. **One-hit deaths**: a touch or a bullet from any enemy costs a life (memory: ordinary enemies kill in one hit unless the shield is up).
20. **Wall guns**: gun emplacements set into the arena walls fire at the player and must be shot out.
21. **Friendly fire off (new mechanic)**: players do not hurt each other (memory).

### Resources and pickups
22. **Cash (score)**: bills and coins that drop from kills and between waves; scores money.
23. **Prizes (collectibles)**: gift-wrapped goods of many kinds (toasters, video recorders, holidays and cars are named in sources); each is a score pickup.
24. **Keys (collectibles)**: a collectible; ten keys open the bonus Pleasure Dome room (sources agree on ten).
25. **Timed power-ups arrive at regular intervals**: they appear on the floor after a set time and also drop from enemies; some are a trap because fetching them in a crowd gets you killed.

### World rules
26. **Door waves (enemy waves)**: each room spawns a fixed list of enemies in several waves through its four doors; a wave starts when the last one is cleared or after a timer (memory).
27. **Exit gating (room graph)**: exits open only when the whole wave list is dead.
28. **Room announcement text (area names)**: a short banner opens some rooms (e.g. a "laser" warning); it warns of the room's special rule.
29. **Hazard rooms (hazards)**: some rooms have floor hazards or all-turret layouts; the rule of the room is named by the banner.
30. **Bonus room**: the Pleasure Dome gathers hundreds of score pickups; reaching it needs ten keys.
31a. **Secret exits (room graph)**: some rooms hide an extra exit that leads to a secret room full of pickups (looked up); several rooms offer a choice of exit, so a run through an arena can take different paths.

### Players, lives and UI
31. **Lives and continue**: a set of lives with a pay-to-continue after the last; difficulty switch in the operator menu. The number of lives is not stated in the sources (memory: 3 to start).
32. **Two players (local multiplayer)**: both on screen at once, sharing the arena, sharing enemy pressure. Prizes and cash compete: at the end of a level the player with more cash and prizes gets a bonus.
33. **Score and cash HUD**: score, lives, current weapon and keys per player along the screen edge.
34. **Host commentary (new mechanic)**: a show host's voice comments on events (spoken lines are the original's content and are not copied).

## 3. Themes and features

- Dystopian television game show set in the near future; violent, loud, mocking tone.
- Three arena themes, each ending in a boss room; a fourth set of rooms leads to the final host (sources name three arenas plus the final showdown).
- Crowd pressure comedy: huge waves, tiny exits, prizes thrown in the middle of the fight.
- Bonus Pleasure Dome: a room of pickups to collect.
- Co-op or competitive for two.
- Secret warp on later revisions (reset trick) to a later boss; not wanted.

## 4. Level layout and count

- Single-screen rectangular arena with one door in the middle of each wall (four doors).
- Arenas: 3 themed arenas plus a final host showdown (looked up). Number of rooms per arena: about 8 to 12 (memory).
- Rooms chain one way; some rooms have two exits and the chosen exit changes the next room (memory).
- Each arena ends in a boss room that fills the screen.
- Pacing: small mob rooms, then a named hazard room, a pickup-rich calm room, then the boss.
- A key room (a room packed with keys) lies in the third arena (looked up).
- Run length: about 25 to 35 minutes for a good player (memory).
- Rooms per arena: one review gives about 10 rooms in each of the three arenas, played in different orders because rooms offer more than one exit (looked up); hidden exits lead to secret pickup rooms.

**Units in play order** (the original's own units; sources in section 10):

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | First arena, opening rooms 1-3 (indoors: a lit studio floor, one screen, four doors) | one screen; about 20 x 15 m in our build | about 4-6 minutes (memory) | grunt packs from the doors, wall guns, cash and prizes, the first timed weapon pickups |
| 2 | First arena, rooms 4-10 (same indoor studio kind, branching exits) | about 7 rooms of one screen | about 8-10 minutes (memory) | hovering ranged orbs, exploding grunts, a choice of exit, a hidden exit to a secret pickup room |
| 3 | First arena boss room (indoors, one screen) | one screen filled by the boss | about 2-4 minutes (memory) | a boss the default gun cannot hurt, two stages |
| 4 | Second arena, about 10 rooms and its boss | about 10 rooms of one screen | about 10-12 minutes (memory) | fast flyers, tanks, segmented crawlers, hazard rooms with a banner, a panelled boss |
| 5 | Third arena, about 10 rooms, a key room and its boss | about 10 rooms of one screen | about 10-12 minutes (memory) | the key-packed room, line formations, the twin boss |
| 6 | Bonus prize room (only with ten keys) | one screen | about 1-2 minutes (memory) | harmless score targets, no exit fight |
| 7 | Final host showdown | one screen | about 3-5 minutes (memory) | the final boss |

**Unit 1 for our build**: unit 1, the first three rooms of the first arena: indoors, a lit studio floor of one screen (about 20 x 15 m) with a door in each wall, about 4-6 minutes.

## 5. Everything with AI

Health/damage class: light = one or two hits of the default gun, medium = a dozen, heavy = needs special weapons, boss = a long bar.
Waves are the enemy "senses": everything knows where the player is the instant it enters.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Clubbers (bat-wielding thugs, the basic grunt) | Pour from doors in large numbers; walk straight at the nearest player at moderate speed; kill on touch; one hit of any weapon; no ranged attack; cut off by walls only. | **Capling** [`mushroom_walker`] marching in packs of 6-20; a toadstool with a stubby cudgel arm. |
| E2 | Gunners (wall-mounted guns) | Fixed in the wall; fire aimed shots at the player at intervals; destroyed by a few hits; do not move. | **Wall bolt-eye** [`turret`] set in the wall panels. |
| E3 | Exploding fat men ("shrapnel" enemy) | Walk in, then burst into a ring of fast bullets when killed or when close; kill them at range or be hit; medium health. | **Puff mine** [`spore_puff`]: squat puffball that bursts into a ring of spores when killed. |
| E4 | Orbs (hovering laser orbs) | Float in, then stop at a distance and fire lasers; shoot them first; light health. | **Eye drone** [`floating_eye`]: floating eyeball that hangs back and fires bolts. |
| E5 | Snakes (segmented robot snakes) | A line of segments that follows a head; each segment kills on touch; shoot the head to remove the line; light health per segment. | **Rubble wyrm** [`wyrm`]: scaled segmented crawler; segments follow the head. |
| E6 | Tanks (armoured treads) | Slow, tough; fire at the player in short bursts; need many hits or a special weapon; medium-heavy health. | **Stone walker** [`stone_golem`]: slow stone giant that throws a rock bolt in bursts. |
| E7 | Hover droids (fast small flyers) | Dart toward the player in straight lines; light health; arrive in groups. | **Wasp group** [`wasp_swarm`]. |
| E8 | Atoms (small drifting orbiters) | Drift in curved paths; kill on touch; light health (memory: slow drift). | **Wisp** [`fire_sprite`]: small flame that drifts in loops. |
| E9 | Bombers (thrown explosives) | Stand at the edge and lob bombs that burst in a small blast; light health. | **Pot thrower** [`imp`]: throws clay pots that burst. |
| E10 | Cobras / snake-men (wall-forming spearmen) | Group together into a line that sweeps across the room; kill on touch; light health each. | **Scorpion line** [`scorpion`]: low armoured crawlers that march in a row. |
| E11 | Buffalo-like red rushers | Charge in a straight line at speed; do not turn until they hit a wall; medium health. | **Boar rush** [`boar`] retinted in red-brown. |
| E12 | Pleasure Dome targets (bonus room enemies) | Walk around passively; collected by touch for points; none attack. | **Coin sprites** [`coin` motion: small hopping coin bags] new model: bouncing sacks of coins. |

### Bosses

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| B1 | First boss (a huge tank-like mutant with an armoured torso) | Fills one side of the room; default gun does nothing, special weapon needed; fires eye lasers; the torso breaks to reveal a second head; two stages; heavy health. | **Quarry titan** [`mech_walker`, repainted slate]: a giant walker with an armoured chest plate; two stages. |
| B2 | Second boss (a flying saucer with armoured panels) | Panels along its rim must each be destroyed; once the outer casing is gone it moves faster and fires bolts from two eyes. | **Hover disc** [`tiny_ufo`, scaled x6]: panel ring, then a fast second stage. |
| B3 | Third boss (a pair of giant snakes) | Two snake heads move in coiling patterns across the arena; each has its own health bar; contact kills. | **Twin wyrms** [`sand_worm` x2, retinted]: two long worms with separate health. |
| B4 | The host (final boss) | Re-skinned first boss with an eye beam; the final fight. | **Quarry titan, ringmaster coat** [`mech_walker` second tint]. |

### Other players (multiplayer rule)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| P1 | Second contestant | Moves and shoots like the first; fetches cash and prizes; on lower health fetches the nearest shield. | **Bot player**: AI contestant that keeps the nearest door-side wall at its back, walks away from the biggest enemy cluster, fires at the closest enemy within 90 degrees of its heading, and goes for the nearest pickup when no enemy is within 3 m; takes special weapons over cash; grabs the key when free. Model: `h_survivor` or `h_soldier`. |

## 6. Goals and achievements

- **Goal**: get through every room of the three arenas alive, grabbing as much cash and as many prizes as possible.
- **Win**: beat the final host.
- **Lose**: lose every life with no continue.

Optional: collect ten keys and finish the Pleasure Dome; beat the other player's prize total.

**Unit 1 must-complete** (each one a check can tell is done):
- Clear room 1: every enemy of its wave list dead and its exit door open.
- Walk through the exit into room 2 (the old room is gone).
- Pick up one timed weapon and kill 10 enemies before it runs out.
- Shoot out every wall gun in one room.
- Clear room 3 with at least one life left.

Achievement kinds:
1. Clear the first room.
2. Clear a full arena without losing a life.
3. Kill a crowd of 20 in one wave.
4. Kill 100 enemies in a run.
5. Use each weapon pickup once.
6. Hold a special weapon for its whole timer.
7. Use the screen-clear bomb on a crowded room.
8. Shoot out every wall gun in a room.
9. Beat the first boss.
10. Beat the second boss.
11. Beat the third boss.
12. Beat the final boss.
13. Collect ten keys.
14. Finish the bonus room.
15. Collect 20 prizes.
16. Finish a room without being hit.
17. Beat the other player to a bonus.
18. Finish with every life.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Show name, host, announcer lines, logos | A different arena show with an original host character (`library/titles/games/smash_tv.md` section 9) |
| Boss names, designs and look | Section 5 replacements |
| Enemy names and designs (clubbers, orbs, snakes, etc.) | Section 5 replacements |
| Prize list (named appliances, vacations, cars) | Kinds of prizes: kitchen goods, trips, vehicles, drawn from our props (`crate`, `item_crate`, `treasure_chest`) |
| Room names, banners, the exact room order and layouts | Our own room list generated from rules (section 4) |
| Music and voice samples | Our own music in `assets/sounds` |
| Pleasure Dome | A "prize vault" room |
| Weapon pickup art and names | Our own icons, names |

Not allowed for the building agent: any original room sequence, any original line of host speech, any original sprite, any original music.

## 8. Match against what we already have

Base: walking sim, fixed levels, with `"top_down"` (rooms, eight-way walk, `"aim": "keys"`), `"combat"`, `"guns"`, `"waves"` and `"bosses"` (rescored 30 Nov 2026 against WHAT_WE_HAVE; the old text said neither base fits, which is no longer true).

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Fixed top-down arena | top_down_mode camera held inside `rooms` | 85 | one room per screen; the view is held to the room |
| 2 One-way room chain | `rooms` with `clear:<room>` doors and `one_way` gates | 80 | a one-way gate behind each exit |
| 3 Eight-way walk | top_down `"move": "eight"` | 95 | as is |
| 4 Speed boost | status effect haste; double-damage style timed pickup | 70 | a pickup that gives haste for 20 s |
| 5 Walls and doors | level pieces `door` with a `flag` | 85 | door opens on `clear:<room>` |
| 6 Independent aim | twin-stick-aim `"aim": "keys"` or mouse; guns fire along `body_yaw` | 80 | arrows face and fire while WASD walks |
| 7 Machine gun | guns `repeater` auto | 85 | unlimited ammo by data |
| 8 Spread gun | guns `scatter` pellets | 80 | 3 pellets, wide spread |
| 9 Grenade sprayer | guns `lobber` bouncing charges | 80 | tune rate and fuse |
| 10 Rocket launcher | guns `rocket tube` blast 3.5 m | 90 | as is |
| 11 Piercing missile | guns `pierce` | 85 | pierce set high |
| 12 Armour-piercing need | boss `armour` and `weak` | 40 | needs a damage gate by gun kind |
| 13 Energy shield | `energy_shield` (absorbs, regrows) | 60 | make it a timed pickup |
| 14 Orbiting barrier | none | 0 | orbiting damage bodies |
| 15 Option helpers | `summons` into the squad (melee only) | 25 | helper copying shots is new |
| 16 Screen-clear bomb | guns blast with a wall test | 50 | one pickup, room-wide blast |
| 17 Landmines | level piece `hazard` with combat damage | 70 | a small hazard that goes after one touch |
| 18 Weapon timers | timed `double_damage` pickup; guns `pickups` | 40 | a timer that takes the gun back |
| 19 One-hit death | combat `health` and creature damage | 80 | health 1 or large damage |
| 20 Wall guns | walking sim combat `ranged` kind `turret`, `place` | 75 | speed 0 so it never backs off |
| 21 Friendly fire off | bots/match `friendly_fire` off | 50 | only for bot teams, not seats |
| 22 Cash | combat drops counted in `got`; `score_counter` | 80 | drop value into the score |
| 23 Prizes | `collectibles`, `score_counter` | 80 | prize kinds as data |
| 24 Keys | `collectibles` n/N and `collected_all` flag | 85 | a door with that flag |
| 25 Timed pickups arriving | respawning `double_damage` pickups; bots `health` pickups `every` | 60 | weapon pickups on a timer |
| 26 Door waves | waves `points` in turn, `cap`, `pause` | 80 | door points; one wave list per room |
| 27 Exit gating | `room_clear` sets `clear:<room>` | 90 | as is |
| 28 Banner text | `area-names` regions; waves banner | 85 | a region per room |
| 29 Hazard rooms | level piece `hazard` | 70 | room layouts of hazards |
| 30 Bonus room | `bonus_stage` side room on a timer | 85 | gate it on the keys flag |
| 31a Secret exits | rooms, a door with a hidden `flag` | 70 | a hidden exit piece |
| 31 Lives and continue | KO and respawn; HUD `icons` lives row | 40 | a lives counter and continue are new |
| 32 Two players | `seats` (second seat always AI) | 30 | extra seats do not fight yet |
| 33 Score HUD | HUD widgets `counter`, `score_counter` | 85 | as is |
| 34 Host commentary | stream events and voice | 20 | event lines only |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 capling pack | walking sim combat hostile, waves `cap` | 80 | raise the cap per room |
| E2 wall gun | combat `ranged` `turret`, placed | 75 | speed 0 |
| E3 puff mine | data `area` attack, `ring` bullet pattern | 50 | a ring fired on death is new |
| E4 eye drone | `ranged` keep range in combat | 80 | flyer motion set |
| E5 wyrm line | none | 5 | segment chain |
| E6 stone walker | ranged with `bullet-patterns` aimed bursts | 75 | tune bursts |
| E7 wasp group | fast hostile, nav `movers` fly | 70 | group spawn |
| E8 wisp | flyer | 20 | looped drift |
| E9 pot thrower | guns `armed` with the `lobber` kind | 70 | creature lobs a charge |
| E10 scorpion line | hostile walker | 30 | formation |
| E11 boar rush | `charge_tackle` (player's) | 30 | a creature charge to the wall is new |
| E12 coin sprites | passive wander, collectibles | 60 | collected on touch |
| B1 quarry titan | boss_phases `phases`, `parts` with `opens` | 85 | chest plate as a part |
| B2 hover disc | boss `parts` panels, a faster second phase | 70 | bosses walk (no flying) |
| B3 twin wyrms | two `bosses` with their own bars | 35 | segmented bodies missing |
| B4 ringmaster | boss_phases | 85 | second tint |
| P1 bot player | bots `mates` on the player's team with a gun | 60 | pickup greed and wall-hugging are new |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| Arena room | fixed level + `rooms` + door pieces | 85 | four doors |
| Arena count 3 + final | level chain `next` | 75 | no record uses `next` yet |
| 8-12 rooms per arena | `rooms` laid by hand, or the roguelike `run` floor generator | 80 | about 10 rooms an arena |
| Boss room | boss `arena` that shuts | 80 | square room, circle arena |
| Room banner | `area-names` | 85 | |
| Pleasure room | `bonus_stage` | 85 | |
| Co-op two players | `seats` | 30 | seat 2 cannot fight |
| Prize drops | combat drops, `loot` tables | 80 | |
| Twin-stick controls | `"aim": "keys"` / `"mouse"` | 80 | no gamepad sticks |
| Run saving | levels.json, `checkpoints` | 60 | |

Counts: 35 mechanics + 17 AI + 10 features = 62 rows. At 80 or more: 30 of 62 (48%) (was 0 of 61, 0%, before the 30 Nov 2026 rescore).

## 9. To build (everything under 80)

Code:
1. Timed weapon pickups: a gun pickup that lasts a set time, then gives the default gun back; the same timer for speed and shield (lifts 4 at 70, 13 at 60, 18 at 40, 25 at 60).
2. Lives counter and continue for walking-sim combat (lifts 31 at 40).
3. Screen-clear bomb and landmine pickups (lifts 16 at 50, 17 at 70, 29 at 70).
4. Gun-kind damage gate on bosses (lifts 12 at 40).
5. Hostile AI in the arena: crowd walker, ranged, rusher, formation line, segment chain, bomber (lifts E1-E12).
6. Boss logic: stages, panels, twin bosses (lifts B1-B4).
7. Bot player: AI contestant (lifts 32, P1).
8. Two-stick or mouse controls on the ground plane.

Model / art:
- New: **Coin sprite** hopping coin sacks; **ringmaster tint** of `mech_walker`.
- Retints: `boar` red, `mech_walker` slate, `sand_worm` snake colours.
- picture wanted: a top-down arena with four doors, for the room builder.

## 10. Not verified

- 30 Nov 2026 deepen pass: one web search (a game review on gamingtarget.com and the hardcoregaming101 page as summarised): about 10 rooms in each of the three arenas, more than one exit per room, hidden exits to secret pickup rooms. Added: the unit table and unit 1 line in section 4, Goal/Win/Lose and the unit 1 must-complete list in section 6, mechanic 31a (secret exits), bracket ids in section 2. New (memory) marks: every minutes figure in the unit table. Rescored 56 section 8 rows against WHAT_WE_HAVE (0% -> 48%): top_down_mode rooms and twin-stick aim, walking-sim combat, guns, waves, boss_phases, `energy_shield`, `collectibles`, `score_counter`, `bonus_stage`, `area-names` and `seats` now exist; checked in `engine/game/guns.cpp` that a third-person shot goes along `body_yaw` (which twin-stick aim sets). The second boss is described by one search summary as a giant face rather than a saucer: unsure, left as written.
- Looked up: Wikipedia (twin-stick, doors, keys, co-op), arcade-history.com (controls, wall guns, power-up kinds, competitive two-player), arcadewonder (prizes, no back-tracking), VGJUNK blog (enemies, bosses, weapons, arenas, ten keys).
- Still from memory: lives count, power-up durations, rooms per arena, wave timing, run length, one-hit deaths, friendly fire, speed values, enemy speeds and health. The enemy names Clubbers, Atoms, Bombers, Gunners, Tanks, Orbs, Hover Droids, Snakes come from a web-search summary and were not opened. Two sources disagree on whether two-player is co-op or competitive; both are stated.
- Read in our project: WHAT_WE_HAVE only. Scores assume it is correct.
- Trademark flag for the owner: the "host" boss and the twin-snake boss are signature gimmicks; mechanics kept, looks changed.
